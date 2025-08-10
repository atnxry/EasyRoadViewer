#ifndef __LEDO_CAMERA_H__
#define __LEDO_CAMERA_H__

#include<iostream>
#include <string.h>
#include <string>
#include "ledo_ui_def.h"
#include "ledo_pylon_camera.h"

enum Camera_vendor
{
    Camera_vendor_pylon = 0,
    Camera_vendor_hykon = 1,
};

class cledoCameraPylonParam
{
public:
    cledoCameraPylonParam();
    ~cledoCameraPylonParam();

public:
    cledoCameraPylonParam(const cledoCameraPylonParam& cameraParam);
    cledoCameraPylonParam& operator=(const cledoCameraPylonParam& cameraParam);
    int operator==(const cledoCameraPylonParam& cameraParam);
    int operator!=(const cledoCameraPylonParam& cameraParam);

public:
    void ShowParams();
    
public:
    void SetSerialNumber                      (std::string& SerialNumber                      ){m_SerialNumber = SerialNumber;}
    void SetFullName                          (std::string& FullName                          ){m_FullName = FullName;}
    void SetFriendlyName                      (std::string& FriendlyName                      ){m_FriendlyName = FriendlyName;}
    void SetVendorName                        (std::string& VendorName                        ){m_VendorName = VendorName;}
    void SetDeviceFactory                     (std::string& DeviceFactory                     ){m_DeviceFactory = DeviceFactory;}
    void SetDeviceClass                       (std::string& DeviceClass                       ){m_DeviceClass = DeviceClass;}
    void SetModelName                         (std::string& ModelName                         ){m_ModelName = ModelName;}
    void SetDeviceVersion                     (std::string& DeviceVersion                     ){m_DeviceVersion = DeviceVersion;}
    void SetTLType                            (std::string& TLType                            ){m_TLType = TLType;}
    void SetInterfaceID                       (std::string& InterfaceID                       ){m_InterfaceID = InterfaceID;}
    void SetUserDefinedName                   (std::string& UserDefinedName                   ){m_UserDefinedName = UserDefinedName;}
    void SetAddress                           (std::string& Address                           ){m_Address = Address;}
    void SetIpAddress                         (std::string& IpAddress                         ){m_IpAddress = IpAddress;}
    void SetSubnetAddress                     (std::string& SubnetAddress                     ){m_SubnetAddress = SubnetAddress;}
    void SetDefaultGateway                    (std::string& DefaultGateway                    ){m_DefaultGateway = DefaultGateway;}
    void SetSubnetMask                        (std::string& SubnetMask                        ){m_SubnetMask = SubnetMask;}
    void SetPortNr                            (std::string& PortNr                            ){m_PortNr = PortNr;}
    void SetMacAddress                        (std::string& MacAddress                        ){m_MacAddress = MacAddress;}
    void SetInterface                         (std::string& Interface                         ){m_Interface = Interface;}
    void SetIpConfigOptions                   (std::string& IpConfigOptions                   ){m_IpConfigOptions = IpConfigOptions;}
    void SetIpConfigCurrent                   (std::string& IpConfigCurrent                   ){m_IpConfigCurrent = IpConfigCurrent;}
    void SetDeviceGUID                        (std::string& DeviceGUID                        ){m_DeviceGUID = DeviceGUID;}
    void SetManufacturerInfo                  (std::string& ManufacturerInfo                  ){m_ManufacturerInfo = ManufacturerInfo;}
    void SetDeviceIdx                         (std::string& DeviceIdx                         ){m_DeviceIdx = DeviceIdx;}
    void SetProductId                         (std::string& ProductId                         ){m_ProductId = ProductId;}
    void SetVendorId                          (std::string& VendorId                          ){m_VendorId = VendorId;}
    void SetDriverKeyName                     (std::string& DriverKeyName                     ){m_DriverKeyName = DriverKeyName;}
    void SetUsbDriverType                     (std::string& UsbDriverType                     ){m_UsbDriverType = UsbDriverType;}
    void SetTransferMode                      (std::string& TransferMode                      ){m_TransferMode = TransferMode;}
    void SetInternalName                      (std::string& InternalName                      ){m_InternalName = InternalName;}
    void SetBconAdapterLibraryName            (std::string& BconAdapterLibraryName            ){m_BconAdapterLibraryName = BconAdapterLibraryName;}
    void SetBconAdapterLibraryVersion         (std::string& BconAdapterLibraryVersion         ){m_BconAdapterLibraryVersion = BconAdapterLibraryVersion;}
    void SetBconAdapterLibraryApiVersion      (std::string& BconAdapterLibraryApiVersion      ){m_BconAdapterLibraryApiVersion = BconAdapterLibraryApiVersion;}
    void SetSupportedBconAdapterApiVersion    (std::string& SupportedBconAdapterApiVersion    ){m_SupportedBconAdapterApiVersion = SupportedBconAdapterApiVersion;}
    void SetPortID                            (std::string& PortID                            ){m_PortID = PortID;}
    void SetDeviceID                          (std::string& DeviceID                          ){m_DeviceID = DeviceID;}
    void SetInitialBaudRate                   (std::string& InitialBaudRate                   ){m_InitialBaudRate = InitialBaudRate;}
    void SetDeviceXMLFileOverride             (std::string& DeviceXMLFileOverride             ){m_DeviceXMLFileOverride = DeviceXMLFileOverride;}
    void SetPortSpecificString                (std::string& PortSpecificString                ){m_PortSpecificString = PortSpecificString;}
    void SetDeviceSpecificString              (std::string& DeviceSpecificString              ){m_DeviceSpecificString = DeviceSpecificString;}
    void SetXMLSource                         (std::string& XMLSource                         ){m_XMLSource = XMLSource;}

    std::string& GetSerialNumber                      (){return m_SerialNumber;}
    std::string& GetFullName                          (){return m_FullName;}
    std::string& GetFriendlyName                      (){return m_FriendlyName;}
    std::string& GetVendorName                        (){return m_VendorName;}
    std::string& GetDeviceFactory                     (){return m_DeviceFactory;}
    std::string& GetDeviceClass                       (){return m_DeviceClass;}
    std::string& GetModelName                         (){return m_ModelName;}
    std::string& GetDeviceVersion                     (){return m_DeviceVersion;}
    std::string& GetTLType                            (){return m_TLType;}
    std::string& GetInterfaceID                       (){return m_InterfaceID;}
    std::string& GetUserDefinedName                   (){return m_UserDefinedName;}
    std::string& GetAddress                           (){return m_Address;}
    std::string& GetIpAddress                         (){return m_IpAddress;}
    std::string& GetSubnetAddress                     (){return m_SubnetAddress;}
    std::string& GetDefaultGateway                    (){return m_DefaultGateway;}
    std::string& GetSubnetMask                        (){return m_SubnetMask;}
    std::string& GetPortNr                            (){return m_PortNr;}
    std::string& GetMacAddress                        (){return m_MacAddress;}
    std::string& GetInterface                         (){return m_Interface;}
    std::string& GetIpConfigOptions                   (){return m_IpConfigOptions;}
    std::string& GetIpConfigCurrent                   (){return m_IpConfigCurrent;}
    std::string& GetDeviceGUID                        (){return m_DeviceGUID;}
    std::string& GetManufacturerInfo                  (){return m_ManufacturerInfo;}
    std::string& GetDeviceIdx                         (){return m_DeviceIdx;}
    std::string& GetProductId                         (){return m_ProductId;}
    std::string& GetVendorId                          (){return m_VendorId;}
    std::string& GetDriverKeyName                     (){return m_DriverKeyName;}
    std::string& GetUsbDriverType                     (){return m_UsbDriverType;}
    std::string& GetTransferMode                      (){return m_TransferMode;}
    std::string& GetInternalName                      (){return m_InternalName;}
    std::string& GetBconAdapterLibraryName            (){return m_BconAdapterLibraryName;}
    std::string& GetBconAdapterLibraryVersion         (){return m_BconAdapterLibraryVersion;}
    std::string& GetBconAdapterLibraryApiVersion      (){return m_BconAdapterLibraryApiVersion;}
    std::string& GetSupportedBconAdapterApiVersion    (){return m_SupportedBconAdapterApiVersion;}
    std::string& GetPortID                            (){return m_PortID;}
    std::string& GetDeviceID                          (){return m_DeviceID;}
    std::string& GetInitialBaudRate                   (){return m_InitialBaudRate;}
    std::string& GetDeviceXMLFileOverride             (){return m_DeviceXMLFileOverride;}
    std::string& GetPortSpecificString                (){return m_PortSpecificString;}
    std::string& GetDeviceSpecificString              (){return m_DeviceSpecificString;}
    std::string& GetXMLSource                         (){return m_XMLSource;}
    
public:
    std::string m_SerialNumber                      ;
    std::string m_FullName                          ;
    std::string m_FriendlyName                      ;
    std::string m_VendorName                        ;
    std::string m_DeviceFactory                     ;
    std::string m_DeviceClass                       ;
    std::string m_ModelName                         ;
    std::string m_DeviceVersion                     ;
    std::string m_TLType                            ;
    std::string m_InterfaceID                       ;
    std::string m_UserDefinedName                   ;
    std::string m_Address                           ;
    std::string m_IpAddress                         ;
    std::string m_SubnetAddress                     ;
    std::string m_DefaultGateway                    ;
    std::string m_SubnetMask                        ;
    std::string m_PortNr                            ;
    std::string m_MacAddress                        ;
    std::string m_Interface                         ;
    std::string m_IpConfigOptions                   ;
    std::string m_IpConfigCurrent                   ;
    std::string m_DeviceGUID                        ;
    std::string m_ManufacturerInfo                  ;
    std::string m_DeviceIdx                         ;
    std::string m_ProductId                         ;
    std::string m_VendorId                          ;
    std::string m_DriverKeyName                     ;
    std::string m_UsbDriverType                     ;
    std::string m_TransferMode                      ;
    std::string m_InternalName                      ;
    std::string m_BconAdapterLibraryName            ;
    std::string m_BconAdapterLibraryVersion         ;
    std::string m_BconAdapterLibraryApiVersion      ;
    std::string m_SupportedBconAdapterApiVersion    ;
    std::string m_PortID                            ;
    std::string m_DeviceID                          ;
    std::string m_InitialBaudRate                   ;
    std::string m_DeviceXMLFileOverride             ;
    std::string m_PortSpecificString                ;
    std::string m_DeviceSpecificString              ;
    std::string m_XMLSource                         ;
    
public:
    LEDO_pylon_param_member_int_declare(pylonExposureTime)
    LEDO_pylon_param_member_int_declare(pylonGain)
    LEDO_pylon_param_member_int_declare(pylonWidth)
    LEDO_pylon_param_member_int_declare(pylonHeight)
    LEDO_pylon_param_member_int_declare(pylonOffsetX)
    LEDO_pylon_param_member_int_declare(pylonOffsetY)

    LEDO_pylon_param_member_enum_declare(pylonGainAuto)
    LEDO_pylon_param_member_enum_declare(pylonPixelFormat)
    LEDO_pylon_param_member_enum_declare(pylonTriggerMode)
    LEDO_pylon_param_member_enum_declare(pylonTriggerSource)
    LEDO_pylon_param_member_enum_declare(pylonTriggerSelector)
    LEDO_pylon_param_member_enum_declare(pylonExposureMode)
    LEDO_pylon_param_member_enum_declare(pylonAcquisitionStatusSelector)

    LEDO_pylon_param_member_string_declare(pylonDeviceVendorName)
    LEDO_pylon_param_member_string_declare(pylonDeviceModelName)
    LEDO_pylon_param_member_string_declare(pylonDeviceManufacturerInfo)
    LEDO_pylon_param_member_string_declare(pylonDeviceVersion)
    LEDO_pylon_param_member_string_declare(pylonDeviceFirmwareVersion)
    LEDO_pylon_param_member_string_declare(pylonDeviceUserID)

    LEDO_pylon_param_member_bool_declare(pylonAcquisitionFrameRateEnable)
    LEDO_pylon_param_member_bool_declare(pylonGainAutoEnable)
    LEDO_pylon_param_member_float_declare(pylonAcquisitionFrameRateAbs)
    LEDO_pylon_param_member_float_declare(pylonResultingFrameRateAbs)
    LEDO_pylon_param_member_bool_declare(pylonAcquisitionStatus)

    LEDO_pylon_param_member_cstring_declare(preferenceStorageDirectory)
    LEDO_pylon_param_member_cstring_declare(preferenceBitmapPrefixName)
};

class cledoCameraHykonParam
{
public:
    cledoCameraHykonParam();
    ~cledoCameraHykonParam();

public:
    cledoCameraHykonParam(const cledoCameraHykonParam& cameraParam);
    cledoCameraHykonParam& operator=(const cledoCameraHykonParam& cameraParam);
    int operator==(const cledoCameraHykonParam& cameraParam);
    int operator!=(const cledoCameraHykonParam& cameraParam);
    void ShowParams();
    
public:
    LEDO_hykon_param_class_member_string_declare(chKeywordCameraName);
    LEDO_hykon_param_class_member_common_declare(uint16_t, nMajorVer, "%hu");
    LEDO_hykon_param_class_member_common_declare(uint16_t, nMinorVer, "%hu");
    LEDO_hykon_param_class_member_common_declare(uint32_t, nMacAddrHigh, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, nMacAddrLow, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, nTLayerType, "%u");

    LEDO_hykon_param_class_member_common_declare(uint32_t, stGigEInfo_nIpCfgOption, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, stGigEInfo_nIpCfgCurrent, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, stGigEInfo_nCurrentIp, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, stGigEInfo_nCurrentSubNetMask, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, stGigEInfo_nDefultGateWay, "%u");
    LEDO_hykon_param_class_member_string_declare(stGigEInfo_chManufacturerName);
    LEDO_hykon_param_class_member_string_declare(stGigEInfo_chModelName);
    LEDO_hykon_param_class_member_string_declare(stGigEInfo_chDeviceVersion);
    LEDO_hykon_param_class_member_string_declare(stGigEInfo_chManufacturerSpecificInfo);
    LEDO_hykon_param_class_member_string_declare(stGigEInfo_chSerialNumber);
    LEDO_hykon_param_class_member_string_declare(stGigEInfo_chUserDefinedName);
    LEDO_hykon_param_class_member_common_declare(uint32_t, stGigEInfo_nNetExport, "%u");

    LEDO_hykon_param_class_member_common_declare(uint8_t, stUsb3VInfo_CrtlInEndPoint, "%hhu");
    LEDO_hykon_param_class_member_common_declare(uint8_t, stUsb3VInfo_CrtlOutEndPoint, "%hhu");
    LEDO_hykon_param_class_member_common_declare(uint8_t, stUsb3VInfo_StreamEndPoint, "%hhu");
    LEDO_hykon_param_class_member_common_declare(uint8_t, stUsb3VInfo_EventEndPoint, "%hhu");
    LEDO_hykon_param_class_member_common_declare(uint16_t, stUsb3VInfo_idVendor, "%hu");
    LEDO_hykon_param_class_member_common_declare(uint16_t, stUsb3VInfo_idProduct, "%hu");
    LEDO_hykon_param_class_member_common_declare(uint32_t, stUsb3VInfo_nDeviceNumber, "%u");
    LEDO_hykon_param_class_member_string_declare(stUsb3VInfo_chDeviceGUID);
    LEDO_hykon_param_class_member_string_declare(stUsb3VInfo_chVendorName);
    LEDO_hykon_param_class_member_string_declare(stUsb3VInfo_chModelName);
    LEDO_hykon_param_class_member_string_declare(stUsb3VInfo_chFamilyName);
    LEDO_hykon_param_class_member_string_declare(stUsb3VInfo_chDeviceVersion);
    LEDO_hykon_param_class_member_string_declare(stUsb3VInfo_chManufacturerName);
    LEDO_hykon_param_class_member_string_declare(stUsb3VInfo_chSerialNumber);
    LEDO_hykon_param_class_member_string_declare(stUsb3VInfo_chUserDefinedName);
    LEDO_hykon_param_class_member_common_declare(uint32_t, stUsb3VInfo_nbcdUSB, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, stUsb3VInfo_nDeviceAddress, "%u");
    
    LEDO_hykon_param_class_member_common_declare(void*, hDevHandle, "%p");

////////////////////////////////////////////////////////////////////////////////////////////////////
//DeviceControlHykon
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_DeviceType, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_DeviceScanType, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_DeviceLinkHeartbeatMode, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_DeviceStreamChannelType, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_DeviceStreamChannelEndianness, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_DeviceCharacterSet, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_DeviceTemperatureSelector, "%u");

    LEDO_hykon_param_class_member_string_declare(hykon_DeviceVendorName);
    LEDO_hykon_param_class_member_string_declare(hykon_DeviceModelName);
    LEDO_hykon_param_class_member_string_declare(hykon_DeviceManufacturerInfo);
    LEDO_hykon_param_class_member_string_declare(hykon_DeviceVersion);
    LEDO_hykon_param_class_member_string_declare(hykon_DeviceFirmwareVersion);
    LEDO_hykon_param_class_member_string_declare(hykon_DeviceSerialNumber);
    LEDO_hykon_param_class_member_string_declare(hykon_DeviceID);
    LEDO_hykon_param_class_member_string_declare(hykon_DeviceUserID);
    
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_DeviceUptime, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_BoardDeviceType, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_DeviceConnectionSelector, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_DeviceConnectionSpeed, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_DeviceLinkSelector, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_DeviceLinkSpeed, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_DeviceLinkConnectionCount, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_DeviceStreamChannelCount, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_DeviceStreamChannelSelector, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_DeviceStreamChannelLink, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_DeviceStreamChannelPacketSize, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_DeviceEventChannelCount, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_DeviceMaxThroughput, "%ld");

    LEDO_hykon_param_class_member_common_declare(float, hykon_DeviceTemperature, "%f");

//ImageFormatControl
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_Width, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_Height, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_OffsetX, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_OffsetY, "%ld");

    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_RegionSelector, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_RegionDestination, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_PixelFormat, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_PixelSize, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_TestPatternGeneratorSelector, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_TestPattern, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_BinningSelector, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_BinningHorizontal, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_BinningVertical, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_DecimationHorizontal, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_DecimationVertical, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_FrameSpecInfoSelector, "%u");

    LEDO_hykon_param_class_member_common_declare(bool, hykon_ReverseX, "%d");
    LEDO_hykon_param_class_member_common_declare(bool, hykon_ReverseY, "%d");
    LEDO_hykon_param_class_member_common_declare(bool, hykon_FrameSpecInfo, "%d");

//AcquisitionControl
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_AcquisitionMode, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_TriggerSelector, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_TriggerMode, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_TriggerSource, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_TriggerActivation, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_ExposureMode, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_ExposureAuto, "%u");

    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_AcquisitionBurstFrameCount, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_AutoExposureTimeLowerLimit, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_AutoExposureTimeUpperLimit, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_HDRSelector, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_HDRShutter, "%ld");

    LEDO_hykon_param_class_member_common_declare(bool, hykon_AcquisitionFrameRateEnable, "%d");
    LEDO_hykon_param_class_member_common_declare(bool, hykon_TriggerCacheEnable, "%d");
    LEDO_hykon_param_class_member_common_declare(bool, hykon_HDREnable, "%d");
    
    LEDO_hykon_param_class_member_common_declare(float, hykon_AcquisitionFrameRate, "%f");
    LEDO_hykon_param_class_member_common_declare(float, hykon_ResultingFrameRate, "%f");
    LEDO_hykon_param_class_member_common_declare(float, hykon_TriggerDelay, "%f");
    LEDO_hykon_param_class_member_common_declare(float, hykon_ExposureTime, "%f");
    LEDO_hykon_param_class_member_common_declare(float, hykon_HDRGain, "%f");

//AnalogControl
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_GainAuto, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_BalanceWhiteAuto, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_BalanceRatioSelector, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_GammaSelector, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_AutoFunctionAOISelector, "%u");
    
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_BlackLevel, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_BalanceRatio, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_Hue, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_Saturation, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_AutoFunctionAOIWidth, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_AutoFunctionAOIHeight, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_AutoFunctionAOIOffsetX, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_AutoFunctionAOIOffsetY, "%ld");

    LEDO_hykon_param_class_member_common_declare(float, hykon_Gain, "%f");
    LEDO_hykon_param_class_member_common_declare(float, hykon_AutoGainLowerLimit, "%f");
    LEDO_hykon_param_class_member_common_declare(float, hykon_AutoGainUpperLimit, "%f");
    LEDO_hykon_param_class_member_common_declare(float, hykon_DigitalShift, "%f");
    LEDO_hykon_param_class_member_common_declare(float, hykon_Gamma, "%f");
    
    LEDO_hykon_param_class_member_common_declare(bool, hykon_DigitalShiftEnable, "%d");
    LEDO_hykon_param_class_member_common_declare(bool, hykon_BlackLevelEnable, "%d");
    LEDO_hykon_param_class_member_common_declare(bool, hykon_GammaEnable, "%d");
    LEDO_hykon_param_class_member_common_declare(bool, hykon_HueEnable, "%d");
    LEDO_hykon_param_class_member_common_declare(bool, hykon_SaturationEnable, "%d");
    LEDO_hykon_param_class_member_common_declare(bool, hykon_AutoFunctionAOIUsageIntensity, "%d");
    LEDO_hykon_param_class_member_common_declare(bool, hykon_AutoFunctionAOIUsageWhiteBalance, "%d");

//LUTControl
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_LUTSelector, "%u");
    
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_LUTIndex, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_LUTValue, "%ld");

    LEDO_hykon_param_class_member_common_declare(bool, hykon_LUTEnable, "%d");

//ShadingCorrection
    LEDO_hykon_param_class_member_common_declare(bool, hykon_NUCEnable, "%d");
    LEDO_hykon_param_class_member_common_declare(bool, hykon_FPNCEnable, "%d");
    LEDO_hykon_param_class_member_common_declare(bool, hykon_PRNUCEnable, "%d");

//DigitalIOControl
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_LineSelector, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_LineMode, "%u");

    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_LineStatusAll, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_LineDebouncerTime, "%ld");

    LEDO_hykon_param_class_member_common_declare(bool, hykon_LineStatus, "%d");

//CounterAndTimerControl
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_CounterSelector, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_CounterEventSource, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_CounterResetSource, "%u");

    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_CounterValue, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_CounterCurrentValue, "%ld");

//TransferControl
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_TransferStreamSelector, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_TransferControlMode, "%u");

//TransportLayerControl
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_GevDeviceModeCharacterSet, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_GevSupportedOptionSelector, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_GevCCP, "%u");

    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_PayloadSize, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_GevVersionMajor, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_GevVersionMinor, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_GevInterfaceSelector, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_GevMACAddress, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_GevCurrentIPAddress, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_GevCurrentSubnetMask, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_GevCurrentDefaultGateway, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_GevNumberOfInterfaces, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_GevPersistentIPAddress, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_GevPersistentSubnetMask, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_GevPersistentDefaultGateway, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_GevLinkSpeed, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_GevMessageChannelCount, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_GevStreamChannelCount, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_GevHeartbeatTimeout, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_GevTimestampTickFrequency, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_GevTimestampValue, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_GevStreamChannelSelector, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_GevSCPInterfaceIndex, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_GevSCPHostPort, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_GevSCPDirection, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_GevSCPSPacketSize, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_GevSCPD, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_GevSCDA, "%ld");
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_GevSCSP, "%ld");

    LEDO_hykon_param_class_member_common_declare(bool, hykon_GevDeviceModeIsBigEndian, "%d");
    LEDO_hykon_param_class_member_common_declare(bool, hykon_GevSupportedOption, "%d");
    LEDO_hykon_param_class_member_common_declare(bool, hykon_GevCurrentIPConfigurationLLA, "%d");
    LEDO_hykon_param_class_member_common_declare(bool, hykon_GevCurrentIPConfigurationDHCP, "%d");
    LEDO_hykon_param_class_member_common_declare(bool, hykon_GevCurrentIPConfigurationPersistentIP, "%d");
    LEDO_hykon_param_class_member_common_declare(bool, hykon_GevPAUSEFrameReception, "%d");
    LEDO_hykon_param_class_member_common_declare(bool, hykon_GevGVCPHeartbeatDisable, "%d");
    LEDO_hykon_param_class_member_common_declare(bool, hykon_GevSCPSFireTestPacket, "%d");
    LEDO_hykon_param_class_member_common_declare(bool, hykon_GevSCPSDoNotFragment, "%d");
    LEDO_hykon_param_class_member_common_declare(bool, hykon_GevSCPSBigEndian, "%d");

    LEDO_hykon_param_class_member_string_declare(hykon_GevFirstURL);
    LEDO_hykon_param_class_member_string_declare(hykon_GevSecondURL);
    
//UserSetControl
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_UserSetSelector, "%u");
    LEDO_hykon_param_class_member_common_declare(uint32_t, hykon_UserSetDefault, "%u");
    
    LEDO_hykon_param_class_member_common_declare(int64_t, hykon_UserSetCurrent, "%ld");
};


class cledoCamera : public cledoCameraPylonParam, public cledoCameraHykonParam
{
public:
    cledoCamera();
    ~cledoCamera();

public:
    cledoCamera(const cledoCamera& camera);
    cledoCamera& operator=(const cledoCamera& camera);
    int operator==(const cledoCamera& camera);
    int operator!=(const cledoCamera& camera);
    int UpdateCameraDynamicParams(cledoCamera& camera);
    int UpdateCameraPreferenceParams(cledoCamera& camera);
    int UpdateCameraOperations(cledoCamera& camera);
    void SetCameraKind(enum Camera_vendor cameraKind){m_cameraKind = cameraKind;}
    enum Camera_vendor GetCameraKind(){return m_cameraKind;}
public:
    void ShowCamera();

public:
    enum Camera_vendor m_cameraKind;
    enum LEDO_UI_operate_type m_cameraOperation;
    int m_cameraOperateStatus;
};

#define Ledo_camera_hykon_param_name_GEVSCPD              ("GevSCPD")
#define Ledo_camera_hykon_param_name_GevSCPSPacketSize    ("GevSCPSPacketSize")
#define Ledo_camera_hykon_param_name_EncoderCounter   ("EncoderCounter")
#define Ledo_camera_hykon_param_name_EncoderCounterReset   ("EncoderCounterReset")


#endif
