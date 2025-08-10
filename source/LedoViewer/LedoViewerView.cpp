
// LedoViewerView.cpp : CLedoViewerView 类的实现
//

#include "stdafx.h"
// SHARED_HANDLERS 可以在实现预览、缩略图和搜索筛选器句柄的
// ATL 项目中进行定义，并允许与该项目共享文档代码。
#ifndef SHARED_HANDLERS
#include "LedoViewer.h"
#endif

#include "LedoViewerDoc.h"
#include "LedoViewerView.h"
#include "ledo_bitmap_cache.h"
#include <opencv2/opencv.hpp>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CLedoViewerView

IMPLEMENT_DYNCREATE(CLedoViewerView, CView)

BEGIN_MESSAGE_MAP(CLedoViewerView, CView)
	// 标准打印命令
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CLedoViewerView::OnFilePrintPreview)
	ON_WM_CONTEXTMENU()
	ON_WM_RBUTTONUP()
END_MESSAGE_MAP()

// CLedoViewerView 构造/析构

CLedoViewerView::CLedoViewerView()
{
	// TODO: 在此处添加构造代码
    m_show_logo = true;
}

CLedoViewerView::~CLedoViewerView()
{
}

BOOL CLedoViewerView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: 在此处通过修改
	//  CREATESTRUCT cs 来修改窗口类或样式
    cs.dwExStyle &= ~(WS_EX_CLIENTEDGE|WS_EX_WINDOWEDGE|WS_EX_STATICEDGE);
    //cs.style &= ~(WS_THICKFRAME|WS_CAPTION|WS_BORDER|WS_SYSMENU);
    cs.style &= ~(WS_THICKFRAME | WS_BORDER | WS_CAPTION);
    
	return CView::PreCreateWindow(cs);
}

// CLedoViewerView 绘制

void CLedoViewerView::ShowLogo(CDC* pDC)
{
    CBitmap bitmap;
    bitmap.LoadBitmap(IDB_BITMAP_LOGO);
    
    CDC memDC;
    memDC.CreateCompatibleDC(pDC);
    memDC.SelectObject(&bitmap);

    BITMAP bm;
    bitmap.GetBitmap(&bm);
    
    CRect clntRect;
    GetClientRect(&clntRect);

    int cx = clntRect.left + clntRect.Width() / 2;
    int cy = clntRect.top + clntRect.Height() / 2;
    int width = bm.bmWidth;
    int height = bm.bmHeight;
    int left = cx - width / 2;
    int top = cy - height / 2;
    
    /*pDC->StretchBlt(clntRect.left, clntRect.top, clntRect.Width(), clntRect.Height(),
        &memDC, 0, 0, bm.bmWidth, bm.bmHeight, SRCCOPY);*/
        
    pDC->StretchBlt(left, top, width, height,
        &memDC, 0, 0, width, height, SRCCOPY);
}

void CLedoViewerView::OnDraw(CDC* pDC)
{
    if (m_show_logo)
    {
        ShowLogo(pDC);
        return;
    }
    
    CLedoViewerDoc* pDoc = GetDocument();
    ASSERT_VALID(pDoc);
    if (!pDoc)
    {
        return;
    }

    if (Camera_vendor_pylon == pDoc->m_vendorKind)
    {
        Pylon::CPylonBitmapImage pylonBitmapImage = pDoc->GetBitmapImage();
        if (!pylonBitmapImage.IsValid())
        {
            return;
        }

        m_show_logo = false;
        
        CRect rectSrc(0, 0, pylonBitmapImage.GetWidth(), pylonBitmapImage.GetHeight());
        CRect rectDest;
        this->GetClientRect(&rectDest);
        BOOLEAN isSmaller = rectDest.Width() < rectSrc.Width() || rectDest.Height() < rectSrc.Height();

        int oldMapMode = pDC->SetMapMode(MM_TEXT);
        CDC dcBitmap;
        dcBitmap.CreateCompatibleDC(pDC);
        HGDIOBJ oldhBmp = dcBitmap.SelectObject((HGDIOBJ)(HBITMAP)pylonBitmapImage);

        int oldStreachBltMode;
        if (isSmaller)
        {
            oldStreachBltMode = pDC->SetStretchBltMode(COLORONCOLOR);
        }

        pDC->StretchBlt(rectDest.left, rectDest.top, rectDest.Width(), rectDest.Height(),
            &dcBitmap,
            rectSrc.left, rectSrc.top, rectSrc.Width(), rectSrc.Height(), SRCCOPY);
        if (isSmaller)
        {
            pDC->SetStretchBltMode(oldStreachBltMode);
        }

        dcBitmap.SelectObject(oldhBmp);
        pDC->SetMapMode(oldMapMode);
        pylonBitmapImage.Release();

        return;
    }

    if (Camera_vendor_hykon == pDoc->m_vendorKind)
    {
        m_show_logo = false;
        
        cledobitmapcache* bitmap_cache = pDoc->GetBitmapViewCache();
        unsigned int num = bitmap_cache->data_num();
        if (0 == num)
        {
            MV_DISPLAY_FRAME_INFO stDisplayInfo = {0};

            stDisplayInfo.hWnd = GetSafeHwnd();
            stDisplayInfo.pData = (unsigned char*)m_cvImageRefresh.data;
            stDisplayInfo.nDataLen = m_cvImageRefresh.size;
            stDisplayInfo.nWidth = m_cvImageRefresh.width;
            stDisplayInfo.nHeight = m_cvImageRefresh.height;
            stDisplayInfo.enPixelType = m_cvImageRefresh.enPixelTypeHykon;
            MV_CC_DisplayOneFrame(pDoc->GetCameraHykonHandle(), &stDisplayInfo);
            
            return;
        }

        struct cledobitmap* bitmap = bitmap_cache->pop();
        do
        {
            if (!bitmap)
            {
                //api_log_MsgWarn("invalid bitmap on draw");
                return;
            }

            m_cvImageRefresh = *bitmap;
            MV_DISPLAY_FRAME_INFO stDisplayInfo = {0};

            stDisplayInfo.hWnd = GetSafeHwnd();
            stDisplayInfo.pData = (unsigned char*)m_cvImageRefresh.data;
            stDisplayInfo.nDataLen = m_cvImageRefresh.size;
            stDisplayInfo.nWidth = m_cvImageRefresh.width;
            stDisplayInfo.nHeight = m_cvImageRefresh.height;
            stDisplayInfo.enPixelType = m_cvImageRefresh.enPixelTypeHykon;
            MV_CC_DisplayOneFrame(pDoc->GetCameraHykonHandle(), &stDisplayInfo);
            
            bitmap_cache->xfree(bitmap);
            bitmap = bitmap_cache->pop();
        }while(NULL != bitmap);
        
        return;
    }
    
    
    return;
}


// CLedoViewerView 打印


void CLedoViewerView::OnFilePrintPreview()
{
#ifndef SHARED_HANDLERS
	AFXPrintPreview(this);
#endif
}

BOOL CLedoViewerView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// 默认准备
	return DoPreparePrinting(pInfo);
}

void CLedoViewerView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 添加额外的打印前进行的初始化过程
}

void CLedoViewerView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 添加打印后进行的清理过程
}

void CLedoViewerView::OnRButtonUp(UINT /* nFlags */, CPoint point)
{
#ifndef HAVE_RIGHT_POPMENU
    return;
#endif

	ClientToScreen(&point);
	OnContextMenu(this, point);
}

void CLedoViewerView::OnContextMenu(CWnd* /* pWnd */, CPoint point)
{
#ifndef SHARED_HANDLERS
	theApp.GetContextMenuManager()->ShowPopupMenu(IDR_POPUP_EDIT, point.x, point.y, this, TRUE);
#endif
}


// CLedoViewerView 诊断

#ifdef _DEBUG
void CLedoViewerView::AssertValid() const
{
	CView::AssertValid();
}

void CLedoViewerView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CLedoViewerDoc* CLedoViewerView::GetDocument() const // 非调试版本是内联的
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CLedoViewerDoc)));
	return (CLedoViewerDoc*)m_pDocument;
}
#endif //_DEBUG

void CLedoViewerView::OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint)
{
    EUpdateHint eHint = (EUpdateHint)lHint;

    if (eHint == UpdateHint_All || (eHint & UpdateHint_Image) || (eHint & UpdateHint_Hykon))
    {
        CLedoViewerDoc* pDoc = GetDocument();
        ASSERT(pDoc != NULL);

        if (Camera_vendor_pylon == pDoc->m_vendorKind)
        {
            const Pylon::CPylonBitmapImage pylonBitmapImage = pDoc->GetBitmapImage();
            if (pylonBitmapImage.IsValid())
            {
                Invalidate(FALSE);
                m_show_logo = false;
            }

            return;
        }

        if (Camera_vendor_hykon == pDoc->m_vendorKind)
        {
            cledobitmapcache* bitmap_cache = pDoc->GetBitmapViewCache();
            unsigned int num = bitmap_cache->data_num();
            
            if (num > 0)
            {
                Invalidate(FALSE);
                m_show_logo = false;
            }

            struct cledobitmap* bitmap = bitmap_cache->pop();
            do
            {
                
                if (!bitmap)
                {
                    //api_log_MsgWarn("invalid bitmap on draw");
                    return;
                }

                m_cvImageRefresh = *bitmap;
                MV_DISPLAY_FRAME_INFO stDisplayInfo = {0};

                stDisplayInfo.hWnd = GetSafeHwnd();
                stDisplayInfo.pData = (unsigned char*)m_cvImageRefresh.data;
                stDisplayInfo.nDataLen = m_cvImageRefresh.size;
                stDisplayInfo.nWidth = m_cvImageRefresh.width;
                stDisplayInfo.nHeight = m_cvImageRefresh.height;
                stDisplayInfo.enPixelType = m_cvImageRefresh.enPixelTypeHykon;
                MV_CC_DisplayOneFrame(pDoc->GetCameraHykonHandle(), &stDisplayInfo);
                
                bitmap_cache->xfree(bitmap);
                bitmap = bitmap_cache->pop();
            }while(NULL != bitmap);

            return;
        }
    }
    
    return;
}

//notify:AVOID black display
BOOL CLedoViewerView::OnEraseBkgnd(CDC* pDC)
{
    (void)pDC;
    return TRUE;
}

// CLedoViewerView 消息处理程序
