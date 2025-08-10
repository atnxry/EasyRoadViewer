
// LedoViewer.h : LedoViewer ~{S&SC3LPr5DVwM7ND<~~}
//
#pragma once

#ifndef __AFXWIN_H__
	#error "~{TZ0|:,4KND<~V.G00|:,!0~}stdafx.h~{!1RTIz3I~} PCH ~{ND<~~}"
#endif

#include "resource.h"       // ~{Vw7{:E~}
#include "ledo_camera_mgr.h"
#include "ledo_pylon.h"
#include "ledo_ui_def.h"
#include "console_data.h"

// CLedoViewerApp:
// ~{SP9X4K@`5DJ5OV#,Gk2NTD~} LedoViewer.cpp
//

class CLedoViewerApp : public CWinAppEx
{
///////////////////////////////////////////////////////////////////////////////////////
//~{SC;'WT6(Re~}
public:
    int InitCameraMgr();
    int OnHandleEventNotifyCameraOperation(cledoCamera& camera);
    int CheckDocumentOpened(std::string& strFileName);

    int ManualChangeCameraParameters(cledoCamera& camera);
    int ManualChangeCameraParametersInner(cledoCamera& camera);

public:
    int CheckCurveMemsOpened(std::string& strFileName);
    int CheckCurveLaserOpened(std::string& strFileName);
    int CheckCurveLaserMemsOpened(std::string& strFileName);
    int CheckCtrlOpened(std::string& strFileName);
    
public:
    //cledoCameraMgr m_cameraMgr;
///////////////////////////////////////////////////////////////////////////////////////
    ULONG_PTR m_gdiplusToken;
    
public:
	CLedoViewerApp();
    int OpenCtrlWindow(std::string& wndname);
    int OpenCtrlWindow();
    int OpenCurveMemsWindow(std::string& wndname);
    int OpenCurveMemsWindow();
    int OpenCurveLaserWindow(std::string& wndname);
    int OpenCurveLaserWindow();
    int OpenCurveLaserMemsWindow(std::string& wndname);
    int OpenCurveLaserMemsWindow();
    
public:
    int OnNotifyCameraOpenRoutine(cledoCamera& camera);
    int OnNotifyCameraCloseRoutine(cledoCamera& camera);
    int OnNotifyCameraGraboneRoutine(cledoCamera& camera);
    int OnNotifyCameraGrabbingRoutine(cledoCamera& camera);
    int OnNotifyCameraStopRoutine(cledoCamera& camera);
    int OnNotifyCameraSetRoutine(cledoCamera& camera);
    int OnNotifyCameraPreviewRoutine(cledoCamera& camera);
    
// ~{VXP4~}
public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

// ~{J5OV~}
	UINT  m_nAppLook;
	BOOL  m_bHiColorIcons;

	virtual void PreLoadState();
	virtual void LoadCustomState();
	virtual void SaveCustomState();

	afx_msg void OnAppAbout();
    /////////////////////////////////////////////////////////////////////////////////////////////
    afx_msg void OnFileNew();
    /////////////////////////////////////////////////////////////////////////////////////////////
	DECLARE_MESSAGE_MAP()
	afx_msg void OnAppExit();
	afx_msg void OnCheckLoadPreparams();
};

extern CLedoViewerApp theApp;
