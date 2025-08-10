
// LaserDoc.h : CLaserDoc 类的接口
//


#pragma once
#include "PylonStringHelpers.h"
#include "curve_data_cache.h"
#include "console_data.h"
#include "MainFrm.h"


class CLaserDoc : public CDocument
{
protected: // 仅从序列化创建
	CLaserDoc();
	DECLARE_DYNCREATE(CLaserDoc)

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
    int UpdateLaserdata(cledocommparams* config, CMainFrame* mainfrm);

public:
    unsigned char m_laserdata_scratching;
    unsigned char m_laserdata_updated;
    
public:
    int StartLaser(cledocommparams* config, CMainFrame* mainfrm);
    int StopLaser(cledocommparams* config, CMainFrame* mainfrm);
    unsigned char CheckLaserStatus(){return m_laserdata_scratching;}
    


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
	virtual ~CLaserDoc();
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

extern CLaserDoc* pclsLaserdoc;

