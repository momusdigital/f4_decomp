// src/f4staging/f4blk_140470000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x14047f260
namespace f4m_14047f260 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class DoorTeleportData;
class HandleManager;
class TESObjectREFR;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    __declspec(noalias) void SetRank(int aiRank) throw();
    DoorTeleportData* GetTeleport() const throw();
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
};

// A smart pointer looked up from a handle.  src: PC_PDB_2019 (BSPointerHandleSmartPointer)
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > ObjectRefSmartPointer;

__declspec(noalias) bool FUN_14000ac90(BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arspRefr) throw();   // BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer
__declspec(noalias) void GetLinkedDoorFromTeleportData(DoorTeleportData* apTeleport, ObjectRefSmartPointer& arspdoor) throw();

extern const BSPointerHandle<TESObjectREFR> DAT_1438cce04;   // the invalid reference handle

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: its BSHandleRefObject at 0x20, spExtraList at 0x100)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    __declspec(noalias) virtual bool AddChange(int aiChangeFlags) throw();   // slot 13 (+0x68)

    void SetRank(int aiRank);
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20 - 8];
    BSHandleRefObject kHandleRefObject;   // 0x20
    char cReferenceData[0x100 - 0x30];
    ExtraDataList* pExtraList;            // 0x100
};

// Sets the reference's ownership rank and clears the rank of the door it links to.
// src: PC_PDB_2019 0x14047f260
void TESObjectREFR::SetRank(int aiRank)
{
    pExtraList->SetRank(aiRank);
    AddChange(0x40);
    DoorTeleportData* pTeleport = pExtraList->GetTeleport();
    BSPointerHandle<TESObjectREFR> hDoor = DAT_1438cce04;
    ObjectRefSmartPointer spdoor;
    FUN_14000ac90(hDoor, spdoor);
    GetLinkedDoorFromTeleportData(pTeleport, spdoor);
    if (spdoor)
    {
        spdoor->pExtraList->SetRank(-1);
        spdoor->AddChange(0x40);
    }
}
}   // namespace f4m_14047f260

// @f4 0x14047f770
namespace f4m_14047f770 {
class TESBoundObject : public TESForm {};
class TESNPC : public TESBoundObject {};
class TESFaction : public TESForm {};
class BGSKeyword;
class Actor;
class PlayerCharacter;
class TBO_InstanceData;
class ExtraOwnership : public BSExtraData {
public:
  TESForm *owner;
  unsigned ownerRefID;
};
class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
};
class BaseExtraList {
public:
  char listState[0x18];
  BSExtraData *GetExtraData(unsigned char) const;
};
class ExtraDataList {
public:
  long refCount;
  unsigned listFlags;
  BaseExtraList base;
  BSReadWriteLock lock;
  TBO_InstanceData *GetInstanceData() const;
  int GetRank() const;
};
extern BSExtraData *FUN_1400436a0(ExtraDataList *, unsigned char);
struct ExtraReadLock {
  BSReadWriteLock *lock;
  explicit ExtraReadLock(BSReadWriteLock &l) : lock(&l) { l.LockForRead(); }
  ~ExtraReadLock() {
    if (lock)
      lock->UnlockRead();
  }
};
template <class T> class BSTSmartPointer {
public:
  T *pObject;
  T *operator->() const { return pObject; }
  operator T *() const { return pObject; }
};
class TESObjectCELL : public TESForm {
public:
  char cellState[0x28];
  BSTSmartPointer<ExtraDataList> extraList;
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
  virtual bool HasKeyword(const BGSKeyword *, const void *) const;
};
struct REFR_LOCK {
  unsigned lockLevel;
  TESBoundObject *key;
  unsigned char flags;
};
class TESObjectREFR : public TESForm {
public:
  char refInterfaces[0x30];
  IKeywordFormBase keywordForm;
  char actorValuesAndEvents[0x60];
  TESObjectCELL *pParentCell;
  struct {
    char transform[0x20];
    TESBoundObject *objectReference;
    char scale[8];
  } data;
  void *pLoadedData;
  void *pInventoryList;
  ExtraDataList *spExtraList;
  unsigned short usRefScale;
  unsigned char eModelState, bPredestroyed;
  REFR_LOCK *GetLock() const;
  int GetValue() const;
  TESBoundObject *GetOriginalObjectReference() const;
  bool IsAnOwner(const Actor *, bool, bool) const;
};
class AIProcess;
extern bool FUN_140e3b030(const AIProcess *);
enum PACKAGE_OBJECT_TYPE { POT_NONE };
struct FactionDispatch {
  void *preceding[266];
  bool (*IsInFaction)(const Actor *, const TESFaction *);
};
struct ActorDispatchView {
  const FactionDispatch *methods;
};
class Actor : public TESObjectREFR {
public:
  char actorState[0x2d0 - sizeof(TESObjectREFR)];
  unsigned flags;
  char processState[0x300 - 0x2d4];
  AIProcess *currentProcess;
  bool HasObjects(TESBoundObject *, PACKAGE_OBJECT_TYPE, int, unsigned,
                  PACKAGE_OBJECT_TYPE &) const;
  int GetFactionRank(const TESFaction *, bool) const;
  TESNPC *GetNPC() const;
  bool IsInFaction(const TESFaction *faction) const {
    return reinterpret_cast<const ActorDispatchView *>(this)
        ->methods->IsInFaction(this, faction);
  }
  bool IsPlayerTeammate() const { return ((flags >> 26) & 1) != 0; }
};
class PlayerCharacter : public Actor {
public:
  Actor *GetActorDoingPlayerCommand();
  bool IsFriendAnOwner(TESForm *, int) const;
};
class TESValueForm {
public:
  static int GetFormValue(const TESForm *, const TBO_InstanceData *);
};
extern BGSKeyword *FUN_1401e29d0();
extern PlayerCharacter *DAT_145aa4388;
extern Actor *DAT_1459d6fd0;
extern int DAT_14371a040;
enum OwnerFormType {
  Faction = 14,
  Activator = 27,
  Armor = 29,
  Book = 30,
  Container = 31,
  Door = 32,
  Ingredient = 33,
  Light = 34,
  Misc = 35,
  Furniture = 42,
  Weapon = 43,
  Ammo = 44,
  Key = 47,
  Alchemy = 48,
  Note = 50,
  Terminal = 55
};
// src: PC_PDB_2019 0x14047f770
bool TESObjectREFR::IsAnOwner(const Actor *apTestOwner, bool abUseFaction,
                              bool abRequiresOwner) const {
  if (apTestOwner && apTestOwner->currentProcess &&
      FUN_140e3b030(apTestOwner->currentProcess))
    return true;
  bool result = !abRequiresOwner;
  int value = TESValueForm::GetFormValue(data.objectReference,
                                         spExtraList->GetInstanceData());
  bool freeItem = false;
  if (value != -1 && value <= DAT_14371a040 && apTestOwner &&
      apTestOwner == DAT_1459d6fd0) {
    switch (data.objectReference->cFormType) {
    case Armor:
    case Book:
    case Ingredient:
    case Light:
    case Misc:
    case Weapon:
    case Ammo:
    case Key:
    case Alchemy:
    case Note:
      result = freeItem = true;
      break;
    default:
      freeItem = false;
      break;
    }
  }
  if (data.objectReference->cFormType == Container ||
      data.objectReference->cFormType == Door) {
    REFR_LOCK *lock = GetLock();
    if (lock && (lock->flags & 1)) {
      PACKAGE_OBJECT_TYPE eUseItem = POT_NONE;
      if (lock->key && apTestOwner &&
          apTestOwner->HasObjects(lock->key, POT_NONE, 1, 0, eUseItem)) {
        result = true;
        goto done;
      }
    }
  }
  if (freeItem)
    goto done;
  ExtraOwnership *ownership;
  {
    ExtraDataList *list = spExtraList;
    ExtraReadLock guard(list->lock);
    ownership = static_cast<ExtraOwnership *>(list->base.GetExtraData(0x21));
  }
  if (!ownership && pParentCell) {
    TESBoundObject *base = data.objectReference;
    if (base && (base->cFormType == Furniture || base->cFormType == Terminal)) {
      BGSKeyword *keyword = FUN_1401e29d0();
      if (!keywordForm.HasKeyword(keyword, 0))
        goto done;
    }
    if (data.objectReference->cFormType != Activator)
      ownership = static_cast<ExtraOwnership *>(
          FUN_1400436a0(pParentCell->extraList, 0x21));
  }
  if (ownership) {
    if (ownership->ownerRefID) {
      if (apTestOwner)
        result = ownership->ownerRefID == apTestOwner->iFormID;
    } else if (ownership->owner && apTestOwner) {
      TESForm *owner = ownership->owner;
      if (owner == apTestOwner->GetOriginalObjectReference())
        goto owned;
      TESFaction *faction =
          owner->cFormType == Faction ? static_cast<TESFaction *>(owner) : 0;
      if (abUseFaction) {
        result = faction && apTestOwner->IsInFaction(faction);
        if (result) {
          int rank = spExtraList->GetRank();
          if (apTestOwner->GetFactionRank(faction,
                                          apTestOwner == DAT_1459d6fd0) < rank)
            result = false;
        }
      }
      if (!result &&
          (apTestOwner == DAT_145aa4388->GetActorDoingPlayerCommand() ||
           apTestOwner->IsPlayerTeammate())) {
        if (owner == DAT_145aa4388->GetNPC())
          goto owned;
        else {
          PlayerCharacter *player = DAT_145aa4388;
          if (player->IsFriendAnOwner(owner, GetValue()))
            goto owned;
        }
      }
      if (!result && apTestOwner == DAT_1459d6fd0 && faction) {
        PlayerCharacter *player = DAT_145aa4388;
        result = player->IsFriendAnOwner(owner, GetValue());
      }
    }
  }
  goto done;
owned:
  result = true;
done:
  return result;
}
}   // namespace f4m_14047f770

// @f4 0x14047fdc0
namespace f4m_14047fdc0 {
// addr: 0x14047fdc0
// src: PC_PDB_2019 0x14047fdc0
// src: public symbol name, PC_PDB_2019 0x14047fdc0

// TESObjectREFR::RemoveLock, from Shared/TESForms/World/TESObjectREFR_ExtraData.cpp

struct REFR_LOCK_14047fdc0;
struct DoorTeleportData_14047fdc0 {
    char pad00[0x08];
    uint32_t uiHandle;   // +0x08
};

struct NiPointer_14047fdc0;

struct BSPointerHandle_14047fdc0 {
    uint32_t uiHandle;      // +0x00
    ~BSPointerHandle_14047fdc0() throw() {}
    operator uint32_t*() const throw() { return (uint32_t*)&uiHandle; }
};

struct BSHandleRefObject_14047fdc0 {
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    long m_uiRefCount;   // +0x08
};

struct ExtraDataList_14047fdc0 {
};

struct TESObjectREFR_14047fdc0 {
    virtual void V00() throw();
    virtual void V01() throw();
    virtual void V02() throw();
    virtual void V03() throw();
    virtual void V04() throw();
    virtual void V05() throw();
    virtual void V06() throw();
    virtual void V07() throw();
    virtual void V08() throw();
    virtual void V09() throw();
    virtual void V10() throw();
    virtual void V11() throw();
    virtual void V12() throw();
    virtual void SendEvent(unsigned int uiFlags) throw();   // +0x68

    BSPointerHandle_14047fdc0 FUN_140411410() throw();

    char pad08[0x18];                              // +0x08
    BSHandleRefObject_14047fdc0 handleRefObject;   // +0x20
    char pad30[0x100 - 0x30];                      // +0x30
    ExtraDataList_14047fdc0* extraList;            // +0x100
};

struct NiPointer_14047fdc0 {
    TESObjectREFR_14047fdc0* m_pObject;

    ~NiPointer_14047fdc0() throw()
    {
        if (m_pObject)
        {
            BSHandleRefObject_14047fdc0* o = &m_pObject->handleRefObject;
            if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
                o->DeleteThis();
        }
    }
};

REFR_LOCK_14047fdc0* FUN_14008ae80(ExtraDataList_14047fdc0* list) throw();
DoorTeleportData_14047fdc0* FUN_14008aee0(ExtraDataList_14047fdc0* list) throw();
bool FUN_140094830(ExtraDataList_14047fdc0* list) throw();
bool FUN_14000ac90(uint32_t* handle, NiPointer_14047fdc0* out) throw();
void FUN_140436740(NiPointer_14047fdc0* sp) throw();

void FUN_14047fdc0(TESObjectREFR_14047fdc0* self)
{
    TESObjectREFR_14047fdc0* refr = self;
    if (FUN_14008ae80(refr->extraList))
    {
        FUN_140094830(refr->extraList);
        refr->SendEvent(0x1000);
        NiPointer_14047fdc0 spdoor;
        FUN_14000ac90([&](const BSPointerHandle_14047fdc0& h) -> uint32_t* {
            spdoor.m_pObject = 0;
            return h;
        }(refr->FUN_140411410()), &spdoor);
        FUN_140436740(&spdoor);
    }
    DoorTeleportData_14047fdc0* teleport = FUN_14008aee0(refr->extraList);
    if (teleport)
    {
        uint32_t handle = teleport->uiHandle;
        NiPointer_14047fdc0 spdoor;
        spdoor.m_pObject = 0;
        FUN_14000ac90(&handle, &spdoor);
        if (spdoor.m_pObject)
        {
            FUN_140094830(spdoor.m_pObject->extraList);
            spdoor.m_pObject->SendEvent(0x1000);
            FUN_140436740(&spdoor);
        }
    }
}
}   // namespace f4m_14047fdc0
