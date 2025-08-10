
// MemsView.h : CMemsView 类的接口
//

#pragma once
#include "resource.h"
#include "ledo_pylon.h"
#include "ledo_ui_def.h"
#include "MemsDoc.h"
#include <vector>


class memsdata
{
public:
    float m_x;
    float m_y;
    float m_z;
public:
    memsdata(){m_x = 0.0;m_y = 0.0;m_z = 0.0;}
    memsdata(float x, float y, float z){m_x = x;m_y = y;m_z = z;}
    ~memsdata(){}

public:
    memsdata(const memsdata& data);
    memsdata& operator=(const memsdata& data);
    int operator==(const memsdata& data);
    int operator!=(const memsdata& data);
};

#ifndef LN_TEST
#define LN_TEST
#endif

class CMemsView : public CView
{
protected: // 仅从序列化创建
	CMemsView();
	DECLARE_DYNCREATE(CMemsView)

// 特性
public:
	CMemsDoc* GetDocument() const;

public:
    std::vector<memsdata> m_vecMemsdata;
    HANDLE m_lock;
    float m_fVal;
    __int64 m_start_pile;
    __int64 m_offset_pile;

#ifdef LN_TEST
    __int64 m_start_pile_EC;
    __int64 m_offset_pile_EC;
    void set_pile_EC(__int64 start_pile_EC, __int64 offset_pile_EC);
#endif
    double m_distance_total;
    __int64 m_hykon_encode_counter;
    int m_timercum;
    
public:
    void drawAxis(CDC& memDC, CRect& clntRect);
    void drawCurve(CDC& memDC, CRect& clntRect, CPen& pen, int xyz);
    void draw(CDC* pDC, float fMax, float fMin, float fVal);
    void OnStoptimer();
    void OnStarttimer();
    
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

public:
    virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);
    
// 实现
public:
	virtual ~CMemsView();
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
    afx_msg void OnTimer(UINT_PTR nIDEvent);
};

#ifndef _DEBUG  // CurveView.cpp 中的调试版本
inline CMemsDoc* CMemsView::GetDocument() const
   { return reinterpret_cast<CMemsDoc*>(m_pDocument); }
#endif

extern CMemsView* pclsCMemsView;