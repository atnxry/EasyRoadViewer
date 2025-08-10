#include<iostream>
#include <string.h>
#include <string>
#include "ledo_errno.h"
#include "ledo_ui_def.h"
#include "ledo_gps.h"
#include "Markup.h"
#include "ledo_gpsdata_proc.h"
#include "sync.h"

cledogpsdatacachemgr gpsdatacache_mgr;

cledogpsdatacommparams::cledogpsdatacommparams()
{
    LEDO_member_string_init(com, "");
    LEDO_member_string_init(path, "");
    LEDO_member_unsigned_int_init(bps, 0);
    LEDO_member_unsigned_int_init(byte_size, 0);
    LEDO_member_unsigned_int_init(timeout, 0);
    LEDO_member_float_init(overlap, 0.0);
    LEDO_member_float_init(h, 0.0);
}

cledogpsdatacommparams::~cledogpsdatacommparams()
{

}

cledogpsdatacommparams::cledogpsdatacommparams(const cledogpsdatacommparams& comm)
{
    if (this == &comm)
    {
        return;
    }
    
    LEDO_member_string_assign(com, comm);
    LEDO_member_string_assign(path, comm);
    LEDO_member_unsigned_int_assign(bps, comm);
    LEDO_member_unsigned_int_assign(byte_size, comm);
    LEDO_member_unsigned_int_assign(timeout, comm);
    LEDO_member_float_assign(overlap, comm);
    LEDO_member_float_assign(h, comm);
}

cledogpsdatacommparams& cledogpsdatacommparams::operator=(const cledogpsdatacommparams& comm)
{
    if (this == &comm)
    {
        return *this;
    }

    LEDO_member_string_assign(com, comm);
    LEDO_member_string_assign(path, comm);
    LEDO_member_unsigned_int_assign(bps, comm);
    LEDO_member_unsigned_int_assign(byte_size, comm);
    LEDO_member_unsigned_int_assign(timeout, comm);
    LEDO_member_float_assign(overlap, comm);
    LEDO_member_float_assign(h, comm);

    return *this;
}

int cledogpsdatacommparams::operator==(const cledogpsdatacommparams& comm)
{
    return (LEDO_member_string_equal(com, comm) &&
        LEDO_member_string_equal(path, comm) &&
        LEDO_member_unsigned_int_equal(bps, comm) &&
        LEDO_member_unsigned_int_equal(byte_size, comm) &&
        LEDO_member_unsigned_int_equal(timeout, comm) &&
        LEDO_member_float_equal(overlap, comm) &&
        LEDO_member_float_equal(h, comm)
    );
}

int cledogpsdatacommparams::operator!=(const cledogpsdatacommparams& comm)
{
    return (LEDO_member_string_not_equal(com, comm) ||
        LEDO_member_string_not_equal(path, comm) ||
        LEDO_member_unsigned_int_not_equal(bps, comm) ||
        LEDO_member_unsigned_int_not_equal(byte_size, comm) ||
        LEDO_member_unsigned_int_not_equal(timeout, comm) ||
        LEDO_member_float_not_equal(overlap, comm) ||
        LEDO_member_float_not_equal(h, comm)
    );
}

void cledogpsdatacommparams::Show()
{
    LEDO_member_show(com);
    LEDO_member_show(path);
    LEDO_member_show(bps);
    LEDO_member_show(byte_size);
    LEDO_member_show(timeout);
    LEDO_member_show(overlap);
    LEDO_member_show(h);
    
    return;
}

int cledogpsdatacommparams::Check()
{
    return (std::string("") != Getcom()
        && std::string("") != Getpath()
        && Getbps() > 0
        && Getbyte_size() > 0
        && Gettimeout() > 0
        && Getoverlap() > 0.0
        && Geth() > 0.0
    );
}


cledogpsdatacache::cledogpsdatacache()
{
    m_strCommName = std::string("");
    m_status = 0;
    m_gpsdataSize = LEDO_GPSDATA_SIZE_MAX;
    m_gpsdataFreeNum = 0;
    m_id = -1;
    memset(&m_lstGpsdata, 0, sizeof(struct cledogpsdatalist));
    memset(&m_lstGpsdataFree, 0, sizeof(struct cledogpsdatalist));
    INIT_LIST_HEAD(&m_lstGpsdata.head);
    INIT_LIST_HEAD(&m_lstGpsdataFree.head);
    m_lstGpsdata.count = 0;
    m_lstGpsdata.status = 0;
    m_lstGpsdataFree.count = 0;
    m_lstGpsdataFree.status = 0;
    m_syncRef = 0;
    
    m_lock = CreateMutex(NULL, FALSE, NULL);
    if (!m_lock)
    {
        api_log_MsgError("Create gpsdata cache MUTEX failed");
        exit(1);
    }

    m_lockfree = CreateMutex(NULL, FALSE, NULL);
    if (!m_lockfree)
    {
        CloseHandle(m_lock);
        api_log_MsgError("Create gpsdata cache free MUTEX failed");
        exit(1);
    }

    m_lockref = CreateMutex(NULL, FALSE, NULL);
    if (!m_lockref)
    {
        CloseHandle(m_lockfree);
        CloseHandle(m_lock);
        api_log_MsgError("Create gpsdata cache lockref MUTEX failed");
        exit(1);
    }
    
    prepare(REQ_GPSDATA_CACHE_NODE_NUM);
    
    return;
}

cledogpsdatacache::~cledogpsdatacache()
{
    post();
    
    CloseHandle(m_lock);
    CloseHandle(m_lockfree);
    CloseHandle(m_lockref);
    m_strCommName = std::string("");
    m_status = 0;
    m_id = -1;
    m_syncRef = 0;
}

int cledogpsdatacache::prepare(int count)
{
    int i = 0;
    struct cledogpsdata* node = NULL;
    char* buffer = NULL;
    int size = sizeof(struct cledogpsdata) + LEDO_GPSDATA_SIZE_MAX;
    
    if (count <= 0)
    {
        return 0;
    }

    for (i = 0; i < count; i++)
    {
        buffer = (char*)malloc(size);
        if (!buffer)
        {
            api_log_MsgWarn("prepare gpsdata cache: memory short, count:%d, num:%d", count, i);
            return i;
        }

        memset(buffer, 0, size);
        node = (struct cledogpsdata*)buffer;
        INIT_LIST_HEAD(&node->node);
        node->buff  = buffer + sizeof(struct cledogpsdata);
        node->datalen = LEDO_GPSDATA_SIZE_MAX;
        
        (void)WaitForSingleObject(m_lockfree, INFINITE);
        list_add_tail(&node->node, &m_lstGpsdataFree.head);
        m_lstGpsdataFree.count = m_lstGpsdataFree.count + 1;
        m_gpsdataFreeNum = m_gpsdataFreeNum + 1;
        ReleaseMutex(m_lockfree);
    }

    api_log_MsgDebug("prepare gpsdata cache, count:%u", i);
    return i;
}

void cledogpsdatacache::post()
{
    struct cledogpsdata* pos = NULL;
    struct cledogpsdata* n = NULL;

    (void)WaitForSingleObject(m_lockfree, INFINITE);

    api_log_MsgDebug("destory free gpsdata cache (%u:%u)", m_lstGpsdataFree.count, m_gpsdataFreeNum);
    
    list_for_each_entry_safe(pos, n, &m_lstGpsdataFree.head, node, struct cledogpsdata)
    {
        m_lstGpsdataFree.count = m_lstGpsdataFree.count - 1;
        m_gpsdataFreeNum = m_gpsdataFreeNum - 1;
        list_del_init(&pos->node);
        free(pos);
        pos = NULL;
    }
    ReleaseMutex(m_lockfree);

    (void)WaitForSingleObject(m_lock, INFINITE);

    api_log_MsgDebug("destory gpsdata cache (%u)", m_lstGpsdata.count);
    
    list_for_each_entry_safe(pos, n, &m_lstGpsdata.head, node, struct cledogpsdata)
    {
        m_lstGpsdata.count = m_lstGpsdata.count - 1;
        list_del_init(&pos->node);
        free(pos);
        pos = NULL;
    }
    ReleaseMutex(m_lock);
    
    return;
}

struct cledogpsdata* cledogpsdatacache::xalloc()
{
    struct cledogpsdata* node = NULL;
    int count = 0;
    
    (void)WaitForSingleObject(m_lockfree, INFINITE);
    if (list_empty(&m_lstGpsdataFree.head))
    {
        ReleaseMutex(m_lockfree);

        api_log_MsgDebug("gpsdata cache exhaust, alloc cache now");
        
        count = prepare(REQ_GPSDATA_CACHE_NODE_NUM);
        if (0 == count)
        {
            api_log_MsgError("gpsdata alloc cache node failed");
            return NULL;
        }

        return xalloc();
    }

    node = list_first_entry(&m_lstGpsdataFree.head, struct cledogpsdata, node);
    list_del_init(&node->node);
    m_lstGpsdataFree.count = m_lstGpsdataFree.count - 1;
    m_gpsdataFreeNum = m_gpsdataFreeNum - 1;
    
    api_log_MsgDebug("alloc gpsdata cache node success, count:%u", m_lstGpsdataFree.count);
    ReleaseMutex(m_lockfree);
    
    return node;
}

void cledogpsdatacache::xfree(struct cledogpsdata* node)
{
    (void)WaitForSingleObject(m_lockfree, INFINITE);
    list_add_tail(&node->node, &m_lstGpsdataFree.head);
    m_lstGpsdataFree.count = m_lstGpsdataFree.count + 1;
    m_gpsdataFreeNum = m_gpsdataFreeNum + 1;
    
    api_log_MsgDebug("free gpsdata cache node success, count:%u, free:%u", m_lstGpsdataFree.count, m_gpsdataFreeNum);
    ReleaseMutex(m_lockfree);

    return;
}

void cledogpsdatacache::setCommName(std::string& strCommName)
{
    if (m_strCommName != strCommName)
    {
        m_strCommName = strCommName;
    }
    
    return;
}

std::string& cledogpsdatacache::getCommName()
{
    return m_strCommName;
}

int cledogpsdatacache::getId()
{
    return m_id;
}

void cledogpsdatacache::setId(int id)
{
    m_id = id;
    return;
}

void cledogpsdatacache::resetSyncRef(void)
{
    (void)WaitForSingleObject(m_lockref, INFINITE);
    m_syncRef = 0;
    ReleaseMutex(m_lockref);
    
    return;
}

int cledogpsdatacache::checkSync(void)
{
    (void)WaitForSingleObject(m_lockref, INFINITE);
    __int64 syncRef = m_syncRef;
    if (!syncmgr.check(LEDO_gps_data_nr * (syncRef + 1) - 1))
    {
        ReleaseMutex(m_lockref);
        return 0;
    }

    m_syncRef++;
    ReleaseMutex(m_lockref);

    return 1;
}

void cledogpsdatacache::push(struct cledogpsdata* node)
{
    int code        = LEDO_EFAILED;

#ifdef LEDO_DEBUG
    struct cledogpsdata* node = NULL;
    
    node = xalloc();
    if (!node)
    {
        api_log_MsgError("push gpsdata failed: memory short");
        return;
    }
#endif

    syncmgr.GetPile(&node->start_pile, &node->offset_pile);

    (void)WaitForSingleObject(m_lock, INFINITE);
    list_add_tail(&node->node, &m_lstGpsdata.head);
    m_lstGpsdata.count = m_lstGpsdata.count + 1;

    ReleaseMutex(m_lock);
    
    return;
}

struct cledogpsdata* cledogpsdatacache::pop()
{
    struct cledogpsdata* node = NULL;
    
    (void)WaitForSingleObject(m_lock, INFINITE);
    if (list_empty(&m_lstGpsdata.head))
    {
        ReleaseMutex(m_lock);
        return NULL;
    }

    node = list_first_entry(&m_lstGpsdata.head, struct cledogpsdata, node);
    list_del_init(&node->node);
    m_lstGpsdata.count = m_lstGpsdata.count - 1;

    api_log_MsgDebug("pop gpsdata, count:%u", m_lstGpsdata.count);
    
    ReleaseMutex(m_lock);

    return node;
}

unsigned char cledogpsdatacache::getStatus()
{
    return m_status;
}

void cledogpsdatacache::setStatus(unsigned char status)
{
    struct cledogpsdata* node = NULL;
    
    m_status = status;
    if (m_status)
    {
        return;
    }

    m_strCommName = std::string("");
    
    for (;;)
    {
        (void)WaitForSingleObject(m_lock, INFINITE);
        if (list_empty(&m_lstGpsdata.head))
        {
            ReleaseMutex(m_lock);
            return;
        }
        
        node = list_first_entry(&m_lstGpsdata.head, struct cledogpsdata, node);
        list_del_init(&node->node);
        m_lstGpsdata.count = m_lstGpsdata.count - 1;
        m_gpsdataFreeNum = m_gpsdataFreeNum + 1;
        
        api_log_MsgDebug("free gpsdata cache, count:%u, free:%u", m_lstGpsdata.count, m_gpsdataFreeNum);
        ReleaseMutex(m_lock);

        xfree(node);
    }
    
    return;
}

static void gpsdatacacheEntryExit(void* cacheinfoptr, unsigned char force)
{
    GPSDATA_CACHE_THREAD_INFO_S* cacheinfo = (GPSDATA_CACHE_THREAD_INFO_S*)cacheinfoptr;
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

    api_log_MsgDebug("order gpsdata cache entry exit, ref:%u", ref);
    return;
}

/* 数据处理时间间隔 */
#define GPSDATA_proc_interval_time_micro_second()   (20)

/* 若无数据处理则睡眠50毫秒 */
#define GPSDATA_proc_idle_time_micro_second()       (50)

/* 若长时间无数据处理则关掉gps数据持久化存储文件打开的句柄 */
#define GPSDATA_proc_idle_time_max()   ((1000 / GPSDATA_proc_idle_time_micro_second()) * 30)

static unsigned __cdecl gpsdatacacheEntry(void* cacheinfoptr)
{
    GPSDATA_CACHE_THREAD_INFO_S* cacheinfo = (GPSDATA_CACHE_THREAD_INFO_S*)cacheinfoptr;
    cledogpsdatacache* cache = cacheinfo->cache;
    DWORD code = WAIT_FAILED;
    DWORD processId = GetCurrentProcessId();
    DWORD taskId = GetCurrentThreadId();
    unsigned char stop = 0;
    unsigned int ref = 0;
    unsigned int size = 0;
    char* ptr = NULL;
    struct cledogpsdata* gpsdata = NULL;
    unsigned long count = 0;
    unsigned long readfailedcntr = 0;
    
    api_log_MsgInfo("gpsdata cache (%d) thread (%ld) is running", cache->getId(), taskId);
    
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
            api_log_MsgDebug("gpsdata cache entry (%d) ordered terminate", cache->getId());
            break;
        }

        gpsdata = cache->pop();
        if (NULL == gpsdata)
        {
            readfailedcntr = (readfailedcntr + 1) % GPSDATA_proc_idle_time_max();
            if (readfailedcntr == (GPSDATA_proc_idle_time_max() - 1))
            {
                (void)cacheinfo->callback(NULL, 0, NULL);
            }
            
            Sleep(GPSDATA_proc_idle_time_micro_second());
            continue;
        }

        readfailedcntr = 0;
        
        //处理GPS数据
        if (cacheinfo->callback)
        {
            (void)cacheinfo->callback((char*)gpsdata, sizeof(struct cledogpsdata), cacheinfo->context);
        }
        
        cache->xfree(gpsdata);
        gpsdata = NULL;

        count++;
        api_log_MsgDebug("gpsdata count:%lu", count);

    #ifdef LEDO_DEBUG
        /* 避免CPU占有率过高,休息一会 */
        Sleep(GPSDATA_proc_interval_time_micro_second());
    #endif
    }

    code = WaitForSingleObject(cacheinfo->lock, INFINITE);
    if (WAIT_OBJECT_0 != code)
    {
        api_log_MsgDebug("terminate gpsdata cache entry (%d) NOT gracefully", cache->getId());
        return 0;
    }

    cacheinfo->ref = (cacheinfo->ref > 0)? cacheinfo->ref - 1 : 0;
    ref = cacheinfo->ref;

    api_log_MsgDebug("gpsdata cache entry (%d) reference (%u)", cache->getId(), ref);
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
        api_log_MsgDebug("release gpsdata cache entry (%d) resource", cache->getId());
    }

    api_log_MsgDebug("terminate gpsdata cache entry (%d) gracefully", cache->getId());
    return 0;
}


int cledogpsdatacachemgr::init()
{
    int i = 0;
    GPSDATA_CACHE_THREAD_INFO_S* threadinfo = NULL;

    for (i = 0; i < LEDO_GPSDATA_CACHE_MAX; i++)
    {
        threadinfo = (GPSDATA_CACHE_THREAD_INFO_S*)malloc(sizeof(GPSDATA_CACHE_THREAD_INFO_S));
        if (NULL == threadinfo)
        {
            api_log_MsgError("alloc gpsdata threadinfo failed");
            goto mem_short;
        }
        memset(threadinfo, 0, sizeof(GPSDATA_CACHE_THREAD_INFO_S));
        m_cache_thread_info[i] = threadinfo;
    }
    
    for (i = 0; i < LEDO_GPSDATA_CACHE_MAX; i++)
    {
        threadinfo = m_cache_thread_info[i];
        threadinfo->ref  = 2;
        threadinfo->lock = CreateMutex(NULL, FALSE, NULL);
        if (NULL == threadinfo->lock)
        {
            api_log_MsgError("init gpsdata threadinfo MUTEX for (%d) failed", i);
            goto failed;
        }
    }

    api_log_MsgDebug("init gpsdata threadinfo success");
    return LEDO_ESUCCESS;

mem_short:
    for (; i >= 0; i--)
    {
        free(m_cache_thread_info[i]);
        m_cache_thread_info[i] = NULL;
    }
    return LEDO_ENOMEM;
    
failed:
    for (i = 0; i < LEDO_GPSDATA_CACHE_MAX; i++)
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

int cledogpsdatacachemgr::run()
{
    int i = 0;
    GPSDATA_CACHE_THREAD_INFO_S* threadinfo = NULL;
    int code = LEDO_EFAILED;
    
    for (i = 0; i < LEDO_GPSDATA_CACHE_MAX; i++)
    {
        threadinfo = m_cache_thread_info[i];
        threadinfo->cache = &m_caches[i];
        threadinfo->cache->setId(i);
        threadinfo->cache->setStatus(0);
        threadinfo->callback = gpsdataproc;
        threadinfo->context = (void*)&m_caches[i];
        
        code = start_Thread(NULL, 0, gpsdatacacheEntry, threadinfo, gpsdatacacheEntryExit, &threadinfo->thread);
        if (code)
        {
            api_log_MsgError("start gpsdata cache thread for (%d) failed", i);
            gpsdatacache_mgr.xfree(i);
            threadinfo->cache = NULL;
            CloseHandle(threadinfo->lock);
            threadinfo->lock = NULL;
            
            goto failed;
        }

        api_log_MsgDebug("start gpsdata cache thread (%ld) for (%d) success", threadinfo->thread->taskId, i);
    }

    api_log_MsgDebug("start gpsdata cache thread all success");
    return LEDO_ESUCCESS;

failed:
    for (; i >=0; i--)
    {
        threadinfo = m_cache_thread_info[i];
        stop_Thread(&threadinfo->thread, 1);
        gpsdatacache_mgr.xfree(i);
    }
    
    for (i = 0; i < LEDO_GPSDATA_CACHE_MAX; i++)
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

cledogpsdatacachemgr::cledogpsdatacachemgr()
{
    int code = LEDO_EFAILED;
    int i = 0;
    
    for (i = 0; i < LEDO_GPSDATA_CACHE_MAX; i++)
    {
        m_cache_thread_info[i] = NULL;
    }
    
    m_lock = CreateMutex(NULL, FALSE, NULL);
    if (!m_lock)
    {
        api_log_MsgError("create gpsdata cachemgr MUTEX failed");
        exit(1);
    }

    code = init();
    if (LEDO_ESUCCESS != code)
    {
        CloseHandle(m_lock);
        api_log_MsgError("init gpsdata threadinfo failed, code:%d", code);
        exit(1);
    }

    code = run();
    if (LEDO_ESUCCESS != code)
    {
        CloseHandle(m_lock);
        api_log_MsgError("run gpsdata thread failed, code:%d", code);
        exit(1);
    }
}

cledogpsdatacachemgr::~cledogpsdatacachemgr()
{
    kill();
    
    CloseHandle(m_lock);
    return;
}

void cledogpsdatacachemgr::kill()
{
    int i = 0;
    GPSDATA_CACHE_THREAD_INFO_S* threadinfo = NULL;
    int code = LEDO_EFAILED;
    
    for (i = 0; i < LEDO_GPSDATA_CACHE_MAX; i++)
    {
        threadinfo = m_cache_thread_info[i];
        
        api_log_MsgDebug("kill gpsdata cache thread (%ld) for (%d)", threadinfo->thread->taskId, threadinfo->cache->getId());
        
        threadinfo->cache->setStatus(0);
        stop_Thread(&threadinfo->thread, 0);
        threadinfo->cache = NULL;
        threadinfo = NULL;
        
        free(m_cache_thread_info[i]);
        m_cache_thread_info[i] = NULL;
    }

    api_log_MsgDebug("kill gpsdata cache thread all success");
    return;
}

void cledogpsdatacachemgr::xfree(int id)
{
    cledogpsdatacache* cache = NULL;
    int i = 0;
    
    (void)WaitForSingleObject(m_lock, INFINITE);
    for (i = 0; i < LEDO_GPSDATA_CACHE_MAX; i++)
    {
        cache = &m_caches[i];
        if (id != cache->getId())
        {
            continue;
        }

        cache->setStatus(0);

        api_log_MsgDebug("cachemgr gpsdata xfree cachebitmap (%d) for camera (%s) success", cache->getId(), cache->getCommName().c_str());
        ReleaseMutex(m_lock);
        return;
    }
    ReleaseMutex(m_lock);
    return;
}

cledogpsdatacache* cledogpsdatacachemgr::xalloc(std::string& commName)
{
    cledogpsdatacache* cache = NULL;
    int i = 0;
    
    (void)WaitForSingleObject(m_lock, INFINITE);
    for (i = 0; i < LEDO_GPSDATA_CACHE_MAX; i++)
    {
        cache = &m_caches[i];
        if (cache->getStatus())
        {
            continue;
        }

        cache->setStatus(1);
        cache->setCommName(commName);
        ReleaseMutex(m_lock);

        api_log_MsgDebug("cachemgr xalloc cachegpsdata (%d) for camera (%s) success", cache->getId(), commName.c_str());
        return cache;
    }
    ReleaseMutex(m_lock);
    
    return NULL;
}

void cledogpsdatacachemgr::xfree(std::string& commName)
{
    cledogpsdatacache* cache = NULL;
    int i = 0;
    
    (void)WaitForSingleObject(m_lock, INFINITE);
    for (i = 0; i < LEDO_GPSDATA_CACHE_MAX; i++)
    {
        cache = &m_caches[i];
        if (commName != cache->getCommName())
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

int cledogpsdatacachemgr::xhook(std::string& commName, int (*callback)(char* data, int len, void* ctxt), void* ctxt)
{
    int i = 0;
    GPSDATA_CACHE_THREAD_INFO_S* threadinfo = NULL;
    cledogpsdatacache* cache = NULL;
    
    (void)WaitForSingleObject(m_lock, INFINITE);
    for (i = 0; i < LEDO_GPSDATA_CACHE_MAX; i++)
    {
        cache = &m_caches[i];
        if (commName != cache->getCommName() || !cache->getStatus())
        {
            continue;
        }
        
        threadinfo = m_cache_thread_info[i];
        WaitForSingleObject(threadinfo->lock, INFINITE);
        threadinfo->callback = callback;
        threadinfo->context = ctxt;
        ReleaseMutex(threadinfo->lock);

        api_log_MsgDebug("gpsdata xhook comm (%s) success", commName.c_str());
        return LEDO_ESUCCESS;
    }

    ReleaseMutex(m_lock);

    api_log_MsgDebug("gpsdata xhook comm (%s) failed", commName.c_str());
    return LEDO_ENEXIST;
}

int cledogpsdatacachemgr::xhook(int id, int (*callback)(char* data, int len, void* ctxt), void* ctxt)
{
    int i = 0;
    GPSDATA_CACHE_THREAD_INFO_S* threadinfo = NULL;
    cledogpsdatacache* cache = NULL;
    
    (void)WaitForSingleObject(m_lock, INFINITE);
    for (i = 0; i < LEDO_GPSDATA_CACHE_MAX; i++)
    {
        cache = &m_caches[i];
        if (id != cache->getId() || !cache->getStatus())
        {
            continue;
        }
        
        threadinfo = m_cache_thread_info[i];
        WaitForSingleObject(threadinfo->lock, INFINITE);
        threadinfo->callback = callback;
        threadinfo->context = ctxt;
        ReleaseMutex(threadinfo->lock);

        api_log_MsgDebug("gpsdata xhook comm (%d) success", id);
        return LEDO_ESUCCESS;
    }

    ReleaseMutex(m_lock);

    api_log_MsgDebug("gpsdata xhook comm (%d) failed", id);
    return LEDO_ENEXIST;
}

void cledogpsdatacachemgr::resetSyncRef(void)
{
    for (int i = 0; i < LEDO_GPSDATA_CACHE_MAX; i++)
    {
        cledogpsdatacache* cache = &m_caches[i];
        cache->resetSyncRef();
    }
    
    return;
}

