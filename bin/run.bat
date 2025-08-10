@set WORKDIR=%~dp0
@set LIBPATH=%WORKDIR%\..\lib
@set PATH=%LIBPATH%;%LIBPATH%\opencv;%LIBPATH%\pylon;%LIBPATH%\hykon;%PATH%;
@cd /d %WORKDIR%
@LedoViewer.exe
