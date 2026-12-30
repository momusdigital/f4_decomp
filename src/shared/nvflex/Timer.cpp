// Functions of shared/nvflex/Timer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <vector>
#include <algorithm>
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdexcept>
#include <new>
#include <xutility>
#include <stdlib.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "shared/Less.h"
#include "shared/ManagedObject.h"

// @f4 0x1402714c0  shared/nvflex/timer.cpp:40
namespace ns_NVFlex_setupTimer {
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(long long* lpFrequency);
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(long long* lpPerformanceCount);
extern "C" double real_408f400000000000;
extern "C" long long NVFlex_win_ticks_per_sec;
extern "C" long long NVFlex_win_PerformanceTimerStart;
extern "C" double NVFlex_win_msecs_per_tick;

extern "C" void NVFlex_setupTimer()
{
    QueryPerformanceFrequency(&NVFlex_win_ticks_per_sec);
    QueryPerformanceCounter(&NVFlex_win_PerformanceTimerStart);
    double freq = static_cast<double>(NVFlex_win_ticks_per_sec);
    double result = real_408f400000000000 / freq;
    float f = static_cast<float>(result);
    NVFlex_win_msecs_per_tick = static_cast<double>(f);
}
}   // namespace ns_NVFlex_setupTimer

// @f4 0x140271510  shared/nvflex/timer.cpp:48
namespace ns_NVFlex_getTimeDouble {
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(int64_t* frequency);
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(int64_t* count);

extern bool NVFlex_timerInitialized;           // timer initialised
extern int64_t NVFlex_win_ticks_per_sec;        // counter frequency
extern double NVFlex_win_msecs_per_tick;         // seconds per counter tick
extern int64_t NVFlex_win_PerformanceTimerStart;        // counter value at initialisation
extern const double real_408f400000000000;   // 1.0

// Seconds elapsed since the first call, from the high-resolution performance counter.
double NVFlex_getTimeDouble()
{
    if (!NVFlex_timerInitialized)
    {
        NVFlex_timerInitialized = true;
        QueryPerformanceFrequency(&NVFlex_win_ticks_per_sec);
        QueryPerformanceCounter(&NVFlex_win_PerformanceTimerStart);
        NVFlex_win_msecs_per_tick = static_cast<float>(real_408f400000000000 / static_cast<double>(NVFlex_win_ticks_per_sec));
    }
    int64_t time;
    QueryPerformanceCounter(&time);
    return static_cast<double>(time - NVFlex_win_PerformanceTimerStart) * NVFlex_win_msecs_per_tick;
}
}   // namespace ns_NVFlex_getTimeDouble

// @f4 0x1402715e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Timer_lambda_b2b9f7d5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool Timer_lambda_b2b9f7d5_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_Timer_lambda_b2b9f7d5_operator_call

// @f4 0x140271660  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Timer_lambda_77986f5c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool Timer_lambda_77986f5c_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_Timer_lambda_77986f5c_operator_call

// @f4 0x1402716f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Timer_lambda_6a5ec10b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Timer_lambda_6a5ec10b_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_Timer_lambda_6a5ec10b_operator_call

// @f4 0x140271740  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Timer_lambda_6a5ec10b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Timer_lambda_6a5ec10b_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_Timer_lambda_6a5ec10b_helper_func_cdecl

// @f4 0x1402717c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Timer_lambda_e6da2d7a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool Timer_lambda_e6da2d7a_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Timer_lambda_e6da2d7a_operator_call

// @f4 0x1402717e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Timer_lambda_e6da2d7a_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool Timer_lambda_e6da2d7a_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Timer_lambda_e6da2d7a_helper_func_cdecl

// @f4 0x140271850  VC/algorithm:2571
namespace ns_std_Adjust_heap_char_int64_char_NVFlex_printTimerInfo_6_compCharStar {
void std_Adjust_heap_char_int64_char_NVFlex_printTimerInfo_6_compCharStar(const char** _First, ptrdiff_t _Hole, ptrdiff_t _Bottom, const char* const& _Val)
{
    const ptrdiff_t top = _Hole;
    ptrdiff_t rightChild = 2 * _Hole + 2;
    for (; rightChild < _Bottom; rightChild = 2 * rightChild + 2)
    {
        if (strcmp(_First[rightChild], _First[rightChild - 1]) < 0)
            --rightChild;
        _First[_Hole] = _First[rightChild];
        _Hole = rightChild;
    }

    if (rightChild == _Bottom)
    {
        _First[_Hole] = _First[_Bottom - 1];
        _Hole = _Bottom - 1;
    }

    for (ptrdiff_t parent = (_Hole - 1) / 2; top < _Hole; parent = (_Hole - 1) / 2)
    {
        if (strcmp(_First[parent], _Val) >= 0)
            break;
        _First[_Hole] = _First[parent];
        _Hole = parent;
    }

    _First[_Hole] = _Val;
}
}   // namespace ns_std_Adjust_heap_char_int64_char_NVFlex_printTimerInfo_6_compCharStar

// @f4 0x140271950  VC/xmemory0:22
namespace ns_std_Allocate_char_Timer {
// std_Allocate_char_Timer: allocates room for a_count 8-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_char_Timer(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_char_Timer

// @f4 0x1402719f0  VC/algorithm:3710
namespace ns_std_Insertion_sort1_char_NVFlex_printTimerInfo_6_compCharStar_char {
struct compCharStar
{
	bool operator()(char const* a, char const* b) const
	{
		return strcmp(a, b) < 0;
	}
};

// src: PC_PDB_2019 0x1402719f0
template void std::_Insertion_sort1<char const**, compCharStar, char const*>(char const**, char const**, compCharStar, char const**);
}   // namespace ns_std_Insertion_sort1_char_NVFlex_printTimerInfo_6_compCharStar_char

// @f4 0x140271b20  VC/algorithm:3736
namespace ns_std_Insertion_sort_char_NVFlex_printTimerInfo_6_compCharStar {
struct compCharStar {};
extern void std_Insertion_sort1_char_NVFlex_printTimerInfo_6_compCharStar_char(const char** first, const char** last, compCharStar predicate, const char*);

void std_Insertion_sort_char_NVFlex_printTimerInfo_6_compCharStar(const char** _First, const char** _Last, compCharStar _Pred)
{
    std_Insertion_sort1_char_NVFlex_printTimerInfo_6_compCharStar_char(_First, _Last, _Pred, 0);
}
}   // namespace ns_std_Insertion_sort_char_NVFlex_printTimerInfo_6_compCharStar

// @f4 0x140271b40  VC/algorithm:2664
namespace ns_std_Make_heap_char_int64_char_NVFlex_printTimerInfo_6_compCharStar {
// std::_Make_heap over const char*, sifting timer names with a strcmp comparator.
void std_Make_heap_char_int64_char_NVFlex_printTimerInfo_6_compCharStar(const char** _First, const char** _Last, __int64* _Pred)	// src: PDB 1.10.155
{
	(void)_Pred;
	__int64 bottom = _Last - _First;
	for (__int64 hole = bottom / 2; hole > 0; )
	{
		--hole;
		const char* value = _First[hole];

		__int64 top = hole;
		__int64 second = hole;
		__int64 idx = 2 * hole + 2;
		for (; idx < bottom; idx = 2 * idx + 2)
		{
			if (strcmp(_First[idx], _First[idx - 1]) < 0)
				--idx;
			_First[second] = _First[idx];
			second = idx;
		}
		if (idx == bottom)
		{
			_First[second] = _First[bottom - 1];
			second = bottom - 1;
		}

		for (__int64 parent = (second - 1) / 2;
			top < second && strcmp(_First[parent], value) < 0;
			parent = (second - 1) / 2)
		{
			_First[second] = _First[parent];
			second = parent;
		}
		_First[second] = value;
	}
}
}   // namespace ns_std_Make_heap_char_int64_char_NVFlex_printTimerInfo_6_compCharStar

// @f4 0x140271c80  VC/algorithm:3743
namespace ns_std_Med3_char_NVFlex_printTimerInfo_6_compCharStar {
// Median-of-three C-string helper matching std::_Med3 with strcmp comparator.
void std_Med3_char_NVFlex_printTimerInfo_6_compCharStar(const char** _First, const char** _Mid, const char** _Last)
{
    if (strcmp(*_Mid, *_First) < 0)
    {
        const char* tmp = *_Mid;
        *_Mid = *_First;
        *_First = tmp;
    }
    if (strcmp(*_Last, *_Mid) < 0)
    {
        const char* tmp = *_Last;
        *_Last = *_Mid;
        *_Mid = tmp;
        if (strcmp(*_Mid, *_First) < 0)
        {
            const char* tmp2 = *_Mid;
            *_Mid = *_First;
            *_First = tmp2;
        }
    }
}
}   // namespace ns_std_Med3_char_NVFlex_printTimerInfo_6_compCharStar

// @f4 0x140271d50  VC/algorithm:3757
namespace ns_std_Median_char_NVFlex_printTimerInfo_6_compCharStar {
// src: reasoned name unknown; kept as the placeholder.
// Median-of-nine pivot selection for sorting C strings (the standard library's _Median shape).

struct compCharStar
{
    bool caseSensitive;
};

void std_Med3_char_NVFlex_printTimerInfo_6_compCharStar(const char** first, const char** mid, const char** last, compCharStar pred);

void std_Median_char_NVFlex_printTimerInfo_6_compCharStar(const char** _First, const char** _Mid, const char** _Last, compCharStar _Pred)
{
    compCharStar local = _Pred;
    if (40 < _Last - _First)
    {
        size_t step = (_Last - _First + 1) / 8;
        std_Med3_char_NVFlex_printTimerInfo_6_compCharStar(_First, _First + step, _First + 2 * step, local);
        std_Med3_char_NVFlex_printTimerInfo_6_compCharStar(_Mid - step, _Mid, _Mid + step, local);
        std_Med3_char_NVFlex_printTimerInfo_6_compCharStar(_Last - 2 * step, _Last - step, _Last, local);
        std_Med3_char_NVFlex_printTimerInfo_6_compCharStar(_First + step, _Mid, _Last - step, local);
    }
    else
    {
        std_Med3_char_NVFlex_printTimerInfo_6_compCharStar(_First, _Mid, _Last, local);
    }
}
}   // namespace ns_std_Median_char_NVFlex_printTimerInfo_6_compCharStar

// @f4 0x140271e50  VC/xutility:2592
namespace ns_std_Move_backward_char_char_Timer {
// src: copies eight-byte entries and returns the start of the destination range.
uint64_t* CopyEntriesBackward(const uint64_t* _First, const uint64_t* _Last, uint64_t* _Dest)
{
    return std::copy_backward(_First, _Last, _Dest);
}
}   // namespace ns_std_Move_backward_char_char_Timer

// @f4 0x140271e80  VC/xutility:2581
namespace ns_std_Move_backward_char_char_Scalar_ptr_iterator_tag {
// src: copies eight-byte entries and returns the start of the destination range.
uint64_t* CopyEntriesBackward(const uint64_t* _First, const uint64_t* _Last, uint64_t* _Dest)
{
    return std::copy_backward(_First, _Last, _Dest);
}
}   // namespace ns_std_Move_backward_char_char_Scalar_ptr_iterator_tag

// @f4 0x140271eb0  VC/algorithm:2616
namespace ns_std_Pop_heap_char_NVFlex_printTimerInfo_6_compCharStar {
uint64_t std_Adjust_heap_char_int64_char_NVFlex_printTimerInfo_6_compCharStar(uint64_t, uint32_t, uint64_t, uint64_t, uint8_t);

uint64_t std_Pop_heap_char_NVFlex_printTimerInfo_6_compCharStar(uint64_t _First, uint64_t _Last, uint64_t _Pred)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(_Last - 0x8);
    outputValue1 = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(_First);
    *reinterpret_cast<uint64_t*>(_Last - 0x8) = value3;
    const uint64_t callResult1 = std_Adjust_heap_char_int64_char_NVFlex_printTimerInfo_6_compCharStar(_First, 0, static_cast<uint64_t>((static_cast<int64_t>(((_Last - _First) - 8)) >> 3)), reinterpret_cast<uintptr_t>(&outputValue1), static_cast<uint8_t>(_Pred));
    return callResult1;
}
}   // namespace ns_std_Pop_heap_char_NVFlex_printTimerInfo_6_compCharStar

// @f4 0x140271ef0  VC/algorithm:2597
namespace ns_std_Pop_heap_char_int64_char_NVFlex_printTimerInfo_6_compCharStar {
// The by-value flag argument.  src: reasoned name
struct compCharStar
{
    uint8_t v;   // +0x00
};

// Sorts the range with the comparator and reports a flag.  src: reasoned name
extern "C" void std_Adjust_heap_char_int64_char_NVFlex_printTimerInfo_6_compCharStar(uint64_t* begin, int64_t start, int64_t count, void* cmp, uint8_t flag);

// Copies the first element to the output and sorts the range.  src: reasoned name
void std_Pop_heap_char_int64_char_NVFlex_printTimerInfo_6_compCharStar(uint64_t* _First, uint64_t* _Last, uint64_t* _Dest, void* _Val, compCharStar _Pred)
{
    *_Dest = *_First;
    std_Adjust_heap_char_int64_char_NVFlex_printTimerInfo_6_compCharStar(_First, 0, _Last - _First, _Val, _Pred.v);
}
}   // namespace ns_std_Pop_heap_char_int64_char_NVFlex_printTimerInfo_6_compCharStar

// @f4 0x140271f20  VC/algorithm:2607
namespace ns_std_Pop_heap_0_char_char_NVFlex_printTimerInfo_6_compCharStar {
extern void std_Adjust_heap_char_int64_char_NVFlex_printTimerInfo_6_compCharStar(void*, int, int64_t, void*, uint8_t);

void std_Pop_heap_0_char_char_NVFlex_printTimerInfo_6_compCharStar(uint64_t* _First, uint64_t* _Last, uint8_t _Pred)
{
    uint64_t _Val = _Last[-1];
    _Last[-1] = _First[0];
    int64_t cnt = ((char*)_Last - (char*)_First - 8) >> 3;
    std_Adjust_heap_char_int64_char_NVFlex_printTimerInfo_6_compCharStar(_First, 0, cnt, &_Val, _Pred);
}
}   // namespace ns_std_Pop_heap_0_char_char_NVFlex_printTimerInfo_6_compCharStar

// @f4 0x140271f70  VC/algorithm:2461
// Max-heap upward sift helper matching std::_Push_heap with strcmp comparator.
void std_Push_heap_char_int64_char_NVFlex_printTimerInfo_6_compCharStar(const char** first, __int64 hole, __int64 top, const char*&& val)
{
    for (__int64 idx = (hole - 1) / 2; top < hole && strcmp(first[idx], val) < 0; idx = (hole - 1) / 2)
    {
        first[hole] = first[idx];
        hole = idx;
    }
    first[hole] = val;
}

// @f4 0x140272020  VC/algorithm:3833
namespace ns_std_Sort_char_int64_NVFlex_printTimerInfo_6_compCharStar {
struct compCharStar
{
    unsigned char m0;
};

struct Object
{
    const char** first;
    const char** second;
};

void std_Insertion_sort1_char_NVFlex_printTimerInfo_6_compCharStar_char(const char**, const char**, compCharStar, const char***);
void std_Make_heap_char_int64_char_NVFlex_printTimerInfo_6_compCharStar(const char**, const char**, compCharStar, __int64*, const char***);
void std_Sort_heap_char_NVFlex_printTimerInfo_6_compCharStar(const char**, const char**, compCharStar);
Object std_Unguarded_partition_char_NVFlex_printTimerInfo_6_compCharStar(const char**, const char**, compCharStar);

void std_Sort_char_int64_NVFlex_printTimerInfo_6_compCharStar(const char** _First, const char** _Last, __int64 _Ideal, compCharStar _Pred)
{
    __int64 _Count = _Last - _First;
    for (; 32 < _Count && 0 < _Ideal; _Count = _Last - _First)
    {
        Object _Mid = std_Unguarded_partition_char_NVFlex_printTimerInfo_6_compCharStar(_First, _Last, _Pred);
        _Ideal /= 2;
        _Ideal += _Ideal / 2;

        if (_Mid.first - _First < _Last - _Mid.second)
        {
            std_Sort_char_int64_NVFlex_printTimerInfo_6_compCharStar(_First, _Mid.first, _Ideal, _Pred);
            _First = _Mid.second;
        }
        else
        {
            std_Sort_char_int64_NVFlex_printTimerInfo_6_compCharStar(_Mid.second, _Last, _Ideal, _Pred);
            _Last = _Mid.first;
        }
    }
    if (32 < _Count)
    {
        if (1 < _Last - _First)
        {
            std_Make_heap_char_int64_char_NVFlex_printTimerInfo_6_compCharStar(_First, _Last, _Pred, 0, 0);
        }
        std_Sort_heap_char_NVFlex_printTimerInfo_6_compCharStar(_First, _Last, _Pred);
    }
    else if (1 < _Count)
    {
        std_Insertion_sort1_char_NVFlex_printTimerInfo_6_compCharStar_char(_First, _Last, _Pred, 0);
    }
}
}   // namespace ns_std_Sort_char_int64_NVFlex_printTimerInfo_6_compCharStar

// @f4 0x1402722d0  VC/vector:1557
// src: moves a range of eight-byte entries and returns the end of the destination range.
uint64_t* CopyEntryRange(void*, const uint64_t* first, const uint64_t* last, uint64_t* destination)
{
    size_t count = last - first;
    uint64_t* copied = static_cast<uint64_t*>(memmove(destination, first, count * sizeof(*first)));
    return copied + count;
}

// @f4 0x1402725e0  VC/xmemory:458
namespace ns_std_Uninit_move_char_char_char_Timer {
// src: moves eight-byte entries and returns the end of the copied range.
uint64_t* CopyEntriesForward(const uint64_t* _First, const uint64_t* _Last, uint64_t* _Dest)
{
    size_t count = _Last - _First;
    uint64_t* copied = static_cast<uint64_t*>(memmove(_Dest, _First, count * sizeof(*_First)));
    return copied + count;
}
}   // namespace ns_std_Uninit_move_char_char_char_Timer

// @f4 0x140272610  VC/xmemory:471
namespace ns_std_Uninitialized_move_char_char_std_Wrap_alloc_std_allocator_char_Timer {
// src: moves eight-byte entries and returns the end of the copied range.
uint64_t* CopyEntriesForward(const uint64_t* _First, const uint64_t* _Last, uint64_t* _Dest)
{
    size_t count = _Last - _First;
    uint64_t* copied = static_cast<uint64_t*>(memmove(_Dest, _First, count * sizeof(*_First)));
    return copied + count;
}
}   // namespace ns_std_Uninitialized_move_char_char_std_Wrap_alloc_std_allocator_char_Timer

// @f4 0x1402726f0  VC/algorithm:2678
namespace ns_std_make_heap_char_NVFlex_printTimerInfo_6_compCharStar {
void std_Make_heap_char_int64_char_NVFlex_printTimerInfo_6_compCharStar(void* first, void* last, void* extra, uint64_t flags, uint64_t options);

void std_make_heap_char_NVFlex_printTimerInfo_6_compCharStar(uint8_t* _First, uint8_t* _Last, void* _Pred)
{
    int64_t count = (_Last - _First) & ~7;
    if (count > 8)
        std_Make_heap_char_int64_char_NVFlex_printTimerInfo_6_compCharStar(_First, _Last, _Pred, 0, 0);
}
}   // namespace ns_std_make_heap_char_NVFlex_printTimerInfo_6_compCharStar

// @f4 0x140272720  VC/algorithm:3865
namespace ns_std_sort {
struct Elem { void* p; };


void std_Sort_char_int64_NVFlex_printTimerInfo_6_compCharStar(Elem* first, Elem* last, int64_t count, Less pred);

void std_sort(Elem* _First, Elem* _Last, Less _Pred)
{
    std_Sort_char_int64_NVFlex_printTimerInfo_6_compCharStar(_First, _Last, _Last - _First, _Pred);
}
}   // namespace ns_std_sort

// @f4 0x140272740  VC/algorithm:2714
namespace ns_std_sort_heap_char_NVFlex_printTimerInfo_6_compCharStar {
// std_sort_heap_char_NVFlex_printTimerInfo_6_compCharStar: a sort entry point: passes the range and the (empty) comparison object on to std_Sort_heap_char_NVFlex_printTimerInfo_6_compCharStar. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void std_Sort_heap_char_NVFlex_printTimerInfo_6_compCharStar(void* a_first, void* a_last, Less a_pred);

void std_sort_heap_char_NVFlex_printTimerInfo_6_compCharStar(void* _First, void* _Last, Less _Pred)
{
    std_Sort_heap_char_NVFlex_printTimerInfo_6_compCharStar(_First, _Last, _Pred);
}
}   // namespace ns_std_sort_heap_char_NVFlex_printTimerInfo_6_compCharStar

// @f4 0x140272770  VC/list:706
namespace ns_std_List_alloc_ctor {
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// A node of a doubly linked list with a 16-byte value.
struct ListNode
{
	ListNode* m_next;  // 00
	ListNode* m_prev;  // 08
	void*               m_value0; // 10
	void*               m_value1; // 18
};

// A doubly linked list laid out as the runtime's list (head sentinel, size), its nodes from the game's memory manager.
struct List
{
	ListNode* m_head;  // 00
	unsigned __int64    m_size;  // 08

	List* std_List_alloc_ctor();
};

// Constructs an empty list: a head sentinel linked to itself, bought from the memory manager (set up first if needed).
List* List::std_List_alloc_ctor()
{
	m_head = 0;
	m_size = 0;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ListNode* node = static_cast<ListNode*>(MemoryManager_Instance_cbuffer.Allocate(sizeof(ListNode), 0, false));
	if (!node)
		std::_Xbad_alloc();
	node->m_next = node;
	new (&node->m_prev) ListNode*(node);
	m_head = node;
	return this;
}
}   // namespace ns_std_List_alloc_ctor

// @f4 0x1402727e0  VC/list:829
namespace ns_std_List_buy_ctor {
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// A node of a doubly linked list with a 16-byte value.
struct ListNode
{
	ListNode* m_next;  // 00
	ListNode* m_prev;  // 08
	void*               m_value0; // 10
	void*               m_value1; // 18
};

// A doubly linked list laid out as the runtime's list (head sentinel, size), its nodes from the game's memory manager.
struct List
{
	ListNode* m_head;  // 00
	unsigned __int64    m_size;  // 08

	List* std_List_buy_ctor();
};

// Constructs an empty list: a head sentinel linked to itself, bought from the memory manager (set up first if needed).
List* List::std_List_buy_ctor()
{
	m_head = 0;
	m_size = 0;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ListNode* node = static_cast<ListNode*>(MemoryManager_Instance_cbuffer.Allocate(sizeof(ListNode), 0, false));
	if (!node)
		std::_Xbad_alloc();
	node->m_next = node;
	new (&node->m_prev) ListNode*(node);
	m_head = node;
	return this;
}
}   // namespace ns_std_List_buy_ctor

// @f4 0x140272860  VC/xtree:1071
namespace ns_std_Tree_ctor_char_double {
struct Object
{
    void* unknown000;
    void* unknown008;
};

void* std_Tree_alloc_Buyheadnode_char_double(Object* object);

Object* std_Tree_ctor_char_double(Object* object)
{
    object->unknown000 = nullptr;
    object->unknown008 = nullptr;
    object->unknown000 = std_Tree_alloc_Buyheadnode_char_double(object);
    return object;
}
}   // namespace ns_std_Tree_ctor_char_double

// @f4 0x140272890  VC/xtree:1071
namespace ns_std_Tree_ctor_long {
void* std_Tree_alloc_Buyheadnode_long(void*);

void* std_Tree_ctor_long(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_long(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_Tree_ctor_long

// @f4 0x1402728c0  VC/xtree:776
namespace ns_std_Tree_alloc_ctor_char_double {
void* std_Tree_alloc_Buyheadnode_char_double(void*);

void* std_Tree_alloc_ctor_char_double(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_char_double(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_Tree_alloc_ctor_char_double

// @f4 0x1402728f0  VC/xtree:776
namespace ns_std_Tree_alloc_ctor_long {
void* std_Tree_alloc_Buyheadnode_long(void*);

void* std_Tree_alloc_ctor_long(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_long(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_Tree_alloc_ctor_long

// @f4 0x140272920  VC/xtree:893
namespace ns_std_Tree_buy_ctor_char_double {
void* std_Tree_alloc_Buyheadnode_char_double(void*);

void* std_Tree_buy_ctor_char_double(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_char_double(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_Tree_buy_ctor_char_double

// @f4 0x140272950  VC/xtree:893
namespace ns_std_Tree_buy_ctor_long {
void* std_Tree_alloc_Buyheadnode_long(void*);

void* std_Tree_buy_ctor_long(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_long(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_Tree_buy_ctor_long

// @f4 0x140272980  VC/xtree:1007
namespace ns_std_Tree_comp_ctor_char_double {
void* std_Tree_alloc_Buyheadnode_char_double(void*);

void* std_Tree_comp_ctor_char_double(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_char_double(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_Tree_comp_ctor_char_double

// @f4 0x1402729b0  VC/xtree:1007
namespace ns_std_Tree_comp_ctor_long {
void* std_Tree_alloc_Buyheadnode_long(void*);

void* std_Tree_comp_ctor_long(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_long(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_Tree_comp_ctor_long

// @f4 0x140272ab0  VC/list:899
namespace ns_std_list_ctor {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern unsigned char MemoryManager_Instance_cbuffer[];   // MemoryManager allocation buffer for the node allocator
extern unsigned MemoryManager_Instance_uiinitFence;          // the buffer's initialization fence

void MemoryManager_UpdateInitState(void* cbuffer, unsigned* initFence);                          // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* MemoryManager_Allocate(void* cbuffer, size_t size, unsigned int align, bool zeroed); // MemoryManager::Allocate        // src: PDB 1.10.155

// One list node holding a pair of doubles.  // src: PDB 1.10.155
struct ListNode
{
    ListNode* next;
    ListNode* prev;
    double first;
    double second;
};

// The list object: head node plus element count.  // src: PDB 1.10.155
struct DoubleList
{
    ListNode* head;
    unsigned __int64 size;
};

// Builds an empty list: allocates the head node from the memory manager and
// points its links at itself.  // src: PDB 1.10.155
DoubleList* std_list_ctor(DoubleList* self)
{
    self->head = nullptr;
    self->size = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ListNode* node = (ListNode*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(ListNode), 0, false);
    if (node == nullptr)
    {
        std::_Xbad_alloc();
        __debugbreak();
    }

    node->next = node;
    ListNode** link = &node->prev;
    if (link != nullptr)
        *link = node;
    self->head = node;
    return self;
}
}   // namespace ns_std_list_ctor

// @f4 0x140272b20  VC/map:92
namespace ns_std_map_ctor_char_double {
void* std_Tree_alloc_Buyheadnode_char_double(void*);

void* std_map_ctor_char_double(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_char_double(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_map_ctor_char_double

// @f4 0x140272b50  VC/map:92
namespace ns_std_map_ctor_long {
void* std_Tree_alloc_Buyheadnode_long(void*);

void* std_map_ctor_long(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_long(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_map_ctor_long

// @f4 0x140272ba0  VC/list:712
namespace ns_std_List_alloc_dtor {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_List_alloc_dtor(void* const* storage)
{
    void* block = *storage;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_List_alloc_dtor

// @f4 0x140272be0
namespace ns_std_List_buy_dtor {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_List_buy_dtor(void* const* storage)
{
    void* block = *storage;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_List_buy_dtor

// @f4 0x140272c20  VC/xtree:1188
namespace ns_std_Tree_dtor_char_double {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct ListNode {
    ListNode* next;
};

struct ListIter {
    ListNode* ptr;
    ListIter(ListNode* p) : ptr(p) {}
};

struct ListHead {
    ListNode* first;
    ListIter std_Tree_erase_Tmap_traits_char_double_Timer(ListNode* firstNode, ListNode* lastNode);
};

void* std_Tree_dtor_char_double(ListHead* head)
{
    ListNode* node = head->first;
    head->std_Tree_erase_Tmap_traits_char_double_Timer(node->next, node);
    node = head->first;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
}
}   // namespace ns_std_Tree_dtor_char_double

// @f4 0x140272c80  VC/xtree:1188
namespace ns_std_Tree_dtor_long {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct ListNode {
    ListNode* next;
};

struct ListIter {
    ListNode* ptr;
    ListIter(ListNode* p) : ptr(p) {}
};

struct ListHead {
    ListNode* first;
    ListIter std_Tree_erase_Tmap_traits_char_pair_Timer(ListNode* firstNode, ListNode* lastNode);
};

void* std_Tree_dtor_long(ListHead* head)
{
    ListNode* node = head->first;
    head->std_Tree_erase_Tmap_traits_char_pair_Timer(node->next, node);
    node = head->first;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
}
}   // namespace ns_std_Tree_dtor_long

// @f4 0x140272ce0  VC/xtree:782
namespace ns_std_Tree_alloc_dtor_char_double {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_alloc_dtor_char_double(void* const* storage)
{
    void* block = *storage;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_Tree_alloc_dtor_char_double

// @f4 0x140272d20  VC/xtree:782
namespace ns_std_Tree_alloc_dtor_long {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_alloc_dtor_long(void* const* storage)
{
    void* block = *storage;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_Tree_alloc_dtor_long

// @f4 0x140272d60
namespace ns_std_Tree_buy_dtor_char_double {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_buy_dtor_char_double(void* const* storage)
{
    void* block = *storage;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_Tree_buy_dtor_char_double

// @f4 0x140272da0
namespace ns_std_Tree_buy_dtor_long {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_buy_dtor_long(void* const* storage)
{
    void* block = *storage;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_Tree_buy_dtor_long

// @f4 0x140272de0
namespace ns_std_Tree_comp_dtor_char_double {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_comp_dtor_char_double(void* const* storage)
{
    void* block = *storage;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_Tree_comp_dtor_char_double

// @f4 0x140272e20
namespace ns_std_Tree_comp_dtor_long {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_comp_dtor_long(void* const* storage)
{
    void* block = *storage;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_Tree_comp_dtor_long

// @f4 0x140272e60  VC/list:1091
namespace ns_std_list_dtor {
struct MemoryManager;
struct ListNode;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void ReleaseListNode(ListNode* node)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
}

struct LinkedList
{
    ListNode* sentinel;
    size_t count;

    void std_list_clear();
    void std_list_dtor();
};

void LinkedList::std_list_dtor()
{
    std_list_clear();
    ReleaseListNode(sentinel);
}
}   // namespace ns_std_list_dtor

// @f4 0x140272eb0
namespace ns_std_map_dtor_char_double {
extern "C" void std_Tree_erase_Tmap_traits_char_double_Timer(void* self, void* value, void* field, void* node);
extern "C" void MemoryManager_UpdateInitState(void* manager, void* state);
extern "C" void MemoryManager_Deallocate(void* manager, void* object, bool unk);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];

// The node held by the owner.  src: reasoned name
struct Node
{
    void* m_pField00;  // 0x00
};

// The owner being destroyed.  src: reasoned name
struct Owner
{
    Node* m_pField00;  // 0x00
};

// src: reasoned name — finishes the operation and frees the node.
void std_map_dtor_char_double(Owner* self)
{
    Node* node = self->m_pField00;
    {
        void* value;
        std_Tree_erase_Tmap_traits_char_double_Timer(self, &value, node->m_pField00, node);
    }

    Node* object = self->m_pField00;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_std_map_dtor_char_double

// @f4 0x140272f10
namespace ns_std_map_dtor_long {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct ListNode {
    ListNode* next;
};

struct ListIter {
    ListNode* ptr;
    ListIter(ListNode* p) : ptr(p) {}
};

struct ListHead {
    ListNode* first;
    ListIter std_Tree_erase_Tmap_traits_char_pair_Timer(ListNode* firstNode, ListNode* lastNode);
};

void* std_map_dtor_long(ListHead* head)
{
    ListNode* node = head->first;
    head->std_Tree_erase_Tmap_traits_char_pair_Timer(node->next, node);
    node = head->first;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
}
}   // namespace ns_std_map_dtor_long

// @f4 0x140272f70  VC/vector:899
namespace ns_std_vector_char_std_allocator_char_dtor_Timer {
struct Self {
    void* p0;
    void* p8;
    void* p10;
};

struct Cache;

extern void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);

// Releases the held entry through the cache, then clears the slot.
void std_vector_char_std_allocator_char_dtor_Timer(Self* self)
{
    if (self->p0) {
        ((void (*)(Self*))imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
        void* entry = self->p0;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entry, 0);
        self->p0 = 0;
        self->p8 = 0;
        self->p10 = 0;
    }
}
}   // namespace ns_std_vector_char_std_allocator_char_dtor_Timer

// @f4 0x140273340  VC/xtree:841
namespace ns_std_Tree_alloc_Buyheadnode_long {
extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t*,int*);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

struct Node {
    void* unk00;
    void* unk08;
    void* unk10;
    uint8_t unk18;
    uint8_t unk18_hi;
};

static inline void linkSelf(void** slot, void* self)
{
    if (slot)
        *slot = self;
}

Node* std_Tree_alloc_Buyheadnode_long()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, (int*)&MemoryManager_Instance_uiinitFence);

    Node* node = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, 0));
    if (!node)
        std::_Xbad_alloc();

    linkSelf(&node->unk00, node);
    linkSelf(&node->unk08, node);
    linkSelf(&node->unk10, node);
    node->unk18 = 0x1; node->unk18_hi = 0x1;
    return node;
}
}   // namespace ns_std_Tree_alloc_Buyheadnode_long

// @f4 0x1402733d0  VC/xtree:2060
namespace ns_std_Tree_Erase_char_double {
struct OrderedTree;

struct TreeNode
{
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    uint8_t color;
    bool isSentinel;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

inline void FreeTreeNode(TreeNode* node)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
}

void std_Tree_Erase_char_double(OrderedTree* tree, TreeNode* _Rootnode)
{
    for (TreeNode* node = _Rootnode; !node->isSentinel; _Rootnode = node)
    {
        std_Tree_Erase_char_double(tree, node->right);
        node = node->left;
        FreeTreeNode(_Rootnode);
    }
}
}   // namespace ns_std_Tree_Erase_char_double

// @f4 0x140273450  VC/xtree:2060
namespace ns_std_Tree_Erase_long {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct TreeNode
{
    TreeNode* left;     // 0x00
    TreeNode* parent;   // 0x08
    TreeNode* right;    // 0x10
    char color;                   // 0x18
    char isNil;                   // 0x19
};

struct Tree
{
    void std_Tree_Erase_long(TreeNode* root);
};

// Frees the subtree rooted at root (right subtrees recursively, then walking left).
void Tree::std_Tree_Erase_long(TreeNode* _Rootnode)
{
    for (TreeNode* node = _Rootnode; !node->isNil; _Rootnode = node)
    {
        std_Tree_Erase_long(node->right);
        node = node->left;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Rootnode, false);
    }
}
}   // namespace ns_std_Tree_Erase_long

// @f4 0x1402734d0  VC/list:777
namespace ns_std_List_alloc_Freeheadnode {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_List_alloc_Freeheadnode(void*, void* _Pnode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Pnode, false);
}
}   // namespace ns_std_List_alloc_Freeheadnode

// @f4 0x140273510  VC/xtree:862
namespace ns_std_Tree_alloc_Freeheadnode_char_double {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_alloc_Freeheadnode_char_double(void*, void* _Pnode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Pnode, false);
}
}   // namespace ns_std_Tree_alloc_Freeheadnode_char_double

// @f4 0x140273550  VC/xtree:862
namespace ns_std_Tree_alloc_Freeheadnode_long {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_alloc_Freeheadnode_long(void*, void* _Pnode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Pnode, false);
}
}   // namespace ns_std_Tree_alloc_Freeheadnode_long

// @f4 0x140273610  VC/vector:1500
namespace ns_std_vector_char_std_allocator_char_Reallocate_Timer {
namespace std {
    struct __declspec(dllimport) _Container_base0 {
        void _Orphan_all();
    };
    __declspec(dllimport, noreturn) void _Xbad_alloc(void);
    template <class T> class allocator;
    template <class T, class A> class vector;
}

class MemoryManager {
    friend class std::vector<char const*, std::allocator<char const*> >;
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
public:
    void* Allocate(unsigned __int64 bytes, unsigned int align, bool clear);
    void Deallocate(void* block, bool aligned);
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

namespace std {
    template <class T, class A> class vector : public _Container_base0 {
    protected:
        void _Reallocate(unsigned __int64 count);
    public:
        char* first_;
        char* last_;
        char* end_;
    };
}

// src: PC_PDB_2019 0x140273610
void std::vector<char const*, std::allocator<char const*> >::_Reallocate(unsigned __int64 _Count)
{
    MemoryManager* manager = reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);

    char const** fresh = nullptr;
    if (_Count != 0) {
        if (_Count <= 0x1fffffffffffffffull) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            fresh = static_cast<char const**>(manager->Allocate(_Count * 8, 0, false));
        }
        if (!fresh)
            std::_Xbad_alloc();
    }

    size_t oldBytes = (size_t)(last_ - first_);
    memmove(fresh, first_, oldBytes & ~(size_t)7);

    char* oldFirst = first_;
    ptrdiff_t oldCount = (last_ - first_) >> 3;
    if (oldFirst) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        manager->Deallocate(oldFirst, false);
    }

    _Orphan_all();
    end_ = reinterpret_cast<char*>(fresh + _Count);
    first_ = reinterpret_cast<char*>(fresh);
    last_ = reinterpret_cast<char*>(fresh + oldCount);
}
}   // namespace ns_std_vector_char_std_allocator_char_Reallocate_Timer

// @f4 0x140273720  VC/vector:1525
namespace ns_std_vector_char_std_allocator_char_Reserve_Timer {
// The engine's vector of eight-byte elements: first, last and end.
// src: reasoned STL vector layout
struct OctetVector {
    void** first;   // +0x00
    void** last;    // +0x08
    void** end;     // +0x10

    size_t unusedCapacity() const { return (size_t)(end - last); }
    size_t size() const { return (size_t)(last - first); }
    size_t capacity() const { return (size_t)(end - first); }
    size_t maxSize() const { return 0x1fffffffffffffff; }

    // Grows by half or at least to the requested count.
    size_t growTo(size_t count) const
    {
        size_t grown = capacity();
        grown = maxSize() - grown / 2 < grown ? 0 : grown + grown / 2;
        if (grown < count)
            grown = count;
        return grown;
    }
};

void std_vector_char_std_allocator_char_Reallocate_Timer(OctetVector* self, size_t capacity);

namespace std {
__declspec(dllimport, noreturn) void __cdecl _Xlength_error(const char*);
}

// The STL's length-error text, addressed by its placeholder.  src: STRING
extern "C" char str_vector_T_too_long[];

// Makes room for the given number of extra elements, reallocating when the
// vector has to grow.  src: reasoned STL member
void std_vector_char_std_allocator_char_Reserve_Timer(OctetVector* self, size_t _Count)
{
    if (self->unusedCapacity() < _Count) {
        if (self->maxSize() - self->size() < _Count)
            std::_Xlength_error(str_vector_T_too_long);

        return std_vector_char_std_allocator_char_Reallocate_Timer(self, self->growTo(self->size() + _Count));
    }
}
}   // namespace ns_std_vector_char_std_allocator_char_Reserve_Timer

// @f4 0x1402737b0  VC/xtree:2215
namespace ns_std_Tree_Tidy_char_double {
struct TreeContainer;
struct TreeNode;

// A node position in the tree.  src: reasoned name
struct TreeIterator
{
    TreeNode* m_pNode;  // 0x00
};

// Erases the node range [first, last) and stores the following position in
// result.  src: reasoned name
extern "C" TreeIterator* std_Tree_erase_Tmap_traits_char_double_Timer(TreeContainer* self, TreeIterator* result,
                                       TreeNode* first, TreeNode* last);

// One red-black tree node.  src: reasoned name
struct TreeNode
{
    TreeNode* m_pLeft;         // 0x00
    uint8_t m_auRemainder[0x19];
};

// The tree, whose header node anchors the node chain.  src: reasoned name
struct TreeContainer
{
    TreeNode* m_pHead;  // 0x00
};

// src: reasoned name — erases every node in the tree.
void std_Tree_Tidy_char_double(TreeContainer* self)
{
    TreeIterator next;
    TreeNode* head = self->m_pHead;
    std_Tree_erase_Tmap_traits_char_double_Timer(self, &next, head->m_pLeft, head);
}
}   // namespace ns_std_Tree_Tidy_char_double

// @f4 0x1402737d0  VC/xtree:2215
namespace ns_std_Tree_Tidy_long {
// Stand-in for the intrusive node type shared with std_Tree_erase_Tmap_traits_char_pair_Timer.
struct ListNode {
    ListNode* link;   // +0x00
};

// Stand-in for the owner object; its first member is the list head.
struct ListOwner {
    ListNode* head;   // +0x00
};

void std_Tree_erase_Tmap_traits_char_pair_Timer(ListOwner* owner, ListNode** result, ListNode* node, ListNode* head);

void std_Tree_Tidy_long(ListOwner* owner) {
    ListNode* head = owner->head;
    ListNode* node = head->link;
    ListNode* result;
    std_Tree_erase_Tmap_traits_char_pair_Timer(owner, &result, node, head);
}
}   // namespace ns_std_Tree_Tidy_long

// @f4 0x140273800  VC/vector:1535
namespace ns_std_vector_char_std_allocator_char_Tidy_Timer {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Container {
    void* data;
    void* unk08;
    void* unk10;
};

extern "C" void std_vector_char_std_allocator_char_Tidy_Timer(Container* self)
{
    if (self->data == nullptr) {
        return;
    }
    ((void(*)(void*))imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
    void* ptr = self->data;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
    self->data = nullptr;
    self->unk08 = nullptr;
    self->unk10 = nullptr;
}
}   // namespace ns_std_vector_char_std_allocator_char_Tidy_Timer

// @f4 0x140273890  VC/vector:1666
// src: the executable passes "vector<T> too long" to the Visual C++ runtime.
void ReportVectorLengthError()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x1402738b0  VC/xmemory0:875
namespace ns_std_Wrap_alloc_std_allocator_char_allocate_Timer {
// std_Wrap_alloc_std_allocator_char_allocate: allocates room for a_count 8-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_Wrap_alloc_std_allocator_char_allocate(size_t a_count);
};

Item* Allocator::std_Wrap_alloc_std_allocator_char_allocate(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Wrap_alloc_std_allocator_char_allocate_Timer

// @f4 0x140273920  VC/xmemory0:590
namespace ns_std_allocator_char_allocate_Timer {
// std_allocator_char_allocate_Timer: allocates room for a_count 8-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_char_allocate_Timer(size_t a_count);
};

Item* Allocator::std_allocator_char_allocate_Timer(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_char_allocate_Timer

// @f4 0x1402739b0  VC/xtree:1532
namespace ns_std_Tree_clear_char_double {
extern "C" void std_Tree_Erase_char_double(void* self, void* node);

struct List {
    void* head;
    uint64_t count;
};

extern "C" void std_Tree_clear_char_double(List* self)
{
    void* node = self->head;
    std_Tree_Erase_char_double(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node) + 8));
    void* head = self->head;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(head) + 8) = head;
    head = self->head;
    *reinterpret_cast<void**>(head) = head;
    head = self->head;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(head) + 0x10) = head;
    self->count = 0;
}
}   // namespace ns_std_Tree_clear_char_double

// @f4 0x1402739f0  VC/xtree:1532
namespace ns_std_Tree_clear_long {
extern "C" void std_Tree_Erase_long(void* self, void* node);

struct List {
    void* head;
    uint64_t count;
};

extern "C" void std_Tree_clear_long(List* self)
{
    void* node = self->head;
    std_Tree_Erase_long(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node) + 8));
    void* head = self->head;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(head) + 8) = head;
    head = self->head;
    *reinterpret_cast<void**>(head) = head;
    head = self->head;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(head) + 0x10) = head;
    self->count = 0;
}
}   // namespace ns_std_Tree_clear_long

// @f4 0x140273a30  VC/list:1470
namespace ns_std_list_clear {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void std_list_clear(int64_t *self)

{
  int64_t *destination1;
  int64_t *value2;

  destination1 = (int64_t *)*self;
  value2 = (int64_t *)*destination1;
  *destination1 = (int64_t)destination1;
  *(int64_t *)(*self + 8) = *self;
  self[1] = 0;
  if (value2 != (int64_t *)*self) {
    do {
      destination1 = (int64_t *)*value2;
      if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
      }
      MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value2),(uint64_t)(0));
      value2 = destination1;
    } while (destination1 != (int64_t *)*self);
  }
  return;
}
}   // namespace ns_std_list_clear

// @f4 0x140273ac0  VC/xmemory0:886
namespace ns_std_Wrap_alloc_std_allocator_char_deallocate_Timer {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_std_allocator_char_deallocate_Timer(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_Wrap_alloc_std_allocator_char_deallocate_Timer

// @f4 0x140273b00  VC/xmemory0:585
namespace ns_std_allocator_char_deallocate_Timer {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_char_deallocate_Timer(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_char_deallocate_Timer

// @f4 0x140273b50  VC/xtree:1508
namespace ns_std_Tree_erase_Tmap_traits_char_double_Timer {
struct TreeNode
{
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char color;
    char isNil;
};

struct TreeIterator
{
    TreeNode* node;

    TreeIterator() : node(0) {}
    TreeIterator(TreeNode* value) : node(value) {}

    bool operator==(const TreeIterator& other) const
    {
        return node == other.node;
    }

    bool operator!=(const TreeIterator& other) const
    {
        return node != other.node;
    }

    TreeIterator& operator++()
    {
        if (node->isNil)
            return *this;
        if (!node->right->isNil)
        {
            node = leftmost(node->right);
        }
        else
        {
            TreeNode* parent;
            while (!(parent = node->parent)->isNil && node == parent->right)
                node = parent;
            node = parent;
        }
        return *this;
    }

    static TreeNode* leftmost(TreeNode* start)
    {
        while (!start->left->isNil)
            start = start->left;
        return start;
    }
    TreeIterator operator++(int)
    {
        TreeIterator previous = *this;
        ++*this;
        return previous;
    }
};

struct Tree
{
    TreeNode* head;
    size_t count;

    void std_Tree_Erase_char_double(TreeNode* node);
    TreeIterator std_Tree_erase_Tmap_traits_char_double_Timer_2(TreeIterator position);
    TreeIterator std_Tree_erase_Tmap_traits_char_double_Timer(TreeIterator first, TreeIterator last);
};

// Erases the range [first, last) of a tree and returns the iterator after it.
TreeIterator Tree::std_Tree_erase_Tmap_traits_char_double_Timer(TreeIterator _First, TreeIterator _Last)
{
    if (_First.node == head->left && _Last.node == head)
    {
        std_Tree_Erase_char_double(head->parent);
        head->parent = head;
        head->left = head;
        head->right = head;
        count = 0;
        return TreeIterator(head->left);
    }
    while (_First != _Last)
        std_Tree_erase_Tmap_traits_char_double_Timer_2(_First++);
    return _First;
}
}   // namespace ns_std_Tree_erase_Tmap_traits_char_double_Timer

// @f4 0x140273c50  VC/xtree:1323
namespace ns_std_Tree_erase_Tmap_traits_char_double_Timer_2 {
namespace std {__declspec(dllimport) __declspec(noreturn) void _Xout_of_range(const char*);}
extern const char str_invalid_map_set_T_iterator[];
extern int MemoryManager_Instance_uiinitFence;
struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};
extern Allocator MemoryManager_Instance_cbuffer;
struct EraseNode{EraseNode* _Left;EraseNode* _Parent;EraseNode* _Right;char _Color;char _Isnil;};
template<class T> void SwapValue(T& a,T& b){T t=a;a=b;b=t;}
struct EraseTree{
 typedef EraseNode* _Nodeptr;
 EraseNode* _Myhead;size_t _Mysize;
 enum {_Red,_Black};
    static char& _Color(_Nodeptr _Pnode)
    {
        return _Pnode->_Color;
    }
    static char& _Isnil(_Nodeptr _Pnode)
    {
        return _Pnode->_Isnil;
    }
    static _Nodeptr& _Left(_Nodeptr _Pnode)
    {
        return _Pnode->_Left;
    }
    static _Nodeptr& _Right(_Nodeptr _Pnode)
    {
        return _Pnode->_Right;
    }
    static _Nodeptr& _Parent(_Nodeptr _Pnode)
    {
        return _Pnode->_Parent;
    }
    static _Nodeptr _Min(_Nodeptr _Pnode)
    {
        while (!_Isnil(_Left(_Pnode)))
            _Pnode = _Left(_Pnode);
        return _Pnode;
    }
    static _Nodeptr _Max(_Nodeptr _Pnode)
    {
        while (!_Isnil(_Right(_Pnode)))
            _Pnode = _Right(_Pnode);
        return _Pnode;
    }
    _Nodeptr& _Root() const
    {
        return _Parent(_Myhead);
    }
    _Nodeptr& _Lmost() const
    {
        return _Left(_Myhead);
    }
    _Nodeptr& _Rmost() const
    {
        return _Right(_Myhead);
    }

 struct const_iterator {
  _Nodeptr _Ptr;
  const_iterator():_Ptr(0){} const_iterator(_Nodeptr p,const EraseTree*):_Ptr(p){}
  _Nodeptr _Mynode()const{return _Ptr;}
  void Increment(){if(!_Isnil(_Right(_Ptr)))_Ptr=_Min(_Right(_Ptr));else{_Nodeptr p;while(!_Isnil(p=_Parent(_Ptr))&&_Ptr==_Right(p))_Ptr=p;_Ptr=p;}}
 };
 struct iterator:const_iterator{iterator(_Nodeptr p,const EraseTree* t):const_iterator(p,t){}};
 iterator _Make_iter(const_iterator p)const{return iterator(p._Ptr,this);}
 void std_Tree_Lrotate_char_double(_Nodeptr);void std_Tree_Rrotate_char_double(_Nodeptr);
 iterator std_Tree_erase_Tmap_traits_char_double_Timer_2(const_iterator);
};
EraseTree::iterator EraseTree::std_Tree_erase_Tmap_traits_char_double_Timer_2(const_iterator _Where)

{  // erase element at _Where

    if (_Isnil(_Where._Mynode()))
        std::_Xout_of_range(str_invalid_map_set_T_iterator);
    _Nodeptr _Erasednode = _Where._Mynode();  // node to erase
    _Where.Increment();                       // save successor iterator for return

    _Nodeptr _Fixnode;        // the node to recolor as needed
    _Nodeptr _Fixnodeparent;  // parent of _Fixnode (which may be nil)
    _Nodeptr _Pnode = _Erasednode;

    if (_Isnil(_Left(_Pnode)))
        _Fixnode = _Right(_Pnode);  // must stitch up right subtree
    else if (_Isnil(_Right(_Pnode)))
        _Fixnode = _Left(_Pnode);  // must stitch up left subtree
    else
    {                               // two subtrees, must lift successor node to replace erased
        _Pnode = _Where._Mynode();  // _Pnode is successor node
        _Fixnode = _Right(_Pnode);  // _Fixnode is its only subtree
    }

    if (_Pnode == _Erasednode)
    {  // at most one subtree, relink it
        _Fixnodeparent = _Parent(_Erasednode);
        if (!_Isnil(_Fixnode))
            _Parent(_Fixnode) = _Fixnodeparent;  // link up

        if (_Root() == _Erasednode)
            _Root() = _Fixnode;  // link down from root
        else if (_Left(_Fixnodeparent) == _Erasednode)
            _Left(_Fixnodeparent) = _Fixnode;  // link down to left
        else
            _Right(_Fixnodeparent) = _Fixnode;  // link down to right

        if (_Lmost() == _Erasednode)
            _Lmost() = _Isnil(_Fixnode) ? _Fixnodeparent   // smallest is parent of erased node
                                        : _Min(_Fixnode);  // smallest in relinked subtree

        if (_Rmost() == _Erasednode)
            _Rmost() = _Isnil(_Fixnode) ? _Fixnodeparent   // largest is parent of erased node
                                        : _Max(_Fixnode);  // largest in relinked subtree
    }
    else
    {                                          // erased has two subtrees, _Pnode is successor to erased
        _Parent(_Left(_Erasednode)) = _Pnode;  // link left up
        _Left(_Pnode) = _Left(_Erasednode);    // link successor down

        if (_Pnode == _Right(_Erasednode))
            _Fixnodeparent = _Pnode;  // successor is next to erased
        else
        {                                      // successor further down, link in place of erased
            _Fixnodeparent = _Parent(_Pnode);  // parent is successor's
            if (!_Isnil(_Fixnode))
                _Parent(_Fixnode) = _Fixnodeparent;  // link fix up
            _Left(_Fixnodeparent) = _Fixnode;        // link fix down
            _Right(_Pnode) = _Right(_Erasednode);    // link successor down
            _Parent(_Right(_Erasednode)) = _Pnode;   // link right up
        }

        if (_Root() == _Erasednode)
            _Root() = _Pnode;  // link down from root
        else if (_Left(_Parent(_Erasednode)) == _Erasednode)
            _Left(_Parent(_Erasednode)) = _Pnode;  // link down to left
        else
            _Right(_Parent(_Erasednode)) = _Pnode;  // link down to right

        _Parent(_Pnode) = _Parent(_Erasednode);          // link successor up
        SwapValue(_Color(_Pnode), _Color(_Erasednode));  // recolor it
    }

    if (_Color(_Erasednode) == _Black)
    {  // erasing black link, must recolor/rebalance tree
        for (; _Fixnode != _Root() && _Color(_Fixnode) == _Black; _Fixnodeparent = _Parent(_Fixnode))
            if (_Fixnode == _Left(_Fixnodeparent))
            {  // fixup left subtree
                _Pnode = _Right(_Fixnodeparent);
                if (_Color(_Pnode) == _Red)
                {  // rotate red up from right subtree
                    _Color(_Pnode) = _Black;
                    _Color(_Fixnodeparent) = _Red;
                    std_Tree_Lrotate_char_double(_Fixnodeparent);
                    _Pnode = _Right(_Fixnodeparent);
                }

                if (_Isnil(_Pnode))
                    _Fixnode = _Fixnodeparent;  // shouldn't happen
                else if (_Color(_Left(_Pnode)) == _Black && _Color(_Right(_Pnode)) == _Black)
                {  // redden right subtree with black children
                    _Color(_Pnode) = _Red;
                    _Fixnode = _Fixnodeparent;
                }
                else
                {  // must rearrange right subtree
                    if (_Color(_Right(_Pnode)) == _Black)
                    {  // rotate red up from left sub-subtree
                        _Color(_Left(_Pnode)) = _Black;
                        _Color(_Pnode) = _Red;
                        std_Tree_Rrotate_char_double(_Pnode);
                        _Pnode = _Right(_Fixnodeparent);
                    }

                    _Color(_Pnode) = _Color(_Fixnodeparent);
                    _Color(_Fixnodeparent) = _Black;
                    _Color(_Right(_Pnode)) = _Black;
                    std_Tree_Lrotate_char_double(_Fixnodeparent);
                    break;  // tree now recolored/rebalanced
                }
            }
            else
            {  // fixup right subtree
                _Pnode = _Left(_Fixnodeparent);
                if (_Color(_Pnode) == _Red)
                {  // rotate red up from left subtree
                    _Color(_Pnode) = _Black;
                    _Color(_Fixnodeparent) = _Red;
                    std_Tree_Rrotate_char_double(_Fixnodeparent);
                    _Pnode = _Left(_Fixnodeparent);
                }
                if (_Isnil(_Pnode))
                    _Fixnode = _Fixnodeparent;  // shouldn't happen
                else if (_Color(_Right(_Pnode)) == _Black && _Color(_Left(_Pnode)) == _Black)
                {  // redden left subtree with black children
                    _Color(_Pnode) = _Red;
                    _Fixnode = _Fixnodeparent;
                }
                else
                {  // must rearrange left subtree
                    if (_Color(_Left(_Pnode)) == _Black)
                    {  // rotate red up from right sub-subtree
                        _Color(_Right(_Pnode)) = _Black;
                        _Color(_Pnode) = _Red;
                        std_Tree_Lrotate_char_double(_Pnode);
                        _Pnode = _Left(_Fixnodeparent);
                    }

                    _Color(_Pnode) = _Color(_Fixnodeparent);
                    _Color(_Fixnodeparent) = _Black;
                    _Color(_Left(_Pnode)) = _Black;
                    std_Tree_Rrotate_char_double(_Fixnodeparent);
                    break;  // tree now recolored/rebalanced
                }
            }

        _Color(_Fixnode) = _Black;  // ensure stopping node is black
    }

    if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(_Erasednode,false);

    if (0 < _Mysize)
        --_Mysize;

    return (_Make_iter(_Where));  // return successor iterator
}
}   // namespace ns_std_Tree_erase_Tmap_traits_char_double_Timer_2

// @f4 0x140273fc0  VC/xtree:1508
namespace ns_std_Tree_erase_Tmap_traits_char_pair_Timer {
struct TreeNode
{
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char color;
    char isNil;
};

struct TreeIterator
{
    TreeNode* node;

    TreeIterator() : node(0) {}
    TreeIterator(TreeNode* value) : node(value) {}

    bool operator==(const TreeIterator& other) const
    {
        return node == other.node;
    }

    bool operator!=(const TreeIterator& other) const
    {
        return node != other.node;
    }

    TreeIterator& operator++()
    {
        if (node->isNil)
            return *this;
        if (!node->right->isNil)
        {
            node = leftmost(node->right);
        }
        else
        {
            TreeNode* parent;
            while (!(parent = node->parent)->isNil && node == parent->right)
                node = parent;
            node = parent;
        }
        return *this;
    }

    static TreeNode* leftmost(TreeNode* start)
    {
        while (!start->left->isNil)
            start = start->left;
        return start;
    }
    TreeIterator operator++(int)
    {
        TreeIterator previous = *this;
        ++*this;
        return previous;
    }
};

struct Tree
{
    TreeNode* head;
    size_t count;

    void std_Tree_Erase_long(TreeNode* node);
    TreeIterator erase(TreeIterator position);
    TreeIterator std_Tree_erase_Tmap_traits_char_pair_Timer(TreeIterator first, TreeIterator last);
};

// Erases the range [first, last) of a tree and returns the iterator after it.
TreeIterator Tree::std_Tree_erase_Tmap_traits_char_pair_Timer(TreeIterator _First, TreeIterator _Last)
{
    if (_First.node == head->left && _Last.node == head)
    {
        std_Tree_Erase_long(head->parent);
        head->parent = head;
        head->left = head;
        head->right = head;
        count = 0;
        return TreeIterator(head->left);
    }
    while (_First != _Last)
        erase(_First++);
    return _First;
}
}   // namespace ns_std_Tree_erase_Tmap_traits_char_pair_Timer

// @f4 0x1402740c0  VC/xtree:1323
namespace ns_std_Tree_erase_Tmap_traits_char_pair_Timer_2 {
// Reference: FNV idvspline_ob1_variant.cpp; target red-black layout and wide-string payload cleanup.
extern void (*std_Alloc_destroy_Fn_data)(void*);
inline void FreeTreeMemory(void* p){if(std_Alloc_destroy_Fn_data)std_Alloc_destroy_Fn_data(p);else free(p);}
struct String {union {wchar_t buffer[8];wchar_t* pointer;};size_t size,capacity;};
struct EraseNode {EraseNode *_Left,*_Parent,*_Right;char _Color,_Isnil;unsigned short field1a;unsigned int field1c;};
template<class T> inline void SwapValue(T& a,T& b){T t=a;a=b;b=t;}
extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*,int*);
struct EraseTree {typedef EraseNode* _Nodeptr;EraseNode* _Myhead;size_t _Mysize;
    enum
    {
        _Red,
        _Black
    };
    static char& _Color(_Nodeptr _Pnode)
    {
        return _Pnode->_Color;
    }
    static char& _Isnil(_Nodeptr _Pnode)
    {
        return _Pnode->_Isnil;
    }
    static _Nodeptr& _Left(_Nodeptr _Pnode)
    {
        return _Pnode->_Left;
    }
    static _Nodeptr& _Right(_Nodeptr _Pnode)
    {
        return _Pnode->_Right;
    }
    static _Nodeptr& _Parent(_Nodeptr _Pnode)
    {
        return _Pnode->_Parent;
    }
    static _Nodeptr _Min(_Nodeptr _Pnode)
    {
        while (!_Isnil(_Left(_Pnode)))
            _Pnode = _Left(_Pnode);
        return _Pnode;
    }
    static _Nodeptr _Max(_Nodeptr _Pnode)
    {
        while (!_Isnil(_Right(_Pnode)))
            _Pnode = _Right(_Pnode);
        return _Pnode;
    }
    _Nodeptr& _Root() const
    {
        return _Parent(_Myhead);
    }
    _Nodeptr& _Lmost() const
    {
        return _Left(_Myhead);
    }
    _Nodeptr& _Rmost() const
    {
        return _Right(_Myhead);
    }
struct const_iterator {_Nodeptr _Ptr;_Nodeptr _Mynode()const{return _Ptr;} void Increment(){if(!_Isnil(_Right(_Ptr)))_Ptr=_Min(_Right(_Ptr));else{EraseNode* p;while(!_Isnil(p=_Parent(_Ptr))&&_Ptr==_Right(p))_Ptr=p;_Ptr=p;}}};
struct iterator {_Nodeptr _Ptr;iterator(_Nodeptr p):_Ptr(p){}};
iterator _Make_iter(const_iterator where)const {return iterator(where._Ptr);}
void std_Tree_Lrotate_long(_Nodeptr);void std_Tree_Rrotate_long(_Nodeptr);
iterator std_Tree_erase_Tmap_traits_char_pair_Timer_2(const_iterator);
};
EraseTree::iterator EraseTree::std_Tree_erase_Tmap_traits_char_pair_Timer_2(const_iterator _Where)
{  // erase element at _Where

    if (_Isnil(_Where._Mynode()))

        std::_Xout_of_range("invalid map/set<T> iterator");

    _Nodeptr _Erasednode = _Where._Mynode();  // node to erase

    _Where.Increment();                       // save successor iterator for return

    _Nodeptr _Fixnode;        // the node to recolor as needed

    _Nodeptr _Fixnodeparent;  // parent of _Fixnode (which may be nil)

    _Nodeptr _Pnode = _Erasednode;

    if (_Isnil(_Left(_Pnode)))

        _Fixnode = _Right(_Pnode);  // must stitch up right subtree

    else if (_Isnil(_Right(_Pnode)))

        _Fixnode = _Left(_Pnode);  // must stitch up left subtree

    else

    {                               // two subtrees, must lift successor node to replace erased

        _Pnode = _Where._Mynode();  // _Pnode is successor node

        _Fixnode = _Right(_Pnode);  // _Fixnode is its only subtree

    }

    if (_Pnode == _Erasednode)

    {  // at most one subtree, relink it

        _Fixnodeparent = _Parent(_Erasednode);

        if (!_Isnil(_Fixnode))

            _Parent(_Fixnode) = _Fixnodeparent;  // link up

        if (_Root() == _Erasednode)

            _Root() = _Fixnode;  // link down from root

        else if (_Left(_Fixnodeparent) == _Erasednode)

            _Left(_Fixnodeparent) = _Fixnode;  // link down to left

        else

            _Right(_Fixnodeparent) = _Fixnode;  // link down to right

        if (_Lmost() == _Erasednode)

            _Lmost() = _Isnil(_Fixnode) ? _Fixnodeparent   // smallest is parent of erased node

                                        : _Min(_Fixnode);  // smallest in relinked subtree

        if (_Rmost() == _Erasednode)

            _Rmost() = _Isnil(_Fixnode) ? _Fixnodeparent   // largest is parent of erased node

                                        : _Max(_Fixnode);  // largest in relinked subtree

    }

    else

    {                                          // erased has two subtrees, _Pnode is successor to erased

        _Parent(_Left(_Erasednode)) = _Pnode;  // link left up

        _Left(_Pnode) = _Left(_Erasednode);    // link successor down

        if (_Pnode == _Right(_Erasednode))

            _Fixnodeparent = _Pnode;  // successor is next to erased

        else

        {                                      // successor further down, link in place of erased

            _Fixnodeparent = _Parent(_Pnode);  // parent is successor's

            if (!_Isnil(_Fixnode))

                _Parent(_Fixnode) = _Fixnodeparent;  // link fix up

            _Left(_Fixnodeparent) = _Fixnode;        // link fix down

            _Right(_Pnode) = _Right(_Erasednode);    // link successor down

            _Parent(_Right(_Erasednode)) = _Pnode;   // link right up

        }

        if (_Root() == _Erasednode)

            _Root() = _Pnode;  // link down from root

        else if (_Left(_Parent(_Erasednode)) == _Erasednode)

            _Left(_Parent(_Erasednode)) = _Pnode;  // link down to left

        else

            _Right(_Parent(_Erasednode)) = _Pnode;  // link down to right

        _Parent(_Pnode) = _Parent(_Erasednode);          // link successor up

        SwapValue(_Color(_Pnode), _Color(_Erasednode));  // recolor it

    }

    if (_Color(_Erasednode) == _Black)

    {  // erasing black link, must recolor/rebalance tree

        for (; _Fixnode != _Root() && _Color(_Fixnode) == _Black; _Fixnodeparent = _Parent(_Fixnode))

            if (_Fixnode == _Left(_Fixnodeparent))

            {  // fixup left subtree

                _Pnode = _Right(_Fixnodeparent);

                if (_Color(_Pnode) == _Red)

                {  // rotate red up from right subtree

                    _Color(_Pnode) = _Black;

                    _Color(_Fixnodeparent) = _Red;

                    std_Tree_Lrotate_long(_Fixnodeparent);

                    _Pnode = _Right(_Fixnodeparent);

                }

                if (_Isnil(_Pnode))

                    _Fixnode = _Fixnodeparent;  // shouldn't happen

                else if (_Color(_Left(_Pnode)) == _Black && _Color(_Right(_Pnode)) == _Black)

                {  // redden right subtree with black children

                    _Color(_Pnode) = _Red;

                    _Fixnode = _Fixnodeparent;

                }

                else

                {  // must rearrange right subtree

                    if (_Color(_Right(_Pnode)) == _Black)

                    {  // rotate red up from left sub-subtree

                        _Color(_Left(_Pnode)) = _Black;

                        _Color(_Pnode) = _Red;

                        std_Tree_Rrotate_long(_Pnode);

                        _Pnode = _Right(_Fixnodeparent);

                    }

                    _Color(_Pnode) = _Color(_Fixnodeparent);

                    _Color(_Fixnodeparent) = _Black;

                    _Color(_Right(_Pnode)) = _Black;

                    std_Tree_Lrotate_long(_Fixnodeparent);

                    break;  // tree now recolored/rebalanced

                }

            }

            else

            {  // fixup right subtree

                _Pnode = _Left(_Fixnodeparent);

                if (_Color(_Pnode) == _Red)

                {  // rotate red up from left subtree

                    _Color(_Pnode) = _Black;

                    _Color(_Fixnodeparent) = _Red;

                    std_Tree_Rrotate_long(_Fixnodeparent);

                    _Pnode = _Left(_Fixnodeparent);

                }

                if (_Isnil(_Pnode))

                    _Fixnode = _Fixnodeparent;  // shouldn't happen

                else if (_Color(_Right(_Pnode)) == _Black && _Color(_Left(_Pnode)) == _Black)

                {  // redden left subtree with black children

                    _Color(_Pnode) = _Red;

                    _Fixnode = _Fixnodeparent;

                }

                else

                {  // must rearrange left subtree

                    if (_Color(_Left(_Pnode)) == _Black)

                    {  // rotate red up from right sub-subtree

                        _Color(_Right(_Pnode)) = _Black;

                        _Color(_Pnode) = _Red;

                        std_Tree_Lrotate_long(_Pnode);

                        _Pnode = _Left(_Fixnodeparent);

                    }

                    _Color(_Pnode) = _Color(_Fixnodeparent);

                    _Color(_Fixnodeparent) = _Black;

                    _Color(_Left(_Pnode)) = _Black;

                    std_Tree_Rrotate_long(_Fixnodeparent);

                    break;  // tree now recolored/rebalanced

                }

            }

        _Color(_Fixnode) = _Black;  // ensure stopping node is black

    }

    if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(_Erasednode,false);

    if (0 < _Mysize)

        --_Mysize;

    return (_Make_iter(_Where));  // return successor iterator

}
}   // namespace ns_std_Tree_erase_Tmap_traits_char_pair_Timer_2

// @f4 0x140274470  VC/vector:1184
namespace ns_std_vector_char_std_allocator_char_push_back_Timer {
struct PointerVector {
    void** first;
    void** last;
    void** end;
};

void std_vector_char_std_allocator_char_Reserve_Timer(PointerVector* vector, size_t count);

// Appends a copy of an element, handling a source that lies inside the vector.
void std_vector_char_std_allocator_char_push_back_Timer(PointerVector* vector, void** _Val)
{
    if (_Val < vector->last && vector->first <= _Val) {
        size_t index = _Val - vector->first;
        if (vector->last == vector->end)
            std_vector_char_std_allocator_char_Reserve_Timer(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = vector->first[index];
    } else {
        if (vector->last == vector->end)
            std_vector_char_std_allocator_char_Reserve_Timer(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = *_Val;
    }
    ++vector->last;
}
}   // namespace ns_std_vector_char_std_allocator_char_push_back_Timer

// @f4 0x1429be370  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Timer {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Timer;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Timer(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Timer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Timer

// @f4 0x1429be380  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Timer {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Timer;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Timer(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Timer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Timer

// @f4 0x1429be390  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_Timer[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Timer()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Timer, 0);
}

// @f4 0x1429be3a0  shared/nvflex/timer.cpp:30
namespace ns_init_NVFlex_timeStack {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void std_Wrap_alloc_ctor_List_node(void* object);
void atexit_NVFlex_timeStack();

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

struct Node {
    Node* left;
    Node* right;
};

extern Node* volatile NVFlex_timeStack;

static inline void setSelfPointer(void** slot, void* self)
{
    if (slot)
        *slot = self;
}

void init_NVFlex_timeStack()
{
    {
        uint64_t allocator1;
        std_Wrap_alloc_ctor_List_node(&allocator1);
    }

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    Node* node = (Node*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
    if (!node)
        std::_Xbad_alloc();

    {
        uint64_t allocator2;
        std_Wrap_alloc_ctor_List_node(&allocator2);
    }

    (&node->left)[0] = node;

    {
        uint64_t allocator3;
        std_Wrap_alloc_ctor_List_node(&allocator3);
    }

    setSelfPointer((void**)&node->right, node);

    NVFlex_timeStack = node;
    atexit(atexit_NVFlex_timeStack);
}
}   // namespace ns_init_NVFlex_timeStack

// @f4 0x1429be430  shared/nvflex/timer.cpp:28
namespace ns_init_NVFlex_timings {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void std_Wrap_alloc_ctor_Tree_node_char(void* object);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

struct Node {
    Node* unk00;
    Node* unk08;
    Node* unk10;
    uint8_t unk18;
    uint8_t unk18_hi;
};

extern Node* volatile NVFlex_timings;

typedef void (*Callback)();
void atexit_NVFlex_timings();
void atexit_atonexit(Callback callback);

static inline void setSelfPointer(void** slot, void* self)
{
    if (slot)
        *slot = self;
}

static __forceinline void Help_1()
{
    uint64_t local4;
    std_Wrap_alloc_ctor_Tree_node_char(&local4);
}

void init_NVFlex_timings()
{
    {
      __declspec(align(16)) uint64_t local1;

      std_Wrap_alloc_ctor_Tree_node_char(&local1);
    }

    if (MemoryManager_Instance_uiinitFence != 0x2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    {
      Node* node = (Node*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false);
      if (!node)
          std::_Xbad_alloc();
      {

      uint64_t local2;
      std_Wrap_alloc_ctor_Tree_node_char(&local2);
      }
      (&node->unk00)[0] = node;


      __declspec(align(16)) uint64_t local3;
      std_Wrap_alloc_ctor_Tree_node_char(&local3);
      setSelfPointer((void**)&node->unk08, node);

      {
          int64_t local4;
          std_Wrap_alloc_ctor_Tree_node_char(&local4);
      }
      setSelfPointer((void**)&node->unk10, node);

      node->unk18 = 1; node->unk18_hi = 0x1;
      NVFlex_timings = node;
    }
    atexit_atonexit(atexit_NVFlex_timings);
}
}   // namespace ns_init_NVFlex_timings

// @f4 0x1429be4e0  shared/nvflex/timer.cpp:29
namespace ns_init_NVFlex_timingsCountAndLast {
// src: PC_PDB_2019 0x1429be4e0

extern "C" void atexit_atonexit(void (*)(void));
extern "C" void atexit_NVFlex_timingsCountAndLast();

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t a_size, unsigned int a_alignment, bool a_aligned);

protected:
    static void UpdateInitState(char* a_buffer, unsigned int* a_initFence);
};

namespace std {
    __declspec(dllimport, noreturn) void _Xbad_alloc();

    template <typename T1, typename T2>
    struct pair {
        T1 first;
        T2 second;
    };

    template <typename T_Value, typename T_VoidPtr>
    struct _Tree_node {
        _Tree_node* _Left;
        _Tree_node* _Parent;
        _Tree_node* _Right;
        char _Color;
        char _Isnil;
        T_Value _Myval;
        uint64_t _Unk30;
    };

    template <typename T>
    class allocator {
    public:
        allocator();

        T* allocate(size_t a_count)
        {
            T* p = static_cast<T*>(MemoryManager::GetSingleton()->Allocate(a_count * sizeof(T), 0, false));
            if (!p) {
                std::_Xbad_alloc();
            }
            return p;
        }

        void construct(T** a_where, T* const& a_value)
        {
            ::new (a_where) T*(a_value);
        }
    };
}

typedef std::_Tree_node<std::pair<const char* const, double>, void*> TimingTreeNode;
extern TimingTreeNode* NVFlex_timingsCountAndLast;

namespace NVFlex {
    void init_NVFlex_timingsCountAndLast()
    {
        {
            std::allocator<TimingTreeNode> alloc0;
            TimingTreeNode* node = alloc0.allocate(1);
            std::allocator<TimingTreeNode> alloc1;
            alloc1.construct(&node->_Left, node);
            std::allocator<TimingTreeNode> alloc2;
            alloc2.construct(&node->_Parent, node);
            std::allocator<TimingTreeNode> alloc3;
            alloc3.construct(&node->_Right, node);
            node->_Color = 1;
            node->_Isnil = 1;
            NVFlex_timingsCountAndLast = node;
        }
        return atexit_atonexit(atexit_NVFlex_timingsCountAndLast);
    }
}
}   // namespace ns_init_NVFlex_timingsCountAndLast

// @f4 0x142b613c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Timer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Timer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Timer

// @f4 0x142b613d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Timer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Timer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Timer

// @f4 0x142b613e0
namespace ns_atexit_NVFlex_timeStack {
struct NVFlexTimeNode {
    NVFlexTimeNode* next;
    NVFlexTimeNode* prev;
    double first;
    double second;
};

extern "C" {
    extern NVFlexTimeNode* NVFlex_timeStack;
    extern size_t NVFlex_timeStack_Mysize;
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    void std_Wrap_alloc_ctor_List_node(void* apAlloc);
    void std_Wrap_alloc_destroy_List_node_pair_double_CollisionGeometryCache(void* apAlloc, NVFlexTimeNode** apPtr);
    void std_Wrap_alloc_destroy_List_node_pair_double_CollisionGeometryCache_2(void* apAlloc, void* apPair);
}

class MemoryManager {
public:
    void Deallocate(void* apMem, bool abAligned);
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
    friend struct NVFlexWrapAlloc;
};

struct NVFlexWrapAlloc {
    NVFlexWrapAlloc() { std_Wrap_alloc_ctor_List_node(this); }
    void DestroyPtr(NVFlexTimeNode** apPtr) { std_Wrap_alloc_destroy_List_node_pair_double_CollisionGeometryCache(this, apPtr); }
    void DestroyVal(void* apPair) { std_Wrap_alloc_destroy_List_node_pair_double_CollisionGeometryCache_2(this, apPair); }
    void Deallocate(NVFlexTimeNode* apMem) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(apMem, false);
    }
};

inline NVFlexWrapAlloc GetNVFlexAlloc() {
    return NVFlexWrapAlloc();
}

inline void FreeNVFlexNode(NVFlexTimeNode* apNode) {
    GetNVFlexAlloc().DestroyPtr(&apNode->next);
    GetNVFlexAlloc().DestroyPtr(&apNode->prev);
    GetNVFlexAlloc().DestroyVal(&apNode->first);
    GetNVFlexAlloc().Deallocate(apNode);
}

// src: PC_PDB_2019 0x142b613e0
void atexit_NVFlex_timeStack() {
    NVFlexTimeNode* head = NVFlex_timeStack;
    NVFlexTimeNode* cur = head->next;
    head->next = head;
    NVFlex_timeStack->prev = NVFlex_timeStack;
    head = NVFlex_timeStack;
    NVFlex_timeStack_Mysize = 0;

    while (cur != head) {
        NVFlexTimeNode* next = cur->next;
        FreeNVFlexNode(cur);
        head = NVFlex_timeStack;
        cur = next;
    }

    GetNVFlexAlloc().DestroyPtr(&head->next);
    GetNVFlexAlloc().DestroyPtr(&head->prev);
    GetNVFlexAlloc().Deallocate(head);
}
}   // namespace ns_atexit_NVFlex_timeStack

// @f4 0x142b61530
namespace ns_atexit_NVFlex_timings {
extern "C" void std_Tree_erase_Tmap_traits_char_double_Timer(void* a, void* b, void* c, void* d);
extern "C" void std_Wrap_alloc_ctor_Tree_node_char(void* self);
extern "C" void std_Wrap_alloc_destroy_Tree_node_pair_char_CollisionGeometryCache(void* self, void* ptr);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* NVFlex_timings;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

extern "C" void atexit_NVFlex_timings()
{
    uint8_t local[8];
    void* r8 = NVFlex_timings;
    void* r9 = r8;
    r8 = *reinterpret_cast<void**>(r8);
    std_Tree_erase_Tmap_traits_char_double_Timer(&NVFlex_timings, local, r8, r9);
    void* rbx = NVFlex_timings;
    std_Wrap_alloc_ctor_Tree_node_char(local);
    std_Wrap_alloc_destroy_Tree_node_pair_char_CollisionGeometryCache(local, rbx);
    std_Wrap_alloc_ctor_Tree_node_char(local);
    std_Wrap_alloc_destroy_Tree_node_pair_char_CollisionGeometryCache(local, reinterpret_cast<uint8_t*>(rbx) + 8);
    std_Wrap_alloc_ctor_Tree_node_char(local);
    std_Wrap_alloc_destroy_Tree_node_pair_char_CollisionGeometryCache(local, reinterpret_cast<uint8_t*>(rbx) + 0x10);
    std_Wrap_alloc_ctor_Tree_node_char(local);
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
}
}   // namespace ns_atexit_NVFlex_timings

// @f4 0x142b615e0
namespace ns_atexit_NVFlex_timingsCountAndLast {
extern "C" void std_Tree_erase_Tmap_traits_char_pair_Timer(void* a, void* b, void* c, void* d);
extern "C" void std_Wrap_alloc_ctor_long(void* self);
extern "C" void std_Wrap_alloc_destroy_Tree_node_pair_char_CollisionGeometryCache_2(void* self, void* ptr);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* NVFlex_timingsCountAndLast;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

extern "C" void atexit_NVFlex_timingsCountAndLast()
{
    uint8_t local[8];
    void* r8 = NVFlex_timingsCountAndLast;
    void* r9 = r8;
    r8 = *reinterpret_cast<void**>(r8);
    std_Tree_erase_Tmap_traits_char_pair_Timer(&NVFlex_timingsCountAndLast, local, r8, r9);
    void* rbx = NVFlex_timingsCountAndLast;
    std_Wrap_alloc_ctor_long(local);
    std_Wrap_alloc_destroy_Tree_node_pair_char_CollisionGeometryCache_2(local, rbx);
    std_Wrap_alloc_ctor_long(local);
    std_Wrap_alloc_destroy_Tree_node_pair_char_CollisionGeometryCache_2(local, reinterpret_cast<uint8_t*>(rbx) + 8);
    std_Wrap_alloc_ctor_long(local);
    std_Wrap_alloc_destroy_Tree_node_pair_char_CollisionGeometryCache_2(local, reinterpret_cast<uint8_t*>(rbx) + 0x10);
    std_Wrap_alloc_ctor_long(local);
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
}
}   // namespace ns_atexit_NVFlex_timingsCountAndLast
