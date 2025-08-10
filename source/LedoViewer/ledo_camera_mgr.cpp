#include "stdafx.h"
#include "ledo_deps.h"
#include "ledo_pylon.h"
#include "ledo_camera_mgr.h"
#include <algorithm>

cledoCameraMgr camera_mgr;

cledoCameraMgr::cledoCameraMgr()
{
    m_cameraPylonList.clear();
    m_cameraHykonList.clear();
    m_cameraList.clear();
    
    return;
}

cledoCameraMgr::~cledoCameraMgr()
{
    Pylon::PylonTerminate();
    
    api_log_MsgDebug("Destory camera manager finish");
    return;
}

int cledoCameraMgr::Init()
{
    api_log_MsgDebug("Init camera manager");
    
    Pylon::PylonInitialize();
    
    return LEDO_ESUCCESS;
}

int cledoCameraMgr::CloseCamera(std::string& camera)
{
    std::vector<cledoCamera>::iterator it;

    for (it = m_cameraList.begin(); it != m_cameraList.end(); ++it)
    {
        if (camera == it->GetFullName())
        {
            it->m_cameraOperation = (enum LEDO_UI_operate_type)LEDO_UI_operate_camera_close;
            LEDO_camera_operate_status_init(it->m_cameraOperateStatus, LEDO_UI_operate_camera_close);

            api_log_MsgDebug("close camera (%s) finish (0x%x)", camera.c_str(), it->m_cameraOperateStatus);
            return LEDO_ESUCCESS;
        }
    }
    
    return LEDO_ENEXIST;
}

int cledoCameraMgr::CameraGrabone(std::string& camera)
{
    std::vector<cledoCamera>::iterator it;

    for (it = m_cameraList.begin(); it != m_cameraList.end(); ++it)
    {
        if (camera == it->GetFullName())
        {
            it->m_cameraOperation = (enum LEDO_UI_operate_type)LEDO_UI_operate_camera_stop;
            LEDO_camera_operate_status_init(it->m_cameraOperateStatus, LEDO_UI_operate_camera_stop);

            api_log_MsgDebug("grabone camera (%s) finish (0x%x)", camera.c_str(), it->m_cameraOperateStatus);
            return LEDO_ESUCCESS;
        }
    }
    
    return LEDO_ENEXIST;
}

int cledoCameraMgr::CameraGrabbing(std::string& camera)
{
    std::vector<cledoCamera>::iterator it;

    for (it = m_cameraList.begin(); it != m_cameraList.end(); ++it)
    {
        if (camera == it->GetFullName())
        {
            it->m_cameraOperation = (enum LEDO_UI_operate_type)LEDO_UI_operate_camera_grab_mul;
            LEDO_camera_operate_status_init(it->m_cameraOperateStatus, LEDO_UI_operate_camera_grab_mul);

            api_log_MsgDebug("grabbing camera (%s) finish (0x%x)", camera.c_str(), it->m_cameraOperateStatus);
            return LEDO_ESUCCESS;
        }
    }
    
    return LEDO_ENEXIST;
}

int cledoCameraMgr::CameraGrabbingPreview(std::string& camera)
{
    std::vector<cledoCamera>::iterator it;

    for (it = m_cameraList.begin(); it != m_cameraList.end(); ++it)
    {
        if (camera == it->GetFullName())
        {
            it->m_cameraOperation = (enum LEDO_UI_operate_type)LEDO_UI_operate_camera_preview;
            LEDO_camera_operate_status_init(it->m_cameraOperateStatus, LEDO_UI_operate_camera_preview);

            api_log_MsgDebug("preview camera (%s) finish (0x%x)", camera.c_str(), it->m_cameraOperateStatus);
            return LEDO_ESUCCESS;
        }
    }

    api_log_MsgWarn("grabbing %s preview failed", camera.c_str());
    
    return LEDO_ENEXIST;
}

int cledoCameraMgr::CameraStopGrabbing(std::string& camera)
{
    std::vector<cledoCamera>::iterator it;

    for (it = m_cameraList.begin(); it != m_cameraList.end(); ++it)
    {
        if (camera == it->GetFullName())
        {
            /* 关闭相机时pylon会触发stop grabbing事件 */
            if (LEDO_camera_operate_is_status_closed(it->m_cameraOperateStatus))
            {
                api_log_MsgDebug("stop grabbing camera (%s) has been closed (0x%x)", camera.c_str(), it->m_cameraOperateStatus);
                return LEDO_ESUCCESS;
            }
            
            it->m_cameraOperation = (enum LEDO_UI_operate_type)LEDO_UI_operate_camera_stop;
            LEDO_camera_operate_status_init(it->m_cameraOperateStatus, LEDO_UI_operate_camera_stop);

            api_log_MsgDebug("stop grabbing camera (%s) finish (0x%x)", camera.c_str(), it->m_cameraOperateStatus);
            return LEDO_ESUCCESS;
        }
    }
    
    return LEDO_ENEXIST;
}

int cledoCameraMgr::CameraSetting(std::string& camera)
{
    std::vector<cledoCamera>::iterator it;

    for (it = m_cameraList.begin(); it != m_cameraList.end(); ++it)
    {
        if (camera == it->GetFullName())
        {
            it->m_cameraOperation = (enum LEDO_UI_operate_type)LEDO_UI_operate_camera_set;
            LEDO_camera_operate_status_init(it->m_cameraOperateStatus, LEDO_UI_operate_camera_set);

            api_log_MsgDebug("set camera (%s) finish (0x%x)", camera.c_str(), it->m_cameraOperateStatus);
            return LEDO_ESUCCESS;
        }
    }
    
    return LEDO_ENEXIST;
}

void cledoCameraMgr::ShowCameras()
{
    std::vector<cledoCamera>::iterator it;

    for (it = m_cameraList.begin(); it != m_cameraList.end(); ++it)
    {
        it->ShowCamera();
    }
    
    return;
}

int cledoCameraMgr::UpdateCameraDynamicParams(cledoCamera& camera)
{
    //api_log_MsgDebug("cledoCameraMgr::UpdateCameraPylonParams");
    
    for (std::vector<cledoCamera>::iterator it = m_cameraList.begin(); it != m_cameraList.end(); it++)
    {
        //api_log_MsgDebug("it->GetFullName():%s", it->GetFullName().c_str());
        
        if (it->GetFullName() == camera.GetFullName())
        {
            return it->UpdateCameraDynamicParams(camera);
        }
    }

    api_log_MsgDebug("update camera (%s) pylon paramters failed for NOT exist", camera.GetFullName().c_str());
    return LEDO_ENEXIST;
}

int cledoCameraMgr::UpdateCameraPreferenceParams(cledoCamera& camera)
{
    for (std::vector<cledoCamera>::iterator it = m_cameraList.begin(); it != m_cameraList.end(); it++)
    {
        if (it->GetFullName() == camera.GetFullName())
        {
            return it->UpdateCameraPreferenceParams(camera);
        }
    }

    api_log_MsgDebug("update camera (%s) preference paramters failed for NOT exist", camera.GetFullName().c_str());
    return LEDO_ENEXIST;
}

std::string& cledoCameraMgr::GetCameraFullNamebyFriendlyName(std::string& friendlyName)
{
    std::vector<cledoCamera>::iterator it;

    for (it = m_cameraList.begin(); it != m_cameraList.end(); ++it)
    {
        if (friendlyName == it->GetFriendlyName())
        {
            return it->GetFullName();
        }
    }

    return std::string("");
}

std::string& cledoCameraMgr::GetCameraFriendlyNamebyFullName(std::string& fullName)
{
    std::vector<cledoCamera>::iterator it;

    for (it = m_cameraList.begin(); it != m_cameraList.end(); ++it)
    {
        if (fullName == it->GetFullName())
        {
            return it->GetFriendlyName();
        }
    }

    return std::string("");
}

int cledoCameraMgr::GetCamera(std::string& cameraName, cledoCamera& camera)
{
    std::vector<cledoCamera>::iterator it;

    for (it = m_cameraList.begin(); it != m_cameraList.end(); ++it)
    {
        if (cameraName == it->GetFullName())
        {
            camera = *it;
            return LEDO_ESUCCESS;
        }
    }
    
    return LEDO_ENEXIST;
}

int cledoCameraMgr::SetCamera(std::string& cameraName, const cledoCamera& camera)
{
    std::vector<cledoCamera>::iterator it;

    for (it = m_cameraList.begin(); it != m_cameraList.end(); ++it)
    {
        if (cameraName == it->GetFullName())
        {
            *it = camera;
            return LEDO_ESUCCESS;
        }
    }
    
    return LEDO_ENEXIST;
}

int cledoCameraMgr::ScanCamerasPylon()
{
    Pylon::DeviceInfoList_t devices;
    
    try
    {
        Pylon::CTlFactory& TlFactory = Pylon::CTlFactory::GetInstance();
        TlFactory.EnumerateDevices(devices);
    }
    catch (const Pylon::GenericException& e)
    {
        api_log_MsgError("Scan camera failed: %s", e.what());
        
        devices.clear();
        return LEDO_EFAULT;
    }

    if (devices.empty())
    {
        api_log_MsgError("Scan camera finish: no devices enumerated");
        return LEDO_ESUCCESS;
    }

    int cameraCount = 0;
    std::vector<cledoCamera> cameraList;
    cameraList.clear();
   
    for (Pylon::DeviceInfoList_t::const_iterator it = devices.begin(); it != devices.end(); ++it)
    {
        const Pylon::CDeviceInfo* const pDeviceInfo = &(*it);
        cledoCamera camera;
        
        camera.SetSerialNumber                      (std::string( pDeviceInfo->GetSerialNumber().c_str()) );
        camera.SetFullName                          (std::string( pDeviceInfo->GetFullName().c_str()) );
        camera.SetFriendlyName                      (std::string( pDeviceInfo->GetFriendlyName().c_str()) );
        camera.SetVendorName                        (std::string( pDeviceInfo->GetVendorName().c_str()) );
        camera.SetDeviceFactory                     (std::string( pDeviceInfo->GetDeviceFactory().c_str()) );
        camera.SetDeviceClass                       (std::string( pDeviceInfo->GetDeviceClass().c_str()) );
        camera.SetModelName                         (std::string( pDeviceInfo->GetModelName().c_str()) );
        camera.SetDeviceVersion                     (std::string( pDeviceInfo->GetDeviceVersion().c_str()) );
        camera.SetTLType                            (std::string( pDeviceInfo->GetTLType().c_str()) );
        camera.SetInterfaceID                       (std::string( pDeviceInfo->GetInterfaceID().c_str()) );
        camera.SetUserDefinedName                   (std::string( pDeviceInfo->GetUserDefinedName().c_str()) );
        camera.SetAddress                           (std::string( pDeviceInfo->GetAddress().c_str()) );
        camera.SetIpAddress                         (std::string( pDeviceInfo->GetIpAddress().c_str()) );
        camera.SetSubnetAddress                     (std::string( pDeviceInfo->GetSubnetAddress().c_str()) );
        camera.SetDefaultGateway                    (std::string( pDeviceInfo->GetDefaultGateway().c_str()) );
        camera.SetSubnetMask                        (std::string( pDeviceInfo->GetSubnetMask().c_str()) );
        camera.SetPortNr                            (std::string( pDeviceInfo->GetPortNr().c_str()) );
        camera.SetMacAddress                        (std::string( pDeviceInfo->GetMacAddress().c_str()) );
        camera.SetInterface                         (std::string( pDeviceInfo->GetInterface().c_str()) );
        camera.SetIpConfigOptions                   (std::string( pDeviceInfo->GetIpConfigOptions().c_str()) );
        camera.SetIpConfigCurrent                   (std::string( pDeviceInfo->GetIpConfigCurrent().c_str()) );
        camera.SetDeviceGUID                        (std::string( pDeviceInfo->GetDeviceGUID().c_str()) );
        camera.SetManufacturerInfo                  (std::string( pDeviceInfo->GetManufacturerInfo().c_str()) );
        camera.SetDeviceIdx                         (std::string( pDeviceInfo->GetDeviceIdx().c_str()) );
        camera.SetProductId                         (std::string( pDeviceInfo->GetProductId().c_str()) );
        camera.SetVendorId                          (std::string( pDeviceInfo->GetVendorId().c_str()) );
        camera.SetDriverKeyName                     (std::string( pDeviceInfo->GetDriverKeyName().c_str()) );
        camera.SetUsbDriverType                     (std::string( pDeviceInfo->GetUsbDriverType().c_str()) );
        camera.SetTransferMode                      (std::string( pDeviceInfo->GetTransferMode().c_str()) );
        camera.SetInternalName                      (std::string( pDeviceInfo->GetInternalName().c_str()) );
        camera.SetBconAdapterLibraryName            (std::string( pDeviceInfo->GetBconAdapterLibraryName().c_str()) );
        camera.SetBconAdapterLibraryVersion         (std::string( pDeviceInfo->GetBconAdapterLibraryVersion().c_str()) );
        camera.SetBconAdapterLibraryApiVersion      (std::string( pDeviceInfo->GetBconAdapterLibraryApiVersion().c_str()) );
        camera.SetSupportedBconAdapterApiVersion    (std::string( pDeviceInfo->GetSupportedBconAdapterApiVersion().c_str()) );
        camera.SetPortID                            (std::string( pDeviceInfo->GetPortID().c_str()) );
        camera.SetDeviceID                          (std::string( pDeviceInfo->GetDeviceID().c_str()) );
        camera.SetInitialBaudRate                   (std::string( pDeviceInfo->GetInitialBaudRate().c_str()) );
        camera.SetDeviceXMLFileOverride             (std::string( pDeviceInfo->GetDeviceXMLFileOverride().c_str()) );
        camera.SetPortSpecificString                (std::string( pDeviceInfo->GetPortSpecificString().c_str()) );
        camera.SetDeviceSpecificString              (std::string( pDeviceInfo->GetDeviceSpecificString().c_str()) );
        camera.SetProductId                         (std::string( pDeviceInfo->GetProductId().c_str()) );
        camera.SetVendorId                          (std::string( pDeviceInfo->GetVendorId().c_str()) );
        camera.SetDriverKeyName                     (std::string( pDeviceInfo->GetDriverKeyName().c_str()) );
        camera.SetUsbDriverType                     (std::string( pDeviceInfo->GetUsbDriverType().c_str()) );
        camera.SetXMLSource                         (std::string( pDeviceInfo->GetXMLSource().c_str()) );
        camera.m_cameraKind = Camera_vendor_pylon;

        cameraList.push_back(camera);
        cameraCount++;
    }

    api_log_MsgDebug("Scan camera, cameraCount:%d", cameraCount);

    /*
    * XTODO:这段代码的效率不高,可以考虑优化下
    */
    for (std::vector<cledoCamera>::iterator itn = cameraList.begin(); itn != cameraList.end(); itn++)
    {
        /*
        * 1.notify:这里不用std::find(itn.begin(), itn.end(), *it) != itn.end()
        * 2.因为!=操作符比较所有字段
        */
        for (std::vector<cledoCamera>::iterator ito = m_cameraPylonList.begin(); ito != m_cameraPylonList.end(); ito++)
        {
            /* 更新pylon参数,避免相机未触发得不到更新 */
            if (ito->GetFullName() == itn->GetFullName())
            {
                itn->UpdateCameraDynamicParams(*ito);
                itn->UpdateCameraPreferenceParams(*ito);
                itn->UpdateCameraOperations(*ito);
                break;
            }
        }
    }

    m_cameraPylonList.clear();
    for (std::vector<cledoCamera>::iterator it = cameraList.begin(); it != cameraList.end(); it++)
    {
        m_cameraPylonList.push_back(*it);
    }
    cameraList.clear();

#ifdef LEDO_DEBUG
    for (std::vector<cledoCamera>::iterator it = m_cameraPylonList.begin(); it != m_cameraPylonList.end(); it++)
    {
        it->ShowCamera();
    }
#endif

    api_log_MsgDebug("Scan camera pylon finish, cameraCount:%d", cameraCount);
    
    return LEDO_ESUCCESS;
}

int cledoCameraMgr::ScanCamerasHykon()
{
    int status = 0;
    unsigned int j = 0;

    memset(&m_cameraHykonDevinfoList, 0, sizeof(MV_CC_DEVICE_INFO_LIST));
    status = MV_CC_EnumDevices(MV_GIGE_DEVICE | MV_USB_DEVICE, &m_cameraHykonDevinfoList);
    if (MV_OK != status)
    {
        api_log_MsgError("MV_CC_EnumDevices failed, status:%d", status);
        return LEDO_ENODEV;
    }

    api_log_MsgDebug("MV_CC_EnumDevices success, nDeviceNum:%u", m_cameraHykonDevinfoList.nDeviceNum);

    int cameraCount = 0;
    std::vector<cledoCamera> cameraList;
    cameraList.clear();
    
    for (j = 0; j < m_cameraHykonDevinfoList.nDeviceNum; j++)
    {
        MV_CC_DEVICE_INFO* pDevInfo = m_cameraHykonDevinfoList.pDeviceInfo[j];
        if (NULL == pDevInfo)
        {
            api_log_MsgWarn("MV_CC_DEVICE_INFO null, j:%u", j);
            continue;
        }

        if (MV_UNKNOW_DEVICE == pDevInfo->nTLayerType)
        {
            api_log_MsgWarn("scan MV_UNKNOW_DEVICE");
            continue;
        }
        
        cledoCamera camera;
        camera.SetnMajorVer(pDevInfo->nMajorVer);
        camera.SetnMinorVer(pDevInfo->nMinorVer);
        camera.SetnMacAddrHigh(pDevInfo->nMacAddrHigh);
        camera.SetnMacAddrLow(pDevInfo->nMacAddrLow);
        camera.SetnTLayerType(pDevInfo->nTLayerType);
        camera.SetCameraKind(Camera_vendor_hykon);
        
        /*
            MV_GIGE_DEVICE
            MV_1394_DEVICE
            MV_USB_DEVICE
            MV_CAMERALINK_DEVICE
            MV_GENTL_GIGE_DEVICE
            MV_VIR_USB_DEVICE
            MV_VIR_GIGE_DEVICE
            MV_UNKNOW_DEVICE
        */
        if (MV_GIGE_DEVICE == pDevInfo->nTLayerType)
        {
            MV_GIGE_DEVICE_INFO* devGige = &pDevInfo->SpecialInfo.stGigEInfo;

            camera.SetstGigEInfo_chManufacturerName(std::string((char*)devGige->chManufacturerName));
            camera.SetstGigEInfo_chModelName(std::string((char*)devGige->chModelName));
            camera.SetstGigEInfo_chDeviceVersion(std::string((char*)devGige->chDeviceVersion));
            camera.SetstGigEInfo_chManufacturerSpecificInfo(std::string((char*)devGige->chManufacturerSpecificInfo));
            camera.SetstGigEInfo_chSerialNumber(std::string((char*)devGige->chSerialNumber));
            camera.SetstGigEInfo_chUserDefinedName(std::string((char*)devGige->chUserDefinedName));
            camera.SetstGigEInfo_nIpCfgCurrent(devGige->nIpCfgCurrent);
            camera.SetstGigEInfo_nCurrentIp(devGige->nCurrentIp);
            camera.SetstGigEInfo_nCurrentSubNetMask(devGige->nCurrentSubNetMask);
            camera.SetstGigEInfo_nDefultGateWay(devGige->nDefultGateWay);

            if (strcmp("", (char*)devGige->chUserDefinedName))
            {
                camera.SetchKeywordCameraName(camera.GetstGigEInfo_chUserDefinedName());
            }
            else
            {
                camera.SetchKeywordCameraName(camera.GetstGigEInfo_chManufacturerName()
                    + std::string("_") + camera.GetstGigEInfo_chModelName()
                    + std::string("_") + camera.GetstGigEInfo_chSerialNumber());
            }

            char* cameraname = (char*)camera.GetchKeywordCameraName().c_str();
            if (strstr(cameraname, "Basler"))
            {
                continue;
            }
            
            camera.SetFullName(camera.GetchKeywordCameraName());
            camera.SetFriendlyName(camera.GetchKeywordCameraName());
        
            cameraList.push_back(camera);
            cameraCount++;

      #ifdef LEDO_DEBUG
            camera.ShowCamera();
       #endif
            continue;
        }

        if (MV_USB_DEVICE == pDevInfo->nTLayerType)
        {
            MV_USB3_DEVICE_INFO* devUsb = &pDevInfo->SpecialInfo.stUsb3VInfo;

            camera.SetstUsb3VInfo_chDeviceGUID(std::string((char*)devUsb->chDeviceGUID));
            camera.SetstUsb3VInfo_chVendorName(std::string((char*)devUsb->chVendorName));
            camera.SetstUsb3VInfo_chModelName(std::string((char*)devUsb->chModelName));
            camera.SetstUsb3VInfo_chFamilyName(std::string((char*)devUsb->chFamilyName));
            camera.SetstUsb3VInfo_chDeviceVersion(std::string((char*)devUsb->chDeviceVersion));
            camera.SetstUsb3VInfo_chManufacturerName(std::string((char*)devUsb->chManufacturerName));
            camera.SetstUsb3VInfo_chSerialNumber(std::string((char*)devUsb->chSerialNumber));
            camera.SetstUsb3VInfo_chUserDefinedName(std::string((char*)devUsb->chUserDefinedName));
            camera.SetstUsb3VInfo_nbcdUSB(devUsb->nbcdUSB);
            camera.SetstUsb3VInfo_nDeviceAddress(devUsb->nDeviceAddress);
            camera.SetstUsb3VInfo_nDeviceNumber(devUsb->nDeviceNumber);
            camera.SetstUsb3VInfo_idProduct(devUsb->idProduct);
            camera.SetstUsb3VInfo_idVendor(devUsb->idVendor);
            camera.SetstUsb3VInfo_EventEndPoint(devUsb->EventEndPoint);
            camera.SetstUsb3VInfo_StreamEndPoint(devUsb->StreamEndPoint);
            camera.SetstUsb3VInfo_CrtlOutEndPoint(devUsb->CrtlOutEndPoint);
            camera.SetstUsb3VInfo_CrtlInEndPoint(devUsb->CrtlInEndPoint);

            if (strcmp("", (char*)devUsb->chUserDefinedName))
            {
                camera.SetchKeywordCameraName(camera.GetstUsb3VInfo_chUserDefinedName());
            }
            else
            {
                camera.SetchKeywordCameraName(camera.GetstUsb3VInfo_chManufacturerName()
                    + std::string("_") + camera.GetstUsb3VInfo_chModelName()
                    + std::string("_") + camera.GetstUsb3VInfo_chSerialNumber());
            }
            camera.SetFullName(camera.GetchKeywordCameraName());
            camera.SetFriendlyName(camera.GetchKeywordCameraName());
            
            cameraList.push_back(camera);
            cameraCount++;

       #ifdef LEDO_DEBUG
            camera.ShowCamera();
       #endif
            
            continue;
        }
    }

    api_log_MsgDebug("Scan camera, cameraCount:%d", cameraCount);
    if (cameraCount <= 0)
    {
        api_log_MsgError("Scan camera hykon failed, cameraCount:%d", cameraCount);
        return LEDO_ENOENT;
    }

    for (std::vector<cledoCamera>::iterator itn = cameraList.begin(); itn != cameraList.end(); itn++)
    {
        for (std::vector<cledoCamera>::iterator ito = m_cameraHykonList.begin(); ito != m_cameraHykonList.end(); ito++)
        {
            if (ito->GetchKeywordCameraName() == itn->GetchKeywordCameraName())
            {
                itn->UpdateCameraDynamicParams(*ito);
                itn->UpdateCameraPreferenceParams(*ito);
                itn->UpdateCameraOperations(*ito);
                break;
            }
        }
    }

    m_cameraHykonList.clear();
    for (std::vector<cledoCamera>::iterator it = cameraList.begin(); it != cameraList.end(); it++)
    {
        m_cameraHykonList.push_back(*it);
    }
    cameraList.clear();

    api_log_MsgDebug("Scan camera hykon finish, cameraCount:%d", cameraCount);
    return LEDO_ESUCCESS;
}

int cledoCameraMgr::ScanCameras()
{
    int rescan = 3;
    int idx = 0;
    
    for (idx = 0; idx < rescan; idx++)
    {
        ScanCamerasPylon();
        if (m_cameraPylonList.size())
        {
            break;
        }

        if (idx == rescan - 1)
        {
            ::AfxMessageBox(CString("没有扫描到前置面阵相机,请检查确认后重新启动"), MB_OK);
            return LEDO_EAGAIN;
        }

        Sleep(1000);
    }

    for (idx = 0; idx < rescan; idx++)
    {
        ScanCamerasHykon();
        if (m_cameraHykonList.size())
        {
            break;
        }

        if (idx == rescan - 1)
        {
            ::AfxMessageBox(CString("没有扫描到线阵相机,请检查确认后重新启动"), MB_OK);
            return LEDO_EAGAIN;
        }

        Sleep(1000);
    }
    
    m_cameraList.clear();
    for (std::vector<cledoCamera>::iterator it = m_cameraPylonList.begin(); it != m_cameraPylonList.end(); it++)
    {
        m_cameraList.push_back(*it);
    }

    for (std::vector<cledoCamera>::iterator it = m_cameraHykonList.begin(); it != m_cameraHykonList.end(); it++)
    {
        m_cameraList.push_back(*it);
    }

#ifdef LEDO_DEBUG
    ShowCameras();
#endif
    
    AfxGetApp()->GetMainWnd()->SendMessage(LEDO_EVENT_notify_camera_refresh, (WPARAM)&m_cameraList, (LPARAM)0);
    return LEDO_ESUCCESS;
}

MV_CC_DEVICE_INFO* cledoCameraMgr::GetCameraDeviceInfo(std::string& chKeywordCameraName)
{
    uint32_t j = 0;

    for (j = 0; j < m_cameraHykonDevinfoList.nDeviceNum; j++)
    {
        MV_CC_DEVICE_INFO* pDevInfo = m_cameraHykonDevinfoList.pDeviceInfo[j];
        if (NULL == pDevInfo)
        {
            continue;
        }

        if (MV_UNKNOW_DEVICE == pDevInfo->nTLayerType)
        {
            continue;
        }
        
        cledoCamera camera;
        camera.SetnMajorVer(pDevInfo->nMajorVer);
        camera.SetnMinorVer(pDevInfo->nMinorVer);
        camera.SetnMacAddrHigh(pDevInfo->nMacAddrHigh);
        camera.SetnMacAddrLow(pDevInfo->nMacAddrLow);
        camera.SetnTLayerType(pDevInfo->nTLayerType);
        
        if (MV_GIGE_DEVICE == pDevInfo->nTLayerType)
        {
            MV_GIGE_DEVICE_INFO* devGige = &pDevInfo->SpecialInfo.stGigEInfo;

            camera.SetstGigEInfo_chManufacturerName(std::string((char*)devGige->chManufacturerName));
            camera.SetstGigEInfo_chModelName(std::string((char*)devGige->chModelName));
            camera.SetstGigEInfo_chDeviceVersion(std::string((char*)devGige->chDeviceVersion));
            camera.SetstGigEInfo_chManufacturerSpecificInfo(std::string((char*)devGige->chManufacturerSpecificInfo));
            camera.SetstGigEInfo_chSerialNumber(std::string((char*)devGige->chSerialNumber));
            camera.SetstGigEInfo_chUserDefinedName(std::string((char*)devGige->chUserDefinedName));
            camera.SetstGigEInfo_nIpCfgCurrent(devGige->nIpCfgCurrent);
            camera.SetstGigEInfo_nCurrentIp(devGige->nCurrentIp);
            camera.SetstGigEInfo_nCurrentSubNetMask(devGige->nCurrentSubNetMask);
            camera.SetstGigEInfo_nDefultGateWay(devGige->nDefultGateWay);

            if (strcmp("", (char*)devGige->chUserDefinedName))
            {
                camera.SetchKeywordCameraName(camera.GetstGigEInfo_chUserDefinedName());
            }
            else
            {
                camera.SetchKeywordCameraName(camera.GetstGigEInfo_chManufacturerName()
                    + std::string("_") + camera.GetstGigEInfo_chModelName()
                    + std::string("_") + camera.GetstGigEInfo_chSerialNumber());
            }

            goto open_dev;
        }

        if (MV_USB_DEVICE == pDevInfo->nTLayerType)
        {
            MV_USB3_DEVICE_INFO* devUsb = &pDevInfo->SpecialInfo.stUsb3VInfo;

            camera.SetstUsb3VInfo_chDeviceGUID(std::string((char*)devUsb->chDeviceGUID));
            camera.SetstUsb3VInfo_chVendorName(std::string((char*)devUsb->chVendorName));
            camera.SetstUsb3VInfo_chModelName(std::string((char*)devUsb->chModelName));
            camera.SetstUsb3VInfo_chFamilyName(std::string((char*)devUsb->chFamilyName));
            camera.SetstUsb3VInfo_chDeviceVersion(std::string((char*)devUsb->chDeviceVersion));
            camera.SetstUsb3VInfo_chManufacturerName(std::string((char*)devUsb->chManufacturerName));
            camera.SetstUsb3VInfo_chSerialNumber(std::string((char*)devUsb->chSerialNumber));
            camera.SetstUsb3VInfo_chUserDefinedName(std::string((char*)devUsb->chUserDefinedName));
            camera.SetstUsb3VInfo_nbcdUSB(devUsb->nbcdUSB);
            camera.SetstUsb3VInfo_nDeviceAddress(devUsb->nDeviceAddress);
            camera.SetstUsb3VInfo_nDeviceNumber(devUsb->nDeviceNumber);
            camera.SetstUsb3VInfo_idProduct(devUsb->idProduct);
            camera.SetstUsb3VInfo_idVendor(devUsb->idVendor);
            camera.SetstUsb3VInfo_EventEndPoint(devUsb->EventEndPoint);
            camera.SetstUsb3VInfo_StreamEndPoint(devUsb->StreamEndPoint);
            camera.SetstUsb3VInfo_CrtlOutEndPoint(devUsb->CrtlOutEndPoint);
            camera.SetstUsb3VInfo_CrtlInEndPoint(devUsb->CrtlInEndPoint);

            if (strcmp("", (char*)devUsb->chUserDefinedName))
            {
                camera.SetchKeywordCameraName(camera.GetstUsb3VInfo_chUserDefinedName());
            }
            else
            {
                camera.SetchKeywordCameraName(camera.GetstUsb3VInfo_chManufacturerName()
                    + std::string("_") + camera.GetstUsb3VInfo_chModelName()
                    + std::string("_") + camera.GetstUsb3VInfo_chSerialNumber());
            }
            
            goto open_dev;
        }

        continue;
        
    open_dev:
        if (chKeywordCameraName != camera.GetchKeywordCameraName())
        {
            continue;
        }

        api_log_MsgDebug("GetCameraHandle %s success, pDevInfo:%p", chKeywordCameraName.c_str(), pDevInfo);
        return pDevInfo;
    }

    api_log_MsgDebug("GetCameraHandle %s failed for not exist", chKeywordCameraName.c_str());
    return NULL;
}

int cledoCameraMgr::GetCameraKind(std::string& friendlyName, enum Camera_vendor* vendor)
{
    for (std::vector<cledoCamera>::iterator it = m_cameraList.begin(); it != m_cameraList.end(); it++)
    {
        if (it->GetFriendlyName() == friendlyName)
        {
            *vendor = it->GetCameraKind();

            api_log_MsgDebug("get camera kind sucess, friendlyName:%s, vendor:%d",
                friendlyName.c_str(), *vendor);
            
            return LEDO_ESUCCESS;
        }
    }

    api_log_MsgWarn("camera kind not exist, friendlyName:%s", friendlyName.c_str());
    return LEDO_ENEXIST;
}

