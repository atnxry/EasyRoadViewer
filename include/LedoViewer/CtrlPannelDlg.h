#pragma once
#include "ledo_config.h"
#include "console_data.h"
#include "MainFrm.h"
#include "afxwin.h"
#include "DynamicParamSetDlg.h"

// CCtrlPannelDlg 对话框

class CCtrlPannelDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CCtrlPannelDlg)

public:
	CCtrlPannelDlg(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CCtrlPannelDlg();

// 对话框数据
	enum { IDD = IDD_DIALOG_CTRL_PANNEL };

public:
    cledocommparams m_memsdata_config;
    curvecommparamsconfigmgr m_memsdata_configmgr;
    unsigned char m_memsdata_scratching;
    
    cledocommparams m_laserdata_config;
    curvecommparamsconfigmgr m_laserdata_configmgr;
    unsigned char m_laserdata_scratching;
    bool m_opened;
    int m_setopr_type;
    
public:
    void OpenCameraAll();
    int InitMemsdataConfig();
    int InitLaserdataConfig();
    void destory();
    bool IsOpened(){return m_opened;}
    void UpdateConfig();
    void ReloadConfig();
    int ResetDynamicParam();
    void strike(void);
    
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
    afx_msg void OnBnClickedButtonStart();
    afx_msg void OnBnClickedButtonStop();
    afx_msg void OnBnClickedButtonSetCheckParam();
    afx_msg void OnBnClickedButtonSetCamaraParam();
    afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
    CButton m_btnStart;
    CButton m_btnStop;
    CButton m_btnSetCameraParam;
    CButton m_btnSetCheckParam;
    afx_msg void OnPaint();
};

extern CCtrlPannelDlg* pclsCtrlPannelDlgPtr;

