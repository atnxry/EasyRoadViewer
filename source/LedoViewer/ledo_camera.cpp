#include "ledo_deps.h"
#include "ledo_camera.h"

LEDO_pylon_param_member_enum_implement(cledoCameraPylonParam, pylonGainAuto)
LEDO_pylon_param_member_enum_implement(cledoCameraPylonParam, pylonPixelFormat)
LEDO_pylon_param_member_enum_implement(cledoCameraPylonParam, pylonTriggerMode)
LEDO_pylon_param_member_enum_implement(cledoCameraPylonParam, pylonTriggerSource)
LEDO_pylon_param_member_enum_implement(cledoCameraPylonParam, pylonTriggerSelector)
LEDO_pylon_param_member_enum_implement(cledoCameraPylonParam, pylonExposureMode)
LEDO_pylon_param_member_enum_implement(cledoCameraPylonParam, pylonAcquisitionStatusSelector)

cledoCameraPylonParam::cledoCameraPylonParam()
{
    std::string m_SerialNumber                      = std::string("");
    std::string m_FullName                          = std::string("");
    std::string m_FriendlyName                      = std::string("");
    std::string m_VendorName                        = std::string("");
    std::string m_DeviceFactory                     = std::string("");
    std::string m_DeviceClass                       = std::string("");
    std::string m_ModelName                         = std::string("");
    std::string m_DeviceVersion                     = std::string("");
    std::string m_TLType                            = std::string("");
    std::string m_InterfaceID                       = std::string("");
    std::string m_UserDefinedName                   = std::string("");
    std::string m_Address                           = std::string("");
    std::string m_IpAddress                         = std::string("");
    std::string m_SubnetAddress                     = std::string("");
    std::string m_DefaultGateway                    = std::string("");
    std::string m_SubnetMask                        = std::string("");
    std::string m_PortNr                            = std::string("");
    std::string m_MacAddress                        = std::string("");
    std::string m_Interface                         = std::string("");
    std::string m_IpConfigOptions                   = std::string("");
    std::string m_IpConfigCurrent                   = std::string("");
    std::string m_DeviceGUID                        = std::string("");
    std::string m_ManufacturerInfo                  = std::string("");
    std::string m_DeviceIdx                         = std::string("");
    std::string m_ProductId                         = std::string("");
    std::string m_VendorId                          = std::string("");
    std::string m_DriverKeyName                     = std::string("");
    std::string m_UsbDriverType                     = std::string("");
    std::string m_TransferMode                      = std::string("");
    std::string m_InternalName                      = std::string("");
    std::string m_BconAdapterLibraryName            = std::string("");
    std::string m_BconAdapterLibraryVersion         = std::string("");
    std::string m_BconAdapterLibraryApiVersion      = std::string("");
    std::string m_SupportedBconAdapterApiVersion    = std::string("");
    std::string m_PortID                            = std::string("");
    std::string m_DeviceID                          = std::string("");
    std::string m_InitialBaudRate                   = std::string("");
    std::string m_DeviceXMLFileOverride             = std::string("");
    std::string m_PortSpecificString                = std::string("");
    std::string m_DeviceSpecificString              = std::string("");
    std::string m_XMLSource                         = std::string("");

    LEDO_pylon_param_member_int_init(pylonExposureTime, 0);
    LEDO_pylon_param_member_int_init(pylonGain, 0);
    LEDO_pylon_param_member_int_init(pylonWidth, 0);
    LEDO_pylon_param_member_int_init(pylonHeight, 0);
    LEDO_pylon_param_member_int_init(pylonOffsetX, 0);
    LEDO_pylon_param_member_int_init(pylonOffsetY, 0);

    LEDO_pylon_param_member_enum_init(pylonGainAuto, 0);
    LEDO_pylon_param_member_enum_init(pylonPixelFormat, 0);
    LEDO_pylon_param_member_enum_init(pylonTriggerMode, 0);
    LEDO_pylon_param_member_enum_init(pylonTriggerSource, 0);
    LEDO_pylon_param_member_enum_init(pylonTriggerSelector, 0);
    LEDO_pylon_param_member_enum_init(pylonExposureMode, 0);

    LEDO_pylon_param_member_string_init(pylonDeviceVendorName, "");
    LEDO_pylon_param_member_string_init(pylonDeviceModelName, "");
    LEDO_pylon_param_member_string_init(pylonDeviceManufacturerInfo, "");
    LEDO_pylon_param_member_string_init(pylonDeviceVersion, "");
    LEDO_pylon_param_member_string_init(pylonDeviceFirmwareVersion, "");
    LEDO_pylon_param_member_string_init(pylonDeviceUserID, "");

    LEDO_pylon_param_member_bool_init(pylonAcquisitionFrameRateEnable, false);
    LEDO_pylon_param_member_bool_init(pylonGainAutoEnable, false);
    LEDO_pylon_param_member_float_init(pylonAcquisitionFrameRateAbs, 0.0);
    LEDO_pylon_param_member_float_init(pylonResultingFrameRateAbs, 0.0);
    LEDO_pylon_param_member_enum_init(pylonAcquisitionStatusSelector, 0);
    LEDO_pylon_param_member_bool_init(pylonAcquisitionStatus, false);

    LEDO_pylon_param_member_cstring_init(preferenceStorageDirectory, "");
    LEDO_pylon_param_member_cstring_init(preferenceBitmapPrefixName, "");
    return;
}

cledoCameraPylonParam::~cledoCameraPylonParam()
{
    return;
}

cledoCameraPylonParam::cledoCameraPylonParam(const cledoCameraPylonParam& cameraParam)
{
    if (this == &cameraParam)
    {
        return;
    }
    
    this->m_SerialNumber                      = cameraParam.m_SerialNumber                      ;
    this->m_FullName                          = cameraParam.m_FullName                          ;
    this->m_FriendlyName                      = cameraParam.m_FriendlyName                      ;
    this->m_VendorName                        = cameraParam.m_VendorName                        ;
    this->m_DeviceFactory                     = cameraParam.m_DeviceFactory                     ;
    this->m_DeviceClass                       = cameraParam.m_DeviceClass                       ;
    this->m_ModelName                         = cameraParam.m_ModelName                         ;
    this->m_DeviceVersion                     = cameraParam.m_DeviceVersion                     ;
    this->m_TLType                            = cameraParam.m_TLType                            ;
    this->m_InterfaceID                       = cameraParam.m_InterfaceID                       ;
    this->m_UserDefinedName                   = cameraParam.m_UserDefinedName                   ;
    this->m_Address                           = cameraParam.m_Address                           ;
    this->m_IpAddress                         = cameraParam.m_IpAddress                         ;
    this->m_SubnetAddress                     = cameraParam.m_SubnetAddress                     ;
    this->m_DefaultGateway                    = cameraParam.m_DefaultGateway                    ;
    this->m_SubnetMask                        = cameraParam.m_SubnetMask                        ;
    this->m_PortNr                            = cameraParam.m_PortNr                            ;
    this->m_MacAddress                        = cameraParam.m_MacAddress                        ;
    this->m_Interface                         = cameraParam.m_Interface                         ;
    this->m_IpConfigOptions                   = cameraParam.m_IpConfigOptions                   ;
    this->m_IpConfigCurrent                   = cameraParam.m_IpConfigCurrent                   ;
    this->m_DeviceGUID                        = cameraParam.m_DeviceGUID                        ;
    this->m_ManufacturerInfo                  = cameraParam.m_ManufacturerInfo                  ;
    this->m_DeviceIdx                         = cameraParam.m_DeviceIdx                         ;
    this->m_ProductId                         = cameraParam.m_ProductId                         ;
    this->m_VendorId                          = cameraParam.m_VendorId                          ;
    this->m_DriverKeyName                     = cameraParam.m_DriverKeyName                     ;
    this->m_UsbDriverType                     = cameraParam.m_UsbDriverType                     ;
    this->m_TransferMode                      = cameraParam.m_TransferMode                      ;
    this->m_InternalName                      = cameraParam.m_InternalName                      ;
    this->m_BconAdapterLibraryName            = cameraParam.m_BconAdapterLibraryName            ;
    this->m_BconAdapterLibraryVersion         = cameraParam.m_BconAdapterLibraryVersion         ;
    this->m_BconAdapterLibraryApiVersion      = cameraParam.m_BconAdapterLibraryApiVersion      ;
    this->m_SupportedBconAdapterApiVersion    = cameraParam.m_SupportedBconAdapterApiVersion    ;
    this->m_PortID                            = cameraParam.m_PortID                            ;
    this->m_DeviceID                          = cameraParam.m_DeviceID                          ;
    this->m_InitialBaudRate                   = cameraParam.m_InitialBaudRate                   ;
    this->m_DeviceXMLFileOverride             = cameraParam.m_DeviceXMLFileOverride             ;
    this->m_PortSpecificString                = cameraParam.m_PortSpecificString                ;
    this->m_DeviceSpecificString              = cameraParam.m_DeviceSpecificString              ;
    this->m_XMLSource                         = cameraParam.m_XMLSource                         ;

    LEDO_pylon_param_member_int_assign(pylonExposureTime, cameraParam);
    LEDO_pylon_param_member_int_assign(pylonGain, cameraParam);
    LEDO_pylon_param_member_int_assign(pylonWidth, cameraParam);
    LEDO_pylon_param_member_int_assign(pylonHeight, cameraParam);
    LEDO_pylon_param_member_int_assign(pylonOffsetX, cameraParam);
    LEDO_pylon_param_member_int_assign(pylonOffsetY, cameraParam);

    LEDO_pylon_param_member_enum_assign(pylonGainAuto, cameraParam);
    LEDO_pylon_param_member_enum_assign(pylonPixelFormat, cameraParam);
    LEDO_pylon_param_member_enum_assign(pylonTriggerMode, cameraParam);
    LEDO_pylon_param_member_enum_assign(pylonTriggerSource, cameraParam);
    LEDO_pylon_param_member_enum_assign(pylonTriggerSelector, cameraParam);
    LEDO_pylon_param_member_enum_assign(pylonExposureMode, cameraParam);
    LEDO_pylon_param_member_enum_assign(pylonAcquisitionStatusSelector, cameraParam);

    LEDO_pylon_param_member_string_assign(pylonDeviceVendorName, cameraParam);
    LEDO_pylon_param_member_string_assign(pylonDeviceModelName, cameraParam);
    LEDO_pylon_param_member_string_assign(pylonDeviceManufacturerInfo, cameraParam);
    LEDO_pylon_param_member_string_assign(pylonDeviceVersion, cameraParam);
    LEDO_pylon_param_member_string_assign(pylonDeviceFirmwareVersion, cameraParam);
    LEDO_pylon_param_member_string_assign(pylonDeviceUserID, cameraParam);

    LEDO_pylon_param_member_bool_assign(pylonAcquisitionFrameRateEnable, cameraParam);
    LEDO_pylon_param_member_bool_assign(pylonGainAutoEnable, cameraParam);
    LEDO_pylon_param_member_float_assign(pylonAcquisitionFrameRateAbs, cameraParam);
    LEDO_pylon_param_member_float_assign(pylonResultingFrameRateAbs, cameraParam);
    LEDO_pylon_param_member_bool_assign(pylonAcquisitionStatus, cameraParam);

    LEDO_pylon_param_member_cstring_assign(preferenceStorageDirectory, cameraParam);
    LEDO_pylon_param_member_cstring_assign(preferenceBitmapPrefixName, cameraParam);
    return;
}

cledoCameraPylonParam& cledoCameraPylonParam::operator=(const cledoCameraPylonParam& cameraParam)
{
    if (this == &cameraParam)
    {
        return *this;
    }
    
    this->m_SerialNumber                      = cameraParam.m_SerialNumber                      ;
    this->m_FullName                          = cameraParam.m_FullName                          ;
    this->m_FriendlyName                      = cameraParam.m_FriendlyName                      ;
    this->m_VendorName                        = cameraParam.m_VendorName                        ;
    this->m_DeviceFactory                     = cameraParam.m_DeviceFactory                     ;
    this->m_DeviceClass                       = cameraParam.m_DeviceClass                       ;
    this->m_ModelName                         = cameraParam.m_ModelName                         ;
    this->m_DeviceVersion                     = cameraParam.m_DeviceVersion                     ;
    this->m_TLType                            = cameraParam.m_TLType                            ;
    this->m_InterfaceID                       = cameraParam.m_InterfaceID                       ;
    this->m_UserDefinedName                   = cameraParam.m_UserDefinedName                   ;
    this->m_Address                           = cameraParam.m_Address                           ;
    this->m_IpAddress                         = cameraParam.m_IpAddress                         ;
    this->m_SubnetAddress                     = cameraParam.m_SubnetAddress                     ;
    this->m_DefaultGateway                    = cameraParam.m_DefaultGateway                    ;
    this->m_SubnetMask                        = cameraParam.m_SubnetMask                        ;
    this->m_PortNr                            = cameraParam.m_PortNr                            ;
    this->m_MacAddress                        = cameraParam.m_MacAddress                        ;
    this->m_Interface                         = cameraParam.m_Interface                         ;
    this->m_IpConfigOptions                   = cameraParam.m_IpConfigOptions                   ;
    this->m_IpConfigCurrent                   = cameraParam.m_IpConfigCurrent                   ;
    this->m_DeviceGUID                        = cameraParam.m_DeviceGUID                        ;
    this->m_ManufacturerInfo                  = cameraParam.m_ManufacturerInfo                  ;
    this->m_DeviceIdx                         = cameraParam.m_DeviceIdx                         ;
    this->m_ProductId                         = cameraParam.m_ProductId                         ;
    this->m_VendorId                          = cameraParam.m_VendorId                          ;
    this->m_DriverKeyName                     = cameraParam.m_DriverKeyName                     ;
    this->m_UsbDriverType                     = cameraParam.m_UsbDriverType                     ;
    this->m_TransferMode                      = cameraParam.m_TransferMode                      ;
    this->m_InternalName                      = cameraParam.m_InternalName                      ;
    this->m_BconAdapterLibraryName            = cameraParam.m_BconAdapterLibraryName            ;
    this->m_BconAdapterLibraryVersion         = cameraParam.m_BconAdapterLibraryVersion         ;
    this->m_BconAdapterLibraryApiVersion      = cameraParam.m_BconAdapterLibraryApiVersion      ;
    this->m_SupportedBconAdapterApiVersion    = cameraParam.m_SupportedBconAdapterApiVersion    ;
    this->m_PortID                            = cameraParam.m_PortID                            ;
    this->m_DeviceID                          = cameraParam.m_DeviceID                          ;
    this->m_InitialBaudRate                   = cameraParam.m_InitialBaudRate                   ;
    this->m_DeviceXMLFileOverride             = cameraParam.m_DeviceXMLFileOverride             ;
    this->m_PortSpecificString                = cameraParam.m_PortSpecificString                ;
    this->m_DeviceSpecificString              = cameraParam.m_DeviceSpecificString              ;
    this->m_XMLSource                         = cameraParam.m_XMLSource                         ;

    LEDO_pylon_param_member_int_assign(pylonExposureTime, cameraParam);
    LEDO_pylon_param_member_int_assign(pylonGain, cameraParam);
    LEDO_pylon_param_member_int_assign(pylonWidth, cameraParam);
    LEDO_pylon_param_member_int_assign(pylonHeight, cameraParam);
    LEDO_pylon_param_member_int_assign(pylonOffsetX, cameraParam);
    LEDO_pylon_param_member_int_assign(pylonOffsetY, cameraParam);

    LEDO_pylon_param_member_enum_assign(pylonGainAuto, cameraParam);
    LEDO_pylon_param_member_enum_assign(pylonPixelFormat, cameraParam);
    LEDO_pylon_param_member_enum_assign(pylonTriggerMode, cameraParam);
    LEDO_pylon_param_member_enum_assign(pylonTriggerSource, cameraParam);
    LEDO_pylon_param_member_enum_assign(pylonTriggerSelector, cameraParam);
    LEDO_pylon_param_member_enum_assign(pylonExposureMode, cameraParam);
    LEDO_pylon_param_member_enum_assign(pylonAcquisitionStatusSelector, cameraParam);

    LEDO_pylon_param_member_string_assign(pylonDeviceVendorName, cameraParam);
    LEDO_pylon_param_member_string_assign(pylonDeviceModelName, cameraParam);
    LEDO_pylon_param_member_string_assign(pylonDeviceManufacturerInfo, cameraParam);
    LEDO_pylon_param_member_string_assign(pylonDeviceVersion, cameraParam);
    LEDO_pylon_param_member_string_assign(pylonDeviceFirmwareVersion, cameraParam);
    LEDO_pylon_param_member_string_assign(pylonDeviceUserID, cameraParam);

    LEDO_pylon_param_member_float_assign(pylonAcquisitionFrameRateAbs, cameraParam);
    LEDO_pylon_param_member_float_assign(pylonResultingFrameRateAbs, cameraParam);
    LEDO_pylon_param_member_bool_assign(pylonAcquisitionFrameRateEnable, cameraParam);
    LEDO_pylon_param_member_bool_assign(pylonGainAutoEnable, cameraParam);
    LEDO_pylon_param_member_bool_assign(pylonAcquisitionStatus, cameraParam);

    LEDO_pylon_param_member_cstring_assign(preferenceStorageDirectory, cameraParam);
    LEDO_pylon_param_member_cstring_assign(preferenceBitmapPrefixName, cameraParam);
    
    return *this;
}

int cledoCameraPylonParam::operator==(const cledoCameraPylonParam& cameraParam)
{
    if (this == &cameraParam)
    {
        return 1;
    }

    /*
    *注意:
    * 1.对于向量类型枚举成员变量,在执行Compare比较函数时由于cameraParam对象是const类型
    *   而比较函数的参数是std::vector<CString>&类型不一致导致编译错误
    * 2.解决办法:拷贝一个vector副本作为比较函数的参数传入将不受const关键字限制
    */
    std::vector<CString> vecpylonGainAuto = cameraParam.m_vecpylonGainAuto;
    std::vector<CString> vecpylonPixelFormat = cameraParam.m_vecpylonPixelFormat;
    std::vector<CString> vecpylonTriggerMode = cameraParam.m_vecpylonTriggerMode;
    std::vector<CString> vecpylonTriggerSource = cameraParam.m_vecpylonTriggerSource;
    std::vector<CString> vecpylonTriggerSelector = cameraParam.m_vecpylonTriggerSelector;
    std::vector<CString> vecpylonExposureMode = cameraParam.m_vecpylonExposureMode;
    std::vector<CString> vecpylonAcquisitionStatusSelector = cameraParam.m_vecpylonAcquisitionStatusSelector;

    return (
        this->m_SerialNumber                      == cameraParam.m_SerialNumber                      &&
        this->m_FullName                          == cameraParam.m_FullName                          &&
        this->m_FriendlyName                      == cameraParam.m_FriendlyName                      &&
        this->m_VendorName                        == cameraParam.m_VendorName                        &&
        this->m_DeviceFactory                     == cameraParam.m_DeviceFactory                     &&
        this->m_DeviceClass                       == cameraParam.m_DeviceClass                       &&
        this->m_ModelName                         == cameraParam.m_ModelName                         &&
        this->m_DeviceVersion                     == cameraParam.m_DeviceVersion                     &&
        this->m_TLType                            == cameraParam.m_TLType                            &&
        this->m_InterfaceID                       == cameraParam.m_InterfaceID                       &&
        this->m_UserDefinedName                   == cameraParam.m_UserDefinedName                   &&
        this->m_Address                           == cameraParam.m_Address                           &&
        this->m_IpAddress                         == cameraParam.m_IpAddress                         &&
        this->m_SubnetAddress                     == cameraParam.m_SubnetAddress                     &&
        this->m_DefaultGateway                    == cameraParam.m_DefaultGateway                    &&
        this->m_SubnetMask                        == cameraParam.m_SubnetMask                        &&
        this->m_PortNr                            == cameraParam.m_PortNr                            &&
        this->m_MacAddress                        == cameraParam.m_MacAddress                        &&
        this->m_Interface                         == cameraParam.m_Interface                         &&
        this->m_IpConfigOptions                   == cameraParam.m_IpConfigOptions                   &&
        this->m_IpConfigCurrent                   == cameraParam.m_IpConfigCurrent                   &&
        this->m_DeviceGUID                        == cameraParam.m_DeviceGUID                        &&
        this->m_ManufacturerInfo                  == cameraParam.m_ManufacturerInfo                  &&
        this->m_DeviceIdx                         == cameraParam.m_DeviceIdx                         &&
        this->m_ProductId                         == cameraParam.m_ProductId                         &&
        this->m_VendorId                          == cameraParam.m_VendorId                          &&
        this->m_DriverKeyName                     == cameraParam.m_DriverKeyName                     &&
        this->m_UsbDriverType                     == cameraParam.m_UsbDriverType                     &&
        this->m_TransferMode                      == cameraParam.m_TransferMode                      &&
        this->m_InternalName                      == cameraParam.m_InternalName                      &&
        this->m_BconAdapterLibraryName            == cameraParam.m_BconAdapterLibraryName            &&
        this->m_BconAdapterLibraryVersion         == cameraParam.m_BconAdapterLibraryVersion         &&
        this->m_BconAdapterLibraryApiVersion      == cameraParam.m_BconAdapterLibraryApiVersion      &&
        this->m_SupportedBconAdapterApiVersion    == cameraParam.m_SupportedBconAdapterApiVersion    &&
        this->m_PortID                            == cameraParam.m_PortID                            &&
        this->m_DeviceID                          == cameraParam.m_DeviceID                          &&
        this->m_InitialBaudRate                   == cameraParam.m_InitialBaudRate                   &&
        this->m_DeviceXMLFileOverride             == cameraParam.m_DeviceXMLFileOverride             &&
        this->m_PortSpecificString                == cameraParam.m_PortSpecificString                &&
        this->m_DeviceSpecificString              == cameraParam.m_DeviceSpecificString              &&
        this->m_XMLSource                         == cameraParam.m_XMLSource                         

        && LEDO_pylon_param_member_int_equal(pylonExposureTime, cameraParam)
        && LEDO_pylon_param_member_int_equal(pylonGain, cameraParam)
        && LEDO_pylon_param_member_int_equal(pylonWidth, cameraParam)
        && LEDO_pylon_param_member_int_equal(pylonHeight, cameraParam)
        && LEDO_pylon_param_member_int_equal(pylonOffsetX, cameraParam)
        && LEDO_pylon_param_member_int_equal(pylonOffsetY, cameraParam)

        && LEDO_pylon_param_member_enum_equal(pylonGainAuto, cameraParam)
        && LEDO_pylon_param_member_enum_equal(pylonPixelFormat, cameraParam)
        && LEDO_pylon_param_member_enum_equal(pylonTriggerMode, cameraParam)
        && LEDO_pylon_param_member_enum_equal(pylonTriggerSource, cameraParam)
        && LEDO_pylon_param_member_enum_equal(pylonTriggerSelector, cameraParam)
        && LEDO_pylon_param_member_enum_equal(pylonExposureMode, cameraParam)
        && LEDO_pylon_param_member_enum_equal(pylonAcquisitionStatusSelector, cameraParam)
        
        && LEDO_pylon_param_member_string_equal(pylonDeviceVendorName, cameraParam)
        && LEDO_pylon_param_member_string_equal(pylonDeviceModelName, cameraParam)
        && LEDO_pylon_param_member_string_equal(pylonDeviceManufacturerInfo, cameraParam)
        && LEDO_pylon_param_member_string_equal(pylonDeviceVersion, cameraParam)
        && LEDO_pylon_param_member_string_equal(pylonDeviceFirmwareVersion, cameraParam)
        && LEDO_pylon_param_member_string_equal(pylonDeviceUserID, cameraParam)

        && LEDO_pylon_param_member_float_equal(pylonAcquisitionFrameRateAbs, cameraParam)
        && LEDO_pylon_param_member_float_equal(pylonResultingFrameRateAbs, cameraParam)
        
        && LEDO_pylon_param_member_bool_equal(pylonAcquisitionFrameRateEnable, cameraParam)
        && LEDO_pylon_param_member_bool_equal(pylonGainAutoEnable, cameraParam)
        && LEDO_pylon_param_member_bool_equal(pylonAcquisitionStatus, cameraParam)

        && LEDO_pylon_param_member_cstring_equal(preferenceStorageDirectory, cameraParam)
        && LEDO_pylon_param_member_cstring_equal(preferenceBitmapPrefixName, cameraParam)
    );
}

int cledoCameraPylonParam::operator!=(const cledoCameraPylonParam& cameraParam)
{
    /*
    *注意:
    * 1.对于向量类型枚举成员变量,在执行Compare比较函数时由于cameraParam对象是const类型
    *   而比较函数的参数是std::vector<CString>&类型不一致导致编译错误
    * 2.解决办法:拷贝一个vector副本作为比较函数的参数传入将不受const关键字限制
    */
    std::vector<CString> vecpylonGainAuto = cameraParam.m_vecpylonGainAuto;
    std::vector<CString> vecpylonPixelFormat = cameraParam.m_vecpylonPixelFormat;
    std::vector<CString> vecpylonTriggerMode = cameraParam.m_vecpylonTriggerMode;
    std::vector<CString> vecpylonTriggerSource = cameraParam.m_vecpylonTriggerSource;
    std::vector<CString> vecpylonTriggerSelector = cameraParam.m_vecpylonTriggerSelector;
    std::vector<CString> vecpylonExposureMode = cameraParam.m_vecpylonExposureMode;
    std::vector<CString> vecpylonAcquisitionStatusSelector = cameraParam.m_vecpylonAcquisitionStatusSelector;

    return (
        this->m_SerialNumber                      != cameraParam.m_SerialNumber                      ||
        this->m_FullName                          != cameraParam.m_FullName                          ||
        this->m_FriendlyName                      != cameraParam.m_FriendlyName                      ||
        this->m_VendorName                        != cameraParam.m_VendorName                        ||
        this->m_DeviceFactory                     != cameraParam.m_DeviceFactory                     ||
        this->m_DeviceClass                       != cameraParam.m_DeviceClass                       ||
        this->m_ModelName                         != cameraParam.m_ModelName                         ||
        this->m_DeviceVersion                     != cameraParam.m_DeviceVersion                     ||
        this->m_TLType                            != cameraParam.m_TLType                            ||
        this->m_InterfaceID                       != cameraParam.m_InterfaceID                       ||
        this->m_UserDefinedName                   != cameraParam.m_UserDefinedName                   ||
        this->m_Address                           != cameraParam.m_Address                           ||
        this->m_IpAddress                         != cameraParam.m_IpAddress                         ||
        this->m_SubnetAddress                     != cameraParam.m_SubnetAddress                     ||
        this->m_DefaultGateway                    != cameraParam.m_DefaultGateway                    ||
        this->m_SubnetMask                        != cameraParam.m_SubnetMask                        ||
        this->m_PortNr                            != cameraParam.m_PortNr                            ||
        this->m_MacAddress                        != cameraParam.m_MacAddress                        ||
        this->m_Interface                         != cameraParam.m_Interface                         ||
        this->m_IpConfigOptions                   != cameraParam.m_IpConfigOptions                   ||
        this->m_IpConfigCurrent                   != cameraParam.m_IpConfigCurrent                   ||
        this->m_DeviceGUID                        != cameraParam.m_DeviceGUID                        ||
        this->m_ManufacturerInfo                  != cameraParam.m_ManufacturerInfo                  ||
        this->m_DeviceIdx                         != cameraParam.m_DeviceIdx                         ||
        this->m_ProductId                         != cameraParam.m_ProductId                         ||
        this->m_VendorId                          != cameraParam.m_VendorId                          ||
        this->m_DriverKeyName                     != cameraParam.m_DriverKeyName                     ||
        this->m_UsbDriverType                     != cameraParam.m_UsbDriverType                     ||
        this->m_TransferMode                      != cameraParam.m_TransferMode                      ||
        this->m_InternalName                      != cameraParam.m_InternalName                      ||
        this->m_BconAdapterLibraryName            != cameraParam.m_BconAdapterLibraryName            ||
        this->m_BconAdapterLibraryVersion         != cameraParam.m_BconAdapterLibraryVersion         ||
        this->m_BconAdapterLibraryApiVersion      != cameraParam.m_BconAdapterLibraryApiVersion      ||
        this->m_SupportedBconAdapterApiVersion    != cameraParam.m_SupportedBconAdapterApiVersion    ||
        this->m_PortID                            != cameraParam.m_PortID                            ||
        this->m_DeviceID                          != cameraParam.m_DeviceID                          ||
        this->m_InitialBaudRate                   != cameraParam.m_InitialBaudRate                   ||
        this->m_DeviceXMLFileOverride             != cameraParam.m_DeviceXMLFileOverride             ||
        this->m_PortSpecificString                != cameraParam.m_PortSpecificString                ||
        this->m_DeviceSpecificString              != cameraParam.m_DeviceSpecificString              ||
        this->m_XMLSource                         != cameraParam.m_XMLSource                         

        || LEDO_pylon_param_member_int_not_equal(pylonExposureTime, cameraParam)
        || LEDO_pylon_param_member_int_not_equal(pylonGain, cameraParam)
        || LEDO_pylon_param_member_int_not_equal(pylonWidth, cameraParam)
        || LEDO_pylon_param_member_int_not_equal(pylonHeight, cameraParam)
        || LEDO_pylon_param_member_int_not_equal(pylonOffsetX, cameraParam)
        || LEDO_pylon_param_member_int_not_equal(pylonOffsetY, cameraParam)

        || LEDO_pylon_param_member_enum_not_equal(pylonGainAuto, cameraParam)
        || LEDO_pylon_param_member_enum_not_equal(pylonPixelFormat, cameraParam)
        || LEDO_pylon_param_member_enum_not_equal(pylonTriggerMode, cameraParam)
        || LEDO_pylon_param_member_enum_not_equal(pylonTriggerSource, cameraParam)
        || LEDO_pylon_param_member_enum_not_equal(pylonTriggerSelector, cameraParam)
        || LEDO_pylon_param_member_enum_not_equal(pylonExposureMode, cameraParam)
        || LEDO_pylon_param_member_enum_not_equal(pylonAcquisitionStatusSelector, cameraParam)
        
        || LEDO_pylon_param_member_string_not_equal(pylonDeviceVendorName, cameraParam)
        || LEDO_pylon_param_member_string_not_equal(pylonDeviceModelName, cameraParam)
        || LEDO_pylon_param_member_string_not_equal(pylonDeviceManufacturerInfo, cameraParam)
        || LEDO_pylon_param_member_string_not_equal(pylonDeviceVersion, cameraParam)
        || LEDO_pylon_param_member_string_not_equal(pylonDeviceFirmwareVersion, cameraParam)
        || LEDO_pylon_param_member_string_not_equal(pylonDeviceUserID, cameraParam)

        || LEDO_pylon_param_member_float_not_equal(pylonAcquisitionFrameRateAbs, cameraParam)
        || LEDO_pylon_param_member_float_not_equal(pylonResultingFrameRateAbs, cameraParam)
        
        || LEDO_pylon_param_member_bool_not_equal(pylonAcquisitionFrameRateEnable, cameraParam)
        || LEDO_pylon_param_member_bool_not_equal(pylonGainAutoEnable, cameraParam)
        || LEDO_pylon_param_member_bool_not_equal(pylonAcquisitionStatus, cameraParam)

        || LEDO_pylon_param_member_cstring_not_equal(preferenceStorageDirectory, cameraParam)
        || LEDO_pylon_param_member_cstring_not_equal(preferenceBitmapPrefixName, cameraParam)
    );
}

void cledoCameraPylonParam::ShowParams()
{
//#ifdef LEDO_DEBUG
    api_log_MsgDebug("-----------------------------------------------------------------------------------------");
    api_log_MsgDebug("FullName                          : %s", this->GetFullName().c_str());
    api_log_MsgDebug("SerialNumber                      : %s", this->GetSerialNumber().c_str());
    api_log_MsgDebug("FriendlyName                      : %s", this->GetFriendlyName().c_str());
    api_log_MsgDebug("VendorName                        : %s", this->GetVendorName().c_str());
    api_log_MsgDebug("DeviceFactory                     : %s", this->GetDeviceFactory().c_str());
    api_log_MsgDebug("DeviceClass                       : %s", this->GetDeviceClass().c_str());
    api_log_MsgDebug("ModelName                         : %s", this->GetModelName().c_str());
    api_log_MsgDebug("DeviceVersion                     : %s", this->GetDeviceVersion().c_str());
    api_log_MsgDebug("TLType                            : %s", this->GetTLType().c_str());
    api_log_MsgDebug("InterfaceID                       : %s", this->GetInterfaceID().c_str());
    api_log_MsgDebug("UserDefinedName                   : %s", this->GetUserDefinedName().c_str());
    api_log_MsgDebug("Address                           : %s", this->GetAddress().c_str());
    api_log_MsgDebug("IpAddress                         : %s", this->GetIpAddress().c_str());
    api_log_MsgDebug("SubnetAddress                     : %s", this->GetSubnetAddress().c_str());
    api_log_MsgDebug("DefaultGateway                    : %s", this->GetDefaultGateway().c_str());
    api_log_MsgDebug("SubnetMask                        : %s", this->GetSubnetMask().c_str());
    api_log_MsgDebug("PortNr                            : %s", this->GetPortNr().c_str());
    api_log_MsgDebug("MacAddress                        : %s", this->GetMacAddress().c_str());
    api_log_MsgDebug("Interface                         : %s", this->GetInterface().c_str());
    api_log_MsgDebug("IpConfigOptions                   : %s", this->GetIpConfigOptions().c_str());
    api_log_MsgDebug("IpConfigCurrent                   : %s", this->GetIpConfigCurrent().c_str());
    api_log_MsgDebug("DeviceGUID                        : %s", this->GetDeviceGUID().c_str());
    api_log_MsgDebug("ManufacturerInfo                  : %s", this->GetManufacturerInfo().c_str());
    api_log_MsgDebug("DeviceIdx                         : %s", this->GetDeviceIdx().c_str());
    api_log_MsgDebug("ProductId                         : %s", this->GetProductId().c_str());
    api_log_MsgDebug("VendorId                          : %s", this->GetVendorId().c_str());
    api_log_MsgDebug("DriverKeyName                     : %s", this->GetDriverKeyName().c_str());
    api_log_MsgDebug("UsbDriverType                     : %s", this->GetUsbDriverType().c_str());
    api_log_MsgDebug("TransferMode                      : %s", this->GetTransferMode().c_str());
    api_log_MsgDebug("InternalName                      : %s", this->GetInternalName().c_str());
    api_log_MsgDebug("BconAdapterLibraryName            : %s", this->GetBconAdapterLibraryName().c_str());
    api_log_MsgDebug("BconAdapterLibraryVersion         : %s", this->GetBconAdapterLibraryVersion().c_str());
    api_log_MsgDebug("BconAdapterLibraryApiVersion      : %s", this->GetBconAdapterLibraryApiVersion().c_str());
    api_log_MsgDebug("SupportedBconAdapterApiVersion    : %s", this->GetSupportedBconAdapterApiVersion().c_str());
    api_log_MsgDebug("PortID                            : %s", this->GetPortID().c_str());
    api_log_MsgDebug("DeviceID                          : %s", this->GetDeviceID().c_str());
    api_log_MsgDebug("InitialBaudRate                   : %s", this->GetInitialBaudRate().c_str());
    api_log_MsgDebug("DeviceXMLFileOverride             : %s", this->GetDeviceXMLFileOverride().c_str());
    api_log_MsgDebug("PortSpecificString                : %s", this->GetPortSpecificString().c_str());
    api_log_MsgDebug("DeviceSpecificString              : %s", this->GetDeviceSpecificString().c_str());
    api_log_MsgDebug("ProductId                         : %s", this->GetProductId().c_str());
    api_log_MsgDebug("VendorId                          : %s", this->GetVendorId().c_str());
    api_log_MsgDebug("DriverKeyName                     : %s", this->GetDriverKeyName().c_str());
    api_log_MsgDebug("UsbDriverType                     : %s", this->GetUsbDriverType().c_str());
    api_log_MsgDebug("XMLSource                         : %s", this->GetXMLSource().c_str());

    LEDO_pylon_param_member_show(pylonExposureTime);
    LEDO_pylon_param_member_show(pylonGain);
    LEDO_pylon_param_member_show(pylonWidth);
    LEDO_pylon_param_member_show(pylonHeight);
    LEDO_pylon_param_member_show(pylonOffsetX);
    LEDO_pylon_param_member_show(pylonOffsetY);

    LEDO_pylon_param_member_show(pylonGainAuto);
    LEDO_pylon_param_member_show(pylonPixelFormat);
    LEDO_pylon_param_member_show(pylonTriggerMode);
    LEDO_pylon_param_member_show(pylonTriggerSource);
    LEDO_pylon_param_member_show(pylonTriggerSelector);
    LEDO_pylon_param_member_show(pylonExposureMode);
    LEDO_pylon_param_member_show(pylonAcquisitionStatusSelector);

    LEDO_pylon_param_member_show(pylonDeviceVendorName);
    LEDO_pylon_param_member_show(pylonDeviceModelName);
    LEDO_pylon_param_member_show(pylonDeviceManufacturerInfo);
    LEDO_pylon_param_member_show(pylonDeviceVersion);
    LEDO_pylon_param_member_show(pylonDeviceFirmwareVersion);
    LEDO_pylon_param_member_show(pylonDeviceUserID);

    LEDO_pylon_param_member_show(pylonAcquisitionFrameRateAbs);
    LEDO_pylon_param_member_show(pylonResultingFrameRateAbs);
    LEDO_pylon_param_member_show(pylonAcquisitionFrameRateEnable);
    LEDO_pylon_param_member_show(pylonGainAutoEnable);
    LEDO_pylon_param_member_show(pylonAcquisitionStatus);

    LEDO_pylon_param_member_show(preferenceStorageDirectory);
    LEDO_pylon_param_member_show(preferenceBitmapPrefixName);
//#else
    api_log_MsgDebug("FullName            : %s", this->GetFullName().c_str());
//#endif

    return;
}

////////////////////////////////////////////////////////////////////////////////////////
cledoCameraHykonParam::cledoCameraHykonParam()
{
    LEDO_hykon_param_class_member_string_init(chKeywordCameraName, std::string("Unknown Camera"));
    LEDO_hykon_param_class_member_common_init(nMajorVer, 0);
    LEDO_hykon_param_class_member_common_init(nMinorVer, 0);
    LEDO_hykon_param_class_member_common_init(nMacAddrHigh, 0);
    LEDO_hykon_param_class_member_common_init(nMacAddrLow, 0);
    LEDO_hykon_param_class_member_common_init(nTLayerType, 0);

    LEDO_hykon_param_class_member_common_init(stGigEInfo_nIpCfgOption, 0);
    LEDO_hykon_param_class_member_common_init(stGigEInfo_nIpCfgCurrent, 0);
    LEDO_hykon_param_class_member_common_init(stGigEInfo_nCurrentIp, 0);
    LEDO_hykon_param_class_member_common_init(stGigEInfo_nCurrentSubNetMask, 0);
    LEDO_hykon_param_class_member_common_init(stGigEInfo_nDefultGateWay, 0);
    LEDO_hykon_param_class_member_common_init(stGigEInfo_nNetExport, 0);
    LEDO_hykon_param_class_member_string_init(stGigEInfo_chManufacturerName, std::string("N/A"));
    LEDO_hykon_param_class_member_string_init(stGigEInfo_chModelName, std::string("N/A"));
    LEDO_hykon_param_class_member_string_init(stGigEInfo_chDeviceVersion, std::string("N/A"));
    LEDO_hykon_param_class_member_string_init(stGigEInfo_chManufacturerSpecificInfo, std::string("N/A"));
    LEDO_hykon_param_class_member_string_init(stGigEInfo_chSerialNumber, std::string("N/A"));
    LEDO_hykon_param_class_member_string_init(stGigEInfo_chUserDefinedName, std::string("N/A"));

    LEDO_hykon_param_class_member_common_init(stUsb3VInfo_CrtlInEndPoint, 0);
    LEDO_hykon_param_class_member_common_init(stUsb3VInfo_CrtlOutEndPoint, 0);
    LEDO_hykon_param_class_member_common_init(stUsb3VInfo_StreamEndPoint, 0);
    LEDO_hykon_param_class_member_common_init(stUsb3VInfo_EventEndPoint, 0);
    LEDO_hykon_param_class_member_common_init(stUsb3VInfo_idVendor, 0);
    LEDO_hykon_param_class_member_common_init(stUsb3VInfo_idProduct, 0);
    LEDO_hykon_param_class_member_common_init(stUsb3VInfo_nDeviceNumber, 0);
    LEDO_hykon_param_class_member_string_init(stUsb3VInfo_chDeviceGUID, std::string("N/A"));
    LEDO_hykon_param_class_member_string_init(stUsb3VInfo_chVendorName, std::string("N/A"));
    LEDO_hykon_param_class_member_string_init(stUsb3VInfo_chModelName, std::string("N/A"));
    LEDO_hykon_param_class_member_string_init(stUsb3VInfo_chFamilyName, std::string("N/A"));
    LEDO_hykon_param_class_member_string_init(stUsb3VInfo_chDeviceVersion, std::string("N/A"));
    LEDO_hykon_param_class_member_string_init(stUsb3VInfo_chManufacturerName, std::string("N/A"));
    LEDO_hykon_param_class_member_string_init(stUsb3VInfo_chSerialNumber, std::string("N/A"));
    LEDO_hykon_param_class_member_string_init(stUsb3VInfo_chUserDefinedName, std::string("N/A"));
    LEDO_hykon_param_class_member_common_init(stUsb3VInfo_nbcdUSB, 0);
    LEDO_hykon_param_class_member_common_init(stUsb3VInfo_nDeviceAddress, 0);

    LEDO_hykon_param_class_member_common_init(hDevHandle, NULL);

//////////////////////////////////////////////////////////////////////////////////////////////
//DeviceControlHykon
    LEDO_hykon_param_class_member_common_init(hykon_DeviceType, 0);
    LEDO_hykon_param_class_member_common_init(hykon_DeviceScanType, 0);
    LEDO_hykon_param_class_member_common_init(hykon_DeviceLinkHeartbeatMode, 0);
    LEDO_hykon_param_class_member_common_init(hykon_DeviceStreamChannelType, 0);
    LEDO_hykon_param_class_member_common_init(hykon_DeviceStreamChannelEndianness, 0);
    LEDO_hykon_param_class_member_common_init(hykon_DeviceCharacterSet, 0);
    LEDO_hykon_param_class_member_common_init(hykon_DeviceTemperatureSelector, 0);

    LEDO_hykon_param_class_member_string_init(hykon_DeviceVendorName, std::string("N/A"));
    LEDO_hykon_param_class_member_string_init(hykon_DeviceModelName, std::string("N/A"));
    LEDO_hykon_param_class_member_string_init(hykon_DeviceManufacturerInfo, std::string("N/A"));
    LEDO_hykon_param_class_member_string_init(hykon_DeviceVersion, std::string("N/A"));
    LEDO_hykon_param_class_member_string_init(hykon_DeviceFirmwareVersion, std::string("N/A"));
    LEDO_hykon_param_class_member_string_init(hykon_DeviceSerialNumber, std::string("N/A"));
    LEDO_hykon_param_class_member_string_init(hykon_DeviceID, std::string("N/A"));
    LEDO_hykon_param_class_member_string_init(hykon_DeviceUserID, std::string("N/A"));
    
    LEDO_hykon_param_class_member_common_init(hykon_DeviceUptime, 0);
    LEDO_hykon_param_class_member_common_init(hykon_BoardDeviceType, 0);
    LEDO_hykon_param_class_member_common_init(hykon_DeviceConnectionSelector, 0);
    LEDO_hykon_param_class_member_common_init(hykon_DeviceConnectionSpeed, 0);
    LEDO_hykon_param_class_member_common_init(hykon_DeviceLinkSelector, 0);
    LEDO_hykon_param_class_member_common_init(hykon_DeviceLinkSpeed, 0);
    
    LEDO_hykon_param_class_member_common_init(hykon_DeviceLinkConnectionCount, 0);
    LEDO_hykon_param_class_member_common_init(hykon_DeviceStreamChannelCount, 0);
    LEDO_hykon_param_class_member_common_init(hykon_DeviceStreamChannelSelector, 0);
    LEDO_hykon_param_class_member_common_init(hykon_DeviceStreamChannelLink, 0);
    LEDO_hykon_param_class_member_common_init(hykon_DeviceStreamChannelPacketSize, 0);
    LEDO_hykon_param_class_member_common_init(hykon_DeviceEventChannelCount, 0);
    LEDO_hykon_param_class_member_common_init(hykon_DeviceMaxThroughput, 0);

    LEDO_hykon_param_class_member_common_init(hykon_DeviceTemperature, 0.0);

//ImageFormatControl
    LEDO_hykon_param_class_member_common_init(hykon_Width, 0);
    LEDO_hykon_param_class_member_common_init(hykon_Height, 0);
    LEDO_hykon_param_class_member_common_init(hykon_OffsetX, 0);
    LEDO_hykon_param_class_member_common_init(hykon_OffsetY, 0);

    LEDO_hykon_param_class_member_common_init(hykon_RegionSelector, 0);
    LEDO_hykon_param_class_member_common_init(hykon_RegionDestination, 0);
    LEDO_hykon_param_class_member_common_init(hykon_PixelFormat, 0);
    LEDO_hykon_param_class_member_common_init(hykon_PixelSize, 0);
    LEDO_hykon_param_class_member_common_init(hykon_TestPatternGeneratorSelector, 0);
    LEDO_hykon_param_class_member_common_init(hykon_TestPattern, 0);
    LEDO_hykon_param_class_member_common_init(hykon_BinningSelector, 0);
    LEDO_hykon_param_class_member_common_init(hykon_BinningHorizontal, 0);

    LEDO_hykon_param_class_member_common_init(hykon_BinningVertical, 0);
    LEDO_hykon_param_class_member_common_init(hykon_DecimationHorizontal, 0);
    LEDO_hykon_param_class_member_common_init(hykon_DecimationVertical, 0);
    LEDO_hykon_param_class_member_common_init(hykon_FrameSpecInfoSelector, 0);
    
    LEDO_hykon_param_class_member_common_init(hykon_ReverseX, false);
    LEDO_hykon_param_class_member_common_init(hykon_ReverseY, false);
    LEDO_hykon_param_class_member_common_init(hykon_FrameSpecInfo, false);

//AcquisitionControl
    LEDO_hykon_param_class_member_common_init(hykon_AcquisitionMode, 0);
    LEDO_hykon_param_class_member_common_init(hykon_TriggerSelector, 0);
    LEDO_hykon_param_class_member_common_init(hykon_TriggerMode, 0);
    LEDO_hykon_param_class_member_common_init(hykon_TriggerSource, 0);
    LEDO_hykon_param_class_member_common_init(hykon_TriggerActivation, 0);
    LEDO_hykon_param_class_member_common_init(hykon_ExposureMode, 0);
    LEDO_hykon_param_class_member_common_init(hykon_ExposureAuto, 0);
    
    LEDO_hykon_param_class_member_common_init(hykon_AcquisitionBurstFrameCount, 0);
    LEDO_hykon_param_class_member_common_init(hykon_AutoExposureTimeLowerLimit, 0);
    LEDO_hykon_param_class_member_common_init(hykon_AutoExposureTimeUpperLimit, 0);
    LEDO_hykon_param_class_member_common_init(hykon_HDRSelector, 0);
    LEDO_hykon_param_class_member_common_init(hykon_HDRShutter, 0);
    
    LEDO_hykon_param_class_member_common_init(hykon_AcquisitionFrameRateEnable, false);
    LEDO_hykon_param_class_member_common_init(hykon_TriggerCacheEnable, false);
    LEDO_hykon_param_class_member_common_init(hykon_HDREnable, false);

    LEDO_hykon_param_class_member_common_init(hykon_AcquisitionFrameRate, 0.0);
    LEDO_hykon_param_class_member_common_init(hykon_ResultingFrameRate, 0.0);
    LEDO_hykon_param_class_member_common_init(hykon_TriggerDelay, 0.0);
    LEDO_hykon_param_class_member_common_init(hykon_ExposureTime, 0.0);
    LEDO_hykon_param_class_member_common_init(hykon_HDRGain, 0.0);

//AnalogControl
    LEDO_hykon_param_class_member_common_init(hykon_GainAuto, 0);
    LEDO_hykon_param_class_member_common_init(hykon_BalanceWhiteAuto, 0);
    LEDO_hykon_param_class_member_common_init(hykon_BalanceRatioSelector, 0);
    LEDO_hykon_param_class_member_common_init(hykon_GammaSelector, 0);
    LEDO_hykon_param_class_member_common_init(hykon_AutoFunctionAOISelector, 0);

    LEDO_hykon_param_class_member_common_init(hykon_BlackLevel, 0);
    LEDO_hykon_param_class_member_common_init(hykon_BalanceRatio, 0);
    LEDO_hykon_param_class_member_common_init(hykon_Hue, 0);
    LEDO_hykon_param_class_member_common_init(hykon_Saturation, 0);
    LEDO_hykon_param_class_member_common_init(hykon_AutoFunctionAOIWidth, 0);
    LEDO_hykon_param_class_member_common_init(hykon_AutoFunctionAOIHeight, 0);
    LEDO_hykon_param_class_member_common_init(hykon_AutoFunctionAOIOffsetX, 0);
    LEDO_hykon_param_class_member_common_init(hykon_AutoFunctionAOIOffsetY, 0);

    LEDO_hykon_param_class_member_common_init(hykon_Gain, 0.0);
    LEDO_hykon_param_class_member_common_init(hykon_AutoGainLowerLimit, 0.0);
    LEDO_hykon_param_class_member_common_init(hykon_AutoGainUpperLimit, 0.0);
    LEDO_hykon_param_class_member_common_init(hykon_DigitalShift, 0.0);
    LEDO_hykon_param_class_member_common_init(hykon_Gamma, 0.0);
    
    LEDO_hykon_param_class_member_common_init(hykon_DigitalShiftEnable, false);
    LEDO_hykon_param_class_member_common_init(hykon_BlackLevelEnable, false);
    LEDO_hykon_param_class_member_common_init(hykon_GammaEnable, false);
    LEDO_hykon_param_class_member_common_init(hykon_HueEnable, false);
    LEDO_hykon_param_class_member_common_init(hykon_SaturationEnable, false);
    LEDO_hykon_param_class_member_common_init(hykon_AutoFunctionAOIUsageIntensity, false);
    LEDO_hykon_param_class_member_common_init(hykon_AutoFunctionAOIUsageWhiteBalance, false);

//LUTControl
    LEDO_hykon_param_class_member_common_init(hykon_LUTSelector, 0);
    LEDO_hykon_param_class_member_common_init(hykon_LUTIndex, 0);
    LEDO_hykon_param_class_member_common_init(hykon_LUTValue, 0);
    
    LEDO_hykon_param_class_member_common_init(hykon_LUTEnable, false);

//ShadingCorrection
    LEDO_hykon_param_class_member_common_init(hykon_NUCEnable, false);
    LEDO_hykon_param_class_member_common_init(hykon_FPNCEnable, false);
    LEDO_hykon_param_class_member_common_init(hykon_PRNUCEnable, false);

//DigitalIOControl
    LEDO_hykon_param_class_member_common_init(hykon_LineSelector, 0);
    LEDO_hykon_param_class_member_common_init(hykon_LineMode, 0);
    LEDO_hykon_param_class_member_common_init(hykon_LineStatusAll, 0);
    LEDO_hykon_param_class_member_common_init(hykon_LineDebouncerTime, 0);

    LEDO_hykon_param_class_member_common_init(hykon_LineStatus, false);

//CounterAndTimerControl
    LEDO_hykon_param_class_member_common_init(hykon_CounterSelector, 0);
    LEDO_hykon_param_class_member_common_init(hykon_CounterEventSource, 0);
    LEDO_hykon_param_class_member_common_init(hykon_CounterResetSource, 0);
    LEDO_hykon_param_class_member_common_init(hykon_CounterValue, 0);
    LEDO_hykon_param_class_member_common_init(hykon_CounterCurrentValue, 0);

//TransferControl
    LEDO_hykon_param_class_member_common_init(hykon_TransferStreamSelector, 0);
    LEDO_hykon_param_class_member_common_init(hykon_TransferControlMode, 0);

//TransportLayerControl
    LEDO_hykon_param_class_member_common_init(hykon_GevDeviceModeCharacterSet, 0);
    LEDO_hykon_param_class_member_common_init(hykon_GevSupportedOptionSelector, 0);
    LEDO_hykon_param_class_member_common_init(hykon_GevCCP, 0);
    LEDO_hykon_param_class_member_common_init(hykon_PayloadSize, 0);

    LEDO_hykon_param_class_member_common_init(hykon_GevVersionMajor, 0);
    LEDO_hykon_param_class_member_common_init(hykon_GevVersionMinor, 0);
    LEDO_hykon_param_class_member_common_init(hykon_GevInterfaceSelector, 0);
    LEDO_hykon_param_class_member_common_init(hykon_GevMACAddress, 0);
    LEDO_hykon_param_class_member_common_init(hykon_GevCurrentIPAddress, 0);
    LEDO_hykon_param_class_member_common_init(hykon_GevCurrentSubnetMask, 0);
    LEDO_hykon_param_class_member_common_init(hykon_GevCurrentDefaultGateway, 0);
    LEDO_hykon_param_class_member_common_init(hykon_GevNumberOfInterfaces, 0);

    LEDO_hykon_param_class_member_common_init(hykon_GevPersistentIPAddress, 0);
    LEDO_hykon_param_class_member_common_init(hykon_GevPersistentSubnetMask, 0);
    LEDO_hykon_param_class_member_common_init(hykon_GevPersistentDefaultGateway, 0);
    LEDO_hykon_param_class_member_common_init(hykon_GevLinkSpeed, 0);
    LEDO_hykon_param_class_member_common_init(hykon_GevMessageChannelCount, 0);
    LEDO_hykon_param_class_member_common_init(hykon_GevStreamChannelCount, 0);
    LEDO_hykon_param_class_member_common_init(hykon_GevHeartbeatTimeout, 0);
    LEDO_hykon_param_class_member_common_init(hykon_GevTimestampTickFrequency, 0);

    LEDO_hykon_param_class_member_common_init(hykon_GevTimestampValue, 0);
    LEDO_hykon_param_class_member_common_init(hykon_GevStreamChannelSelector, 0);
    LEDO_hykon_param_class_member_common_init(hykon_GevSCPInterfaceIndex, 0);
    LEDO_hykon_param_class_member_common_init(hykon_GevSCPHostPort, 0);
    LEDO_hykon_param_class_member_common_init(hykon_GevSCPDirection, 0);
    LEDO_hykon_param_class_member_common_init(hykon_GevSCPSPacketSize, 0);
    LEDO_hykon_param_class_member_common_init(hykon_GevSCPD, 0);
    LEDO_hykon_param_class_member_common_init(hykon_GevSCDA, 0);
    LEDO_hykon_param_class_member_common_init(hykon_GevSCSP, 0);

    LEDO_hykon_param_class_member_common_init(hykon_GevDeviceModeIsBigEndian, false);
    LEDO_hykon_param_class_member_common_init(hykon_GevSupportedOption, false);
    LEDO_hykon_param_class_member_common_init(hykon_GevCurrentIPConfigurationLLA, false);
    LEDO_hykon_param_class_member_common_init(hykon_GevCurrentIPConfigurationDHCP, false);
    LEDO_hykon_param_class_member_common_init(hykon_GevCurrentIPConfigurationPersistentIP, false);
    LEDO_hykon_param_class_member_common_init(hykon_GevPAUSEFrameReception, false);
    LEDO_hykon_param_class_member_common_init(hykon_GevGVCPHeartbeatDisable, false);

    LEDO_hykon_param_class_member_common_init(hykon_GevSCPSFireTestPacket, false);
    LEDO_hykon_param_class_member_common_init(hykon_GevSCPSDoNotFragment, false);
    LEDO_hykon_param_class_member_common_init(hykon_GevSCPSBigEndian, false);

    LEDO_hykon_param_class_member_string_init(hykon_GevFirstURL, std::string("N/A"));
    LEDO_hykon_param_class_member_string_init(hykon_GevSecondURL, std::string("N/A"));

//UserSetControl
    LEDO_hykon_param_class_member_common_init(hykon_UserSetSelector, 0);
    LEDO_hykon_param_class_member_common_init(hykon_UserSetDefault, 0);
    LEDO_hykon_param_class_member_common_init(hykon_UserSetCurrent, 0);
    
}
cledoCameraHykonParam::~cledoCameraHykonParam()
{
    
}
cledoCameraHykonParam::cledoCameraHykonParam(const cledoCameraHykonParam& cameraParam)
{
    if (this == &cameraParam)
    {
        return;
    }

    LEDO_hykon_param_class_member_string_assign(chKeywordCameraName, cameraParam);
    LEDO_hykon_param_class_member_common_assign(nMajorVer, cameraParam);
    LEDO_hykon_param_class_member_common_assign(nMinorVer, cameraParam);
    LEDO_hykon_param_class_member_common_assign(nMacAddrHigh, cameraParam);
    LEDO_hykon_param_class_member_common_assign(nMacAddrLow, cameraParam);
    LEDO_hykon_param_class_member_common_assign(nTLayerType, cameraParam);

    LEDO_hykon_param_class_member_common_assign(stGigEInfo_nIpCfgOption, cameraParam);
    LEDO_hykon_param_class_member_common_assign(stGigEInfo_nIpCfgCurrent, cameraParam);
    LEDO_hykon_param_class_member_common_assign(stGigEInfo_nCurrentIp, cameraParam);
    LEDO_hykon_param_class_member_common_assign(stGigEInfo_nCurrentSubNetMask, cameraParam);
    LEDO_hykon_param_class_member_common_assign(stGigEInfo_nDefultGateWay, cameraParam);
    LEDO_hykon_param_class_member_common_assign(stGigEInfo_nNetExport, cameraParam);
    LEDO_hykon_param_class_member_string_assign(stGigEInfo_chManufacturerName, cameraParam);
    LEDO_hykon_param_class_member_string_assign(stGigEInfo_chModelName, cameraParam);
    LEDO_hykon_param_class_member_string_assign(stGigEInfo_chDeviceVersion, cameraParam);
    LEDO_hykon_param_class_member_string_assign(stGigEInfo_chManufacturerSpecificInfo, cameraParam);
    LEDO_hykon_param_class_member_string_assign(stGigEInfo_chSerialNumber, cameraParam);
    LEDO_hykon_param_class_member_string_assign(stGigEInfo_chUserDefinedName, cameraParam);

    LEDO_hykon_param_class_member_common_assign(stUsb3VInfo_CrtlInEndPoint, cameraParam);
    LEDO_hykon_param_class_member_common_assign(stUsb3VInfo_CrtlOutEndPoint, cameraParam);
    LEDO_hykon_param_class_member_common_assign(stUsb3VInfo_StreamEndPoint, cameraParam);
    LEDO_hykon_param_class_member_common_assign(stUsb3VInfo_EventEndPoint, cameraParam);
    LEDO_hykon_param_class_member_common_assign(stUsb3VInfo_idVendor, cameraParam);
    LEDO_hykon_param_class_member_common_assign(stUsb3VInfo_idProduct, cameraParam);
    LEDO_hykon_param_class_member_common_assign(stUsb3VInfo_nDeviceNumber, cameraParam);
    LEDO_hykon_param_class_member_string_assign(stUsb3VInfo_chDeviceGUID, cameraParam);
    LEDO_hykon_param_class_member_string_assign(stUsb3VInfo_chVendorName, cameraParam);
    LEDO_hykon_param_class_member_string_assign(stUsb3VInfo_chModelName, cameraParam);
    LEDO_hykon_param_class_member_string_assign(stUsb3VInfo_chFamilyName, cameraParam);
    LEDO_hykon_param_class_member_string_assign(stUsb3VInfo_chDeviceVersion, cameraParam);
    LEDO_hykon_param_class_member_string_assign(stUsb3VInfo_chManufacturerName, cameraParam);
    LEDO_hykon_param_class_member_string_assign(stUsb3VInfo_chSerialNumber, cameraParam);
    LEDO_hykon_param_class_member_string_assign(stUsb3VInfo_chUserDefinedName, cameraParam);
    LEDO_hykon_param_class_member_common_assign(stUsb3VInfo_nbcdUSB, cameraParam);
    LEDO_hykon_param_class_member_common_assign(stUsb3VInfo_nDeviceAddress, cameraParam);

    LEDO_hykon_param_class_member_common_assign(hDevHandle, cameraParam);

/////////////////////////////////////////////////////////////////////////////////////////
//DeviceControlHykon
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceType, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceScanType, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceLinkHeartbeatMode, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceStreamChannelType, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceStreamChannelEndianness, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceCharacterSet, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceTemperatureSelector, cameraParam);
    
    LEDO_hykon_param_class_member_string_assign(hykon_DeviceVendorName, cameraParam);
    LEDO_hykon_param_class_member_string_assign(hykon_DeviceModelName, cameraParam);
    LEDO_hykon_param_class_member_string_assign(hykon_DeviceManufacturerInfo, cameraParam);
    LEDO_hykon_param_class_member_string_assign(hykon_DeviceVersion, cameraParam);
    LEDO_hykon_param_class_member_string_assign(hykon_DeviceFirmwareVersion, cameraParam);
    LEDO_hykon_param_class_member_string_assign(hykon_DeviceSerialNumber, cameraParam);
    LEDO_hykon_param_class_member_string_assign(hykon_DeviceID, cameraParam);
    LEDO_hykon_param_class_member_string_assign(hykon_DeviceUserID, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceUptime, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_BoardDeviceType, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceConnectionSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceConnectionSpeed, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceLinkSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceLinkSpeed, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceLinkConnectionCount, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceStreamChannelCount, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceStreamChannelSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceStreamChannelLink, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceStreamChannelPacketSize, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceEventChannelCount, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceMaxThroughput, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceTemperature, cameraParam);
    
//ImageFormatControl
    LEDO_hykon_param_class_member_common_assign(hykon_Width, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_Height, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_OffsetX, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_OffsetY, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_RegionSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_RegionDestination, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_PixelFormat, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_PixelSize, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_TestPatternGeneratorSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_TestPattern, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_BinningSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_BinningHorizontal, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_BinningVertical, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DecimationHorizontal, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DecimationVertical, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_FrameSpecInfoSelector, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_ReverseX, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_ReverseY, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_FrameSpecInfo, cameraParam);
    
//AcquisitionControl
    LEDO_hykon_param_class_member_common_assign(hykon_AcquisitionMode, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_TriggerSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_TriggerMode, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_TriggerSource, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_TriggerActivation, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_ExposureMode, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_ExposureAuto, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_AcquisitionBurstFrameCount, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_AutoExposureTimeLowerLimit, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_AutoExposureTimeUpperLimit, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_HDRSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_HDRShutter, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_AcquisitionFrameRateEnable, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_TriggerCacheEnable, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_HDREnable, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_AcquisitionFrameRate, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_ResultingFrameRate, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_TriggerDelay, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_ExposureTime, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_HDRGain, cameraParam);
    
//AnalogControl
    LEDO_hykon_param_class_member_common_assign(hykon_GainAuto, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_BalanceWhiteAuto, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_BalanceRatioSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GammaSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_AutoFunctionAOISelector, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_BlackLevel, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_BalanceRatio, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_Hue, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_Saturation, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_AutoFunctionAOIWidth, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_AutoFunctionAOIHeight, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_AutoFunctionAOIOffsetX, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_AutoFunctionAOIOffsetY, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_Gain, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_AutoGainLowerLimit, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_AutoGainUpperLimit, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DigitalShift, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_Gamma, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_DigitalShiftEnable, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_BlackLevelEnable, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GammaEnable, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_HueEnable, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_SaturationEnable, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_AutoFunctionAOIUsageIntensity, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_AutoFunctionAOIUsageWhiteBalance, cameraParam);
    
//LUTControl
    LEDO_hykon_param_class_member_common_assign(hykon_LUTSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_LUTIndex, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_LUTValue, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_LUTEnable, cameraParam);
    
//ShadingCorrection
    LEDO_hykon_param_class_member_common_assign(hykon_NUCEnable, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_FPNCEnable, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_PRNUCEnable, cameraParam);
    
//DigitalIOControl
    LEDO_hykon_param_class_member_common_assign(hykon_LineSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_LineMode, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_LineStatusAll, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_LineDebouncerTime, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_LineStatus, cameraParam);
    
//CounterAndTimerControl
    LEDO_hykon_param_class_member_common_assign(hykon_CounterSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_CounterEventSource, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_CounterResetSource, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_CounterValue, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_CounterCurrentValue, cameraParam);
    
//TransferControl
    LEDO_hykon_param_class_member_common_assign(hykon_TransferStreamSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_TransferControlMode, cameraParam);
    
//TransportLayerControl
    LEDO_hykon_param_class_member_common_assign(hykon_GevDeviceModeCharacterSet, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevSupportedOptionSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevCCP, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_PayloadSize, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_GevVersionMajor, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevVersionMinor, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevInterfaceSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevMACAddress, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevCurrentIPAddress, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevCurrentSubnetMask, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevCurrentDefaultGateway, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevNumberOfInterfaces, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_GevPersistentIPAddress, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevPersistentSubnetMask, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevPersistentDefaultGateway, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevLinkSpeed, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevMessageChannelCount, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevStreamChannelCount, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevHeartbeatTimeout, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevTimestampTickFrequency, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_GevTimestampValue, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevStreamChannelSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevSCPInterfaceIndex, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevSCPHostPort, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevSCPDirection, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevSCPSPacketSize, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevSCPD, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevSCDA, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevSCSP, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_GevDeviceModeIsBigEndian, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevSupportedOption, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevCurrentIPConfigurationLLA, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevCurrentIPConfigurationDHCP, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevCurrentIPConfigurationPersistentIP, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevPAUSEFrameReception, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevGVCPHeartbeatDisable, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_GevSCPSFireTestPacket, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevSCPSDoNotFragment, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevSCPSBigEndian, cameraParam);
    
    LEDO_hykon_param_class_member_string_assign(hykon_GevFirstURL, cameraParam);
    LEDO_hykon_param_class_member_string_assign(hykon_GevSecondURL, cameraParam);
    
//UserSetControl
    LEDO_hykon_param_class_member_common_assign(hykon_UserSetSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_UserSetDefault, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_UserSetCurrent, cameraParam);
    
    return;
}
cledoCameraHykonParam& cledoCameraHykonParam::operator=(const cledoCameraHykonParam& cameraParam)
{
    if (this == &cameraParam)
    {
        return *this;
    }

    LEDO_hykon_param_class_member_string_assign(chKeywordCameraName, cameraParam);
    LEDO_hykon_param_class_member_common_assign(nMajorVer, cameraParam);
    LEDO_hykon_param_class_member_common_assign(nMinorVer, cameraParam);
    LEDO_hykon_param_class_member_common_assign(nMacAddrHigh, cameraParam);
    LEDO_hykon_param_class_member_common_assign(nMacAddrLow, cameraParam);
    LEDO_hykon_param_class_member_common_assign(nTLayerType, cameraParam);

    LEDO_hykon_param_class_member_common_assign(stGigEInfo_nIpCfgOption, cameraParam);
    LEDO_hykon_param_class_member_common_assign(stGigEInfo_nIpCfgCurrent, cameraParam);
    LEDO_hykon_param_class_member_common_assign(stGigEInfo_nCurrentIp, cameraParam);
    LEDO_hykon_param_class_member_common_assign(stGigEInfo_nCurrentSubNetMask, cameraParam);
    LEDO_hykon_param_class_member_common_assign(stGigEInfo_nDefultGateWay, cameraParam);
    LEDO_hykon_param_class_member_common_assign(stGigEInfo_nNetExport, cameraParam);
    LEDO_hykon_param_class_member_string_assign(stGigEInfo_chManufacturerName, cameraParam);
    LEDO_hykon_param_class_member_string_assign(stGigEInfo_chModelName, cameraParam);
    LEDO_hykon_param_class_member_string_assign(stGigEInfo_chDeviceVersion, cameraParam);
    LEDO_hykon_param_class_member_string_assign(stGigEInfo_chManufacturerSpecificInfo, cameraParam);
    LEDO_hykon_param_class_member_string_assign(stGigEInfo_chSerialNumber, cameraParam);
    LEDO_hykon_param_class_member_string_assign(stGigEInfo_chUserDefinedName, cameraParam);

    LEDO_hykon_param_class_member_common_assign(stUsb3VInfo_CrtlInEndPoint, cameraParam);
    LEDO_hykon_param_class_member_common_assign(stUsb3VInfo_CrtlOutEndPoint, cameraParam);
    LEDO_hykon_param_class_member_common_assign(stUsb3VInfo_StreamEndPoint, cameraParam);
    LEDO_hykon_param_class_member_common_assign(stUsb3VInfo_EventEndPoint, cameraParam);
    LEDO_hykon_param_class_member_common_assign(stUsb3VInfo_idVendor, cameraParam);
    LEDO_hykon_param_class_member_common_assign(stUsb3VInfo_idProduct, cameraParam);
    LEDO_hykon_param_class_member_common_assign(stUsb3VInfo_nDeviceNumber, cameraParam);
    LEDO_hykon_param_class_member_string_assign(stUsb3VInfo_chDeviceGUID, cameraParam);
    LEDO_hykon_param_class_member_string_assign(stUsb3VInfo_chVendorName, cameraParam);
    LEDO_hykon_param_class_member_string_assign(stUsb3VInfo_chModelName, cameraParam);
    LEDO_hykon_param_class_member_string_assign(stUsb3VInfo_chFamilyName, cameraParam);
    LEDO_hykon_param_class_member_string_assign(stUsb3VInfo_chDeviceVersion, cameraParam);
    LEDO_hykon_param_class_member_string_assign(stUsb3VInfo_chManufacturerName, cameraParam);
    LEDO_hykon_param_class_member_string_assign(stUsb3VInfo_chSerialNumber, cameraParam);
    LEDO_hykon_param_class_member_string_assign(stUsb3VInfo_chUserDefinedName, cameraParam);
    LEDO_hykon_param_class_member_common_assign(stUsb3VInfo_nbcdUSB, cameraParam);
    LEDO_hykon_param_class_member_common_assign(stUsb3VInfo_nDeviceAddress, cameraParam);

    LEDO_hykon_param_class_member_common_assign(hDevHandle, cameraParam);

/////////////////////////////////////////////////////////////////////////////////////////
//DeviceControlHykon
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceType, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceScanType, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceLinkHeartbeatMode, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceStreamChannelType, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceStreamChannelEndianness, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceCharacterSet, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceTemperatureSelector, cameraParam);
    
    LEDO_hykon_param_class_member_string_assign(hykon_DeviceVendorName, cameraParam);
    LEDO_hykon_param_class_member_string_assign(hykon_DeviceModelName, cameraParam);
    LEDO_hykon_param_class_member_string_assign(hykon_DeviceManufacturerInfo, cameraParam);
    LEDO_hykon_param_class_member_string_assign(hykon_DeviceVersion, cameraParam);
    LEDO_hykon_param_class_member_string_assign(hykon_DeviceFirmwareVersion, cameraParam);
    LEDO_hykon_param_class_member_string_assign(hykon_DeviceSerialNumber, cameraParam);
    LEDO_hykon_param_class_member_string_assign(hykon_DeviceID, cameraParam);
    LEDO_hykon_param_class_member_string_assign(hykon_DeviceUserID, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceUptime, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_BoardDeviceType, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceConnectionSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceConnectionSpeed, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceLinkSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceLinkSpeed, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceLinkConnectionCount, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceStreamChannelCount, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceStreamChannelSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceStreamChannelLink, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceStreamChannelPacketSize, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceEventChannelCount, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceMaxThroughput, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_DeviceTemperature, cameraParam);
    
//ImageFormatControl
    LEDO_hykon_param_class_member_common_assign(hykon_Width, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_Height, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_OffsetX, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_OffsetY, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_RegionSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_RegionDestination, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_PixelFormat, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_PixelSize, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_TestPatternGeneratorSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_TestPattern, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_BinningSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_BinningHorizontal, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_BinningVertical, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DecimationHorizontal, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DecimationVertical, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_FrameSpecInfoSelector, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_ReverseX, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_ReverseY, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_FrameSpecInfo, cameraParam);
    
//AcquisitionControl
    LEDO_hykon_param_class_member_common_assign(hykon_AcquisitionMode, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_TriggerSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_TriggerMode, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_TriggerSource, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_TriggerActivation, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_ExposureMode, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_ExposureAuto, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_AcquisitionBurstFrameCount, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_AutoExposureTimeLowerLimit, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_AutoExposureTimeUpperLimit, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_HDRSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_HDRShutter, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_AcquisitionFrameRateEnable, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_TriggerCacheEnable, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_HDREnable, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_AcquisitionFrameRate, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_ResultingFrameRate, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_TriggerDelay, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_ExposureTime, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_HDRGain, cameraParam);
    
//AnalogControl
    LEDO_hykon_param_class_member_common_assign(hykon_GainAuto, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_BalanceWhiteAuto, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_BalanceRatioSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GammaSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_AutoFunctionAOISelector, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_BlackLevel, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_BalanceRatio, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_Hue, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_Saturation, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_AutoFunctionAOIWidth, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_AutoFunctionAOIHeight, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_AutoFunctionAOIOffsetX, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_AutoFunctionAOIOffsetY, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_Gain, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_AutoGainLowerLimit, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_AutoGainUpperLimit, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_DigitalShift, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_Gamma, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_DigitalShiftEnable, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_BlackLevelEnable, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GammaEnable, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_HueEnable, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_SaturationEnable, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_AutoFunctionAOIUsageIntensity, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_AutoFunctionAOIUsageWhiteBalance, cameraParam);
    
//LUTControl
    LEDO_hykon_param_class_member_common_assign(hykon_LUTSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_LUTIndex, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_LUTValue, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_LUTEnable, cameraParam);
    
//ShadingCorrection
    LEDO_hykon_param_class_member_common_assign(hykon_NUCEnable, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_FPNCEnable, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_PRNUCEnable, cameraParam);
    
//DigitalIOControl
    LEDO_hykon_param_class_member_common_assign(hykon_LineSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_LineMode, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_LineStatusAll, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_LineDebouncerTime, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_LineStatus, cameraParam);
    
//CounterAndTimerControl
    LEDO_hykon_param_class_member_common_assign(hykon_CounterSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_CounterEventSource, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_CounterResetSource, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_CounterValue, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_CounterCurrentValue, cameraParam);
    
//TransferControl
    LEDO_hykon_param_class_member_common_assign(hykon_TransferStreamSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_TransferControlMode, cameraParam);
    
//TransportLayerControl
    LEDO_hykon_param_class_member_common_assign(hykon_GevDeviceModeCharacterSet, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevSupportedOptionSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevCCP, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_PayloadSize, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_GevVersionMajor, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevVersionMinor, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevInterfaceSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevMACAddress, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevCurrentIPAddress, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevCurrentSubnetMask, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevCurrentDefaultGateway, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevNumberOfInterfaces, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_GevPersistentIPAddress, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevPersistentSubnetMask, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevPersistentDefaultGateway, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevLinkSpeed, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevMessageChannelCount, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevStreamChannelCount, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevHeartbeatTimeout, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevTimestampTickFrequency, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_GevTimestampValue, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevStreamChannelSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevSCPInterfaceIndex, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevSCPHostPort, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevSCPDirection, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevSCPSPacketSize, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevSCPD, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevSCDA, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevSCSP, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_GevDeviceModeIsBigEndian, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevSupportedOption, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevCurrentIPConfigurationLLA, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevCurrentIPConfigurationDHCP, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevCurrentIPConfigurationPersistentIP, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevPAUSEFrameReception, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevGVCPHeartbeatDisable, cameraParam);
    
    LEDO_hykon_param_class_member_common_assign(hykon_GevSCPSFireTestPacket, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevSCPSDoNotFragment, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_GevSCPSBigEndian, cameraParam);
    
    LEDO_hykon_param_class_member_string_assign(hykon_GevFirstURL, cameraParam);
    LEDO_hykon_param_class_member_string_assign(hykon_GevSecondURL, cameraParam);
    
//UserSetControl
    LEDO_hykon_param_class_member_common_assign(hykon_UserSetSelector, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_UserSetDefault, cameraParam);
    LEDO_hykon_param_class_member_common_assign(hykon_UserSetCurrent, cameraParam);

    return *this;
}

int cledoCameraHykonParam::operator==(const cledoCameraHykonParam& cameraParam)
{
    if (this == &cameraParam)
    {
        return 1;
    }

    return (
        LEDO_hykon_param_class_member_string_equal(chKeywordCameraName, cameraParam) &&
        LEDO_hykon_param_class_member_common_equal(nMajorVer, cameraParam) &&
        LEDO_hykon_param_class_member_common_equal(nMinorVer, cameraParam) &&
        LEDO_hykon_param_class_member_common_equal(nMacAddrHigh, cameraParam) &&
        LEDO_hykon_param_class_member_common_equal(nMacAddrLow, cameraParam) &&
        LEDO_hykon_param_class_member_common_equal(nTLayerType, cameraParam) &&

        LEDO_hykon_param_class_member_common_equal(stGigEInfo_nIpCfgOption, cameraParam) &&
        LEDO_hykon_param_class_member_common_equal(stGigEInfo_nIpCfgCurrent, cameraParam) &&
        LEDO_hykon_param_class_member_common_equal(stGigEInfo_nCurrentIp, cameraParam) &&
        LEDO_hykon_param_class_member_common_equal(stGigEInfo_nCurrentSubNetMask, cameraParam) &&
        LEDO_hykon_param_class_member_common_equal(stGigEInfo_nDefultGateWay, cameraParam) &&
        LEDO_hykon_param_class_member_common_equal(stGigEInfo_nNetExport, cameraParam) &&
        LEDO_hykon_param_class_member_string_equal(stGigEInfo_chManufacturerName, cameraParam) &&
        LEDO_hykon_param_class_member_string_equal(stGigEInfo_chModelName, cameraParam) &&
        LEDO_hykon_param_class_member_string_equal(stGigEInfo_chDeviceVersion, cameraParam) &&
        LEDO_hykon_param_class_member_string_equal(stGigEInfo_chManufacturerSpecificInfo, cameraParam) &&
        LEDO_hykon_param_class_member_string_equal(stGigEInfo_chSerialNumber, cameraParam) &&
        LEDO_hykon_param_class_member_string_equal(stGigEInfo_chUserDefinedName, cameraParam) &&

        LEDO_hykon_param_class_member_common_equal(stUsb3VInfo_CrtlInEndPoint, cameraParam) &&
        LEDO_hykon_param_class_member_common_equal(stUsb3VInfo_CrtlOutEndPoint, cameraParam) &&
        LEDO_hykon_param_class_member_common_equal(stUsb3VInfo_StreamEndPoint, cameraParam) &&
        LEDO_hykon_param_class_member_common_equal(stUsb3VInfo_EventEndPoint, cameraParam) &&
        LEDO_hykon_param_class_member_common_equal(stUsb3VInfo_idVendor, cameraParam) &&
        LEDO_hykon_param_class_member_common_equal(stUsb3VInfo_idProduct, cameraParam) &&
        LEDO_hykon_param_class_member_common_equal(stUsb3VInfo_nDeviceNumber, cameraParam) &&
        LEDO_hykon_param_class_member_string_equal(stUsb3VInfo_chDeviceGUID, cameraParam) &&
        LEDO_hykon_param_class_member_string_equal(stUsb3VInfo_chVendorName, cameraParam) &&
        LEDO_hykon_param_class_member_string_equal(stUsb3VInfo_chModelName, cameraParam) &&
        LEDO_hykon_param_class_member_string_equal(stUsb3VInfo_chFamilyName, cameraParam) &&
        LEDO_hykon_param_class_member_string_equal(stUsb3VInfo_chDeviceVersion, cameraParam) &&
        LEDO_hykon_param_class_member_string_equal(stUsb3VInfo_chManufacturerName, cameraParam) &&
        LEDO_hykon_param_class_member_string_equal(stUsb3VInfo_chSerialNumber, cameraParam) &&
        LEDO_hykon_param_class_member_string_equal(stUsb3VInfo_chUserDefinedName, cameraParam) &&
        LEDO_hykon_param_class_member_common_equal(stUsb3VInfo_nbcdUSB, cameraParam) &&
        LEDO_hykon_param_class_member_common_equal(stUsb3VInfo_nDeviceAddress, cameraParam) &&

        LEDO_hykon_param_class_member_common_equal(hDevHandle, cameraParam) &&

    /////////////////////////////////////////////////////////////////////////////////////////
    //DeviceControlHykon
        LEDO_hykon_param_class_member_common_equal(hykon_DeviceType, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_DeviceScanType, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_DeviceLinkHeartbeatMode, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_DeviceStreamChannelType, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_DeviceStreamChannelEndianness, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_DeviceCharacterSet, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_DeviceTemperatureSelector, cameraParam) && 

        LEDO_hykon_param_class_member_string_equal(hykon_DeviceVendorName, cameraParam) && 
        LEDO_hykon_param_class_member_string_equal(hykon_DeviceModelName, cameraParam) && 
        LEDO_hykon_param_class_member_string_equal(hykon_DeviceManufacturerInfo, cameraParam) && 
        LEDO_hykon_param_class_member_string_equal(hykon_DeviceVersion, cameraParam) && 
        LEDO_hykon_param_class_member_string_equal(hykon_DeviceFirmwareVersion, cameraParam) && 
        LEDO_hykon_param_class_member_string_equal(hykon_DeviceSerialNumber, cameraParam) && 
        LEDO_hykon_param_class_member_string_equal(hykon_DeviceID, cameraParam) && 
        LEDO_hykon_param_class_member_string_equal(hykon_DeviceUserID, cameraParam) && 

        LEDO_hykon_param_class_member_common_equal(hykon_DeviceUptime, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_BoardDeviceType, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_DeviceConnectionSelector, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_DeviceConnectionSpeed, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_DeviceLinkSelector, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_DeviceLinkSpeed, cameraParam) && 

        LEDO_hykon_param_class_member_common_equal(hykon_DeviceLinkConnectionCount, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_DeviceStreamChannelCount, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_DeviceStreamChannelSelector, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_DeviceStreamChannelLink, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_DeviceStreamChannelPacketSize, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_DeviceEventChannelCount, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_DeviceMaxThroughput, cameraParam) && 

        LEDO_hykon_param_class_member_common_equal(hykon_DeviceTemperature, cameraParam) && 

    //ImageFormatControl
        LEDO_hykon_param_class_member_common_equal(hykon_Width, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_Height, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_OffsetX, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_OffsetY, cameraParam) && 

        LEDO_hykon_param_class_member_common_equal(hykon_RegionSelector, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_RegionDestination, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_PixelFormat, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_PixelSize, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_TestPatternGeneratorSelector, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_TestPattern, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_BinningSelector, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_BinningHorizontal, cameraParam) && 

        LEDO_hykon_param_class_member_common_equal(hykon_BinningVertical, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_DecimationHorizontal, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_DecimationVertical, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_FrameSpecInfoSelector, cameraParam) && 

        LEDO_hykon_param_class_member_common_equal(hykon_ReverseX, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_ReverseY, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_FrameSpecInfo, cameraParam) && 

    //AcquisitionControl
        LEDO_hykon_param_class_member_common_equal(hykon_AcquisitionMode, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_TriggerSelector, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_TriggerMode, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_TriggerSource, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_TriggerActivation, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_ExposureMode, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_ExposureAuto, cameraParam) && 

        LEDO_hykon_param_class_member_common_equal(hykon_AcquisitionBurstFrameCount, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_AutoExposureTimeLowerLimit, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_AutoExposureTimeUpperLimit, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_HDRSelector, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_HDRShutter, cameraParam) && 

        LEDO_hykon_param_class_member_common_equal(hykon_AcquisitionFrameRateEnable, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_TriggerCacheEnable, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_HDREnable, cameraParam) && 

        LEDO_hykon_param_class_member_common_equal(hykon_AcquisitionFrameRate, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_ResultingFrameRate, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_TriggerDelay, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_ExposureTime, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_HDRGain, cameraParam) && 

    //AnalogControl
        LEDO_hykon_param_class_member_common_equal(hykon_GainAuto, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_BalanceWhiteAuto, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_BalanceRatioSelector, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GammaSelector, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_AutoFunctionAOISelector, cameraParam) && 

        LEDO_hykon_param_class_member_common_equal(hykon_BlackLevel, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_BalanceRatio, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_Hue, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_Saturation, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_AutoFunctionAOIWidth, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_AutoFunctionAOIHeight, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_AutoFunctionAOIOffsetX, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_AutoFunctionAOIOffsetY, cameraParam) && 

        LEDO_hykon_param_class_member_common_equal(hykon_Gain, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_AutoGainLowerLimit, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_AutoGainUpperLimit, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_DigitalShift, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_Gamma, cameraParam) && 

        LEDO_hykon_param_class_member_common_equal(hykon_DigitalShiftEnable, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_BlackLevelEnable, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GammaEnable, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_HueEnable, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_SaturationEnable, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_AutoFunctionAOIUsageIntensity, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_AutoFunctionAOIUsageWhiteBalance, cameraParam) && 

    //LUTControl
        LEDO_hykon_param_class_member_common_equal(hykon_LUTSelector, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_LUTIndex, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_LUTValue, cameraParam) && 

        LEDO_hykon_param_class_member_common_equal(hykon_LUTEnable, cameraParam) && 

    //ShadingCorrection
        LEDO_hykon_param_class_member_common_equal(hykon_NUCEnable, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_FPNCEnable, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_PRNUCEnable, cameraParam) && 

    //DigitalIOControl
        LEDO_hykon_param_class_member_common_equal(hykon_LineSelector, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_LineMode, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_LineStatusAll, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_LineDebouncerTime, cameraParam) && 

        LEDO_hykon_param_class_member_common_equal(hykon_LineStatus, cameraParam) && 

    //CounterAndTimerControl
        LEDO_hykon_param_class_member_common_equal(hykon_CounterSelector, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_CounterEventSource, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_CounterResetSource, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_CounterValue, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_CounterCurrentValue, cameraParam) && 

    //TransferControl
        LEDO_hykon_param_class_member_common_equal(hykon_TransferStreamSelector, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_TransferControlMode, cameraParam) && 

    //TransportLayerControl
        LEDO_hykon_param_class_member_common_equal(hykon_GevDeviceModeCharacterSet, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevSupportedOptionSelector, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevCCP, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_PayloadSize, cameraParam) && 

        LEDO_hykon_param_class_member_common_equal(hykon_GevVersionMajor, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevVersionMinor, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevInterfaceSelector, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevMACAddress, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevCurrentIPAddress, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevCurrentSubnetMask, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevCurrentDefaultGateway, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevNumberOfInterfaces, cameraParam) && 

        LEDO_hykon_param_class_member_common_equal(hykon_GevPersistentIPAddress, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevPersistentSubnetMask, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevPersistentDefaultGateway, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevLinkSpeed, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevMessageChannelCount, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevStreamChannelCount, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevHeartbeatTimeout, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevTimestampTickFrequency, cameraParam) && 

        LEDO_hykon_param_class_member_common_equal(hykon_GevTimestampValue, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevStreamChannelSelector, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevSCPInterfaceIndex, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevSCPHostPort, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevSCPDirection, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevSCPSPacketSize, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevSCPD, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevSCDA, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevSCSP, cameraParam) && 

        LEDO_hykon_param_class_member_common_equal(hykon_GevDeviceModeIsBigEndian, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevSupportedOption, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevCurrentIPConfigurationLLA, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevCurrentIPConfigurationDHCP, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevCurrentIPConfigurationPersistentIP, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevPAUSEFrameReception, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevGVCPHeartbeatDisable, cameraParam) && 

        LEDO_hykon_param_class_member_common_equal(hykon_GevSCPSFireTestPacket, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevSCPSDoNotFragment, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_GevSCPSBigEndian, cameraParam) && 

        LEDO_hykon_param_class_member_string_equal(hykon_GevFirstURL, cameraParam) && 
        LEDO_hykon_param_class_member_string_equal(hykon_GevSecondURL, cameraParam) && 

    //UserSetControl
        LEDO_hykon_param_class_member_common_equal(hykon_UserSetSelector, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_UserSetDefault, cameraParam) && 
        LEDO_hykon_param_class_member_common_equal(hykon_UserSetCurrent, cameraParam)
    );
}

int cledoCameraHykonParam::operator!=(const cledoCameraHykonParam& cameraParam)
{
    if (this == &cameraParam)
    {
        return 0;
    }

    return (
        LEDO_hykon_param_class_member_string_not_equal(chKeywordCameraName, cameraParam) ||
        LEDO_hykon_param_class_member_common_not_equal(nMajorVer, cameraParam) ||
        LEDO_hykon_param_class_member_common_not_equal(nMinorVer, cameraParam) ||
        LEDO_hykon_param_class_member_common_not_equal(nMacAddrHigh, cameraParam) ||
        LEDO_hykon_param_class_member_common_not_equal(nMacAddrLow, cameraParam) ||
        LEDO_hykon_param_class_member_common_not_equal(nTLayerType, cameraParam) ||

        LEDO_hykon_param_class_member_common_not_equal(stGigEInfo_nIpCfgOption, cameraParam) ||
        LEDO_hykon_param_class_member_common_not_equal(stGigEInfo_nIpCfgCurrent, cameraParam) ||
        LEDO_hykon_param_class_member_common_not_equal(stGigEInfo_nCurrentIp, cameraParam) ||
        LEDO_hykon_param_class_member_common_not_equal(stGigEInfo_nCurrentSubNetMask, cameraParam) ||
        LEDO_hykon_param_class_member_common_not_equal(stGigEInfo_nDefultGateWay, cameraParam) ||
        LEDO_hykon_param_class_member_common_not_equal(stGigEInfo_nNetExport, cameraParam) ||
        LEDO_hykon_param_class_member_string_not_equal(stGigEInfo_chManufacturerName, cameraParam) ||
        LEDO_hykon_param_class_member_string_not_equal(stGigEInfo_chModelName, cameraParam) ||
        LEDO_hykon_param_class_member_string_not_equal(stGigEInfo_chDeviceVersion, cameraParam) ||
        LEDO_hykon_param_class_member_string_not_equal(stGigEInfo_chManufacturerSpecificInfo, cameraParam) ||
        LEDO_hykon_param_class_member_string_not_equal(stGigEInfo_chSerialNumber, cameraParam) ||
        LEDO_hykon_param_class_member_string_not_equal(stGigEInfo_chUserDefinedName, cameraParam) ||

        LEDO_hykon_param_class_member_common_not_equal(stUsb3VInfo_CrtlInEndPoint, cameraParam) ||
        LEDO_hykon_param_class_member_common_not_equal(stUsb3VInfo_CrtlOutEndPoint, cameraParam) ||
        LEDO_hykon_param_class_member_common_not_equal(stUsb3VInfo_StreamEndPoint, cameraParam) ||
        LEDO_hykon_param_class_member_common_not_equal(stUsb3VInfo_EventEndPoint, cameraParam) ||
        LEDO_hykon_param_class_member_common_not_equal(stUsb3VInfo_idVendor, cameraParam) ||
        LEDO_hykon_param_class_member_common_not_equal(stUsb3VInfo_idProduct, cameraParam) ||
        LEDO_hykon_param_class_member_common_not_equal(stUsb3VInfo_nDeviceNumber, cameraParam) ||
        LEDO_hykon_param_class_member_string_not_equal(stUsb3VInfo_chDeviceGUID, cameraParam) ||
        LEDO_hykon_param_class_member_string_not_equal(stUsb3VInfo_chVendorName, cameraParam) ||
        LEDO_hykon_param_class_member_string_not_equal(stUsb3VInfo_chModelName, cameraParam) ||
        LEDO_hykon_param_class_member_string_not_equal(stUsb3VInfo_chFamilyName, cameraParam) ||
        LEDO_hykon_param_class_member_string_not_equal(stUsb3VInfo_chDeviceVersion, cameraParam) ||
        LEDO_hykon_param_class_member_string_not_equal(stUsb3VInfo_chManufacturerName, cameraParam) ||
        LEDO_hykon_param_class_member_string_not_equal(stUsb3VInfo_chSerialNumber, cameraParam) ||
        LEDO_hykon_param_class_member_string_not_equal(stUsb3VInfo_chUserDefinedName, cameraParam) ||
        LEDO_hykon_param_class_member_common_not_equal(stUsb3VInfo_nbcdUSB, cameraParam) ||
        LEDO_hykon_param_class_member_common_not_equal(stUsb3VInfo_nDeviceAddress, cameraParam) ||
        
        LEDO_hykon_param_class_member_common_not_equal(hDevHandle, cameraParam) ||

    /////////////////////////////////////////////////////////////////////////////////////////
    //DeviceControlHykon
        LEDO_hykon_param_class_member_common_not_equal(hykon_DeviceType, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_DeviceScanType, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_DeviceLinkHeartbeatMode, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_DeviceStreamChannelType, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_DeviceStreamChannelEndianness, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_DeviceCharacterSet, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_DeviceTemperatureSelector, cameraParam) || 

        LEDO_hykon_param_class_member_string_not_equal(hykon_DeviceVendorName, cameraParam) || 
        LEDO_hykon_param_class_member_string_not_equal(hykon_DeviceModelName, cameraParam) || 
        LEDO_hykon_param_class_member_string_not_equal(hykon_DeviceManufacturerInfo, cameraParam) || 
        LEDO_hykon_param_class_member_string_not_equal(hykon_DeviceVersion, cameraParam) || 
        LEDO_hykon_param_class_member_string_not_equal(hykon_DeviceFirmwareVersion, cameraParam) || 
        LEDO_hykon_param_class_member_string_not_equal(hykon_DeviceSerialNumber, cameraParam) || 
        LEDO_hykon_param_class_member_string_not_equal(hykon_DeviceID, cameraParam) || 
        LEDO_hykon_param_class_member_string_not_equal(hykon_DeviceUserID, cameraParam) || 

        LEDO_hykon_param_class_member_common_not_equal(hykon_DeviceUptime, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_BoardDeviceType, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_DeviceConnectionSelector, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_DeviceConnectionSpeed, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_DeviceLinkSelector, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_DeviceLinkSpeed, cameraParam) || 

        LEDO_hykon_param_class_member_common_not_equal(hykon_DeviceLinkConnectionCount, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_DeviceStreamChannelCount, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_DeviceStreamChannelSelector, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_DeviceStreamChannelLink, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_DeviceStreamChannelPacketSize, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_DeviceEventChannelCount, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_DeviceMaxThroughput, cameraParam) || 

        LEDO_hykon_param_class_member_common_not_equal(hykon_DeviceTemperature, cameraParam) || 

    //ImageFormatControl
        LEDO_hykon_param_class_member_common_not_equal(hykon_Width, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_Height, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_OffsetX, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_OffsetY, cameraParam) || 

        LEDO_hykon_param_class_member_common_not_equal(hykon_RegionSelector, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_RegionDestination, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_PixelFormat, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_PixelSize, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_TestPatternGeneratorSelector, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_TestPattern, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_BinningSelector, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_BinningHorizontal, cameraParam) || 

        LEDO_hykon_param_class_member_common_not_equal(hykon_BinningVertical, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_DecimationHorizontal, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_DecimationVertical, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_FrameSpecInfoSelector, cameraParam) || 

        LEDO_hykon_param_class_member_common_not_equal(hykon_ReverseX, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_ReverseY, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_FrameSpecInfo, cameraParam) || 

    //AcquisitionControl
        LEDO_hykon_param_class_member_common_not_equal(hykon_AcquisitionMode, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_TriggerSelector, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_TriggerMode, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_TriggerSource, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_TriggerActivation, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_ExposureMode, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_ExposureAuto, cameraParam) || 

        LEDO_hykon_param_class_member_common_not_equal(hykon_AcquisitionBurstFrameCount, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_AutoExposureTimeLowerLimit, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_AutoExposureTimeUpperLimit, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_HDRSelector, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_HDRShutter, cameraParam) || 

        LEDO_hykon_param_class_member_common_not_equal(hykon_AcquisitionFrameRateEnable, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_TriggerCacheEnable, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_HDREnable, cameraParam) || 

        LEDO_hykon_param_class_member_common_not_equal(hykon_AcquisitionFrameRate, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_ResultingFrameRate, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_TriggerDelay, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_ExposureTime, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_HDRGain, cameraParam) || 

    //AnalogControl
        LEDO_hykon_param_class_member_common_not_equal(hykon_GainAuto, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_BalanceWhiteAuto, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_BalanceRatioSelector, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GammaSelector, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_AutoFunctionAOISelector, cameraParam) || 

        LEDO_hykon_param_class_member_common_not_equal(hykon_BlackLevel, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_BalanceRatio, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_Hue, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_Saturation, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_AutoFunctionAOIWidth, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_AutoFunctionAOIHeight, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_AutoFunctionAOIOffsetX, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_AutoFunctionAOIOffsetY, cameraParam) || 

        LEDO_hykon_param_class_member_common_not_equal(hykon_Gain, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_AutoGainLowerLimit, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_AutoGainUpperLimit, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_DigitalShift, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_Gamma, cameraParam) || 

        LEDO_hykon_param_class_member_common_not_equal(hykon_DigitalShiftEnable, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_BlackLevelEnable, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GammaEnable, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_HueEnable, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_SaturationEnable, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_AutoFunctionAOIUsageIntensity, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_AutoFunctionAOIUsageWhiteBalance, cameraParam) || 

    //LUTControl
        LEDO_hykon_param_class_member_common_not_equal(hykon_LUTSelector, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_LUTIndex, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_LUTValue, cameraParam) || 

        LEDO_hykon_param_class_member_common_not_equal(hykon_LUTEnable, cameraParam) || 

    //ShadingCorrection
        LEDO_hykon_param_class_member_common_not_equal(hykon_NUCEnable, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_FPNCEnable, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_PRNUCEnable, cameraParam) || 

    //DigitalIOControl
        LEDO_hykon_param_class_member_common_not_equal(hykon_LineSelector, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_LineMode, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_LineStatusAll, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_LineDebouncerTime, cameraParam) || 

        LEDO_hykon_param_class_member_common_not_equal(hykon_LineStatus, cameraParam) || 

    //CounterAndTimerControl
        LEDO_hykon_param_class_member_common_not_equal(hykon_CounterSelector, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_CounterEventSource, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_CounterResetSource, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_CounterValue, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_CounterCurrentValue, cameraParam) || 

    //TransferControl
        LEDO_hykon_param_class_member_common_not_equal(hykon_TransferStreamSelector, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_TransferControlMode, cameraParam) || 

    //TransportLayerControl
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevDeviceModeCharacterSet, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevSupportedOptionSelector, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevCCP, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_PayloadSize, cameraParam) || 

        LEDO_hykon_param_class_member_common_not_equal(hykon_GevVersionMajor, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevVersionMinor, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevInterfaceSelector, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevMACAddress, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevCurrentIPAddress, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevCurrentSubnetMask, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevCurrentDefaultGateway, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevNumberOfInterfaces, cameraParam) || 

        LEDO_hykon_param_class_member_common_not_equal(hykon_GevPersistentIPAddress, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevPersistentSubnetMask, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevPersistentDefaultGateway, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevLinkSpeed, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevMessageChannelCount, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevStreamChannelCount, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevHeartbeatTimeout, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevTimestampTickFrequency, cameraParam) || 

        LEDO_hykon_param_class_member_common_not_equal(hykon_GevTimestampValue, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevStreamChannelSelector, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevSCPInterfaceIndex, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevSCPHostPort, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevSCPDirection, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevSCPSPacketSize, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevSCPD, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevSCDA, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevSCSP, cameraParam) || 

        LEDO_hykon_param_class_member_common_not_equal(hykon_GevDeviceModeIsBigEndian, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevSupportedOption, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevCurrentIPConfigurationLLA, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevCurrentIPConfigurationDHCP, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevCurrentIPConfigurationPersistentIP, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevPAUSEFrameReception, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevGVCPHeartbeatDisable, cameraParam) || 

        LEDO_hykon_param_class_member_common_not_equal(hykon_GevSCPSFireTestPacket, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevSCPSDoNotFragment, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_GevSCPSBigEndian, cameraParam) || 

        LEDO_hykon_param_class_member_string_not_equal(hykon_GevFirstURL, cameraParam) || 
        LEDO_hykon_param_class_member_string_not_equal(hykon_GevSecondURL, cameraParam) || 

    //UserSetControl
        LEDO_hykon_param_class_member_common_not_equal(hykon_UserSetSelector, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_UserSetDefault, cameraParam) || 
        LEDO_hykon_param_class_member_common_not_equal(hykon_UserSetCurrent, cameraParam) 
    );
}

void cledoCameraHykonParam::ShowParams()
{
    if (MV_UNKNOW_DEVICE == m_nTLayerType)
    {
        return;
    }
    
    api_log_MsgDebug("   ");
    api_log_MsgDebug("--------------------------------------------------------------------------");
        
    DumpchKeywordCameraName();
    DumpnMajorVer();
    DumpnMinorVer();
    DumpnMacAddrHigh();
    DumpnMacAddrLow();
    DumpnTLayerType();
    DumphDevHandle();
    
    if (MV_GIGE_DEVICE == m_nTLayerType)
    {
        DumpstGigEInfo_nIpCfgOption();
        DumpstGigEInfo_nIpCfgCurrent();
        DumpstGigEInfo_nCurrentIp();
        DumpstGigEInfo_nCurrentSubNetMask();
        DumpstGigEInfo_nDefultGateWay();
        DumpstGigEInfo_nNetExport();
        DumpstGigEInfo_chManufacturerName();
        DumpstGigEInfo_chModelName();
        DumpstGigEInfo_chDeviceVersion();
        DumpstGigEInfo_chManufacturerSpecificInfo();
        DumpstGigEInfo_chSerialNumber();
        DumpstGigEInfo_chUserDefinedName();
    }

    if (MV_USB_DEVICE == m_nTLayerType)
    {
        DumpstUsb3VInfo_CrtlInEndPoint();
        DumpstUsb3VInfo_CrtlOutEndPoint();
        DumpstUsb3VInfo_StreamEndPoint();
        DumpstUsb3VInfo_EventEndPoint();
        DumpstUsb3VInfo_idVendor();
        DumpstUsb3VInfo_idProduct();
        DumpstUsb3VInfo_nDeviceNumber();
        DumpstUsb3VInfo_chDeviceGUID();
        DumpstUsb3VInfo_chVendorName();
        DumpstUsb3VInfo_chModelName();
        DumpstUsb3VInfo_chFamilyName();
        DumpstUsb3VInfo_chDeviceVersion();
        DumpstUsb3VInfo_chManufacturerName();
        DumpstUsb3VInfo_chSerialNumber();
        DumpstUsb3VInfo_chUserDefinedName();
        DumpstUsb3VInfo_nbcdUSB();
        DumpstUsb3VInfo_nDeviceAddress();
    }

/////////////////////////////////////////////////////////////////////////////////////////
//DeviceControlHykon
    api_log_MsgDebug("");
    Dumphykon_DeviceType();
    Dumphykon_DeviceScanType();
    Dumphykon_DeviceLinkHeartbeatMode();
    Dumphykon_DeviceStreamChannelType();
    Dumphykon_DeviceStreamChannelEndianness();
    Dumphykon_DeviceCharacterSet();
    Dumphykon_DeviceTemperatureSelector();

    Dumphykon_DeviceVendorName();
    Dumphykon_DeviceModelName();
    Dumphykon_DeviceManufacturerInfo();
    Dumphykon_DeviceVersion();
    Dumphykon_DeviceFirmwareVersion();
    Dumphykon_DeviceSerialNumber();
    Dumphykon_DeviceID();
    Dumphykon_DeviceUserID();

    Dumphykon_DeviceUptime();
    Dumphykon_BoardDeviceType();
    Dumphykon_DeviceConnectionSelector();
    Dumphykon_DeviceConnectionSpeed();
    Dumphykon_DeviceLinkSelector();
    Dumphykon_DeviceLinkSpeed();

    Dumphykon_DeviceLinkConnectionCount();
    Dumphykon_DeviceStreamChannelCount();
    Dumphykon_DeviceStreamChannelSelector();
    Dumphykon_DeviceStreamChannelLink();
    Dumphykon_DeviceStreamChannelPacketSize();
    Dumphykon_DeviceEventChannelCount();
    Dumphykon_DeviceMaxThroughput();

    Dumphykon_DeviceTemperature();

//ImageFormatControl
    api_log_MsgDebug("");
    Dumphykon_Width();
    Dumphykon_Height();
    Dumphykon_OffsetX();
    Dumphykon_OffsetY();

    Dumphykon_RegionSelector();
    Dumphykon_RegionDestination();
    Dumphykon_PixelFormat();
    Dumphykon_PixelSize();
    Dumphykon_TestPatternGeneratorSelector();
    Dumphykon_TestPattern();
    Dumphykon_BinningSelector();
    Dumphykon_BinningHorizontal();

    Dumphykon_BinningVertical();
    Dumphykon_DecimationHorizontal();
    Dumphykon_DecimationVertical();
    Dumphykon_FrameSpecInfoSelector();

    Dumphykon_ReverseX();
    Dumphykon_ReverseY();
    Dumphykon_FrameSpecInfo();

//AcquisitionControl
    api_log_MsgDebug("");
    Dumphykon_AcquisitionMode();
    Dumphykon_TriggerSelector();
    Dumphykon_TriggerMode();
    Dumphykon_TriggerSource();
    Dumphykon_TriggerActivation();
    Dumphykon_ExposureMode();
    Dumphykon_ExposureAuto();

    Dumphykon_AcquisitionBurstFrameCount();
    Dumphykon_AutoExposureTimeLowerLimit();
    Dumphykon_AutoExposureTimeUpperLimit();
    Dumphykon_HDRSelector();
    Dumphykon_HDRShutter();

    Dumphykon_AcquisitionFrameRateEnable();
    Dumphykon_TriggerCacheEnable();
    Dumphykon_HDREnable();

    Dumphykon_AcquisitionFrameRate();
    Dumphykon_ResultingFrameRate();
    Dumphykon_TriggerDelay();
    Dumphykon_ExposureTime();
    Dumphykon_HDRGain();

//AnalogControl
    api_log_MsgDebug("");
    Dumphykon_GainAuto();
    Dumphykon_BalanceWhiteAuto();
    Dumphykon_BalanceRatioSelector();
    Dumphykon_GammaSelector();
    Dumphykon_AutoFunctionAOISelector();

    Dumphykon_BlackLevel();
    Dumphykon_BalanceRatio();
    Dumphykon_Hue();
    Dumphykon_Saturation();
    Dumphykon_AutoFunctionAOIWidth();
    Dumphykon_AutoFunctionAOIHeight();
    Dumphykon_AutoFunctionAOIOffsetX();
    Dumphykon_AutoFunctionAOIOffsetY();

    Dumphykon_Gain();
    Dumphykon_AutoGainLowerLimit();
    Dumphykon_AutoGainUpperLimit();
    Dumphykon_DigitalShift();
    Dumphykon_Gamma();

    Dumphykon_DigitalShiftEnable();
    Dumphykon_BlackLevelEnable();
    Dumphykon_GammaEnable();
    Dumphykon_HueEnable();
    Dumphykon_SaturationEnable();
    Dumphykon_AutoFunctionAOIUsageIntensity();
    Dumphykon_AutoFunctionAOIUsageWhiteBalance();

//LUTControl
    api_log_MsgDebug("");
    Dumphykon_LUTSelector();
    Dumphykon_LUTIndex();
    Dumphykon_LUTValue();

    Dumphykon_LUTEnable();

//ShadingCorrection
    Dumphykon_NUCEnable();
    Dumphykon_FPNCEnable();
    Dumphykon_PRNUCEnable();

//DigitalIOControl
    api_log_MsgDebug("");
    Dumphykon_LineSelector();
    Dumphykon_LineMode();
    Dumphykon_LineStatusAll();
    Dumphykon_LineDebouncerTime();

    Dumphykon_LineStatus();

//CounterAndTimerControl
    api_log_MsgDebug("");
    Dumphykon_CounterSelector();
    Dumphykon_CounterEventSource();
    Dumphykon_CounterResetSource();
    Dumphykon_CounterValue();
    Dumphykon_CounterCurrentValue();

//TransferControl
    api_log_MsgDebug("");
    Dumphykon_TransferStreamSelector();
    Dumphykon_TransferControlMode();

//TransportLayerControl
    api_log_MsgDebug("");
    Dumphykon_GevDeviceModeCharacterSet();
    Dumphykon_GevSupportedOptionSelector();
    Dumphykon_GevCCP();
    Dumphykon_PayloadSize();

    Dumphykon_GevVersionMajor();
    Dumphykon_GevVersionMinor();
    Dumphykon_GevInterfaceSelector();
    Dumphykon_GevMACAddress();
    Dumphykon_GevCurrentIPAddress();
    Dumphykon_GevCurrentSubnetMask();
    Dumphykon_GevCurrentDefaultGateway();
    Dumphykon_GevNumberOfInterfaces();

    Dumphykon_GevPersistentIPAddress();
    Dumphykon_GevPersistentSubnetMask();
    Dumphykon_GevPersistentDefaultGateway();
    Dumphykon_GevLinkSpeed();
    Dumphykon_GevMessageChannelCount();
    Dumphykon_GevStreamChannelCount();
    Dumphykon_GevHeartbeatTimeout();
    Dumphykon_GevTimestampTickFrequency();

    Dumphykon_GevTimestampValue();
    Dumphykon_GevStreamChannelSelector();
    Dumphykon_GevSCPInterfaceIndex();
    Dumphykon_GevSCPHostPort();
    Dumphykon_GevSCPDirection();
    Dumphykon_GevSCPSPacketSize();
    Dumphykon_GevSCPD();
    Dumphykon_GevSCDA();
    Dumphykon_GevSCSP();

    Dumphykon_GevDeviceModeIsBigEndian();
    Dumphykon_GevSupportedOption();
    Dumphykon_GevCurrentIPConfigurationLLA();
    Dumphykon_GevCurrentIPConfigurationDHCP();
    Dumphykon_GevCurrentIPConfigurationPersistentIP();
    Dumphykon_GevPAUSEFrameReception();
    Dumphykon_GevGVCPHeartbeatDisable();

    Dumphykon_GevSCPSFireTestPacket();
    Dumphykon_GevSCPSDoNotFragment();
    Dumphykon_GevSCPSBigEndian();

    Dumphykon_GevFirstURL();
    Dumphykon_GevSecondURL();
    Dumphykon_UserSetSelector();
    Dumphykon_UserSetDefault();
    Dumphykon_UserSetCurrent();
    
    return;
}


////////////////////////////////////////////////////////////////////////////////////////
cledoCamera::cledoCamera() : cledoCameraPylonParam(), cledoCameraHykonParam()
{
    m_cameraOperation = LEDO_UI_operate_camera_unknown;
    m_cameraOperateStatus = LEDO_camera_operate_status_closed;
    m_cameraKind = Camera_vendor_pylon;
    return;
}

cledoCamera::~cledoCamera()
{
    m_cameraOperation = LEDO_UI_operate_camera_unknown;
    m_cameraOperateStatus = LEDO_camera_operate_status_closed;
    m_cameraKind = Camera_vendor_pylon;
    return;
}

cledoCamera::cledoCamera(const cledoCamera& camera) : cledoCameraPylonParam(camera),
    cledoCameraHykonParam(camera)
{
    if (this == &camera)
    {
        return;
    }

    this->m_cameraOperation     = camera.m_cameraOperation;
    this->m_cameraOperateStatus = camera.m_cameraOperateStatus;
    this->m_cameraKind = camera.m_cameraKind;
    return;
}

cledoCamera& cledoCamera::operator=(const cledoCamera& camera)
{
    if (this == &camera)
    {
        return *this;
    }

    cledoCameraPylonParam::operator=(camera);
    cledoCameraHykonParam::operator=(camera);
    
    this->m_cameraOperation     = camera.m_cameraOperation;
    this->m_cameraOperateStatus = camera.m_cameraOperateStatus;
    this->m_cameraKind = camera.m_cameraKind;
    
    return *this;
}

int cledoCamera::operator==(const cledoCamera& camera)
{
    if (this == &camera)
    {
        return 1;
    }

    return (cledoCameraPylonParam::operator==(camera) &&
        cledoCameraHykonParam::operator==(camera) &&
        this->m_cameraOperation == camera.m_cameraOperation &&
        this->m_cameraOperateStatus == camera.m_cameraOperateStatus &&
        this->m_cameraKind == camera.m_cameraKind);
}

int cledoCamera::operator!=(const cledoCamera& camera)
{
    if (this != &camera)
    {
        return 1;
    }

    return (cledoCameraPylonParam::operator!=(camera) ||
        cledoCameraHykonParam::operator!=(camera) ||
        this->m_cameraOperation != camera.m_cameraOperation ||
        this->m_cameraOperateStatus != camera.m_cameraOperateStatus ||
        this->m_cameraKind != camera.m_cameraKind);
}

int cledoCamera::UpdateCameraPreferenceParams(cledoCamera& camera)
{
    LEDO_pylon_param_member_cstring_update(preferenceStorageDirectory, camera);
    LEDO_pylon_param_member_cstring_update(preferenceBitmapPrefixName, camera);
    
#ifdef LEDO_DEBUG
    cledoCameraPylonParam::ShowParams();
#endif

    api_log_MsgDebug("update camera (%s) preference paramters success", camera.GetFullName().c_str());
    return LEDO_ESUCCESS;
}

int cledoCamera::UpdateCameraDynamicParams(cledoCamera& camera)
{
    LEDO_pylon_param_member_int_update(pylonExposureTime, camera);
    LEDO_pylon_param_member_int_update(pylonGain, camera);
    LEDO_pylon_param_member_int_update(pylonWidth, camera);
    LEDO_pylon_param_member_int_update(pylonHeight, camera);
    LEDO_pylon_param_member_int_update(pylonOffsetX, camera);
    LEDO_pylon_param_member_int_update(pylonOffsetY, camera);

    LEDO_pylon_param_member_enum_update(pylonGainAuto, camera);
    LEDO_pylon_param_member_enum_update(pylonPixelFormat, camera);
    LEDO_pylon_param_member_enum_update(pylonTriggerMode, camera);
    LEDO_pylon_param_member_enum_update(pylonTriggerSource, camera);
    LEDO_pylon_param_member_enum_update(pylonTriggerSelector, camera);
    LEDO_pylon_param_member_enum_update(pylonExposureMode, camera);
    LEDO_pylon_param_member_enum_update(pylonAcquisitionStatusSelector, camera);

    LEDO_pylon_param_member_string_update(pylonDeviceVendorName, camera);
    LEDO_pylon_param_member_string_update(pylonDeviceModelName, camera);
    LEDO_pylon_param_member_string_update(pylonDeviceManufacturerInfo, camera);
    LEDO_pylon_param_member_string_update(pylonDeviceVersion, camera);
    LEDO_pylon_param_member_string_update(pylonDeviceFirmwareVersion, camera);
    LEDO_pylon_param_member_string_update(pylonDeviceUserID, camera);

    LEDO_pylon_param_member_float_update(pylonAcquisitionFrameRateAbs, camera);
    LEDO_pylon_param_member_float_update(pylonResultingFrameRateAbs, camera);

    LEDO_pylon_param_member_bool_update(pylonAcquisitionFrameRateEnable, camera);
    LEDO_pylon_param_member_bool_update(pylonGainAutoEnable, camera);
    LEDO_pylon_param_member_bool_update(pylonAcquisitionStatus, camera);

    api_log_MsgDebug("update camera (%s) pylon paramters success", camera.GetFullName().c_str());

#ifdef LEDO_DEBUG
    cledoCameraPylonParam::ShowParams();
#endif
    return LEDO_ESUCCESS;
}

int cledoCamera::UpdateCameraOperations(cledoCamera& camera)
{
    m_cameraOperation = camera.m_cameraOperation;
    m_cameraOperateStatus = camera.m_cameraOperateStatus;
    
    return LEDO_ESUCCESS;
}

void cledoCamera::ShowCamera()
{
    if (Camera_vendor_pylon == m_cameraKind)
    {
        cledoCameraPylonParam::ShowParams();
    }
    else
    {
        cledoCameraHykonParam::ShowParams();
    }
    
    api_log_MsgDebug("cameraOperation     : %d", this->m_cameraOperation);
    api_log_MsgDebug("cameraOperateStatus : 0x%x", this->m_cameraOperateStatus);
    api_log_MsgDebug("m_cameraKind        : %s", (Camera_vendor_pylon == this->m_cameraKind)? "pylon" : "hykon");
    return;
}


