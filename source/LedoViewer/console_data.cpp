#include "stdafx.h"
#include "MainFrm.h"
#include "console_data.h"

cledocommparams::cledocommparams()
{
    CString strPath;
    GetModuleFileName(NULL, strPath.GetBufferSetLength(MAX_PATH + 1), MAX_PATH);
    strPath.ReleaseBuffer();
    int pos = strPath.ReverseFind('\\');
    strPath = strPath.Left(pos);
    
    LEDO_member_string_init(diskpath, GetString_t(strPath).c_str());
    LEDO_member_string_init(com, "");
    LEDO_member_string_init(pathprefix, "");
    LEDO_member_unsigned_int_init(bps, CONSOLEctl_comm_speed());
    LEDO_member_unsigned_int_init(oper, CONSOLEctl_operate_sleep);
}

cledocommparams::~cledocommparams()
{
}

cledocommparams::cledocommparams(const cledocommparams& comm)
{
    if (this == &comm)
    {
        return;
    }

    LEDO_member_string_assign(pathprefix, comm);
    LEDO_member_string_assign(diskpath, comm);
    LEDO_member_string_assign(com, comm);
    LEDO_member_unsigned_int_assign(bps, comm);
    LEDO_member_unsigned_int_assign(oper, comm);
}

cledocommparams& cledocommparams::operator=(const cledocommparams& comm)
{
    if (this == &comm)
    {
        return *this;
    }

    LEDO_member_string_assign(pathprefix, comm);
    LEDO_member_string_assign(diskpath, comm);
    LEDO_member_string_assign(com, comm);
    LEDO_member_unsigned_int_assign(bps, comm);
    LEDO_member_unsigned_int_assign(oper, comm);
    
    return *this;
}


int cledocommparams::operator==(const cledocommparams& comm)
{
    return (LEDO_member_string_equal(pathprefix, comm) &&
        LEDO_member_string_equal(diskpath, comm) &&
        LEDO_member_string_equal(com, comm) &&
        LEDO_member_unsigned_int_equal(bps, comm) &&
        LEDO_member_unsigned_int_equal(oper, comm)
    );
}

int cledocommparams::operator!=(const cledocommparams& comm)
{
    return (LEDO_member_string_not_equal(pathprefix, comm) ||
        LEDO_member_string_not_equal(diskpath, comm) ||
        LEDO_member_string_not_equal(com, comm) ||
        LEDO_member_unsigned_int_not_equal(bps, comm) ||
        LEDO_member_unsigned_int_not_equal(oper, comm)
    );
}


void cledocommparams::Show()
{
    LEDO_member_show(pathprefix);
    LEDO_member_show(diskpath);
    LEDO_member_show(com);
    LEDO_member_show(bps);
    LEDO_member_show(oper);
    
    return;
}

int cledocommparams::Check()
{
    return (std::string("") != Getdiskpath()
        && std::string("") != Getcom()
        && Getbps() > 0
    );
}

int console_OpenComm(cledocommparams* params, HANDLE* handleptr, unsigned char Parity)
{
    HANDLE handle = NULL;
    COMMTIMEOUTS timeouts;
    DCB dcb;
    std::string commName = params->Getcom();
    CString com = CString(commName.c_str());

#ifdef LEDO_Rd_comm_async
    handle = CreateFile(com, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_FLAG_OVERLAPPED, NULL);
#else
    handle = CreateFile(com, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
#endif
    if (INVALID_HANDLE_VALUE == handle)
    {
        api_log_MsgDebug("create COMM (%s) failed, errno:%d", commName.c_str(), GetLastError());
        return LEDO_EIO;
    }

    timeouts.ReadIntervalTimeout = CONSOLEctl_comm_timeout_seconds();
    timeouts.ReadTotalTimeoutMultiplier = 0;
    timeouts.ReadTotalTimeoutConstant = 0;
    if (!SetCommTimeouts(handle, &timeouts))
    {
        api_log_MsgError("SetCommTimeouts (%s) failed, errno:%d", commName.c_str(), GetLastError());
        CloseHandle(handle);
        return LEDO_EAGAIN;
    }
    
    if (!GetCommState(handle, &dcb))
    {
        api_log_MsgError("GetCommState (%s) failed, errno:%d", commName.c_str(), GetLastError());
        CloseHandle(handle);
        return LEDO_EAGAIN;
    }

    dcb.BaudRate    = params->Getbps();
    dcb.ByteSize    = 8;
    dcb.Parity      = Parity;//default: NOPARITY
    dcb.StopBits    = ONESTOPBIT;
    if (!SetCommState(handle, &dcb))
    {
        api_log_MsgDebug("SetCommState (%s) failed, errno:%d", commName.c_str(), GetLastError());
        CloseHandle(handle);
        return LEDO_EAGAIN;
    }
    
    if (!PurgeComm(handle, PURGE_RXCLEAR | PURGE_TXCLEAR | PURGE_RXABORT | PURGE_TXABORT))
    {
        api_log_MsgError("PurgeComm (%s) failed, errno:%d", commName.c_str(), GetLastError());
        CloseHandle(handle);
        return LEDO_EAGAIN;
    }

    *handleptr = handle;
    return LEDO_ESUCCESS;
}

int console_Readdata(HANDLE handle, char* buffer, int bufflen)
{
    BOOL result = FALSE;
    DWORD err = 0;
    COMSTAT comst;
    DWORD len = 0;
    
    /* 清除串口错误 */
    ClearCommError(handle, &err, &comst);
    memset(buffer, 0, bufflen);

    /* 同步读 */
    result = ReadFile(handle, buffer, bufflen, &len, NULL);
    if (TRUE != result)
    {
        api_log_MsgError("read data failed, errno:%d", GetLastError());
        return LEDO_EIO;
    }

    if (len != bufflen)
    {
        api_log_MsgError("read invalid data, bufflen:%d, len:%d", bufflen, len);
        return LEDO_EUNEXPECTED;
    }

    api_log_MsgDebug("read data success, len:%d", len);
    return LEDO_ESUCCESS;
}

int console_Writedata(HANDLE handle, char* data, int datalen)
{
    BOOL result = FALSE;
    DWORD err = 0;
    DWORD len = 0;
    COMSTAT comst;
    unsigned int count = 0;
    
    /* 清除串口错误 */
    ClearCommError(handle, &err, &comst);

    OVERLAPPED ov;
    memset(&ov, 0, sizeof(OVERLAPPED));
    ov.hEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
    ov.Offset = 0;

    /* 下发命令 */
    result = WriteFile(handle, data, datalen, &len, &ov);
    if (TRUE != result)
    {
        if (GetLastError() == ERROR_IO_PENDING)
        {
        wait_on:
            result = GetOverlappedResult(handle, &ov,  &len, FALSE);
        }

        if (count >= CONSOLEctl_operate_timeout_times())
        {
            CloseHandle(ov.hEvent);
            ov.hEvent = NULL;
                
            api_log_MsgError("write command timeout");
            return LEDO_ETIMEOUT;
        }
        
        if (TRUE != result)
        {
            Sleep(25);
            count++;
            goto wait_on;
        }
    }

    CloseHandle(ov.hEvent);
    ov.hEvent = NULL;
    
    return LEDO_ESUCCESS;
}

static unsigned char crcmemsbybit(unsigned char* ptr, unsigned char len)
{
    unsigned char j = 0;
    unsigned char crcval = 0;
    unsigned char byte = 0;

    api_log_MsgDebug("crcmemsbybit, len:%d", len);
    
    for (j = 0; j < len; j++)
    {
        byte = *(ptr + j);
        crcval += byte;

        api_log_MsgDebug("byte[%d]:0x%02x, crcval:0x%02x", j, byte, crcval);
    }

    return crcval;
}

void dumpdata(char* data, int len)
{
    int j = 0;
    unsigned char byte = 0;

    api_log_MsgDebug("dumpdata, len:%d", len);
    
    for (j = 0; j < len; j++)
    {
        byte = *((unsigned char*)data + j);
        api_log_MsgWarn("CONSOLE_data[%3d] : 0x%02x", j, byte);
    }
    
    return;
}

int console_MemsReaddata(HANDLE handle, char* buffer, int bufflen, int* outdatalen)
{
    BOOL result = FALSE;
    DWORD err = 0;
    COMSTAT comst;
    unsigned char byte_1st = 0;
    unsigned char byte_2nd = 0;
    unsigned char crccheck = 0;
    unsigned char rcv_crc = 0;
    char datalen = 0;
    int code = 0;
    unsigned char byte0 = 0;
    unsigned char byte1 = 0;
    unsigned char byte2 = 0;
    unsigned char byte3 = 0;
    unsigned int retry_num = 0;
    
    code = console_Readdata(handle, buffer, 4);
    if (LEDO_ESUCCESS != code)
    {
        api_log_MsgError("read MEMS_hdr failed, code:%d", code);
        return code;
    }

fix_data:
    byte0 = *((unsigned char*)buffer);
    byte1 = *((unsigned char*)buffer + 1);
    byte2 = *((unsigned char*)buffer + 2);
    byte3 = *((unsigned char*)buffer + 3);
    
    if (0x68 != byte0 || 0xd != byte1 || 0x0 != byte2 || 0x84 != byte3)
    {
        api_log_MsgDebug("invalid MEMS_hdr, buffer[0]: 0x%02x,buffer[1]:0x%02x, buffer[2]:0x%02x, buffer[3]:0x%02x, retry_num:%u",
            byte0, byte1, byte2, byte3, retry_num);
        
        buffer[0] = (char)byte1;
        buffer[1] = (char)byte2;
        buffer[2] = (char)byte3;
        
        code = console_Readdata(handle, &buffer[3], 1);
        if (LEDO_ESUCCESS != code)
        {
            api_log_MsgError("read MEMS_hdr last byte failed, retry_num:%u, code:%d", retry_num, code);
            return code;
        }

        byte3 = *((unsigned char*)buffer + 3);
        api_log_MsgDebug("retry to fix MEMS_hdr, retry_num:%u, byte3:0x%02x", retry_num, byte3);

        if (retry_num > 0xd)
        {
            api_log_MsgDebug("retry to fix MEMS_hdr failed and reopen console, retry_num:%u", retry_num);
            return LEDO_EUNEXPECTED;
        }

        retry_num++;
        goto fix_data;
    }

    api_log_MsgDebug("MEMS MEMS_hdr[0:3]: 0x%02x 0x%02x 0x%02x 0x%02x",
        byte0, byte1, byte2, byte3);

    datalen = byte1;
    if (datalen < 6 || datalen > bufflen)
    {
        api_log_MsgError("invalid MEMS_hdr_len, datalen:%d, bufflen:%d", datalen, bufflen);
        return LEDO_EINVAL;
    }

    api_log_MsgDebug("MEMS_hdr, datalen:%d", datalen);

    code = console_Readdata(handle, buffer + 4, datalen - 3);
    if (LEDO_ESUCCESS != code)
    {
        api_log_MsgError("read MEMS_body failed, code:%d", code);
        return code;
    }

#ifdef DEBUG_MEMS
    dumpdata(buffer, datalen + 1);
#endif

    rcv_crc = *(buffer + datalen);
    crccheck = crcmemsbybit((unsigned char*)(buffer + 1), datalen - 1);
    if (crccheck != rcv_crc)
    {
        api_log_MsgError("mems crc check error, expected crc 0x%x, rcv_crc:0x%x",
            crccheck, rcv_crc);
        
        //MessageBox(NULL, CString("数据校验错误"), _T("告警信息"), MB_OK);
        return LEDO_EUNEXPECTED;
    }

    *outdatalen = datalen;
    return LEDO_ESUCCESS;
}

