// Functions of shared/animation/BGSSynchronizedAnimationManager in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define HKVOLATILE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSTAlignedHeapArrayAllocatorBase.h"
#include "BSTEventSink.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "MagicTarget.h"
#include "ActorState.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"
#include "BSIntrusiveRefCounted.h"
#include "NiTransform.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include <new>
#include <string.h>
#include "Actor.h"
#include <DirectXMath.h>
#include "hkcdRay.h"
#include "havok_base.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "Setting.h"
#include <stdlib.h>
#include "BaseFormComponent.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/BSTIteratorBase.h"
#include "shared/NiQuaternion.h"
#include "shared/SubgraphIdentifier.h"
#include "BSTEventSource.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "BSTSingletonSDM.h"
#include "shared/HandleManager.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "SEX.h"
#include "shared/CFilter.h"
#include "shared/BSTArrayIteratorBase.h"
#include "NiPoint4.h"
#include "shared/BSStaticStringT.h"
#include "AIProcess.h"
#include "types/BGSSynchronizedAnimationManager.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BGSBehaviorGraphModel.h"
#include "types/BGSAction.h"

// @f4 0x14080bf60  shared/animation/BGSSynchronizedAnimationManager.cpp:744
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSSynchronizedAnimationInstance_ctor {
#define BSTARRAY_SPECIAL_MEMBERS

struct BSTransformDeltaEvent;
struct BSIntrusiveRefCounted {
    unsigned int uiRefCount;
    BSIntrusiveRefCounted() : uiRefCount(0) {}
};

// The allocator base constructor is out of line in the game and the shared header declares none,
// so it is called through its address.
extern void BSTAlignedHeapArrayAllocatorBase_ctor(BSTAlignedHeapArrayAllocatorBase* self);
extern const void* BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

struct AlignedAllocator {
    BSTAlignedHeapArrayAllocatorBase base;
    AlignedAllocator() { BSTAlignedHeapArrayAllocatorBase_ctor(&base); }
};

// The game's functor for this array is a plain two-word object: its vtable and the allocator it works on.
struct AlignedFunctor {
    const void* const* vtable;
    AlignedAllocator* allocator;
};

// Element of the scene array: only its size (0x150) matters here.
struct CharacterData {
    char data[0x150];
};

class CharacterArray : public AlignedAllocator, public BSTArrayBase {
public:
    explicit CharacterArray(unsigned int auiCount) {
        AlignedFunctor functor;
        functor.vtable = BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable;
        functor.allocator = this;
        InitialReserve(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), auiCount, sizeof(CharacterData));
    }
};

struct HandleAllocator {
    unsigned int uiCapacity;
    unsigned int uiPad;
    char local[8];
    HandleAllocator() : uiCapacity(0x80000000) {}
};
// Small array of two handles: capacity word, inline buffer, then the element count; padded so the lock after it starts on 8 bytes.
class __declspec(align(8)) HandleSmallArray : public HandleAllocator, public BSTArrayBase {};

// The lock's constructor is the game's own out-of-line one; its second word is volatile.
struct BSReadWriteLock {
    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
    BSReadWriteLock() throw();
};

struct __declspec(align(16)) NiPoint4 {
    float m_pt[4];
    NiPoint4() {}
    NiPoint4(const NiPoint4& v) { _mm_store_ps(m_pt, _mm_load_ps(v.m_pt)); }
    NiPoint4& operator=(const NiPoint4& v) {
        _mm_store_ps(m_pt, _mm_load_ps(v.m_pt));
        return *this;
    }
};
struct NiMatrix3 {
    NiPoint4 m_pEntry[3];
    NiMatrix3(const NiMatrix3& other) {
        m_pEntry[0] = other.m_pEntry[0];
        m_pEntry[1] = other.m_pEntry[1];
        m_pEntry[2] = other.m_pEntry[2];
    }
};
extern const NiMatrix3 NiTransform_IDENTITY;
extern const NiPoint4 NiTransform_IDENTITY_m_Translate_x;

struct NiTransform {
    NiMatrix3 m_Rotate;
    float x, y, z, m_fScale;
    NiTransform() : m_Rotate(NiTransform_IDENTITY), m_fScale(1.0f) {
        _mm_store_ps(&x, _mm_load_ps(NiTransform_IDENTITY_m_Translate_x.m_pt));
    }
};

class BGSSynchronizedAnimationInstance : public BSTEventSink<BSTransformDeltaEvent>, public BSIntrusiveRefCounted {
public:
    explicit BGSSynchronizedAnimationInstance(unsigned int auiNumCharactersInScene);
    CharacterArray CurSceneCharactersA;
    HandleSmallArray AllSceneCharactersA;
    BSReadWriteLock CharacterALock;
    CharacterData* pLeadCharacter;
    NiTransform LeadOffsetMS;
    float fSceneLocalTimeOffset;
    float fTotalSyncTime;
    unsigned int uiFramesSinceProcessed;
    unsigned int uiNumCharactersInScene;
    unsigned int uiCurrentNumCharactersInScene;
    unsigned int uiCharacterUpdated;
    unsigned __int64 uiStartTime;
    unsigned int uiProcessEventsLockCount;
};

// src: PC_PDB_2019 0x14080bf60
BGSSynchronizedAnimationInstance::BGSSynchronizedAnimationInstance(unsigned int auiNumCharactersInScene)
    : CurSceneCharactersA(auiNumCharactersInScene), CharacterALock(BSReadWriteLock()), pLeadCharacter(0), fSceneLocalTimeOffset(0.0f), fTotalSyncTime(0.0f),
      uiFramesSinceProcessed(0), uiNumCharactersInScene(auiNumCharactersInScene), uiCurrentNumCharactersInScene(0),
      uiCharacterUpdated(0), uiStartTime(0), uiProcessEventsLockCount(0)
{
}
}   // namespace ns_BGSSynchronizedAnimationInstance_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14080c080  shared/animation/BGSSynchronizedAnimationManager.cpp:750
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSSynchronizedAnimationInstance_dtor {
// src: PC_PDB_2019 0x14080c080
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSStringPool { class Entry; }


template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};


class BSTAlignedHeapArrayAllocatorBase
{
public:
    void* QBuffer() { return pBuffer; }
    void Deallocate();

protected:
    ~BSTAlignedHeapArrayAllocatorBase();

public:
    void* pBuffer;
    unsigned int iAllocSize;
};

template <int Alignment>
struct BSTAlignedHeapArrayAllocator
{
    class BSTAlignedHeapArrayAllocator_Allocator : public BSTAlignedHeapArrayAllocatorBase {};
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiAllocSize;   // the top bit is set while the local buffer is used
};

template <unsigned int LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer() { return (uiAllocSize & 0x80000000) ? cLocalBuffer : pHeapBuffer; }

    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[LocalSize];
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        Clear(true);
    }

    void Clear(bool abFreeMemory)
    {
        if (this->QBuffer())
        {
            DestructItems(0, size);
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pEntry = static_cast<T*>(this->QBuffer()) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i)
        {
            pEntry->~T();
            ++pEntry;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // Placeholders for the TESObjectREFR virtual slots this function does not use (keep the slot offsets).
    virtual void Unused250(), Unused258(), Unused260(), Unused268(), Unused270(), Unused278(), Unused280(), Unused288();
    virtual void Unused290(), Unused298(), Unused2A0(), Unused2A8(), Unused2B0(), Unused2B8(), Unused2C0(), Unused2C8();
    virtual void Unused2D0(), Unused2D8(), Unused2E0(), Unused2E8(), Unused2F0(), Unused2F8(), Unused300(), Unused308();
    virtual void Unused310(), Unused318(), Unused320(), Unused328(), Unused330(), Unused338(), Unused340(), Unused348();
    virtual void Unused350(), Unused358(), Unused360(), Unused368(), Unused370(), Unused378(), Unused380(), Unused388();
    virtual void Unused390(), Unused398(), Unused3A0(), Unused3A8(), Unused3B0(), Unused3B8(), Unused3C0(), Unused3C8();
    virtual void Unused3D0(), Unused3D8(), Unused3E0(), Unused3E8(), Unused3F0(), Unused3F8(), Unused400(), Unused408();
    virtual void Unused410(), Unused418(), Unused420(), Unused428(), Unused430(), Unused438(), Unused440(), Unused448();
    virtual void Unused450(), Unused458(), Unused460(), Unused468(), Unused470(), Unused478(), Unused480(), Unused488();
    virtual void Unused490(), Unused498(), Unused4A0(), Unused4A8(), Unused4B0(), Unused4B8(), Unused4C0(), Unused4C8();
    virtual void Unused4D0(), Unused4D8(), Unused4E0(), Unused4E8(), Unused4F0(), Unused4F8(), Unused500(), Unused508();
    virtual void Unused510(), Unused518(), Unused520(), Unused528(), Unused530(), Unused538(), Unused540(), Unused548();
    virtual void Unused550(), Unused558(), Unused560(), Unused568(), Unused570(), Unused578(), Unused580(), Unused588();
    virtual void Unused590(), Unused598(), Unused5A0(), Unused5A8(), Unused5B0(), Unused5B8(), Unused5C0(), Unused5C8();
    virtual void Unused5D0(), Unused5D8(), Unused5E0(), Unused5E8(), Unused5F0(), Unused5F8();
    virtual bool IsDead(bool abNotEssential) const;   // +0x600

    unsigned char unk030[0xe0];   // the other bases and fields of TESObjectREFR (not used here)
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool ShouldBeRagdolled() const;

    unsigned char unk138[0x24c];   // fields not used here
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hMyKiller;   // 0x384
    unsigned char unk388[0xb4];   // fields not used here
    unsigned int uiFlags;   // 0x43c
};


class ActionInput
{
public:
    enum ACTIONPRIORITY : int;
    struct Data
    {
        Data(float afValue) : fValue(afValue) {}
        float fValue;   // name is a guess
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData);

public:
    NiPointer<TESObjectREFR> spRef;         // +08 name is a guess
    NiPointer<TESObjectREFR> spTargetRef;   // +10 name is a guess
    BGSAction* pAction;                     // +18 name is a guess
    ACTIONPRIORITY ePriority;               // +20 name is a guess
    Data data;                              // +24 name is a guess
};

class TESIdleForm;
class ActionOutput
{
public:
    ActionOutput() : uiUnknown10(0), pUnknown18(0), pUnknown20(0), uiUnknown28(0) {}

    BSFixedString strEvent;         // +00 name is a guess
    BSFixedString strSecondEvent;   // +08 name is a guess
    uint32_t uiUnknown10;           // meaning unknown
    TESIdleForm* pUnknown18;               // meaning unknown (zeroed as a pointer)
    TESIdleForm* pUnknown20;               // meaning unknown (zeroed as a pointer)
    uint32_t uiUnknown28;           // meaning unknown
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData)
        : ActionInput(aePriority, apRef, apAction, apTargetRef, aData), uiUnknown58(0)
    {
    }
    virtual ~BGSActionData() {}

    uint32_t uiUnknown58;   // meaning unknown
};

class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData)
        : BGSActionData(aePriority, apRef, apAction, apTargetRef, aData)
    {
    }

    virtual bool DoIt();
};

class HandleManager;

enum
{
    INDEX_MASK = (1u << 21) - 1,
    AGE_MASK = ((1u << 5) - 1) << 21,
    IN_USE_BIT = 1u << 26
};

struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject)
    {
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & INDEX_MASK;
            uint32_t uiAge = uiHandle & AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & IN_USE_BIT) || (rEntry.uiBits & AGE_MASK) != uiAge
                || (aspObject->m_uiRefCount >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

// AnimationSystemUtils::GetDefaultObjectForActionInstantInitializeToBaseState (PC_PDB_2019 callee name)
BGSAction* AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState();

extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;   // compared with Actor::hMyKiller (the empty handle)

class BSTransformDeltaEvent;
enum BSEventNotifyControl : int;

struct CharacterData
{
    unsigned char unk000[0x100];   // fields not used here
    BSFixedString unk100;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;   // 0x108
    BSTArray<void*> unk110;
    BSFixedString unk128;
    unsigned char unk130[0x14];
    bool unk144;
    unsigned char unk145[0xb];
};

class BGSSynchronizedAnimationInstance : public BSTEventSink<BSTransformDeltaEvent>, public BSIntrusiveRefCounted
{
public:
    virtual ~BGSSynchronizedAnimationInstance();
    virtual BSEventNotifyControl ProcessEvent(const BSTransformDeltaEvent& arEvent, BSTEventSource<BSTransformDeltaEvent>* apSource);

    void RevertActorForSyncAnim(Actor& arActor);

    BSTArray<CharacterData, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> CurSceneCharactersA;   // 0x10
    BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 2> AllSceneCharactersA;   // 0x28
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefrHandleManager;

BGSSynchronizedAnimationInstance::~BGSSynchronizedAnimationInstance()
{
    for (uint32_t i = 0; i < AllSceneCharactersA.size; ++i)
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& rhRef = AllSceneCharactersA[i];
        NiPointer<TESObjectREFR> sprefr;
        RefrHandleManager::GetSmartPointer(rhRef, sprefr);
        if (sprefr)
        {
            Actor* pActor = sprefr->cFormType == 0x41 ? static_cast<Actor*>(sprefr.m_pObject) : 0;   // ACHR
            if (pActor)
                pActor->uiFlags &= ~0x800000;
        }
    }

    bool bFound = false;
    for (uint32_t i = 0; i < CurSceneCharactersA.size && !bFound; ++i)
    {
        NiPointer<TESObjectREFR> sprefr;
        RefrHandleManager::GetSmartPointer(CurSceneCharactersA[i].hRef, sprefr);
        if (sprefr)
        {
            Actor* pActor = sprefr->cFormType == 0x41 ? static_cast<Actor*>(sprefr.m_pObject) : 0;
            if (pActor && pActor->IsDead(false))
            {
                for (uint32_t j = 0; j < CurSceneCharactersA.size && !bFound; ++j)
                    bFound = pActor->hMyKiller.iBits != BSUntypedPointerHandle_21_5_hNull.iBits && pActor->hMyKiller.iBits == CurSceneCharactersA[j].hRef.iBits;
            }
        }
    }

    for (uint32_t i = 0; i < CurSceneCharactersA.size; ++i)
    {
        NiPointer<TESObjectREFR> sprefr;
        RefrHandleManager::GetSmartPointer(CurSceneCharactersA[i].hRef, sprefr);
        if (sprefr)
        {
            Actor* pActor = sprefr->cFormType == 0x41 ? static_cast<Actor*>(sprefr.m_pObject) : 0;
            if (pActor)
            {
                if (pActor->nLifeState == 7)
                {
                    if (!pActor->ShouldBeRagdolled())
                        pActor->uiFlags |= 0x40;
                }
                else if (!CurSceneCharactersA[i].unk144 && !pActor->ShouldBeRagdolled())
                {
                    TESActionData actionData(ActionInput::ACTIONPRIORITY(2), sprefr, AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState(), 0, 0.0f);
                    actionData.DoIt();
                }
                RevertActorForSyncAnim(*pActor);
            }
        }
    }
}
}   // namespace ns_BGSSynchronizedAnimationInstance_dtor
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14080cbc0  shared/animation/BGSSynchronizedAnimationManager.cpp:960
namespace ns_BGSSynchronizedAnimationInstance_AddCharactersToScene {
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class BSAnimationGraphManager {
public:
  struct Methods {
    void (*destroy)(BSAnimationGraphManager *, unsigned);
  } *methods;
  long refs;
  void Release() {
    if (!_InterlockedDecrement(&refs))
      methods->destroy(this, 1);
  }
};
class AnimationGraphHolder {
public:
  struct Methods {
    void *other[4];
    bool (*getManager)(AnimationGraphHolder *, BSAnimationGraphManager *&);
  } *methods;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char eventSinks[24];
  AnimationGraphHolder graphHolder;
};
class bhkNPCollisionObject {
public:
  struct Methods {
    void *other[48];
    void (*setFilter)(bhkNPCollisionObject *, unsigned);
  } *methods;
  CFilter GetCollisionFilterInfo() const;
};
class bhkCharacterController : public bhkNPCollisionObject {};
class Actor : public TESObjectREFR {
public:
  char referenceState[0x134 - 0x50];
  unsigned actorState;
  char actorData[0x43c - 0x138];
  unsigned uiFlags;
  bhkCharacterController *GetCharController() const;
};
template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->Release();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->Release();
    }
    return *this;
  }
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

class hknpBSWorld;
extern hknpBSWorld *bhkNPCollisionObject_GetWorld(const bhkNPCollisionObject *);
extern void hknpBSWorld_markForWrite(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *);
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
class WorldLock {
public:
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;
  WorldLock() : world(0), mode(None) {}
  WorldLock(hknpBSWorld *p) : world(p), mode(Write) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      if (world)
        hknpBSWorld_markForWrite(world);
    } else {
      world = 0;
      mode = None;
    }
  }
  void Release() {
    if (world) {
      if (mode == Read)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
  ~WorldLock() { Release(); }
  void Take(WorldLock &other) {
    if (world != other.world) {
      Release();
      world = other.world;
      mode = other.mode;
      other.world = 0;
    }
  }
};
struct ReadGuard {
  BSReadWriteLock *lock;
  ReadGuard(BSReadWriteLock &l) : lock(&l) { lock->LockForRead(); }
  ~ReadGuard() {
    if (lock)
      lock->UnlockRead();
  }
};
struct __declspec(align(16)) CharacterData {
  struct Transform {
    float rotation[3][4], translation[3], scale;
  };
  Transform InitialMarkMS, CurrentOffsetMS, CurrentTransWS, UpdateDelta;
  BSFixedString sEventName;
  ObjectRefHandle hRefr;
  struct : BSTArrayHeapAllocator, BSTArrayBase {
  } DeltaTransformSourceA;
  BSFixedString AnimationName;
  float LastFrameZTranslation, LastFrameZDelta;
  unsigned uiStoredCollisionGroup, CharacterStateType;
  bool bMarkComputed, bLead, bAddedToScene, bRemovedEarly,
      bFlaggedForEarlyRemoval, bForcedTo3rdPerson;
};
template <class T> struct SceneArray : BSTArrayHeapAllocator, BSTArrayBase {
  BSTArrayIterator<T> begin() const {
    T *first = !size ? 0 : static_cast<T *>(data);
    return BSTArrayIterator<T>(first);
  }
  BSTArrayIterator<T> end() const {
    T *last = !size ? 0 : static_cast<T *>(data) + size;
    return BSTArrayIterator<T>(last);
  }
};
class BGSSynchronizedAnimationInstance {
public:
  char ownership[16];
  SceneArray<CharacterData> CurSceneCharactersA;
  char AllSceneCharactersA[24];
  BSReadWriteLock CharacterALock;
  CharacterData *pLeadCharacter;
  char synchronization[0xa0 - 0x50];
  unsigned uiCurrentNumCharactersInScene, uiCharacterUpdated;
  unsigned __int64 uiStartTime;
  bool AddCharactersToScene();
};
struct ChangeRegistrationForTransformDelta {
  BGSSynchronizedAnimationInstance &rSyncScene;
  Actor &rActor;
  bool bRegisterScene;
};
struct VisitGraph {
  ChangeRegistrationForTransformDelta &operation;
};
extern void BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager(BSAnimationGraphManager *, VisitGraph &);
extern unsigned __int64 appTimer_uiLastTime;
// src: PC_PDB_2019 0x14080cbc0
bool BGSSynchronizedAnimationInstance::AddCharactersToScene() {
  ReadGuard guard(CharacterALock);
  WorldLock currentWorld;
  pLeadCharacter = static_cast<CharacterData *>(CurSceneCharactersA.data);
  uiStartTime = appTimer_uiLastTime;
  uiCurrentNumCharactersInScene = CurSceneCharactersA.size;
  for (CharacterData &character : CurSceneCharactersA) {
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<
        TESObjectREFR, HandleManager>::GetSmartPointer(character.hRefr, spref);
    Actor *actor =
        spref->cFormType == 0x41 ? static_cast<Actor *>(spref.m_pObject) : 0;
    if (actor) {
      actor->uiFlags |= 1u << 23;
      {
        ChangeRegistrationForTransformDelta operation = {*this, *actor, true};
        VisitGraph visit = {operation};
        BSAnimationGraphManager *manager = 0;
        if (actor->graphHolder.methods->getManager(&actor->graphHolder,
                                                   manager))
          BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager(manager, visit);
        if (manager)
          manager->Release();
      }
      actor->actorState |= 1u << 21;
      if (&character != pLeadCharacter) {
        bhkCharacterController *controller = actor->GetCharController();
        if (controller) {
          {
            WorldLock next(bhkNPCollisionObject_GetWorld(controller));
            currentWorld.Take(next);
          }
          CFilter cfilter = controller->GetCollisionFilterInfo();
          cfilter.uiFilter = (cfilter.uiFilter & 0xffff) |
                             (pLeadCharacter->uiStoredCollisionGroup << 16);
          controller->methods->setFilter(controller, cfilter.uiFilter);
        }
      }
    }
    character.bAddedToScene = true;
  }
  return true;
}
}   // namespace ns_BGSSynchronizedAnimationInstance_AddCharactersToScene

// @f4 0x14080ce90  shared/animation/BGSSynchronizedAnimationManager.cpp:1044
namespace ns_BGSSynchronizedAnimationInstance_ContainsCharacterRefr {


// The engine's intrusive smart pointer.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}
    bool operator==(const BSUntypedPointerHandle& arOther) const { return iBits == arOther.iBits; }

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// One slot of the handle manager's table: the handle's age and in-use bits, and the object it stands for.
struct HandleEntry
{
    bool IsInUse() const { return (uiBits >> 26) & 1; }
    unsigned int QAge() const { return uiBits & 0x3e00000; }

    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Looks a handle up; clears the handle and the pointer when the handle is stale. The game compiles this template
    // member out of line in every file that uses it, and the caller depends on its body being visible: the compiler can then see
    // that it keeps no pointer to arSmartPointer, so the caller holds the reference in a register across its calls.
    // The body follows the game's function but is not checked byte for byte here.
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        const unsigned int uiBits = arHandle.iBits;
        if (uiBits)
        {
            const unsigned int uiIndex = uiBits & 0x1fffff;
            const unsigned int uiAge = uiBits & 0x3e00000;
            const HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(rEntry.pObject);
            if (!rEntry.IsInUse() || rEntry.QAge() != uiAge || (arSmartPointer.m_pObject->m_uiRefCount >> 11) != uiIndex)
            {
                arHandle.iBits = 0;
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};



// Holds a lock for reading for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// Holds a lock for writing for its scope.
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    T* operator->() const { return pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

class BGSSynchronizedAnimationInstance
{
public:
    // One character taking part in the scene.  src: PC_PDB_2019 (name, 0x150 bytes); field names reasoned
    struct CharacterData
    {
        char cAnimData[0x108];                 // 0x000
        ObjectRefHandle hRefr;                 // 0x108
        char cTimingData[0x142 - 0x10C];       // 0x10C
        bool bInScene;                         // 0x142
        bool bRemoved;                         // 0x143
        bool bNeedsRevert;                     // 0x144
        char cPad145[0x150 - 0x145];           // 0x145
    };

    // The scene's characters (an array with a 16-byte aligned heap allocator).
    class CharacterArray
    {
    public:
        typedef BSTArrayIterator<CharacterData> iterator;
        iterator begin() { return iterator(uiSize == 0 ? 0 : pData); }
        iterator end() { return iterator(uiSize == 0 ? 0 : pData + uiSize); }

        CharacterData* pData;      // 0x00
        unsigned int uiCapacity;   // 0x08
        unsigned int uiPad0C;      // 0x0C
        unsigned int uiSize;       // 0x10
    };

    bool ContainsCharacterRefr(ObjectRefHandle ahRefr, bool abRemoveFromScene);
    void RevertActorForSyncAnim(Actor& arActor);

    void* pTransformDeltaSinkVtable;         // 0x00 BSTEventSink<BSTransformDeltaEvent>
    unsigned int uiRefCount;                 // 0x08 BSIntrusiveRefCounted
    CharacterArray CurSceneCharactersA;      // 0x10
    char cAllSceneCharactersA[0x18];         // 0x28
    BSReadWriteLock CharacterALock;          // 0x40
};

// src: PC_PDB_2019 0x14080ce90
// Whether the reference is one of the scene's characters; with abRemoveFromScene the character is marked removed and an
// actor's animation state is reverted.
bool BGSSynchronizedAnimationInstance::ContainsCharacterRefr(ObjectRefHandle ahRefr, bool abRemoveFromScene)
{
    bool bFound = false;
    Actor* pActorToRevert = 0;
    {
        BSAutoReadLock kLock(&CharacterALock);
        for (CharacterArray::iterator it = CurSceneCharactersA.begin(), itEnd = CurSceneCharactersA.end(); it != itEnd; ++it)
        {
            bFound = it->bInScene && it->hRefr == ahRefr;
            if (bFound)
            {
                if (abRemoveFromScene)
                {
                    NiPointer<TESObjectREFR> sprefr;
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(it->hRefr, sprefr);
                    if (sprefr && sprefr->cFormType == 0x41)
                        pActorToRevert = reinterpret_cast<Actor*>(sprefr.m_pObject);
                    it->bRemoved = true;
                    it->bNeedsRevert = true;
                }
                break;
            }
        }
    }
    if (pActorToRevert)
    {
        BSAutoWriteLock kLock(&CharacterALock);
        RevertActorForSyncAnim(*pActorToRevert);
    }
    return bFound;
}
}   // namespace ns_BGSSynchronizedAnimationInstance_ContainsCharacterRefr

// @f4 0x14080d000  shared/animation/BGSSynchronizedAnimationManager.cpp:1089
namespace ns_BGSSynchronizedAnimationInstance_GetCharacters {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019 BSScrapArray
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(pBuffer)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(pBuffer) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void AddUnique(const T& item)
    {
        if (GetItemIndex(item) == (uint32_t)-1) {
            Add(item);
        }
    }
};

// A handle into the object handle table.  src: PC_PDB_2019 BSUntypedPointerHandle
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    bool operator==(const BSUntypedPointerHandle& other) const { return iHandle == other.iHandle; }

    uint32_t iHandle;
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Unknown_Handle;


// Locks a BSReadWriteLock for reading.  src: PC_PDB_2019 (BSAutoLock<BSReadWriteLock,BSReadLockPolicy>)
template <class T>
struct BSReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// One character of a synchronized animation.  src: PC_PDB_2019 BGSSynchronizedAnimationInstance::CharacterData
struct Unknown_CharacterData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t sEventName;
    Unknown_Handle hRefr;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t AnimationName;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
};

// A position in the character array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_CharacterData* item) : item(item) {}
    Unknown_CharacterData& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_CharacterData* item;
};

// The characters of a scene, on the aligned heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_CharacterArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin() const
    {
        Unknown_CharacterData* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Unknown_CharacterData*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        Unknown_CharacterData* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_CharacterData*>(data) + size;
        }
        return Unknown_Iterator(last);
    }
};

// A running synchronized animation.  src: PC_PDB_2019 BGSSynchronizedAnimationInstance
class BGSSynchronizedAnimationInstance {
public:
    virtual ~BGSSynchronizedAnimationInstance();

    void GetCharacters(BSScrapArray<Unknown_Handle>& arCharacterArray) const;

    uint32_t refCount;
    Unknown_CharacterArray CurSceneCharactersA;
    uint64_t AllSceneCharactersA;
    uint64_t unk30;
    uint64_t unk38;
    mutable BSReadWriteLock CharacterALock;
};

// src: PC_PDB_2019 0x14080d000
// Adds the handle of every character of the scene to arCharacterArray, each once.
void BGSSynchronizedAnimationInstance::GetCharacters(BSScrapArray<Unknown_Handle>& arCharacterArray) const
{
    BSAutoLock<BSReadWriteLock, BSReadLockPolicy> guard(CharacterALock);
    for (auto& character : CurSceneCharactersA) {
        Unknown_Handle hRefr = character.hRefr;
        if (arCharacterArray.GetItemIndex(hRefr) == (uint32_t)-1) {
            arCharacterArray.Add(hRefr);
        }
    }
}
}   // namespace ns_BGSSynchronizedAnimationInstance_GetCharacters

// @f4 0x14080d150  shared/animation/BGSSynchronizedAnimationManager.cpp:1012
namespace ns_BGSSynchronizedAnimationInstance_PrintDebugText {
class IDebugText {
public:
  virtual void v0();
  virtual void Reset();
  virtual void SkipLine();
  virtual void v3();
  virtual void v4();
  virtual void VAPrintX();
  virtual void Print(int aiColumn, int aiType, const char *apFormat, ...);
};
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void release() {
    long remaining = _InterlockedDecrement(&m_uiRefCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR {
public:
  char formData[0x20];
  NiRefObject handle;
  const char *GetBaseFullName() const;
};
struct RefPtr {
  TESObjectREFR *ref;
  RefPtr() : ref(0) {}
  ~RefPtr() {
    if (ref)
      ref->handle.release();
  }
};
extern int BSsprintf(char *apDest, unsigned __int64 auiSize, char const *apFormat, ...);
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const unsigned &aHandle, TESObjectREFR *&spSmartPointerOut);
extern const char str_Current_Number_of_Actors_u_u_Needed_to_U[];
template <class T> struct SceneArray : BSTArrayHeapAllocator, BSTArrayBase {
  T *entries() const { return static_cast<T *>(data); }
  T *begin() const {
    if (!size)
      return 0;
    return entries();
  }
  T *end() const {
    if (!size)
      return 0;
    return entries() + size;
  }
};
struct CharacterData {
  NiTransform InitialMarkMS, CurrentOffsetMS, CurrentTransWS, UpdateDelta;
  const char *sEventName;
  unsigned hRefr;
  char DeltaTransformSourceA[24];
  char remainingState[40];
};
class BGSSynchronizedAnimationInstance {
public:
  char eventSinkAndRefCount[16];
  SceneArray<CharacterData> CurSceneCharactersA;
  char AllSceneCharactersA[24];
  char CharacterALock[8];
  CharacterData *pLeadCharacter;
  NiTransform LeadOffsetMS;
  float fSceneLocalTimeOffset;
  float fTotalSyncTime;
  unsigned uiFramesSinceProcessed;
  unsigned uiNumCharactersInScene;
  unsigned uiCurrentNumCharactersInScene;
  void PrintDebugText(IDebugText &arText) const;
};
// src: PC_PDB_2019 0x14080d150
void BGSSynchronizedAnimationInstance::PrintDebugText(IDebugText &arText) const {
  if (CurSceneCharactersA.size) {
    char pdebugTxtA[260];
    BSsprintf(pdebugTxtA, 260, str_Current_Number_of_Actors_u_u_Needed_to_U, uiCurrentNumCharactersInScene,
              uiNumCharactersInScene);
    arText.Print(0, 1, pdebugTxtA);
    arText.Print(0, 1, "Sync Actor Info:");
    arText.Print(0, 1, "---------------------------------------");
    for (CharacterData *it = CurSceneCharactersA.begin(),
                       *end = CurSceneCharactersA.end();
         it != end; ++it) {
      TESObjectREFR *resolved = 0;
      BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(it->hRefr, resolved);
      RefPtr owner;
      owner.ref = resolved;
      TESObjectREFR *spref = owner.ref;
      if (spref) {
        char markDiffStr[260];
        BSsprintf(markDiffStr, 260, "(At Mark)");
        BSsprintf(pdebugTxtA, 260, "%s %s",
                  spref->GetBaseFullName() ? spref->GetBaseFullName()
                                               : "No Reference Name",
                  markDiffStr);
        arText.Print(0, 1, pdebugTxtA);
      }
    }
  }
}
}   // namespace ns_BGSSynchronizedAnimationInstance_PrintDebugText

// @f4 0x14080d310  shared/animation/BGSSynchronizedAnimationManager.cpp:1162
namespace ns_BGSSynchronizedAnimationInstance_LoadGame {
class BGSLoadGameBuffer;

struct RefHandle
{
    RefHandle();

    uint32_t handle;
};

class TESObjectREFR : public TESForm
{
public:
    virtual ~TESObjectREFR();

    RefHandle GetHandle();
};

struct Entry
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint32_t unk140;
    uint8_t unk144;
    uint8_t loaded;
    uint16_t unk146;
    uint64_t unk148;
};

void BGSLoadGameBuffer_LoadDataEndian(void* a_stream, void* a_dest, uint32_t a_size, uint32_t a_count);
bool BGSLoadGameBuffer_LoadFormID(void* a_stream, uint32_t* a_formID);
void BGSLoadGameBuffer_LoadStringA_char(void* a_stream, char* a_buffer);
TESForm* TESForm_GetFormByNumericID(uint32_t a_formID);

struct EntryArray
{
    void BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_Clear(bool a_free);

    Entry* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
    uint32_t unk14;
};

struct ExtraArray
{
    void BSTSmallArrayHeapAllocatorCore_Deallocate();

    void* GetData() { return (capacity & 0x80000000) ? &data : data; }

    void Clear()
    {
        if (GetData()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate();
            size = 0;
        }
    }

    uint32_t capacity;
    uint32_t unk04;
    void* data;
    uint32_t size;
    uint32_t unk14;
};

class BGSSynchronizedAnimationInstance
{
public:
    void BGSSynchronizedAnimationInstance_LoadGame(BGSLoadGameBuffer* a_stream);

    bool BGSSynchronizedAnimationInstance_AddCharacter(const RefHandle& a_ref, const BSFixedString& a_name);
    void BGSSynchronizedAnimationInstance_AddCharactersToScene();
    void BGSSynchronizedAnimationInstance_Revert();

    uint64_t unk00;
    uint64_t unk08;
    EntryArray entries;
    ExtraArray extra;
    uint64_t CharacterALock;
    uint64_t pLeadCharacter;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint32_t fSceneLocalTimeOffset;
    uint32_t fTotalSyncTime;
    uint32_t uiFramesSinceProcessed;
    uint32_t savedCount;
    uint32_t loadedCount;
};

void BGSSynchronizedAnimationInstance::BGSSynchronizedAnimationInstance_LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fSceneLocalTimeOffset, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &loadedCount, 4, 4);
    entries.BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_Clear(true);
    extra.Clear();

    uint32_t uinumSavedRef;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uinumSavedRef, 4, 4);
    savedCount = uinumSavedRef;
    for (uint32_t i = 0; i < uinumSavedRef; ++i) {
        uint32_t formID = 0;
        BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &formID);
        TESObjectREFR* ref = dynamic_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(formID));
        char eventName[260];
        BGSLoadGameBuffer_LoadStringA_char(apLoadGameBuffer, eventName);
        bool added = true;
        if (ref) {
            added = BGSSynchronizedAnimationInstance_AddCharacter(ref->GetHandle(), BSFixedString(eventName));
        }
        uint8_t loaded = 0;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &loaded, 1, 1);
        if (added && entries.size) {
            entries.data[entries.size - 1].loaded = loaded;
        }
    }

    loadedCount = entries.size;
    if (loadedCount == savedCount) {
        BGSSynchronizedAnimationInstance_AddCharactersToScene();
    } else {
        BGSSynchronizedAnimationInstance_Revert();
    }

    for (uint32_t i = 0; i < uinumSavedRef; ++i) {
        uint32_t skipped;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &skipped, 4, 4);
    }
}
}   // namespace ns_BGSSynchronizedAnimationInstance_LoadGame

// @f4 0x14080d560  shared/animation/BGSSynchronizedAnimationManager.cpp:1115
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSSynchronizedAnimationInstance_SaveGame {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

struct BSTObjectArenaScrapAllocBase;
// The arena calls the allocator base constructor and destructor with only the base pointer.
extern void BSTObjectArenaScrapAllocBase_ctor(BSTObjectArenaScrapAllocBase*);
extern void BSTObjectArenaScrapAllocBase_dtor(BSTObjectArenaScrapAllocBase*);
// The heap receiver precedes the size and alignment on allocation and the page on release.
extern void* ScrapHeap_Allocate(ScrapHeap*, size_t, size_t);
extern void ScrapHeap_Deallocate(ScrapHeap*, void*);
struct BSTObjectArenaScrapAllocBase {
    ScrapHeap* pScrapHeap;
    ~BSTObjectArenaScrapAllocBase() { BSTObjectArenaScrapAllocBase_dtor(this); }
    BSTObjectArenaScrapAllocBase() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <class T, class Allocator, unsigned PageSize> class BSTObjectArena : public Allocator {
  public:
    struct Page {
        char buffer[sizeof(T) * PageSize];
        Page* pNext;
    };

    struct const_iterator {
        const T* pPos;
        const Page* pPage;

        const_iterator(const T* apPos, const Page* apPage) : pPos(apPos), pPage(apPage) {}
        const_iterator(const const_iterator& aRhs) : pPos(aRhs.pPos), pPage(aRhs.pPage) {}

        const T* operator->() const { return pPos; }
        bool operator!=(const const_iterator& aRhs) const { return pPos != aRhs.pPos; }
        const_iterator& operator++() {
            ++pPos;
            if (reinterpret_cast<const char*>(pPos) >= pPage->buffer + sizeof(pPage->buffer)) {
                pPage = pPage->pNext;
                if (pPage)
                    pPos = reinterpret_cast<const T*>(pPage);
            }
            return *this;
        }
    };

    BSTObjectArena()
        : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    __forceinline ~BSTObjectArena() {
        while (Size) {
            pCurrHeadPos->~T();
            if (reinterpret_cast<char*>(++pCurrHeadPos) >= pHead->buffer + sizeof(pHead->buffer))
                releaseHead();
            --Size;
        }
        while (pHead)
            releaseHead();
        ppTail = &pHead;
        pCurr = 0;
        pCurrHeadPos = pCurrAddPos = 0;
        while (pAvail) {
            Page* next = pAvail->pNext;
            ScrapHeap_Deallocate(pScrapHeap, pAvail);
            pAvail = next;
        }
    }
    void releaseHead() {
        Page* next = pHead->pNext;
        if (pHead == pCurr) {
            pCurrHeadPos = pCurrAddPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else
            pCurrHeadPos = reinterpret_cast<T*>(next);
        ScrapHeap_Deallocate(pScrapHeap, pHead);
        pHead = next;
    }

    unsigned size() const { return Size; }

    const_iterator end() const {
        const T* pPos = pCurrAddPos;
        if (pCurr && reinterpret_cast<const char*>(pCurrAddPos) >= pCurr->buffer + sizeof(pCurr->buffer) &&
            pCurr->pNext)
            pPos = reinterpret_cast<const T*>(pCurr->pNext);
        return const_iterator(pPos, 0);
    }
    const_iterator begin() const {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? pCurrHeadPos : 0, pHead);
    }

    __forceinline void push_back(const T& arItem) {
        if (!pCurr || reinterpret_cast<char*>(pCurrAddPos) == pCurr->buffer + sizeof(pCurr->buffer)) {
            Page* pPage = pAvail;
            if (pPage)
                pAvail = pPage->pNext;
            else
                pPage = static_cast<Page*>(ScrapHeap_Allocate(pScrapHeap, sizeof(Page), 0x10));
            if (pPage) {
                pPage->pNext = 0;
                *ppTail = pPage;
                ppTail = &pPage->pNext;
            }
            pCurr = pPage;
            if (!pCurrHeadPos)
                pCurrHeadPos = reinterpret_cast<T*>(pPage);
            pCurrAddPos = reinterpret_cast<T*>(pPage);
        }
        ++Size;
        T* pItem = pCurrAddPos++;
        if (pItem)
            new (pItem) T(arItem);
    }

  private:
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    unsigned Size;
};

class BSTransformDeltaEvent;
struct SourceArray : BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSTArrayHeapAllocator> {
    ~SourceArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};
struct ReadLock {
    BSReadWriteLock* lock;
    ReadLock(BSReadWriteLock& l) : lock(&l) { lock->LockForRead(); }
    ~ReadLock() {
        if (lock)
            lock->UnlockRead();
    }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

struct HandleEntry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The static lookup takes the mutable handle and output by reference with no receiver.
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut) {
    const unsigned bits = aHandle.iBits;
    if (bits) {
        const unsigned index = bits & 0x1fffff;
        const unsigned age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        spSmartPointerOut = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(entry.spPointer));
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (spSmartPointerOut->m_uiRefCount >> 11) != index) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut != nullptr;
}

struct CharacterData {
    NiTransform InitialMarkMS, CurrentOffsetMS, CurrentTransWS, UpdateDelta;
    BSFixedString sEventName;
    ObjectRefHandle hRefr;
    SourceArray DeltaTransformSourceA;
    BSFixedString AnimationName;
    float LastFrameZTranslation, LastFrameZDelta;
    unsigned uiStoredCollisionGroup;
    // The state enum is saved as one four-byte element.
    unsigned CharacterStateType;
    bool bMarkComputed, bLead, bAddedToScene, bRemovedEarly, bFlaggedForEarlyRemoval, bForcedTo3rdPerson;
    CharacterData(const CharacterData&);
};

class BGSSaveGameBuffer {
  public:
    virtual ~BGSSaveGameBuffer();
    BGSSaveLoadBuffer Buffer;
    unsigned iBufferSize, iBufferPosition;

  protected:
    void ExpandBuffer(unsigned);

  public:
    void SaveFormID(const TESForm*, unsigned);
    void SaveString(const char*, unsigned);
    void SaveDataEndian(const void*, unsigned, unsigned, unsigned);
    template <class T> void SaveData(const T* values, unsigned bytes = sizeof(T), unsigned flags = 0) {
        if (bytes == sizeof(T))
            Write(*values);
        else
            SaveDataEndian(values, bytes, sizeof(T), flags);
    }
    template <class T> void Write(T value) {
        unsigned next = iBufferPosition + sizeof(T);
        if (next > iBufferSize)
            ExpandBuffer(next);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = value;
        iBufferPosition = next;
    }
};

struct SceneArray
    : BSTArray<CharacterData, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> {

    struct const_iterator {
        const CharacterData* pos;
        const_iterator(const CharacterData* value) : pos(value) {}
        const CharacterData& operator*() const { return *pos; }
        bool operator!=(const const_iterator& rhs) const { return pos != rhs.pos; }
        const_iterator& operator++() {
            ++pos;
            return *this;
        }
    };
    const_iterator begin() const { return !size ? 0 : static_cast<const CharacterData*>(pBuffer); }
    const_iterator end() const { return !size ? 0 : static_cast<const CharacterData*>(pBuffer) + size; }
};
class BGSSynchronizedAnimationInstance : public BSIntrusiveRefCounted,
                                         public BSTEventSink<BSTransformDeltaEvent> {
  public:
    SceneArray CurSceneCharactersA;
    BSTArray<ObjectRefHandle, BSTSmallArrayHeapAllocator<8>> AllSceneCharactersA;
    mutable BSReadWriteLock CharacterALock;
    CharacterData* pLeadCharacter;
    NiTransform LeadOffsetMS;
    float fSceneLocalTimeOffset, fTotalSyncTime;
    unsigned uiFramesSinceProcessed, uiNumCharactersInScene, uiCurrentNumCharactersInScene;
    unsigned uiCharacterUpdated;
    unsigned __int64 uiStartTime;
    unsigned uiProcessEventsLockCount;
    void SaveGame(BGSSaveGameBuffer*) const;
};

// src: PC_PDB_2019 0x14080d560
void BGSSynchronizedAnimationInstance::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const {
    apSaveGameBuffer->SaveData(&fSceneLocalTimeOffset);
    apSaveGameBuffer->SaveData(&uiCurrentNumCharactersInScene);

    ReadLock guard(CharacterALock);
    BSTObjectArena<CharacterData, BSTObjectArenaScrapAlloc, 32> savedRefA;
    for (auto& character : CurSceneCharactersA) {
        ObjectRefHandle href = character.hRefr;
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(href, spref);
        if (spref) {
            unsigned index = 0, found = ~0u;
            for (auto it = savedRefA.begin(), last = savedRefA.end(); it != last; ++index, ++it) {
                if (it->hRefr == href) {
                    found = index;
                    break;
                }
            }
            if (found == ~0u)
                savedRefA.push_back(character);
        }
    }

    unsigned uinumSavedRef = savedRefA.size();
    apSaveGameBuffer->SaveData(&uinumSavedRef);

    for (auto it = savedRefA.begin(), last = savedRefA.end(); it != last; ++it) {
        ObjectRefHandle href = it->hRefr;
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(href, spref);
        apSaveGameBuffer->SaveFormID(spref, 0);
        char eventName[260];
        strcpy_s(eventName, sizeof(eventName), it->sEventName.QString());
        apSaveGameBuffer->SaveString(eventName, 0);
        apSaveGameBuffer->SaveData(&it->bForcedTo3rdPerson);
    }

    for (auto it = savedRefA.begin(), last = savedRefA.end(); it != last; ++it) {
        apSaveGameBuffer->SaveDataEndian(&it->CharacterStateType, 4, 4, 0);
    }
}
}   // namespace ns_BGSSynchronizedAnimationInstance_SaveGame
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14080e620  shared/animation/BGSSynchronizedAnimationManager.cpp:1415
namespace ns_BGSSynchronizedAnimationInstance_UpdateCurrentWorldSpacePosition {
// src: PC_PDB_2019 0x14080e620


struct ClipGen {
    char pad00[0x28];
    BSFixedString kAnimName;
};





class TESFormBase {
public:
    virtual ~TESFormBase();
    char pad08[0x18];
};



template <int A, int B> class BSUntypedPointerHandle {
public:
    unsigned int uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {
};


template <class T, class M> class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};



namespace FilePathUtilities {
    bool SplitPath(const char* apPath, BSStaticStringT<260>& arPath, BSStaticStringT<260>& arFilename);
}

namespace AnimationSystemUtils {
    struct UtilsClipData {
        UtilsClipData();
        ~UtilsClipData();
        void* p0;
        ClipGen* pClip;
        void* p10;
        void* p18;
    };
    bool GetClipInfoFromEvent(const TESObjectREFR& arRef, const BSFixedString& arEvent, UtilsClipData& arData);
}

struct __declspec(align(16)) CharacterData {
    char pad00[0x80];
    NiTransform kWorldTransform;     // 0x80
    NiTransform kOffset;             // 0xc0
    BSFixedString kEvent;            // 0x100
    BSPointerHandle<TESObjectREFR> kHandle;  // 0x108
    char pad10c[0x128 - 0x10c];
    BSFixedString kClipName;         // 0x128
    char pad130[0x150 - 0x130];
};

template <class T> class BSTArray {
public:
    T* begin() { if (!uiSize) return 0; return pData; }
    T* end() { if (!uiSize) return 0; return pData + uiSize; }
    T* pData;
    unsigned int uiCapacity;
    unsigned int pad14;
    unsigned int uiSize;
};

class BGSSynchronizedAnimationInstance {
public:
    void UpdateCurrentWorldSpacePosition();
    void* vtbl;
    unsigned int uiRefCount;
    BSTArray<CharacterData> CurSceneCharactersA;
};

void BGSSynchronizedAnimationInstance::UpdateCurrentWorldSpacePosition()
{
    for (CharacterData* p = CurSceneCharactersA.begin(), *e = CurSceneCharactersA.end(); p != e; ++p) {
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(p->kHandle, spref);
        if (spref) {
            if (p->kClipName.QLength() == 0) {
                AnimationSystemUtils::UtilsClipData clipData;
                if (AnimationSystemUtils::GetClipInfoFromEvent(*spref, p->kEvent, clipData)) {
                    BSStaticStringT<260> path;
                    BSStaticStringT<260> filename;
                    FilePathUtilities::SplitPath(clipData.pClip->kAnimName.QString(), path, filename);
                    p->kClipName = BSFixedString(filename.c_str());
                }
            }
            spref->GetTransform(p->kWorldTransform);
            p->kWorldTransform = p->kWorldTransform * p->kOffset;
        }
    }
}
}   // namespace ns_BGSSynchronizedAnimationInstance_UpdateCurrentWorldSpacePosition

// @f4 0x14080e860  shared/animation/BGSSynchronizedAnimationManager.cpp:1438
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_BGSSynchronizedAnimationInstance_UpdateModelSpace {
#define NIPOINT4_SPECIAL_MEMBERS

using namespace DirectX;

class BSTransformDeltaEvent;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// One slot of the global reference handle table.
struct HandleEntry {
    unsigned int uiBits;
    BSHandleRefObject* pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

enum {
    HANDLE_INDEX_MASK = (1u << 21) - 1,
    HANDLE_AGE_MASK = ((1u << 5) - 1) << 21,
    HANDLE_IN_USE = 1u << 26
};

template <class T, class M> class BSPointerHandleManagerInterface {
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject)
    {
        const unsigned int uiHandle = ahHandle.iBits;
        if (uiHandle) {
            const unsigned int uiIndex = uiHandle & HANDLE_INDEX_MASK;
            const unsigned int uiAge = uiHandle & HANDLE_AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & HANDLE_IN_USE) || (rEntry.uiBits & HANDLE_AGE_MASK) != uiAge
                || (static_cast<unsigned int>(aspObject->m_uiRefCount) >> 11) != uiIndex) {
                ahHandle.iBits = 0;
                aspObject = 0;
            }
        } else {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

struct CharacterData {
    NiTransform kUnknown00;
    NiTransform kModelSpace;     // 0x40
    NiTransform kUnknown80;
    NiTransform kUnknownC0;
    void* pUnknown100;
    ObjectRefHandle hRefr;       // 0x108
    char unknown10C[0x37];
    bool bDone;                  // 0x143
};

namespace {
// A transform that starts at scale one.
struct Transform : NiTransform {
    Transform() { m_fScale = 1.0f; }
};

// The elements of the scene's character list.
struct CharacterArray : BSTArrayHeapAllocator, BSTArrayBase {
    CharacterData* begin()
    {
        if (size == 0)
            return 0;
        return static_cast<CharacterData*>(data);
    }
    CharacterData* end()
    {
        if (size == 0)
            return 0;
        return static_cast<CharacterData*>(data) + size;
    }
};
}

extern float real_3dcccccd;         // the shortest sync time that counts
extern const float real_3f800000;   // 1.0f

class BGSSynchronizedAnimationInstance : public BSTEventSink<BSTransformDeltaEvent>, public BSIntrusiveRefCounted {
public:
    void UpdateModelSpace();
    bool GetAnimTransformForCharacter(CharacterData* apCharacter, NiTransform& arTransform, float& arTime) const;
    void RevertActorForSyncAnim(Actor& arActor);

    CharacterArray CurSceneCharactersA;   // 0x10
    char unknown28[0x18];
    BSReadWriteLock CharacterALock;       // 0x40
    CharacterData* pLeadCharacter;        // 0x48
    NiTransform LeadOffsetMS;             // 0x50
    float fSceneLocalTimeOffset;          // 0x90
    float fTotalSyncTime;                 // 0x94
};

inline XMVECTOR Rotate(FXMVECTOR aVector, FXMVECTOR aRow0, FXMVECTOR aRow1, FXMVECTOR aRow2)
{
    XMVECTOR x = XMVectorSplatX(aVector);
    XMVECTOR y = XMVectorSplatY(aVector);
    XMVECTOR z = XMVectorSplatZ(aVector);
    x = _mm_mul_ps(x, aRow0);
    y = _mm_mul_ps(y, aRow1);
    z = _mm_mul_ps(z, aRow2);
    return _mm_add_ps(_mm_add_ps(y, x), z);
}

// Puts the scale into the fourth lane, beside the translation.
inline XMVECTOR SetW(FXMVECTOR aVector, FXMVECTOR aScale)
{
    XMVECTOR result = _mm_shuffle_ps(aVector, aVector, 0x27);
    result = _mm_move_ss(result, aScale);
    return _mm_shuffle_ps(result, result, 0x27);
}

// NiTransform::Invert: the transposed rotation, the negated translation and one over the scale.
inline void InvertTransform(const NiTransform& arSource, NiTransform& arDest)
{
    XMVECTOR row0 = _mm_load_ps(arSource.m_Rotate.m_pEntry[0].m_pt);
    XMVECTOR row1 = _mm_load_ps(arSource.m_Rotate.m_pEntry[1].m_pt);
    XMVECTOR row2 = _mm_load_ps(arSource.m_Rotate.m_pEntry[2].m_pt);
    const XMVECTOR xy01 = _mm_shuffle_ps(row0, row1, _MM_SHUFFLE(1, 0, 1, 0));
    const XMVECTOR zw01 = _mm_shuffle_ps(row0, row1, _MM_SHUFFLE(3, 2, 3, 2));
    const XMVECTOR xy23 = _mm_shuffle_ps(row2, g_XMIdentityR3, _MM_SHUFFLE(1, 0, 1, 0));
    const XMVECTOR translate = _mm_load_ps(&arSource.m_Translate.x);
    const XMVECTOR zw23 = _mm_shuffle_ps(row2, g_XMIdentityR3, _MM_SHUFFLE(3, 2, 3, 2));
    row0 = _mm_shuffle_ps(xy01, xy23, _MM_SHUFFLE(2, 0, 2, 0));
    row1 = _mm_shuffle_ps(xy01, xy23, _MM_SHUFFLE(3, 1, 3, 1));
    row2 = _mm_shuffle_ps(zw01, zw23, _MM_SHUFFLE(2, 0, 2, 0));

    const XMVECTOR scale = XMVectorReciprocal(XMVectorSplatW(translate));
    const XMVECTOR moved = Rotate(XMVectorNegate(translate), row0, row1, row2);
    const XMVECTOR result = SetW(_mm_mul_ps(moved, scale), scale);
    _mm_store_ps(arDest.m_Rotate.m_pEntry[0].m_pt, row0);
    _mm_store_ps(arDest.m_Rotate.m_pEntry[1].m_pt, row1);
    _mm_store_ps(arDest.m_Rotate.m_pEntry[2].m_pt, row2);
    _mm_store_ps(&arDest.m_Translate.x, result);
}

// Places every character of a synchronized animation relative to its lead; characters whose animation is over are reverted.
// src: PC_PDB_2019 0x14080e860
void BGSSynchronizedAnimationInstance::UpdateModelSpace()
{
    if (!pLeadCharacter)
        return;

    NiPointer<TESObjectREFR> spleadRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pLeadCharacter->hRefr, spleadRef);
    if (spleadRef) {
        NiTransform animTransform;
        animTransform.m_fScale = real_3f800000;
        float ftime;
        if (!((GetAnimTransformForCharacter(pLeadCharacter, animTransform, ftime) || fTotalSyncTime <= real_3dcccccd)
            && ftime + 1.0f >= fTotalSyncTime)) {
            Actor* pActor = spleadRef->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spleadRef)) : 0;
            if (pActor)
                RevertActorForSyncAnim(*pActor);
            pLeadCharacter->bDone = true;
            pLeadCharacter = 0;
        } else {
            Transform leadMSInv;
            pLeadCharacter->kModelSpace = pLeadCharacter->kUnknown00 * animTransform;
            const CharacterData* __restrict pLead = pLeadCharacter;
            InvertTransform(pLead->kModelSpace, leadMSInv);

            for (CharacterData* it = CurSceneCharactersA.begin(), *end = CurSceneCharactersA.end(); it != end; ++it) {
                if (it == pLeadCharacter)
                    continue;
                if (!(GetAnimTransformForCharacter(it, animTransform, ftime) || fTotalSyncTime <= real_3dcccccd)) {
                    NiPointer<TESObjectREFR> spRef;
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(it->hRefr, spRef);
                    if (spRef) {
                        Actor* pActor = spRef->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spRef)) : 0;
                        if (pActor)
                            RevertActorForSyncAnim(*pActor);
                    }
                    it->bDone = true;
                }
                it->kModelSpace = leadMSInv * (it->kUnknown00 * animTransform);
            }
        }
    }
}
}   // namespace ns_BGSSynchronizedAnimationInstance_UpdateModelSpace
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")

// @f4 0x14080f830  shared/animation/BGSSynchronizedAnimationManager.cpp:1239
namespace ns_BGSSynchronizedAnimationInstance_SetTransformDeltaSource {

template<class T> class BSTArrayIterator {
public:
    BSTArrayIterator(T* p) : pEntry(p) {}
    BSTArrayIterator(const BSTArrayIterator& other) : pEntry(other.pEntry) {}
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    bool operator!=(const BSTArrayIterator& other) const { return pEntry != other.pEntry; }
    T* operator->() const { return pEntry; }
    T* pEntry;
};
template<unsigned N> class BSTSmallArrayHeapAllocator {
public:
    unsigned uiCapacity;
    union { void* pHeapBuffer; char cLocalBuffer[N]; }; // inline storage for N bytes of elements
};
template<class T, class A = BSTArrayHeapAllocator> class BSTArray : public A, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    void push_back(const T& item) {
        BSTArrayAllocatorFunctor<A> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(item);
    }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

class BSTransformDeltaEvent;

template<int IndexBits, int AgeBits> class BSUntypedPointerHandle { public: unsigned uiHandle; };
class TESObjectREFR;
template<class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};
typedef BSPointerHandle<TESObjectREFR> RefrHandle;

class CFilter { public: uint16_t sCollisionLayer; uint16_t sGroup; };
class hknpCharacterState { public: enum hknpCharacterStateType { kUnknown }; };
class hknpCharacterContext { public: hknpCharacterState::hknpCharacterStateType getState() const; };
class bhkNPCollisionObject { public: CFilter GetCollisionFilterInfo() const; };
class bhkCharacterController : public bhkNPCollisionObject {
public:
    uint64_t uiUnknown08[84]; // layout of the leading members unknown
    hknpCharacterContext context;
    uint64_t uiUnknown2A8[11]; // layout unknown
    uint32_t uiUnknown300;
    uint32_t uiUnknown304;
};
class TESObjectREFR { public: RefrHandle GetHandle(); };
class Actor : public TESObjectREFR { public: bhkCharacterController* GetCharController() const; };

struct CharacterData {
    NiTransform uiUnknown00, uiUnknown40, uiUnknown80, uiUnknownC0; // meaning unknown
    BSFixedString uiUnknown100; // meaning unknown
    RefrHandle hRefr;
    BSTArray<BSTEventSource<BSTransformDeltaEvent>*> Sources;
    BSFixedString uiUnknown128; // meaning unknown
    unsigned uiUnknown130, uiUnknown134, uiCollisionFilterInfo, uiCharacterState, uiUnknown140; // meaning unknown
};
class BGSSynchronizedAnimationInstance : public BSTEventSink<BSTransformDeltaEvent>, public BSIntrusiveRefCounted {
public:
    typedef BSTArray<CharacterData, BSTArrayHeapAllocator> CharacterArray;
    void SetTransformDeltaSource(Actor& arActor, BSTEventSource<BSTransformDeltaEvent>* apSource);
    BSTArray<CharacterData, BSTArrayHeapAllocator> CurSceneCharactersA;
    BSTArray<unsigned, BSTSmallArrayHeapAllocator<8> > AllSceneCharactersA;
    BSReadWriteLock CharacterALock;
};

// src: PC_PDB_2019 0x14080f830
void BGSSynchronizedAnimationInstance::SetTransformDeltaSource(Actor& arActor, BSTEventSource<BSTransformDeltaEvent>* apSource)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(CharacterALock);
    for (CharacterArray::iterator it = CurSceneCharactersA.begin(), end = CurSceneCharactersA.end(); it != end; ++it) {
        if (arActor.GetHandle().uiHandle == it->hRefr.uiHandle) {
            it->Sources.push_back(apSource);
            bhkCharacterController* pController = arActor.GetCharController();
            if (pController) {
                it->uiCollisionFilterInfo = pController->GetCollisionFilterInfo().sGroup;
                it->uiCharacterState = pController->context.getState();
                pController->uiUnknown300 &= 0xF9FFFFFF;
                pController->uiUnknown304 = 6;
            }
            break;
        }
    }
}
}   // namespace ns_BGSSynchronizedAnimationInstance_SetTransformDeltaSource

// @f4 0x1408102b0  shared/animation/BGSSynchronizedAnimationManager.cpp:1264
namespace ns_BGSSynchronizedAnimationInstance_ProcessEvent {
struct NiTransform {
  NiPoint4 rotation[3];
  NiPoint3 translate;
  float scale;
};
class BSTransformDeltaEvent {
public:
  NiTransform delta;
};
enum BSEventNotifyControl { Continue, Stop };
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *);
class ReadGuard {
  BSReadWriteLock *lock;

public:
  ReadGuard(BSReadWriteLock &l) : lock(&l) { BSReadWriteLock_LockForRead(lock); }
  ~ReadGuard() {
    if (lock)
      BSReadWriteLock_UnlockRead(lock);
  }
};
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void release() {
    long remaining = _InterlockedDecrement(&m_uiRefCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR {
public:
  char formData[0x1a];
  unsigned char formType;
  NiRefObject handle;
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - 0x30];
  AIProcess *currentProcess;
};
struct RefPtr {
  TESObjectREFR *ref;
  RefPtr() : ref(0) {}
  ~RefPtr() {
    if (ref)
      ref->handle.release();
  }
};
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(unsigned &, TESObjectREFR *&);
extern void AIProcess_SetAnimationGraphDelta(AIProcess *, const NiPoint3 &, float);
extern float appTimer_fDelta;
template <class T> struct SceneArray : BSTArrayHeapAllocator, BSTArrayBase {
  T *entries() const { return static_cast<T *>(data); }
  T *begin() const {
    if (!size)
      return 0;
    return entries();
  }
  T *end() const {
    if (!size)
      return 0;
    return entries() + size;
  }
  bool Contains(T value) const {
    for (unsigned i = 0; i < size; ++i)
      if (entries()[i] == value)
        return true;
    return false;
  }
};
struct CharacterData {
  NiTransform InitialMarkMS, CurrentOffsetMS, CurrentTransWS, UpdateDelta;
  const char *sEventName;
  unsigned hRefr;
  SceneArray<BSTEventSource<BSTransformDeltaEvent> *> DeltaTransformSourceA;
  char remainingState[40];
};
class BGSSynchronizedAnimationInstance {
public:
  char eventSinkAndRefCount[8];
  SceneArray<CharacterData> CurSceneCharactersA;
  char AllSceneCharactersA[24];
  BSReadWriteLock CharacterALock;
  char timingAndSceneState[104];
  long uiProcessEventsLockCount;

private:
  virtual BSEventNotifyControl
  ProcessEvent(const BSTransformDeltaEvent &,
               BSTEventSource<BSTransformDeltaEvent> *);
};
extern void BGSSynchronizedAnimationInstance_MoveActors(BGSSynchronizedAnimationInstance *);
// src: PC_PDB_2019 0x1408102b0
BSEventNotifyControl BGSSynchronizedAnimationInstance::ProcessEvent(
    const BSTransformDeltaEvent &arEvt,
    BSTEventSource<BSTransformDeltaEvent> *apSource) {
  bool moveActors = false;
  {
    ReadGuard guard(CharacterALock);
    CharacterData *current = CurSceneCharactersA.begin();
    CharacterData *end = CurSceneCharactersA.end();
    for (; current != end; ++current) {
      CharacterData &character = *current;
      if (character.DeltaTransformSourceA.Contains(apSource)) {
        character.UpdateDelta = arEvt.delta;
        if (static_cast<unsigned>(_InterlockedIncrement(
                &uiProcessEventsLockCount)) == CurSceneCharactersA.size)
          moveActors = true;
        TESObjectREFR *resolved = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(character.hRefr, resolved);
        RefPtr owner;
        owner.ref = resolved;
        TESObjectREFR *spref = owner.ref;
        if (spref) {
          Actor *actor =
              spref->formType == 65 ? static_cast<Actor *>(spref) : 0;
          if (actor && actor->currentProcess)
            AIProcess_SetAnimationGraphDelta(actor->currentProcess, arEvt.delta.translate,
                          appTimer_fDelta);
        }
      }
    }
  }
  if (moveActors)
    BGSSynchronizedAnimationInstance_MoveActors(this);
  return Continue;
}
}   // namespace ns_BGSSynchronizedAnimationInstance_ProcessEvent

// @f4 0x140810a10  shared/animation/BGSSynchronizedAnimationManager.cpp:1981
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BGSSynchronizedAnimationManager_HasLineOfSight {
#define HKVOLATILE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

template <class T> class NiPointer;
template <> class NiPointer<TESObjectREFR> {
  public:
    TESObjectREFR *m_pObject;
};

typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant> hknpMaterialId;
class hknpCollisionFilter;
struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
    hknpQueryFilterData()
        : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter *> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
    hknpCollisionQuery() {
        m_filter = 0;
        m_levelOfDetail = 0;
    }
};
class hknpShape : public hkReferencedObject {
  public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits, m_dispatchType;
    hkReal m_convexRadius;
    hkUlong m_userData;
    class hkRefCountedProperties *m_properties;
    hknpShape(float radius) {
        m_convexRadius = radius;
        m_properties = 0;
        m_numShapeKeyBits = 0;
        m_dispatchType = 1;
        m_userData = 0;
    }
};
template <class T> struct hkRelArray {
    hkUint16 m_size, m_offset;
    T *begin() { return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset); }
};
class hknpConvexShape : public hknpShape {
  public:
    __declspec(align(16)) hkRelArray<hkVector4f> m_vertices;
    explicit hknpConvexShape(float radius) : hknpShape(radius) {}
};
class hknpSphereShape : public hknpConvexShape {
  public:
    __forceinline hknpSphereShape(const hkVector4f &center, float radius) : hknpConvexShape(radius) {
        m_vertices.m_offset = static_cast<hkUint16>(reinterpret_cast<char *>(this + 1) -
                                                    reinterpret_cast<char *>(&m_vertices));
        m_vertices.m_size = 4;
        m_flags = 0x111;
        hkVector4f *v = m_vertices.begin();
        v[0] = center;
        v[1] = center;
        v[2] = center;
        v[3] = center;
        v[0](3) = 0.5f;
        v[1](3) = 0.5f;
        v[2](3) = 0.5f;
        v[3](3) = 0.5f;
    }
};

class hknpCollisionFilter : public hkReferencedObject {
  public:
    unsigned char m_type;
    explicit hknpCollisionFilter(unsigned char type) : m_type(type) {}
};
class CFilter {
  public:
    unsigned uiFilter;
    explicit CFilter(unsigned filter) : uiFilter(filter) {}
};
class hknpBSCustomCollisionFilter : public hknpCollisionFilter {
  public:
    hkUlong CollideAgainstLayers;
    CFilter CustomFilter;
    bool IgnoreNoCollisionFlag;

    explicit hknpBSCustomCollisionFilter(unsigned filter)
        : hknpCollisionFilter(4), CollideAgainstLayers(0x38066a1e), CustomFilter(filter),
          IgnoreNoCollisionFlag(false) {}
};
struct hknpShapeCastQuery : hknpCollisionQuery {
    hkPadSpu<const hknpShape *> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy, m_startTolerance, m_hitTolerance;
    hkPadSpu<const class hknpBody *> m_body;
    __forceinline hknpShapeCastQuery(const hknpShape *shape, const hkVector4f &start, const hkVector4f &end)
        : m_shape(shape), m_accuracy(0.001f), m_body(0) {
        m_startTolerance = 0;
        m_hitTolerance = 0;
        hkVector4f delta, dir, inv;
        delta.setSub(end, start);
        dir.setXYZ_W(delta, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        dir.zeroIfTrue(dir.equalZero());
        inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
        inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
        m_ray.m_direction = dir;
        m_ray.m_invDirection = inv;
        m_ray.m_origin = start;
    }
};
class hknpBodyId {
  public:
    unsigned m_serialAndIndex;
    hknpBodyId() : m_serialAndIndex(0x7fffffffu) {}
};
struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned> m_shapeKey;
        hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
        hkPadSpu<unsigned __int64> m_shapeUserData;
        void reset() {
            m_bodyId = hknpBodyId();
            m_shapeKey = ~0u;
            m_shapeMaterialId = hknpMaterialId::invalid();
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned m_queryType;
    hkPadSpu<unsigned> m_hitResult;
    hknpCollisionResult() { reset(); }
    void reset() {
        m_queryType = 0;
        m_hitResult = 0;
        m_fraction = 3.40282e38f;
        m_position.setZero();
        m_normal.setZero();
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
  public:
    hknpCollisionQueryCollector()
        : m_hints(0), m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}
    virtual void reset();
    virtual void addHit(const hknpCollisionResult &hit);
    virtual bool hasHit() const;
    virtual unsigned getNumHits() const;
    virtual const hknpCollisionResult *getHits() const;
    unsigned m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpClosestHitCollector : public hknpCollisionQueryCollector {
  public:
    hknpClosestHitCollector() : m_hasHit(false) {}
    hknpCollisionResult m_hit;
    hkBool m_hasHit;
};
class hknpAnyHitCollector : public hknpClosestHitCollector {
  public:
    hknpAnyHitCollector() { m_hints |= 1; }
};

class hknpBSWorld;
extern void hknpBSWorld_markForRead(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *);
class hknpWorld : public hkReferencedObject {
  public:
    void castShape(const hknpShapeCastQuery &query, const hkRotationf &queryShapeOrientation,
                   hknpCollisionQueryCollector *collector,
                   hknpCollisionQueryCollector *startCollector) const;
};
class hknpBSWorld : public hknpWorld {};
class bhkWorld {
  public:
    char worldState[96];
    hkRefPtr<hknpBSWorld> spWorldNP;
};

extern float fBS2HkScaleSC_BGSSynchronizedAnimationManager;
extern unsigned hknpBSCustomCollisionFilter_QueryFilterValueSC;
extern __declspec(thread) unsigned etMemContextS;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
struct QueryScope {
    unsigned saved;
    QueryScope() : saved(etMemContextS) { etMemContextS = 0x33; }
    ~QueryScope() { etMemContextS = saved; }
};
class bhkWorldReadGuard {
    hknpBSWorld *world;
    int mode;

  public:
    explicit bhkWorldReadGuard(bhkWorld *w) : mode(0) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            world = w->spWorldNP.val();
            if (world)
                hknpBSWorld_markForRead(world);
        } else {
            world = 0;
            mode = 2;
        }
    }
    ~bhkWorldReadGuard() {
        if (world) {
            if (mode == 0)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};

extern bhkWorld *TESObjectCELL_GetbhkWorld(const TESObjectCELL *self); // TESObjectCELL::GetbhkWorld

class BGSSynchronizedAnimationManager {
  public:
    bool HasLineOfSight(const NiPointer<TESObjectREFR> &arRef, const NiPointer<TESObjectREFR> &arTargetRef);
};

static __forceinline Actor *AsActor(TESObjectREFR *ref) {
    return ref->cFormType == 0x41 ? static_cast<Actor *>(ref) : 0;
}

// src: PC_PDB_2019 0x140810a10
bool BGSSynchronizedAnimationManager::HasLineOfSight(const NiPointer<TESObjectREFR> &arRef,
                                                     const NiPointer<TESObjectREFR> &arTargetRef) {
    Actor *actor = AsActor(arRef.m_pObject);
    Actor *target = AsActor(arTargetRef.m_pObject);
    bool clear = false;
    if (actor && target) {
        __declspec(align(16)) char shapeBuffer[256];
        hknpSphereShape *sphere =
            new (shapeBuffer) hknpSphereShape(hkVector4f::getZero(), 30.0f * fBS2HkScaleSC_BGSSynchronizedAnimationManager);
        sphere->setMemorySizeAndFlags(0);

        NiPoint3 from = actor->data.Location;
        NiPoint3 to = target->data.Location;
        from.z += actor->GetEyeLevel();
        to.z += target->GetEyeLevel();
        const float scale = fBS2HkScaleSC_BGSSynchronizedAnimationManager;
        hkVector4f fromHk, toHk;
        fromHk(0) = from.x * scale;
        fromHk(1) = from.y * scale;
        fromHk(2) = from.z * scale;
        fromHk(3) = 0.0f;
        toHk(0) = to.x * scale;
        toHk(1) = to.y * scale;
        toHk(2) = to.z * scale;
        toHk(3) = 0.0f;

        hknpShapeCastQuery shapeCastQuery(sphere, fromHk, toHk);
        shapeCastQuery.m_filterData.m_collisionFilterInfo = 0x60000;
        TESObjectCELL *cell = target->pParentCell;
        if (cell) {
            bhkWorld *world = TESObjectCELL_GetbhkWorld(cell);
            if (world) {
                hknpBSCustomCollisionFilter customFilter(
                    shapeCastQuery.m_filterData.m_collisionFilterInfo.val());
                shapeCastQuery.m_filterData.m_collisionFilterInfo = hknpBSCustomCollisionFilter_QueryFilterValueSC;
                shapeCastQuery.m_filter = &customFilter;
                hknpAnyHitCollector col;
                QueryScope scope;
                bhkWorldReadGuard read(world);
                hkRotationf rot;
                rot.setIdentity();
                world->spWorldNP->castShape(shapeCastQuery, rot, &col, 0);
                hknpCollisionQueryCollector &collector = col;
                clear = collector.hasHit() != true;
            }
        }
    }
    return clear;
}
}   // namespace ns_BGSSynchronizedAnimationManager_HasLineOfSight
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140811010  shared/animation/BGSSynchronizedAnimationManager.cpp:2046
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BGSSynchronizedAnimationManager_EvaluateAction {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// A handle copy travels by address at each of the scene calls.
class ObjectRefHandle
    : public BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> {
public:
  ObjectRefHandle(unsigned bits) { iBits = bits; }
  ObjectRefHandle(const ObjectRefHandle &rhs) { iBits = rhs.iBits; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
template <class T> class NiPointer {
public:
  T *m_pObject;
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *value) {
    if (m_pObject != value) {
      T *old = m_pObject;
      if (value)
        value->IncRefCount();
      m_pObject = value;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
typedef NiPointer<TESObjectREFR> RefPointer;
struct HandleEntry {
  unsigned state;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Handle &aHandle, RefPointer &spSmartPointerOut) {
  unsigned value = aHandle.iBits;
  if (value) {
    unsigned index = value & 0x1fffff;
    unsigned age = value & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.spPointer.m_pObject);
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class ActionQueue;
class BGSAnimationSequencer;
class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float fData;
      unsigned uiData;
    };
    Data(float value) : fData(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data);

public:
  virtual ~ActionInput();
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
  NiPointer<TESObjectREFR> spRef;
  NiPointer<TESObjectREFR> spTargetRef;
  BGSAction *pAction;
  ACTIONPRIORITY ePriority;
  Data ActionData;
};
class TESIdleForm;
class ActionOutput {
public:
  BSFixedString AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ~ActionOutput() {}
  ActionOutput()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data)
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
  virtual BGSActionData *CreateCopy() const;
  ~TESActionData() {}
  virtual bool DoIt();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data)
      : BGSActionData(priority, source, action, target, data) {}
};
extern unsigned BSUntypedPointerHandle_21_5_hNull;
// CreateHandle writes its return value through a hidden pointer.
extern ObjectRefHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR *);
static inline ObjectRefHandle GetHandle(TESObjectREFR *ref) {
  if (ref && !(ref->m_uiRefCount & 0x3ff))
    return ObjectRefHandle(BSUntypedPointerHandle_21_5_hNull);
  return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ref);
}
struct CharacterData {
  char animationData[0x108];
  Handle hRefr;
  char animationState[0x142 - 0x10c];
  bool bAddedToScene, bRemovedEarly, bFlaggedForEarlyRemoval;
  char flags[0x150 - 0x145];
};
struct CharacterArray
    : BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator,
      BSTArrayBase {
  BSTArrayIterator<CharacterData> begin() const {
    CharacterData *first = !size ? 0 : static_cast<CharacterData *>(pBuffer);
    return BSTArrayIterator<CharacterData>(first);
  }
  BSTArrayIterator<CharacterData> end() const {
    CharacterData *last =
        !size ? 0 : static_cast<CharacterData *>(pBuffer) + size;
    return BSTArrayIterator<CharacterData>(last);
  }
};

class BGSSynchronizedAnimationInstance
    : public BSTEventSink<BSTransformDeltaEvent>,
      public BSIntrusiveRefCounted {
public:
  BGSSynchronizedAnimationInstance(unsigned);
  virtual ~BGSSynchronizedAnimationInstance();
  CharacterArray CurSceneCharactersA;
  char AllSceneCharactersA[24];
  BSReadWriteLock CharacterALock;
  char sceneState[0xa0 - 0x48];
  void RevertActorForSyncAnim(Actor &);
  unsigned uiCurrentNumCharactersInScene;
  char sceneTiming[0xc0 - 0xa4];
  void IncRef() {
    _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount));
  }
  unsigned ReleaseRef() {
    return _InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount));
  }
  bool AddCharactersToScene();
  void RemoveCharacter() {
    if (uiCurrentNumCharactersInScene)
      --uiCurrentNumCharactersInScene;
  }
};
typedef BGSSynchronizedAnimationInstance Scene;
// AddCharacter and SwitchPlayerPerspective take the scene first and a handle
// copy by address.
extern bool BGSSynchronizedAnimationInstance_AddCharacter(Scene *, ObjectRefHandle, const BSFixedString &);
extern void BGSSynchronizedAnimationInstance_SwitchPlayerPerspective(Scene *, ObjectRefHandle);
struct ScenePtr {
  Scene *ptr;
  ScenePtr() : ptr(0) {}
  ScenePtr(const ScenePtr &rhs) : ptr(rhs.ptr) {
    if (rhs.ptr)
      rhs.ptr->IncRef();
  }
  void operator=(Scene *scene) {
    Scene *old = ptr;
    if (scene != old) {
      if (scene)
        scene->IncRef();
      ptr = scene;
      if (old && !old->ReleaseRef())
        delete old;
    }
  }
  ~ScenePtr() {
    if (ptr && !ptr->ReleaseRef())
      delete ptr;
  }
};
template <class T> struct SceneArray : BSTArrayHeapAllocator, BSTArrayBase {
  BSTArrayIterator<T> begin() const {
    T *first = !size ? 0 : static_cast<T *>(data);
    return BSTArrayIterator<T>(first);
  }
  BSTArrayIterator<T> end() const {
    T *last = !size ? 0 : static_cast<T *>(data) + size;
    return BSTArrayIterator<T>(last);
  }
};
class BGSSynchronizedAnimationManager {
public:
  char managerBases[24];
  SceneArray<ScenePtr> CurrentSynchAnimA;
  BSReadWriteLock SynchAnimALock;
  long AtomicSyncLock;
  bool EvaluateAction(BGSActionData &, bool &);
};
extern BGSSynchronizedAnimationManager *BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
// HasLineOfSight takes the manager first, followed by both reference pointers.
extern bool BGSSynchronizedAnimationManager_HasLineOfSight(BGSSynchronizedAnimationManager *,
                          const NiPointer<TESObjectREFR> &,
                          const NiPointer<TESObjectREFR> &);
struct WriteGuard {
  BSReadWriteLock *pLock;
  WriteGuard(BSReadWriteLock &lock) : pLock(&lock) { pLock->LockForWrite(); }
  ~WriteGuard() {
    if (pLock)
      pLock->UnlockWrite();
  }
};
// The manager is the receiver and the second argument holds the scene pointer.
// @f4-second-body 0x140810900
void BGSSynchronizedAnimationManager_CreateSynchronizedAnimationInstance(BGSSynchronizedAnimationManager *manager,
                   ScenePtr &arspAnimationInstance,
                   unsigned auiNumCharactersInScene) {
  WriteGuard guard(manager->SynchAnimALock);
  arspAnimationInstance =
      new (MemoryManager::Instance().Allocate(sizeof(Scene), 0, false))
          Scene(auiNumCharactersInScene);
  SceneArray<ScenePtr> &scenes = manager->CurrentSynchAnimA;
  BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&scenes);
  unsigned index =
      scenes.AddUninitialized(allocator, scenes.capacity, sizeof(ScenePtr));
  if (index != ~0u)
    new (static_cast<ScenePtr *>(scenes.data) + index)
        ScenePtr(arspAnimationInstance);
}
struct ReadGuard {
  BSReadWriteLock *pLock;
  ReadGuard(BSReadWriteLock &lock) : pLock(&lock) { pLock->LockForRead(); }
  ~ReadGuard() {
    if (pLock)
      pLock->UnlockRead();
  }
};
// The scene is the receiver and the copied handle is passed by address.
// @f4-second-body 0x14080ce90
bool BGSSynchronizedAnimationInstance_ContainsCharacterRefr(Scene *scene, ObjectRefHandle ahRefr,
                   bool abRemoveFromScene) {
  bool found = false;
  Actor *actor = 0;
  {
    ReadGuard guard(scene->CharacterALock);
    for (CharacterData &character : scene->CurSceneCharactersA) {
      found = character.bAddedToScene && character.hRefr == ahRefr;
      if (found) {

        if (abRemoveFromScene) {
          RefPointer sprefr;
          BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(character.hRefr, sprefr);
          if (sprefr && sprefr->cFormType == 0x41)
            actor = static_cast<Actor *>(sprefr.m_pObject);
          character.bRemovedEarly = true;
          character.bFlaggedForEarlyRemoval = true;
        }
        break;
      }
    }
  }
  if (actor) {
    WriteGuard guard(scene->CharacterALock);
    scene->RevertActorForSyncAnim(*actor);
  }
  return found;
}
static inline bool IsSynchronized(const Actor *actor) {
  return actor->bInSyncAnim != 0;
}
// src: PC_PDB_2019 0x140811010
bool BGSSynchronizedAnimationManager::EvaluateAction(BGSActionData &arData,
                                                     bool &arStartedSyncSync) {
  bool result = true;
  const NiPointer<TESObjectREFR> &sourceRef = arData.spRef;
  ObjectRefHandle href(GetHandle(sourceRef).iBits);
  ObjectRefHandle htargetRef(GetHandle(arData.spTargetRef).iBits);
  arStartedSyncSync = false;
  const BSFixedString &targetEvent = arData.TargetAnimEvent;
  if (targetEvent.QLength()) {
    Actor *actor = sourceRef->cFormType == 0x41
                       ? static_cast<Actor *>(sourceRef.m_pObject)
                       : 0;
    Actor *target = arData.spTargetRef->cFormType == 0x41
                        ? static_cast<Actor *>(arData.spTargetRef.m_pObject)
                        : 0;
    if (_InterlockedIncrement(&AtomicSyncLock) == 1 && actor && target &&
        !IsSynchronized(actor) && !IsSynchronized(target) &&
        BGSSynchronizedAnimationManager_HasLineOfSight(this, arData.spRef, arData.spTargetRef)) {
      actor->bInSyncAnim = true;
      target->bInSyncAnim = true;
      ScenePtr spsynchScene;
      BGSSynchronizedAnimationManager_CreateSynchronizedAnimationInstance(BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager, spsynchScene, 2);
      BGSSynchronizedAnimationInstance *instance = spsynchScene.ptr;

      bool addedSource = BGSSynchronizedAnimationInstance_AddCharacter(instance, href, arData.AnimEvent);
      bool addedTarget = BGSSynchronizedAnimationInstance_AddCharacter(instance, htargetRef, targetEvent);
      if (addedTarget && addedSource) {
        result = instance->AddCharactersToScene();
        if (result) {
          TESActionData targetAction(arData.ePriority, arData.spTargetRef,
                                     arData.pAction, sourceRef, 0.0f);
          targetAction.AnimEvent = targetEvent;
          targetAction.TargetAnimEvent = arData.AnimEvent;
          if (!targetAction.DoIt())
            BGSSynchronizedAnimationInstance_SwitchPlayerPerspective(instance, htargetRef);
        }
        arStartedSyncSync = true;
      } else
        result = false;
      if (!result) {
        if (addedSource)
          instance->RemoveCharacter();
        if (addedTarget)
          instance->RemoveCharacter();
        arStartedSyncSync = false;
        result = false;
        actor->bInSyncAnim = false;
        target->bInSyncAnim = false;
      }
    }
    _InterlockedDecrement(&AtomicSyncLock);
    if (!arStartedSyncSync) {
      bool found = false;
      for (ScenePtr &scene : CurrentSynchAnimA) {
        found = BGSSynchronizedAnimationInstance_ContainsCharacterRefr(scene.ptr, href, false) &&
                BGSSynchronizedAnimationInstance_ContainsCharacterRefr(scene.ptr, htargetRef, false);
        if (found)
          break;
      }
      result = found;
    }
  }
  return result;
}
}   // namespace ns_BGSSynchronizedAnimationManager_EvaluateAction
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x140811490  shared/animation/BGSSynchronizedAnimationManager.cpp:2151
namespace ns_BGSSynchronizedAnimationManager_ProcessesScenes {

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* l) throw() : lock(l) { lock->LockForWrite(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

class BGSSynchronizedAnimationInstance
{
public:
    virtual ~BGSSynchronizedAnimationInstance();
    volatile long refCount;     // 0x08
};

struct Predicate
{
    Predicate() throw() {}
};

void BSTArray_ConditionalRemove_BGSSynchronizedAnimationInstance(void* apArray, const Predicate& apPredicate, int aiFlags);

extern BSTArrayHeapAllocator DeferredSceneRemovalA;
extern uint32_t DeferredSceneRemovalA_iSize;

struct BGSSynchronizedAnimationManager
{
    void ProcessesScenes();

    char pad00[0x18];
    char CurrentSynchAnimA[0x18];       // 0x18
    BSReadWriteLock SynchAnimALock;     // 0x30
};

// src: PC_PDB_2019 0x140811490
void BGSSynchronizedAnimationManager::ProcessesScenes()
{
    BSAutoWriteLock guard(&SynchAnimALock);
    BSTArray_ConditionalRemove_BGSSynchronizedAnimationInstance(CurrentSynchAnimA, Predicate(), 0);
    BGSSynchronizedAnimationInstance** it = (BGSSynchronizedAnimationInstance**)DeferredSceneRemovalA.data;
    if (it)
    {
        if (DeferredSceneRemovalA_iSize)
        {
            uint64_t n = DeferredSceneRemovalA_iSize;
            do
            {
                BGSSynchronizedAnimationInstance* p = *it;
                if (p && _InterlockedDecrement(&p->refCount) == 0)
                    delete p;
                ++it;
                --n;
            } while (n);
        }
        DeferredSceneRemovalA.Deallocate();
        DeferredSceneRemovalA_iSize = 0;
    }
}
}   // namespace ns_BGSSynchronizedAnimationManager_ProcessesScenes

// @f4 0x140811690  shared/animation/BGSSynchronizedAnimationManager.cpp:2351
namespace ns_BGSSynchronizedAnimationManager_FindSceneCharacters {


template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}

	uint32_t iHandle;
};


template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class BGSSynchronizedAnimationInstance;

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	T* operator->() const { return pObject; }

	T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class iterator {
	public:
		iterator(T* ap) : p(ap) {}
		T& operator*() const { return *p; }
		T* operator->() const { return p; }
		iterator& operator++() { ++p; return *this; }
		bool operator!=(const iterator& o) const { return p != o.p; }
		T* p;
	};
	class const_iterator {
	public:
		const_iterator(const T* ap) : p(ap) {}
		const T& operator*() const { return *p; }
		const T* operator->() const { return p; }
		const_iterator& operator++() { ++p; return *this; }
		bool operator!=(const const_iterator& o) const { return p != o.p; }
		const T* p;
	};

	uint32_t QSize() const { return size; }
	bool IsEmpty() const { return size == 0; }
	iterator begin() { return iterator(IsEmpty() ? 0 : this->data); }
	iterator end() { return iterator(IsEmpty() ? 0 : this->data + QSize()); }
	const_iterator begin() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data); }
	const_iterator end() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data + QSize()); }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class BGSSynchronizedAnimationInstance
{
public:
	bool ContainsCharacterRefr(BSPointerHandle<TESObjectREFR> ahRef, bool abCheck);
	void GetCharacters(BSScrapArray<BSPointerHandle<TESObjectREFR> >& arCharacters) const;
};

struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;

class BGSSynchronizedAnimationManager :
	public BSTEventSink<AnimationDataSetupEvent>,
	public BSTEventSink<AnimationDataCleanupEvent>,
	public BSTSingletonSDM<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer>
{
public:
	bool FindSceneCharacters(BSPointerHandle<TESObjectREFR> ahRef, BSScrapArray<BSPointerHandle<TESObjectREFR> >& arCharacters) const;

	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> > CurrentSynchAnimA;  // 0x18
	mutable BSReadWriteLock SynchAnimALock;                                                 // 0x30
	int AtomicSyncLock;                                                             // 0x38
	BSSpinLock InternalsLock;                                                       // 0x3C
};

// src: PC_PDB_2019 0x140811690
bool BGSSynchronizedAnimationManager::FindSceneCharacters(BSPointerHandle<TESObjectREFR> ahRef, BSScrapArray<BSPointerHandle<TESObjectREFR> >& arCharacterArray) const
{
	bool bFound = false;
	BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLocker(SynchAnimALock);
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::const_iterator pIter = CurrentSynchAnimA.begin();
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::const_iterator pEnd = CurrentSynchAnimA.end();
	for (; pIter != pEnd; ++pIter) {
		if ((*pIter)->ContainsCharacterRefr(ahRef, false)) {
			(*pIter)->GetCharacters(arCharacterArray);
			bFound = true;
			break;
		}
	}
	return bFound;
}
}   // namespace ns_BGSSynchronizedAnimationManager_FindSceneCharacters

// @f4 0x140811750  shared/animation/BGSSynchronizedAnimationManager.cpp:2373
namespace ns_BGSSynchronizedAnimationManager_PrintDebugText {


template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle() {}
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
	bool operator==(const BSUntypedPointerHandle& arOther) const { return iHandle == arOther.iHandle; }
	bool operator!=(const BSUntypedPointerHandle& arOther) const { return iHandle != arOther.iHandle; }

	uint32_t iHandle;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;   // the invalid handle


template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle() : H(BSUntypedPointerHandle_21_5_hNull) {}
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class BGSSynchronizedAnimationInstance;

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	T* operator->() const { return pObject; }
	operator T*() const { return pObject; }

	T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class iterator {
	public:
		iterator(T* ap) : p(ap) {}
		T& operator*() const { return *p; }
		T* operator->() const { return p; }
		iterator& operator++() { ++p; return *this; }
		bool operator!=(const iterator& o) const { return p != o.p; }
		T* p;
	};
	class const_iterator {
	public:
		const_iterator(const T* ap) : p(ap) {}
		const T& operator*() const { return *p; }
		const T* operator->() const { return p; }
		const_iterator& operator++() { ++p; return *this; }
		bool operator!=(const const_iterator& o) const { return p != o.p; }
		const T* p;
	};

	uint32_t QSize() const { return size; }
	bool IsEmpty() const { return size == 0; }
	iterator begin() { return iterator(IsEmpty() ? 0 : this->data); }
	iterator end() { return iterator(IsEmpty() ? 0 : this->data + QSize()); }
	const_iterator begin() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data); }
	const_iterator end() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data + QSize()); }
};

// src: PC_PDB_2019 (class IDebugText, 8 bytes: vtable only). Only the slot used here (+0x30) is known;
// the other slots are stand-ins.
class IDebugText
{
public:
	virtual ~IDebugText();
	virtual void Reset();
	virtual void SkipLine();
	virtual void Unk_18();
	virtual void Unk_20();
	virtual void VAPrintX();
	virtual void PrintLine(int aiIndent, int aiLines, const char* apFormat, ...);   // 30 (printf-style)
};

class BGSSynchronizedAnimationInstance
{
public:
	bool ContainsCharacterRefr(BSPointerHandle<TESObjectREFR> ahRef, bool abCheck);
	void PrintDebugText(IDebugText& arText) const;
};


struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;

class BGSSynchronizedAnimationManager :
	public BSTEventSink<AnimationDataSetupEvent>,
	public BSTEventSink<AnimationDataCleanupEvent>,
	public BSTSingletonSDM<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer>
{
public:
	bool IsReferenceInSynchronizedScene(BSPointerHandle<TESObjectREFR> ahRef) const;
	void PrintDebugText(IDebugText& arText, BSPointerHandle<TESObjectREFR> ahRef) const;

	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> > CurrentSynchAnimA;  // 0x18
	mutable BSReadWriteLock SynchAnimALock;                                                 // 0x30
	int AtomicSyncLock;                                                             // 0x38
	BSSpinLock InternalsLock;                                                       // 0x3C
};

// src: PC_PDB_2019 0x140811750
void BGSSynchronizedAnimationManager::PrintDebugText(IDebugText& arText, BSPointerHandle<TESObjectREFR> ahRef) const
{
	BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLocker(SynchAnimALock);
	if (!CurrentSynchAnimA.IsEmpty() && (ahRef == BSUntypedPointerHandle_21_5_hNull || IsReferenceInSynchronizedScene(ahRef))) {
		BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::const_iterator pIter = CurrentSynchAnimA.begin();
		BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::const_iterator pEnd = CurrentSynchAnimA.end();
		for (; pIter != pEnd; ++pIter) {
			if (ahRef == BSUntypedPointerHandle_21_5_hNull || (*pIter)->ContainsCharacterRefr(ahRef, false)) {
				(*pIter)->PrintDebugText(arText);
				arText.PrintLine(0, 1, "");
			}
		}
	} else {
		arText.PrintLine(0, 1, "No Synchronized Animations currently active!");
	}
}
}   // namespace ns_BGSSynchronizedAnimationManager_PrintDebugText

// @f4 0x140811920  shared/animation/BGSSynchronizedAnimationManager.cpp:2307
namespace ns_BGSSynchronizedAnimationManager_PlayerSwitchedBehaviorGraphs {


template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}

	uint32_t iHandle;
};

class TESObjectREFR;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class TESObjectREFR
{
public:
	BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR
{
};

class BGSSynchronizedAnimationInstance
{
public:
	bool ContainsCharacterRefr(BSPointerHandle<TESObjectREFR> ahRef, bool abCheck);
	bool PlayerSwitchedBehaviorGraphs(Actor& arPlayer);
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	T* operator->() const { return pObject; }

	T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class iterator {
	public:
		iterator(T* ap) : p(ap) {}
		T& operator*() const { return *p; }
		T* operator->() const { return p; }
		iterator& operator++() { ++p; return *this; }
		bool operator!=(const iterator& o) const { return p != o.p; }
		T* p;
	};

	uint32_t QSize() const { return size; }
	bool IsEmpty() const { return size == 0; }
	iterator begin() { return iterator(IsEmpty() ? 0 : (T*)this->data); }
	iterator end() { return iterator(IsEmpty() ? 0 : (T*)this->data + QSize()); }
};

struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;

class BGSSynchronizedAnimationManager :
	public BSTEventSink<AnimationDataSetupEvent>,
	public BSTEventSink<AnimationDataCleanupEvent>,
	public BSTSingletonSDM<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer>
{
public:
	bool PlayerSwitchedBehaviorGraphs(Actor& arPlayer);

	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> > CurrentSynchAnimA;  // 0x18
	mutable BSReadWriteLock SynchAnimALock;                                                // 0x30
	int AtomicSyncLock;                                                             // 0x38
	BSSpinLock InternalsLock;                                                       // 0x3C
};

// src: PC_PDB_2019 0x140811920
bool BGSSynchronizedAnimationManager::PlayerSwitchedBehaviorGraphs(Actor& arPlayer)
{
	bool bResult = false;
	BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLocker(SynchAnimALock);
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::iterator pIter = CurrentSynchAnimA.begin();
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::iterator pEnd = CurrentSynchAnimA.end();
	for (; pIter != pEnd; ++pIter) {
		if ((*pIter)->ContainsCharacterRefr(arPlayer.GetHandle(), false)) {
			bResult = (*pIter)->PlayerSwitchedBehaviorGraphs(arPlayer);
			break;
		}
	}
	return bResult;
}
}   // namespace ns_BGSSynchronizedAnimationManager_PlayerSwitchedBehaviorGraphs

// @f4 0x1408119e0  shared/animation/BGSSynchronizedAnimationManager.cpp:2324
namespace ns_BGSSynchronizedAnimationManager_FlagActorForEarlyExit {


template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}

	bool operator==(const BSUntypedPointerHandle& arOther) const { return iHandle == arOther.iHandle; }

	uint32_t iHandle;
};

class TESObjectREFR;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class TESObjectREFR
{
public:
	BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR
{
};


struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	T* operator->() const { return pObject; }

	T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class iterator {
	public:
		iterator(T* ap) : p(ap) {}
		T& operator*() const { return *p; }
		T* operator->() const { return p; }
		iterator& operator++() { ++p; return *this; }
		bool operator!=(const iterator& o) const { return p != o.p; }
		T* p;
	};

	uint32_t QSize() const { return size; }
	bool IsEmpty() const { return size == 0; }
	iterator begin() { return iterator(IsEmpty() ? 0 : (T*)this->data); }
	iterator end() { return iterator(IsEmpty() ? 0 : (T*)this->data + QSize()); }
};

// One synchronized character of an instance (0x150 bytes): only its reference handle and early-exit flag are known.
struct SyncAnimCharacter
{
	char pad000[0x108];
	BSPointerHandle<TESObjectREFR> hRef;   // 0x108
	char pad10C[0x38];
	bool bEarlyExit;                        // 0x144 (name guessed)
	char pad145[0xB];
};

class BGSSynchronizedAnimationInstance
{
public:
	bool ContainsCharacterRefr(BSPointerHandle<TESObjectREFR> ahRef, bool abCheck);

	char pad00[0x10];
	BSTArray<SyncAnimCharacter> CharactersA;   // 0x10
};

struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;

class BGSSynchronizedAnimationManager :
	public BSTEventSink<AnimationDataSetupEvent>,
	public BSTEventSink<AnimationDataCleanupEvent>,
	public BSTSingletonSDM<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer>
{
public:
	void FlagActorForEarlyExit(Actor& arActor);

	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> > CurrentSynchAnimA;  // 0x18
	mutable BSReadWriteLock SynchAnimALock;                                                // 0x30
	int AtomicSyncLock;                                                             // 0x38
	BSSpinLock InternalsLock;                                                       // 0x3C
};

// src: PC_PDB_2019 0x1408119e0
void BGSSynchronizedAnimationManager::FlagActorForEarlyExit(Actor& arActor)
{
	BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLocker(SynchAnimALock);
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::iterator pIter = CurrentSynchAnimA.begin();
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::iterator pEnd = CurrentSynchAnimA.end();
	for (; pIter != pEnd; ++pIter) {
		if ((*pIter)->ContainsCharacterRefr(arActor.GetHandle(), false)) {
			BSTArray<SyncAnimCharacter>& rCharacters = (*pIter)->CharactersA;
			BSTArray<SyncAnimCharacter>::iterator pCharIter = rCharacters.begin();
			BSTArray<SyncAnimCharacter>::iterator pCharEnd = rCharacters.end();
			for (; pCharIter != pCharEnd; ++pCharIter) {
				if (arActor.GetHandle() == pCharIter->hRef) {
					pCharIter->bEarlyExit = true;
					break;
				}
			}
		}
	}
}
}   // namespace ns_BGSSynchronizedAnimationManager_FlagActorForEarlyExit

// @f4 0x140811bc0  shared/animation/BGSSynchronizedAnimationManager.cpp:2432
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSSynchronizedAnimationManager_RemoveScenesContainingReference {
#define BSTARRAY_SPECIAL_MEMBERS


namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1
    };
}



template <uint32_t uiBits, uint32_t uiAgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    uint32_t uiHandle;
};






struct BSHandleEntry
{
    uint32_t uiInfo;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class HandleManagerT = HandleManager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arOut)
    {
        uint32_t uiHandle = arHandle.uiHandle;
        if (uiHandle != 0)
        {
            uint32_t uiIndex = uiHandle & 0x1FFFFFu;
            uint32_t uiAge = uiHandle & 0x3E00000u;
            BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arOut = static_cast<T*>(rEntry.pObject);
            uint32_t uiInfo = rEntry.uiInfo;
            if ((uiInfo & 0x4000000u) == 0 || (uiInfo & 0x3E00000u) != uiAge ||
                (arOut->m_uiRefCount >> 11) != uiIndex)
            {
                arHandle.uiHandle = 0;
                arOut = 0;
            }
        }
        else
        {
            arOut = 0;
        }
        return arOut != 0;
    }
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObj)
    {
        if (apObj)
        {
            _InterlockedIncrement(reinterpret_cast<long*>(&apObj->uiRefCount));
        }
    }
};

template <class T, class RefCountT = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        RefCountT::Acquire(arOther.pObject);
    }

    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(T* apCur = 0) : pCur(apCur) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& arOther) : pCur(arOther.pCur) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCur != arOther.pCur; }

    T* pCur;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCur = 0) : BSTArrayConstIterator<T>(apCur) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : BSTArrayConstIterator<T>(arOther) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return *this->pCur; }
    T* operator->() const { return this->pCur; }
    BSTArrayIterator& operator++() { ++this->pCur; return *this; }
};

template <class T, class AllocatorT = BSTArrayHeapAllocator>
class BSTArray : public AllocatorT, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin()
    {
        if (this->size == 0)
        {
            return BSTArrayIterator<T>(0);
        }
        return BSTArrayIterator<T>(static_cast<T*>(this->data));
    }

    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size);
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aIt)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIt.pCur - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        if (this->size == 0)
        {
            return BSTArrayIterator<T>(0);
        }
        return BSTArrayIterator<T>(static_cast<T*>(this->data) + uiIndex);
    }

    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aIt)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIt.pCur - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        if (this->size == 0)
        {
            return BSTArrayIterator<T>(0);
        }
        return BSTArrayIterator<T>(static_cast<T*>(this->data) + uiIndex);
    }

    template <class Predicate>
    void ConditionalRemove(const Predicate& arPredicate, bool abFast = false)
    {
        BSContainer::ForEachResult eContinue = BSContainer::kContinue;
        BSTArrayIterator<T> it = begin();
        while (it != end() && eContinue == BSContainer::kContinue)
        {
            bool bRemove = false;
            eContinue = arPredicate(*it, bRemove);
            if (bRemove)
            {
                if (abFast)
                {
                    it = RemoveFast(it);
                }
                else
                {
                    it = RemoveAt(it);
                }
            }
            else
            {
                ++it;
            }
        }
    }

    uint32_t AddUninitializedItem()
    {
        BSTArrayAllocatorFunctor<AllocatorT> kFunctor(this);
        return BSTArrayBase::AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }

    uint32_t Add(const T& arVal)
    {
        uint32_t uiIndex = AddUninitializedItem();
        if (uiIndex != 0xFFFFFFFFu)
        {
            T* pDst = static_cast<T*>(this->data) + uiIndex;
            if (pDst)
            {
                new (pDst) T(arVal);
            }
        }
        return uiIndex;
    }
};

class BGSSynchronizedAnimationInstance
{
public:
    bool ContainsCharacterRefr(
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef,
        bool abCheck);
    void RevertActorForSyncAnim(Actor& arActor);
    bool IsActorFlaggedforEarlyExit(Actor& arActor);

    uint64_t uiVTablePtr;
    uint32_t uiRefCount;
    uint64_t CurSceneCharactersA_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t pLeadCharacter;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint32_t uiActiveCount;
};


struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;


class BGSSynchronizedAnimationManager
    : public BSTEventSink<AnimationDataSetupEvent>
    , public BSTEventSink<AnimationDataCleanupEvent>
    , public BSTSingletonSDM<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void RemoveScenesContainingReference(
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);

    BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> CurrentSynchAnimA;
    BSReadWriteLock SynchAnimALock;
    int32_t AtomicSyncLock;
    BSSpinLock InternalsLock;
};

extern BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> DeferredSceneRemovalA;

struct ScopedSyncAnimMemContext
{
    uint32_t uiPrevContext;

    explicit ScopedSyncAnimMemContext(uint32_t auiContext) : uiPrevContext(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~ScopedSyncAnimMemContext()
    {
        etMemContextS = uiPrevContext;
    }
};

class RemoveAnimationPredicate
{
public:
    RemoveAnimationPredicate(
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arhRef,
        Actor*& arpActor)
        : rhRef(arhRef)
        , rpActor(arpActor)
    {
    }

    BSContainer::ForEachResult operator()(
        const BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount>& arInstance,
        bool& abRemove) const
    {
        abRemove = false;
        if (arInstance && arInstance->ContainsCharacterRefr(rhRef, false))
        {
            if (arInstance->uiActiveCount != 0)
            {
                --arInstance->uiActiveCount;
            }
            if (rpActor)
            {
                arInstance->RevertActorForSyncAnim(*rpActor);
            }
            if (!rpActor || !arInstance->IsActorFlaggedforEarlyExit(*rpActor))
            {
                DeferredSceneRemovalA.Add(arInstance);
                abRemove = true;
            }
        }
        return BSContainer::kContinue;
    }

private:
    RemoveAnimationPredicate& operator=(const RemoveAnimationPredicate&);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& rhRef;
    Actor*& rpActor;
};

// src: PC_PDB_2019 0x140811bc0
void BGSSynchronizedAnimationManager::RemoveScenesContainingReference(
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef)
{
    ScopedSyncAnimMemContext kMemContext(0x73);
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLock(SynchAnimALock);
    NiPointer<TESObjectREFR> sprefr;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, sprefr);
    if (sprefr)
    {
        Actor* pactor = (sprefr->cFormType == 0x41) ? static_cast<Actor*>(static_cast<TESObjectREFR*>(sprefr)) : 0;
        RemoveAnimationPredicate kPred(ahRef, pactor);
        CurrentSynchAnimA.ConditionalRemove(kPred, false);
    }
}
}   // namespace ns_BGSSynchronizedAnimationManager_RemoveScenesContainingReference
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140811e50  shared/animation/BGSSynchronizedAnimationManager.cpp:2467
namespace ns_BGSSynchronizedAnimationManager_DisableSynchronizationForReference {


template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}

	uint32_t iHandle;
};


template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class BGSSynchronizedAnimationInstance
{
public:
	bool ContainsCharacterRefr(BSPointerHandle<TESObjectREFR> ahRef, bool abCheck);
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	T* operator->() const { return pObject; }

	T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class iterator {
	public:
		iterator(T* ap) : p(ap) {}
		T& operator*() const { return *p; }
		T* operator->() const { return p; }
		iterator& operator++() { ++p; return *this; }
		bool operator!=(const iterator& o) const { return p != o.p; }
		T* p;
	};

	uint32_t QSize() const { return size; }
	bool IsEmpty() const { return size == 0; }
	iterator begin() { return iterator(IsEmpty() ? 0 : (T*)this->data); }
	iterator end() { return iterator(IsEmpty() ? 0 : (T*)this->data + QSize()); }
};

struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;

class BGSSynchronizedAnimationManager :
	public BSTEventSink<AnimationDataSetupEvent>,
	public BSTEventSink<AnimationDataCleanupEvent>,
	public BSTSingletonSDM<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer>
{
public:
	bool DisableSynchronizationForReference(BSPointerHandle<TESObjectREFR> ahRef);

	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> > CurrentSynchAnimA;  // 0x18
	BSReadWriteLock SynchAnimALock;                                                 // 0x30
	int AtomicSyncLock;                                                             // 0x38
	BSSpinLock InternalsLock;                                                       // 0x3C
};

// src: PC_PDB_2019 0x140811e50
bool BGSSynchronizedAnimationManager::DisableSynchronizationForReference(BSPointerHandle<TESObjectREFR> ahRef)
{
	bool bFound = false;
	BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLocker(SynchAnimALock);
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::iterator pIter = CurrentSynchAnimA.begin();
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::iterator pEnd = CurrentSynchAnimA.end();
	for (; pIter != pEnd; ++pIter) {
		if ((*pIter)->ContainsCharacterRefr(ahRef, true)) {
			bFound = true;
			break;
		}
	}
	return bFound;
}
}   // namespace ns_BGSSynchronizedAnimationManager_DisableSynchronizationForReference

// @f4 0x140811f00  shared/animation/BGSSynchronizedAnimationManager.cpp:2416
namespace ns_BGSSynchronizedAnimationManager_GetLeadForSceneContaining {


template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle() {}
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
	bool operator==(const BSUntypedPointerHandle& arOther) const { return iHandle == arOther.iHandle; }
	bool operator!=(const BSUntypedPointerHandle& arOther) const { return iHandle != arOther.iHandle; }

	uint32_t iHandle;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;   // the invalid handle


template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle() : H(BSUntypedPointerHandle_21_5_hNull) {}
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class BGSSynchronizedAnimationInstance;

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	T* operator->() const { return pObject; }
	operator T*() const { return pObject; }

	T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class iterator {
	public:
		iterator(T* ap) : p(ap) {}
		T& operator*() const { return *p; }
		T* operator->() const { return p; }
		iterator& operator++() { ++p; return *this; }
		bool operator!=(const iterator& o) const { return p != o.p; }
		T* p;
	};
	class const_iterator {
	public:
		const_iterator(const T* ap) : p(ap) {}
		const T& operator*() const { return *p; }
		const T* operator->() const { return p; }
		const_iterator& operator++() { ++p; return *this; }
		bool operator!=(const const_iterator& o) const { return p != o.p; }
		const T* p;
	};

	uint32_t QSize() const { return size; }
	bool IsEmpty() const { return size == 0; }
	iterator begin() { return iterator(IsEmpty() ? 0 : this->data); }
	iterator end() { return iterator(IsEmpty() ? 0 : this->data + QSize()); }
	const_iterator begin() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data); }
	const_iterator end() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data + QSize()); }
};

// The object the instance's lead pointer refers to: only its reference handle (+0x108) is known.
struct CharacterData
{
	char pad00[0x108];
	BSPointerHandle<TESObjectREFR> hRef;   // 0x108
};

class BGSSynchronizedAnimationInstance
{
public:
	bool ContainsCharacterRefr(BSPointerHandle<TESObjectREFR> ahRef, bool abCheck);
	const BSPointerHandle<TESObjectREFR>& GetLead() const
	{
		return pLead ? pLead->hRef : static_cast<const BSPointerHandle<TESObjectREFR>&>(BSUntypedPointerHandle_21_5_hNull);
	}

	char pad00[0x48];
	CharacterData* pLead;   // 0x48
};

struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;

class BGSSynchronizedAnimationManager :
	public BSTEventSink<AnimationDataSetupEvent>,
	public BSTEventSink<AnimationDataCleanupEvent>,
	public BSTSingletonSDM<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer>
{
public:
	BSPointerHandle<TESObjectREFR> GetLeadForSceneContaining(BSPointerHandle<TESObjectREFR> ahRef) const;

	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> > CurrentSynchAnimA;  // 0x18
	mutable BSReadWriteLock SynchAnimALock;                                                 // 0x30
	int AtomicSyncLock;                                                             // 0x38
	BSSpinLock InternalsLock;                                                       // 0x3C
};

// src: PC_PDB_2019 0x140811f00
BSPointerHandle<TESObjectREFR> BGSSynchronizedAnimationManager::GetLeadForSceneContaining(BSPointerHandle<TESObjectREFR> ahRef) const
{
	BSPointerHandle<TESObjectREFR> hLead;
	BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLocker(SynchAnimALock);
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::const_iterator pIter = CurrentSynchAnimA.begin();
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::const_iterator pEnd = CurrentSynchAnimA.end();
	for (; pIter != pEnd; ++pIter) {
		if (*pIter && (*pIter)->ContainsCharacterRefr(ahRef, false)) {
			hLead = (*pIter)->GetLead();
			if (hLead != BSUntypedPointerHandle_21_5_hNull) {
				break;
			}
		}
	}
	return hLead;
}
}   // namespace ns_BGSSynchronizedAnimationManager_GetLeadForSceneContaining

// @f4 0x140811fe0  shared/animation/BGSSynchronizedAnimationManager.cpp:2397
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSSynchronizedAnimationManager_GetScenesForReference {
#define BSTARRAY_SPECIAL_MEMBERS



template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle() {}
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
	bool operator==(const BSUntypedPointerHandle& arOther) const { return iHandle == arOther.iHandle; }
	bool operator!=(const BSUntypedPointerHandle& arOther) const { return iHandle != arOther.iHandle; }

	uint32_t iHandle;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;   // the invalid handle


template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle() : H(BSUntypedPointerHandle_21_5_hNull) {}
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class BGSSynchronizedAnimationInstance;

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
	{
		if (arOther.pObject)
			_InterlockedIncrement((long*)&arOther.pObject->uiRefCount);
	}
	T* operator->() const { return pObject; }
	operator T*() const { return pObject; }

	T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class const_iterator {
	public:
		const_iterator(const T* ap) : p(ap) {}
		const T& operator*() const { return *p; }
		const T* operator->() const { return p; }
		const_iterator& operator++() { ++p; return *this; }
		bool operator!=(const const_iterator& o) const { return p != o.p; }
		const T* p;
	};

	T* QData() { return static_cast<T*>(this->data); }
	uint32_t QSize() const { return size; }
	bool IsEmpty() const { return size == 0; }
	const_iterator begin() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data); }
	const_iterator end() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data + QSize()); }

	unsigned int AddUninitializedItem()
	{
		unsigned int uiCapacity = this->capacity;
		BSTArrayAllocatorFunctor<Allocator> functor(this);
		return AddUninitialized(functor, uiCapacity, sizeof(T));
	}
	unsigned int Add(const T& arItem)
	{
		unsigned int uiIndex = AddUninitializedItem();
		if (uiIndex != (unsigned int)-1)
			new (QData() + uiIndex) T(arItem);
		return uiIndex;
	}
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// Only the intrusive reference count (+0x08) is known.
class BGSSynchronizedAnimationInstance
{
public:
	bool ContainsCharacterRefr(BSPointerHandle<TESObjectREFR> ahRef, bool abCheck);

	void* pVTable;   // 00
	unsigned int uiRefCount;   // 08
};

struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;

class BGSSynchronizedAnimationManager :
	public BSTEventSink<AnimationDataSetupEvent>,
	public BSTEventSink<AnimationDataCleanupEvent>,
	public BSTSingletonSDM<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer>
{
public:
	bool GetScenesForReference(BSPointerHandle<TESObjectREFR> ahRef, BSScrapArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >& arCurSceneA) const;

	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> > CurrentSynchAnimA;  // 0x18
	mutable BSReadWriteLock SynchAnimALock;                                                 // 0x30
	int AtomicSyncLock;                                                             // 0x38
	BSSpinLock InternalsLock;                                                       // 0x3C
};

// src: PC_PDB_2019 0x140811fe0
bool BGSSynchronizedAnimationManager::GetScenesForReference(BSPointerHandle<TESObjectREFR> ahRef, BSScrapArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >& arCurSceneA) const
{
	bool bFound = false;
	BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLocker(SynchAnimALock);
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::const_iterator pIter = CurrentSynchAnimA.begin();
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::const_iterator pEnd = CurrentSynchAnimA.end();
	for (; pIter != pEnd; ++pIter) {
		if ((*pIter)->ContainsCharacterRefr(ahRef, false)) {
			arCurSceneA.Add(*pIter);
			bFound = true;
		}
	}
	return bFound;
}
}   // namespace ns_BGSSynchronizedAnimationManager_GetScenesForReference
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140812280  shared/animation/BGSSynchronizedAnimationManager.cpp:2487
namespace ns_BGSSynchronizedAnimationManager_SaveGame {


class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    void SaveDataEndian(const void* apData, unsigned int auiLength, unsigned int auiSize, unsigned int auiVersion);
    void SaveData(const unsigned int* apValues, unsigned int auiLength, unsigned int auiVersion)
    {
        if (auiLength == 1) {
            unsigned int uiValue = *apValues;
            unsigned int uiEnd = iBufferPosition + 4;
            if (uiEnd > iBufferSize)
                ExpandBuffer(uiEnd);
            *reinterpret_cast<unsigned int*>(pBuffer + iBufferPosition) = uiValue;
            iBufferPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, 4, auiVersion);
        }
    }

protected:
    void ExpandBuffer(unsigned int auiSize);

    unsigned char* pBuffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

class BGSSynchronizedAnimationInstance {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

template <class T>
class BSTSmartPointer {
public:
    T* pPtr;
};


class BGSSynchronizedAnimationManager {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    unsigned long long uiUnknown00; // meaning unknown
    unsigned long long uiUnknown08; // meaning unknown
    unsigned long long uiUnknown10; // meaning unknown
    BSTSmartPointer<BGSSynchronizedAnimationInstance>* pData; // CurrentSynchAnimA data
    unsigned int uiCapacity; // CurrentSynchAnimA capacity
    unsigned int uiUnknown24; // meaning unknown
    unsigned int uiSize; // CurrentSynchAnimA size
    unsigned int uiUnknown2C; // meaning unknown
    mutable BSReadWriteLock SynchAnimALock;

    typedef BSTArrayIterator<BSTSmartPointer<BGSSynchronizedAnimationInstance> > iterator;
    iterator begin() const { return iterator(uiSize == 0 ? 0 : pData); }
    iterator end() const { return iterator(uiSize == 0 ? 0 : pData + uiSize); }
};

// src: PC_PDB_2019 0x140812280
void BGSSynchronizedAnimationManager::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(SynchAnimALock);
    unsigned int uisceneSize = uiSize;
    apSaveGameBuffer->SaveData(&uisceneSize, 1, 0);

    iterator kCur = begin();
    iterator kEnd = end();
    for (; kCur != kEnd; ++kCur)
        (*kCur).pPtr->SaveGame(apSaveGameBuffer);
}
}   // namespace ns_BGSSynchronizedAnimationManager_SaveGame

// @f4 0x140812460  shared/animation/BGSSynchronizedAnimationManager.cpp:2537
namespace ns_BGSSynchronizedAnimationManager_AddSyncAnimData {
template<class A, class B> struct BSTTuple;
template<unsigned Alignment> struct BSTObjectArenaScrapAlignAlloc {
    ScrapHeap* pScrapHeap;
};
template<class T, class Allocator, unsigned Count>
class BSTObjectArena : public Allocator {
public:
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned Size;
};

struct SubgraphIdentifier {
    unsigned __int64 ulIdentifier;
    bool operator==(const SubgraphIdentifier& rhs) const { return ulIdentifier == rhs.ulIdentifier; }
};
class BGSSynchronizedAnimationManager {
public:
    struct SceneEventData;
    typedef BSTObjectArena<BSTTuple<BSFixedString, SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32> SceneEvents;

    unsigned AddSyncAnimData(const SubgraphIdentifier& arGraphIdentifier, const SceneEvents& arEventToSceneDataM,
                             unsigned aSceneDataCRC);
private:
    void* eventSinksAndSingleton[3];
    unsigned char CurrentSynchAnimA[24];
    BSReadWriteLock SynchAnimALock;
    int AtomicSyncLock;
    BSSpinLock InternalsLock;
};
typedef BGSSynchronizedAnimationManager::SceneEvents SceneEvents;

class SyncData {
public:
    void* EventToSceneDataM[7];
    void* EventToSceneDataLookup[6];
    unsigned EventToSceneCRC;
    explicit SyncData(const SceneEvents& events);
    static void* operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
};

struct EventWords {
    unsigned*& pdata;
    int& count;
};
namespace BSContainer { enum ForEachResult : int; }
// The arena visitor receives references to the word buffer and its cursor.
extern BSContainer::ForEachResult BSTObjectArena_ForEach_lambda_f37ef498(const SceneEvents* self, const EventWords& aFunctor);

namespace BSCRC32 {
void GenerateCRC(unsigned& aiCRC, const void* __restrict apData, unsigned aiByteCount, unsigned aInitialValue);
void GenerateCRC(unsigned& aiCRC, unsigned auiData, unsigned aInitialValue);
void GenerateCRC(unsigned& aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}
// Each table call passes the kernel and its entries directly. The two key types use different specializations.
extern bool BSTScatterTableBase_QContainsKeyImpl_SyncData(void *self, struct SubgraphIdentifier const & aKey);
extern bool BSTScatterTableKernel_SetAt_SyncData_NoOpPreviousValueFunctor(void* self, void* apTable, unsigned auiHashValue,
                         unsigned int const & aKey, SyncData* const& aValue, void* arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_uint_SyncData(void *self);
extern bool BSTScatterTableKernel_SetAt_SubgraphIdentifier_SyncData_NoOpPreviousValueFunctor(void* self, void* apTable, unsigned auiHashValue,
                         struct SubgraphIdentifier const & aKey, SyncData* const& aValue, void* arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_SubgraphIdentifier_SyncData(void *self);

template<class Key>
struct SyncTable {
    struct Entry {
        Key key;
        SyncData* value;
        Entry* next;
    };
    struct NoOpPreviousValueFunctor {};
    unsigned policy, capacity, freeCount, good;
    Entry* sentinel;
    void* allocator;
    Entry* entries;

    static unsigned hash(unsigned key) {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        return crc;
    }
    static unsigned hash(const SubgraphIdentifier& key) {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, key.ulIdentifier, 0);
        return crc;
    }
    __forceinline Entry* Find(const Key& key) const {
        unsigned code = hash(key);
        Entry* found = 0;
        if (entries) {
            Entry* entry = &entries[(capacity - 1) & code];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }
    __forceinline void SetAt(const unsigned& key, SyncData* const& value) {
        NoOpPreviousValueFunctor handler;
        unsigned code = hash(key);
        while (!BSTScatterTableKernel_SetAt_SyncData_NoOpPreviousValueFunctor(this, entries, code, key, value, &handler))
            BSTScatterTableBase_Rehash_uint_SyncData(this);
    }
    __forceinline void SetAt(const SubgraphIdentifier& key, SyncData* const& value) {
        NoOpPreviousValueFunctor handler;
        unsigned code = hash(key);
        while (!BSTScatterTableKernel_SetAt_SubgraphIdentifier_SyncData_NoOpPreviousValueFunctor(this, entries, code, key, value, &handler))
            BSTScatterTableBase_Rehash_SubgraphIdentifier_SyncData(this);
    }
};
extern SyncTable<SubgraphIdentifier> SyncAnimData_at_8;
extern SyncTable<unsigned> SyncDataA_at_8;

static inline SyncTable<SubgraphIdentifier>* GetSyncDataTable() { return &SyncAnimData_at_8; }

// src: PC_PDB_2019 0x140812460
unsigned BGSSynchronizedAnimationManager::AddSyncAnimData(const SubgraphIdentifier& arGraphIdentifier,
    const SceneEvents& arEventToSceneDataM, unsigned aSceneDataCRC)
{
    BSAutoLock<BSSpinLock> lock(InternalsLock);
    if (!aSceneDataCRC) {
        const int words = arEventToSceneDataM.Size << 1;
        MemoryManager::AutoScrapBuffer buffer(words * sizeof(unsigned), 8);
        unsigned* pdata = static_cast<unsigned*>(buffer.pPtr);
        int count = 0;
        EventWords visitor = { pdata, count };
        BSTObjectArena_ForEach_lambda_f37ef498(&arEventToSceneDataM, visitor);
        BSCRC32::GenerateCRC(aSceneDataCRC, pdata, words * 4, 0);
    }

    SyncData* existing = 0;
    SyncData* psyncData = existing;
    if (auto entry = SyncDataA_at_8.Find(aSceneDataCRC))
        psyncData = existing = entry->value;

    if (BSTScatterTableBase_QContainsKeyImpl_SyncData(&SyncAnimData_at_8, arGraphIdentifier)) {
        // An existing graph triggers a second lookup whose result is discarded.
        SyncAnimData_at_8.Find(arGraphIdentifier);
    }

    if (!existing) {
        psyncData = new SyncData(arEventToSceneDataM);
        psyncData->EventToSceneCRC = aSceneDataCRC;
        SyncDataA_at_8.SetAt(aSceneDataCRC, psyncData);
    }

    SyncTable<SubgraphIdentifier>* table = GetSyncDataTable();
    if (table)
        table->SetAt(arGraphIdentifier, psyncData);
    return aSceneDataCRC;
}
}   // namespace ns_BGSSynchronizedAnimationManager_AddSyncAnimData

// @f4 0x140812ca0  shared/animation/BGSSynchronizedAnimationManager.cpp:339
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_ReadSyncAnimDataForSubgraph {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

struct BSTObjectArenaScrapAllocBase;

extern BGSSynchronizedAnimationManager *BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
extern const char BSTScatterTableKernel_deadbeef_BGSSynchronizedAnimationManager[];
namespace BSStringUtilities {
  char *Rstrip(char *apString);
}
extern void BSTObjectArenaScrapAllocBase_ctor(BSTObjectArenaScrapAllocBase *);

struct SubgraphIdentifier;
extern SubgraphIdentifier *SubgraphIdentifier_ctor_BSSubGraphDataTypes(SubgraphIdentifier *);
struct RawId {
  uint64_t identifier;
};
extern RawId *SubgraphIdentifier_ctor_uint64(RawId *, uint64_t);
struct SubgraphIdentifier {
  uint64_t identifier;
  SubgraphIdentifier() { SubgraphIdentifier_ctor_BSSubGraphDataTypes(this); }
};

class BSResourceNiBinaryStream {
public:
  unsigned GetLine(char *apDest, unsigned auiBufferSize, int aiDelim);
};

extern const NiTransform NiTransform_IDENTITY;

struct EventTransform : NiTransform {
  EventTransform() {
    // Q14: Copy the middle row by component and the translation before the final row.
    const NiTransform &src = NiTransform_IDENTITY;
    _mm_store_ps(m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt));
    m_Rotate.m_pEntry[1].v.x = src.m_Rotate.m_pEntry[1].v.x;
    m_Rotate.m_pEntry[1].v.y = src.m_Rotate.m_pEntry[1].v.y;
    m_Rotate.m_pEntry[1].v.z = src.m_Rotate.m_pEntry[1].v.z;
    m_Rotate.m_pEntry[1].v.w = src.m_Rotate.m_pEntry[1].v.w;
    m_fScale = 1.0f;
    // The fourth lane carries the scale.
    _mm_store_ps(&m_Translate.x, _mm_load_ps(&src.m_Translate.x));
    _mm_store_ps(m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt));
  }

  EventTransform(const EventTransform &src) {
    _mm_store_ps(m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt));
    _mm_store_ps(m_Rotate.m_pEntry[1].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt));
    _mm_store_ps(m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt));
    m_fScale = 1.0f;
    // The fourth lane carries the scale.
    _mm_store_ps(&m_Translate.x, _mm_load_ps(&src.m_Translate.x));
  }
};

struct SceneEventData {
  EventTransform transform;
  unsigned crc;
  BSFixedString name;
  SceneEventData() : crc(0) {}
};

template <class K, class V> struct BSTTuple {
  K first;
  V second;
  BSTTuple(const K &k, const V &v) : first(k), second(v) {}
  BSTTuple(BSTTuple &&o) : first(static_cast<K &&>(o.first)), second(o.second) {}
};
typedef BSTTuple<BSFixedString, SceneEventData> EventTuple;

struct BSTObjectArenaScrapAllocBase {
  ScrapHeap *scrapHeap;
  BSTObjectArenaScrapAllocBase() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct HeapArena;
class ScrapArena;
extern void BSTObjectArena_dtor_BGSSynchronizedAnimationManager(ScrapArena *);
// Reserve takes only the heap arena and returns a slot for one event.
extern void *BSTObjectArena_Reserve_BSTObjectArenaHeapAlignAlloc(HeapArena *);

struct HeapArena {
  struct Page;
  Page *head;
  Page **next;
  Page *tail;
  Page *free;
  char *end;
  char *begin;
  unsigned size;
  HeapArena() : head(0), next(&head), tail(0), free(0), end(0), begin(0), size(0) {}
  void push_back(EventTuple &&v) {
    EventTuple *p = static_cast<EventTuple *>(BSTObjectArena_Reserve_BSTObjectArenaHeapAlignAlloc(this));
    if (p)
      new (p) EventTuple(static_cast<EventTuple &&>(v));
  }
};

class ScrapArena : private BSTObjectArenaScrapAllocBase {
  struct Page {
    char buffer[sizeof(EventTuple) * 32];
    Page *next;
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *free;
  char *end;
  char *begin;
  unsigned size;

public:
  ScrapArena() : head(0), next(&head), tail(0), free(0), end(0), begin(0), size(0) {}
  ~ScrapArena() { BSTObjectArena_dtor_BGSSynchronizedAnimationManager(this); }
  void push_back(EventTuple &&v) {
    if (!tail || end == tail->buffer + sizeof(tail->buffer)) {
      Page *page;
      if (free) {
        page = free;
        free = free->next;
      } else {
        page = static_cast<Page *>(scrapHeap->Allocate(sizeof(Page), 0x10));
      }
      if (page) {
        page->next = 0;
        *next = page;
        next = &page->next;
        tail = page;
      } else {
        page = 0;
        tail = 0;
      }
      // The event storage starts at the page address.
      end = reinterpret_cast<char *>(page);
      if (!begin)
        begin = end;
    }
    ++size;
    EventTuple *p = reinterpret_cast<EventTuple *>(end);
    end += sizeof(EventTuple);
    if (p)
      new (p) EventTuple(static_cast<EventTuple &&>(v));
  }
};

class SyncData {
public:
  HeapArena eventToSceneData;
  char pad38[0xc];
  NiPoint3 offset;
  const char *sentinel;
  void *pad58;
  void *zero60;
  char pad68[8];
  SyncData() {
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    sentinel = BSTScatterTableKernel_deadbeef_BGSSynchronizedAnimationManager;
    zero60 = 0;
  }
  static void *operator new(size_t n) {
    return MemoryManager::Instance().Allocate(n, 0, false);
  }
};

// The third parameter receives the scrap arena by address.
extern unsigned BGSSynchronizedAnimationManager_AddSyncAnimData(BGSSynchronizedAnimationManager *, const SubgraphIdentifier &, const ScrapArena &, unsigned);

static inline NiQuaternion ParseQuaternion(char *buf) {
  NiQuaternion quat;
  quat.w = (float)atof(buf);
  char *q = strchr(buf + 1, ' ');
  quat.x = (float)atof(q);
  q = strchr(q + 1, ' ');
  quat.y = (float)atof(q);
  quat.z = (float)atof(strrchr(q, ' '));
  return quat;
}

// src: PC_PDB_2019 0x140812ca0
SyncData *ReadSyncAnimDataForSubgraph(BSResourceNiBinaryStream &arSyncAnimDataFile, unsigned auiVersion, bool abAdd) {
  SyncData *readData = abAdd ? 0 : new SyncData;
  SubgraphIdentifier subgraphID;
  char buf[0x400];
  if (auiVersion == 2) {
    arSyncAnimDataFile.GetLine(buf, 0x400, 10);
    BSStringUtilities::Rstrip(buf);
    RawId tmp;
    subgraphID.identifier = SubgraphIdentifier_ctor_uint64(&tmp, _strtoui64(buf, 0, 10))->identifier;
  }
  arSyncAnimDataFile.GetLine(buf, 0x400, 10);
  unsigned count = atoi(buf);
  ScrapArena eventToSceneDataArena;

  for (unsigned i = 0; i < count; ++i) {
    SceneEventData eventData;
    char eventName[0x400];
    char eventName2[0x400];
    arSyncAnimDataFile.GetLine(eventName, 0x400, 10);
    BSStringUtilities::Rstrip(eventName);
    arSyncAnimDataFile.GetLine(buf, 0x400, 10);
    eventData.crc = (unsigned)_strtoui64(buf, 0, 10);
    if (auiVersion <= 3)
      arSyncAnimDataFile.GetLine(eventName2, 0x400, 10);
    arSyncAnimDataFile.GetLine(buf, 0x400, 10);
    NiPoint3 &t = eventData.transform.m_Translate;
    t.x = (float)atof(buf);
    char *p = strchr(buf + 1, ' ');
    t.y = (float)atof(p);
    t.z = (float)atof(strrchr(p, ' '));
    arSyncAnimDataFile.GetLine(buf, 0x400, 10);
    // Q14: Keep the parsed quaternion separate from the doubled components.
    NiQuaternion quat = ParseQuaternion(buf);
    float tx = quat.x * 2.0f;
    float ty = quat.y * 2.0f;
    float tz = quat.z * 2.0f;
    float wx = quat.w * tx;
    float wy = quat.w * ty;
    float wz = quat.w * tz;
    float xx = quat.x * tx;
    float xy = quat.x * ty;
    float xz = quat.x * tz;
    float yy = quat.y * ty;
    float yz = quat.y * tz;
    float zz = quat.z * tz;

    NiPoint4 *m = eventData.transform.m_Rotate.m_pEntry;
    m[0].v.x = 1.0f - (zz + yy);
    m[0].v.y = xy + wz;
    m[0].v.z = xz - wy;
    m[0].v.w = 0.0f;
    m[1].v.x = xy - wz;
    m[1].v.y = 1.0f - (zz + xx);
    m[1].v.z = yz + wx;
    m[1].v.w = 0.0f;
    m[2].v.x = xz + wy;
    m[2].v.y = yz - wx;
    m[2].v.z = 1.0f - (yy + xx);
    m[2].v.w = 0.0f;
    if (auiVersion <= 3) {
      arSyncAnimDataFile.GetLine(buf, 0x400, 10);
      arSyncAnimDataFile.GetLine(buf, 0x400, 10);
      arSyncAnimDataFile.GetLine(buf, 0x400, 10);
    }

    BSFixedString eventNameFS(eventName);
    EventTuple tuple(eventNameFS, eventData);
    if (readData)
      readData->eventToSceneData.push_back(static_cast<EventTuple &&>(tuple));
    else
      eventToSceneDataArena.push_back(static_cast<EventTuple &&>(tuple));
  }
  if (auiVersion == 2) {
    if (abAdd)
      BGSSynchronizedAnimationManager_AddSyncAnimData(BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager, subgraphID, eventToSceneDataArena, 0);
  } else if (auiVersion >= 3) {
    arSyncAnimDataFile.GetLine(buf, 0x400, 10);
    BSStringUtilities::Rstrip(buf);
    int n = atoi(buf);
    unsigned crc = 0;
    for (int i = 0; i < n; ++i) {
      arSyncAnimDataFile.GetLine(buf, 0x400, 10);
      BSStringUtilities::Rstrip(buf);
      RawId tmp;
      subgraphID.identifier = SubgraphIdentifier_ctor_uint64(&tmp, _strtoui64(buf, 0, 10))->identifier;
      crc = BGSSynchronizedAnimationManager_AddSyncAnimData(BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager, subgraphID, eventToSceneDataArena, crc);
    }
  }
  return readData;
}
}   // namespace ns_ReadSyncAnimDataForSubgraph
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x140813d80  shared/animation/BGSSynchronizedAnimationManager.cpp:581
namespace ns_IsFirstPersonGraph {
namespace BSStringPool
{
    class Entry;
}




template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
    struct Page
    {
        T aItems[N];
        Page* pNext;
    };

public:
    class iterator
    {
    public:
        iterator(T* apCurrent, Page* apPage) : pCurrent(apCurrent), pPage(apPage) {}

        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T& operator*() const { return *pCurrent; }

        iterator& operator++()
        {
            T* pPageEnd = pPage->aItems + N;
            ++pCurrent;
            if (pCurrent >= pPageEnd) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurrent = pPage->aItems;
            }
            return *this;
        }

    private:
        T* pCurrent;
        Page* pPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0), uiSize(0) {}
    ~BSTObjectArena();

    __forceinline iterator end() const
    {
        T* p = pEnd;
        if (pTail && p >= pTail->aItems + N && pTail->pNext)
            p = pTail->pNext->aItems;
        return iterator(p, 0);
    }

    __forceinline iterator begin() const
    {
        return pBegin == pEnd ? end() : iterator(pHead ? pBegin : 0, pHead);
    }

    __forceinline void Add(const T& arItem)
    {
        T* pItem = AddUninitialized();
        if (pItem)
            new (pItem) T(arItem);
    }

private:
    __forceinline T* AddUninitialized()
    {
        if (!pTail || pEnd == pTail->aItems + N) {
            Page* pPage = pFree;
            if (pPage)
                pFree = pPage->pNext;
            else
                pPage = static_cast<Page*>(this->Allocate(sizeof(Page)));

            if (pPage) {
                pPage->pNext = 0;
                *ppTail = pPage;
                ppTail = &pPage->pNext;
                pTail = pPage;
                pEnd = pPage->aItems;
            } else {
                pEnd = 0;
                pTail = 0;
            }
            pBegin = pBegin ? pBegin : pEnd;
        }
        ++uiSize;
        return pEnd++;
    }

    Page* pHead;
    Page** ppTail;
    Page* pTail;
    Page* pFree;
    T* pEnd;
    T* pBegin;
    unsigned int uiSize;
};

typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> BehaviorRootArena;

class AIProcess
{
public:
    bool GetSubGraphIdleManagerRoots(bool abFirstPerson, BehaviorRootArena& arRoots) const;
};


class TESRace
{
public:
    char raceData[0x2E8];
    BGSBehaviorGraphModel behaviorGraph[2];
};


class Actor
{
public:
    SEX GetAnimationSex() const;

    char referenceData[0x300];
    AIProcess* pCurrentProcess;
    char processData[0x110];
    TESRace* pRace;
};

void SubgraphIdentifier_ctor_BSSubGraphDataTypes(SubgraphIdentifier* apIdentifier);

namespace AnimationSystemUtils
{
    bool GetPotentialFirstPersonProject(const char* apProject, BSFixedString& arProject);
}

namespace BSSubBehaviorUtils
{
    bool CreateID(const char* apRoot, SubgraphIdentifier& arIdentifier);
}

// src: PC_PDB_2019 0x140813d80
bool IsFirstPersonGraph(const Actor& arActor, const SubgraphIdentifier& arGraphIdentifier)
{
    bool bFound = false;
    BehaviorRootArena behaviorRootA;
    if (arActor.pCurrentProcess)
        arActor.pCurrentProcess->GetSubGraphIdleManagerRoots(true, behaviorRootA);

    BSFixedString sfirstBehaviorProject;
    const TESRace* pRace = arActor.pRace;
    const char* pProject = pRace->behaviorGraph[arActor.GetAnimationSex()].GetModel();
    if (AnimationSystemUtils::GetPotentialFirstPersonProject(pProject, sfirstBehaviorProject))
        behaviorRootA.Add(sfirstBehaviorProject);

    SubgraphIdentifier graphIdentifier;
    SubgraphIdentifier_ctor_BSSubGraphDataTypes(&graphIdentifier);
    for (BehaviorRootArena::iterator it = behaviorRootA.begin(), itEnd = behaviorRootA.end();
         it != itEnd && !bFound; ++it) {
        bFound = BSSubBehaviorUtils::CreateID((*it).QString(), graphIdentifier) &&
                 arGraphIdentifier.ulIdentifier == graphIdentifier.ulIdentifier;
    }
    return bFound;
}
}   // namespace ns_IsFirstPersonGraph

// @f4 0x140814920  bscore/BSTArray.h:614
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_ConditionalRemove_lambda_78923bfc {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Appends a copy of the item.
    uint32_t Add(const T& arItem)
    {
        const uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (static_cast<T*>(this->data) + uiIndex) T(arItem);
        return uiIndex;
    }

    // Removes items by moving as many of the last ones into their place.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        const uint32_t uiAvailable = size - auiIndex - auiCount;
        if (uiAvailable < uiMoveCount)
            uiMoveCount = uiAvailable;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(this->data)[auiIndex + i].~T();
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator curr = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (curr != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*curr, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    curr = RemoveFast(curr);
                else
                    curr = RemoveAt(curr);
            }
            else
            {
                ++curr;
            }
        }
    }

};

struct BSTransformDeltaEvent;

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    volatile long iRefCount;
};

// Only the members used here (the character count's name inferred).
class BGSSynchronizedAnimationInstance : public BSTEventSink<BSTransformDeltaEvent>, public BSIntrusiveRefCounted
{
public:
    void MoveActorsPostPhysics();

    char pad_000c[0x94];
    unsigned int uiCurrentNumCharactersInScene;   // 0xa0
};

template<class T0> struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template<class T0, template<class> class T1 = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            _InterlockedIncrement(&arOther.pPtr->iRefCount);
    }
    ~BSTSmartPointer()
    {
        T0* pOld = pPtr;
        if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
            delete pOld;
    }
    T0* operator->() const { return pPtr; }

    T0* pPtr;
};

typedef BSTSmartPointer<BGSSynchronizedAnimationInstance> InstancePointer;

extern BSTArray<InstancePointer, BSTArrayHeapAllocator> DeferredSceneRemovalA;   // the finished instances

// The functor that moves the actors of running instances and drops the finished ones into the finished list.
// src: PC_PDB_2019 (<lambda_78923bfcb84659ab74c5bdcd6db12aea>)
struct lambda_78923bfcb84659ab74c5bdcd6db12aea
{
    BSContainer::ForEachResult operator()(const InstancePointer& arspInstance, bool& abShouldDelete) const
    {
        const bool bFinished = arspInstance->uiCurrentNumCharactersInScene == 0;
        if (!bFinished)
            arspInstance->MoveActorsPostPhysics();
        else
            DeferredSceneRemovalA.Add(arspInstance);
        abShouldDelete = bFinished;
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140814920
template void BSTArray<InstancePointer, BSTArrayHeapAllocator>::ConditionalRemove<const lambda_78923bfcb84659ab74c5bdcd6db12aea>(
    const lambda_78923bfcb84659ab74c5bdcd6db12aea& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_78923bfc
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140817500  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BGSSynchronizedAnimationManager_SceneEventData_BSTObjectArenaScrapAlignAlloc {

// The base of the scrap-heap page allocators: holds the heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAllocBase {
    // BSTObjectArenaScrapAllocBase::~BSTObjectArenaScrapAllocBase  // src: PC_PDB_2019 0x141b13890
    ~BSTObjectArenaScrapAllocBase();

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: PC_PDB_2019 (class name)
template <uint32_t ALIGN>
struct BSTObjectArenaScrapAlignAlloc : public BSTObjectArenaScrapAllocBase {
    void Deallocate(void* block) { heap->Deallocate(block); }
};


// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};


namespace BGSSynchronizedAnimationManager {
    // What a synchronized scene event carries.  src: PC_PDB_2019
    struct SceneEventData {
        NiTransform Offset;
        unsigned int uiLinkCRC;
        BSFixedString BehaviorGraphName;
    };
}

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    ~BSTObjectArena();

    // Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
    void ClearFront(bool freePages)
    {
        front->~T();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<T*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }

    // Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
    void Clear(bool freePages)
    {
        while (size) {
            ClearFront(freePages);
        }
        while (head) {
            Page* next = head->next;
            if (head == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(head);
            } else {
                head->next = this->freePages;
                this->freePages = head;
            }
            head = next;
        }
        last = 0;
        back = 0;
        front = 0;
        tail = &head;
        if (freePages) {
            while (this->freePages) {
                Page* next = this->freePages->next;
                this->Deallocate(this->freePages);
                this->freePages = next;
            }
        }
    }

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Frees every item and page.  src: PC_PDB_2019 0x140817500
template <>
BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32>::~BSTObjectArena()
{
    Clear(true);
}
}   // namespace ns_BSTObjectArena_dtor_BGSSynchronizedAnimationManager_SceneEventData_BSTObjectArenaScrapAlignAlloc

// @f4 0x1408189d0  bscore/BSTObjectArena.h:185
namespace ns_BSTObjectArena_Add_SubgraphIdentifier_BGSSynchronizedAnimationManager {
// src: PC_PDB_2019 0x1408189d0
// BSTObjectArena<BSTTuple<SubgraphIdentifier, BGSSynchronizedAnimationManager::SceneEventData>>::Add: reserves
// a slot, copy-constructs the element into it and returns the new element's index.





struct __declspec(align(16)) NiTransform
{
    // The rotation rows are copied first; the translate/scale block is default-initialised (scale 1) and then
    // assigned.
    NiTransform(const NiTransform& arSrc)
    {
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[0]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[0])));
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[1]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[1])));
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[2]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[2])));
        m_fScale = 1.0f;
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[3]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[3])));
    }

    union
    {
        __m128 m_Block[4];
        struct
        {
            float m_afPad[15];
            float m_fScale;
        };
    };
};

class BGSSynchronizedAnimationManager
{
public:
    struct SceneEventData
    {
        NiTransform kTransform;
        unsigned int uiValue;
        BSFixedString kName;
    };
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(const BSTTuple& arRHS) : first(arRHS.first), second(arRHS.second) {}

    T1 first;
    T2 second;
};

template <unsigned int Align>
struct BSTObjectArenaScrapAlignAlloc
{
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    unsigned int Add(const T& arElem);

private:
    void* Reserve();

    uint8_t unk00[0x38];
    unsigned int uiSize;
};

template <>
unsigned int BSTObjectArena<BSTTuple<SubgraphIdentifier, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32>::Add(const BSTTuple<SubgraphIdentifier, BGSSynchronizedAnimationManager::SceneEventData>& amValue)
{
    void* pSlot = Reserve();
    new (pSlot) BSTTuple<SubgraphIdentifier, BGSSynchronizedAnimationManager::SceneEventData>(amValue);
    return uiSize - 1;
}
}   // namespace ns_BSTObjectArena_Add_SubgraphIdentifier_BGSSynchronizedAnimationManager

// @f4 0x140818a40  bscore/BSTObjectArena.h:185
namespace ns_BSTObjectArena_Add_BGSSynchronizedAnimationManager {
// src: PC_PDB_2019 0x140818a40
// BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>>::Add: reserves
// a slot, copy-constructs the element into it and returns the new element's index.





struct __declspec(align(16)) NiTransform
{
    // The rotation rows are copied first; the translate/scale block is default-initialised (scale 1) and then
    // assigned.
    NiTransform(const NiTransform& arSrc)
    {
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[0]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[0])));
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[1]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[1])));
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[2]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[2])));
        m_fScale = 1.0f;
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[3]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[3])));
    }

    union
    {
        __m128 m_Block[4];
        struct
        {
            float m_afPad[15];
            float m_fScale;
        };
    };
};

class BGSSynchronizedAnimationManager
{
public:
    struct SceneEventData
    {
        NiTransform kTransform;
        unsigned int uiValue;
        BSFixedString kName;
    };
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(BSTTuple&& arRHS) : first(static_cast<T1&&>(arRHS.first)), second(static_cast<T2&&>(arRHS.second)) {}

    T1 first;
    T2 second;
};

template <unsigned int Align>
struct BSTObjectArenaHeapAlignAlloc
{
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    unsigned int Add(T&& amValue);

private:
    void* Reserve();

    uint8_t unk00[0x30];
    unsigned int uiSize;
};

template <>
unsigned int BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaHeapAlignAlloc<16>, 32>::Add(BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>&& amValue)
{
    void* pSlot = Reserve();
    new (pSlot) BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>(static_cast<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>&&>(amValue));
    return uiSize - 1;
}
}   // namespace ns_BSTObjectArena_Add_BGSSynchronizedAnimationManager

// @f4 0x140818b40  bscore/BSTObjectArena.h:185
namespace ns_BSTObjectArena_Add_BGSSynchronizedAnimationManager_SceneEventData {
// src: PC_PDB_2019 0x140818b40
// BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>>::Add: reserves
// a slot, copy-constructs the element into it and returns the new element's index.





struct __declspec(align(16)) NiTransform
{
    // The rotation rows are copied first; the translate/scale block is default-initialised (scale 1) and then
    // assigned.
    NiTransform(const NiTransform& arSrc)
    {
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[0]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[0])));
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[1]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[1])));
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[2]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[2])));
        m_fScale = 1.0f;
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[3]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[3])));
    }

    union
    {
        __m128 m_Block[4];
        struct
        {
            float m_afPad[15];
            float m_fScale;
        };
    };
};

class BGSSynchronizedAnimationManager
{
public:
    struct SceneEventData
    {
        NiTransform kTransform;
        unsigned int uiValue;
        BSFixedString kName;
    };
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(BSTTuple&& arRHS) : first(static_cast<T1&&>(arRHS.first)), second(static_cast<T2&&>(arRHS.second)) {}

    T1 first;
    T2 second;
};

template <unsigned int Align>
struct BSTObjectArenaScrapAlignAlloc
{
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    unsigned int Add(T&& amValue);

private:
    void* Reserve();

    uint8_t unk00[0x38];
    unsigned int uiSize;
};

template <>
unsigned int BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32>::Add(BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>&& amValue)
{
    void* pSlot = Reserve();
    new (pSlot) BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>(static_cast<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>&&>(amValue));
    return uiSize - 1;
}
}   // namespace ns_BSTObjectArena_Add_BGSSynchronizedAnimationManager_SceneEventData

// @f4 0x140819430  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BGSSynchronizedAnimationManager_SceneEventData {

// The page allocator of an object arena: aligned pages from the scrap heap.  src: PC_PDB_2019 (class name)
template <uint32_t ALIGN>
struct BSTObjectArenaScrapAlignAlloc {
    void Deallocate(void* block) { heap->Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};


// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};


namespace BGSSynchronizedAnimationManager {
    // What a synchronized scene event carries.  src: PC_PDB_2019
    struct SceneEventData {
        NiTransform Offset;
        unsigned int uiLinkCRC;
        BSFixedString BehaviorGraphName;
    };
}

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 0x140819430
template <>
void BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32>::Clear(bool abFreeMemory)
{
    while (size) {
        front->~BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (abFreeMemory) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (abFreeMemory) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (abFreeMemory) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BGSSynchronizedAnimationManager_SceneEventData

// @f4 0x140819b80  bscore/BSTArray.inl:1452
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_DestructItems_CharacterData {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The shared header's own switch: it declares the array base's and the heap allocator's destructors, which the game's
// code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140819b80 (function name, parameter names)
// src: PDB 1.10.155 (class, base, member, method and parameter names, layouts)

// The heap allocator's buffer accessor, which BSTArray.h declares, with the body of the game's own copy
// (0x140011fe0); the game's code inlines it.


namespace BSStringPool
{
struct Entry;
}


// src: PDB 1.10.155 (members, QBuffer with the body of the game's own copy 0x1402bf7f0); a private stand-in until
// include/ has it
class BSTAlignedHeapArrayAllocatorBase
{
public:
    void* QBuffer() { return pBuffer; }

    void* pBuffer;
    unsigned int iAllocSize;
};

// src: PDB 1.10.155 (the nested allocator and its base); the nested class is defined out of class, as the lint
// otherwise compares its bare name with another shared header's (L0660)
template <unsigned int ByteAlignment>
struct BSTAlignedHeapArrayAllocator
{
    class Allocator;
};

template <unsigned int ByteAlignment>
class BSTAlignedHeapArrayAllocator<ByteAlignment>::Allocator : public BSTAlignedHeapArrayAllocatorBase
{
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the destructor, Clear and DestructItems with
// their parameters); the destructor and Clear with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

private:
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

class BSTransformDeltaEvent;

// src: PDB 1.10.155 (the members with destructors; the transforms, the reference handle and the state after the
// animation name are not used here); the destructor is the compiler's; a private stand-in until include/ has it
struct CharacterData
{
    uint8_t unknown000[0x100];
    BSFixedString sEventName;
    uint8_t unknown108[0x8];
    BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSTArrayHeapAllocator> DeltaTransformSourceA;
    BSFixedString AnimationName;
    uint8_t unknown130[0x20];
};

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member; the body is the template's for this element and allocator. Destroys the given run of
// items in place.
template <>
void BSTArray<CharacterData, BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems(unsigned int aiStartIndex,
                                                                                         unsigned int aiCount)
{
    CharacterData* item = static_cast<CharacterData*>(QBuffer()) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
    {
        item->~CharacterData();
        ++item;
    }
}
}   // namespace ns_BSTArray_DestructItems_CharacterData
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142a6c6c0  shared/animation/BGSSynchronizedAnimationManager.cpp:306
namespace ns_init_bDisplayMarkWarningS {
// src: PC_PDB_2019 0x142a6c6c0: bDisplayMarkWarningS. One definition, two functions: its dynamic initializer 0x142a6c6c0 and its atexit
// destructor 0x142bc29c0.
SettingT<INISettingCollection> bDisplayMarkWarningS("bDisplayMarkWarning:Animation", false);
}   // namespace ns_init_bDisplayMarkWarningS

// @f4 0x142bc29c0
// src: PC_PDB_2019 0x142a6c6c0: bDisplayMarkWarningS. One definition, two functions: its dynamic initializer 0x142a6c6c0 and its atexit
// destructor 0x142bc29c0.
SettingT<INISettingCollection> bDisplayMarkWarningS("bDisplayMarkWarning:Animation", false);

// @f4 0x142bc2a00
// src: PC_PDB_2019 0x142a6c780: fMaxTimeToMarkSecS. One definition, two functions: its dynamic initializer 0x142a6c780 and its atexit
// destructor 0x142bc2a00.
SettingT<INISettingCollection> fMaxTimeToMarkSecS("fMaxTimeToMarkSec:Animation", 3.0f);
