#pragma once

#include "ledo_preparams.h"
#include "afxwin.h"
#include <vector>
#include "MFC.h"

// CCameraPreConfigDlg ~{6T;0?r~}
#define LEDO_PREPARAMS_CONFIG_XML_FILE ("./preparams.xml")

class CCameraPreConfigDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CCameraPreConfigDlg)

public:
	CCameraPreConfigDlg(CWnd* pParent = NULL);   // ~{1jW<99Tl:/J}~}
	virtual ~CCameraPreConfigDlg();

public:
    CCameraPreConfigDlg(std::vector<std::string>& cemeranames, CWnd* pParent = NULL);
        
// ~{6T;0?rJ}>]~}
	enum { IDD = IDD_DIALOG_LOAD_CHECK_CONFIG };

public:
    int SetCameraNameVector(std::vector<std::string>& strCameraNameVec);
    int LoadConfig(std::string& file);
    
public:
    cledopreparams* m_preparams;
    int m_preparams_nr;
    std::vector<std::string> m_strCameraNameVec;
    
public:
    CEdit m_edt_ManagerUnitName;//养管单位
    CEdit m_edt_CheckUnitName;//检测单位
    CEdit m_edt_CheckerName;//检测人员
    CEdit m_edt_DriverName;//驾驶人员

    CEdit m_edt_LoadCode;//道路编码
    CEdit m_edt_LoadLineName;//路线名称
    CEdit m_edt_StartPoint;//起点名称
    CEdit m_edt_EndPoint;//终点名称
    CComboBox m_combo_LoadType;//道路类型
    CComboBox m_combo_LoadStyle;//路面类型
    CComboBox m_combo_CheckDirection;//检测方向
    CComboBox m_combo_TechLevel;//技术等级
    CEdit m_edt_StartPile;//起点桩号
    CEdit m_edt_EndPile;//终点桩号
    int m_LaneX;//行驶车道
    
    CComboBox m_combo_chkLanex;//检测车道1-4
    //CMFCEditBrowseCtrl m_brsw_ConfigPath;//配置文件存储路径
    cledoCMFCEditBrowseCtrl m_brsw_ConfigPath;//配置文件存储路径
    
public:
    int m_curSelchkLanex;

public:
    CListCtrl m_lstctl_chkLanex;
public:
    virtual BOOL OnInitDialog();
    
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV ~{V'3V~}
    
	DECLARE_MESSAGE_MAP()
public:
    afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
    afx_msg void OnBnClickedRadioLane1();
	afx_msg void OnCbnSelchangeComboLoadtype();
    afx_msg void OnCbnSelchangeCombochklanex();
	afx_msg void OnNMClickListchklanex(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMDblclkListchklanex(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnEnChangeMfceditbrowseConfigpath();
	afx_msg void OnNMThemeChangedMfceditbrowseConfigpath(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnEnUpdateMfceditbrowseConfigpath();
};
