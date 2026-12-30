// Functions of lib/BSDevices/BSDevicesPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142aedbf0  bscore/bscoremath.h:46
extern float DEG_1_BSDevicesPCH;
extern float DEG_10_BSDevicesPCH;

// Derives one global setting from another at startup.
void init_DEG_10_BSDevicesPCH()
{
    DEG_10_BSDevicesPCH = DEG_1_BSDevicesPCH * 10.0f;
}

// @f4 0x142aedc10  bscore/bscoremath.h:53
extern float DEG_1_BSDevicesPCH;
extern float DEG_120_BSDevicesPCH;

// Derives one global setting from another at startup.
void init_DEG_120_BSDevicesPCH()
{
    DEG_120_BSDevicesPCH = DEG_1_BSDevicesPCH * 120.0f;
}

// @f4 0x142aedc30  bscore/bscoremath.h:54
extern float DEG_1_BSDevicesPCH;
extern float DEG_135_BSDevicesPCH;

// Derives one global setting from another at startup.
void init_DEG_135_BSDevicesPCH()
{
    DEG_135_BSDevicesPCH = DEG_1_BSDevicesPCH * 135.0f;
}

// @f4 0x142aedc50  bscore/bscoremath.h:55
extern float DEG_1_BSDevicesPCH;
extern float DEG_150_BSDevicesPCH;

// Derives one global setting from another at startup.
void init_DEG_150_BSDevicesPCH()
{
    DEG_150_BSDevicesPCH = DEG_1_BSDevicesPCH * 150.0f;
}

// @f4 0x142aedc70  bscore/bscoremath.h:47
extern float DEG_1_BSDevicesPCH;
extern float DEG_15_BSDevicesPCH;

// Derives one global setting from another at startup.
void init_DEG_15_BSDevicesPCH()
{
    DEG_15_BSDevicesPCH = DEG_1_BSDevicesPCH * 15.0f;
}

// @f4 0x142aedc90  bscore/bscoremath.h:56
extern float DEG_1_BSDevicesPCH;
extern float DEG_180_BSDevicesPCH;

// Derives one global setting from another at startup.
void init_DEG_180_BSDevicesPCH()
{
    DEG_180_BSDevicesPCH = DEG_1_BSDevicesPCH * 180.0f;
}

// @f4 0x142aedcb0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BSDevicesPCH;
extern float DEG_1_BSDevicesPCH;

void init_DEG_1_BSDevicesPCH()
{
    DEG_1_BSDevicesPCH = DEG_TO_RAD_BSDevicesPCH;
}

// @f4 0x142aedcd0  bscore/bscoremath.h:57
extern float DEG_1_BSDevicesPCH;
extern float DEG_270_BSDevicesPCH;

// Derives one global setting from another at startup.
void init_DEG_270_BSDevicesPCH()
{
    DEG_270_BSDevicesPCH = DEG_1_BSDevicesPCH * 270.0f;
}

// @f4 0x142aedcf0  bscore/bscoremath.h:48
extern float DEG_1_BSDevicesPCH;
extern float DEG_30_BSDevicesPCH;

// Derives one global setting from another at startup.
void init_DEG_30_BSDevicesPCH()
{
    DEG_30_BSDevicesPCH = DEG_1_BSDevicesPCH * 30.0f;
}

// @f4 0x142aedd10  bscore/bscoremath.h:58
extern float DEG_1_BSDevicesPCH;
extern float DEG_360_BSDevicesPCH;

// Derives one global setting from another at startup.
void init_DEG_360_BSDevicesPCH()
{
    DEG_360_BSDevicesPCH = DEG_1_BSDevicesPCH * 360.0f;
}

// @f4 0x142aedd30  bscore/bscoremath.h:49
extern float DEG_1_BSDevicesPCH;
extern float DEG_45_BSDevicesPCH;

// Derives one global setting from another at startup.
void init_DEG_45_BSDevicesPCH()
{
    DEG_45_BSDevicesPCH = DEG_1_BSDevicesPCH * 45.0f;
}

// @f4 0x142aedd50  bscore/bscoremath.h:45
extern float DEG_1_BSDevicesPCH;
extern float DEG_5_BSDevicesPCH;

// Derives one global setting from another at startup.
void init_DEG_5_BSDevicesPCH()
{
    DEG_5_BSDevicesPCH = DEG_1_BSDevicesPCH * 5.0f;
}

// @f4 0x142aedd70  bscore/bscoremath.h:50
extern float DEG_1_BSDevicesPCH;
extern float DEG_60_BSDevicesPCH;

// Derives one global setting from another at startup.
void init_DEG_60_BSDevicesPCH()
{
    DEG_60_BSDevicesPCH = DEG_1_BSDevicesPCH * 60.0f;
}

// @f4 0x142aedd90  bscore/bscoremath.h:51
extern float DEG_1_BSDevicesPCH;
extern float real_42960000;
extern float DEG_75_BSDevicesPCH;

void init_DEG_75_BSDevicesPCH()
{
	DEG_75_BSDevicesPCH = real_42960000 * DEG_1_BSDevicesPCH;
}

// @f4 0x142aeddb0  bscore/bscoremath.h:52
extern float DEG_1_BSDevicesPCH;
extern float DEG_90_BSDevicesPCH;

// Derives one global setting from another at startup.
void init_DEG_90_BSDevicesPCH()
{
    DEG_90_BSDevicesPCH = DEG_1_BSDevicesPCH * 90.0f;
}

// @f4 0x142aeddd0
namespace f4m_142aeddd0 {
void atexit_DEG_90();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_DEG_90);
}
}   // namespace f4m_142aeddd0

// @f4 0x142aedde0
namespace f4m_142aedde0 {
void atexit_DEG_90_2();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_DEG_90_2);
}
}   // namespace f4m_142aedde0

// @f4 0x142bfdcc0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_DEG_90()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}

// @f4 0x142bfdcd0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_DEG_90_2()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
