#ifndef __LEDO_CONFIG_H__
#define __LEDO_CONFIG_H__

#include<iostream>
#include <string.h>
#include <string>
#include "ledo_ui_def.h"
#include "ledo_define.h"
#include "ledo_gps.h"
#include "Markup.h"
#include "console_data.h"

#define KEY_ROOT                ("Root")
#define KEY_CAMERA              ("Camera")
#define KEY_CAMERA_NAME         ("CameraName")
#define KEY_TRIGGER_MODE        ("TriggerMode")
#define KEY_TRIGGER_SELECTOR    ("TriggerSelector")
#define KEY_TRIGGER_SOURCE      ("TriggerSource")
#define KEY_EXPOSURE_MODE       ("ExposureMode")
#define KEY_EXPOSURE_TIME       ("ExposureTime")
#define KEY_GAIN                ("Gain")
#define KEY_GAIN_AUTO           ("GainAuto")
#define KEY_GAIN_AUTO_ENABLE    ("GainAutoEnable")
#define KEY_PIXEL_FORMAT        ("PixelFormat")
#define KEY_FRAME_RATE_ENABLE   ("EnableFrameRate")
#define KEY_FRAME_RATE          ("FrameRate")
#define KEY_STATUS_SELECTOR     ("StatusSelector")
#define KEY_WIDTH               ("Width")
#define KEY_HEIGHT              ("Height")
#define KEY_STORATE_DIR         ("StorageDir")
#define KEY_PREFIX_NAME         ("PrefixName")

#define KEY_NODE        ("node")
#define KEY_GPS         ("gps")
#define KEY_COM         ("com")
#define KEY_BPS         ("bps")
#define KEY_BYTE_SIZE   ("byte_size")
#define KEY_TIMEOUT     ("timeout")
#define KEY_OVERLAP     ("overlap")
#define KEY_H           ("h")
#define KEY_PATH        ("path")

#define KEY_CURVE         ("curve")
#define KEY_DISKPATH      ("diskpath")
#define KEY_PATHPREFIX    ("pathprefix")


#define ATTR_DATA       ("data")
#define ATTR_VALUE      ("value")

#define _LP_Li_     ("_LP_")
#define _ACC_     ("_ACC_")
#define _IRI_    ("_IRI_")
#define _PBI_   ("_PB_")

#define ITEM_NEW(_xml_, _k_, _v_) do{\
    _xml_.AddElem(CString(_k_));\
    _xml_.AddAttrib(CString(ATTR_VALUE), CString(_v_));\
}while(0)

#define ITEM_NEW_D(_xml_, _k_, _v_) do{\
    _xml_.AddElem(CString(_k_));\
    _xml_.AddAttrib(CString(ATTR_VALUE), _v_);\
}while(0)

#define ITEM_UPDATE(_xml_, _v_) do{\
    _xml_.SetAttrib(CString(ATTR_VALUE), CString(_v_));\
}while(0)

#define ITEM_UPDATE_D(_xml_, _v_) do{\
    _xml_.SetAttrib(CString(ATTR_VALUE), _v_);\
}while(0)

class cledocameraconfig
{
public:
    cledocameraconfig();
    ~cledocameraconfig();

public:
    cledocameraconfig(const cledocameraconfig& config);
    cledocameraconfig& operator=(const cledocameraconfig& config);
    int operator==(const cledocameraconfig& config);
    int operator!=(const cledocameraconfig& config);
    void Show();
    int Check();
    
public:
    LEDO_member_string_declare(configCameraName)
    LEDO_member_string_declare(configTriggerMode)
    LEDO_member_string_declare(configTriggerSelector)
    LEDO_member_string_declare(configTriggerSource)
    LEDO_member_string_declare(configExposureMode)
    LEDO_member_string_declare(configPixelFormat)
    LEDO_member_string_declare(configGainAuto)
    LEDO_member_string_declare(configAcquisitionStatusSelector)
    LEDO_member_string_declare(configStorageDirectory)
    LEDO_member_string_declare(configBitmapPrefixName)
    
    LEDO_member_int_declare(configExposureTime)
    LEDO_member_int_declare(configGain)
    LEDO_member_int_declare(configWidth)
    LEDO_member_int_declare(configHeight)
    LEDO_member_int_declare(configOffsetX)
    LEDO_member_int_declare(configOffsetY)

    LEDO_member_bool_declare(configAcquisitionFrameRateEnable)
    LEDO_member_bool_declare(configGainAutoEnable)
    LEDO_member_float_declare(configResultingFrameRate)
};

class cledocameraconfigmgr
{
public:
    cledocameraconfigmgr();
    ~cledocameraconfigmgr();

public:
    int LoadConfig(std::string& file, cledocameraconfig& config);
    int CreatConfig(std::string& file, cledocameraconfig& config);
    int SaveConfig(std::string& file, cledocameraconfig& config);
    int CompareConfig(cledocameraconfig& c1, cledocameraconfig& c2);
    int LoadConfigAll(std::string& file, std::vector<cledocameraconfig>& configall);
    int SaveConfigAll(std::string& file, std::vector<cledocameraconfig>& configall);
    int CheckConfig(cledocameraconfig& config);
    void ShowConfig(cledocameraconfig& config);
};

#define LEDO_CAMERA_CONFIG_XML_FILE ("./camera.xml")

class cledogpscommparamsconfigmgr
{
public:
    cledogpscommparamsconfigmgr();
    ~cledogpscommparamsconfigmgr();

public:
    int LoadConfig(std::string& file, cledogpsdatacommparams& config);
    int CreatConfig(std::string& file, cledogpsdatacommparams& config);
    int SaveConfig(std::string& file, cledogpsdatacommparams& config);
    int CompareConfig(cledogpsdatacommparams& c1, cledogpsdatacommparams& c2);
    int LoadConfigAll(std::string& file, std::vector<cledogpsdatacommparams>& configall);
    int SaveConfigAll(std::string& file, std::vector<cledogpsdatacommparams>& configall);
    int CheckConfig(cledogpsdatacommparams& config);
    void ShowConfig(cledogpsdatacommparams& config);
};

#define LEDO_GPSDATA_CONFIG_XML_FILE ("./gps.xml")

class curvecommparamsconfigmgr
{
public:
    curvecommparamsconfigmgr();
    ~curvecommparamsconfigmgr();

public:
    int LoadConfig(std::string& file, cledocommparams& config);
    int CreatConfig(std::string& file, cledocommparams& config);
    int SaveConfig(std::string& file, cledocommparams& config);
    int CompareConfig(cledocommparams& c1, cledocommparams& c2);
    int LoadConfigAll(std::string& file, std::vector<cledocommparams>& configall);
    int SaveConfigAll(std::string& file, std::vector<cledocommparams>& configall);
    int CheckConfig(cledocommparams& config);
    void ShowConfig(cledocommparams& config);
};

#define LEDO_MEMSDATA_CONFIG_XML_FILE ("./memsdata.xml")
#define LEDO_LASERDATA_CONFIG_XML_FILE ("./laserdata.xml")


#endif
