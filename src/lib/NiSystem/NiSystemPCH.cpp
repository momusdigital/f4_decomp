// Functions of lib/NiSystem/NiSystemPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x142aeddf0
namespace f4m_142aeddf0 {
void atexit_std_Error_objects_int_System_object();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object);
}
}   // namespace f4m_142aeddf0

// @f4 0x142aede00
extern void* std_num_put_id_char;

void heap_term()
{
    std_num_put_id_char = 0;
}

// @f4 0x142aede10
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id()
{
    std_num_put_id_wchar_t = 0;
}

// @f4 0x142aede20  VC/xmemory0:627
void atexit_std_Error_objects_int_Generic_object_NiSystemPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_NiSystemPCH);
}

// @f4 0x142aede30  VC/xmemory0:627
void atexit_std_Error_objects_int_Iostream_object_NiSystemPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_NiSystemPCH);
}

// @f4 0x142aede40  VC/xmemory0:627
void atexit_std_Error_objects_int_System_object_NiSystemPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_NiSystemPCH);
}

// @f4 0x142aede50  VC/xlocmon:232
namespace ns_init_std_num_put_id_char_NiSystemPCH {
namespace std
{
class locale
{
public:
    class id
    {
    public:
        __declspec(dllimport) id(unsigned __int64 index);
    };
};
}

extern std::locale::id std_num_put_id_char;

// src: PDB 1.10.155 dynamic initializer for std::num_put<char, std::back_insert_iterator<std::string> >::id
void init_std_num_put_id_char_NiSystemPCH()
{
    std_num_put_id_char.std::locale::id::id(0);
}
}   // namespace ns_init_std_num_put_id_char_NiSystemPCH

// @f4 0x142aede70  bscore/bscoremath.h:46
extern float DEG_1_NiSystemPCH;
extern float DEG_10_NiSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_10_NiSystemPCH()
{
    DEG_10_NiSystemPCH = DEG_1_NiSystemPCH * 10.0f;
}

// @f4 0x142aede90  bscore/bscoremath.h:53
extern float DEG_1_NiSystemPCH;
extern float DEG_120_NiSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_120_NiSystemPCH()
{
    DEG_120_NiSystemPCH = DEG_1_NiSystemPCH * 120.0f;
}

// @f4 0x142aedeb0  bscore/bscoremath.h:54
extern float DEG_1_NiSystemPCH;
extern float DEG_135_NiSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_135_NiSystemPCH()
{
    DEG_135_NiSystemPCH = DEG_1_NiSystemPCH * 135.0f;
}

// @f4 0x142aeded0  bscore/bscoremath.h:55
extern float DEG_1_NiSystemPCH;
extern float DEG_150_NiSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_150_NiSystemPCH()
{
    DEG_150_NiSystemPCH = DEG_1_NiSystemPCH * 150.0f;
}

// @f4 0x142aedef0  bscore/bscoremath.h:47
// Engine globals: a cached scale is recomputed from a live value and a fixed factor.
extern float DEG_1_NiSystemPCH;   // live scale input
extern float real_41700000;   // fixed multiplier
extern float DEG_15_NiSystemPCH;   // cached output

// RecomputeCachedScale — caches the product of a live engine float and a fixed factor.
// src: reasoned name (multiplies two engine globals and stores the cached result).
void RecomputeCachedScale() {
    DEG_15_NiSystemPCH = real_41700000 * DEG_1_NiSystemPCH;
}

// @f4 0x142aedf10  bscore/bscoremath.h:56
extern float DEG_1_NiSystemPCH;
extern float DEG_180_NiSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_180_NiSystemPCH()
{
    DEG_180_NiSystemPCH = DEG_1_NiSystemPCH * 180.0f;
}

// @f4 0x142aedf30  bscore/bscoremath.h:44
extern float DEG_TO_RAD_NiSystemPCH;
extern float DEG_1_NiSystemPCH;

void init_DEG_1_NiSystemPCH()
{
    DEG_1_NiSystemPCH = DEG_TO_RAD_NiSystemPCH;
}

// @f4 0x142aedf50  bscore/bscoremath.h:57
extern float DEG_1_NiSystemPCH;
extern float DEG_270_NiSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_270_NiSystemPCH()
{
    DEG_270_NiSystemPCH = DEG_1_NiSystemPCH * 270.0f;
}

// @f4 0x142aedf70  bscore/bscoremath.h:48
extern float DEG_1_NiSystemPCH;
extern float DEG_30_NiSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_30_NiSystemPCH()
{
    DEG_30_NiSystemPCH = DEG_1_NiSystemPCH * 30.0f;
}

// @f4 0x142aedf90  bscore/bscoremath.h:58
extern float DEG_1_NiSystemPCH;
extern float DEG_360_NiSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_360_NiSystemPCH()
{
    DEG_360_NiSystemPCH = DEG_1_NiSystemPCH * 360.0f;
}

// @f4 0x142aedfb0  bscore/bscoremath.h:49
extern float DEG_1_NiSystemPCH;
extern float DEG_45_NiSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_45_NiSystemPCH()
{
    DEG_45_NiSystemPCH = DEG_1_NiSystemPCH * 45.0f;
}

// @f4 0x142aedfd0  bscore/bscoremath.h:45
extern float DEG_1_NiSystemPCH;
extern float DEG_5_NiSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_5_NiSystemPCH()
{
    DEG_5_NiSystemPCH = DEG_1_NiSystemPCH * 5.0f;
}

// @f4 0x142aedff0  bscore/bscoremath.h:50
extern float DEG_1_NiSystemPCH;
extern float DEG_60_NiSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_60_NiSystemPCH()
{
    DEG_60_NiSystemPCH = DEG_1_NiSystemPCH * 60.0f;
}

// @f4 0x142aee010  bscore/bscoremath.h:51
extern float DEG_1_NiSystemPCH;
extern float DEG_75_NiSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_75_NiSystemPCH()
{
    DEG_75_NiSystemPCH = DEG_1_NiSystemPCH * 75.0f;
}

// @f4 0x142aee030  bscore/bscoremath.h:52
extern float DEG_1_NiSystemPCH;
extern float DEG_90_NiSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_90_NiSystemPCH()
{
    DEG_90_NiSystemPCH = DEG_1_NiSystemPCH * 90.0f;
}

// @f4 0x142bfdce0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}

// @f4 0x142bfdcf0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_NiSystemPCH()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}

// @f4 0x142bfdd00
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_NiSystemPCH()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}

// @f4 0x142bfdd10
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_NiSystemPCH()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
