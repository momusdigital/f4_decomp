// Functions of lib/BSSystemMonitor/BSSystemMonitorPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x142b505f0  VC/xmemory0:627
namespace ns_init_std_Error_objects_int_Generic_object_BSSystemMonitorPCH {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_Generic_object_BSSystemMonitorPCH();

void init_std_Error_objects_int_Generic_object_BSSystemMonitorPCH()
{
    atexit_atonexit(atexit_std_Error_objects_int_Generic_object_BSSystemMonitorPCH);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_BSSystemMonitorPCH

// @f4 0x142b50600  VC/xmemory0:627
namespace ns_init_std_Error_objects_int_Iostream_object_BSSystemMonitorPCH {
void atexit_atonexit(void* object);
extern char atexit_std_Error_objects_int_Iostream_object_BSSystemMonitorPCH;

void init_std_Error_objects_int_Iostream_object_BSSystemMonitorPCH()
{
    atexit_atonexit(&atexit_std_Error_objects_int_Iostream_object_BSSystemMonitorPCH);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_BSSystemMonitorPCH

// @f4 0x142b50610  VC/xmemory0:627
namespace ns_init_std_Error_objects_int_System_object_BSSystemMonitorPCH {
void atexit_atonexit(void* object);
extern char atexit_std_Error_objects_int_System_object_BSSystemMonitorPCH;

void init_std_Error_objects_int_System_object_BSSystemMonitorPCH()
{
    atexit_atonexit(&atexit_std_Error_objects_int_System_object_BSSystemMonitorPCH);
}
}   // namespace ns_init_std_Error_objects_int_System_object_BSSystemMonitorPCH

// @f4 0x142b50620  VC/xlocmon:232
// std::locale::id with dllimport constructor to force DLL import calls.
// src: PDB 1.10.155
namespace std {
    class locale {
    public:
        class id {
        public:
            __declspec(dllimport) __declspec(nothrow) id(unsigned __int64);
        };
    };
}

// Two adjacent facet id stamps built by the standard library's id constructor.
// Declared as unsigned char[] per DECLS.txt; the real type is std::locale::id.
extern unsigned char std_num_put_id_char[];
extern unsigned char std_num_put_id_wchar_t[];

// Dynamic initializer for 'std::num_put<char,std::back_insert_iterator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::id'
// src: PDB 1.10.155
void init_std_num_put_id_char_BSSystemMonitorPCH()
{
    new (std_num_put_id_char) std::locale::id(0);
}

// @f4 0x142b50640  bscore/bscoremath.h:46
extern float DEG_1_BSSystemMonitorPCH;
extern float real_41200000;
extern float DEG_10_BSSystemMonitorPCH;

void init_DEG_10_BSSystemMonitorPCH()
{
	DEG_10_BSSystemMonitorPCH = real_41200000 * DEG_1_BSSystemMonitorPCH;
}

// @f4 0x142b50660  bscore/bscoremath.h:53
namespace ns_init_DEG_120_BSSystemMonitorPCH {
extern float DEG_1_BSSystemMonitorPCH;
extern float real_42f00000;
extern float DEG_120_BSSystemMonitorPCH;

void init_DEG_120_BSSystemMonitorPCH()
{
	DEG_120_BSSystemMonitorPCH = real_42f00000 * DEG_1_BSSystemMonitorPCH;
}
}   // namespace ns_init_DEG_120_BSSystemMonitorPCH

// @f4 0x142b50680  bscore/bscoremath.h:54
namespace ns_init_DEG_135_BSSystemMonitorPCH {
extern float DEG_1_BSSystemMonitorPCH;
extern float real_43070000;
extern float DEG_135_BSSystemMonitorPCH;

void init_DEG_135_BSSystemMonitorPCH()
{
	DEG_135_BSSystemMonitorPCH = real_43070000 * DEG_1_BSSystemMonitorPCH;
}
}   // namespace ns_init_DEG_135_BSSystemMonitorPCH

// @f4 0x142b506a0  bscore/bscoremath.h:55
namespace ns_init_DEG_150_BSSystemMonitorPCH {
extern float DEG_1_BSSystemMonitorPCH;
extern float real_43160000;
extern float DEG_150_BSSystemMonitorPCH;

void init_DEG_150_BSSystemMonitorPCH()
{
	DEG_150_BSSystemMonitorPCH = real_43160000 * DEG_1_BSSystemMonitorPCH;
}
}   // namespace ns_init_DEG_150_BSSystemMonitorPCH

// @f4 0x142b506c0  bscore/bscoremath.h:47
extern float DEG_1_BSSystemMonitorPCH;
extern float real_41700000;
extern float DEG_15_BSSystemMonitorPCH;

void init_DEG_15_BSSystemMonitorPCH()
{
	DEG_15_BSSystemMonitorPCH = real_41700000 * DEG_1_BSSystemMonitorPCH;
}

// @f4 0x142b506e0  bscore/bscoremath.h:56
namespace ns_init_DEG_180_BSSystemMonitorPCH {
extern float DEG_1_BSSystemMonitorPCH;
extern float real_43340000;
extern float DEG_180_BSSystemMonitorPCH;

void init_DEG_180_BSSystemMonitorPCH()
{
	DEG_180_BSSystemMonitorPCH = real_43340000 * DEG_1_BSSystemMonitorPCH;
}
}   // namespace ns_init_DEG_180_BSSystemMonitorPCH

// @f4 0x142b50700  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BSSystemMonitorPCH {
extern float DEG_TO_RAD_BSSystemMonitorPCH;
extern float DEG_1_BSSystemMonitorPCH;

void init_DEG_1_BSSystemMonitorPCH()
{
    DEG_1_BSSystemMonitorPCH = DEG_TO_RAD_BSSystemMonitorPCH;
}
}   // namespace ns_init_DEG_1_BSSystemMonitorPCH

// @f4 0x142b50720  bscore/bscoremath.h:57
namespace ns_init_DEG_270_BSSystemMonitorPCH {
extern float DEG_1_BSSystemMonitorPCH;
extern float real_43870000;
extern float DEG_270_BSSystemMonitorPCH;

void init_DEG_270_BSSystemMonitorPCH()
{
	DEG_270_BSSystemMonitorPCH = real_43870000 * DEG_1_BSSystemMonitorPCH;
}
}   // namespace ns_init_DEG_270_BSSystemMonitorPCH

// @f4 0x142b50740  bscore/bscoremath.h:48
extern float DEG_1_BSSystemMonitorPCH;
extern float real_41f00000;
extern float DEG_30_BSSystemMonitorPCH;

void init_DEG_30_BSSystemMonitorPCH()
{
	DEG_30_BSSystemMonitorPCH = real_41f00000 * DEG_1_BSSystemMonitorPCH;
}

// @f4 0x142b50760  bscore/bscoremath.h:58
namespace ns_init_DEG_360_BSSystemMonitorPCH {
extern float DEG_1_BSSystemMonitorPCH;
extern float real_43b40000;
extern float DEG_360_BSSystemMonitorPCH;

void init_DEG_360_BSSystemMonitorPCH()
{
	DEG_360_BSSystemMonitorPCH = real_43b40000 * DEG_1_BSSystemMonitorPCH;
}
}   // namespace ns_init_DEG_360_BSSystemMonitorPCH

// @f4 0x142b50780  bscore/bscoremath.h:49
namespace ns_init_DEG_45_BSSystemMonitorPCH {
extern float DEG_1_BSSystemMonitorPCH;
extern float real_42340000;
extern float DEG_45_BSSystemMonitorPCH;

void init_DEG_45_BSSystemMonitorPCH()
{
	DEG_45_BSSystemMonitorPCH = real_42340000 * DEG_1_BSSystemMonitorPCH;
}
}   // namespace ns_init_DEG_45_BSSystemMonitorPCH

// @f4 0x142b507a0  bscore/bscoremath.h:45
namespace ns_init_DEG_5_BSSystemMonitorPCH {
extern float DEG_1_BSSystemMonitorPCH;
extern float real_40a00000;
extern float DEG_5_BSSystemMonitorPCH;

void init_DEG_5_BSSystemMonitorPCH()
{
	DEG_5_BSSystemMonitorPCH = real_40a00000 * DEG_1_BSSystemMonitorPCH;
}
}   // namespace ns_init_DEG_5_BSSystemMonitorPCH

// @f4 0x142b507c0  bscore/bscoremath.h:50
extern float DEG_1_BSSystemMonitorPCH;
extern float real_42700000;
extern float DEG_60_BSSystemMonitorPCH;

void init_DEG_60_BSSystemMonitorPCH()
{
	DEG_60_BSSystemMonitorPCH = real_42700000 * DEG_1_BSSystemMonitorPCH;
}

// @f4 0x142b507e0  bscore/bscoremath.h:51
namespace ns_init_DEG_75_BSSystemMonitorPCH {
extern float DEG_1_BSSystemMonitorPCH;
extern float real_42960000;
extern float DEG_75_BSSystemMonitorPCH;

void init_DEG_75_BSSystemMonitorPCH()
{
	DEG_75_BSSystemMonitorPCH = real_42960000 * DEG_1_BSSystemMonitorPCH;
}
}   // namespace ns_init_DEG_75_BSSystemMonitorPCH

// @f4 0x142b50800  bscore/bscoremath.h:52
namespace ns_init_DEG_90_BSSystemMonitorPCH {
extern float DEG_1_BSSystemMonitorPCH;
extern float real_42b40000;
extern float DEG_90_BSSystemMonitorPCH;

void init_DEG_90_BSSystemMonitorPCH()
{
	DEG_90_BSSystemMonitorPCH = real_42b40000 * DEG_1_BSSystemMonitorPCH;
}
}   // namespace ns_init_DEG_90_BSSystemMonitorPCH

// @f4 0x142c0bcb0
namespace ns_atexit_std_Error_objects_int_Generic_object_BSSystemMonitorPCH {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_BSSystemMonitorPCH()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_BSSystemMonitorPCH

// @f4 0x142c0bcc0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_BSSystemMonitorPCH()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}

// @f4 0x142c0bcd0
namespace ns_atexit_std_Error_objects_int_System_object_BSSystemMonitorPCH {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_BSSystemMonitorPCH()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_BSSystemMonitorPCH
