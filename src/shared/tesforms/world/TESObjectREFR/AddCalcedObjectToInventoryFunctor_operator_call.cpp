#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <intrin.h>
#include "types/BGSKeyword.h"
class TESBoundObject : public TESForm {};
class TBO_InstanceData;
class ExtraDataList {
public:
  ExtraDataList() throw();
  ~ExtraDataList() throw();
  void SetLevelItemExtra(unsigned) throw();
  void SetOverrideName(const char *) throw();
  void SetModRank(unsigned) throw();
  TBO_InstanceData *GetInstanceData() const throw();
  long uiRefCount;
  char extraListData[0x24];
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  static void operator delete(void *memory) throw() {
    MemoryManager::Instance().Deallocate(memory, false);
  }
};
template <class T> struct BSTSmartPointerIntrusiveRefCount {};
template <class T,
          template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() throw() : pObject(0) {}
  BSTSmartPointer(const BSTSmartPointer &rhs) throw() : pObject(rhs.pObject) {
    if (pObject)
      _InterlockedIncrement(&pObject->uiRefCount);
  }
  ~BSTSmartPointer() throw() {
    if (pObject && !_InterlockedDecrement(&pObject->uiRefCount))
      delete pObject;
  }
  BSTSmartPointer &operator=(T *rhs) throw() {
    if (pObject != rhs) {
      if (rhs)
        _InterlockedIncrement(&rhs->uiRefCount);
      if (pObject && !_InterlockedDecrement(&pObject->uiRefCount))
        delete pObject;
      pObject = rhs;
    }
    return *this;
  }
  T *pObject;
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() {}
  ~BSScrapArray() throw() {
    if (data) {
      T *item = static_cast<T *>(data);
      for (unsigned i = 0, count = size; i < count; ++i, ++item)
        item->~T();
      Deallocate();
      size = 0;
    }
  }
};
class ContainerItemExtra {
public:
  ~ContainerItemExtra() throw();
  bool IsDefault() const throw();
  void AddToExtraDataList(BSTSmartPointer<ExtraDataList>,
                          TESBoundObject *) const throw();
  TESForm *ownerForm;
  union {
    TESForm *ownerGlobal;
    int ownerRank;
  } conditional;
  float healthMult;
};
struct KeywordChance {
  BGSKeyword *keyword;
  unsigned chance;
};
struct INSTANCE_FILTER {
  unsigned levelOverride;
  unsigned char tierStartLevel, altLevelsPerTier;
  bool epic;
  BSScrapArray<KeywordChance> keywordChances;
};
struct CALCED_OBJECT {
  TESBoundObject *object;
  const char *overrideName;
  int count;
  ContainerItemExtra itemExtra;
  INSTANCE_FILTER instanceFilter;
};
class TESLeveledList {
public:
  void CalculateCurrentFormListForRef(TESObjectREFR *,
                                      BSScrapArray<CALCED_OBJECT> &,
                                      bool) throw();
};
class TESLevItem : public TESBoundObject {
public:
  char objectData[0x68 - sizeof(TESBoundObject)];
  TESLeveledList leveledList;
};
class TBO_InstanceData {};
class TESObjectWEAP : public TESBoundObject {
public:
  class InstanceData : public TBO_InstanceData {
  public:
    char weaponProperties[0x60];
    TESLevItem *pNPCAddAmmoList;
  };
  char objectData[0x198 - sizeof(TESBoundObject)];
  InstanceData weaponData;
};
namespace BGSMod {
namespace Template {
class Items {
public:
  static bool CreateInstanceDataForObjectAndExtra(TESBoundObject &,
                                                  ExtraDataList &,
                                                  const INSTANCE_FILTER *,
                                                  bool) throw();
};
} // namespace Template
namespace Attachment {
class Mod {
public:
  static unsigned char CalculateModRank(TESForm *, Mod &,
                                        const INSTANCE_FILTER &, bool) throw();
};
} // namespace Attachment
} // namespace BGSMod
class TESObjectMISC : public TESBoundObject {
public:
  BGSMod::Attachment::Mod *GetDefaultMod() const throw();
  bool IsMod() const { return ((iFormFlags >> 7) & 1) != 0; }
};
class TESObjectREFR : public TESForm {
public:
  void MarkInventoryChanged() throw() { AddChange(0x20); }
  void AddInventoryItem(TESBoundObject *, BSTSmartPointer<ExtraDataList>,
                        unsigned, TESObjectREFR *, const INSTANCE_FILTER *,
                        const TESObjectREFR *) throw();
  struct Methods {
    void *formAndReferenceMethods[192];
    bool (*IsDead)(const TESObjectREFR *, bool);
  };
  bool Dead() const throw() {
    return (*reinterpret_cast<Methods *const *>(this))->IsDead(this, false);
  }
};
class Actor : public TESObjectREFR {};
inline Actor *AsActor(TESObjectREFR *ref) {
  return ref->cFormType == 0x41 ? static_cast<Actor *>(ref) : 0;
}
class PlayerCharacter {
public:
  class ScopedInventoryChangeMessageContext {
  public:
    bool SuppressMessages, SuppressAudio;
    ScopedInventoryChangeMessageContext(bool, bool) throw();
    ~ScopedInventoryChangeMessageContext() throw();
  };
};
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}
class AddCalcedObjectToInventoryFunctor {
public:
  TESObjectREFR &rRef;
  TESForm *pLevItemSource;
  bool bSilent;
  BSContainer::ForEachResult operator()(const CALCED_OBJECT &arObject) throw();
};
extern int BSTArray_ForEach_CALCED_OBJECT(BSScrapArray<CALCED_OBJECT> *,
                         AddCalcedObjectToInventoryFunctor &) throw();
// src: PC_PDB_2019 0x1404279d0
BSContainer::ForEachResult AddCalcedObjectToInventoryFunctor::operator()(
    const CALCED_OBJECT &arObject) throw() {
  unsigned remaining = arObject.count;
  PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(
      bSilent, false);
  if (remaining) {
    rRef.MarkInventoryChanged();
    do {
      unsigned count = remaining;
      BSTSmartPointer<ExtraDataList> extra;
      extra = new ExtraDataList;
      if (pLevItemSource)
        extra.pObject->SetLevelItemExtra(pLevItemSource->iFormID);
      if (!arObject.itemExtra.IsDefault())
        arObject.itemExtra.AddToExtraDataList(extra, arObject.object);
      bool instanced = false;
      if (arObject.object &&
          BGSMod::Template::Items::CreateInstanceDataForObjectAndExtra(
              *arObject.object, *extra.pObject, &arObject.instanceFilter,
              false)) {
        count = 1;
        instanced = true;
      }
      if (arObject.overrideName)
        extra.pObject->SetOverrideName(arObject.overrideName);
      TESObjectMISC *misc =
          arObject.object && arObject.object->cFormType == 0x23
              ? static_cast<TESObjectMISC *>(arObject.object)
              : 0;
      if (misc && misc->IsMod()) {
        BGSMod::Attachment::Mod *mod = misc->GetDefaultMod();
        if (mod)
          extra.pObject->SetModRank(BGSMod::Attachment::Mod::CalculateModRank(
              0, *mod, arObject.instanceFilter, false));
      }
      if (instanced) {
        Actor *actor = AsActor(&rRef);
        if ((!actor || !rRef.Dead()) && arObject.object->cFormType == 0x2b) {
          TESObjectWEAP::InstanceData *data =
              static_cast<TESObjectWEAP::InstanceData *>(
                  extra.pObject->GetInstanceData());
          TESLevItem *ammo = data
                                 ? data->pNPCAddAmmoList
                                 : static_cast<TESObjectWEAP *>(arObject.object)
                                       ->weaponData.pNPCAddAmmoList;
          if (ammo) {
            BSScrapArray<CALCED_OBJECT> objects;
            ammo->leveledList.CalculateCurrentFormListForRef(&rRef, objects,
                                                             false);
            AddCalcedObjectToInventoryFunctor addammo = {rRef, ammo, true};
            BSTArray_ForEach_CALCED_OBJECT(&objects, addammo);
          }
        }
      }
      rRef.AddInventoryItem(arObject.object, extra, count, 0, 0, 0);
      remaining -= count;
    } while (remaining);
  }
  return BSContainer::Continue;
}
