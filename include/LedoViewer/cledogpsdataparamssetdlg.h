#pragma once
#include "ledo_gps.h"

// cledogpsdataparamssetdlg 对话框

class cledogpsdataparamssetdlg : public CDialogEx
{
	DECLARE_DYNAMIC(cledogpsdataparamssetdlg)

public:
	cledogpsdataparamssetdlg(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~cledogpsdataparamssetdlg();

// 对话框数据
	enum { IDD = IDD_DIALOG_GPS_SETTING };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()

public:
    cledogpsdatacommparams m_commparams;
    cledogpsdatacommparams& GetCommParams(){return m_commparams;}
    void SetCommParams(cledogpsdatacommparams& comparams){m_commparams = comparams;}
    
public:
    /* 闇�瑕佽嚜瀹氫箟鎺т欢鍙橀噺 */
    afx_msg void OnBnClickedOk();
    afx_msg void OnBnClickedCancel();
    CComboBox m_cbName;
    CEdit m_edBPS;
    CEdit m_edBYTE;
    CEdit m_edTIMEOUT;
    CEdit m_edOVERLAP;
    CEdit m_edH;
    CMFCEditBrowseCtrl m_edtbrsw_StoragePath;
    virtual BOOL OnInitDialog();
};
