#include "stdafx.h"
#include "curve_data_cache.h"
#include "sync.h"

#ifdef SHOW_LASER_MEMS
curvedatacachemgr curvedatacache_mgr;
#endif

curvedatacache::curvedatacache()
{
    m_strCacheName = std::string("");
    m_status = 0;
    m_curvedataSize = sizeof(struct memscurvedata);//LEDO_CURVE_DATA_SIZE_MAX;
    m_curvedataFreeNum = 0;
    m_id = -1;
    memset(&m_lst_curvedata, 0, sizeof(struct curvedatalist));
    memset(&m_lst_curvedataFree, 0, sizeof(struct curvedatalist));
    INIT_LIST_HEAD(&m_lst_curvedata.head);
    INIT_LIST_HEAD(&m_lst_curvedataFree.head);
    m_lst_curvedata.count = 0;
    m_lst_curvedata.status = 0;
    m_lst_curvedataFree.count = 0;
    m_lst_curvedataFree.status = 0;
    
    m_lock = CreateMutex(NULL, FALSE, NULL);
    if (!m_lock)
    {
        api_log_MsgError("Create curve cache MUTEX failed");
        exit(1);
    }

    m_lockfree = CreateMutex(NULL, FALSE, NULL);
    if (!m_lockfree)
    {
        CloseHandle(m_lock);
        api_log_MsgError("Create curve cache free MUTEX failed");
        exit(1);
    }

    prepare(REQ_CURVE_CACHE_NODE_NUM);
    
    return;
}

curvedatacache::~curvedatacache()
{
    post();
    
    CloseHandle(m_lock);
    CloseHandle(m_lockfree);
    m_strCacheName = std::string("");
    m_status = 0;
    m_id = -1;
    
    return;
}

int curvedatacache::prepare(int count)
{
    int i = 0;
    struct curvedata* node = NULL;
    char* buffer = NULL;
    int size = sizeof(struct curvedata) + m_curvedataSize + LEDO_PATH_MAX;
    
    if (count <= 0)
    {
        return 0;
    }

    for (i = 0; i < count; i++)
    {
        buffer = (char*)malloc(size);
        if (!buffer)
        {
            api_log_MsgWarn("prepare curve cache: memory short, count:%d, num:%d", count, i);
            return i;
        }

        memset(buffer, 0, size);
        node = (struct curvedata*)buffer;
        INIT_LIST_HEAD(&node->node);
        node->data  = buffer + sizeof(struct curvedata);
        node->dir   = buffer + sizeof(struct curvedata) + m_curvedataSize;

        (void)WaitForSingleObject(m_lockfree, INFINITE);
        list_add_tail(&node->node, &m_lst_curvedataFree.head);
        m_lst_curvedataFree.count = m_lst_curvedataFree.count + 1;
        m_curvedataFreeNum = m_curvedataFreeNum + 1;
        ReleaseMutex(m_lockfree);
    }

    api_log_MsgDebug("prepare curve cache, count:%u", i);
    return i;
}

void curvedatacache::post()
{
    struct curvedata* pos = NULL;
    struct curvedata* n = NULL;

    (void)WaitForSingleObject(m_lockfree, INFINITE);

    api_log_MsgDebug("destory free curve cache (%u:%u)", m_lst_curvedataFree.count, m_curvedataFreeNum);
    
    list_for_each_entry_safe(pos, n, &m_lst_curvedataFree.head, node, struct curvedata)
    {
        m_lst_curvedataFree.count = m_lst_curvedataFree.count - 1;
        m_curvedataFreeNum = m_curvedataFreeNum - 1;
        list_del_init(&pos->node);
        free(pos);
        pos = NULL;
    }
    ReleaseMutex(m_lockfree);

    (void)WaitForSingleObject(m_lock, INFINITE);

    api_log_MsgDebug("destory curve cache (%u)", m_lst_curvedata.count);
    
    list_for_each_entry_safe(pos, n, &m_lst_curvedata.head, node, struct curvedata)
    {
        m_lst_curvedata.count = m_lst_curvedata.count - 1;
        list_del_init(&pos->node);
        free(pos);
        pos = NULL;
    }
    ReleaseMutex(m_lock);
    
    return;
}

void curvedatacache::setCacheName(std::string& strCacheName)
{
    if (m_strCacheName != strCacheName)
    {
        m_strCacheName = strCacheName;
    }
    
    return;
}

std::string& curvedatacache::getCacheName()
{
    return m_strCacheName;
}

int curvedatacache::getId()
{
    return m_id;
}

void curvedatacache::setId(int id)
{
    m_id = id;
    return;
}

void curvedatacache::setStatus(unsigned char status)
{
    struct curvedata* node = NULL;
    
    m_status = status;
    if (m_status)
    {
        return;
    }

    m_strCacheName = std::string("");
    
    for (;;)
    {
        (void)WaitForSingleObject(m_lock, INFINITE);
        if (list_empty(&m_lst_curvedata.head))
        {
            ReleaseMutex(m_lock);
            return;
        }
        
        node = list_first_entry(&m_lst_curvedata.head, struct curvedata, node);
        list_del_init(&node->node);
        m_lst_curvedata.count = m_lst_curvedata.count - 1;
        m_curvedataFreeNum = m_curvedataFreeNum + 1;
        
        api_log_MsgDebug("free curve cache, count:%u, free:%u", m_lst_curvedata.count, m_curvedataFreeNum);
        ReleaseMutex(m_lock);

        xfree(node);
    }
    
    return;
}

unsigned char curvedatacache::getStatus()
{
    return m_status;
}

struct curvedata* curvedatacache::xalloc(int data_type)
{
    struct curvedata* node = NULL;
    int count = 0;
    
    (void)WaitForSingleObject(m_lockfree, INFINITE);
    if (list_empty(&m_lst_curvedataFree.head))
    {
        ReleaseMutex(m_lockfree);

        //if (CURVE_data_UpdateLASERMEMS != data_type)
        {
            count = prepare(REQ_BITMAP_CACHE_NODE_NUM);
            if (0 == count)
            {
                api_log_MsgError("alloc curve cache node failed");
                return NULL;
            }

            //api_log_MsgInfo("curve cache exhaust, alloc cache now, data_type:%d", data_type);
            return xalloc(data_type);
        }

        //return NULL;
    }

    node = list_first_entry(&m_lst_curvedataFree.head, struct curvedata, node);
    list_del_init(&node->node);
    m_lst_curvedataFree.count = m_lst_curvedataFree.count - 1;
    m_curvedataFreeNum = m_curvedataFreeNum - 1;
    
    api_log_MsgDebug("alloc curve cache node success, count:%u", m_lst_curvedataFree.count);
    ReleaseMutex(m_lockfree);
    
    return node;
}

void curvedatacache::xfree(struct curvedata* node)
{
    (void)WaitForSingleObject(m_lockfree, INFINITE);
    list_add_tail(&node->node, &m_lst_curvedataFree.head);
    m_lst_curvedataFree.count = m_lst_curvedataFree.count + 1;
    m_curvedataFreeNum = m_curvedataFreeNum + 1;
    
    api_log_MsgDebug("free curve cache node success, count:%u, free:%u", m_lst_curvedataFree.count, m_curvedataFreeNum);
    ReleaseMutex(m_lockfree);

    return;
}

unsigned int curvedatacache::data_num()
{
    unsigned int num = 0;
    
    (void)WaitForSingleObject(m_lock, INFINITE);
    num = m_lst_curvedata.count;
    ReleaseMutex(m_lock);

    return num;
}

__int64 curvedatacache::top_preref()
{
    __int64 preref = 0;
    struct curvedata* node = NULL;
    
    (void)WaitForSingleObject(m_lock, INFINITE);
    if (list_empty(&m_lst_curvedata.head))
    {
        ReleaseMutex(m_lock);
        return -1;
    }

    node = list_first_entry(&m_lst_curvedata.head, struct curvedata, node);
    preref = node->preref;
    ReleaseMutex(m_lock);

    return preref;
}

__int64 curvedatacache::top_ref()
{
    __int64 ref = 0;
    struct curvedata* node = NULL;
    
    (void)WaitForSingleObject(m_lock, INFINITE);
    if (list_empty(&m_lst_curvedata.head))
    {
        ReleaseMutex(m_lock);
        return -1;
    }

    node = list_first_entry(&m_lst_curvedata.head, struct curvedata, node);
    ref = node->ref;
    ReleaseMutex(m_lock);

    return ref;
}

int curvedatacache::push(int data_type, void* data, int size, std::string& path,
    std::string& prefix, __int64 preref, double speed_mean, __int64 ref)
{
    int code = LEDO_EFAILED;
    struct curvedata* node = NULL;
    
    node = xalloc(data_type);
    if (!node)
    {
        api_log_MsgError("push bitmap failed: memory short");
        return LEDO_ENOMEM;
    }

    node->data_type = data_type;
    memcpy(node->data, data, size);
    memcpy(node->dir, path.c_str(), strlen(path.c_str()) + 1);
    memcpy(node->prefix, prefix.c_str(), strlen(prefix.c_str()) + 1);

    GetLocalTime(&node->tmstamp);
    syncmgr.GetPile(&node->start_pile, &node->offset_pile);

    node->preref = preref;
    node->ref = ref;
    node->speed_mean = speed_mean;
    
    (void)WaitForSingleObject(m_lock, INFINITE);
    list_add_tail(&node->node, &m_lst_curvedata.head);
    m_lst_curvedata.count = m_lst_curvedata.count + 1;
    api_log_MsgDebug("push curve, data_type:%d, count:%u, preref:%ld, ref:%ld", data_type, m_lst_curvedata.count,
        preref, ref);
    ReleaseMutex(m_lock);
    
    return LEDO_ESUCCESS;
}

struct curvedata* curvedatacache::pop()
{
    struct curvedata* node = NULL;
    
    (void)WaitForSingleObject(m_lock, INFINITE);
    if (list_empty(&m_lst_curvedata.head))
    {
        ReleaseMutex(m_lock);
        return NULL;
    }

    node = list_first_entry(&m_lst_curvedata.head, struct curvedata, node);
    list_del_init(&node->node);
    m_lst_curvedata.count = m_lst_curvedata.count - 1;

    api_log_MsgDebug("pop curve, count:%u", m_lst_curvedata.count);
    
    ReleaseMutex(m_lock);

    return node;
}

static int curvecachedataSave2Disk(char* data, int len, void* ctxt)
{
    struct curvedata* node = (struct curvedata*)data;

    if (CURVE_data_MEMS == node->data_type)
    {
        struct memscurvedata* acc = (struct memscurvedata*)node->data;

        api_log_MsgDebug("");
        api_log_MsgDebug("data_type  : %d", node->data_type);
        api_log_MsgDebug("size       : %d", node->size);
        api_log_MsgDebug("dir        : %s", node->dir);
        api_log_MsgDebug("prefix     : %s", node->prefix);
        api_log_MsgDebug("x          : %f", acc->x);
        api_log_MsgDebug("y          : %f", acc->y);
        api_log_MsgDebug("z          : %f", acc->z);
        api_log_MsgDebug("timestamp  : %04d-%02d-%02d %02d:%02d:%02d",
            node->tmstamp.wYear, node->tmstamp.wMonth, node->tmstamp.wDay,
            node->tmstamp.wHour, node->tmstamp.wMinute, node->tmstamp.wSecond);

        return 0;
    }

    if (CURVE_data_LASER == node->data_type)
    {
        struct lasercurvedata* acc = (struct lasercurvedata*)node->data;

        api_log_MsgDebug("");
        api_log_MsgDebug("data_type  : %d", node->data_type);
        api_log_MsgDebug("size       : %d", node->size);
        api_log_MsgDebug("dir        : %s", node->dir);
        api_log_MsgDebug("prefix     : %s", node->prefix);
        api_log_MsgDebug("dis        : %f", acc->dis);
        api_log_MsgDebug("timestamp  : %04d-%02d-%02d %02d:%02d:%02d",
            node->tmstamp.wYear, node->tmstamp.wMonth, node->tmstamp.wDay,
            node->tmstamp.wHour, node->tmstamp.wMinute, node->tmstamp.wSecond);


        return 0;
    }
    
    return LEDO_ESUCCESS;
}

static void curvecacheEntryExit(void* cacheinfoptr, unsigned char force)
{
    CURVEDATA_CACHE_THREAD_INFO_S* cacheinfo = (CURVEDATA_CACHE_THREAD_INFO_S*)cacheinfoptr;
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

    api_log_MsgDebug("order curvedata cache entry exit, ref:%u", ref);
    return;
}

static unsigned __cdecl curvecacheEntry(void* cacheinfoptr)
{
    CURVEDATA_CACHE_THREAD_INFO_S* cacheinfo = (CURVEDATA_CACHE_THREAD_INFO_S*)cacheinfoptr;
    curvedatacache* cache = cacheinfo->cache;
    DWORD code = WAIT_FAILED;
    DWORD processId = GetCurrentProcessId();
    DWORD taskId = GetCurrentThreadId();
    unsigned char stop = 0;
    unsigned int ref = 0;
    unsigned int size = 0;
    char* ptr = NULL;
    struct curvedata* cd = NULL;
    unsigned long count = 0;

    api_log_MsgInfo("curvedata cache (%d) thread (%ld) is running", cache->getId(), taskId);
    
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
            api_log_MsgDebug("curvedata cache entry (%d) ordered terminate", cache->getId());
            break;
        }

        cd = cache->pop();
        if (NULL == cd)
        {
            Sleep(25);
            continue;
        }

        if (cacheinfo->callback)
        {
            (void)cacheinfo->callback((char*)cd, sizeof(struct curvedata), cacheinfo->context);
        }
        
        cache->xfree(cd);
        cd = NULL;

        count++;
        api_log_MsgDebug("curvedata count:%lu", count);
    }

    code = WaitForSingleObject(cacheinfo->lock, INFINITE);
    if (WAIT_OBJECT_0 != code)
    {
        api_log_MsgDebug("terminate curvedata cache entry (%d) NOT gracefully", cache->getId());
        return 0;
    }

    cacheinfo->ref = (cacheinfo->ref > 0)? cacheinfo->ref - 1 : 0;
    ref = cacheinfo->ref;

    api_log_MsgDebug("curvedata cache entry (%d) reference (%u)", cache->getId(), ref);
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
        api_log_MsgDebug("release curvedata cache entry (%d) resource", cache->getId());
    }

    api_log_MsgDebug("terminate curvedata cache entry (%d) gracefully", cache->getId());
    return 0;
}

int curvedatacachemgr::init()
{
    int i = 0;
    CURVEDATA_CACHE_THREAD_INFO_S* threadinfo = NULL;

    for (i = 0; i < LEDO_CURVE_CACHE_MAX; i++)
    {
        threadinfo = (CURVEDATA_CACHE_THREAD_INFO_S*)malloc(sizeof(CURVEDATA_CACHE_THREAD_INFO_S));
        if (NULL == threadinfo)
        {
            api_log_MsgError("alloc curvedata threadinfo failed");
            goto mem_short;
        }
        memset(threadinfo, 0, sizeof(CURVEDATA_CACHE_THREAD_INFO_S));
        m_cache_thread_info[i] = threadinfo;
    }
    
    for (i = 0; i < LEDO_CURVE_CACHE_MAX; i++)
    {
        threadinfo = m_cache_thread_info[i];
        threadinfo->ref  = 2;
        threadinfo->lock = CreateMutex(NULL, FALSE, NULL);
        if (NULL == threadinfo->lock)
        {
            api_log_MsgError("init curvedata threadinfo MUTEX for (%d) failed", i);
            goto failed;
        }
    }

    api_log_MsgDebug("init curvedata threadinfo success");
    return LEDO_ESUCCESS;

mem_short:
    for (; i >= 0; i--)
    {
        free(m_cache_thread_info[i]);
        m_cache_thread_info[i] = NULL;
    }
    return LEDO_ENOMEM;
    
failed:
    for (i = 0; i < LEDO_CURVE_CACHE_MAX; i++)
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

int curvedatacachemgr::run()
{
    int i = 0;
    CURVEDATA_CACHE_THREAD_INFO_S* threadinfo = NULL;
    int code = LEDO_EFAILED;
    
    for (i = 0; i < LEDO_CURVE_CACHE_MAX; i++)
    {
        threadinfo = m_cache_thread_info[i];
        threadinfo->callback = curvecachedataSave2Disk;
        threadinfo->context = NULL;
        threadinfo->cache = &m_caches[i];
        threadinfo->cache->setId(i);
        threadinfo->cache->setStatus(0);
        
        code = start_Thread(NULL, 0, curvecacheEntry, threadinfo, curvecacheEntryExit, &threadinfo->thread);
        if (code)
        {
            api_log_MsgError("start curvedata cache thread for (%d) failed", i);
            //curvedatacache_mgr.xfree(i);
            xfree(i);
            threadinfo->cache = NULL;
            CloseHandle(threadinfo->lock);
            threadinfo->lock = NULL;
            
            goto failed;
        }

        api_log_MsgDebug("start curvedata cache thread (%ld) for (%d) success", threadinfo->thread->taskId, i);
    }

    api_log_MsgDebug("start curvedata cache thread all success");
    return LEDO_ESUCCESS;

failed:
    for (; i >=0; i--)
    {
        threadinfo = m_cache_thread_info[i];
        stop_Thread(&threadinfo->thread, 1);
        //curvedatacache_mgr.xfree(i);
        xfree(i);
    }
    
    for (i = 0; i < LEDO_CURVE_CACHE_MAX; i++)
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

curvedatacachemgr::curvedatacachemgr()
{
    int code = LEDO_EFAILED;
    int i = 0;
    
    for (i = 0; i < LEDO_CURVE_CACHE_MAX; i++)
    {
        m_cache_thread_info[i] = NULL;
    }
    
    m_lock = CreateMutex(NULL, FALSE, NULL);
    if (!m_lock)
    {
        api_log_MsgError("create curvedatacachemgr MUTEX failed");
        exit(1);
    }

    code = init();
    if (LEDO_ESUCCESS != code)
    {
        CloseHandle(m_lock);
        api_log_MsgError("init curvedata threadinfo failed, code:%d", code);
        exit(1);
    }

    code = run();
    if (LEDO_ESUCCESS != code)
    {
        CloseHandle(m_lock);
        api_log_MsgError("run curvedata thread failed, code:%d", code);
        exit(1);
    }
}

void curvedatacachemgr::kill()
{
    int i = 0;
    CURVEDATA_CACHE_THREAD_INFO_S* threadinfo = NULL;
    int code = LEDO_EFAILED;
    
    for (i = 0; i < LEDO_CURVE_CACHE_MAX; i++)
    {
        threadinfo = m_cache_thread_info[i];
        
        api_log_MsgDebug("kill curvedata cache thread (%ld) for (%d)", threadinfo->thread->taskId, threadinfo->cache->getId());
        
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

curvedatacachemgr::~curvedatacachemgr()
{
    kill();
    
    CloseHandle(m_lock);
    return;
}

void curvedatacachemgr::xfree(int id)
{
    curvedatacache* cache = NULL;
    int i = 0;
    
    (void)WaitForSingleObject(m_lock, INFINITE);
    for (i = 0; i < LEDO_CURVE_CACHE_MAX; i++)
    {
        cache = &m_caches[i];
        if (id != cache->getId())
        {
            continue;
        }

        cache->setStatus(0);

        api_log_MsgDebug("curvedatacachemgr xfree curvedata (%d) for camera (%s) success", cache->getId(), cache->getCacheName().c_str());
        ReleaseMutex(m_lock);
        return;
    }
    ReleaseMutex(m_lock);
    return;
}

curvedatacache* curvedatacachemgr::xalloc(std::string& cacheName)
{
    curvedatacache* cache = NULL;
    int i = 0;
    
    (void)WaitForSingleObject(m_lock, INFINITE);
    for (i = 0; i < LEDO_CURVE_CACHE_MAX; i++)
    {
        cache = &m_caches[i];
        if (cache->getStatus())
        {
            continue;
        }

        cache->setStatus(1);
        cache->setCacheName(cacheName);
        ReleaseMutex(m_lock);

        api_log_MsgDebug("curvedatacachemgr xalloc curvedata (%d) for camera (%s) success", cache->getId(), cacheName.c_str());
        return cache;
    }
    ReleaseMutex(m_lock);
    
    return NULL;
}

void curvedatacachemgr::xfree(std::string& CacheName)
{
    curvedatacache* cache = NULL;
    int i = 0;
    
    (void)WaitForSingleObject(m_lock, INFINITE);
    for (i = 0; i < LEDO_CURVE_CACHE_MAX; i++)
    {
        cache = &m_caches[i];
        if (CacheName != cache->getCacheName())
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

