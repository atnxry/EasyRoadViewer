
#include "stdafx.h"

#include "PropertiesWnd.h"
#include "Resource.h"
#include "MainFrm.h"
#include "LedoViewer.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

/////////////////////////////////////////////////////////////////////////////
// CResourceViewBar

CPropertiesWnd::CPropertiesWnd()
{
}

CPropertiesWnd::~CPropertiesWnd()
{
}

BEGIN_MESSAGE_MAP(CPropertiesWnd, CDockablePane)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_COMMAND(ID_EXPAND_ALL, OnExpandAllProperties)
	ON_UPDATE_COMMAND_UI(ID_EXPAND_ALL, OnUpdateExpandAllProperties)
	ON_COMMAND(ID_SORTPROPERTIES, OnSortProperties)
	ON_UPDATE_COMMAND_UI(ID_SORTPROPERTIES, OnUpdateSortProperties)
	ON_COMMAND(ID_PROPERTIES1, OnProperties1)
	ON_UPDATE_COMMAND_UI(ID_PROPERTIES1, OnUpdateProperties1)
	ON_COMMAND(ID_PROPERTIES2, OnProperties2)
	ON_UPDATE_COMMAND_UI(ID_PROPERTIES2, OnUpdateProperties2)
	ON_WM_SETFOCUS()
	ON_WM_SETTINGCHANGE()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CResourceViewBar 消息处理程序

void CPropertiesWnd::AdjustLayout()
{
	if (GetSafeHwnd() == NULL)
	{
		return;
	}

	CRect rectClient,rectCombo;
	GetClientRect(rectClient);

	int cyCmb = rectCombo.Size().cy;
	int cyTlb = m_wndToolBar.CalcFixedLayout(FALSE, TRUE).cy;

	m_wndToolBar.SetWindowPos(NULL, rectClient.left, rectClient.top + cyCmb, rectClient.Width(), cyTlb, SWP_NOACTIVATE | SWP_NOZORDER);
	m_wndPropList.SetWindowPos(NULL, rectClient.left, rectClient.top + cyCmb + cyTlb, rectClient.Width(), rectClient.Height() -(cyCmb+cyTlb), SWP_NOACTIVATE | SWP_NOZORDER);
}

int CPropertiesWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDockablePane::OnCreate(lpCreateStruct) == -1)
		return -1;

	CRect rectDummy;
	rectDummy.SetRectEmpty();

	if (!m_wndPropList.Create(WS_VISIBLE | WS_CHILD, rectDummy, this, 2))
	{
		TRACE0("未能创建属性网格\n");
		return -1;      // 未能创建
	}

	InitPropList();

	m_wndToolBar.Create(this, AFX_DEFAULT_TOOLBAR_STYLE, IDR_PROPERTIES);

#ifdef LEDO_DEBUG
	m_wndToolBar.LoadToolBar(IDR_PROPERTIES, 0, 0, TRUE /* 已锁定*/);
	m_wndToolBar.CleanUpLockedImages();
	m_wndToolBar.LoadBitmap(theApp.m_bHiColorIcons ? IDB_PROPERTIES_HC : IDR_PROPERTIES, 0, 0, TRUE /* 锁定*/);
#endif

	m_wndToolBar.SetPaneStyle(m_wndToolBar.GetPaneStyle() | CBRS_TOOLTIPS | CBRS_FLYBY);
	m_wndToolBar.SetPaneStyle(m_wndToolBar.GetPaneStyle() & ~(CBRS_GRIPPER | CBRS_SIZE_DYNAMIC | CBRS_BORDER_TOP | CBRS_BORDER_BOTTOM | CBRS_BORDER_LEFT | CBRS_BORDER_RIGHT));
	m_wndToolBar.SetOwner(this);

	// 所有命令将通过此控件路由，而不是通过主框架路由:
	m_wndToolBar.SetRouteCommandsViaFrame(FALSE);

	AdjustLayout();
	return 0;
}

void CPropertiesWnd::OnSize(UINT nType, int cx, int cy)
{
	CDockablePane::OnSize(nType, cx, cy);
	AdjustLayout();
}

void CPropertiesWnd::OnExpandAllProperties()
{
	m_wndPropList.ExpandAll();
}

void CPropertiesWnd::OnUpdateExpandAllProperties(CCmdUI* /* pCmdUI */)
{
}

void CPropertiesWnd::OnSortProperties()
{
	m_wndPropList.SetAlphabeticMode(!m_wndPropList.IsAlphabeticMode());
}

void CPropertiesWnd::OnUpdateSortProperties(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(m_wndPropList.IsAlphabeticMode());
}

void CPropertiesWnd::OnProperties1()
{
	// TODO: 在此处添加命令处理程序代码
}

void CPropertiesWnd::OnUpdateProperties1(CCmdUI* /*pCmdUI*/)
{
	// TODO: 在此处添加命令更新 UI 处理程序代码
}

void CPropertiesWnd::OnProperties2()
{
	// TODO: 在此处添加命令处理程序代码
}

void CPropertiesWnd::OnUpdateProperties2(CCmdUI* /*pCmdUI*/)
{
	// TODO: 在此处添加命令更新 UI 处理程序代码
}

void CPropertiesWnd::InitPropList()
{
	SetPropListFont();

	m_wndPropList.EnableHeaderCtrl(FALSE);
	m_wndPropList.EnableDescriptionArea();
	m_wndPropList.SetVSDotNetLook();
	m_wndPropList.MarkModifiedProperties();

	//曝光信息
    //CMFCPropertyGridProperty* pSize = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_EXPOSURE_TIPS, 0, TRUE);
	CMFCPropertyGridProperty* pSize = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_EXPOSURE_TIPS);
    
	//注意:第二个参数一定是"常数+字母l"的形式,否则,应该采用与SetPropertyExposureTime中的方法设置
    CMFCPropertyGridProperty* pProp =  new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_EXPOSURE_TIME_EXPR,
        (_variant_t)0l, LEDO_CAMERA_PROPERTY_EXPOSURE_TIME_DESC);
    pProp->EnableSpinControl(TRUE, 0, 3000000);
	pProp->AllowEdit(FALSE);
	pSize->AddSubItem(pProp);

    pProp = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_EXPOSURE_MODE_EXPR, _T("N/A"), LEDO_CAMERA_PROPERTY_EXPOSURE_MODE_DESC);
	pProp->AllowEdit(FALSE);
    pSize->AddSubItem(pProp);

    pSize->Expand(TRUE);
	m_wndPropList.AddProperty(pSize);

	//增益
    //pSize = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_GAIN_TIPS, 0, TRUE);
	pSize = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_GAIN_TIPS);
	pProp =  new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_GAIN_EXPR, (_variant_t) 0l,
        LEDO_CAMERA_PROPERTY_GAIN_DESC);
	pProp->EnableSpinControl(TRUE, 0, 300);
	pSize->AddSubItem(pProp);
    pSize->Expand(TRUE);
	m_wndPropList.AddProperty(pSize);

    CMFCPropertyGridProperty* pGroup1 = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_PIXEL_FORMAT_TIPS);
    pProp = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_PIXEL_FORMAT_EXPR, _T("N/A"),
        _T("其中之一:\
           Mono8,Mono16,BGRA8Packed,BGR8Packed,RGB8Packed,RGB16Packed,BayerGR8,BayerRG8,BayerGB8,BayerBG8"));
	pProp->AllowEdit(FALSE);
    pGroup1->AddSubItem(pProp);
    m_wndPropList.AddProperty(pGroup1);

    //尺寸
    //pSize = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_SIZE_TIPS, 0, TRUE);
	pSize = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_SIZE_TIPS);
	pProp = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_WIDTH_EXPR, (_variant_t) 0l, LEDO_CAMERA_PROPERTY_WIDTH_DESC);
	pProp->EnableSpinControl(TRUE, 1, 4096);
	pSize->AddSubItem(pProp);
	pProp = new CMFCPropertyGridProperty( LEDO_CAMERA_PROPERTY_HEIGHT_EXPR, (_variant_t) 0l, LEDO_CAMERA_PROPERTY_HEIGHT_DESC);
	pProp->EnableSpinControl(TRUE, 1, 4096);
	pSize->AddSubItem(pProp);
    pProp = new CMFCPropertyGridProperty( LEDO_CAMERA_PROPERTY_OFFSETX_EXPR, (_variant_t) 0l, LEDO_CAMERA_PROPERTY_OFFSETX_DESC);
	pProp->EnableSpinControl(TRUE, 1, 4096);
	pSize->AddSubItem(pProp);
    pProp = new CMFCPropertyGridProperty( LEDO_CAMERA_PROPERTY_OFFSETY_EXPR, (_variant_t) 0l, LEDO_CAMERA_PROPERTY_OFFSETY_DESC);
	pProp->EnableSpinControl(TRUE, 1, 4096);
	pSize->AddSubItem(pProp);
    pSize->Expand(TRUE);
	m_wndPropList.AddProperty(pSize);

	//triggerMode,TriggerSource,TriggerSelector
    pGroup1 = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_TRIGGER_TIPS);
    pProp = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_TRIGGER_MODE_EXPR, _T("N/A"), LEDO_CAMERA_PROPERTY_TRIGGER_MODE_DESC);
	pProp->AllowEdit(FALSE);
    pGroup1->AddSubItem(pProp);

	//TriggerSource
    pProp = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_TRIGGER_SOURCE_EXPR, _T("N/A"), LEDO_CAMERA_PROPERTY_TRIGGER_SOURCE_DESC);
	pProp->AllowEdit(FALSE);
    pGroup1->AddSubItem(pProp);

	//TriggerSelector
    pProp = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_TRIGGER_SELECTOR_EXPR, _T("N/A"), LEDO_CAMERA_PROPERTY_TRIGGER_SELECTOR_DESC);
	pProp->AllowEdit(FALSE);
    pGroup1->AddSubItem(pProp);
    m_wndPropList.AddProperty(pGroup1);

	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	//获取参数
	pSize = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_ACQUISITION_TIPS);
    pProp = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_ACQUISITION_FRAME_RATE_ENABLE_EXPR,
		_T("N/A"), LEDO_CAMERA_PROPERTY_ACQUISITION_FRAME_RATE_ENABLE_DESC);
	pProp->AllowEdit(FALSE);
    pSize->AddSubItem(pProp);

	pProp = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_ACQUISITION_FRAME_RATE_ABS_EXPR,
		_T("N/A"), LEDO_CAMERA_PROPERTY_ACQUISITION_FRAME_RATE_ABS_DESC);
	pProp->AllowEdit(FALSE);
    pSize->AddSubItem(pProp);

	pProp = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_ACQUISITION_RESULTING_FRAME_RATE_ABS_EXPR,
		_T("N/A"), LEDO_CAMERA_PROPERTY_ACQUISITION_RESULTING_FRAME_RATE_ABS_DESC);
	pProp->AllowEdit(FALSE);
    pSize->AddSubItem(pProp);

	pProp = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_ACQUISITION_STATUS_SELECTOR_EXPR,
		_T("N/A"), LEDO_CAMERA_PROPERTY_ACQUISITION_STATUS_SELECTOR_DESC);
	pProp->AllowEdit(FALSE);
    pSize->AddSubItem(pProp);

	pProp = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_ACQUISITION_STATUS_EXPR,
		_T("N/A"), LEDO_CAMERA_PROPERTY_ACQUISITION_STATUS_DESC);
	pProp->AllowEdit(FALSE);
    pSize->AddSubItem(pProp);

	pSize->Expand(TRUE);
	m_wndPropList.AddProperty(pSize);
	//////////////////////////////////////////////////////////////////////////////////////////////////////////

	//设备信息
	pSize = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_DEVICE_TIPS);
	pProp = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_DEVICE_NAME_EXPR,
		_T("N/A"), LEDO_CAMERA_PROPERTY_DEVICE_NAME_DESC);
	pProp->AllowEdit(FALSE);
    pSize->AddSubItem(pProp);

    pProp = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_DEVICE_VENDOR_EXPR,
		_T("N/A"), LEDO_CAMERA_PROPERTY_DEVICE_VENDOR_DESC);
	pProp->AllowEdit(FALSE);
    pSize->AddSubItem(pProp);

	pProp = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_DEVICE_MODEL_NAME_EXPR,
		_T("N/A"), LEDO_CAMERA_PROPERTY_DEVICE_MODEL_NAME_DESC);
	pProp->AllowEdit(FALSE);
    pSize->AddSubItem(pProp);

	pProp = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_DEVICE_MANUFACTURE_INFO_EXPR,
		_T("N/A"), LEDO_CAMERA_PROPERTY_DEVICE_MANUFACTURE_INFO_DESC);
	pProp->AllowEdit(FALSE);
    pSize->AddSubItem(pProp);

	pProp = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_DEVICE_VERSION_EXPR,
		_T("N/A"), LEDO_CAMERA_PROPERTY_DEVICE_VERSION_DESC);
	pProp->AllowEdit(FALSE);
    pSize->AddSubItem(pProp);

	pProp = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_DEVICE_FIRMWARE_VERSION_EXPR,
		_T("N/A"), LEDO_CAMERA_PROPERTY_DEVICE_FIRMWARE_VERSION_DESC);
	pProp->AllowEdit(FALSE);
    pSize->AddSubItem(pProp);

	pProp = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_DEVICE_USER_ID_EXPR,
		_T("N/A"), LEDO_CAMERA_PROPERTY_DEVICE_USER_ID_DESC);
	pProp->AllowEdit(FALSE);
    pSize->AddSubItem(pProp);

    pSize->Expand(TRUE);
	m_wndPropList.AddProperty(pSize);

	//图像持久化
	pSize = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_BITMAP_TIPS);
	pProp = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_BITMAP_STORAGE_DIRECTORY_EXPR,
		_T("N/A"), LEDO_CAMERA_PROPERTY_BITMAP_STORAGE_DIRECTORY_DESC);
	pProp->AllowEdit(FALSE);
    pSize->AddSubItem(pProp);

    pProp = new CMFCPropertyGridProperty(LEDO_CAMERA_PROPERTY_BITMAP_PREFIX_NAME_EXPR,
		_T("N/A"), LEDO_CAMERA_PROPERTY_BITMAP_PREFIX_NAME_DESC);
	pProp->AllowEdit(FALSE);
    pSize->AddSubItem(pProp);
	pSize->Expand(TRUE);
	m_wndPropList.AddProperty(pSize);

}

void CPropertiesWnd::OnSetFocus(CWnd* pOldWnd)
{
	CDockablePane::OnSetFocus(pOldWnd);
	m_wndPropList.SetFocus();
}

void CPropertiesWnd::OnSettingChange(UINT uFlags, LPCTSTR lpszSection)
{
	CDockablePane::OnSettingChange(uFlags, lpszSection);
	SetPropListFont();
}

void CPropertiesWnd::SetPropListFont()
{
	::DeleteObject(m_fntPropList.Detach());

	LOGFONT lf;
	afxGlobalData.fontRegular.GetLogFont(&lf);

	NONCLIENTMETRICS info;
	info.cbSize = sizeof(info);

	afxGlobalData.GetNonClientMetrics(info);

	lf.lfHeight = info.lfMenuFont.lfHeight;
	lf.lfWeight = info.lfMenuFont.lfWeight;
	lf.lfItalic = info.lfMenuFont.lfItalic;

	m_fntPropList.CreateFontIndirect(&lf);

	m_wndPropList.SetFont(&m_fntPropList);
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void CPropertiesWnd::SetPropertyExposureTime(CMFCPropertyGridProperty* subItem, cledoCamera& camera)
{
    int64_t exposureTimeMin = camera.GetpylonExposureTimeMin();
    int64_t exposureTimeMax = camera.GetpylonExposureTimeMax();
    int64_t exposureTimeCur = camera.GetpylonExposureTimeCur();

    if (Camera_vendor_hykon == camera.GetCameraKind())
    {
        exposureTimeCur = (int64_t)LEDO_Hykon_read_param(camera, ExposureTime);
        exposureTimeMax = exposureTimeCur;
        exposureTimeMin = exposureTimeCur;

        api_log_MsgDebug("hykonexposureTimeMin   : %llu", exposureTimeMin);
        api_log_MsgDebug("hykonexposureTimeMax   : %llu", exposureTimeMax);
        api_log_MsgDebug("hykonexposureTimeCur   : %llu", exposureTimeCur);
    }

#ifdef LEDO_DEBUG
    api_log_MsgDebug("exposureTimeMin   : %llu", exposureTimeMin);
    api_log_MsgDebug("exposureTimeMax   : %llu", exposureTimeMax);
    api_log_MsgDebug("exposureTimeCur   : %llu", exposureTimeCur);
#endif

    CString strSubItemName = subItem->GetName();
    _variant_t subItemValue = subItem->GetValue();

#ifdef LEDO_DEBUG
    api_log_MsgDebug("name              : %s", GetString_t(strSubItemName).c_str());
    api_log_MsgDebug("IsVisible         : %d", subItem->IsVisible());
    api_log_MsgDebug("subItemValue      : %llu", (uint64_t)subItemValue);
#endif

    const _variant_t& varExposureTimeCur = _variant_t((long)exposureTimeCur, VT_I4);
    subItem->EnableSpinControl(1, (int)exposureTimeMin, (int)exposureTimeMax);
    subItem->SetValue(varExposureTimeCur);

    return;
}

void CPropertiesWnd::SetPropertyExposureMode(CMFCPropertyGridProperty* subItem, cledoCamera& camera)
{
    CString strSubItemName = subItem->GetName();
    _variant_t subItemValue = subItem->GetValue();

#ifdef LEDO_DEBUG
    api_log_MsgDebug("name              : %s", GetString_t(strSubItemName).c_str());
    api_log_MsgDebug("IsVisible         : %d", subItem->IsVisible());
#endif

    std::vector<CString> vecExposureMode = camera.GetpylonExposureMode(); 
    int curSelectExposureModeIndex = camera.GetCurSelectpylonExposureModeIndex();
    int curExposureModeIndex = 0;

    if (Camera_vendor_hykon == camera.GetCameraKind())
    {
        vecExposureMode.clear();
        curSelectExposureModeIndex = (int)LEDO_Hykon_read_param(camera, ExposureMode);

        MVCC_ENUMENTRY entry;
        memset(&entry, 0, sizeof(MVCC_ENUMENTRY));
        entry.nValue = curSelectExposureModeIndex;
        int status = MV_CC_GetEnumEntrySymbolic(camera.GethDevHandle(), "ExposureMode", &entry);
        if (MV_OK == status)
        {
            api_log_MsgDebug("ExposureMode: %d --> %s", curSelectExposureModeIndex, entry.chSymbolic);
            vecExposureMode.push_back(CString(entry.chSymbolic));
        }
        curSelectExposureModeIndex = 0;
    }

    subItem->RemoveAllOptions();
    
    for (std::vector<CString>::iterator it = vecExposureMode.begin();
        it != vecExposureMode.end();
        ++it)
    {
        CString* exposureMode = &(*it);
    #ifdef LEDO_DEBUG
        api_log_MsgDebug("AddOption ExposureMode : %s", GetString_t(*exposureMode).c_str());
    #endif
        subItem->AddOption(*exposureMode);
        if (curExposureModeIndex == curSelectExposureModeIndex)
        {
            const _variant_t& varExposureMode = _variant_t(*exposureMode);
            subItem->SetValue(varExposureMode);
                    
        }
        curExposureModeIndex++;
    }
    if (!vecExposureMode.size())
    {
        const _variant_t& varStringNull = _variant_t(CString("N/A"));
        subItem->SetValue(varStringNull);
    }
    
    return;
}

void CPropertiesWnd::SetPropertyExposure(CMFCPropertyGridProperty* prop, cledoCamera& camera)
{
    int count = prop->GetSubItemsCount();
    int index = 0;

#ifdef LEDO_DEBUG
    api_log_MsgDebug("CPropertiesWnd::SetPropertyExposure,count:%d", count);
#endif

    for (index = 0; index < count; ++index)
    {
        CMFCPropertyGridProperty* subItem = prop->GetSubItem(index);
        CString strSubItemName = subItem->GetName();
        _variant_t subItemValue = subItem->GetValue();

#ifdef LEDO_DEBUG
        api_log_MsgDebug("index             : %d", index);
        api_log_MsgDebug("name              : %s", GetString_t(strSubItemName).c_str());
        api_log_MsgDebug("IsVisible         : %d", subItem->IsVisible());
#endif

        if (LEDO_CAMERA_PROPERTY_EXPOSURE_TIME_EXPR == strSubItemName)
        {
            SetPropertyExposureTime(subItem, camera);
            continue;
        }

        if (LEDO_CAMERA_PROPERTY_EXPOSURE_MODE_EXPR == strSubItemName)
        {
            SetPropertyExposureMode(subItem, camera);
            continue;
        }
    } 
}

int CPropertiesWnd::UpdatePropertyExposure(cledoCamera& camera)
{
    int count = m_wndPropList.GetPropertyCount();  
    CMFCPropertyGridProperty* prop = NULL;
    int index = 0;

    for (index = 0; index < count; index++)
    {
        prop = m_wndPropList.GetProperty(index);
        CString strItemName = prop->GetName();

#ifdef LEDO_DEBUG
        api_log_MsgDebug("-------------------------------------------------------------------");
        api_log_MsgDebug("index           : %d", index);
        api_log_MsgDebug("name            : %s", GetString_t(strItemName).c_str());
        api_log_MsgDebug("IsVisible       : %d", prop->IsVisible());
        api_log_MsgDebug("-------------------------------------------------------------------");
#endif

        if (strItemName == LEDO_CAMERA_PROPERTY_EXPOSURE_TIPS)
        {
            SetPropertyExposure(prop, camera); 
            break;
        }
    }

    return LEDO_ESUCCESS;
}

void CPropertiesWnd::SetPropertyGain(CMFCPropertyGridProperty* prop, cledoCamera& camera)
{
    int64_t gainMin = camera.GetpylonGainMin();
    int64_t gainMax = camera.GetpylonGainMax();
    int64_t gainCur = camera.GetpylonGainCur();
    int count = prop->GetSubItemsCount();
    int index = 0;
    CMFCPropertyGridProperty* subItem = NULL;

    if (Camera_vendor_hykon == camera.GetCameraKind())
    {
        gainCur = (int64_t)LEDO_Hykon_read_param(camera, Gain);
        gainMax = gainCur;
        gainMin = gainCur;

        api_log_MsgDebug("hykongainMin   : %llu", gainMin);
        api_log_MsgDebug("hykongainMax   : %llu", gainMax);
        api_log_MsgDebug("hykongainCur   : %llu", gainCur);
    }
    
#ifdef LEDO_DEBUG
    api_log_MsgDebug("gainMin           : %llu", gainMin);
    api_log_MsgDebug("gainMax           : %llu", gainMax);
    api_log_MsgDebug("gainCur           : %llu", gainCur);
    api_log_MsgDebug("count             : %d", count);
#endif

    for (index = 0; index < count; ++index)
    {
        subItem = prop->GetSubItem(index);
        CString strSubItemName = subItem->GetName();
        _variant_t subItemValue = subItem->GetValue();

    #ifdef LEDO_DEBUG
        api_log_MsgDebug("index             : %d", index);
        api_log_MsgDebug("name              : %s", GetString_t(strSubItemName).c_str());
        api_log_MsgDebug("IsVisible         : %d", subItem->IsVisible());
        api_log_MsgDebug("subItemValue      : %llu", (uint64_t)subItemValue);
    #endif
    
        const _variant_t& varExposureTimeCur = _variant_t((long)gainCur, VT_I4);
        subItem->EnableSpinControl(1, (int)gainMin, (int)gainMax);
        subItem->SetValue(varExposureTimeCur);

        break;
    }

    return;
}

int CPropertiesWnd::UpdatePropertyGain(cledoCamera& camera)
{
    int count = m_wndPropList.GetPropertyCount();  
    CMFCPropertyGridProperty* prop = NULL;
    int index = 0;

    for (index = 0; index < count; index++)
    {
        prop = m_wndPropList.GetProperty(index);
        CString strItemName = prop->GetName();

    #ifdef LEDO_DEBUG
        api_log_MsgDebug("-------------------------------------------------------------------");
        api_log_MsgDebug("index           : %d", index);
        api_log_MsgDebug("name            : %s", GetString_t(strItemName).c_str());
        api_log_MsgDebug("IsVisible       : %d", prop->IsVisible());
        api_log_MsgDebug("-------------------------------------------------------------------");
    #endif
    
        if (strItemName == LEDO_CAMERA_PROPERTY_GAIN_TIPS)
        {
            SetPropertyGain(prop, camera); 
            break;
        }
    }
    
    return LEDO_ESUCCESS;
}

void CPropertiesWnd::SetPropertySize(CMFCPropertyGridProperty* prop, cledoCamera& camera)
{
    int64_t valueMin = 0;
    int64_t valueMax = 0;
    int64_t valueCur = 0;
    int count = prop->GetSubItemsCount();
    int index = 0;
    CMFCPropertyGridProperty* subItem = NULL;

    for (index = 0; index < count; ++index)
    {
        subItem = prop->GetSubItem(index);
        CString strSubItemName = subItem->GetName();
        _variant_t subItemValue = subItem->GetValue();

    #ifdef LEDO_DEBUG
        api_log_MsgDebug("index             : %d", index);
        api_log_MsgDebug("name              : %s", GetString_t(strSubItemName).c_str());
        api_log_MsgDebug("IsVisible         : %d", subItem->IsVisible());
        api_log_MsgDebug("subItemValue      : %llu", (uint64_t)subItemValue);
    #endif
    
        if (strSubItemName == LEDO_CAMERA_PROPERTY_WIDTH_EXPR)
        {
            valueMin = camera.GetpylonWidthMin();
            valueMax = camera.GetpylonWidthMax();
            valueCur = camera.GetpylonWidthCur();

            if (Camera_vendor_hykon == camera.GetCameraKind())
            {
                valueCur = LEDO_Hykon_read_param(camera, Width);
                valueMin = valueCur;
                valueMax = valueCur;
            }
        }
        else if (strSubItemName == LEDO_CAMERA_PROPERTY_HEIGHT_EXPR)
        {
            valueMin = camera.GetpylonHeightMin();
            valueMax = camera.GetpylonHeightMax();
            valueCur = camera.GetpylonHeightCur();

            if (Camera_vendor_hykon == camera.GetCameraKind())
            {
                valueCur = LEDO_Hykon_read_param(camera, Height);
                valueMin = valueCur;
                valueMax = valueCur;
            }
        }
        else if (strSubItemName == LEDO_CAMERA_PROPERTY_OFFSETX_EXPR)
        {
            valueMin = camera.GetpylonOffsetXMin();
            valueMax = camera.GetpylonOffsetXMax();
            valueCur = camera.GetpylonOffsetXCur();

            if (Camera_vendor_hykon == camera.GetCameraKind())
            {
                valueCur = LEDO_Hykon_read_param(camera, OffsetX);
                valueMin = valueCur;
                valueMax = valueCur;
            }
        }
        else if (strSubItemName == LEDO_CAMERA_PROPERTY_OFFSETY_EXPR)
        {
            valueMin = camera.GetpylonOffsetYMin();
            valueMax = camera.GetpylonOffsetYMax();
            valueCur = camera.GetpylonOffsetYCur();

            if (Camera_vendor_hykon == camera.GetCameraKind())
            {
                valueCur = LEDO_Hykon_read_param(camera, OffsetY);
                valueMin = valueCur;
                valueMax = valueCur;
            }
        }
        else
        {
            api_log_MsgWarn("update SIZE, unexpected here");
            continue;
        }

    #ifdef LEDO_DEBUG
        api_log_MsgDebug("valueMin           : %llu", valueMin);
        api_log_MsgDebug("valueMax           : %llu", valueMax);
        api_log_MsgDebug("valueCur           : %llu", valueCur);
    #endif
    
        const _variant_t& varCur = _variant_t((long)valueCur, VT_I4);
        subItem->EnableSpinControl(1, (int)valueMin, (int)valueMax);
        subItem->SetValue(varCur);
    }   
    
    return;
}

int CPropertiesWnd::UpdatePropertySize(cledoCamera& camera)
{
    int count = m_wndPropList.GetPropertyCount();
    CMFCPropertyGridProperty* prop = NULL;
    int index = 0;

    for (index = 0; index < count; index++)
    {
        prop = m_wndPropList.GetProperty(index);
        CString strItemName = prop->GetName();

    #ifdef LEDO_DEBUG
        api_log_MsgDebug("-------------------------------------------------------------------");
        api_log_MsgDebug("index           : %d", index);
        api_log_MsgDebug("name            : %s", GetString_t(strItemName).c_str());
        api_log_MsgDebug("IsVisible       : %d", prop->IsVisible());
        api_log_MsgDebug("-------------------------------------------------------------------");
    #endif
    
        if (strItemName == LEDO_CAMERA_PROPERTY_SIZE_TIPS)
        {
            SetPropertySize(prop, camera); 
            break;
        }
    }

    return LEDO_ESUCCESS;
}

void CPropertiesWnd::SetPropertyPixelFormat(CMFCPropertyGridProperty* prop, cledoCamera& camera)
{
    int count = prop->GetSubItemsCount();
    int index = 0;
    std::vector<CString> vecPixelFormat = camera.GetpylonPixelFormat(); 
    int curSelectPixelFormatIndex = camera.GetCurSelectpylonPixelFormatIndex();
    int curPixelFormatIndex = 0;

    if (Camera_vendor_hykon == camera.GetCameraKind())
    {
        vecPixelFormat.clear();
        curSelectPixelFormatIndex = (int)LEDO_Hykon_read_param(camera, PixelFormat);

        MVCC_ENUMENTRY entry;
        memset(&entry, 0, sizeof(MVCC_ENUMENTRY));
        entry.nValue = curSelectPixelFormatIndex;
        int status = MV_CC_GetEnumEntrySymbolic(camera.GethDevHandle(), "PixelFormat", &entry);
        if (MV_OK == status)
        {
            api_log_MsgDebug("PixelFormat: %d --> %s", curSelectPixelFormatIndex, entry.chSymbolic);
            vecPixelFormat.push_back(CString(entry.chSymbolic));
        }
        curSelectPixelFormatIndex = 0;
    }

    for (index = 0; index < count; ++index)
    {
        CMFCPropertyGridProperty* subItem = prop->GetSubItem(index);
        CString strSubItemName = subItem->GetName();
        _variant_t subItemValue = subItem->GetValue();

    #ifdef LEDO_DEBUG
        api_log_MsgDebug("index             : %d", index);
        api_log_MsgDebug("name              : %s", GetString_t(strSubItemName).c_str());
        api_log_MsgDebug("IsVisible         : %d", subItem->IsVisible());
    #endif
    
        if (LEDO_CAMERA_PROPERTY_PIXEL_FORMAT_EXPR == strSubItemName)
        {
            subItem->RemoveAllOptions();
            for (std::vector<CString>::iterator it = vecPixelFormat.begin();
                it != vecPixelFormat.end();
                ++it)
            {
                CString* pixelFormat = &(*it);

            #ifdef LEDO_DEBUG
                api_log_MsgDebug("AddOption PixelFormat : %s", GetString_t(*pixelFormat).c_str());
            #endif
            
                subItem->AddOption(*pixelFormat);
                if (curPixelFormatIndex == curSelectPixelFormatIndex)
                {
                    const _variant_t& varPixelFormat = _variant_t(*pixelFormat);
                    subItem->SetValue(varPixelFormat);
                    
                }
                curPixelFormatIndex++;
            }
            if (!vecPixelFormat.size())
            {
                const _variant_t& varStringNull = _variant_t(CString("N/A"));
                subItem->SetValue(varStringNull);
            }

        #ifdef LEDO_DEBUG
            int optionCount = subItem->GetOptionCount();
            for (int jndex = 0; jndex < optionCount; ++jndex)
            {
                CString strOption = subItem->GetOption(jndex);
                api_log_MsgDebug("strOption            : %s", GetString_t(strOption).c_str());
            }
        #endif
            
            break;
        }
    }
    
    return;
}

int CPropertiesWnd::UpdatePropertyPixelFormat(cledoCamera& camera)
{
    int count = m_wndPropList.GetPropertyCount();  
    CMFCPropertyGridProperty* prop = NULL;
    int index = 0;

    for (index = 0; index < count; index++)
    {
        prop = m_wndPropList.GetProperty(index);
        CString strItemName = prop->GetName();

    #ifdef LEDO_DEBUG
        api_log_MsgDebug("-------------------------------------------------------------------");
        api_log_MsgDebug("index           : %d", index);
        api_log_MsgDebug("name            : %s", GetString_t(strItemName).c_str());
        api_log_MsgDebug("IsVisible       : %d", prop->IsVisible());
        api_log_MsgDebug("-------------------------------------------------------------------");
    #endif
    
        if (strItemName == LEDO_CAMERA_PROPERTY_PIXEL_FORMAT_TIPS)
        {
            SetPropertyPixelFormat(prop, camera); 
            break;
        }
    }
    
    return LEDO_ESUCCESS;
}

void CPropertiesWnd::SetPropertyTriggerMode(CMFCPropertyGridProperty* subItem, cledoCamera& camera)
{
    CString strSubItemName = subItem->GetName();
    _variant_t subItemValue = subItem->GetValue();

    std::vector<CString> vecTriggerMode = camera.GetpylonTriggerMode(); 
    int curSelectTriggerModeIndex = camera.GetCurSelectpylonTriggerModeIndex();
    int curTriggerModeIndex = 0;

    if (Camera_vendor_hykon == camera.GetCameraKind())
    {
        vecTriggerMode.clear();
        curSelectTriggerModeIndex = (int)LEDO_Hykon_read_param(camera, TriggerMode);

        MVCC_ENUMENTRY entry;
        memset(&entry, 0, sizeof(MVCC_ENUMENTRY));
        entry.nValue = curSelectTriggerModeIndex;
        int status = MV_CC_GetEnumEntrySymbolic(camera.GethDevHandle(), "TriggerMode", &entry);
        if (MV_OK == status)
        {
            api_log_MsgDebug("TriggerMode: %d --> %s", curSelectTriggerModeIndex, entry.chSymbolic);
            vecTriggerMode.push_back(CString(entry.chSymbolic));
        }
        curSelectTriggerModeIndex = 0;
    }

    subItem->RemoveAllOptions();
    for (std::vector<CString>::iterator it = vecTriggerMode.begin();
        it != vecTriggerMode.end();
        ++it)
    {
        CString* triggerMode = &(*it);

        subItem->AddOption(*triggerMode);
        if (curTriggerModeIndex == curSelectTriggerModeIndex)
        {
            const _variant_t& varTriggerMode = _variant_t(*triggerMode);
            subItem->SetValue(varTriggerMode);
                    
        }
        curTriggerModeIndex++;
    }
    if (!vecTriggerMode.size())
    {
        const _variant_t& varStringNull = _variant_t(CString("N/A"));
        subItem->SetValue(varStringNull);
    }
    
    return;
}

void CPropertiesWnd::SetPropertyTriggerSource(CMFCPropertyGridProperty* subItem, cledoCamera& camera)
{
    CString strSubItemName = subItem->GetName();
    _variant_t subItemValue = subItem->GetValue();

    std::vector<CString> vecTriggerSource = camera.GetpylonTriggerSource(); 
    int curSelectTriggerSourceIndex = camera.GetCurSelectpylonTriggerSourceIndex();
    int curTriggerSourceIndex = 0;

    if (Camera_vendor_hykon == camera.GetCameraKind())
    {
        vecTriggerSource.clear();
        curSelectTriggerSourceIndex = (int)LEDO_Hykon_read_param(camera, TriggerSource);

        MVCC_ENUMENTRY entry;
        memset(&entry, 0, sizeof(MVCC_ENUMENTRY));
        entry.nValue = curSelectTriggerSourceIndex;
        int status = MV_CC_GetEnumEntrySymbolic(camera.GethDevHandle(), "TriggerSource", &entry);
        if (MV_OK == status)
        {
            api_log_MsgDebug("TriggerSource: %d --> %s", curSelectTriggerSourceIndex, entry.chSymbolic);
            vecTriggerSource.push_back(CString(entry.chSymbolic));
        }
        curSelectTriggerSourceIndex = 0;
    }
    
    subItem->RemoveAllOptions();
    for (std::vector<CString>::iterator it = vecTriggerSource.begin();
        it != vecTriggerSource.end();
        ++it)
    {
        CString* triggerSource = &(*it);

        subItem->AddOption(*triggerSource);
        if (curTriggerSourceIndex == curSelectTriggerSourceIndex)
        {
            const _variant_t& varTriggerSource = _variant_t(*triggerSource);
            subItem->SetValue(varTriggerSource);
                    
        }
        curTriggerSourceIndex++;
    }
    if (!vecTriggerSource.size())
    {
        const _variant_t& varStringNull = _variant_t(CString("N/A"));
        subItem->SetValue(varStringNull);
    }
    
    return;
}

void CPropertiesWnd::SetPropertyTriggerSelector(CMFCPropertyGridProperty* subItem, cledoCamera& camera)
{
    CString strSubItemName = subItem->GetName();
    _variant_t subItemValue = subItem->GetValue();

    std::vector<CString> vecTriggerSelector = camera.GetpylonTriggerSelector(); 
    int curSelectTriggerSelectorIndex = camera.GetCurSelectpylonTriggerSelectorIndex();
    int curTriggerSelectorIndex = 0;

    if (Camera_vendor_hykon == camera.GetCameraKind())
    {
        vecTriggerSelector.clear();
        curSelectTriggerSelectorIndex = (int)LEDO_Hykon_read_param(camera, TriggerSelector);

        MVCC_ENUMENTRY entry;
        memset(&entry, 0, sizeof(MVCC_ENUMENTRY));
        entry.nValue = curSelectTriggerSelectorIndex;
        int status = MV_CC_GetEnumEntrySymbolic(camera.GethDevHandle(), "TriggerSelector", &entry);
        if (MV_OK == status)
        {
            api_log_MsgDebug("TriggerSelector: %d --> %s", curSelectTriggerSelectorIndex, entry.chSymbolic);
            vecTriggerSelector.push_back(CString(entry.chSymbolic));
        }
        curSelectTriggerSelectorIndex = 0;
    }
    
    subItem->RemoveAllOptions();
    for (std::vector<CString>::iterator it = vecTriggerSelector.begin();
        it != vecTriggerSelector.end();
        ++it)
    {
        CString* triggerSelector = &(*it);

        subItem->AddOption(*triggerSelector);
        if (curTriggerSelectorIndex == curSelectTriggerSelectorIndex)
        {
            const _variant_t& varTriggerSelector = _variant_t(*triggerSelector);
            subItem->SetValue(varTriggerSelector);
                    
        }
        curTriggerSelectorIndex++;
    }
    if (!vecTriggerSelector.size())
    {
        const _variant_t& varStringNull = _variant_t(CString("N/A"));
        subItem->SetValue(varStringNull);
    }
    
    return;
}

void CPropertiesWnd::SetPropertyTrigger(CMFCPropertyGridProperty* prop, cledoCamera& camera)
{
    int count = prop->GetSubItemsCount();
    int index = 0;

    for (index = 0; index < count; ++index)
    {
        CMFCPropertyGridProperty* subItem = prop->GetSubItem(index);
        CString strSubItemName = subItem->GetName();
        _variant_t subItemValue = subItem->GetValue();

    #ifdef LEDO_DEBUG
        api_log_MsgDebug("index             : %d", index);
        api_log_MsgDebug("name              : %s", GetString_t(strSubItemName).c_str());
        api_log_MsgDebug("IsVisible         : %d", subItem->IsVisible());
    #endif
    
        if (LEDO_CAMERA_PROPERTY_TRIGGER_MODE_EXPR == strSubItemName)
        {
            SetPropertyTriggerMode(subItem, camera);
            continue;
        }

        if (LEDO_CAMERA_PROPERTY_TRIGGER_SOURCE_EXPR == strSubItemName)
        {
            SetPropertyTriggerSource(subItem, camera);
            continue;
        }

        if (LEDO_CAMERA_PROPERTY_TRIGGER_SELECTOR_EXPR == strSubItemName)
        {
            SetPropertyTriggerSelector(subItem, camera);
            continue;
        }
    } 
    
    return;
}

int CPropertiesWnd::UpdatePropertyTrigger(cledoCamera& camera)
{
    int count = m_wndPropList.GetPropertyCount();  
    CMFCPropertyGridProperty* prop = NULL;
    int index = 0;

    for (index = 0; index < count; index++)
    {
        prop = m_wndPropList.GetProperty(index);
        CString strItemName = prop->GetName();

    #ifdef LEDO_DEBUG
        api_log_MsgDebug("-------------------------------------------------------------------");
        api_log_MsgDebug("index           : %d", index);
        api_log_MsgDebug("name            : %s", GetString_t(strItemName).c_str());
        api_log_MsgDebug("IsVisible       : %d", prop->IsVisible());
        api_log_MsgDebug("-------------------------------------------------------------------");
    #endif
    
        if (strItemName == LEDO_CAMERA_PROPERTY_TRIGGER_TIPS)
        {
            SetPropertyTrigger(prop, camera); 
            break;
        }
    }
    
    return LEDO_ESUCCESS;
}

void CPropertiesWnd::SetPropertyDeviceName(CMFCPropertyGridProperty* subItem, cledoCamera& camera)
{
    std::string cameraFullName = camera.GetFullName();
    CString strSubItemName = subItem->GetName();
    _variant_t subItemValue = subItem->GetValue();

    const _variant_t& varCameraFullName = _variant_t(CString(cameraFullName.c_str()));
    subItem->SetValue(varCameraFullName);
    
    return;
}

void CPropertiesWnd::SetPropertyDeviceVendor(CMFCPropertyGridProperty* subItem, cledoCamera& camera)
{
    std::string vendorName = camera.GetpylonDeviceVendorName();
    CString strSubItemName = subItem->GetName();
    _variant_t subItemValue = subItem->GetValue();

    if (Camera_vendor_hykon == camera.GetCameraKind())
    {
        vendorName = camera.Gethykon_DeviceVendorName();
    }
    
    const _variant_t& varVendorName = _variant_t(CString(vendorName.c_str()));
    subItem->SetValue(varVendorName);
    
    return;
}

void CPropertiesWnd::SetPropertyDeviceModel(CMFCPropertyGridProperty* subItem, cledoCamera& camera)
{
    std::string modelName = camera.GetpylonDeviceModelName();
    CString strSubItemName = subItem->GetName();
    _variant_t subItemValue = subItem->GetValue();

    if (Camera_vendor_hykon == camera.GetCameraKind())
    {
        modelName = camera.Gethykon_DeviceModelName();
    }
    
    const _variant_t& varModelName = _variant_t(CString(modelName.c_str()));
    subItem->SetValue(varModelName);
    
    return;
}

void CPropertiesWnd::SetPropertyDeviceManufacturer(CMFCPropertyGridProperty* subItem, cledoCamera& camera)
{
    std::string manufacturerInfo = camera.GetpylonDeviceManufacturerInfo();
    CString strSubItemName = subItem->GetName();
    _variant_t subItemValue = subItem->GetValue();

    if (Camera_vendor_hykon == camera.GetCameraKind())
    {
        manufacturerInfo = camera.Gethykon_DeviceManufacturerInfo();
    }
    
    const _variant_t& varManufacturerInfo = _variant_t(CString(manufacturerInfo.c_str()));
    subItem->SetValue(varManufacturerInfo);

    return;
}

void CPropertiesWnd::SetPropertyDeviceVersion(CMFCPropertyGridProperty* subItem, cledoCamera& camera)
{
    std::string version = camera.GetpylonDeviceVersion();
    CString strSubItemName = subItem->GetName();
    _variant_t subItemValue = subItem->GetValue();

    if (Camera_vendor_hykon == camera.GetCameraKind())
    {
        version = camera.Gethykon_DeviceVersion();
    }
    
    const _variant_t& varVersion = _variant_t(CString(version.c_str()));
    subItem->SetValue(varVersion);

    return;
}

void CPropertiesWnd::SetPropertyDeviceFirmwareVersion(CMFCPropertyGridProperty* subItem, cledoCamera& camera)
{
    std::string firmwareVersion = camera.GetpylonDeviceFirmwareVersion();
    CString strSubItemName = subItem->GetName();
    _variant_t subItemValue = subItem->GetValue();

    if (Camera_vendor_hykon == camera.GetCameraKind())
    {
        firmwareVersion = camera.Gethykon_DeviceFirmwareVersion();
    }
    
    const _variant_t& varFirmwareVersion = _variant_t(CString(firmwareVersion.c_str()));
    subItem->SetValue(varFirmwareVersion);

    return;
}

void CPropertiesWnd::SetPropertyDeviceUserID(CMFCPropertyGridProperty* subItem, cledoCamera& camera)
{
    std::string userID = camera.GetpylonDeviceUserID();
    CString strSubItemName = subItem->GetName();
    _variant_t subItemValue = subItem->GetValue();

    if (Camera_vendor_hykon == camera.GetCameraKind())
    {
        userID = camera.Gethykon_DeviceID();
    }
    
    if (userID == std::string(""))
    {
        userID = std::string("N/A");
    }
    
    const _variant_t& varUserID = _variant_t(CString(userID.c_str()));
    subItem->SetValue(varUserID);

    return;
}

void CPropertiesWnd::SetPropertyDevice(CMFCPropertyGridProperty* prop, cledoCamera& camera)
{
    int count = prop->GetSubItemsCount();
    int index = 0;

    for (index = 0; index < count; ++index)
    {
        CMFCPropertyGridProperty* subItem = prop->GetSubItem(index);
        CString strSubItemName = subItem->GetName();
        _variant_t subItemValue = subItem->GetValue();

    #ifdef LEDO_DEBUG
        api_log_MsgDebug("index             : %d", index);
        api_log_MsgDebug("name              : %s", GetString_t(strSubItemName).c_str());
        api_log_MsgDebug("IsVisible         : %d", subItem->IsVisible());
    #endif
    
        if (LEDO_CAMERA_PROPERTY_DEVICE_NAME_EXPR == strSubItemName)
        {
            SetPropertyDeviceName(subItem, camera);
            continue;
        }

        if (LEDO_CAMERA_PROPERTY_DEVICE_VENDOR_EXPR == strSubItemName)
        {
            SetPropertyDeviceVendor(subItem, camera);
            continue;
        }

        if (LEDO_CAMERA_PROPERTY_DEVICE_MODEL_NAME_EXPR == strSubItemName)
        {
            SetPropertyDeviceModel(subItem, camera);
            continue;
        }

        if (LEDO_CAMERA_PROPERTY_DEVICE_MANUFACTURE_INFO_EXPR == strSubItemName)
        {
            SetPropertyDeviceManufacturer(subItem, camera);
            continue;
        }

        if (LEDO_CAMERA_PROPERTY_DEVICE_VERSION_EXPR == strSubItemName)
        {
            SetPropertyDeviceVersion(subItem, camera);
            continue;
        }

        if (LEDO_CAMERA_PROPERTY_DEVICE_FIRMWARE_VERSION_EXPR == strSubItemName)
        {
            SetPropertyDeviceFirmwareVersion(subItem, camera);
            continue;
        }

        if (LEDO_CAMERA_PROPERTY_DEVICE_USER_ID_EXPR == strSubItemName)
        {
            SetPropertyDeviceUserID(subItem, camera);
            continue;
        }
    } 
    
    return;
}

int CPropertiesWnd::UpdatePropertyDevice(cledoCamera& camera)
{
    int count = m_wndPropList.GetPropertyCount();  
    CMFCPropertyGridProperty* prop = NULL;
    int index = 0;

    for (index = 0; index < count; index++)
    {
        prop = m_wndPropList.GetProperty(index);
        CString strItemName = prop->GetName();

    #ifdef LEDO_DEBUG
        api_log_MsgDebug("-------------------------------------------------------------------");
        api_log_MsgDebug("index           : %d", index);
        api_log_MsgDebug("name            : %s", GetString_t(strItemName).c_str());
        api_log_MsgDebug("IsVisible       : %d", prop->IsVisible());
        api_log_MsgDebug("-------------------------------------------------------------------");
    #endif
    
        if (strItemName == LEDO_CAMERA_PROPERTY_DEVICE_TIPS)
        {
            SetPropertyDevice(prop, camera); 
            break;
        }
    } 	
    
    return LEDO_ESUCCESS;
}

void CPropertiesWnd::SetPropertyAquisitionFrameRateEnable(CMFCPropertyGridProperty* subItem, cledoCamera& camera)
{
    bool acquisitionFrameRateEnable = camera.GetpylonAcquisitionFrameRateEnable();
    char* tips = NULL;

    if (Camera_vendor_hykon == camera.GetCameraKind())
    {
        acquisitionFrameRateEnable = camera.Gethykon_AcquisitionFrameRateEnable();
    }
    
    if (true == acquisitionFrameRateEnable) tips = "on";
    else tips = "off";

    CString strSubItemName = subItem->GetName();
    _variant_t subItemValue = subItem->GetValue();

    const _variant_t& varFrameRateEnable = _variant_t(CString(tips));
    subItem->SetValue(varFrameRateEnable);

    return;
}

void CPropertiesWnd::SetPropertyAquisitionFrameRateAbs(CMFCPropertyGridProperty* subItem, cledoCamera& camera)
{
    float acquisitionFrameRateAbs = camera.GetpylonAcquisitionFrameRateAbs();
    CString strFrameRateAbs = CString("");

    CString strSubItemName = subItem->GetName();
    _variant_t subItemValue = subItem->GetValue();

    if (Camera_vendor_hykon == camera.GetCameraKind())
    {
        acquisitionFrameRateAbs = camera.Gethykon_AcquisitionFrameRate();
    }
    
    strFrameRateAbs.Format(_T("%.1f"), acquisitionFrameRateAbs);

    const _variant_t& varFrameRateAbs = _variant_t(strFrameRateAbs);
    subItem->SetValue(varFrameRateAbs);

    return;
}

void CPropertiesWnd::SetPropertyResultingFrameRateAbs(CMFCPropertyGridProperty* subItem, cledoCamera& camera)
{
    float resultingFrameRateAbs = camera.GetpylonResultingFrameRateAbs();
    CString strResultingFrameRateAbs = CString("");

    CString strSubItemName = subItem->GetName();
    _variant_t subItemValue = subItem->GetValue();

    if (Camera_vendor_hykon == camera.GetCameraKind())
    {
        resultingFrameRateAbs = camera.Gethykon_ResultingFrameRate();
    }
    
    strResultingFrameRateAbs.Format(_T("%.1f"), resultingFrameRateAbs);
    const _variant_t& varResultingFrameRateAbs = _variant_t(CString(strResultingFrameRateAbs));
    subItem->SetValue(varResultingFrameRateAbs);

    return;
}

void CPropertiesWnd::SetPropertyAquisitionStatusSelector(CMFCPropertyGridProperty* subItem, cledoCamera& camera)
{
    CString strSubItemName = subItem->GetName();
    _variant_t subItemValue = subItem->GetValue();

    std::vector<CString> vecAcquisitionStatusSelector = camera.GetpylonAcquisitionStatusSelector(); 
    int curSelectAcquisitionStatusSelectorIndex = camera.GetCurSelectpylonAcquisitionStatusSelectorIndex();
    int curAcquisitionStatusSelectorIndex = 0;

    if (Camera_vendor_hykon == camera.GetCameraKind())
    {
        vecAcquisitionStatusSelector.clear();
        curSelectAcquisitionStatusSelectorIndex = (int)LEDO_Hykon_read_param(camera, TriggerSelector);

        MVCC_ENUMENTRY entry;
        memset(&entry, 0, sizeof(MVCC_ENUMENTRY));
        entry.nValue = curSelectAcquisitionStatusSelectorIndex;
        int status = MV_CC_GetEnumEntrySymbolic(camera.GethDevHandle(), "TriggerSelector", &entry);
        if (MV_OK == status)
        {
            api_log_MsgDebug("TriggerSelector: %d --> %s", curSelectAcquisitionStatusSelectorIndex, entry.chSymbolic);
            vecAcquisitionStatusSelector.push_back(CString(entry.chSymbolic));
        }
        curSelectAcquisitionStatusSelectorIndex = 0;
    }

    subItem->RemoveAllOptions();
    for (std::vector<CString>::iterator it = vecAcquisitionStatusSelector.begin();
        it != vecAcquisitionStatusSelector.end();
        ++it)
    {
        CString* triggerSelector = &(*it);

        subItem->AddOption(*triggerSelector);
        if (curAcquisitionStatusSelectorIndex == curSelectAcquisitionStatusSelectorIndex)
        {
            const _variant_t& varTriggerSelector = _variant_t(*triggerSelector);
            subItem->SetValue(varTriggerSelector);
                    
        }
        curAcquisitionStatusSelectorIndex++;
    }
    if (!vecAcquisitionStatusSelector.size())
    {
        const _variant_t& varStringNull = _variant_t(CString("N/A"));
        subItem->SetValue(varStringNull);
    }

    return;
}

void CPropertiesWnd::SetPropertyAquisitionStatus(CMFCPropertyGridProperty* subItem, cledoCamera& camera)
{
    bool acquisitionStatus = camera.GetpylonAcquisitionStatus();
    char* tips = NULL;

    if (true == acquisitionStatus) tips = "on";
    else tips = "off";

    CString strSubItemName = subItem->GetName();
    _variant_t subItemValue = subItem->GetValue();

    const _variant_t& varStatus = _variant_t(CString(tips));
    subItem->SetValue(varStatus);
    
    return;
}

void CPropertiesWnd::SetPropertyAquisition(CMFCPropertyGridProperty* prop, cledoCamera& camera)
{
    int count = prop->GetSubItemsCount();
    int index = 0;

    for (index = 0; index < count; ++index)
    {
        CMFCPropertyGridProperty* subItem = prop->GetSubItem(index);
        CString strSubItemName = subItem->GetName();
        _variant_t subItemValue = subItem->GetValue();

    #ifdef LEDO_DEBUG
        api_log_MsgDebug("index             : %d", index);
        api_log_MsgDebug("name              : %s", GetString_t(strSubItemName).c_str());
        api_log_MsgDebug("IsVisible         : %d", subItem->IsVisible());
    #endif
    
        if (LEDO_CAMERA_PROPERTY_ACQUISITION_FRAME_RATE_ENABLE_EXPR == strSubItemName)
        {
            SetPropertyAquisitionFrameRateEnable(subItem, camera);
            continue;
        }

        if (LEDO_CAMERA_PROPERTY_ACQUISITION_FRAME_RATE_ABS_EXPR == strSubItemName)
        {
            SetPropertyAquisitionFrameRateAbs(subItem, camera);
            continue;
        }

        if (LEDO_CAMERA_PROPERTY_ACQUISITION_RESULTING_FRAME_RATE_ABS_EXPR == strSubItemName)
        {
            SetPropertyResultingFrameRateAbs(subItem, camera);
            continue;
        }

        if (LEDO_CAMERA_PROPERTY_ACQUISITION_STATUS_SELECTOR_EXPR == strSubItemName)
        {
            SetPropertyAquisitionStatusSelector(subItem, camera);
            continue;
        }

        if (LEDO_CAMERA_PROPERTY_ACQUISITION_STATUS_EXPR == strSubItemName)
        {
            SetPropertyAquisitionStatus(subItem, camera);
            continue;
        }
    } 
    return;
}

int CPropertiesWnd::UpdatePropertyAquisition(cledoCamera& camera)
{
    int count = m_wndPropList.GetPropertyCount();
    CMFCPropertyGridProperty* prop = NULL;
    int index = 0;

    for (index = 0; index < count; index++)
    {
        prop = m_wndPropList.GetProperty(index);
        CString strItemName = prop->GetName();

    #ifdef LEDO_DEBUG
        api_log_MsgDebug("-------------------------------------------------------------------");
        api_log_MsgDebug("index           : %d", index);
        api_log_MsgDebug("name            : %s", GetString_t(strItemName).c_str());
        api_log_MsgDebug("IsVisible       : %d", prop->IsVisible());
        api_log_MsgDebug("-------------------------------------------------------------------");
    #endif

        if (strItemName == LEDO_CAMERA_PROPERTY_ACQUISITION_TIPS)
        {
            SetPropertyAquisition(prop, camera); 
            break;
        }
    }
    
    return LEDO_ESUCCESS;
}

void CPropertiesWnd::SetPropertyBitmapStorageDirectory(CMFCPropertyGridProperty* subItem, cledoCamera& camera)
{
    CString storageDirectory = camera.GetpreferenceStorageDirectory();
    CString strSubItemName = subItem->GetName();
    _variant_t subItemValue = subItem->GetValue();

    const _variant_t& varStorageDirectory = _variant_t(storageDirectory);
    subItem->SetValue(varStorageDirectory);
    
    return;
}

void CPropertiesWnd::SetPropertyBitmapPrefixName(CMFCPropertyGridProperty* subItem, cledoCamera& camera)
{
    CString prefixName = camera.GetpreferenceBitmapPrefixName();
    std::string cameraFullName = camera.GetFullName();
    CString strSubItemName = subItem->GetName();
    _variant_t subItemValue = subItem->GetValue();

    const _variant_t& varPrefixName = _variant_t(prefixName/*CString(cameraFullName.c_str()storageDirectory.c_str())*/);
    subItem->SetValue(varPrefixName);
    
    return;
}

void CPropertiesWnd::SetPropertyBitmap(CMFCPropertyGridProperty* prop, cledoCamera& camera)
{
    int count = prop->GetSubItemsCount();
    int index = 0;

    for (index = 0; index < count; ++index)
    {
        CMFCPropertyGridProperty* subItem = prop->GetSubItem(index);
        CString strSubItemName = subItem->GetName();
        _variant_t subItemValue = subItem->GetValue();

    #ifdef LEDO_DEBUG
        api_log_MsgDebug("index             : %d", index);
        api_log_MsgDebug("name              : %s", GetString_t(strSubItemName).c_str());
        api_log_MsgDebug("IsVisible         : %d", subItem->IsVisible());
    #endif
    
        if (LEDO_CAMERA_PROPERTY_BITMAP_STORAGE_DIRECTORY_EXPR == strSubItemName)
        {
            SetPropertyBitmapStorageDirectory(subItem, camera);
            continue;
        }
		if (LEDO_CAMERA_PROPERTY_BITMAP_PREFIX_NAME_EXPR == strSubItemName)
        {
            SetPropertyBitmapPrefixName(subItem, camera);
            continue;
        }
    } 
    
    return;
}

int CPropertiesWnd::UpdatePropertyBitmap(cledoCamera& camera)
{
    int count = m_wndPropList.GetPropertyCount();  
    CMFCPropertyGridProperty* prop = NULL;
    int index = 0;

    for (index = 0; index < count; index++)
    {
        prop = m_wndPropList.GetProperty(index);
        CString strItemName = prop->GetName();

    #ifdef LEDO_DEBUG
        api_log_MsgDebug("-------------------------------------------------------------------");
        api_log_MsgDebug("index           : %d", index);
        api_log_MsgDebug("name            : %s", GetString_t(strItemName).c_str());
        api_log_MsgDebug("IsVisible       : %d", prop->IsVisible());
        api_log_MsgDebug("-------------------------------------------------------------------");
    #endif
    
        if (strItemName == LEDO_CAMERA_PROPERTY_BITMAP_TIPS)
        {
            SetPropertyBitmap(prop, camera); 
            break;
        }
    } 
    
    return LEDO_ESUCCESS;
}

int CPropertiesWnd::UpdateCameraProperties(std::string& cameraName)
{
    std::vector<cledoCamera>::iterator it;
    std::vector<cledoCamera>& cameralist = camera_mgr.GetCameraList();

    api_log_MsgDebug("CPropertiesWnd::UpdateCameraProperties");
    
    for (it = cameralist.begin(); it != cameralist.end(); ++it)
    {
        std::string strCameraFullName = it->GetFullName();
        
        api_log_MsgDebug("strCameraFullName:%s", strCameraFullName.c_str());
        
        if (strCameraFullName == cameraName)
        {
            goto next;
        }
    }

    api_log_MsgError("update camera properties failed: camera (%s) not exist", cameraName.c_str());
    return LEDO_ENEXIST;

next:
    UpdatePropertyExposure(*it);
    UpdatePropertyGain(*it);
    UpdatePropertySize(*it);
    UpdatePropertyPixelFormat(*it);
    UpdatePropertyTrigger(*it);
    UpdatePropertyDevice(*it);
    UpdatePropertyAquisition(*it);
    UpdatePropertyBitmap(*it);
    
    api_log_MsgDebug("update camera (%s) properties success", cameraName.c_str());
    return LEDO_ESUCCESS;
}

