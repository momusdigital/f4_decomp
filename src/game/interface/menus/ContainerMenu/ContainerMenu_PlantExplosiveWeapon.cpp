#include "Actor.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <intrin.h>
#include "shared/HandleManager.h"
#include "types/BSGFxShaderFXTarget.h"

class TESAmmo;
class BGSProjectile;
class Projectile;
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  volatile long refCount;
};
class TESBoundObject : public TESForm {};
class TESObjectWEAP : public TESBoundObject {
public:
  struct InstanceData;
  char weaponComponents[0x200 - sizeof(TESBoundObject)];
  TESAmmo *ammo;
  char instanceFields[0x2cf - 0x208];
  unsigned char type;
  BGSProjectile *GetProjectile(const TESAmmo *, const InstanceData *) const
      throw();
};
class ExtraDataList {
  unsigned refCount;
  struct BaseExtraList {
    void *pHead, **ppTail;
    unsigned char *pFlags;
  } ExtraData;
  unsigned int lockOwner, lockCount;

public:
  ExtraDataList() throw();
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  void SetOverrideName(const char *) throw();
  TBO_InstanceData *GetInstanceData() const throw();
};
class BGSInventoryItem {
public:
  TESBoundObject *pObject;
  class Stack;
  Stack *spStackData;
  BGSInventoryItem(TESBoundObject *, ExtraDataList *, unsigned) throw();
  ~BGSInventoryItem() throw();
};
class BGSObjectInstance {
public:
  TESForm *object;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *data = spInstanceData;
    if (data && _InterlockedDecrement(&data->refCount) == 0)
      delete data;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(T *object) throw() : BGSObjectInstance(object, 0) {}
};
class BGSEntryPoint {
public:
  enum ENTRY_POINT { CanPlantExplosive = 0x92 };
  static bool HandleEntryPoint(ENTRY_POINT, Actor *, ...) throw();
};
class Projectile {
public:
  static Projectile *
  SpawnProjectileInInventory(BGSProjectile *, TESObjectREFR *, TESObjectREFR *,
                             const BGSObjectInstanceT<TESObjectWEAP> &) throw();
};
class TESFullName {
public:
  static const char *GetFullName(const TESForm *) throw();
};
extern int BSsprintf_char_uint64(char *, size_t, const char *, ...) throw();
extern void TESObjectREFR_AddTemporaryInventoryItem(TESObjectREFR *, BGSInventoryItem &) throw();
extern Actor *pPlayer_2;
extern SettingT<GameSettingCollection> sActiveExplosiveDescription;

template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(nullptr) {}
  ~NiPointer() throw() {
    if (m_pObject) {
      m_pObject->DecRefCount();
    }
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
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
  void reset() {
    if (m_pObject) {
      NiPointer previous;
      previous.m_pObject = m_pObject;
      m_pObject = nullptr;
    }
  }
  T *m_pObject;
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
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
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
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ContainerHandle;
class ContainerMenuBase {
public:
  char menuState[0x428];
  ContainerHandle hContainerRef;
  unsigned int handleAlignment;
};
class ContainerMenu : public ContainerMenuBase {
  BSGFxShaderFXTarget* pPickpocketInfo_mc;
  unsigned int uiValueStolenFromContainer;
  bool bContainerAccessed, bAddedTempItems, bPlantedExplosiveWeapon,
      ContainerIsAnimatingOpen;

protected:
  bool PlantExplosiveWeapon(const BGSInventoryItem &arItem) throw();
};

// src: PC_PDB_2019 0x141266a70
bool ContainerMenu::PlantExplosiveWeapon(
    const BGSInventoryItem &arItem) throw() {
  float fhasPerk = 0.0f;
  NiPointer<TESObjectREFR> spcontainer;
  BSPointerHandleManagerInterface<TESObjectREFR,
                                  HandleManager>::GetSmartPointer(hContainerRef,
                                                                  spcontainer);
  if (spcontainer.m_pObject) {
    BGSObjectInstance contRefInst(
        spcontainer.m_pObject,
        spcontainer.m_pObject->spExtraList.pPtr->GetInstanceData());
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::CanPlantExplosive,
                                    pPlayer_2, &contRefInst, &fhasPerk);
    if (fhasPerk != 0.0f) {
      Actor *target = spcontainer.m_pObject->cFormType == 0x41
                          ? static_cast<Actor *>(spcontainer.m_pObject)
                          : 0;
      TESForm *object = arItem.pObject;
      TESObjectWEAP *weapon =
          object->cFormType == 0x2b ? static_cast<TESObjectWEAP *>(object) : 0;
      BGSProjectile *projectile =
          weapon && (unsigned char)(weapon->type - 10) <= 1
              ? weapon->GetProjectile(weapon->ammo, 0)
              : 0;
      if (target && projectile &&
          Projectile::SpawnProjectileInInventory(projectile, pPlayer_2,
                                                 target, weapon)) {
        char pname[260];
        const char *prefix = sActiveExplosiveDescription.uValue.str;
        BSsprintf_char_uint64(pname, sizeof(pname), "%s %s", prefix,
                      TESFullName::GetFullName(weapon));
        ExtraDataList *extra = new ExtraDataList;
        extra->SetOverrideName(pname);
        BGSInventoryItem item(weapon, extra, 1);
        TESObjectREFR_AddTemporaryInventoryItem(spcontainer.m_pObject, item);
        bAddedTempItems = true;
        bPlantedExplosiveWeapon = true;
      }
    }
  }
  return bPlantedExplosiveWeapon;
}
