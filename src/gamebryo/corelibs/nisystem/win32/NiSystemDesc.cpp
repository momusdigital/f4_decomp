// Functions of gamebryo/corelibs/nisystem/win32/NiSystemDesc in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

// @f4 0x141b40120  gamebryo/corelibs/nisystem/win32/NiSystemDesc.cpp:24
namespace ns_NiSystemDesc_InitSystemDesc {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void* NiSystemDesc_ms_pkSystemDesc;

struct TimingInfo
{
    uint32_t processorCount;
    float frequency;
};
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);

void NiSystemDesc_InitSystemDesc()
{
    if ((*&MemoryManager_Instance_uiinitFence) != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    TimingInfo* info = (TimingInfo*)MemoryManager_Allocate(reinterpret_cast<uint64_t*>(MemoryManager_Instance_cbuffer), 8, 0, 0);
    if (info)
    {
        SYSTEM_INFO sysInfo;
        GetSystemInfo(&sysInfo);
        info->processorCount = sysInfo.dwNumberOfProcessors;

        LARGE_INTEGER frequency;
        QueryPerformanceFrequency(&frequency);
        info->frequency = (float)frequency.QuadPart;

        NiSystemDesc_ms_pkSystemDesc = info;
    }
    else
    {
        NiSystemDesc_ms_pkSystemDesc = 0;
    }
}
}   // namespace ns_NiSystemDesc_InitSystemDesc

// @f4 0x141b401b0  gamebryo/corelibs/nisystem/win32/NiSystemDesc.cpp:30
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* NiSystemDesc_ms_pkSystemDesc;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiSystemDesc_ShutdownSystemDesc()
{
    void* value = NiSystemDesc_ms_pkSystemDesc;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
}

// @f4 0x141b40200  gamebryo/corelibs/nisystem/win32/NiSystemDesc.cpp:35
namespace ns_NiSystemDesc_ctor {
extern "C" __declspec(dllimport) void __stdcall GetSystemInfo(void* info);
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(long long* frequency);

// src: reasoned; the SYSTEM_INFO block (processor count at +0x20)
struct SystemInfo {
    char unk00[0x20];
    unsigned int processors;  // 20
    char rest[0xc];
};

struct NiSystemDesc {
    unsigned int m_uiNumLogicalProcessors;  // 00
    float m_fPCCyclesPerSecond;          // 04
};

// src: Windows import (GetSystemInfo, QueryPerformanceFrequency); records the processor count and timer frequency. Name unknown.
NiSystemDesc* NiSystemDesc_ctor(NiSystemDesc* platform)
{
    SystemInfo kInfo;
    GetSystemInfo(&kInfo);
    platform->m_uiNumLogicalProcessors = kInfo.processors;
    long long frequency;
    QueryPerformanceFrequency(&frequency);
    platform->m_fPCCyclesPerSecond = (float)frequency;
    return platform;
}
}   // namespace ns_NiSystemDesc_ctor
