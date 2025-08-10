#pragma once
#include "afxwin.h"


// CCameraListSelectDlg 对话框

class CCameraListSelectDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CCameraListSelectDlg)

public:
	CCameraListSelectDlg(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CCameraListSelectDlg();

// 对话框数据
	enum { IDD = IDD_DIALOG_CAMERA_SELECT };

public:
    virtual BOOL OnInitDialog();
    
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
    CComboBox m_lstCameraSelect;
    afx_msg void OnBnClickedOk();
    afx_msg void OnBnClickedCancel();
};
