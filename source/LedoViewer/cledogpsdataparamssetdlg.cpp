// cledogpsdataparamssetdlg.cpp : ʵ���ļ�
//

#include "stdafx.h"
#include "LedoViewer.h"
#include "cledogpsdataparamssetdlg.h"
#include "afxdialogex.h"


// cledogpsdataparamssetdlg �Ի���

IMPLEMENT_DYNAMIC(cledogpsdataparamssetdlg, CDialogEx)

cledogpsdataparamssetdlg::cledogpsdataparamssetdlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(cledogpsdataparamssetdlg::IDD, pParent)
{

}

cledogpsdataparamssetdlg::~cledogpsdataparamssetdlg()
{
}

void cledogpsdataparamssetdlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);

    /*注意:需要自定义建立控件与资源之间的映射关系 */
    DDX_Control(pDX, IDC_COMBO_comm_name, m_cbName);
    DDX_Control(pDX, IDC_EDIT_bps, m_edBPS);
    DDX_Control(pDX, IDC_EDIT_byte, m_edBYTE);
    DDX_Control(pDX, IDC_EDIT_timeout, m_edTIMEOUT);
    DDX_Control(pDX, IDC_EDIT_overlap, m_edOVERLAP);
    DDX_Control(pDX, IDC_EDIT_h, m_edH);
    DDX_Control(pDX, IDC_MFCEDITBROWSE_storage_path, m_edtbrsw_StoragePath);
}


BEGIN_MESSAGE_MAP(cledogpsdataparamssetdlg, CDialogEx)
	ON_BN_CLICKED(IDCANCEL, &cledogpsdataparamssetdlg::OnBnClickedCancel)
	ON_BN_CLICKED(IDOK, &cledogpsdataparamssetdlg::OnBnClickedOk)
END_MESSAGE_MAP()


// cledogpsdataparamssetdlg ��Ϣ��������
//对话框初始化,避免窗口未创建时资源不可访问
BOOL cledogpsdataparamssetdlg::OnInitDialog()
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

    CString strBYTE;
    strBYTE.Format(_T("%u"), m_commparams.Getbyte_size());
    m_edBYTE.SetWindowText(strBYTE);

    CString strTIMEOUT;
    strTIMEOUT.Format(_T("%u"), m_commparams.Gettimeout());
    m_edTIMEOUT.SetWindowText(strTIMEOUT);

    CString strOVERLAP;
    strOVERLAP.Format(_T("%.2f"), m_commparams.Getoverlap());
    m_edOVERLAP.SetWindowText(strOVERLAP);

    CString strH;
    strH.Format(_T("%.2f"), m_commparams.Geth());
    m_edH.SetWindowText(strH);

    CString strPath = CString(m_commparams.Getpath().c_str());
    m_edtbrsw_StoragePath.SetWindowText(strPath);

    m_edtbrsw_StoragePath.EnableWindow(FALSE);
    return TRUE;
}

void cledogpsdataparamssetdlg::OnBnClickedCancel()
{
    CDialogEx::OnCancel();
}


void cledogpsdataparamssetdlg::OnBnClickedOk()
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

    CString strBYTE;
    m_edBYTE.GetWindowText(strBYTE);
    m_commparams.Setbyte_size(atoi(GetString_t(strBYTE).c_str()));

    CString strTIMEOUT;
    m_edTIMEOUT.GetWindowText(strTIMEOUT);
    m_commparams.Settimeout(atoi(GetString_t(strTIMEOUT).c_str()));

    CString strOVERLAP;
    m_edOVERLAP.GetWindowText(strOVERLAP);
    m_commparams.Setoverlap(atof(GetString_t(strOVERLAP).c_str()));

    CString strH;
    m_edH.GetWindowText(strH);
    m_commparams.Seth(atof(GetString_t(strH).c_str()));

    CString strStoragePath;
    m_edtbrsw_StoragePath.GetWindowText(strStoragePath);
    std::string strPath = GetString_t(strStoragePath);
    m_commparams.Setpath(strPath);

    //XTODO:合法性检查

    CDialogEx::OnOK();
}
