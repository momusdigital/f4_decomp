#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "shared/BGSPackageDataList.h"
#include "shared/BSTArrayIterator.h"

class Actor;
class TESPackage;
class IAIWorldLocation;
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    uint32_t uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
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
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
    T *m_pObject;
};

template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
    unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H {};

template <class H>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};

// src: PC_PDB_2019 0x14000ac90
template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
            spSmartPointerOut = 0;
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

// src: PC_PDB_2019 0x14000ab60
template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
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

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;

class TESRace;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  bool IsFurniture() const;
  bool SetMarkerReserved(unsigned, Actor *, bool, bool);
};
class AIProcess { public: ObjectHandle GetOccupiedFurniture() const; };
enum SEX { kMale, kFemale };
class Actor : public TESObjectREFR {
public:
  virtual void Slot74();
  virtual void Slot75();
  virtual void Slot76();
  virtual void Slot77();
  virtual void Slot78();
  virtual void Slot79();
  virtual void Slot80();
  virtual void Slot81();
  virtual void Slot82();
  virtual void Slot83();
  virtual void Slot84();
  virtual void Slot85();
  virtual void Slot86();
  virtual void Slot87();
  virtual void Slot88();
  virtual void Slot89();
  virtual void Slot90();
  virtual void Slot91();
  virtual void Slot92();
  virtual void Slot93();
  virtual void Slot94();
  virtual void Slot95();
  virtual void Slot96();
  virtual void Slot97();
  virtual void Slot98();
  virtual void Slot99();
  virtual void Slot100();
  virtual void Slot101();
  virtual void Slot102();
  virtual void Slot103();
  virtual void Slot104();
  virtual void Slot105();
  virtual void Slot106();
  virtual void Slot107();
  virtual void Slot108();
  virtual void Slot109();
  virtual void Slot110();
  virtual void Slot111();
  virtual void Slot112();
  virtual void Slot113();
  virtual void Slot114();
  virtual void Slot115();
  virtual void Slot116();
  virtual void Slot117();
  virtual void Slot118();
  virtual void Slot119();
  virtual void Slot120();
  virtual void Slot121();
  virtual void Slot122();
  virtual void Slot123();
  virtual void Slot124();
  virtual void Slot125();
  virtual void Slot126();
  virtual void Slot127();
  virtual void Slot128();
  virtual void Slot129();
  virtual void Slot130();
  virtual void Slot131();
  virtual void Slot132();
  virtual void Slot133();
  virtual void Slot134();
  virtual void Slot135();
  virtual void Slot136();
  virtual void Slot137();
  virtual void Slot138();
  virtual void Slot139();
  virtual void Slot140();
  virtual void Slot141();
  virtual void Slot142();
  virtual void Slot143();
  virtual void Slot144();
  virtual TESRace *GetVisualsRace() const;
  virtual void Slot146();
  virtual void Slot147();
  virtual void Slot148();
  virtual void Slot149();
  virtual void Slot150();
  virtual void Slot151();
  virtual void Slot152();
  virtual void Slot153();
  virtual void Slot154();
  virtual void Slot155();
  virtual void Slot156();
  virtual void Slot157();
  virtual void Slot158();
  virtual void Slot159();
  virtual void Slot160();
  virtual void Slot161();
  virtual void Slot162();
  virtual void Slot163();
  virtual void Slot164();
  virtual void Slot165();
  virtual void Slot166();
  virtual void Slot167();
  virtual void Slot168();
  virtual void Slot169();
  virtual void Slot170();
  virtual void Slot171();
  virtual void Slot172();
  virtual void Slot173();
  virtual void Slot174();
  virtual void Slot175();
  virtual void Slot176();
  virtual void Slot177();
  virtual void Slot178();
  virtual void Slot179();
  virtual void Slot180();
  virtual void Slot181();
  virtual void Slot182();
  virtual void Slot183();
  virtual void Slot184();
  virtual void Slot185();
  virtual void Slot186();
  virtual void Slot187();
  virtual void Slot188();
  virtual void Slot189();
  virtual void Slot190();
  virtual void Slot191();
  virtual void Slot192();
  virtual void Slot193();
  virtual void Slot194();
  virtual void Slot195();
  virtual void Slot196();
  virtual void Slot197();
  virtual void Slot198();
  virtual void Slot199();
  virtual void Slot200();
  virtual void Slot201();
  virtual void Slot202();
  virtual void Slot203();
  virtual void Slot204();
  virtual bool PutActorInChairBedQuick(TESObjectREFR *, unsigned);
  virtual void Slot206();
  virtual void Slot207();
  virtual void Slot208();
  virtual void Slot209();
  virtual void Slot210();
  virtual void Slot211();
  virtual void Slot212();
  virtual void Slot213();
  virtual void Slot214();
  virtual void Slot215();
  virtual void Slot216();
  virtual void Slot217();
  virtual void Slot218();
  virtual void Slot219();
  virtual void Slot220();
  virtual void Slot221();
  virtual void Slot222();
  virtual void Slot223();
  virtual void Slot224();
  virtual void Slot225();
  virtual void Slot226();
  virtual void Slot227();
  virtual void Slot228();
  virtual void Slot229();
  virtual void Slot230();
  virtual void Slot231();
  virtual void Slot232();
  virtual void Slot233();
  virtual void Slot234();
  virtual void Slot235();
  virtual void Slot236();
  virtual void Slot237();
  virtual void Slot238();
  virtual void Slot239();
  virtual void Slot240();
  virtual void Slot241();
  virtual void Slot242();
  virtual void Slot243();
  virtual void Slot244();
  virtual void Slot245();
  virtual void Slot246();
  virtual void Slot247();
  virtual void Slot248();
  virtual void Slot249();
  virtual void Slot250();
  virtual void Slot251();
  virtual void Slot252();
  virtual void Slot253();
  virtual bool IsInCombat() const;
  SEX GetSex() const;
  char referenceAndActorData[0x300 - 0x30];
  AIProcess *currentProcess;
};
extern Actor *TESObjectREFR_pPlayerRefr;
class TESFurniture { public: static bool CanUseForCombat(const TESObjectREFR &); };
class IAIWorldLocation {
public:
  virtual ~IAIWorldLocation();
  virtual void Clone();
  virtual void RecycleChildren();
  virtual bool IsInSameSpaceAs(TESObjectREFR *) const;
  virtual void GetRefDistanceSqFrom();
  virtual void IsRefAt();
  virtual void GetOrientation();
  virtual void GetLocationCoord();
  virtual void GetParentCell();
  virtual void GetWorldSpace();
  virtual void GetOuterBoundRadius();
  virtual void GetRadius();
  virtual void IsMobile();
  virtual void GetPathingShouldOrientAtEnd();
  virtual void GetPreferSoftPathing();
  virtual void GetPathingOrientAtEndTolerance();
  virtual void GetWorldLocation();
  virtual void IsSpherical();
  virtual void GetAsRef();
  virtual bool IsValid() const;
};
class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};


template<class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  __forceinline ~BSScrapArray() {
    if (data) {
      T *items = static_cast<T *>(data);
      for (unsigned i = 0, count = size; i < count; ++i)
        items[i].~T();
      Deallocate();
      size = 0;
    }
  }
  typedef BSTArrayIterator<T> Iterator;
  Iterator begin() { return Iterator(!size ? 0 : static_cast<T *>(data)); }
  Iterator end() { return Iterator(!size ? 0 : static_cast<T *>(data) + size); }
};
class TESIdleForm;
struct SubgraphIdentifier { uint64_t ulIdentifier; };
namespace InteractionUtils {
struct EntryPoint {
  NiPoint3 Position;
  const TESIdleForm *pIdle;
  SubgraphIdentifier SubGraphID;
  float fRotation, fLeftFootAnimTime, fRightFootAnimTime;
};
struct MarkerData {
  unsigned iMarkerId;
  BSScrapArray<EntryPoint> EntriesA;
  __forceinline ~MarkerData() {}
};
bool GetAllAvailableExitPoints(const TESObjectREFR &, const TESRace &, SEX, bool, bool, TESObjectREFR &, BSScrapArray<MarkerData> &);
}
namespace BGSSandbox { enum PROCEDURE { kSit }; }
struct SandBoxTarget { ObjectHandle hTarget; BGSSandbox::PROCEDURE eProcedure; int iBaseScore; unsigned iFurnitureIndex; int iCachedScore; };
template<class T> struct TargetArray : public BSTArrayHeapAllocator, public BSTArrayBase {
  T &operator[](unsigned index) const { return static_cast<T *>(data)[index]; }
};
class BGSProcessContext;
class BGSProcedureSandboxExecState {
public:
  virtual ~BGSProcedureSandboxExecState();
  int eState;
  TargetArray<SandBoxTarget> PotentialTargets;
  TargetArray<struct SandboxFurnitureInfo> PotentialFurnitures;
  const IAIWorldLocation *pLocation;
  char procedureData[0xb8 - 0x48];
  ObjectHandle hCurrentTargetObject;
  unsigned char cCurrentTargetMarker;
  char activityData[0xe4 - 0xbd];
  bool bShouldPickNewProcedure;
  friend class BGSProcedureSandbox;
protected:
  unsigned PickProcedure(BGSProcessContext &, Actor &, bool, unsigned, bool);
  void SetProcedureAndTarget(BGSProcessContext &, BGSSandbox::PROCEDURE, ObjectHandle);
};
struct BGSProcessParams { Actor &rProcessingActor; char packageState[0x34 - 8]; bool bLoadIntoFurniture; };
class BGSProcessContext {
public:
  Actor &GetActor() const { return rParams.rProcessingActor; }
  BGSProcessParams &rParams;
  BGSProcedureSandboxExecState &rExecState;
};
class BGSProcedureSandbox {
public:
  virtual void Slot0();
  virtual void Copy();
  virtual void Compare();
  virtual void Save();
  virtual void Load();
  virtual void InitItem();
  virtual void Validate();
  virtual void ValidateExecState();
  virtual void CreateExecState();
  virtual void InitExecState(BGSProcessContext &) const;
  virtual void InitActorAnimPose(BGSProcessContext &) const;
};

// src: PC_PDB_2019 0x1406f3860
void BGSProcedureSandbox::InitActorAnimPose(BGSProcessContext &arContext) const {
  BGSProcedureSandboxExecState &state = arContext.rExecState;
  if (!arContext.rParams.bLoadIntoFurniture)
    return;
  if (!state.pLocation || !state.pLocation->IsValid()) {
    InitExecState(arContext);
    if (!state.pLocation || !state.pLocation->IsValid())
      return;
  }
  ObjectHandle htarget = state.hCurrentTargetObject;
  NiPointer<TESObjectREFR> sptarget;
  RefManager::GetSmartPointer(htarget, sptarget);
  SandBoxTarget *target = 0;
  if (state.bShouldPickNewProcedure || !sptarget) {
    unsigned index = state.PickProcedure(arContext, arContext.GetActor(), true, ~0u, false);
    if (index != ~0u) {
      target = &state.PotentialTargets[index];
      htarget = target->hTarget;
      RefManager::GetSmartPointer(htarget, sptarget);
    }
  }
  if (sptarget && sptarget->IsFurniture() && arContext.rParams.rProcessingActor.currentProcess &&
      arContext.rParams.rProcessingActor.currentProcess->GetOccupiedFurniture().iBits != htarget.iBits) {
    Actor &actor = arContext.rParams.rProcessingActor;
    if (state.pLocation->IsInSameSpaceAs(&actor) && (!actor.IsInCombat() || TESFurniture::CanUseForCombat(*sptarget.m_pObject)) && target) {
      BSScrapArray<InteractionUtils::MarkerData> markerDataA;
      TESRace *race = actor.GetVisualsRace();
      if (race && InteractionUtils::GetAllAvailableExitPoints(actor, *race, actor.GetSex(), &actor == TESObjectREFR_pPlayerRefr, false, *sptarget.m_pObject, markerDataA)) {
        for (auto &marker : markerDataA) {
          if (sptarget->SetMarkerReserved(marker.iMarkerId, &actor, true, false)) {
            state.cCurrentTargetMarker = static_cast<unsigned char>(marker.iMarkerId);
            state.SetProcedureAndTarget(arContext, target->eProcedure, htarget);
            actor.PutActorInChairBedQuick(sptarget, marker.iMarkerId);
            state.eState = 3;
            break;
          }
        }
      }
    }
  }
}
