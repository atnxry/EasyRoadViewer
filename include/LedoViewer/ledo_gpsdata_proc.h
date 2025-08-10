#ifndef __LEDO_GPSDATA_PROC_H__
#define __LEDO_GPSDATA_PROC_H__

#include<iostream>
#include <string.h>
#include <string>
#include "ledo_deps.h"
#include "ledo_ui_def.h"
#include "ledo_define.h"
#include <vector>
#include "threadctrl.h"
#include "ledo_gps.h"

typedef struct tagGPSDATA_RECV_THREAD_INFO_S
{
    HANDLE lock;
    unsigned int ref;
    unsigned char stop;
    THREAD_S* thread;
    int (*callback)(void* ctxt);
    void* context;
}GPSDATA_RECV_THREAD_INFO_S;

typedef struct tagGPSDATA_RECV_THREAD_CTXT_S
{
    HANDLE comm_lock;
    unsigned char status;
    cledogpsdatacache* cache;
    cledogpsdatacommparams gpsdata_config;
    HANDLE comm_handle;
    char* buffer;
    int size;
}GPSDATA_RECV_THREAD_CTXT_S;

#define GPSdata_recv_thread_operate_off      (0x0)
#define GPSdata_recv_thread_operate_on       (0x1)
#define GPSdata_recv_thread_operate_starting (0x2)
#define GPSdata_recv_thread_operate_stopping (0x4)

#define GPSdata_recv_thread_operate_status_off(_st_)      (0x0 == (_st_))
#define GPSdata_recv_thread_operate_status_on(_st_)       (0x1 == (_st_))
#define GPSdata_recv_thread_operate_status_starting(_st_) (0x2 == (_st_))
#define GPSdata_recv_thread_operate_status_stopping(_st_) (0x4 == (_st_))

class GRNM_info
{
    double m_Lat;//纬度
    int m_Lat_dir;//纬度
    double m_Lnt;//经度
    int m_Lnt_dir;//经度
    HANDLE m_lock;
    int m_valid;
    double m_height;
    
public:
    GRNM_info();
    ~GRNM_info();
    void Lock();
    void Unlock();
    int ReadGRNM_info(int* Latdir, double* Lat, int* Lntdir, double* Lnt, int* valid, double* height);
    void UpdateLat(char* lat);
    void UpdateLatDir(char* dir);
    void UpdateLnt(char* lnt);
    void UpdateLntDir(char* dir);
    void UpdateValid(int valid);
    void UpdateHeight(char* height);
    void ResetAll(void);
};

extern GRNM_info inst_GRNM_info;

class cledogpsdatarecvtaskmgr
{
public:
    cledogpsdatarecvtaskmgr();
    ~cledogpsdatarecvtaskmgr();

public:
    int init();
    int opencomm(cledogpsdatacommparams& config, HANDLE* pclshandle);
    int start(cledogpsdatacommparams& config);
    void stop();
    
public:
    cledogpsdatacache* m_gpsdata_cache;
    GPSDATA_RECV_THREAD_CTXT_S* m_gpsdata_ctxt;
    GPSDATA_RECV_THREAD_INFO_S* m_gpsdata_task;
};

int gpsdataproc(char* data, int len, void* context);


extern cledogpsdatarecvtaskmgr gpsdatarecvtask_mgr;

#endif
