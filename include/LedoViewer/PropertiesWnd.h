
#pragma once

#include "ledo_deps.h"
#include "ledo_camera_mgr.h"

class CPropertiesToolBar : public CMFCToolBar
{
public:
	virtual void OnUpdateCmdUI(CFrameWnd* /*pTarget*/, BOOL bDisableIfNoHndler)
	{
		CMFCToolBar::OnUpdateCmdUI((CFrameWnd*) GetOwner(), bDisableIfNoHndler);
	}

	virtual BOOL AllowShowOnList() const { return FALSE; }
};

class CPropertiesWnd : public CDockablePane
{
// 构造
public:
	CPropertiesWnd();

	void AdjustLayout();

public:
    int UpdateCameraProperties(std::string& cameraName);
    int UpdatePropertyExposure(cledoCamera& camera);
    void SetPropertyExposure(CMFCPropertyGridProperty* prop, cledoCamera& camera);
    void SetPropertyExposureTime(CMFCPropertyGridProperty* subItem, cledoCamera& camera);
    void SetPropertyExposureMode(CMFCPropertyGridProperty* subItem, cledoCamera& camera);
    int UpdatePropertyGain(cledoCamera& camera);
    void SetPropertyGain(CMFCPropertyGridProperty* prop, cledoCamera& camera);
    int UpdatePropertySize(cledoCamera& camera);
    void SetPropertySize(CMFCPropertyGridProperty* prop, cledoCamera& camera);
    int UpdatePropertyPixelFormat(cledoCamera& camera);
    void SetPropertyPixelFormat(CMFCPropertyGridProperty* prop, cledoCamera& camera);
    int UpdatePropertyTrigger(cledoCamera& camera);
    void SetPropertyTrigger(CMFCPropertyGridProperty* prop, cledoCamera& camera);
    void SetPropertyTriggerMode(CMFCPropertyGridProperty* subItem, cledoCamera& camera);
    void SetPropertyTriggerSource(CMFCPropertyGridProperty* subItem, cledoCamera& camera);
    void SetPropertyTriggerSelector(CMFCPropertyGridProperty* subItem, cledoCamera& camera);
    int UpdatePropertyDevice(cledoCamera& camera);
    void SetPropertyDevice(CMFCPropertyGridProperty* prop, cledoCamera& camera);
    void SetPropertyDeviceName(CMFCPropertyGridProperty* subItem, cledoCamera& camera);
    void SetPropertyDeviceVendor(CMFCPropertyGridProperty* subItem, cledoCamera& camera);
    void SetPropertyDeviceModel(CMFCPropertyGridProperty* subItem, cledoCamera& camera);
    void SetPropertyDeviceManufacturer(CMFCPropertyGridProperty* subItem, cledoCamera& camera);
    void SetPropertyDeviceVersion(CMFCPropertyGridProperty* subItem, cledoCamera& camera);
    void SetPropertyDeviceFirmwareVersion(CMFCPropertyGridProperty* subItem, cledoCamera& camera);
    void SetPropertyDeviceUserID(CMFCPropertyGridProperty* subItem, cledoCamera& camera);
    int UpdatePropertyAquisition(cledoCamera& camera);
    void SetPropertyAquisitionFrameRateEnable(CMFCPropertyGridProperty* subItem, cledoCamera& camera);
    void SetPropertyAquisitionFrameRateAbs(CMFCPropertyGridProperty* subItem, cledoCamera& camera);
    void SetPropertyResultingFrameRateAbs(CMFCPropertyGridProperty* subItem, cledoCamera& camera);
    void SetPropertyAquisitionStatusSelector(CMFCPropertyGridProperty* subItem, cledoCamera& camera);
    void SetPropertyAquisitionStatus(CMFCPropertyGridProperty* subItem, cledoCamera& camera);
    void SetPropertyAquisition(CMFCPropertyGridProperty* prop, cledoCamera& camera);
    int UpdatePropertyBitmap(cledoCamera& camera);
    void SetPropertyBitmap(CMFCPropertyGridProperty* prop, cledoCamera& camera);
    void SetPropertyBitmapStorageDirectory(CMFCPropertyGridProperty* subItem, cledoCamera& camera);
    void SetPropertyBitmapPrefixName(CMFCPropertyGridProperty* subItem, cledoCamera& camera);

// 特性
public:
	void SetVSDotNetLook(BOOL bSet)
	{
		m_wndPropList.SetVSDotNetLook(bSet);
		m_wndPropList.SetGroupNameFullWidth(bSet);
	}

protected:
	CFont m_fntPropList;
	CPropertiesToolBar m_wndToolBar;
	CMFCPropertyGridCtrl m_wndPropList;

// 实现
public:
	virtual ~CPropertiesWnd();

protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnExpandAllProperties();
	afx_msg void OnUpdateExpandAllProperties(CCmdUI* pCmdUI);
	afx_msg void OnSortProperties();
	afx_msg void OnUpdateSortProperties(CCmdUI* pCmdUI);
	afx_msg void OnProperties1();
	afx_msg void OnUpdateProperties1(CCmdUI* pCmdUI);
	afx_msg void OnProperties2();
	afx_msg void OnUpdateProperties2(CCmdUI* pCmdUI);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnSettingChange(UINT uFlags, LPCTSTR lpszSection);

	DECLARE_MESSAGE_MAP()

	void InitPropList();
	void SetPropListFont();
};

