// src/f4staging/f4blk_140bd0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include <intrin.h>
#include "Setting.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x140bd4740
namespace f4m_140bd4740 {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
class HandleManager;
class ExtraDataList;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiAVObject : public NiRefObject
{
public:
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
    uint64_t uiUnknown108;   // flag bits, meaning unknown

    bool IsFlag42Set() const { return (uiUnknown108 >> 42) & 1; }   // name is a guess
};

class ExtraRefractionProperty : public BSExtraData
{
public:
    float fRefraction;       // +0x18
};

BSExtraData* GetRefractionPropertyExtraData(const ExtraDataList* apList);

class AIProcess
{
public:
    enum FADE_STATE : int;
    FADE_STATE GetFadeState() const;
};

class TESForm
{
public:
    // Placeholders for virtual slots this function does not use (keep the slot offsets).
    virtual void Unused000(), Unused008(), Unused010(), Unused018(), Unused020(), Unused028();
    virtual void Unused030(), Unused038(), Unused040(), Unused048(), Unused050(), Unused058();
    virtual void Unused060(), Unused068(), Unused070(), Unused078(), Unused080(), Unused088();
    virtual void Unused090(), Unused098(), Unused0A0(), Unused0A8(), Unused0B0(), Unused0B8();
    virtual void Unused0C0(), Unused0C8(), Unused0D0(), Unused0D8(), Unused0E0(), Unused0E8();
    virtual void Unused0F0(), Unused0F8(), Unused100(), Unused108(), Unused110(), Unused118();
    virtual void Unused120(), Unused128(), Unused130(), Unused138(), Unused140(), Unused148();
    virtual void Unused150(), Unused158(), Unused160(), Unused168(), Unused170(), Unused178();
    virtual void Unused180(), Unused188(), Unused190(), Unused198(), Unused1A0(), Unused1A8();
    virtual void Unused1B0(), Unused1B8(), Unused1C0(), Unused1C8(), Unused1D0(), Unused1D8();
    virtual void Unused1E0(), Unused1E8(), Unused1F0(), Unused1F8(), Unused200(), Unused208();
    virtual void Unused210(), Unused218(), Unused220(), Unused228(), Unused230(), Unused238();
    virtual void Unused240(), Unused248(), Unused250(), Unused258(), Unused260(), Unused268();
    virtual void Unused270(), Unused278(), Unused280(), Unused288(), Unused290(), Unused298();
    virtual void Unused2A0(), Unused2A8(), Unused2B0(), Unused2B8(), Unused2C0(), Unused2C8();
    virtual void Unused2D0(), Unused2D8(), Unused2E0(), Unused2E8(), Unused2F0(), Unused2F8();
    virtual void Unused300(), Unused308(), Unused310(), Unused318(), Unused320(), Unused328();
    virtual void Unused330(), Unused338(), Unused340(), Unused348(), Unused350(), Unused358();
    virtual void Unused360(), Unused368(), Unused370(), Unused378(), Unused380(), Unused388();
    virtual void Unused390(), Unused398(), Unused3A0(), Unused3A8(), Unused3B0(), Unused3B8();
    virtual void Unused3C0(), Unused3C8(), Unused3D0(), Unused3D8(), Unused3E0(), Unused3E8();
    virtual bool Unknown3F0() const;   // meaning unknown
    virtual void Unused3F8(), Unused400(), Unused408(), Unused410(), Unused418(), Unused420();
    virtual void Unused428(), Unused430(), Unused438(), Unused440(), Unused448(), Unused450();
    virtual void Unused458();
    virtual NiAVObject* Get3D() const;
    virtual void Unused468(), Unused470(), Unused478(), Unused480(), Unused488(), Unused490();
    virtual void Unused498(), Unused4A0(), Unused4A8(), Unused4B0(), Unused4B8(), Unused4C0();
    virtual void Unused4C8(), Unused4D0(), Unused4D8(), Unused4E0(), Unused4E8(), Unused4F0();
    virtual void Unused4F8(), Unused500(), Unused508(), Unused510(), Unused518(), Unused520();
    virtual void Unused528(), Unused530(), Unused538(), Unused540(), Unused548(), Unused550();
    virtual void Unused558(), Unused560(), Unused568(), Unused570(), Unused578(), Unused580();
    virtual void Unused588(), Unused590(), Unused598(), Unused5A0(), Unused5A8(), Unused5B0();
    virtual void Unused5B8(), Unused5C0(), Unused5C8(), Unused5D0(), Unused5D8(), Unused5E0();
    virtual void Unused5E8(), Unused5F0(), Unused5F8();
    virtual bool IsDead(bool abNotEssential) const;

    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    ExtraDataList* pExtraList;   // +0x100
    uint64_t uiUnknown108;       // meaning unknown
};

class Actor : public TESObjectREFR
{
public:
    bool GetGhost() const;
    bool IsFlag26Set() const { return (uiUnknown2D0 >> 26) & 1; }   // name is a guess

    uint64_t uiUnknown110;   // meaning unknown
    uint64_t uiUnknown118;   // meaning unknown
    uint64_t uiUnknown120;   // meaning unknown
    uint64_t uiUnknown128;   // meaning unknown
    uint32_t uiUnknown130;   // bits 17-20: life state (guess)
    uint32_t uiUnknown134;   // meaning unknown
    uint64_t uiUnknown138;   // meaning unknown
    uint64_t uiUnknown140;   // meaning unknown
    uint64_t uiUnknown148;   // meaning unknown
    uint64_t uiUnknown150;   // meaning unknown
    uint64_t uiUnknown158;   // meaning unknown
    uint64_t uiUnknown160;   // meaning unknown
    uint64_t uiUnknown168;   // meaning unknown
    uint64_t uiUnknown170;   // meaning unknown
    uint64_t uiUnknown178;   // meaning unknown
    uint64_t uiUnknown180;   // meaning unknown
    uint64_t uiUnknown188;   // meaning unknown
    uint64_t uiUnknown190;   // meaning unknown
    uint64_t uiUnknown198;   // meaning unknown
    uint64_t uiUnknown1A0;   // meaning unknown
    uint64_t uiUnknown1A8;   // meaning unknown
    uint64_t uiUnknown1B0;   // meaning unknown
    uint64_t uiUnknown1B8;   // meaning unknown
    uint64_t uiUnknown1C0;   // meaning unknown
    uint64_t uiUnknown1C8;   // meaning unknown
    uint64_t uiUnknown1D0;   // meaning unknown
    uint64_t uiUnknown1D8;   // meaning unknown
    uint64_t uiUnknown1E0;   // meaning unknown
    uint64_t uiUnknown1E8;   // meaning unknown
    uint64_t uiUnknown1F0;   // meaning unknown
    uint64_t uiUnknown1F8;   // meaning unknown
    uint64_t uiUnknown200;   // meaning unknown
    uint64_t uiUnknown208;   // meaning unknown
    uint64_t uiUnknown210;   // meaning unknown
    uint64_t uiUnknown218;   // meaning unknown
    uint64_t uiUnknown220;   // meaning unknown
    uint64_t uiUnknown228;   // meaning unknown
    uint64_t uiUnknown230;   // meaning unknown
    uint64_t uiUnknown238;   // meaning unknown
    uint64_t uiUnknown240;   // meaning unknown
    uint64_t uiUnknown248;   // meaning unknown
    uint64_t uiUnknown250;   // meaning unknown
    uint64_t uiUnknown258;   // meaning unknown
    uint64_t uiUnknown260;   // meaning unknown
    uint64_t uiUnknown268;   // meaning unknown
    uint64_t uiUnknown270;   // meaning unknown
    uint64_t uiUnknown278;   // meaning unknown
    uint64_t uiUnknown280;   // meaning unknown
    uint64_t uiUnknown288;   // meaning unknown
    uint64_t uiUnknown290;   // meaning unknown
    uint64_t uiUnknown298;   // meaning unknown
    uint64_t uiUnknown2A0;   // meaning unknown
    uint64_t uiUnknown2A8;   // meaning unknown
    uint64_t uiUnknown2B0;   // meaning unknown
    uint64_t uiUnknown2B8;   // meaning unknown
    uint64_t uiUnknown2C0;   // meaning unknown
    uint64_t uiUnknown2C8;   // meaning unknown
    uint32_t uiUnknown2D0;   // flag bits, meaning unknown
    uint32_t uiUnknown2D4;   // meaning unknown
    uint64_t uiUnknown2D8;   // meaning unknown
    uint64_t uiUnknown2E0;   // meaning unknown
    uint64_t uiUnknown2E8;   // meaning unknown
    uint64_t uiUnknown2F0;   // meaning unknown
    uint64_t uiUnknown2F8;   // meaning unknown
    AIProcess* pCurrentProcess;   // +0x300
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

namespace VATSMenuPrivate
{
    // src: PC_PDB_2019 0x140bd4740
    bool IsValidVATSTarget(const BSPointerHandle<Actor>& ahActor, bool abCheckAccumulated)
    {
        bool bValid = false;
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spactor);
        if (spactor && !spactor->Unknown3F0() && !spactor->IsFlag26Set() && !spactor->GetGhost() &&
            spactor->pCurrentProcess && spactor->pCurrentProcess->GetFadeState() == 0 &&
            ((spactor->uiUnknown130 & 0x1E0000) == 0xE0000 || !spactor->IsDead(false)))
        {
            NiAVObject* p3D = spactor->Get3D();
            NiPointer<NiAVObject> sp3D(p3D);
            if (p3D && (!abCheckAccumulated || p3D->IsFlag42Set()))
            {
                ExtraRefractionProperty* pRefraction =
                    static_cast<ExtraRefractionProperty*>(GetRefractionPropertyExtraData(spactor->pExtraList));
                bValid = !pRefraction || pRefraction->fRefraction <= 0.0f;
            }
            else
            {
                bValid = false;
            }
        }
        return bValid;
    }
}
}   // namespace f4m_140bd4740

// @f4 0x140bd49e0
namespace f4m_140bd49e0 {
// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

template <int V0, int V1>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer();
    T* get() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class BSPointerHandleSmartPointer;
class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface;

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR
{
};

class Projectile : public TESObjectREFR
{
public:
    // A virtual function (vtable offset 0x638) whose name is not known; declared plain here because only the
    // projectile closure, compiled as its own function, calls it.
    bool UnknownVirtual638();

    class Manager;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& apSmartPointer);
};

template <class Interface>
class BSPointerHandleSmartPointer
{
public:
    Projectile* pObject;
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectileSmartPointer;

// An object the reference count lives at the start of.
class VatsEffectTarget
{
public:
    ~VatsEffectTarget();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
            delete pOld;
    }

    T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)   // src: reasoned (parameter name)
    {
        if (data)
        {
            DestructItems(0, size);
            if (abFreeMemory)
                Allocator::Deallocate();
            size = 0;
        }
    }
    bool SetAllocSize(uint32_t auiNewCapacity)
    {
        return SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), capacity, auiNewCapacity, sizeof(T));
    }
    using BSTArrayBase::SetAllocSize;

private:
    void DestructItems(uint32_t auiStart, uint32_t auiCount)
    {
        T* pItems = static_cast<T*>(data) + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i)
            pItems[i].~T();
    }
};

class PlayerCamera
{
public:
    bool GetCameraPosition(NiPoint3& arPos, bool abUseHeadPos);
};

class ProcessLists
{
public:
    unsigned long long uiUnknown00;
    unsigned long long uiUnknown08;
    unsigned long long uiUnknown10;
    unsigned long long uiUnknown18;
    unsigned long long uiUnknown20;
    unsigned long long uiUnknown28;
    unsigned long long uiUnknown30;
    unsigned long long uiUnknown38;
    BSTArray<BSPointerHandle<Actor> > highActorHandles;   // +0x40  src: reasoned
};

class Projectile::Manager
{
public:
    static bool IsProjectileCellAttached(const ProjectileSmartPointer& apProjectile);

    unsigned long long uiUnknown00;
    BSTArray<ProjectileSmartPointer> projectilesA;         // +0x08  src: reasoned
    BSTArray<ProjectileSmartPointer> pendingProjectilesA;  // +0x20  src: reasoned
    unsigned long long uiUnknown38;
    unsigned long long uiUnknown40;
    unsigned long long uiUnknown48;
    BSSpinLock lock;                                       // +0x50  src: reasoned
};

namespace VATSMenuPrivate
{
    // One reference the menu may target (32 bytes; built from a handle and a float).  src: reasoned (field names)
    struct PotentialVATSTarget
    {
        BSPointerHandle<TESObjectREFR> hTarget;
        float fDistance;
        unsigned long long uiUnknown08;
        BSTSmartPointer<VatsEffectTarget> spEffectTarget;
        unsigned long long uiUnknown18;
    };

    bool IsValidVATSTarget(const BSPointerHandle<Actor>& ahActor, bool abOnlyAccumulated);
    bool IsValidVATSTarget(const BSPointerHandle<TESObjectREFR>& ahRef, bool abOnlyAccumulated);
    void CollectPotentialTargets(bool abOnlyAccumulated);
}

// BSTArray::ForEach instances for the actor and projectile closures below; a closure type has no stable name, so
// they are declared by address and take the closure by address.
BSContainer::ForEachResult FUN_140be1590(BSTArray<BSPointerHandle<Actor> >* apArray, void* apFunctor);
BSContainer::ForEachResult FUN_140be1710(BSTArray<ProjectileSmartPointer>* apArray, void* apFunctor);

extern BSTArray<VATSMenuPrivate::PotentialVATSTarget> DAT_145a68fa8;   // the potential targets
extern PlayerCamera* DAT_1458ceb28;          // the player camera singleton
extern ProcessLists* DAT_1458cee98;          // the process lists singleton
extern Projectile::Manager* DAT_1458d32f0;   // the projectile manager singleton
extern const float DAT_145a68f88;            // game units to Havok units

// src: PC_PDB_2019 0x140bd49e0
void VATSMenuPrivate::CollectPotentialTargets(bool abOnlyAccumulated)
{
    AutoMemContext memContext(static_cast<MEM_CONTEXT>(0x42), false, 0, 0);
    DAT_145a68fa8.Clear(false);
    DAT_145a68fa8.SetAllocSize(DAT_1458cee98->highActorHandles.size);

    NiPoint3 camPos;
    DAT_1458ceb28->GetCameraPosition(camPos, true);
    float fmaxDist = 5000.0f;
    hkVector4f raycastOriginHK;
    raycastOriginHK(0) = camPos.x * DAT_145a68f88;
    raycastOriginHK(1) = camPos.y * DAT_145a68f88;
    raycastOriginHK(2) = camPos.z * DAT_145a68f88;
    raycastOriginHK(3) = 0.0f;

    // The body is its own function (0x140bd4c30) and is not written here.
    auto addPotentialTarget = [&camPos, &fmaxDist, &abOnlyAccumulated, &raycastOriginHK](TESObjectREFR* apRef) {
    };

    // The bodies of the two ForEach closures are the game's ForEach instances (0x140be1590, 0x140be1710).
    auto addActor = [&abOnlyAccumulated, &addPotentialTarget](BSPointerHandle<Actor> ahActor) -> BSContainer::ForEachResult {
        if (IsValidVATSTarget(ahActor, abOnlyAccumulated))
        {
            NiPointer<Actor> pActor;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, pActor);
            if (pActor.get())
                addPotentialTarget(pActor.get());
        }
        return BSContainer::kContinue;
    };
    FUN_140be1590(&DAT_1458cee98->highActorHandles, &addActor);

    Projectile::Manager* pManager = DAT_1458d32f0;
    auto addProjectile = [&abOnlyAccumulated, &addPotentialTarget](const ProjectileSmartPointer& apProjectile) -> BSContainer::ForEachResult {
        if (Projectile::Manager::IsProjectileCellAttached(apProjectile))
        {
            Projectile* pProjectile = apProjectile.pObject;
            if (pProjectile && pProjectile->UnknownVirtual638() && IsValidVATSTarget(pProjectile->GetHandle(), abOnlyAccumulated))
                addPotentialTarget(pProjectile);
        }
        return BSContainer::kContinue;
    };
    BSAutoLock<BSSpinLock> lock(pManager->lock);
    auto visitProjectile = [&addProjectile](const ProjectileSmartPointer& apProjectile) -> BSContainer::ForEachResult {
        return addProjectile(apProjectile);
    };
    FUN_140be1710(&pManager->projectilesA, &visitProjectile);
    FUN_140be1710(&pManager->pendingProjectilesA, &visitProjectile);
}
}   // namespace f4m_140bd49e0

// @f4 0x140bd4c30
#pragma push_macro("INFV")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_140bd4c30 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90

extern __declspec(align(16)) const __m128 DAT_145a68fd0;
extern __declspec(align(16)) const __m128 DAT_142c49380;
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
    NiPoint3A() {}
    NiPoint3A& operator=(const NiPoint3A& p) {
        _mm_store_ps(&x, _mm_load_ps(&p.x));
        return *this;
    }
    operator __m128() const { return _mm_load_ps(&x); }
    hkVector4f ToHavok() const {
        hkVector4f result;
        result.m_quad = _mm_and_ps(_mm_mul_ps(_mm_load_ps(&x), DAT_145a68fd0), DAT_142c49380);
        return result;
    }
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
    void IncRefCount() { _InterlockedIncrement((long*)&refCount); }
    unsigned DecRefCount() {
        unsigned newRefCount = _InterlockedDecrement((long*)&refCount);
        if (newRefCount == 0)
            DeleteThis();
        return newRefCount;
    }
};
template<class T>
class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(0) {}
    NiPointer(T* p) : ptr(p) { if (ptr) ptr->IncRefCount(); }
    NiPointer(const NiPointer& o) : ptr(o.ptr) { if (ptr) ptr->IncRefCount(); }
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
    operator bool() const { return ptr != 0; }
    T* operator->() const { return ptr; }
    T* get() const { return ptr; }
};

struct NiTransform {
    float rotate[12];
    NiPoint3 translate;
    float scale;
};
struct NiBound {
    NiPoint3 center;
    float radius;
};
class NiAVObject : public NiRefObject {
public:
    char pad10[0x70 - 0x10];
    NiTransform world;
    NiBound worldBound;
    char pad0c0[0x108 - 0xc0];
    unsigned long long flags;
    bool GetFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};

class AIProcess;
extern NiAVObject* FUN_140e78520(AIProcess* self);
class AIProcess {
public:
    NiAVObject* GetTorsoNode() { return FUN_140e78520(this); }
};

template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->value = other.value; }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESObjectREFR {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual NiAVObject* Get3D();
    virtual void Unk8D();
    virtual void Unk8E();
    virtual void Unk8F();
    virtual void Unk90();
    virtual void Unk91();
    virtual void Unk92();
    virtual void Unk93();
    virtual void Unk94();
    virtual void Unk95();
    virtual void Unk96();
    virtual void Unk97();
    virtual void Unk98();
    virtual void Unk99();
    virtual void Unk9A();
    virtual void Unk9B();
    virtual void Unk9C();
    virtual void Unk9D();
    virtual void Unk9E();
    virtual void Unk9F();
    virtual void UnkA0();
    virtual void UnkA1();
    virtual void UnkA2();
    virtual void UnkA3();
    virtual void UnkA4();
    virtual void UnkA5();
    virtual void UnkA6();
    virtual void UnkA7();
    virtual void UnkA8();
    virtual void UnkA9();
    virtual void UnkAA();
    virtual void UnkAB();
    virtual void UnkAC();
    virtual void UnkAD();
    virtual void UnkAE();
    virtual void UnkAF();
    virtual void UnkB0();
    virtual void UnkB1();
    virtual void UnkB2();
    virtual void UnkB3();
    virtual void UnkB4();
    virtual void UnkB5();
    virtual TESObjectREFR* IsProjectile();
    ObjectRefHandle GetHandle();

    char pad08[0x1a - 0x8];
    unsigned char formType;
    char pad1b[0xd0 - 0x1b];
    NiPoint3A location;
};

class CFilter;
class Actor : public TESObjectREFR {
public:
    virtual void UnkB7();
    virtual void UnkB8();
    virtual void UnkB9();
    virtual void UnkBA();
    virtual void UnkBB();
    virtual void UnkBC();
    virtual void UnkBD();
    virtual void UnkBE();
    virtual void UnkBF();
    virtual void UnkC0();
    virtual void UnkC1();
    virtual void UnkC2();
    virtual void UnkC3();
    virtual void UnkC4();
    virtual void UnkC5();
    virtual void UnkC6();
    virtual void UnkC7();
    virtual void UnkC8();
    virtual void UnkC9();
    virtual void UnkCA();
    virtual void UnkCB();
    virtual void UnkCC();
    virtual void UnkCD();
    virtual void UnkCE();
    virtual void UnkCF();
    virtual void UnkD0();
    virtual void UnkD1();
    virtual void UnkD2();
    virtual void UnkD3();
    virtual void UnkD4();
    virtual void UnkD5();
    virtual void UnkD6();
    virtual void UnkD7();
    virtual void UnkD8();
    virtual void UnkD9();
    virtual void UnkDA();
    virtual void UnkDB();
    virtual void UnkDC();
    virtual void UnkDD();
    virtual void UnkDE();
    virtual void UnkDF();
    virtual void UnkE0();
    virtual void UnkE1();
    virtual void UnkE2();
    virtual void UnkE3();
    virtual void UnkE4();
    virtual void UnkE5();
    virtual void UnkE6();
    virtual void UnkE7();
    virtual void UnkE8();
    virtual void UnkE9();
    virtual void UnkEA();
    virtual void UnkEB();
    virtual void UnkEC();
    virtual void UnkED();
    virtual void UnkEE();
    virtual void UnkEF();
    virtual void UnkF0();
    virtual void UnkF1();
    virtual void UnkF2();
    virtual void UnkF3();
    virtual void UnkF4();
    virtual void UnkF5();
    virtual void UnkF6();
    virtual void UnkF7();
    virtual void UnkF8();
    virtual void UnkF9();
    virtual void UnkFA();
    virtual void UnkFB();
    virtual void UnkFC();
    virtual void UnkFD();
    virtual void UnkFE();
    virtual void UnkFF();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk10A();
    virtual void Unk10B();
    virtual void Unk10C();
    virtual void Unk10D();
    virtual void Unk10E();
    virtual void Unk10F();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual NiPoint3 CalculateLOSLocation(int location);
    CFilter GetCollisionFilter() const;
    char pad[0x300 - sizeof(TESObjectREFR)];
    AIProcess* currentProcess;
};

extern __declspec(align(16)) const float DAT_142c4a520[4];
#define INFV _mm_load_ps(DAT_142c4a520)
static __forceinline float Length3(hkVector4f v) {
    __m128 product = _mm_mul_ps(v.m_quad, v.m_quad);
    __m128 yz = _mm_shuffle_ps(product, product, 0x66);
    product = _mm_add_ss(product, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    __m128 sum = _mm_add_ss(product, yz);
    sum = _mm_shuffle_ps(sum, sum, 0);
    __m128 root = _mm_sqrt_ps(sum);
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(INFV, root), root));
}

struct bhkCollisionQueryResultHandle {
    unsigned long long data;
    bhkCollisionQueryResultHandle() {}
};

struct hkcdRay;
static __forceinline void hkcdRay_setDirection(const hkVector4f& direction, const hkSimdFloat32& fraction, hkcdRay* __restrict ray);
struct hkcdRay {
    hkVector4f m_origin, m_direction, m_invDirection;
    __forceinline void setEndPoints(const hkVector4f& start, const hkVector4f& end, const hkSimdFloat32& fraction = hkSimdFloat32::getConstant(HK_QUADREAL_1)) {
        hkVector4f direction;
        direction.setSub(end, start);
        hkcdRay_setDirection(direction, fraction, this);
        m_origin = start;
    }
};
static __forceinline void hkcdRay_setDirection(const hkVector4f& direction, const hkSimdFloat32& fraction, hkcdRay* __restrict ray) {
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(directionV);
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_direction = directionV;
    ray->m_invDirection = invDirection;
}
class hknpCollisionFilter;
struct hknpQueryFilterData {
    hkHandle<unsigned short, 0xffff, struct MaterialTag> m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
    hknpQueryFilterData() : m_materialId(hkHandle<unsigned short, 0xffff, struct MaterialTag>::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
    hknpCollisionQuery() { m_filter = 0; m_levelOfDetail = 0; }
};
struct hknpRayCastQuery : hknpCollisionQuery {
    hkcdRay m_ray;
    unsigned m_flags;
    hknpRayCastQuery() : m_flags(0) {}
    hknpRayCastQuery(const hkVector4f& start, const hkVector4f& end) { m_ray.setEndPoints(start, end); m_flags = 0; }
};

class bhkCollisionQueryRequest {
public:
    bhkCollisionQueryRequest(const hknpRayCastQuery& query, unsigned char type);
    char pad00[0x30];
    unsigned long long layerMask;
    hkRefPtr<hkReferencedObject> userData;
    char pad40[0x44 - 0x40];
    unsigned pad44 : 7;
    unsigned flag : 1;
    unsigned pad45 : 24;
};
namespace bhkCollisionQuery {
bhkCollisionQueryResultHandle RequestQuery(const bhkCollisionQueryRequest& req);
}

class CFilter {
public:
    CFilter() {}
    unsigned short layer;
    unsigned short group;
};
class PlayerCharacterFilter;
extern Actor* DAT_145aa4388;

struct BSTSmartPointerIntrusiveRefCount {
    template<class T>
    static void Acquire(T* p) {
        p->IncRef();
    }
    template<class T>
    static void Release(T* p) {
        unsigned newRefCount = p->DecRef();
        if (newRefCount == 0) {
            p->~T();
            T::operator delete(p);
        }
    }
};
template<class T, class RefMan>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(T* p) : ptr(p) { if (ptr) RefMan::Acquire(ptr); }
    ~BSTSmartPointer() { if (ptr) RefMan::Release(ptr); }
    BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        T* newPtr = other.ptr;
        T* old = ptr;
        if (newPtr != old) {
            if (newPtr)
                RefMan::Acquire(newPtr);
            ptr = newPtr;
            if (old)
                RefMan::Release(old);
        }
        return *this;
    }
    T* operator->() const { return ptr; }
};

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t size, unsigned alignment, bool alignmentRequired);
    void Deallocate(void* mem, bool alignmentRequired);

protected:
    static void UpdateInitState(char* storage, unsigned* state);
};

class VatsEffectTarget {
public:
    VatsEffectTarget(NiAVObject* object);
    ~VatsEffectTarget();
    void AddTargetObject(const NiPointer<NiAVObject>& object);
    void CreateOcclusionQueries();
    unsigned IncRef() { return _InterlockedIncrement((long*)&refCount); }
    unsigned DecRef() { return _InterlockedDecrement((long*)&refCount); }
    static void* operator new(size_t size) {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
    static void operator delete(void* mem) {
        MemoryManager::GetSingleton().Deallocate(mem, false);
    }
    unsigned refCount;
    char pad[0xa8 - 4];
};

class TaskQueueInterface {
public:
    void QueueVATSOcclusionQuery(const BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>& target);
};
extern TaskQueueInterface* DAT_145ac64f0;

namespace VATSMenuPrivate {
struct PotentialVATSTarget {
    ObjectRefHandle target;
    float distance;
    bhkCollisionQueryResultHandle raycastResult;
    BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> occlusionTarget;
    unsigned long long pad18;
};
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template<class H, class F>
    unsigned Add(H handle, F value);
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
};
extern BSTArray<VATSMenuPrivate::PotentialVATSTarget, BSTArrayHeapAllocator> DAT_145a68fa8;

struct VATSTargetLambda {
    const NiPoint3& origin;
    const float& maxDistance;
    const bool& occlusion;
    const hkVector4f& raycastFrom;
};

// src: PC_PDB_2019 0x140bd4c30
void FUN_140bd4c30(VATSTargetLambda* self, TESObjectREFR* arTarget) {
    hkVector4f origin;
    origin(0) = self->origin.x;
    origin(1) = self->origin.y;
    origin(2) = self->origin.z;
    hkVector4f diff;
    diff.m_quad = _mm_sub_ps(arTarget->location, origin.m_quad);
    float distance = Length3(diff);
    if (distance > self->maxDistance)
        return;
    NiAVObject* p3D = arTarget->Get3D();
    NiPointer<NiAVObject> sp3D(p3D);
    if (!p3D)
        return;
    unsigned index = DAT_145a68fa8.Add(arTarget->GetHandle(), distance);
    if (p3D->GetFlag(42)) {
        BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> spocclusionTarget(new VatsEffectTarget(0));
        spocclusionTarget->AddTargetObject(NiPointer<NiAVObject>(arTarget->Get3D()));
        spocclusionTarget->CreateOcclusionQueries();
        DAT_145ac64f0->QueueVATSOcclusionQuery(spocclusionTarget);
        DAT_145a68fa8[index].occlusionTarget = spocclusionTarget;
    }
    if (!self->occlusion || p3D->GetFlag(42)) {
        Actor* actor = arTarget->formType == 0x41 ? static_cast<Actor*>(arTarget) : 0;
        NiPointer<NiAVObject> spTorso(actor && actor->currentProcess ? actor->currentProcess->GetTorsoNode() : 0);
        NiPoint3A raycastTo;
        if (spTorso)
            static_cast<NiPoint3&>(raycastTo) = spTorso->world.translate;
        else if (actor)
            static_cast<NiPoint3&>(raycastTo) = actor->CalculateLOSLocation(3);
        else if (arTarget->IsProjectile())
            static_cast<NiPoint3&>(raycastTo) = p3D->worldBound.center;
        else
            raycastTo = arTarget->location;
        hknpRayCastQuery raycastInput(self->raycastFrom, raycastTo.ToHavok());
        raycastInput.m_filterData.m_collisionFilterInfo = DAT_145aa4388->GetCollisionFilter().group << 16;
        bhkCollisionQueryRequest req(raycastInput, 1);
        req.flag = 0;
        req.layerMask = 0x28026616;
        req.flag = 1;
        VATSMenuPrivate::PotentialVATSTarget* targets = static_cast<VATSMenuPrivate::PotentialVATSTarget*>(DAT_145a68fa8.data);
        targets[index].raycastResult = bhkCollisionQuery::RequestQuery(req);
    }
}
}   // namespace f4m_140bd4c30
#pragma pop_macro("INFV")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
