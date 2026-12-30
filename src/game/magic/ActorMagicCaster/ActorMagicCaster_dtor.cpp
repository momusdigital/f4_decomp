#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "NiPointer.h"

// The game heap: a static buffer that is set up on first use.
extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

// The game routes the global delete to its own heap.
inline void __cdecl operator delete[](void* pMemory)
{
    MemoryManager::GetSingleton().Deallocate(pMemory, false);
}

namespace MagicSystem
{
    enum CastingSource
    {
        CS_LEFT_HAND,
        CS_RIGHT_HAND,
        CS_OTHER,
        CS_INSTANT
    };
}

// Small-buffer allocator: bit 31 of the capacity word set = the elements are stored in place.
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() const
    {
        return (uiCapacityAndFlag & 0x80000000u) ? (void*)&pHeapBuffer : pHeapBuffer;
    }

protected:
    unsigned int uiCapacityAndFlag;  // 00
    void* pHeapBuffer;               // 08 (or the first in-place elements)
};

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    unsigned int GetSize() const { return uiSize; }
    T& operator[](unsigned int uiIndex) const { return static_cast<T*>(this->GetData())[uiIndex]; }


    void Remove(unsigned int uiIndex, unsigned int uiCount);

protected:
    unsigned int uiSize;  // 10
};

// The reticule controller; only its list of active casting sources is used here (guessed name).
struct ReticuleController
{
    BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4> > CastingSources;  // 00
};

extern ReticuleController reticuleController;
extern void* TESObjectREFR_pPlayerRefr;  // the player character

class Actor;
class NiNode;
class BGSArtObject;
class WeaponEnchantmentController;


class BSLight : public NiRefObject
{
};

// A queued art-object clone task; reference count at +30, deleted through its virtual destructor.
class BGSArtObjectCloneTask
{
public:
    virtual ~BGSArtObjectCloneTask();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            delete this;
    }

protected:
    uint64_t uiData08;            // 08 (placeholder: not used here)
    uint64_t uiData10;            // 10 (placeholder: not used here)
    uint64_t uiData18;            // 18 (placeholder: not used here)
    uint64_t uiData20;            // 20 (placeholder: not used here)
    uint64_t uiData28;            // 28 (placeholder: not used here)
    volatile long m_uiRefCount;   // 30
};


class BSFixedString
{
public:
    ~BSFixedString();

protected:
    const char* pData;
};

namespace BSAttachTechniques
{
    class AttachTechniqueInput
    {
    public:
        virtual ~AttachTechniqueInput();

    protected:
        uint64_t uiData08;  // 08 (placeholder: not used here)
        uint64_t uiData10;  // 10 (placeholder: not used here)
        uint64_t uiData18;  // 18 (placeholder: not used here)
        uint64_t uiData20;  // 20 (placeholder: not used here)
        uint64_t uiData28;  // 28 (placeholder: not used here)
        uint64_t uiData30;  // 30 (placeholder: not used here)
        uint64_t uiData38;  // 38 (placeholder: not used here)
    };
}

class RefAttachTechniqueInput : public BSAttachTechniques::AttachTechniqueInput
{
protected:
    BSFixedString strName;  // 40
};

// Save-game buffer owned by the caster.
class BGSLoadGameSubBuffer
{
public:
    void DeleteBuffer()
    {
        delete[] pBuffer;
        pBuffer = 0;
    }

    char* pBuffer;  // 00
};

class MagicCaster
{
public:
    virtual ~MagicCaster();

protected:
    uint64_t uiData08;  // 08 (placeholder: not used here)
    uint64_t uiData10;  // 10 (placeholder: not used here)
    uint64_t uiData18;  // 18 (placeholder: not used here)
    uint64_t uiData20;  // 20 (placeholder: not used here)
    uint64_t uiData28;  // 28 (placeholder: not used here)
    uint64_t uiData30;  // 30 (placeholder: not used here)
    uint64_t uiData38;  // 38 (placeholder: not used here)
    uint64_t uiData40;  // 40 (placeholder: not used here)
};

class SimpleAnimationGraphManagerHolder
{
protected:
    virtual ~SimpleAnimationGraphManagerHolder();

    uint64_t uiData08;  // 08 (placeholder: not used here)
    uint64_t uiData10;  // 10 (placeholder: not used here)
};

struct BSAnimationGraphEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

class ActorMagicCaster : public MagicCaster,
                         public SimpleAnimationGraphManagerHolder,
                         public BSTEventSink<BSAnimationGraphEvent>
{
public:
    virtual ~ActorMagicCaster();

    void DetachCastingArt(bool abRemoveFromNode);

protected:
    RefAttachTechniqueInput CastingArtData;              // 68
    NiPointer<BGSArtObjectCloneTask> spCloneTask;        // b0
    Actor* pCasterActor;                                 // b8
    NiNode* pMagicNode;                                  // c0
    NiPointer<BSLight> spLight;                          // c8
    void (*pfInterruptHandler)(Actor*);                  // d0
    BGSLoadGameSubBuffer LoadGameSubBuffer;              // d8
    BGSArtObject* pWaitingForCastingArt;                 // e0
    WeaponEnchantmentController* pWeaponEnchantmentController;  // e8
    float fCostCharged;                                  // f0
    MagicSystem::CastingSource eCastingSource;           // f4
    unsigned int uiFlags;                                // f8
};

// src: PC_PDB_2019 0x140c52520
ActorMagicCaster::~ActorMagicCaster()
{
    DetachCastingArt(true);

    LoadGameSubBuffer.DeleteBuffer();

    // The player's casting source no longer shows on the reticule.
    if (pCasterActor && pCasterActor == TESObjectREFR_pPlayerRefr)
    {
        MagicSystem::CastingSource eSource = eCastingSource;
        unsigned int uiSize = reticuleController.CastingSources.GetSize();
        unsigned int uiIndex = (unsigned int)-1;
        for (unsigned int i = 0; i < uiSize && uiIndex == (unsigned int)-1; ++i)
        {
            if (reticuleController.CastingSources[i] == eSource)
                uiIndex = i;
        }
        if (uiIndex < uiSize)
            reticuleController.CastingSources.Remove(uiIndex, 1);
    }
}
