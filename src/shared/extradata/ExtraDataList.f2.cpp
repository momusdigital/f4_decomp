// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include <new>
#include "MemoryManager.h"
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include "types/ExtraLightDataStruct.h"
#include "BSExtraData.h"
#include "types/ExtraLightData.h"
#include "NiPoint3.h"
#include "types/BaseExtraList.h"

// @f4 0x140086ec0  shared/extradata/ExtraDataList.cpp:6790
namespace ns_ExtraDataList_SetHealthPerc {
extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

extern const float real_bf800000;   // -1.0f
extern const float real_3f800000;   // 1.0f

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
};

// src: PC_PDB_2019 (ExtraHealth)
class ExtraHealth : public BSExtraData
{
public:
    ExtraHealth(float afHealth) throw();

    char unk08[0x10];   // 08 (BSExtraData fields)
    float fHealth;      // 18
};

// src: PC_PDB_2019 (EXTRA_DATA_TYPE)
enum EXTRA_DATA_TYPE
{
    kHealth = 0x25
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void SetHealthPerc(float afHealthPerc) throw();

    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(unsigned char aeType);
};

// src: PC_PDB_2019 (ExtraDataList::GetByType returns struct BSExtraData*; class-key mismatch, so called by address)
BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* apList, unsigned char aeType);

// src: PC_PDB_2019 0x140086ec0
// Full health (or the -1 "unset" value) needs no extra data; anything else is kept in an ExtraHealth.
void ExtraDataList::SetHealthPerc(float afHealth) throw()
{
    MemoryContextScope scope(0x5e);
    if (afHealth != real_bf800000 && afHealth != real_3f800000) {
        ExtraHealth* pHealth = (ExtraHealth*)ExtraDataList_GetExtraData(this, kHealth);
        if (pHealth)
            pHealth->fHealth = afHealth;
        else
            AddExtra(new ExtraHealth(afHealth));
    } else {
        RemoveExtra(kHealth);
    }
}
}   // namespace ns_ExtraDataList_SetHealthPerc

// @f4 0x1400875f0  shared/extradata/ExtraDataList.cpp:6955
namespace ns_ExtraDataList_SetCreatureAwakeSound {
struct ExtraDataList;

// Sound settings a creature plays when it wakes up.
struct BGSAwakeSoundData
{
    int32_t hSound_iSoundID;
    uint32_t unk04;
    uint32_t uiSoundFormID;
    float fVolume;
    uint32_t eState;
};

// Common header of every extra-data record.
struct BSExtraData
{
    BSExtraData(uint8_t recordType) : next(0), linkFlags(0), type(recordType) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t linkFlags;
    uint8_t type;
};

// Extra-data record of type 0x79 holding the creature's awake sound.
struct ExtraCreatureAwakeSound : BSExtraData
{
    ExtraCreatureAwakeSound(const BGSAwakeSoundData& value) : BSExtraData(0x79), sound(value) {}
    virtual ~ExtraCreatureAwakeSound();

    BGSAwakeSoundData sound;
};

extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised
extern const float real_3f800000; // default awake sound volume

ExtraCreatureAwakeSound* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
void ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, uint8_t type);
void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

// Stores the awake sound in the list's type-0x79 record, creating the record when missing; a missing or default
// sound removes it.
void ExtraDataList_SetCreatureAwakeSound(ExtraDataList* list, const BGSAwakeSoundData* apNewData)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    if (apNewData && (apNewData->hSound_iSoundID != -1 || real_3f800000 != apNewData->fVolume || apNewData->eState != 0))
    {
        ExtraCreatureAwakeSound* extra = ExtraDataList_GetExtraData(list, 0x79);
        if (extra)
        {
            extra->sound = *apNewData;
        }
        else
        {
            void* memory = AllocateExtra(sizeof(ExtraCreatureAwakeSound));
            ExtraDataList_AddExtra(list, memory ? new (memory) ExtraCreatureAwakeSound(*apNewData) : 0);
        }
    }
    else
    {
        ExtraDataList_RemoveExtra_uchar(list, 0x79);
    }
    scope.Leave();
}
}   // namespace ns_ExtraDataList_SetCreatureAwakeSound

// @f4 0x140092240  shared/extradata/ExtraDataList.cpp:15528
namespace ns_ExtraDataList_SetLightFOV {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

static __forceinline void* MemoryManagerAllocate(size_t size) throw()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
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
        return fFOV == ExtraLightDataStruct_fDefaultFOV && ExtraLightDataStruct_fDefaultFade == Data_fFade && ExtraLightDataStruct_fDefaultEndDistanceCap == fEndDistanceCap &&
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
    void SetLightFOV(float afFOV);

    void* vfptr;
    BaseExtraList kExtraData;
    BSReadWriteLock kExtraRWLock;
};

extern BSExtraData* BaseExtraList_UnlinkExtra(BaseExtraList* self, uint8_t acType) throw();  // BaseExtraList::UnlinkExtra
extern BSExtraData* ExtraDataList_AddExtra(ExtraDataList* self, BSExtraData* apExtra) throw();  // ExtraDataList::AddExtra

// src: PC_PDB_2019 0x140092240
void ExtraDataList::SetLightFOV(float afFOV)
{
    ScopedMemoryContext scope(0x5e);
    ExtraLightData* pExtra = (ExtraLightData*)GetByType(0x91);
    if (pExtra)
    {
        pExtra->fFOV = afFOV;
        if (pExtra->IsDefault())
        {
            BSAutoWriteLock lock(&kExtraRWLock);
            BSExtraData* pOld = BaseExtraList_UnlinkExtra(&kExtraData, pExtra->ucType);
            if (pOld)
                pOld->DeleteThis();
        }
    }
    else if (afFOV != 0.0f)
    {
        pExtra = new ExtraLightData;
        pExtra->fFOV = afFOV;
        ExtraDataList_AddExtra(this, pExtra);
    }
}
}   // namespace ns_ExtraDataList_SetLightFOV

// @f4 0x140092460  shared/extradata/ExtraDataList.cpp:15557
namespace ns_ExtraDataList_SetLightFade {
extern __declspec(thread) int32_t etMemContextS;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t aContext)
    {
        previous = etMemContextS;
        etMemContextS = aContext;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

void MemoryManager_UpdateInitState(char* apBuffer, uint32_t* apInitFence);

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline void* AllocateMemory(size_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(auiSize, 0, false);
}

extern float ExtraLightDataStruct_fDefaultFOV;
extern float ExtraLightDataStruct_fDefaultFade;
extern float ExtraLightDataStruct_fDefaultEndDistanceCap;
extern float ExtraLightDataStruct_fDefaultShadowDepthBias;
extern float ExtraLightDataStruct_fDefaultSpotNearClip;
extern float ExtraLightDataStruct_fDefaultVolumetricLightIntensity;


struct BSAutoWriteLock
{
    BSReadWriteLock* pLock;

    void Enter(BSReadWriteLock& arLock)
    {
        pLock = &arLock;
        pLock->LockForWrite();
    }

    void Leave()
    {
        if (pLock)
            pLock->UnlockWrite();
    }
};

class BSExtraData
{
public:
    BSExtraData(uint8_t acType)
        : pNext(0)
        , usFlags(0)
        , cType(acType)
    {
    }

    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cType;
};

class ExtraLightData : public BSExtraData
{
public:
    ExtraLightData()
        : BSExtraData(0x91)
        , fFOV(ExtraLightDataStruct_fDefaultFOV)
        , Data_fFade(ExtraLightDataStruct_fDefaultFade)
        , fEndDistanceCap(ExtraLightDataStruct_fDefaultEndDistanceCap)
        , fShadowDepthBias(ExtraLightDataStruct_fDefaultShadowDepthBias)
        , fRadius(ExtraLightDataStruct_fDefaultSpotNearClip)
        , fNearClip(ExtraLightDataStruct_fDefaultVolumetricLightIntensity)
    {
    }

    virtual ~ExtraLightData();

    void* operator new(size_t auiSize)
    {
        return AllocateMemory(auiSize);
    }

    bool IsDefault() const
    {
        return ExtraLightDataStruct_fDefaultFOV == fFOV &&
               ExtraLightDataStruct_fDefaultFade == Data_fFade &&
               ExtraLightDataStruct_fDefaultEndDistanceCap == fEndDistanceCap &&
               ExtraLightDataStruct_fDefaultShadowDepthBias == fShadowDepthBias &&
               ExtraLightDataStruct_fDefaultSpotNearClip == fRadius &&
               ExtraLightDataStruct_fDefaultVolumetricLightIntensity == fNearClip;
    }

    float fFOV;
    float Data_fFade;
    float fEndDistanceCap;
    float fShadowDepthBias;
    float fRadius;
    float fNearClip;
};

class BaseExtraList
{
public:
    BSExtraData* UnlinkExtra(uint8_t acType);

    BSExtraData* pHead;
    void* pPresenceBitfield;
    uint64_t pFlags;
};

class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    BSExtraData* ExtraDataList_GetExtraData(uint8_t acType);
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void SetLightFade(float afFade);

    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 0x140092460
void ExtraDataList::SetLightFade(float afFade)
{
    AllocationContextScope kContext;
    kContext.Enter(0x5e);

    ExtraLightData* pLightData = static_cast<ExtraLightData*>(ExtraDataList_GetExtraData(0x91));
    if (pLightData)
    {
        pLightData->Data_fFade = afFade;
        if (pLightData->IsDefault())
        {
            BSAutoWriteLock kLock;
            kLock.Enter(ExtraRWLock);
            BSExtraData* pRemoved = ExtraData.UnlinkExtra(pLightData->cType);
            if (pRemoved)
                delete pRemoved;
            kLock.Leave();
        }
    }
    else if (afFade != 0.0f)
    {
        ExtraLightData* pCreated = new ExtraLightData();
        pCreated->Data_fFade = afFade;
        AddExtra(pCreated);
    }

    kContext.Leave();
}
}   // namespace ns_ExtraDataList_SetLightFade

// @f4 0x1400928c0  shared/extradata/ExtraDataList.cpp:15615
namespace ns_ExtraDataList_SetLightShadowDepthBias {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

static __forceinline void* MemoryManagerAllocate(size_t size) throw()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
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
    void SetLightShadowDepthBias(float afShadowDepthBias);

    void* vfptr;
    BaseExtraList kExtraData;
    BSReadWriteLock kExtraRWLock;
};

extern BSExtraData* BaseExtraList_UnlinkExtra(BaseExtraList* self, uint8_t acType) throw();  // BaseExtraList::UnlinkExtra
extern BSExtraData* ExtraDataList_AddExtra(ExtraDataList* self, BSExtraData* apExtra) throw();  // ExtraDataList::AddExtra

// src: PC_PDB_2019 0x1400928c0
void ExtraDataList::SetLightShadowDepthBias(float afShadowDepthBias)
{
    ScopedMemoryContext scope(0x5e);
    ExtraLightData* pExtra = (ExtraLightData*)GetByType(0x91);
    if (pExtra)
    {
        pExtra->fShadowDepthBias = afShadowDepthBias;
        if (pExtra->IsDefault())
        {
            BSAutoWriteLock lock(&kExtraRWLock);
            BSExtraData* pOld = BaseExtraList_UnlinkExtra(&kExtraData, pExtra->ucType);
            if (pOld)
                pOld->DeleteThis();
        }
    }
    else if (afShadowDepthBias != 1.0f)
    {
        pExtra = new ExtraLightData;
        pExtra->fShadowDepthBias = afShadowDepthBias;
        ExtraDataList_AddExtra(this, pExtra);
    }
}
}   // namespace ns_ExtraDataList_SetLightShadowDepthBias

// @f4 0x140092af0  shared/extradata/ExtraDataList.cpp:15648
namespace ns_ExtraDataList_SetLightSpotNearClip {
extern __declspec(thread) int32_t etMemContextS;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

extern float ExtraLightDataStruct_fDefaultFOV;
extern float ExtraLightDataStruct_fDefaultFade;
extern float ExtraLightDataStruct_fDefaultEndDistanceCap;
extern float ExtraLightDataStruct_fDefaultShadowDepthBias;
extern float ExtraLightDataStruct_fDefaultSpotNearClip;
extern float ExtraLightDataStruct_fDefaultVolumetricLightIntensity;

void MemoryManager_UpdateInitState(char* buffer, uint32_t* initFence);

struct ThreadMemoryContextScope {
    int32_t previousContext;

    void Enter(int32_t context) {
        previousContext = etMemContextS;
        etMemContextS = context;
    }

    void Leave() {
        etMemContextS = previousContext;
    }
};


struct WriteLockGuard {
    BSReadWriteLock* pLock;

    void Enter(BSReadWriteLock& lock) {
        pLock = &lock;
        pLock->LockForWrite();
    }

    void Leave() {
        if (pLock) {
            pLock->UnlockWrite();
        }
    }
};

class BSExtraData {
public:
    virtual void Release(uint32_t flags);

    BSExtraData(uint8_t type) : pNext(0), usPad10(0), cType(type) {}

    BSExtraData* pNext;
    uint16_t usPad10;
    uint8_t cType;
    uint8_t cPad13;
    uint32_t uiPad14;
};

class ExtraLightData : public BSExtraData {
public:
    virtual void Release(uint32_t flags);

    ExtraLightData() : BSExtraData(0x91) {}

    float fField18;
    float fField1C;
    float fField20;
    float fField24;
    float fSpotNearClip;
    float fField2C;
};

class BaseExtraList {
public:
    BSExtraData* UnlinkExtra(uint8_t type);

    uint64_t pHead;
    uint64_t ppTail;
    uint64_t pFlags;
};

class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* extra);
    void SetLightSpotNearClip(float afSpotNearClip);

    uint64_t refCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);

// src: PC_PDB_2019 0x140092af0
void ExtraDataList::SetLightSpotNearClip(float afSpotNearClip) {
    ThreadMemoryContextScope memScope;
    memScope.Enter(0x5e);

    ExtraLightData* pExtra = static_cast<ExtraLightData*>(ExtraDataList_GetExtraData(this, 0x91));
    if (pExtra) {
        pExtra->fSpotNearClip = afSpotNearClip;
        if (ExtraLightDataStruct_fDefaultFOV == pExtra->fField18 &&
            ExtraLightDataStruct_fDefaultFade == pExtra->fField1C &&
            ExtraLightDataStruct_fDefaultEndDistanceCap == pExtra->fField20 &&
            ExtraLightDataStruct_fDefaultShadowDepthBias == pExtra->fField24 &&
            ExtraLightDataStruct_fDefaultSpotNearClip == afSpotNearClip &&
            ExtraLightDataStruct_fDefaultVolumetricLightIntensity == pExtra->fField2C)
        {
            WriteLockGuard lockGuard;
            lockGuard.Enter(ExtraRWLock);
            BSExtraData* pRemoved = ExtraData.UnlinkExtra(pExtra->cType);
            if (pRemoved) {
                pRemoved->Release(1);
            }
            lockGuard.Leave();
        }
    } else if (afSpotNearClip != 0.0f) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* pMem = reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(sizeof(ExtraLightData), 0, false);
        ExtraLightData* pNew;
        if (pMem) {
            pNew = new (pMem) ExtraLightData();
            pNew->fField18 = ExtraLightDataStruct_fDefaultFOV;
            pNew->fField1C = ExtraLightDataStruct_fDefaultFade;
            pNew->fField20 = ExtraLightDataStruct_fDefaultEndDistanceCap;
            pNew->fField24 = ExtraLightDataStruct_fDefaultShadowDepthBias;
            pNew->fSpotNearClip = ExtraLightDataStruct_fDefaultSpotNearClip;
            pNew->fField2C = ExtraLightDataStruct_fDefaultVolumetricLightIntensity;
        } else {
            pNew = 0;
        }
        pNew->fSpotNearClip = afSpotNearClip;
        AddExtra(pNew);
    }

    memScope.Leave();
}
}   // namespace ns_ExtraDataList_SetLightSpotNearClip

// @f4 0x140097af0  shared/extradata/ExtraDataList.cpp:15768
namespace ns_ExtraDataList_SetFavorCost {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;      // cbuffer
extern int MemoryManager_Instance_uiinitFence;       // uiinitFence

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();   // MemoryManager::UpdateInitState

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class BSExtraData
{
public:
    BSExtraData(uint8_t t) throw() : pNext(0), flags(0), type(t) {}
    virtual ~BSExtraData() throw();
    BSExtraData* pNext;     // 0x08
    uint16_t flags;         // 0x10
    uint8_t type;           // 0x12
};

class ExtraFavorCost : public BSExtraData
{
public:
    ExtraFavorCost() throw() : BSExtraData(0x97), fCost(0.0f) {}
    virtual ~ExtraFavorCost() throw();

    float fCost;            // 0x18
};

class ExtraDataList
{
public:
    void SetFavorCost(float afCost);
    BSExtraData* GetExtraData(uint8_t type) const throw();
    BSExtraData* AddExtra(BSExtraData* extra) throw();
    bool RemoveExtra(uint8_t type) throw();
};

// src: PC_PDB_2019 0x140097af0
void ExtraDataList::SetFavorCost(float afCost)
{
    ScopedMemoryContext scope(0x5e);
    if (afCost != 0.0f)
    {
        ExtraFavorCost* extra = (ExtraFavorCost*)GetExtraData(0x97);
        if (!extra)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x20, 0, false);
            extra = memory ? new (memory) ExtraFavorCost() : 0;
            AddExtra(extra);
        }
        extra->fCost = afCost;
    }
    else
    {
        RemoveExtra(0x97);
    }
}
}   // namespace ns_ExtraDataList_SetFavorCost

// @f4 0x140099ec0  shared/extradata/ExtraDataList.cpp:16545
namespace ns_ExtraDataList_SetWaterCurrentLinearVelocity {
// src: PC_PDB_2019 0x140099ec0
// ExtraDataList::SetWaterCurrentLinearVelocity: stores a water current's linear velocity in the reference's current
// action array, creating the array only for a non-zero velocity, and adding a new action if there is none yet.

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    bool operator==(const NiPoint3& arPt) const { return x == arPt.x && y == arPt.y && z == arPt.z; }

    float x;    // 00
    float y;    // 04
    float z;    // 08
};

// NiPoint3::ZERO (not in the shared symbol map yet)
extern const NiPoint3 NiPoint3_ZERO;

namespace BSCurrent {

    // src: PC_PDB_2019 (BSCurrent::Velocities)
    class Velocities
    {
    protected:
        static void SetVel(const __m128& arIn, __m128& arOut);

        __m128 vLinear;     // 00
    };

    // src: PC_PDB_2019 (BSCurrent::Action)
    class Action : public Velocities
    {
    public:
        enum TYPE
        {
            LINEAR = 0
        };

        void SetLinearVelocity(const __m128& arVel) { SetVel(arVel, vLinear); }
    };

    // src: PC_PDB_2019 (BSCurrent::ActionArray)
    class ActionArray
    {
    public:
        Action* GetFirstActionOfType(Action::TYPE aeType, Action* apAfter) const;
        Action* Add(const __m128& arLinear, const __m128& arAngular);
    };
}

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSCurrent::ActionArray* GetWaterCurrentActionArray(bool abCreate, unsigned int auiFlags);
    void SetWaterCurrentLinearVelocity(const NiPoint3& arVelocity);
};

void ExtraDataList::SetWaterCurrentLinearVelocity(const NiPoint3& arVelocity)
{
    BSCurrent::ActionArray* pArray = GetWaterCurrentActionArray(!(NiPoint3_ZERO == arVelocity), 0x400);
    if (pArray)
    {
        BSCurrent::Action* pAction = pArray->GetFirstActionOfType(BSCurrent::Action::LINEAR, 0);
        __m128 vlin;
        vlin.m128_f32[0] = arVelocity.x;
        vlin.m128_f32[1] = arVelocity.y;
        vlin.m128_f32[2] = arVelocity.z;
        vlin.m128_f32[3] = 0.0f;
        if (!pAction)
        {
            __m128 vang = _mm_setzero_ps();
            pArray->Add(vlin, vang);
        }
        else
        {
            pAction->SetLinearVelocity(vlin);
        }
    }
}
}   // namespace ns_ExtraDataList_SetWaterCurrentLinearVelocity

// @f4 0x14009a330  shared/extradata/ExtraDataList.cpp:16725
namespace ns_ExtraDataList_SetWaterCurrentZoneLinearVelocity {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);


class Node_ExtraWaterCurrentZoneData_ctor
{
public:
    Node_ExtraWaterCurrentZoneData_ctor() throw();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    char pad[0x64];
    float x, y, z;
};

class ExtraDataList
{
public:
    Node_ExtraWaterCurrentZoneData_ctor* ExtraDataList_GetExtraData(uint8_t type);
    void ExtraDataList_AddExtra(Node_ExtraWaterCurrentZoneData_ctor* node);
    void ExtraDataList_SetWaterCurrentZoneLinearVelocity(const NiPoint3& v);
};

void ExtraDataList::ExtraDataList_SetWaterCurrentZoneLinearVelocity(const NiPoint3& arVelocity)
{
    Node_ExtraWaterCurrentZoneData_ctor* node = ExtraDataList_GetExtraData(0xab);
    if (!node)
    {
        if (arVelocity.x == NiPoint3_ZERO && arVelocity.y == NiPoint3_ZERO_y && arVelocity.z == NiPoint3_ZERO_z)
            return;
        node = new Node_ExtraWaterCurrentZoneData_ctor();
        ExtraDataList_AddExtra(node);
        if (!node)
            return;
    }
    node->x = arVelocity.x;
    node->y = arVelocity.y;
    node->z = arVelocity.z;
}
}   // namespace ns_ExtraDataList_SetWaterCurrentZoneLinearVelocity

// @f4 0x14009a400  shared/extradata/ExtraDataList.cpp:16738
namespace ns_ExtraDataList_SetWaterCurrentZoneAngularVelocity {
class ExtraDataList;
// The global memory manager instance.  src: reasoned name
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// Its one-time-init state.  src: reasoned name
extern "C" int MemoryManager_Instance_uiinitFence;
// The one-time initialiser.  src: reasoned name
extern "C" void MemoryManager_UpdateInitState(void* aOnce, void* aState);

// Looks the object up by kind.  src: reasoned name
extern "C" void* ExtraDataList_GetExtraData(void* aSelf, unsigned char aKind);
// Constructs the object in the allocated memory.  src: reasoned name
extern "C" void* ExtraWaterCurrentZoneData_ctor(void* aMemory);
// Stores the result on the target.  src: reasoned name
extern "C" void ExtraDataList_AddExtra(void* aTarget, void* aValue);

// The default vector the new object is compared against.
// src: data in the executable
extern "C" float NiPoint3_ZERO;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;

// The object the vector is stored on.
// src: reasoned name
struct VectorObject
{
    char pad0[0x58];
    float m_fField58;  // +0x58
    float m_fField5C;  // +0x5C
    float m_fField60;  // +0x60
};

// Looks the object up and stores the vector on it, creating it when absent.
// src: reasoned name
void ExtraDataList_SetWaterCurrentZoneAngularVelocity(ExtraDataList* self, const float* arVelocity)
{
    VectorObject* obj = (VectorObject*)ExtraDataList_GetExtraData(self, 0xAB);

    if (!obj)
    {
        if (NiPoint3_ZERO == arVelocity[0] &&
            NiPoint3_ZERO_y == arVelocity[1] &&
            NiPoint3_ZERO_z == arVelocity[2])
            return;

        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        void* memory = MemoryManager_Instance_cbuffer.Allocate(0x70, 0, false);
        obj = memory ? (VectorObject*)ExtraWaterCurrentZoneData_ctor(memory) : NULL;
        ExtraDataList_AddExtra(self, obj);
        if (!obj)
            return;
    }

    obj->m_fField58 = arVelocity[0];
    obj->m_fField5C = arVelocity[1];
    obj->m_fField60 = arVelocity[2];
}
}   // namespace ns_ExtraDataList_SetWaterCurrentZoneAngularVelocity

// @f4 0x14009af60  shared/extradata/ExtraDataList.cpp:17243
// src: PC_PDB_2019 0x14009af60
// ExtraDataList::SetProjectedDecalWidthScale(float afScale)

extern "C" {
    void* ExtraDataList_GetExtraData(void*, unsigned char) throw();
    void* BaseExtraList_UnlinkExtra(void*, unsigned char) throw();
    void  BSReadWriteLock_LockForWrite(void*) throw();
    void  BSReadWriteLock_UnlockWrite(void*) throw();
    void  MemoryManager_UpdateInitState(char*, unsigned int*) throw();
    void* MemoryManager_Allocate(void*, unsigned long long, unsigned int, bool) throw();
    void* ExtraDataList_AddExtra(void*, void*) throw();
    char  ExtraProjectedDecalData_vftable[];
}
extern float real_3f800000;
extern char  MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

struct ExtraProjectedDecalData {
    void**        vtbl;
    unsigned long long refCount;
    unsigned short flags;
    unsigned char  type;
    unsigned char  pad13;
    unsigned int   pad14;
    float          width;
    float          height;
};

struct WriteGuard {
    void* p;
    WriteGuard(void* p) : p(p) { BSReadWriteLock_LockForWrite(p); }
    ~WriteGuard() throw() { if (p) BSReadWriteLock_UnlockWrite(p); }
};

class ExtraDataList {
public:
    void SetProjectedDecalWidthScale(float afScale) throw();
private:
    char pad0[8];
    char extraData[0x18];
    char lock[8];
};

void ExtraDataList::SetProjectedDecalWidthScale(float afScale) throw()
{
    ExtraProjectedDecalData* d = (ExtraProjectedDecalData*)ExtraDataList_GetExtraData(this, 0xbe);
    if (d) {
        float one = real_3f800000;
        d->width = afScale;
        if (afScale == one && d->height == one) {
            WriteGuard guard(&this->lock);
            void* unlinked = BaseExtraList_UnlinkExtra(&this->extraData, d->type);
            if (unlinked) {
                void** vt = *(void***)unlinked;
                ((void (*)(void*, int))vt[0])(unlinked, 1);
            }
        }
        return;
    }
    if (afScale == real_3f800000)
        return;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* p = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, false);
    ExtraProjectedDecalData* nd;
    if (p) {
        nd = (ExtraProjectedDecalData*)p;
        nd->refCount = 0;
        nd->flags = 0;
        unsigned char* ptype = &nd->type;
        *ptype = 0xbe;
        void*** pvt = &nd->vtbl;
        *pvt = (void**)ExtraProjectedDecalData_vftable;
        nd->height = 1.0f;
        nd->width = 1.0f;
    } else {
        nd = 0;
    }
    nd->width = afScale;
    ExtraDataList_AddExtra(this, nd);
}

// @f4 0x14009b080  shared/extradata/ExtraDataList.cpp:17262
namespace ns_ExtraDataList_SetProjectedDecalHeightScale {
// src: PC_PDB_2019 0x14009b080
// A scale of one means the extra data is not needed; the constant lives in the game's data segment.
extern "C" float real_3f800000;
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" char ExtraProjectedDecalData_vftable[];


struct BSExtraData {
    void* volatile vftable;
    BSExtraData* volatile next;
    volatile unsigned short field10;
    volatile unsigned char type;
};

struct Deletable {
    virtual ~Deletable();
};

struct ExtraProjectedDecalData : BSExtraData {
    volatile float width;
    volatile float height;
};


class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BSExtraData* GetByType(unsigned char type);
    void AddExtra(void* extra);
    void SetProjectedDecalHeightScale(float afScale); // src: PC_PDB_2019 0x14009b080
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// Keeps the lock pointer for the write-unlock after the extra has been removed.
struct LockHolder {
    explicit LockHolder(BSReadWriteLock* lock) : ptr(lock) {}
    void Lock() { ptr->LockForWrite(); }
    void Unlock() { if (ptr) ptr->UnlockWrite(); }
    BSReadWriteLock* ptr;
};

void MemoryManager_UpdateInitState(void* allocator, unsigned int* state);

void ExtraDataList::SetProjectedDecalHeightScale(float afScale)
{
    BSExtraData* existing = GetByType(0xbe);
    if (existing) {
        ExtraProjectedDecalData* decal = static_cast<ExtraProjectedDecalData*>(existing);
        float defaultScale = real_3f800000;
        decal->height = afScale;
        if (defaultScale != *(float*)&decal->width || defaultScale != afScale)
            return;
        LockHolder holder(&ExtraRWLock);
        holder.Lock();
        void* removed = ExtraData.UnlinkExtra(existing->type);
        if (removed)
            delete static_cast<Deletable*>(removed);
        holder.Unlock();
    } else {
        if (afScale == real_3f800000)
            return;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer)->Allocate(0x20, 0, false);
        ExtraProjectedDecalData* decal = memory
            ? (static_cast<ExtraProjectedDecalData*>(memory)->next = nullptr,
               static_cast<ExtraProjectedDecalData*>(memory)->field10 = 0,
               static_cast<ExtraProjectedDecalData*>(memory)->type = 0xbe,
               static_cast<ExtraProjectedDecalData*>(memory)->vftable = &ExtraProjectedDecalData_vftable,
               static_cast<ExtraProjectedDecalData*>(memory)->height = 1.0f,
               static_cast<ExtraProjectedDecalData*>(memory)->width = 1.0f,
               static_cast<ExtraProjectedDecalData*>(memory))
            : nullptr;
        decal->height = afScale;
        AddExtra(decal);
    }
}
}   // namespace ns_ExtraDataList_SetProjectedDecalHeightScale

// @f4 0x1400ad0e0  gamebryo/corelibs/nimain/NiPoint3.h:415
struct Vec3 {
    float x;
    float y;
    float z;
};

bool NiPoint3_operator_eq(const Vec3* a, const Vec3* b)
{
    return a->x == b->x && a->y == b->y && a->z == b->z;
}

// @f4 0x1400ad200  gamebryo/corelibs/nimain/NiPoint3.h:66
struct Vec3Cmp {
    float x;
    float y;
    float z;
};

static bool equal3(const Vec3Cmp& a, const Vec3Cmp& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

bool NiPoint3_operator_ne(const Vec3Cmp* a, const Vec3Cmp* b)
{
    return !equal3(*a, *b);
}

// @f4 0x1400b32e0  shared/extradata/ExtraDataObjects.h:1926
struct BGSAwakeSoundData {
    int32_t hSound_iSoundID;
    uint32_t unk004;
    uint32_t uiSoundFormID;
    float fVolume;
    int32_t eState;
    bool IsDefault();
};

extern float real_3f800000;

bool BGSAwakeSoundData::IsDefault() { return hSound_iSoundID == -1 && real_3f800000 == fVolume && eState == 0; }

// @f4 0x1400b3300  shared/extradata/ExtraDataObjects.h:2796

extern float ExtraLightDataStruct_fDefaultShadowDepthBias;
extern float ExtraLightDataStruct_fDefaultFOV;
extern float ExtraLightDataStruct_fDefaultFade;
extern float ExtraLightDataStruct_fDefaultEndDistanceCap;
extern float ExtraLightDataStruct_fDefaultSpotNearClip;
extern float ExtraLightDataStruct_fDefaultVolumetricLightIntensity;


// src: PDB 1.10.155 - ExtraLightData::IsDefault
bool ExtraLightData::IsDefault() const
{
	return ExtraLightDataStruct_fDefaultFOV == Data.fFOV
	    && ExtraLightDataStruct_fDefaultFade == Data.fFade
	    && ExtraLightDataStruct_fDefaultEndDistanceCap == Data.fEndDistanceCap
	    && ExtraLightDataStruct_fDefaultShadowDepthBias == Data.fShadowDepthBias
	    && ExtraLightDataStruct_fDefaultSpotNearClip == Data.fSpotNearClip
	    && ExtraLightDataStruct_fDefaultVolumetricLightIntensity == Data.fVolumetricLightIntensity;
}


// @f4 0x1400b3360  shared/extradata/ExtraDataObjects.h:2754
namespace ns_ExtraLightDataStruct_IsDefault {
struct ExtraLightDataStruct
{
    float values[6];
};

extern float ExtraLightDataStruct_fDefaultFOV;
extern float ExtraLightDataStruct_fDefaultFade;
extern float ExtraLightDataStruct_fDefaultEndDistanceCap;
extern float ExtraLightDataStruct_fDefaultShadowDepthBias;
extern float ExtraLightDataStruct_fDefaultSpotNearClip;
extern float ExtraLightDataStruct_fDefaultVolumetricLightIntensity;

bool ExtraLightDataStruct_IsDefault(const ExtraLightDataStruct& parameters)
{
    return ExtraLightDataStruct_fDefaultFOV == parameters.values[0] &&
           ExtraLightDataStruct_fDefaultFade == parameters.values[1] &&
           ExtraLightDataStruct_fDefaultEndDistanceCap == parameters.values[2] &&
           ExtraLightDataStruct_fDefaultShadowDepthBias == parameters.values[3] &&
           ExtraLightDataStruct_fDefaultSpotNearClip == parameters.values[4] &&
           ExtraLightDataStruct_fDefaultVolumetricLightIntensity == parameters.values[5];
}
}   // namespace ns_ExtraLightDataStruct_IsDefault
