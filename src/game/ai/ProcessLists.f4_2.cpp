// Functions of game/ai/ProcessLists in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "NiPointer.h"
#include "shared/BGSSaveLoadScrapBuffer.h"
#include "types/BGSLoadGameBuffer.h"

// @f4 0x140f0fdb0  game/ai/ProcessLists.cpp:5129
namespace ns_ProcessLists_LoadTempEffects {
// src: PC_PDB_2019 0x140f0fdb0

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);
void BSTArrayBase_ctor(BSTArrayBase* apBase);
void BSTArrayBase_dtor(BSTArrayBase* apBase);

struct BSTArrayHeapAllocatorPart : BSTArrayHeapAllocator {
    BSTArrayHeapAllocatorPart() { BSTArrayHeapAllocator_ctor(this); }
    ~BSTArrayHeapAllocatorPart() { BSTArrayHeapAllocator_dtor(this); }
};

struct BSTArrayBasePart : BSTArrayBase {
    BSTArrayBasePart() { BSTArrayBase_ctor(this); }
    ~BSTArrayBasePart() { BSTArrayBase_dtor(this); }
};



template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocatorPart, public BSTArrayBasePart {
public:
    ~BSTArray()
    {
        T* pData = static_cast<T*>(data);
        if (pData) {
            const uint32_t uiSize = size;
            for (uint32_t i = 0; i < uiSize; ++i)
                pData[i].~T();
            Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t auiIndex) { return data[auiIndex]; }
    bool SetSize(uint32_t auiSize);
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDest) const;
};



enum TEMP_EFFECT_TYPE { TEMP_EFFECT_TYPE_COUNT = 7 };

class BSTempEffect : public NiRefObject {
public:
    static BSTempEffect* CreateEffectForLoadGame(TEMP_EFFECT_TYPE aeType);
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual void Update();
    virtual void Get3D();
    virtual void GetManagerHandlesSaveLoad();
    virtual void GetClearWhenCellIsUnloaded();
    virtual void GetType();
    virtual void SaveGame();
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
};
extern uint32_t BSTempEffect_uiNextID;

class BGSDecalManager {
public:
    void LoadAllDecals(BGSLoadGameBuffer* apBuffer);
};
extern BGSDecalManager* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;

template <class T>
struct BSSpinLockInlinePolicy {
    static __forceinline void Lock(T& arLock)
    {
        const uint32_t uiThread = GetCurrentThreadId();
        if (arLock.owningThread == uiThread) {
            _InterlockedIncrement((long*)&arLock.lockCount);
        } else {
            uint32_t uiSpins = 0;
            if (_InterlockedCompareExchange((long*)&arLock.lockCount, 1, 0) != 0) {
                do {
                    if (uiSpins < 10000) {
                        ++uiSpins;
                        Sleep(0);
                    } else {
                        Sleep(1);
                    }
                } while (_InterlockedCompareExchange((long*)&arLock.lockCount, 1, 0) != 0);
            }
            arLock.owningThread = uiThread;
            _mm_mfence();
        }
    }
    static void Unlock(T& arLock) { arLock.Unlock(); }
};

class ProcessLists {
public:
    void LoadTempEffects(BGSLoadGameBuffer* apLoadGameBuffer);

    char pad000[0xf8];
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> GlobalTempEffectA;
    BSSpinLock GlobalEffectsLock;
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> MagicEffectA;
    BSSpinLock MagicEffectsLock;
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> InterfaceEffectA;
    BSSpinLock InterfaceEffectsLock;
};

static __forceinline void LoadEffects(BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>& arArray, BGSLoadGameBuffer* apBuffer)
{
    const uint32_t uiCount = apBuffer->LoadVariableSizedValue();
    arArray.SetSize(uiCount);
    if (uiCount) {
    uint64_t uiOffset = 0;
    for (uint32_t i = 0; i < uiCount; ++i) {
        char* pData = static_cast<char*>(arArray.data);
        TEMP_EFFECT_TYPE etype = TEMP_EFFECT_TYPE_COUNT;
        apBuffer->LoadDataEndian(&etype, 4, 4);
        *reinterpret_cast<NiPointer<BSTempEffect>*>(pData + uiOffset) = BSTempEffect::CreateEffectForLoadGame(etype);
        (*reinterpret_cast<NiPointer<BSTempEffect>*>(pData + uiOffset))->LoadGame(apBuffer);
        uiOffset += sizeof(NiPointer<BSTempEffect>);
    }}
}

void ProcessLists::LoadTempEffects(BGSLoadGameBuffer* apLoadGameBuffer)
{
    BSTSingletonSDMBase_pinstanceS_BGSDecalManager->LoadAllDecals(apLoadGameBuffer);
    uint32_t uinextID = 0;
    apLoadGameBuffer->LoadDataEndian(&uinextID, 4, 4);
    BSTempEffect_uiNextID = uinextID;
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> tempArray;
    LoadEffects(tempArray, apLoadGameBuffer);
    {
        BSAutoLock<BSSpinLock, BSSpinLockInlinePolicy> locker(GlobalEffectsLock);
        tempArray.AppendTo(GlobalTempEffectA);
    }
    LoadEffects(tempArray, apLoadGameBuffer);
    {
        BSAutoLock<BSSpinLock, BSSpinLockInlinePolicy> locker(MagicEffectsLock);
        tempArray.AppendTo(MagicEffectA);
    }
    LoadEffects(tempArray, apLoadGameBuffer);
    {
        BSAutoLock<BSSpinLock, BSSpinLockInlinePolicy> locker(InterfaceEffectsLock);
        tempArray.AppendTo(InterfaceEffectA);
    }
}
}   // namespace ns_ProcessLists_LoadTempEffects

// @f4 0x140f1aa10  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_PackageLocationsAwaitingPaths {
class MemoryManager { public: static MemoryManager* GetSingleton(); };
extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager* self, void* apMem, bool abAlignmentRequired);
inline MemoryManager* MemoryManager::GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}
extern void BSTArrayBase_dtor(BSTArrayBase* self);
class BSTSmallArrayHeapAllocatorCore {
public:
    unsigned int capacity;
    union {
        void* heap;
        unsigned char local[24];
    };
};
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore* self);
extern void BSTArray_DestructItems_BSActorPathingMessage(void* self, unsigned int aiStartIndex, unsigned int aiCount);

struct MessageArray : BSTSmallArrayHeapAllocatorCore, BSTArrayBase {
    ~MessageArray() {
        if ((capacity & 0x80000000U) ? local : heap) {
            BSTArray_DestructItems_BSActorPathingMessage(this, 0, size);
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};
struct PathMessages {
    long refCount;
    MessageArray messages;
    static void operator delete(void* ptr) {
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), ptr, false);
    }
};

struct PackageLocation {
    virtual ~PackageLocation();
    long refCount;
};

template<class T>
class BSTSmartPointer {
    T* ptr;
public:
    static void Release(T* old) {
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    ~BSTSmartPointer() { Release(ptr); }
};

namespace {
struct PackageLocationsAwaitingPaths {
    unsigned int actorHandle;
    BSTSmartPointer<PackageLocation> location;
    BSTSmartPointer<PathMessages> messages;
};
}
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template<>
// src: PC_PDB_2019 0x140f1aa10
void BSTArray<PackageLocationsAwaitingPaths, BSTArrayHeapAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount) {
    PackageLocationsAwaitingPaths* item = static_cast<PackageLocationsAwaitingPaths*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i) {
        item->~PackageLocationsAwaitingPaths();
        ++item;
    }
}
}   // namespace ns_BSTArray_DestructItems_PackageLocationsAwaitingPaths
