// Functions of Havok/behavior/behavior/classes/reflections/hkbGeneratorPartitionInfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <string.h>
#include <new>
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "shared/AllocatorVtable.h"

// @f4 0x1419cbda0  Havok/behavior/behavior/classes/reflections/hkbGeneratorPartitionInfoReflection.cpp:67
void finishLoadedObjecthkbGeneratorPartitionInfo()
{
}

// @f4 0x1419cbdb0  Havok/behavior/behavior/classes/reflections/hkbGeneratorPartitionInfoReflection.cpp:73
void cleanupLoadedObjecthkbGeneratorPartitionInfo()
{
}

// @f4 0x1419cbdc0  Havok/behavior/behavior/generator/hkbGeneratorPartitionInfo.h:33
// src: PC_PDB_2019 0x1419cbdc0  hkbGeneratorPartitionInfo::hkbGeneratorPartitionInfo(hkFinishLoadedObjectFlag flag)
struct hkbGeneratorPartitionInfo_ctor_hkFinishLoadedObjectFlag
{
    hkbGeneratorPartitionInfo_ctor_hkFinishLoadedObjectFlag();
};

hkbGeneratorPartitionInfo_ctor_hkFinishLoadedObjectFlag::hkbGeneratorPartitionInfo_ctor_hkFinishLoadedObjectFlag()
{
}

// @f4 0x1419cbdd0  Havok/behavior/behavior/generator/hkbGeneratorPartitionInfo.h:18
namespace ns_hkbGeneratorPartitionInfo_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

void hkbGeneratorPartitionInfo_operator_delete(void* p)
{
    if (p != 0)
    {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable*)*(void**)allocator)->deallocate(allocator, p, 0x28);
    }
}
}   // namespace ns_hkbGeneratorPartitionInfo_operator_delete

// @f4 0x1419cbe10
namespace ns_hkbGeneratorPartitionInfo_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

int64_t hkbGeneratorPartitionInfo_scalar_deleting_dtor(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  if (((argument2 & 1) != 0) && (argument1 != 0)) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x28));
  }
  return argument1;
}
}   // namespace ns_hkbGeneratorPartitionInfo_scalar_deleting_dtor

// @f4 0x142ae5f40  Havok/behavior/behavior/classes/reflections/hkbGeneratorPartitionInfoReflection.cpp:57
extern unsigned char hkbGeneratorPartitionInfo_Members[];
extern unsigned char hkbGeneratorPartitionInfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbGeneratorPartitionInfoClass()
{
    hkClass_ctor(hkbGeneratorPartitionInfoClass, "hkbGeneratorPartitionInfo", 0, 40, 0, 0, 0, 0, hkbGeneratorPartitionInfo_Members, 4, 0, 0, 0, 0);
}
