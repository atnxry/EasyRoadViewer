
#pragma once

#include "ViewTree.h"
#include "ledo_deps.h"
#include "ledo_camera.h"
#include <vector>


class CClassToolBar : public CMFCToolBar
{
	virtual void OnUpdateCmdUI(CFrameWnd* /*pTarget*/, BOOL bDisableIfNoHndler)
	{
		CMFCToolBar::OnUpdateCmdUI((CFrameWnd*) GetOwner(), bDisableIfNoHndler);
	}

	virtual BOOL AllowShowOnList() const { return FALSE; }
};

class CClassView : public CDockablePane
{
public:
	CClassView();
	virtual ~CClassView();

	void AdjustLayout();
	void OnChangeVisualStyle();

public:
    bool CheckViewTreeList(std::string& root_name, std::string& name);

protected:
#ifdef HAVE_TOOL_CLASS_VIEW_BAR
	CClassToolBar m_wndToolBar;
#endif
	CImageList m_ClassViewImages;
	UINT m_nCurrSort;
    CViewTree m_wndCameraListViewTree;

//////////////////////////////////////////////////////////////////////////////////////////
public:
    void RefreshCameraList(std::vector<cledoCamera>& cameraList);

    
//////////////////////////////////////////////////////////////////////////////////////////

// ÖØÐ´
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);

protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	afx_msg void OnClassAddMemberFunction();
	afx_msg void OnClassAddMemberVariable();
	afx_msg void OnClassDefinition();
	afx_msg void OnClassProperties();
	afx_msg void OnNewFolder();
	afx_msg void OnPaint();
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg LRESULT OnChangeActiveTab(WPARAM, LPARAM);
	afx_msg void OnSort(UINT id);
	afx_msg void OnUpdateSort(CCmdUI* pCmdUI);

    //////////////////////////////////////////////////////////////////////////////////////////
    afx_msg void OnRefreshCameraList();
    afx_msg void OnHandleCameraOperation(UINT id);
    afx_msg void OnUpdateCameraOperation(CCmdUI* pCmdUI);
    //////////////////////////////////////////////////////////////////////////////////////////
	DECLARE_MESSAGE_MAP()
};

