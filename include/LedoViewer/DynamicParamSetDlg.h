#pragma once
#include "afxwin.h"
#include "DynamicParamRoadInfoSetDlg.h"
#include "ResetStartPileDlg.h"


// CDynamicParamSetDlg 对话框

class CDynamicParamSetDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CDynamicParamSetDlg)

public:
	CDynamicParamSetDlg(CWnd* pParent = NULL);   // 标准构造函数
	CDynamicParamSetDlg(int ParamLoadType, int ParamLoadStyle, int ParamTechLevel, CWnd* pParent = NULL);
	virtual ~CDynamicParamSetDlg();

// 对话框数据
	enum { IDD = IDD_DIALOG_DYNAMIC_PARAM_SET_DLG };

public:
    virtual BOOL OnInitDialog();
    int ResetStartPile();
    int ResetRoadInfo();

    int GetParamLoadStyle(){return m_ParamLoadStyle;}
    int GetParamTechLevel(){return m_ParamTechLevel;}
    int GetResult(){return m_result;}
    
public:
    int m_ParamLoadType;
    int m_ParamLoadStyle;
    int m_ParamTechLevel;
    int m_result;
    
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	CComboBox m_comboParamType;
};
