// Functions of Scaleform/kernel/heappt/HeapPT_Starter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstring>

// @f4 0x14241d520  Scaleform/kernel/heappt/HeapPT_Starter.cpp:28
void Scaleform_HeapPT_Granulator_ctor(unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned __int64);

unsigned __int64 Scaleform_HeapPT_Starter_ctor(unsigned __int64 auiArg0, unsigned __int64 sysAlloc, unsigned __int64 granularity, unsigned __int64 headerPageSize)
{
	Scaleform_HeapPT_Granulator_ctor(auiArg0, sysAlloc, 0x100, granularity, headerPageSize);
	return auiArg0;
}

// @f4 0x14241d550  Scaleform/kernel/heappt/HeapPT_Starter.cpp:32
void Scaleform_HeapPT_Granulator_Alloc();

void Scaleform_HeapPT_Starter_Alloc(void)
{
    Scaleform_HeapPT_Granulator_Alloc();
    return;
}

// @f4 0x14241d560  Scaleform/kernel/heappt/HeapPT_Starter.cpp:38
void Scaleform_HeapPT_Granulator_Free();

void Scaleform_HeapPT_Starter_Free(void)
{
    Scaleform_HeapPT_Granulator_Free();
    return;
}

// @f4 0x14241d570  Scaleform/kernel/heappt/HeapPT_Starter.cpp:44
uint64_t Scaleform_HeapPT_Granulator_VisitMem(uint64_t, uint64_t, uint32_t, uint32_t);

uint64_t Scaleform_HeapPT_Starter_VisitMem(uint64_t self, uint64_t visitor)
{
    return Scaleform_HeapPT_Granulator_VisitMem(self, visitor, static_cast<uint32_t>(static_cast<uint64_t>(3) - 0x1), 3);
}

// @f4 0x14241d580  Scaleform/kernel/heappt/HeapPT_Starter.cpp:51
void* Scaleform_HeapPT_Granulator_VisitSegments(void* a, void* b, uint32_t c, uint32_t d);

// Reasoned: Scaleform_HeapPT_Granulator_VisitSegments with its fixed arguments (2, 0x82).
void* Scaleform_HeapPT_Starter_VisitSegments(void* a, void* visitor)
{
    return Scaleform_HeapPT_Granulator_VisitSegments(a, visitor, 2, 0x82);
}
