// Functions of Havok/common/base/system/hardware/hkHardwareInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141891a10  Havok/common/base/system/hardware/hkHardwareInfo.cpp:164
namespace ns_hkHardwareInfo_calcNumHardwareThreads {
// Windows system info types (the kit has no windows.h)
struct _SYSTEM_INFO
{
    unsigned long dwOemId;
    unsigned long dwPageSize;
    void* lpMinimumApplicationAddress;
    void* lpMaximumApplicationAddress;
    unsigned __int64 dwActiveProcessorMask;
    unsigned long dwNumberOfProcessors;
    unsigned long dwProcessorType;
    unsigned long dwAllocationGranularity;
    unsigned short wProcessorLevel;
    unsigned short wProcessorRevision;
};

enum _LOGICAL_PROCESSOR_RELATIONSHIP
{
    RelationProcessorCore,
    RelationNumaNode,
    RelationCache,
    RelationProcessorPackage,
    RelationGroup,
    RelationAll = 0xffff
};

enum _PROCESSOR_CACHE_TYPE
{
    CacheUnified,
    CacheInstruction,
    CacheData,
    CacheTrace
};

struct _CACHE_DESCRIPTOR
{
    unsigned char Level;
    unsigned char Associativity;
    unsigned short LineSize;
    unsigned long Size;
    _PROCESSOR_CACHE_TYPE Type;
};

struct _SYSTEM_LOGICAL_PROCESSOR_INFORMATION
{
    unsigned __int64 ProcessorMask;
    _LOGICAL_PROCESSOR_RELATIONSHIP Relationship;
    union
    {
        struct
        {
            unsigned char Flags;
        } ProcessorCore;
        struct
        {
            unsigned long NodeNumber;
        } NumaNode;
        _CACHE_DESCRIPTOR Cache;
        unsigned __int64 Reserved[2];
    };
};

struct HINSTANCE__;
typedef int (__stdcall* FARPROC)();
typedef int (__stdcall* GetLogicalProcessorInformationFunc)(_SYSTEM_LOGICAL_PROCESSOR_INFORMATION* buffer, unsigned long* returnedLength);

extern "C" __declspec(dllimport) void __stdcall GetSystemInfo(_SYSTEM_INFO* systemInfo);
extern "C" __declspec(dllimport) HINSTANCE__* __stdcall LoadLibraryA(const char* fileName);
extern "C" __declspec(dllimport) FARPROC __stdcall GetProcAddress(HINSTANCE__* module, const char* procName);
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HINSTANCE__* module);

// Havok 2014.1 hkHardwareInfo.h
class hkHardwareInfo
{
public:
    static int calcNumHardwareThreads();
};

// src: PC_PDB_2019 0x141891a10
int hkHardwareInfo::calcNumHardwareThreads()
{
    _SYSTEM_INFO lpSystemInfo;
    GetSystemInfo(&lpSystemInfo);
    int numThreads = (int)lpSystemInfo.dwNumberOfProcessors < 12 ? (int)lpSystemInfo.dwNumberOfProcessors : 12;

    HINSTANCE__* kernel = LoadLibraryA("kernel32.dll");
    if (kernel)
    {
        GetLogicalProcessorInformationFunc getInfo = (GetLogicalProcessorInformationFunc)GetProcAddress(kernel, "GetLogicalProcessorInformation");
        if (getInfo)
        {
            _SYSTEM_LOGICAL_PROCESSOR_INFORMATION buffer[128];
            unsigned long length = 0;
            getInfo(0, &length);
            if (length <= sizeof(buffer))
            {
                getInfo(buffer, &length);
                numThreads = 0;
                _SYSTEM_LOGICAL_PROCESSOR_INFORMATION* info = buffer;
                for (unsigned long offset = 0; offset < length; offset += sizeof(_SYSTEM_LOGICAL_PROCESSOR_INFORMATION))
                {
                    if (info->Relationship == RelationProcessorCore)
                    {
                        numThreads++;
                    }
                    info++;
                }
            }
        }
        FreeLibrary(kernel);
    }
    return numThreads;
}
}   // namespace ns_hkHardwareInfo_calcNumHardwareThreads

// @f4 0x141891b00  Havok/common/base/system/hardware/hkHardwareInfo.cpp:37
namespace ns_hkHardwareInfocreate {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator {
    virtual void unk00();
    virtual void* blockAlloc(uint32_t index);
};

struct ThreadData1b00 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    hkMemoryAllocator* provider;
};

void* hkHardwareInfo_ctor(void* value);

void* hkHardwareInfocreate()
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadData1b00* threadData = (ThreadData1b00*)((uint8_t*)tls + 0x58);
    hkMemoryAllocator* provider = *(hkMemoryAllocator**)threadData;
    void* result = provider->blockAlloc(0x18);
    if (result != 0)
        return hkHardwareInfo_ctor(result);
    return 0;
}
}   // namespace ns_hkHardwareInfocreate

// @f4 0x141891b40  Havok/common/base/system/hardware/hkHardwareInfo.cpp:43
int get_cpuid(int leaf, unsigned int* eaxOut, unsigned int* ebxOut, unsigned int* ecxOut, unsigned int* edxOut)
{
    int cpuInfo[4];
    memset(cpuInfo, 0, sizeof(cpuInfo));
    __cpuid(cpuInfo, leaf);
    *eaxOut = cpuInfo[0];
    *ebxOut = cpuInfo[1];
    *ecxOut = cpuInfo[2];
    *edxOut = cpuInfo[3];
    return cpuInfo[0];
}

// @f4 0x141891bb0  Havok/common/base/system/hardware/hkHardwareInfo.h:64
namespace ns_hkHardwareInfo_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkHardwareInfo_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkHardwareInfo_operator_new

// @f4 0x141891be0  Havok/common/base/system/hardware/hkHardwareInfo.h:64
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkHardwareInfo_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141891c30
namespace ns_hkHardwareInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkHardwareInfo_scalar_deleting_dtor

// @f4 0x142ae2190  Havok/common/base/system/hardware/hkHardwareInfo.cpp:37
extern "C" {
    extern void* hkSingletonInitList_2;
    extern void* hkSingletonRegisterhkHardwareInfo_m_next;
    extern float hkSingletonRegisterhkHardwareInfo;
}

void init_hkSingletonRegisterhkHardwareInfo() {
    void* temp = hkSingletonInitList_2;
    hkSingletonRegisterhkHardwareInfo_m_next = temp;
    hkSingletonInitList_2 = (void*)&hkSingletonRegisterhkHardwareInfo;
}
