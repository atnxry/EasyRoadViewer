
// LedoViewerView.h : CLedoViewerView 类的接口
//

#pragma once
#include <opencv2/opencv.hpp>
#include "ledo_bitmap_cache.h"

class CLedoViewerView : public CView
{
protected: // 仅从序列化创建
	CLedoViewerView();
	DECLARE_DYNCREATE(CLedoViewerView)

// 特性
public:
	CLedoViewerDoc* GetDocument() const;

public:
    struct cledobitmap m_cvImageRefresh;
    bool m_show_logo;
    
// 操作
public:

// 重写
public:
    void ShowLogo(CDC* pDC);
	virtual void OnDraw(CDC* pDC);  // 重写以绘制该视图
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// 实现
public:
	virtual ~CLedoViewerView();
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
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	DECLARE_MESSAGE_MAP()

public:
    virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);
};

#ifndef _DEBUG  // LedoViewerView.cpp 中的调试版本
inline CLedoViewerDoc* CLedoViewerView::GetDocument() const
   { return reinterpret_cast<CLedoViewerDoc*>(m_pDocument); }
#endif

