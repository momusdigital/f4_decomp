// Functions of lib/NiParticle/NiParticlePCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x142af2870  VC/xmemory0:627
void atexit_std_Error_objects_int_Generic_object_NiParticlePCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_NiParticlePCH);
}

// @f4 0x142af2880  VC/xmemory0:627
void atexit_std_Error_objects_int_Iostream_object_NiParticlePCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_NiParticlePCH);
}

// @f4 0x142af2890  VC/xmemory0:627
void atexit_std_Error_objects_int_System_object_NiParticlePCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_NiParticlePCH);
}

// @f4 0x142af28a0  VC/xlocmon:232
namespace std
{
    class locale
    {
    public:
        class id
        {
        public:
            __declspec(dllimport) id(unsigned long long) throw();
            unsigned long long _Id;
        };
    };
}

extern std::locale::id std_num_put_id_char;
extern std::locale::id std_num_put_id_wchar_t;

// src: unknown
void init_std_num_put_id_char_NiParticlePCH()
{
    new (&std_num_put_id_char) std::locale::id(0);
}

void init_std_num_put_id_wchar_t_NiParticlePCH()
{
    new (&std_num_put_id_wchar_t) std::locale::id(0);
}

// @f4 0x142af28c0  bscore/bscoremath.h:46
extern float DEG_1_NiParticlePCH;
extern float DEG_10_NiParticlePCH;

// Derives one global setting from another at startup.
void init_DEG_10_NiParticlePCH()
{
    DEG_10_NiParticlePCH = DEG_1_NiParticlePCH * 10.0f;
}

// @f4 0x142af28e0  bscore/bscoremath.h:53
extern float DEG_1_NiParticlePCH;
extern float DEG_120_NiParticlePCH;

// Derives one global setting from another at startup.
void init_DEG_120_NiParticlePCH()
{
    DEG_120_NiParticlePCH = DEG_1_NiParticlePCH * 120.0f;
}

// @f4 0x142af2900  bscore/bscoremath.h:54
extern float DEG_1_NiParticlePCH;
extern float DEG_135_NiParticlePCH;

// Derives one global setting from another at startup.
void init_DEG_135_NiParticlePCH()
{
    DEG_135_NiParticlePCH = DEG_1_NiParticlePCH * 135.0f;
}

// @f4 0x142af2920  bscore/bscoremath.h:55
extern float DEG_1_NiParticlePCH;
extern float DEG_150_NiParticlePCH;

// Derives one global setting from another at startup.
void init_DEG_150_NiParticlePCH()
{
    DEG_150_NiParticlePCH = DEG_1_NiParticlePCH * 150.0f;
}

// @f4 0x142af2940  bscore/bscoremath.h:47
extern float DEG_1_NiParticlePCH;
extern float DEG_15_NiParticlePCH;

// Derives one global setting from another at startup.
void init_DEG_15_NiParticlePCH()
{
    DEG_15_NiParticlePCH = DEG_1_NiParticlePCH * 15.0f;
}

// @f4 0x142af2960  bscore/bscoremath.h:56
extern float DEG_1_NiParticlePCH;
extern float DEG_180_NiParticlePCH;

// Derives one global setting from another at startup.
void init_DEG_180_NiParticlePCH()
{
    DEG_180_NiParticlePCH = DEG_1_NiParticlePCH * 180.0f;
}

// @f4 0x142af2980  bscore/bscoremath.h:44
extern float DEG_TO_RAD_NiParticlePCH;
extern float DEG_1_NiParticlePCH;

void init_DEG_1_NiParticlePCH()
{
    DEG_1_NiParticlePCH = DEG_TO_RAD_NiParticlePCH;
}

// @f4 0x142af29a0  bscore/bscoremath.h:57
extern float DEG_1_NiParticlePCH;
extern float DEG_270_NiParticlePCH;

// Derives one global setting from another at startup.
void init_DEG_270_NiParticlePCH()
{
    DEG_270_NiParticlePCH = DEG_1_NiParticlePCH * 270.0f;
}

// @f4 0x142af29c0  bscore/bscoremath.h:48
extern float DEG_1_NiParticlePCH;
extern float DEG_30_NiParticlePCH;

// Derives one global setting from another at startup.
void init_DEG_30_NiParticlePCH()
{
    DEG_30_NiParticlePCH = DEG_1_NiParticlePCH * 30.0f;
}

// @f4 0x142af29e0  bscore/bscoremath.h:58
extern float DEG_1_NiParticlePCH;
extern float DEG_360_NiParticlePCH;

// Derives one global setting from another at startup.
void init_DEG_360_NiParticlePCH()
{
    DEG_360_NiParticlePCH = DEG_1_NiParticlePCH * 360.0f;
}

// @f4 0x142af2a00  bscore/bscoremath.h:49
extern float DEG_1_NiParticlePCH;  // src: PDB 1.10.155 (DEG_1)
extern float DEG_45_NiParticlePCH;  // src: PDB 1.10.155 (DEG_45)

// dynamic initializer for 'DEG_45'  // src: PDB 1.10.155
void init_DEG_45_NiParticlePCH() {
    DEG_45_NiParticlePCH = DEG_1_NiParticlePCH * 45.0f;
}

// @f4 0x142af2a20  bscore/bscoremath.h:45
extern float DEG_1_NiParticlePCH;
extern float DEG_5_NiParticlePCH;

// Derives one global setting from another at startup.
void init_DEG_5_NiParticlePCH()
{
    DEG_5_NiParticlePCH = DEG_1_NiParticlePCH * 5.0f;
}

// @f4 0x142af2a40  bscore/bscoremath.h:50
extern float DEG_60_NiParticlePCH;
extern float DEG_1_NiParticlePCH;

void init_DEG_60_NiParticlePCH()
{
    DEG_60_NiParticlePCH = DEG_1_NiParticlePCH * 6e+01f;
}

// @f4 0x142af2a60  bscore/bscoremath.h:51
extern float DEG_75_NiParticlePCH;
extern float DEG_1_NiParticlePCH;

void init_DEG_75_NiParticlePCH()
{
    DEG_75_NiParticlePCH = DEG_1_NiParticlePCH * 75.0f;
}

// @f4 0x142af2a80  bscore/bscoremath.h:52
extern float DEG_90_NiParticlePCH;
extern float DEG_1_NiParticlePCH;

void init_DEG_90_NiParticlePCH()
{
    DEG_90_NiParticlePCH = DEG_1_NiParticlePCH * 9e+01f;
}

// @f4 0x142af2aa0  gamebryo/corelibs/niparticle/niparticle.h:25
extern unsigned char NiParticleSDMObject_NiParticlePCH[];
void NiParticleSDM_ctor(void*);

void init_NiParticleSDMObject_NiParticlePCH()
{
    NiParticleSDM_ctor(NiParticleSDMObject_NiParticlePCH);
}

// @f4 0x142bfe290
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_NiParticlePCH()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}

// @f4 0x142bfe2a0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_NiParticlePCH()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}

// @f4 0x142bfe2b0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_NiParticlePCH()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
