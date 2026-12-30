// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "types/ExtraDataList.h"

// @f4 0x140092690  shared/extradata/ExtraDataList.cpp:15586
namespace ns_ExtraDataList_SetLightEndDistanceCap {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};


class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) throw() : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() throw() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

struct BSExtraData
{
    explicit BSExtraData(uint8_t aucType) throw() : pNext(0), usFlags(0), ucType(aucType) {}
    virtual ~BSExtraData() throw();
    void DeleteThis() throw() { delete this; }
    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

extern float ExtraLightDataStruct_fDefaultFOV, ExtraLightDataStruct_fDefaultFade, ExtraLightDataStruct_fDefaultEndDistanceCap, ExtraLightDataStruct_fDefaultShadowDepthBias, ExtraLightDataStruct_fDefaultSpotNearClip, ExtraLightDataStruct_fDefaultVolumetricLightIntensity;

class ExtraLightData : public BSExtraData
{
public:
    ExtraLightData() throw() : BSExtraData(0x91)
    {
        fFOV = ExtraLightDataStruct_fDefaultFOV;
        Data_fFade = ExtraLightDataStruct_fDefaultFade;
        fEndDistanceCap = ExtraLightDataStruct_fDefaultEndDistanceCap;
        fShadowDepthBias = ExtraLightDataStruct_fDefaultShadowDepthBias;
        fNearClip = ExtraLightDataStruct_fDefaultSpotNearClip;
        fVolumetricIntensity = ExtraLightDataStruct_fDefaultVolumetricLightIntensity;
    }
    virtual ~ExtraLightData() throw();
    static void* operator new(size_t size) throw() { return MemoryManager::Instance().Allocate(size, 0, false); }

    __forceinline bool IsDefault() const throw()
    {
        return ExtraLightDataStruct_fDefaultFOV == fFOV && ExtraLightDataStruct_fDefaultFade == Data_fFade && ExtraLightDataStruct_fDefaultEndDistanceCap == fEndDistanceCap &&
               ExtraLightDataStruct_fDefaultShadowDepthBias == fShadowDepthBias && ExtraLightDataStruct_fDefaultSpotNearClip == fNearClip &&
               ExtraLightDataStruct_fDefaultVolumetricLightIntensity == fVolumetricIntensity;
    }

    float fFOV;
    float Data_fFade;
    float fEndDistanceCap;
    float fShadowDepthBias;
    float fNearClip;
    float fVolumetricIntensity;
};

class BaseExtraList
{
public:
    BSExtraData* pHead;
    void* pTail;
    uint8_t* pFlags;
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char acType) throw();
    void SetLightEndDistanceCap(float afEndDistanceCap);

    void* vfptr;
    BaseExtraList kExtraData;
    BSReadWriteLock kExtraRWLock;
};

extern BSExtraData* BaseExtraList_UnlinkExtra(BaseExtraList* self, uint8_t acType) throw();  // BaseExtraList::UnlinkExtra
extern BSExtraData* ExtraDataList_AddExtra(ExtraDataList* self, BSExtraData* apExtra) throw();  // ExtraDataList::AddExtra

// src: PC_PDB_2019 0x140092690
void ExtraDataList::SetLightEndDistanceCap(float afEndDistanceCap)
{
    ScopedMemoryContext scope(0x5e);
    ExtraLightData* pExtra = (ExtraLightData*)GetByType(0x91);
    if (pExtra)
    {
        pExtra->fEndDistanceCap = afEndDistanceCap;
        if (pExtra->IsDefault())
        {
            BSAutoWriteLock lock(&kExtraRWLock);
            BSExtraData* pOld = BaseExtraList_UnlinkExtra(&kExtraData, pExtra->ucType);
            if (pOld)
                pOld->DeleteThis();
        }
    }
    else if (afEndDistanceCap != 0.0f)
    {
        pExtra = new ExtraLightData;
        pExtra->fEndDistanceCap = afEndDistanceCap;
        ExtraDataList_AddExtra(this, pExtra);
    }
}
}   // namespace ns_ExtraDataList_SetLightEndDistanceCap

// @f4 0x140092d20  shared/extradata/ExtraDataList.cpp:15683
namespace ns_ExtraDataList_SetLightVolumetricIntensity {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

static __forceinline void* MemoryManagerAllocate(size_t size) throw()
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}


class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) throw() : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() throw() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

struct BSExtraData
{
    explicit BSExtraData(uint8_t aucType) throw() : pNext(0), usFlags(0), ucType(aucType) {}
    virtual ~BSExtraData() throw();
    void DeleteThis() throw() { delete this; }
    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

extern float ExtraLightDataStruct_fDefaultFOV, ExtraLightDataStruct_fDefaultFade, ExtraLightDataStruct_fDefaultEndDistanceCap, ExtraLightDataStruct_fDefaultShadowDepthBias, ExtraLightDataStruct_fDefaultSpotNearClip, ExtraLightDataStruct_fDefaultVolumetricLightIntensity;

class ExtraLightData : public BSExtraData
{
public:
    ExtraLightData() throw() : BSExtraData(0x91)
    {
        fFOV = ExtraLightDataStruct_fDefaultFOV;
        Data_fFade = ExtraLightDataStruct_fDefaultFade;
        fEndDistanceCap = ExtraLightDataStruct_fDefaultEndDistanceCap;
        fShadowDepthBias = ExtraLightDataStruct_fDefaultShadowDepthBias;
        fNearClip = ExtraLightDataStruct_fDefaultSpotNearClip;
        fVolumetricIntensity = ExtraLightDataStruct_fDefaultVolumetricLightIntensity;
    }
    virtual ~ExtraLightData() throw();
    static void* operator new(size_t size) throw() { return MemoryManagerAllocate(size); }

    __forceinline bool IsDefault() const throw()
    {
        return ExtraLightDataStruct_fDefaultFOV == fFOV && ExtraLightDataStruct_fDefaultFade == Data_fFade && ExtraLightDataStruct_fDefaultEndDistanceCap == fEndDistanceCap &&
               ExtraLightDataStruct_fDefaultShadowDepthBias == fShadowDepthBias && ExtraLightDataStruct_fDefaultSpotNearClip == fNearClip &&
               ExtraLightDataStruct_fDefaultVolumetricLightIntensity == fVolumetricIntensity;
    }

    float fFOV;
    float Data_fFade;
    float fEndDistanceCap;
    float fShadowDepthBias;
    float fNearClip;
    float fVolumetricIntensity;
};

class BaseExtraList
{
public:
    BSExtraData* pHead;
    void* pTail;
    uint8_t* pFlags;
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char acType) throw();
    void SetLightVolumetricIntensity(float afVolumetricIntensity);

    void* vfptr;
    BaseExtraList kExtraData;
    BSReadWriteLock kExtraRWLock;
};

extern BSExtraData* BaseExtraList_UnlinkExtra(BaseExtraList* self, uint8_t acType) throw();  // BaseExtraList::UnlinkExtra
extern BSExtraData* ExtraDataList_AddExtra(ExtraDataList* self, BSExtraData* apExtra) throw();  // ExtraDataList::AddExtra

// src: PC_PDB_2019 0x140092d20
void ExtraDataList::SetLightVolumetricIntensity(float afVolumetricIntensity)
{
    ScopedMemoryContext scope(0x5e);
    ExtraLightData* pExtra = (ExtraLightData*)GetByType(0x91);
    if (pExtra)
    {
        pExtra->fVolumetricIntensity = afVolumetricIntensity;
        if (pExtra->IsDefault())
        {
            BSAutoWriteLock lock(&kExtraRWLock);
            BSExtraData* pOld = BaseExtraList_UnlinkExtra(&kExtraData, pExtra->ucType);
            if (pOld)
                pOld->DeleteThis();
        }
    }
    else if (afVolumetricIntensity != 0.0f)
    {
        pExtra = new ExtraLightData;
        pExtra->fVolumetricIntensity = afVolumetricIntensity;
        ExtraDataList_AddExtra(this, pExtra);
    }
}
}   // namespace ns_ExtraDataList_SetLightVolumetricIntensity

// @f4 0x140094520  shared/extradata/ExtraDataList.cpp:10972
namespace ns_ExtraDataList_SetNorthRotation {
// The thread's current memory context.
extern __declspec(thread) int etMemContextS;

// Switches the thread's memory context for the lifetime of the object.
struct MemoryContextTracker {
    explicit MemoryContextTracker(int context) : savedContext(etMemContextS) { etMemContextS = context; }
    ~MemoryContextTracker() { etMemContextS = savedContext; }

    int savedContext;
};

class BSExtraData;

class MemoryManager {
    friend class BSExtraData;

public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// The memory manager's storage and its initialisation fence.
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


class BSExtraData {
public:
    static void* operator new(size_t auiSize)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(auiSize, 0, false);
    }
    static void operator delete(void*) {}

    BSExtraData() : pNext(0), usFlags(0), ucType(0) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// The north rotation of an interior cell.
class ExtraNorthRotation : public BSExtraData {
public:
    ExtraNorthRotation();
    virtual ~ExtraNorthRotation();

    float fNorthRot;
};

class ExtraDataList {
public:
    enum { kNorthRotation = 0x42 };

    BSExtraData* GetExtraData(uint8_t aucType);  // GetByType
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aucType);
    void SetNorthRotation(float afVal);
};

// Sets the north rotation extra, or removes it for zero.  src: PC_PDB_2019 0x140094520
void ExtraDataList::SetNorthRotation(float afVal)
{
    MemoryContextTracker tracker(0x5e);
    if (afVal != 0.0f) {
        ExtraNorthRotation* pExtra = static_cast<ExtraNorthRotation*>(GetExtraData(kNorthRotation));
        if (pExtra) {
            pExtra->fNorthRot = afVal;
        } else {
            pExtra = new ExtraNorthRotation();
            pExtra->fNorthRot = afVal;
            AddExtra(pExtra);
        }
    } else {
        RemoveExtra(kNorthRotation);
    }
}
}   // namespace ns_ExtraDataList_SetNorthRotation

// @f4 0x1400979b0  shared/extradata/ExtraDataList.cpp:15738
extern __declspec(thread) uint32_t etMemContextS;
extern const float real_3f800000;

class BSExtraData
{
public:
    BSExtraData(uint8_t aucType)
        : pNext(nullptr)
        , usFlags(0)
        , ucType(aucType)
    {
    }

    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

class ExtraHeadTrackingWeight : public BSExtraData
{
public:
    ExtraHeadTrackingWeight()
        : BSExtraData(0x94)
        , fWeight(1.0f)
    {
    }

    void* operator new(size_t aSize)
    {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    virtual ~ExtraHeadTrackingWeight();

    float fWeight;
};

extern "C" BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* apList, uint8_t aucType);


struct MemoryManagerAutoContext
{
    MemoryManagerAutoContext(uint32_t auiContext)
        : uiPrevContext(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~MemoryManagerAutoContext()
    {
        etMemContextS = uiPrevContext;
    }

    uint32_t uiPrevContext;
};

// Sets or removes the head tracking weight extra data entry on this list.
// src: PC_PDB_2019 0x1400979b0
void ExtraDataList::SetHeadTrackingWeight(float afWeight)
{
    MemoryManagerAutoContext autoContext(0x5e);

    if (afWeight == real_3f800000)
    {
        RemoveExtra(0x94);
    }
    else
    {
        ExtraHeadTrackingWeight* pExtra = static_cast<ExtraHeadTrackingWeight*>(ExtraDataList_GetExtraData(this, 0x94));
        if (!pExtra)
        {
            pExtra = new ExtraHeadTrackingWeight();
            AddExtra(pExtra);
        }
        pExtra->fWeight = afWeight;
    }
}
