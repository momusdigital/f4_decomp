// Functions of lib/BSMovie/BSMoviePCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xlocale>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142b382e0  VC/xmemory0:627
void atexit_std_Error_objects_int_Generic_object_BSMoviePCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_BSMoviePCH);
}

// @f4 0x142b382f0  VC/xmemory0:627
void atexit_std_Error_objects_int_Iostream_object_BSMoviePCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_BSMoviePCH);
}

// @f4 0x142b38300  VC/xmemory0:627
void atexit_std_Error_objects_int_System_object_BSMoviePCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_BSMoviePCH);
}

// @f4 0x142b38310  VC/xlocmon:232
extern std::locale::id std_num_put_id_char;
extern std::locale::id std_num_put_id_wchar_t;

// src: Imported std::locale::id constructor.
extern std::locale::id* (*const PTR)(std::locale::id* facetId, size_t value);

void init_std_num_put_id_char_BSMoviePCH()
{
    PTR(&std_num_put_id_char, 0);
}

void init_std_num_put_id_wchar_t_BSMoviePCH()
{
    PTR(&std_num_put_id_wchar_t, 0);
}

// @f4 0x142b38330  bscore/bscoremath.h:46
extern float DEG_1_BSMoviePCH;
extern float real_41200000;
extern float DEG_10_BSMoviePCH;

void init_DEG_10_BSMoviePCH()
{
	DEG_10_BSMoviePCH = real_41200000 * DEG_1_BSMoviePCH;
}

// @f4 0x142b38350  bscore/bscoremath.h:53
extern float DEG_1_BSMoviePCH;
extern float real_42f00000;
extern float DEG_120_BSMoviePCH;

void init_DEG_120_BSMoviePCH()
{
	DEG_120_BSMoviePCH = real_42f00000 * DEG_1_BSMoviePCH;
}

// @f4 0x142b38370  bscore/bscoremath.h:54
extern float DEG_1_BSMoviePCH;
extern float real_43070000;
extern float DEG_135_BSMoviePCH;

void init_DEG_135_BSMoviePCH()
{
	DEG_135_BSMoviePCH = real_43070000 * DEG_1_BSMoviePCH;
}

// @f4 0x142b38390  bscore/bscoremath.h:55
extern float DEG_1_BSMoviePCH;
extern float real_43160000;
extern float DEG_150_BSMoviePCH;

void init_DEG_150_BSMoviePCH()
{
	DEG_150_BSMoviePCH = real_43160000 * DEG_1_BSMoviePCH;
}

// @f4 0x142b383b0  bscore/bscoremath.h:47
extern float DEG_1_BSMoviePCH;
extern float real_41700000;
extern float DEG_15_BSMoviePCH;

void init_DEG_15_BSMoviePCH()
{
	DEG_15_BSMoviePCH = real_41700000 * DEG_1_BSMoviePCH;
}

// @f4 0x142b383d0  bscore/bscoremath.h:56
extern float DEG_1_BSMoviePCH;
extern float real_43340000;
extern float DEG_180_BSMoviePCH;

void init_DEG_180_BSMoviePCH()
{
	DEG_180_BSMoviePCH = real_43340000 * DEG_1_BSMoviePCH;
}

// @f4 0x142b383f0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BSMoviePCH;
extern float DEG_1_BSMoviePCH;

void init_DEG_1_BSMoviePCH()
{
    DEG_1_BSMoviePCH = DEG_TO_RAD_BSMoviePCH;
}

// @f4 0x142b38410  bscore/bscoremath.h:57
extern float DEG_1_BSMoviePCH;
extern float real_43870000;
extern float DEG_270_BSMoviePCH;

void init_DEG_270_BSMoviePCH()
{
	DEG_270_BSMoviePCH = real_43870000 * DEG_1_BSMoviePCH;
}

// @f4 0x142b38430  bscore/bscoremath.h:48
extern float DEG_1_BSMoviePCH;
extern float real_41f00000;
extern float DEG_30_BSMoviePCH;

void init_DEG_30_BSMoviePCH()
{
	DEG_30_BSMoviePCH = real_41f00000 * DEG_1_BSMoviePCH;
}

// @f4 0x142b38450  bscore/bscoremath.h:58
extern float DEG_1_BSMoviePCH;
extern float real_43b40000;
extern float DEG_360_BSMoviePCH;

void init_DEG_360_BSMoviePCH()
{
	DEG_360_BSMoviePCH = real_43b40000 * DEG_1_BSMoviePCH;
}

// @f4 0x142b38470  bscore/bscoremath.h:49
extern float DEG_1_BSMoviePCH;
extern float real_42340000;
extern float DEG_45_BSMoviePCH;

void init_DEG_45_BSMoviePCH()
{
	DEG_45_BSMoviePCH = real_42340000 * DEG_1_BSMoviePCH;
}

// @f4 0x142b38490  bscore/bscoremath.h:45
extern float DEG_1_BSMoviePCH;
extern float real_40a00000;
extern float DEG_5_BSMoviePCH;

void init_DEG_5_BSMoviePCH()
{
	DEG_5_BSMoviePCH = real_40a00000 * DEG_1_BSMoviePCH;
}

// @f4 0x142b384b0  bscore/bscoremath.h:50
extern float DEG_1_BSMoviePCH;
extern float real_42700000;
extern float DEG_60_BSMoviePCH;

void init_DEG_60_BSMoviePCH()
{
	DEG_60_BSMoviePCH = real_42700000 * DEG_1_BSMoviePCH;
}

// @f4 0x142b384d0  bscore/bscoremath.h:51
extern float DEG_1_BSMoviePCH;
extern float real_42960000;
extern float DEG_75_BSMoviePCH;

void init_DEG_75_BSMoviePCH()
{
	DEG_75_BSMoviePCH = real_42960000 * DEG_1_BSMoviePCH;
}

// @f4 0x142b384f0  bscore/bscoremath.h:52
extern float DEG_1_BSMoviePCH;
extern float real_42b40000;
extern float DEG_90_BSMoviePCH;

void init_DEG_90_BSMoviePCH()
{
	DEG_90_BSMoviePCH = real_42b40000 * DEG_1_BSMoviePCH;
}

// @f4 0x142c01d40
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_BSMoviePCH()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}

// @f4 0x142c01d50
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_BSMoviePCH()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}

// @f4 0x142c01d60
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_BSMoviePCH()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
