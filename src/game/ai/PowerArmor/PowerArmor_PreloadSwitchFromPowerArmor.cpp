#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "SEX.h"
#include "types/BaseExtraList.h"
#include "types/TESContainer.h"
enum IO_TASK_PRIORITY { Immediate = 0 };
struct EngineAllocated {
    static void *operator new(size_t size) throw() {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
};
class QueuedFile : public EngineAllocated {
  public:
    QueuedFile(IO_TASK_PRIORITY, QueuedFile *, bool) throw();
    virtual ~QueuedFile();
    void QueueMe() throw();

    char queueState[0x28];
    volatile long refCount;
    char queueTail[0x2c];
};

struct BSTSmartPointerGamebryoRefCount;
template <class T, class Policy> class BSTSmartPointer {
  public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        T *p = ptr;
        if (p) {
            unsigned remaining = _InterlockedDecrement(&p->refCount);
            if (!remaining)
                delete p;
        }
    }
    BSTSmartPointer &operator=(T *file) {
        T *old = ptr;
        if (old != file) {
            if (file)
                _InterlockedIncrement(&file->refCount);
            ptr = file;
            if (old && !_InterlockedDecrement(&old->refCount))
                delete old;
        }
        return *this;
    }
    T *ptr;
};

template <class T> class BSAutoQueuedResourceCollection {
  public:
    BSAutoQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile *apParent)
        : spCollection(), pParent(apParent), ePriority(aePriority) {}
    virtual ~BSAutoQueuedResourceCollection() {
        if (spCollection.ptr)
            spCollection.ptr->QueueMe();
    }
    BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;
    QueuedFile *pParent;
    IO_TASK_PRIORITY ePriority;
};

namespace TESModelDB {
class TESQueuedHandles : public QueuedFile {};
} // namespace TESModelDB
typedef BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> ModelQueue;
template <class T> struct ReadPolicy {
    static void Lock(T &l) { l.LockForRead(); }
    static void Unlock(T &l) { l.UnlockRead(); }
};
template <class T> struct WritePolicy {
    static void Lock(T &l) { l.LockForWrite(); }
    static void Unlock(T &l) { l.UnlockWrite(); }
};
class BSExtraData : public EngineAllocated {
  public:
    virtual ~BSExtraData();
    BSExtraData *pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};
class ExtraPowerArmorPreload : public BSExtraData {
  public:
    ExtraPowerArmorPreload() throw();
    BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount> spQueuedFile;
    void *modelData;
};
class TESRace;
class Actor;
class ExtraAnimGraphPreload : public BSExtraData {
  public:
    ExtraAnimGraphPreload(TESRace *) throw();
    bool LoadAnimGraphs(Actor &, TESObjectREFR *) throw();
    char graphState[0x168 - sizeof(BSExtraData)];
};
class ExtraDataList {
  public:
    void *refState;
    BaseExtraList kExtraData;
    BSReadWriteLock kExtraRWLock;
    void AddExtra(BSExtraData *extra) {
        BSAutoLock<BSReadWriteLock, WritePolicy> guard(kExtraRWLock);
        kExtraData.AddExtra(extra);
    }
};
template <class T> struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T *begin() const { return empty() ? 0 : static_cast<T *>(data); }
    T *end() const { return empty() ? 0 : static_cast<T *>(data) + size; }
};
class TESObjectARMO : public TESForm {
  public:
    struct ArmorAddon {
        unsigned index;
        class TESObjectARMA *armorAddon;
    };
    char armorData[0x2a8 - sizeof(TESForm)];
    ItemArray<ArmorAddon> ModelArray;
};
class TESRace : public TESForm {
  public:
    char raceData[0x60 - sizeof(TESForm)];
    TESObjectARMO *pSkin;
};
class BGSInventoryItem {
  public:
    class TESBoundObject *pObject;
    class Stack *spStackData;
    static BGSInventoryItem &GetScratchItem() throw();
};
class BGSInventoryList {
  public:
    char eventSource[0x58];
    ItemArray<BGSInventoryItem> DataA;
    float fCachedWeight;
    unsigned hOwner;
    BSReadWriteLock RWLock;
};
class TESObjectREFR : public TESForm {
  public:
    char refData[0xf8 - sizeof(TESForm)];
    BGSInventoryList *pInventoryList;
    ExtraDataList *spExtraList;
};
class Actor : public TESObjectREFR {
  public:
    char actorData[0x418 - sizeof(TESObjectREFR)];
    TESRace *pRace;
    SEX GetSex() const throw();
};
extern Actor *TESObjectREFR_pPlayerRefr;
struct QueueAddonsFunctor {
    ModelQueue &queuedModel;
    SEX sex;
    bool player;
    QueueAddonsFunctor(ModelQueue &q, SEX s, bool p) : queuedModel(q), sex(s), player(p) {}
};
struct InventoryVisitor {
    QueueAddonsFunctor &queue;
};
struct ContainerVisitor {
    BGSInventoryItem &item;
    InventoryVisitor &visitor;
};
extern void UnloadPowerArmorPreloadData(Actor &) throw();
extern int QueueAddonsFunctor_operator_call(QueueAddonsFunctor *, const TESObjectARMO::ArmorAddon &) throw();
extern void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6afe4bd(ItemArray<BGSInventoryItem> *, InventoryVisitor &) throw();
extern TESContainer *TESObjectREFR_HasContainer(TESObjectREFR const *) throw();
extern void TESContainer_ForEachContainerObject_lambda_35866f85(TESContainer *, ContainerVisitor &) throw();
namespace PowerArmor {
// src: PC_PDB_2019 0x1409ce020
void PreloadSwitchFromPowerArmor(Actor &arWearer, TESObjectREFR &arArmorFurniture) throw() {
    UnloadPowerArmorPreloadData(arWearer);
    ExtraPowerArmorPreload *preload = new ExtraPowerArmorPreload();
    preload->spQueuedFile = new QueuedFile(Immediate, 0, true);
    ModelQueue queuedModel(Immediate, preload->spQueuedFile.ptr);
    QueueAddonsFunctor queueAddonsFunctor(queuedModel, arWearer.GetSex(), &arWearer == TESObjectREFR_pPlayerRefr);
    if (TESObjectARMO *skin = arWearer.pRace->pSkin) {
        ItemArray<TESObjectARMO::ArmorAddon> *addons = &skin->ModelArray;
        if (addons) {
            for (auto it = addons->begin(), end = addons->end(); it != end; ++it)
                if (QueueAddonsFunctor_operator_call(&queueAddonsFunctor, *it) != 1)
                    break;
        }
    }
    {
        InventoryVisitor visitor = {queueAddonsFunctor};
        if (BGSInventoryList *list = arWearer.pInventoryList) {
            BSAutoLock<BSReadWriteLock, ReadPolicy> guard(list->RWLock);
            BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6afe4bd(&list->DataA, visitor);
        } else if (TESContainer *container = TESObjectREFR_HasContainer(&arWearer)) {
            ContainerVisitor contents = {BGSInventoryItem::GetScratchItem(), visitor};
            TESContainer_ForEachContainerObject_lambda_35866f85(container, contents);
        }
    }
    ExtraAnimGraphPreload *graph = new ExtraAnimGraphPreload(arWearer.pRace);
    graph->LoadAnimGraphs(arWearer, &arArmorFurniture);
    arWearer.spExtraList->AddExtra(preload);
    arWearer.spExtraList->AddExtra(graph);
}
} // namespace PowerArmor
