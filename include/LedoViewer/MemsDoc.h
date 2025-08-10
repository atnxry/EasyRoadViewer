
// MemsDoc.h : CMemsDoc 类的接口
//


#pragma once
#include "PylonStringHelpers.h"
#include "curve_data_cache.h"
#include "console_data.h"
#include "MainFrm.h"

class CMemsDoc : public CDocument
{
protected: // 仅从序列化创建
	CMemsDoc();
	DECLARE_DYNCREATE(CMemsDoc)

public:
    std::string m_curveName;
    curvedatacache* m_curvedatacache;
    curvedatacache* m_curveshowcache;
    bool m_openFailed;
    void* m_threadinfo;

public:
    curvedatacache* Getcurveshowcache(){return m_curveshowcache;}
    
public:
    int WakeupCacheThread(std::string& cacheName);
    void SleepCacheThread();
    int StartThread();
    int UpdateMemsdata(cledocommparams* config, CMainFrame* mainfrm);

public:
    unsigned char m_memsdata_scratching;
    unsigned char m_memsdata_updated;
    
public:
    int StartMems(cledocommparams* config, CMainFrame* mainfrm);
    int StopMems(cledocommparams* config, CMainFrame* mainfrm);
    unsigned char CheckMemsStatus(){return m_memsdata_scratching;}
    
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

public:
    virtual void OnCloseDocument();

// 实现
public:
	virtual ~CMemsDoc();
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

extern CMemsDoc* pclsMemsdoc;

