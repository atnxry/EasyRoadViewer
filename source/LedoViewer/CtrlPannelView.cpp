
// CtrlPannelView.cpp : CCtrlPannelView 类的实现
//

#include "stdafx.h"
// SHARED_HANDLERS 可以在实现预览、缩略图和搜索筛选器句柄的
// ATL 项目中进行定义，并允许与该项目共享文档代码。
#ifndef SHARED_HANDLERS
#include "LedoViewer.h"
#endif

#include "CtrlPannelDoc.h"
#include "CtrlPannelView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CCtrlPannelView

IMPLEMENT_DYNCREATE(CCtrlPannelView, CView)

BEGIN_MESSAGE_MAP(CCtrlPannelView, CView)
	// 标准打印命令
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CCtrlPannelView::OnFilePrintPreview)
	ON_WM_CONTEXTMENU()
	ON_WM_RBUTTONUP()
END_MESSAGE_MAP()

// CCtrlPannelView 构造/析构
CCtrlPannelDlg* CtrlPannelDlgPtr = NULL;

CCtrlPannelView::CCtrlPannelView()
{
	// TODO: 在此处添加构造代码
    
}

CCtrlPannelView::~CCtrlPannelView()
{
    CtrlPannelDlgPtr = NULL;
}

BOOL CCtrlPannelView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: 在此处通过修改
	//  CREATESTRUCT cs 来修改窗口类或样式
    cs.dwExStyle &= ~(WS_EX_CLIENTEDGE|WS_EX_WINDOWEDGE|WS_EX_STATICEDGE);
    //cs.style &= ~(WS_THICKFRAME|WS_CAPTION|WS_BORDER|WS_SYSMENU);
    cs.style &= ~(WS_THICKFRAME | WS_BORDER | WS_CAPTION);
    
	return CView::PreCreateWindow(cs);
}

// CCtrlPannelView 绘制

void CCtrlPannelView::OnDraw(CDC* /*pDC*/)
{
	CCtrlPannelDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

    CRect clntRect;
    GetClientRect(&clntRect);
        
    m_ctrlPannelDlg.MoveWindow(clntRect.left, clntRect.top, clntRect.Width(), clntRect.Height());
    m_ctrlPannelDlg.ShowWindow(SW_SHOW);
	// TODO: 在此处为本机数据添加绘制代码
}


// CCtrlPannelView 打印


void CCtrlPannelView::OnFilePrintPreview()
{
#ifndef SHARED_HANDLERS
	AFXPrintPreview(this);
#endif
}

BOOL CCtrlPannelView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// 默认准备
	return DoPreparePrinting(pInfo);
}

void CCtrlPannelView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 添加额外的打印前进行的初始化过程
}

void CCtrlPannelView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 添加打印后进行的清理过程
}

void CCtrlPannelView::OnRButtonUp(UINT /* nFlags */, CPoint point)
{
#ifndef HAVE_RIGHT_POPMENU
    return;
#endif
	ClientToScreen(&point);
	OnContextMenu(this, point);
}

void CCtrlPannelView::OnContextMenu(CWnd* /* pWnd */, CPoint point)
{
#ifndef SHARED_HANDLERS
	theApp.GetContextMenuManager()->ShowPopupMenu(IDR_POPUP_EDIT, point.x, point.y, this, TRUE);
#endif
}


// CCtrlPannelView 诊断

#ifdef _DEBUG
void CCtrlPannelView::AssertValid() const
{
	CView::AssertValid();
}

void CCtrlPannelView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CCtrlPannelDoc* CCtrlPannelView::GetDocument() const // 非调试版本是内联的
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CCtrlPannelDoc)));
	return (CCtrlPannelDoc*)m_pDocument;
}
#endif //_DEBUG

void CCtrlPannelView::OnInitialUpdate()
{
    CRect clntRect;
    GetClientRect(&clntRect);
        
    m_ctrlPannelDlg.Create(IDD_DIALOG_CTRL_PANNEL, this);
    m_ctrlPannelDlg.MoveWindow(clntRect.left, clntRect.top, clntRect.Width(), clntRect.Height());
    m_ctrlPannelDlg.ShowWindow(SW_SHOW);

    CtrlPannelDlgPtr = &m_ctrlPannelDlg;
    
    return;
}

// CCtrlPannelView 消息处理程序
