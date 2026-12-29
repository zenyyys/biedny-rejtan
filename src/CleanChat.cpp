// TheZenyx Clean Chat | Windows x64, OBS 33 / Qt 6.11
// Browser interface from https://github.com/obsproject/obs-browser/blob/master/panel/browser-panel.hpp
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <QApplication>
#include <QMainWindow>
#include <QDockWidget>
#include <QAction>
#include <QTimer>
#include <QSettings>
#include <QPointer>
#include <string>
class QCefWidget:public QWidget{
public:
    virtual void setURL(const std::string&)=0;
    virtual void setStartupScript(const std::string&)=0;
    virtual void allowAllPopups(bool)=0;
    virtual void closeBrowser()=0;
    virtual void reloadPage()=0;
    virtual bool zoomPage(int)=0;
    virtual void executeJavaScript(const std::string&)=0;
};
static QPointer<QTimer> timer;
static QPointer<QAction> toggle;
static bool enabled=true;
static auto settings(){return QSettings("TheZenyx","CleanChat");}
static const std::string hide=R"CHAT((()=>{
 if(location.protocol!=='https:'||!/(^|\.)twitch\.tv$/i.test(location.hostname)||!document.head)return;
 if(document.getElementById('zenyx-clean-ranks'))return;
 const s=document.createElement('style');s.id='zenyx-clean-ranks';
 s.textContent=' .chat-room__content > div:not(.chat-input,.chat-room__viewer-card,.chat-room__notifications,[class*="chat-list"]):not(:has(.chat-scrollable-area__message-container,[role="log"],[contenteditable="true"])):has(button:is([aria-label*="leaderboard" i],[aria-label*="ranking" i],[aria-label*="liderów" i],[aria-label*="rankingu" i],[aria-label*="bestenliste" i],[aria-label*="classement" i],[aria-label*="clasificación" i],[aria-label*="classifica" i]),[data-a-target*="leaderboard" i],.channel-leaderboard), .chat-room .channel-leaderboard{display:none!important;height:0!important;min-height:0!important;margin:0!important;padding:0!important;border:0!important}';
 document.head.append(s);
})())CHAT";
static const std::string restore=R"CHAT((()=>{if(/(^|\.)twitch\.tv$/i.test(location.hostname))document.getElementById('zenyx-clean-ranks')?.remove()})())CHAT";
using Logger=void(*)(int,const char*,...);
static Logger logfn;
static void refresh(){
    static int prev=-1;
    int count=0;
    for(QWidget* widget:QApplication::allWidgets()){
        if(!widget->inherits("QCefWidget"))continue;
        bool dock=false;
        for(auto p=widget->parentWidget();p;p=p->parentWidget())
            if(qobject_cast<QDockWidget*>(p)){dock=true;break;}
        if(!dock)continue;
        ++count;
        if(!widget->isVisible() && enabled)continue;
        static_cast<QCefWidget*>(widget)->executeJavaScript(enabled?hide:restore);
    }
    if(prev!=count && logfn)logfn(300,"[CleanChat] Qt browser docks: %d; enabled=%d",count,int(enabled));
    prev=count;
}
#define API extern "C" __declspec(dllexport)
API unsigned int obs_module_ver(){return 33u<<24;}
API void obs_module_set_pointer(void*){}
API const char* obs_module_name(){return "TheZenyx Clean Chat";}
API const char* obs_module_description(){return "Hides Twitch leaderboard carousels in OBS browser docks.";}
API const char* obs_module_author(){return "TheZenyx";}
API bool obs_module_load(){
    auto h=GetModuleHandleW(L"obs-frontend-api.dll");
    auto menu=(void*(*)(const char*))GetProcAddress(h,"obs_frontend_add_tools_menu_qaction");
    logfn=(Logger)GetProcAddress(GetModuleHandleW(L"obs.dll"),"blog");
    if(!menu||!qApp)return false;
    enabled=settings().value("HideRanks",true).toBool();
    toggle=static_cast<QAction*>(menu("TheZenyx • Ukryj rankingi czatu Twitch"));
    if(!toggle)return false;
    toggle->setCheckable(true);toggle->setChecked(enabled);
    timer=new QTimer(toggle);timer->setInterval(1600);
    QObject::connect(timer,&QTimer::timeout,timer,[]{if(enabled)refresh();});
    QObject::connect(toggle,&QAction::toggled,timer,[](bool on){enabled=on;settings().setValue("HideRanks",on);refresh();});
    timer->start();
    return true;
}
API void obs_module_unload(){
    if(timer){timer->stop();delete timer.data();}
    if(toggle)toggle->setEnabled(false);
}

