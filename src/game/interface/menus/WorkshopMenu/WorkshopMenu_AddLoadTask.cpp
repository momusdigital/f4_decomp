#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "shared/QueuedFile.h"

// vftables of nsInventory3DManager::WorkshopMenuItemLoadTask (PostFlushNotify and QueuedFile bases)
extern uint64_t nsInventory3DManager_WorkshopMenuItemLoadTask_vftable_BSResource;
extern uint64_t nsInventory3DManager_WorkshopMenuItemLoadTask_vftable_QueuedFile;
extern uint64_t pPlayer_2;
extern float fWorkshopFadeOut3DAlpha_uValue_str;


// src: RTTI
class TESBoundObject : public TESForm {
};

// src: RTTI
class TESObjectREFR : public TESBoundObject {
public:
    TESObjectREFR();                                   // src: PC_PDB_2019 0x1403eb590
    void SetOwner(TESForm* apOwner);                   // src: PC_PDB_2019 0x14047f0e0
};

inline void* operator new(size_t, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) {}

// Holder of the owner given to workshop preview references.
struct WorkshopOwnerSource {
    uint8_t unk00[0xe0];
    TESForm* owner;
};


namespace nsInventory3DManager {
    // src: RTTI (0xf8 bytes; QueuedFile at +0x00, BSResource::IEntryDB::PostFlushNotify at +0x60)
    class NewInventoryMenuItemLoadTask {
    public:
        QueuedFile* AsQueuedFile() { return reinterpret_cast<QueuedFile*>(this); }

        void* pQueuedFileVtbl;                         // +0x00
        uint8_t unk08[0x58];
        void* pPostFlushNotifyVtbl;                    // +0x60
    };
}


// One element of the load-task array: the task and the slot position it is shown at.
struct WorkshopLoadTaskEntry {
    nsInventory3DManager::NewInventoryMenuItemLoadTask* task;
    NiPoint3 position;
};

// The menu's load-task array: BSTArray<BSTTuple<NiPointer<NewInventoryMenuItemLoadTask>, NiPoint3>>.
struct WorkshopLoadTaskArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: RTTI
class WorkshopMenu {
public:
    void AddLoadTask(WorkshopLoadTaskArray& arLoadTaskA, TESForm* apForm, unsigned short auiRow, unsigned int auiPos,
                     unsigned int auiAvailableCount, unsigned int auiUnadjustedColumn, unsigned int auiUniqueIndex);
};

// nsInventory3DManager::NewInventoryMenuItemLoadTask::NewInventoryMenuItemLoadTask (constructs in place)
void nsInventory3DManager_NewInventoryMenuItemLoadTask_ctor(nsInventory3DManager::NewInventoryMenuItemLoadTask* apTask, TESForm* apForm, TESBoundObject* apObject,
                   TESObjectREFR* apRef, unsigned int auiUniqueIndex, float afScale, unsigned int auiMode);
extern "C" {
void TESForm_SetTemporary(TESForm* form);
uint32_t BSTArray_Add_WorkshopMenuItemLoadTask(WorkshopLoadTaskArray* array, nsInventory3DManager::NewInventoryMenuItemLoadTask* task,
                       const NiPoint3& position);
}

// src: PC_PDB_2019 0x140bf3240
void WorkshopMenu::AddLoadTask(WorkshopLoadTaskArray& arLoadTaskA, TESForm* apForm, unsigned short auiRow,
                               unsigned int auiPos, unsigned int auiAvailableCount, unsigned int auiUnadjustedColumn,
                               unsigned int auiUniqueIndex)
{
    TESBoundObject* bound = dynamic_cast<TESBoundObject*>(apForm);
    if (!bound)
        return;

    void* refrMemory = MemoryManager::Instance().Allocate(0x110, 0x10, true);
    TESObjectREFR* reference;
    if (refrMemory)
        reference = new (refrMemory) TESObjectREFR();
    else
        reference = 0;
    TESForm_SetTemporary(reference);
    reference->SetOwner(reinterpret_cast<WorkshopOwnerSource*>(pPlayer_2)->owner);

    void* taskMemory = MemoryManager::Instance().Allocate(0xf8, 0, false);
    nsInventory3DManager::NewInventoryMenuItemLoadTask* task;
    if (taskMemory) {
        float scale = auiAvailableCount > 0 ? 0.0f : fWorkshopFadeOut3DAlpha_uValue_str;
        task = static_cast<nsInventory3DManager::NewInventoryMenuItemLoadTask*>(taskMemory);
        nsInventory3DManager_NewInventoryMenuItemLoadTask_ctor(task, apForm, bound, reference, auiUniqueIndex, scale, 1);
        task->pQueuedFileVtbl = &nsInventory3DManager_WorkshopMenuItemLoadTask_vftable_QueuedFile;
        task->pPostFlushNotifyVtbl = &nsInventory3DManager_WorkshopMenuItemLoadTask_vftable_BSResource;
    } else {
        task = 0;
    }

    NiPoint3 point;
    point.x = static_cast<float>(auiRow);
    point.y = static_cast<float>(auiPos);
    point.z = static_cast<float>(auiUnadjustedColumn);
    BSTArray_Add_WorkshopMenuItemLoadTask(&arLoadTaskA, task, point);

    WorkshopLoadTaskEntry* elements = static_cast<WorkshopLoadTaskEntry*>(arLoadTaskA.allocator.data);
    elements[arLoadTaskA.base.size - 1].task->AsQueuedFile()->QueueMe();
}
