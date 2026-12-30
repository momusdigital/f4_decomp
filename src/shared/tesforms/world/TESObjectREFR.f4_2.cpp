// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "ENUM_FORM_ID.h"
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "BaseFormComponent.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "Actor.h"
#include "TESForm.h"
#include "types/ExtraDataList.h"
#include "types/TESContainer.h"
#include "types/BGSInventoryItem.h"
#include "types/BGSKeyword.h"
#include "types/ScrapHeap.h"

// @f4 0x1403fa2b0  shared/tesforms/world/TESObjectREFR.cpp:19426
namespace ns_TESObjectREFR_RemoveStolenItems {
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(void *self) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *self) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *self) throw();


class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock *apLock) throw() : lock(apLock) { lock->LockForWrite(); }
    ~BSAutoWriteLock() throw() {
        if (lock)
            lock->UnlockWrite();
    }
    BSReadWriteLock *lock;
};

struct SmallAllocator16 {
    SmallAllocator16() throw() { capacity = 0; local = 1; }
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        void *heap;
        unsigned char buffer[16];
    };
    void *GetData() throw() { return local ? buffer : heap; }
};

class SmallUIntArray : public SmallAllocator16, public BSTArrayBase {
public:
    SmallUIntArray() throw() { BSTArrayBase_ctor(this); }
    ~SmallUIntArray() throw() {
        if (GetData()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class TESForm {
public:
    virtual void Unk00();
    char pad08[0x12];
    unsigned char formType;
};
class TESBoundObject : public TESForm {};
class TESNPC : public TESForm {};
class TESFaction : public TESForm {};

class BGSInventoryItem {
public:
    TESBoundObject *pObject;
    void *spStackData;
    TESForm *GetOwnerForm() const throw();
};

class BGSInventoryList {
public:
    char pad00[0x58];
    BGSInventoryItem *pItems;
    unsigned int uiCapacity;
    char pad64[4];
    unsigned int uiSize;
    char pad6c[0x78 - 0x6c];
    BSReadWriteLock lock;
};

class TESObjectREFR;
struct ObjectRefHandle {
    unsigned int iBits;
};

struct RemoveItemData {
    RemoveItemData(TESBoundObject *apObject, int aiCount, TESObjectREFR *apOtherContainer) throw()
        : pObject(apObject), iCount(aiCount), eReason(0), pOtherContainer(apOtherContainer), pDropLoc(0), pRotate(0) {}
    SmallUIntArray StackData;
    TESBoundObject *pObject;
    int iCount;
    unsigned int eReason;
    TESObjectREFR *pOtherContainer;
    void *pDropLoc;
    void *pRotate;
};

class TESObjectREFR : public TESForm {
public:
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
    virtual void Unk33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual ObjectRefHandle RemoveItem(RemoveItemData &arData);

    char padRefr[0xf8 - 0x20];
    BGSInventoryList *pInventoryList;

    bool MakeInventoryChanges() throw();
    TESForm *GetOwner() const throw();
    void RemoveStolenItems(TESObjectREFR *apOtherContainer);
};

class Actor : public TESObjectREFR {
public:
    virtual void ActorUnk06E();
    virtual void ActorUnk06F();
    virtual void ActorUnk070();
    virtual void ActorUnk071();
    virtual void ActorUnk072();
    virtual void ActorUnk073();
    virtual void ActorUnk074();
    virtual void ActorUnk075();
    virtual void ActorUnk076();
    virtual void ActorUnk077();
    virtual void ActorUnk078();
    virtual void ActorUnk079();
    virtual void ActorUnk07A();
    virtual void ActorUnk07B();
    virtual void ActorUnk07C();
    virtual void ActorUnk07D();
    virtual void ActorUnk07E();
    virtual void ActorUnk07F();
    virtual void ActorUnk080();
    virtual void ActorUnk081();
    virtual void ActorUnk082();
    virtual void ActorUnk083();
    virtual void ActorUnk084();
    virtual void ActorUnk085();
    virtual void ActorUnk086();
    virtual void ActorUnk087();
    virtual void ActorUnk088();
    virtual void ActorUnk089();
    virtual void ActorUnk08A();
    virtual void ActorUnk08B();
    virtual void ActorUnk08C();
    virtual void ActorUnk08D();
    virtual void ActorUnk08E();
    virtual void ActorUnk08F();
    virtual void ActorUnk090();
    virtual void ActorUnk091();
    virtual void ActorUnk092();
    virtual void ActorUnk093();
    virtual void ActorUnk094();
    virtual void ActorUnk095();
    virtual void ActorUnk096();
    virtual void ActorUnk097();
    virtual void ActorUnk098();
    virtual void ActorUnk099();
    virtual void ActorUnk09A();
    virtual void ActorUnk09B();
    virtual void ActorUnk09C();
    virtual void ActorUnk09D();
    virtual void ActorUnk09E();
    virtual void ActorUnk09F();
    virtual void ActorUnk0A0();
    virtual void ActorUnk0A1();
    virtual void ActorUnk0A2();
    virtual void ActorUnk0A3();
    virtual void ActorUnk0A4();
    virtual void ActorUnk0A5();
    virtual void ActorUnk0A6();
    virtual void ActorUnk0A7();
    virtual void ActorUnk0A8();
    virtual void ActorUnk0A9();
    virtual void ActorUnk0AA();
    virtual void ActorUnk0AB();
    virtual void ActorUnk0AC();
    virtual void ActorUnk0AD();
    virtual void ActorUnk0AE();
    virtual void ActorUnk0AF();
    virtual void ActorUnk0B0();
    virtual void ActorUnk0B1();
    virtual void ActorUnk0B2();
    virtual void ActorUnk0B3();
    virtual void ActorUnk0B4();
    virtual void ActorUnk0B5();
    virtual void ActorUnk0B6();
    virtual void ActorUnk0B7();
    virtual void ActorUnk0B8();
    virtual void ActorUnk0B9();
    virtual void ActorUnk0BA();
    virtual void ActorUnk0BB();
    virtual void ActorUnk0BC();
    virtual void ActorUnk0BD();
    virtual void ActorUnk0BE();
    virtual void ActorUnk0BF();
    virtual void ActorUnk0C0();
    virtual void ActorUnk0C1();
    virtual void ActorUnk0C2();
    virtual void ActorUnk0C3();
    virtual void ActorUnk0C4();
    virtual void ActorUnk0C5();
    virtual void ActorUnk0C6();
    virtual void ActorUnk0C7();
    virtual void ActorUnk0C8();
    virtual void ActorUnk0C9();
    virtual void ActorUnk0CA();
    virtual void ActorUnk0CB();
    virtual void ActorUnk0CC();
    virtual void ActorUnk0CD();
    virtual void ActorUnk0CE();
    virtual void ActorUnk0CF();
    virtual void ActorUnk0D0();
    virtual void ActorUnk0D1();
    virtual void ActorUnk0D2();
    virtual void ActorUnk0D3();
    virtual void ActorUnk0D4();
    virtual void ActorUnk0D5();
    virtual void ActorUnk0D6();
    virtual void ActorUnk0D7();
    virtual void ActorUnk0D8();
    virtual void ActorUnk0D9();
    virtual void ActorUnk0DA();
    virtual void ActorUnk0DB();
    virtual void ActorUnk0DC();
    virtual void ActorUnk0DD();
    virtual void ActorUnk0DE();
    virtual void ActorUnk0DF();
    virtual void ActorUnk0E0();
    virtual void ActorUnk0E1();
    virtual void ActorUnk0E2();
    virtual void ActorUnk0E3();
    virtual void ActorUnk0E4();
    virtual void ActorUnk0E5();
    virtual void ActorUnk0E6();
    virtual void ActorUnk0E7();
    virtual void ActorUnk0E8();
    virtual void ActorUnk0E9();
    virtual void ActorUnk0EA();
    virtual void ActorUnk0EB();
    virtual void ActorUnk0EC();
    virtual void ActorUnk0ED();
    virtual void ActorUnk0EE();
    virtual void ActorUnk0EF();
    virtual void ActorUnk0F0();
    virtual void ActorUnk0F1();
    virtual void ActorUnk0F2();
    virtual void ActorUnk0F3();
    virtual void ActorUnk0F4();
    virtual void ActorUnk0F5();
    virtual void ActorUnk0F6();
    virtual void ActorUnk0F7();
    virtual void ActorUnk0F8();
    virtual void ActorUnk0F9();
    virtual void ActorUnk0FA();
    virtual void ActorUnk0FB();
    virtual void ActorUnk0FC();
    virtual void ActorUnk0FD();
    virtual void ActorUnk0FE();
    virtual void ActorUnk0FF();
    virtual void ActorUnk100();
    virtual void ActorUnk101();
    virtual void ActorUnk102();
    virtual void ActorUnk103();
    virtual void ActorUnk104();
    virtual void ActorUnk105();
    virtual void ActorUnk106();
    virtual void ActorUnk107();
    virtual void ActorUnk108();
    virtual void ActorUnk109();
    virtual bool IsInFaction(const TESFaction *apFaction) const;
    TESNPC *GetNPC() const throw();
};

static __forceinline bool IsFactionOrContainerOwner(TESForm *owner, Actor *actor, TESObjectREFR *apOtherContainer) {
    return (actor && actor->IsInFaction(static_cast<TESFaction *>(owner))) || apOtherContainer->GetOwner() == owner;
}
static __forceinline bool IsStolen(TESForm *owner, Actor *actor, TESObjectREFR *apOtherContainer) {
    if (owner->formType == 0x2d) {
        if (actor)
            return owner == actor->GetNPC();
        return IsFactionOrContainerOwner(owner, actor, apOtherContainer);
    }
    return IsFactionOrContainerOwner(owner, actor, apOtherContainer);
}

// src: PC_PDB_2019 0x1403fa2b0
void TESObjectREFR::RemoveStolenItems(TESObjectREFR *apOtherContainer) {
    if (this == apOtherContainer)
        return;
    if (!apOtherContainer || !MakeInventoryChanges())
        return;
    BSAutoWriteLock lock(&pInventoryList->lock);
    unsigned int i = 0;
    BGSInventoryList *list = pInventoryList;
    BGSInventoryItem *item = i < list->uiSize ? &list->pItems[i] : 0;
    Actor *actor = apOtherContainer->formType == 0x41 ? static_cast<Actor *>(apOtherContainer) : 0;
    while (item) {
        TESForm *owner = item->GetOwnerForm();
        if (owner && IsStolen(owner, actor, apOtherContainer)) {
            RemoveItemData rem(item->pObject, 0x7fffffff, apOtherContainer);
            RemoveItem(rem);
        } else {
            ++i;
        }
        list = pInventoryList;
        item = i < list->uiSize ? &list->pItems[i] : 0;
    }
}
}   // namespace ns_TESObjectREFR_RemoveStolenItems

// @f4 0x1403fa9c0  shared/tesforms/world/TESObjectREFR.cpp:23474
namespace ns_TESObjectREFR_PayGoldToContainer {
class TESBoundObject; // src: PDB 1.10.155

// src: PDB 1.10.155
enum ITEM_REMOVE_REASON
{
    IRR_NONE = 0,
    IRR_DROP = 1,
    IRR_STEAL = 2,
    IRR_SELL = 3,
    IRR_STORE_IN_CONTAINER = 4
};

// src: PDB 1.10.155
struct BSPointerHandle
{
    uint32_t handle;
};

// src: PDB 1.10.155
class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vfunc05();
    virtual void vfunc06();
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
    virtual bool IsBoundObject();
};

extern "C" TESForm* TESForm_GetFormByNumericID(uint32_t formID);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* core);

// src: PDB 1.10.155
struct BSTSmallArrayHeapAllocatorCore
{
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union
    {
        uint8_t InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155
template <uint32_t N>
struct BSTSmallArrayHeapAllocator
{
    BSTSmallArrayHeapAllocator()
    {
        ExtendedBuffer.Core.uiAllocSize = 0;
        ExtendedBuffer.Core.uiUsingInternalBuffer = 1;
    }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t BufferSpaceExtension[N + 8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155
template <class T, uint32_t N>
struct BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase
{
    BSTSmallArray()
    {
        BSTArrayBase_ctor(this);
    }

    ~BSTSmallArray()
    {
        if (this->ExtendedBuffer.Core.uiUsingInternalBuffer != 0 ||
            this->ExtendedBuffer.Core.Buffer.pExternal != 0)
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&this->ExtendedBuffer.Core);
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

// src: PDB 1.10.155
class TESObjectREFR : public TESForm
{
public:
    struct RemoveItemData
    {
        BSTSmallArray<uint32_t, 4> StackDataA;
        TESBoundObject* pObject;
        int iNumber;
        ITEM_REMOVE_REASON eReason;
        TESObjectREFR* pOtherContainer;
        const NiPoint3* pDropLoc;
        const NiPoint3* pRotate;
    };

    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vfunc32();
    virtual void vfunc33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vfunc4C();
    virtual void vfunc4D();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual BSPointerHandle* RemoveItem(BSPointerHandle* outHandle, RemoveItemData* data);

    void PayGoldToContainer(TESObjectREFR* apRef, int aiAmount);
};

// src: PC_PDB_2019 0x1403fa9c0
void TESObjectREFR::PayGoldToContainer(TESObjectREFR* apRef, int aiAmount)
{
    TESBoundObject* gold = (TESBoundObject*)TESForm_GetFormByNumericID(0xF);
    if (((TESForm*)gold)->IsBoundObject())
    {
        RemoveItemData data;
        data.pObject = gold;
        data.iNumber = aiAmount;
        data.eReason = IRR_STORE_IN_CONTAINER;
        data.pOtherContainer = apRef;
        data.pDropLoc = 0;
        data.pRotate = 0;
        BSPointerHandle handle;
        RemoveItem(&handle, &data);
    }
}
}   // namespace ns_TESObjectREFR_PayGoldToContainer

// @f4 0x1403faaa0  shared/tesforms/world/TESObjectREFR.cpp:18959
namespace ns_TESObjectREFR_RemoveOutfitItems {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  BSTArray() {
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(this);
  }
  ~BSTArray() {
    if (this->data) {
      this->Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
  struct IteratorBase {
    ~IteratorBase() {}
  };
  struct Iterator : IteratorBase {
    T *current;
    Iterator(T *p) : current(p) {}
    T &operator*() const { return *current; }
    Iterator &operator++() {
      ++current;
      return *this;
    }
    bool operator!=(const Iterator &other) const { return current != other.current; }
  };
  Iterator begin() { return Iterator(!size ? 0 : static_cast<T *>(this->data)); }
  Iterator end() { return Iterator(!size ? 0 : static_cast<T *>(this->data) + size); }
  template <class F> void ForEach(F &f) {
    for (T &item : *this)
      if (f(item) != 1)
        break;
  }
};

struct BSAutoReadLock {
  BSReadWriteLock *pLock;
  BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) { pLock->LockForRead(); }
  ~BSAutoReadLock() {
    if (pLock)
      pLock->UnlockRead();
  }
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

class TESBoundObject;
class BGSInventoryItem {
public:
  TESBoundObject *pObject;
  void *pStackData;
  static BGSInventoryItem &GetScratchItem();
};
class BGSInventoryList {
public:
  char pad00[0x58];
  BSTArray<BGSInventoryItem> Data;
  char pad70[0x8];
  BSReadWriteLock Lock;
};
class TESForm {
public:
  virtual ~TESForm();
  char pad08[0xc];
  unsigned formID;
};
class BGSOutfit : public TESForm {};
extern BaseFormComponent *TESForm_GetFormComponent_2(TESForm *self, unsigned auiComponentType);

struct OutfitEntry {
  void *pObject;
  void *pData;
};

class TESObjectREFR : public TESForm {
public:
  class HandleOutfitItemsFunctor {
  public:
    union SecondData;
    HandleOutfitItemsFunctor(TESObjectREFR *apRef, unsigned auiOutfitID)
        : uiCount(0), uiOutfitID(auiOutfitID), pList(0), pRef(apRef),
          pSetSecondData(SetSecondDataAsStackIndex) {}
    virtual BSContainer::ForEachResult HandleEntry(OutfitEntry &arEntry) = 0;
    virtual BSContainer::ForEachResult operator()(BGSInventoryItem &arItem);
    void HandleEntries() {
      for (OutfitEntry &entry : EntryA)
        if (HandleEntry(entry) != BSContainer::kContinue)
          break;
    }
    static void SetSecondDataAsStackIndex(ExtraDataList &arList, unsigned auiIndex, SecondData &arData);
    BSTArray<OutfitEntry> EntryA;
    unsigned uiCount;
    unsigned uiOutfitID;
    void *pList;
    TESObjectREFR *pRef;
    void (*pSetSecondData)(ExtraDataList &, unsigned, SecondData &);
  };
  char pad18[0xe0 - 0x18];
  TESForm *pObjectReference;
  char padE8[0xf8 - 0xe8];
  BGSInventoryList *pInventoryList;
  void RemoveOutfitItems(BGSOutfit *apOutfit);
};

class RemoveOutfitItemsFunctor : public TESObjectREFR::HandleOutfitItemsFunctor {
public:
  RemoveOutfitItemsFunctor(TESObjectREFR *apRef, unsigned auiOutfitID)
      : TESObjectREFR::HandleOutfitItemsFunctor(apRef, auiOutfitID) {}
  virtual BSContainer::ForEachResult HandleEntry(OutfitEntry &arEntry);
};

struct ContainerVisitor {
  BGSInventoryItem &rItem;
  TESObjectREFR::HandleOutfitItemsFunctor &rFunctor;
};
extern void TESContainer_ForEachContainerObject_lambda_de77710d(TESContainer *apContainer, ContainerVisitor &arVisitor);
extern bool bSkipRemovePart;

// src: PC_PDB_2019 0x1403faaa0
void TESObjectREFR::RemoveOutfitItems(BGSOutfit *apOutfit) {
  if (apOutfit) {
    bSkipRemovePart = true;
    RemoveOutfitItemsFunctor visit(this, apOutfit->formID);
    BGSInventoryList *list = pInventoryList;
    if (list) {
      BSAutoReadLock lock(&list->Lock);
      list->Data.ForEach(visit);
    } else if (pObjectReference) {
      TESContainer *container = (TESContainer *)TESForm_GetFormComponent_2(pObjectReference, 'TNCC');
      if (container) {
        ContainerVisitor visitor = {BGSInventoryItem::GetScratchItem(), visit};
        TESContainer_ForEachContainerObject_lambda_de77710d(container, visitor);
      }
    }
    visit.HandleEntries();
    bSkipRemovePart = false;
  }
}
}   // namespace ns_TESObjectREFR_RemoveOutfitItems

// @f4 0x1403fd5a0  shared/tesforms/world/TESObjectREFR.cpp:17182
namespace ns_TESObjectREFR_RemoveAllFromLeveledItem {
class TESForm;
struct TBO_InstanceData {
    char pad00[0x60];
    TESForm* ammo;
};
class BGSInventoryList;
class TESBoundObject;
class TESForm;
class TESObjectREFR;

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* self);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* self);
extern BaseFormComponent* TESForm_GetFormComponent_2(TESForm* self, unsigned int auiComponentType);
extern BGSInventoryItem& BGSInventoryItem_GetScratchItem();
extern unsigned int BGSInventoryList_FindItemIndex(BGSInventoryList const* self, TESBoundObject const* apObject);
extern TBO_InstanceData* BGSInventoryItem_GetInstanceData(BGSInventoryItem const* self, unsigned int auiStackID);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);
extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern void BSTArrayBase_dtor(BSTArrayBase* self);
extern int BSTArray_ForEach_FindLeveledItemObjectFunctor(void* self, void* functor);
extern void TESContainer_ForEachContainerObject_lambda_d0eca752(BaseFormComponent* self, void* functor);

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

struct SmallArrayFunctor {
    const void* const* vtable;
    void* allocator;
};


class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock() {
        if (lock)
            lock->UnlockRead();
    }
    BSReadWriteLock* lock;
};

struct SmallAllocator16 {
    SmallAllocator16() { capacity = 0; local = 1; }
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        void* heap;
        unsigned char buffer[16];
    };
    void* GetData() { return local ? buffer : heap; }
};

class SmallUIntArray : public SmallAllocator16, public BSTArrayBase {
public:
    SmallUIntArray() { BSTArrayBase_ctor(this); }
    ~SmallUIntArray() {
        if (GetData()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    void Push(const unsigned& item) {
        SmallArrayFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable;
        functor.allocator = this;
        unsigned index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, 4);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            unsigned* slot = static_cast<unsigned*>(GetData()) + index;
            if (slot)
                *slot = item;
        }
    }
};

class BGSInventoryList {
public:
    char pad00[0x58];
    BSTArrayHeapAllocator items;
    BSTArrayBase itemsBase;
    char pad6c[0x78 - 0x6c];
    BSReadWriteLock lock;
};

class TESForm {
public:
    char pad00[0x14];
    unsigned formID;
    char pad18[2];
    unsigned char formType;
};

class TESBoundObject : public TESForm {
public:
    char pad1c[0x1f8 - 0x1c];
    TESForm* ammo;
};

struct RemoveItemData {
    RemoveItemData(TESBoundObject* object, int count) : object(object), count(count), reason(0), pOtherContainer(0), pDropLoc(0), pRotate(0) {}
    SmallUIntArray stackData;
    TESBoundObject* object;
    int count;
    unsigned reason;
    void* pOtherContainer;
    void* pDropLoc;
    void* pRotate;
};

struct FindLeveledItemObjectFunctor {
    FindLeveledItemObjectFunctor(unsigned formID) : formID(formID), pObject(0), pCurrentItem(0), stackID(0xffffffffu), count(0) {}
    unsigned formID;
    TESBoundObject* pObject;
    void* pCurrentItem;
    unsigned stackID;
    int count;
};

struct ContainerCallback {
    BGSInventoryItem* item;
    FindLeveledItemObjectFunctor* functor;
};

class TESObjectREFR {
public:
    virtual void Unk00();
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
    virtual void Unk33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem(unsigned* apDropped, RemoveItemData& arData);

    void RemoveAllFromLeveledItem(TESForm* apLeveledItem);

    char pad08[0xe0 - 8];
    TESBoundObject* objectReference;
    char padE8[0xf8 - 0xe8];
    BGSInventoryList* pInventoryList;
};

// src: PC_PDB_2019 0x1403fd5a0
void TESObjectREFR::RemoveAllFromLeveledItem(TESForm* apLeveledItem)
{
    if (!apLeveledItem)
        return;
    FindLeveledItemObjectFunctor findLevItem(apLeveledItem->formID);
    do {
        BGSInventoryList* list = pInventoryList;
        if (list) {
            BSAutoReadLock lock(&list->lock);
            BSTArray_ForEach_FindLeveledItemObjectFunctor(&list->items, &findLevItem);
        } else if (objectReference) {
            BaseFormComponent* container = TESForm_GetFormComponent_2(objectReference, 0x544e4343);
            if (container) {
                ContainerCallback callback;
                callback.item = &BGSInventoryItem_GetScratchItem();
                callback.functor = &findLevItem;
                TESContainer_ForEachContainerObject_lambda_d0eca752(container, &callback);
            }
        }
        if (findLevItem.pObject) {
            if (findLevItem.pObject->formType == 0x2b) {
                TBO_InstanceData* instance = 0;
                if (pInventoryList) {
                    unsigned index = BGSInventoryList_FindItemIndex(pInventoryList, findLevItem.pObject);
                    BGSInventoryItem* item = 0;
                    if (index < pInventoryList->itemsBase.size)
                        item = reinterpret_cast<BGSInventoryItem*>(static_cast<char*>(pInventoryList->items.data) + (unsigned long long)index * 16);
                    if (item)
                        instance = BGSInventoryItem_GetInstanceData(item, 0);
                }
                RemoveAllFromLeveledItem(instance ? instance->ammo : findLevItem.pObject->ammo);
            }
            unsigned stackID = findLevItem.stackID;
            RemoveItemData removeData(findLevItem.pObject, findLevItem.count);
            if (stackID != 0xffffffffu)
                removeData.stackData.Push(stackID);
            unsigned dropped;
            RemoveItem(&dropped, removeData);
        }
    } while (findLevItem.pObject);
}
}   // namespace ns_TESObjectREFR_RemoveAllFromLeveledItem

// @f4 0x1403fe8d0  shared/tesforms/world/TESObjectREFR.cpp:17833
namespace ns_TESObjectREFR_RemoveMostValuableItem {
class TESBoundObject;
class TESObjectREFR;

class TESForm {
public:
    virtual ~TESForm();
    virtual void vfn_1();
    virtual void vfn_2();
    virtual void vfn_3();
    virtual void vfn_4();
    virtual void vfn_5();
    virtual void vfn_6();
    virtual void vfn_7();
    virtual void vfn_8();
    virtual void vfn_9();
    virtual void vfn_10();
    virtual void vfn_11();
    virtual void vfn_12();
    virtual void vfn_13();
    virtual void vfn_14();
    virtual void vfn_15();
    virtual void vfn_16();
    virtual void vfn_17();
    virtual void vfn_18();
    virtual void vfn_19();
    virtual void vfn_20();
    virtual void vfn_21();
    virtual void vfn_22();
    virtual void vfn_23();
    virtual void vfn_24();
    virtual void vfn_25();
    virtual void vfn_26();
    virtual void vfn_27();
    virtual void vfn_28();
    virtual void vfn_29();
    virtual void vfn_30();
    virtual void vfn_31();
    virtual void vfn_32();
    virtual void vfn_33();
    virtual void vfn_34();
    virtual void vfn_35();
    virtual void vfn_36();
    virtual void vfn_37();
    virtual void vfn_38();
    virtual void vfn_39();
    virtual void vfn_40();
    virtual void vfn_41();
    virtual void vfn_42();
    virtual void vfn_43();
    virtual void vfn_44();
    virtual void vfn_45();
    virtual void vfn_46();
    virtual void vfn_47();
    virtual void vfn_48();
    virtual void vfn_49();
    virtual void vfn_50();
    virtual void vfn_51();
    virtual void vfn_52();
    virtual void vfn_53();
    virtual void vfn_54();
    virtual void vfn_55();
    virtual void vfn_56();
    virtual void vfn_57();
    virtual void vfn_58();
    virtual void vfn_59();
    virtual void vfn_60();
    virtual void vfn_61();
    virtual void vfn_62();
    virtual void vfn_63();
    virtual void vfn_64();
    virtual void vfn_65();
    virtual void vfn_66();
    virtual void vfn_67();
    virtual void vfn_68();
    virtual void vfn_69();
    virtual void vfn_70();
    virtual void vfn_71();
    virtual void vfn_72();
    virtual void vfn_73();
    virtual void vfn_74();
    virtual void vfn_75();
    virtual void vfn_76();
    virtual void vfn_77();
    virtual void vfn_78();
    virtual void vfn_79();
    virtual void vfn_80();
    virtual void vfn_81();
    virtual void vfn_82();
    virtual void vfn_83();
    virtual void vfn_84();
    virtual void vfn_85();
    virtual void vfn_86();
    virtual void vfn_87();
    virtual void vfn_88();
    virtual void vfn_89();
    virtual void vfn_90();
    virtual void vfn_91();
    virtual void vfn_92();
    virtual void vfn_93();
    virtual void vfn_94();
    virtual void vfn_95();
    virtual void vfn_96();
    virtual void vfn_97();
    virtual void vfn_98();
    virtual void vfn_99();
    virtual void vfn_100();
    virtual void vfn_101();
    virtual void vfn_102();
    virtual void vfn_103();
    virtual void vfn_104();
    virtual void vfn_105();
    virtual void vfn_106();
    virtual void vfn_107();
    virtual void vfn_108();
    virtual void vfn_109();
    virtual void vfn_110();
    virtual void vfn_111();
    virtual void vfn_112();
    virtual void vfn_113();
    virtual void vfn_114();
    virtual void vfn_115();
    virtual void vfn_116();
    virtual void vfn_117();
    virtual void vfn_118();
    virtual void vfn_119();
    virtual void vfn_120();
    virtual void vfn_121();
    virtual void vfn_122();
    virtual void vfn_123();
    virtual void vfn_124();
    virtual void vfn_125();
    virtual void vfn_126();
    virtual void vfn_127();
    virtual void vfn_128();
    virtual void vfn_129();
    virtual void vfn_130();
    virtual void vfn_131();
    virtual void vfn_132();
    virtual void vfn_133();
    virtual void vfn_134();
    virtual void vfn_135();
    virtual void vfn_136();
    virtual void vfn_137();
    virtual void vfn_138();
    virtual void vfn_139();
    virtual void vfn_140();
    virtual void vfn_141();
    virtual void vfn_142();
    virtual void vfn_143();
    virtual void vfn_144();
    virtual void vfn_145();
    virtual void vfn_146();
    virtual void vfn_147();
    virtual void vfn_148();
    virtual void vfn_149();
    virtual void vfn_150();
    virtual void vfn_151();
    virtual void vfn_152();
    virtual void vfn_153();
    virtual void vfn_154();
    virtual void vfn_155();
    virtual void vfn_156();
    virtual void vfn_157();
    virtual void vfn_158();
    virtual void vfn_159();
    virtual void vfn_160();
    virtual void vfn_161();
    virtual void vfn_162();
    virtual void vfn_163();
    virtual void vfn_164();
    virtual void vfn_165();
    virtual void vfn_166();
    virtual void InitInventoryIfRequired(void* a_container);
    uint8_t pad08[0x08];
    union {
        uint32_t formFlags;
        struct {
            uint32_t padFlags0 : 5;
            uint32_t bDeleted : 1;
        };
    };
    uint8_t pad14[0x06];
    uint8_t formType;
    uint8_t pad1B[0x05];
    bool IsDeleted() const { return (formFlags & 0x20) != 0; }
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long uiRefCount;
    uint32_t pad0C;
};

template <typename T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            BSHandleRefObject* refObj = reinterpret_cast<BSHandleRefObject*>(reinterpret_cast<uint8_t*>(m_pObject) + 0x20);
            if ((_InterlockedDecrement(&refObj->uiRefCount) & 0x3FF) == 0) {
                refObj->DeleteThis();
            }
        }
    }
};

class ExtraDataList {
public:
    void GetDroppedWeapon(NiPointer<TESObjectREFR>& a_out, const TESBoundObject* a_filter);
};



class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pData;
    uint32_t uiCapacity;
    uint32_t pad14;

    BSScrapArrayAllocator() : pScrapHeap(0), pData(0), uiCapacity(0) {}
    bool HasData() const { return pData != 0; }
    void Deallocate();
};

class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t pad04;
    union {
        void* pData;
        uint8_t local[16];
    };

    bool HasData() const { return bLocal || pData != 0; }
    void Deallocate();
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocator() {
        uiCapacity = 0;
        bLocal = 1;
    }
};

extern "C" void BSTArrayBase_ctor(BSTArrayBase* self);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* self);

template <typename T, typename Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {
        BSTArrayBase_ctor(this);
    }

    ~BSTArray() {
        if (Allocator::HasData()) {
            Allocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    template <typename U, typename OtherAllocator>
    bool CopyTo(BSTArray<U, OtherAllocator>& a_dest) const;
};

struct BGSInventoryItemLayout {
    TESBoundObject* object;
};

struct BGSInventoryList {
    uint8_t pad00[0x58];
    uint8_t data[0x20];
    BSReadWriteLock rwLock;
};

struct RemoveItemData {
    BSTArray<uint32_t, BSTSmallArrayHeapAllocator<16> > stackIDs;
    TESBoundObject* object;
    int32_t count;
    int32_t reason;
    TESObjectREFR* moveToRef;
    void* pDropLoc;
    void* pRotate;
};

struct LambdaCapture {
    BGSKeyword** apIgnoreKeyword;
    BGSInventoryItemLayout** pbestItem;
    int32_t* ibestVal;
    BSTArray<uint32_t, BSScrapArrayAllocator>* bestStackIDA;
};

extern "C" void* TESForm_GetFormComponent_2(TESForm* form, uint32_t componentId);
extern "C" void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_aa46ac5a(void* invArray, LambdaCapture* lambda);


class TESObjectREFR : public TESForm {
public:
    uint8_t pad20[0xC0];
    TESForm* baseObject;
    uint8_t padE8[0x10];
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;

    TESBoundObject* RemoveMostValuableItem(TESObjectREFR* apOtherContainer, bool abOwner, BGSKeyword* apIgnoreKeyword, bool abDog);
};

// src: PC_PDB_2019 0x1403fe8d0
TESBoundObject* TESObjectREFR::RemoveMostValuableItem(TESObjectREFR* apOtherContainer, bool abOwner, BGSKeyword* apIgnoreKeyword, bool abDog) {
    TESBoundObject* pResult = 0;
    NiPointer<TESObjectREFR> spdroppedWeapon;
    spExtraList->GetDroppedWeapon(spdroppedWeapon, 0);

    if (apOtherContainer) {
        TESObjectREFR* pActor = (apOtherContainer->formType == 0x41) ? apOtherContainer : 0;
        if (spdroppedWeapon.m_pObject && !spdroppedWeapon.m_pObject->IsDeleted() && pActor && !abDog) {
            typedef void (*PickUpObjectFn)(TESObjectREFR*, TESObjectREFR*, int32_t, bool);
            (*reinterpret_cast<PickUpObjectFn**>(pActor))[0x760 / 8](pActor, spdroppedWeapon.m_pObject, 1, true);
        }
    }

    if (this == apOtherContainer) {
        return 0;
    }
    if (!pInventoryList) {
        TESForm* pBase = baseObject;
        if (pBase) {
            void* pContainer = TESForm_GetFormComponent_2(pBase, 0x544E4343);
            if (pContainer) {
                InitInventoryIfRequired(pContainer);
            }
        }
    }
    if (!pInventoryList) {
        return 0;
    }
    {
        {
            BGSInventoryItemLayout* pbestItem = 0;
            BSTArray<uint32_t, BSScrapArrayAllocator> bestStackIDA;
            int32_t ibestVal = 0;
            {
                BGSInventoryList* pInv = pInventoryList;
                LambdaCapture capture;
                capture.apIgnoreKeyword = &apIgnoreKeyword;
                capture.pbestItem = &pbestItem;
                capture.ibestVal = &ibestVal;
                capture.bestStackIDA = &bestStackIDA;
                BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(pInv->rwLock);
                BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_aa46ac5a(pInv->data, &capture);
            }

            if (pbestItem) {
                pResult = pbestItem->object;
                RemoveItemData rem;
                rem.object = pResult;
                rem.count = 0x7FFFFFFF;
                rem.moveToRef = apOtherContainer;
                rem.pDropLoc = 0;
                rem.pRotate = 0;
                rem.reason = abOwner ? 1 : 0;
                bestStackIDA.CopyTo(rem.stackIDs);
                uint32_t handle;
                typedef void (*RemoveItemFn)(TESObjectREFR*, uint32_t*, RemoveItemData*);
                (*reinterpret_cast<RemoveItemFn**>(this))[0x368 / 8](this, &handle, &rem);
            }
        }
    }

    return pResult;
}
}   // namespace ns_TESObjectREFR_RemoveMostValuableItem

// @f4 0x140428930  shared/tesforms/world/TESObjectREFR.cpp:20028
namespace ns_InventoryScoringFunctor_operator_call {
class BGSInventoryItem;
// src: PC_PDB_2019 0x140428930
// BSContainer::ForEachResult InventoryScoringFunctor::operator()(const BGSInventoryItem& arItem)
// (Shared/TESForms/World/TESObjectREFR.cpp): gathers the item's instance data from its stacks, then scores each
// instance for the user; the visit result decides whether the inventory walk goes on.

namespace BSContainer {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayBase constructor / destructor (not declared by the shared header yet).
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        uiCapacity = 0;
        bLocal = 1;
    }

    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class TBO_InstanceData;
class TESBoundObject;
class InventoryScoringFunctor;

typedef BSTArray<TBO_InstanceData*, BSTSmallArrayHeapAllocator<512> > InstanceDataArray;

// The lambda that collects each stack's instance data.
struct CollectLambda
{
    InstanceDataArray* pInstances;
};

// The lambda that scores each collected instance.
struct ScoreLambda
{
    InventoryScoringFunctor* pFunctor;
    const class BGSInventoryItem* pItem;
};

// BSTArray<TBO_InstanceData*, BSTSmallArrayHeapAllocator<512> >::ForEach<lambda>
BSContainer::ForEachResult BSTArray_ForEach_TBO_InstanceData(InstanceDataArray* apArray, ScoreLambda& arFunctor);

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    void ForEachStack(CollectLambda& arFunctor) const;   // ForEachStack<lambda>

    TESBoundObject* pObject;   // 00
    void* spStackData;         // 08
};

// src: PC_PDB_2019 (InventoryScoringFunctor)
class InventoryScoringFunctor
{
public:
    virtual BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

    const TESForm* pUser;                 // 08
    void* BestCandidate[2];               // 10 BGSObjectInstance
    unsigned int uiBestCandidateCount;    // 20
    float fBestScore;                     // 24
};

BSContainer::ForEachResult InventoryScoringFunctor::operator()(const BGSInventoryItem& arItem)
{
    InstanceDataArray instances;
    CollectLambda collect = { &instances };
    arItem.ForEachStack(collect);
    ScoreLambda score = { this, &arItem };
    return BSTArray_ForEach_TBO_InstanceData(&instances, score);
}
}   // namespace ns_InventoryScoringFunctor_operator_call
