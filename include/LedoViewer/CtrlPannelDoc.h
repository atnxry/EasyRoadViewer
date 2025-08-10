
// CtrlPannelDoc.h : CCtrlPannelDoc 类的接口
//


#pragma once
#include "PylonStringHelpers.h"
#include "MainFrm.h"


class CCtrlPannelDoc : public CDocument
{
protected: // 仅从序列化创建
	CCtrlPannelDoc();
	DECLARE_DYNCREATE(CCtrlPannelDoc)

// 特性
public:

// 操作
public:

// 重写
public:
    virtual BOOL OnOpenDocument(LPCTSTR lpszPathName);
    virtual void SetPathName(LPCTSTR lpszPathName, BOOL bAddToMRU = TRUE);
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
#ifdef SHARED_HANDLERS
	virtual void InitializeSearchContent();
	virtual void OnDrawThumbnail(CDC& dc, LPRECT lprcBounds);
#endif // SHARED_HANDLERS
    virtual void OnCloseDocument();

// 实现
public:
	virtual ~CCtrlPannelDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

public:
    void destory();
    

protected:

// 生成的消息映射函数
protected:
	DECLARE_MESSAGE_MAP()
    afx_msg void OnFileClose();
#ifdef SHARED_HANDLERS
	// 用于为搜索处理程序设置搜索内容的 Helper 函数
	void SetSearchContent(const CString& value);
#endif // SHARED_HANDLERS
};

extern CCtrlPannelDoc* pclsCtrlPannelDocPtr;