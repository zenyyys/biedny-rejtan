@echo off
call "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /std:c++20 /permissive- /Zc:__cplusplus /EHsc /utf-8 /MD /O2 /LD /I SDK\include /I SDK\include\QtCore /I SDK\include\QtWidgets /I SDK\include\QtGui CleanChat.cpp /link /LIBPATH:SDK\lib Qt6Widgets.lib Qt6Gui.lib Qt6Core.lib /OUT:zenyx-clean-chat.dll


