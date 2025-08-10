
// LedoViewerDoc.h : CLedoViewerDoc 类的接口
//


#pragma once
#include "ledo_deps.h"
#include "ledo_pylon.h"
#include "ledo_bitmap_cache.h"
#include "ledo_config.h"

enum EUpdateHint
{
    UpdateHint_All          = 0,
    UpdateHint_Image        = 1,
    UpdateHint_Feature      = 2,
    UpdateHint_DeviceList   = 4,
    UpdateHint_Hykon        = 8,
};

class CLedoViewerDoc : public CDocument
    , Pylon::CImageEventHandler
    , Pylon::CConfigurationEventHandler
{
protected:
	CLedoViewerDoc();
	DECLARE_DYNCREATE(CLedoViewerDoc)

public:
    HANDLE m_lock;
    HANDLE m_lock_encodecounter;
    bool m_openFailed;
    void LockEncodeCounter();
    void UnlockEncodeCounter();
    int WakeupCacheThread(std::string& cameraName);
    void SleepCacheThread();
    void Lock();
    void Unlock();
    int IsHykonCaptureLineInc();
    __int64 ReadEncodeCounterHykon();
    __int64 m_int64EncodeCounter;
    void SetEncodeCounterHykon(__int64 encode_counter);
    unsigned int m_nFrameNum;
    void SetFrameNum(unsigned int nFrameNum){m_nFrameNum = nFrameNum;}
    
public:
    bool IsCameraOpen(void){return (false == m_openFailed)? true : false;}
public:
    std::string m_friendlyName;
    std::string m_fullName;
    enum Camera_vendor m_vendorKind;
    __int64 m_bitmapSavedRef;
    bool m_ready;
    void SetReady(){m_ready=true;}
    void SetUnReady(){m_ready=false;}
    bool GetReady(){return m_ready;}

public:
    int GetParamsDeviceControlHykon();
    int GetParamsImageFormatControlHykon();
    int GetParamsAcquisitionControlHykon();
    int GetParamsAnalogControlHykon();
    int GetParamsLUTControlHykon();
    int GetParamsShadingCorrectionHykon();
    int GetParamsDigitalIOControlHykon();
    int GetParamsCounterAndTimerControlHykon();
    int GetParamsTransferControlHykon();
    int GetParamsTransportLayerControlHykon();
    int GetParamsUserSetControlHykon();
    int GetParamsHykon();
    int OnHandleCameraPylonParamSetNotifyHykon(std::string& cameraName);
    int OnHandleCameraPylonParamSetNotifyPylon(std::string& cameraName);

public:
    void UpdateStorageDirectory(std::string& strStorageDirectory,
        std::string& strBitmapPrefixName);
    
public:
    cledobitmapcache* m_bitmapcache;
    std::string m_strBitmapPrefixName;
    std::string m_strStorageDirectory;
    cledocameraconfig m_configXML;
    int m_configXMLLoad;
    cledocameraconfigmgr m_configXMLmgr;
    cledoCamera m_changedCameraConfig;
    bool m_opened;
    bool m_persistantPicture;
public:
    void BuildCameraConfig(cledocameraconfig& configXML);
    void DealCameraConfig(std::string& strCameraFullName);
    int UpdateCameraPylonParamters(cledocameraconfig& cameraXML);
    int ManualChangeCameraPylonParamters(cledoCamera& camera);
    
public:
    std::string GetBitmapPrefixName()
    {
        Lock();
        std::string strBitmapPrefixName = m_strBitmapPrefixName;
        Unlock();
        return strBitmapPrefixName;
    }
    void SetBitmapPrefixName(std::string& strBitmapPrefixName)
    {
        Lock();
        m_strBitmapPrefixName = strBitmapPrefixName;
        Unlock();
    }
    std::string GetStorageDirectory()
    {
        Lock();
        std::string  strStorageDirectory = m_strStorageDirectory;
        Unlock();
        return strStorageDirectory;
    }
    void SetStorageDirectory(std::string& strStorageDirectory)
    {
        Lock();
        m_strStorageDirectory = strStorageDirectory;
        Unlock();
    }
    void SetStorageDirectoryWithDefault();
    
public:
    const Pylon::CGrabResultPtr GetGrabResultPtr() const;
    const Pylon::CPylonBitmapImage& GetBitmapImage() const;
public:
    //Pylon::CImageEventHandler
    virtual void OnImagesSkipped(Pylon::CInstantCamera& camera, size_t countOfSkippedImages);
    virtual void OnImageGrabbed(Pylon::CInstantCamera& camera, const Pylon::CGrabResultPtr& grabResult);
public:
    //Pylon::CConfigurationEventHandler
    virtual void OnAttach(Pylon::CInstantCamera& camera);
    virtual void OnAttached(Pylon::CInstantCamera& camera);
    virtual void OnDetach(Pylon::CInstantCamera& camera);
    virtual void OnDetached(Pylon::CInstantCamera& camera);
    virtual void OnDestory(Pylon::CInstantCamera& camera);
    virtual void OnDestoryed(Pylon::CInstantCamera& camera);
    virtual void OnOpen(Pylon::CInstantCamera& camera);
    virtual void OnOpened(Pylon::CInstantCamera& camera);
    virtual void OnClose(Pylon::CInstantCamera& camera);
    virtual void OnClosed(Pylon::CInstantCamera& camera);
    virtual void OnGrabStart(Pylon::CInstantCamera& camera);
    virtual void OnGrabStarted(Pylon::CInstantCamera& camera);
    virtual void OnGrabStop(Pylon::CInstantCamera& camera);
    virtual void OnGrabStoped(Pylon::CInstantCamera& camera);
    virtual void OnGrabError(Pylon::CInstantCamera& camera, const char *errorMessage);
    virtual void OnCameraDeviceRemoved(Pylon::CInstantCamera& camera);
	virtual void OnConfigurationRegistered (Pylon::CInstantCamera& camera);

    Pylon::CAcquireSingleFrameConfiguration m_singleConfiguration;
    Pylon::CAcquireContinuousConfiguration m_continousConfiguration;

public:
    mutable CCriticalSection m_MemberLock;
    uint64_t m_cntGrabbedImages;
    uint64_t m_cntSkippedImages;
    uint64_t m_cntGrabErrors;

    Pylon::CGrabResultPtr m_ptrGrabResult;
    Pylon::CPylonBitmapImage m_bitmapImage;
    Pylon::CInstantCamera m_camera;

public:
    Pylon::CIntegerParameter GetIntegerParameter(GenApi::INode* pNode) const;
    void OnNodeChanged(GenApi::INode*);
    Pylon::CFloatParameter& GetExposureTime();
    Pylon::CFloatParameter& GetGain();
    Pylon::CEnumParameter& GetTestImage();
    Pylon::CEnumParameter& GetPixelFormat();
    Pylon::CEnumParameter& GetGainAuto();

    bool m_gainAutoEnable;
    LEDO_CAMERA_HWTYPE_E m_cameraHwType;
    bool m_frameRateEnable;
    
    Pylon::CIntegerParameter m_exposureTimeGige;
    Pylon::CIntegerParameter m_gainGige;
    
    //Pylon::CIntegerParameter m_exposureTime;
    //Pylon::CIntegerParameter m_gain;
    Pylon::CFloatParameter m_exposureTime;
    Pylon::CFloatParameter m_gain;
    Pylon::CEnumParameter m_gainAuto;
    Pylon::CEnumParameter m_testImage;
    Pylon::CEnumParameter m_pixelFormat;
    Pylon::CIntegerParameter m_width;
    Pylon::CIntegerParameter m_height;
    Pylon::CIntegerParameter m_offsetX;
    Pylon::CIntegerParameter m_offsetY;
    Pylon::CIntegerParameter m_GevSCPSPacketSize;
    
    Pylon::CEnumParameter m_triggerMode;
    Pylon::CEnumParameter m_triggerSource;  
    Pylon::CEnumParameter m_triggerSelector;
    Pylon::CEnumParameter m_exposureMode;
    Pylon::CEnumParameter m_imageFileMode;

	Pylon::CBooleanParameter m_acquisitionFrameRateEnable;
	Pylon::CFloatParameter m_acquisitionFrameRateAbs;
	Pylon::CFloatParameter m_acquisitionFrameRate;
	Pylon::CFloatParameter m_resultingFrameRateAbs;
    Pylon::CEnumParameter m_acquisitionStatusSelector;
    Pylon::CBooleanParameter m_acquisitionStatus;
    
    Pylon::CStringParameter m_deviceVendorName;
    Pylon::CStringParameter m_deviceModelName;
    Pylon::CStringParameter m_deviceManufacturerInfo;
    Pylon::CStringParameter m_deviceVersion;
    Pylon::CStringParameter m_deviceFirmwareVersion;
    Pylon::CStringParameter m_deviceUserID;

    // Callback handles
    GenApi::CallbackHandleType m_hExposureTimeGige;
    GenApi::CallbackHandleType m_hGainGige;
    
    GenApi::CallbackHandleType m_hExposureTime;
    GenApi::CallbackHandleType m_hGain;
    GenApi::CallbackHandleType m_hGainAuto;
    GenApi::CallbackHandleType m_hPixelFormat;
    GenApi::CallbackHandleType m_hTestImage;

    GenApi::CallbackHandleType m_hWidth;
    GenApi::CallbackHandleType m_hHeight;
    GenApi::CallbackHandleType m_hOffsetX;
    GenApi::CallbackHandleType m_hOffsetY;
    GenApi::CallbackHandleType m_hGevSCPSPacketSize;
    
    GenApi::CallbackHandleType m_hTriggerMode;
    GenApi::CallbackHandleType m_hTriggerSource;
    GenApi::CallbackHandleType m_hTriggerSelector;
    GenApi::CallbackHandleType m_hExposureMode;
    GenApi::CallbackHandleType m_hImageFileMode;

	GenApi::CallbackHandleType m_hAcquisitionFrameRateEnable;
	GenApi::CallbackHandleType m_hAcquisitionFrameRateAbs;
	GenApi::CallbackHandleType m_hAcquisitionFrameRate;
	GenApi::CallbackHandleType m_hResultingFrameRateAbs;
    GenApi::CallbackHandleType m_hAcquisitionStatusSelector;
    GenApi::CallbackHandleType m_hAcquisitionStatus;

    GenApi::CallbackHandleType m_hDeviceVendorName;
    GenApi::CallbackHandleType m_hDeviceModelName;
    GenApi::CallbackHandleType m_hDeviceManufacturerInfo;
    GenApi::CallbackHandleType m_hDeviceVersion;
    GenApi::CallbackHandleType m_hDeviceFirmwareVersion;
    GenApi::CallbackHandleType m_hDeviceUserID;
    

public:

public:

public:
    //notify:OnOpenDocument&SetPathName MUST be reimplemented at the same time
    virtual BOOL OnOpenDocument(LPCTSTR lpszPathName);
    virtual void SetPathName(LPCTSTR lpszPathName, BOOL bAddToMRU = TRUE);
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
#ifdef SHARED_HANDLERS
	virtual void InitializeSearchContent();
	virtual void OnDrawThumbnail(CDC& dc, LPRECT lprcBounds);
#endif // SHARED_HANDLERS

public:
	virtual ~CLedoViewerDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

public:
    void StartGrabbingPreview();
    void StartGrabbing();
    void StopGrab();
    void destory();
    
protected:

protected:
	DECLARE_MESSAGE_MAP()

    afx_msg void OnFileClose();
    
    afx_msg void OnNewGrabresult();
    afx_msg void OnViewRefresh();
    afx_msg void OnGrabOne();
    afx_msg void OnStartGrabbing();
    afx_msg void OnStartGrabbingPreview();
    afx_msg void OnStopGrab();
    afx_msg void OnUpdateGrabOne(CCmdUI *pCmdUI);
    afx_msg void OnUpdateStartGrabbing(CCmdUI *pCmdUI);
    afx_msg void OnUpdateStartGrabbingPreview(CCmdUI *pCmdUI);
    afx_msg void OnUpdateStopGrab(CCmdUI *pCmdUI);

    afx_msg void OnHandleCameraPylonParamPersistantNotify();
    afx_msg void OnHandleCameraPylonParamSetNotify();
    
#ifdef SHARED_HANDLERS
	void SetSearchContent(const CString& value);
#endif // SHARED_HANDLERS

    //////////////////////////////////////////////////////////////////////////////////////////////
public:
    virtual void OnCloseDocument();
    virtual void DeleteContents();
    //////////////////////////////////////////////////////////////////////////////////////////////
    //camera hykon
public:
    cledoCamera m_cameraHykon;
    int m_cameraHykonStatus;
    cledobitmapcache* m_bitmapViewCache;

public:
    cledobitmapcache* GetBitmapViewCache(){return m_bitmapViewCache;}
    void* GetCameraHykonHandle(){return m_cameraHykon.GethDevHandle();}
    
public:
    BOOL OpenCameraHykon(std::string& cameraName);
    int CloseCameraHykon();
    int GetOptimalPacketSizeHykon(unsigned int* pOptimalPacketSize);//GIGE valid only
    int SetIntValueHykon(const char* strKey, int64_t nValue);
    int StartGrabbingHykon();
    int StopGrabbingHykon();
    
};

#define Ledo_cameradoc_bitmap_view_cache_name_postfix   ("_view")


#define LEDO_pylon_unregister_key(_key_) do{\
    if (_key_)\
    {\
        GenApi::Deregister( _key_ );\
    }\
}while(0)

#define LEDO_pylon_release_key(_key_) do{\
    _key_.Release();\
}while(0)


extern CLedoViewerDoc* pclsLedoViewerDocPylonPtr;
extern CLedoViewerDoc* pclsLedoViewerDocHykonPtr;

