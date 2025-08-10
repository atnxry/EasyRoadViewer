#ifndef __LEDO_GPS_H__
#define __LEDO_GPS_H__

#include<iostream>
#include <string.h>
#include <string>
#include "ledo_deps.h"
#include "ledo_ui_def.h"
#include "ledo_define.h"
#include <vector>
#include "threadctrl.h"

class cledogpsdatacommparams
{
public:
    cledogpsdatacommparams();
    ~cledogpsdatacommparams();

public:
    cledogpsdatacommparams(const cledogpsdatacommparams& comm);
    cledogpsdatacommparams& operator=(const cledogpsdatacommparams& comm);
    int operator==(const cledogpsdatacommparams& comm);
    int operator!=(const cledogpsdatacommparams& comm);
    void Show();
    int Check();
    
public:
    LEDO_member_string_declare(com)
    LEDO_member_string_declare(path)
    LEDO_member_unsigned_int_declare(bps)
    LEDO_member_unsigned_int_declare(byte_size)
    LEDO_member_unsigned_int_declare(timeout)
    LEDO_member_float_declare(overlap)
    LEDO_member_float_declare(h)
};

struct cledogpsdata
{
    struct list_head node;
    cledogpsdatacommparams comm;
    char* buff;
    int datalen;
    SYSTEMTIME tmstamp;
    __int64 start_pile;
    __int64 offset_pile;
};

struct cledogpsdatalist
{
    HANDLE lock;
    struct list_head head;
    unsigned char status;
    unsigned int count;
};

class cledogpsdatacache
{
public:
    cledogpsdatacache();
    ~cledogpsdatacache();

public:
    int prepare(int count);
    void post();

    struct cledogpsdata* xalloc();
    void xfree(struct cledogpsdata* node);
    
public:
    void push(struct cledogpsdata* gpsdata);
    struct cledogpsdata* pop();
    void setCommName(std::string& strCommName);
    std::string& getCommName();
    unsigned char getStatus();
    void setStatus(unsigned char status);
    int getId();
    void setId(int id);
    void resetSyncRef(void);
    int checkSync(void);
    
public:
    HANDLE m_lockref;
    __int64 m_syncRef;
    
    struct cledogpsdatalist m_lstGpsdata;
    struct cledogpsdatalist m_lstGpsdataFree;
    HANDLE m_lock;
    HANDLE m_lockfree;
    unsigned char m_status;
    int m_id;
    std::string m_strCommName;
    unsigned int m_gpsdataSize;
    unsigned int m_gpsdataFreeNum;
};

typedef struct tagGPSDATA_CACHE_THREAD_INFO_S
{
    HANDLE lock;
    unsigned int ref;
    unsigned char stop;
    THREAD_S* thread;
    int (*callback)(char* data, int len, void* ctxt);
    cledogpsdatacache* cache;
    void* context;
}GPSDATA_CACHE_THREAD_INFO_S;

class cledogpsdatacachemgr
{
public:
    cledogpsdatacachemgr();
    ~cledogpsdatacachemgr();
    int init();
    int run();
    void kill();
public:
    cledogpsdatacache* xalloc(std::string& commName);
    void xfree(std::string& commName);
    void xfree(int id);
    int xhook(std::string& commName, int (*callback)(char* data, int len, void* ctxt), void* ctxt);
    int xhook(int id, int (*callback)(char* data, int len, void* ctxt), void* ctxt);
    void resetSyncRef(void);
    
public:
    GPSDATA_CACHE_THREAD_INFO_S* m_cache_thread_info[LEDO_GPSDATA_CACHE_MAX];
    cledogpsdatacache m_caches[LEDO_GPSDATA_CACHE_MAX];
    HANDLE m_lock;
};

extern cledogpsdatacachemgr gpsdatacache_mgr;


#endif
