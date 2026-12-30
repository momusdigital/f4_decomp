// Functions of Scaleform/kernel/heappt/HeapPT_Root in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1422f37e0  Scaleform/kernel/heappt/HeapPT_Root.cpp:188
namespace ns_Scaleform_HeapPT_SysAllocWrapper_ctor {
extern const unsigned char Scaleform_HeapPT_SysAllocGranulator_vftable[];
extern const unsigned char Scaleform_HeapPT_SysAllocWrapper_vftable[];

namespace Scaleform { class SysAllocPaged; }
void Scaleform_HeapPT_SysAllocGranulator_Init(void* alloc, Scaleform::SysAllocPaged* sysAlloc);

namespace Scaleform {

struct SysAllocPagedInfo {
    unsigned __int64 MinAlign;
    unsigned __int64 field_08;
    unsigned __int64 Granularity;
    unsigned __int64 field_18;
    unsigned __int64 field_20;
    unsigned __int64 field_28;
};

class SysAllocPaged {
public:
    virtual ~SysAllocPaged();
    virtual void fn1();
    virtual void fn2();
    virtual void GetInfo(SysAllocPagedInfo* info);
};

namespace HeapPT {

class SysAllocGranulator {
public:
    const unsigned char* vftable;
    void* pGranulator;
    unsigned __int64 SysDirectThreshold;
    unsigned __int64 field_18;
    unsigned __int64 MinAlign;
    unsigned __int64 MaxAlign;
    unsigned __int64 SysDirectFootprint;
    char reserved[0x100];
};

class SysAllocWrapper {
public:
    SysAllocWrapper(SysAllocPaged* sysAlloc); // src: PC_PDB_2019 0x1422f37e0
    const unsigned char* vftable;
    SysAllocGranulator Allocator;
    SysAllocPaged* pSrcAlloc;
    SysAllocPaged* pSysAlloc;
    unsigned __int64 SysGranularity;
    unsigned __int64 MinAlign;
    unsigned __int64 UsedSpace;
};

SysAllocWrapper::SysAllocWrapper(SysAllocPaged* sysAlloc) // src: PC_PDB_2019 0x1422f37e0
{
    SysAllocGranulator* pAllocator = &this->Allocator;
    this->vftable = Scaleform_HeapPT_SysAllocWrapper_vftable;
    pAllocator->vftable = Scaleform_HeapPT_SysAllocGranulator_vftable;
    pAllocator->pGranulator = nullptr;
    pAllocator->SysDirectThreshold = 0;
    pAllocator->MinAlign = 0;
    pAllocator->MaxAlign = 0;
    pAllocator->SysDirectFootprint = 0;
    this->pSrcAlloc = sysAlloc;
    this->pSysAlloc = sysAlloc;
    this->SysGranularity = 0x1000;
    this->MinAlign = 1;
    this->UsedSpace = 0;

    SysAllocPagedInfo i;
    i.MinAlign = 0;
    i.field_08 = 0;
    i.Granularity = 0;
    i.field_18 = 0;
    i.field_20 = 0;
    i.field_28 = 0;
    sysAlloc->GetInfo(&i);

    if (i.Granularity != 0)
    {
        Scaleform_HeapPT_SysAllocGranulator_Init(pAllocator, sysAlloc);
        this->pSysAlloc = reinterpret_cast<SysAllocPaged*>(pAllocator);
        this->SysGranularity = i.Granularity;
    }
    if (this->MinAlign < i.MinAlign)
        this->MinAlign = i.MinAlign;
}

} // namespace HeapPT
} // namespace Scaleform
}   // namespace ns_Scaleform_HeapPT_SysAllocWrapper_ctor

// @f4 0x1422f4500  Scaleform/kernel/heappt/HeapPT_Root.cpp:52
namespace ns_Scaleform_HeapPT_SysAllocGranulator_Init {
namespace Scaleform {

class SysAllocPaged {
public:
    virtual void Fn0();
    virtual void Fn1();
    virtual void Fn2();
    virtual void GetGranularity(void* info);
};

namespace HeapPT {

struct Granulator {
    SysAllocPaged* alloc;
};

extern "C" Granulator* Scaleform_HeapPT_Granulator_ctor(void* place, SysAllocPaged* sysAlloc,
                                      unsigned __int64 a, unsigned __int64 b, unsigned __int64 c);

struct K2Info {
    unsigned __int64 minAlign;
    unsigned __int64 maxAlign;
    unsigned __int64 unused1;
    unsigned __int64 sysDirect;
    unsigned __int64 maxGran;
    unsigned __int64 unused2;
};

class SysAllocGranulator {
public:
    SysAllocPaged base;
    Granulator* pGranulator;
    unsigned __int64 SysDirectThreshold;
    unsigned __int64 MaxHeapGranularity;
    unsigned __int64 MinAlign;
    unsigned __int64 MaxAlign;
    unsigned __int64 SysDirectFootprint;
    unsigned char PrivateData[0x100];

    void Init(SysAllocPaged* sysAlloc);
};

// src: PC_PDB_2019 0x1422f4500
void SysAllocGranulator::Init(SysAllocPaged* sysAlloc)
{
    Granulator* g;
    if (PrivateData)
        g = Scaleform_HeapPT_Granulator_ctor(PrivateData, sysAlloc, 0x1000, 0x1000, 0x2000);
    else
        g = 0;
    pGranulator = g;
    K2Info i;
    memset(&i, 0, sizeof(i));
    g->alloc->GetGranularity(&i);
    SysDirectThreshold = i.sysDirect;
    MaxAlign = i.maxAlign;
    MaxHeapGranularity = i.maxGran;
    MinAlign = i.minAlign;
    if (!MinAlign)
        MinAlign = 1;
    if (!MaxAlign)
        MaxAlign = 0x8000000000000000ULL;
}

}}
}   // namespace ns_Scaleform_HeapPT_SysAllocGranulator_Init
