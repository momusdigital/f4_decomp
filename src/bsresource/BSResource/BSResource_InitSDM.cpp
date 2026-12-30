#include "f4_common.h"
#include "BSSpinLock.h"
#include <emmintrin.h>

extern __declspec(thread) uint32_t etMemContextS;

namespace BSResource {
    namespace Private { void RegisterDefaultLocations(bool abClearCacheDrives); }
    namespace ReadBuffer { void InitSDM(); }
    namespace Archive2 { void InitSDM(); }
    namespace SDirectory2 { void InitSDM(); }
    void InitSDM(bool abClearCacheDrives);
}

extern "C" const void* const BSResource_GlobalLocations_vftable[];
void BSTSingletonSDMBase_InitSDM_ExtensionToDB();
void* BSResource_GlobalPaths_ctor(void* apBuffer);
void* BSResource_EventSources_ctor(void* apBuffer);
void* BSResource_DevNull_ctor(void* apBuffer);

namespace BSResource {
namespace {
    struct DevNull {
        DevNull();
    };
}
}

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

struct GlobalLocations;
extern GlobalLocations* BSTSingletonSDMBase_pinstanceS_GlobalLocations;

struct GlobalLocationsSDM {
    GlobalLocationsSDM();
    const void* const* pVtable;
    bool bInitialized;
};

inline void Keep(BSSpinLock) {}
union LocationRange { __m128i v; uint64_t q[2]; };
struct GlobalLocations : GlobalLocationsSDM {
    GlobalLocations() { pVtable = BSResource_GlobalLocations_vftable; lock.owningThread = 0; lock.lockCount = 0; Keep(lock); pair.v = _mm_setzero_si128(); uiLast = 0; }
    uint32_t uiUnk10;
    BSSpinLock lock;
    LocationRange pair;
    uint64_t uiLast;
};

inline GlobalLocationsSDM::GlobalLocationsSDM() : bInitialized(false) { BSTSingletonSDMBase_pinstanceS_GlobalLocations = static_cast<GlobalLocations*>(this); }

extern GlobalLocations BSTSingletonSDMOpStaticBuffer_BSResource_GlobalLocations_QBuffer_cBuffer;
struct GlobalPaths { uint8_t pad00[0x30]; GlobalLocations* pLocations; };
extern GlobalPaths* BSTSingletonSDMBase_pinstanceS_GlobalPaths;
extern BSResource::DevNull* BSTSingletonSDMBase_pinstanceS_DevNull;
extern void* BSTSingletonSDMBase_pinstanceS_EventSources;
extern uint8_t BSTSingletonSDMOpStaticBuffer_BSResource_GlobalPaths_QBuffer_cBuffer[0x40];
extern BSResource::DevNull BSTSingletonSDMOpStaticBuffer_BSResource_DevNull_QBuffer_cBuffer;
extern uint8_t BSTSingletonSDMOpStaticBuffer_BSResource_EventSources_QBuffer_cBuffer[0x10];

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

// src: PC_PDB_2019 0x141b7cf20
void BSResource::InitSDM(bool abClearCacheDrives)
{
    MemoryContextScope context(9);
    if (!BSTSingletonSDMBase_pinstanceS_GlobalLocations) {
        GlobalLocations* p = new (&BSTSingletonSDMOpStaticBuffer_BSResource_GlobalLocations_QBuffer_cBuffer) GlobalLocations;
        p->bInitialized = true;
        BSTSingletonSDMBase_pinstanceS_GlobalLocations = p;
    }
    BSTSingletonSDMBase_InitSDM_ExtensionToDB();
    Private::RegisterDefaultLocations(abClearCacheDrives);
    ReadBuffer::InitSDM();
    if (!BSTSingletonSDMBase_pinstanceS_GlobalPaths)
        BSTSingletonSDMBase_pinstanceS_GlobalPaths = (GlobalPaths*)BSResource_GlobalPaths_ctor(BSTSingletonSDMOpStaticBuffer_BSResource_GlobalPaths_QBuffer_cBuffer);
    BSTSingletonSDMBase_pinstanceS_GlobalPaths->pLocations = BSTSingletonSDMBase_pinstanceS_GlobalLocations;
    if (!BSTSingletonSDMBase_pinstanceS_DevNull)
        BSTSingletonSDMBase_pinstanceS_DevNull = (BSResource::DevNull*)BSResource_DevNull_ctor(&BSTSingletonSDMOpStaticBuffer_BSResource_DevNull_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_EventSources)
        BSTSingletonSDMBase_pinstanceS_EventSources = BSResource_EventSources_ctor(BSTSingletonSDMOpStaticBuffer_BSResource_EventSources_QBuffer_cBuffer);
    Archive2::InitSDM();
    SDirectory2::InitSDM();
}
