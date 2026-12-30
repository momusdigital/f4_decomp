// Functions of lib/NiCollision/NiCollisionPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x142af0460  VC/xmemory0:627
void atexit_std_Error_objects_int_Generic_object_NiCollisionPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_NiCollisionPCH);
}

// @f4 0x142af0470  VC/xmemory0:627
void atexit_std_Error_objects_int_Iostream_object_NiCollisionPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_NiCollisionPCH);
}

// @f4 0x142af0480  VC/xmemory0:627
void atexit_std_Error_objects_int_System_object_NiCollisionPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_NiCollisionPCH);
}

// @f4 0x142af04b0  bscore/bscoremath.h:46
extern float DEG_1_NiCollisionPCH;
extern float DEG_10_NiCollisionPCH;

// Derives one global setting from another at startup.
void init_DEG_10_NiCollisionPCH()
{
    DEG_10_NiCollisionPCH = DEG_1_NiCollisionPCH * 10.0f;
}

// @f4 0x142af04d0  bscore/bscoremath.h:53
extern float DEG_1_NiCollisionPCH;
extern float DEG_120_NiCollisionPCH;

// Derives one global setting from another at startup.
void init_DEG_120_NiCollisionPCH()
{
    DEG_120_NiCollisionPCH = DEG_1_NiCollisionPCH * 120.0f;
}

// @f4 0x142af04f0  bscore/bscoremath.h:54
extern float DEG_1_NiCollisionPCH;
extern float DEG_135_NiCollisionPCH;

// Derives one global setting from another at startup.
void init_DEG_135_NiCollisionPCH()
{
    DEG_135_NiCollisionPCH = DEG_1_NiCollisionPCH * 135.0f;
}

// @f4 0x142af0510  bscore/bscoremath.h:55
extern float DEG_1_NiCollisionPCH;
extern float DEG_150_NiCollisionPCH;

// Derives one global setting from another at startup.
void init_DEG_150_NiCollisionPCH()
{
    DEG_150_NiCollisionPCH = DEG_1_NiCollisionPCH * 150.0f;
}

// @f4 0x142af0530  bscore/bscoremath.h:47
extern float DEG_1_NiCollisionPCH;
extern float DEG_15_NiCollisionPCH;

// Derives one global setting from another at startup.
void init_DEG_15_NiCollisionPCH()
{
    DEG_15_NiCollisionPCH = DEG_1_NiCollisionPCH * 15.0f;
}

// @f4 0x142af0550  bscore/bscoremath.h:56
extern float DEG_1_NiCollisionPCH;
extern float DEG_180_NiCollisionPCH;

// Derives one global setting from another at startup.
void init_DEG_180_NiCollisionPCH()
{
    DEG_180_NiCollisionPCH = DEG_1_NiCollisionPCH * 180.0f;
}

// @f4 0x142af0570  bscore/bscoremath.h:44
extern float DEG_TO_RAD_NiCollisionPCH;
extern float DEG_1_NiCollisionPCH;

void init_DEG_1_NiCollisionPCH()
{
    DEG_1_NiCollisionPCH = DEG_TO_RAD_NiCollisionPCH;
}

// @f4 0x142af0590  bscore/bscoremath.h:57
extern float DEG_1_NiCollisionPCH;
extern float DEG_270_NiCollisionPCH;

// Derives one global setting from another at startup.
void init_DEG_270_NiCollisionPCH()
{
    DEG_270_NiCollisionPCH = DEG_1_NiCollisionPCH * 270.0f;
}

// @f4 0x142af05b0  bscore/bscoremath.h:48
extern float DEG_1_NiCollisionPCH;
extern float DEG_30_NiCollisionPCH;

// Derives one global setting from another at startup.
void init_DEG_30_NiCollisionPCH()
{
    DEG_30_NiCollisionPCH = DEG_1_NiCollisionPCH * 30.0f;
}

// @f4 0x142af05d0  bscore/bscoremath.h:58
extern float DEG_1_NiCollisionPCH;
extern float DEG_360_NiCollisionPCH;

// Derives one global setting from another at startup.
void init_DEG_360_NiCollisionPCH()
{
    DEG_360_NiCollisionPCH = DEG_1_NiCollisionPCH * 360.0f;
}

// @f4 0x142af05f0  bscore/bscoremath.h:49
extern float DEG_1_NiCollisionPCH;
extern float DEG_45_NiCollisionPCH;

// Derives one global setting from another at startup.
void init_DEG_45_NiCollisionPCH()
{
    DEG_45_NiCollisionPCH = DEG_1_NiCollisionPCH * 45.0f;
}

// @f4 0x142af0610  bscore/bscoremath.h:45
extern float DEG_1_NiCollisionPCH;
extern float DEG_5_NiCollisionPCH;

// Derives one global setting from another at startup.
void init_DEG_5_NiCollisionPCH()
{
    DEG_5_NiCollisionPCH = DEG_1_NiCollisionPCH * 5.0f;
}

// @f4 0x142af0630  bscore/bscoremath.h:50
extern float DEG_1_NiCollisionPCH;
extern float DEG_60_NiCollisionPCH;

// Derives one global setting from another at startup.
void init_DEG_60_NiCollisionPCH()
{
    DEG_60_NiCollisionPCH = DEG_1_NiCollisionPCH * 60.0f;
}

// @f4 0x142af0650  bscore/bscoremath.h:51
extern float DEG_1_NiCollisionPCH;
extern float DEG_75_NiCollisionPCH;

// Derives one global setting from another at startup.
void init_DEG_75_NiCollisionPCH()
{
    DEG_75_NiCollisionPCH = DEG_1_NiCollisionPCH * 75.0f;
}

// @f4 0x142af0670  bscore/bscoremath.h:52
extern float DEG_1_NiCollisionPCH;
extern float DEG_90_NiCollisionPCH;

// Derives one global setting from another at startup.
void init_DEG_90_NiCollisionPCH()
{
    DEG_90_NiCollisionPCH = DEG_1_NiCollisionPCH * 90.0f;
}

// @f4 0x142af06e0  gamebryo/corelibs/nicollision/nicollision.h:51
extern unsigned char NiCollisionSDMObject[];
void NiCollisionSDM_ctor(void*);

void init_NiCollisionSDMObject()
{
    NiCollisionSDM_ctor(NiCollisionSDMObject);
}

// @f4 0x142bfe170
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_NiCollisionPCH()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}

// @f4 0x142bfe180
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_NiCollisionPCH()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}

// @f4 0x142bfe190
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_NiCollisionPCH()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
