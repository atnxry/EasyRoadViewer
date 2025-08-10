@rem z7指向本地安装的7z绝对文件路径
@set z7="C:\Program Files\7-Zip\7z.exe"
@set WORKDIR=%~dp0
@cd /d %WORKDIR%
@if exist LedoViewer (
  @rmdir /q /s LedoViewer
)

@if exist LedoViewer.zip (
  @del /q /s LedoViewer.zip
)

@mkdir LedoViewer
@cd /d LedoViewer
@mkdir bin
@copy /y ..\LedoViewer.exe bin\
@copy /y ..\sqlite3.exe bin\
@copy /y ..\run.bat bin\
@copy /y ..\readme.txt bin\
@copy /y ..\PylonFirmwareUpdater.exe bin\
@copy /y ..\ad.sql bin\

@svn export https://172.16.3.114/svn/LedoViewer/Branches/V1.0R00F01/code/lib lib --username yonghua
@svn export https://172.16.3.114/svn/LedoViewer/Branches/V1.0R00F01/code/cfg cfg --username yonghua
@svn export https://172.16.3.114/svn/LedoViewer/Branches/V1.0R00F01/code/tools tools --username yonghua

@%z7% a LedoViewer.zip *
@move /y LedoViewer.zip ..
@cd /d ..
@del /q /s LedoViewer
@rmdir /q /s LedoViewer

@echo.
@echo.
@echo -------------------------------- finish success --------------------------------
@pause