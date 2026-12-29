@echo off
setlocal
set "ZEN_SRC=%~dp0bin\64bit\zenyx-clean-chat.dll"
powershell.exe -NoProfile -Command "$ErrorActionPreference='Stop'; if(Get-Process obs64 -ErrorAction SilentlyContinue){throw 'Zamknij OBS przed usunieciem wtyczki.'}; $target=Join-Path $env:ProgramData 'obs-studio\plugins\zenyx-clean-chat\bin\64bit\zenyx-clean-chat.dll'; if(Test-Path -LiteralPath $target){if((Get-FileHash -LiteralPath $target).Hash -ne (Get-FileHash -LiteralPath $env:ZEN_SRC).Hash){throw 'Zainstalowano inna wersje. Plik pozostawiono na miejscu.'}; Remove-Item -LiteralPath $target}; Write-Host 'Wtyczka usunieta. Mozesz uruchomic OBS.'"
if errorlevel 1 echo Nie udalo sie usunac wtyczki.
pause
