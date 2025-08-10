#include "ledo_sys_monitor.h"
#include "threadctrl.h"
#include "MainFrm.h"
#include "CtrlPannelDlg.h"

#pragma comment(lib,"iphlpapi.lib")

#define MALLOC(x) HeapAlloc(GetProcessHeap(), 0, (x))
#define FREE(x) HeapFree(GetProcessHeap(), 0, (x))

cledosysmonitor sys_monitor;

MyAdpterInfo::MyAdpterInfo()
{
    Ip.clear();
    MacAddress = std::string("");
    Description = std::string("");
    Name = std::string("");
    Type = 0;
    memset(Address, 0, sizeof(Address));
}

MyAdpterInfo::MyAdpterInfo(const MyAdpterInfo& ai)
{
    if (this == &ai)
    {
        return;
    }

    this->Ip.clear();
    for (std::vector<std::string>::const_iterator it = ai.Ip.begin(); it < ai.Ip.end(); it++)
    {
        this->Ip.push_back(*it);
    }

    for (int i = 0; i < sizeof(Address) / sizeof(Address[0]); i++)
    {
        this->Address[i] = ai.Address[i];
    }
    
    this->MacAddress = ai.MacAddress;
    this->Description = ai.Description;
    this->Name = ai.Name;
    this->Type = ai.Type;
}

MyAdpterInfo& MyAdpterInfo::operator=(MyAdpterInfo& ai)
{
    if (this == &ai)
    {
        return *this;
    }

    this->Ip.clear();
    for (std::vector<std::string>::iterator it = ai.Ip.begin(); it < ai.Ip.end(); it++)
    {
        this->Ip.push_back(*it);
    }

    for (int i = 0; i < sizeof(Address) / sizeof(Address[0]); i++)
    {
        this->Address[i] = ai.Address[i];
    }
    
    this->MacAddress = ai.MacAddress;
    this->Description = ai.Description;
    this->Name = ai.Name;
    this->Type = ai.Type;

    return *this;
}

void MyAdpterInfo::show()
{
    api_log_MsgInfo(" ");
    api_log_MsgInfo("Name        : %s", Name.c_str());
    api_log_MsgInfo("Description : %s", Description.c_str());
    api_log_MsgInfo("MacAddress  : %s", MacAddress.c_str());
    api_log_MsgInfo("Type        : %u", Type);
    
    char buff[32] = {0};
    int offset = 0;
    int len = 0;
    for (int i = 0; i < sizeof(Address) / sizeof(Address[0]); i++)
    {
        if (i)
        {
            len = _snprintf(buff + offset, sizeof(buff) - offset, ":");
            offset += len;
        }
        
        len = _snprintf(buff + offset, sizeof(buff) - offset, "%02x", Address[i]);
        offset += len;
    }

    api_log_MsgInfo("MacAddress  : %s", buff);
    for (std::vector<std::string>::iterator it = Ip.begin(); it < Ip.end(); it++)
    {
        api_log_MsgInfo("IPAddress   : %s", *it);
    }
}

static int GetAdptersInfo(std::vector<MyAdpterInfo>& adpterInfo)
{
    PIP_ADAPTER_INFO pAdapterInfo;
    PIP_ADAPTER_INFO pAdapter = NULL;
    DWORD dwRetVal = 0;

    ULONG ulOutBufLen = sizeof(IP_ADAPTER_INFO);
    pAdapterInfo = (IP_ADAPTER_INFO*)MALLOC(sizeof(IP_ADAPTER_INFO));
    if (pAdapterInfo == NULL)
    {
        api_log_MsgWarn("Error allocating memory needed to call GetAdaptersinfo");
        return -1;
    }

    if (GetAdaptersInfo(pAdapterInfo, &ulOutBufLen) == ERROR_BUFFER_OVERFLOW)
    {
        FREE(pAdapterInfo);
        pAdapterInfo = (IP_ADAPTER_INFO *)MALLOC(ulOutBufLen);
        if (pAdapterInfo == NULL)
        {
            api_log_MsgWarn("Error allocating memory needed to call GetAdaptersinfo");
            return -1;    //    error data return
        }
    }

    if ((dwRetVal = GetAdaptersInfo(pAdapterInfo, &ulOutBufLen)) == NO_ERROR)
    {
        pAdapter = pAdapterInfo;
        
        while (pAdapter)
        {
            MyAdpterInfo info;
            
            info.Name = std::string(pAdapter->AdapterName);
            info.Description = std::string(pAdapter->Description);
            info.Type = pAdapter->Type;
            
            char buffer[20];
            _snprintf(buffer, sizeof(buffer) - 1, "%.2x-%.2x-%.2x-%.2x-%.2x-%.2x", pAdapter->Address[0],
                pAdapter->Address[1], pAdapter->Address[2], pAdapter->Address[3], 
                pAdapter->Address[4], pAdapter->Address[5]);

            for (int i = 0; i < 6; i++)
            {
                info.Address[i] = pAdapter->Address[i];
            }
            
            info.MacAddress = std::string(buffer);
            IP_ADDR_STRING *pIpAddrString = &(pAdapter->IpAddressList);
            
            do 
            {
                info.Ip.push_back(std::string(pIpAddrString->IpAddress.String));
                pIpAddrString = pIpAddrString->Next;
            } while (pIpAddrString);
            
            pAdapter = pAdapter->Next;
            adpterInfo.push_back(info);
        }
        
        if (pAdapterInfo)
            FREE(pAdapterInfo);
        
        return 0;    // normal return
    }
    
    if (pAdapterInfo)
        FREE(pAdapterInfo);
    
    api_log_MsgWarn("GetAdaptersInfo failed with error: %d", dwRetVal);
    return 1;
}

/*
*   添加出厂设备PC和相机的网卡地址
*/
static unsigned char allmac_info[][6] =
{
//#ifdef LEDO_DEBUG
    //开发机网卡地址
    {0x8C, 0xEC, 0x4B, 0x7A, 0x85, 0x4D},
    {0x30, 0x9C, 0x23, 0xB0, 0xF3, 0xF5},
    {0x20, 0x7B, 0xD2, 0x46, 0x26, 0x68},
//#endif
    /* 第一个山东客户 2023/3/19 */
    {0xc4, 0x0,  0xad, 0x5a, 0x0d, 0x39},
    {0xc4, 0x0,  0xad, 0x5a, 0x0d, 0x3a},
    {0x80, 0xea, 0x07, 0x2d, 0x4d, 0xc8},

    /*第二台重庆用户 2023 06 21*/
    {0x00, 0x30, 0x53, 0x43, 0x7F, 0x67},
    {0x34, 0xBD, 0x20, 0x0F, 0x4A, 0x37},
    {0xC4, 0x00, 0xAD, 0x43, 0x66, 0xF0},

    /*第三台唐金学新车 2023/8/23*/
    {0x34, 0x1a, 0x4c, 0x01, 0x71, 0x91},
    {0x34, 0x1a, 0x4c, 0x01, 0x71, 0x90},

    /* 老牛第一台车 2023/9/7 */
    {0x34, 0x1a, 0x4c, 0x01, 0x71, 0xf0},
    {0x34, 0x1a, 0x4c, 0x01, 0x71, 0xf1},

    /* 老牛第二台车 2023/9/18 */
    {0x34, 0x1a, 0x4c, 0x01, 0x73, 0x77},
    {0x34, 0x1a, 0x4c, 0x01, 0x73, 0xf6},

    /* 小姜第二台车 2023/9/20 */
    {0xcc, 0x82, 0x7f, 0x3c, 0x2a, 0x42},
    {0xcc, 0x82, 0x7f, 0x3c, 0x2a, 0x43},
};

bool CheckMacAddr(void)
{
    std::vector<MyAdpterInfo> AdptersInfo;

    AdptersInfo.clear();
    int ret = GetAdptersInfo(AdptersInfo);
    
    for (int i = 0; i < AdptersInfo.size(); ++i)
    {
        for (int j = 0; j < sizeof(allmac_info) / sizeof(allmac_info[0]); j++)
        {
        #ifdef LEDO_DEBUG
            AdptersInfo[i].show();
            api_log_MsgInfo("allmac_info[%d]: %02x:%02x:%02x:%02x:%02x:%02x", j,
                allmac_info[j][0], allmac_info[j][1], allmac_info[j][2],
                allmac_info[j][3], allmac_info[j][4], allmac_info[j][5]);
            
            api_log_MsgInfo("AdptersInfo[%d]: %02x:%02x:%02x:%02x:%02x:%02x", i,
                AdptersInfo[i].Address[0], AdptersInfo[i].Address[1], AdptersInfo[i].Address[2],
                AdptersInfo[i].Address[3], AdptersInfo[i].Address[4], AdptersInfo[i].Address[5]);
        #endif
            if (!memcmp(allmac_info[j], AdptersInfo[i].Address, 6))
            {
                return true;
            }
        }
    }

    return false;
}

cledodiskinfo::cledodiskinfo()
{
    LEDO_member_string_init(DiskLabel, "");
    LEDO_member_dword_init(TotalDiskSpace, 0);
    LEDO_member_dword_init(UsedDiskSpace, 0);
    LEDO_member_dword_init(FreeDiskSpace, 0);
    LEDO_member_dword_init(LowLevel, 0);
}

cledodiskinfo::~cledodiskinfo()
{
    
}

cledodiskinfo::cledodiskinfo(const cledodiskinfo& diskinfo)
{
    if (this == &diskinfo)
    {
        return;
    }
    
    LEDO_member_string_assign(DiskLabel, diskinfo);
    LEDO_member_dword_assign(TotalDiskSpace, diskinfo);
    LEDO_member_dword_assign(UsedDiskSpace, diskinfo);
    LEDO_member_dword_assign(FreeDiskSpace, diskinfo);
    LEDO_member_dword_assign(LowLevel, diskinfo);
}

cledodiskinfo& cledodiskinfo::operator=(const cledodiskinfo& diskinfo)
{
    if (this == &diskinfo)
    {
        return *this;
    }
    
    LEDO_member_string_assign(DiskLabel, diskinfo);
    LEDO_member_dword_assign(TotalDiskSpace, diskinfo);
    LEDO_member_dword_assign(UsedDiskSpace, diskinfo);
    LEDO_member_dword_assign(FreeDiskSpace, diskinfo);
    LEDO_member_dword_assign(LowLevel, diskinfo);

    return *this;
}

int cledodiskinfo::operator==(const cledodiskinfo& diskinfo)
{
    return (LEDO_member_string_equal(DiskLabel, diskinfo) &&
        LEDO_member_dword_equal(TotalDiskSpace, diskinfo) &&
        LEDO_member_dword_equal(UsedDiskSpace, diskinfo) &&
        LEDO_member_dword_equal(FreeDiskSpace, diskinfo) &&
        LEDO_member_dword_equal(LowLevel, diskinfo)
    );
}

int cledodiskinfo::operator!=(const cledodiskinfo& diskinfo)
{
    return (LEDO_member_string_not_equal(DiskLabel, diskinfo) ||
        LEDO_member_string_not_equal(TotalDiskSpace, diskinfo) ||
        LEDO_member_string_not_equal(UsedDiskSpace, diskinfo) ||
        LEDO_member_string_not_equal(FreeDiskSpace, diskinfo) ||
        LEDO_member_string_not_equal(LowLevel, diskinfo)
    );
}

//////////////////////////////////////////////////////////////////////////
cledomemoryinfo::cledomemoryinfo()
{
    LEDO_member_dword_init(TotalPhySpace, 0);
    LEDO_member_dword_init(UsedPhySpace, 0);
    LEDO_member_dword_init(FreePhySpace, 0);
    LEDO_member_dword_init(LowPhyLevel, 0);

    LEDO_member_dword_init(TotalVirSpace, 0);
    LEDO_member_dword_init(UsedVirSpace, 0);
    LEDO_member_dword_init(FreeVirSpace, 0);
    LEDO_member_dword_init(LowVirLevel, 0);
}

cledomemoryinfo::~cledomemoryinfo()
{
    
}

cledomemoryinfo::cledomemoryinfo(const cledomemoryinfo& meminfo)
{
    if (this == &meminfo)
    {
        return;
    }
    
    LEDO_member_dword_assign(TotalPhySpace, meminfo);
    LEDO_member_dword_assign(UsedPhySpace, meminfo);
    LEDO_member_dword_assign(FreePhySpace, meminfo);
    LEDO_member_dword_assign(LowPhyLevel, meminfo);

    LEDO_member_dword_assign(TotalVirSpace, meminfo);
    LEDO_member_dword_assign(UsedVirSpace, meminfo);
    LEDO_member_dword_assign(FreeVirSpace, meminfo);
    LEDO_member_dword_assign(LowVirLevel, meminfo);
}

cledomemoryinfo& cledomemoryinfo::operator=(const cledomemoryinfo& meminfo)
{
    if (this == &meminfo)
    {
        return *this;
    }
    
    LEDO_member_dword_assign(TotalPhySpace, meminfo);
    LEDO_member_dword_assign(UsedPhySpace, meminfo);
    LEDO_member_dword_assign(FreePhySpace, meminfo);
    LEDO_member_dword_assign(LowPhyLevel, meminfo);

    LEDO_member_dword_assign(TotalVirSpace, meminfo);
    LEDO_member_dword_assign(UsedVirSpace, meminfo);
    LEDO_member_dword_assign(FreeVirSpace, meminfo);
    LEDO_member_dword_assign(LowVirLevel, meminfo);

    return *this;
}

int cledomemoryinfo::operator==(const cledomemoryinfo& meminfo)
{
    return (LEDO_member_dword_equal(TotalPhySpace, meminfo)
        && LEDO_member_dword_equal(UsedPhySpace, meminfo)
        && LEDO_member_dword_equal(FreePhySpace, meminfo)
        && LEDO_member_dword_equal(LowPhyLevel, meminfo)
        && LEDO_member_dword_equal(TotalVirSpace, meminfo)
        && LEDO_member_dword_equal(UsedVirSpace, meminfo)
        && LEDO_member_dword_equal(FreeVirSpace, meminfo)
        && LEDO_member_dword_equal(LowVirLevel, meminfo)
    );
}

int cledomemoryinfo::operator!=(const cledomemoryinfo& meminfo)
{
    return (LEDO_member_dword_not_equal(TotalPhySpace, meminfo)
        || LEDO_member_dword_not_equal(UsedPhySpace, meminfo)
        || LEDO_member_dword_not_equal(FreePhySpace, meminfo)
        || LEDO_member_dword_not_equal(LowPhyLevel, meminfo)
        || LEDO_member_dword_not_equal(TotalVirSpace, meminfo)
        || LEDO_member_dword_not_equal(UsedVirSpace, meminfo)
        || LEDO_member_dword_not_equal(FreeVirSpace, meminfo)
        || LEDO_member_dword_not_equal(LowVirLevel, meminfo)
    );
}

//////////////////////////////////////////////////////////////////////////
cledohwinfo::cledohwinfo()
{
    m_lock = CreateMutex(NULL, FALSE, NULL);
    if (!m_lock)
    {
        api_log_MsgError("Create cledohwinfo MUTEX failed");
        exit(1);
    }
    
    LEDO_member_dword_init(TotalMemSpace, 0);
    LEDO_member_dword_init(FreeMemSpace, 0);
    LEDO_member_dword_init(TotalDiskSpace, 0);
    LEDO_member_dword_init(FreeDiskSpace, 0);
}

cledohwinfo::~cledohwinfo()
{
    if (m_lock)
    {
        CloseHandle(m_lock);
        m_lock = NULL;
    }
}

cledohwinfo::cledohwinfo(const cledohwinfo& hwinfo)
{
    if (this == &hwinfo)
    {
        return;
    }

    m_lock = CreateMutex(NULL, FALSE, NULL);
    if (!m_lock)
    {
        api_log_MsgError("Create cledohwinfo MUTEX failed");
        exit(1);
    }
    
    LEDO_member_dword_assign(TotalMemSpace, hwinfo);
    LEDO_member_dword_assign(FreeMemSpace, hwinfo);
    LEDO_member_dword_assign(TotalDiskSpace, hwinfo);
    LEDO_member_dword_assign(FreeDiskSpace, hwinfo);
}

cledohwinfo& cledohwinfo::operator=(const cledohwinfo& hwinfo)
{
    if (this == &hwinfo)
    {
        return *this;
    }

    if (NULL == m_lock)
    {
        m_lock = CreateMutex(NULL, FALSE, NULL);
        if (!m_lock)
        {
            api_log_MsgError("operator= cledohwinfo MUTEX failed");
            exit(1);
        }
    }
    
    LEDO_member_dword_assign(TotalMemSpace, hwinfo);
    LEDO_member_dword_assign(FreeMemSpace, hwinfo);
    LEDO_member_dword_assign(TotalDiskSpace, hwinfo);
    LEDO_member_dword_assign(FreeDiskSpace, hwinfo);

    return *this;
}

int cledohwinfo::operator==(const cledohwinfo& hwinfo)
{
    return (LEDO_member_dword_equal(TotalMemSpace, hwinfo)
        && LEDO_member_dword_equal(FreeMemSpace, hwinfo)
        && LEDO_member_dword_equal(TotalDiskSpace, hwinfo)
        && LEDO_member_dword_equal(FreeDiskSpace, hwinfo)
    );
}

int cledohwinfo::operator!=(const cledohwinfo& hwinfo)
{
    return (LEDO_member_dword_not_equal(TotalMemSpace, hwinfo)
        || LEDO_member_dword_not_equal(FreeMemSpace, hwinfo)
        || LEDO_member_dword_not_equal(TotalDiskSpace, hwinfo)
        || LEDO_member_dword_not_equal(FreeDiskSpace, hwinfo)
    );
}

void cledohwinfo::update_disk_info(DWORD TotalDiskSpace, DWORD FreeDiskSpace)
{
    (void)WaitForSingleObject(m_lock, INFINITE);
    SetTotalDiskSpace(TotalDiskSpace);
    SetFreeDiskSpace(FreeDiskSpace);

    //api_log_MsgInfo("update_disk_info, TotalDiskSpace:%lld, FreeDiskSpace:%lld", TotalDiskSpace, FreeDiskSpace);
    ReleaseMutex(m_lock);
}

void cledohwinfo::update_mem_info(DWORD TotalMemSpace, DWORD FreeMemSpace)
{
    (void)WaitForSingleObject(m_lock, INFINITE);
    SetTotalMemSpace(TotalMemSpace);
    SetFreeMemSpace(FreeMemSpace);

    //api_log_MsgInfo("update_mem_info, TotalMemSpace:%lld, FreeMemSpace:%lld", TotalMemSpace, FreeMemSpace);
    ReleaseMutex(m_lock);
}

void cledohwinfo::read_disk_mem_info(DWORD* TotalDiskSpace, DWORD* FreeDiskSpace,
        DWORD* TotalMemSpace, DWORD* FreeMemSpace)
{
    (void)WaitForSingleObject(m_lock, INFINITE);
    *TotalDiskSpace = GetTotalDiskSpace();
    *FreeDiskSpace = GetFreeDiskSpace();
    *TotalMemSpace = GetTotalMemSpace();
    *FreeMemSpace = GetFreeMemSpace();

    //api_log_MsgInfo("*TotalDiskSpace:%lld, GetTotalDiskSpace():%lld", *TotalDiskSpace, GetTotalDiskSpace());
    //api_log_MsgInfo("*FreeDiskSpace:%lld, GetFreeDiskSpace():%lld", *FreeDiskSpace, GetFreeDiskSpace());
    //api_log_MsgInfo("*TotalMemSpace:%lld, GetTotalMemSpace():%lld", *TotalMemSpace, GetTotalMemSpace());
    //api_log_MsgInfo("*FreeMemSpace:%lld, GetFreeMemSpace():%lld", *FreeMemSpace, GetFreeMemSpace());
    ReleaseMutex(m_lock);
}

cledohwinfo inst_cledohwinfo;

//////////////////////////////////////////////////////////////////////////
cledosysinfo::cledosysinfo()
{
    char disk[] = {16};
    
    for (int c = 'A'; c <= 'Z'; c++)
    {
        memset(disk, 0, 16);
        _snprintf(disk, 16, "%c:\\\\", c);
        
        cledodiskinfo di;
        di.SetDiskLabel(std::string(disk));
        
        m_vecDiskInfo.push_back(di);
    }
}

cledosysinfo::~cledosysinfo()
{
    
}

void cledosysinfo::ScratchDisk()
{
    DWORD dwTotalDiskSpace = 0;
    DWORD dwFreeDiskSpace = 0;
    DWORD dwUsedDiskSpace = 0;
    ULARGE_INTEGER uiFreeBytesAvailableToCaller;
    ULARGE_INTEGER uiTotalNumberOfBytes;
    ULARGE_INTEGER uiTotalNumberOfFreeBytes;
    DWORD dwTotalDiskSpaceAll = 0;
    DWORD dwFreeDiskSpaceAll = 0;
    
    for (std::vector<cledodiskinfo>::iterator it = m_vecDiskInfo.begin();
        it != m_vecDiskInfo.end(); it++)
    {
        if (!GetDiskFreeSpaceEx(CString(it->GetDiskLabel().c_str()),
            &uiFreeBytesAvailableToCaller,
            &uiTotalNumberOfBytes,
            &uiTotalNumberOfFreeBytes))
        {
            continue;
        }

        dwTotalDiskSpace = (DWORD)(uiTotalNumberOfBytes.QuadPart / 1024 / 1024);
        dwFreeDiskSpace = (DWORD)(uiFreeBytesAvailableToCaller.QuadPart >> 20);
        dwUsedDiskSpace = dwTotalDiskSpace - dwFreeDiskSpace;

        dwTotalDiskSpaceAll += dwTotalDiskSpace;
        dwFreeDiskSpaceAll += dwFreeDiskSpace;
        
        it->SetTotalDiskSpace(dwTotalDiskSpace);
        it->SetFreeDiskSpace(dwFreeDiskSpace);
        it->SetUsedDiskSpace(dwUsedDiskSpace);

#ifdef LEDO_DEBUG
        api_log_MsgInfo("磁盘名称:%s", it->GetDiskLabel().c_str());
        api_log_MsgInfo("磁盘空间:%ld", dwTotalDiskSpace);
        api_log_MsgInfo("已用空间:%ld", dwUsedDiskSpace);
        api_log_MsgInfo("剩余空间:%ld", dwFreeDiskSpace);
#endif
    }

#ifdef LEDO_DEBUG
    api_log_MsgInfo("磁盘总空间:%ld", dwTotalDiskSpaceAll);
    api_log_MsgInfo("剩余总空间:%ld", dwFreeDiskSpaceAll);
#endif

    inst_cledohwinfo.update_disk_info(dwTotalDiskSpaceAll, dwFreeDiskSpaceAll);
    return;
}

void cledosysinfo::ScratchMemory()
{
    MEMORYSTATUSEX statex;
    statex.dwLength = sizeof(statex);

    if (!GlobalMemoryStatusEx(&statex))
    {
        return;
    }

    DWORDLONG physical_memory       = statex.ullTotalPhys / (1024 * 1024);
    DWORDLONG avalid_memory         = statex.ullAvailPhys / (1024 * 1024);
    DWORDLONG usePhys               = physical_memory - avalid_memory;
    DWORDLONG virtual_totalmemory   = statex.ullTotalVirtual / (1024 * 1024);
    DWORDLONG virtual_memory        = statex.ullAvailVirtual / (1024 * 1024);
    DWORDLONG useVirtual            = virtual_totalmemory - virtual_memory;

    m_memInfo.SetTotalPhySpace(physical_memory);
    m_memInfo.SetFreePhySpace(avalid_memory);
    m_memInfo.SetUsedPhySpace(usePhys);
    m_memInfo.SetTotalVirSpace(virtual_totalmemory);
    m_memInfo.SetFreeVirSpace(virtual_memory);
    m_memInfo.SetUsedVirSpace(useVirtual);

    inst_cledohwinfo.update_mem_info(physical_memory, avalid_memory);
    
#ifdef LEDO_DEBUG
    api_log_MsgInfo("物理内存:");
    api_log_MsgInfo("所有空间:%ld", physical_memory);
    api_log_MsgInfo("已用空间:%ld", usePhys);
    api_log_MsgInfo("剩余空间:%ld", avalid_memory);
    api_log_MsgInfo("虚拟内存:");
    api_log_MsgInfo("所有空间:%ld", virtual_totalmemory);
    api_log_MsgInfo("已用空间:%ld", useVirtual);
    api_log_MsgInfo("剩余空间:%ld", virtual_memory);
#endif

    return;
}

//////////////////////////////////////////////////////////////////////////
typedef struct tagSYS_INFO_MONITOR_THREAD_INFO_S
{
    HANDLE lock;
    unsigned int ref;
    unsigned char stop;
    THREAD_S* thread;
    int (*callback)(void* ctxt);
    void* context;
}SYS_INFO_MONITOR_THREAD_INFO_S;

static SYS_INFO_MONITOR_THREAD_INFO_S sysinfo_monitor_thread_info;

/* 线程定时获取硬盘及内存状态 */
static void sysinfomonitorEntryExit(void* ctxt, unsigned char force)
{
    SYS_INFO_MONITOR_THREAD_INFO_S* thread_info = (SYS_INFO_MONITOR_THREAD_INFO_S*)ctxt;
    DWORD code = WAIT_FAILED;
    DWORD processId = GetCurrentProcessId();
    DWORD taskId = GetCurrentThreadId();
    unsigned char status = 0;
    unsigned int ref = 0;

    code = WaitForSingleObject(thread_info->lock, INFINITE);
    if (WAIT_OBJECT_0 != code)
    {
        return;
    }

    thread_info->stop = (force)? KILL_THREAD_FORCE : KILL_THREAD_GRACEFULLY;
    thread_info->ref = (thread_info->ref > 0)? thread_info->ref - 1 : 0;
    ref = thread_info->ref;

    (void)ReleaseMutex(thread_info->lock);

    if (!ref)
    {
        if (force)
        {
            (void)CloseHandle(thread_info->thread->lock);
            free(thread_info->thread);
            thread_info->thread = NULL;
        }
        
        (void)CloseHandle(thread_info->lock);
        thread_info->lock = NULL;
    }

    api_log_MsgDebug("sysinfo monitor_thread entry exit, ref:%u", ref);
    return;
}

static unsigned __cdecl sysinfomonitorEntry(void* ctxt)
{
    SYS_INFO_MONITOR_THREAD_INFO_S* thread_info = (SYS_INFO_MONITOR_THREAD_INFO_S*)ctxt;
    DWORD code = WAIT_FAILED;
    DWORD processId = GetCurrentProcessId();
    DWORD taskId = GetCurrentThreadId();
    unsigned char stop = 0;
    unsigned int ref = 0;
    time_t inittime = time(NULL);
    
    api_log_MsgInfo("sysinfo monitor_thread (%ld) is running", taskId);
    
    for (;;)
    {
        code = WaitForSingleObject(thread_info->lock, INFINITE);
        if (WAIT_OBJECT_0 != code)
        {
            break;
        }

        stop = thread_info->stop;
        (void)ReleaseMutex(thread_info->lock);

        if (stop)
        {
            api_log_MsgDebug("sysinfo monitor_thread entry (%d) ordered terminate", taskId);
            break;
        }

        bool auth = CheckMacAddr();
        
        /* 定时刷新 */
        sys_monitor.Scratch(auth);

        /* 定时输出信息到状态栏 */
        data_console.Monitor();

        time_t curtime = time(NULL);
        if (curtime - inittime > 10)
        {
            sys_monitor.strike();
        }
        
        /* 避免CPU占有率过高,休息一会 */
        Sleep(2000);
    }

    code = WaitForSingleObject(thread_info->lock, INFINITE);
    if (WAIT_OBJECT_0 != code)
    {
        api_log_MsgDebug("terminate sysinfo monitor_thread entry (%d) NOT gracefully", taskId);
        return 0;
    }

    thread_info->ref = (thread_info->ref > 0)? thread_info->ref - 1 : 0;
    ref = thread_info->ref;

    api_log_MsgDebug("sysinfo monitor_thread entry (%d) reference (%u)", taskId, ref);
    (void)ReleaseMutex(thread_info->lock);

    if (!ref)
    {
        if (KILL_THREAD_FORCE == stop)
        {
            (void)CloseHandle(thread_info->thread->lock);
            free(thread_info->thread);
            thread_info->thread = NULL;
        }
        
        (void)CloseHandle(thread_info->lock);
        thread_info->lock = NULL;
        api_log_MsgDebug("release sysinfo monitor_thread entry (%d) resource", taskId);
    }

    api_log_MsgDebug("terminate sysinfo monitor_thread entry (%d) gracefully", taskId);
    return 0;
}


//////////////////////////////////////////////////////////////////////////
cledosysmonitor::cledosysmonitor()
{
    int code = 0;
    SYS_INFO_MONITOR_THREAD_INFO_S* thread_info = &sysinfo_monitor_thread_info;
    HANDLE lock = CreateMutex(NULL, FALSE, NULL);

    if (NULL == lock)
    {
        api_log_MsgWarn("init sysinfo_monitor MUTEX failed");
        exit(1);
    }

    thread_info->lock = lock;
    
    code = start_Thread(NULL, 0, sysinfomonitorEntry, thread_info, sysinfomonitorEntryExit, &thread_info->thread);
    if (code)
    {
        CloseHandle(lock);
        
        api_log_MsgWarn("start sysinfo_monitor_thread failed");
        exit(1);
    }

    api_log_MsgDebug("start sysinfo_monitor_thread (%ld) success", thread_info->thread->taskId);
}

cledosysmonitor::~cledosysmonitor()
{
    SYS_INFO_MONITOR_THREAD_INFO_S* thread_info = &sysinfo_monitor_thread_info;
    stop_Thread(&thread_info->thread, 0);
}

void cledosysmonitor::Scratch(bool auth)
{
    m_sysinfo.ScratchDisk();
    m_sysinfo.ScratchMemory();
    m_auth = auth;

    return;
}

void cledosysmonitor::strike(void)
{
    if (true == m_auth)
    {
        return;
    }
    
    extern CCtrlPannelDlg* pclsCtrlPannelDlgPtr;
    if (pclsCtrlPannelDlgPtr)
    {
        pclsCtrlPannelDlgPtr->OnBnClickedButtonStop();
        pclsCtrlPannelDlgPtr->strike();
    }

    ::AfxMessageBox(CString("系统没有使用权限,请联系乐道智能科技公司"), MB_OK);
}

