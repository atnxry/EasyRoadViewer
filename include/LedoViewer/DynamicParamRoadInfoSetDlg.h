#pragma once
#include "afxwin.h"
#include "ledo_preparams.h"


// DynamicParamRoadInfoSetDlg 对话框

class DynamicParamRoadInfoSetDlg : public CDialogEx
{
	DECLARE_DYNAMIC(DynamicParamRoadInfoSetDlg)

public:
	DynamicParamRoadInfoSetDlg(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~DynamicParamRoadInfoSetDlg();
    DynamicParamRoadInfoSetDlg(int ParamLoadType, int ParamLoadStyle, int ParamTechLevel, CWnd* pParent = NULL);
    virtual BOOL OnInitDialog();

public:
    int GetParamLoadStyle(){return m_ParamLoadStyle;}
    int GetParamTechLevel(){return m_ParamTechLevel;}
    int GetResult(){return m_result;}
    
public:
    int m_ParamLoadType;
    int m_ParamLoadStyle;
    int m_ParamTechLevel;
    int m_result;
    
    
// 对话框数据
	enum { IDD = IDD_DIALOG_DYNAMIC_PARAM_RoadInfo_SET_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	CComboBox m_comboParamLoadStyle;
    CComboBox m_comboParamTechLevel;
	afx_msg void OnCbnSelchangeComboParamLoadstyleType();
};
