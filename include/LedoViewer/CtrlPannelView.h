
// CtrlPannelView.h : CCtrlPannelView 类的接口
//

#pragma once
#include "resource.h"
#include "ledo_pylon.h"
#include "ledo_ui_def.h"
#include "CtrlPannelDoc.h"
#include "CtrlPannelDlg.h"
#include <vector>


class CCtrlPannelView : public CView
{
protected: // 仅从序列化创建
	CCtrlPannelView();
	DECLARE_DYNCREATE(CCtrlPannelView)

public:
    CCtrlPannelDlg m_ctrlPannelDlg;

public:
    virtual void OnInitialUpdate();
    
// 特性
public:
	CCtrlPannelDoc* GetDocument() const;

// 操作
public:

// 重写
public:
	virtual void OnDraw(CDC* pDC);  // 重写以绘制该视图
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// 实现
public:
	virtual ~CCtrlPannelView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 生成的消息映射函数
protected:
	afx_msg void OnFilePrintPreview();
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // CtrlPannelView.cpp 中的调试版本
inline CCtrlPannelDoc* CCtrlPannelView::GetDocument() const
   { return reinterpret_cast<CCtrlPannelDoc*>(m_pDocument); }
#endif


extern CCtrlPannelDlg* CtrlPannelDlgPtr;