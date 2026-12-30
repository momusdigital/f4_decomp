// Functions of game/script/BGSGameScriptHandlePolicy in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <string.h>
#include <new>
#include "NiRefObject.h"
#include "BaseFormComponent.h"
#include "TESFileContainer.h"
#include "CHUNK_ID.h"
#include "ENUM_FORM_ID.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include <cstdint>
#include "shared/BSIntToType.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "MagicTarget.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"
#include "BSIntrusiveRefCounted.h"
#include "types/BGSInventoryItem.h"
#include "types/ActiveEffect.h"
#include "types/BGSBaseAlias.h"
#include "types/TESContainer.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/TBO_InstanceData.h"
#include "types/BSInputEnableLayer.h"

// @f4 0x1412e2370  game/script/BGSGameScriptHandlePolicy.cpp:884
namespace ns_GameScript_HandlePolicy_GetHandleForObject {
class Actor;
class ExtraDataList;
class TESBoundObject;
class TESForm;
class TESObjectREFR;
extern class BGSInventoryItem const *
TESObjectREFR_GetInventoryItem(TESObjectREFR const *self, class TESBoundObject const *apObject);
extern int BGSInventoryItem_ForEachExtraList_GameScript_FindUniqueIDVisitor(void *self, void *arFunctor);
extern unsigned short TESObjectREFR_FindNextUniqueID(TESObjectREFR const *self);
extern void TESObjectREFR_FindAndWriteStackDataForInventoryItem_TESBoundObject(TESObjectREFR *self, class TESBoundObject *apObject,
                          void *arCompareFunc, void *arWriteFunc,
                          void *apfObjCompFn, bool abAlwaysContinue);
extern void TESForm_SetFormRetainsID(TESForm *self, bool aVal);
extern class Actor *MagicTarget_GetTargetAsActor(MagicTarget *self);
extern unsigned BSUntypedPointerHandle_21_5_hNull;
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
  NiPointer(const NiPointer &other) : m_pObject(other.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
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
  NiPointer<T> get() const;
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
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static HandleType CreateHandle(T *apPtr);
  static HandleType GetHandle(T *apPtr) {
    if (apPtr && (apPtr->uiRefCount & 0x3ff) == 0) {
      HandleType hNull;
      hNull.iBits = BSUntypedPointerHandle_21_5_hNull;
      return hNull;
    }
    return CreateHandle(apPtr);
  }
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
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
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
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
      aHandle.iBits = BSUntypedPointerHandle_21_5_hNull;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class T, class H> NiPointer<T> BSPointerHandle<T, H>::get() const {
  NiPointer<T> result;
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this,
                                                                     result);
  return result;
}
class ExtraDataList {
public:
  ObjectRefHandle GetContainerReferenceHandle() const;
};
extern char GameScript_AddUniqueIDVisitor_vftable_StackDataCompareFunctor[], GameScript_AddUniqueIDVisitor_vftable_StackDataWriteFunctor[];
class BGSInventoryList {
public:
  static bool StandardObjectCompareCallbackFn(TESBoundObject *,
                                              TESBoundObject *);
};
class TESForm {
public:
  struct Methods {
    void *formMethods[50];
    TESObjectREFR *(*AsReference)(const TESForm *);
  };
  virtual ~TESForm();
  Methods *GetMethods() const {
    return *reinterpret_cast<Methods *const *>(this);
  }
  char flags[12];
  unsigned formID;
  char formType[8];
};
class Actor : public TESForm {};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xe0 - 0x30];
  TESBoundObject *pObjectReference;
  char placement[0x100 - 0xe8];
  ExtraDataList *spExtraList;
};
struct Alias {
  char aliasState[16];
  TESForm *owner;
  unsigned short id;
};
struct FindUniqueIDVisitor {
  TESObjectREFR *reference;
  enum Result { Stop, Continue };
  Result result;
  unsigned short id;
};
struct StackCompare {
  const void *methods;
};
struct StackWrite {
  const void *methods;
  bool bShouldSplitStack, bTransferEquippedToSplitStack;
};
struct AddUniqueIDVisitor : StackCompare, StackWrite {
  TESObjectREFR *reference;
  unsigned containerID;
  unsigned short id;
  bool wrote;
};
namespace GameScript {
class HandlePolicy {
public:
  virtual ~HandlePolicy();
  virtual bool HandleIsType(unsigned, unsigned __int64) const;
  virtual unsigned GetHandleType(unsigned __int64) const;
  virtual bool IsHandleLoaded(unsigned __int64) const;
  virtual bool IsHandleObjectAvailable(unsigned __int64) const;
  virtual bool ShouldAttemptToCleanHandle(unsigned __int64) const;
  virtual unsigned __int64 EmptyHandle() const;
  virtual unsigned __int64 GetHandleForObject(unsigned auiType,
                                              const void *apObject) const;
};
static inline unsigned __int64 PackHandle(unsigned form, unsigned short id,
                                          unsigned type) {
  return (static_cast<unsigned __int64>(id) << 32) | form |
         (static_cast<unsigned __int64>(type) << 48);
}
// src: PC_PDB_2019 0x1412e2370
unsigned __int64 HandlePolicy::GetHandleForObject(unsigned auiType,
                                                  const void *apObject) const {
  unsigned __int64 handle = EmptyHandle();
  if (!(auiType >= 160 && auiType <= 162) && auiType != 165) {
    if (auiType != 163) {
      if (auiType != 164) {
        if (apObject) {
          const TESForm *form = static_cast<const TESForm *>(apObject);
          TESObjectREFR *reference = form->GetMethods()->AsReference(form);
          if (reference) {
            NiPointer<TESObjectREFR> spcontainer =
                reference->spExtraList->GetContainerReferenceHandle().get();
            TESObjectREFR *container = spcontainer.m_pObject;
            if (container) {
              const BGSInventoryItem *entry =
                  TESObjectREFR_GetInventoryItem(container, reference->pObjectReference);
              if (entry) {
                FindUniqueIDVisitor kfindFunctor = {
                    reference, FindUniqueIDVisitor::Continue, 0};
                BGSInventoryItem_ForEachExtraList_GameScript_FindUniqueIDVisitor(const_cast<BGSInventoryItem *>(entry),
                              &kfindFunctor);
                if (kfindFunctor.id)
                  handle = PackHandle(container->formID, kfindFunctor.id, 1);
                else {
                  unsigned short id = TESObjectREFR_FindNextUniqueID(container);
                  unsigned containerID = container->formID;
                  AddUniqueIDVisitor kcompareAndWriteFunc;
                  kcompareAndWriteFunc.StackCompare::methods = GameScript_AddUniqueIDVisitor_vftable_StackDataCompareFunctor;
                  kcompareAndWriteFunc.StackWrite::methods = GameScript_AddUniqueIDVisitor_vftable_StackDataWriteFunctor;
                  kcompareAndWriteFunc.bShouldSplitStack = true;
                  kcompareAndWriteFunc.bTransferEquippedToSplitStack = false;
                  kcompareAndWriteFunc.reference = reference;
                  kcompareAndWriteFunc.containerID = containerID;
                  kcompareAndWriteFunc.id = id;
                  kcompareAndWriteFunc.wrote = false;
                  TESObjectREFR_FindAndWriteStackDataForInventoryItem_TESBoundObject(
                      container, reference->pObjectReference,
                      &kcompareAndWriteFunc,
                      static_cast<StackWrite *>(&kcompareAndWriteFunc),
                      reinterpret_cast<void *>(
                          &BGSInventoryList::StandardObjectCompareCallbackFn),
                      false);
                  if (kcompareAndWriteFunc.wrote) {
                    TESForm_SetFormRetainsID(reference, true);
                    handle = PackHandle(containerID, id, 1);
                  }
                }
              }
            }
          }
          if (handle == EmptyHandle())
            handle = PackHandle(form->formID, 0xffff, 0);
        }
      } else {
        if (apObject)
          handle = PackHandle(*static_cast<const unsigned *>(apObject), 0, 3);
      }
    } else {
      const ActiveEffect *effect = static_cast<const ActiveEffect *>(apObject);
      if (effect && effect->pTarget && effect->usUniqueID) {
        Actor *actor = MagicTarget_GetTargetAsActor(effect->pTarget);
        if (actor)
          handle = PackHandle(actor->formID, effect->usUniqueID, 2);
      }
    }
  } else {
    const Alias *alias = static_cast<const Alias *>(apObject);
    if (alias)
      handle = PackHandle(alias->owner->formID, alias->id, 0);
  }
  return handle;
}
} // namespace GameScript
}   // namespace ns_GameScript_HandlePolicy_GetHandleForObject

// @f4 0x1412e27a0  game/script/BGSGameScriptHandlePolicy.cpp:1030
namespace ns_GameScript_HandlePolicy_GetSaveRemappedHandle {
namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

namespace GameScript {
    struct FormIDRemapEntry {
        unsigned int savedFormID;
        unsigned int loadedFormID;
        FormIDRemapEntry* next;
    };

    class FormIDRemapTable {
    public:
        bool GetAt(unsigned int savedFormID, unsigned int& loadedFormID) const
        {
            unsigned int crc;
            BSCRC32::GenerateCRC(crc, savedFormID, 0);
            const FormIDRemapEntry* entry = FindEntry(entries, crc, savedFormID);
            const bool found = entry != nullptr;
            if (found)
                loadedFormID = entry->loadedFormID;
            return found;
        }

    private:
        const FormIDRemapEntry* FindEntry(const FormIDRemapEntry* table, unsigned int crc,
                                           const unsigned int& savedFormID) const
        {
            const FormIDRemapEntry* result = nullptr;
            if (table) {
                const FormIDRemapEntry* entry = &table[crc & (capacity - 1)];
                if (entry && entry->next) {
                    do {
                        if (entry->savedFormID == savedFormID) {
                            result = entry;
                            break;
                        }
                        entry = entry->next;
                    } while (entry && entry != terminator);
                }
            }
            return result;
        }

        char precedingCapacity[0xc];
        unsigned int capacity;
        unsigned int freeEntries;
        unsigned int lastFree;
        FormIDRemapEntry* terminator;
        char precedingEntries[8];
        FormIDRemapEntry* entries;
    };

    class HandlePolicy {
    public:
        virtual ~HandlePolicy();
        virtual bool HandleIsType(unsigned int type, uint64_t handle) const;
        virtual bool GetHandleType(uint64_t handle, unsigned int& type) const;
        virtual bool IsHandleLoaded(uint64_t handle) const;
        virtual bool IsHandleObjectAvailable(uint64_t handle) const;
        virtual bool IsHandleValid(uint64_t handle) const;
        virtual uint64_t EmptyHandle() const;
        virtual uint64_t GetHandleForObject(unsigned int type, const void* object) const;
        virtual bool HasParentHandle(uint64_t handle) const;
        virtual uint64_t GetParentHandle(uint64_t handle) const;
        virtual uint64_t GetHandleForMovedObject(uint64_t handle) const;
        virtual uint64_t GetSaveRemappedHandle(uint64_t handle) const;

    private:
        char precedingSaveRemapLock[0x68];
        mutable BSSpinLock saveRemapLock;
        FormIDRemapTable saveRemap;
    };
}

// src: PC_PDB_2019 0x1412e27a0
uint64_t GameScript::HandlePolicy::GetSaveRemappedHandle(uint64_t aSaveHandle) const
{
    uint64_t remappedHandle = EmptyHandle();
    if (static_cast<uint32_t>(aSaveHandle >> 48) == 0) {
        unsigned int remappedFormID = 0;
        bool found;
        {
            BSAutoLock<BSSpinLock> guard(saveRemapLock);
            found = saveRemap.GetAt(static_cast<unsigned int>(aSaveHandle), remappedFormID);
        }
        if (found)
            remappedHandle = (static_cast<uint64_t>(static_cast<uint16_t>(aSaveHandle >> 32)) << 32) | remappedFormID;
    }
    return remappedHandle;
}
}   // namespace ns_GameScript_HandlePolicy_GetSaveRemappedHandle

// @f4 0x1412e28c0  game/script/BGSGameScriptHandlePolicy.cpp:1058
namespace ns_GameScript_HandlePolicy_GetObjectForHandle {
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
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (bssystem/bstsmartpointer.h)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
        {
            if (!_InterlockedDecrement(&pPtr->iRefCount))
                pPtr->DeleteThis(1);
        }
    }
    T* get() const { return pPtr; }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pobject = arOther.pPtr;
        T* pprevious = pPtr;
        if (pprevious != pobject)
        {
            if (pobject)
                _InterlockedIncrement(&pobject->iRefCount);
            pPtr = pobject;
            if (pprevious && !_InterlockedDecrement(&pprevious->iRefCount))
                pprevious->DeleteThis(1);
        }
        return *this;
    }

    T* pPtr;
};

// src: PC_PDB_2019 (ActiveEffect: BSIntrusiveRefCounted at +8, the unique id at +0x8c)
class ActiveEffect
{
public:
    virtual void* DeleteThis(unsigned int auiFlags);   // Q14: slot 0, the deleting destructor called by address

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    void DecRef()
    {
        if (!_InterlockedDecrement(&iRefCount))
            delete this;
    }

    volatile long iRefCount;     // 0x08
    char cPad0C[0x8C - 0x0C];
    unsigned short usUniqueID;   // 0x8C
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor);
};

// @f4-second-body 0x1412e5b40
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& arFunctor)
{
    T* it = 0;
    if (size)
        it = static_cast<T*>(this->data);
    T* itEnd = 0;
    if (size)
        itEnd = static_cast<T*>(this->data) + size;
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (T*& iter = it; iter != itEnd; ++iter)
    {
        eResult = arFunctor(*iter);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}

namespace GameScript
{
namespace
{
// src: PC_PDB_2019 (GameScript::`anonymous namespace'::FindActiveEffectFunctor; operator() kept at 0x1412e6f30)
class FindActiveEffectFunctor
{
public:
    explicit FindActiveEffectFunctor(unsigned short ausUniqueID) : usUniqueID(ausUniqueID) {}
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& arspEffect)
    {
        if (arspEffect.pPtr && arspEffect.pPtr->usUniqueID == usUniqueID)
            spEffect = arspEffect;
        return spEffect.pPtr == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }

    unsigned short usUniqueID;              // 0x00
    BSTSmartPointer<ActiveEffect> spEffect; // 0x08
};
}
}

// src: reasoned layout (the active effect list a magic target hands out: the array, then an iteration count at +0x18)
struct ActiveEffectList
{
    BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator> kArray;   // 0x00
    char cIterating;                                                         // 0x18
};



TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);   // TESForm::GetFormByNumericID (a static member; the shared TESForm does not declare it)

// src: PC_PDB_2019 (TESQuest)
class TESQuest : public TESForm
{
public:
    BGSBaseAlias* GetAlias(unsigned int auiAliasID) const;   // 0x1405d98e0
};

// src: PC_PDB_2019 (MagicTarget; slot 7 hands out the active effect list)
class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual ActiveEffectList* GetActiveEffectList();   // slot 7 (+0x38)

    template <class F>
    void ForEachActiveEffect(F& arFunctor)
    {
        ActiveEffectList* pList = GetActiveEffectList();
        if (pList)
        {
            ++pList->cIterating;
            pList->kArray.ForEach(arFunctor);
            --pList->cIterating;
        }
    }

    void* pPostUpdateDispelList;   // 0x08
    unsigned char ucFlags;         // 0x10
};


// src: PC_PDB_2019 (Actor: TESObjectREFR, then MagicTarget at +0x110)
class Actor : public TESObjectREFR, public MagicTarget
{
};

// src: PC_PDB_2019 (BSInputEnableLayer: deleted through the memory manager when its count reaches zero)
class BSInputEnableLayer
{
public:
    unsigned int IncRef();
    unsigned int DecRef();   // 0x141b22460
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    unsigned int uiRefCount;   // 0x00
};

// The layer's smart pointer: the layer's count is dropped out of line, and the layer is freed when it reaches zero.
template <>
class BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        BSInputEnableLayer* pLayer = pPtr;
        if (pLayer && pLayer->DecRef() == 0)
            delete pLayer;
    }
    BSInputEnableLayer* get() const { return pPtr; }

    BSInputEnableLayer* pPtr;
};

// src: PC_PDB_2019 (BSInputEnableManager)
class BSInputEnableManager
{
public:
    static BSInputEnableManager* GetSingleton();
    bool GetLayer(unsigned int auiLayerID, BSTSmartPointer<BSInputEnableLayer>& arpLayer);   // 0x141b20b70
};

extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;   // BSInputEnableManager::pinstanceS
inline BSInputEnableManager* BSInputEnableManager::GetSingleton() { return BSTSingletonSDMBase_pinstanceS_BSInputEnableManager; }

namespace GameScript
{
namespace
{
TESObjectREFR* GetInventoryObjectRefr(unsigned short ausUniqueID, unsigned int auiContainerID);   // 0x1412e4cf0
}
}

inline Actor* AsActor(TESForm* apForm) { return apForm->cFormType == 0x41 ? static_cast<Actor*>(apForm) : 0; }

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::IObjectHandlePolicy)
class IObjectHandlePolicy
{
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const = 0;
    virtual void* GetObjectForHandle(unsigned int auiType, unsigned __int64 auiHandle) const = 0;
};
}

namespace GameScript
{
// src: PC_PDB_2019 (GameScript::HandlePolicy)
class HandlePolicy : public BSScript::IObjectHandlePolicy
{
public:
    virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const;
    virtual void* GetObjectForHandle(unsigned int auiType, unsigned __int64 auiHandle) const;
};
}

// src: PC_PDB_2019 0x1412e28c0
void* GameScript::HandlePolicy::GetObjectForHandle(unsigned int auiType, unsigned __int64 auiHandle) const
{
    void* pobject = 0;
    if (HandleIsType(auiType, auiHandle))
    {
        const unsigned short usHandleType = static_cast<unsigned short>(auiHandle >> 48);
        if (usHandleType == 0)
        {
            const unsigned int uiFormID = static_cast<unsigned int>(auiHandle);
            const unsigned short usAliasID = static_cast<unsigned short>(auiHandle >> 32);
            if ((auiType >= 0xa0 && auiType <= 0xa2) || auiType == 0xa5)
            {
                TESForm* pform = TESForm_GetFormByNumericID(uiFormID);
                if (pform && pform->cFormType == 0x50 && usAliasID != 0xffff)
                    pobject = static_cast<TESQuest*>(pform)->GetAlias(usAliasID);
            }
            else if (auiType != 0xa3 && auiType != 0xa4)
            {
                pobject = TESForm_GetFormByNumericID(uiFormID);
            }
        }
        else if (usHandleType == 1)
        {
            pobject = GetInventoryObjectRefr(static_cast<unsigned short>(auiHandle >> 32), static_cast<unsigned int>(auiHandle));
        }
        else if (usHandleType == 2)
        {
            const unsigned short usUniqueID = static_cast<unsigned short>(auiHandle >> 32);
            TESForm* pform = TESForm_GetFormByNumericID(static_cast<unsigned int>(auiHandle));
            Actor* pactor = 0;
            if (pform)
                pactor = pform->cFormType == 0x41 ? static_cast<Actor*>(pform) : 0;
            if (pactor)
            {
                FindActiveEffectFunctor kfunctor(usUniqueID);
                pactor->ForEachActiveEffect(kfunctor);
                pobject = kfunctor.spEffect.get();
            }
        }
        else if (usHandleType == 3)
        {
            BSTSmartPointer<BSInputEnableLayer> pinputLayer;
            if (BSInputEnableManager::GetSingleton()->GetLayer(static_cast<unsigned int>(auiHandle), pinputLayer))
                pobject = pinputLayer.get();
        }
    }
    return pobject;
}
}   // namespace ns_GameScript_HandlePolicy_GetObjectForHandle

// @f4 0x1412e2a90  game/script/BGSGameScriptHandlePolicy.cpp:1103
namespace ns_GameScript_HandlePolicy_PersistHandle {
struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

namespace BSCRC32
{
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *&aData, aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const TLookup& aKey, const TStored& aValue) : Key(aKey), Value(aValue) {}
    TLookup Key;
    TStored Value;
};

template <class TLookup, class TStored, template <class, class> class TKVStorage>
struct BSTScatterTableEntry : public TKVStorage<TLookup, TStored>
{
    BSTScatterTableEntry(const TLookup& aKey, const TStored& aValue, BSTScatterTableEntry* apNext)
        : TKVStorage<TLookup, TStored>(aKey, aValue), pNext(apNext)
    {
    }
    TStored& QValue() { return this->Value; }
    const TLookup& QKey() const { return this->Key; }
    const TStored& QValue() const { return this->Value; }

    BSTScatterTableEntry* pNext;
};


template <class TLookup, class TStored, template <class, class> class TKVStorage, class THashPolicy, class TAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TKVStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const ValueType&) {}
    };

    unsigned int HashToIndex(unsigned int auiHash) const { return auiHash & (uiSize - 1); }

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = apTable + HashToIndex(aHashValue);
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    EntryType* GetNewEntry(EntryType* apTable);

    template <class TFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, TFunctor& arPreviousValueHandler);

    template <class TFunctor>
    __forceinline bool RemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, TFunctor& arFunctor)
    {
        if (!apTable)
            return false;
        EntryType* pEntry = apTable + HashToIndex(auiHashValue);
        if (!pEntry->pNext)
            return false;
        EntryType* pPrev = 0;
        do
        {
            if (pEntry->QKey() == aKey)
            {
        arFunctor(pEntry->QValue());
        EntryType* pNext = pEntry->pNext;
        if (pNext == pTerminator)
        {
            if (pPrev)
                pPrev->pNext = pTerminator;
            pEntry->pNext = 0;
        }
        else
        {
            pEntry->pNext = 0;
            memcpy_s(pEntry, sizeof(EntryType), pNext, sizeof(EntryType));
            pNext->pNext = 0;
        }
        ++uiFree;
        return true;
            }
            pPrev = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pTerminator);
        return false;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// @f4-second-body 0x1412e6640
template <class TTraits>
template <class TFunctor>
bool BSTScatterTableKernel<TTraits>::SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, TFunctor& arPreviousValueHandler)
{
    if (!apTable)
        return false;

    EntryType* pBucket = apTable + HashToIndex(auiHashValue);
    if (!pBucket->pNext)
    {
        new (pBucket) EntryType(aKey, aValue, pTerminator);
        --uiFree;
        return true;
    }

    EntryType* pCurr = pBucket;
    do
    {
        if (pCurr->QKey() == aKey)
        {
            arPreviousValueHandler(pCurr->QValue());
            pCurr->QValue() = aValue;
            return true;
        }
        pCurr = pCurr->pNext;
    } while (pCurr != pTerminator);

    EntryType* pFree = GetNewEntry(apTable);
    if (!pFree)
        return false;

    EntryType* pHome = apTable + HashToIndex(this->Hash(pBucket->QKey()));
    if (pBucket == pHome)
    {
        new (pFree) EntryType(aKey, aValue, pBucket->pNext);
        pBucket->pNext = pFree;
    }
    else
    {
        EntryType* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;

        memcpy_s(pFree, sizeof(EntryType), pBucket, sizeof(EntryType));
        pPrev->pNext = pFree;

        new (pBucket) EntryType(aKey, aValue, pTerminator);
    }
    return true;
}

template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = KernelType::GetAt(pTable, this->Hash(aKey), aKey);
        bool bFound = (pEntry != 0);
        if (bFound) aValue = pEntry->QValue();
        return bFound;
    }

    template <class TFunctor>
    __forceinline bool SetAtImpl(const KeyType& aKey, const ValueType& aValue, TFunctor& arPreviousValue)
    {
        unsigned int uiHash = this->Hash(aKey);
        while (!KernelType::SetAt(pTable, uiHash, aKey, aValue, arPreviousValue))
            Rehash();
        return true;
    }

    template <class TFunctor>
    __forceinline bool RemoveAtImpl(const KeyType& aKey, TFunctor& arFunctor)
    {
        return KernelType::RemoveAt(pTable, this->Hash(aKey), aKey, arFunctor);
    }

private:
    void Rehash();

public:
    EntryType* pTable;
};

template <class TLookup, class TStored, template <class, class> class TKVStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TKVStorage, THashPolicy<TLookup>,
                                                                         TAllocator<BSTScatterTableEntry<TLookup, TStored, TKVStorage> >, uiMinSize> >
{
};

template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy,
                                                       BSTScatterTableHeapAllocator, 8>
{
};

template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::TableType TableType;

    bool GetAt(const KeyType& aKey, ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
    __forceinline bool SetAt(const KeyType& aKey, const ValueType& aValue)
    {
        typename TableType::KernelType::NoOpPreviousValueFunctor functor;
        return this->SetAtImpl(aKey, aValue, functor);
    }
    __forceinline bool RemoveAt(const KeyType& aKey)
    {
        typename TableType::KernelType::NoOpPreviousValueFunctor functor;
        return this->RemoveAtImpl(aKey, functor);
    }
};

template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

namespace BSScript
{
    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const = 0;
    };
}

namespace GameScript
{
    class HandlePolicy : public BSScript::IObjectHandlePolicy
    {
    public:
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const;
        virtual void PersistHandle(unsigned __int64 auiHandle);

        BSSpinLock kPersistLock;                                                              // 0x08
        BSTHashMap<unsigned __int64, unsigned int, BSTDefaultScatterTable> kPersistRefCount;  // 0x10
        BSTHashMap<unsigned __int64, bool, BSTDefaultScatterTable> kQueuedPromotes;           // 0x40
        BSSpinLock RemapLock;                                                                 // 0x70
        BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> ChangedFormIDs;        // 0x78
    };
}

// src: PC_PDB_2019 0x1412e2a90
void GameScript::HandlePolicy::PersistHandle(unsigned __int64 auiHandle)
{
    if (HandleIsType(0x40, auiHandle) || HandleIsType(0xa4, auiHandle))
    {
        MemoryContextScope kmemContext(0x12);
        BSAutoLock<BSSpinLock> klock(kPersistLock);
        unsigned int uirefCount = 0;
        if (!kPersistRefCount.GetAt(auiHandle, uirefCount) || uirefCount == 0)
        {
            bool bQueued;
            if (kQueuedPromotes.GetAt(auiHandle, bQueued) && !bQueued)
                kQueuedPromotes.RemoveAt(auiHandle);
            else
                kQueuedPromotes.SetAt(auiHandle, true);
        }
        if (uirefCount == 0xFFFFFFFF) uirefCount = 1; else ++uirefCount;
 kPersistRefCount.SetAt(auiHandle, uirefCount);
    }
}
}   // namespace ns_GameScript_HandlePolicy_PersistHandle

// @f4 0x1412e37c0  game/script/BGSGameScriptHandlePolicy.cpp:1375
namespace ns_GameScript_HandlePolicy_GetInventoryObjOrFormFromHandle {
class TESObjectREFR;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk32();
    virtual TESObjectREFR* AsReference();
};

class ObjectRefHandle
{
public:
    uint32_t handle;
    ObjectRefHandle(const ObjectRefHandle& other) : handle(other.handle) {}
};

extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

class ExtraDataList
{
public:
    ObjectRefHandle GetContainerReferenceHandle();
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long refCount;
    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm
{
public:
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRef;
    uint8_t pad30[0xb0];
    TESForm* baseObject;        // +0xe0
    uint8_t padE8[0x18];
    ExtraDataList* extraList;   // +0x100
};

struct RawRefPtr
{
    TESObjectREFR* object;
    RawRefPtr() : object(0) {}
};

struct ReferencePointer
{
    TESObjectREFR* object;
    ReferencePointer(TESObjectREFR* p = 0) : object(p) {}
    ~ReferencePointer() { if (object) object->handleRef.DecRef(); }
};

class InventoryItem;
struct FindStackFunctor
{
    TESObjectREFR* reference;
    uint32_t unk08;
    uint16_t stackID;
    FindStackFunctor(TESObjectREFR* r) : reference(r), unk08(1), stackID(0) {}
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& handle, RawRefPtr& reference);
InventoryItem* TESObjectREFR_GetInventoryItem(TESObjectREFR* container, TESForm* object);
void BGSInventoryItem_ForEachExtraList_GameScript_FindUniqueIDVisitor(InventoryItem* item, FindStackFunctor& functor);

static inline TESObjectREFR* ResolveHandle(const ObjectRefHandle& handle)
{
    RawRefPtr tmp;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, tmp);
    return tmp.object;
}

namespace GameScript
{
class HandlePolicy
{
public:
    virtual ~HandlePolicy();
    virtual bool HandleIsType(uint32_t type, uint64_t handle);
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual TESForm* GetObjectForHandle(uint32_t type, uint64_t handle);

    void GetInventoryObjOrFormFromHandle(uint64_t ahCObj, TESObjectREFR*& arpContainer, uint16_t& arusUniqueID, TESForm*& arpForm);
};
}

// src: PC_PDB_2019 0x1412e37c0
void GameScript::HandlePolicy::GetInventoryObjOrFormFromHandle(uint64_t ahCObj, TESObjectREFR*& arpContainer, uint16_t& arusUniqueID, TESForm*& arpForm)
{
        arpContainer = 0;
    arusUniqueID = 0;
    arpForm = 0;
    if (!HandleIsType(0, ahCObj))
        return;
    if (static_cast<uint32_t>(ahCObj >> 48) == 1)
    {
        uint16_t index = static_cast<uint16_t>(ahCObj >> 32);
        TESForm* found = TESForm_GetFormByNumericID(static_cast<uint32_t>(ahCObj));
        TESObjectREFR* reference = found ? found->AsReference() : 0;
        arpContainer = reference;
        if (reference)
            arusUniqueID = index;
        return;
    }
    TESForm* handleObject = GetObjectForHandle(0, ahCObj);
    arpForm = handleObject;
    TESObjectREFR* reference = handleObject ? handleObject->AsReference() : 0;
    ObjectRefHandle ownerHandle = reference ? ObjectRefHandle(reference->extraList->GetContainerReferenceHandle()) : BSUntypedPointerHandle_21_5_hNull;
    ReferencePointer spcontainer(ResolveHandle(ownerHandle));
    if (spcontainer.object && reference)
    {
        InventoryItem* item = TESObjectREFR_GetInventoryItem(spcontainer.object, reference->baseObject);
        if (item)
        {
            FindStackFunctor findFunctor(reference);
            BGSInventoryItem_ForEachExtraList_GameScript_FindUniqueIDVisitor(item, findFunctor);
            arusUniqueID = findFunctor.stackID;
            if (findFunctor.stackID)
            {
                arpContainer = spcontainer.object;
                arpForm = 0;
            }
        }
    }
}
}   // namespace ns_GameScript_HandlePolicy_GetInventoryObjOrFormFromHandle

// @f4 0x1412e3960  game/script/BGSGameScriptHandlePolicy.cpp:1429
namespace ns_GameScript_HandlePolicy_GetInventoryObjFromHandle {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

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
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}

    Handle kHandle;
};




class TESFile;
class TESBoundObject;
class TESObjectREFR;
template <class T0, class T1> struct BSTDefaultScatterTable;
template <class T0, class T1, template <class, class> class T2> class BSTHashMap;

// src: PC_PDB_2019 (TESForm, 0x20 bytes; its virtual functions up to IsReference, named as in the shared TESForm.h.
// Overloaded virtual functions are laid out in reverse order, so the non-const IsReference is declared first to sit at +0x198)
class TESForm : public BaseFormComponent
{
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile * __formal);
    virtual bool LoadPartial(TESFile * __formal);
    virtual bool LoadEdit(TESFile * apFile);
    virtual TESForm * CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm *,TESForm *,BSTDefaultScatterTable> * apCopyMap);
    virtual bool AddChange(int aiChangeFlags);
    virtual void RemoveChange(int aiChangeFlags);
    virtual bool CheckSaveGame(BGSSaveFormBuffer * __formal) const;
    virtual void unresolved_vfunc_16();
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer * apBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer * __formal);
    virtual void Revert(BGSLoadFormBuffer * __formal);
    virtual void InitItemImpl();
    virtual TESFile * GetRevertFile() const;
    virtual TESFile * GetDescriptionOwnerFile() const;
    virtual ENUM_FORM_ID GetSavedFormType() const;
    virtual void GetFormDetailedString(char * apDest, unsigned int auiSize) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(TBO_InstanceData const * __formal) const;
    virtual bool IsHeadingMarker() const;
    virtual bool IsHeadtrackMarker() const;
    virtual bool GetDangerous() const;
    virtual bool QHasCurrents() const;
    virtual bool GetObstacle() const;
    virtual bool QIsLODLandObject() const;
    virtual bool GetOnLocalMap() const;
    virtual bool GetMustUpdate() const;
    virtual void SetOnLocalMap(bool abVal);
    virtual bool GetIgnoredBySandbox() const;
    virtual void SetDelete(bool abDeleted);
    virtual void SetAltered(bool abAltered);
    virtual void SaveObjectBound();
    virtual void LoadObjectBound(TESFile * __formal);
    virtual void SavePreviewTransform(CHUNK_ID __formal);
    virtual void LoadPreviewTransform(TESFile * __formal);
    virtual bool IsBoundObject() const;
    virtual bool IsObject() const;
    virtual bool IsMagicItem() const;
    virtual bool IsWater() const;
    virtual TESObjectREFR* IsReference();   // +0x198
    virtual const TESObjectREFR* IsReference() const;   // +0x190

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char pad_001b[0x5];
};

TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);   // TESForm::GetFormByNumericID

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR> GetContainerReferenceHandle() const;
};

namespace GameScript
{
    namespace
    {
        struct FindUniqueIDVisitor;
    }
}

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachExtraList(F& arFunctor) const;
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20, its base object at 0xe0, its extra data at 0x100)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    const BGSInventoryItem* GetInventoryItem(const TESBoundObject* apObject) const;
    TESBoundObject* GetObjectReference() const { return pObjectReference; }

    char cData030[0xb0];
    TESBoundObject* pObjectReference;   // 0xe0
    char cData0E8[0x18];
    ExtraDataList* pExtraList;          // 0x100
};

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arspRefr) throw();

// The reference a handle names, kept alive while the pointer is held.
inline NiPointer<TESObjectREFR> GetSmartPointer(const BSPointerHandle<TESObjectREFR>& arHandle)
{
    NiPointer<TESObjectREFR> spRefr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(arHandle, spRefr);
    return spRefr;
}   // BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer

namespace GameScript
{
    namespace
    {
        // Finds the unique ID of the inventory stack that holds a reference.
        struct FindUniqueIDVisitor
        {
            TESObjectREFR* pRefr;
            BSContainer::ForEachResult eResult;
            unsigned short usUniqueID;
        };

        TESObjectREFR* GetInventoryObjectRefr(unsigned short ausInventoryID, unsigned int auiContainerID);
    }

    // src: PC_PDB_2019 (GameScript::HandlePolicy; its virtual functions up to GetObjectForHandle)
    class HandlePolicy
    {
    public:
        virtual ~HandlePolicy();
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 ahCObj) const;
        virtual void unresolved_vfunc_02();
        virtual void unresolved_vfunc_03();
        virtual void unresolved_vfunc_04();
        virtual void unresolved_vfunc_05();
        virtual void unresolved_vfunc_06();
        virtual void unresolved_vfunc_07();
        virtual void unresolved_vfunc_08();
        virtual void unresolved_vfunc_09();
        virtual void unresolved_vfunc_10();
        virtual void unresolved_vfunc_11();
        virtual void* GetObjectForHandle(unsigned int auiType, unsigned __int64 ahCObj) const;

        void GetInventoryObjFromHandle(unsigned __int64 ahCObj, TESObjectREFR*& arpContainer, unsigned short& arusUniqueID, TESObjectREFR*& arpInWorldREFR);
    };

    // The container, inventory ID and reference of an inventory object's script handle: an inventory handle (type
    // 1 in its top 16 bits) holds the container's form ID and the inventory ID; any other names the reference itself.
    // src: PC_PDB_2019 0x1412e3960
    void HandlePolicy::GetInventoryObjFromHandle(unsigned __int64 ahCObj, TESObjectREFR*& arpContainer, unsigned short& arusUniqueID, TESObjectREFR*& arpInWorldREFR)
    {
        arpContainer = 0;
        arusUniqueID = 0;
        arpInWorldREFR = 0;
        if (HandleIsType(0x40, ahCObj))
        {
            if ((unsigned int)(ahCObj >> 48) == 1)
            {
                const unsigned int uiContainerID = (unsigned int)ahCObj;
                const unsigned short usInventoryID = (unsigned short)(ahCObj >> 32);
                TESForm* pForm = TESForm_GetFormByNumericID(uiContainerID);
                arpContainer = pForm ? pForm->IsReference() : 0;
                if (arpContainer)
                {
                    arusUniqueID = usInventoryID;
                    arpInWorldREFR = GetInventoryObjectRefr(usInventoryID, uiContainerID);
                }
            }
            else
            {
                arpInWorldREFR = static_cast<TESObjectREFR*>(GetObjectForHandle(0x40, ahCObj));
                if (arpInWorldREFR)
                {
                    NiPointer<TESObjectREFR> spcontainer(GetSmartPointer(arpInWorldREFR->pExtraList->GetContainerReferenceHandle()));
                    if (spcontainer)
                    {
                        const BGSInventoryItem* pItem = spcontainer->GetInventoryItem(arpInWorldREFR->GetObjectReference());
                        if (pItem)
                        {
                            FindUniqueIDVisitor findFunctor = { arpInWorldREFR, BSContainer::Continue, 0 };
                            pItem->ForEachExtraList(findFunctor);
                            arusUniqueID = findFunctor.usUniqueID;
                            if (arusUniqueID)
                                arpContainer = spcontainer;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_GameScript_HandlePolicy_GetInventoryObjFromHandle

// @f4 0x1412e3ad0  game/script/BGSGameScriptHandlePolicy.cpp:1476
namespace ns_GameScript_HandlePolicy_TemporaryPersistHandle {
typedef unsigned __int64 Handle;
struct Overwrite {};
extern void BSCRC32_GenerateCRC_uint64(unsigned *, Handle, unsigned);
extern __declspec(thread) unsigned etMemContextS;
template <class V> struct Record {
  Handle key;
  V value;
  Record *next;
};
template <class V> struct RegistryMap {
  typedef Record<V> Entry;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  unsigned hash(Handle key) const {
    unsigned code;
    BSCRC32_GenerateCRC_uint64(&code, key, 0);
    return code;
  }
  bool lookup(Handle key, V &value) const {
    unsigned code = hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (code & (capacity - 1));
      if (e && e->next)
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
    }
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};
typedef RegistryMap<unsigned> Counts;
typedef RegistryMap<bool> Flags;
extern bool BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy(Counts *, Counts::Entry *, unsigned, const Handle &,
                          const unsigned &, const Overwrite &);
extern void BSTScatterTableBase_Rehash_uint64_uint(Counts *);
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  void restore() { etMemContextS = previous; }
};
struct ScopedLock {
  BSSpinLock *guard;
  explicit ScopedLock(BSSpinLock &lock) : guard(&lock) { lock.Lock(); }
  ~ScopedLock() {
    if (guard)
      guard->Unlock();
  }
};
template <class T> struct HandleMap {
  void *policy;
  T table;
};
extern void GameScript_PersistObject(Handle);
namespace GameScript {
class HandlePolicy {
public:
  virtual ~HandlePolicy();
  virtual bool HandleIsType(unsigned, Handle) const;
  BSSpinLock kPersistLock;
  HandleMap<Counts> kPersistRefCount;
  HandleMap<Flags> kQueuedPromotes;
  void TemporaryPersistHandle(Handle);
};
} // namespace GameScript
// src: PC_PDB_2019 0x1412e3ad0
void GameScript::HandlePolicy::TemporaryPersistHandle(Handle auiHandle) {
  const Handle handle = auiHandle;
  if (!HandleIsType(64, handle) && !HandleIsType(164, handle))
    return;
  MemoryContext context(18);
  {
    ScopedLock guard(kPersistLock);
    unsigned foundCount = 0;
    unsigned uirefCount = 0;
    Counts &counts = kPersistRefCount.table;
    if (!counts.lookup(handle, foundCount) || (uirefCount = foundCount) == 0) {
      Flags &flags = kQueuedPromotes.table;
      bool queued;
      if (flags.lookup(handle, queued)) {
        unsigned code = flags.hash(handle);
        if (flags.entries) {
          Flags::Entry *e = flags.entries + (code & (flags.capacity - 1));
          if (e->next) {
            Flags::Entry *previous = 0;
            do {
              if (e->key == handle) {
                Flags::Entry *next = e->next;
                if (next == flags.sentinel) {
                  if (previous)
                    previous->next = flags.sentinel;
                  e->next = 0;
                } else {
                  e->next = 0;
                  memcpy_s(e, sizeof(*e), next, sizeof(*next));
                  next->next = 0;
                }
                ++flags.freeCount;
                break;
              }
              previous = e;
              e = e->next;
            } while (e != flags.sentinel);
          }
        }
      }
    }
    if (!foundCount) {
      uirefCount = ~0u;
      unsigned hash = counts.hash(handle);
      Overwrite overwrite;
      while (!BSTScatterTableKernel_SetAt_BGSGameScriptHandlePolicy(&counts, counts.entries, hash, auiHandle,
                            uirefCount, overwrite))
        BSTScatterTableBase_Rehash_uint64_uint(&counts);
      GameScript_PersistObject(handle);
    }
  }
  context.restore();
}
}   // namespace ns_GameScript_HandlePolicy_TemporaryPersistHandle

// @f4 0x1412e3de0  game/script/BGSGameScriptHandlePolicy.cpp:1510
namespace ns_GameScript_HandlePolicy_UpdatePersistence {
extern __declspec(thread) unsigned int etMemContextS;

// src: PC_PDB_2019 (the thread's memory context, saved and set for the scope)
class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

namespace BSContainer {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult { kStop = 0, kContinue = 1 };
}

extern char BSTScatterTableKernel_deadbeef_uint64_bool;   // the end-of-chain marker of an empty scatter table

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}


template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {};

template <class E>
struct BSTScatterTableHeapAllocator {
    BSTScatterTableHeapAllocator() : entries(0) {}

    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

// src: PC_PDB_2019 (BSTScatterTableKernel: the chained table itself)
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Entry Entry;

    BSTScatterTableKernel() : size(0), freeCount(0), lastFree(0), sentinel(reinterpret_cast<Entry*>(&BSTScatterTableKernel_deadbeef_uint64_bool)) {}

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// src: PC_PDB_2019 (BSTScatterTableBase)
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef typename Traits::Entry Entry;

    bool empty() const { return this->size - this->freeCount == 0; }

    template <class T>
    static void SwapValues(T& a, T& b)
    {
        T t = a;
        a = b;
        b = t;
    }
    void Swap(BSTScatterTableBase* apOther)
    {
        SwapValues(apOther->size, this->size);
        SwapValues(apOther->freeCount, this->freeCount);
        SwapValues(apOther->lastFree, this->lastFree);
        SwapValues(apOther->sentinel, this->sentinel);
        SwapValues(apOther->entries, this->entries);
    }

    template <class F>
    __forceinline void Clear(F& arFunctor)
    {
        Entry* pentry = this->entries;
        if (pentry) {
            uint32_t uiCount = this->size;
            while (uiCount) {
                --uiCount;
                if (pentry->next) {
                    arFunctor(pentry->first, pentry->second);
                    pentry->next = 0;
                }
                ++pentry;
            }
        } else {
            this->size = 0;
        }
        this->freeCount = this->size;
        this->lastFree = this->size;
    }

protected:
    ~BSTScatterTableBase();   // 0x1412e6d20

    template <class F>
    void ConditionalRemoveImpl(F& arFunctor);
};

struct BSTHashMapBase {
    uint64_t unk00;
};

// src: PC_PDB_2019 (BSTHashMap<K,V,BSTDefaultScatterTable>)
template <class K, class V>
class BSTHashMap : public BSTHashMapBase,
                   public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
                       BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > {
public:
    void Swap(BSTHashMap& arOther) { BSTScatterTableBase::Swap(&arOther); }

    template <class F>
    void ConditionalRemove(F& arFunctor) { this->ConditionalRemoveImpl(arFunctor); }
};

namespace BSScript {
// src: PC_PDB_2019 (BSScript::IObjectHandlePolicy)
class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
};
}

namespace GameScript {
namespace {
bool PersistObject(unsigned __int64 auiHandle);
bool ReleaseObject(unsigned __int64 auiHandle);

// src: PC_PDB_2019 (GameScript::`anonymous namespace'::HandlePromoteFunctor)
class HandlePromoteFunctor {
public:
    bool operator()(const unsigned __int64& akHandle, const bool& abValue) { return abValue ? PersistObject(akHandle) : ReleaseObject(akHandle); }
};

// src: PC_PDB_2019 (GameScript::`anonymous namespace'::MergeHandlePromoteFunctor; operator() is 0x1412e7130)
class MergeHandlePromoteFunctor {
public:
    MergeHandlePromoteFunctor(BSTHashMap<unsigned __int64, bool>& arQueuedPromotes) : rQueuedPromotes(arQueuedPromotes) {}
    BSContainer::ForEachResult operator()(unsigned __int64 auiHandle, bool abPromote);

    BSTHashMap<unsigned __int64, bool>& rQueuedPromotes;
};
}

}


void BSTScatterTableKernel_NoOpFunctor_uint64_bool(unsigned __int64* apKey, bool* apValue);   // unnamed: destroys one key/value pair

// @f4-second-body 0x1412e6d20
template <class Traits>
BSTScatterTableBase<Traits>::~BSTScatterTableBase()
{
    Entry* pentry = this->entries;
    if (pentry) {
        uint32_t uiCount = this->size;
        while (uiCount) {
            --uiCount;
            if (pentry->next) {
                BSTScatterTableKernel_NoOpFunctor_uint64_bool(&pentry->first, &pentry->second);
                pentry->next = 0;
            }
            ++pentry;
        }
        MemoryManager::Instance().Deallocate(this->entries, false);
        this->size = 0;
        this->freeCount = 0;
        this->entries = 0;
        this->lastFree = 0;
    } else {
        this->size = 0;
        this->freeCount = 0;
        this->lastFree = 0;
    }
}

// @f4-second-body 0x1412e5940
template <class Traits>
template <class F>
void BSTScatterTableBase<Traits>::ConditionalRemoveImpl(F& arFunctor)
{
    Entry* pentry = 0;
    Entry* plast = 0;
    Entry* ptable = this->entries;
    if (ptable) {
        pentry = ptable;
        plast = ptable + this->size;
        while (pentry < plast && !pentry->next)
            ++pentry;
    }
    Entry* pend = ptable ? ptable + this->size : 0;
    while (pentry != pend) {
        if (arFunctor(pentry->first, pentry->second)) {
            Entry* pnext = pentry->next;
            if (pnext) {
                Entry* pvictim;
                if (pnext == this->sentinel) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, pentry->first, 0);
                    Entry* phome = this->entries + (uiHash & (this->size - 1));
                    if (phome != pentry) {
                        while (phome->next != pentry)
                            phome = phome->next;
                        phome->next = this->sentinel;
                    }
                    pvictim = pentry;
                    ++pentry;
                } else {
                    pentry->first = pnext->first;
                    pentry->second = pnext->second;
                    pentry->next = pnext->next;
                    pvictim = pnext;
                    if (pvictim < pentry)
                        ++pentry;
                }
                pvictim->next = 0;
                ++this->freeCount;
            }
        } else {
            ++pentry;
        }
        while (pentry < plast && !pentry->next)
            ++pentry;
    }
}

namespace GameScript {
// src: PC_PDB_2019 (GameScript::HandlePolicy, 0xa8 bytes)
class HandlePolicy : public BSScript::IObjectHandlePolicy {
public:
    void UpdatePersistence();

    BSSpinLock kPersistLock;                                   // 0x08
    BSTHashMap<unsigned __int64, unsigned int> kPersistRefCount;   // 0x10
    BSTHashMap<unsigned __int64, bool> kQueuedPromotes;        // 0x40
    BSSpinLock RemapLock;                                      // 0x70
    BSTHashMap<unsigned int, unsigned int> ChangedFormIDs;     // 0x78
};
}

// src: PC_PDB_2019 0x1412e3de0
void GameScript::HandlePolicy::UpdatePersistence()
{
    AutoMemContext kmemContext(0x12);
    BSTHashMap<unsigned __int64, bool> kprocessingPromotes;
    {
        BSAutoLock<BSSpinLock> klock(kPersistLock);
        kQueuedPromotes.Swap(kprocessingPromotes);
    }

    HandlePromoteFunctor promoteFunctor;
    kprocessingPromotes.ConditionalRemove(promoteFunctor);

    if (!kprocessingPromotes.empty())
    {
        BSAutoLock<BSSpinLock> klock(kPersistLock);
        if (kQueuedPromotes.empty())
        {
            kprocessingPromotes.Swap(kQueuedPromotes);
        }
        else
        {
            MergeHandlePromoteFunctor mergePromoteFunctor(kQueuedPromotes);
            kprocessingPromotes.Clear(mergePromoteFunctor);
        }
    }
}
}   // namespace ns_GameScript_HandlePolicy_UpdatePersistence

// @f4 0x1412e3fc0  game/script/BGSGameScriptHandlePolicy.cpp:1554
namespace ns_GameScript_HandlePolicy_DropAllPersistenceData {
typedef unsigned __int64 Handle;
extern __declspec(thread) unsigned etMemContextS;

extern unsigned int BSInputEnableLayer_DecRef(BSInputEnableLayer *self) throw();
struct MemoryManager {
  void UpdateInitState(unsigned *) throw();
  void Deallocate(void *, bool) throw();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;

template <class V> struct Record {
  Handle key;
  V value;
  Record *next;
};
template <class V> struct RegistryMap {
  typedef Record<V> Entry;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  template <class F> void Clear(F aFunctor) {
    if (entries) {
      Entry *e = entries;
      unsigned n = capacity;
      while (n--) {
        if (e->next) {
          aFunctor(e->key, e->value);
          e->next = 0;
        }
        ++e;
      }
    } else {
      capacity = 0;
    }
    freeCount = capacity;
    lastFree = capacity;
  }
};
extern void BSTScatterTableKernel_NoOpFunctor_uint64_bool(const Handle &, const bool &) throw();
extern void BSTScatterTableKernel_NoOpFunctor_uint64_uint(const Handle &, const unsigned &) throw();

template <class T> struct HandleMap {
  void *policy;
  T table;
};
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  void restore() { etMemContextS = previous; }
};
template <class T> struct BSTSmartPointer {
  T *ptr;
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p && !BSInputEnableLayer_DecRef(p)) {
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_Instance_cbuffer.UpdateInitState(&MemoryManager_Instance_uiinitFence);
      MemoryManager_Instance_cbuffer.Deallocate(p, false);
    }
  }
};
template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  __forceinline void Clear() {
    if (data) {
      T *items = static_cast<T *>(data);
      unsigned n = size;
      for (unsigned i = 0; i < n; ++i)
        items[i].~T();
      Deallocate();
      size = 0;
    }
  }
};
extern BSTArray<BSTSmartPointer<BSInputEnableLayer> > GameScript_kPersistedInputLayers;

namespace GameScript {
class HandlePolicy {
public:
  virtual ~HandlePolicy();
  BSSpinLock kPersistLock;
  HandleMap<RegistryMap<unsigned> > kPersistRefCount;
  HandleMap<RegistryMap<bool> > kQueuedPromotes;
  void DropAllPersistenceData();
};
} // namespace GameScript

// src: PC_PDB_2019 0x1412e3fc0
void GameScript::HandlePolicy::DropAllPersistenceData() {
  MemoryContext context(18);
  {
    BSAutoLock<BSSpinLock> lock(kPersistLock);
    kPersistRefCount.table.Clear(BSTScatterTableKernel_NoOpFunctor_uint64_uint);
    kQueuedPromotes.table.Clear(BSTScatterTableKernel_NoOpFunctor_uint64_bool);
    GameScript_kPersistedInputLayers.Clear();
  }
  context.restore();
}
}   // namespace ns_GameScript_HandlePolicy_DropAllPersistenceData

// @f4 0x1412e4180  game/script/BGSGameScriptHandlePolicy.cpp:1568
namespace ns_GameScript_HandlePolicy_HandleSaveLoadRemap {
// GameScript::HandlePolicy::HandleSaveLoadRemap: records that a form ID saved in the game maps to a new one on load.

extern __declspec(thread) unsigned int etMemContextS;   // the thread's memory context id

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    unsigned int uiPrevious;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};

// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

namespace GameScript
{
    class HandlePolicy
    {
    public:
        void HandleSaveLoadRemap(unsigned int aOldFormID, unsigned int aNewFormID);

        void* pVtable;                                              // 00
        unsigned char ucUnk08[0x70 - 0x08];                         // 08
        BSSpinLock kRemapLock;                                      // 70
        BSTHashMap<unsigned int, unsigned int> kSaveLoadRemap;      // 78 (table at 80)
    };
}

// src: PC_PDB_2019 0x1412e4180
void GameScript::HandlePolicy::HandleSaveLoadRemap(unsigned int aOldFormID, unsigned int aNewFormID)
{
    MemoryContextScope kContext(0x12);
    BSAutoLock<BSSpinLock> kLock(kRemapLock);
    kSaveLoadRemap.SetAt(aOldFormID, aNewFormID);
}
}   // namespace ns_GameScript_HandlePolicy_HandleSaveLoadRemap

// @f4 0x1412e4cf0  game/script/BGSGameScriptHandlePolicy.cpp:346
namespace ns_GameScript_GetInventoryObjectRefr {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}


// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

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




class TESFile;
class TESBoundObject;
class TESObjectREFR;
template <class T0, class T1> struct BSTDefaultScatterTable;
template <class T0, class T1, template <class, class> class T2> class BSTHashMap;

// src: PC_PDB_2019 (TESForm, 0x20 bytes; its virtual functions up to IsReference, named as in the shared TESForm.h.
// Overloaded virtual functions are laid out in reverse order, so the non-const IsReference is declared first to sit at +0x198)
class TESForm : public BaseFormComponent
{
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile * __formal);
    virtual bool LoadPartial(TESFile * __formal);
    virtual bool LoadEdit(TESFile * apFile);
    virtual TESForm * CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm *,TESForm *,BSTDefaultScatterTable> * apCopyMap);
    virtual bool AddChange(int aiChangeFlags);
    virtual void RemoveChange(int aiChangeFlags);
    virtual bool CheckSaveGame(BGSSaveFormBuffer * __formal) const;
    virtual void unresolved_vfunc_16();
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer * apBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer * __formal);
    virtual void Revert(BGSLoadFormBuffer * __formal);
    virtual void InitItemImpl();
    virtual TESFile * GetRevertFile() const;
    virtual TESFile * GetDescriptionOwnerFile() const;
    virtual ENUM_FORM_ID GetSavedFormType() const;
    virtual void GetFormDetailedString(char * apDest, unsigned int auiSize) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(TBO_InstanceData const * __formal) const;
    virtual bool IsHeadingMarker() const;
    virtual bool IsHeadtrackMarker() const;
    virtual bool GetDangerous() const;
    virtual bool QHasCurrents() const;
    virtual bool GetObstacle() const;
    virtual bool QIsLODLandObject() const;
    virtual bool GetOnLocalMap() const;
    virtual bool GetMustUpdate() const;
    virtual void SetOnLocalMap(bool abVal);
    virtual bool GetIgnoredBySandbox() const;
    virtual void SetDelete(bool abDeleted);
    virtual void SetAltered(bool abAltered);
    virtual void SaveObjectBound();
    virtual void LoadObjectBound(TESFile * __formal);
    virtual void SavePreviewTransform(CHUNK_ID __formal);
    virtual void LoadPreviewTransform(TESFile * __formal);
    virtual bool IsBoundObject() const;
    virtual bool IsObject() const;
    virtual bool IsMagicItem() const;
    virtual bool IsWater() const;
    virtual TESObjectREFR* IsReference();   // +0x198
    virtual const TESObjectREFR* IsReference() const;   // +0x190

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char pad_001b[0x5];
};

TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);   // TESForm::GetFormByNumericID

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void GetUniqueID(unsigned short& arusUniqueID, unsigned int& aruiOwnerFormID) const;
    BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle() const;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, its extra data list at 0x18)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int iRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
    };

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20, pInventoryList at 0xf8)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    char cOBJ_REFR[0xc8];
    BGSInventoryList* pInventoryList;
};

TESContainer* TESObjectREFR_HasContainer(const TESObjectREFR* apRef);   // TESObjectREFR::HasContainer
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arspRefr);   // BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer

// The reference a handle names, kept alive while the pointer is held.
inline NiPointer<TESObjectREFR> GetSmartPointer(const BSPointerHandle<TESObjectREFR>& arHandle)
{
    NiPointer<TESObjectREFR> spRefr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(arHandle, spRefr);
    return spRefr;
}

namespace GameScript
{
    namespace
    {
        // Looks through a container's inventory for the stack with an inventory ID and keeps its original reference.
        struct InventoryObjectRefrVisitor
        {
            // Keeps the original reference of a stack with the inventory ID.
            BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack)
            {
                ExtraDataList* pExtra = arStack.spExtra;
                unsigned short usStackID = 0;
                unsigned int uiOwnerFormID = 0;
                pExtra->GetUniqueID(usStackID, uiOwnerFormID);
                if (usStackID == usInventoryID)
                {
                    NiPointer<TESObjectREFR> spRefr(GetSmartPointer(pExtra->GetOriginalReferenceHandle()));
                    pRefr = spRefr;
                    eResult = BSContainer::Stop;
                }
                return eResult;
            }

            TESObjectREFR* pRefr;
            BSContainer::ForEachResult eResult;
            unsigned short usInventoryID;
        };

        // The container lambda: visits the base container's objects through the scratch item.
        struct ContainerObjectVisitor
        {
            BGSInventoryItem& rScratchItem;
            InventoryObjectRefrVisitor& rFunctor;
        };
    }

    void TESContainer_ForEachContainerObject_lambda_3c69f32d(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

    namespace
    {
        // The reference an inventory object (a container's stack with the inventory ID) came from.
        // src: PC_PDB_2019 0x1412e4cf0
        TESObjectREFR* GetInventoryObjectRefr(unsigned short ausInventoryID, unsigned int auiContainerID)
        {
            TESObjectREFR* pRefr = 0;
            TESForm* pForm = TESForm_GetFormByNumericID(auiContainerID);
            TESObjectREFR* pContainerRef = pForm ? pForm->IsReference() : 0;
            if (pContainerRef)
            {
                InventoryObjectRefrVisitor kvisitor = { 0, BSContainer::Continue, ausInventoryID };
                BGSInventoryList* pList = pContainerRef->pInventoryList;
                if (pList)
                {
                    BSAutoReadLock kLock(pList->rwLock);
                    for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
                    {
                        BSContainer::ForEachResult eStackResult = BSContainer::Continue;
                        for (const BGSInventoryItem::Stack* pStack = it->pStackData; eStackResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
                            eStackResult = kvisitor(*pStack);
                        if (kvisitor.eResult != BSContainer::Continue)
                            break;
                    }
                }
                else
                {
                    TESContainer* pContainer = TESObjectREFR_HasContainer(pContainerRef);
                    if (pContainer)
                    {
                        ContainerObjectVisitor kContainerVisitor = { BGSInventoryItem::GetScratchItem(), kvisitor };
                        TESContainer_ForEachContainerObject_lambda_3c69f32d(pContainer, kContainerVisitor);
                    }
                }
                pRefr = kvisitor.pRefr;
            }
            return pRefr;
        }
    }
}
}   // namespace ns_GameScript_GetInventoryObjectRefr

// @f4 0x1412e4f60  game/script/BGSGameScriptHandlePolicy.cpp:489
namespace ns_GameScript_PersistObject {
class TESObjectREFR : public TESForm {
  public:
    bool IsFlagSet(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
};
namespace BSScript {
struct IObjectHandlePolicy {
    virtual ~IObjectHandlePolicy();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual TESObjectREFR *GetObjectForHandle(unsigned type, uint64_t handle);
};
class IVirtualMachine {
  public:
    virtual ~IVirtualMachine();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual IObjectHandlePolicy *GetObjectHandlePolicy();
    volatile long refCount;
};
} // namespace BSScript
struct VMRef {
    BSScript::IVirtualMachine *pObject;
    VMRef(BSScript::IVirtualMachine *const &src) : pObject(0) {
        if (src) {
            pObject = src;
            _InterlockedIncrement(&pObject->refCount);
        }
    }
    ~VMRef() {
        if (pObject) {
            long refs = _InterlockedDecrement(&pObject->refCount);
            if (!refs)
                delete pObject;
        }
    }
    BSScript::IVirtualMachine *operator->() const { return pObject; }
};
struct GameVM {
    char eventSinks[0xb0];
    BSScript::IVirtualMachine *impl;
};
extern GameVM *BSTSingletonSDMBase_pinstanceS_GameVM;
class BSInputEnableLayer {
  public:
    unsigned uiLayerID;
    long iRefCount;
    unsigned DecRef();
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
  public:
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer &other) : ptr(other.ptr) {
        if (ptr)
            _InterlockedIncrement(&ptr->iRefCount);
    }
    static void Release(T *p) {
        if (p && !p->DecRef())
            MemoryManager::Instance().Deallocate(p, false);
    }
    T *ptr;
};
class BSInputEnableManager {
  public:
    bool GetLayerFromIDAlways(unsigned, BSTSmartPointer<BSInputEnableLayer> &);
};
class BGSDynamicPersistenceManager {
  public:
    bool PromoteReference(TESObjectREFR *, TESForm *);
};
extern BSInputEnableManager *BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern BGSDynamicPersistenceManager *BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
typedef BSTSmartPointer<BSInputEnableLayer> LayerPtr;
extern bool GameScript_FindInputLayerByID(const LayerPtr &, unsigned);
extern TESForm *TESForm_GetFormByNumericID(unsigned);
extern BSTArrayHeapAllocator GameScript_kPersistedInputLayers;
extern BSTArrayBase GameScript_PersistObject_data;

static inline bool ContainsLayer(unsigned id) {

    unsigned found = -1;
    unsigned count = GameScript_PersistObject_data.size;
    if (count) {
        LayerPtr *items = static_cast<LayerPtr *>(GameScript_kPersistedInputLayers.data);
        for (unsigned i = 0; i < count && found == -1; ++i)
            if (GameScript_FindInputLayerByID(items[i], id))
                found = i;
    }
    return found != -1;
}
static inline void AppendLayer(LayerPtr &pinputLayer) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&GameScript_kPersistedInputLayers);
    unsigned index = GameScript_PersistObject_data.AddUninitialized(functor, GameScript_kPersistedInputLayers.capacity, sizeof(LayerPtr));
    if (index != -1)
        new (static_cast<LayerPtr *>(GameScript_kPersistedInputLayers.data) + index) LayerPtr(pinputLayer);
}
static inline BSInputEnableLayer *LookupLayer(uint64_t auiHandle, LayerPtr &pinputLayer) {
    unsigned layerID = static_cast<unsigned>(auiHandle >> 48) == 3 ? static_cast<unsigned>(auiHandle) : -1;
    return BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->GetLayerFromIDAlways(layerID, pinputLayer) ? pinputLayer.ptr : 0;
}
namespace GameScript {
// src: PC_PDB_2019 0x1412e4f60
bool PersistObject(uint64_t auiHandle) {
    VMRef vm(BSTSingletonSDMBase_pinstanceS_GameVM->impl);
    TESObjectREFR *ref = vm->GetObjectHandlePolicy()->GetObjectForHandle(0x40, auiHandle);
    bool persisted = ref != 0;
    if (persisted) {
        if (!ref->IsFlagSet(21))
            BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager->PromoteReference(ref, TESForm_GetFormByNumericID(0x28a));
        else
            persisted = false;
    } else {
        LayerPtr pinputLayer;

        persisted = true;
        BSInputEnableLayer *held = LookupLayer(auiHandle, pinputLayer);
        if (!held || !ContainsLayer(held->uiLayerID)) {
            if (held)
                AppendLayer(pinputLayer);
            held = pinputLayer.ptr;
        }
        LayerPtr::Release(held);
    }
    return persisted;
}
} // namespace GameScript
}   // namespace ns_GameScript_PersistObject

// @f4 0x1412e5b40  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_FindActiveEffectFunctor {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {
 T* pPtr;
public:
 T* get()const{return pPtr;}
 BSTSmartPointer& operator=(T* next){T* old=pPtr;if(next!=old){if(next)_InterlockedIncrement(reinterpret_cast<long*>(&next->uiRefCount));pPtr=next;if(old&&_InterlockedDecrement(reinterpret_cast<long*>(&old->uiRefCount))==0)delete old;}return *this;}
 bool operator!()const{return pPtr==0;}
};
template<class T> class BSTArrayConstIterator {
protected: const T* pCurrent;
public:
    explicit BSTArrayConstIterator(const T* value=0):pCurrent(value){}
    BSTArrayConstIterator(const BSTArrayConstIterator& other):pCurrent(other.pCurrent){}
    ~BSTArrayConstIterator() {}
    const T& operator*()const{return *pCurrent;}
    BSTArrayConstIterator& operator++(){++pCurrent;return *this;}
    bool operator!=(const T* last)const{return pCurrent!=last;}
};
template<class T> class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    explicit BSTArrayIterator(T* value=0):BSTArrayConstIterator<T>(value){}
    BSTArrayIterator(const BSTArrayIterator& other):BSTArrayConstIterator<T>(other){}
    ~BSTArrayIterator() {}
    T& operator*()const{return const_cast<T&>(*this->pCurrent);}
    BSTArrayIterator& operator++(){++this->pCurrent;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayIterator<T> begin(){return BSTArrayIterator<T>(size==0?0:static_cast<T*>(this->data));}
 T* end(){if(size==0)return 0;return static_cast<T*>(this->data)+size;}
 BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(this->data);}
 const T* end()const{if(size==0)return 0;return this->data+size;}
 template<class F>BSContainer::ForEachResult ForEach(F&);
};
namespace GameScript {namespace {
class FindActiveEffectFunctor {
public:unsigned short usEffectID;BSTSmartPointer<ActiveEffect> spEffect;
 BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect>& entry) {
  ActiveEffect* effect=entry.get();
  if(effect&&effect->usUniqueID==usEffectID)spEffect=effect;
  return static_cast<BSContainer::ForEachResult>(!spEffect);
 }
};
}}
namespace BSContainer {
template<class Iterator,class End,class F>inline ForEachResult ForEach(Iterator& current,const End& finish,F& functor) {
 ForEachResult result=Continue;
 for(;current!=finish;++current){result=functor(*current);if(result!=Continue)break;}
 return result;
}
}
// src: PC_PDB_2019 0x1412e5b40
template<>
template<>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<GameScript::FindActiveEffectFunctor>(GameScript::FindActiveEffectFunctor& functor) {
 BSTArrayIterator<BSTSmartPointer<ActiveEffect> > current=begin();BSTSmartPointer<ActiveEffect>* finish=end();
 return BSContainer::ForEach(current,finish,functor);
}


}   // namespace ns_BSTArray_ForEach_FindActiveEffectFunctor

// @f4 0x1412e6140  shared/misc/BGSInventoryItem.h:274
namespace ns_BGSInventoryItem_ForEachExtraList_GameScript_FindUniqueIDVisitor {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}


template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle m_handle;

    BSPointerHandle() {
        m_handle.m_handle = 0;
    }
};

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

struct HandleEntry {
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject) {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle != 0) {
            uint32_t uiIndex = uiHandle & 0x1FFFFF;
            uint32_t uiAge = uiHandle & 0x3E00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            BSHandleRefObject* pObj = rEntry.pObject;
            arspObject = pObj ? static_cast<T*>(pObj) : 0;
            uint32_t uiEntryFlags = rEntry.uiFlags;
            if ((uiEntryFlags & 0x04000000) && (uiEntryFlags & 0x3E00000) == uiAge) {
                if ((static_cast<uint32_t>(arspObject.m_pObject->m_uiRefCount) >> 11) == uiIndex) {
                    return arspObject != 0;
                }
            }
            arspObject = 0;
            return arspObject != 0;
        }
        arspObject = 0;
        return arspObject != 0;
    }
};

class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR>& arHandle) {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, *this);
    }
};

class ExtraDataList {
public:
    BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle() const;
    void GetUniqueID(uint16_t& arusUniqueID, uint32_t& aruiOwnerFormID) const;
};


namespace GameScript {
namespace {

struct FindUniqueIDVisitor {
    TESObjectREFR* pRefr;
    BSContainer::ForEachResult eResult;
    uint16_t usUniqueID;

    BSContainer::ForEachResult operator()(const ExtraDataList* apExtra) {
        BSPointerHandleSmartPointer spRef(apExtra->GetOriginalReferenceHandle());
        if (spRef && spRef->iFormID == pRefr->iFormID) {
            uint32_t uiOwnerFormID = 0;
            apExtra->GetUniqueID(usUniqueID, uiOwnerFormID);
            eResult = BSContainer::kStop;
        }
        return eResult;
    }
};

}
}

class BGSInventoryItem {
public:
    struct Stack {
        uint64_t m_field00;
        uint64_t m_field08;
        Stack* pNextStack;
        ExtraDataList* pExtra;
    };

    TESBoundObject* pObject;
    Stack* spStackData;

    template <class Functor>
    BSContainer::ForEachResult ForEachExtraList(Functor& arFunctor) const;
};

// src: PC_PDB_2019 0x1412e6140
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<GameScript::FindUniqueIDVisitor>(GameScript::FindUniqueIDVisitor& arFunctor) const {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    Stack* pStack = spStackData;
    while (eResult == BSContainer::kContinue && pStack) {
        eResult = arFunctor(pStack->pExtra);
        pStack = pStack->pNextStack;
    }
    return eResult;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_GameScript_FindUniqueIDVisitor

// @f4 0x1412e6200  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_GameScript_FindBaseObjVisitor {
struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_ForEach_FindBaseObjVisitor(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_2cbcd039(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_ForEach_FindBaseObjVisitor(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_2cbcd039(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_GameScript_FindBaseObjVisitor

// @f4 0x1412e6290  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_GameScript_FindRefrObjVisitor {
struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_ForEach_FindRefrObjVisitor(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_3c69f32d(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_ForEach_FindRefrObjVisitor(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_3c69f32d(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_GameScript_FindRefrObjVisitor

// @f4 0x1412e6fb0  game/script/BGSGameScriptHandlePolicy.cpp:315
namespace ns_GameScript_FindRefrObjVisitor_operator_call_ExtraDataList {
namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}





template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() {}
	BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle.Handle) {}

	HANDLE Handle;
};


template <class T, class MANAGER>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// Looks up a reference handle into a smart pointer (empty if the handle is stale).
struct RefLookup
{
	explicit RefLookup(const BSPointerHandle<TESObjectREFR>& arHandle)
	{
		BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, spRef);
	}

	NiPointer<TESObjectREFR> spRef;
};

class ExtraDataList
{
public:
	void GetUniqueID(unsigned short& arusInventoryID, unsigned int& aruiContainerID) const;
	BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle() const;
};

namespace GameScript
{
	namespace
	{
		struct FindRefrObjVisitor
		{
			BSContainer::ForEachResult operator()(const ExtraDataList& arExtra);

			TESObjectREFR* pRef;
			BSContainer::ForEachResult eResult;
			unsigned short usInventoryID;
		};

		// src: PC_PDB_2019 0x1412e6fb0
		BSContainer::ForEachResult FindRefrObjVisitor::operator()(const ExtraDataList& arExtra)
		{
			unsigned short usinventoryID = 0;
			unsigned int uicontainerID = 0;
			arExtra.GetUniqueID(usinventoryID, uicontainerID);
			if (usinventoryID == usInventoryID)
			{
				RefLookup spref(arExtra.GetOriginalReferenceHandle());
				eResult = BSContainer::kStop;
				pRef = spref.spRef;
			}
			return eResult;
		}
	}

}
}   // namespace ns_GameScript_FindRefrObjVisitor_operator_call_ExtraDataList

// @f4 0x1412e7730  game/script/BGSGameScriptHandlePolicy.cpp:406
namespace ns_GameScript_AddUniqueIDVisitor_CompareData {
template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};


struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TESForm {
    uint8_t pad0[0x14];
    uint32_t formID;
    uint8_t pad18[0x8];
    BSHandleRefObject refObj;
};

struct SmartPtr {
    TESForm* ptr;
    SmartPtr() : ptr(nullptr) {}
    ~SmartPtr() {
        if (ptr) {
            ptr->refObj.DecRef();
        }
    }
};

bool ResolveHandle(const uint32_t* handle, SmartPtr& out);

template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
public:
    H handle;
    SmartPtr get() const {
        SmartPtr ref;
        ResolveHandle(&handle.handle, ref);
        return ref;
    }
};

class ExtraDataList {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetOriginalReferenceHandle() const;
};

struct AddUniqueIDVisitor {
    uint8_t pad0[0x18];
    TESForm* pRefr;
    uint8_t pad20[6];
    uint8_t bSuccess;
};

struct Stack {
    uint8_t pad0[0x18];
    ExtraDataList* spExtra;
};

extern "C" bool GameScript_AddUniqueIDVisitor_CompareData(AddUniqueIDVisitor* self, Stack* akStack) {
    bool result = false;
    if (self->bSuccess == 0) {
        SmartPtr sprefInWorld = akStack->spExtra->GetOriginalReferenceHandle().get();
        if (sprefInWorld.ptr) {
            if (sprefInWorld.ptr->formID == self->pRefr->formID) {
                result = true;
            }
        }
    }
    return result;
}
}   // namespace ns_GameScript_AddUniqueIDVisitor_CompareData
