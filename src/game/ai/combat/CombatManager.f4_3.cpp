// Functions of game/ai/combat/CombatManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "TESForm.h"
#include "shared/HandleManager.h"

// @f4 0x141085150  game/ai/combat/CombatManager.cpp:528
namespace ns_CombatManager_GetWanttoHelpGroup {
class Actor;
class CombatGroup;
template <class T> class NiPointer;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
};
template <class T, class Handle> class BSPointerHandle {
public:
  Handle hHandle;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};
struct BSHandleEntry {
  unsigned uiEntryData;
  struct BSHandleRefObject *pPointer;
};
extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  volatile long m_uiRefCount;
  void DecRefCount() {
    if (!(_InterlockedDecrement(&m_uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual void Form0(); virtual void Form1(); virtual void Form2(); virtual void Form3();
  virtual void Form4(); virtual void Form5(); virtual void Form6(); virtual void Form7();
  virtual void Form8(); virtual void Form9(); virtual void Form10(); virtual void Form11();
  virtual void Form12();
  virtual bool AddChange(unsigned auiChangeFlags);
  virtual void Form14(); virtual void Form15(); virtual void Form16(); virtual void Form17();
  virtual void Form18(); virtual void Form19(); virtual void Form20(); virtual void Form21();
  virtual void Form22(); virtual void Form23(); virtual void Form24(); virtual void Form25();
  virtual void Form26(); virtual void Form27(); virtual void Form28(); virtual void Form29();
  virtual void Form30(); virtual void Form31(); virtual void Form32(); virtual void Form33();
  virtual void Form34(); virtual void Form35(); virtual void Form36(); virtual void Form37();
  virtual void Form38(); virtual void Form39(); virtual void Form40(); virtual void Form41();
  virtual void Form42(); virtual void Form43(); virtual void Form44(); virtual void Form45();
  virtual void Form46(); virtual void Form47(); virtual void Form48(); virtual void Form49();
  virtual void Form50(); virtual void Form51(); virtual void Form52(); virtual void Form53();
  virtual void Form54(); virtual void Form55(); virtual void Form56(); virtual void Form57();
  virtual void Form58(); virtual void Form59(); virtual void Form60(); virtual void Form61();
  virtual void Form62(); virtual void Form63(); virtual void Form64(); virtual void Form65();
  virtual void Form66(); virtual void Form67(); virtual void Form68(); virtual void Form69();
  virtual void Form70(); virtual void Form71(); virtual void Form72(); virtual void Form73();
  virtual void Form74(); virtual void Form75(); virtual void Form76(); virtual void Form77();
  virtual void Form78(); virtual void Form79(); virtual void Form80(); virtual void Form81();
  virtual void Form82(); virtual void Form83(); virtual void Form84(); virtual void Form85();
  virtual void Form86(); virtual void Form87(); virtual void Form88(); virtual void Form89();
  virtual void Form90(); virtual void Form91(); virtual void Form92(); virtual void Form93();
  virtual void Form94(); virtual void Form95(); virtual void Form96();
  virtual void StopCurrentDialogue(bool abForce);
  virtual void Form98(); virtual void Form99(); virtual void Form100(); virtual void Form101();
  virtual void Form102(); virtual void Form103(); virtual void Form104(); virtual void Form105();
  virtual void Form106(); virtual void Form107(); virtual void Form108(); virtual void Form109();
  virtual void Form110(); virtual void Form111(); virtual void Form112(); virtual void Form113();
  virtual void Form114(); virtual void Form115(); virtual void Form116(); virtual void Form117();
  virtual void Form118(); virtual void Form119(); virtual void Form120(); virtual void Form121();
  virtual void Form122(); virtual void Form123(); virtual void Form124(); virtual void Form125();
  virtual void Form126(); virtual void Form127(); virtual void Form128(); virtual void Form129();
  virtual void Form130(); virtual void Form131(); virtual void Form132(); virtual void Form133();
  virtual void Form134(); virtual void Form135(); virtual void Form136(); virtual void Form137();
  virtual void Form138(); virtual void Form139(); virtual void Form140(); virtual void Form141();
  virtual void Form142(); virtual void Form143(); virtual void Form144(); virtual void Form145();
  virtual void Form146(); virtual void Form147(); virtual void Form148(); virtual void Form149();
  virtual void Form150(); virtual void Form151(); virtual void Form152(); virtual void Form153();
  virtual void Form154(); virtual void Form155(); virtual void Form156(); virtual void Form157();
  virtual void Form158(); virtual void Form159(); virtual void Form160(); virtual void Form161();
  virtual void Form162(); virtual void Form163(); virtual void Form164(); virtual void Form165();
  virtual void Form166(); virtual void Form167(); virtual void Form168(); virtual void Form169();
  virtual void Form170(); virtual void Form171(); virtual void Form172(); virtual void Form173();
  virtual void Form174(); virtual void Form175(); virtual void Form176(); virtual void Form177();
  virtual void Form178(); virtual void Form179(); virtual void Form180(); virtual void Form181();
  virtual void Form182(); virtual void Form183(); virtual void Form184(); virtual void Form185();
  virtual void Form186(); virtual void Form187(); virtual void Form188(); virtual void Form189();
  virtual void Form190(); virtual void Form191();
  virtual bool IsDead(bool abNotEssential) const;
  virtual void Form193(); virtual void Form194(); virtual void Form195(); virtual void Form196();
  virtual void Form197(); virtual void Form198(); virtual void Form199(); virtual void Form200();
  virtual void Form201(); virtual void Form202(); virtual void Form203(); virtual void Form204();
  virtual void Form205(); virtual void Form206(); virtual void Form207(); virtual void Form208();
  virtual void Form209(); virtual void Form210(); virtual void Form211(); virtual void Form212();
  virtual void Form213(); virtual void Form214(); virtual void Form215(); virtual void Form216();
  virtual void Form217(); virtual void Form218(); virtual void Form219(); virtual void Form220();
  virtual void Form221(); virtual void Form222(); virtual void Form223(); virtual void Form224();
  virtual void Form225(); virtual void Form226(); virtual void Form227(); virtual void Form228();
  virtual void Form229(); virtual void Form230(); virtual void Form231(); virtual void Form232();
  virtual void Form233(); virtual void Form234(); virtual void Form235(); virtual void Form236();
  virtual void Form237(); virtual void Form238(); virtual void Form239(); virtual void Form240();
  virtual void Form241();
  virtual CombatGroup *GetCombatGroup() const;
  char formData8[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
};
class Actor : public TESObjectREFR {
public:
  bool GetShouldHelp(Actor *apActor);
  bool GetShouldAttackActor(Actor *apActor, char acAttacked);
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  void Set(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        _InterlockedIncrement(&apObject->m_uiRefCount);
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
  }
  operator T *() const { return m_pObject; }
};
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  if (aHandle.hHandle.uiHandle) {
    unsigned uiIndex = aHandle.hHandle.uiHandle & 0x1fffff;
    unsigned uiAge = aHandle.hHandle.uiHandle & 0x3e00000;
    BSHandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
    spSmartPointerOut.Set(static_cast<T *>(rEntry.pPointer));
    if (!(rEntry.uiEntryData & 0x4000000) || (rEntry.uiEntryData & 0x3e00000) != uiAge ||
        (static_cast<unsigned>(spSmartPointerOut.m_pObject->m_uiRefCount) >> 11) != uiIndex)
      spSmartPointerOut.Set(0);
  } else
    spSmartPointerOut.Set(0);
  return spSmartPointerOut.m_pObject != 0;
}
struct ActorPtr {
  NiPointer<Actor> spActor;
  Actor *pActor;
  explicit ActorPtr(ActorHandle ahActor) {
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spActor);
    pActor = spActor;
  }
  operator Actor *() const { return pActor; }
};
struct CombatTarget {
  ActorHandle hTarget;
  char data[0xd0 - 4];
};
struct CombatMember {
  ActorHandle hMember;
  char data[0x18 - 4];
};
template <class T> struct BSTArray {
  T *pData;
  unsigned uiCapacity;
  unsigned uiPad;
  unsigned uiSize;
  unsigned uiPad2;
};
class CombatGroup {
public:
  char pad0[8];
  BSTArray<CombatTarget> targets;
  BSTArray<CombatMember> members;
};
class CombatManager {
public:
  bool GetWanttoHelpGroup(Actor *apActor, Actor *apActorToHelp);
};

// src: PC_PDB_2019 0x141085150
bool CombatManager::GetWanttoHelpGroup(Actor *apActor, Actor *apActorToHelp)
{
  if (!apActor->GetShouldHelp(apActorToHelp))
    return false;
  if (apActor && apActorToHelp) {
    CombatGroup *pGroup = apActorToHelp->GetCombatGroup();
    if (pGroup) {
      unsigned uiCount = pGroup->targets.uiSize;
      for (unsigned i = 0; i < uiCount; ++i) {
        ActorPtr sptarget(pGroup->targets.pData[i].hTarget);
        if (sptarget && apActor->GetShouldHelp(sptarget))
          return false;
      }
      uiCount = pGroup->members.uiSize;
      for (unsigned i = 0; i < uiCount; ++i) {
        ActorPtr spmember(pGroup->members.pData[i].hMember);
        if (spmember && apActor->GetShouldAttackActor(spmember, -1))
          return false;
      }
    }
  }
  return true;
}
}   // namespace ns_CombatManager_GetWanttoHelpGroup
