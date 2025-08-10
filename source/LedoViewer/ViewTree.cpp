
#include "stdafx.h"
#include "ViewTree.h"
#include "ledo_pylon.h"
#include "ledo_camera_mgr.h"
#include "ledo_ui_def.h"
#include <cstring>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CViewTree

CViewTree::CViewTree()
{
}

CViewTree::~CViewTree()
{
}

BEGIN_MESSAGE_MAP(CViewTree, CTreeCtrl)
    ON_NOTIFY_REFLECT(NM_CLICK, &CViewTree::OnNMClick)
    ON_NOTIFY_REFLECT(NM_RCLICK, &CViewTree::OnNMRClick)
    ON_NOTIFY_REFLECT(NM_DBLCLK, &CViewTree::OnNMDbClick)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CViewTree ÏûÏ¢´¦Àí³ÌÐò

BOOL CViewTree::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	BOOL bRes = CTreeCtrl::OnNotify(wParam, lParam, pResult);

	NMHDR* pNMHDR = (NMHDR*)lParam;
	ASSERT(pNMHDR != NULL);

	if (pNMHDR && pNMHDR->code == TTN_SHOW && GetToolTips() != NULL)
	{
		GetToolTips()->SetWindowPos(&wndTop, -1, -1, -1, -1, SWP_NOMOVE | SWP_NOACTIVATE | SWP_NOSIZE);
	}

	return bRes;
}

void CViewTree::OnNMClick(NMHDR *pNMHDR, LRESULT *pResult)
{
	// TODO: ï¿½Ú´ï¿½ï¿½ï¿½Ó¿Ø¼ï¿½Í¨Öªï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½
	CPoint point;
	GetCursorPos(&point);
	ScreenToClient(&point);
	UINT uFlags;
	HTREEITEM hTreeItem = HitTest(point,&uFlags);
	CString itemText = GetItemText(hTreeItem);
#ifdef HAVE_FULL_NAME
    std::string strCameraFullName = GetString_t(itemText);
    if (std::string("") == strCameraFullName
        || std::string(CAMERA_LIST) == strCameraFullName
        || std::string(ACCQUISITION_LIST) == strCameraFullName
        || std::string(AKF392_RS232_68) == strCameraFullName
        || std::string(ACR_LDS220) == strCameraFullName)
    {
        return;
    }
#else
    std::string friendlyName = GetString_t(itemText);
    if (std::string("") == friendlyName
        || std::string(CAMERA_LIST) == friendlyName
        || std::string(ACCQUISITION_LIST) == friendlyName
        || std::string(AKF392_RS232_68) == friendlyName
        || std::string(ACR_LDS220) == friendlyName)
    {
        return;
    }
    std::string strCameraFullName = camera_mgr.GetCameraFullNamebyFriendlyName(friendlyName);
#endif
	HTREEITEM hTreeItemParent = GetParentItem(hTreeItem);
	if (hTreeItemParent)
	{
		//ï¿½ï¿½ï¿½ï¿½Ò»ï¿½ï¿½ï¿½ï¿½Ï¢ï¿½ï¿½È¡ï¿½ï¿½ï¿½ï¿½
		std::string * pCameraFullName = new std::string(strCameraFullName.c_str()); 
		CWnd* pWnd = AfxGetApp()->GetMainWnd();
		if (pWnd && pCameraFullName)
		{
			pWnd->SendMessage(LEDO_EVENT_notify_camera_selected, (WPARAM)pCameraFullName, (LPARAM)0);
		}
	}

	*pResult = 0;
}

void CViewTree::OnNMDbClick(NMHDR *pNMHDR, LRESULT *pResult)
{
    //api_log_MsgInfo("OnNMDbClick");
    return;
}

void CViewTree::OnNMRClick(NMHDR *pNMHDR, LRESULT *pResult)
{
	// TODO: ï¿½Ú´ï¿½ï¿½ï¿½Ó¿Ø¼ï¿½Í¨Öªï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½
	CPoint point;
	GetCursorPos(&point);
	ScreenToClient(&point);
	UINT uFlags;
	HTREEITEM hTreeItem = HitTest(point,&uFlags);
	CString itemText = GetItemText(hTreeItem);
#ifdef HAVE_FULL_NAME
    std::string strCameraFullName = GetString_t(itemText);
    if (std::string("") == strCameraFullName
        || std::string(CAMERA_LIST) == strCameraFullName
        || std::string(ACCQUISITION_LIST) == strCameraFullName
        || std::string(AKF392_RS232_68) == strCameraFullName
        || std::string(ACR_LDS220) == strCameraFullName)
    {
        return;
    }
#else
    std::string friendlyName = GetString_t(itemText);
    if (std::string("") == friendlyName
        || std::string(CAMERA_LIST) == friendlyName
        || std::string(ACCQUISITION_LIST) == friendlyName
        || std::string(AKF392_RS232_68) == friendlyName
        || std::string(ACR_LDS220) == friendlyName)
    {
        return;
    }
    std::string strCameraFullName = camera_mgr.GetCameraFullNamebyFriendlyName(friendlyName);
#endif
	HTREEITEM hTreeItemParent = GetParentItem(hTreeItem);
	if (hTreeItemParent)
	{
		//ï¿½ï¿½ï¿½ï¿½Ò»ï¿½ï¿½ï¿½ï¿½Ï¢ï¿½ï¿½È¡ï¿½ï¿½ï¿½ï¿½
		std::string * pCameraFullName = new std::string(strCameraFullName.c_str()); 
		CWnd* pWnd = AfxGetApp()->GetMainWnd();
		if (pWnd && pCameraFullName)
		{
			pWnd->SendMessage(LEDO_EVENT_notify_camera_selected, (WPARAM)pCameraFullName, (LPARAM)0);
		}
	}
	*pResult = 0;
}

