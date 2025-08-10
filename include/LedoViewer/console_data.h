#ifndef __LEDO_CONSOLE_DATA_H__
#define __LEDO_CONSOLE_DATA_H__
#include<iostream>
#include <string.h>
#include <string>
#include "ledo_deps.h"
#include "ledo_ui_def.h"
#include "ledo_define.h"
#include <vector>
#include "threadctrl.h"

#define DEBUG_MEMS

#define CONSOLEctl_operate_sleep            (0x0)
#define CONSOLEctl_comm_timeout_seconds()   (60)
#define CONSOLEctl_operate_timeout_times()  (60 * 1000 / 25)
#define CONSOLEctl_comm_speed()             (9600)
#define CONSOLEctl_comm_port()              ("COM1")

class cledocommparams
{
public:
    cledocommparams();
    ~cledocommparams();

public:
    cledocommparams(const cledocommparams& comm);
    cledocommparams& operator=(const cledocommparams& comm);
    int operator==(const cledocommparams& comm);
    int operator!=(const cledocommparams& comm);
    void Show();
    int Check();
    
public:
    LEDO_member_string_declare(com)
    LEDO_member_unsigned_int_declare(bps)
    LEDO_member_string_declare(diskpath)
    LEDO_member_string_declare(pathprefix)
    LEDO_member_unsigned_int_declare(oper)
};

int console_OpenComm(cledocommparams* params, HANDLE* handleptr, unsigned char Parity);
int console_Writedata(HANDLE handle, char* data, int datalen);
int console_Readdata(HANDLE handle, char* data, int datalen);
int console_MemsReaddata(HANDLE handle, char* buffer, int bufflen, int* outdatalen);
void dumpdata(char* data, int len);

#endif
