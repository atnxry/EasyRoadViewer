#ifndef __LODO_DEPS_H__
#define __LODO_DEPS_H__

#include "ledo_errno.h"
#include "ledo_log.h"
#include "ledo_list.h"

#ifdef LEDO_CACHE_DEBUG
    #define REQ_BITMAP_CACHE_NODE_NUM   (10)
    #define REQ_GPSDATA_CACHE_NODE_NUM  (32)
#else
    #define REQ_BITMAP_CACHE_NODE_NUM   (128)
    #define REQ_GPSDATA_CACHE_NODE_NUM  (64)
#endif

#define LEDO_PATH_MAX               (256)

#define LEDO_HYKON_IMAGE_QUALITY    (99)
#define LEDO_IMAGE_WIDTH_MAX        (4096)
#ifdef LEDO_CACHE_DEBUG
#define LEDO_IMAGE_HEIGHT_MAX       (4096)
#define LEDO_IMAGE_SIZE_MAX         (4096 * 4096)
#else
#define LEDO_IMAGE_HEIGHT_MAX       (2048)
#define LEDO_IMAGE_SIZE_MAX         (4096 * 2048)
#endif
#define LEDO_BITMAP_CACHE_MAX       (2)

#define LEDO_hykon_encode_counter_per_bitmap()   (LEDO_IMAGE_HEIGHT_MAX)

#define LEDO_GPSDATA_SIZE_MAX       (256)
#define LEDO_GPSDATA_CACHE_MAX      (1)

#define LEDO_GPSDATA_BUFF_SIZE_MAX  (LEDO_GPSDATA_SIZE_MAX)

#define LEDO_CAMERACTL_BUFF_SIZE_MAX    (LEDO_GPSDATA_SIZE_MAX)

#define LEDO_CONSOLE_BUFF_SIZE_MAX  (256)

typedef enum _LEDO_CAMERA_HWTYPE_E
{
    LEDO_CAMERA_USB,
    LEDO_CAMERA_GIGE,
    //......
}LEDO_CAMERA_HWTYPE_E;


#define LEDO_CURVE_DATA_SIZE_MAX         (48)

#ifdef LEDO_CACHE_DEBUG
    #define REQ_CURVE_CACHE_NODE_NUM   (10)
#else
    #define REQ_CURVE_CACHE_NODE_NUM   (32)
#endif

#define LEDO_CURVE_CACHE_MAX           (4)


#endif
