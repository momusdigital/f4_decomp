// Functions of shared/tesforms/gameplay/TESConditionFunctions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include "ActorValue.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "types/BGSLocation.h"

// @f4 0x1404d3b50  shared/tesforms/gameplay/TESConditionFunctions.cpp:9052
namespace ns_Script_IsPlayerInConversationConditionFunction {
class BGSScene;

class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  virtual void TESFormVirtual1();
  virtual void TESFormVirtual2();
  virtual void TESFormVirtual3();
  virtual void TESFormVirtual4();
  virtual void TESFormVirtual5();
  virtual void TESFormVirtual6();
  virtual void TESFormVirtual7();
  virtual void TESFormVirtual8();
  virtual void TESFormVirtual9();
  virtual void TESFormVirtual10();
  virtual void TESFormVirtual11();
  virtual void TESFormVirtual12();
  virtual void TESFormVirtual13();
  virtual void TESFormVirtual14();
  virtual void TESFormVirtual15();
  virtual void TESFormVirtual16();
  virtual void TESFormVirtual17();
  virtual void TESFormVirtual18();
  virtual void TESFormVirtual19();
  virtual void TESFormVirtual20();
  virtual void TESFormVirtual21();
  virtual void TESFormVirtual22();
  virtual void TESFormVirtual23();
  virtual void TESFormVirtual24();
  virtual void TESFormVirtual25();
  virtual void TESFormVirtual26();
  virtual void TESFormVirtual27();
  virtual void TESFormVirtual28();
  virtual void TESFormVirtual29();
  virtual void TESFormVirtual30();
  virtual void TESFormVirtual31();
  virtual void TESFormVirtual32();
  virtual void TESFormVirtual33();
  virtual void TESFormVirtual34();
  virtual void TESFormVirtual35();
  virtual void TESFormVirtual36();
  virtual void TESFormVirtual37();
  virtual void TESFormVirtual38();
  virtual void TESFormVirtual39();
  virtual void TESFormVirtual40();
  virtual void TESFormVirtual41();
  virtual void TESFormVirtual42();
  virtual void TESFormVirtual43();
  virtual void TESFormVirtual44();
  virtual void TESFormVirtual45();
  virtual void TESFormVirtual46();
  virtual void TESFormVirtual47();
  virtual void TESFormVirtual48();
  virtual void TESFormVirtual49();
  virtual void TESFormVirtual50();
  virtual void TESFormVirtual51();
  virtual void TESFormVirtual52();
  virtual void TESFormVirtual53();
  virtual void TESFormVirtual54();
  virtual void TESFormVirtual55();
  virtual void TESFormVirtual56();
  virtual void TESFormVirtual57();
  virtual const char *GetDisplayFullName();
  virtual void TESFormVirtual59();
  virtual void TESFormVirtual60();
  virtual void TESFormVirtual61();
  virtual void TESFormVirtual62();
  virtual void TESFormVirtual63();
  virtual void TESFormVirtual64();
  virtual void TESFormVirtual65();
  virtual void TESFormVirtual66();
  virtual void TESFormVirtual67();
  virtual void TESFormVirtual68();
  virtual void TESFormVirtual69();
  virtual void TESFormVirtual70();
  virtual void TESFormVirtual71();
  virtual void TESFormVirtual72();
  virtual void TESFormVirtual73();
  virtual void TESFormVirtual74();
  virtual void TESFormVirtual75();
  virtual void TESFormVirtual76();
  virtual void TESFormVirtual77();
  virtual void TESFormVirtual78();
  virtual void TESFormVirtual79();
  virtual void TESFormVirtual80();
  virtual void TESFormVirtual81();
  virtual void TESFormVirtual82();
  virtual void TESFormVirtual83();
  virtual void TESFormVirtual84();
  virtual void TESFormVirtual85();
  virtual void TESFormVirtual86();
  virtual void TESFormVirtual87();
  virtual void TESFormVirtual88();
  virtual void TESFormVirtual89();
  virtual void TESFormVirtual90();
  virtual void TESFormVirtual92();
  virtual BGSScene *GetCurrentScene() const;
  BGSScene *QCurrentScene() const throw() { return GetCurrentScene(); }
  const char *QDisplayFullName() throw() { return GetDisplayFullName(); }

  TESFileArray* sourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void DoDeleteThis() throw() { DeleteThis(); }

  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DoDeleteThis();
  }

  unsigned int uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class PlayerCharacter;
extern PlayerCharacter *pPlayer_2;
class PlayerCharacter : public TESObjectREFR {
public:
  static PlayerCharacter *GetSingleton() { return pPlayer_2; }
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(nullptr) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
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
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }

  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}

  unsigned int iBits;
};


template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};


extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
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
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleInterface;

static inline const char *GetRefName(TESObjectREFR *apRef) throw() { return apRef->GetDisplayFullName(); }

template <class Manager> class BSPointerHandleSmartPointer;
template <> class BSPointerHandleSmartPointer<RefHandleInterface> : public NiPointer<TESObjectREFR> {
public:
  BSPointerHandleSmartPointer(const ObjectRefHandle &aHandle) throw() { RefHandleInterface::GetSmartPointer(aHandle, *this); }
};
typedef BSPointerHandleSmartPointer<RefHandleInterface> RefSmartPointer;

class BGSScene {
public:
  ObjectRefHandle GetLastSpeaker() throw();
  ObjectRefHandle GetLastTarget() throw();
};

struct ConditionCheckParams {
  TESObjectREFR *pActionRef;
};

class ConsoleLog;
extern ConsoleLog *BSTSingletonSDMBase_pinstanceS_ConsoleLog;
class ConsoleLog {
public:
  static ConsoleLog *GetSingleton() { return BSTSingletonSDMBase_pinstanceS_ConsoleLog; }
  void PrintLine(const char *apFormat, ...) throw();
};
extern ConsoleLog *BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;
extern PlayerCharacter *pPlayer_2;

class Script {
public:
  static bool IsPlayerInConversationConditionFunction(ConditionCheckParams &arData, void *, void *,
                                                      float &afReturnValue);
};

// src: PC_PDB_2019 0x1404d3b50
bool Script::IsPlayerInConversationConditionFunction(ConditionCheckParams &arData, void *, void *,
                                                     float &afReturnValue) {
  afReturnValue = 0.0f;
  BGSScene *pScene = arData.pActionRef->QCurrentScene();
  if (pScene) {
    RefSmartPointer spspeaker(pScene->GetLastSpeaker());
    RefSmartPointer splistener(pScene->GetLastTarget());

    if (spspeaker && splistener && (PlayerCharacter::GetSingleton() == spspeaker || PlayerCharacter::GetSingleton() == splistener)) {
      afReturnValue = 1.0f;
      if (Script_m_bSystemOutput) {
        ConsoleLog *pLog = ConsoleLog::GetSingleton();
        PlayerCharacter *pPlayer = PlayerCharacter::GetSingleton();
        pLog->PrintLine("Player in the current conversation (is the %s) with %s",
                                 pPlayer == spspeaker ? "speaker" : "listener", arData.pActionRef->GetDisplayFullName());

      }
    }
  }
  if (afReturnValue == 0.0f && Script_m_bSystemOutput)
    ConsoleLog::GetSingleton()->PrintLine("Player NOT in the current conversation (neither speaker or listener) with %s",
                             arData.pActionRef->GetDisplayFullName());
  return true;
}
}   // namespace ns_Script_IsPlayerInConversationConditionFunction

// @f4 0x1404d98f0  shared/tesforms/gameplay/TESConditionFunctions.cpp:13264
namespace ns_Script_LocationHasPlayerOwnedWorkshopConditionFunction {
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > TESObjectREFRHandle;

struct ConditionCheckParams
{
    TESObjectREFR* pActionRef;
};

// Walks a BSTArray's elements.
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    T* operator->() const { return pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    bool operator!=(const BSTArrayIterator& arRhs) const { return pEntry != arRhs.pEntry; }

    T* pEntry;
};

// The workshop list: a BSTArray of reference handles.
struct WorkshopHandleArray : BSTArrayHeapAllocator, BSTArrayBase
{
    typedef BSTArrayIterator<const TESObjectREFRHandle> const_iterator;

    const_iterator begin() const
    {
        const TESObjectREFRHandle* pFirst = 0;
        if (size)
            pFirst = static_cast<const TESObjectREFRHandle*>(data);
        return const_iterator(pFirst);
    }
    const_iterator end() const
    {
        const TESObjectREFRHandle* pLast;
        if (!size)
            pLast = 0;
        else
            pLast = static_cast<const TESObjectREFRHandle*>(data) + size;
        return const_iterator(pLast);
    }
};

// The handle table.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager
{
public:
    struct Entry
    {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
        {
            spSmartPointerOut = 0;
        }
    }
    else
    {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}
extern "C" WorkshopHandleArray* Workshop_QAllWorkshopsArray();
extern "C" BGSLocation* TESObjectREFR_GetCurrentLocation(TESObjectREFR* apReference);

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) char Script_m_bSystemOutput;

class Script
{
public:
    static bool LocationHasPlayerOwnedWorkshopConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

// src: PC_PDB_2019 0x1404d98f0
bool Script::LocationHasPlayerOwnedWorkshopConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    if (arData.pActionRef)
    {
        BGSLocation* pLocation = TESObjectREFR_GetCurrentLocation(arData.pActionRef);
        if (pLocation)
        {
            for (const TESObjectREFRHandle& hWorkshop : *Workshop_QAllWorkshopsArray())
            {
                NiPointer<TESObjectREFR> spworkshop;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hWorkshop, spworkshop);
                if (spworkshop && TESObjectREFR_GetCurrentLocation(spworkshop) == pLocation)
                {
                    ActorValueOwner& rOwner = *spworkshop;
                    const ActorValueInfo& rPlayerOwned = *ActorValue::QInstance().pWORKSHOP_PLAYER_OWNED;
                    if (rOwner.GetActorValue(rPlayerOwned) != 0.0f)
                    {
                        afReturnValue = 1.0f;
                        break;
                    }
                }
            }
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("LocationHasPlayerOwnedWorkshop >> %0.0f", afReturnValue);
    return true;
}
}   // namespace ns_Script_LocationHasPlayerOwnedWorkshopConditionFunction
