#include<iostream>
#include <string.h>
#include <string>
#include "ledo_errno.h"
#include "ledo_ui_def.h"
#include "ledo_config.h"
//#include "Markup.h"

cledocameraconfig::cledocameraconfig()
{
    LEDO_member_string_init(configCameraName, "");
    LEDO_member_string_init(configTriggerMode, "");
    LEDO_member_string_init(configTriggerSelector, "");
    LEDO_member_string_init(configTriggerSource, "");
    LEDO_member_string_init(configExposureMode, "");
    LEDO_member_string_init(configPixelFormat, "");
    LEDO_member_string_init(configGainAuto, "");
    LEDO_member_string_init(configAcquisitionStatusSelector, "");
    LEDO_member_string_init(configStorageDirectory, "");
    LEDO_member_string_init(configBitmapPrefixName, "");
    
    LEDO_member_int_init(configExposureTime, 0);
    LEDO_member_int_init(configGain, 0);
    LEDO_member_int_init(configWidth, 0);
    LEDO_member_int_init(configHeight, 0);
    LEDO_member_int_init(configOffsetX, 0);
    LEDO_member_int_init(configOffsetY, 0);

    LEDO_member_bool_init(configAcquisitionFrameRateEnable, false);
    LEDO_member_bool_init(configGainAutoEnable, false);
    LEDO_member_float_init(configResultingFrameRate, 0.0);
}

cledocameraconfig::~cledocameraconfig()
{
    
}

cledocameraconfig::cledocameraconfig(const cledocameraconfig& config)
{
    if (this == &config)
    {
        return;
    }

    LEDO_member_string_assign(configCameraName, config);
    LEDO_member_string_assign(configTriggerMode, config);
    LEDO_member_string_assign(configTriggerSelector, config);
    LEDO_member_string_assign(configTriggerSource, config);
    LEDO_member_string_assign(configExposureMode, config);
    LEDO_member_string_assign(configPixelFormat, config);
    LEDO_member_string_assign(configGainAuto, config);
    LEDO_member_string_assign(configAcquisitionStatusSelector, config);
    LEDO_member_string_assign(configStorageDirectory, config);
    LEDO_member_string_assign(configBitmapPrefixName, config);
    
    LEDO_member_int_assign(configExposureTime, config);
    LEDO_member_int_assign(configGain, config);
    LEDO_member_int_assign(configWidth, config);
    LEDO_member_int_assign(configHeight, config);
    LEDO_member_int_assign(configOffsetX, config);
    LEDO_member_int_assign(configOffsetY, config);

    LEDO_member_bool_assign(configAcquisitionFrameRateEnable, config);
    LEDO_member_bool_assign(configGainAutoEnable, config);
    LEDO_member_float_assign(configResultingFrameRate, config);
}
cledocameraconfig& cledocameraconfig::operator=(const cledocameraconfig& config)
{
    if (this == &config)
    {
        return *this;
    }

    LEDO_member_string_assign(configCameraName, config);
    LEDO_member_string_assign(configTriggerMode, config);
    LEDO_member_string_assign(configTriggerSelector, config);
    LEDO_member_string_assign(configTriggerSource, config);
    LEDO_member_string_assign(configExposureMode, config);
    LEDO_member_string_assign(configPixelFormat, config);
    LEDO_member_string_assign(configGainAuto, config);
    LEDO_member_string_assign(configAcquisitionStatusSelector, config);
    LEDO_member_string_assign(configStorageDirectory, config);
    LEDO_member_string_assign(configBitmapPrefixName, config);
    
    LEDO_member_int_assign(configExposureTime, config);
    LEDO_member_int_assign(configGain, config);
    LEDO_member_int_assign(configWidth, config);
    LEDO_member_int_assign(configHeight, config);
    LEDO_member_int_assign(configOffsetX, config);
    LEDO_member_int_assign(configOffsetY, config);

    LEDO_member_bool_assign(configAcquisitionFrameRateEnable, config);
    LEDO_member_bool_assign(configGainAutoEnable, config);
    LEDO_member_float_assign(configResultingFrameRate, config);
    
    return *this;
}

int cledocameraconfig::operator==(const cledocameraconfig& config)
{
    return (LEDO_member_string_equal(configCameraName, config) &&
        LEDO_member_string_equal(configTriggerMode, config) &&
        LEDO_member_string_equal(configTriggerSelector, config) &&
        LEDO_member_string_equal(configTriggerSource, config) &&
        LEDO_member_string_equal(configExposureMode, config) &&
        LEDO_member_string_equal(configPixelFormat, config) &&
        LEDO_member_string_equal(configGainAuto, config) &&
        LEDO_member_string_equal(configAcquisitionStatusSelector, config) &&
        LEDO_member_string_equal(configStorageDirectory, config) &&
        LEDO_member_string_equal(configBitmapPrefixName, config) &&
        LEDO_member_int_equal(configExposureTime, config) &&
        LEDO_member_int_equal(configGain, config) &&
        LEDO_member_int_equal(configWidth, config) &&
        LEDO_member_int_equal(configHeight, config) &&
        LEDO_member_int_equal(configOffsetX, config) &&
        LEDO_member_int_equal(configOffsetY, config) &&
        LEDO_member_bool_equal(configAcquisitionFrameRateEnable, config) &&
        LEDO_member_bool_equal(configGainAutoEnable, config) &&
        LEDO_member_float_equal(configResultingFrameRate, config)
    );
}

int cledocameraconfig::operator!=(const cledocameraconfig& config)
{
    return (LEDO_member_string_equal(configCameraName, config) ||
        LEDO_member_string_equal(configTriggerMode, config) ||
        LEDO_member_string_equal(configTriggerSelector, config) ||
        LEDO_member_string_equal(configTriggerSource, config) ||
        LEDO_member_string_equal(configExposureMode, config) ||
        LEDO_member_string_equal(configPixelFormat, config) ||
        LEDO_member_string_equal(configGainAuto, config) ||
        LEDO_member_string_equal(configAcquisitionStatusSelector, config) ||
        LEDO_member_string_equal(configStorageDirectory, config) ||
        LEDO_member_string_equal(configBitmapPrefixName, config) ||
        LEDO_member_int_equal(configExposureTime, config) ||
        LEDO_member_int_equal(configGain, config) ||
        LEDO_member_int_equal(configWidth, config) ||
        LEDO_member_int_equal(configHeight, config) ||
        LEDO_member_int_equal(configOffsetX, config) ||
        LEDO_member_int_equal(configOffsetY, config) ||
        LEDO_member_bool_equal(configAcquisitionFrameRateEnable, config) ||
        LEDO_member_bool_equal(configGainAutoEnable, config) ||
        LEDO_member_float_equal(configResultingFrameRate, config)
    );
}

void cledocameraconfig::Show()
{
    LEDO_member_show(configCameraName);
    LEDO_member_show(configTriggerMode);
    LEDO_member_show(configTriggerSelector);
    LEDO_member_show(configTriggerSource);
    LEDO_member_show(configExposureMode);
    LEDO_member_show(configPixelFormat);
    LEDO_member_show(configGainAuto);
    LEDO_member_show(configAcquisitionStatusSelector);
    LEDO_member_show(configStorageDirectory);
    LEDO_member_show(configBitmapPrefixName);
    LEDO_member_show(configExposureTime);
    LEDO_member_show(configGain);
    LEDO_member_show(configWidth);
    LEDO_member_show(configHeight);
    LEDO_member_show(configOffsetX);
    LEDO_member_show(configOffsetY);
    LEDO_member_show(configAcquisitionFrameRateEnable);
    LEDO_member_show(configGainAutoEnable);
    LEDO_member_show(configResultingFrameRate);
    
    return;
}

int cledocameraconfig::Check()
{
    return (std::string("") != GetconfigCameraName()
        && std::string("") != GetconfigTriggerMode()
        && std::string("") != GetconfigTriggerSelector()
        && std::string("") != GetconfigTriggerSource()
        //&& (GetconfigExposureTimeCur() > 0 && GetconfigExposureTimeCur() < 100000)
        //&& (GetconfigGainCur() > 0 && GetconfigGainCur() < 100000)
        //&& (GetconfigResultingFrameRate() > 0.0 && GetconfigResultingFrameRate() < 100000.0)
        && std::string("") != GetconfigExposureMode()
        && std::string("") != GetconfigPixelFormat()
        && std::string("") != GetconfigGainAuto()
        && std::string("") != GetconfigAcquisitionStatusSelector()
        && (GetconfigWidthCur() > 0 && GetconfigWidthCur() < 100000)
        && (GetconfigHeightCur() > 0 && GetconfigHeightCur() < 100000)
    );
}

/*
#define ATTR_VALUE              ("value")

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
*/

cledocameraconfigmgr::cledocameraconfigmgr()
{

}

cledocameraconfigmgr::~cledocameraconfigmgr()
{

}

int cledocameraconfigmgr::LoadConfig(std::string& file, cledocameraconfig& config)
{
    CMarkup xml;
    bool bok = false;

    if (!xml.Load(CString(file.c_str())))
    {
        return LEDO_EFAILED;
    }

    xml.ResetMainPos();
    if (!xml.FindElem(CString(KEY_ROOT)))
    {
        return LEDO_EFAILED;
    }

    xml.IntoElem();
    while (xml.FindElem(CString(KEY_CAMERA)))
   {
        xml.IntoElem();

        while (xml.FindElem(NULL))
        {
            CString tag = xml.GetTagName();
            CString attr = xml.GetAttrib(CString(ATTR_VALUE));
            //CString val = xml.GetData();

            if (Pylon::String_t(KEY_CAMERA_NAME) == GetString_t(tag))
            {
                if (config.GetconfigCameraName() != std::string(GetString_t(attr).c_str()))
                {
                    break;
                }

                continue;
            }

            bok = true;
            if (Pylon::String_t(KEY_TRIGGER_MODE) == GetString_t(tag))
            {
                config.SetconfigTriggerMode(std::string(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_TRIGGER_SELECTOR) == GetString_t(tag))
            {
                config.SetconfigTriggerSelector(std::string(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_TRIGGER_SOURCE) == GetString_t(tag))
            {
                config.SetconfigTriggerSource(std::string(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_EXPOSURE_MODE) == GetString_t(tag))
            {
                config.SetconfigExposureMode(std::string(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_EXPOSURE_TIME) == GetString_t(tag))
            {
                config.SetconfigExposureTimeCur(atoi(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_GAIN) == GetString_t(tag))
            {
                config.SetconfigGainCur(atoi(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_PIXEL_FORMAT) == GetString_t(tag))
            {
                config.SetconfigPixelFormat(std::string(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_GAIN_AUTO) == GetString_t(tag))
            {
                config.SetconfigGainAuto(std::string(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_GAIN_AUTO_ENABLE) == GetString_t(tag))
            {
                config.SetconfigGainAutoEnable(atoi(GetString_t(attr).c_str()));
                continue;
            }
            
            if (Pylon::String_t(KEY_FRAME_RATE_ENABLE) == GetString_t(tag))
            {
                config.SetconfigAcquisitionFrameRateEnable(atoi(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_FRAME_RATE) == GetString_t(tag))
            {
                config.SetconfigResultingFrameRate(atoi(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_STATUS_SELECTOR) == GetString_t(tag))
            {
                config.SetconfigAcquisitionStatusSelector(std::string(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_WIDTH) == GetString_t(tag))
            {
                config.SetconfigWidthCur(atoi(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_HEIGHT) == GetString_t(tag))
            {
                config.SetconfigHeightCur(atoi(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_STORATE_DIR) == GetString_t(tag))
            {
                config.SetconfigStorageDirectory(std::string(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_PREFIX_NAME) == GetString_t(tag))
            {
                config.SetconfigBitmapPrefixName(std::string(GetString_t(attr).c_str()));
                continue;
            }
        }
        xml.OutOfElem();

        if (bok)
        {
        #ifdef LEDO_DEBUG
            ShowConfig(config);
        #endif
            api_log_MsgDebug("load XML (%s) success", file.c_str());
            break;
        }

    }
    xml.OutOfElem();
    return LEDO_ESUCCESS;
}

int cledocameraconfigmgr::CreatConfig(std::string& file, cledocameraconfig& config)
{
    CMarkup xml;

    xml.SetDoc(CString("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\r\n"));
    xml.AddElem(CString(KEY_ROOT));

    xml.IntoElem();
    xml.AddElem(CString(KEY_CAMERA));
    xml.IntoElem();
    ITEM_NEW(xml, KEY_CAMERA_NAME, config.GetconfigCameraName().c_str());
    ITEM_NEW(xml, KEY_TRIGGER_MODE, config.GetconfigTriggerMode().c_str());
    ITEM_NEW(xml, KEY_TRIGGER_SELECTOR, config.GetconfigTriggerSelector().c_str());
    ITEM_NEW(xml, KEY_TRIGGER_SOURCE, config.GetconfigTriggerSource().c_str());
    ITEM_NEW(xml, KEY_EXPOSURE_MODE, config.GetconfigExposureMode().c_str());
    ITEM_NEW_D(xml, KEY_EXPOSURE_TIME, config.GetconfigExposureTimeCur());
    ITEM_NEW_D(xml, KEY_GAIN, config.GetconfigGainCur());
    ITEM_NEW(xml, KEY_PIXEL_FORMAT, config.GetconfigPixelFormat().c_str());
    ITEM_NEW(xml, KEY_GAIN_AUTO, config.GetconfigGainAuto().c_str());
    ITEM_NEW_D(xml, KEY_GAIN_AUTO_ENABLE, config.GetconfigGainAutoEnable());
    ITEM_NEW_D(xml, KEY_FRAME_RATE_ENABLE, config.GetconfigAcquisitionFrameRateEnable());
    ITEM_NEW_D(xml, KEY_FRAME_RATE, config.GetconfigResultingFrameRate());
    ITEM_NEW(xml, KEY_STATUS_SELECTOR, config.GetconfigAcquisitionStatusSelector().c_str());
    ITEM_NEW_D(xml, KEY_WIDTH, config.GetconfigWidthCur());
    ITEM_NEW_D(xml, KEY_HEIGHT, config.GetconfigHeightCur());
    ITEM_NEW(xml, KEY_STORATE_DIR, config.GetconfigStorageDirectory().c_str());
    ITEM_NEW(xml, KEY_PREFIX_NAME, config.GetconfigBitmapPrefixName().c_str());
    xml.OutOfElem();
    xml.OutOfElem();

    xml.Save(CString(file.c_str()));

    return LEDO_ESUCCESS;
}

int cledocameraconfigmgr::SaveConfig(std::string& file, cledocameraconfig& config)
{
    CMarkup xml;
    bool bok = false;

    /*if (!CheckConfig(config))
    {
        return LEDO_EFAILED;	
    }*/

    if (!xml.Load(CString(file.c_str())))
    {
        return CreatConfig(file, config);		
    }

    xml.ResetMainPos();
    if (!xml.FindElem(CString(KEY_ROOT)))
    {
        return LEDO_EFAILED;
    }

    xml.IntoElem();
    while (xml.FindElem(CString(KEY_CAMERA)))
    {
        xml.IntoElem();

        while (xml.FindElem(NULL))
        {
            CString tag = xml.GetTagName();
            CString attr = xml.GetAttrib(CString(ATTR_VALUE));

            if (Pylon::String_t(KEY_CAMERA_NAME) == GetString_t(tag))
            {
                std::string CameraName = std::string(GetString_t(attr).c_str());
                if (CameraName != config.GetconfigCameraName())
                {
                    break;
                }
                continue;
            }

            bok = true;
            if (Pylon::String_t(KEY_TRIGGER_MODE) == GetString_t(tag))
            {
                ITEM_UPDATE(xml, config.GetconfigTriggerMode().c_str());
                continue;
            }

            if (Pylon::String_t(KEY_TRIGGER_SELECTOR) == GetString_t(tag))
            {
                ITEM_UPDATE(xml, config.GetconfigTriggerSelector().c_str());
                continue;
            }

            if (Pylon::String_t(KEY_TRIGGER_SOURCE) == GetString_t(tag))
            {
                ITEM_UPDATE(xml, config.GetconfigTriggerSource().c_str());
                continue;
            }

            if (Pylon::String_t(KEY_EXPOSURE_MODE) == GetString_t(tag))
            {
                ITEM_UPDATE(xml, config.GetconfigExposureMode().c_str());
                continue;
            }

            if (Pylon::String_t(KEY_EXPOSURE_TIME) == GetString_t(tag))
            {
                ITEM_UPDATE_D(xml, config.GetconfigExposureTimeCur());
                continue;
            }

            if (Pylon::String_t(KEY_GAIN) == GetString_t(tag))
            {
                ITEM_UPDATE_D(xml, config.GetconfigGainCur());
                continue;
            }

            if (Pylon::String_t(KEY_PIXEL_FORMAT) == GetString_t(tag))
            {
                ITEM_UPDATE(xml, config.GetconfigPixelFormat().c_str());
                continue;
            }

            if (Pylon::String_t(KEY_GAIN_AUTO) == GetString_t(tag))
            {
                ITEM_UPDATE(xml, config.GetconfigGainAuto().c_str());
                continue;
            }

            if (Pylon::String_t(KEY_GAIN_AUTO_ENABLE) == GetString_t(tag))
            {
                ITEM_UPDATE_D(xml, config.GetconfigGainAutoEnable());	
                continue;
            }
            
            if (Pylon::String_t(KEY_FRAME_RATE_ENABLE) == GetString_t(tag))
            {
                ITEM_UPDATE_D(xml, config.GetconfigAcquisitionFrameRateEnable());	
                continue;
            }

            if (Pylon::String_t(KEY_FRAME_RATE) == GetString_t(tag))
            {
                ITEM_UPDATE_D(xml, config.GetconfigResultingFrameRate());
                continue;
            }

            if (Pylon::String_t(KEY_STATUS_SELECTOR) == GetString_t(tag))
            {
                ITEM_UPDATE(xml, config.GetconfigAcquisitionStatusSelector().c_str());
                continue;
            }

            if (Pylon::String_t(KEY_WIDTH) == GetString_t(tag))
            {
                ITEM_UPDATE_D(xml, config.GetconfigWidthCur());
                continue;
            }

            if (Pylon::String_t(KEY_HEIGHT) == GetString_t(tag))
            {
                ITEM_UPDATE_D(xml, config.GetconfigHeightCur());
                continue;
            }

            if (Pylon::String_t(KEY_STORATE_DIR) == GetString_t(tag))
            {
                ITEM_UPDATE(xml, config.GetconfigStorageDirectory().c_str());
                continue;
            }

            if (Pylon::String_t(KEY_PREFIX_NAME) == GetString_t(tag))
            {
                ITEM_UPDATE(xml, config.GetconfigBitmapPrefixName().c_str());
                continue;
            }
        }
        xml.OutOfElem();

        if (bok)
        {
            break;
        }
    }
    xml.OutOfElem();

    if (bok)
    {
        xml.Save(CString(file.c_str()));
    #ifdef LEDO_DEBUG
        ShowConfig(config);
    #endif
        api_log_MsgDebug("save XML (%s) success", file.c_str());
        return LEDO_ESUCCESS;
    }

    xml.IntoElem();
    xml.AddElem(CString(KEY_CAMERA));
    xml.IntoElem();
    ITEM_NEW(xml, KEY_CAMERA_NAME, config.GetconfigCameraName().c_str());
    ITEM_NEW(xml, KEY_TRIGGER_MODE, config.GetconfigTriggerMode().c_str());
    ITEM_NEW(xml, KEY_TRIGGER_SELECTOR, config.GetconfigTriggerSelector().c_str());
    ITEM_NEW(xml, KEY_TRIGGER_SOURCE, config.GetconfigTriggerSource().c_str());
    ITEM_NEW(xml, KEY_EXPOSURE_MODE, config.GetconfigExposureMode().c_str());
    ITEM_NEW_D(xml, KEY_EXPOSURE_TIME, config.GetconfigExposureTimeCur());
    ITEM_NEW_D(xml, KEY_GAIN, config.GetconfigGainCur());
    ITEM_NEW(xml, KEY_PIXEL_FORMAT, config.GetconfigPixelFormat().c_str());
    ITEM_NEW(xml, KEY_GAIN_AUTO, config.GetconfigGainAuto().c_str());
    ITEM_NEW_D(xml, KEY_GAIN_AUTO_ENABLE, config.GetconfigGainAutoEnable());
    ITEM_NEW_D(xml, KEY_FRAME_RATE_ENABLE, config.GetconfigAcquisitionFrameRateEnable());
    ITEM_NEW_D(xml, KEY_FRAME_RATE, config.GetconfigResultingFrameRate());
    ITEM_NEW(xml, KEY_STATUS_SELECTOR, config.GetconfigAcquisitionStatusSelector().c_str());
    ITEM_NEW_D(xml, KEY_WIDTH, config.GetconfigWidthCur());
    ITEM_NEW_D(xml, KEY_HEIGHT, config.GetconfigHeightCur());
    ITEM_NEW(xml, KEY_STORATE_DIR, config.GetconfigStorageDirectory().c_str());
    ITEM_NEW(xml, KEY_PREFIX_NAME, config.GetconfigBitmapPrefixName().c_str());
    xml.OutOfElem();
    xml.OutOfElem();

    xml.Save(CString(file.c_str()));
    return LEDO_ESUCCESS;
}

int cledocameraconfigmgr::CompareConfig(cledocameraconfig& c1, cledocameraconfig& c2)
{
    return (c1 == c2);
}

int cledocameraconfigmgr::LoadConfigAll(std::string& file, std::vector<cledocameraconfig>& configall)
{
    CMarkup xml;

    if (!xml.Load(CString(file.c_str())))
    {
        return LEDO_EFAILED;
    }

    xml.ResetMainPos();
    if (!xml.FindElem(CString(KEY_ROOT)))
    {
        return LEDO_EFAILED;
    }

    configall.clear();
    
    xml.IntoElem();
    while (xml.FindElem(CString(KEY_CAMERA)))
   {
        xml.IntoElem();
        cledocameraconfig config;
        
        while (xml.FindElem(NULL))
        {
            CString tag = xml.GetTagName();
            CString attr = xml.GetAttrib(CString(ATTR_VALUE));
            //CString val = xml.GetData();

            if (Pylon::String_t(KEY_CAMERA_NAME) == GetString_t(tag))
            {
                config.SetconfigCameraName(std::string(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_TRIGGER_MODE) == GetString_t(tag))
            {
                config.SetconfigTriggerMode(std::string(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_TRIGGER_SELECTOR) == GetString_t(tag))
            {
                config.SetconfigTriggerSelector(std::string(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_TRIGGER_SOURCE) == GetString_t(tag))
            {
                config.SetconfigTriggerSource(std::string(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_EXPOSURE_MODE) == GetString_t(tag))
            {
                config.SetconfigExposureMode(std::string(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_EXPOSURE_TIME) == GetString_t(tag))
            {
                config.SetconfigExposureTimeCur(atoi(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_GAIN) == GetString_t(tag))
            {
                config.SetconfigGainCur(atoi(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_PIXEL_FORMAT) == GetString_t(tag))
            {
                config.SetconfigPixelFormat(std::string(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_GAIN_AUTO) == GetString_t(tag))
            {
                config.SetconfigGainAuto(std::string(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_GAIN_AUTO_ENABLE) == GetString_t(tag))
            {
                config.SetconfigGainAutoEnable(atoi(GetString_t(attr).c_str()));
                continue;
            }
            
            if (Pylon::String_t(KEY_FRAME_RATE_ENABLE) == GetString_t(tag))
            {
                config.SetconfigAcquisitionFrameRateEnable(atoi(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_FRAME_RATE) == GetString_t(tag))
            {
                config.SetconfigResultingFrameRate(atoi(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_STATUS_SELECTOR) == GetString_t(tag))
            {
                config.SetconfigAcquisitionStatusSelector(std::string(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_WIDTH) == GetString_t(tag))
            {
                config.SetconfigWidthCur(atoi(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_HEIGHT) == GetString_t(tag))
            {
                config.SetconfigHeightCur(atoi(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_STORATE_DIR) == GetString_t(tag))
            {
                config.SetconfigStorageDirectory(std::string(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_PREFIX_NAME) == GetString_t(tag))
            {
                config.SetconfigBitmapPrefixName(std::string(GetString_t(attr).c_str()));
                continue;
            }
        }

        xml.OutOfElem();
        ShowConfig(config);
        configall.push_back(config);
    }
    
    xml.OutOfElem();

    api_log_MsgDebug("loadall XML (%s) success", file.c_str());
    return LEDO_ESUCCESS;
}

int cledocameraconfigmgr::SaveConfigAll(std::string& file, std::vector<cledocameraconfig>& configall)
{
    CMarkup xml;

    if (configall.empty())
    {
        return LEDO_ESUCCESS;
    }

    xml.SetDoc(CString("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\r\n"));
    xml.AddElem(CString(KEY_ROOT));

    xml.IntoElem();

    for (std::vector<cledocameraconfig>::iterator it = configall.begin(); it != configall.end(); ++it)
    {
        xml.AddElem(CString(KEY_CAMERA));
        xml.IntoElem();
        ITEM_NEW(xml, KEY_CAMERA_NAME, it->GetconfigCameraName().c_str());
        ITEM_NEW(xml, KEY_TRIGGER_MODE, it->GetconfigTriggerMode().c_str());
        ITEM_NEW(xml, KEY_TRIGGER_SELECTOR, it->GetconfigTriggerSelector().c_str());
        ITEM_NEW(xml, KEY_TRIGGER_SOURCE, it->GetconfigTriggerSource().c_str());
        ITEM_NEW(xml, KEY_EXPOSURE_MODE, it->GetconfigExposureMode().c_str());
        ITEM_NEW_D(xml, KEY_EXPOSURE_TIME, it->GetconfigExposureTimeCur());
        ITEM_NEW_D(xml, KEY_GAIN, it->GetconfigGainCur());
        ITEM_NEW(xml, KEY_PIXEL_FORMAT, it->GetconfigPixelFormat().c_str());
        ITEM_NEW(xml, KEY_GAIN_AUTO, it->GetconfigGainAuto().c_str());
        ITEM_NEW_D(xml, KEY_GAIN_AUTO_ENABLE, it->GetconfigGainAutoEnable());
        ITEM_NEW_D(xml, KEY_FRAME_RATE_ENABLE, it->GetconfigAcquisitionFrameRateEnable());
        ITEM_NEW_D(xml, KEY_FRAME_RATE, it->GetconfigResultingFrameRate());
        ITEM_NEW(xml, KEY_STATUS_SELECTOR, it->GetconfigAcquisitionStatusSelector().c_str());
        ITEM_NEW_D(xml, KEY_WIDTH, it->GetconfigWidthCur());
        ITEM_NEW_D(xml, KEY_HEIGHT, it->GetconfigHeightCur());
        ITEM_NEW(xml, KEY_STORATE_DIR, it->GetconfigStorageDirectory().c_str());
        ITEM_NEW(xml, KEY_PREFIX_NAME, it->GetconfigBitmapPrefixName().c_str()); 
        xml.OutOfElem(); 
    }

    xml.OutOfElem();
    xml.Save(CString(file.c_str()));

    return LEDO_ESUCCESS;
}

int cledocameraconfigmgr::CheckConfig(cledocameraconfig& config)
{
    return config.Check();
}

void cledocameraconfigmgr::ShowConfig(cledocameraconfig& config)
{
    config.Show();
    return;
}

#define G_ITEM_NEW(_xml_, _k_, _v_) do{\
    _xml_.AddElem(CString(_k_));\
    _xml_.AddAttrib(CString(ATTR_DATA), CString(_v_));\
}while(0)

#define G_ITEM_NEW_D(_xml_, _k_, _v_) do{\
    _xml_.AddElem(CString(_k_));\
    _xml_.AddAttrib(CString(ATTR_DATA), _v_);\
}while(0)

#define G_ITEM_UPDATE(_xml_, _v_) do{\
    _xml_.SetAttrib(CString(ATTR_DATA), CString(_v_));\
}while(0)

#define G_ITEM_UPDATE_D(_xml_, _v_) do{\
    _xml_.SetAttrib(CString(ATTR_DATA), _v_);\
}while(0)

cledogpscommparamsconfigmgr::cledogpscommparamsconfigmgr()
{
    
}

cledogpscommparamsconfigmgr::~cledogpscommparamsconfigmgr()
{
    
}

int cledogpscommparamsconfigmgr::LoadConfig(std::string& file, cledogpsdatacommparams& config)
{
    CMarkup xml;
    bool bok = false;

    if (!xml.Load(CString(file.c_str())))
    {
        return LEDO_EFAILED;
    }

    xml.ResetMainPos();
    if (!xml.FindElem(CString(KEY_NODE)))
    {
        return LEDO_EFAILED;
    }

    xml.IntoElem();
    while (xml.FindElem(CString(KEY_GPS)))
    {
        xml.IntoElem();
        while (xml.FindElem(NULL))
        {
            bok = true;

            CString tag = xml.GetTagName();
            CString attr = xml.GetAttrib(CString(ATTR_DATA));

            if (Pylon::String_t(KEY_COM) == GetString_t(tag))
            {
                config.Setcom(std::string(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_BPS) == GetString_t(tag))
            {
                config.Setbps(atoi(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_BYTE_SIZE) == GetString_t(tag))
            {
                config.Setbyte_size(atoi(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_TIMEOUT) == GetString_t(tag))
            {
                config.Settimeout(atoi(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_OVERLAP) == GetString_t(tag))
            {
                config.Setoverlap(atof(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_H) == GetString_t(tag))
            {
                config.Seth(atof(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_PATH) == GetString_t(tag))
            {
                config.Setpath(std::string(GetString_t(attr).c_str()));
                continue;
            }
        }
        xml.OutOfElem();

        if (bok)
        {
            ShowConfig(config);
            api_log_MsgDebug("load gps XML (%s) success", file.c_str());
            break;
        }
    }

    xml.OutOfElem();
    if (bok)
    {
        return LEDO_ESUCCESS;
    }

    return LEDO_EFAILED;
}

int cledogpscommparamsconfigmgr::CreatConfig(std::string& file, cledogpsdatacommparams& config)
{
    CMarkup xml;

    xml.SetDoc(CString("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\r\n"));
    xml.AddElem(CString(KEY_NODE));

    xml.IntoElem();
    xml.AddElem(CString(KEY_GPS));
    xml.IntoElem();
    G_ITEM_NEW(xml, KEY_COM, config.Getcom().c_str());
    G_ITEM_NEW_D(xml, KEY_BPS, config.Getbps());
    G_ITEM_NEW_D(xml, KEY_BYTE_SIZE, config.Getbyte_size());
    G_ITEM_NEW_D(xml, KEY_TIMEOUT, config.Gettimeout());
    G_ITEM_NEW_D(xml, KEY_OVERLAP, config.Getoverlap());
    G_ITEM_NEW_D(xml, KEY_H, config.Geth());
    G_ITEM_NEW(xml, KEY_PATH, config.Getpath().c_str());
    xml.OutOfElem();
    xml.OutOfElem();

    xml.Save(CString(file.c_str()));

    api_log_MsgDebug("new gps XML (%s) success", file.c_str());
    return LEDO_ESUCCESS;	
}

int cledogpscommparamsconfigmgr::SaveConfig(std::string& file, cledogpsdatacommparams& config)
{
    CMarkup xml;
    bool bok = false;

    if (!CheckConfig(config))
    {
        return LEDO_EFAILED;	
    }

    if (!xml.Load(CString(file.c_str())))
    {
        return CreatConfig(file, config);
    }

    xml.ResetMainPos();
    if (!xml.FindElem(CString(KEY_NODE)))
    {
        return LEDO_EFAILED;
    }

    xml.IntoElem();
    while (xml.FindElem(CString(KEY_GPS)))
    {
        xml.IntoElem();
        while (xml.FindElem(NULL))
        {
            bok = true;

            CString tag = xml.GetTagName();
            CString attr = xml.GetAttrib(CString(ATTR_DATA));

            if (Pylon::String_t(KEY_COM) == GetString_t(tag))
            {
                G_ITEM_UPDATE(xml, config.Getcom().c_str());
                continue;
            }

            if (Pylon::String_t(KEY_BPS) == GetString_t(tag))
            {
                G_ITEM_UPDATE_D(xml, config.Getbps());
                continue;
            }

            if (Pylon::String_t(KEY_BYTE_SIZE) == GetString_t(tag))
            {
                G_ITEM_UPDATE_D(xml, config.Getbyte_size());
                continue;
            }

            if (Pylon::String_t(KEY_TIMEOUT) == GetString_t(tag))
            {
                G_ITEM_UPDATE_D(xml, config.Gettimeout());
                continue;
            }

            if (Pylon::String_t(KEY_OVERLAP) == GetString_t(tag))
            {
                char strOverlap[64];
                sprintf(strOverlap, "%f", config.Getoverlap());
                G_ITEM_UPDATE(xml, strOverlap);
                continue;
            }

            if (Pylon::String_t(KEY_H) == GetString_t(tag))
            {
                char strH[64];
                sprintf(strH, "%f", config.Geth());
                G_ITEM_UPDATE(xml, strH);
                continue;
            }

            if (Pylon::String_t(KEY_PATH) == GetString_t(tag))
            {
                G_ITEM_UPDATE(xml, config.Getpath().c_str());
                continue;
            }
        }
        
        xml.OutOfElem();
        if (bok)
        {
            break;
        }
    }
    xml.OutOfElem();

    if (bok)
    {
        xml.Save(CString(file.c_str()));
        ShowConfig(config);
        api_log_MsgDebug("store gps update XML (%s) success", file.c_str());
        return LEDO_ESUCCESS;
    }

    xml.IntoElem();
    xml.AddElem(CString(KEY_GPS));
    xml.IntoElem();
    G_ITEM_NEW(xml, KEY_COM, config.Getcom().c_str());
    G_ITEM_NEW_D(xml, KEY_BPS, config.Getbps());
    G_ITEM_NEW_D(xml, KEY_BYTE_SIZE, config.Getbyte_size());
    G_ITEM_NEW_D(xml, KEY_TIMEOUT, config.Gettimeout());
    G_ITEM_NEW_D(xml, KEY_OVERLAP, config.Getoverlap());
    G_ITEM_NEW_D(xml, KEY_H, config.Geth());
    G_ITEM_NEW(xml, KEY_PATH, config.Getpath().c_str());
    xml.OutOfElem();
    xml.OutOfElem();

    xml.Save(CString(file.c_str()));
    ShowConfig(config);
    
    api_log_MsgDebug("store new gps XML (%s) success", file.c_str());
    return LEDO_ESUCCESS;
}

int cledogpscommparamsconfigmgr::CompareConfig(cledogpsdatacommparams& c1, cledogpsdatacommparams& c2)
{
    return (c1 == c2);
}

int cledogpscommparamsconfigmgr::LoadConfigAll(std::string& file, std::vector<cledogpsdatacommparams>& configall)
{
    api_log_MsgWarn("gpscomparams load config all NOT supported");
    return LEDO_ENSURPPT;
}

int cledogpscommparamsconfigmgr::SaveConfigAll(std::string& file, std::vector<cledogpsdatacommparams>& configall)
{
    api_log_MsgWarn("gpscomparams save config all NOT supported");
    return LEDO_ENSURPPT;
}

int cledogpscommparamsconfigmgr::CheckConfig(cledogpsdatacommparams& config)
{
    return config.Check();
}

void cledogpscommparamsconfigmgr::ShowConfig(cledogpsdatacommparams& config)
{
    config.Show();
    return;
}

//////////////////////////////////////////////////////////////////////////////////////////////////
curvecommparamsconfigmgr::curvecommparamsconfigmgr()
{
    
}

curvecommparamsconfigmgr::~curvecommparamsconfigmgr()
{
    
}

int curvecommparamsconfigmgr::LoadConfig(std::string& file, cledocommparams& config)
{
    CMarkup xml;
    bool bok = false;

    if (!xml.Load(CString(file.c_str())))
    {
        return LEDO_EFAILED;
    }

    xml.ResetMainPos();
    if (!xml.FindElem(CString(KEY_NODE)))
    {
        return LEDO_EFAILED;
    }

    xml.IntoElem();
    while (xml.FindElem(CString(KEY_CURVE)))
    {
        xml.IntoElem();
        while (xml.FindElem(NULL))
        {
            bok = true;

            CString tag = xml.GetTagName();
            CString attr = xml.GetAttrib(CString(ATTR_DATA));

            if (Pylon::String_t(KEY_COM) == GetString_t(tag))
            {
                config.Setcom(std::string(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_BPS) == GetString_t(tag))
            {
                config.Setbps(atoi(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_PATHPREFIX) == GetString_t(tag))
            {
                config.Setpathprefix(std::string(GetString_t(attr).c_str()));
                continue;
            }

            if (Pylon::String_t(KEY_DISKPATH) == GetString_t(tag))
            {
                config.Setdiskpath(std::string(GetString_t(attr).c_str()));
                continue;
            }
        }
        xml.OutOfElem();

        if (bok)
        {
            ShowConfig(config);
            api_log_MsgDebug("load curvecomparams XML (%s) success", file.c_str());
            break;
        }
    }

    xml.OutOfElem();
    if (bok)
    {
        return LEDO_ESUCCESS;
    }

    return LEDO_EFAILED;
}

int curvecommparamsconfigmgr::CreatConfig(std::string& file, cledocommparams& config)
{
    CMarkup xml;

    xml.SetDoc(CString("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\r\n"));
    xml.AddElem(CString(KEY_NODE));

    xml.IntoElem();
    xml.AddElem(CString(KEY_CURVE));
    xml.IntoElem();
    G_ITEM_NEW(xml, KEY_COM, config.Getcom().c_str());
    G_ITEM_NEW_D(xml, KEY_BPS, config.Getbps());
    G_ITEM_NEW(xml, KEY_DISKPATH, config.Getdiskpath().c_str());
    G_ITEM_NEW(xml, KEY_PATHPREFIX, config.Getpathprefix().c_str());
    xml.OutOfElem();
    xml.OutOfElem();

    xml.Save(CString(file.c_str()));

    api_log_MsgDebug("new curvecomparams XML (%s) success", file.c_str());
    return LEDO_ESUCCESS;	
}

int curvecommparamsconfigmgr::SaveConfig(std::string& file, cledocommparams& config)
{
    CMarkup xml;
    bool bok = false;

    if (!CheckConfig(config))
    {
        return LEDO_EFAILED;	
    }

    if (!xml.Load(CString(file.c_str())))
    {
        return CreatConfig(file, config);
    }

    xml.ResetMainPos();
    if (!xml.FindElem(CString(KEY_NODE)))
    {
        return LEDO_EFAILED;
    }

    xml.IntoElem();
    while (xml.FindElem(CString(KEY_CURVE)))
    {
        xml.IntoElem();
        while (xml.FindElem(NULL))
        {
            bok = true;

            CString tag = xml.GetTagName();
            CString attr = xml.GetAttrib(CString(ATTR_DATA));

            if (Pylon::String_t(KEY_COM) == GetString_t(tag))
            {
                G_ITEM_UPDATE(xml, config.Getcom().c_str());
                continue;
            }

            if (Pylon::String_t(KEY_BPS) == GetString_t(tag))
            {
                G_ITEM_UPDATE_D(xml, config.Getbps());
                continue;
            }

            if (Pylon::String_t(KEY_PATHPREFIX) == GetString_t(tag))
            {
                G_ITEM_UPDATE(xml, config.Getpathprefix().c_str());
                continue;
            }
            
            if (Pylon::String_t(KEY_DISKPATH) == GetString_t(tag))
            {
                G_ITEM_UPDATE(xml, config.Getdiskpath().c_str());
                continue;
            }
        }
        
        xml.OutOfElem();
        if (bok)
        {
            break;
        }
    }
    xml.OutOfElem();

    if (bok)
    {
        xml.Save(CString(file.c_str()));
        ShowConfig(config);
        api_log_MsgDebug("store curvecomparams update XML (%s) success", file.c_str());
        return LEDO_ESUCCESS;
    }

    xml.IntoElem();
    xml.AddElem(CString(KEY_CURVE));
    xml.IntoElem();
    G_ITEM_NEW(xml, KEY_COM, config.Getcom().c_str());
    G_ITEM_NEW_D(xml, KEY_BPS, config.Getbps());
    G_ITEM_NEW(xml, KEY_PATHPREFIX, config.Getpathprefix().c_str());
    G_ITEM_NEW(xml, KEY_DISKPATH, config.Getdiskpath().c_str());
    xml.OutOfElem();
    xml.OutOfElem();

    xml.Save(CString(file.c_str()));
    ShowConfig(config);
    
    api_log_MsgDebug("store new curvecomparams XML (%s) success", file.c_str());
    return LEDO_ESUCCESS;
}

int curvecommparamsconfigmgr::CompareConfig(cledocommparams& c1, cledocommparams& c2)
{
    return (c1 == c2);
}

int curvecommparamsconfigmgr::LoadConfigAll(std::string& file, std::vector<cledocommparams>& configall)
{
    api_log_MsgWarn("curvecomparams load config all NOT supported");
    return LEDO_ENSURPPT;
}

int curvecommparamsconfigmgr::SaveConfigAll(std::string& file, std::vector<cledocommparams>& configall)
{
    api_log_MsgWarn("curvecomparams save config all NOT supported");
    return LEDO_ENSURPPT;
}

int curvecommparamsconfigmgr::CheckConfig(cledocommparams& config)
{
    return config.Check();
}

void curvecommparamsconfigmgr::ShowConfig(cledocommparams& config)
{
    config.Show();
    return;
}


