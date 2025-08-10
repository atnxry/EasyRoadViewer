// CameraListSelectDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "LedoViewer.h"
#include "CameraListSelectDlg.h"
#include "afxdialogex.h"
#include "cledocamerapylonparamssetdlg.h"
#include "LedoViewerDoc.h"


// CCameraListSelectDlg 对话框

IMPLEMENT_DYNAMIC(CCameraListSelectDlg, CDialogEx)

CCameraListSelectDlg::CCameraListSelectDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CCameraListSelectDlg::IDD, pParent)
{
    
}

CCameraListSelectDlg::~CCameraListSelectDlg()
{
}

BOOL CCameraListSelectDlg::OnInitDialog()
{
    int i = 0;
    std::vector<cledoCamera>& cameralist = camera_mgr.GetCameraList();
    
    CDialogEx::OnInitDialog();

    for (std::vector<cledoCamera>::iterator it = cameralist.begin();
        it != cameralist.end(); it++)
    {
        m_lstCameraSelect.InsertString(i, CString(it->GetFriendlyName().c_str()));
        i++;
    }

    if (i > 0)
    {
        m_lstCameraSelect.SetCurSel(0);
    }
    
    return TRUE;
}

void CCameraListSelectDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_COMBO_CAMERA_LIST, m_lstCameraSelect);
}


BEGIN_MESSAGE_MAP(CCameraListSelectDlg, CDialogEx)
    ON_BN_CLICKED(IDOK, &CCameraListSelectDlg::OnBnClickedOk)
    ON_BN_CLICKED(IDCANCEL, &CCameraListSelectDlg::OnBnClickedCancel)
END_MESSAGE_MAP()


// CCameraListSelectDlg 消息处理程序


void CCameraListSelectDlg::OnBnClickedOk()
{
    CString cstrcameraName;
    m_lstCameraSelect.GetLBText(m_lstCameraSelect.GetCurSel(), cstrcameraName);

    api_log_MsgDebug("CCameraListSelectDlg::OnBnClickedOk(), cameraName:%s", GetString_t(cstrcameraName).c_str());

    std::string cameraName = std::string(GetString_t(cstrcameraName).c_str());
    cledoCamera camera;
    int status = camera_mgr.GetCamera(cameraName, camera);
    
    /*if (LEDO_ESUCCESS != status)
    {
        api_log_MsgInfo("CCameraListSelectDlg::OnBnClickedOk:status:%d", status);
        return;
    }*/

    extern CLedoViewerDoc* pclsLedoViewerDocPylonPtr;
    extern CLedoViewerDoc* pclsLedoViewerDocHykonPtr;

    api_log_MsgDebug("pclsLedoViewerDocPylonPtr : %p", pclsLedoViewerDocPylonPtr);
    api_log_MsgDebug("pclsLedoViewerDocHykonPtr : %p", pclsLedoViewerDocHykonPtr);
    api_log_MsgDebug("CameraKind                : %d", camera.GetCameraKind());
    
    if (Camera_vendor_hykon == camera.GetCameraKind())
    {
        if (pclsLedoViewerDocHykonPtr)
        {
            pclsLedoViewerDocHykonPtr->OnHandleCameraPylonParamSetNotifyHykon(cameraName);
        }
    }
    else
    {
        if (pclsLedoViewerDocPylonPtr)
        {
            pclsLedoViewerDocPylonPtr->OnHandleCameraPylonParamSetNotifyPylon(cameraName);
        }
    }
    
    CDialogEx::OnOK();
}


void CCameraListSelectDlg::OnBnClickedCancel()
{
    CDialogEx::OnCancel();
}
