// Functions of game/ai/combat/Hazard in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "NiRefObject.h"
#include "shared/HandleManager.h"
#include "BSTSingletonSDM.h"
#include "BSPointerHandle.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTArrayIterator.h"
#include "Actor.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "NiPointer.h"
#include "types/NiNode.h"
#include "types/BSAnimationGraphEvent.h"

// @f4 0x140fbad50  game/ai/combat/Hazard.cpp:133
namespace ns_Hazard_Manager_RemoveAll {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    uint32_t saved;
    ScopedMemoryContext(uint32_t v) throw() { saved = etMemContextS; etMemContextS = v; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }
};

namespace Hazard
{
    class Manager
    {
    public:
    public:
        void RemoveAll();

    private:
        void RemoveAtChecked(uint32_t aiIndex);

        char pad00[8];
        BSTArrayHeapAllocator alloc;    // 0x08
        BSTArrayBase listSize;          // 0x18
    };
}

// src: PC_PDB_2019 0x140fbad50
void Hazard::Manager::RemoveAll()
{
    ScopedMemoryContext scope(0x5b);
    while (listSize.size != 0)
        RemoveAtChecked(0);
}
}   // namespace ns_Hazard_Manager_RemoveAll

// @f4 0x140fbade0  game/ai/combat/Hazard.cpp:164
namespace ns_Hazard_Manager_Update_float {


class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    bool IsCreated() const;
    bool IsDeleted() const { return (formFlags >> 5) & 1; }
    bool IsDisabled() const { return (formFlags >> 11) & 1; }

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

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

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

// TESObjectREFR::GetPersistFlagValue (not bound in the symbol map).
bool TESObjectREFR_GetRefPersists(TESObjectREFR* apRef);

namespace DeferredDeleter
{
    void Add(const BSPointerHandle<TESObjectREFR>& arHandle);
}

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : pObject(apObject)
    {
        if (pObject)
            pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            T* pOld = pObject;
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};


// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it. This form clears a stale handle.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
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

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    // Fills the entry's place with the last one.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        uint32_t uiAfter = size - auiIndex - auiCount;
        if (uiAfter < uiMoveCount)
            uiMoveCount = uiAfter;
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }
};



template <class Traits, class Policy>
class BSTSingletonSDMBase : public Traits, public Policy
{
};

// Layout as in the public modding-community headers: only empty bases. With two empty bases MSVC
// gives the singleton one byte, so listData lands at +0x08 as the pdb says.


class Hazard : public TESObjectREFR
{
public:
    void Update(float afSecondsElapsed);

    class Manager : public BSTSingletonSDM<Manager, BSTSingletonSDMOpStaticBuffer>
    {
    public:
        void Update(float afSecondsElapsed);

        BSTArray<BSPointerHandle<Hazard>, BSTArrayHeapAllocator> listData;
    };
};

// src: PC_PDB_2019 0x140fbade0
void Hazard::Manager::Update(float afSecondsElapsed)
{
    for (uint32_t i = 0; i < listData.size; ++i)
    {
        NiPointer<Hazard> spref;
        BSPointerHandleManagerInterface<Hazard, HandleManager>::GetSmartPointer(listData[i], spref);
        if (spref)
        {
            if (!spref->IsDisabled() && !spref->IsDeleted())
                spref->Update(afSecondsElapsed);

            if (spref->IsDeleted() && !TESObjectREFR_GetRefPersists(spref))
            {
                if (spref->IsCreated())
                    DeferredDeleter::Add(spref->GetHandle());
                listData.RemoveFast(i, 1);
                --i;
            }
        }
        else
        {
            listData.RemoveFast(i, 1);
            --i;
        }
    }
}
}   // namespace ns_Hazard_Manager_Update_float

// @f4 0x140fbaf50  game/ai/combat/Hazard.cpp:277
namespace ns_Hazard_Manager_CheckHazardLimit {
template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  void IncRefCount() throw() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DeleteThis();
  }
  unsigned int uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x110 - 0x30];
};
class Actor : public TESObjectREFR {};

template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class Interface> class BSPointerHandleSmartPointer;
template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > aHandle) throw() {
    BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(aHandle, *this);
  }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class BGSHazard {
public:
  char formState[0xc0];
  unsigned int uiLimit;
  float fRadius;
};
class ActorCause {
public:
  ActorHandle hActor;
};
class TESObjectCELL;
struct SpawnData {
  BGSHazard *pHazard;
  TESObjectCELL *pCell;
  NiPoint3 Location, ImpactNormal, ForwardVector;
  ActorCause *pActorCause;
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  typedef BSTArrayIterator<T> iterator;
  iterator begin() throw() {
    T *first;
    if (!size)
      first = 0;
    else
      first = static_cast<T *>(data);
    return iterator(first);
  }
  iterator end() throw() {
    T *last;
    if (!size)
      last = 0;
    else
      last = static_cast<T *>(data) + size;
    return iterator(last);
  }
};

extern Actor *TESObjectREFR_pPlayerRefr;

class Hazard : public TESObjectREFR {
public:
  char hazardState[8];
  unsigned int uiSourceActor;
  float fAge;
  char hazardData[0x130 - 0x120];
  BGSHazard *pHazardForm;
  char hazardTail[0x148 - 0x138];
  unsigned int uiFlags;
  void Kill() throw();
  bool GetFlag(unsigned bit) const throw() { return ((uiFlags >> bit) & 1) != 0; }
  typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > Handle;
  class Manager {
  public:
    void *singleton;
    BSTArray<Handle> listData;
    void CheckHazardLimit(const SpawnData &arSpawnData);
  };
};
typedef BSPointerHandleManagerInterface<Hazard, HandleManager> HazardHandleInterface;

// src: PC_PDB_2019 0x140fbaf50
void Hazard::Manager::CheckHazardLimit(const SpawnData &arSpawnData) {
  if (arSpawnData.pHazard->uiLimit && arSpawnData.pActorCause) {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spsourceActor(
        arSpawnData.pActorCause->hActor);
    if (spsourceActor.m_pObject && spsourceActor.m_pObject == TESObjectREFR_pPlayerRefr) {
      unsigned int uiCount = 0;
      Hazard *pOldest = 0;
      for (Handle &hHazard : listData) {
        Handle hCopy = hHazard;
        NiPointer<Hazard> spHazard;
        HazardHandleInterface::GetSmartPointer(hCopy, spHazard);
        if (spHazard.m_pObject) {
          if (arSpawnData.pActorCause && arSpawnData.pActorCause->hActor.iBits == spHazard->uiSourceActor &&
              spHazard->pHazardForm == arSpawnData.pHazard && !spHazard->GetFlag(3)) {
            ++uiCount;
            if (!pOldest || spHazard->fAge > pOldest->fAge)
              pOldest = spHazard.m_pObject;
          }
        }
      }
      if (uiCount >= arSpawnData.pHazard->uiLimit && pOldest)
        pOldest->Kill();
    }
  }
}
}   // namespace ns_Hazard_Manager_CheckHazardLimit

// @f4 0x140fbb2f0  game/ai/combat/Hazard.cpp:338
namespace ns_Hazard_ctor_BGSHazard {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

class BGSHazard;
class TESObjectCELL;
class TESBoundObject;
class NiLight;

template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) : m_pObject(p) {}
    T* m_pObject;
};

template <class T, int Bits1 = 21, int Bits2 = 5>
class BSPointerHandle {
public:
    BSPointerHandle() : handle(0) {}
    uint32_t handle;
};

struct BSSoundHandle {
    BSSoundHandle() : uiSoundID(0xffffffff), bAssumeSuccess(false), bState(false) {}
    uint32_t uiSoundID;
    bool bAssumeSuccess;
    bool bState;
};

namespace BSModelDB {
struct DBTraits {};
}

namespace BSResource {
template <class T, class DB> class Entry {};
template <class DBTraits> class EntryDB {};
template <class DBTraits, class DB> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT, class DB> class RHandleType {
public:
    RHandleType() : data(0) {}
    uint64_t data;
};
}

class ActorCause {
public:
    BSPointerHandle<Actor> hActor;
    float kOrigin[3];
    int iActorCauseID;
    int iRefCount;
};

class BGSHazard {
public:
    char pad00[0xc8];
    float fLifetime;
};


struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }





class TESForm {
public:
    virtual ~TESForm() {}

    uint8_t pad08[0x12];
    uint8_t formType;
    uint8_t pad1b[5];
};

class TESObjectREFR
    : public TESForm
    , public BSHandleRefObject
    , public BSTEventSink<BSActiveGraphIfInactiveEvent>
    , public BSTEventSink<BSAnimationGraphEvent>
    , public BSTEventSink<BGSInventoryListEvent::Event>
    , public IAnimationGraphManagerHolder
    , public IKeywordFormBase
    , public ActorValueOwner {
public:
    TESObjectREFR();
    virtual void SetObjectReference(TESBoundObject* apObject);
    virtual void SetActorCause(ActorCause* apActorCause);
    void SetLocationOnReference(NiPoint3 const& arLocation);

    char pad60[0x110 - 0x60];
};

class TESObjectCELL {
public:
    void AddReference(TESObjectREFR* apRef, bool abOnTop);
};

class Hazard : public TESObjectREFR {
public:
    Hazard(BGSHazard* apHazard, TESObjectCELL* apCell, NiPoint3 const& arLocation, ActorCause* apActorCause);

    BSResource::RHandleType<
        BSResource::Entry<
            NiPointer<NiNode>,
            BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSModelDB::DBTraits> > hHazardDBHandle; // 0x110
    BSPointerHandle<Actor> hOwnerActor;                             // 0x118
    float fAge;                                                     // 0x11c
    float fLifetime;                                                // 0x120
    float fTargetTimer;                                             // 0x124
    float fRadius;                                                  // 0x128
    float fMagnitude;                                               // 0x12c
    BGSHazard* pHazard;                                             // 0x130
    NiPointer<NiLight> spLight;                                     // 0x138
    BSSoundHandle hSound;                                           // 0x140
    unsigned int uiFlags;                                           // 0x148
};

// src: PC_PDB_2019 0x140fbb2f0
Hazard::Hazard(BGSHazard* apHazard, TESObjectCELL* apCell, NiPoint3 const& arLocation, ActorCause* apActorCause)
    : TESObjectREFR()
    , hHazardDBHandle()
    , hOwnerActor()
    , fAge(0.0f)
    , fTargetTimer(0.0f)
    , fRadius(0.0f)
    , fMagnitude(0.0f)
    , pHazard(apHazard)
    , spLight(0)
    , hSound()
    , uiFlags(0)
{
    formType = 0x49;
    TESObjectREFR::SetObjectReference(reinterpret_cast<TESBoundObject*>(apHazard));
    SetLocationOnReference(arLocation);
    hOwnerActor.handle = apActorCause ? apActorCause->hActor.handle : BSUntypedPointerHandle_21_5_hNull;
    TESObjectREFR::SetActorCause(apActorCause);
    if (apCell) {
        apCell->AddReference(this, false);
    }
    fLifetime = apHazard->fLifetime;
}
}   // namespace ns_Hazard_ctor_BGSHazard

// @f4 0x140fbb840  game/ai/combat/Hazard.cpp:547
namespace ns_Hazard_Initialize {
// src: PC_PDB_2019 0x140fbb840

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_HAZARD = 0x5B
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

class NiNode;


enum ENUM_LOD_MULT
{
    LOD_MULT_DEFAULT = 0
};

namespace BSModelDB
{
// src: PDB 1.10.155 (the traits and its argument type: members and bit fields)
struct DBTraits
{
    struct ArgsType
    {
        ENUM_LOD_MULT eLODFadeMult;
        unsigned int uiLoadLevel;
        bool bPrepareAfterLoad : 1;
        bool bFaceGenModel : 1;
        bool bUseErrorMarker : 1;
        bool bPerformProcess : 1;
        bool bCreateFadeNode : 1;
        bool bLoadTextures : 1;
    };
};
}

namespace BSResource
{
enum ErrorCode
{
    EC_NONE = 0
};

template <class T>
class EntryDB
{
};

template <class Traits, class DB>
class EntryDBTraits
{
public:
    struct CArgs
    {
    };
};

template <class Payload, class Arguments>
class Entry
{
};

template <class E, class DB>
class RHandleType
{
public:
    E* pEntry;
};
}

typedef BSResource::RHandleType<
    BSResource::Entry<NiPointer<NiNode>,
                      BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<BSModelDB::DBTraits> > ModelHandle;

namespace BSModelDB
{
// src: PDB 1.10.155 (Request with its parameters)
BSResource::ErrorCode Request(const char* apName, ModelHandle& arHandle, const DBTraits::ArgsType& arArgs, unsigned int auiFlags);
}


// src: PDB 1.10.155 (the model component's virtual slots up to GetModel); the slots before it are named by their offsets
class TESModel
{
public:
    virtual void unknown000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
    virtual const char* GetModel() const;
};

// the bases of BGSHazard before its model component, as one gap; the name is ours
class BGSHazardLeadingBases
{
public:
    virtual void unknown000();
    uint8_t GetFormComponentType[0x70];
};

// src: PDB 1.10.155 (the base order and the offsets)
class BGSHazard : public BGSHazardLeadingBases, public TESModel
{
};

// src: PDB 1.10.155 (members, Initialize)
class Hazard
{
public:
    void Initialize();

    uint8_t unknown000[0x110];
    ModelHandle hHazardDBHandle;
    uint8_t unknown118[0x18];
    BGSHazard* pHazard;
};

void Hazard::Initialize()
{
    AutoMemContext memContext(MC_GAME_HAZARD, false, __FILE__, __LINE__);
    BSModelDB::DBTraits::ArgsType args;
    args.eLODFadeMult = LOD_MULT_DEFAULT;
    args.uiLoadLevel = 0;
    args.bPrepareAfterLoad = true;
    args.bFaceGenModel = false;
    args.bUseErrorMarker = true;
    args.bPerformProcess = true;
    args.bCreateFadeNode = false;
    args.bLoadTextures = true;
    BSModelDB::Request(pHazard->GetModel(), hHazardDBHandle, args, 0);
}
}   // namespace ns_Hazard_Initialize

// @f4 0x140fbc3c0  game/ai/combat/Hazard.cpp:376
namespace ns_Hazard_QueuedClear {
// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle gives nothing, and a stale one is cleared.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// A queued task with its packed arguments.  src: PC_PDB_2019 BSPackedTask
struct BSPackedTask {
    // src: PC_PDB_2019 BSPackedTask::PackedTaskVariantData
    union PackedTaskVariantData {
        bool bData;
        char pcDataA[4];
        short psDataA[4];
        int iData;
        float fData;
        void* pData;
        unsigned int uiData;
    };

    PackedTaskVariantData pTaskDataA[16];
};

// A hazard placed in the world.  src: PC_PDB_2019 Hazard
class Hazard : public TESObjectREFR {
public:
    static void QueuedClear(const BSPackedTask& arTask);

private:
    // src: f4decomp_symbols.json (Hazard::KillNow)
    void KillNow();
};

// Removes the hazard the task names, if it still exists.
// src: PC_PDB_2019 0x140fbc3c0
void Hazard::QueuedClear(const BSPackedTask& arTask)
{
    BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > hHazard;
    hHazard.iBits = arTask.pTaskDataA[1].uiData;
    NiPointer<Hazard> sphazard;
    BSPointerHandleManagerInterface<Hazard, HandleManager>::GetSmartPointer(hHazard, sphazard);
    if (sphazard) {
        sphazard->KillNow();
    }
}
}   // namespace ns_Hazard_QueuedClear

// @f4 0x140fbd310  game/ai/combat/Hazard.cpp:767
namespace ns_FindTargetsHighProcessVisitor_ctor {
// The handle-counted part of a reference.  src: modding community (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    uint8_t unk08[0x18];
    BSHandleRefObject handleRef;
};

struct RefHolder {
    RefHolder() : object(0) {}
    ~RefHolder() {
        if (object) {
            object->handleRef.DecRef();
        }
    }

    TESObjectREFR* object;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const uint32_t* handle, RefHolder* result);

extern float fBSUnitsPerFoot_uValue_str;

struct ProjectileSource {
    uint8_t unk000[0x118];
    uint32_t targetHandle;
    uint8_t unk11c[0xc];
    float range;
};

struct RangeCheck {
    RangeCheck(ProjectileSource* source);

    TESObjectREFR* target;
    ProjectileSource* source;
    float range;
    float rangeSquared;
};

RangeCheck::RangeCheck(ProjectileSource* owner) : target(0), source(owner), rangeSquared(0.0f) {
    if (owner) {
        range = fBSUnitsPerFoot_uValue_str * owner->range;
        rangeSquared = range * range;
        uint32_t handle = owner->targetHandle;
        RefHolder found;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&handle, &found);
        target = found.object;
    }
}
}   // namespace ns_FindTargetsHighProcessVisitor_ctor

// @f4 0x142ab5470  game/ai/combat/Hazard.cpp:543
namespace ns_init_bHazardDebug {
// src: PC_PDB_2019 0x142ab5470: bHazardDebug. One definition, two functions: its dynamic initializer 0x142ab5470 and its atexit
// destructor 0x142be8950.
SettingT<INISettingCollection> bHazardDebug("bHazardDebug:Combat", false);
}   // namespace ns_init_bHazardDebug

// @f4 0x142be8950
// src: PC_PDB_2019 0x142ab5470: bHazardDebug. One definition, two functions: its dynamic initializer 0x142ab5470 and its atexit
// destructor 0x142be8950.
SettingT<INISettingCollection> bHazardDebug("bHazardDebug:Combat", false);
