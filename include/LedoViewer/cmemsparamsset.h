#pragma once
#include "afxwin.h"
#include "afxeditbrowsectrl.h"
#include "console_data.h"

// cmemsparamsset 对话框

class cmemsparamsset : public CDialogEx
{
	DECLARE_DYNAMIC(cmemsparamsset)

public:
	cmemsparamsset(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~cmemsparamsset();

// 对话框数据
	enum { IDD = IDD_DIALOG_MEMS_SETTING };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

public:
    cledocommparams m_commparams;
    cledocommparams& GetCommParams(){return m_commparams;}
    void SetCommParams(cledocommparams& comparams){m_commparams = comparams;}
    
public:
    virtual BOOL OnInitDialog();

public:
    
	DECLARE_MESSAGE_MAP()
public:
    CComboBox m_cbName;
    CEdit m_edBPS;
    CMFCEditBrowseCtrl m_edtbrsw_StoragePath;
    afx_msg void OnBnClickedOk();
    afx_msg void OnBnClickedCancel();
};
