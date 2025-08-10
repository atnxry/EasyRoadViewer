
// MainFrm.h : CMainFrame 类的接口
//

#pragma once
#include "FileView.h"
#include "ClassView.h"
#include "OutputWnd.h"
#include "PropertiesWnd.h"
#include "ledo_ui_def.h"
#include "cledogpsdataparamssetdlg.h"
#include "ledo_config.h"
#include "ledo_gps.h"
#include "ledo_sys_monitor.h"
#include "ledo_camera_ctrl.h"

class CMainFrame : public CMDIFrameWndEx
{
	DECLARE_DYNAMIC(CMainFrame)
public:
	CMainFrame();

public:
    int GetOpenedViewNr();

// 特性
public:

// 操作
public:

// 重写
public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual BOOL LoadFrame(UINT nIDResource, DWORD dwDefaultStyle = WS_OVERLAPPEDWINDOW | FWS_ADDTOTITLE, CWnd* pParentWnd = NULL, CCreateContext* pContext = NULL);

// 实现
public:
	virtual ~CMainFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:  // 控件条嵌入成员
	CMFCMenuBar       m_wndMenuBar;
	CMFCToolBar       m_wndToolBar;
	CMFCStatusBar     m_wndStatusBar;
	CMFCToolBarImages m_UserImages;
#ifdef HAVE_CAMERA_LIST_VIEW
	CClassView        m_wndCameraListView;
#endif
	COutputWnd        m_wndOutput;
#ifdef HAVE_PROPERTY_WND
	CPropertiesWnd    m_wndProperties;
#endif

public:
    void OnAckUpdateActiveView(std::string& cameraFullName);
    
// 生成的消息映射函数
protected:
    afx_msg LRESULT OnClosePre(WPARAM wp, LPARAM lp);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnWindowManager();
	afx_msg void OnViewCustomize();
	afx_msg LRESULT OnToolbarCreateNew(WPARAM wp, LPARAM lp);
	afx_msg void OnApplicationLook(UINT id);
	afx_msg void OnUpdateApplicationLook(CCmdUI* pCmdUI);
	afx_msg void OnSettingChange(UINT uFlags, LPCTSTR lpszSection);

    afx_msg LRESULT OnHandleEventNotifyLayoutTile(WPARAM wp, LPARAM lp);
    afx_msg LRESULT OnHandleEventNotifyCameraRefresh(WPARAM wp, LPARAM lp);
    afx_msg LRESULT OnHandleEventNotifyCameraSelected(WPARAM wp, LPARAM lp);
    afx_msg LRESULT OnHandleEventNotifyCameraPylonParamtersChanged(WPARAM wp, LPARAM lp);
	DECLARE_MESSAGE_MAP()

	BOOL CreateDockingWindows();
	void SetDockingWindowIcons(BOOL bHiColorIcons);

public:
    afx_msg void OnGpsdatarecvparamsset();
    afx_msg void OnGpsdatarecvstart();
    afx_msg void OnGpsdatarecvstop();
    afx_msg void OnUpdateGpsdatarecvstart(CCmdUI *pCmdUI);
	afx_msg void OnUpdateGpsdatarecvstop(CCmdUI *pCmdUI);
    afx_msg void OnGpsdataoutputconsolectrl();
    afx_msg void OnUpdateGpsdataoutputconsolectrl(CCmdUI *pCmdUI);
    afx_msg void OnSysinfooutputconsolectrl();
    afx_msg void OnUpdateSysinfooutputconsolectrl(CCmdUI *pCmdUI);
    
public:
    cledogpsdatacommparams m_gpsdata_config;
    cledogpscommparamsconfigmgr m_gpsdata_configmgr;
    unsigned char m_gpsdata_scratching;

    cledocommparams m_memsdata_config;
    curvecommparamsconfigmgr m_memsdata_configmgr;
    unsigned char m_memsdata_scratching;

    cledocommparams m_laserdata_config;
    curvecommparamsconfigmgr m_laserdata_configmgr;
    unsigned char m_laserdata_scratching;
    
public:
    void Console(char* gpsdata);
    void Monitor();
    
public:
    int InitGpsdataConfig();
    int InitMemsdataConfig();
    int InitLaserdataConfig();
    
public:
	afx_msg void OnPushcameratail();
	afx_msg void OnUpdatePushcameratail(CCmdUI *pCmdUI);
	afx_msg void OnPollcameratail();
	afx_msg void OnUpdatePollcameratail(CCmdUI *pCmdUI);
	afx_msg void OnPushcameraall();
	afx_msg void OnUpdatePushcameraall(CCmdUI *pCmdUI);
	afx_msg void OnPollcameraall();
	afx_msg void OnUpdatePollcameraall(CCmdUI *pCmdUI);
	afx_msg void OnCameractlParamsSet();

public:
    void Result(const char* result);
    void StartMems(){OnMemsStart();}
    void StopMems(){OnMemsStop();}
    void StartLaser(){OnLaserStart();}
    void StopLaser(){OnLaserStop();}
    
public:
    cledocameractlcommparams m_cameractlcomparams;
	afx_msg void OnLogDebug();
	afx_msg void OnUpdateLogDebug(CCmdUI *pCmdUI);
	afx_msg void OnLogWarn();
	afx_msg void OnUpdateLogWarn(CCmdUI *pCmdUI);
	afx_msg void OnLogError();
	afx_msg void OnUpdateLogError(CCmdUI *pCmdUI);
	afx_msg void OnLogSystem();
	afx_msg void OnUpdateLogSystem(CCmdUI *pCmdUI);
	afx_msg void OnCameractlStatus();
	afx_msg void OnUpdateCameractlStatus(CCmdUI *pCmdUI);
    afx_msg void OnLayoutCascade();
    afx_msg void OnLayoutTile();
    afx_msg void OnMemsParamsSetting();
    afx_msg void OnMemsStart();
    afx_msg void OnMemsStop();
    afx_msg void OnUpdateMemsStart(CCmdUI *pCmdUI);
    afx_msg void OnUpdateMemsStop(CCmdUI *pCmdUI);
    afx_msg void OnLaserStart();
    afx_msg void OnLaserStop();
    afx_msg void OnUpdateLaserStart(CCmdUI *pCmdUI);
    afx_msg void OnUpdateLaserStop(CCmdUI *pCmdUI);
    afx_msg void OnLaserSet();
    virtual BOOL PreTranslateMessage(MSG* pMsg);
    afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
    afx_msg void OnMDIActivate(BOOL bActivate, CWnd* pActivateWnd, CWnd* pDeactivateWnd);
};


class cledogpsdataoutput2consolemgr
{
public:
    CMainFrame* m_mainframe_gpsdata;
    CMainFrame* m_mainframe_monitor;
public:
    cledogpsdataoutput2consolemgr(){m_mainframe_gpsdata = NULL;}
    ~cledogpsdataoutput2consolemgr(){m_mainframe_gpsdata = NULL;}
public:
    void Bind(CMainFrame* mainframe){m_mainframe_gpsdata = mainframe;}
    void Unbind(){m_mainframe_gpsdata = NULL;}
    void Console(char* gpsdata);
    int BindStatus(){return (NULL != m_mainframe_gpsdata)? 1 : 0;}
    
    void MonitorOn(CMainFrame* mainframe){m_mainframe_monitor = mainframe;}
    void MonitorOff(){m_mainframe_monitor = NULL;}
    void Monitor();
    int MonitorStatus(){return (NULL != m_mainframe_monitor)? 1 : 0;}
};

extern cledogpsdataoutput2consolemgr data_console;
extern CMainFrame* pclsMainFramePtr;
