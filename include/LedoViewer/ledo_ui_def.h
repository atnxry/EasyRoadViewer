#ifndef __LEDO_UI_DEF_H__
#define __LEDO_UI_DEF_H__

#include "resource.h"

enum LEDO_UI_operate_type
{
    LEDO_UI_operate_camera_unknown  = 0,
    LEDO_UI_operate_camera_refresh  = ID_UI_POPUP_menu_item_camera_refresh,
    LEDO_UI_operate_camera_open     = ID_UI_POPUP_menu_item_camera_open,
    LEDO_UI_operate_camera_grab_one = ID_UI_POPUP_menu_item_camera_grab_one,
    LEDO_UI_operate_camera_grab_mul = ID_UI_POPUP_menu_item_camera_grab_mul,
    LEDO_UI_operate_camera_set      = ID_UI_POPUP_menu_item_camera_set,
    LEDO_UI_operate_camera_preview  = ID_UI_POPUP_menu_item_camera_preview,
    LEDO_UI_operate_camera_property = ID_UI_POPUP_menu_item_camera_property,
    LEDO_UI_operate_camera_stop     = ID_UI_POPUP_menu_item_camera_stop,
    LEDO_UI_operate_camera_close    = ID_UI_POPUP_menu_item_camera_close,
};

#define LEDO_UI_operate_camera_invalid(_opr_) ((_opr_) < LEDO_UI_operate_camera_refresh || (_opr_) > LEDO_UI_operate_camera_close)

enum LEDO_camera_operate_status
{
    LEDO_camera_operate_status_closed                  = 0x0,
    LEDO_camera_operate_status_opened                  = 0x1,
    LEDO_camera_operate_status_opened_with_grab_one    = 0x2,
    LEDO_camera_operate_status_opened_with_grab_mul    = 0x4,
    LEDO_camera_operate_status_opened_with_set         = 0x8,
    LEDO_camera_operate_status_opened_with_property    = 0x10,
    LEDO_camera_operate_status_opened_with_stop        = 0x20,
    LEDO_camera_operate_status_opened_with_preview     = 0x40,
    LEDO_camera_operate_status_running                 = 0x80,
};

#define LEDO_camera_operate_is_status_running(_st_) (LEDO_camera_operate_status_running & (_st_))
#define LEDO_camera_operate_is_status_opened(_st_) ((_st_) > 0 && !(LEDO_camera_operate_status_running & (_st_)))
#define LEDO_camera_operate_is_status_stopped(_st_) (LEDO_camera_operate_status_opened_with_stop == (_st_))
#define LEDO_camera_operate_is_status_closed(_st_) (LEDO_camera_operate_status_closed == (_st_))
#define LEDO_camera_operate_is_status_grabbing(_st_) (LEDO_camera_operate_status_opened_with_grab_mul == (_st_))
#define LEDO_camera_operate_is_status_preview(_st_) (LEDO_camera_operate_status_opened_with_preview == (_st_))
#define LEDO_camera_operate_status_running(_st_)   ((_st_) = ((_st_) | LEDO_camera_operate_status_running))
#define LEDO_camera_operate_status_finish(_st_)   ((_st_) = ((_st_) & (~(LEDO_camera_operate_status_running))))

#define LEDO_camera_operate_status_init(_target_, _opr_) do{\
    if (LEDO_UI_operate_camera_open == (_opr_))\
        (_target_) = LEDO_camera_operate_status_opened;\
    if (LEDO_UI_operate_camera_grab_one == (_opr_))\
        (_target_) = LEDO_camera_operate_status_opened_with_grab_one;\
    if (LEDO_UI_operate_camera_grab_mul == (_opr_))\
        (_target_) = LEDO_camera_operate_status_opened_with_grab_mul;\
    if (LEDO_UI_operate_camera_set == (_opr_))\
        (_target_) = LEDO_camera_operate_status_opened_with_set;\
    if (LEDO_UI_operate_camera_preview == (_opr_))\
        (_target_) = LEDO_camera_operate_status_opened_with_preview;\
    if (LEDO_UI_operate_camera_property == (_opr_))\
        (_target_) = LEDO_camera_operate_status_opened_with_property;\
    if (LEDO_UI_operate_camera_stop == (_opr_))\
        (_target_) = LEDO_camera_operate_status_opened_with_stop;\
    if (LEDO_UI_operate_camera_close == (_opr_))\
        (_target_) = LEDO_camera_operate_status_closed;\
}while(0)

/* notify event used for process communication */
#define LEDO_EVENT_notify_start                             (WM_USER + 100)
#define LEDO_EVENT_notify_camera_refresh                    (LEDO_EVENT_notify_start + 1)
#define LEDO_EVENT_notify_camera_open                       (LEDO_EVENT_notify_start + 2)
#define LEDO_EVENT_notify_camera_grabone                    (LEDO_EVENT_notify_start + 3)
#define LEDO_EVENT_notify_camera_grabbing                   (LEDO_EVENT_notify_start + 4)
#define LEDO_EVENT_notify_camera_stop                       (LEDO_EVENT_notify_start + 5)
#define LEDO_EVENT_notify_camera_set                        (LEDO_EVENT_notify_start + 6)
#define LEDO_EVENT_notify_camera_preview                    (LEDO_EVENT_notify_start + 7)

#define LEDO_EVENT_notify_camera_selected                   (LEDO_EVENT_notify_start + 8)
#define LEDO_EVENT_notify_camera_pylon_parameters_changed   (LEDO_EVENT_notify_start + 9)

#define LEDO_EVENT_notify_camera_pylon_parameters_persistant (LEDO_EVENT_notify_start + 10)

#define LEDO_EVENT_notify_layout_tile                       (LEDO_EVENT_notify_start + 11)



#endif
