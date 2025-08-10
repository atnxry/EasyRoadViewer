// cledocameractlparamssetdlg.cpp : 实现文件
//

#include "stdafx.h"
#include "LedoViewer.h"
#include "cledocameractlparamssetdlg.h"
#include "afxdialogex.h"


// cledocameractlparamssetdlg 对话框

IMPLEMENT_DYNAMIC(cledocameractlparamssetdlg, CDialogEx)

cledocameractlparamssetdlg::cledocameractlparamssetdlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(cledocameractlparamssetdlg::IDD, pParent)
{

}

cledocameractlparamssetdlg::~cledocameractlparamssetdlg()
{
}

void cledocameractlparamssetdlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

    /*娉ㄦ剰:闇�瑕佽嚜瀹氫箟寤虹珛鎺т欢涓庤祫婧愪箣闂寸殑鏄犲皠鍏崇郴 */
    DDX_Control(pDX, IDC_COMBO_CAMRACTL_COMM, m_cbName);
    DDX_Control(pDX, IDC_EDIT_CAMERACTL_BPS, m_edBPS);
}


BEGIN_MESSAGE_MAP(cledocameractlparamssetdlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &cledocameractlparamssetdlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &cledocameractlparamssetdlg::OnBnClickedCancel)
END_MESSAGE_MAP()


// cledocameractlparamssetdlg 消息处理程序
BOOL cledocameractlparamssetdlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    api_log_MsgDebug("cledocameractlparamssetdlg.com:%s", m_cameractlcommparams.Getcom().c_str());
    api_log_MsgDebug("cledocameractlparamssetdlg.bps:%u", m_cameractlcommparams.Getbps());
    
    char* name[] = {"COM1", "COM2", "COM3", "COM4", "COM5", "COM6", "COM7", "COM8", "COM9"};
    int i = 0;
    
    for (i = 0; i < sizeof(name)/sizeof(name[0]); ++i)
    {
        m_cbName.InsertString(i, CString(name[i]));
    }

    m_cbName.SetCurSel(0);
    for (i = 0; i < sizeof(name)/sizeof(name[0]); ++i)
    {
        if (std::string(name[i]) == m_cameractlcommparams.Getcom())
        {
            m_cbName.SetCurSel(i);
            break;
        }
    }
    
    CString strBPS;
    strBPS.Format(_T("%u"), m_cameractlcommparams.Getbps());
    m_edBPS.SetWindowText(strBPS);
    
    return TRUE;
}


void cledocameractlparamssetdlg::OnBnClickedOk()
{
    CString strName;
    m_cbName.GetWindowText(strName);

    char* name[] = {"COM1", "COM2", "COM3", "COM4", "COM5", "COM6", "COM7", "COM8", "COM9"};

    int i = 0;
    for (i = 0; i < sizeof(name)/sizeof(name[0]); ++i)
    {
        if (strName == CString(name[i]))
        {
            m_cameractlcommparams.Setcom(std::string(name[i]));
            break;
        }
    }
    
    CString strBPS;
    m_edBPS.GetWindowText(strBPS);
    m_cameractlcommparams.Setbps(atoi(GetString_t(strBPS).c_str()));

    CDialogEx::OnOK();
    return;
}

void cledocameractlparamssetdlg::OnBnClickedCancel()
{
    CDialogEx::OnCancel();
    return;
}

