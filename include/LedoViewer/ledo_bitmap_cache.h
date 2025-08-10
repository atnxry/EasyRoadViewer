#ifndef __LEDO_BITMAP_CACHE_H__
#define __LEDO_BITMAP_CACHE_H__

#include "ledo_deps.h"
#include <pylon/PylonIncludes.h>
#include <vector>
#include "threadctrl.h"
#include "ledo_camera.h"

/* 这段代码具有标准的C语言风格 */
struct cledobitmap
{
    struct list_head node;
    enum Pylon::EImageFileFormat imgFmt;
    char* dir;
    void* data;
    int size;
    LEDO_CAMERA_HWTYPE_E cameraType;
    enum Pylon::EPixelType pixelType; 
    uint32_t width;
    uint32_t height;
    uint32_t paddingx;
    enum Pylon::EImageOrientation imgOrientation;
    char prefix[LEDO_PATH_MAX];
    SYSTEMTIME tmstamp;
    __int64 start_pile;
    __int64 offset_pile;
    enum LedoCheckDirection checkdir;
    
    enum Camera_vendor vendor;
    enum MvGvspPixelType enPixelTypeHykon;
};

struct cledobitmaplist
{
    HANDLE lock;
    struct list_head head;
    unsigned char status;
    unsigned int count;
};

class cledobitmapcache
{
public:
    cledobitmapcache();
    ~cledobitmapcache();

public:
    int prepare(int count);
    void post();
    struct cledobitmap* xalloc();
    void xfree(struct cledobitmap* node);
    unsigned int data_num();
    
public:
    void push(LEDO_CAMERA_HWTYPE_E cameraType, Pylon::CPylonBitmapImage& bitmap, std::string& path, std::string& prefix);
    void push_hykon(LEDO_CAMERA_HWTYPE_E cameraType, unsigned char* pData, MV_FRAME_OUT_INFO_EX* pFrameInfo, std::string& path, std::string& prefix);
    struct cledobitmap* pop();
    void setCameraName(std::string& strCameraName);
    std::string& getCameraName();
    unsigned char getStatus();
    void setStatus(unsigned char status);
    int getId();
    void setId(int id);
public:
    struct cledobitmaplist m_lstBitmap;
    struct cledobitmaplist m_lstBitmapFree;
    HANDLE m_lock;
    HANDLE m_lockfree;
    unsigned char m_status;
    int m_id;
    std::string m_strCameraName;
    unsigned int m_imgSize;
    unsigned int m_imgFreeNum;
};

typedef struct tagBITMAP_CACHE_THREAD_INFO_S
{
    HANDLE lock;
    unsigned int ref;
    unsigned char stop;
    THREAD_S* thread;
    int (*callback)(char* data, int len, void* ctxt);
    cledobitmapcache* cache;
    void* context;
}BITMAP_CACHE_THREAD_INFO_S;

class cledobitmapcachemgr
{
public:
    cledobitmapcachemgr();
    ~cledobitmapcachemgr();
    int init();
    int run();
    void kill();
public:
    cledobitmapcache* xalloc(std::string& cameraName);
    void xfree(std::string& cameraName);
    void xfree(int id);
public:
    BITMAP_CACHE_THREAD_INFO_S* m_cache_thread_info[LEDO_BITMAP_CACHE_MAX];
    cledobitmapcache m_caches[LEDO_BITMAP_CACHE_MAX];
    HANDLE m_lock;
};

extern cledobitmapcachemgr bitmapcache_mgr;

#endif
