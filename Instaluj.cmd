@echo off
setlocal
set "ZEN_SRC=%~dp0bin\64bit\zenyx-clean-chat.dll"
powershell.exe -NoProfile -Command "$ErrorActionPreference='Stop'; if(Get-Process obs64 -ErrorAction SilentlyContinue){throw 'Zamknij OBS przed instalacja.'}; $v=Get-Item (Join-Path $env:ProgramFiles 'obs-studio\bin\64bit\obs64.exe'); if($v.VersionInfo.FileMajorPart -ne 33){throw 'Wymagany OBS 33 x64.'}; $root=Join-Path $env:ProgramData 'obs-studio\plugins\zenyx-clean-chat'; $target=Join-Path $root 'bin\64bit\zenyx-clean-chat.dll'; $hash=(Get-FileHash -LiteralPath $env:ZEN_SRC).Hash; if((Test-Path -LiteralPath $target) -and (Get-FileHash -LiteralPath $target).Hash -ne $hash){throw 'W folderze jest inna wersja wtyczki. Zachowaj kopie przed zmiana.'}; [void][IO.Directory]::CreateDirectory((Split-Path -Parent $target)); [void][IO.Directory]::CreateDirectory((Join-Path $root 'data')); Copy-Item -LiteralPath $env:ZEN_SRC -Destination $target -Force; if((Get-FileHash -LiteralPath $target).Hash -ne $hash){throw 'Blad kopiowania'}; Write-Host 'Gotowe. Uruchom OBS. Przelacznik znajdziesz w menu Tools / Narzedzia.'"
if errorlevel 1 echo Instalacja nie powiodla sie. Sprawdz instrukcje.
pause
