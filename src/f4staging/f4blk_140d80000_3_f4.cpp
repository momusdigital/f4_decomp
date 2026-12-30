// src/f4staging/f4blk_140d80000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140d83c20
namespace f4m_140d83c20 {
class AIProcess;
class Actor;
class ActorValueInfo;
class BGSLocation;
class BGSScene;
class BGSObjectInstance;
class Crime;
class ExtraDataList;
class PlayerCharacter;
class ProcessLists;
class TESFaction;
class TESNPC;
class TESObjectREFR;
class TESForm;
extern unsigned DAT_1438cce04;

struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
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

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  template <class U> BSPointerHandle(const BSPointerHandle<U, Handle> &aRhs) {
    this->iBits = aRhs.iBits;
  }
  template <class U>
  bool operator==(const BSPointerHandle<U, Handle> &aRhs) const {
    return this->iBits == aRhs.iBits;
  }
  template <class U>
  bool operator!=(const BSPointerHandle<U, Handle> &aRhs) const {
    return this->iBits != aRhs.iBits;
  }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectRefHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static HandleType CreateHandle(T *apPtr);
  static HandleType GetHandle(T *apPtr);
  static bool GetSmartPointer(const HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    HandleType &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
      aHandle.iBits = DAT_1438cce04;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class Interface>
class BSPointerHandleSmartPointer
    : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(typename Interface::HandleType aHandle) {
    const typename Interface::HandleType &rHandle = aHandle;
    Interface::GetSmartPointer(rHandle, *this);
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
typedef BSPointerHandleSmartPointer<ActorManager> ActorSmartPointer;
typedef BSPointerHandleSmartPointer<RefManager> RefSmartPointer;

extern bool FUN_140dfe140(Actor const *self);
extern void FUN_140f0a2d0(ProcessLists *self, Crime *apCrime);
extern TESFaction *FUN_140d7ed10(Actor const *self);
extern bool FUN_140d906e0(Actor *self, Actor *apActor, char acAttacked);
extern bool FUN_140da42e0(Actor *self, TESFaction *apFaction);
extern int FUN_140daa580(Actor *self, Actor *apTarget, int aePriority);
extern void FUN_140e47a70(AIProcess *self, Crime *apCrime);
extern void FUN_140da2e80(Actor *self, int aiNum);
extern void FUN_1400881a0(ExtraDataList *self, Crime *apCrime, float afHour);
extern void FUN_140da3dd0(Actor *self, Crime *apCrime);
extern void FUN_1405a55c0(TESFaction *self, bool abVal, bool abClearCrime);
extern void FUN_140e2cc70(AIProcess *self, bool abFlag);
extern void FUN_140e447d0(AIProcess *self, bool abFlag);
extern void FUN_1405a6080(TESFaction *self);
extern void FUN_140e3b8d0(AIProcess *self, Actor *apActor, Crime *apCrime);
extern BGSLocation *FUN_14040eff0(TESObjectREFR const *self);

extern void *FUN_1400030d0(unsigned __int64 aSize);

class ScrapHeap;
struct BSScrapArrayAllocator {
  ScrapHeap *heap;
  ActorHandle *data;
  unsigned capacity;
};
extern void FUN_141b114b0(BSScrapArrayAllocator *self);
extern void FUN_141b10d00(BSTArrayBase *self);
extern void FUN_141b10fc0(BSTArrayBase *self);
struct ActorHandleScrapArray : BSScrapArrayAllocator, BSTArrayBase {
  ActorHandleScrapArray() {
    heap = 0;
    data = 0;
    capacity = 0;
    FUN_141b10d00(this);
  }
  ~ActorHandleScrapArray() {
    if (data) {
      FUN_141b114b0(this);
      size = 0;
    }
    FUN_141b10fc0(this);
  }
  ActorHandle &operator[](unsigned i) { return data[i]; }
};

namespace PackageNS {
enum CRIME_TYPE { CRIME_STEAL, CRIME_PICKPOCKET, CRIME_TRESPASS, CRIME_ATTACK, CRIME_MURDER };
}

class Crime {
public:
  void *operator new(size_t aSize) { return FUN_1400030d0(aSize); }
  Crime(PackageNS::CRIME_TYPE aeType, ObjectRefHandle ahVictim, ActorHandle ahCriminal,
        BGSObjectInstance *apObject, int aiValue, TESForm *apOwner);
  void AddtoActorKnowList(ActorHandle ahActor);
  ObjectRefHandle GetVictim() const { return hVictim; }
  ActorHandle GetCriminal() const { return hCriminal; }

  char header[8];
  ObjectRefHandle hVictim;
  ActorHandle hCriminal;
  char witnesses[0x60 - 0x10];
  TESFaction *pFaction;
  char value[0x74 - 0x68];
  bool bDoneOnce;
  char tail[0x88 - 0x75];
};

struct FindActorsToRespondToCrimeinHighListVisitor {
  FindActorsToRespondToCrimeinHighListVisitor(ActorHandleScrapArray &arArray, Crime *apCrime)
      : pArray(&arArray), spCriminal(apCrime->GetCriminal()), spVictim(apCrime->GetVictim()) {}
  ActorHandleScrapArray *pArray;
  ActorSmartPointer spCriminal;
  RefSmartPointer spVictim;
};
extern void FUN_140dda220(ProcessLists *self, FindActorsToRespondToCrimeinHighListVisitor &aVisitor);
extern ProcessLists *DAT_1458cee98;

namespace AssaultCrime {
struct Event {
  char cPad;
};
}
class AssaultCrimeEventSource;
extern AssaultCrimeEventSource &FUN_140dc6290();
extern void FUN_140dece80(AssaultCrimeEventSource *self, const AssaultCrime::Event &arEvent);
extern bool FUN_140e03e20(Actor const *self);
extern bool FUN_140d75700(Actor *self, int aeType, Actor *apCriminal, TESObjectREFR *apTarget, unsigned int aiCrimeGold);
extern void FUN_140d7e5f0(Actor *self, int aeType, Actor *apCriminal, TESObjectREFR *apTarget, int eSubType);
extern void FUN_140da2d50(Actor *self, int aiNum);
extern void FUN_140da35a0(Actor *self, bool abClearOtherActors);


class ActorValueOwner {
public:
  virtual float GetActorValueSlot0(const ActorValueInfo &arInfo) const;
  virtual float GetActorValue(const ActorValueInfo &arInfo) const;
};


class TESFaction {
public:
  char form[0x94];
  unsigned short usCrimeGold;
};

class TESNPC {
public:
  char form[0x70];
  unsigned uiFlags;
  bool GetFlag(unsigned bit) const { return (uiFlags >> bit) & 1; }
};

class AIProcess {
public:
  char data[0xdf];
  unsigned char cProcessLevel;
};

class Calendar;
extern Calendar *DAT_1458d0ac0;
extern float FUN_140d1dae0(Calendar const *self);

class BGSAssualtActorEvent {
public:
  BGSAssualtActorEvent(TESObjectREFR *apVictim, TESObjectREFR *apAttacker, BGSLocation *apLocation, bool abCrime);
  char data[0x18];
};
class BGSStoryEventManager;
extern unsigned FUN_1407ed840(BGSStoryEventManager *self, unsigned auiIndex, const void *apEvent);
extern BGSStoryEventManager &FUN_14038ad70();
extern unsigned DAT_14374ab0c;

class TESForm {
public:
  virtual void FormMethod0();
  virtual void FormMethod1();
  virtual void FormMethod2();
  virtual void FormMethod3();
  virtual void FormMethod4();
  virtual void FormMethod5();
  virtual void FormMethod6();
  virtual void FormMethod7();
  virtual void FormMethod8();
  virtual void FormMethod9();
  virtual void FormMethod10();
  virtual void FormMethod11();
  virtual void FormMethod12();
  virtual void FormMethod13();
  virtual void FormMethod14();
  virtual void FormMethod15();
  virtual void FormMethod16();
  virtual void FormMethod17();
  virtual void FormMethod18();
  virtual void FormMethod19();
  virtual void FormMethod20();
  virtual void FormMethod21();
  virtual void FormMethod22();
  virtual void FormMethod23();
  virtual void FormMethod24();
  virtual void FormMethod25();
  virtual void FormMethod26();
  virtual void FormMethod27();
  virtual void FormMethod28();
  virtual void FormMethod29();
  virtual void FormMethod30();
  virtual void FormMethod31();
  virtual void FormMethod32();
  virtual void FormMethod33();
  virtual void FormMethod34();
  virtual void FormMethod35();
  virtual void FormMethod36();
  virtual void FormMethod37();
  virtual void FormMethod38();
  virtual void FormMethod39();
  virtual void FormMethod40();
  virtual void FormMethod41();
  virtual void FormMethod42();
  virtual void FormMethod43();
  virtual void FormMethod44();
  virtual void FormMethod45();
  virtual void FormMethod46();
  virtual void FormMethod47();
  virtual void FormMethod48();
  virtual void FormMethod49();
  virtual void FormMethod50();
  virtual void FormMethod51();
  virtual void FormMethod52();
  virtual void FormMethod53();
  virtual void FormMethod54();
  virtual void FormMethod55();
  virtual void FormMethod56();
  virtual void FormMethod57();
  virtual void FormMethod58();
  virtual void FormMethod59();
  virtual void FormMethod60();
  virtual void FormMethod61();
  virtual void FormMethod62();
  virtual void FormMethod63();
  virtual void FormMethod64();
  virtual void FormMethod65();
  virtual void FormMethod66();
  virtual void FormMethod67();
  virtual void FormMethod68();
  virtual void FormMethod69();
  virtual void FormMethod70();
  virtual void FormMethod71();
  virtual void FormMethod72();
  virtual void FormMethod73();
  char formData[8];
  unsigned uiFormFlags;
  unsigned uiFormID;
  unsigned short usInGameFlags;
  unsigned char cFormType;
  bool GetFormFlag(unsigned bit) const { return (uiFormFlags >> bit) & 1; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void RefMethod74();
  virtual void RefMethod75();
  virtual void RefMethod76();
  virtual void RefMethod77();
  virtual void RefMethod78();
  virtual void RefMethod79();
  virtual void RefMethod80();
  virtual void RefMethod81();
  virtual void RefMethod82();
  virtual void RefMethod83();
  virtual void RefMethod84();
  virtual void RefMethod85();
  virtual void RefMethod86();
  virtual void RefMethod87();
  virtual void RefMethod88();
  virtual void RefMethod89();
  virtual void RefMethod90();
  virtual void RefMethod91();
  virtual BGSScene *GetCurrentScene() const;
  virtual void RefMethod93();
  virtual void RefMethod94();
  virtual void RefMethod95();
  virtual void RefMethod96();
  virtual void RefMethod97();
  virtual void RefMethod98();
  virtual void RefMethod99();
  virtual void RefMethod100();
  virtual void RefMethod101();
  virtual void RefMethod102();
  virtual void RefMethod103();
  virtual void RefMethod104();
  virtual void RefMethod105();
  virtual void RefMethod106();
  virtual void RefMethod107();
  virtual void RefMethod108();
  virtual void RefMethod109();
  virtual void RefMethod110();
  virtual void RefMethod111();
  virtual void RefMethod112();
  virtual void RefMethod113();
  virtual void RefMethod114();
  virtual void RefMethod115();
  virtual void RefMethod116();
  virtual void RefMethod117();
  virtual void RefMethod118();
  virtual void RefMethod119();
  virtual void RefMethod120();
  virtual void RefMethod121();
  virtual void RefMethod122();
  virtual void RefMethod123();
  virtual void RefMethod124();
  virtual void RefMethod125();
  virtual void RefMethod126();
  virtual void RefMethod127();
  virtual void RefMethod128();
  virtual void RefMethod129();
  virtual void RefMethod130();
  virtual void RefMethod131();
  virtual void RefMethod132();
  virtual void RefMethod133();
  virtual void RefMethod134();
  virtual void RefMethod135();
  virtual void RefMethod136();
  virtual void RefMethod137();
  virtual void RefMethod138();
  virtual void RefMethod139();
  virtual void RefMethod140();
  virtual void RefMethod141();
  virtual void RefMethod142();
  virtual void RefMethod143();
  virtual void RefMethod144();
  virtual void RefMethod145();
  virtual void RefMethod146();
  virtual void RefMethod147();
  virtual void RefMethod148();
  virtual void RefMethod149();
  virtual void RefMethod150();
  virtual void RefMethod151();
  virtual void RefMethod152();
  virtual void RefMethod153();
  virtual void RefMethod154();
  virtual void RefMethod155();
  virtual void RefMethod156();
  virtual void RefMethod157();
  virtual void RefMethod158();
  virtual void RefMethod159();
  virtual void RefMethod160();
  virtual void RefMethod161();
  virtual void RefMethod162();
  virtual void RefMethod163();
  virtual void RefMethod164();
  virtual void RefMethod165();
  virtual void RefMethod166();
  virtual void RefMethod167();
  virtual void RefMethod168();
  virtual void RefMethod169();
  virtual void RefMethod170();
  virtual void RefMethod171();
  virtual void RefMethod172();
  virtual void RefMethod173();
  virtual void RefMethod174();
  virtual void RefMethod175();
  virtual void RefMethod176();
  virtual void RefMethod177();
  virtual void RefMethod178();
  virtual void RefMethod179();
  virtual void RefMethod180();
  virtual void RefMethod181();
  virtual void RefMethod182();
  virtual void RefMethod183();
  virtual void RefMethod184();
  virtual void RefMethod185();
  virtual void RefMethod186();
  virtual void RefMethod187();
  virtual void RefMethod188();
  virtual void RefMethod189();
  virtual void RefMethod190();
  virtual void RefMethod191();
  virtual bool IsDead(bool abNotEssential) const;
  virtual void RefMethod193();
  virtual void RefMethod194();
  virtual void RefMethod195();
  virtual void RefMethod196();
  virtual void RefMethod197();
  char sinks[0x58 - 0x30];
  ActorValueOwner avOwner;
  char referenceData[0xe0 - 0x60];
  TESNPC *pBaseObject;
  char loadedData[0x100 - 0xe8];
  ExtraDataList *pExtraList;
  char tail[8];
};

class Actor : public TESObjectREFR {
public:
  char state[0x2d0 - 0x110];
  unsigned m_uFlags;
  char editorLoc[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
  char more[0x43c - 0x308];
  unsigned uiFlags;
  char rest[0x490 - 0x440];
  bool GetFlag(unsigned bit) const { return (m_uFlags >> bit) & 1; }
  bool GetActorFlag(unsigned bit) const { return (uiFlags >> bit) & 1; }
  ActorHandle GetActorHandle();
  void AttackAlarm(Actor *apAttacker, bool abMinor);
};

class PlayerCharacter : public Actor {
public:
  char playerData[0xbec - 0x490];
  int iAssaults;
  char morePlayer[0xcf8 - 0xbf0];
  Crime *pLastCrime;
  char flagsPad[0xdff - 0xd00];
  unsigned char cCrimeFlags;
};
struct PlayerCharacterPtr {
  operator PlayerCharacter *() const { return pPlayer; }
  PlayerCharacter *operator->() const { return pPlayer; }
  PlayerCharacter *pPlayer;
};
extern PlayerCharacterPtr DAT_145aa4388;


static __forceinline bool IsCriminalAlive(Crime *apCrime) {
  ActorSmartPointer spcriminal(apCrime->GetCriminal());
  return !(spcriminal && (spcriminal->GetFormFlag(11) || spcriminal->GetFormFlag(5) || spcriminal->IsDead(true)));
}

// src: PC_PDB_2019 0x140d83c20
void Actor::AttackAlarm(Actor *apAttacker, bool abMinor) {
  if (!pCurrentProcess)
    return;
  TESFaction *pFaction = FUN_140d7ed10(this);
  if (FUN_140e03e20(this))
    return;
  if (apAttacker == DAT_145aa4388 && !(DAT_145aa4388->cCrimeFlags & 0x20))
    return;
  if (FUN_140dfe140(this) && apAttacker && FUN_140dfe140(apAttacker))
    return;
  if (apAttacker->GetFlag(30))
    return;
  if (FUN_140d906e0(this, apAttacker, 0))
    return;
  if (pFaction && !FUN_140d75700(this, PackageNS::CRIME_ATTACK, apAttacker, this, pFaction->usCrimeGold)) {
    Crime *pCrime = new Crime(PackageNS::CRIME_ATTACK, RefManager::GetHandle(this), ActorManager::GetHandle(apAttacker), 0, 0, 0);
    ++DAT_145aa4388->iAssaults;
    bool bGuardSaw = false;
    bool bAlarm = false;
    pCrime->pFaction = pFaction;
    if (IsCriminalAlive(pCrime)) {
      ActorHandleScrapArray actorarray;
      FindActorsToRespondToCrimeinHighListVisitor CrimeVisitor(actorarray, pCrime);
      FUN_140dda220(DAT_1458cee98, CrimeVisitor);
      TESFaction *pOtherFaction = 0;
      bool bGuardFaction = false;
      for (unsigned i = 0; i < actorarray.size; ++i) {
        ActorHandle hactor = actorarray[i];
        NiPointer<Actor> spactor;
        ActorManager::GetSmartPointer(hactor, spactor);
        if (spactor) {
          if (spactor != this && FUN_140daa580(spactor, apAttacker, 3) > 0) {
            bGuardSaw = bGuardSaw || spactor->GetFlag(30);
            pCrime->AddtoActorKnowList(actorarray[i]);
            FUN_140e47a70(spactor->pCurrentProcess, pCrime);
            if (!FUN_140d906e0(spactor, this, -1) && FUN_140da42e0(spactor, pFaction) &&
                FUN_140daa580(spactor, DAT_145aa4388, 3) > 0) {
              bAlarm = true;
              TESFaction *pActorFaction = FUN_140d7ed10(spactor);
              if (!pOtherFaction && pActorFaction && pFaction != pActorFaction && pActorFaction->usCrimeGold > 0) {
                if (spactor->GetFlag(30)) {
                  pFaction = FUN_140d7ed10(spactor);
                  bGuardFaction = true;
                  pCrime->pFaction = pFaction;
                } else {
                  pOtherFaction = FUN_140d7ed10(spactor);
                }
              }
            }
          }
        }
      }
      if (pOtherFaction && !bGuardFaction)
        pCrime->pFaction = pOtherFaction;
    }
    RefSmartPointer spcrimeRef(pCrime->GetVictim());
    ActorSmartPointer spcriminal(pCrime->GetCriminal());
    FUN_140f0a2d0(DAT_1458cee98, pCrime);
    FUN_140d7e5f0(this, PackageNS::CRIME_ATTACK, spcriminal, spcrimeRef, 0x32);
    if (bAlarm || (!IsDead(true) && FUN_140daa580(this, spcriminal, 3) > 0)) {
      FUN_140da3dd0(this, pCrime);
      bGuardSaw = true;
      if (apAttacker == DAT_145aa4388) {
        pCrime->AddtoActorKnowList(GetActorHandle());
        ExtraDataList *pList = pExtraList;
        FUN_1400881a0(pList, pCrime, FUN_140d1dae0(DAT_1458d0ac0));
        TESFaction *pCrimeFaction = pCrime->pFaction;
        if (pCrimeFaction) {
          FUN_1405a55c0(pCrimeFaction, true, true);
          FUN_140e2cc70(DAT_145aa4388->pCurrentProcess, false);
          FUN_140e447d0(DAT_145aa4388->pCurrentProcess, false);
          FUN_1405a6080(pCrimeFaction);
        }
        DAT_145aa4388->pLastCrime = pCrime;
        DAT_145aa4388->cCrimeFlags &= ~4;
        AssaultCrime::Event assaultEvent = {};
        FUN_140dece80(&FUN_140dc6290(), assaultEvent);
      }
      if (pCrime->pFaction)
        FUN_140e3b8d0(pCurrentProcess, this, pCrime);
    }
    pCrime->bDoneOnce = true;
    if (!pBaseObject->GetFlag(20)) {
      BGSAssualtActorEvent assualtActorEvent(this, apAttacker, FUN_14040eff0(this), bGuardSaw);
      FUN_1407ed840(&FUN_14038ad70(), DAT_14374ab0c, &assualtActorEvent);
    }
    if (!abMinor)
      FUN_140da2e80(this, 1);
    else
      FUN_140da2d50(this, 1);
  } else if (apAttacker == DAT_145aa4388 && FUN_140daa580(this, apAttacker, 3) > 0) {
    if (!GetActorFlag(11))
      FUN_140da35a0(DAT_145aa4388, true);
    uiFlags |= 0x800;
  }
}
}   // namespace f4m_140d83c20
