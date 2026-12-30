// Functions of lib/BSPathfinding/BSPathfindingPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <locale>
#include <new>
#include <intrin.h>

// @f4 0x142b3fd70  VC/xmemory0:627
void atexit_std_Error_objects_int_Generic_object_BSPathfindingPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_BSPathfindingPCH);
}

// @f4 0x142b3fd80  VC/xmemory0:627
void atexit_std_Error_objects_int_Iostream_object_BSPathfindingPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_BSPathfindingPCH);
}

// @f4 0x142b3fd90  VC/xmemory0:627
void atexit_std_Error_objects_int_System_object_BSPathfindingPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_BSPathfindingPCH);
}

// @f4 0x142b3fda0  VC/xlocmon:232
extern std::locale::id std_num_put_id_char;
extern std::locale::id std_num_put_id_wchar_t;

typedef void (*InitIdFn)(std::locale::id*, unsigned __int64);
extern InitIdFn imp_0id_locale_std_QEAA_K_Z;

void init_std_num_put_id_char_BSPathfindingPCH()
{
    imp_0id_locale_std_QEAA_K_Z(&std_num_put_id_char, 0);
}

void init_std_num_put_id_char_BSPathfindingPCH_alt()
{
    imp_0id_locale_std_QEAA_K_Z(&std_num_put_id_wchar_t, 0);
}

// @f4 0x142b3fdc0  bscore/bscoremath.h:46
extern float DEG_1_BSPathfindingPCH;
extern float real_41200000;
extern float DEG_10_BSPathfindingPCH;

void init_DEG_10_BSPathfindingPCH()
{
	DEG_10_BSPathfindingPCH = real_41200000 * DEG_1_BSPathfindingPCH;
}

// @f4 0x142b3fde0  bscore/bscoremath.h:53
extern float DEG_1_BSPathfindingPCH;
extern float real_42f00000;
extern float DEG_120_BSPathfindingPCH;

void init_DEG_120_BSPathfindingPCH()
{
	DEG_120_BSPathfindingPCH = real_42f00000 * DEG_1_BSPathfindingPCH;
}

// @f4 0x142b3fe00  bscore/bscoremath.h:54
extern float DEG_1_BSPathfindingPCH;
extern float real_43070000;
extern float DEG_135_BSPathfindingPCH;

void init_DEG_135_BSPathfindingPCH()
{
	DEG_135_BSPathfindingPCH = real_43070000 * DEG_1_BSPathfindingPCH;
}

// @f4 0x142b3fe20  bscore/bscoremath.h:55
extern float DEG_1_BSPathfindingPCH;
extern float real_43160000;
extern float DEG_150_BSPathfindingPCH;

void init_DEG_150_BSPathfindingPCH()
{
	DEG_150_BSPathfindingPCH = real_43160000 * DEG_1_BSPathfindingPCH;
}

// @f4 0x142b3fe40  bscore/bscoremath.h:47
extern float DEG_1_BSPathfindingPCH;
extern float real_41700000;
extern float DEG_15_BSPathfindingPCH;

void init_DEG_15_BSPathfindingPCH()
{
	DEG_15_BSPathfindingPCH = real_41700000 * DEG_1_BSPathfindingPCH;
}

// @f4 0x142b3fe60  bscore/bscoremath.h:56
extern float DEG_1_BSPathfindingPCH;
extern float real_43340000;
extern float DEG_180_BSPathfindingPCH;

void init_DEG_180_BSPathfindingPCH()
{
	DEG_180_BSPathfindingPCH = real_43340000 * DEG_1_BSPathfindingPCH;
}

// @f4 0x142b3fe80  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BSPathfindingPCH;
extern float DEG_1_BSPathfindingPCH;

void init_DEG_1_BSPathfindingPCH()
{
    DEG_1_BSPathfindingPCH = DEG_TO_RAD_BSPathfindingPCH;
}

// @f4 0x142b3fea0  bscore/bscoremath.h:57
extern float DEG_1_BSPathfindingPCH;
extern float real_43870000;
extern float DEG_270_BSPathfindingPCH;

void init_DEG_270_BSPathfindingPCH()
{
	DEG_270_BSPathfindingPCH = real_43870000 * DEG_1_BSPathfindingPCH;
}

// @f4 0x142b3fec0  bscore/bscoremath.h:48
extern float DEG_1_BSPathfindingPCH;
extern float real_41f00000;
extern float DEG_30_BSPathfindingPCH;

void init_DEG_30_BSPathfindingPCH()
{
	DEG_30_BSPathfindingPCH = real_41f00000 * DEG_1_BSPathfindingPCH;
}

// @f4 0x142b3fee0  bscore/bscoremath.h:58
extern float DEG_1_BSPathfindingPCH;
extern float real_43b40000;
extern float DEG_360_BSPathfindingPCH;

void init_DEG_360_BSPathfindingPCH()
{
	DEG_360_BSPathfindingPCH = real_43b40000 * DEG_1_BSPathfindingPCH;
}

// @f4 0x142b3ff00  bscore/bscoremath.h:49
extern float DEG_1_BSPathfindingPCH;
extern float real_42340000;
extern float DEG_45_BSPathfindingPCH;

void init_DEG_45_BSPathfindingPCH()
{
	DEG_45_BSPathfindingPCH = real_42340000 * DEG_1_BSPathfindingPCH;
}

// @f4 0x142b3ff20  bscore/bscoremath.h:45
extern float DEG_1_BSPathfindingPCH;
extern float real_40a00000;
extern float DEG_5_BSPathfindingPCH;

void init_DEG_5_BSPathfindingPCH()
{
	DEG_5_BSPathfindingPCH = real_40a00000 * DEG_1_BSPathfindingPCH;
}

// @f4 0x142b3ff40  bscore/bscoremath.h:50
extern float DEG_1_BSPathfindingPCH;
extern float real_42700000;
extern float DEG_60_BSPathfindingPCH;

void init_DEG_60_BSPathfindingPCH()
{
	DEG_60_BSPathfindingPCH = real_42700000 * DEG_1_BSPathfindingPCH;
}

// @f4 0x142b3ff60  bscore/bscoremath.h:51
extern float DEG_1_BSPathfindingPCH;
extern float real_42960000;
extern float DEG_75_BSPathfindingPCH;

void init_DEG_75_BSPathfindingPCH()
{
	DEG_75_BSPathfindingPCH = real_42960000 * DEG_1_BSPathfindingPCH;
}

// @f4 0x142b3ff80  bscore/bscoremath.h:52
extern float DEG_1_BSPathfindingPCH;
extern float real_42b40000;
extern float DEG_90_BSPathfindingPCH;

void init_DEG_90_BSPathfindingPCH()
{
	DEG_90_BSPathfindingPCH = real_42b40000 * DEG_1_BSPathfindingPCH;
}

// @f4 0x142c03ed0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_BSPathfindingPCH()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}

// @f4 0x142c03ee0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_BSPathfindingPCH()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}

// @f4 0x142c03ef0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_BSPathfindingPCH()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
