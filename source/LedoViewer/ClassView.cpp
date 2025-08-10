
#include "stdafx.h"
#include "MainFrm.h"
#include "ClassView.h"
#include "Resource.h"
#include "LedoViewer.h"

class CClassViewMenuButton : public CMFCToolBarMenuButton
{
	friend class CClassView;

	DECLARE_SERIAL(CClassViewMenuButton)

public:
	CClassViewMenuButton(HMENU hMenu = NULL) : CMFCToolBarMenuButton((UINT)-1, hMenu, -1)
	{
	}

	virtual void OnDraw(CDC* pDC, const CRect& rect, CMFCToolBarImages* pImages, BOOL bHorz = TRUE,
		BOOL bCustomizeMode = FALSE, BOOL bHighlight = FALSE, BOOL bDrawBorder = TRUE, BOOL bGrayDisabledButtons = TRUE)
	{
		pImages = CMFCToolBar::GetImages();

		CAfxDrawState ds;
		pImages->PrepareDrawImage(ds);

		CMFCToolBarMenuButton::OnDraw(pDC, rect, pImages, bHorz, bCustomizeMode, bHighlight, bDrawBorder, bGrayDisabledButtons);

		pImages->EndDrawImage(ds);
	}
};

IMPLEMENT_SERIAL(CClassViewMenuButton, CMFCToolBarMenuButton, 1)

//////////////////////////////////////////////////////////////////////
// 构造/析构
//////////////////////////////////////////////////////////////////////

CClassView::CClassView()
{
	//m_nCurrSort = ID_SORTING_GROUPBYTYPE;
	m_nCurrSort = ID_UI_POPUP_menu_item_camera_open;
}

CClassView::~CClassView()
{

}

BEGIN_MESSAGE_MAP(CClassView, CDockablePane)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_CONTEXTMENU()
	ON_COMMAND(ID_CLASS_ADD_MEMBER_FUNCTION, OnClassAddMemberFunction)
	ON_COMMAND(ID_CLASS_ADD_MEMBER_VARIABLE, OnClassAddMemberVariable)
	ON_COMMAND(ID_CLASS_DEFINITION, OnClassDefinition)
	ON_COMMAND(ID_CLASS_PROPERTIES, OnClassProperties)
	ON_COMMAND(ID_NEW_FOLDER, OnNewFolder)
	ON_WM_PAINT()
	ON_WM_SETFOCUS()
	ON_COMMAND_RANGE(ID_SORTING_GROUPBYTYPE, ID_SORTING_SORTBYACCESS, OnSort)
	ON_UPDATE_COMMAND_UI_RANGE(ID_SORTING_GROUPBYTYPE, ID_SORTING_SORTBYACCESS, OnUpdateSort)
	ON_COMMAND_RANGE(ID_UI_POPUP_menu_item_camera_open, ID_UI_POPUP_menu_item_camera_property, OnHandleCameraOperation)
	ON_UPDATE_COMMAND_UI_RANGE(ID_UI_POPUP_menu_item_camera_open, ID_UI_POPUP_menu_item_camera_property, OnUpdateCameraOperation)
	ON_COMMAND(ID_UI_POPUP_menu_item_camera_refresh, OnRefreshCameraList)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CClassView 消息处理程序
int CClassView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDockablePane::OnCreate(lpCreateStruct) == -1)
		return -1;

	CRect rectDummy;
	rectDummy.SetRectEmpty();

	// 创建视图:
	const DWORD dwViewStyle = WS_CHILD | WS_VISIBLE | TVS_HASLINES | TVS_LINESATROOT | TVS_HASBUTTONS | WS_CLIPSIBLINGS | WS_CLIPCHILDREN;

	if (!m_wndCameraListViewTree.Create(dwViewStyle, rectDummy, this, 2))
	{
		TRACE0("未能创建类视图\n");
		return -1;      // 未能创建
	}

	// 加载图像:
#ifdef HAVE_TOOL_CLASS_VIEW_BAR
	m_wndToolBar.Create(this, AFX_DEFAULT_TOOLBAR_STYLE, IDR_SORT);
	m_wndToolBar.LoadToolBar(IDR_SORT, 0, 0, TRUE /* 已锁定*/);

	OnChangeVisualStyle();

	m_wndToolBar.SetPaneStyle(m_wndToolBar.GetPaneStyle() | CBRS_TOOLTIPS | CBRS_FLYBY);
	m_wndToolBar.SetPaneStyle(m_wndToolBar.GetPaneStyle() & ~(CBRS_GRIPPER | CBRS_SIZE_DYNAMIC | CBRS_BORDER_TOP | CBRS_BORDER_BOTTOM | CBRS_BORDER_LEFT | CBRS_BORDER_RIGHT));

	m_wndToolBar.SetOwner(this);

	// 所有命令将通过此控件路由，而不是通过主框架路由:
	m_wndToolBar.SetRouteCommandsViaFrame(FALSE);
#endif

    m_wndCameraListViewTree.DeleteAllItems();
    HTREEITEM hRoot = m_wndCameraListViewTree.InsertItem(CString(CAMERA_LIST), 0, 0);
    m_wndCameraListViewTree.SetItemState(hRoot, TVIS_BOLD, TVIS_BOLD);

    hRoot = m_wndCameraListViewTree.InsertItem(CString(ACCQUISITION_LIST), 0, 0);
    m_wndCameraListViewTree.SetItemState(hRoot, TVIS_BOLD, TVIS_BOLD);
    
    m_wndCameraListViewTree.InsertItem(CString(AKF392_RS232_68), 1, 1, hRoot); 
    m_wndCameraListViewTree.InsertItem(CString(ACR_LDS220), 1, 1, hRoot); 
    
	return 0;
}

void CClassView::OnSize(UINT nType, int cx, int cy)
{
	CDockablePane::OnSize(nType, cx, cy);
	AdjustLayout();
}

void CClassView::OnContextMenu(CWnd* pWnd, CPoint point)
{
	CTreeCtrl* pWndTree = (CTreeCtrl*)&m_wndCameraListViewTree;
	ASSERT_VALID(pWndTree);

	if (pWnd != pWndTree)
	{
		CDockablePane::OnContextMenu(pWnd, point);
		return;
	}

    CString itmText = CString("");
    HTREEITEM hChildItem;
    
	if (point != CPoint(-1, -1))
	{
		// 选择已单击的项:
		CPoint ptTree = point;
		pWndTree->ScreenToClient(&ptTree);

		UINT flags = 0;
		HTREEITEM hTreeItem = pWndTree->HitTest(ptTree, &flags);
		if (hTreeItem != NULL)
		{
			pWndTree->SelectItem(hTreeItem);

            itmText = m_wndCameraListViewTree.GetItemText(hTreeItem);
            api_log_MsgDebug("hTreeItem:%s", GetString_t(itmText).c_str());
            
            hChildItem = pWndTree->GetRootItem();
            while (NULL != hChildItem)
            {
                if (hTreeItem == hChildItem)
                {
                    itmText = m_wndCameraListViewTree.GetItemText(hChildItem);
                    api_log_MsgDebug("hChildItem:%s", GetString_t(itmText).c_str());

                    CMenu menu;
                    if (itmText == CString(CAMERA_LIST))
                    {
                        pWndTree->SetFocus();
                        menu.LoadMenu(IDR_UI_POPUP_menu_camera_refresh);
                    }
                    else
                    {
                        return;
                    }
                    
    	            CMenu* pSumMenu = menu.GetSubMenu(0);

    	            if (AfxGetMainWnd()->IsKindOf(RUNTIME_CLASS(CMDIFrameWndEx)))
    	            {
    		            CMFCPopupMenu* pPopupMenu = new CMFCPopupMenu;

    		            if (!pPopupMenu->Create(this, point.x, point.y, (HMENU)pSumMenu->m_hMenu, FALSE, TRUE))
    			            return;

    		            ((CMDIFrameWndEx*)AfxGetMainWnd())->OnShowPopupMenu(pPopupMenu);
    		            UpdateDialogControls(this, FALSE);
    	            }
                    
                    return;
                }

                hChildItem = m_wndCameraListViewTree.GetNextSiblingItem(hChildItem);
            }
		}
	}

	pWndTree->SetFocus();
	CMenu menu;

    if (itmText != CString(AKF392_RS232_68) && itmText != CString(ACR_LDS220))
	{
	    menu.LoadMenu(IDR_UI_POPUP_menu_camera_list);
    }
    else
    {
        //TODO: load AKF392_RS232_68 or ACR_LDS220
        
        return;
    }
    
	CMenu* pSumMenu = menu.GetSubMenu(0);

	if (AfxGetMainWnd()->IsKindOf(RUNTIME_CLASS(CMDIFrameWndEx)))
	{
		CMFCPopupMenu* pPopupMenu = new CMFCPopupMenu;

		if (!pPopupMenu->Create(this, point.x, point.y, (HMENU)pSumMenu->m_hMenu, FALSE, TRUE))
			return;

		((CMDIFrameWndEx*)AfxGetMainWnd())->OnShowPopupMenu(pPopupMenu);
		UpdateDialogControls(this, FALSE);
	}
}

void CClassView::AdjustLayout()
{
	if (GetSafeHwnd() == NULL)
	{
		return;
	}

	CRect rectClient;
	GetClientRect(rectClient);

#ifdef HAVE_TOOL_CLASS_VIEW_BAR
	int cyTlb = m_wndToolBar.CalcFixedLayout(FALSE, TRUE).cy;

	m_wndToolBar.SetWindowPos(NULL, rectClient.left, rectClient.top, rectClient.Width(), cyTlb, SWP_NOACTIVATE | SWP_NOZORDER);
    m_wndCameraListViewTree.SetWindowPos(NULL, rectClient.left + 1, rectClient.top + cyTlb + 1, rectClient.Width() - 2, rectClient.Height() - cyTlb - 2, SWP_NOACTIVATE | SWP_NOZORDER);
#else
    m_wndCameraListViewTree.SetWindowPos(NULL, rectClient.left + 1, rectClient.top + 1, rectClient.Width() - 2, rectClient.Height() - 2, SWP_NOACTIVATE | SWP_NOZORDER);
#endif
	
}

BOOL CClassView::PreTranslateMessage(MSG* pMsg)
{
	return CDockablePane::PreTranslateMessage(pMsg);
}

void CClassView::OnSort(UINT id)
{
    return;
	if (m_nCurrSort == id)
	{
		return;
	}

	m_nCurrSort = id;

#ifdef HAVE_TOOL_CLASS_VIEW_BAR
	CClassViewMenuButton* pButton =  DYNAMIC_DOWNCAST(CClassViewMenuButton, m_wndToolBar.GetButton(0));

	if (pButton != NULL)
	{
		pButton->SetImage(GetCmdMgr()->GetCmdImage(id));
		m_wndToolBar.Invalidate();
		m_wndToolBar.UpdateWindow();
	}
#endif
}

void CClassView::OnUpdateSort(CCmdUI* pCmdUI)
{
    return;
	pCmdUI->SetCheck(pCmdUI->m_nID == m_nCurrSort);
}

void CClassView::OnClassAddMemberFunction()
{
	AfxMessageBox(_T("添加成员函数..."));
}

void CClassView::OnClassAddMemberVariable()
{
	// TODO: 在此处添加命令处理程序代码
}

void CClassView::OnClassDefinition()
{
	// TODO: 在此处添加命令处理程序代码
}

void CClassView::OnClassProperties()
{
	// TODO: 在此处添加命令处理程序代码
}

void CClassView::OnNewFolder()
{
	AfxMessageBox(_T("新建文件夹..."));
}

void CClassView::OnPaint()
{
	CPaintDC dc(this); // 用于绘制的设备上下文

	CRect rectTree;
	m_wndCameraListViewTree.GetWindowRect(rectTree);
	ScreenToClient(rectTree);

	rectTree.InflateRect(1, 1);
	dc.Draw3dRect(rectTree, ::GetSysColor(COLOR_3DSHADOW), ::GetSysColor(COLOR_3DSHADOW));
}

void CClassView::OnSetFocus(CWnd* pOldWnd)
{
	CDockablePane::OnSetFocus(pOldWnd);

	m_wndCameraListViewTree.SetFocus();
}

void CClassView::OnChangeVisualStyle()
{
	m_ClassViewImages.DeleteImageList();

	UINT uiBmpId = theApp.m_bHiColorIcons ? IDB_CLASS_VIEW_24 : IDB_CLASS_VIEW;

	CBitmap bmp;
	if (!bmp.LoadBitmap(uiBmpId))
	{
		TRACE(_T("无法加载位图: %x\n"), uiBmpId);
		ASSERT(FALSE);
		return;
	}

	BITMAP bmpObj;
	bmp.GetBitmap(&bmpObj);

	UINT nFlags = ILC_MASK;

	nFlags |= (theApp.m_bHiColorIcons) ? ILC_COLOR24 : ILC_COLOR4;

	m_ClassViewImages.Create(16, bmpObj.bmHeight, nFlags, 0, 0);
	m_ClassViewImages.Add(&bmp, RGB(255, 0, 0));

	m_wndCameraListViewTree.SetImageList(&m_ClassViewImages, TVSIL_NORMAL);

#ifdef HAVE_TOOL_CLASS_VIEW_BAR
	m_wndToolBar.CleanUpLockedImages();
	m_wndToolBar.LoadBitmap(theApp.m_bHiColorIcons ? IDB_SORT_24 : IDR_SORT, 0, 0, TRUE /* 锁定*/);
#endif
}

bool CClassView::CheckViewTreeList(std::string& root_name, std::string& name)
{
    HTREEITEM hRoot = m_wndCameraListViewTree.GetRootItem();
    HTREEITEM hChildItem;
    CString itmText;
    
    if (NULL == hRoot)
    {
        return false;
    }

    while (NULL != hRoot)
    {
        itmText = m_wndCameraListViewTree.GetItemText(hRoot);
        if (root_name == std::string(GetString_t(itmText).c_str()))
        {
            hChildItem = m_wndCameraListViewTree.GetChildItem(hRoot);
            while (NULL != hChildItem)
            {
                itmText = m_wndCameraListViewTree.GetItemText(hChildItem);
                if (name == std::string(GetString_t(itmText).c_str()))
                {
                    api_log_MsgDebug("ChildItem:%s exist", GetString_t(itmText).c_str());
                    return true;
                }
                
                hChildItem = m_wndCameraListViewTree.GetNextItem(hChildItem, TVGN_NEXT);
            }

            return false;
        }

        hRoot = m_wndCameraListViewTree.GetNextSiblingItem(hRoot);
    }
    
    return false;
}

void CClassView::RefreshCameraList(std::vector<cledoCamera>& cameraList)
{
    HTREEITEM hRoot = m_wndCameraListViewTree.GetRootItem();

    if (NULL == hRoot)
    {
        hRoot = m_wndCameraListViewTree.InsertItem(CString(CAMERA_LIST), 0, 0);
        m_wndCameraListViewTree.SetItemState(hRoot, TVIS_BOLD, TVIS_BOLD);

        HTREEITEM hRootSib = m_wndCameraListViewTree.InsertItem(CString(ACCQUISITION_LIST), 0, 0);
        m_wndCameraListViewTree.SetItemState(hRootSib, TVIS_BOLD, TVIS_BOLD);
        m_wndCameraListViewTree.InsertItem(CString(AKF392_RS232_68), 1, 1, hRootSib); 
        m_wndCameraListViewTree.InsertItem(CString(ACR_LDS220), 1, 1, hRootSib); 
    }

    for (std::vector<cledoCamera>::iterator it = cameraList.begin(); it != cameraList.end(); ++it)
    {
    #ifdef HAVE_FULL_NAME
        std::string deviceFullName = it->GetFullName();
    #else
        std::string deviceFullName = it->GetFriendlyName();
    #endif

        std::string rootName = std::string(CAMERA_LIST);
        if (false == CheckViewTreeList(rootName, deviceFullName))
        {
            m_wndCameraListViewTree.InsertItem(CString(deviceFullName.c_str()), 1, 1, hRoot); 
        }
        
        it->ShowCamera();
    }

    while (NULL != hRoot)
    {
        m_wndCameraListViewTree.Expand(hRoot, TVE_EXPAND);
        hRoot = m_wndCameraListViewTree.GetNextSiblingItem(hRoot);
    }
    
    return;
}

void CClassView::OnRefreshCameraList()
{
    api_log_MsgDebug("On refresh camera list event");
    //theApp.m_cameraMgr.ScanCameras();
    camera_mgr.ScanCameras();
    
    return;
}

void CClassView::OnHandleCameraOperation(UINT id)
{
    CTreeCtrl* pWndTree = (CTreeCtrl*)&m_wndCameraListViewTree;
    HTREEITEM hTreeItem = pWndTree->GetSelectedItem();
    CString itemText = pWndTree->GetItemText(hTreeItem);
    std::string strTargetCameraName = GetString_t(itemText);
    std::vector<cledoCamera>::iterator it;
    std::vector<cledoCamera>& cameralist = camera_mgr.GetCameraList();

    if (LEDO_UI_operate_camera_invalid(id))
    {
        api_log_MsgError("Camera operation failed: operation (%u) unknown", id);
        return;
    }
    
    api_log_MsgDebug("On handle camera operate event, id:%u", id);

    for (it = cameralist.begin(); it != cameralist.end(); ++it)
    {
    #ifdef HAVE_FULL_NAME
        std::string strCameraFullName = it->GetFullName();
    #else
        std::string strCameraFullName = it->GetFriendlyName();
    #endif
        if (strCameraFullName == strTargetCameraName)
        {
            goto next;
        }
    }

    api_log_MsgError("Camera operation failed: camera (%s) not exist", strTargetCameraName.c_str());
    return;

next:
#ifdef LEDO_DEBUG
    if (id == it->m_cameraOperation)
    {
        api_log_MsgDebug("Camera (%s) operation (%u) repeated", strTargetCameraName.c_str(), id);
        return;
    }
#endif

    //camera_mgr.ShowCameras();

    if (LEDO_camera_operate_is_status_running(it->m_cameraOperateStatus))
    {
        api_log_MsgWarn("camera (%s) operation (%d) is not finish", strTargetCameraName.c_str(),
            it->m_cameraOperation);
        
        AfxMessageBox(_T("camera operation is not finish"));
        return;
    }
    
    if (LEDO_UI_operate_camera_open == id)
    {
        if (LEDO_camera_operate_is_status_opened(it->m_cameraOperateStatus))
        {
            api_log_MsgWarn("camera (%s) operation (%d) has been opened", strTargetCameraName.c_str(),
                it->m_cameraOperation);
            
            AfxMessageBox(_T("相机已打开"));
            return;
        }
        //pWndTree->SetItemStateEx(hTreeItem, TVIS_EX_DISABLED);//鐩告満鐏版帀,鑰屼笉鏄浉鏈哄彸閿笅鎷夎彍鍗曢」鐏版帀
    }

    if (LEDO_UI_operate_camera_stop == id || LEDO_UI_operate_camera_close == id)
    {
        if (LEDO_camera_operate_is_status_closed(it->m_cameraOperateStatus))
        {
            api_log_MsgWarn("camera (%s) operation (%d) has been closed", strTargetCameraName.c_str(),
                it->m_cameraOperation);
            
            AfxMessageBox(_T("相机未打开"));
            return;
        }

        if (LEDO_UI_operate_camera_stop == id)
        {
            if (!LEDO_camera_operate_is_status_grabbing(it->m_cameraOperateStatus)
                && !LEDO_camera_operate_is_status_preview(it->m_cameraOperateStatus))
            {
                api_log_MsgWarn("camera (%s) operation (%d) has not being grabbing or preview", strTargetCameraName.c_str(),
                    it->m_cameraOperation);
                
                AfxMessageBox(_T("相机未未处于摄像中"));
                return;
            }
        }
    }

    if (LEDO_UI_operate_camera_grab_one == id || LEDO_UI_operate_camera_grab_mul == id)
    {
        if (LEDO_camera_operate_is_status_closed(it->m_cameraOperateStatus))
        {
            api_log_MsgWarn("camera (%s) operation (%d) has not been opened", strTargetCameraName.c_str(),
                it->m_cameraOperation);
            
            AfxMessageBox(_T("相机未打开,请先打开相机"));
            return;
        }

        if (LEDO_camera_operate_is_status_grabbing(it->m_cameraOperateStatus))
        {
            api_log_MsgWarn("camera (%s) operation (%d) has been grabbing", strTargetCameraName.c_str(),
                it->m_cameraOperation);
        
            AfxMessageBox(_T("相机正在拍摄中..."));
            return;
        }

        if (LEDO_camera_operate_is_status_preview(it->m_cameraOperateStatus))
        {
            api_log_MsgWarn("camera (%s) operation (%d) has not been preview", strTargetCameraName.c_str(),
                it->m_cameraOperation);
            
            AfxMessageBox(_T("相机已进入预览模式"));
            return;
        }
    }

    if (LEDO_UI_operate_camera_set == id)
    {
        if (LEDO_camera_operate_is_status_closed(it->m_cameraOperateStatus))
        {
            api_log_MsgWarn("camera (%s) operation (%d) has not been opened", strTargetCameraName.c_str(),
                it->m_cameraOperation);
            
            AfxMessageBox(_T("相机未打开,请先打开相机"));
            return;
        }
        
        if (LEDO_camera_operate_is_status_grabbing(it->m_cameraOperateStatus)
            || LEDO_camera_operate_is_status_preview(it->m_cameraOperateStatus))
        {
            api_log_MsgWarn("camera (%s) operation (%d) has been grabbing or preview", strTargetCameraName.c_str(),
                it->m_cameraOperation);
        
            AfxMessageBox(_T("相机正在拍摄中..."));
            return;
        }
    }

    //棰勮鐢婚潰
    if (LEDO_UI_operate_camera_preview == id)
    {
        if (LEDO_camera_operate_is_status_closed(it->m_cameraOperateStatus))
        {
            api_log_MsgWarn("camera (%s) operation (%d) has not been opened", strTargetCameraName.c_str(),
                it->m_cameraOperation);
            
            AfxMessageBox(_T("相机未打开,请先打开相机"));
            return;
        }

        if (LEDO_camera_operate_is_status_preview(it->m_cameraOperateStatus))
        {
            api_log_MsgWarn("camera (%s) operation (%d) has not been preview", strTargetCameraName.c_str(),
                it->m_cameraOperation);
            
            AfxMessageBox(_T("相机已进入预览模式"));
            return;
        }
        
        if (LEDO_camera_operate_is_status_grabbing(it->m_cameraOperateStatus))
        {
            api_log_MsgWarn("camera (%s) operation (%d) has been grabbing", strTargetCameraName.c_str(),
                it->m_cameraOperation);
        
            AfxMessageBox(_T("相机正在拍摄中..."));
            return;
        }
        
    }

    it->m_cameraOperation = (enum LEDO_UI_operate_type)id;
    LEDO_camera_operate_status_init(it->m_cameraOperateStatus, id);
    LEDO_camera_operate_status_running(it->m_cameraOperateStatus);

    theApp.OnHandleEventNotifyCameraOperation(*it);

#ifdef HAVE_TOOL_CLASS_VIEW_BAR
    CClassViewMenuButton* pButton =  DYNAMIC_DOWNCAST(CClassViewMenuButton, m_wndToolBar.GetButton(0));
    if (pButton != NULL)
    {
        pButton->SetImage(GetCmdMgr()->GetCmdImage(id));
        m_wndToolBar.Invalidate();
        m_wndToolBar.UpdateWindow();
    }
#endif
    
    return;
}

void CClassView::OnUpdateCameraOperation(CCmdUI* pCmdUI)
{
    CTreeCtrl* pWndTree = (CTreeCtrl*)&m_wndCameraListViewTree;
    HTREEITEM hTreeItem = pWndTree->GetSelectedItem();
    CString itemText = pWndTree->GetItemText(hTreeItem);
    std::string strTargetCameraName = GetString_t(itemText);
    std::vector<cledoCamera>::iterator it;
    std::vector<cledoCamera>& cameralist = camera_mgr.GetCameraList();
    UINT operate = pCmdUI->m_nID;

    /* 瀵圭浉鏈哄垪琛ㄤ腑閫夋嫨鐨勭浉鏈哄彸閿彍鍗曡繘琛屼娇鑳芥樉绀?*/
    for (it = cameralist.begin(); it != cameralist.end(); ++it)
    {
    #ifdef HAVE_FULL_NAME
        std::string strCameraFullName = it->GetFullName();
    #else
        std::string strCameraFullName = it->GetFriendlyName();
    #endif
        if (strCameraFullName == strTargetCameraName)
        {
            goto next;
        }
    }

    return;
    
next:
    if (LEDO_camera_operate_is_status_opened(it->m_cameraOperateStatus))
    {
        if (LEDO_UI_operate_camera_open == operate)
        {
            pCmdUI->Enable(FALSE);
        }

        /* 鍏堣缃负涓嶅彲鐢?鍚庨潰鏉′欢鍒ゆ柇閫夋嫨鎬ф墦寮� */
        if (LEDO_UI_operate_camera_stop == operate)
        {
            pCmdUI->Enable(FALSE);
        }
        
        if (LEDO_camera_operate_is_status_grabbing(it->m_cameraOperateStatus))
        {
            if (LEDO_UI_operate_camera_grab_one == operate
                || LEDO_UI_operate_camera_grab_mul == operate
                || LEDO_UI_operate_camera_set == operate
                || LEDO_UI_operate_camera_preview == operate)
            {
                pCmdUI->Enable(FALSE);
            }

            if (LEDO_UI_operate_camera_stop == operate)
            {
                pCmdUI->Enable(TRUE);
            }
        }

        if (LEDO_camera_operate_is_status_preview(it->m_cameraOperateStatus))
        {
            if (LEDO_UI_operate_camera_grab_one == operate
                || LEDO_UI_operate_camera_grab_mul == operate
                || LEDO_UI_operate_camera_set == operate
                || LEDO_UI_operate_camera_preview == operate)
            {
                pCmdUI->Enable(FALSE);
            }

            if (LEDO_UI_operate_camera_stop == operate)
            {
                pCmdUI->Enable(TRUE);
            }
        }

        /* 鍋滄灞炰簬鎵撳紑鍚庣殑鍐呭 */
        if (LEDO_camera_operate_is_status_stopped(it->m_cameraOperateStatus))
        {
            if (LEDO_UI_operate_camera_stop == operate)
            {
                pCmdUI->Enable(FALSE);
            }

            if (LEDO_UI_operate_camera_grab_one == operate
                || LEDO_UI_operate_camera_grab_mul == operate
                || LEDO_UI_operate_camera_set == operate
                || LEDO_UI_operate_camera_preview == operate)
            {
                pCmdUI->Enable(TRUE);
            }
        }
    }

    if (LEDO_camera_operate_is_status_closed(it->m_cameraOperateStatus))
    {
        if (LEDO_UI_operate_camera_open == operate)
        {
            pCmdUI->Enable(TRUE);
        }
        else
        {
            pCmdUI->Enable(FALSE);
        }
    }
    
    return;
}


