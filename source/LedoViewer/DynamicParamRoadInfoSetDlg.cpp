// DynamicParamRoadInfoSetDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "LedoViewer.h"
#include "DynamicParamRoadInfoSetDlg.h"
#include "afxdialogex.h"
#include "syncmgr.h"

// DynamicParamRoadInfoSetDlg 对话框

IMPLEMENT_DYNAMIC(DynamicParamRoadInfoSetDlg, CDialogEx)

DynamicParamRoadInfoSetDlg::DynamicParamRoadInfoSetDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(DynamicParamRoadInfoSetDlg::IDD, pParent)
{
    m_result = 0;
}

DynamicParamRoadInfoSetDlg::DynamicParamRoadInfoSetDlg(int ParamLoadType,
    int ParamLoadStyle, int ParamTechLevel, CWnd* pParent) : CDialogEx(DynamicParamRoadInfoSetDlg::IDD, pParent)
{
    m_ParamLoadType = ParamLoadType;
    m_ParamLoadStyle = ParamLoadStyle;
    m_ParamTechLevel = ParamTechLevel;
    m_result = 0;
}

BOOL DynamicParamRoadInfoSetDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    const char* LoadStyle_Tips[] = LEDO_PreConfig_LoadStyle_Tips();
    const char* TechLevel_Tips[] = LEDO_PreConfig_Load1_TechLevel_Tips();
    const char* TechLeve2_Tips[] = LEDO_PreConfig_Load2_TechLevel_Tips();

    int i = 0;
    
    //璺潰绫诲瀷
    for (i = 0; i < sizeof(LoadStyle_Tips)/sizeof(LoadStyle_Tips[0]); ++i)
    {
        m_comboParamLoadStyle.InsertString(i, CString(LoadStyle_Tips[i]));
    }

    m_comboParamLoadStyle.SetCurSel(m_ParamLoadStyle);
    
    for (i = 0; i < sizeof(TechLevel_Tips)/sizeof(TechLevel_Tips[0]); ++i)
    {
        m_comboParamTechLevel.InsertString(i, CString(TechLevel_Tips[i]));
    }

    m_comboParamTechLevel.ResetContent();
    if (LEDO_LOAD_TYPE_ROAD == m_ParamLoadType)
    {
        for (i = 0; i < sizeof(TechLevel_Tips)/sizeof(TechLevel_Tips[0]); ++i)
        {
            m_comboParamTechLevel.InsertString(i, CString(TechLevel_Tips[i]));
        }

        int techlevel = m_ParamTechLevel;
        if (LEDO_egt_lt(techlevel, 0, LEDO_dim(TechLevel_Tips)))
        {
             m_comboParamTechLevel.SetCurSel(techlevel);
        }
    }

    if (LEDO_LOAD_TYPE_CITY == m_ParamLoadType)
    {
        for (i = 0; i < sizeof(TechLeve2_Tips)/sizeof(TechLeve2_Tips[0]); ++i)
        {
            m_comboParamTechLevel.InsertString(i, CString(TechLeve2_Tips[i]));
        }

        int techlevel = m_ParamTechLevel;
        if (LEDO_egt_lt(techlevel, 0, LEDO_dim(TechLeve2_Tips)))
        {
             m_comboParamTechLevel.SetCurSel(techlevel);
        }
    }
    
    return TRUE;
}

void DynamicParamRoadInfoSetDlg::OnCbnSelchangeComboParamLoadstyleType()
{
    
}


DynamicParamRoadInfoSetDlg::~DynamicParamRoadInfoSetDlg()
{
}

void DynamicParamRoadInfoSetDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_PARAM_LoadStyle_TYPE, m_comboParamLoadStyle);
    DDX_Control(pDX, IDC_COMBO_PARAM_TechLevel_TYPE, m_comboParamTechLevel);
}


BEGIN_MESSAGE_MAP(DynamicParamRoadInfoSetDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &DynamicParamRoadInfoSetDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &DynamicParamRoadInfoSetDlg::OnBnClickedCancel)
	ON_CBN_SELCHANGE(IDC_COMBO_PARAM_LoadStyle_TYPE, &DynamicParamRoadInfoSetDlg::OnCbnSelchangeComboParamLoadstyleType)
END_MESSAGE_MAP()


// DynamicParamRoadInfoSetDlg 消息处理程序

void DynamicParamRoadInfoSetDlg::OnBnClickedOk()
{
    int i = 0;
    int ParamTechLevel = m_comboParamTechLevel.GetCurSel();
    int ParamLoadStyle = m_comboParamLoadStyle.GetCurSel();

    if ((ParamTechLevel != m_ParamTechLevel) || (ParamLoadStyle != m_ParamLoadStyle))
    {
        m_result = 1;
    }
    
    m_ParamTechLevel = ParamTechLevel;
    m_ParamLoadStyle = ParamLoadStyle;
    
	// TODO: 在此添加控件通知处理程序代码
	CDialogEx::OnOK();
}


void DynamicParamRoadInfoSetDlg::OnBnClickedCancel()
{
	// TODO: 在此添加控件通知处理程序代码
	CDialogEx::OnCancel();
}
