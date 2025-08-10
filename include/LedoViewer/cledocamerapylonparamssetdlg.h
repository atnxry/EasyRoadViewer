#pragma once
#include "ledo_define.h"

#define LEDO_DECLARE_CONF_FILL_UI_COMBOBOX(confFieldName)\
public:\
	void Fill##confFieldName()\
	{\
		int index = 0;\
		for (std::vector<CString>::iterator it = m_vec##confFieldName.begin();\
		it != m_vec##confFieldName.end();\
			++it)\
		{\
			m_cb_##confFieldName.InsertString(index, *it);\
			++index;\
		}\
	}\
	void SetCurrentSelect##confFieldName##UiIndex(int currentSelectIndex)\
	{\
		m_cb_##confFieldName.SetCurSel(currentSelectIndex);\
	}

#define LEDO_DECLARE_CONF_FILL_UI_EDIT_FLOAT(confFieldName)\
public:\
	void Fill##confFieldName()\
	{\
		CString str##confFieldName;\
		str##confFieldName.Format(_T("%.1f"), m_##confFieldName);\
		m_edt_##confFieldName.SetWindowText(str##confFieldName);\
	}

#define LEDO_DECLARE_CONF_FILL_UI_EDIT_INT(confFieldName)\
public:\
	void Fill##confFieldName()\
	{\
		CString str##confFieldName;\
		str##confFieldName.Format(_T("%d"), m_##confFieldName##Cur);\
		m_edt_##confFieldName.SetWindowText(str##confFieldName);\
	}

#define LEDO_DECLARE_CONF_FILL_UI_EDIT_STRING(confFieldName)\
public:\
	void Fill##confFieldName()\
	{\
		CString str##confFieldName;\
		str##confFieldName.Format(_T("%s"), m_##confFieldName.c_str());\
		m_edt_##confFieldName.SetWindowText(str##confFieldName);\
	}

#define LEDO_DECLARE_CONF_FILL_UI_EDIT_CSTRING(confFieldName)\
public:\
	void Fill##confFieldName()\
	{\
		m_edt_##confFieldName.SetWindowText(m_##confFieldName);\
	}

#define LEDO_DECLARE_CONF_FILL_UI_EDIT_BOOL(confFieldName)\
public:\
	void Fill##confFieldName()\
	{\
		if (m_##confFieldName)\
		{\
			m_chk_##confFieldName.SetCheck(BST_CHECKED);\
			return;\
		}\
		m_chk_##confFieldName.SetCheck(BST_UNCHECKED);\
	}

#define LEDO_DECLARE_CONF_FILL_UI_EDIT_EDIT_BROWSE(confFieldName)\
public:\
	void Fill##confFieldName()\
	{\
		m_edtbrsw_##confFieldName.SetWindowText(m_##confFieldName);\
	}

///////////////////////////////////////////////////////////////////////////////////////////
#define LEDO_DECLARE_CONF_GET_UI_COMBOBOX(confFieldName)\
public:\
	void GetUi##confFieldName(CString& strCtxt)\
	{\
		m_cb_##confFieldName.GetWindowText(strCtxt);\
	}

#define LEDO_DECLARE_CONF_GET_UI_EDIT_CSTRING(confFieldName)\
public:\
	void GetUi##confFieldName(CString& strCtxt)\
	{\
		m_edt_##confFieldName.GetWindowText(strCtxt);\
	}

#define LEDO_DECLARE_CONF_GET_UI_EDIT_BROSWE_CSTRING(confFieldName)\
public:\
	void GetUi##confFieldName(CString& strCtxt)\
	{\
		m_edtbrsw_##confFieldName.GetWindowText(strCtxt);\
	}

#define LEDO_DECLARE_CONF_GET_UI_EDIT_INT(confFieldName)\
public:\
	int64_t GetUi##confFieldName()\
	{\
		CString strCtxt;\
		m_edt_##confFieldName.GetWindowText(strCtxt);\
		return atol(GetString_t(strCtxt).c_str());\
	}

#define LEDO_DECLARE_CONF_GET_UI_EDIT_FLOAT(confFieldName)\
public:\
	float GetUi##confFieldName()\
	{\
		CString strCtxt;\
		m_edt_##confFieldName.GetWindowText(strCtxt);\
		return (float)atof(GetString_t(strCtxt).c_str());\
	}


#define LEDO_DECLARE_CONF_GET_UI_EDIT_BOOL(confFieldName)\
public:\
	bool GetUi##confFieldName()\
	{\
		return (BST_CHECKED == m_chk_##confFieldName.GetCheck());\
	}

#define LEDO_DECLARE_CONF_GET_UI_BUTTON_BOOL(confFieldName)\
public:\
	bool GetUi##confFieldName()\
	{\
		return (BST_CHECKED == m_chk_##confFieldName.GetCheck())? true : false;\
	}

#define LEDO_DECLARE_CONF_UI_RESULT_STRING(confFieldName)\
	std::string m_strUiResult##confFieldName;\
	std::string& GetUiResult##confFieldName(){return m_strUiResult##confFieldName;}\
	void SetUiResult##confFieldName(std::string& strUiResult##confFieldName){m_strUiResult##confFieldName = strUiResult##confFieldName;}

#define LEDO_DECLARE_CONF_UI_RESULT_INT(confFieldName)\
	int64_t m_intUiResult##confFieldName;\
	int64_t GetUiResult##confFieldName(){return m_intUiResult##confFieldName;}\
	void SetUiResult##confFieldName(int64_t intUiResult##confFieldName){m_intUiResult##confFieldName = intUiResult##confFieldName;}

#define LEDO_DECLARE_CONF_UI_RESULT_BOOL(confFieldName)\
	bool m_boolUiResult##confFieldName;\
	bool GetUiResult##confFieldName(){return m_boolUiResult##confFieldName;}\
	void SetUiResult##confFieldName(bool boolUiResult##confFieldName){m_boolUiResult##confFieldName = boolUiResult##confFieldName;}

#define LEDO_DECLARE_CONF_UI_RESULT_FLOAT(confFieldName)\
	float m_fUiResult##confFieldName;\
	float GetUiResult##confFieldName(){return m_fUiResult##confFieldName;}\
	void SetUiResult##confFieldName(float fUiResult##confFieldName){m_fUiResult##confFieldName = fUiResult##confFieldName;}

// cledocamerapylonparamssetdlg 对话框

class cledocamerapylonparamssetdlg : public CDialogEx
{
	DECLARE_DYNAMIC(cledocamerapylonparamssetdlg)

public:
	cledocamerapylonparamssetdlg(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~cledocamerapylonparamssetdlg();

// 对话框数据
	enum { IDD = IDD_DIALOG_PYLON_PARAMS_SETTING };

public:
    LEDO_member_enum_declare(TriggerMode)
    LEDO_member_enum_declare(TriggerSelector)
    LEDO_member_enum_declare(TriggerSource)

    LEDO_member_bool_declare(AcquisitionFrameRateEnable)
    LEDO_member_bool_declare(GainAutoEnable)
    LEDO_member_float_declare(AcquisitionFrameRate)
    LEDO_member_enum_declare(StatusSelector)

    LEDO_member_enum_declare(ExposureMode)
    LEDO_member_float_declare(ExposureTime)
    LEDO_member_int_declare(Width)
    LEDO_member_int_declare(Height)

    LEDO_member_enum_declare(GainAuto)
    LEDO_member_enum_declare(PixelFormat)
    LEDO_member_int_declare(Gain)
    LEDO_member_cstring_declare(StorageDirectory)
    LEDO_member_cstring_declare(BitmapPrefixName)

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:

public:
    LEDO_DECLARE_CONF_FILL_UI_COMBOBOX(TriggerMode)
    LEDO_DECLARE_CONF_FILL_UI_COMBOBOX(TriggerSelector)
    LEDO_DECLARE_CONF_FILL_UI_COMBOBOX(TriggerSource)

    ///////////////////////////////////////////////////////////////////////
    LEDO_DECLARE_CONF_FILL_UI_EDIT_BOOL(AcquisitionFrameRateEnable)
    LEDO_DECLARE_CONF_FILL_UI_EDIT_BOOL(GainAutoEnable)
    LEDO_DECLARE_CONF_FILL_UI_EDIT_FLOAT(AcquisitionFrameRate)
    LEDO_DECLARE_CONF_FILL_UI_COMBOBOX(StatusSelector)

    ///////////////////////////////////////////////////////////////////////
    LEDO_DECLARE_CONF_FILL_UI_COMBOBOX(ExposureMode)
    LEDO_DECLARE_CONF_FILL_UI_EDIT_FLOAT(ExposureTime)
    LEDO_DECLARE_CONF_FILL_UI_EDIT_INT(Width)
    LEDO_DECLARE_CONF_FILL_UI_EDIT_INT(Height)

    ///////////////////////////////////////////////////////////////////////
    LEDO_DECLARE_CONF_FILL_UI_COMBOBOX(GainAuto)
    LEDO_DECLARE_CONF_FILL_UI_COMBOBOX(PixelFormat)
    LEDO_DECLARE_CONF_FILL_UI_EDIT_INT(Gain)
    //LEDO_DECLARE_CONF_FILL_UI_EDIT_STRING(BitmapPrefixName)
    LEDO_DECLARE_CONF_FILL_UI_EDIT_EDIT_BROWSE(StorageDirectory)
    LEDO_DECLARE_CONF_FILL_UI_EDIT_CSTRING(BitmapPrefixName)

    //////////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////////
public:
    LEDO_DECLARE_CONF_GET_UI_COMBOBOX(TriggerMode)
    LEDO_DECLARE_CONF_GET_UI_COMBOBOX(TriggerSelector)
    LEDO_DECLARE_CONF_GET_UI_COMBOBOX(TriggerSource)

    LEDO_DECLARE_CONF_UI_RESULT_STRING(TriggerMode)
    LEDO_DECLARE_CONF_UI_RESULT_STRING(TriggerSelector)
    LEDO_DECLARE_CONF_UI_RESULT_STRING(TriggerSource)
    //////////////////////////////////////////////////////////////////////
    //BOOL:AcquisitionFrameRateEnable
    //LEDO_DECLARE_CONF_GET_UI_EDIT_BOOL(AcquisitionFrameRateEnable)
    LEDO_DECLARE_CONF_GET_UI_BUTTON_BOOL(AcquisitionFrameRateEnable)
    LEDO_DECLARE_CONF_GET_UI_BUTTON_BOOL(GainAutoEnable)
    LEDO_DECLARE_CONF_GET_UI_EDIT_FLOAT(AcquisitionFrameRate)
    LEDO_DECLARE_CONF_GET_UI_COMBOBOX(StatusSelector)

    LEDO_DECLARE_CONF_UI_RESULT_BOOL(AcquisitionFrameRateEnable)
    LEDO_DECLARE_CONF_UI_RESULT_BOOL(GainAutoEnable)
    LEDO_DECLARE_CONF_UI_RESULT_FLOAT(AcquisitionFrameRate)
    LEDO_DECLARE_CONF_UI_RESULT_STRING(StatusSelector)

    //////////////////////////////////////////////////////////////////////
    LEDO_DECLARE_CONF_GET_UI_COMBOBOX(ExposureMode)
    LEDO_DECLARE_CONF_GET_UI_EDIT_FLOAT(ExposureTime)
    LEDO_DECLARE_CONF_GET_UI_EDIT_INT(Width)
    LEDO_DECLARE_CONF_GET_UI_EDIT_INT(Height)

    LEDO_DECLARE_CONF_UI_RESULT_STRING(ExposureMode)
    LEDO_DECLARE_CONF_UI_RESULT_FLOAT(ExposureTime)
    //////////////////////////////////////////////////////////////////////
    LEDO_DECLARE_CONF_GET_UI_COMBOBOX(PixelFormat)
    LEDO_DECLARE_CONF_GET_UI_COMBOBOX(GainAuto)
    LEDO_DECLARE_CONF_GET_UI_EDIT_INT(Gain)

    LEDO_DECLARE_CONF_UI_RESULT_STRING(PixelFormat)
    LEDO_DECLARE_CONF_UI_RESULT_STRING(GainAuto)
    ///////////////////////////////////////////////////////////////////////
    LEDO_DECLARE_CONF_GET_UI_EDIT_CSTRING(BitmapPrefixName)
    LEDO_DECLARE_CONF_UI_RESULT_STRING(BitmapPrefixName)

    LEDO_DECLARE_CONF_GET_UI_EDIT_BROSWE_CSTRING(StorageDirectory)
    LEDO_DECLARE_CONF_UI_RESULT_STRING(StorageDirectory)

public:
    CComboBox m_cb_TriggerMode;
    CComboBox m_cb_TriggerSelector;
    CComboBox m_cb_TriggerSource;

    CButton m_chk_AcquisitionFrameRateEnable;
    CButton m_chk_GainAutoEnable;
    CEdit m_edt_AcquisitionFrameRate;
    CComboBox m_cb_StatusSelector;

    CComboBox m_cb_ExposureMode;
    CEdit m_edt_ExposureTime;
    
    CEdit m_edt_Width;
    CEdit m_edt_Height;

    CComboBox m_cb_PixelFormat;
    CComboBox m_cb_GainAuto;
    CEdit m_edt_Gain;
    
    CMFCEditBrowseCtrl m_edtbrsw_StorageDirectory;
    CEdit m_edt_BitmapPrefixName;

public:
    virtual BOOL OnInitDialog();
    afx_msg void OnBnClickedOk();
    afx_msg void OnBnClickedCancel();

public:
    bool m_params_valid;

public:
    bool CheckParams();
	afx_msg void OnBnClickedCheckGainauto();
};
