#pragma once


// cledocameractlparamssetdlg 对话框
#include "ledo_camera_ctrl.h"

class cledocameractlparamssetdlg : public CDialogEx
{
	DECLARE_DYNAMIC(cledocameractlparamssetdlg)

public:
	cledocameractlparamssetdlg(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~cledocameractlparamssetdlg();

// 对话框数据
	enum { IDD = IDD_DIALOG_CAMRACTL_SETTING };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()

public:
    /* 闇�瑕佽嚜瀹氫箟鎺т欢鍙橀噺 */
    afx_msg void OnBnClickedOk();
    afx_msg void OnBnClickedCancel();
    CComboBox m_cbName;
    CEdit m_edBPS;
    virtual BOOL OnInitDialog();

public:
    cledocameractlcommparams m_cameractlcommparams;

public:
    cledocameractlcommparams& GetCommParams(){return m_cameractlcommparams;}
    void SetCommParams(cledocameractlcommparams& comparams){m_cameractlcommparams = comparams;}

};
