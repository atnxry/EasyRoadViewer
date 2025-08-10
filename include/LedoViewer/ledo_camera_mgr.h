#ifndef __LEDO_CAMERA_MGR_H__
#define __LEDO_CAMERA_MGR_H__

#include "ledo_camera.h"
#include <vector>

class cledoCameraMgr
{
public:
    cledoCameraMgr();
    ~cledoCameraMgr();

    int Init();
    int ScanCameras();
    std::vector<cledoCamera>& GetCameraList(){return m_cameraList;}
    void ShowCameras();
    int CloseCamera(std::string& camera);
    int CameraGrabone(std::string& camera);
    int CameraGrabbing(std::string& camera);
    int CameraGrabbingPreview(std::string& camera);
    int CameraStopGrabbing(std::string& camera);
    int CameraSetting(std::string& camera);
    int UpdateCameraDynamicParams(cledoCamera& camera);
    int UpdateCameraPreferenceParams(cledoCamera& camera);

    int GetCamera(std::string& cameraName, cledoCamera& camera);
    int SetCamera(std::string& cameraName, const cledoCamera& camera);
    std::string& GetCameraFullNamebyFriendlyName(std::string& friendlyName);
    std::string& GetCameraFriendlyNamebyFullName(std::string& fullName);

public:
    int ScanCamerasPylon();
    int ScanCamerasHykon();

public:
    MV_CC_DEVICE_INFO* GetCameraDeviceInfo(std::string& chKeywordCameraName);
    int GetCameraKind(std::string& friendlyName, enum Camera_vendor* vendor);
    
public:
    MV_CC_DEVICE_INFO_LIST m_cameraHykonDevinfoList;
    std::vector<cledoCamera> m_cameraHykonList;
    std::vector<cledoCamera> m_cameraPylonList;
    std::vector<cledoCamera> m_cameraList;
};

extern cledoCameraMgr camera_mgr;

#endif
