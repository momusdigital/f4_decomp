// Functions of lib/BSSteam/BSSteamPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x142adf450  VC/xmemory0:627
void atexit_std_Error_objects_int_Generic_object_BSSteamPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_BSSteamPCH);
}

// @f4 0x142adf460  VC/xmemory0:627
void atexit_std_Error_objects_int_Iostream_object_BSSteamPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_BSSteamPCH);
}

// @f4 0x142adf470  VC/xmemory0:627
void atexit_std_Error_objects_int_System_object_BSSteamPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_BSSteamPCH);
}

// @f4 0x142adf480  VC/xlocmon:232
// src: init_std_num_put_id_char_BSSteamPCH (32 B, family cd1b24141a21b921, 15 members, zero variation).
// Two adjacent 16-byte thunks: each passes the address of a global object with a zero argument to the
// callback pointer at imp_0id_locale_std_QEAA_K_Z and tail-jumps into it.

extern "C" char std_num_put_id_char;
extern "C" char std_num_put_id_wchar_t;
extern "C" void (*imp_0id_locale_std_QEAA_K_Z)(void*, int);

extern "C" void init_std_num_put_id_char_BSSteamPCH()
{
    imp_0id_locale_std_QEAA_K_Z(&std_num_put_id_char, 0);
}

extern "C" void init_std_num_put_id_wchar_t_BSSteamPCH()
{
    imp_0id_locale_std_QEAA_K_Z(&std_num_put_id_wchar_t, 0);
}

// @f4 0x142adf4a0  bscore/bscoremath.h:46
extern float DEG_1_BSSteamPCH;
extern float DEG_10_BSSteamPCH;

// Static initializer: derives one global from another, scaled by ten.
void init_DEG_10_BSSteamPCH()
{
    DEG_10_BSSteamPCH = DEG_1_BSSteamPCH * 10.0f;
}

// @f4 0x142adf4c0  bscore/bscoremath.h:53
extern float DEG_1_BSSteamPCH;
extern float DEG_120_BSSteamPCH;

void init_DEG_120_BSSteamPCH()
{
    DEG_120_BSSteamPCH = DEG_1_BSSteamPCH * 120.0f;
}

// @f4 0x142adf4e0  bscore/bscoremath.h:54
extern float DEG_1_BSSteamPCH;
extern float DEG_135_BSSteamPCH;

// Derives one global setting from another at startup.
void init_DEG_135_BSSteamPCH()
{
    DEG_135_BSSteamPCH = DEG_1_BSSteamPCH * 135.0f;
}

// @f4 0x142adf500  bscore/bscoremath.h:55
extern float DEG_1_BSSteamPCH;
extern float DEG_150_BSSteamPCH;

// Derives one global setting from another at startup.
void init_DEG_150_BSSteamPCH()
{
    DEG_150_BSSteamPCH = DEG_1_BSSteamPCH * 150.0f;
}

// @f4 0x142adf520  bscore/bscoremath.h:47
extern float DEG_1_BSSteamPCH;
extern float DEG_15_BSSteamPCH;

// Derives one global setting from another at startup.
void init_DEG_15_BSSteamPCH()
{
    DEG_15_BSSteamPCH = DEG_1_BSSteamPCH * 15.0f;
}

// @f4 0x142adf540  bscore/bscoremath.h:56
extern float DEG_1_BSSteamPCH;
extern float DEG_180_BSSteamPCH;

// Derives one global setting from another at startup.
void init_DEG_180_BSSteamPCH()
{
    DEG_180_BSSteamPCH = DEG_1_BSSteamPCH * 180.0f;
}

// @f4 0x142adf560  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BSSteamPCH;
extern float DEG_1_BSSteamPCH;

void init_DEG_1_BSSteamPCH()
{
    DEG_1_BSSteamPCH = DEG_TO_RAD_BSSteamPCH;
}

// @f4 0x142adf580  bscore/bscoremath.h:57
extern float DEG_1_BSSteamPCH;
extern float DEG_270_BSSteamPCH;

// Derives one global setting from another at startup.
void init_DEG_270_BSSteamPCH()
{
    DEG_270_BSSteamPCH = DEG_1_BSSteamPCH * 270.0f;
}

// @f4 0x142adf5a0  bscore/bscoremath.h:48
extern float DEG_1_BSSteamPCH;
extern float DEG_30_BSSteamPCH;

// Derives one global setting from another at startup.
void init_DEG_30_BSSteamPCH()
{
    DEG_30_BSSteamPCH = DEG_1_BSSteamPCH * 30.0f;
}

// @f4 0x142adf5c0  bscore/bscoremath.h:58
extern float DEG_1_BSSteamPCH;
extern float DEG_360_BSSteamPCH;

// Derives one global setting from another at startup.
void init_DEG_360_BSSteamPCH()
{
    DEG_360_BSSteamPCH = DEG_1_BSSteamPCH * 360.0f;
}

// @f4 0x142adf5e0  bscore/bscoremath.h:49
extern float DEG_1_BSSteamPCH;
extern float DEG_45_BSSteamPCH;

// Derives one global setting from another at startup.
void init_DEG_45_BSSteamPCH()
{
    DEG_45_BSSteamPCH = DEG_1_BSSteamPCH * 45.0f;
}

// @f4 0x142adf600  bscore/bscoremath.h:45
extern float DEG_1_BSSteamPCH;
extern float DEG_5_BSSteamPCH;

// Derives one global setting from another at startup.
void init_DEG_5_BSSteamPCH()
{
    DEG_5_BSSteamPCH = DEG_1_BSSteamPCH * 5.0f;
}

// @f4 0x142adf620  bscore/bscoremath.h:50
extern float DEG_1_BSSteamPCH;
extern float DEG_60_BSSteamPCH;

// Derives one global setting from another at startup.
void init_DEG_60_BSSteamPCH()
{
    DEG_60_BSSteamPCH = DEG_1_BSSteamPCH * 60.0f;
}

// @f4 0x142adf640  bscore/bscoremath.h:51
extern float DEG_1_BSSteamPCH;
extern float DEG_75_BSSteamPCH;

// Derives one global setting from another at startup.
void init_DEG_75_BSSteamPCH()
{
    DEG_75_BSSteamPCH = DEG_1_BSSteamPCH * 75.0f;
}

// @f4 0x142adf660  bscore/bscoremath.h:52
extern float DEG_1_BSSteamPCH;
extern float DEG_90_BSSteamPCH;

// Derives one global setting from another at startup.
void init_DEG_90_BSSteamPCH()
{
    DEG_90_BSSteamPCH = DEG_1_BSSteamPCH * 90.0f;
}

// @f4 0x142bfbe80
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_BSSteamPCH()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}

// @f4 0x142bfbe90
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_BSSteamPCH()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}

// @f4 0x142bfbea0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_BSSteamPCH()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
