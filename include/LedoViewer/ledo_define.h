#ifndef __LEDO_DEFINE_H__
#define __LEDO_DEFINE_H__

#include<iostream>
#include <string.h>
#include <string>
#include "ledo_ui_def.h"
#include "ledo_pylon_camera.h"

#define LEDO_member_int_declare     LEDO_pylon_param_member_int_declare
#define LEDO_member_int_init        LEDO_pylon_param_member_int_init
#define LEDO_member_int_assign      LEDO_pylon_param_member_int_assign
#define LEDO_member_int_equal       LEDO_pylon_param_member_int_equal
#define LEDO_member_int_not_equal   LEDO_pylon_param_member_int_not_equal
#define LEDO_member_int_update      LEDO_pylon_param_member_int_update

#define LEDO_member_string_declare     LEDO_pylon_param_member_string_declare
#define LEDO_member_string_init        LEDO_pylon_param_member_string_init
#define LEDO_member_string_assign      LEDO_pylon_param_member_string_assign
#define LEDO_member_string_equal       LEDO_pylon_param_member_string_equal
#define LEDO_member_string_not_equal   LEDO_pylon_param_member_string_not_equal
#define LEDO_member_string_update      LEDO_pylon_param_member_string_update

#define LEDO_member_cstring_declare     LEDO_pylon_param_member_cstring_declare
#define LEDO_member_cstring_init        LEDO_pylon_param_member_cstring_init
#define LEDO_member_cstring_assign      LEDO_pylon_param_member_cstring_assign
#define LEDO_member_cstring_equal       LEDO_pylon_param_member_cstring_equal
#define LEDO_member_cstring_not_equal   LEDO_pylon_param_member_cstring_not_equal
#define LEDO_member_cstring_update      LEDO_pylon_param_member_cstring_update

#define LEDO_member_float_declare     LEDO_pylon_param_member_float_declare
#define LEDO_member_float_init        LEDO_pylon_param_member_float_init
#define LEDO_member_float_assign      LEDO_pylon_param_member_float_assign
#define LEDO_member_float_equal       LEDO_pylon_param_member_float_equal
#define LEDO_member_float_not_equal   LEDO_pylon_param_member_float_not_equal
#define LEDO_member_float_update      LEDO_pylon_param_member_float_update

#define LEDO_member_bool_declare     LEDO_pylon_param_member_bool_declare
#define LEDO_member_bool_init        LEDO_pylon_param_member_bool_init
#define LEDO_member_bool_assign      LEDO_pylon_param_member_bool_assign
#define LEDO_member_bool_equal       LEDO_pylon_param_member_bool_equal
#define LEDO_member_bool_not_equal   LEDO_pylon_param_member_bool_not_equal
#define LEDO_member_bool_update      LEDO_pylon_param_member_bool_update

#define LEDO_member_unsigned_int_declare     LEDO_pylon_param_member_unsigned_int_declare
#define LEDO_member_unsigned_int_init        LEDO_pylon_param_member_unsigned_int_init
#define LEDO_member_unsigned_int_assign      LEDO_pylon_param_member_unsigned_int_assign
#define LEDO_member_unsigned_int_equal       LEDO_pylon_param_member_unsigned_int_equal
#define LEDO_member_unsigned_int_not_equal   LEDO_pylon_param_member_unsigned_int_not_equal
#define LEDO_member_unsigned_int_update      LEDO_pylon_param_member_unsigned_int_update

#define LEDO_member_dword_declare     LEDO_pylon_param_member_dword_declare
#define LEDO_member_dword_init        LEDO_pylon_param_member_dword_init
#define LEDO_member_dword_assign      LEDO_pylon_param_member_dword_assign
#define LEDO_member_dword_equal       LEDO_pylon_param_member_dword_equal
#define LEDO_member_dword_not_equal   LEDO_pylon_param_member_dword_not_equal
#define LEDO_member_dword_update      LEDO_pylon_param_member_dword_update

#define LEDO_member_enum_declare     LEDO_pylon_param_member_enum_declare
#define LEDO_member_enum_implement   LEDO_pylon_param_member_enum_implement
#define LEDO_member_enum_init        LEDO_pylon_param_member_enum_init
#define LEDO_member_enum_assign      LEDO_pylon_param_member_enum_assign
#define LEDO_member_enum_equal       LEDO_pylon_param_member_enum_equal
#define LEDO_member_enum_not_equal   LEDO_pylon_param_member_enum_not_equal
#define LEDO_member_enum_update      LEDO_pylon_param_member_enum_update


#define LEDO_member_show LEDO_pylon_param_member_show


#define LEDO_dim(_arr) (sizeof((_arr))/sizeof((_arr)[0]))
#define LEDO_egt_lt(_v, _min, _max) ((_v) >= (_min) && (_v) < (_max))

#define LEDO_buffer_size_max    (256)

#endif
