#include <vector>
#include "stdafx.h"
#include "ledo_bitmap_cache.h"
#include "sync.h"
#include "sysconf.h"

cledobitmapcachemgr bitmapcache_mgr;

cledobitmapcache::cledobitmapcache()
{
    m_strCameraName = std::string("");
    m_status = 0;
    m_imgSize = LEDO_IMAGE_SIZE_MAX;
    m_imgFreeNum = 0;
    m_id = -1;
    memset(&m_lstBitmap, 0, sizeof(struct cledobitmaplist));
    memset(&m_lstBitmapFree, 0, sizeof(struct cledobitmaplist));
    INIT_LIST_HEAD(&m_lstBitmap.head);
    INIT_LIST_HEAD(&m_lstBitmapFree.head);
    m_lstBitmap.count = 0;
    m_lstBitmap.status = 0;
    m_lstBitmapFree.count = 0;
    m_lstBitmapFree.status = 0;
    
    m_lock = CreateMutex(NULL, FALSE, NULL);
    if (!m_lock)
    {
        api_log_MsgError("Create cache MUTEX failed");
        exit(1);
    }

    m_lockfree = CreateMutex(NULL, FALSE, NULL);
    if (!m_lockfree)
    {
        CloseHandle(m_lock);
        api_log_MsgError("Create cache free MUTEX failed");
        exit(1);
    }

    prepare(REQ_BITMAP_CACHE_NODE_NUM);
    
    return;
}

cledobitmapcache::~cledobitmapcache()
{
    post();
    
    CloseHandle(m_lock);
    CloseHandle(m_lockfree);
    m_strCameraName = std::string("");
    m_status = 0;
    m_id = -1;
    
    return;
}

int cledobitmapcache::prepare(int count)
{
    int i = 0;
    struct cledobitmap* node = NULL;
    char* buffer = NULL;
    int size = sizeof(struct cledobitmap) + m_imgSize + LEDO_PATH_MAX;
    
    if (count <= 0)
    {
        return 0;
    }

    for (i = 0; i < count; i++)
    {
        buffer = (char*)malloc(size);
        if (!buffer)
        {
            api_log_MsgWarn("prepare cache: memory short, count:%d, num:%d", count, i);
            return i;
        }

        memset(buffer, 0, size);
        node = (struct cledobitmap*)buffer;
        INIT_LIST_HEAD(&node->node);
        node->data  = buffer + sizeof(struct cledobitmap);
        node->dir   = buffer + sizeof(struct cledobitmap) + m_imgSize;

        (void)WaitForSingleObject(m_lockfree, INFINITE);
        list_add_tail(&node->node, &m_lstBitmapFree.head);
        m_lstBitmapFree.count = m_lstBitmapFree.count + 1;
        m_imgFreeNum = m_imgFreeNum + 1;
        ReleaseMutex(m_lockfree);
    }

    api_log_MsgDebug("prepare cache, count:%u", i);
    return i;
}

void cledobitmapcache::post()
{
    struct cledobitmap* pos = NULL;
    struct cledobitmap* n = NULL;

    (void)WaitForSingleObject(m_lockfree, INFINITE);

    api_log_MsgDebug("destory free bitmap cache (%u:%u)", m_lstBitmapFree.count, m_imgFreeNum);
    
    list_for_each_entry_safe(pos, n, &m_lstBitmapFree.head, node, struct cledobitmap)
    {
        m_lstBitmapFree.count = m_lstBitmapFree.count - 1;
        m_imgFreeNum = m_imgFreeNum - 1;
        list_del_init(&pos->node);
        free(pos);
        pos = NULL;
    }
    ReleaseMutex(m_lockfree);

    (void)WaitForSingleObject(m_lock, INFINITE);

    api_log_MsgDebug("destory bitmap cache (%u)", m_lstBitmap.count);
    
    list_for_each_entry_safe(pos, n, &m_lstBitmap.head, node, struct cledobitmap)
    {
        m_lstBitmap.count = m_lstBitmap.count - 1;
        list_del_init(&pos->node);
        free(pos);
        pos = NULL;
    }
    ReleaseMutex(m_lock);
    
    return;
}

void cledobitmapcache::setCameraName(std::string& strCameraName)
{
    if (m_strCameraName != strCameraName)
    {
        m_strCameraName = strCameraName;
    }
    
    return;
}

std::string& cledobitmapcache::getCameraName()
{
    return m_strCameraName;
}

int cledobitmapcache::getId()
{
    return m_id;
}

void cledobitmapcache::setId(int id)
{
    m_id = id;
    return;
}

void cledobitmapcache::setStatus(unsigned char status)
{
    struct cledobitmap* node = NULL;
    
    m_status = status;
    if (m_status)
    {
        return;
    }

    m_strCameraName = std::string("");
    
    for (;;)
    {
        (void)WaitForSingleObject(m_lock, INFINITE);
        if (list_empty(&m_lstBitmap.head))
        {
            ReleaseMutex(m_lock);
            return;
        }
        
        node = list_first_entry(&m_lstBitmap.head, struct cledobitmap, node);
        list_del_init(&node->node);
        m_lstBitmap.count = m_lstBitmap.count - 1;
        m_imgFreeNum = m_imgFreeNum + 1;
        
        api_log_MsgDebug("free cache, count:%u, free:%u", m_lstBitmap.count, m_imgFreeNum);
        ReleaseMutex(m_lock);

        xfree(node);
    }
    
    return;
}

unsigned char cledobitmapcache::getStatus()
{
    return m_status;
}

struct cledobitmap* cledobitmapcache::xalloc()
{
    struct cledobitmap* node = NULL;
    int count = 0;
    
    (void)WaitForSingleObject(m_lockfree, INFINITE);
    if (list_empty(&m_lstBitmapFree.head))
    {
        ReleaseMutex(m_lockfree);

#ifdef LEDO_DEBUG
        api_log_MsgDebug("cache exhaust, alloc cache now");
        
        count = prepare(REQ_BITMAP_CACHE_NODE_NUM);
        if (0 == count)
        {
            api_log_MsgError("alloc cache node failed");
            return NULL;
        }

        return xalloc();
#else
    return NULL;
#endif
    }

    node = list_first_entry(&m_lstBitmapFree.head, struct cledobitmap, node);
    list_del_init(&node->node);
    m_lstBitmapFree.count = m_lstBitmapFree.count - 1;
    m_imgFreeNum = m_imgFreeNum - 1;
    
    api_log_MsgDebug("alloc cache node success, count:%u", m_lstBitmapFree.count);
    ReleaseMutex(m_lockfree);
    
    return node;
}

void cledobitmapcache::xfree(struct cledobitmap* node)
{
    (void)WaitForSingleObject(m_lockfree, INFINITE);
    list_add_tail(&node->node, &m_lstBitmapFree.head);
    m_lstBitmapFree.count = m_lstBitmapFree.count + 1;
    m_imgFreeNum = m_imgFreeNum + 1;
    
    api_log_MsgDebug("free cache node success, count:%u, free:%u", m_lstBitmapFree.count, m_imgFreeNum);
    ReleaseMutex(m_lockfree);

    return;
}

unsigned int cledobitmapcache::data_num()
{
    unsigned int num = 0;
    
    (void)WaitForSingleObject(m_lock, INFINITE);
    num = m_lstBitmap.count;
    ReleaseMutex(m_lock);

    return num;
}

void cledobitmapcache::push(LEDO_CAMERA_HWTYPE_E cameraType, Pylon::CPylonBitmapImage& bitmap, std::string& path, std::string& prefix)
{
    int code        = LEDO_EFAILED;
    void* dataraw   = bitmap.GetBuffer();
    int datasize    = bitmap.GetImageSize();
    uint32_t width  = bitmap.GetWidth();
    uint32_t height = bitmap.GetHeight();
    struct cledobitmap* node = NULL;
    
    node = xalloc();
    if (!node)
    {
        api_log_MsgError("push bitmap failed: memory short");
        return;
    }

    memcpy(node->data, dataraw, datasize);
    memcpy(node->dir, path.c_str(), strlen(path.c_str()) + 1);
    memcpy(node->prefix, prefix.c_str(), strlen(prefix.c_str()) + 1);

    node->vendor            = Camera_vendor_pylon;
    node->cameraType        = cameraType;
    node->size              = datasize;
    node->height            = height;
    node->width             = width;
    node->imgOrientation    = bitmap.GetOrientation();
    node->pixelType         = bitmap.GetPixelType();
    node->paddingx          = bitmap.GetPaddingX();
    GetLocalTime(&node->tmstamp);
    syncmgr.GetPile(&node->start_pile, &node->offset_pile);
    node->checkdir = syncmgr.GetCheckDirection();
    
    (void)WaitForSingleObject(m_lock, INFINITE);
    list_add_tail(&node->node, &m_lstBitmap.head);
    m_lstBitmap.count = m_lstBitmap.count + 1;

    api_log_MsgDebug("push bitmap, count:%u", m_lstBitmap.count);
    ReleaseMutex(m_lock);
    
    return;
}

void cledobitmapcache::push_hykon(LEDO_CAMERA_HWTYPE_E cameraType, unsigned char* pData,
    MV_FRAME_OUT_INFO_EX* pFrameInfo, std::string& path, std::string& prefix)
{
    int code        = LEDO_EFAILED;
    void* dataraw   = pData;
    int datasize    = pFrameInfo->nFrameLen;
    uint32_t width  = pFrameInfo->nWidth;
    uint32_t height = pFrameInfo->nHeight;
    struct cledobitmap* node = NULL;
    
    node = xalloc();
    if (!node)
    {
        api_log_MsgError("push hykon-image failed: memory short");
        return;
    }

    memcpy(node->data, dataraw, datasize);
    memcpy(node->dir, path.c_str(), strlen(path.c_str()) + 1);
    memcpy(node->prefix, prefix.c_str(), strlen(prefix.c_str()) + 1);

    node->vendor            = Camera_vendor_hykon;
    node->cameraType        = cameraType;
    node->size              = datasize;
    node->height            = height;
    node->width             = width;
    node->enPixelTypeHykon  = pFrameInfo->enPixelType;
    
    GetLocalTime(&node->tmstamp);
    syncmgr.GetPile(&node->start_pile, &node->offset_pile);
    node->checkdir = syncmgr.GetCheckDirection();

    (void)WaitForSingleObject(m_lock, INFINITE);
    list_add_tail(&node->node, &m_lstBitmap.head);
    m_lstBitmap.count = m_lstBitmap.count + 1;

    api_log_MsgDebug("push hykon-image, count:%u", m_lstBitmap.count);
    ReleaseMutex(m_lock);
    return;
}

struct cledobitmap* cledobitmapcache::pop()
{
    struct cledobitmap* node = NULL;
    
    (void)WaitForSingleObject(m_lock, INFINITE);
    if (list_empty(&m_lstBitmap.head))
    {
        ReleaseMutex(m_lock);
        return NULL;
    }

    node = list_first_entry(&m_lstBitmap.head, struct cledobitmap, node);
    list_del_init(&node->node);
    m_lstBitmap.count = m_lstBitmap.count - 1;

    api_log_MsgDebug("pop bitmap, count:%u", m_lstBitmap.count);
    
    ReleaseMutex(m_lock);

    return node;
}

typedef struct _tag_CACHE_ENTRY_CTXT_S
{
    char* buffer;
    int size;
}CACHE_ENTRY_CTXT_S;

//#define LEDO_WRITE_PYLON
//#define HAVE_WRITE_HYKON
//#define HAVE_SAVEAS_BITMAP
#define HAVE_WRITE_HYKON_CV

#include <opencv2/opencv.hpp>
#include "LedoViewerDoc.h"
static int cacheBitmapSave2Disk(char* data, int len, void* ctxt)
{
    struct cledobitmap* bitmap = (struct cledobitmap*)data;
    CACHE_ENTRY_CTXT_S* ud = (CACHE_ENTRY_CTXT_S*)ctxt;
    FILE* fp = NULL;
    
#ifdef LEDO_DEBUG
    api_log_MsgDebug("save bitmap to disk");
    api_log_MsgDebug("imgFmt          : %d", bitmap->imgFmt);
    api_log_MsgDebug("dir             : %s", bitmap->dir);
    api_log_MsgDebug("size            : %d", bitmap->size);
    api_log_MsgDebug("pixelType       : %d", bitmap->pixelType);
    api_log_MsgDebug("width           : %u", bitmap->width);
    api_log_MsgDebug("height          : %u", bitmap->height);
    api_log_MsgDebug("paddingx        : %u", bitmap->paddingx);
    api_log_MsgDebug("imgOrientation  : %d", bitmap->imgOrientation);
    api_log_MsgDebug("prefix          : %s", bitmap->prefix);
    
    api_log_MsgDebug("timestamp       : %04d:%02d:%02d %02d:%02d:%02d",
        bitmap->tmstamp.wYear, bitmap->tmstamp.wMonth, bitmap->tmstamp.wDay,
        bitmap->tmstamp.wHour, bitmap->tmstamp.wMinute, bitmap->tmstamp.wSecond);
#endif

    char strFileName[256] = {0};
    int offset = 0;
    int maxsize = sizeof(strFileName) - 2;
    char strIndexName[256] = {0};

    __int64 this_start_pile = bitmap->start_pile;
    __int64 this_offset_pile = bitmap->offset_pile;
    __int64 last_start_pile = 0;
    __int64 last_offset_pile = 0;

    int delta = 2;
    if (Camera_vendor_pylon == bitmap->vendor)
    {
        delta *= LEDO_Camera_front_to_bottom_bitmap_nr;
    }
    
    enum LedoCheckDirection checkdir = bitmap->checkdir;
    if (LedoCheckDirectionDn != checkdir)
    {
        //递增
        if (0 == this_offset_pile)
        {
            last_offset_pile = 1000 - delta;
            last_start_pile = this_start_pile - 1;
        }
        else
        {
            last_offset_pile = this_offset_pile - delta;
            last_start_pile = this_start_pile;
        }
    }
    else
    {
        //递减
        last_offset_pile = this_offset_pile + delta;
        last_start_pile = this_start_pile + last_offset_pile / 1000;
        last_offset_pile %= 1000;
    }
    
#ifdef HAVE_SAVEAS_BITMAP
    offset = _snprintf(strFileName, maxsize, "%04d%02d%02d-%02d%02d%02d-%03d.bmp",
        bitmap->tmstamp.wYear, bitmap->tmstamp.wMonth, bitmap->tmstamp.wDay,
        bitmap->tmstamp.wHour, bitmap->tmstamp.wMinute, bitmap->tmstamp.wSecond,
        bitmap->tmstamp.wMilliseconds);
#else
    offset = _snprintf(strFileName, maxsize, "%04d%02d%02d-%02d%02d%02d-%03d.jpg",
        bitmap->tmstamp.wYear, bitmap->tmstamp.wMonth, bitmap->tmstamp.wDay,
        bitmap->tmstamp.wHour, bitmap->tmstamp.wMinute, bitmap->tmstamp.wSecond,
        bitmap->tmstamp.wMilliseconds);
#endif
    if (offset <= 0 || offset == maxsize)
    {
        api_log_MsgError("bitmap savedisk failed, offset:%d, maxsize:%d", offset, maxsize);
        return LEDO_EIO;
    }

    offset = _snprintf(strIndexName, maxsize, "%s%s%lld+%lld->01->%s",
            bitmap->prefix, (strlen(bitmap->prefix))? "->" : "",
            last_start_pile, last_offset_pile, strFileName);
    if (offset <= 0 || offset == maxsize)
    {
        api_log_MsgError("bitmap IndexName savedisk failed, offset:%d, maxsize:%d", offset, maxsize);
        return LEDO_EIO;
    }


    std::string strFullPathName = std::string(bitmap->dir) + std::string("\\01\\") + std::string(strFileName);
    if (!PathIsDirectory(CString(bitmap->dir)))
    {
        CreateDirectory(CString(bitmap->dir), NULL);
    }

    /* 通过opencv存储图片,解决中文路径存储问题 */
    if (Camera_vendor_hykon == bitmap->vendor)
    {
    #ifdef HAVE_WRITE_HYKON_CV
        int quality = inst_cledosysparamsmgr.GetHykonImageQuality();
        cv::Mat cvImage;
        
        #ifdef HYKON_SIM
            cvImage = cv::Mat(bitmap->height, bitmap->width, CV_8UC3, (unsigned char*)bitmap->data);
        #else
            cvImage = cv::Mat(bitmap->height, bitmap->width, CV_8UC1, (unsigned char*)bitmap->data);
        #endif
        
        std::vector<int> cparams;
        cparams.clear();
        cparams.push_back(CV_IMWRITE_JPEG_QUALITY);
        cparams.push_back(quality);
        
        cv::imwrite(strFullPathName, cvImage, cparams);
        goto next;
        
    #elif defined(HAVE_WRITE_HYKON)
        MV_SAVE_IMG_TO_FILE_PARAM stSaveFileParam;
        memset(&stSaveFileParam, 0, sizeof(MV_SAVE_IMG_TO_FILE_PARAM));

        #ifdef HAVE_SAVEAS_BITMAP
            stSaveFileParam.enImageType = MV_Image_Bmp;
        #else
            stSaveFileParam.nQuality = 99;
            stSaveFileParam.enImageType = MV_Image_Jpeg;
        #endif
        
        stSaveFileParam.enPixelType = bitmap->enPixelTypeHykon;
        stSaveFileParam.nWidth      = bitmap->width;
        stSaveFileParam.nHeight     = bitmap->height;
        stSaveFileParam.nDataLen    = bitmap->size;
        stSaveFileParam.pData       = (unsigned char*)bitmap->data;
        stSaveFileParam.iMethodValue= 2; //插值方法 0-快速 1-均衡 2-最优（其它值默认为最优） 
        sprintf_s(stSaveFileParam.pImagePath, 256, "%s", strFullPathName.c_str());

        extern CLedoViewerDoc* pclsLedoViewerDocHykonPtr;
        if (pclsLedoViewerDocHykonPtr)
        {
            void* hDevHandle = pclsLedoViewerDocHykonPtr->m_cameraHykon.GethDevHandle();
            int status = MV_CC_SaveImageToFile(hDevHandle, &stSaveFileParam);
            if (MV_OK != status)
            {
                api_log_MsgWarn("save bitmap (%s) to disk failed, status:0x%x", strFullPathName.c_str(), status);
                return 0;
            }
            
            goto next;
        }
        else
        {
            api_log_MsgWarn("no save bitmap (%s) to disk", strFullPathName.c_str());
        }
    #else
        MV_SAVE_IMAGE_PARAM_EX  stSaveParam;
        memset(&stSaveParam, 0, sizeof(MV_SAVE_IMAGE_PARAM_EX));
        
        #ifdef HAVE_SAVEAS_BITMAP
            stSaveParam.enImageType = MV_Image_Bmp;
        #else
            stSaveParam.nJpgQuality = 99;
            stSaveParam.enImageType = MV_Image_Jpeg;
        #endif
        
        stSaveParam.enPixelType = bitmap->enPixelTypeHykon;
        stSaveParam.nWidth      = bitmap->width;
        stSaveParam.nHeight     = bitmap->height;
        stSaveParam.nDataLen    = bitmap->size;
        stSaveParam.pData       = (unsigned char*)bitmap->data;
        stSaveParam.pImageBuffer = (unsigned char*)bitmap->data;
        stSaveParam.nBufferSize = ud->size;
        stSaveParam.iMethodValue= 2; //插值方法 0-快速 1-均衡 2-最优（其它值默认为最优） 
        
        extern CLedoViewerDoc* pclsLedoViewerDocHykonPtr;
        if (pclsLedoViewerDocHykonPtr)
        {
            void* hDevHandle = pclsLedoViewerDocHykonPtr->m_cameraHykon.GethDevHandle();
            int status = MV_CC_SaveImageEx2(hDevHandle, &stSaveParam);
            if (MV_OK != status)
            {
                api_log_MsgWarn("MV_CC_SaveImageEx2 (%s) to disk failed, status:0x%x", strFullPathName.c_str(), status);
                return 0;
            }

            FILE* fp = fopen(strFullPathName.c_str(), "wb");
            if (NULL == fp)
            {
                api_log_MsgWarn("save hykon bitmap (%s) to disk failed", strFullPathName.c_str());
                return 0;
            }

            (void)fwrite(stSaveParam.pImageBuffer, 1, stSaveParam.nImageLen, fp);
            (void)fclose(fp);
            
            goto next;
        }
        else
        {
            api_log_MsgWarn("no save bitmap (%s) to disk", strFullPathName.c_str());
        }
    #endif
        
        return 0;
    }
    
    if (Camera_vendor_pylon == bitmap->vendor)
    {
    #ifndef LEDO_WRITE_PYLON
        cv::Mat cvImage;

        if (LEDO_CAMERA_USB == bitmap->cameraType)
        {
            cvImage = cv::Mat(bitmap->height, bitmap->width, CV_8UC1, (unsigned char*)bitmap->data);
        }
        else if (LEDO_CAMERA_GIGE == bitmap->cameraType)
        {
            cvImage = cv::Mat(bitmap->height, bitmap->width, CV_8UC3, (unsigned char*)bitmap->data);
        }
        else
        {
            api_log_MsgWarn("unknwon cameratype:%d, save image failed", bitmap->cameraType);
            return LEDO_EUNEXPECTED;
        }

        cv::Mat cvImageFlip;
        cv::flip(cvImage, cvImageFlip, 0);
        cv::imwrite(strFullPathName, cvImageFlip);
    #else
        try
        {
            Pylon::CImagePersistence::Save(bitmap->imgFmt, strFullPathName.c_str(),
                (const void*)bitmap->data, bitmap->size, bitmap->pixelType,
                bitmap->width, bitmap->height, 0, bitmap->imgOrientation);
        }
        catch(const Pylon::GenericException& e)
        {
            api_log_MsgWarn("save bitmap (%s) to disk failed, what:%s", strFullPathName.c_str(), e.what());
        }
    #endif

        goto next;
    }

    return 0;
    
next:
    //操作记录到文件
    std::string strRecordFileName = std::string(bitmap->dir) + std::string("\\fileindex.txt");
    fp = fopen(strRecordFileName.c_str(), "a+");
    if (!fp)
    {
        api_log_MsgWarn("record %s to %s failed", strIndexName, strRecordFileName.c_str());
        return 0;
    }

    //std::string strFileNameln = std::string(strFileName) + std::string("\n");
    strIndexName[offset] = '\n';
    offset++;
    strIndexName[offset] = '\0';
    
    if (1 != fwrite(strIndexName, offset, 1, fp))
    {
        fclose(fp);
        api_log_MsgWarn("write record %s to %s failed", strIndexName, strRecordFileName.c_str());
        return 0;
    }
    fclose(fp);
    
    api_log_MsgDebug("write record %s to %s success", strIndexName, strRecordFileName.c_str());
    return LEDO_ESUCCESS;
}

static void cacheEntryExit(void* cacheinfoptr, unsigned char force)
{
    BITMAP_CACHE_THREAD_INFO_S* cacheinfo = (BITMAP_CACHE_THREAD_INFO_S*)cacheinfoptr;
    DWORD code = WAIT_FAILED;
    DWORD processId = GetCurrentProcessId();
    DWORD taskId = GetCurrentThreadId();
    unsigned char status = 0;
    unsigned int ref = 0;

    code = WaitForSingleObject(cacheinfo->lock, INFINITE);
    if (WAIT_OBJECT_0 != code)
    {
        return;
    }

    cacheinfo->stop = (force)? KILL_THREAD_FORCE : KILL_THREAD_GRACEFULLY;
    cacheinfo->ref = (cacheinfo->ref > 0)? cacheinfo->ref - 1 : 0;
    ref = cacheinfo->ref;

    (void)ReleaseMutex(cacheinfo->lock);

    if (!ref)
    {
        if (force)
        {
            (void)CloseHandle(cacheinfo->thread->lock);
            free(cacheinfo->thread);
            cacheinfo->thread = NULL;
        }
        
        (void)CloseHandle(cacheinfo->lock);
        cacheinfo->lock = NULL;
        free(cacheinfo);
    }

    api_log_MsgDebug("order bitmap cache entry exit, ref:%u", ref);
    return;
}

static unsigned __cdecl cacheEntry(void* cacheinfoptr)
{
    BITMAP_CACHE_THREAD_INFO_S* cacheinfo = (BITMAP_CACHE_THREAD_INFO_S*)cacheinfoptr;
    cledobitmapcache* cache = cacheinfo->cache;
    DWORD code = WAIT_FAILED;
    DWORD processId = GetCurrentProcessId();
    DWORD taskId = GetCurrentThreadId();
    unsigned char stop = 0;
    unsigned int ref = 0;
    unsigned int size = 0;
    char* ptr = NULL;
    struct cledobitmap* bitmap = NULL;
    unsigned long count = 0;

    api_log_MsgInfo("bitmap cache (%d) thread (%ld) is running", cache->getId(), taskId);
    
    for (;;)
    {
        code = WaitForSingleObject(cacheinfo->lock, INFINITE);
        if (WAIT_OBJECT_0 != code)
        {
            break;
        }

        stop = cacheinfo->stop;
        (void)ReleaseMutex(cacheinfo->lock);

        if (stop)
        {
            api_log_MsgDebug("bitmap cache entry (%d) ordered terminate", cache->getId());
            break;
        }

        bitmap = cache->pop();
        if (NULL == bitmap)
        {
            Sleep(25);
            continue;
        }

        //存储图片
        if (cacheinfo->callback)
        {
            (void)cacheinfo->callback((char*)bitmap, sizeof(struct cledobitmap), cacheinfo->context);
        }
        
        cache->xfree(bitmap);
        bitmap = NULL;

        count++;
        api_log_MsgDebug("bitmap bitmap count:%lu", count);
    }

    code = WaitForSingleObject(cacheinfo->lock, INFINITE);
    if (WAIT_OBJECT_0 != code)
    {
        api_log_MsgDebug("terminate bitmap cache entry (%d) NOT gracefully", cache->getId());
        return 0;
    }

    cacheinfo->ref = (cacheinfo->ref > 0)? cacheinfo->ref - 1 : 0;
    ref = cacheinfo->ref;

    api_log_MsgDebug("bitmap cache entry (%d) reference (%u)", cache->getId(), ref);
    (void)ReleaseMutex(cacheinfo->lock);

    if (!ref)
    {
        if (KILL_THREAD_FORCE == stop)
        {
            (void)CloseHandle(cacheinfo->thread->lock);
            free(cacheinfo->thread);
            cacheinfo->thread = NULL;
        }
        
        (void)CloseHandle(cacheinfo->lock);
        cacheinfo->lock = NULL;
        free(cacheinfo);
        api_log_MsgDebug("release bitmap cache entry (%d) resource", cache->getId());
    }

    api_log_MsgDebug("terminate bitmap cache entry (%d) gracefully", cache->getId());
    return 0;
}

int cledobitmapcachemgr::init()
{
    int i = 0;
    BITMAP_CACHE_THREAD_INFO_S* threadinfo = NULL;
    int bufsize = LEDO_IMAGE_SIZE_MAX;
    CACHE_ENTRY_CTXT_S* ctxt = NULL;
    
    for (i = 0; i < LEDO_BITMAP_CACHE_MAX; i++)
    {
        threadinfo = (BITMAP_CACHE_THREAD_INFO_S*)malloc(sizeof(BITMAP_CACHE_THREAD_INFO_S)
            + sizeof(CACHE_ENTRY_CTXT_S) + bufsize);
        if (NULL == threadinfo)
        {
            api_log_MsgError("alloc bitmap threadinfo failed");
            goto mem_short;
        }
        memset(threadinfo, 0, sizeof(BITMAP_CACHE_THREAD_INFO_S)+ sizeof(CACHE_ENTRY_CTXT_S) + bufsize);
        ctxt = (CACHE_ENTRY_CTXT_S*)(threadinfo + 1);
        ctxt->buffer = (char*)(ctxt + 1);
        ctxt->size = bufsize;
        threadinfo->context = (void*)ctxt;
        m_cache_thread_info[i] = threadinfo;
    }
    
    for (i = 0; i < LEDO_BITMAP_CACHE_MAX; i++)
    {
        threadinfo = m_cache_thread_info[i];
        threadinfo->ref  = 2;
        threadinfo->lock = CreateMutex(NULL, FALSE, NULL);
        if (NULL == threadinfo->lock)
        {
            api_log_MsgError("init bitmap threadinfo MUTEX for (%d) failed", i);
            goto failed;
        }
    }

    api_log_MsgDebug("init bitmap threadinfo success");
    return LEDO_ESUCCESS;

mem_short:
    for (; i >= 0; i--)
    {
        free(m_cache_thread_info[i]);
        m_cache_thread_info[i] = NULL;
    }
    return LEDO_ENOMEM;
    
failed:
    for (i = 0; i < LEDO_BITMAP_CACHE_MAX; i++)
    {
        threadinfo = m_cache_thread_info[i];
        if (threadinfo->lock)
        {
            CloseHandle(threadinfo->lock);
            threadinfo->lock = NULL;
        }
        free(m_cache_thread_info[i]);
        m_cache_thread_info[i] = NULL;
    }
    
    return LEDO_EFAULT;
}

int cledobitmapcachemgr::run()
{
    int i = 0;
    BITMAP_CACHE_THREAD_INFO_S* threadinfo = NULL;
    int code = LEDO_EFAILED;
    
    for (i = 0; i < LEDO_BITMAP_CACHE_MAX; i++)
    {
        threadinfo = m_cache_thread_info[i];
        threadinfo->callback = cacheBitmapSave2Disk;
        threadinfo->cache = &m_caches[i];
        threadinfo->cache->setId(i);
        threadinfo->cache->setStatus(0);
        
        code = start_Thread(NULL, 0, cacheEntry, threadinfo, cacheEntryExit, &threadinfo->thread);
        if (code)
        {
            api_log_MsgError("start bitmap cache thread for (%d) failed", i);
            bitmapcache_mgr.xfree(i);
            threadinfo->cache = NULL;
            CloseHandle(threadinfo->lock);
            threadinfo->lock = NULL;
            
            goto failed;
        }

        api_log_MsgDebug("start bitmap cache thread (%ld) for (%d) success", threadinfo->thread->taskId, i);
    }

    api_log_MsgDebug("start bitmap cache thread all success");
    return LEDO_ESUCCESS;

failed:
    for (; i >=0; i--)
    {
        threadinfo = m_cache_thread_info[i];
        stop_Thread(&threadinfo->thread, 1);
        bitmapcache_mgr.xfree(i);
    }
    
    for (i = 0; i < LEDO_BITMAP_CACHE_MAX; i++)
    {
        threadinfo = m_cache_thread_info[i];
        if (threadinfo->lock)
        {
            CloseHandle(threadinfo->lock);
            threadinfo->lock = NULL;
        }
        free(m_cache_thread_info[i]);
        m_cache_thread_info[i] = NULL;
    }
    
    return LEDO_EFAULT;
}

cledobitmapcachemgr::cledobitmapcachemgr()
{
    int code = LEDO_EFAILED;
    int i = 0;
    
    for (i = 0; i < LEDO_BITMAP_CACHE_MAX; i++)
    {
        m_cache_thread_info[i] = NULL;
    }
    
    m_lock = CreateMutex(NULL, FALSE, NULL);
    if (!m_lock)
    {
        api_log_MsgError("create bitmapcachemgr MUTEX failed");
        exit(1);
    }

    code = init();
    if (LEDO_ESUCCESS != code)
    {
        CloseHandle(m_lock);
        api_log_MsgError("init bitmap threadinfo failed, code:%d", code);
        exit(1);
    }

    code = run();
    if (LEDO_ESUCCESS != code)
    {
        CloseHandle(m_lock);
        api_log_MsgError("run bitmap thread failed, code:%d", code);
        exit(1);
    }
}

void cledobitmapcachemgr::kill()
{
    int i = 0;
    BITMAP_CACHE_THREAD_INFO_S* threadinfo = NULL;
    int code = LEDO_EFAILED;
    
    for (i = 0; i < LEDO_BITMAP_CACHE_MAX; i++)
    {
        threadinfo = m_cache_thread_info[i];
        
        api_log_MsgDebug("kill bitmap cache thread (%ld) for (%d)", threadinfo->thread->taskId, threadinfo->cache->getId());
        
        threadinfo->cache->setStatus(0);
        stop_Thread(&threadinfo->thread, 0);
        threadinfo->cache = NULL;
        threadinfo = NULL;
        
        free(m_cache_thread_info[i]);
        m_cache_thread_info[i] = NULL;
    }

    api_log_MsgDebug("kill bitmap cache thread all success");
    return;
}

cledobitmapcachemgr::~cledobitmapcachemgr()
{
    kill();
    
    CloseHandle(m_lock);
    return;
}

void cledobitmapcachemgr::xfree(int id)
{
    cledobitmapcache* cache = NULL;
    int i = 0;
    
    (void)WaitForSingleObject(m_lock, INFINITE);
    for (i = 0; i < LEDO_BITMAP_CACHE_MAX; i++)
    {
        cache = &m_caches[i];
        if (id != cache->getId())
        {
            continue;
        }

        cache->setStatus(0);

        api_log_MsgDebug("cachemgr xfree cachebitmap (%d) for camera (%s) success", cache->getId(), cache->getCameraName().c_str());
        ReleaseMutex(m_lock);
        return;
    }
    ReleaseMutex(m_lock);
    return;
}

cledobitmapcache* cledobitmapcachemgr::xalloc(std::string& cameraName)
{
    cledobitmapcache* cache = NULL;
    int i = 0;
    
    (void)WaitForSingleObject(m_lock, INFINITE);
    for (i = 0; i < LEDO_BITMAP_CACHE_MAX; i++)
    {
        cache = &m_caches[i];
        if (cache->getStatus())
        {
            continue;
        }

        cache->setStatus(1);
        cache->setCameraName(cameraName);
        ReleaseMutex(m_lock);

        api_log_MsgDebug("cachemgr xalloc cachebitmap (%d) for camera (%s) success", cache->getId(), cameraName.c_str());
        return cache;
    }
    ReleaseMutex(m_lock);
    
    return NULL;
}

void cledobitmapcachemgr::xfree(std::string& cameraName)
{
    cledobitmapcache* cache = NULL;
    int i = 0;
    
    (void)WaitForSingleObject(m_lock, INFINITE);
    for (i = 0; i < LEDO_BITMAP_CACHE_MAX; i++)
    {
        cache = &m_caches[i];
        if (cameraName != cache->getCameraName())
        {
            continue;
        }

        cache->setStatus(0);
        ReleaseMutex(m_lock);
        
        return;
    }
    ReleaseMutex(m_lock);
    
    return;
}

