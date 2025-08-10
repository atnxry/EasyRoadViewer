#ifndef __LEDO_CAMERA_CTRL_H__
#define __LEDO_CAMERA_CTRL_H__

#include<iostream>
#include <string.h>
#include <string>
#include "ledo_deps.h"
#include "ledo_ui_def.h"
#include "ledo_define.h"
#include <vector>
#include "threadctrl.h"

#define CAMERActl_operate_sleep           (0x0)
#define CAMERActl_operate_tail_push       (0x1)
#define CAMERActl_operate_tail_poll       (0x2)
#define CAMERActl_operate_all_push        (0x4)
#define CAMERActl_operate_all_poll        (0x8)

class cledocameractlcommparams
{
public:
    cledocameractlcommparams();
    ~cledocameractlcommparams();

public:
    cledocameractlcommparams(const cledocameractlcommparams& comm);
    cledocameractlcommparams& operator=(const cledocameractlcommparams& comm);
    int operator==(const cledocameractlcommparams& comm);
    int operator!=(const cledocameractlcommparams& comm);
    void Show();
    int Check();
    
public:
    LEDO_member_string_declare(com)
    LEDO_member_unsigned_int_declare(bps)
    LEDO_member_unsigned_int_declare(oper)
};

class CMainFrame;
typedef struct tagCAMERACTL_THREAD_INFO_S
{
    HANDLE lock;
    unsigned int ref;
    unsigned char stop;
    THREAD_S* thread;
    char* buffer;
    int size;
    CMainFrame* mainfrm;
    cledocameractlcommparams params;
    int (*callback)(void* ctxt);
    void* context;
}CAMERACTL_THREAD_INFO_S;

class cledocameractlmgr
{
public:
    cledocameractlmgr();
    ~cledocameractlmgr();

public:
    int init();
    void kill();

public:
    int SetCameractlcommparams(cledocameractlcommparams& params, CMainFrame* mainfrm);
    
public:
    CAMERACTL_THREAD_INFO_S* m_threadinfo;
};

extern cledocameractlmgr cameractl_mgr;

#endif
