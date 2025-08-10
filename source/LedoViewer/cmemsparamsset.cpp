// cmemsparamsset.cpp : 实现文件
//

#include "stdafx.h"
#include "LedoViewer.h"
#include "cmemsparamsset.h"
#include "afxdialogex.h"


// cmemsparamsset 对话框

IMPLEMENT_DYNAMIC(cmemsparamsset, CDialogEx)

cmemsparamsset::cmemsparamsset(CWnd* pParent /*=NULL*/)
	: CDialogEx(cmemsparamsset::IDD, pParent)
{

}

cmemsparamsset::~cmemsparamsset()
{
}

void cmemsparamsset::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_COMBO_comm_name, m_cbName);
    DDX_Control(pDX, IDC_EDIT_bps, m_edBPS);
    DDX_Control(pDX, IDC_MFCEDITBROWSE_storage_path, m_edtbrsw_StoragePath);
}


BEGIN_MESSAGE_MAP(cmemsparamsset, CDialogEx)
    ON_BN_CLICKED(IDOK, &cmemsparamsset::OnBnClickedOk)
    ON_BN_CLICKED(IDCANCEL, &cmemsparamsset::OnBnClickedCancel)
END_MESSAGE_MAP()


// cmemsparamsset 消息处理程序

BOOL cmemsparamsset::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    char* name[] = {"COM1", "COM2", "COM3", "COM4", "COM5", "COM6", "COM7", "COM8", "COM9"};

    int i = 0;
    for (i = 0; i < sizeof(name)/sizeof(name[0]); ++i)
    {
        m_cbName.InsertString(i, CString(name[i]));
    }

    m_cbName.SetCurSel(0);
    for (i = 0; i < sizeof(name)/sizeof(name[0]); ++i)
    {
        if (std::string(name[i]) == m_commparams.Getcom())
        {
            m_cbName.SetCurSel(i);
            break;
        }
    }

    CString strBPS;
    strBPS.Format(_T("%u"), m_commparams.Getbps());
    m_edBPS.SetWindowText(strBPS);

    CString strPath = CString(m_commparams.Getdiskpath().c_str());
    m_edtbrsw_StoragePath.SetWindowText(strPath);

    m_edtbrsw_StoragePath.EnableWindow(FALSE);
    return TRUE;
}

void cmemsparamsset::OnBnClickedOk()
{
    CString strName;
    m_cbName.GetWindowText(strName);

    char* name[] = {"COM1", "COM2", "COM3", "COM4", "COM5", "COM6", "COM7", "COM8", "COM9"};

    int i = 0;
    for (i = 0; i < sizeof(name)/sizeof(name[0]); ++i)
    {
        if (strName == CString(name[i]))
        {
            m_commparams.Setcom(std::string(name[i]));
            break;
        }
    }

    CString strBPS;
    m_edBPS.GetWindowText(strBPS);
    m_commparams.Setbps(atoi(GetString_t(strBPS).c_str()));

    CString strStoragePath;
    m_edtbrsw_StoragePath.GetWindowText(strStoragePath);
    std::string strPath = GetString_t(strStoragePath);
    m_commparams.Setdiskpath(strPath);
    
    CDialogEx::OnOK();
}


void cmemsparamsset::OnBnClickedCancel()
{
    // TODO: 在此添加控件通知处理程序代码
    CDialogEx::OnCancel();
}
