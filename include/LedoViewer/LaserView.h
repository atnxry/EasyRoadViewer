
// MemsView.h : CLaserView 类的接口
//

#pragma once
#include "resource.h"
#include "ledo_pylon.h"
#include "ledo_ui_def.h"
#include "LaserDoc.h"
#include <vector>

class laserdata
{
public:
    float m_dis;
public:
    laserdata(){m_dis = 0.0;}
    laserdata(float dis){m_dis = dis;}
    ~laserdata(){}

public:
    laserdata(const laserdata& data);
    laserdata& operator=(const laserdata& data);
    int operator==(const laserdata& data);
    int operator!=(const laserdata& data);
};


class CLaserView : public CView
{
protected: // 仅从序列化创建
	CLaserView();
	DECLARE_DYNCREATE(CLaserView)

// 特性
public:
	CLaserDoc* GetDocument() const;

public:
    std::vector<laserdata> m_vecLaserdata;
    HANDLE m_lock;

public:
    void drawAxis(CDC& memDC, CRect& clntRect);
    void drawCurve(CDC& memDC, CRect& clntRect, CPen& pen);

// 重写
public:
	virtual void OnDraw(CDC* pDC);  // 重写以绘制该视图
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

public:
    virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);
    

// 实现
public:
	virtual ~CLaserView();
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
};

#ifndef _DEBUG  // CurveView.cpp 中的调试版本
inline CLaserDoc* CLaserView::GetDocument() const
   { return reinterpret_cast<CLaserDoc*>(m_pDocument); }
#endif

