#ifndef __CURVE_DATA_CACHE_H__
#define __CURVE_DATA_CACHE_H__

#include "ledo_deps.h"
#include <pylon/PylonIncludes.h>
#include <vector>
#include "threadctrl.h"

//#define SHOW_LASER_MEMS

struct memscurvedata
{
    float x;
    float y;
    float z;
};

struct lasercurvedata
{
    float dis;
};


#define CURVE_data_MEMS             (0)
#define CURVE_data_LASER            (1)
#define CURVE_data_LASERMEMS        (2)

#define CURVE_data_UpdateMEMS       (1)
#define CURVE_data_UpdateLASER      (2)
#define CURVE_data_UpdateLASERMEMS  (3)

#define CURVE_data_label {"CURVE_data_MEMS", "CURVE_data_LASER"}

#define CURVE_DEBUG
struct curvedata
{
    struct list_head node;
    int data_type;
    void* data;
    int size;
    char* dir;
    char prefix[LEDO_PATH_MAX];
    __int64 preref;
    __int64 ref;
    double speed_mean;//2米平均速度

    SYSTEMTIME tmstamp;
    __int64 start_pile;
    __int64 offset_pile;
    unsigned char sample;
};

struct curvedatalist
{
    HANDLE lock;
    struct list_head head;
    unsigned char status;
    unsigned int count;
};

class curvedatacache
{
public:
    curvedatacache();
    ~curvedatacache();

public:
    int prepare(int count);
    void post();
    struct curvedata* xalloc(int data_type);
    void xfree(struct curvedata* node);
    unsigned int data_num();
    
public:
    __int64 top_preref();
    __int64 top_ref();
    int push(int data_type, void* data, int size, std::string& path,
        std::string& prefix, __int64 preref = 0, double speed_mean = 0.0, __int64 ref = 0);
    
    struct curvedata* pop();
    void setCacheName(std::string& strCacheName);
    std::string& getCacheName();
    unsigned char getStatus();
    void setStatus(unsigned char status);
    int getId();
    void setId(int id);
public:
    struct curvedatalist m_lst_curvedata;
    struct curvedatalist m_lst_curvedataFree;
    HANDLE m_lock;
    HANDLE m_lockfree;
    unsigned char m_status;
    int m_id;
    std::string m_strCacheName;
    unsigned int m_curvedataSize;
    unsigned int m_curvedataFreeNum;
};

typedef struct tagCURVEDATA_CACHE_THREAD_INFO_S
{
    HANDLE lock;
    unsigned int ref;
    unsigned char stop;
    THREAD_S* thread;
    int (*callback)(char* data, int len, void* ctxt);
    curvedatacache* cache;
    void* context;
}CURVEDATA_CACHE_THREAD_INFO_S;

class curvedatacachemgr
{
public:
    curvedatacachemgr();
    ~curvedatacachemgr();
    int init();
    int run();
    void kill();
public:
    curvedatacache* xalloc(std::string& cacheName);
    void xfree(std::string& cacheName);
    void xfree(int id);
public:
    CURVEDATA_CACHE_THREAD_INFO_S* m_cache_thread_info[LEDO_CURVE_CACHE_MAX];
    curvedatacache m_caches[LEDO_CURVE_CACHE_MAX];
    HANDLE m_lock;
};

#ifdef SHOW_LASER_MEMS
extern curvedatacachemgr curvedatacache_mgr;
#endif

#endif
