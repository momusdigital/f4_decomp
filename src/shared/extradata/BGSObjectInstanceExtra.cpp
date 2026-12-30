// Functions of shared/extradata/BGSObjectInstanceExtra in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSSpinLock.h"
#include <atomic>
#include "NiObject.h"
#include <stdarg.h>
#include <stdio.h>
#include <wchar.h>
#include <memory>
#include "BSExtraData.h"
#include "shared/Collector.h"
#include "shared/DatabaseHandles.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/InitObject.h"
#include "shared/ManagedObject.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/RecordTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/ArrayCount.h"
#include "shared/BSDataBufferHeapAllocator.h"
#include "Setting.h"
#include "shared/FixedString.h"
#include "BSTArray_inst.h"
#include "shared/Form.h"
#include "shared/NiTObjectArray.h"
#include "TESFileContainer.h"
#include "types/ScrapHeap.h"
#include "types/ContainerItemExtra.h"
#include "shared/ReadWriteLock.h"
#include "types/TBO_InstanceData.h"
#include "types/TESObject.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "types/TESFullName.h"
#include "types/EquippedItem.h"
#include "types/BSGeometrySegmentData.h"
#include "types/BSGeometry.h"
#include "types/LOADED_REF_DATA.h"

// @f4 0x14003b520  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSObjectInstanceExtra_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSObjectInstanceExtra_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_3917b636_operator_call

// @f4 0x14003b570  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSObjectInstanceExtra_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSObjectInstanceExtra_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_4b841932_operator_call

// @f4 0x14003b7f0  shared/extradata/BGSObjectInstanceExtra.cpp:184
extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, uint32_t flags);
void* BSTDataBuffer_1_BSDataBufferHeapAllocator_ctor_BGSObjectInstanceExtra(void* storage, const void* source);
}

class BGSObjectInstanceExtra {
public:
    BGSObjectInstanceExtra(const BGSObjectInstanceExtra& source);
    virtual ~BGSObjectInstanceExtra();

private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
    void* instanceData;
    uint16_t itemIndex;
};

// src: BGSObjectInstanceExtra vftable symbol
BGSObjectInstanceExtra::BGSObjectInstanceExtra(const BGSObjectInstanceExtra& source)
{
    type = 0x35;
    next = 0;
    flags = 0;
    itemIndex = source.itemIndex;

    if (source.instanceData) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
        if (storage) {
            instanceData = BSTDataBuffer_1_BSDataBufferHeapAllocator_ctor_BGSObjectInstanceExtra(storage, source.instanceData);
            return;
        }

        instanceData = 0;
        return;
    }

    instanceData = 0;
}

// @f4 0x14003b8c0  shared/extradata/BGSObjectInstanceExtra.cpp:195
namespace ns_BGSObjectInstanceExtra_dtor {
extern "C" char BGSObjectInstanceExtra_vftable[];
extern "C" char BSExtraData_vftable[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, int);
extern "C" void BSTDataBuffer_1_BSDataBufferHeapAllocator_FreeBuffer(void* p);

struct BGSObjectInstanceExtra { void* vtbl; char pad[0x10]; void* p18; };

void BGSObjectInstanceExtra_dtor(BGSObjectInstanceExtra* self)
{
    void* p = self->p18;
    self->vtbl = BGSObjectInstanceExtra_vftable;
    if (p) {
        BSTDataBuffer_1_BSDataBufferHeapAllocator_FreeBuffer(p);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
        self->vtbl = BSExtraData_vftable;
    } else {
        self->vtbl = BSExtraData_vftable;
    }
}
}   // namespace ns_BGSObjectInstanceExtra_dtor

// @f4 0x14003b950  shared/extradata/BGSObjectInstanceExtra.cpp:1034
namespace ns_BGSObjectInstanceExtra_GetItem {
struct BGSObjectInstanceExtra {
    uint8_t prefix[0x20];
    uint16_t usItemIndex;
    void* GetItem(void* source) const;
};

struct ObjectRecord {
    uint64_t header;
    BSTArrayHeapAllocator objects;
    BSTArrayBase objectCount;
};

extern "C" ObjectRecord* TESForm_GetFormComponent(void* source, uint32_t type);

void* BGSObjectInstanceExtra::GetItem(void* arObject) const
{
    if (usItemIndex != 0xffff) {
        const ObjectRecord* record = TESForm_GetFormComponent(arObject, 0x544a424f);
        if (record) {
            const uint32_t index = usItemIndex;
            if (index < record->objectCount.size)
                return static_cast<void* const*>(record->objects.data)[index];
        }
    }
    return 0;
}
}   // namespace ns_BGSObjectInstanceExtra_GetItem

// @f4 0x14003b9a0  shared/extradata/BGSObjectInstanceExtra.cpp:895
namespace ns_BGSObjectInstanceExtra_GetNumMods {
class BGSObjectInstanceExtra;
extern "C" void BGSObjectInstanceExtra_ForEachModIndexData_lambda_400aa30d(void* self, void* arguments);

uint32_t BGSObjectInstanceExtra_GetNumMods(void* self, bool abIgnoreCollections)
{
    uint32_t uiresult = 0;
    void* arguments[] = { &abIgnoreCollections, &uiresult };
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_400aa30d(self, arguments);
    return uiresult;
}
}   // namespace ns_BGSObjectInstanceExtra_GetNumMods

// @f4 0x14003b9e0  shared/extradata/BGSObjectInstanceExtra.cpp:219
namespace ns_BGSObjectInstanceExtra_Queue_TESModelDB_TESQueuedHandles {
class BGSObjectInstanceExtra;
struct B { void* p0; void* p1; void* p2; void* p3; };
struct A { void* ptr; };

extern "C" void BGSObjectInstanceExtra_ForEachModIndexData_lambda_89d22ce3(void* p, A* a);

uint32_t BGSObjectInstanceExtra_Queue_TESModelDB_TESQueuedHandles(void* self, void* arQueue, void* arArgs, bool aForPlayer)
{
    uint32_t uiqueued = 0;
    A a;
    B bb;
    bb.p0 = &uiqueued;
    bb.p1 = arQueue;
    bb.p2 = arArgs;
    bb.p3 = &aForPlayer;
    a.ptr = &bb;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_89d22ce3(self, &a);
    return uiqueued;
}
}   // namespace ns_BGSObjectInstanceExtra_Queue_TESModelDB_TESQueuedHandles

// @f4 0x14003ba30  shared/extradata/BGSObjectInstanceExtra.cpp:206
namespace ns_BGSObjectInstanceExtra_Queue_QueueData {
struct CountInput {
    uint64_t reserved;
    void* first;
    void* second;
};

struct CountContext {
    uint32_t* count;
    void* first;
    void* second;
    bool* flag;
};

extern "C" void BGSObjectInstanceExtra_ForEachModIndexData_lambda_89d22ce3(void* self, CountContext** context);

// src: supplied disassembly
uint32_t CountWithContext(void* self, const CountInput* input)
{
    bool flag = false;
    uint32_t count = 0;
    CountContext context = { &count, input->first, input->second, &flag };
    CountContext* contextPtr = &context;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_89d22ce3(self, &contextPtr);
    return count;
}
}   // namespace ns_BGSObjectInstanceExtra_Queue_QueueData

// @f4 0x14003ba90  shared/extradata/BGSObjectInstanceExtra.cpp:240
namespace ns_BGSObjectInstanceExtra_Queue_BSAutoQueuedResourceCollection {
class BGSObjectInstanceExtra;
struct CountVisitor
{
    uint32_t& count;
    const void* first;
    const void* second;
    bool& flag;
};

extern "C" void BGSObjectInstanceExtra_ForEachModIndexData_lambda_01bd8345(void* self, CountVisitor** visitor);

uint32_t BGSObjectInstanceExtra_Queue_BSAutoQueuedResourceCollection(BGSObjectInstanceExtra* self, const void* first, const void* second, bool abForPlayer)
{
    uint32_t count = 0;
    CountVisitor visitor = { count, first, second, abForPlayer };
    CountVisitor* callback = &visitor;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_01bd8345(self, &callback);
    return count;
}
}   // namespace ns_BGSObjectInstanceExtra_Queue_BSAutoQueuedResourceCollection

// @f4 0x14003c3b0  shared/extradata/BGSObjectInstanceExtra.cpp:704
namespace ns_BGSObjectInstanceExtra_HasMod {
class BGSObjectInstanceExtra;
struct B { void* p0; void* p1; };
struct A { void* ptr; };

extern "C" void BGSObjectInstanceExtra_ForEachModIndexData_lambda_5b40e9bd(void* p, A* a);

uint8_t BGSObjectInstanceExtra_HasMod(BGSObjectInstanceExtra* p, void* data)
{
    uint8_t result = 0;
    A a;
    B b;
    b.p0 = &result;
    b.p1 = data;
    a.ptr = &b;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_5b40e9bd(p, &a);
    return result;
}
}   // namespace ns_BGSObjectInstanceExtra_HasMod

// @f4 0x14003c840  shared/extradata/BGSObjectInstanceExtra.cpp:259
namespace ns_BGSObjectInstanceExtra_TryQueue {
struct ExtraData;

void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock) throw();
ExtraData* BaseExtraList_GetExtraData(void* list, uint8_t type) throw();

// Holds a read lock for its lifetime.
struct ScopedReadLock
{
    ScopedReadLock(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ScopedReadLock()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

    ReadWriteLock* lock;
};

// Extra-data list of an object: the entries at 0x08 and their lock at 0x20.
struct ExtraDataList
{
    uint8_t headerData[0x08];
    uint8_t entries[0x18];  // 0x08
    uint8_t lock[0x08];     // 0x20
};

// Object whose extra-data list sits at 0x100.
struct TESObjectREFR
{
    uint8_t headerData[0x100];
    ExtraDataList* spExtraList;  // 0x100
};

// The query: the object to inspect and the two values the visitor matches against.
class QueuedReference;
struct QueueData
{
    TESObjectREFR* pRef;
    QueuedReference* firstKey;   // 0x08
    void* secondKey;  // 0x10
};

// Visitor state handed to the walk over the extra data.
struct CountVisitor
{
    uint32_t* count;
    void* firstKey;   // 0x08
    void* secondKey;  // 0x10
    bool* stop;       // 0x18
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_89d22ce3(ExtraData* data, CountVisitor** visitor);

// Counts the matching entries of the object's type 0x35 extra data; zero when it has none.
uint32_t BGSObjectInstanceExtra_TryQueue(const QueueData& query)
{
    ExtraDataList* extraList = query.pRef->spExtraList;
    ExtraData* data;
    {
        ScopedReadLock lock(reinterpret_cast<ReadWriteLock*>(extraList->lock));
        data = BaseExtraList_GetExtraData(extraList->entries, 0x35);
    }
    if (data)
    {
        bool stop = false;
        uint32_t count = 0;
        CountVisitor visitor = { &count, query.firstKey, query.secondKey, &stop };
        CountVisitor* visitorRef = &visitor;
        BGSObjectInstanceExtra_ForEachModIndexData_lambda_89d22ce3(data, &visitorRef);
        return count;
    }
    return 0;
}
}   // namespace ns_BGSObjectInstanceExtra_TryQueue

// @f4 0x14003c8f0  shared/extradata/BGSObjectInstanceExtra.cpp:449
namespace ns_BGSObjectInstanceExtra_TryAttach3D {

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw(); // lock for read
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw(); // unlock read

struct BSReadLocker {
    BSReadLocker(BSReadWriteLock* lock) : lock(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSReadLocker()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
    BSReadWriteLock* lock;
};

struct ExtraDataList {
    void* unk00;
    BSExtraData* data;           // 08
    void* ExtraData_ppTail;
    void* ExtraData_pFlags;
    BSReadWriteLock lock; // 20
};

struct ExtraOwner {
    char unk00[0x100];
    ExtraDataList* extraList; // 100
};

BSExtraData* BaseExtraList_GetExtraData(void* data, uint8_t type) throw();

struct ExtraHolder {
    int ApplyExtraData();

    ExtraOwner* owner;
};

int BGSObjectInstanceExtra_Attach3D(BSExtraData* extra, ExtraHolder* holder);

// src: reasoned name (looks up extra data type 0x35 under the list's read lock and applies it)
int ExtraHolder::ApplyExtraData()
{
    ExtraDataList* list = owner->extraList;
    BSExtraData* extra;
    {
        BSReadLocker locker(&list->lock);
        extra = BaseExtraList_GetExtraData(&list->data, 0x35);
    }
    if (extra) {
        return BGSObjectInstanceExtra_Attach3D(extra, this);
    }
    return 0;
}
}   // namespace ns_BGSObjectInstanceExtra_TryAttach3D

// @f4 0x14003c970  shared/extradata/BGSObjectInstanceExtra.cpp:460
namespace ns_BGSObjectInstanceExtra_MakeCopy {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// Thread-local allocation tag at .tls + 0x9c0.
extern __declspec(thread) int etMemContextS;

void* MemoryManager_Allocate(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
void MemoryManager_UpdateInitState(void* aBuffer, void* aFence);


void* BGSObjectInstanceExtra_ctor(void* aMemory, BSExtraData* aForm);

// Saves the thread-local allocation tag on construction.
struct AllocationTagScope {
    int saved;
    AllocationTagScope(int aTag) : saved(etMemContextS) { etMemContextS = aTag; }
};

// BGSObjectInstanceExtra::MakeCopy  // src: PDB 1.10.155
void* BGSObjectInstanceExtra_MakeCopy(BSExtraData* arCopy)
{
    AllocationTagScope scope(0x5e);

    if (arCopy->cEtype == 0x35)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x28, 0, false);
        if (memory)
        {
            void* result = BGSObjectInstanceExtra_ctor(memory, arCopy);
            etMemContextS = scope.saved;
            return result;
        }
    }

    etMemContextS = scope.saved;
    return 0;
}
}   // namespace ns_BGSObjectInstanceExtra_MakeCopy

// @f4 0x14003ca20  shared/extradata/BGSObjectInstanceExtra.cpp:607
namespace ns_BGSObjectInstanceExtra_GetModFromID {
extern "C" void* TESForm_GetFormByNumericID();

void* BGSObjectInstanceExtra_GetModFromID()
{
    void* result = nullptr;
    void* p = TESForm_GetFormByNumericID();
    if (p && *(uint8_t*)((char*)p + 0x1a) == 0x90)
        result = p;
    return result;
}
}   // namespace ns_BGSObjectInstanceExtra_GetModFromID

// @f4 0x14003cd00  shared/extradata/BGSObjectInstanceExtra.cpp:1079
namespace ns_BGSObjectInstanceExtra_AlreadyAttached {
// addr: 0x14003cd00
// src: reasoned, PC_PDB_2019 0x14003cd00
// BGSObjectInstanceExtra::AlreadyAttached
//
// Walks the fade node's flattened geometry array and reports whether one of
// the geometries already carries this attachment mod at the requested rank.

class LocalBSFixedString;

// Extra data attached to a geometry for one attachment mod.
class NiExtraData {
public:
    void* unk00;
    void* unk08;
    void* m_kName_pData;
    void* unk18;
    void* unk20;
    unsigned int formID;   // +0x28  the attachment mod's form id
    unsigned char rank;    // +0x2c  the attachment rank
};

class LocalNiObjectNET {
public:
    // NiObjectNET::GetExtraData
    NiExtraData* NiObjectNET_GetExtraData(const LocalBSFixedString& arName) const;
};

// One record of BSFadeNode::kGeomArray; the geometry pointer sits at 0x10.
struct FlattenedGeometryData {
    void* unk00;
    void* unk08;
    LocalNiObjectNET* spGeometry;   // +0x10
    void* unk18;
};

// BSFadeNode::kGeomArray: heap allocator block followed by the element count.
class GeometryArray {
public:
    FlattenedGeometryData* begin() const { return size == 0 ? nullptr : data; }
    FlattenedGeometryData* end() const { return size == 0 ? nullptr : data + size; }

    FlattenedGeometryData* data;   // +0x00
    unsigned int capacity;                   // +0x08
    unsigned int unk0c;                      // +0x0c
    unsigned int size;                       // +0x10
};

// BSFadeNode: only the geometry array at 0x168 is used here.
class LocalBSFadeNode {
public:
    char pad000[0x168];
    GeometryArray kGeomArray;   // +0x168
};

// BGSMod::Attachment::Mod: only the TESForm form id is used here.
class LocalMod {
public:
    void* unk00;
    void* unk08;
    unsigned int flags;    // +0x10
    unsigned int formID;   // +0x14
};

extern LocalBSFixedString BSConnectPoint_ChildOrigin_TagS;

class BSFadeNode {
public:
    static char BGSObjectInstanceExtra_AlreadyAttached(const LocalBSFadeNode& arRoot, const LocalMod& arMod, const char* apSuffix);
};

// The result is carried as a byte narrowed from the predicate's integer result.
char BSFadeNode::BGSObjectInstanceExtra_AlreadyAttached(const LocalBSFadeNode& arRoot, const LocalMod& arMod, const char* apSuffix)
{
    unsigned int modID = arMod.formID;
    int rank = apSuffix ? *apSuffix - '0' : 0;

    // Tests one geometry record for extra data naming this mod at this rank.
    auto hasAttachment = [modID, rank](const FlattenedGeometryData& arData) -> int {
        LocalNiObjectNET* pGeometry = arData.spGeometry;
        if (pGeometry) {
            NiExtraData* pExtra = pGeometry->NiObjectNET_GetExtraData(BSConnectPoint_ChildOrigin_TagS);
            return pExtra && pExtra->formID == modID && rank == pExtra->rank;
        }
        return 0;
    };

    char found = 0;
    for (FlattenedGeometryData* pGeom = arRoot.kGeomArray.begin(), *pEnd = arRoot.kGeomArray.end(); pGeom != pEnd; ++pGeom) {
        found = (char)hasAttachment(*pGeom);
        if (found)
            break;
    }
    return found;
}
}   // namespace ns_BGSObjectInstanceExtra_AlreadyAttached

// @f4 0x14003cdc0  shared/extradata/BGSObjectInstanceExtra.cpp:1053
namespace ns_BGSObjectInstanceExtra_GenerateName {



template <>
class BSStringT<char, -1, DynamicMemoryManagementPol> {
public:
    bool Set(const char* apText, uint64_t auiLength = 0);

    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;


class TESBoundObject : public TESObject {
};


namespace BGSMod {
namespace Template {
class Item : public TESFullName {
public:
    bool IsCustomName() const { return GetFullNameLength() && !(cFlags & 2); }

    void* pAddonModels;
    uint32_t uiNumAddons;
    uint32_t uiReserved1C;
    void* pKeywordData;
    void* pModEntries;
    uint32_t uiParentIndex;
    uint16_t usLevelMask;
    uint8_t cMinLevel;
    uint8_t cFlags;
};

class Items : public BaseFormComponent {
public:
    BSTArrayHeapAllocator kStorage;
    BSTArrayBase kEntries;

    const Item* GetItem(unsigned int auiIndex) const {
        return auiIndex < kEntries.size ? static_cast<Item* const*>(kStorage.data)[auiIndex] : 0;
    }
};
}
}

class BGSInstanceNamingRules {
public:
    bool GenerateName(const TESBoundObject& arObject, TBO_InstanceData* apInstanceData, BSString& arOut) const;
};

extern "C" const BaseFormComponent* TESForm_GetFormComponent(const TESForm* apForm, unsigned int auiChunkID);

template <class T>
const T* GetFormComp(const TESForm& arForm, unsigned int auiChunkID) {
    return static_cast<const T*>(TESForm_GetFormComponent(&arForm, auiChunkID));
}

class BGSInstanceNamingRulesForm : public BaseFormComponent {
public:
    const BGSInstanceNamingRules* GetRules() const { return pNamingRules; }

    const BGSInstanceNamingRules* pNamingRules;
};


class BGSObjectInstanceExtra : public BSExtraData {
public:
    bool GenerateName(const TESBoundObject& arObject, TBO_InstanceData* apInstanceData, BSString& arOut);

    const BGSMod::Template::Item* LookupTemplateItem(const TESBoundObject& arObject) const {
        if (usItemIndex == 0xFFFF) {
            return 0;
        }
        const BGSMod::Template::Items* pItems = GetFormComp<BGSMod::Template::Items>(arObject, 'TJBO');
        return pItems ? pItems->GetItem(usItemIndex) : 0;
    }

    const void* pValues;
    uint16_t usItemIndex;
};

// src: PC_PDB_2019 0x14003cdc0
bool BGSObjectInstanceExtra::GenerateName(const TESBoundObject& arObject, TBO_InstanceData* apInstanceData, BSString& arOut)
{
    bool bRet = true;
    const BGSMod::Template::Item* pItem = LookupTemplateItem(arObject);
    if (!pItem || !pItem->IsCustomName()) {
        const BGSInstanceNamingRulesForm* pRulesForm = GetFormComp<BGSInstanceNamingRulesForm>(arObject, 'RNIC');
        const BGSInstanceNamingRules* pRules = pRulesForm ? pRulesForm->GetRules() : 0;
        if (!pRules || !pRules->GenerateName(arObject, apInstanceData, arOut)) {
            bRet = false;
        }
    } else {
        arOut.Set(pItem->GetFullName());
    }
    return bRet;
}
}   // namespace ns_BGSObjectInstanceExtra_GenerateName

// @f4 0x14003d600  shared/extradata/BGSObjectInstanceExtra.cpp:1419
namespace ns_BGSObjectInstanceExtra_RecreateSubsegmentDamage {
// Fun with the original layout; source provenance: PC_PDB_2019 0x14003d600
struct Thing;
extern "C" {
    extern Thing* ActorPreventSubsegmentDamage_DO_pForm;
    extern Thing* ActorAllowSubsegmentDamage_DO_pForm;
    void BGSBodyPartData_ForEachPart_lambda_efe74f4e(void* bodyData, const void* functor);
    void* Actor_GetBodyPartData(const Thing* actor);
    void BSTArrayBase_ctor(void* base);
    void BSTArrayBase_dtor(void* base);
    void BSScrapArrayAllocator_Deallocate(void* alloc);
}

struct Thing;

struct TESObjectREFR {
    virtual void unused0() {}
    virtual bool check(void* a, void* b) { (void)a; (void)b; return false; }
};

struct FlagHolder {
    uint8_t pad00[0x1d8];
    uint32_t flags;
};

struct Thing {
    virtual void v0() = 0;
    virtual void GetFormComponentType() = 0;
    virtual void InitializeDataComponent() = 0;
    virtual void ClearDataComponent() = 0;
    virtual void InitComponent() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void InitializeData() = 0;
    virtual void ClearData() = 0;
    virtual void Load() = 0;
    virtual void LoadPartial() = 0;
    virtual void LoadEdit() = 0;
    virtual void CreateDuplicateForm() = 0;
    virtual void AddChange() = 0;
    virtual void RemoveChange() = 0;
    virtual void FindInFileFast() = 0;
    virtual void CheckSaveGame() = 0;
    virtual void SaveGame() = 0;
    virtual void LoadGame() = 0;
    virtual void InitLoadGame() = 0;
    virtual void FinishLoadGame() = 0;
    virtual void Revert() = 0;
    virtual void InitItemImpl() = 0;
    virtual void GetRevertFile() = 0;
    virtual void GetDescriptionOwnerFile() = 0;
    virtual void GetSavedFormType() = 0;
    virtual void GetFormDetailedString() = 0;
    virtual void GetKnown() = 0;
    virtual void GetRandomAnim() = 0;
    virtual void GetPlayable() = 0;
    virtual void IsHeadingMarker() = 0;
    virtual void IsHeadtrackMarker() = 0;
    virtual void GetDangerous() = 0;
    virtual void QHasCurrents() = 0;
    virtual void GetObstacle() = 0;
    virtual void QIsLODLandObject() = 0;
    virtual void GetOnLocalMap() = 0;
    virtual void GetMustUpdate() = 0;
    virtual void SetOnLocalMap() = 0;
    virtual void GetIgnoredBySandbox() = 0;
    virtual void SetDelete() = 0;
    virtual void SetAltered() = 0;
    virtual void SaveObjectBound() = 0;
    virtual void LoadObjectBound() = 0;
    virtual void SavePreviewTransform() = 0;
    virtual void LoadPreviewTransform() = 0;
    virtual void IsBoundObject() = 0;
    virtual void IsObject() = 0;
    virtual void IsMagicItem() = 0;
    virtual void IsWater() = 0;
    virtual void v50() = 0;
    virtual void v51() = 0;
    virtual void GetRefCount() = 0;
    virtual void GetTextForParsedSubTag() = 0;
    virtual void Copy() = 0;
    virtual void BelongsInGroup() = 0;
    virtual void CreateGroupData() = 0;
    virtual void GetFormEditorIDLength() = 0;
    virtual void GetFormEditorID() = 0;
    virtual void SetFormEditorID() = 0;
    virtual void IsParentForm() = 0;
    virtual void IsParentFormTree() = 0;
    virtual void IsFormTypeChild() = 0;
    virtual void LoopingActivate() = 0;
    virtual void Activate() = 0;
    virtual void SetFormID() = 0;
    virtual void GetObjectTypeName() = 0;
    virtual void QAvailableInGame() = 0;
    virtual void GetObjectTemplate() = 0;
    virtual void GetPreviewTransform() = 0;
    virtual void GetSoundTagComponent() = 0;
    virtual void GetFilledSlots() = 0;
    virtual void GetFilledSlotsImpl() = 0;
    virtual void GetDesirability() = 0;
    virtual void Predestroy() = 0;
    virtual void PreModelLoaderQueueing() = 0;
    virtual void v76() = 0;
    virtual void v77() = 0;
    virtual void IsTalking() = 0;
    virtual void ForceEditorLocation() = 0;
    virtual void Update3DPosition() = 0;
    virtual void UpdateSoundCallBack() = 0;
    virtual void SetDialoguewithPlayer() = 0;
    virtual void AddDynamicIdleCRC() = 0;
    virtual void GetPreviousDynamicIdleCRCS() = 0;
    virtual void GetFullLODRef() = 0;
    virtual void SetFullLODRef() = 0;
    virtual void GetSequencer() = 0;
    virtual void QCanUpdateSync() = 0;
    virtual void GetAllowPromoteToPersistent() = 0;
    virtual void DoesFloat() = 0;
    virtual void CheckForCurrentAliasPackage() = 0;
    virtual void GetCurrentScene() = 0;
    virtual void SetCurrentScene() = 0;
    virtual void UpdateInDialogue() = 0;
    virtual void GetExclusiveBranch() = 0;
    virtual void SetExclusiveBranch() = 0;
    virtual void StopCurrentDialogue() = 0;
    virtual void FadeCurrentDialogue() = 0;
    virtual void PauseCurrentDialogue() = 0;
    virtual void ResumeCurrentDialogue() = 0;
    virtual void SetActorCause() = 0;
    virtual void GetActorCause() = 0;
    virtual void GetActorWidthOrRefDiameter() = 0;
    virtual void GetActorHeightOrRefBound() = 0;
    virtual void GetStartingAngle() = 0;
    virtual void GetStartingLocation() = 0;
    virtual void SetStartingPosition() = 0;
    virtual void UpdateRefLight() = 0;
    virtual void RemoveItem() = 0;
    virtual void AddWornOutfitImpl() = 0;
    virtual void AddWornItem() = 0;
    virtual void v112() = 0;
    virtual void v113() = 0;
    virtual void SetEquipStateLocked() = 0;
    virtual void SendContainerChangedEvent() = 0;
    virtual void UnequipArmorFromSlot() = 0;
    virtual void RemoveAllObjectsWorn() = 0;
    virtual void PostRemoveWornObject() = 0;
    virtual void Set3DUpdateFlag() = 0;
    virtual void ClearAll3DUpdateFlags() = 0;
    virtual void AdjustItemWeight() = 0;
    virtual void AddObjecttoContainer() = 0;
    virtual void GetLookingAtLocation() = 0;
    virtual void GetMagicCaster() = 0;
    virtual void GetMagicTarget() = 0;
    virtual void IsChild() = 0;
    virtual void GetTemplateActorBase() = 0;
    virtual void SetTemplateActorBase() = 0;
    virtual void GetFaceNodeSkinned() = 0;
    virtual void GetFaceNode() = 0;
    virtual void ClampToGround() = 0;
    virtual void DetachHavok() = 0;
    virtual void InitHavok() = 0;
    virtual void Load3D() = 0;
    virtual void Release3DRelatedData() = 0;
    virtual void Set3D() = 0;
    virtual void ShouldBackgroundClone() = 0;
    virtual void IsReadyForAttach() = 0;
    virtual void* getPart(void* arg) = 0;
    uint8_t pad08[0x12];
    uint8_t type;
    uint8_t pad1b[0x35];
    TESObjectREFR sub;
    uint8_t pad58[0x278];
    uint32_t flags2d0;
    uint8_t pad2d4[0x144];
    FlagHolder* holder418;
    uint8_t pad420[0x40];
};

struct ScrapAlloc {
    void* data;
    void* scrap;
    uint32_t capacity;
};

struct Collector {
    Thing** pactor;
    bool* force;
    ScrapAlloc* alloc;
    void** result;
};

inline bool testFlag(uint32_t flags, uint32_t bit) {
    return ((flags >> bit) & 1) != 0;
}


struct ScrapArray {
    ScrapAlloc alloc;
    BSTArrayBase base;
};
// src: PC_PDB_2019 0x14003d600
void BGSObjectInstanceExtra_RecreateSubsegmentDamage(Thing* self, Thing* arRef, bool abForce) {
    Thing* pactor;    void* result;    ScrapArray arr;
    Collector collect;
    pactor = (arRef->type == 0x41) ? arRef : (Thing*)0;
    if (!pactor) return;
    if (!testFlag(pactor->holder418->flags, 12)) return;
    Thing* pactorRoot = ActorPreventSubsegmentDamage_DO_pForm;
    if (!pactorRoot || pactorRoot->type != 4) pactorRoot = (Thing*)0;
    Thing* modData = ActorAllowSubsegmentDamage_DO_pForm;
    if (!modData || modData->type != 4) modData = (Thing*)0;
    bool early = pactor->sub.check(modData, nullptr);
    if (!early) {
        if (testFlag(pactor->flags2d0, 26)) return;
        if (pactor->sub.check(pactorRoot, nullptr)) return;
    }
    result = pactor->getPart(nullptr);
    if (!result) return;
    void* bodyData = Actor_GetBodyPartData(pactor);
    if (!bodyData) return;
    arr.alloc.data = nullptr;
    arr.alloc.scrap = nullptr;
    arr.alloc.capacity = 0;
    BSTArrayBase_ctor(&arr.base);
    collect.pactor = &pactor;
    collect.force = &abForce;
    collect.alloc = &arr.alloc;
    collect.result = &result;
    BGSBodyPartData_ForEachPart_lambda_efe74f4e(bodyData, &collect);
    if (arr.alloc.scrap) {
        BSScrapArrayAllocator_Deallocate(&arr.alloc);
        arr.base.size = 0;
    }
    BSTArrayBase_dtor(&arr.base);
}
}   // namespace ns_BGSObjectInstanceExtra_RecreateSubsegmentDamage

// @f4 0x14003d770  shared/extradata/BGSObjectInstanceExtra.cpp:913
namespace ns_BGSObjectInstanceExtra_LoadGame {
// src: PC_PDB_2019 0x14003d770
// Shared/ExtraData/BGSObjectInstanceExtra.cpp

class BGSLoadFormBuffer;

struct ModArray
{
    char unk00[0x18];
    uint32_t count;     // 0x18
};

template <int N, class Allocator> class BSTDataBuffer;
class BGSObjectInstanceExtra;

class TESForm
{
public:
    virtual void v00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v05();
    virtual void v06();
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
    virtual bool IsReference();             // 0x170
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v50();
    virtual TESObjectREFR* GetObjectReference();  // 0x198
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
    virtual ModArray* GetModArray();        // 0x220

    char unk08[0x12];
    unsigned char formType;                 // 0x1a
};


class BGSObjectInstanceExtra : public BSExtraData
{
public:
    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;  // 0x18
    unsigned short usItemIndex;             // 0x20

    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

template <int N, class Allocator>
class BSTDataBuffer
{
protected:
    void FreeBuffer();
private:
    void _AllocateBuffer(unsigned int size);
    char* _AllocateBlock(unsigned char type, unsigned int size);
public:
    friend class BGSObjectInstanceExtra;
    void Initialize(unsigned int size) { data = 0; capacity = 0; _AllocateBuffer(size); }

    void* data;                             // 0x00
    uint32_t capacity;                      // 0x08
    uint32_t unk0c;                         // 0x0c
};

struct ModEntry
{
    uint32_t formID;                        // 0x00
    unsigned char unk04;                    // 0x04
    unsigned char unk05;                    // 0x05
    unsigned char unk06;                    // 0x06
    unsigned char unk07;                    // 0x07
};

extern "C"
{
    void BGSLoadGameBuffer_LoadDataEndian(void* buffer, void* data, unsigned int size, unsigned int advance);
    bool BGSLoadGameBuffer_LoadFormID(void* buffer, unsigned int* formID);
    TESForm* BGSLoadFormData_GetForm(void* formData);
    void BSTDataBuffer_1_BSDataBufferHeapAllocator_FreeBuffer(const void* buffer);
    void BSTDataBuffer_1_BSDataBufferHeapAllocator_AllocateBuffer(void* buffer, unsigned int size);
    char* BSTDataBuffer_1_BSDataBufferHeapAllocator_AllocateBlock(void* buffer, unsigned char type, unsigned int size);
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    void* MemoryManager_Allocate(void* cbuffer, unsigned long long size, unsigned int align, bool unk);
    void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool unk);
    void* TESForm_GetFormComponent_2(TESForm* form, unsigned int componentType);
    unsigned int BGSObjectInstanceExtra_RemoveInvalidMods(void* self, const void* array);

    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
}

void BGSObjectInstanceExtra::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &usItemIndex, 2, 2);

    TESForm* pForm = 0;
    if (usItemIndex != 0xffff)
    {
        TESForm* pLoadedForm = BGSLoadFormData_GetForm(reinterpret_cast<char*>(apLoadGameBuffer) + 0x28);
        if (pLoadedForm)
        {
            if (pLoadedForm->GetObjectReference())
                pForm = reinterpret_cast<TESForm*>(pLoadedForm->GetObjectReference()->data.pObjectReference);
            else if (pLoadedForm->IsReference())
                pForm = pLoadedForm;

            if (pForm)
            {
                ModArray* pArray = pForm->GetModArray();
                if (!pArray || usItemIndex >= pArray->count)
                    usItemIndex = 0xffff;
            }
            else
            {
                usItemIndex = 0xffff;
            }
        }
    }

    uint32_t uimodcount = 0;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uimodcount, 4, 4);

    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pOld = pValues;
    if (pOld)
    {
        const_cast<BSTDataBuffer<1, BSDataBufferHeapAllocator>*>(pOld)->FreeBuffer();
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, const_cast<void*>(static_cast<const void*>(pOld)), false);
        pValues = 0;
    }

    if (uimodcount != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        BSTDataBuffer<1, BSDataBufferHeapAllocator>* pNew =
            reinterpret_cast<BSTDataBuffer<1, BSDataBufferHeapAllocator>*>(
                MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x10, 0, false));
        if (pNew)
        {
            pNew->Initialize(uimodcount * 8);
        }
        else
        {
            pNew = 0;
        }

        char* pData = pNew->_AllocateBlock(0, uimodcount * 8);
        pValues = pNew;

        for (uint32_t i = 0; i < uimodcount; ++i)
        {
            ModEntry* pEntry = reinterpret_cast<ModEntry*>(pData) + i;
            BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &pEntry->formID);
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &pEntry->unk04, 1, 1);
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &pEntry->unk05, 1, 1);

            unsigned char version = (*reinterpret_cast<unsigned char (__fastcall**)(void*)>(
                reinterpret_cast<char*>(*reinterpret_cast<void**>(apLoadGameBuffer)) + 8))(apLoadGameBuffer);
            if (version >= 0x15)
                BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &pEntry->unk06, 1, 1);
            else
                pEntry->unk06 = 0;
        }

        if (pForm && pForm->formType != 0x2d)
        {
            void* pComponent = TESForm_GetFormComponent_2(pForm, 0x41505041);
            BGSObjectInstanceExtra_RemoveInvalidMods(this, pComponent);
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_LoadGame

// @f4 0x14003d9b0  shared/extradata/BGSObjectInstanceExtra.cpp:995
namespace ns_BGSObjectInstanceExtra_InitLoadGame {
struct TESObjectREFR;
struct FormData;
struct SavedFormDispatch
{
    void (*inheritedMethods[51])();
    FormData* (*getData)(TESObjectREFR* form);
};
struct TESObjectREFR
{
    SavedFormDispatch* dispatch;
};

struct SavedFormReference
{
    uint32_t formId;
    uint32_t referenceKind;
    void* owningPlugin;
    TESObjectREFR* resolvedForm;
};

struct BGSLoadFormBuffer
{
    void* operations;
    const uint8_t* Buffer_pBuffer;
    uint64_t Buffer_pScrapHeap;
    uint64_t chunkSize;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
    SavedFormReference owner;
};

struct ActorImport;
TESObjectREFR* BGSLoadFormData_GetForm(SavedFormReference* reference);
void BGSObjectInstanceExtra_RecreateSubsegmentDamage(ActorImport* importer, TESObjectREFR* form, bool update);

void BGSObjectInstanceExtra_InitLoadGame(ActorImport* importer, BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESObjectREFR* form = BGSLoadFormData_GetForm(&apLoadGameBuffer->owner);
    if (form && form->dispatch->getData(form))
        BGSObjectInstanceExtra_RecreateSubsegmentDamage(importer, form, true);
}
}   // namespace ns_BGSObjectInstanceExtra_InitLoadGame

// @f4 0x14003da00  shared/extradata/BGSObjectInstanceExtra.cpp:1009
namespace ns_BGSObjectInstanceExtra_SaveGame {

class BGSSaveLoadBuffer {
public:
    unsigned char* uiUnknown00; // meaning unknown
};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    void SaveFormID(unsigned, unsigned);
    BGSSaveLoadBuffer Buffer;
    unsigned iBufferSize;
    unsigned iBufferPosition;
    void SaveDataEndian(const void*, unsigned, unsigned, unsigned);
    template<class T>
    void SaveData(const T* values, unsigned count, unsigned flags) {
        if (count == 1) {
            T value = *values;
            unsigned end = iBufferPosition + sizeof(value);
            if (end > iBufferSize)
                ExpandBuffer(end);
            *reinterpret_cast<T*>(Buffer.uiUnknown00 + iBufferPosition) = value;
            iBufferPosition = end;
        } else {
            SaveDataEndian(values, count, sizeof(T), flags);
        }
    }
protected:
    void ExpandBuffer(unsigned);
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};
template<int N, class Allocator> class BSTDataBuffer {
public:
    const unsigned char* uiUnknown00; // meaning unknown
    unsigned uiUnknown08; // meaning unknown
};

namespace BGSMod { namespace Attachment {
struct Instance {
    unsigned uiUnknown00; // meaning unknown
    unsigned char uiUnknown04; // meaning unknown
    unsigned char uiUnknown05; // meaning unknown
    unsigned char uiUnknown06; // meaning unknown
};
}}

class BGSObjectInstanceExtra : public BSExtraData {
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;
    unsigned short usItemIndex;
};

// src: PC_PDB_2019 0x14003da00
void BGSObjectInstanceExtra::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveData(&usItemIndex, 1, 0);

    unsigned uimodcount = 0;
    const BGSMod::Attachment::Instance* mods;
    unsigned& count = uimodcount;
    if (pValues) {
        const unsigned char* data = pValues->uiUnknown00;
        if (data) {
            const unsigned* header = reinterpret_cast<const unsigned*>(data + pValues->uiUnknown08);
            if (header) {
                unsigned offset = 0;
                for (unsigned i = 0; i < 1; ++i, ++header) {
                    unsigned char type = reinterpret_cast<const unsigned char*>(header)[3];
                    if (type == 0) {
                        mods = reinterpret_cast<const BGSMod::Attachment::Instance*>(data + offset);
                        count = (*header & 0xffffff) / sizeof(*mods);
                        goto saveModCount;
                    }
                    if (type == 0xff)
                        break;
                    offset += *header & 0xffffff;
                }
            }
        }
        count = 0;
    }
    mods = 0;

saveModCount:
    apSaveGameBuffer->SaveData(&uimodcount, 1, 0);

    if (mods) {
        for (unsigned i = 0; i < uimodcount; ++i) {
            const BGSMod::Attachment::Instance& mod = mods[i];
            apSaveGameBuffer->SaveFormID(mod.uiUnknown00, 0);
            apSaveGameBuffer->SaveData(&mod.uiUnknown04, 1, 0);
            apSaveGameBuffer->SaveData(&mod.uiUnknown05, 1, 0);
            apSaveGameBuffer->SaveData(&mod.uiUnknown06, 1, 0);
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_SaveGame

// @f4 0x14003dba0  shared/extradata/BGSObjectInstanceExtra.cpp:886
namespace ns_BGSObjectInstanceExtra_CreateBaseInstanceData {
extern "C" void TESBoundObject_ApplyMods_BGSObjectInstanceExtra(void* recipient, void* context, const void* self);

void DispatchIfValid(const void* self, void* apObject, void* arpInstanceData) // src: target disassembly
{
    if (apObject != 0) {
        const uint8_t* fields = static_cast<const uint8_t*>(self);
        if (*reinterpret_cast<void* const*>(fields + 0x18) != 0 ||
            *reinterpret_cast<const uint16_t*>(fields + 0x20) != 0xffff) {
            TESBoundObject_ApplyMods_BGSObjectInstanceExtra(apObject, arpInstanceData, self);
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_CreateBaseInstanceData

// @f4 0x14003dbe0  shared/extradata/BGSObjectInstanceExtra.cpp:874
namespace ns_BGSObjectInstanceExtra_CompareForUI {
extern bool CommonCompare(const void* left, const void* right, uint32_t flags, void* context);
// src: RTTI for BGSObjectInstanceExtra, reasoned comparison of equal extra-data types.
bool CompareObjectInstanceExtra(const void* left, const void* apCompare)
{
    if (apCompare && *(static_cast<const uint8_t*>(apCompare) + 0x12) ==
                     *(static_cast<const uint8_t*>(left) + 0x12)) {
        return CommonCompare(left, apCompare, 0, 0);
    }
    return true;
}
}   // namespace ns_BGSObjectInstanceExtra_CompareForUI

// @f4 0x14003dc10  shared/extradata/BGSObjectInstanceExtra.cpp:859
namespace ns_BGSObjectInstanceExtra_CompareImpl {
struct ModAttachmentData;

struct BSExtraData
{
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cEtype;
};

struct BGSObjectInstanceExtra : BSExtraData
{
    ModAttachmentData* attachments;
    uint16_t instanceIndex;

    bool CompareImpl(const BSExtraData& other) const;
};

bool CommonCompare(const BGSObjectInstanceExtra* instance,
    const BGSObjectInstanceExtra* other, uint16_t index, uint16_t otherIndex);

bool BGSObjectInstanceExtra::CompareImpl(const BSExtraData& arCompare) const
{
    if (arCompare.cEtype == cEtype)
    {
        const BGSObjectInstanceExtra* instance = static_cast<const BGSObjectInstanceExtra*>(&arCompare);
        return CommonCompare(this, instance, instanceIndex, instance->instanceIndex);
    }
    return true;
}
}   // namespace ns_BGSObjectInstanceExtra_CompareImpl

// @f4 0x14003dc40  shared/formcomponents/TESLeveledList.h:263
namespace ns_BGSObjectInstanceExtra_lambda_98c87c67_ctor {
void* BGSObjectInstanceExtra_lambda_98c87c67_ctor(void** self, void* _AiFormID) { *self = _AiFormID; return self; }
}   // namespace ns_BGSObjectInstanceExtra_lambda_98c87c67_ctor

// @f4 0x14003dc50  shared/formcomponents/TESLeveledList.h:263
namespace ns_BGSObjectInstanceExtra_lambda_98c87c67_operator_call {
struct Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t value;
};

// BGSObjectInstanceExtra_lambda_98c87c67_operator_call: true when the entry's value differs from the value behind the pointer.  src: reasoned name (placeholder kept)
int BGSObjectInstanceExtra_lambda_98c87c67_operator_call(uint32_t** reference, Entry* apForm)
{
    return apForm->value != **reference;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_98c87c67_operator_call

// @f4 0x14003dc70  game/ai/AIProcess.h:1380
void* BGSObjectInstanceExtra_lambda_245b20c0_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x14003dc80  game/ai/AIProcess.h:1380
namespace ns_BGSObjectInstanceExtra_lambda_245b20c0_operator_call {
extern "C" int BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* p);

int BGSObjectInstanceExtra_lambda_245b20c0_operator_call(void** self)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(self[0]);
    return 1;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_245b20c0_operator_call

// @f4 0x14003dcb0  game/ai/AIProcess.h:1395
namespace ns_BGSObjectInstanceExtra_lambda_ef0157ae_operator_call {
extern "C" int BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* p);

int BGSObjectInstanceExtra_lambda_ef0157ae_operator_call(void** self)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(self[0]);
    return 1;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_ef0157ae_operator_call

// @f4 0x14003dd40  shared/extradata/BGSObjectInstanceExtra.cpp:224
namespace ns_BGSObjectInstanceExtra_lambda_124de6a3_operator_call {
extern "C" int BGSMod_Attachment_Mod_Queue_BGSMod_Object(void* a, void* b, void* c, uint8_t d);

struct S {
    int* counter;    // +0
    void* p8;        // +8
    void* p10;       // +0x10
    uint8_t* p18;    // +0x18
};

int BGSObjectInstanceExtra_lambda_124de6a3_operator_call(S* self, void* arMod)
{
    uint8_t v = *self->p18;
    void* p10 = self->p10;
    int* counter = self->counter;
    void* p8 = self->p8;
    int r = BGSMod_Attachment_Mod_Queue_BGSMod_Object(arMod, p8, p10, v);
    *counter += r;
    return 1;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_124de6a3_operator_call

// @f4 0x14003dda0  shared/extradata/BGSObjectInstanceExtra.cpp:245
namespace ns_BGSObjectInstanceExtra_lambda_5c8d6db0_operator_call {
extern "C" int BGSMod_Attachment_Mod_Queue_BSAutoQueuedResourceCollection(void* a, void* b, void* c, uint8_t d);

struct S {
    int* counter;    // +0
    void* p8;        // +8
    void* p10;       // +0x10
    uint8_t* p18;    // +0x18
};

int BGSObjectInstanceExtra_lambda_5c8d6db0_operator_call(S* self, void* arMod)
{
    uint8_t v = *self->p18;
    void* p10 = self->p10;
    int* counter = self->counter;
    void* p8 = self->p8;
    int r = BGSMod_Attachment_Mod_Queue_BSAutoQueuedResourceCollection(arMod, p8, p10, v);
    *counter += r;
    return 1;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_5c8d6db0_operator_call

// @f4 0x14003dde0  shared/extradata/BGSObjectInstanceExtra.cpp:271
namespace ns_AttachModAndIndex {
// addr: 0x14003dde0
// src: reasoned

extern const char str_u[];
extern int FormatTextBuffer(char* dest, uint64_t cap, const char* fmt, ...);
extern uint32_t BGSMod_Attachment_Mod_Attach3D_LoadData(void* owner, void* arg, const char* text);

uint32_t AttachModAndIndex(void* owner, uint8_t aucIndex, void* arData)
{
    uint32_t ret = 0;
    if (owner) {
        const char* text = 0;
        if (aucIndex) {
            char buffer[8];
            FormatTextBuffer(buffer, ret + 8, str_u, static_cast<uint32_t>(aucIndex));
            text = buffer;
        }
        ret = BGSMod_Attachment_Mod_Attach3D_LoadData(owner, arData, text);
    }
    return ret;
}
}   // namespace ns_AttachModAndIndex

// @f4 0x14003de60  shared/extradata/BGSObjectInstanceExtra.cpp:322
namespace ns_BGSObjectInstanceExtra_lambda_d88ac1c4_operator_call {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();

// src: RTTI (class name)
class NiNode
{
public:
    NiNode(unsigned int capacity) throw();
    virtual ~NiNode();
    virtual void DeleteThis();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0x10, true);
    }

    volatile long refCount;
    char pad0c[0x140 - 0xc];
};

struct NiNodePtr
{
    NiNode* object;

    NiNodePtr& operator=(NiNode* node) throw()
    {
        NiNode* old = object;
        if (old != node)
        {
            if (node)
                _InterlockedIncrement(&node->refCount);
            object = node;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

struct NodeList
{
    char pad000[8];
    NiNodePtr nodes[103];
    uint32_t count;     // 0x340
};

struct Source
{
    char pad00[8];
    void* model;
};

struct Object
{
    char pad00[0x50];
    char name[8];
};

int BSFixedString_QLength(void* name);
void* QueuedReference_GetRequestedHandle3D(void* model, uint32_t index);
NiNode* NiObject_Clone(void* object);

struct Collector
{
    Source* source;
    uint32_t* index;
    NodeList* list;

    int BGSObjectInstanceExtra_lambda_d88ac1c4_operator_call(Object* object);
};

int Collector::BGSObjectInstanceExtra_lambda_d88ac1c4_operator_call(Object* arMod)
{
    if (BSFixedString_QLength(arMod->name))
    {
        void* found = QueuedReference_GetRequestedHandle3D(source->model, (*index)++);
        if (found)
        {
            NiNode* node = NiObject_Clone(found);
            list->nodes[list->count++] = node;
        }
        else
        {
            NiNode* node = new NiNode(0);
            list->nodes[list->count++] = node;
        }
    }
    return 1;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_d88ac1c4_operator_call

// @f4 0x14003df90  shared/extradata/BGSObjectInstanceExtra.cpp:341
namespace ns_BGSObjectInstanceExtra_lambda_c05dacfe_operator_call {

struct ItemForm
{
    unsigned char stateBeforeName[0x50];
    FixedString name;
};

struct ItemFilter;
struct ItemCountVisitor
{
    uint32_t* total;
    ItemFilter* filter;
};

struct ItemEntry
{
    uint32_t index;
    uint8_t variant;
};

uint32_t BSFixedString_QLength(const FixedString* string);
int BSsprintf_char_uint64(char* buffer, size_t length, const char* format, ...);
uint32_t BGSMod_Attachment_Mod_Attach3D_LoadData(ItemForm* item, ItemFilter* filter, const char* variant);

inline uint32_t CountMatchingItems(ItemForm* item, ItemFilter* filter, uint8_t variant)
{
    uint32_t count = 0;
    if (item)
    {
        char label[8];
        const char* variantLabel = 0;
        if (variant != 0)
        {
            BSsprintf_char_uint64(label, sizeof(label), "%u", static_cast<unsigned int>(variant));
            variantLabel = label;
        }
        count = BGSMod_Attachment_Mod_Attach3D_LoadData(item, filter, variantLabel);
    }
    return count;
}

uint32_t BGSObjectInstanceExtra_lambda_c05dacfe_operator_call(ItemCountVisitor* visitor, ItemForm* arMod, const ItemEntry& arIndexData)
{
    if (BSFixedString_QLength(&arMod->name))
    {
        ItemFilter* filter = visitor->filter;
        const uint32_t count = CountMatchingItems(arMod, filter, arIndexData.variant);
        *visitor->total += count;
    }
    return 1;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_c05dacfe_operator_call

// @f4 0x14003e040  shared/extradata/BGSObjectInstanceExtra.cpp:376
namespace ns_BGSObjectInstanceExtra_lambda_b66542e9_operator_call {
struct VT { char pad[0x38]; void* (*fn)(void*); };
struct Obj { char pad[0x48]; VT* vt; };
struct Self { int* counter; };

int BGSObjectInstanceExtra_lambda_b66542e9_operator_call(Self* self, Obj* arMod)
{
    void* r = arMod->vt->fn(&arMod->vt);
    if (r && *(char*)r)
        ++*self->counter;
    return 1;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_b66542e9_operator_call

// @f4 0x14003e0a0  shared/extradata/BGSObjectInstanceExtra.cpp:400
namespace ns_BGSObjectInstanceExtra_lambda_c56f24c2_operator_call {
struct VT { char pad[0x38]; void* (*fn)(void*); };
struct Obj { char pad[0x48]; VT* vt; };
struct Self { uint8_t* a; uint8_t* b; uint8_t* c; };

extern "C" void BGSMod_Attachment_Mod_Demand3D(void* p, void* q, uint8_t x, uint8_t y);

int BGSObjectInstanceExtra_lambda_c56f24c2_operator_call(Self* self, Obj* arMod)
{
    void* r = arMod->vt->fn(&arMod->vt);
    if (r && *(char*)r)
        BGSMod_Attachment_Mod_Demand3D(arMod, self->a, *self->b, *self->c);
    return 1;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_c56f24c2_operator_call

// @f4 0x14003e110  shared/extradata/BGSObjectInstanceExtra.cpp:426
namespace ns_BGSObjectInstanceExtra_lambda_cc48fccd_operator_call {
extern "C" {
void BGSModelMaterialSwap_SwapMaterials_BGSMaterialSwap(void* a, int b, int c, void* d, uint64_t e);
}

int BGSObjectInstanceExtra_lambda_cc48fccd_operator_call(void*** pp, void* apMod3D)
{
    BGSModelMaterialSwap_SwapMaterials_BGSMaterialSwap(apMod3D, 0, 0, **pp, 0);
    return 1;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_cc48fccd_operator_call

// @f4 0x14003e170  shared/extradata/BGSObjectInstanceExtra.cpp:434
namespace ns_BGSObjectInstanceExtra_lambda_66d0205d_operator_call {
int FormatTextBuffer(char* buf, uint64_t size, const char* fmt, ...);
extern char str_u[];
extern "C" int BGSMod_Attachment_Mod_Attach3D_LoadData(void* p, void* q, char* text);

struct Self { int* counter; void* field8; };
struct Flags { char pad[4]; uint8_t flag; };

int BGSObjectInstanceExtra_lambda_66d0205d_operator_call(Self* self, void* arMod, Flags* arData)
{
    uint8_t flag = arData->flag;
    void* f8 = self->field8;
    int loadData = 0;
    if (arMod)
    {
        char buf[8];
        char* text = 0;
        if (flag)
        {
            FormatTextBuffer(buf, 8, str_u, flag);
            text = buf;
        }
        loadData = BGSMod_Attachment_Mod_Attach3D_LoadData(arMod, f8, text);
    }
    *self->counter += loadData;
    return 1;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_66d0205d_operator_call

// @f4 0x14003e220  shared/extradata/BGSObjectInstanceExtra.cpp:544
namespace ns_BGSObjectInstanceExtra_lambda_7c7e1792_operator_call {
// One packed entry: a 20-bit value and an 8-bit type (0xff ends the list).
struct PackedEntry {
    uint32_t flags : 4;
    uint32_t value : 20;
    uint32_t type : 8;
};

struct PackedOwner {
    uint8_t unknown00[0x88];
    char* data;
    uint32_t entryOffset;

    uint32_t GetValue() const
    {
        PackedEntry* entries = GetEntries();
        if (entries) {
            for (uint32_t i = 0; i < 2; ++i, ++entries) {
                if (entries->type == 1)
                    return entries->value;
                if (entries->type == 0xff)
                    break;
            }
        }
        return 0;
    }

    PackedEntry* GetEntries() const { return data ? reinterpret_cast<PackedEntry*>(data + entryOffset) : 0; }
};

struct PackedKey {
    uint32_t unknown00;
    uint8_t index;
};

struct PackedEntryCounter {
    PackedOwner** target;
    uint8_t* index;
    bool* found;
    uint32_t* visited;
    uint32_t* total;

    int operator()(PackedOwner* owner, const PackedKey* key) const;
};

// src: reasoned name (stops at the target owner, otherwise counts the owner and sums its first type-1 entry value)
int PackedEntryCounter::operator()(PackedOwner* owner, const PackedKey* key) const
{
    if (*target == owner && (*index == key->index || *index == 0xff)) {
        *found = true;
    } else {
        ++*visited;
        *total += owner->GetValue();
    }
    return !*found;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_7c7e1792_operator_call

// @f4 0x14003e2c0  shared/extradata/BGSObjectInstanceExtra.cpp:711
namespace ns_BGSObjectInstanceExtra_lambda_2aa840da_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSObjectInstanceExtra_lambda_2aa840da_ctor(PairB220* self, void* _Bfound, void* _ArSearchMod)
{
    self->first = _Bfound;
    self->second = _ArSearchMod;
    return self;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_2aa840da_ctor

// @f4 0x14003e2e0  shared/extradata/BGSObjectInstanceExtra.cpp:708
namespace ns_BGSObjectInstanceExtra_lambda_2aa840da_operator_call {
struct Item
{
    char pad[0x14];
    uint32_t id;
};

struct Matcher
{
    bool* found;
    Item* target;

    bool BGSObjectInstanceExtra_lambda_2aa840da_operator_call(Item* item);
};

bool Matcher::BGSObjectInstanceExtra_lambda_2aa840da_operator_call(Item* arMod)
{
    uint32_t id = target->id;
    *found = arMod->id == id;
    return !*found;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_2aa840da_operator_call

// @f4 0x14003e310  shared/extradata/BGSObjectInstanceExtra.cpp:746
namespace ns_BGSObjectInstanceExtra_lambda_c646a596_ctor {
class StandIn {
public:
    void* ptr1;
    void* ptr2;
    void* ptr3;
};

void* BGSObjectInstanceExtra_lambda_c646a596_ctor(void* rcx, void* _ParentA, void* _Pcurrarray, void* _Ownermap)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->ptr1 = _ParentA;
    obj->ptr2 = _Pcurrarray;
    obj->ptr3 = _Ownermap;
    return rcx;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_c646a596_ctor

// @f4 0x14003e330  shared/extradata/BGSObjectInstanceExtra.cpp:734
namespace ns_BGSObjectInstanceExtra_lambda_c646a596_operator_call {
class BGSKeyword;

class BGSAttachParentArray {
public:
    uint32_t GetParentGroupNumber(BGSKeyword*) const;
};

class KeywordScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {};

struct ScatterEntry;

struct ScatterKernel {
    uint8_t pad[0x20];
    ScatterEntry* entries;
};

struct KeywordParentMap {
    uint8_t pad[8];
    ScatterKernel table;
};

bool BSTScatterTableKernel_SetAt_BGSObjectInstanceExtra(ScatterKernel*, ScatterEntry*, uint32_t, BGSKeyword* const&,
                   BGSAttachParentArray const* const&, NoOpPreviousValueFunctor&);
void BSTScatterTableBase_Rehash_BGSKeyword_BGSAttachParentArray(ScatterKernel*);

namespace BSCRC32 {
    void GenerateCRC(uint32_t&, uint64_t, uint32_t);
}

struct Inserter {
    KeywordScrapArray* keywords;
    BGSAttachParentArray** parentSlot;
    KeywordParentMap* parentMap;
};

// src: PC_PDB_2019 0x14003e330
int KeywordParentInserter(Inserter* self, BGSKeyword* apKeyword)
{
    if (apKeyword) {
        BGSKeyword* keyword = apKeyword;
        KeywordScrapArray* list = self->keywords;
        uint32_t index = list->AddUninitialized(
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(list),
            list->capacity, sizeof(BGSKeyword*));
        if (index != static_cast<uint32_t>(-1)) {
            BGSKeyword** slot = static_cast<BGSKeyword**>(list->data) + index;
            if (slot)
                *slot = keyword;
        }
        if (*self->parentSlot && (*self->parentSlot)->GetParentGroupNumber(keyword)) {
            BGSAttachParentArray const* const& parent = *self->parentSlot;
            ScatterKernel* table = &self->parentMap->table;
            uint32_t hash;
            BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(keyword), 0);
            uint32_t crc = hash;
            NoOpPreviousValueFunctor previous;
            while (!BSTScatterTableKernel_SetAt_BGSObjectInstanceExtra(table, table->entries, crc, apKeyword, parent, previous))
                BSTScatterTableBase_Rehash_BGSKeyword_BGSAttachParentArray(table);
        }
    }
    return 1;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_c646a596_operator_call

// @f4 0x14003e490  shared/extradata/BGSObjectInstanceExtra.cpp:757
namespace ns_BGSObjectInstanceExtra_lambda_037129bd_operator_call {
extern "C" {
void* TESForm_GetFormComponent_2(void* p, int tag);
void BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_c646a596(void* p, void* q);
}
struct Self { void** p; void* q; };

int BGSObjectInstanceExtra_lambda_037129bd_operator_call(Self* self, void* arMod)
{
    void* r = TESForm_GetFormComponent_2(arMod, 0x41505041);
    if (r)
    {
        *self->p = r;
        BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_c646a596((char*)r + 8, self->q);
        *self->p = 0;
    }
    return 1;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_037129bd_operator_call

// @f4 0x14003e6f0  shared/extradata/BGSObjectInstanceExtra.cpp:827
namespace ns_CommonCompare {
class BGSObjectInstanceExtra;

// The packed mod values of an object instance: the data and the offset of the first block header.
struct ModValuesBuffer
{
    const unsigned char* pData;
    unsigned int uiHeaderOffset;
};

// A block header: 24 bits of size (or count and flags) and the block type.
struct ModBlockHeader
{
    unsigned int uiSize : 24;
    unsigned int ucType : 8;
};

struct ModListHeader
{
    unsigned int uiFlags : 3;
    unsigned int uiCount : 21;
    unsigned int ucType : 8;
};

// One mod: the form, the rank/index and the value.
struct ModEntry
{
    unsigned int uiFormID;
    unsigned char ucIndex;
    unsigned char ucValue;
    unsigned char ucFlag;
    unsigned char ucPad;
};

// The form as the mod list sees it: the lookup by numeric id and the flags and type every entry is checked against.
class TESFileArray;
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    void* vftable;
    TESFileArray* SourceFiles_pArray;
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;      // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
};

// Counts the mods of an instance: the first entry (the item itself) is skipped when abFirst is set.
struct ModCountFunctor
{
    bool* rbFirst;
    unsigned int* ruiCount;
};

// Compares one mod of arCompare against arThis.
struct ModCompareFunctor
{
    const class BGSObjectInstanceExtra* rThis;
    bool* rbDifferent;
};

// Skips the first entry (the item itself), then compares.
struct ModSkipFirstFunctor
{
    bool* rbFirst;
    const ModCompareFunctor* rCompare;
};

struct ModDataFunctor
{
    const ModSkipFirstFunctor* rSkipFirst;
};

class BGSObjectInstanceExtra : public BSExtraData
{
public:
    unsigned int GetNumMods(bool abFirst) const
    {
        unsigned int uiCount = 0;
        ModCountFunctor functor;
        functor.rbFirst = &abFirst;
        functor.ruiCount = &uiCount;
        ForEachModIndexData(functor);
        return uiCount;
    }

    void ForEachModIndexData(const ModCountFunctor& arFunctor) const;
    void ForEachModIndexData(const ModDataFunctor& arFunctor) const;

    const ModValuesBuffer* pValues;   // 0x18
    unsigned short usItemIndex;       // 0x20
};

// ForEachModIndexData: the instance's ForEachModIndexData with GetNumMods's counting functor inlined: walks the value
// blocks to the mod list and counts the entries whose form is a keyword. Its body belongs in this file: CommonCompare's
// stack layout needs the compiler to see that the functor's address does not escape this call.
void BGSObjectInstanceExtra::ForEachModIndexData(const ModCountFunctor& arFunctor) const
{
    if (pValues)
    {
        const unsigned char* pData = pValues->pData;
        const ModEntry* pEntry = nullptr;
        unsigned int uiCount = 0;
        bool bFound = false;
        if (pData)
        {
            const ModBlockHeader* pHeader = (const ModBlockHeader*)(pData + pValues->uiHeaderOffset);
            if (pHeader)
            {
                unsigned int uiOffset = 0;
                for (unsigned int uiIndex = 0; uiIndex < 1; ++uiIndex, ++pHeader)
                {
                    if (pHeader->ucType == 0)
                    {
                        pEntry = (const ModEntry*)(pData + uiOffset);
                        uiCount = ((const ModListHeader*)pHeader)->uiCount;
                        bFound = true;
                        break;
                    }
                    if (pHeader->ucType == 0xFF)
                    {
                        break;
                    }
                    uiOffset += pHeader->uiSize;
                }
            }
        }
        if (!bFound)
        {
            uiCount = 0;   // Q14: already 0; keeping the merge's zero where it is
        }
        for (unsigned int ui = 0; ui < uiCount; ++ui, ++pEntry)
        {
            TESForm* pForm = TESForm::GetFormByNumericID(pEntry->uiFormID);
            // Q14: the byte cast keeps the shift-and-test of the flag
            if (pForm && pForm->cFormType == 0x90 && (!*arFunctor.rbFirst || !((unsigned char)(pForm->iFormFlags >> 7) & 1)))
            {
                ++*arFunctor.ruiCount;
            }
        }
    }
}

namespace
{

// src: PC_PDB_2019 0x14003e6f0
// Whether two instances differ: other item indexes, another number of mods, or a mod the other one does not have.
bool CommonCompare(const BGSObjectInstanceExtra& arThis, const BGSObjectInstanceExtra& arCompare, unsigned short ausItemIndex1,
                   unsigned short ausItemIndex2)
{
    bool bdifferent = ausItemIndex1 != ausItemIndex2;
    if (!bdifferent && arCompare.GetNumMods(true) == arThis.GetNumMods(true))
    {
        bdifferent = false;
        ModCompareFunctor compare;
        compare.rThis = &arThis;
        compare.rbDifferent = &bdifferent;
        bool bFirst = true;
        ModSkipFirstFunctor skipFirst;
        skipFirst.rbFirst = &bFirst;
        skipFirst.rCompare = &compare;
        ModDataFunctor data;
        data.rSkipFirst = &skipFirst;
        arCompare.ForEachModIndexData(data);
        return bdifferent;
    }
    return true;
}

}

bool (*const g_keepCommonCompare)(const BGSObjectInstanceExtra&, const BGSObjectInstanceExtra&, unsigned short, unsigned short) = CommonCompare;
}   // namespace ns_CommonCompare

// @f4 0x14003e7f0  shared/extradata/BGSObjectInstanceExtra.cpp:834
namespace ns_BGSObjectInstanceExtra_lambda_fec9d5bb_operator_call {
struct CallbackOwner {
    void* context;
    bool* result;
};

struct CallbackArguments {
    bool* found;
    void* value;
    uint32_t* index;
    bool* flag;
};

struct CallbackState {
    bool* active;
    CallbackArguments* arguments;
};

struct Callback {
    CallbackState* state;
};

extern "C" void BGSObjectInstanceExtra_ForEachModIndexData_lambda_94790ec9(void* context, Callback* callback);

int BGSObjectInstanceExtra_lambda_fec9d5bb_operator_call(CallbackOwner* self, void* value, uint32_t auiCheckIndex, bool acCheckRank)
{
    bool found = false;
    bool active = true;
    CallbackArguments arguments = { &found, value, &auiCheckIndex, &acCheckRank };
    CallbackState state = { &active, &arguments };
    Callback callback = { &state };

    BGSObjectInstanceExtra_ForEachModIndexData_lambda_94790ec9(self->context, &callback);
    *self->result = !found;
    return !*self->result;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_fec9d5bb_operator_call

// @f4 0x14003e900  shared/extradata/BGSObjectInstanceExtra.cpp:898
namespace ns_BGSObjectInstanceExtra_lambda_400aa30d_operator_call {
uint64_t TESForm_GetFormByNumericID(uint32_t);

uint32_t BGSObjectInstanceExtra_lambda_400aa30d_operator_call(uint64_t self, uint64_t arData)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arData);
    const uint64_t callResult1 = TESForm_GetFormByNumericID(value1);
    if (!(callResult1 == 0)) {
        const uint8_t value3 = *reinterpret_cast<const uint8_t*>(callResult1 + 0x1a);
        if (!(value3 != 0x90)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self);
            const uint8_t value5 = *reinterpret_cast<const uint8_t*>(value4);
            if (!(value5 == 0)) {
                const uint32_t value6 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x10);
                if (!((static_cast<uint8_t>((value6 >> 7)) & 1) != 0)) {
                    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(self + 0x8);
                    *reinterpret_cast<uint32_t*>(value7) = (*reinterpret_cast<const uint32_t*>(value7) + 1);
                    return 1;
                }
                return 1;
            }
            const uint64_t value6 = *reinterpret_cast<const uint64_t*>(self + 0x8);
            *reinterpret_cast<uint32_t*>(value6) = (*reinterpret_cast<const uint32_t*>(value6) + 1);
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_400aa30d_operator_call

// @f4 0x14003e970  shared/extradata/BGSObjectInstanceExtra.cpp:1085
namespace ns_BGSObjectInstanceExtra_lambda_9b2610a0_operator_call {
// addr: 0x14003e970
// src: reasoned

struct ExtraData {
    uint8_t pad00[0x28];
    uint32_t value;
    uint8_t flag;
};

struct MatchState {
    bool* matched;
    uint32_t* targetValue;
    uint32_t* targetFlag;
};

extern "C" const char BSConnectPoint_ChildOrigin_TagS[];
ExtraData* NiObjectNET_GetExtraData(void* object, const char* name);

int BGSObjectInstanceExtra_lambda_9b2610a0_operator_call(MatchState* state, void* apGeometry)
{
    ExtraData* extra;
    *state->matched = apGeometry &&
        (extra = NiObjectNET_GetExtraData(apGeometry, BSConnectPoint_ChildOrigin_TagS)) != nullptr &&
        extra->value == *state->targetValue &&
        *state->targetFlag == extra->flag;
    return *state->matched == false;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_9b2610a0_operator_call

// @f4 0x14003e9e0  shared/extradata/BGSObjectInstanceExtra.cpp:1101
namespace ns_RemoveModGeometry_BSFadeNode {
extern "C" void BSFadeNode_ForEachGeometry_lambda_6afe6ea4(void* object, void*** argument);

void RemoveModGeometry_BSFadeNode(void* object, void* apMod)
{
    if (object) {
        if (apMod) {
            void** argument = &apMod;
            BSFadeNode_ForEachGeometry_lambda_6afe6ea4(object, &argument);
        }
    }
}
}   // namespace ns_RemoveModGeometry_BSFadeNode

// @f4 0x14003ea30  shared/extradata/BGSObjectInstanceExtra.cpp:1105
namespace ns_BGSObjectInstanceExtra_lambda_6afe6ea4_operator_call {
struct NiAVObject {
    virtual void Slot00() = 0;
    virtual void DeleteThis() = 0;
    virtual void GetRTTI() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void IsSwitchNode() = 0;
    virtual void IsFadeNode() = 0;
    virtual void IsMultiBoundNode() = 0;
    virtual void IsGeometry() = 0;
    virtual void IsTriStrips() = 0;
    virtual void IsTriShape() = 0;
    virtual void IsDynamicTriShape() = 0;
    virtual void IsSegmentedTriShape() = 0;
    virtual void IsSubIndexTriShape() = 0;
    virtual void IsNiGeometry() = 0;
    virtual void IsNiTriBasedGeom() = 0;
    virtual void IsNiTriShape() = 0;
    virtual void IsParticlesGeom() = 0;
    virtual void IsParticleSystem() = 0;
    virtual void IsLinesGeom() = 0;
    virtual void IsLight() = 0;
    virtual void IsBhkNiCollisionObject() = 0;
    virtual void IsBhkBlendCollisionObject() = 0;
    virtual void IsBhkRigidBody() = 0;
    virtual void IsBhkLimitedHingeConstraint() = 0;
    virtual void IsbhkNPCollisionObject() = 0;
    virtual void CreateClone() = 0;
    virtual void LoadBinary() = 0;
    virtual void LinkObject() = 0;
    virtual void RegisterStreamables() = 0;
    virtual void SaveBinary() = 0;
    virtual void IsEqual() = 0;
    virtual void ProcessClone() = 0;
    virtual void PostLinkObject() = 0;
    virtual void StreamCanSkip() = 0;
    virtual void GetStreamableRTTI() = 0;
    virtual void GetBlockAllocationSize() = 0;
    virtual void GetGroup() = 0;
    virtual void SetGroup() = 0;
    virtual void IsNiControllerManager() = 0;
    virtual void UpdateControllers() = 0;
    virtual void PerformOp() = 0;
    virtual void AttachProperty() = 0;
    virtual void SetMaterialNeedsUpdate() = 0;
    virtual void SetDefaultMaterialNeedsUpdateFlag() = 0;
    virtual void SetAppCulled(bool value) = 0;
};

struct LinkedFormData {
    uint8_t reserved[0x28];
    uint32_t formID;
};

struct ResolvedForm {
    uint8_t reserved[0x1a];
    uint8_t formType;
};

extern "C" {
extern uint8_t BSConnectPoint_ChildOrigin_TagS;
LinkedFormData* NiObjectNET_GetExtraData(NiAVObject* form, const void* key);
ResolvedForm* TESForm_GetFormByNumericID(uint32_t formID);
}

bool FUN_Unknown(ResolvedForm* const* const* expected, NiAVObject* apGeometry)
{
    if (apGeometry) {
        const LinkedFormData* data = NiObjectNET_GetExtraData(apGeometry, &BSConnectPoint_ChildOrigin_TagS);
        if (data) {
            const uint32_t formID = data->formID;
            if (formID) {
                ResolvedForm* matchingForm = 0;
                ResolvedForm* resolved = TESForm_GetFormByNumericID(formID);
                if (resolved && resolved->formType == 0x90)
                    matchingForm = resolved;

                if (matchingForm == **expected)
                    apGeometry->SetAppCulled(true);
            }
        }
    }

    return true;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_6afe6ea4_operator_call

// @f4 0x14003eab0  shared/extradata/BGSObjectInstanceExtra.cpp:1160
namespace ns_IsDecal {
// src: the executable tests for the six-character "Decal:" prefix.
bool HasDecalPrefix(const char* apName)
{
    return strncmp(apName, "Decal:", sizeof("Decal:") - 1) == 0;
}
}   // namespace ns_IsDecal

// @f4 0x14003eae0  shared/extradata/BGSObjectInstanceExtra.cpp:1170
namespace ns_DoUpdate_BSScrapArray {


template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

class BSFadeNode {
public:
    struct FlattenedGeometryData {
        uint8_t pad00[0x10];
        void* pGeometry;
        uint8_t pad18[0x08];
    };

    uint8_t pad00[0x168];
    BSTArray<FlattenedGeometryData, BSTArrayHeapAllocator> kGeomArray;
};

class BGSBodyPart {
public:
    uint8_t pad00[0x120];
    uint8_t showIndex;
};

namespace {
struct ModDamageData;

struct DoUpdateLambda {
    uint32_t* showIndex;
    BSScrapArray<ModDamageData>* arModData;
    float* aNewCondition;
};
}

extern int BGSObjectInstanceExtra_lambda_ce141185_operator_call(const DoUpdateLambda* lambda, void* pGeometry);

struct GeomRange {
    BSFadeNode::FlattenedGeometryData* end;
    BSFadeNode::FlattenedGeometryData* it;
};

namespace {
// src: PC_PDB_2019 0x14003eae0
void DoUpdate(BSScrapArray<ModDamageData>& arModData, BSFadeNode& arRoot, BGSBodyPart& arBodyPart, float aNewCondition) {
    uint32_t showIndex = arBodyPart.showIndex;
    DoUpdateLambda fn = { &showIndex, &arModData, &aNewCondition };

    GeomRange range = { 0, 0 };
    if (arRoot.kGeomArray.size != 0) {
        range.it = static_cast<BSFadeNode::FlattenedGeometryData*>(arRoot.kGeomArray.data);
        range.end = range.it + arRoot.kGeomArray.size;
    }

    for (BSFadeNode::FlattenedGeometryData* it = range.it; it != range.end; ++it) {
        if (!BGSObjectInstanceExtra_lambda_ce141185_operator_call(&fn, it->pGeometry)) {
            break;
        }
    }
}
}

void* const g_DoUpdateRef = &DoUpdate;
}   // namespace ns_DoUpdate_BSScrapArray

// @f4 0x14003eb90  shared/extradata/BGSObjectInstanceExtra.cpp:1174
namespace ns_BGSObjectInstanceExtra_lambda_ce141185_operator_call {
// src: PC_PDB_2019 0x14003eb90
// Geometry visitor lambda in BGSObjectInstanceExtra.cpp: for each geometry with segment data, shows or hides the
// sub-segments of the current segment according to the health threshold encoded in each sub-segment's user index
// (or hides damaged decal sub-segments), recording what changed.

class NiExtraData {
public:
    uint8_t unknown00[0x28];
    uint32_t formID;  // 28
};

class TESForm {
public:
    static TESForm* GetFormByNumericID(uint32_t formID);

    uint8_t unknown00[0x1a];
    uint8_t formType;  // 1a
};

class BSGeometrySegmentData {
public:
    uint32_t GetNumPrimitives(uint32_t segment, uint32_t subSegment) const;
    uint32_t GetSubSegmentCount(uint32_t segment) const;
    uint32_t GetUserIndex(uint32_t segment, uint32_t subSegment) const;
    bool GetSegmentEnabled(uint32_t segment, uint32_t subSegment) const;
    void EnableSegment(uint32_t segment, uint32_t subSegment, bool force);
    void DisableSegment(uint32_t segment, uint32_t subSegment, bool force);

    uint8_t unknown00[0x2c];
    uint32_t numSegments;      // 2c
    uint8_t unknown30[0x8];
    uint32_t sharedSegment;    // 38
    uint8_t bSegmentsChanged;         // 3c
    bool singleSegment;        // 3d
};

class BSGeometry;

struct BSGeometryVtbl {
    void* unknownSlots[59];
    BSGeometrySegmentData* (*GetSegmentData)(BSGeometry* geometry);  // 1d8
};

class NiObjectNET {
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;

    BSGeometryVtbl* vtable;  // 00
    uint8_t unknown08[0x8];
    BSFixedString name;      // 10
};

class BSGeometry : public NiObjectNET {
};

struct SegmentChanges {
    uint8_t unknown00[0x10];
    bool shown;              // 10
    bool wasEnabled;         // 11
    bool hidden;             // 12
    bool updated;            // 13
};

class ObjectInstanceUpdate {
public:
    SegmentChanges* ModDamageData_DataForMod_BSScrapArray_ModDamageData(TESForm* form, NiExtraData* extraData);
};

extern BSFixedString BSConnectPoint_ChildOrigin_TagS;
extern uint32_t iPartialCrippleAV_uValue_str;

struct SegmentVisitor {
    uint32_t* segment;               // 00
    ObjectInstanceUpdate* update;    // 08
    float* healthPercent;            // 10

    int BGSObjectInstanceExtra_lambda_ce141185_operator_call(BSGeometry* apGeometry);
};

int SegmentVisitor::BGSObjectInstanceExtra_lambda_ce141185_operator_call(BSGeometry* apGeometry) {
    BSGeometrySegmentData* segmentData = apGeometry->vtable->GetSegmentData(apGeometry);
    if (segmentData) {
        uint32_t index = *segment;
        uint32_t segmentCount = segmentData->singleSegment ? 1 : segmentData->numSegments;
        if (index == segmentData->sharedSegment) {
            index = 0;
        }
        if (index < segmentCount) {
            NiExtraData* extraData = apGeometry->GetExtraData(BSConnectPoint_ChildOrigin_TagS);
            TESForm* form;
            if (extraData && segmentData->GetNumPrimitives(*segment, 0xff) &&
                (form = TESForm::GetFormByNumericID(extraData->formID)) != 0 && form->formType == 0x90) {
                SegmentChanges* changes = update->ModDamageData_DataForMod_BSScrapArray_ModDamageData(form, extraData);
                uint32_t subSegmentCount = segmentData->GetSubSegmentCount(*segment);
                if (subSegmentCount) {
                    segmentData->singleSegment = false;
                    for (uint32_t subSegment = 0; subSegment < subSegmentCount; ++subSegment) {
                        uint32_t userIndex = segmentData->GetUserIndex(*segment, subSegment);
                        if (userIndex > 1) {
                            bool enabled = segmentData->GetSegmentEnabled(*segment, subSegment);
                            bool show;
                            if (userIndex > 2) {
                                float health = *healthPercent;
                                show = health > static_cast<float>(iPartialCrippleAV_uValue_str) ? health > static_cast<float>(userIndex) : false;
                            } else {
                                show = !(*healthPercent <= 0.0f);
                            }
                            if (show) {
                                changes->shown = true;
                                changes->updated = true;
                                if (!enabled) {
                                    segmentData->EnableSegment(*segment, subSegment, false);
                                }
                            } else if (enabled) {
                                segmentData->DisableSegment(*segment, subSegment, false);
                            }
                            changes->wasEnabled |= enabled;
                            changes->hidden |= !show && enabled;
                        }
                    }
                } else {
                    changes->updated = true;
                }
            } else if (strncmp(apGeometry->name.QString(), "Decal:", 6) == 0) {
                uint32_t subSegmentCount = segmentData->GetSubSegmentCount(*segment);
                if (subSegmentCount) {
                    segmentData->singleSegment = false;
                    for (uint32_t subSegment = 0; subSegment < subSegmentCount; ++subSegment) {
                        if (segmentData->GetUserIndex(*segment, subSegment) > 1) {
                            bool enabled = segmentData->GetSegmentEnabled(*segment, subSegment);
                            if (*healthPercent <= static_cast<float>(iPartialCrippleAV_uValue_str) && enabled) {
                                segmentData->DisableSegment(*segment, subSegment, false);
                            }
                        }
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_ce141185_operator_call

// @f4 0x14003eea0  shared/extradata/BGSObjectInstanceExtra.cpp:1433
namespace ns_BGSObjectInstanceExtra_lambda_efe74f4e_operator_call {
struct ReferenceData;
struct Actor;

class WeightSource
{
public:
    virtual ~WeightSource();
    virtual float GetWeight(ReferenceData* data);
};

struct WeightOwner
{
    uint8_t ownerData[0x58];
    WeightSource weights;
};

struct Actor
{
    uint8_t actorData[0x100];
    ReferenceData* loadedData;
};

struct VisitState
{
    void* visitor;
    void* pendingEntry;
    void* equipment;
    uint32_t pendingCount;
};

struct EquipmentVisitor
{
    WeightOwner** owner;
    const bool* forceVisit;
    VisitState* state;
    EquippedItem** item;
};

void DoUpdate_BSScrapArray(VisitState* state, EquippedItem* item, Actor* actor, float weight);

bool BGSObjectInstanceExtra_lambda_efe74f4e_operator_call(EquipmentVisitor* visitor, Actor* rbodyPart)
{
    ReferenceData* data = rbodyPart->loadedData;
    if (data)
    {
        float weight = (*visitor->owner)->weights.GetWeight(data);
        if (!(weight >= 100.0f) || *visitor->forceVisit)
        {
            DoUpdate_BSScrapArray(visitor->state, *visitor->item, rbodyPart, weight);
            if (visitor->state->pendingEntry)
                visitor->state->pendingCount = 0;
        }
    }
    return true;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_efe74f4e_operator_call

// @f4 0x14003ef40  shared/extradata/BGSObjectInstanceExtra.cpp:1477
namespace ns_BGSObjectInstanceExtra_lambda_26eedc1a_operator_call {
extern "C" unsigned char BSConnectPoint_ChildOrigin_TagS[];

struct GeometrySegmentData;
struct BSGeometry;

struct BSGeometry {
    virtual void reserved00() = 0;
    virtual void DeleteThis() = 0;
    virtual void GetRTTI() = 0;
    virtual void reserved03() = 0;
    virtual void reserved04() = 0;
    virtual void IsSwitchNode() = 0;
    virtual void IsFadeNode() = 0;
    virtual void IsMultiBoundNode() = 0;
    virtual void IsGeometry() = 0;
    virtual void IsTriStrips() = 0;
    virtual void IsTriShape() = 0;
    virtual void IsDynamicTriShape() = 0;
    virtual void IsSegmentedTriShape() = 0;
    virtual void IsSubIndexTriShape() = 0;
    virtual void IsNiGeometry() = 0;
    virtual void IsNiTriBasedGeom() = 0;
    virtual void IsNiTriShape() = 0;
    virtual void IsParticlesGeom() = 0;
    virtual void IsParticleSystem() = 0;
    virtual void IsLinesGeom() = 0;
    virtual void IsLight() = 0;
    virtual void IsBhkNiCollisionObject() = 0;
    virtual void IsBhkBlendCollisionObject() = 0;
    virtual void IsBhkRigidBody() = 0;
    virtual void IsBhkLimitedHingeConstraint() = 0;
    virtual void IsbhkNPCollisionObject() = 0;
    virtual void CreateClone() = 0;
    virtual void LoadBinary() = 0;
    virtual void LinkObject() = 0;
    virtual void RegisterStreamables() = 0;
    virtual void SaveBinary() = 0;
    virtual void IsEqual() = 0;
    virtual void ProcessClone() = 0;
    virtual void PostLinkObject() = 0;
    virtual void StreamCanSkip() = 0;
    virtual void GetStreamableRTTI() = 0;
    virtual void GetBlockAllocationSize() = 0;
    virtual void GetGroup() = 0;
    virtual void SetGroup() = 0;
    virtual void IsNiControllerManager() = 0;
    virtual void UpdateControllers() = 0;
    virtual void PerformOp() = 0;
    virtual void AttachProperty() = 0;
    virtual void SetMaterialNeedsUpdate() = 0;
    virtual void SetDefaultMaterialNeedsUpdateFlag() = 0;
    virtual void SetAppCulled() = 0;
    virtual void GetObjectByName() = 0;
    virtual void SetSelectiveUpdateFlags() = 0;
    virtual void UpdateDownwardPass() = 0;
    virtual void UpdateSelectedDownwardPass() = 0;
    virtual void UpdateRigidDownwardPass() = 0;
    virtual void UpdateWorldBound() = 0;
    virtual void UpdateWorldData() = 0;
    virtual void UpdateTransformAndBounds() = 0;
    virtual void UpdateTransforms() = 0;
    virtual void PreAttachUpdate() = 0;
    virtual void PostAttachUpdate() = 0;
    virtual void OnVisible() = 0;
    virtual void UpdatePropertyControllers() = 0;
    virtual GeometrySegmentData* GetSegmentData() = 0; // vtable +0x1d8
};

struct NiAVObject {
    virtual void reserved00() = 0;
    virtual void DeleteThis() = 0;
    virtual void GetRTTI() = 0;
    virtual void reserved03() = 0;
    virtual void reserved04() = 0;
    virtual void IsSwitchNode() = 0;
    virtual void IsFadeNode() = 0;
    virtual void IsMultiBoundNode() = 0;
    virtual BSGeometry* IsGeometry() = 0; // vtable +0x40
    virtual void IsTriStrips() = 0;
    virtual void IsTriShape() = 0;
    virtual void IsDynamicTriShape() = 0;
    virtual void IsSegmentedTriShape() = 0;
    virtual void IsSubIndexTriShape() = 0;
    virtual void IsNiGeometry() = 0;
    virtual void IsNiTriBasedGeom() = 0;
    virtual void IsNiTriShape() = 0;
    virtual void IsParticlesGeom() = 0;
    virtual void IsParticleSystem() = 0;
    virtual void IsLinesGeom() = 0;
    virtual void IsLight() = 0;
    virtual void IsBhkNiCollisionObject() = 0;
    virtual void IsBhkBlendCollisionObject() = 0;
    virtual void IsBhkRigidBody() = 0;
    virtual void IsBhkLimitedHingeConstraint() = 0;
    virtual void IsbhkNPCollisionObject() = 0;
    virtual void CreateClone() = 0;
    virtual void LoadBinary() = 0;
    virtual void LinkObject() = 0;
    virtual void RegisterStreamables() = 0;
    virtual void SaveBinary() = 0;
    virtual void IsEqual() = 0;
    virtual void ProcessClone() = 0;
    virtual void PostLinkObject() = 0;
    virtual void StreamCanSkip() = 0;
    virtual void GetStreamableRTTI() = 0;
    virtual void GetBlockAllocationSize() = 0;
    virtual void GetGroup() = 0;
    virtual void SetGroup() = 0;
    virtual void IsNiControllerManager() = 0;
    virtual void UpdateControllers() = 0;
    virtual void PerformOp() = 0;
    virtual void AttachProperty() = 0;
    virtual void SetMaterialNeedsUpdate() = 0;
    virtual void SetDefaultMaterialNeedsUpdateFlag() = 0;
    virtual void SetSwitchNode(uint8_t enable) = 0; // vtable +0x168
};

struct ExtraData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t formID; // +0x28
};


struct ModAttachment {};

struct IndexData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint8_t primitiveIndex; // +0x120
};

struct CapturedObject {
    IndexData* indexData; // +0
};

struct VisitorState {
    CapturedObject* captured; // +0
    void* modArray;           // +8
};

extern "C" ExtraData* NiObjectNET_GetExtraData(NiAVObject* object, const unsigned char* tag);
extern "C" int BSGeometrySegmentData_GetNumPrimitives(GeometrySegmentData* segment, uint8_t index, uint32_t limit);
extern "C" Form* TESForm_GetFormByNumericID(uint32_t formID);
extern "C" void AddUnique_BGSMod_Attachment_Mod_BSScrapArrayAllocator_BGSObjectInstanceExtra(void* array, ModAttachment** item);

// BGSObjectInstanceExtra connect-point visitor.  src: reasoned
__int64 BGSObjectInstanceExtraVisitConnectPoint(VisitorState* state, NiAVObject* target)
{
    if (target != nullptr)
    {
        BSGeometry* geometry = target->IsGeometry();
        if (geometry != nullptr)
        {
            GeometrySegmentData* segmentData = geometry->GetSegmentData();
            ExtraData* extra = NiObjectNET_GetExtraData(target, BSConnectPoint_ChildOrigin_TagS);
            if (extra != nullptr && segmentData != nullptr)
            {
                if (BSGeometrySegmentData_GetNumPrimitives(segmentData, state->captured->indexData->primitiveIndex, 0xFF) != 0)
                {
                    ModAttachment* mod = nullptr;
                    Form* form = TESForm_GetFormByNumericID(extra->formID);
                    if (form != nullptr)
                        mod = (form->formType == 0x90) ? (ModAttachment*)form : nullptr;

                    ModAttachment* currentMod = mod;
                    if (mod != nullptr)
                        AddUnique_BGSMod_Attachment_Mod_BSScrapArrayAllocator_BGSObjectInstanceExtra(state->modArray, &currentMod);

                    target->SetSwitchNode(1);
                }
            }
        }
    }
    return 1;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_26eedc1a_operator_call

// @f4 0x14003f040  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSObjectInstanceExtra_lambda_3b22b1ed_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x14003f0c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSObjectInstanceExtra_lambda_632b08b6_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSObjectInstanceExtra_lambda_632b08b6_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_632b08b6_operator_call

// @f4 0x14003f140  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSObjectInstanceExtra_lambda_0bc3f162_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSObjectInstanceExtra_lambda_0bc3f162_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_0bc3f162_operator_call

// @f4 0x14003f1d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSObjectInstanceExtra_lambda_5db3e125_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSObjectInstanceExtra_lambda_5db3e125_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_5db3e125_operator_call

// @f4 0x14003f220  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSObjectInstanceExtra_lambda_5db3e125_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSObjectInstanceExtra_lambda_5db3e125_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_5db3e125_helper_func_cdecl

// @f4 0x14003f280  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSObjectInstanceExtra_lambda_1aa752bf_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSObjectInstanceExtra_lambda_1aa752bf_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_1aa752bf_operator_call

// @f4 0x14003f2d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSObjectInstanceExtra_lambda_1aa752bf_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSObjectInstanceExtra_lambda_1aa752bf_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_1aa752bf_helper_func_cdecl

// @f4 0x14003f350  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSObjectInstanceExtra_lambda_57746641_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSObjectInstanceExtra_lambda_57746641_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_57746641_operator_call

// @f4 0x14003f370  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSObjectInstanceExtra_lambda_57746641_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x14003f3e0  game/ai/AIProcess.h:1441
namespace ns_BGSObjectInstanceExtra_lambda_d8bea1b9_operator_call {
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return 1;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_d8bea1b9_operator_call

// @f4 0x14003f420  game/ai/AIProcess.h:1453
namespace ns_BGSObjectInstanceExtra_lambda_04d658ad_operator_call {
extern "C" void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void*);
struct W { void* p; };
int BGSObjectInstanceExtra_lambda_04d658ad_operator_call(W* self)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*(void**)self->p);
    return 1;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_04d658ad_operator_call

// @f4 0x14003f450  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_BGSObjectInstanceExtra_lambda_89d22ce3_operator_call {
extern "C" void* TESForm_GetFormByNumericID(uint32_t);
extern "C" int BGSMod_Attachment_Mod_Queue_BGSMod_Object(void*, void*, void*, uint32_t);
struct Ctx { void* f0; void* f8; void* f10; void* f18; };
struct S { Ctx* ctx; };
struct Arg { uint32_t id; };
int BGSObjectInstanceExtra_lambda_89d22ce3_operator_call(S* self, Arg* arData)
{
    void* p = TESForm_GetFormByNumericID(arData->id);
    if (p && *(uint8_t*)((char*)p + 0x1a) == 0x90) {
        Ctx* c = self->ctx;
        void* counter = c->f0;
        int r = BGSMod_Attachment_Mod_Queue_BGSMod_Object(p, c->f8, c->f10, *(uint8_t*)c->f18);
        *(int*)counter += r;
    }
    return 1;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_89d22ce3_operator_call

// @f4 0x14003f4b0  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_BGSObjectInstanceExtra_lambda_01bd8345_operator_call {
extern "C" void* TESForm_GetFormByNumericID(uint32_t);
extern "C" int BGSMod_Attachment_Mod_Queue_BSAutoQueuedResourceCollection(void*, void*, void*, uint32_t);
struct Ctx { void* f0; void* f8; void* f10; void* f18; };
struct S { Ctx* ctx; };
struct Arg { uint32_t id; };
int BGSObjectInstanceExtra_lambda_01bd8345_operator_call(S* self, Arg* arData)
{
    void* p = TESForm_GetFormByNumericID(arData->id);
    if (p && *(uint8_t*)((char*)p + 0x1a) == 0x90) {
        Ctx* c = self->ctx;
        void* counter = c->f0;
        int r = BGSMod_Attachment_Mod_Queue_BSAutoQueuedResourceCollection(p, c->f8, c->f10, *(uint8_t*)c->f18);
        *(int*)counter += r;
    }
    return 1;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_01bd8345_operator_call

// @f4 0x14003f510  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_BGSObjectInstanceExtra_lambda_5bf1ea7d_operator_call {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" int BGSObjectInstanceExtra_lambda_d88ac1c4_operator_call(void*, void*, void*);
struct Arg { uint32_t id; };
struct S { void* field0; };
int BGSObjectInstanceExtra_lambda_5bf1ea7d_operator_call(S* self, Arg* arData)
{
    void* p = TESForm_GetFormByNumericID(arData->id);
    if (p && *(uint8_t*)((char*)p + 0x1a) == 0x90)
        return BGSObjectInstanceExtra_lambda_d88ac1c4_operator_call(self->field0, p, arData);
    return 1;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_5bf1ea7d_operator_call

// @f4 0x14003f570  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_BGSObjectInstanceExtra_lambda_69012f56_operator_call {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" int BGSObjectInstanceExtra_lambda_c05dacfe_operator_call(void*, void*, void*);
struct Arg { uint32_t id; };
struct S { void* field0; };
int BGSObjectInstanceExtra_lambda_69012f56_operator_call(S* self, Arg* arData)
{
    void* p = TESForm_GetFormByNumericID(arData->id);
    if (p && *(uint8_t*)((char*)p + 0x1a) == 0x90)
        return BGSObjectInstanceExtra_lambda_c05dacfe_operator_call(self->field0, p, arData);
    return 1;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_69012f56_operator_call

// @f4 0x14003f5d0  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_BGSObjectInstanceExtra_lambda_43a69a45_operator_call {
class TESModel {
public:
    virtual void Slot0() = 0;
    virtual void GetFormComponentType() = 0;
    virtual void InitializeDataComponent() = 0;
    virtual void ClearDataComponent() = 0;
    virtual void InitComponent() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual const char* GetFullName() = 0;
};

extern "C" unsigned char* TESForm_GetFormByNumericID(uint32_t formId);

int FUN_Unknown(uint32_t*** context, const uint32_t* arData)
{
    unsigned char* form = TESForm_GetFormByNumericID(*arData);
    if (form && form[0x1a] == 0x90) {
        uint32_t** counter = *context;
        const char* name = reinterpret_cast<TESModel*>(form + 0x48)->GetFullName();
        if (name && *name)
            ++**counter;
    }
    return 1;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_43a69a45_operator_call

// @f4 0x14003f630  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_BGSObjectInstanceExtra_lambda_16ba4b32_operator_call {
void* TESForm_GetFormByNumericID(uint32_t);
void BGSMod_Attachment_Mod_Demand3D(void*, void*, uint8_t, uint8_t);

struct TESModel {
    virtual void* vf0();
    virtual void* GetFormComponentType();
    virtual void* InitializeDataComponent();
    virtual void* ClearDataComponent();
    virtual void* InitComponent();
    virtual void* vf5();
    virtual void* vf6();
    virtual void* GetModel();
};

struct Obj1 {
    char pad00[0x1a];
    uint8_t flag1a;
    char pad1b[0x2d];
    TESModel sub;
};

struct Inner {
    void* ptr0;
    void* ptr8;
    void* ptr10;
};

struct Self {
    Inner* inner;
};

int BGSObjectInstanceExtra_lambda_16ba4b32_operator_call(Self* self, uint32_t* arData)
{
    Obj1* obj = (Obj1*)TESForm_GetFormByNumericID(*arData);
    if (obj && obj->flag1a == 0x90) {
        Inner* in = self->inner;
        void* p2 = obj->sub.GetModel();
        if (p2 && *(uint8_t*)p2) {
            BGSMod_Attachment_Mod_Demand3D(obj, in->ptr0, *(uint8_t*)in->ptr8, *(uint8_t*)in->ptr10);
        }
    }
    return 1;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_16ba4b32_operator_call

// @f4 0x14003f6b0  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_BGSObjectInstanceExtra_lambda_cf4c8134_operator_call {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" int BGSObjectInstanceExtra_lambda_66d0205d_operator_call(void*, void*, void*);
struct Arg { uint32_t id; };
struct S { void* field0; };
int BGSObjectInstanceExtra_lambda_cf4c8134_operator_call(S* self, Arg* arData)
{
    void* p = TESForm_GetFormByNumericID(arData->id);
    if (p && *(uint8_t*)((char*)p + 0x1a) == 0x90)
        return BGSObjectInstanceExtra_lambda_66d0205d_operator_call(self->field0, p, arData);
    return 1;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_cf4c8134_operator_call

// @f4 0x14003f710  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_BGSObjectInstanceExtra_lambda_8d96bcf0_operator_call {
extern "C" {
void* TESForm_GetFormByNumericID(uint32_t id);
uint32_t BGSObjectInstanceExtra_lambda_7c7e1792_operator_call(void* context, void* form, uint32_t* id);
}

uint32_t FUN_Unknown(void** context, uint32_t* arData)
{
    void* form = TESForm_GetFormByNumericID(*arData);
    if (form && static_cast<const uint8_t*>(form)[0x1A] == 0x90)
        return BGSObjectInstanceExtra_lambda_7c7e1792_operator_call(*context, form, arData);

    return 1;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_8d96bcf0_operator_call

// @f4 0x14003f770  shared/extradata/BGSObjectInstanceExtra.h:164
class TESFileArray;

namespace BSContainer
{
    enum ForEachResult
    {
        STOP = 0,
        CONTINUE = 1
    };
}

struct ObjectInstanceSearch
{
    bool* pbFound;
    TESForm* pTarget;
};

// src: PC_PDB_2019 0x14003f770
struct lambda_5b40e9bd10bb74aa54bc2cb1dfd234a1
{
    ObjectInstanceSearch& rCapture;
    BSContainer::ForEachResult operator()(unsigned int* apID) const;
};

BSContainer::ForEachResult lambda_5b40e9bd10bb74aa54bc2cb1dfd234a1::operator()(unsigned int* apID) const
{
    BSContainer::ForEachResult eResult = BSContainer::CONTINUE;
    TESForm* pForm = TESForm::GetFormByNumericID(*apID);
    if (pForm && pForm->cFormType == 0x90)
    {
        ObjectInstanceSearch* s = &rCapture;
        *s->pbFound = pForm->iFormID == s->pTarget->iFormID;
        eResult = *s->pbFound ? BSContainer::STOP : BSContainer::CONTINUE;
    }
    return eResult;
}

// @f4 0x14003f7e0  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_BGSObjectInstanceExtra_lambda_2ce7cdb6_operator_call {
// src: modding community (F4SE TESForm, formType at 0x1a)
struct TESForm
{
    uint8_t unknown000[0x1a];
    uint8_t formType;
};

struct SearchState
{
    void** found;
    void* target;
};

struct FormVisitor
{
    SearchState* state;
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);  // LookupFormByID (src: F4SE 0.6.23 GameForms.cpp)
void* TESForm_GetFormComponent_2(TESForm* form, uint32_t signature);
void BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_c646a596(void* entries, void* target);

int BGSObjectInstanceExtra_lambda_2ce7cdb6_operator_call(FormVisitor* visitor, const uint32_t& arData)
{
    TESForm* form = TESForm_GetFormByNumericID(arData);
    if (form != NULL && form->formType == 0x90)
    {
        SearchState* state = visitor->state;
        char* record = static_cast<char*>(TESForm_GetFormComponent_2(form, 'APPA'));
        if (record != NULL)
        {
            *state->found = record;
            BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_c646a596(record + 8, state->target);
            *state->found = NULL;
        }
    }
    return 1;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_2ce7cdb6_operator_call

// @f4 0x14003f8c0  shared/extradata/BGSObjectInstanceExtra.h:190
namespace ns_BGSObjectInstanceExtra_lambda_5951aca1_operator_call {
namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

class BGSMod
{
public:
    char m_pad0[0x10];
    unsigned int uiFlags;  // 0x10
};

// One attached mod's entry in the instance data.
struct ModData
{
    unsigned int uiFormID;     // 0x00
    unsigned char ucIndex;     // 0x04
    unsigned char ucRank;      // 0x05
    bool bDisabled;            // 0x06
};

// What the search is looking for, and where the answer goes.
struct ModSearch
{
    unsigned char* pucFound;          // 0x00 (nonzero once found)
    const BGSMod* pMod;               // 0x08
    const unsigned int* puiIndex;     // 0x10
    const unsigned char* pucRank;     // 0x18
};

// The visitor of BGSObjectInstanceExtra's mod list.
struct FindModVisitor
{
    BSContainer::ForEachResult BGSObjectInstanceExtra_lambda_5951aca1_operator_call(const BGSMod& arMod, const ModData& arData) const;

    const bool* pbSkipFlagged;  // 0x00
    ModSearch* pSearch;         // 0x08
};

// The lambda in BGSObjectInstanceExtra.cpp that looks for one attached mod (form, index and rank).
// src: PC_PDB_2019 0x14003f8c0 (<lambda_5951aca1388a00635966e2a8027c4f73>::operator(), params arMod, arData)
// Q14: the flag test masks bit 7 with the result variable (the game tests it against the register holding 1), and the
// found flag is stored as a byte from that variable; both are written to give the game's register use.
BSContainer::ForEachResult FindModVisitor::BGSObjectInstanceExtra_lambda_5951aca1_operator_call(const BGSMod& arMod, const ModData& arData) const
{
    unsigned int uiResult = 1;
    if (!arData.bDisabled)
    {
        if (*pbSkipFlagged && ((unsigned char)uiResult & (unsigned char)(arMod.uiFlags >> 7)) != 0)
            return (BSContainer::ForEachResult)uiResult;
        ModSearch* pS = pSearch;
        if (pS->pMod == &arMod && *pS->puiIndex == arData.ucIndex)
        {
            if (*pS->pucRank != arData.ucRank)
                uiResult = 0;
        }
        else
            uiResult = 0;
        *pS->pucFound = (unsigned char)uiResult;
        return (BSContainer::ForEachResult)(*pS->pucFound == 0);
    }
    return (BSContainer::ForEachResult)uiResult;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_5951aca1_operator_call

// @f4 0x14003f940  game/ai/AIProcess.h:1441
namespace ns_BGSObjectInstanceExtra_lambda_7fd46142_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSObjectInstanceExtra_lambda_7fd46142_ctor(PairB220* self, void* _AeFormType, void* _ArFunctor)
{
    self->first = _AeFormType;
    self->second = _ArFunctor;
    return self;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_7fd46142_ctor

// @f4 0x14003f960  game/ai/AIProcess.h:1441
namespace ns_BGSObjectInstanceExtra_lambda_7fd46142_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t BGSObjectInstanceExtra_lambda_7fd46142_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_7fd46142_operator_call

// @f4 0x14003f9b0  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_BGSObjectInstanceExtra_lambda_32b5a689_operator_call {
// src: PC_PDB_2019 (TESForm: its flags at 0x10, its type at 0x1a)
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    bool GetFlag(unsigned int auiBit) const { return (iFormFlags >> auiBit) & 1; }

    char cData00[0x10];
    unsigned int iFormFlags;   // 0x10
    char cData14[0x1a - 0x14];
    unsigned char cFormType;   // 0x1a
};

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;
    }
}

// One attached mod of an object instance: the mod's form ID, its attach index and rank, and whether it is off.
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

struct ModEntry
{
    unsigned int uiModID;          // 0x00
    unsigned char ucAttachIndex;   // 0x04
    unsigned char ucRank;          // 0x05
    bool bDisabled;                // 0x06
};

// The visitor that applies one mod to the instance (defined further on in the file).
struct ApplyModVisitor
{
    BSContainer::ForEachResult BGSObjectInstanceExtra_lambda_fec9d5bb_operator_call(BGSMod::Attachment::Mod* apMod, unsigned int aucAttachIndex, unsigned char aucRank) const;
};

// What the outer visitor captured: whether flagged mods are skipped, and where the mods go.
struct ModVisitorCaptures
{
    const bool& rbSkipFlagged;   // 0x00
    const ApplyModVisitor& rApplyMod;          // 0x08

    BSContainer::ForEachResult operator()(TESForm* apForm, const ModEntry& arData) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (!arData.bDisabled && (!rbSkipFlagged || !apForm->GetFlag(7)))
            eResult = rApplyMod.BGSObjectInstanceExtra_lambda_fec9d5bb_operator_call(reinterpret_cast<BGSMod::Attachment::Mod*>(apForm), arData.ucAttachIndex, arData.ucRank);
        return eResult;
    }
};

// Hands each enabled mod of the instance on, skipping flagged mods when asked.
// src: PC_PDB_2019 0x14003f9b0
struct ModEntryVisitor
{
    const ModVisitorCaptures& rCaptures;

    BSContainer::ForEachResult operator()(const ModEntry& arData) const;
};

BSContainer::ForEachResult ModEntryVisitor::operator()(const ModEntry& arData) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    TESForm* pForm = TESForm::GetFormByNumericID(arData.uiModID);
    if (pForm && pForm->cFormType == 0x90)
        eResult = rCaptures(pForm, arData);
    return eResult;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_32b5a689_operator_call

// @f4 0x14003fa40  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_BGSObjectInstanceExtra_lambda_94790ec9_operator_call {
struct Form
{
    const void* dispatch;
    const void* sourceFile;
    uint32_t flags;
    uint32_t id;
    uint16_t loadState;
    uint8_t type;
};

struct FormEntry
{
    uint32_t formId;
    uint16_t index;
    bool ignored;
};

struct FormVisitContext;
struct FormVisitor
{
    FormVisitContext* context;

    uint32_t BGSObjectInstanceExtra_lambda_94790ec9_operator_call(const FormEntry& entry);
};

Form* TESForm_GetFormByNumericID(uint32_t id);
uint32_t BGSObjectInstanceExtra_lambda_5951aca1_operator_call(FormVisitContext* context, Form* form, const FormEntry& entry);

uint32_t FormVisitor::BGSObjectInstanceExtra_lambda_94790ec9_operator_call(const FormEntry& arData)
{
    Form* form = TESForm_GetFormByNumericID(arData.formId);
    if (form && form->type == 0x90)
    {
        return BGSObjectInstanceExtra_lambda_5951aca1_operator_call(context, form, arData);
    }
    return 1;
}
}   // namespace ns_BGSObjectInstanceExtra_lambda_94790ec9_operator_call

// @f4 0x14003fa90  bscore/BSTArray.inl:629
namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_Add_BGSKeyword {
// BSTArray<T*, BSScrapArrayAllocator>::push_back: appends one pointer to a scrap-heap array, returns its index.

template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t push_back(T value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

uint32_t BSTArray_BGSKeyword_BSScrapArrayAllocator_Add_BGSKeyword(ScrapArray<void*>* array, void* aP0)
{
    return array->push_back(aP0);
}
}   // namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_Add_BGSKeyword

// @f4 0x14003faf0  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_ModDamageData {
struct Element
{
    Element(void* firstValue, void* secondValue) : first(firstValue), second(secondValue), flags(0) {}

    void* first;                // 0x00
    void* second;               // 0x08
    uint32_t flags;             // 0x10
};

// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;                 // 0x00
    Element* data;    // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

uint32_t BSTArray_Add_ModDamageData(ScrapArray* array, void* aP0, void* aP1)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Element));
    if (index != 0xffffffff)
        new (array->data + index) Element(aP0, aP1);
    return index;
}
}   // namespace ns_BSTArray_Add_ModDamageData

// @f4 0x14003fb70  bscore/BSTArray.inl:629
namespace ns_BSTArray_BGSMod_Container_BSScrapArrayAllocator_Add_BGSMod_Template_Item {
struct ObjectInterface
{
    const void* dispatch;
};

struct Item
{
    const void* dispatch;
    uint64_t strFullName;
    ObjectInterface interfaceView;

    ObjectInterface* GetInterface() { return &interfaceView; }
};

struct InterfacePointer
{
    ObjectInterface* value;

    explicit InterfacePointer(Item* owner)
        : value(owner ? owner->GetInterface() : 0) {}
};

struct ScrapArray;
struct AllocatorFunctorVTable;
extern const AllocatorFunctorVTable BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

struct ScrapAllocatorFunctor
{
    const AllocatorFunctorVTable* vtable;
    ScrapArray* array;
};

uint32_t BSTArrayBase_AddUninitialized(uint32_t* size, ScrapAllocatorFunctor* allocator,
                      uint32_t capacity, uint32_t elementSize);

struct ScrapArray
{
    void* scrapHeap;
    InterfacePointer* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t size;

    uint32_t BSTArray_BGSMod_Container_BSScrapArrayAllocator_Add_BGSMod_Template_Item(Item* owner);
};

uint32_t ScrapArray::BSTArray_BGSMod_Container_BSScrapArrayAllocator_Add_BGSMod_Template_Item(Item* aP0)
{
    ScrapAllocatorFunctor allocator = { &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this };
    uint32_t index = BSTArrayBase_AddUninitialized(&size, &allocator, capacity, sizeof(InterfacePointer));
    if (index != UINT32_MAX)
        new (entries + index) InterfacePointer(aP0);
    return index;
}
}   // namespace ns_BSTArray_BGSMod_Container_BSScrapArrayAllocator_Add_BGSMod_Template_Item

// @f4 0x14003fbf0  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BGSMod_Attachment_Mod_BSScrapArrayAllocator_BGSObjectInstanceExtra {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    ScrapHeap* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t AddUnique_BGSMod_Attachment_Mod_BSScrapArrayAllocator_BGSObjectInstanceExtra(FunctorArray* arArray, ScriptFunctor* const& arValue)
{
    uint32_t found = arArray->Find(arValue);
    if (found == UINT32_MAX)
        found = arArray->Append(arValue);
    return found;
}
}   // namespace ns_AddUnique_BGSMod_Attachment_Mod_BSScrapArrayAllocator_BGSObjectInstanceExtra

// @f4 0x14003fcb0  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_BGSKeyword_BGSObjectInstanceExtra {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSKeyword_BGSObjectInstanceExtra: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSKeyword_BGSObjectInstanceExtra(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_BGSKeyword_BGSObjectInstanceExtra

// @f4 0x14003fcd0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BGSKeyword_BSIntToType_BGSObjectInstanceExtra {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t*, void*, uint32_t);
uint32_t BSCRC32_CRC_BGSKeyword_BSIntToType_BGSObjectInstanceExtra(void** aData, uint32_t aInitialValue, uint32_t a3)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_BGSKeyword_BSIntToType_BGSObjectInstanceExtra

// @f4 0x14003fdd0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BGSMod_Attachment {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

class Unknown_Array;

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_SetSize(Unknown_Array* array, uint32_t count);

// A position in an array.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSScrapArray of pointers.
class Unknown_Array {
public:
    void** Data() const { return static_cast<void**>(allocator.data); }

    Unknown_Iterator<void*> begin() const
    {
        void** first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown_Iterator<void*>(first);
    }
    Unknown_Iterator<void*> end() const
    {
        void** last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown_Iterator<void*>(last);
    }

    void Push(void* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&Data()[index]) void*(item);
        }
    }

    bool CopyTo(Unknown_Array& other) const;

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// Copies this array into the other one, growing the other one when it is shorter.
bool Unknown_Array::CopyTo(Unknown_Array& arDestArray) const
{
    if (arDestArray.base.size >= base.size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            arDestArray.Data()[i++] = item;
        }
        BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_SetSize(&arDestArray, base.size);
        return true;
    }
    if (arDestArray.allocator.capacity < base.size) {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &arDestArray.allocator;
        if (!BSTArrayBase_SetAllocSize(&arDestArray.base, functor, arDestArray.allocator.capacity, base.size, 8)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = arDestArray.base.size;
    for (auto& item : *this) {
        if (i < count) {
            arDestArray.Data()[i++] = item;
        } else {
            arDestArray.Push(item);
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_BGSMod_Attachment

// @f4 0x140040010  bscore/bstarrayalg.h:197
namespace ns_Find_BGSKeyword_BGSObjectInstanceExtra {
struct S {
    char pad[8];
    void** data;
    char pad2[8];
    uint32_t size;
};

int Find_BGSKeyword_BGSObjectInstanceExtra(S* arArray, void** arValue, uint32_t aiStartIndex)
{
    uint32_t n = arArray->size;
    int result = -1;
    uint64_t idx = aiStartIndex;
    if (aiStartIndex >= n)
        return result;
    for (; aiStartIndex < n; ++aiStartIndex, ++idx) {
        if (result != -1)
            break;
        if (arArray->data[idx] == *arValue)
            result = (int)aiStartIndex;
    }
    return result;
}
}   // namespace ns_Find_BGSKeyword_BGSObjectInstanceExtra

// @f4 0x140040060  bscore/bstarrayalg.h:220
namespace ns_Find_BGSKeyword_BSScrapArrayAllocator_BGSKeyword_BGSObjectInstanceExtra {
struct S {
    char pad[8];
    void** data;
    char pad2[8];
    uint32_t size;
};

int Find_BGSKeyword_BSScrapArrayAllocator_BGSKeyword_BGSObjectInstanceExtra(S* arArray, void** arValue)
{
    uint32_t n = arArray->size;
    int result = -1;
    uint32_t start = 0;
    if (n == 0)
        return result;
    uint64_t idx = 0;
    do {
        if (result != -1)
            break;
        if (arArray->data[idx] == *arValue)
            result = (int)start;
        ++start;
        ++idx;
    } while (start < n);
    return result;
}
}   // namespace ns_Find_BGSKeyword_BSScrapArrayAllocator_BGSKeyword_BGSObjectInstanceExtra

// @f4 0x1400400b0  bscore/bstarrayalg.h:197
namespace ns_Find_BGSMod_BGSObjectInstanceExtra {
struct S {
    char pad[8];
    void** data;
    char pad2[8];
    uint32_t size;
};

int Find_BGSMod_BGSObjectInstanceExtra(S* arArray, void** arValue, uint32_t aiStartIndex)
{
    uint32_t n = arArray->size;
    int result = -1;
    uint64_t idx = aiStartIndex;
    if (aiStartIndex >= n)
        return result;
    for (; aiStartIndex < n; ++aiStartIndex, ++idx) {
        if (result != -1)
            break;
        if (arArray->data[idx] == *arValue)
            result = (int)aiStartIndex;
    }
    return result;
}
}   // namespace ns_Find_BGSMod_BGSObjectInstanceExtra

// @f4 0x140040100  bscore/bstarrayalg.h:220
namespace ns_Find_BGSMod_Attachment_Mod_BSScrapArrayAllocator_BGSMod_Attachment_Mod_BGSObjectInstanceExtra {
struct S {
    char pad[8];
    void** data;
    char pad2[8];
    uint32_t size;
};

int Find_BGSMod_Attachment_Mod_BSScrapArrayAllocator_BGSMod_Attachment_Mod_BGSObjectInstanceExtra(S* arArray, void** arValue)
{
    uint32_t n = arArray->size;
    int result = -1;
    uint32_t start = 0;
    if (n == 0)
        return result;
    uint64_t idx = 0;
    do {
        if (result != -1)
            break;
        if (arArray->data[idx] == *arValue)
            result = (int)start;
        ++start;
        ++idx;
    } while (start < n);
    return result;
}
}   // namespace ns_Find_BGSMod_Attachment_Mod_BSScrapArrayAllocator_BGSMod_Attachment_Mod_BGSObjectInstanceExtra

// @f4 0x140040150  shared/extradata/BGSObjectInstanceExtra.h:188
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_fec9d5bb {
struct FlaggedDispatchContext { bool* flag; void* context; };
extern void BGSObjectInstanceExtra_ForEachModIndexData_lambda_32b5a689(void* source, FlaggedDispatchContext** context);

// src: reasoned name; dispatches a context paired with the supplied boolean flag.
void DispatchFlaggedContext(void* source, void* context, bool abIgnoreCollections)
{
    FlaggedDispatchContext state = { &abIgnoreCollections, context };
    FlaggedDispatchContext* dispatch = &state;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_32b5a689(source, &dispatch);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_fec9d5bb

// @f4 0x140040180  shared/extradata/BGSObjectInstanceExtra.h:188
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_86671069 {
struct FlaggedDispatchContext { bool* flag; void* context; };
extern void BGSObjectInstanceExtra_ForEachModIndexData_lambda_94790ec9(void* source, FlaggedDispatchContext** context);

// src: reasoned name; dispatches a context paired with the supplied boolean flag.
void DispatchAlternateFlaggedContext(void* source, void* context, bool abIgnoreCollections)
{
    FlaggedDispatchContext state = { &abIgnoreCollections, context };
    FlaggedDispatchContext* dispatch = &state;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_94790ec9(source, &dispatch);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_86671069

// @f4 0x1400401b0  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_26eedc1a {
// NiNode::ForEachChild for the limb attachment collector (0x1400401b0): visits a node's children, collecting the mod
// attachment of every dismembered-limb geometry that has primitives in the body part's segment and hiding it.

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}



template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arItem);

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;
    }
}

class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    char cPad00[0x1a];
    unsigned char cFormType;    // 1a
};

class BGSBodyPart
{
public:
    char cPad000[0x120];
    unsigned char ucSegmentIndex;   // 120
};

class NiExtraData
{
};

// The dismembered limb data: the mod attached to a limb.
class BSDismembermentLimbExtraData : public NiExtraData
{
public:
    char cPad00[0x28];
    unsigned int uiModFormID;   // 28
};



class NiObjectNET
{
public:
    virtual ~NiObjectNET();

    NiExtraData* GetExtraData(const BSFixedString& arKey) const;
};

class NiAVObject : public NiObjectNET
{
public:
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void V18();
    virtual void V20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();   // 40
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled(bool abCulled);   // 168
};


template <class T>
class NiPointer
{
public:
    T* m_pObject;
};


// the extra data naming a dismembered limb
extern BSFixedString BSConnectPoint_ChildOrigin_TagS;

// Collects the mod attachments of a body part's limbs (a lambda in the game).
struct CollectLimbModsFunctor
{
    __forceinline BSContainer::ForEachResult operator()(NiAVObject* apChild) const
    {
        BSGeometry* pGeometry = apChild->IsGeometry();
        if (pGeometry)
        {
            BSGeometrySegmentData* pSegments = pGeometry->GetSegmentData();
            const BSDismembermentLimbExtraData* pLimb = static_cast<const BSDismembermentLimbExtraData*>(apChild->GetExtraData(BSConnectPoint_ChildOrigin_TagS));
            if (pLimb && pSegments && pSegments->GetNumPrimitives(rpBodyPart->ucSegmentIndex, 0xFF))
            {
                BGSMod::Attachment::Mod* pMod = 0;
                TESForm* pForm = TESForm::GetFormByNumericID(pLimb->uiModFormID);
                if (pForm && pForm->cFormType == 0x90)
                    pMod = reinterpret_cast<BGSMod::Attachment::Mod*>(pForm);
                const BGSMod::Attachment::Mod* pAttachment = pMod;
                if (pAttachment)
                    AddUnique(rMods, pAttachment);
                apChild->SetAppCulled(true);
            }
        }
        return BSContainer::kContinue;
    }

    BGSBodyPart*& rpBodyPart;                                           // 00
    BSTArray<const BGSMod::Attachment::Mod*, BSScrapArrayAllocator>& rMods; // 08
};

class NiNode : public NiAVObject
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachChild(const F& arFunctor) const;

    // The child at an index; false past the end.
    bool GetChildAt(unsigned int auiIndex, NiAVObject*& arpChild) const
    {
        if (auiIndex >= m_kChildren.m_usSize)
            return false;
        arpChild = m_kChildren.m_pBase[auiIndex].m_pObject;
        return true;
    }

    char cPad008[0x120 - 0x8];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;    // 120
};

// src: PC_PDB_2019 0x1400401b0 (as a free function over the node)
BSContainer::ForEachResult NiNode_ForEachChild_lambda_26eedc1a(const NiNode& arNode, const CollectLimbModsFunctor& aFunctor)
{
    const NiNode* const& rpNode = &arNode;
    const CollectLimbModsFunctor* const& rpFunctor = &aFunctor;
    NiAVObject* pChild;
    for (unsigned int i = 0; rpNode->GetChildAt(i, pChild); ++i)
    {
        if (pChild && (*rpFunctor)(pChild) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_NiNode_ForEachChild_lambda_26eedc1a

// @f4 0x1400402d0  bsshader/BSFadeNode.h:318
namespace ns_BSFadeNode_ForEachGeometry_lambda_ce141185 {
// A scene-graph object: only the identity used by the callback matters here.
// One record of BSFadeNode::kGeomArray (0x20 bytes); the geometry pointer sits at 0x10.
struct FlattenedGeometryData
{
    uint64_t unk00;
    uint64_t unk08;
    NiObject* spGeometry;  // 0x10
    uint64_t unk18;
};

// BSFadeNode::kGeomArray's element array: the heap allocator followed by the count.
class FlattenedGeometryDataArray
{
public:
    bool empty() const { return size == 0; }
    FlattenedGeometryData* GetData() const { return (FlattenedGeometryData*)allocator.data; }
    uint32_t GetSize() const { return size; }

    BSTArrayHeapAllocator allocator;  // 0x00
    uint32_t size;                    // 0x10
};

// The NiNode part of the faded node; the shared headers do not model it yet.
class NiNode
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t m_uFlags_Flags;
    uint64_t uiUserData;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t m_kChildren_m_pBase;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
};

extern "C" int BGSObjectInstanceExtra_lambda_ce141185_operator_call(void* aFunc, NiObject* aGeometry);

class BSFadeNode : public NiNode
{
public:
    void ForEachGeometry(void* aFunc) const;

    FlattenedGeometryDataArray kGeomArray;  // 0x168
};

// src: PC_PDB_2019 0x1400402d0
void BSFadeNode::ForEachGeometry(void* aFunc) const
{
    FlattenedGeometryData* pGeom = kGeomArray.empty() ? nullptr : kGeomArray.GetData();
    FlattenedGeometryData* pEnd = kGeomArray.empty() ? nullptr : kGeomArray.GetData() + kGeomArray.GetSize();

    for (; pGeom != pEnd; ++pGeom)
    {
        if (!BGSObjectInstanceExtra_lambda_ce141185_operator_call(aFunc, pGeom->spGeometry))
            break;
    }
}
}   // namespace ns_BSFadeNode_ForEachGeometry_lambda_ce141185

// @f4 0x140040340  bsshader/BSFadeNode.h:318
namespace ns_BSFadeNode_ForEachGeometry_lambda_9b2610a0 {
struct Entry
{
    char pad00[0x10];
    void* object;               // 0x10
    char pad18[8];
};

struct BSFadeNode
{
    char pad00[0x168];
    Entry* kGeomArray_pBuffer;      // 0x168
    uint32_t kGeomArray_iAllocSize;          // 0x170
    uint32_t pad174;
    uint32_t kGeomArray_iSize;              // 0x178

    Entry* begin() { return kGeomArray_iSize == 0 ? 0 : kGeomArray_pBuffer; }
    Entry* end() { return kGeomArray_iSize == 0 ? 0 : kGeomArray_pBuffer + kGeomArray_iSize; }
};

struct Info
{
    char pad00[0x28];
    uint32_t id;                // 0x28
    uint8_t kind;               // 0x2c
};

struct Captures
{
    bool* found;
    uint32_t* id;
    uint32_t* kind;
};

extern char BSConnectPoint_ChildOrigin_TagS;

Info* NiObjectNET_GetExtraData(void* object, void* type);

void BSFadeNode_ForEachGeometry_lambda_9b2610a0(BSFadeNode* self, Captures* aFunc)
{
    Entry* it = self->begin();
    Entry* last = self->end();
    for (; it != last; ++it)
    {
        void* obj = it->object;
        Info* info;
        *aFunc->found = obj && (info = NiObjectNET_GetExtraData(obj, &BSConnectPoint_ChildOrigin_TagS)) && info->id == *aFunc->id && *aFunc->kind == info->kind;
        if (*aFunc->found)
            break;
    }
}
}   // namespace ns_BSFadeNode_ForEachGeometry_lambda_9b2610a0

// @f4 0x1400403f0  bsshader/BSFadeNode.h:318
namespace ns_BSFadeNode_ForEachGeometry_lambda_6afe6ea4 {
struct SceneObject;

struct SceneDispatch {
    void (*sceneOperations[45])();
    void (*SetHidden)(SceneObject* object, bool hidden);
};

struct SceneObject {
    const SceneDispatch* dispatch;
};

struct Mod {
    void* dispatch;
    void* sourceFile;
    uint32_t flags;
    uint32_t id;
    uint16_t loadState;
    uint8_t type;
};

struct SceneFormLink {
    void* dispatch;
    void* name;
    uint32_t flags;
    uint32_t referenceCount;
    void* parent;
    void* children;
    uint32_t formId;
};

struct FormSelection {
    Mod* const* form;
};

struct SceneEntry {
    void* parent;
    void* nodeName;
    SceneObject* object;
    void* attachment;
};

struct SceneEntryArray {
    SceneEntry* entries;
    uint32_t capacity;
    uint32_t allocationSize;
    uint32_t count;

    SceneEntry* Begin() const {
        return count == 0 ? nullptr : entries;
    }

    SceneEntry* End() const {
        return count == 0 ? nullptr : entries + count;
    }
};

struct BSFadeNode {
    uint8_t sceneState[0x168];
    SceneEntryArray objects;

    void BSFadeNode_ForEachGeometry_lambda_6afe6ea4(const FormSelection& selected);
};

extern FixedString BSConnectPoint_ChildOrigin_TagS;
extern SceneFormLink* NiObjectNET_GetExtraData(SceneObject* object, const FixedString* name);
extern Mod* TESForm_GetFormByNumericID(uint32_t formId);

void BSFadeNode::BSFadeNode_ForEachGeometry_lambda_6afe6ea4(const FormSelection& aFunc) {
    SceneEntry* current = objects.Begin();
    SceneEntry* end = objects.End();
    for (; current != end; ++current) {
        SceneObject* object = current->object;
        if (!object)
            continue;
        const SceneFormLink* link = NiObjectNET_GetExtraData(object, &BSConnectPoint_ChildOrigin_TagS);
        if (!link || !link->formId)
            continue;
        Mod* form = 0;
        Mod* resolved = TESForm_GetFormByNumericID(link->formId);
        if (resolved && resolved->type == 0x90)
            form = resolved;
        if (form == *aFunc.form)
            object->dispatch->SetHidden(object, true);
    }
}
}   // namespace ns_BSFadeNode_ForEachGeometry_lambda_6afe6ea4

// @f4 0x1400404c0  shared/tesforms/character/BGSKeyword.h:474
namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_c646a596 {
extern unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
__int64 BSTScatterTableKernel_SetAt_BGSObjectInstanceExtra(__int64, __int64, int, __int64, __int64, __int64);
void BSTScatterTableBase_Rehash_BGSKeyword_BGSAttachParentArray(__int64);
unsigned int BGSAttachParentArray_GetParentGroupNumber(__int64, __int64);
__int64 BGSKeyword_GetTypedKeywordByIndex(int, int);
void BSCRC32_GenerateCRC_uint64(__int64, __int64, int);
int BSTArrayBase_AddUninitialized(__int64, __int64, int, int);

void BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_c646a596(__int64 self, __int64 aFunc)
{
    __int64 lframe[2];
    unsigned int v1010;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    unsigned int v1016;
    unsigned int v1017;
    __int64 typedKeywordByIndex;
    __int64 v1031;
    __int64 v_lh3;
    __int64 v1032;
    __int64 v1033;
    unsigned int v1034;
    unsigned int v1035;
    __int64 v1036;
    unsigned int addUninitialized;
    __int64 v1050;
    __int64 v1051;
    __int64 v1052;
    __int64 v1053;
    __int64 v1054;
    __int64 v1055;
    unsigned int parentGroupNumber;
    __int64 v1069;
    __int64 v1070;
    __int64 v1071;
    unsigned int v1072;
    __int64 v1073;
    __int64 v1074;
    unsigned int v1088;
    int v_lh2;
    __int64 v1089;
    __int64 v1090;
    __int64 v1091;
    unsigned int v1092;
    __int64 v1093;
    __int64 bGSObjectInstanceExtra;
    __int64 v1107;
    __int64 v1121;
    __int64 v1122;
    __int64 v1123;
    unsigned int v1124;
    __int64 v1125;
    unsigned char bGSObjectInstanceExtra2;
    unsigned char v_lh0;
    __int64 t10;
    v1010 = (unsigned int)((unsigned int)0);
    ;
    ;
    if ((unsigned int)*(int*)((char*)((__int64)(self)) + 8) > (unsigned int)(v1010)) {
        v1013 = (__int64)((__int64)BSTArrayBase_IAllocatorFunctor_vftable);
        v1014 = (__int64)((__int64)BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
        do {
            v1015 = (__int64)(*(__int64*)((char*)(((__int64)((__int64)((__int64)(self)))))));
            v1016 = (unsigned int)((int)2);
            v1017 = (unsigned int)(*(unsigned short*)((char*)(v1015) + (unsigned __int64)(v1010)*2));
            typedKeywordByIndex = (__int64)BGSKeyword_GetTypedKeywordByIndex((int)((int)(v1016)), (int)((int)(v1017)));
            v1031 = (__int64)(typedKeywordByIndex);
            v_lh3 = (__int64)(typedKeywordByIndex);
            if (typedKeywordByIndex != (__int64)0) {
                v1032 = (__int64)(*(__int64*)((char*)(((__int64)((__int64)((__int64)(aFunc)))))));
                v1033 = (__int64)((__int64)&lframe);
                v1034 = (unsigned int)((int)8);
                v1035 = (unsigned int)(((int*)(v1032))[4]);
                v1036 = (__int64)(v1032 + (__int64)24);
                lframe[0] = (__int64)(v1014);
                lframe[1] = (__int64)(v1032);
                addUninitialized = (int)BSTArrayBase_AddUninitialized((__int64)(v1036), (__int64)(v1033), (int)((int)(v1035)), (int)((int)(v1034)));
                lframe[0] = (__int64)(v1013);
                if (addUninitialized != (unsigned int)(-1)) {
                    v1050 = (unsigned int)(addUninitialized);
                    v1051 = (__int64)(((__int64*)(v1032))[1]);
                    t10 = (__int64)(v1050 << (int)3);
                    v1052 = (__int64)(v1051 + t10);
                    if (v1052 != (__int64)0) {
                        *(__int64*)((char*)(v1052)) = (__int64)(v1031);
                    }
                }
                v1053 = (__int64)(*(__int64*)((char*)(((__int64)((__int64)((__int64)(aFunc))))) + 8));
                v1054 = (__int64)(*(__int64*)((char*)(v1053)));
                if (v1054 != (__int64)0) {
                    v1055 = (__int64)(v1031);
                    parentGroupNumber = (int)BGSAttachParentArray_GetParentGroupNumber((__int64)(v1054), (__int64)(v1055));
                    if (parentGroupNumber != (unsigned int)0) {
                        v1069 = (__int64)(*(__int64*)((char*)(((__int64)((__int64)((__int64)(aFunc))))) + 16));
                        v1070 = (__int64)(*(__int64*)((char*)(((__int64)((__int64)((__int64)(aFunc))))) + 8));
                        v1071 = (__int64)((__int64)&v_lh2);
                        v1072 = (unsigned int)((unsigned int)0);
                        v1073 = (__int64)(v1031);
                        v1074 = (__int64)(v1069 + (__int64)8);
                        BSCRC32_GenerateCRC_uint64((__int64)(v1071), (__int64)(v1073), (int)((int)(v1072)));
                        v1088 = (unsigned int)(v_lh2);
                        v1089 = (__int64)(((__int64*)(v1074))[4]);
                        v1090 = (__int64)((__int64)&v_lh0);
                        v1091 = (__int64)((__int64)&v_lh3);
                        v1092 = (unsigned int)(v1088);
                        v1093 = (__int64)(v1074);
                        bGSObjectInstanceExtra = (__int64)BSTScatterTableKernel_SetAt_BGSObjectInstanceExtra((__int64)(v1093), (__int64)(v1089), (int)((int)(v1092)), (__int64)(v1091), (__int64)(v1070), (__int64)(v1090));
                        if ((unsigned char)(bGSObjectInstanceExtra) == (unsigned char)0) {
                            do {
                                v1107 = (__int64)(v1074);
                                BSTScatterTableBase_Rehash_BGSKeyword_BGSAttachParentArray((__int64)(v1107));
                                v1121 = (__int64)(((__int64*)(v1074))[4]);
                                v1122 = (__int64)((__int64)&v_lh0);
                                v1123 = (__int64)((__int64)&v_lh3);
                                v1124 = (unsigned int)(v1088);
                                v1125 = (__int64)(v1074);
                                bGSObjectInstanceExtra2 = (unsigned char)BSTScatterTableKernel_SetAt_BGSObjectInstanceExtra((__int64)(v1125), (__int64)(v1121), (int)((int)(v1124)), (__int64)(v1123), (__int64)(v1070), (__int64)(v1122));
                            } while (bGSObjectInstanceExtra2 == (unsigned char)0);
                        }
                    }
                }
            }
            v1010++;
        } while ((unsigned int)(v1010) < (unsigned int)*(int*)((char*)(((__int64)((__int64)((__int64)(self))))) + 8));
    }
    return;
}
}   // namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_c646a596

// @f4 0x140040650  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_037129bd {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_2ce7cdb6(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_037129bd(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_2ce7cdb6(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_037129bd

// @f4 0x140040670  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_124de6a3 {
// Stores a 64-bit value through the object's setter path.
// src: reasoned name (thin forwarder)

struct Holder;

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_89d22ce3(Holder* holder, uint64_t* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_124de6a3(Holder* holder, uint64_t value)
{
    uint64_t stored = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_89d22ce3(holder, &stored);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_124de6a3

// @f4 0x140040690  shared/extradata/BGSObjectInstanceExtra.h:162
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_2ce7cdb6(void*, void*);

// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_5b40e9bd(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_2aa840da(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_5b40e9bd(owner, &saved);
}

// @f4 0x1400406b0  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_5c8d6db0 {
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_2ce7cdb6(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_5b40e9bd(void*, void*);

// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_01bd8345(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_5c8d6db0(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_01bd8345(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_5c8d6db0

// @f4 0x1400406d0  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_66d0205d {
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_2ce7cdb6(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_5b40e9bd(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_01bd8345(void*, void*);

// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_cf4c8134(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_66d0205d(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_cf4c8134(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_66d0205d

// @f4 0x1400406f0  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_5951aca1 {
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_2ce7cdb6(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_5b40e9bd(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_01bd8345(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_cf4c8134(void*, void*);

// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_94790ec9(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_5951aca1(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_94790ec9(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_5951aca1

// @f4 0x140040710  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_717dee54 {
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_01bd8345(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_2ce7cdb6(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_94790ec9(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_5b40e9bd(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_cf4c8134(void*, void*);

// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_8d96bcf0(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_717dee54(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_8d96bcf0(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_717dee54

// @f4 0x140040730  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_7c7e1792 {
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_01bd8345(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_2ce7cdb6(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_94790ec9(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_5b40e9bd(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_8d96bcf0(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_cf4c8134(void*, void*);

// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_32b5a689(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_7c7e1792(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_32b5a689(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_7c7e1792

// @f4 0x140040750  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_b66542e9 {
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_01bd8345(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_2ce7cdb6(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_94790ec9(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_5b40e9bd(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_8d96bcf0(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_cf4c8134(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_32b5a689(void*, void*);

// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_43a69a45(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_b66542e9(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_43a69a45(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_b66542e9

// @f4 0x140040770  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_c05dacfe {
// BGSObjectInstanceExtra_ForEachMod_lambda_c05dacfe: 24 bytes.
// Read it with `python3 f4check.py --disasm 0x140040770` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_69012f56(void* object, void** valuePtr);

void BGSObjectInstanceExtra_ForEachMod_lambda_c05dacfe(void* object, void* value)
{
    void* local = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_69012f56(object, &local);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_c05dacfe

// @f4 0x140040790  shared/extradata/BGSObjectInstanceExtra.h:162
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_01bd8345(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_2ce7cdb6(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_43a69a45(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_94790ec9(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_5b40e9bd(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_8d96bcf0(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_cf4c8134(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_32b5a689(void*, void*);

// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_16ba4b32(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_c56f24c2(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_16ba4b32(owner, &saved);
}

// @f4 0x1400407b0  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_d88ac1c4 {
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_01bd8345(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_16ba4b32(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_2ce7cdb6(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_43a69a45(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_94790ec9(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_5b40e9bd(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_8d96bcf0(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_cf4c8134(void*, void*);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_32b5a689(void*, void*);

// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_5bf1ea7d(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_d88ac1c4(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_5bf1ea7d(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_d88ac1c4

// @f4 0x1400407d0  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_01bd8345 {
void* TESForm_GetFormByNumericID(uint32_t formId);

// One 8-byte record of the list.
struct TableEntry {
    uint32_t formId;    // 0x00
    uint32_t unk04;     // 0x04
};

struct Accum {
    int* total;         // 0x00
    void* unk08;        // 0x08
    void* unk10;        // 0x10
    uint8_t* unk18;     // 0x18
};

struct FormRecord {
    void* unk00;        // 0x00
    void* unk08;        // 0x08
    uint32_t unk10;     // 0x10
    uint32_t unk14;     // 0x14
    uint16_t unk18;     // 0x18
    uint8_t formType;   // 0x1a
};

struct TableOwner {
    void* unk00;          // 0x00
    void* unk08;          // 0x08
    void* unk10;          // 0x10
    RecordTable* table;   // 0x18
};

int BGSMod_Attachment_Mod_Queue_BSAutoQueuedResourceCollection(FormRecord* record, void* a, void* b, uint32_t c);

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_01bd8345(void* object, void* arFunctor)
{
    TableOwner* owner = (TableOwner*)object;
    Accum** context = (Accum**)arFunctor;
    RecordTable* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry* entries = 0;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    count = 0;

scan:
    for (uint32_t index = 0; index < count; ++index)
    {
        TableEntry* entry = &entries[index];
        FormRecord* record = (FormRecord*)TESForm_GetFormByNumericID(entry->formId);
        if (record != 0 && record->formType == 0x90)
        {
            Accum* acc = *context;
            *acc->total += BGSMod_Attachment_Mod_Queue_BSAutoQueuedResourceCollection(record, acc->unk08, acc->unk10, *acc->unk18);
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_01bd8345

// @f4 0x1400408a0  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_16ba4b32 {
struct TableEntry {
    uint32_t formId;
    uint32_t unk04;
};

struct TESModel {
    virtual void unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk28();
    virtual void unk30();
    virtual uint8_t* GetModel();
};

struct FormRecord {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1b;
    uint32_t unk1c;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    TESModel ext;
};

class BSExtraData;
struct BGSObjectInstanceExtra {
    void* unk00;
    BSExtraData* pNext;
    void* unk10;
    RecordTable* pValues;
};

struct Context {
    void* unk00;
    uint8_t* unk08;
    uint8_t* unk10;
};

void* TESForm_GetFormByNumericID(uint32_t formId);
void BGSMod_Attachment_Mod_Demand3D(FormRecord* record, void* arg, uint8_t first, uint8_t second);

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_16ba4b32(BGSObjectInstanceExtra* object, Context** arFunctor)
{
    RecordTable* table = object->pValues;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry* entries = 0;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry*)(payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    count = 0;

scan:
    for (uint32_t index = 0; index < count; ++index)
    {
        TableEntry* entry = &entries[index];
        FormRecord* record = (FormRecord*)TESForm_GetFormByNumericID(entry->formId);
        if (record != 0 && record->formType == 0x90)
        {
            Context* acc = *arFunctor;
            uint8_t* result = record->ext.GetModel();
            if (result != 0 && *result != 0)
                BGSMod_Attachment_Mod_Demand3D(record, acc->unk00, *acc->unk08, *acc->unk10);
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_16ba4b32

// @f4 0x1400409a0  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_2ce7cdb6 {
void* TESForm_GetFormByNumericID(uint32_t formId);
void* TESForm_GetFormComponent_2(void* record, uint32_t type);
void BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_c646a596(void* dest, void* src);

struct TableEntry {
    uint32_t formId;
    uint32_t unk04;
};

struct FormRecord {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

struct TableOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    RecordTable* table;
};

struct Accum {
    void** slot;
    void* unk08;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_2ce7cdb6(void* object, void* arFunctor)
{
    TableOwner* owner = (TableOwner*)object;
    Accum** context = (Accum**)arFunctor;
    RecordTable* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry* entries = 0;

    if (table->payload != 0)
    {
        uint8_t* trailer = table->payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    entries = 0;
    count = 0;

scan:
    for (uint32_t index = 0; index < count; ++index)
    {
        TableEntry* entry = &entries[index];
        FormRecord* record = (FormRecord*)TESForm_GetFormByNumericID(entry->formId);
        if (record != 0 && record->formType == 0x90)
        {
            Accum* acc = *context;
            void* found = TESForm_GetFormComponent_2(record, 0x41505041);
            if (found != 0)
            {
                *acc->slot = found;
                BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_c646a596((uint8_t*)found + 8, acc->unk08);
                *acc->slot = 0;
            }
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_2ce7cdb6

// @f4 0x140040aa0  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_400aa30d {
// addr: 0x140040aa0
// src: public symbol name, PC_PDB_2019 0x140040aa0

class TESForm;
TESForm* TESForm_GetFormByNumericID(unsigned int aiSearchID);

class TESForm
{
public:

    char unk00[0x10];
    unsigned int formFlags;                 // 0x10
    char unk14[0x06];
    unsigned char formType;                 // 0x1a
};

struct ModIndexEntry
{
    unsigned int formID;                    // 0x00
    unsigned int unk04;                     // 0x04
};

template <int N, class Allocator>
class BSTDataBuffer
{
public:
    unsigned int GetEntries(unsigned int auiType, ModIndexEntry** appEntries) const
    {
        if (data)
        {
            char* pEnd = reinterpret_cast<char*>(data) + capacity;
            if (pEnd)
            {
                unsigned int offset = 0;
                for (unsigned int i = 0; i < N; ++i)
                {
                    unsigned char type = pEnd[3];
                    if (type == auiType)
                    {
                        *appEntries = reinterpret_cast<ModIndexEntry*>(reinterpret_cast<char*>(data) + offset);
                        return (*reinterpret_cast<unsigned int*>(pEnd) >> 3) & 0x1fffff;
                    }
                    if (type == 0xff)
                        break;
                    offset += *reinterpret_cast<unsigned int*>(pEnd) & 0xffffff;
                    pEnd += 4;
                }
            }
        }
        return 0;
    }

    void* data;                             // 0x00
    unsigned int capacity;                  // 0x08
    unsigned int unk0c;                     // 0x0c
};


struct ModIndexFunctor
{
    const bool* pFilter;                    // 0x00
    unsigned int* pCounter;                 // 0x08

    void operator()(TESForm* apForm, const ModIndexEntry& arEntry) const
    {
        if (*pFilter && ((unsigned char)(apForm->formFlags >> 7) & 1) != 0)
            return;
        ++*pCounter;
    }
};

class BGSObjectInstanceExtra : public BSExtraData
{
public:
    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;  // 0x18
    unsigned short usItemIndex;                                  // 0x20

    void BGSObjectInstanceExtra_ForEachModIndexData_lambda_400aa30d(ModIndexFunctor const& arFunctor) const;
};

void BGSObjectInstanceExtra::BGSObjectInstanceExtra_ForEachModIndexData_lambda_400aa30d(ModIndexFunctor const& arFunctor) const
{
    if (!pValues)
        return;

    ModIndexEntry* pEntries = 0;
    unsigned int uimodcount = pValues->GetEntries(0, &pEntries);

    for (unsigned int i = 0; i < uimodcount; ++i)
    {
        TESForm* pForm = TESForm_GetFormByNumericID(pEntries[i].formID);
        if (pForm && pForm->formType == 0x90)
            arFunctor(pForm, pEntries[i]);
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_400aa30d

// @f4 0x140040b60  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_43a69a45 {
class TESForm {
public:
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    uint8_t unk00[0x1a];
    uint8_t formType;       // 0x1a
};

struct ModFlagData {
    bool bEnabled;
};

class TESModel {
public:
    virtual ~TESModel();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual const ModFlagData* GetFlagData() const;
};

class BGSModAttachmentMod : public TESForm {
public:
    uint8_t unk1B[0x2d];
    TESModel Data;  // 0x48
};

struct ModIndexRecord {
    uint32_t uiFormID;      // 0x00
    uint8_t ucAttachIndex;  // 0x04
    uint8_t ucRank;         // 0x05
    uint16_t usFlags;       // 0x06
};

// A section header: 24-bit size, 8-bit type.
struct SectionHeader {
    uint32_t uiValue;

    uint8_t GetType() const { return reinterpret_cast<const uint8_t*>(this)[3]; }
    uint32_t GetSize() const { return uiValue & 0xffffff; }
    uint32_t GetRecordCount() const { return (uiValue >> 3) & 0x1fffff; }
};

struct ModIndexRange {
    ModIndexRange(ModIndexRecord* apRecords, uint32_t auiCount) : pRecords(apRecords), uiCount(auiCount) {}

    ModIndexRecord* pRecords;
    uint32_t uiCount;
};

static const uint32_t kSectionCount = 1;

struct BSTDataBuffer {
    uint8_t* pData;             // 0x00
    uint32_t uiHeaderOffset;    // 0x08

    ModIndexRange GetModIndexData() const
    {
        const uint8_t* base = pData;
        if (base) {
            const SectionHeader* header = reinterpret_cast<const SectionHeader*>(base + uiHeaderOffset);
            if (header) {
                uint32_t offset = 0;
                for (uint32_t i = 0; i < kSectionCount; ++i) {
                    uint8_t type = header->GetType();
                    if (type == 0)
                        return ModIndexRange(reinterpret_cast<ModIndexRecord*>(pData + offset), header->GetRecordCount());
                    if (type == 0xff)
                        break;
                    offset += header->GetSize();
                    ++header;
                }
            }
        }
        return ModIndexRange(0, 0);
    }
};

// Closure of the counting lambda: counts enabled mods.
struct CountEnabledModsFunctor {
    uint32_t** ppCount;

    void operator()(const ModIndexRecord& arRecord) const
    {
        TESForm* form = TESForm::GetFormByNumericID(arRecord.uiFormID);
        if (form && form->formType == 0x90) {
            uint32_t*& count = *ppCount;
            const ModFlagData* data = static_cast<BGSModAttachmentMod*>(form)->Data.GetFlagData();
            if (data && data->bEnabled)
                ++*count;
        }
    }
};

class BGSObjectInstanceExtra {
public:
    void BGSObjectInstanceExtra_ForEachModIndexData_lambda_43a69a45(const CountEnabledModsFunctor& arFunctor) const;

    uint8_t unk00[0x18];
    const BSTDataBuffer* pValues;   // 0x18
    uint16_t usItemIndex;           // 0x20
};

void BGSObjectInstanceExtra::BGSObjectInstanceExtra_ForEachModIndexData_lambda_43a69a45(const CountEnabledModsFunctor& arFunctor) const
{
    if (pValues) {
        ModIndexRange range = pValues->GetModIndexData();
        ModIndexRecord* record = range.pRecords;
        for (uint32_t i = 0; i < range.uiCount; ++i) {
            arFunctor(*record);
            ++record;
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_43a69a45

// @f4 0x140040c30  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_94790ec9 {
class TESFileArray;

template<int V0, class T1>
class BSTDataBuffer
{
public:
    uint8_t* pBuffer;
    uint32_t uiSize;
};



class BGSObjectInstanceExtra : public BSExtraData
{
public:
    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;
    unsigned short usItemIndex;
};



class TESForm : public BaseFormComponent
{
public:
    static TESForm* GetFormByNumericID(unsigned int aiSearchID);
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1
    };
}

struct DataBufferHeader
{
    uint32_t uiSize : 24;
    uint32_t cType : 8;
};

struct ModIndexData
{
    uint32_t iModFormID;
    uint8_t cIndex;
    uint8_t cRank;
    uint8_t bDisabled;
    uint8_t pad_0007;
};

struct ModMatchFunctor
{
    bool* pbFound;
    const TESForm* pMod;
    const uint32_t* puiIndex;
    const uint8_t* pcRank;
};

struct ModFilterContext
{
    const bool* pbSkipDeleted;
    const ModMatchFunctor* pMatchFunctor;
};

struct ModIndexFunctor
{
    const ModFilterContext* pContext;
};

// src: PC_PDB_2019 0x140040c30
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_94790ec9(const BGSObjectInstanceExtra* self, const ModIndexFunctor& arFunctor)
{
    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues = self->pValues;
    if (!pValues)
        return;

    uint8_t* pBuffer = pValues->pBuffer;
    ModIndexData* pItems;
    uint32_t uiCount;
    bool bFound = false;
    if (pBuffer) {
        DataBufferHeader* pHeader = static_cast<DataBufferHeader*>(static_cast<void*>(pBuffer + pValues->uiSize));
        if (pHeader) {
            uint32_t uiOffset = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (pHeader->cType == 0) {
                    pItems = static_cast<ModIndexData*>(static_cast<void*>(pBuffer + uiOffset));
                    uiCount = pHeader->uiSize >> 3;
                    bFound = true;
                    break;
                }
                if (pHeader->cType == 0xff)
                    break;
                uiOffset += pHeader->uiSize;
                pHeader++;
            }
        }
    }
    if (!bFound) {
        pItems = 0;
        uiCount = 0;
    }

    for (uint32_t uiIndex = 0; uiIndex < uiCount; uiIndex++) {
        ModIndexData* pItem = &pItems[uiIndex];
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        TESForm* pForm = TESForm::GetFormByNumericID(pItem->iModFormID);
        if (pForm && pForm->cFormType == 0x90) {
            const ModFilterContext* pContext = arFunctor.pContext;
            if (!pItem->bDisabled && (!*pContext->pbSkipDeleted || !(static_cast<bool>((pForm->iFormFlags >> 7) & 1)))) {
                const ModMatchFunctor* pMatch = pContext->pMatchFunctor;
                *pMatch->pbFound = (pMatch->pMod == pForm && *pMatch->puiIndex == static_cast<uint32_t>(pItem->cIndex) && *pMatch->pcRank == pItem->cRank);
                eResult = (*pMatch->pbFound) ? BSContainer::kAbort : BSContainer::kContinue;
            }
        }
        if (eResult == BSContainer::kAbort)
            break;
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_94790ec9

// @f4 0x140040d50  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_5b40e9bd {
// src: reasoned
struct ChunkHeader {
    uint32_t byteSize : 24;
    uint32_t id : 8;
};

// src: reasoned
struct ChunkStorage {
    uint8_t* buffer;
    uint32_t headerOffset;
};

// src: reasoned
struct FormRefEntry {
    uint32_t formID;
    uint32_t data;
};

// src: reasoned
struct BGSObjectInstanceExtra {
    void* vftable;
    uint64_t pNext;
    uint64_t unk10;
    ChunkStorage* pValues;
};

// src: reasoned
struct SearchForm {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
};

// src: reasoned
struct MatchContext {
    bool* matched;
    SearchForm* targetForm;
};

// src: reasoned
extern "C" SearchForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: reasoned
static void FindChunk(ChunkStorage* storage,
                      uint32_t chunkId,
                      FormRefEntry** outEntries,
                      uint32_t* outCount) {
    uint8_t* base = storage->buffer;
    if (base) {
        ChunkHeader* header = reinterpret_cast<ChunkHeader*>(base + storage->headerOffset);
        if (header) {
            uint32_t byteOffset = 0;
            for (uint32_t i = 0; i < 1; ++i) {
                uint8_t id = header->id;
                if (id == chunkId) {
                    *outEntries = reinterpret_cast<FormRefEntry*>(base + byteOffset);
                    *outCount = header->byteSize / sizeof(FormRefEntry);
                    return;
                }
                if (id == 0xFF) {
                    break;
                }
                byteOffset += header->byteSize;
                ++header;
            }
        }
    }
    *outEntries = 0;
    *outCount = 0;
}

// src: reasoned
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_5b40e9bd(BGSObjectInstanceExtra* owner, MatchContext** arFunctor) {
    ChunkStorage* storage = owner->pValues;
    if (!storage) {
        return;
    }

    FormRefEntry* entries;
    uint32_t count;
    FindChunk(storage, 0, &entries, &count);

    for (uint32_t i = 0; i < count; ++i) {
        uint32_t keep = 1;
        SearchForm* form = TESForm_GetFormByNumericID(entries[i].formID);
        if (form && form->formType == 0x90) {
            MatchContext* ctx = *arFunctor;
            *ctx->matched = (form->formID == ctx->targetForm->formID);
            keep = (*ctx->matched == false);
        }
        if (!keep) {
            break;
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_5b40e9bd

// @f4 0x140040e30  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_5bf1ea7d {
void* TESForm_GetFormByNumericID(uint32_t formId);

// One 8-byte record of the list.
struct TableEntry {
    uint32_t formId;    // 0x00
    uint32_t unk04;     // 0x04
};

struct FormRecord {
    void* unk00;        // 0x00
    void* unk08;        // 0x08
    uint32_t unk10;     // 0x10
    uint32_t unk14;     // 0x14
    uint16_t unk18;     // 0x18
    uint8_t formType;   // 0x1a
};

struct TableOwner {
    void* unk00;          // 0x00
    void* unk08;          // 0x08
    void* unk10;          // 0x10
    RecordTable* table;   // 0x18
};

int BGSObjectInstanceExtra_lambda_d88ac1c4_operator_call(void* context, FormRecord* record, TableEntry* entry);

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_5bf1ea7d(void* object, void* arFunctor)
{
    TableOwner* owner = (TableOwner*)object;
    void** context = (void**)arFunctor;
    RecordTable* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry* entries = 0;
    uint32_t index;

    if (table->payload != 0)
    {
        uint8_t* trailer = table->payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    entries = 0;
    count = 0;

scan:
    for (index = 0; index < count; ++index)
    {
        TableEntry* entry = &entries[index];
        FormRecord* record = (FormRecord*)TESForm_GetFormByNumericID(entry->formId);
        if (record != 0 && record->formType == 0x90)
        {
            if (BGSObjectInstanceExtra_lambda_d88ac1c4_operator_call(*context, record, entry) == 0)
                break;
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_5bf1ea7d

// @f4 0x140040f00  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_69012f56 {
void* TESForm_GetFormByNumericID(uint32_t formId);

// One 8-byte record of the list.
struct TableEntry {
    uint32_t formId;    // 0x00
    uint32_t unk04;     // 0x04
};

struct FormRecord {
    void* unk00;        // 0x00
    void* unk08;        // 0x08
    uint32_t unk10;     // 0x10
    uint32_t unk14;     // 0x14
    uint16_t unk18;     // 0x18
    uint8_t formType;   // 0x1a
};

struct TableOwner {
    void* unk00;          // 0x00
    void* unk08;          // 0x08
    void* unk10;          // 0x10
    RecordTable* table;   // 0x18
};

int BGSObjectInstanceExtra_lambda_c05dacfe_operator_call(void* context, FormRecord* record, TableEntry* entry);

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_69012f56(void* object, void* arFunctor)
{
    TableOwner* owner = (TableOwner*)object;
    void** context = (void**)arFunctor;
    RecordTable* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry* entries = 0;
    uint32_t index;

    if (table->payload != 0)
    {
        uint8_t* trailer = table->payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    entries = 0;
    count = 0;

scan:
    for (index = 0; index < count; ++index)
    {
        TableEntry* entry = &entries[index];
        FormRecord* record = (FormRecord*)TESForm_GetFormByNumericID(entry->formId);
        if (record != 0 && record->formType == 0x90)
        {
            if (BGSObjectInstanceExtra_lambda_c05dacfe_operator_call(*context, record, entry) == 0)
                break;
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_69012f56

// @f4 0x140040fd0  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_77bb5691 {
struct Blob {
    uint8_t* data;
    uint32_t offset;
};

struct BGSObjectInstanceExtra {
    uint8_t pad0[0x18];
    Blob* pValues;
    void ForEachModIndexData(void* context);
};

extern "C" int BGSObjectInstanceExtra_lambda_77bb5691_operator_call(void* a, void* b);

void BGSObjectInstanceExtra::ForEachModIndexData(void* arFunctor)
{
    Blob* b = pValues;
    if (b) {
        uint8_t* base = b->data;
        uint32_t count;
        uint8_t* items;
        if (base) {
            uint8_t* p = base + b->offset;
            if (p) {
                uint32_t acc = 0;
                uint32_t n = 0;
                do {
                    uint8_t t = p[3];
                    if (t == 0) {
                        items = base + acc;
                        count = (*(uint32_t*)p >> 3) & 0x1fffff;
                        goto run;
                    }
                    if (t == 0xff)
                        break;
                    acc += *(uint32_t*)p & 0xffffff;
                    n++;
                    p += 4;
                } while (n < 1);
            }
        }
        items = 0;
        count = 0;
    run:
        for (uint32_t i = 0; i < count; i++) {
            if (!BGSObjectInstanceExtra_lambda_77bb5691_operator_call(arFunctor, items + (uint64_t)i * 8))
                break;
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_77bb5691

// @f4 0x140041080  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_89d22ce3 {
void* TESForm_GetFormByNumericID(uint32_t formId);

// One 8-byte record of the list.
struct TableEntry {
    uint32_t formId;    // 0x00
    uint32_t unk04;     // 0x04
};

struct Accum {
    int* total;         // 0x00
    void* unk08;        // 0x08
    void* unk10;        // 0x10
    uint8_t* unk18;     // 0x18
};

struct FormRecord {
    void* unk00;        // 0x00
    void* unk08;        // 0x08
    uint32_t unk10;     // 0x10
    uint32_t unk14;     // 0x14
    uint16_t unk18;     // 0x18
    uint8_t formType;   // 0x1a
};

struct TableOwner {
    void* unk00;          // 0x00
    void* unk08;          // 0x08
    void* unk10;          // 0x10
    RecordTable* table;   // 0x18
};

int BGSMod_Attachment_Mod_Queue_BGSMod_Object(FormRecord* record, void* a, void* b, uint32_t c);

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_89d22ce3(void* object, void* arFunctor)
{
    TableOwner* owner = (TableOwner*)object;
    Accum** context = (Accum**)arFunctor;
    RecordTable* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry* entries = 0;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    count = 0;

scan:
    for (uint32_t index = 0; index < count; ++index)
    {
        TableEntry* entry = &entries[index];
        FormRecord* record = (FormRecord*)TESForm_GetFormByNumericID(entry->formId);
        if (record != 0 && record->formType == 0x90)
        {
            Accum* acc = *context;
            *acc->total += BGSMod_Attachment_Mod_Queue_BGSMod_Object(record, acc->unk08, acc->unk10, *acc->unk18);
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_89d22ce3

// @f4 0x140041150  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_8d96bcf0 {
extern "C" {
const uint8_t* TESForm_GetFormByNumericID(uint32_t formID);
int BGSObjectInstanceExtra_lambda_7c7e1792_operator_call(void* visitor, const uint8_t* form, const uint8_t* entry);
}

// src: supplied disassembly
void VisitPackedFormEntries(const uint8_t* self, void** arFunctor)
{
    const uint8_t* table = *reinterpret_cast<const uint8_t* const*>(self + 0x18);
    if (!table)
        return;

    const uint8_t* base = *reinterpret_cast<const uint8_t* const*>(table);
    const uint8_t* entry;
    uint32_t count;

    if (base) {
        uintptr_t address = reinterpret_cast<uintptr_t>(base)
            + *reinterpret_cast<const uint32_t*>(table + 8);
        if (address) {
            const uint8_t* record = reinterpret_cast<const uint8_t*>(address);
            uint32_t offset = 0;
            uint32_t depth = 0;

            do {
                uint8_t tag = record[3];
                if (tag == 0) {
                    uint32_t descriptor = *reinterpret_cast<const uint32_t*>(record);
                    entry = base + offset;
                    count = (descriptor >> 3) & 0x1fffff;
                    goto visit;
                }
                if (tag == 0xff)
                    break;

                uint32_t displacement = *reinterpret_cast<const uint32_t*>(record);
                ++depth;
                record += 4;
                offset += displacement & 0xffffff;
            } while (depth < 1);
        }
    }

    entry = 0;
    count = 0;

visit:
    for (uint32_t index = 0; index < count; ++index, entry += 8) {
        const uint8_t* form = TESForm_GetFormByNumericID(*reinterpret_cast<const uint32_t*>(entry));
        if (form && form[0x1a] == 0x90 && !BGSObjectInstanceExtra_lambda_7c7e1792_operator_call(*arFunctor, form, entry))
            break;
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_8d96bcf0

// @f4 0x140041220  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_8f9dde89 {
// One packed record: a key and a flag byte.
struct KeyedEntry {
    uint32_t key;
    uint16_t unk04;
    uint8_t flag;
    uint8_t unk07;
};

// Header in front of each section of a packed block: byte size and section type (0xFF ends the list).
struct SectionHeader {
    uint32_t size : 24;
    uint32_t type : 8;
};

// The entries of one section.
struct EntryRange {
    EntryRange(KeyedEntry* entries, uint32_t entryCount) : data(entries), count(entryCount) {}

    KeyedEntry* data;
    uint32_t count;
};

// A packed block of sections.
struct SectionBlock {
    static const uint32_t kSectionCount = 1;

    uint8_t* data;
    uint32_t offset;

    EntryRange GetEntries() const
    {
        if (data) {
            const SectionHeader* header = reinterpret_cast<const SectionHeader*>(data + offset);
            if (header) {
                uint32_t position = 0;
                for (uint32_t i = 0; i < kSectionCount; ++i) {
                    if (header->type == 0)
                        return EntryRange(reinterpret_cast<KeyedEntry*>(data + position), header->size / sizeof(KeyedEntry));
                    if (header->type == 0xFF)
                        break;
                    position += header->size;
                    ++header;
                }
            }
        }
        return EntryRange(0, 0);
    }
};

// The key to look for and the flag to give it.
struct FlagUpdate {
    const uint32_t* key;
    const uint8_t* flag;

    bool operator()(KeyedEntry& entry) const
    {
        if (entry.key == *key) {
            entry.flag = *flag;
            return true;
        }
        return false;
    }
};

class BSExtraData;
struct BGSObjectInstanceExtra {
    void* unk00;
    BSExtraData* pNext;
    void* unk10;
    SectionBlock* block;

    void BGSObjectInstanceExtra_ForEachModIndexData_lambda_8f9dde89(const FlagUpdate& update);
};

// Visits the block's entries until the update finds the entry whose key matches and sets its flag byte.
void BGSObjectInstanceExtra::BGSObjectInstanceExtra_ForEachModIndexData_lambda_8f9dde89(const FlagUpdate& arFunctor)
{
    if (block) {
        EntryRange range = block->GetEntries();
        KeyedEntry* entry = range.data;
        for (uint32_t i = 0; i < range.count; ++i) {
            if (arFunctor(*entry))
                break;
            ++entry;
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_8f9dde89

// @f4 0x1400412b0  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_cf4c8134 {
struct TableEntry {
    uint32_t formId;
    uint8_t unk04;
};

struct FormRecord {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

struct Context {
    int* total;
    void* unk08;
};

struct TableOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    RecordTable* table;
};

extern "C" char str_u[];
void* TESForm_GetFormByNumericID(uint32_t);
extern "C" int BGSMod_Attachment_Mod_Attach3D_LoadData(FormRecord* record, void* value, void* text);

int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_cf4c8134(void* object, void* arFunctor)
{
    TableOwner* owner = (TableOwner*)object;
    Context** context = (Context**)arFunctor;
    RecordTable* table = owner->table;
    if (table == 0)
        return;

    TableEntry* entries = 0;
    uint32_t count = 0;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry*)(payload + offset);
                    count &= 0x1fffff;
                    goto processEntries;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    entries = 0;
    count = 0;

processEntries:
    for (uint32_t index = 0; index < count; ++index)
    {
        TableEntry* entry = &entries[index];
        FormRecord* record = (FormRecord*)TESForm_GetFormByNumericID(entry->formId);
        if (record == 0 || record->formType != 0x90)
            continue;

        Context* state = *context;
        uint8_t textIndex = entry->unk04;
        void* text = 0;
        void* value = state->unk08;
        if (textIndex != 0)
        {
            char buffer[8];
            FormatTextBuffer(buffer, 8, str_u, textIndex);
            text = buffer;
        }
        int result = BGSMod_Attachment_Mod_Attach3D_LoadData(record, value, text);
        *state->total += result;
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_cf4c8134

// @f4 0x1400413d0  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_32b5a689 {
class TESFileArray;
struct TESForm
{
	void* unk00;        // 00
	TESFileArray* SourceFiles_pArray;        // 08
	uint32_t m_flags;   // 10
	uint32_t m_formID;  // 14
	uint16_t sInGameFormFlags;     // 18
	uint8_t m_formType; // 1A

	bool IsFlagged() const { return (m_flags >> 7) & 1; }
};

TESForm* TESForm_GetFormByNumericID(uint32_t a_formID);

struct EntryTarget;
int BGSObjectInstanceExtra_lambda_fec9d5bb_operator_call(EntryTarget* a_target, TESForm* a_form, uint16_t a_level, uint8_t a_count);

// One entry of the chunk: a form ID and three bytes.
struct ChunkEntry
{
	uint32_t m_formID;   // 0
	uint8_t m_level;     // 4
	uint8_t m_count;     // 5
	uint8_t m_disabled;  // 6
	uint8_t m_pad7;      // 7
};

// A packed block of chunks: the chunk data first, then one 32-bit header per chunk (low 24 bits the chunk's size,
// bits 3-23 its entry count, the top byte its type; type 0xFF ends the list).
struct ChunkBlock
{
	// The chunk of type 0 and its entry count, or none.
	uint32_t GetEntries(ChunkEntry*& a_entries) const
	{
		if (m_base) {
			const uint32_t* header = reinterpret_cast<const uint32_t*>(m_base + m_headerOffset);
			if (header) {
				uint32_t offset = 0;
				for (uint32_t i = 0; i < 1; ++i, ++header) {
					uint8_t type = reinterpret_cast<const uint8_t*>(header)[3];
					if (type == 0) {
						a_entries = reinterpret_cast<ChunkEntry*>(m_base + offset);
						return (*header >> 3) & 0x1FFFFF;
					}
					if (type == 0xFF) {
						break;
					}
					offset += *header & 0xFFFFFF;
				}
			}
		}
		a_entries = 0;
		return 0;
	}

	char* m_base;             // 00
	uint32_t m_headerOffset;  // 08
};

struct EntryVisitorState
{
	bool* m_skipFlagged;    // 00
	EntryTarget* m_target;  // 08
};

struct EntryVisitor
{
	EntryVisitorState* m_state;  // 00
};

class BSExtraData;
struct BGSObjectInstanceExtra
{
	void BGSObjectInstanceExtra_ForEachModIndexData_lambda_32b5a689(EntryVisitor& a_visitor);

	void* unk00;           // 00
	BSExtraData* pNext;           // 08
	void* unk10;           // 10
	ChunkBlock* pValues;  // 18
};

void BGSObjectInstanceExtra::BGSObjectInstanceExtra_ForEachModIndexData_lambda_32b5a689(EntryVisitor& arFunctor)
{
	ChunkBlock* block = pValues;
	if (!block) {
		return;
	}

	ChunkEntry* entries;
	uint32_t count = block->GetEntries(entries);

	for (uint32_t i = 0; i < count; ++i) {
		ChunkEntry& entry = entries[i];
		TESForm* form = TESForm_GetFormByNumericID(entry.m_formID);
		if (form && form->m_formType == 0x90) {
			EntryVisitorState* state = arFunctor.m_state;
			if (!entry.m_disabled && (!*state->m_skipFlagged || !form->IsFlagged())) {
				if (!BGSObjectInstanceExtra_lambda_fec9d5bb_operator_call(state->m_target, form, entry.m_level, entry.m_count)) {
					return;
				}
			}
		}
	}
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_32b5a689

// @f4 0x140041590  shared/tesforms/objects/BGSMod_Object.h:158
namespace ns_BGSMod_Attachment_LoadDataT_100_ForEachStackEntry_lambda_cc48fccd {
extern "C" void BGSModelMaterialSwap_SwapMaterials_BGSMaterialSwap(void* entry, void* arg2, void* arg3, void* context, void* arg5);

void FUN_00000000(void* self, void*** arFunctor)
{
    unsigned char* object = static_cast<unsigned char*>(self);
    uint32_t* count = reinterpret_cast<uint32_t*>(object + 0x340);
    void** entries = reinterpret_cast<void**>(object + 8);
    uint32_t index = *count;

    if (index != 0) {
        --index;
        while (index != 0) {
            --index;
            BGSModelMaterialSwap_SwapMaterials_BGSMaterialSwap(entries[index], 0, 0, **arFunctor, 0);
        }

        for (index = 0; index < *count; ++index) {
            BGSModelMaterialSwap_SwapMaterials_BGSMaterialSwap(entries[index], 0, 0, **arFunctor, 0);
        }
    }
}
}   // namespace ns_BGSMod_Attachment_LoadDataT_100_ForEachStackEntry_lambda_cc48fccd

// @f4 0x140041630  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSObjectInstanceExtra {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool BSTScatterTableKernel_GetAt_BGSObjectInstanceExtra(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, void** aKey, void** aValue)
{
    HashEntry* found = 0;
    if (apTable != 0) {
        HashEntry* entry = &apTable[(table->bucketCount - 1) & auiHashValue];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *aKey;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *aValue = found->value;
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSObjectInstanceExtra

// @f4 0x1400417d0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSKeyword_BGSAttachParentArray {
// Clears a hash map's buckets: runs the entry callback on every chained entry,
// then frees the bucket block when asked to.
// src: reasoned name (hash map clear)

struct MapEntry {
    void* key;       // 0x00
    void* value;     // 0x08
    MapEntry* next;  // 0x10
};

struct HashMap {
    uint32_t unk00;     // 0x00
    uint32_t count;     // 0x04
    uint32_t unk08;     // 0x08
    uint32_t unk0c;     // 0x0c
    uint32_t unk10;     // 0x10
    uint32_t unk14;     // 0x14
    void* allocator;    // 0x18
    MapEntry* buckets;  // 0x20
};

typedef void (*EntryCallback)(MapEntry* entry, void** value);

void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_KillTable_BGSKeyword_BGSAttachParentArray(HashMap* map, EntryCallback aFunctor, bool abFreeMemory)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    aFunctor(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSKeyword_BGSAttachParentArray

// @f4 0x140041870  bscore/bstarrayalg.h:409
namespace ns_RemoveFirstEqual_BGSObjectInstanceExtra {
// Ordered erase: finds the first element equal to the value, then shifts the
// rest down by one and shrinks the array.
// src: reasoned name (ordered erase by value)

struct PointerList {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

bool RemoveFirstEqual_BGSObjectInstanceExtra(PointerList* arArray, void** arValue)
{
    uint32_t count = arArray->base.size;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue)
            index = i;
    }

    if (index != ~0u) {
        if (arArray->base.size == 1) {
            if (arArray->allocator.data != 0)
                arArray->base.size = 0;
        } else {
            arArray->base.MoveItems(arArray->allocator.data, index, index + 1,
                                 arArray->base.size - index - 1, sizeof(void*));
            --arArray->base.size;
        }
    }

    return index != ~0u;
}
}   // namespace ns_RemoveFirstEqual_BGSObjectInstanceExtra

// @f4 0x140041920  bscore/bstarrayalg.h:417
namespace ns_RemoveFirstEqual_BGSKeyword_BSScrapArrayAllocator_BGSKeyword_BGSObjectInstanceExtra {
// Ordered erase: finds the first element equal to the value, then shifts the
// rest down by one and shrinks the array.
// src: reasoned name (ordered erase by value)

struct PointerList {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

bool RemoveFirstEqual_BGSKeyword_BSScrapArrayAllocator_BGSKeyword_BGSObjectInstanceExtra(PointerList* arArray, void** arValue)
{
    uint32_t count = arArray->base.size;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue)
            index = i;
    }

    if (index != ~0u) {
        if (arArray->base.size == 1) {
            if (arArray->allocator.data != 0)
                arArray->base.size = 0;
        } else {
            arArray->base.MoveItems(arArray->allocator.data, index, index + 1,
                                 arArray->base.size - index - 1, sizeof(void*));
            --arArray->base.size;
        }
    }

    return index != ~0u;
}
}   // namespace ns_RemoveFirstEqual_BGSKeyword_BSScrapArrayAllocator_BGSKeyword_BGSObjectInstanceExtra

// @f4 0x1400419d0  game/savegame/buffers/BGSSaveGameBuffer.h:147
namespace ns_BGSSaveGameBuffer_SaveSimpleData_unsigned_char {
void BGSSaveGameBuffer_ExpandBuffer(void*, uint32_t);

struct BGSSaveGameBuffer {
    char pad[8];
    char* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
    void SaveSimpleData(uint8_t v);
};

void BGSSaveGameBuffer::SaveSimpleData(uint8_t aData)
{
    uint32_t pos = iBufferPosition;
    uint32_t n = pos + 1;
    if (n > iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(this, n);
    uint32_t p = iBufferPosition;
    char* data = Buffer;
    *(uint8_t*)(p + data) = aData;
    iBufferPosition = n;
}
}   // namespace ns_BGSSaveGameBuffer_SaveSimpleData_unsigned_char

// @f4 0x140041a20  game/savegame/buffers/BGSSaveGameBuffer.h:147
namespace ns_BGSSaveGameBuffer_SaveSimpleData_unsigned_short {
struct BGSSaveGameBuffer
{
    void* allocator;
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
    void SaveSimpleData(uint16_t value);
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, uint32_t capacity);

void BGSSaveGameBuffer::SaveSimpleData(uint16_t aData)
{
    const uint32_t newLength = iBufferPosition + sizeof(aData);
    if (newLength > iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(this, newLength);
    memcpy(Buffer + iBufferPosition, &aData, sizeof(aData));
    iBufferPosition = newLength;
}
}   // namespace ns_BGSSaveGameBuffer_SaveSimpleData_unsigned_short

// @f4 0x140041a70  game/savegame/buffers/BGSSaveGameBuffer.h:147
namespace ns_BGSSaveGameBuffer_SaveSimpleData_unsigned_int {
// A growable byte buffer: makes room for one more 32-bit word and stores it.
// src: reasoned name (byte buffer writer)

struct BGSSaveGameBuffer {
    void* vtable;        // 0x00
    char* Buffer;          // 0x08
    uint32_t iBufferSize;       // 0x10
    uint32_t iBufferPosition;   // 0x14
    void SaveSimpleData(uint32_t value);
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, uint32_t newSize);

void BGSSaveGameBuffer::SaveSimpleData(uint32_t aData)
{
    uint32_t newPosition = iBufferPosition + 4;
    if (newPosition > iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(this, newPosition);
    *reinterpret_cast<uint32_t*>(Buffer + iBufferPosition) = aData;
    iBufferPosition = newPosition;
}
}   // namespace ns_BGSSaveGameBuffer_SaveSimpleData_unsigned_int

// @f4 0x140041ac0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSObjectInstanceExtra {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSKeyword_BGSAttachParentArray(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BGSObjectInstanceExtra(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSObjectInstanceExtra(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSKeyword_BGSAttachParentArray(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSObjectInstanceExtra

// @f4 0x140041c30  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSObjectInstanceExtra {
struct Key;
struct Value;

struct HashTable
{
    uint32_t allocatorFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* chainEnd;
    void* allocator;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const Key* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSObjectInstanceExtra(HashTable* table, HashEntry* entries, uint32_t hash,
                   const Key* const& key, Value* const& value, HashEntry** inserted);
void BSTScatterTableBase_Rehash_BGSKeyword_BGSAttachParentArray(HashTable* table);

inline uint32_t HashKey(const Key* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

bool BSTScatterTableBase_SetAtImpl_BGSObjectInstanceExtra(HashTable* table, const Key* const& aKey, Value* const& aValue, HashEntry** arPreviousValue)
{
    const uint32_t hash = HashKey(aKey);
    bool success = BSTScatterTableKernel_SetAt_BGSObjectInstanceExtra(table, table->entries, hash, aKey, aValue, arPreviousValue);
    while (!success)
    {
        BSTScatterTableBase_Rehash_BGSKeyword_BGSAttachParentArray(table);
        success = BSTScatterTableKernel_SetAt_BGSObjectInstanceExtra(table, table->entries, hash, aKey, aValue, arPreviousValue);
    }
    return success;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSObjectInstanceExtra

// @f4 0x140041d40  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BGSKeyword_ctor_BGSObjectInstanceExtra {
void* BSTArrayBase_ctor(BSTArrayBase* base);

// A collection: two pointer members, a counter, and an element array whose
// count lives in its BSTArrayBase.
struct Holder
{
    void* data;         // 0x00
    void** items;       // 0x08
    uint32_t count;     // 0x10
    uint32_t unk14;     // 0x14
    BSTArrayBase base;  // 0x18
};

Holder* BSScrapArray_BGSKeyword_ctor_BGSObjectInstanceExtra(Holder* self)
{
    self->data = 0;
    self->items = 0;
    self->count = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSScrapArray_BGSKeyword_ctor_BGSObjectInstanceExtra

// @f4 0x140041d70  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BGSKeyword_ctor_BGSObjectInstanceExtra_2 {
void* BSTArrayBase_ctor(BSTArrayBase* base);

// An object owning a dynamic array: a pointer, the array's allocator block and
// its element count.
struct ListOwner
{
    void* unk00;                       // 0x00
    BSTArrayHeapAllocator allocator;   // 0x08
    BSTArrayBase base;                 // 0x18
};

ListOwner* BSScrapArray_BGSKeyword_ctor_BGSObjectInstanceExtra_2(ListOwner* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSScrapArray_BGSKeyword_ctor_BGSObjectInstanceExtra_2

// @f4 0x140041da0  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_BGSMod_Container_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_BGSMod_Container_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSScrapArray_BGSMod_Container_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140041e10  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BGSMod_Attachment_Mod_ctor_uint {
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void* storage;
    uint32_t capacity;

};



struct ScrapPointerArray : BSScrapArrayAllocator
{
    ArrayCount size;
    ScrapPointerArray* BSScrapArray_BGSMod_Attachment_Mod_ctor_uint(uint32_t capacity);
};

ArrayCount* BSTArrayBase_ctor(ArrayCount* size);
bool BSTArrayBase_InitialReserve(ArrayCount* size, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>* reserve,
                  uint32_t capacity, uint32_t elementSize);

ScrapPointerArray* ScrapPointerArray::BSScrapArray_BGSMod_Attachment_Mod_ctor_uint(uint32_t auiReserveSize)
{
    heap = 0;
    storage = 0;
    this->capacity = 0;
    BSTArrayBase_ctor(&size);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> reserve(this);
    BSTArrayBase_InitialReserve(&size, &reserve, auiReserveSize, sizeof(void*));
    return this;
}
}   // namespace ns_BSScrapArray_BGSMod_Attachment_Mod_ctor_uint

// @f4 0x140041e80  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSTTuple_BGSKeyword_unsigned_int_ctor_BGSObjectInstanceExtra {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BSTTuple_BGSKeyword_unsigned_int_ctor_BGSObjectInstanceExtra();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BSTTuple_BGSKeyword_unsigned_int_ctor_BGSObjectInstanceExtra()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BSTTuple_BGSKeyword_unsigned_int_ctor_BGSObjectInstanceExtra

// @f4 0x140041eb0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_ModDamageData_ctor {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSScrapArray_ModDamageData_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSScrapArray_ModDamageData_ctor

// @f4 0x140041ee0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_ctor_BGSObjectInstanceExtra {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_BGSKeyword_BSScrapArrayAllocator_ctor_BGSObjectInstanceExtra();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_BGSKeyword_BSScrapArrayAllocator_ctor_BGSObjectInstanceExtra()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_ctor_BGSObjectInstanceExtra

// @f4 0x140041f10  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_ctor_BGSObjectInstanceExtra_2 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_BGSKeyword_BSScrapArrayAllocator_ctor_BGSObjectInstanceExtra_2();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_BGSKeyword_BSScrapArrayAllocator_ctor_BGSObjectInstanceExtra_2()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_ctor_BGSObjectInstanceExtra_2

// @f4 0x140041f40  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_BGSMod_Container_BSScrapArrayAllocator_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_BGSMod_Container_BSScrapArrayAllocator_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSTArray_BGSMod_Container_BSScrapArrayAllocator_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140041fb0  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_ctor_uint {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_ctor_uint(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_ctor_uint
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140042020  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_ctor_BGSObjectInstanceExtra {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_ctor_BGSObjectInstanceExtra();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_ctor_BGSObjectInstanceExtra()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_ctor_BGSObjectInstanceExtra

// @f4 0x140042050  bscore/BSTArray.inl:43
namespace ns_BSTArray_ModDamageData_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_ModDamageData_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_ModDamageData_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_ModDamageData_BSScrapArrayAllocator_ctor

// @f4 0x1400420d0  bsmain/bsdatabuffer.h:101
namespace ns_BSTDataBuffer_1_BSDataBufferHeapAllocator_ctor_BGSObjectInstanceExtra {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
}

BSTArrayHeapAllocator* BSTDataBuffer_1_BSDataBufferHeapAllocator_ctor_BGSObjectInstanceExtra(
    BSTArrayHeapAllocator* self, const BSTArrayHeapAllocator* arCopy)
{
    self->capacity = arCopy->capacity;
    if (arCopy->data) {
        const uint32_t bytes = self->capacity + 4;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        self->data = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 0, false);
        memcpy_s(self->data, bytes, arCopy->data, bytes);
        return self;
    }

    self->data = 0;
    return self;
}
}   // namespace ns_BSTDataBuffer_1_BSDataBufferHeapAllocator_ctor_BGSObjectInstanceExtra

// @f4 0x140042170  bsmain/bsdatabuffer.h:97
namespace ns_BSTDataBuffer_1_BSDataBufferHeapAllocator_ctor_uint {
void BSTDataBuffer_1_BSDataBufferHeapAllocator_AllocateBuffer();

struct Obj {
    uint64_t f0;
    uint32_t f8;
};

Obj* BSTDataBuffer_1_BSDataBufferHeapAllocator_ctor_uint(Obj* self)
{
    self->f0 = 0;
    self->f8 = 0;
    BSTDataBuffer_1_BSDataBufferHeapAllocator_AllocateBuffer();
    return self;
}
}   // namespace ns_BSTDataBuffer_1_BSDataBufferHeapAllocator_ctor_uint

// @f4 0x140042190  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_BGSKeyword_BGSAttachParentArray_ctor {
extern const char BSTScatterTableKernel_deadbeef_BGSKeyword_BGSAttachParentArray[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_BGSKeyword_BGSAttachParentArray_ctor(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_BGSKeyword_BGSAttachParentArray;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_BGSKeyword_BGSAttachParentArray_ctor

// @f4 0x1400421f0  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BGSAttachParentArray {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_BGSKeyword_BGSAttachParentArray;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_BGSAttachParentArray(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_BGSKeyword_BGSAttachParentArray;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BGSAttachParentArray

// @f4 0x140042250  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_BGSAttachParentArray {
struct MemoryManager;
struct ScrapHeap;
struct ScratchEntry;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const ScratchEntry BSTScatterTableKernel_deadbeef_BGSKeyword_BGSAttachParentArray;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);

struct ScratchStorage
{
    ScrapHeap* heap;
    ScratchEntry* entries;

    explicit ScratchStorage(ScrapHeap* scratchHeap) : heap(scratchHeap), entries(0) {}
};

struct ScratchScatterTable
{
    uint32_t population;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const ScratchEntry* chainEnd;
    ScratchStorage storage;

    ScratchScatterTable* BSTScatterTableBase_ctor_BGSAttachParentArray();
};

ScratchScatterTable* ScratchScatterTable::BSTScatterTableBase_ctor_BGSAttachParentArray()
{
    chainEnd = &BSTScatterTableKernel_deadbeef_BGSKeyword_BGSAttachParentArray;
    capacity = 0;
    freeCount = 0;
    freeHint = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    storage = ScratchStorage(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer));
    return this;
}
}   // namespace ns_BSTScatterTableBase_ctor_BGSAttachParentArray

// @f4 0x140042320  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_BGSAttachParentArray {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern void* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);

struct MemoryManagerHandle {
    void* context;
    MemoryManagerHandle();
};

// src: reasoned name; initializes the memory manager and acquires its context.
MemoryManagerHandle::MemoryManagerHandle()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    context = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BGSAttachParentArray

// @f4 0x140042360  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_BGSKeyword_BGSAttachParentArray_ctor {
class BGSKeyword;
class BGSAttachParentArray;
class ScrapHeap;
class MemoryManager;

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char BSTScatterTableKernel_deadbeef_BGSKeyword_BGSAttachParentArray;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();

    static MemoryManager& Get()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer;
    }

protected:
    static void UpdateInitState(char* pState, unsigned int* pInitState);
};

template <class Key, class Value>
class BSTScrapHashMap
{
public:
    BSTScrapHashMap();

    struct TableState
    {
        ScrapHeap* pScrapHeap;              // +0x20
        void* pNext;                        // +0x28
    };

    unsigned char m_base[0x0c];             // +0x00
    unsigned int m_zero0c;                  // +0x0c
    unsigned int m_zero10;                  // +0x10
    unsigned int m_zero14;                  // +0x14
    void* m_pTable;                         // +0x18
    TableState m_state;                     // +0x20
};

// src: PC_PDB_2019 0x140042360
template <class Key, class Value>
BSTScrapHashMap<Key, Value>::BSTScrapHashMap()
    : m_pTable(&BSTScatterTableKernel_deadbeef_BGSKeyword_BGSAttachParentArray)
    , m_zero0c(0)
    , m_zero10(0)
    , m_zero14(0)
{
    TableState state;
    state.pScrapHeap = MemoryManager::Get().GetThreadScrapHeap();
    state.pNext = nullptr;
    m_state = state;
}

template class BSTScrapHashMap<BGSKeyword*, const BGSAttachParentArray*>;
}   // namespace ns_BSTScrapHashMap_BGSKeyword_BGSAttachParentArray_ctor

// @f4 0x140042450  gamebryo/corelibs/nimain/nismartpointer.h:36
namespace ns_NiPointer_NiAVObject_ctor {
// Clears the pointer the object holds and hands it back.
void** NiPointer_NiAVObject_ctor(void** self)
{
    *self = 0;
    return self;
}
}   // namespace ns_NiPointer_NiAVObject_ctor

// @f4 0x140042460  gamebryo/corelibs/nimain/nismartpointer.h:106
namespace ns_NiPointer_NiNode_ctor {
// An object with a reference counter.
struct NiNode {
    uint32_t unk00;
    uint32_t unk04;
    long m_uiRefCount;
};

// A pointer cell that keeps its target alive.
struct PointerCell {
    NiNode* target;
};

// src: reasoned name - stores the object and adds one reference.
PointerCell* NiPointer_NiNode_ctor(PointerCell* cell, NiNode* apObject)
{
    cell->target = apObject;
    if (apObject)
        _InterlockedIncrement(&apObject->m_uiRefCount);
    return cell;
}
}   // namespace ns_NiPointer_NiNode_ctor

// @f4 0x140042480  shared/extradata/BGSObjectInstanceExtra.h:93
namespace ns_BGSObjectInstanceExtra_ctor_2 {
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};
class BGSObjectInstanceExtra : public BSExtraData {
public:
    BGSObjectInstanceExtra();
    virtual ~BGSObjectInstanceExtra();
    void* instance;
};

// src: RTTI for BGSObjectInstanceExtra and its extra-data type tag.
BGSObjectInstanceExtra::BGSObjectInstanceExtra() : BSExtraData(0x35), instance(0)
{}
}   // namespace ns_BGSObjectInstanceExtra_ctor_2

// @f4 0x1400424a0  shared/extradata/ExtraDataList.h:732
namespace ns_BSExtraData_ctor {
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

// src: RTTI for BSExtraData; constructs an entry in the supplied storage.
BSExtraData* ConstructExtraData(BSExtraData& storage, uint8_t acType)
{
    storage.BSExtraData::BSExtraData(acType);
    return &storage;
}
}   // namespace ns_BSExtraData_ctor

// @f4 0x1400424c0  bsmain/bsdatabuffer.h:296
namespace ns_BSTDataBuffer_Block_ctor_uchar {
// A packed flag word split into a 24-bit value and its top byte.
struct FlagWord {
    uint32_t low24 : 24;
    uint32_t high8 : 8;
};

// src: reasoned name - sets the flag word's value and its top byte.
FlagWord* SetPackedFlagWord(FlagWord* flags, uint8_t aucID, uint32_t auiSize)
{
    flags->low24 = auiSize;
    flags->high8 = aucID;
    return flags;
}
}   // namespace ns_BSTDataBuffer_Block_ctor_uchar

// @f4 0x1400424e0  bsmain/bsdatabuffer.h:295
namespace ns_BSTDataBuffer_Block_ctor_BGSObjectInstanceExtra {
// Sets the object's flag word to its default value and hands it back.
uint32_t* BSTDataBuffer_Block_ctor(uint32_t* self)
{
    *self = 0xFF000000;
    return self;
}
}   // namespace ns_BSTDataBuffer_Block_ctor_BGSObjectInstanceExtra

// @f4 0x1400424f0  shared/formcomponents/TESLeveledList.h:56
namespace ns_INSTANCE_FILTER_ctor_BGSObjectInstanceExtra {
struct ScrapArrayStorage {
    void* heap;
    void* data;
    uint32_t capacity;
    ScrapArrayStorage() : heap(0), data(0), capacity(0) {}
};
struct TaggedScrapArray {
    uint32_t flags;
    uint16_t tag;
    uint8_t status;
    ScrapArrayStorage allocator;
    BSTArrayBase elements;
    TaggedScrapArray();
};
extern void BSTArrayBase_ctor(BSTArrayBase* elements);

// src: reasoned name; initializes an empty tagged array and its scrap allocator.
TaggedScrapArray::TaggedScrapArray() : flags(0), tag(0), status(0)
{
    BSTArrayBase_ctor(&elements);
}
}   // namespace ns_INSTANCE_FILTER_ctor_BGSObjectInstanceExtra

// @f4 0x140042530  shared/tesforms/objects/BGSMod_Object.h:200
struct ReferenceRegistry;
struct RegistrySharedState;
extern ReferenceRegistry* BGSMod_Attachment_LoadDataT_100_ctor(ReferenceRegistry* registry, void* source,
                                      RegistrySharedState* shared, void* context, void* storage);

// src: reasoned name; initializes a registry and returns the supplied registry object.
ReferenceRegistry* InitializeReferenceRegistry(ReferenceRegistry* registry, void* source,
                                               RegistrySharedState* shared, void* context, void* storage)
{
    BGSMod_Attachment_LoadDataT_100_ctor(registry, source, shared, context, storage);
    return registry;
}

// @f4 0x1400425b0
namespace ns_BSScrapArray_BGSKeyword_dtor_BGSObjectInstanceExtra {
struct BGSKeyword;  // BGSKeyword
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BGSKeyword*, BSScrapArrayAllocator>
struct BGSKeywordPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BGSKeyword_dtor_BGSObjectInstanceExtra();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSKeywordPtrArrayScrap::BSScrapArray_BGSKeyword_dtor_BGSObjectInstanceExtra()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BGSKeyword_dtor_BGSObjectInstanceExtra

// @f4 0x1400425e0
namespace ns_BSScrapArray_BGSMod_Container_dtor {
struct BGSMod_Container;  // BGSMod::Container
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BGSMod::Container*, BSScrapArrayAllocator>
struct BGSMod_ContainerPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BGSMod_Container_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSMod_ContainerPtrArrayScrap::BSScrapArray_BGSMod_Container_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BGSMod_Container_dtor

// @f4 0x140042610
namespace ns_BSScrapArray_BGSMod_Attachment_Mod_dtor_BGSObjectInstanceExtra {
struct BGSMod_Attachment_Mod;  // BGSMod::Attachment::Mod
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BGSMod::Attachment::Mod*, BSScrapArrayAllocator>
struct BGSMod_Attachment_ModPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BGSMod_Attachment_Mod_dtor_BGSObjectInstanceExtra();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSMod_Attachment_ModPtrArrayScrap::BSScrapArray_BGSMod_Attachment_Mod_dtor_BGSObjectInstanceExtra()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BGSMod_Attachment_Mod_dtor_BGSObjectInstanceExtra

// @f4 0x140042640
namespace ns_BSScrapArray_BSTTuple_BGSKeyword_unsigned_int_dtor_BGSObjectInstanceExtra {
struct BSTTupleBGSKeywordUint;  // BSTTuple<BGSKeyword*,uint>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSKeywordUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSTTuple_BGSKeyword_unsigned_int_dtor_BGSObjectInstanceExtra();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleBGSKeywordUintArrayScrap::BSScrapArray_BSTTuple_BGSKeyword_unsigned_int_dtor_BGSObjectInstanceExtra()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSTTuple_BGSKeyword_unsigned_int_dtor_BGSObjectInstanceExtra

// @f4 0x140042670
namespace ns_BSScrapArray_ModDamageData_dtor {
struct Anonymous_namespace_ModDamageData;  // `anonymous_namespace'::ModDamageData
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<`anonymous_namespace'::ModDamageData, BSScrapArrayAllocator>
struct Anonymous_namespace_ModDamageDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_ModDamageData_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void Anonymous_namespace_ModDamageDataArrayScrap::BSScrapArray_ModDamageData_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_ModDamageData_dtor

// @f4 0x1400426a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_dtor_BGSObjectInstanceExtra {
struct ScrapArrayStorage {
    void* heap;
    void* data;
    uint32_t capacity;
};
struct ScrapPointerArray {
    ScrapArrayStorage allocator;
    BSTArrayBase elements;
};
extern void BSScrapArrayAllocator_Deallocate(ScrapArrayStorage* allocator);
extern void BSTArrayBase_dtor(BSTArrayBase* elements);

// Releases scrap storage, clears its count when allocated, and destroys the array base.
void BSTArray_BGSKeyword_BSScrapArrayAllocator_dtor_BGSObjectInstanceExtra(ScrapPointerArray* array)
{
    if (array->allocator.data) {
        BSScrapArrayAllocator_Deallocate(&array->allocator);
        array->elements.size = 0;
    }
    BSTArrayBase_dtor(&array->elements);
}
}   // namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_dtor_BGSObjectInstanceExtra

// @f4 0x1400426d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSMod_Container_BSScrapArrayAllocator_dtor {
struct ScrapArrayStorage {
    void* heap;
    void* data;
    uint32_t capacity;
};
struct ScrapPointerArray {
    ScrapArrayStorage allocator;
    BSTArrayBase elements;
};
extern void BSScrapArrayAllocator_Deallocate(ScrapArrayStorage* allocator);
extern void BSTArrayBase_dtor(BSTArrayBase* elements);

// Releases scrap storage, clears its count when allocated, and destroys the array base.
void BSTArray_BGSMod_Container_BSScrapArrayAllocator_dtor(ScrapPointerArray* array)
{
    if (array->allocator.data) {
        BSScrapArrayAllocator_Deallocate(&array->allocator);
        array->elements.size = 0;
    }
    BSTArrayBase_dtor(&array->elements);
}
}   // namespace ns_BSTArray_BGSMod_Container_BSScrapArrayAllocator_dtor

// @f4 0x140042700  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_dtor_BGSObjectInstanceExtra {
struct ScrapArrayStorage {
    void* heap;
    void* data;
    uint32_t capacity;
};
struct ScrapPointerArray {
    ScrapArrayStorage allocator;
    BSTArrayBase elements;
};
extern void BSScrapArrayAllocator_Deallocate(ScrapArrayStorage* allocator);
extern void BSTArrayBase_dtor(BSTArrayBase* elements);

// Releases scrap storage, clears its count when allocated, and destroys the array base.
void BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_dtor_BGSObjectInstanceExtra(ScrapPointerArray* array)
{
    if (array->allocator.data) {
        BSScrapArrayAllocator_Deallocate(&array->allocator);
        array->elements.size = 0;
    }
    BSTArrayBase_dtor(&array->elements);
}
}   // namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_dtor_BGSObjectInstanceExtra

// @f4 0x140042730  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_dtor_BGSObjectInstanceExtra {
struct ScrapArrayStorage {
    void* heap;
    void* data;
    uint32_t capacity;
};
struct ScrapPointerArray {
    ScrapArrayStorage allocator;
    BSTArrayBase elements;
};
extern void BSScrapArrayAllocator_Deallocate(ScrapArrayStorage* allocator);
extern void BSTArrayBase_dtor(BSTArrayBase* elements);

// Releases scrap storage, clears its count when allocated, and destroys the array base.
void BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_dtor_BGSObjectInstanceExtra(ScrapPointerArray* array)
{
    if (array->allocator.data) {
        BSScrapArrayAllocator_Deallocate(&array->allocator);
        array->elements.size = 0;
    }
    BSTArrayBase_dtor(&array->elements);
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_dtor_BGSObjectInstanceExtra

// @f4 0x140042760  bscore/BSTArray.inl:155
namespace ns_BSTArray_ModDamageData_BSScrapArrayAllocator_dtor {
struct ScrapArrayStorage {
    void* heap;
    void* data;
    uint32_t capacity;
};
struct ScrapPointerArray {
    ScrapArrayStorage allocator;
    BSTArrayBase elements;
};
extern void BSScrapArrayAllocator_Deallocate(ScrapArrayStorage* allocator);
extern void BSTArrayBase_dtor(BSTArrayBase* elements);

// Releases scrap storage, clears its count when allocated, and destroys the array base.
void BSTArray_ModDamageData_BSScrapArrayAllocator_dtor(ScrapPointerArray* array)
{
    if (array->allocator.data) {
        BSScrapArrayAllocator_Deallocate(&array->allocator);
        array->elements.size = 0;
    }
    BSTArrayBase_dtor(&array->elements);
}
}   // namespace ns_BSTArray_ModDamageData_BSScrapArrayAllocator_dtor

// @f4 0x140042810  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSKeyword_BGSAttachParentArray {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BGSKeyword_BGSAttachParentArray(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor_BGSKeyword_BGSAttachParentArray(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_BGSKeyword_BGSAttachParentArray(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSKeyword_BGSAttachParentArray

// @f4 0x140042900
namespace ns_BGSMod_Attachment_LoadDataT_100_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A hundred reference-counted pointers at +8 and one more at +0x338; BGSMod_Attachment_LoadDataT_100_dtor releases the single one, then the
// hundred last to first.
struct PointerTable42900
{
	void*                  unk000;       // 000
	NiPointer<NiRefObject> m_items[100]; // 008
	void*                  unk328;       // 328
	void*                  unk330;       // 330
	NiPointer<NiRefObject> m_extra;      // 338

	void BGSMod_Attachment_LoadDataT_100_dtor();
};

void PointerTable42900::BGSMod_Attachment_LoadDataT_100_dtor()
{
	m_extra.Release();
	NiPointer<NiRefObject>* item = m_items + 100;
	for (int i = 99; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace ns_BGSMod_Attachment_LoadDataT_100_dtor

// @f4 0x140042970
namespace ns_INSTANCE_FILTER_dtor {
extern "C" {
    void BSScrapArrayAllocator_Deallocate(void* a);
    void* BSTArrayBase_dtor(void* a);
}

void* INSTANCE_FILTER_dtor(char* self)
{
    char* a = self + 8;
    if (*(void**)(a + 8)) {
        BSScrapArrayAllocator_Deallocate(a);
        *(uint32_t*)(a + 0x18) = 0;
    }
    return BSTArrayBase_dtor(a + 0x18);
}
}   // namespace ns_INSTANCE_FILTER_dtor

// @f4 0x1400429a0
namespace ns_BGSMod_Attachment_LoadData_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A hundred reference-counted pointers at +8 and one more at +0x338; BGSMod_Attachment_LoadData_dtor releases the single one, then the
// hundred last to first.
struct LoadData
{
	void*                  Args;       // 000
	NiPointer<NiRefObject> m_items[100]; // 008
	void*                  pHandleList;       // 328
	void*                  pOwner;       // 330
	NiPointer<NiRefObject> m_extra;      // 338

	void BGSMod_Attachment_LoadData_dtor();
};

void LoadData::BGSMod_Attachment_LoadData_dtor()
{
	m_extra.Release();
	NiPointer<NiRefObject>* item = m_items + 100;
	for (int i = 99; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace ns_BGSMod_Attachment_LoadData_dtor

// @f4 0x140042a00  gamebryo/corelibs/nimain/NiAVObject.h:63
namespace ns_NiAVObject_operator_new {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* NiAVObject_operator_new(uint64_t blocksize)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, blocksize, 16, true);
}
}   // namespace ns_NiAVObject_operator_new

// @f4 0x140042a50  bscore/bsstring.h:540
struct InstanceSelection;
extern InstanceSelection* BSStringT_char_1_DynamicMemoryManagementPol_Set(InstanceSelection* output, const void* source, uint64_t flags);

// src: reasoned name; initializes a selection with its default flags.
InstanceSelection* InitializeDefaultInstanceSelection(InstanceSelection* output, const void* source)
{
    BSStringT_char_1_DynamicMemoryManagementPol_Set(output, source, 0);
    return output;
}

// @f4 0x140042a70  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_NiAVObject_operator_assign_BGSObjectInstanceExtra {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long referenceCount;
};
class IntrusiveObjectPtr {
public:
    IntrusiveObjectPtr& operator=(NiRefObject* replacement);
    NiRefObject* object;
};

// src: reasoned name; acquires the new reference before releasing the previous object.
IntrusiveObjectPtr& IntrusiveObjectPtr::operator=(NiRefObject* replacement)
{
    NiRefObject* previous = object;
    if (previous != replacement) {
        if (replacement)
            _InterlockedIncrement(&replacement->referenceCount);
        object = replacement;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0)
            previous->DeleteThis();
    }
    return *this;
}
}   // namespace ns_NiPointer_NiAVObject_operator_assign_BGSObjectInstanceExtra

// @f4 0x140042ab0
namespace ns_NiMatrix3_operator_assign {
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& __that);

    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 0x140042ab0
NiMatrix3& NiMatrix3::operator=(const NiMatrix3& __that)
{
    for (int i = 0; i < 3; i++)
        m_pEntry[i] = __that.m_pEntry[i];
    return *this;
}
}   // namespace ns_NiMatrix3_operator_assign

// @f4 0x140042b20  gamebryo/corelibs/nimain/NiPoint4.h:98
namespace ns_NiPoint4_operator_assign {
struct TaggedVector3 { float x, y, z; };
struct TaggedVectorValue {
    uint32_t tag;
    TaggedVector3 value;
    void Set(uint32_t newTag, float x, float y, float z) {
        tag = newTag;
        value.x = x;
        value.y = y;
        value.z = z;
    }
};

// src: reasoned name; copies the tag and vector through their component setter.
TaggedVectorValue* CopyTaggedVectorValue(TaggedVectorValue* output, const TaggedVectorValue* arRhs)
{
    output->Set(arRhs->tag, arRhs->value.x, arRhs->value.y, arRhs->value.z);
    return output;
}
}   // namespace ns_NiPoint4_operator_assign

// @f4 0x140042b50  bscore/BSTScatterTable.h:122
namespace ns_BSTScatterTableKernel_NoOpPreviousValueFunctor_operator_assign_BGSKeyword {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpPreviousValueFunctor_operator_assign_BGSKeyword()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpPreviousValueFunctor_operator_assign_BGSKeyword

// @f4 0x140042b60  bscore/BSTArray.inl:1595
namespace ns_BSTArrayConstIterator_BGSMod_Attachment_Mod_operator_ne {
// True when the two objects hold different pointers.
bool BSTArrayConstIterator_BGSMod_Attachment_Mod_operator_ne(void** self, void** aCIt)
{
    return *self != *aCIt;
}
}   // namespace ns_BSTArrayConstIterator_BGSMod_Attachment_Mod_operator_ne

// @f4 0x140042b70  bscore/BSTArray.inl:1595
namespace ns_BSTArrayConstIterator_BSFadeNode_FlattenedGeometryData_operator_ne {
struct ObjectReferenceSlot { void* object; };

// src: reasoned name; compares the referenced object pointers.
bool AreObjectReferenceSlotsDifferent(const ObjectReferenceSlot* first, const ObjectReferenceSlot* aCIt)
{
    return first->object != aCIt->object;
}
}   // namespace ns_BSTArrayConstIterator_BSFadeNode_FlattenedGeometryData_operator_ne

// @f4 0x140042b80  bscore/BSTArray.inl:1595
namespace ns_BSTArrayConstIterator_ModDamageData_operator_ne {
struct ObjectReferenceSlot { void* object; };

// Compares the referenced object pointers for this pointer specialization.
bool BSTArrayConstIterator_ModDamageData_operator_ne(const ObjectReferenceSlot* first, const ObjectReferenceSlot* aCIt)
{
    return first->object != aCIt->object;
}
}   // namespace ns_BSTArrayConstIterator_ModDamageData_operator_ne

// @f4 0x140042b90  bscore/BSTArray.inl:462
namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_operator_index_BGSObjectInstanceExtra {
struct ScrapArrayStorage { void* heap; void* data; uint32_t capacity; };
struct ScrapPointerArray { ScrapArrayStorage allocator; BSTArrayBase elements; };

// src: reasoned name; returns the indexed pointer slot in scrap storage.
void** GetScrapPointerSlot(ScrapPointerArray* array, uint32_t aiIndex)
{
    return static_cast<void**>(array->allocator.data) + aiIndex;
}
}   // namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_operator_index_BGSObjectInstanceExtra

// @f4 0x140042ba0  bscore/BSTArray.inl:471
namespace ns_BSTArray_BGSMod_Template_Item_BSTArrayHeapAllocator_operator_index {
// BSTArray_BGSMod_Template_Item_BSTArrayHeapAllocator_operator_index: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_BGSMod_Template_Item_BSTArrayHeapAllocator_operator_index(uint32_t a_index);
};

uint64_t* Object::BSTArray_BGSMod_Template_Item_BSTArrayHeapAllocator_operator_index(uint32_t aiIndex)
{
    return &data[aiIndex];
}
}   // namespace ns_BSTArray_BGSMod_Template_Item_BSTArrayHeapAllocator_operator_index

// @f4 0x140042bb0  bscore/BSTArray.inl:462
namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_operator_index_BGSObjectInstanceExtra {
void** BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_operator_index_BGSObjectInstanceExtra(void** apThis, unsigned int aiIndex)
{
	return reinterpret_cast<void**>(apThis[1]) + aiIndex;
}
}   // namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_operator_index_BGSObjectInstanceExtra

// @f4 0x140042bc0  bscore/BSTArray.inl:471
namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_operator_index_BGSObjectInstanceExtra_2 {
void** BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_operator_index_BGSObjectInstanceExtra_2(void** apThis, unsigned int aiIndex)
{
	return reinterpret_cast<void**>(apThis[1]) + aiIndex;
}
}   // namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_operator_index_BGSObjectInstanceExtra_2

// @f4 0x140042bd0  bscore/BSTArray.inl:462
namespace ns_BSTArray_ModDamageData_BSScrapArrayAllocator_operator_index {
struct ScrapArrayStorage { void* heap; void* data; uint32_t capacity; };
struct ScrapPointerArray { ScrapArrayStorage allocator; BSTArrayBase elements; };
struct ScrapArrayRecord { uint64_t payload[3]; };

// src: reasoned name; returns the indexed 24-byte record in scrap storage.
ScrapArrayRecord* GetScrapArrayRecord(ScrapPointerArray* array, uint32_t aiIndex)
{
    return static_cast<ScrapArrayRecord*>(array->allocator.data) + aiIndex;
}
}   // namespace ns_BSTArray_ModDamageData_BSScrapArrayAllocator_operator_index

// @f4 0x140042be0  gamebryo/corelibs/nimain/nismartpointer.h:125
namespace ns_NiPointer_BSGeometry_operator_cast_BSGeometry {
// Holds one pointer as its first member.
struct FirstPointer
{
    void* unk00;   // 00
};

void* NiPointer_BSGeometry_operator_cast_BSGeometry(FirstPointer* self)
{
    return self->unk00;
}
}   // namespace ns_NiPointer_BSGeometry_operator_cast_BSGeometry

// @f4 0x140042bf0  gamebryo/corelibs/nimain/nismartpointer.h:125
namespace ns_NiPointer_NiAVObject_operator_cast_NiAVObject {
// A pointer at offset 0 (distinct from the FirstPointer type already in this unit).
struct FirstPointerB
{
    void* unk00;   // 00
};

void* NiPointer_NiAVObject_operator_cast_NiAVObject(FirstPointerB* self)
{
    return self->unk00;
}
}   // namespace ns_NiPointer_NiAVObject_operator_cast_NiAVObject

// @f4 0x140042c00  bscore/BSTArray.inl:1602
namespace ns_BSTArrayConstIterator_BGSMod_Attachment_Mod_operator_mul {
// Object whose first member is a pointer, returned as-is.
struct PointerHolder
{
    void* first;
};

void* BSTArrayConstIterator_BGSMod_Attachment_Mod_operator_mul(PointerHolder* self)
{
    return self->first;
}
}   // namespace ns_BSTArrayConstIterator_BGSMod_Attachment_Mod_operator_mul

// @f4 0x140042c10  bscore/BSTArray.inl:1602
namespace ns_BSTArrayConstIterator_BSFadeNode_FlattenedGeometryData_operator_mul {
// Object whose first member is a pointer, returned as-is.
struct PointerHolderB
{
    void* first;
};

void* BSTArrayConstIterator_BSFadeNode_FlattenedGeometryData_operator_mul(PointerHolderB* self)
{
    return self->first;
}
}   // namespace ns_BSTArrayConstIterator_BSFadeNode_FlattenedGeometryData_operator_mul

// @f4 0x140042c20  bscore/BSTArray.inl:1707
namespace ns_BSTArrayIterator_BGSMod_Attachment_Mod_operator_mul {
// Object whose first member is a pointer, returned as-is.
struct PointerHolderC
{
    void* first;
};

void* BSTArrayIterator_BGSMod_Attachment_Mod_operator_mul(PointerHolderC* self)
{
    return self->first;
}
}   // namespace ns_BSTArrayIterator_BGSMod_Attachment_Mod_operator_mul

// @f4 0x140042c30  bscore/BSTArray.inl:1707
namespace ns_BSTArrayIterator_ModDamageData_operator_mul {
struct FirstPointerD
{
    void* first;    // 0x00
};

// Returns the pointer held in the object's first field.
void* BSTArrayIterator_ModDamageData_operator_mul(FirstPointerD* object)
{
    return object->first;
}
}   // namespace ns_BSTArrayIterator_ModDamageData_operator_mul

// @f4 0x140042c40  bscore/BSTArray.inl:1627
namespace ns_BSTArrayConstIterator_BGSMod_Attachment_Mod_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayConstIterator_BGSMod_Attachment_Mod_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayConstIterator_BGSMod_Attachment_Mod_operator_inc

// @f4 0x140042c50  bscore/BSTArray.inl:1627
namespace ns_BSTArrayConstIterator_BSFadeNode_FlattenedGeometryData_operator_inc {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayConstIterator_BSFadeNode_FlattenedGeometryData_operator_inc(Obj* self) { self->m_value += 0x20; return self; }
}   // namespace ns_BSTArrayConstIterator_BSFadeNode_FlattenedGeometryData_operator_inc

// @f4 0x140042c60  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_BGSMod_Attachment_Mod_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_BGSMod_Attachment_Mod_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayIterator_BGSMod_Attachment_Mod_operator_inc

// @f4 0x140042c70  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_ModDamageData_operator_inc {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayIterator_ModDamageData_operator_inc(Obj* self) { self->m_value += 0x18; return self; }
}   // namespace ns_BSTArrayIterator_ModDamageData_operator_inc

// @f4 0x140042c80  bscore/bstarrayalg.h:184
bool ArrayEqualFunctor_BGSKeyword_BGSKeyword_operator_call_BGSObjectInstanceExtra(void* apThis, void** appLeft, void** appRight)
{
	return *appLeft == *appRight;
}

// @f4 0x140042c90  bscore/bstarrayalg.h:184
namespace ns_ArrayEqualFunctor_operator_call_BGSMod {
bool ArrayEqualFunctor_operator_call_BGSMod(void* apThis, void** arOne, void** arTwo)
{
	return *arOne == *arTwo;
}
}   // namespace ns_ArrayEqualFunctor_operator_call_BGSMod

// @f4 0x140042ca0
namespace ns_LEVELED_OBJECT_vector_deleting_dtor {
// src: PC_PDB_2019 0x140042ca0
// Shared/ExtraData/BGSObjectInstanceExtra.cpp: LEVELED_OBJECT::`vector deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}


struct LEVELED_OBJECT
{
    ~LEVELED_OBJECT();

    TESForm* pForm;
    ContainerItemExtra* pItemExtra;
    unsigned short sCount;
    unsigned short sLevel;
    unsigned char cChanceNone;
};

// Destroys one LEVELED_OBJECT, or (flag 2) an array of them whose element count is stored just before the first.
void* LEVELED_OBJECT_vector_deleting_dtor(LEVELED_OBJECT* pObject, unsigned int uiFlags)
{
    if (uiFlags & 2)
    {
        unsigned __int64* puiBlock = reinterpret_cast<unsigned __int64*>(pObject) - 1;
        int iCount = *puiBlock;
        LEVELED_OBJECT* pElement = pObject + iCount;
        while (--iCount >= 0)
            (--pElement)->~LEVELED_OBJECT();
        if (uiFlags & 1)
            MemoryManager::GetSingleton().Deallocate(puiBlock, false);
        return puiBlock;
    }

    pObject->~LEVELED_OBJECT();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pObject, false);
    return pObject;
}
}   // namespace ns_LEVELED_OBJECT_vector_deleting_dtor

// @f4 0x140042d80
namespace ns_BSTDataBuffer_1_BSDataBufferHeapAllocator_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSTDataBuffer_1_BSDataBufferHeapAllocator_FreeBuffer(void* object);

void* BSTDataBuffer_1_BSDataBufferHeapAllocator_scalar_deleting_dtor(void* object, unsigned int flags)
{
    BSTDataBuffer_1_BSDataBufferHeapAllocator_FreeBuffer(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTDataBuffer_1_BSDataBufferHeapAllocator_scalar_deleting_dtor

// @f4 0x140042de0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSKeyword_BGSAttachParentArray {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BGSKeyword*, BGSAttachParentArray*>: one slot of the hash table.
struct BGSKeywordBGSAttachParentArrayEntry {
    void* key;
    void* value;
    BGSKeywordBGSAttachParentArrayEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BGSKeywordBGSAttachParentArrayEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSKeyword_BGSAttachParentArray(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BGSKeywordBGSAttachParentArrayEntry* BGSKeywordBGSAttachParentArrayEntry::BSTScatterTableEntry_scalar_deleting_dtor_BGSKeyword_BGSAttachParentArray(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSKeyword_BGSAttachParentArray

// @f4 0x140042e30
namespace ns_BGSObjectInstanceExtra_scalar_deleting_dtor {
class BGSObjectInstanceExtra {
public:
    void* BGSObjectInstanceExtra_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSObjectInstanceExtra_dtor(void* object);

void* BGSObjectInstanceExtra::BGSObjectInstanceExtra_scalar_deleting_dtor(unsigned int flags)
{
    BGSObjectInstanceExtra_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BGSObjectInstanceExtra_scalar_deleting_dtor

// @f4 0x140042e90
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_BSExtraData_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* BSExtraData_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSExtraData_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x140042ee0  bscore/newoverloads.inl:116
namespace ns_operator_new_array {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* operator_new_array(size_t aSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, aSize, 0, false);
}
}   // namespace ns_operator_new_array

// @f4 0x140042f40  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_Add_BGSObjectInstanceExtra {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_Add_BGSObjectInstanceExtra(ScrapArray* array, void** aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_Add_BGSObjectInstanceExtra

// @f4 0x140042fa0  shared/extradata/ExtraDataList.h:857
namespace ns_ExtraDataList_AddExtra {
class BSExtraData;

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* l) throw() : lock(l) { lock->LockForWrite(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct Table
{
    uint8_t pad[0x18];
};

struct Result;

Result* BaseExtraList_AddExtra(void* table, void* key) throw();

struct ExtraDataList
{
    uint8_t pad00[8];
    uint8_t table[0x18];        // 0x08
    BSReadWriteLock lock;       // 0x20

    Result* ExtraDataList_AddExtra(BSExtraData* key);
};

Result* ExtraDataList::ExtraDataList_AddExtra(BSExtraData* apExtra)
{
    BSAutoWriteLock guard(&lock);
    return BaseExtraList_AddExtra(table, apExtra);
}
}   // namespace ns_ExtraDataList_AddExtra

// @f4 0x140042ff0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_AddUninitialized_BGSObjectInstanceExtra {
uint64_t BSTArrayBase_AddUninitialized(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

uint64_t BSTArray_BGSKeyword_BSScrapArrayAllocator_AddUninitialized_BGSObjectInstanceExtra(uint64_t self)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    localState1.value2 = self;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
    const uint64_t callResult1 = BSTArrayBase_AddUninitialized((self + 0x18), reinterpret_cast<uintptr_t>(&localState1), value1, 8);
    return callResult1;
}
}   // namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_AddUninitialized_BGSObjectInstanceExtra

// @f4 0x140043030  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSMod_Container_BSScrapArrayAllocator_AddUninitialized {
struct BGSMod_Container;  // BGSMod::Container
class ScrapHeap;

// BSTArray<BGSMod::Container*, BSScrapArrayAllocator>
struct BGSMod_ContainerPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSMod_ContainerPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSMod_Container*));
}
}   // namespace ns_BSTArray_BGSMod_Container_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140043070  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_AddUninitialized_BGSObjectInstanceExtra {
struct BGSMod_Attachment_Mod;  // BGSMod::Attachment::Mod
class ScrapHeap;

// BSTArray<BGSMod::Attachment::Mod*, BSScrapArrayAllocator>
struct BGSMod_Attachment_ModPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSMod_Attachment_ModPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSMod_Attachment_Mod*));
}
}   // namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_AddUninitialized_BGSObjectInstanceExtra

// @f4 0x1400430b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_ModDamageData_BSScrapArrayAllocator_AddUninitialized {
struct Anonymous_namespace_ModDamageData;  // `anonymous_namespace'::ModDamageData
class ScrapHeap;

// BSTArray<`anonymous_namespace'::ModDamageData, BSScrapArrayAllocator>
struct Anonymous_namespace_ModDamageDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_ModDamageDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(`anonymous_namespace'::ModDamageData) */);
}
}   // namespace ns_BSTArray_ModDamageData_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140043110  bscore/bsstring.h:918
namespace ns_DynamicMemoryManagementPol_char_1_Allocate {
extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void* MemoryManager_Allocate(void* allocator, uint64_t size, uint32_t flags, bool aligned);
}

uint64_t DynamicMemoryManagementPol_char_1_Allocate(void* allocator, uint64_t uiSize, void** arpArray)
{
    uint64_t maxSize = (uint64_t)-1;
    uint64_t clampedSize = uiSize;
    void** destination = arpArray;

    if (uiSize > maxSize)
        clampedSize = maxSize;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* block = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, clampedSize, 0, false);
    *destination = block;

    return block ? clampedSize : 0;
}
}   // namespace ns_DynamicMemoryManagementPol_char_1_Allocate

// @f4 0x140043180  bsmain/bsdatabuffer.h:38
namespace ns_BSDataBufferHeapAllocator_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSDataBufferHeapAllocator_Allocate(uint32_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiSize, 0, false);
}
}   // namespace ns_BSDataBufferHeapAllocator_Allocate

// @f4 0x1400431d0  bscore/win32/bsstring_win32.h:86
namespace ns_BSsprintf {
// src: forwards formatting arguments to the imported vsprintf_s and returns its result.
int FormatTextBuffer(char* apDest, size_t auiSize, const char* apFormat, ...)
{
    va_list args;
    va_start(args, apFormat);
    int length = vsprintf_s(apDest, auiSize, apFormat, args);
    va_end(args);
    return length;
}
}   // namespace ns_BSsprintf

// @f4 0x140043210  bscore/BSTArray.inl:1188
extern "C" void BSScrapArrayAllocator_Deallocate(void* p);

void BSTArray_BGSKeyword_BSScrapArrayAllocator_Clear_BGSObjectInstanceExtra(void* self, bool flag)
{
    if (*(void**)((char*)self + 8)) {
        if (flag) BSScrapArrayAllocator_Deallocate(self);
        *(uint32_t*)((char*)self + 0x18) = 0;
    }
}

// @f4 0x140043240  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSMod_Container_BSScrapArrayAllocator_Clear {
extern "C" void BSScrapArrayAllocator_Deallocate(void* p);

void BSTArray_BGSMod_Container_BSScrapArrayAllocator_Clear(void* self, bool abFreeMemory)
{
    if (*(void**)((char*)self + 8)) {
        if (abFreeMemory) BSScrapArrayAllocator_Deallocate(self);
        *(uint32_t*)((char*)self + 0x18) = 0;
    }
}
}   // namespace ns_BSTArray_BGSMod_Container_BSScrapArrayAllocator_Clear

// @f4 0x140043270  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_Clear_BGSObjectInstanceExtra {
// A container that owns a contiguous block: begin pointer, end pointer, capacity, an unused word and a cached count.
// src: reasoned name
struct ArrayContainer {
    void* begin;        // 0x00
    void* end;          // 0x08
    uint32_t capacity;  // 0x10
    uint32_t unk14;     // 0x14
    uint32_t count;     // 0x18
};

// Frees the backing block held by the container and clears its bookkeeping fields.
void BSScrapArrayAllocator_Deallocate(ArrayContainer* container, bool release);

// Clears the cached count and, when asked, releases the backing storage first.
// src: reasoned name
void BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_Clear_BGSObjectInstanceExtra(ArrayContainer* container, bool abFreeMemory) {
    if (container->end != nullptr) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(container, abFreeMemory);
        }
        container->count = 0;
    }
}
}   // namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_Clear_BGSObjectInstanceExtra

// @f4 0x1400432a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_Clear_BGSObjectInstanceExtra {
extern "C" void BSScrapArrayAllocator_Deallocate(void* p);

void BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_Clear_BGSObjectInstanceExtra(void* self, bool abFreeMemory)
{
    if (*(void**)((char*)self + 8)) {
        if (abFreeMemory) BSScrapArrayAllocator_Deallocate(self);
        *(uint32_t*)((char*)self + 0x18) = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_Clear_BGSObjectInstanceExtra

// @f4 0x1400432d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ModDamageData_BSScrapArrayAllocator_Clear {
extern "C" void BSScrapArrayAllocator_Deallocate(void* p);

void BSTArray_ModDamageData_BSScrapArrayAllocator_Clear(void* self, bool abFreeMemory)
{
    if (*(void**)((char*)self + 8)) {
        if (abFreeMemory) BSScrapArrayAllocator_Deallocate(self);
        *(uint32_t*)((char*)self + 0x18) = 0;
    }
}
}   // namespace ns_BSTArray_ModDamageData_BSScrapArrayAllocator_Clear

// @f4 0x140043380  bscore/bsstring.h:926
namespace ns_DynamicMemoryManagementPol_char_1_Deallocate {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void* once, void* state);

// Releases the block held in the slot and clears it.  src: reasoned name
void DynamicMemoryManagementPol_char_1_Deallocate(void* aUnused, void** arpArray)
{
    void* block = *arpArray;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(block, false);
    *arpArray = NULL;
}
}   // namespace ns_DynamicMemoryManagementPol_char_1_Deallocate

// @f4 0x140043460  bsmain/bsdatabuffer.h:43
namespace ns_BSDataBufferHeapAllocator_Free {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initializationState);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

// src: null check and the unaligned MemoryManager deallocation path.
void FreeOptionalHeapAllocation(void* apMemory)
{
    if (apMemory) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apMemory, false);
    }
}
}   // namespace ns_BSDataBufferHeapAllocator_Free

// @f4 0x1400434b0  bsmain/bsdatabuffer.h:267
namespace ns_BSTDataBuffer_1_BSDataBufferHeapAllocator_FreeBuffer {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

struct ExtraDataBuffer
{
    void* data;
    uint32_t size;

    void BSTDataBuffer_1_BSDataBufferHeapAllocator_FreeBuffer();
};

void ExtraDataBuffer::BSTDataBuffer_1_BSDataBufferHeapAllocator_FreeBuffer()
{
    if (data)
        FreeMemory(data);
    data = 0;
    size = 0;
}
}   // namespace ns_BSTDataBuffer_1_BSDataBufferHeapAllocator_FreeBuffer

// @f4 0x140043550  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSObjectInstanceExtra_2 {

struct HashTable
{
    uint32_t used;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    HashEntry* chainEnd;

    HashEntry* BSTScatterTableKernel_GetAt_BGSObjectInstanceExtra_2(HashEntry* entries, uint32_t hash, const uint64_t& key);
};

HashEntry* HashTable::BSTScatterTableKernel_GetAt_BGSObjectInstanceExtra_2(HashEntry* apTable, uint32_t aHashValue, const uint64_t& aKey)
{
    HashEntry* found = 0;
    if (apTable)
    {
        HashEntry* entry = apTable + (aHashValue & (capacity - 1));
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != chainEnd);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSObjectInstanceExtra_2

// @f4 0x1400435d0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSKeyword_BGSAttachParentArray {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_BGSKeyword_BGSAttachParentArray(HashMap* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSKeyword_BGSAttachParentArray

// @f4 0x140043770  gamebryo/corelibs/nimain/NiObjectNET.inl:59
namespace ns_NiObjectNET_GetName {
struct NiObjectNET {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
    void* GetName();
};

void* NiObjectNET::GetName() {
    return &unk10;
}
}   // namespace ns_NiObjectNET_GetName

// @f4 0x140043780  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSKeyword_BGSAttachParentArray {
// BSTScatterTableEntry<BGSKeyword*, BGSAttachParentArray*>: one slot of the hash table.
struct BGSKeywordBGSAttachParentArrayEntry {
    void* key;
    void* value;
    BGSKeywordBGSAttachParentArrayEntry* next;
};

// BSTScatterTableKernel for keys BGSKeyword* and values BGSAttachParentArray*: the counts of a hash table.
struct BGSKeywordBGSAttachParentArrayEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSKeywordBGSAttachParentArrayEntry* BSTScatterTableKernel_GetNewEntry_BGSKeyword_BGSAttachParentArray(BGSKeywordBGSAttachParentArrayEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSKeywordBGSAttachParentArrayEntry* BGSKeywordBGSAttachParentArrayEntryKernel::BSTScatterTableKernel_GetNewEntry_BGSKeyword_BGSAttachParentArray(BGSKeywordBGSAttachParentArrayEntry* apTable)
{
    BGSKeywordBGSAttachParentArrayEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSKeyword_BGSAttachParentArray

// @f4 0x140043820  gamebryo/corelibs/nimain/BSGeometrySegmentData.h:226
namespace ns_BSGeometrySegmentData_GetNumSegments {
struct BSGeometrySegmentData {
    uint8_t unk00[0x2c];
    uint32_t uiNumSegments;
    uint8_t unk30[0xd];
    uint8_t bIgnoreSegments;
    uint32_t GetNumSegments();
};

uint32_t BSGeometrySegmentData::GetNumSegments()
{
    if (bIgnoreSegments != 0)
        return 1;
    return uiNumSegments;
}
}   // namespace ns_BSGeometrySegmentData_GetNumSegments

// @f4 0x140043830  shared/tesforms/character/BGSBodyPart.h:157
namespace ns_BGSBodyPart_GetPartType {
// Object with a byte-sized flag at +0x115.
struct BGSBodyPart {
    uint8_t unk000[0x115];
    bool Data_cType;

    bool BGSBodyPart_GetPartType();
};

// Returns the flag stored at +0x115.
bool BGSBodyPart::BGSBodyPart_GetPartType()
{
    return Data_cType;
}
}   // namespace ns_BGSBodyPart_GetPartType

// @f4 0x140043840  bssystem/BSTSmartPointer.h:76
namespace ns_BSTSmartPointer_TBO_InstanceData_BSTSmartPointerIntrusiveRefCount_GetPtr {
// Returns the pointer held at the start of the object.
void* BSTSmartPointer_TBO_InstanceData_BSTSmartPointerIntrusiveRefCount_GetPtr(void** object)
{
    return *object;
}
}   // namespace ns_BSTSmartPointer_TBO_InstanceData_BSTSmartPointerIntrusiveRefCount_GetPtr

// @f4 0x140043850  game/ai/Actor.h:1240
namespace ns_Actor_GetRace {
class TESRace;
struct Actor {
    char m_pad_0x0[0x418];
    TESRace* pRace;
    TESRace* GetRace();
};

TESRace* Actor::GetRace() { return pRace; }
}   // namespace ns_Actor_GetRace

// @f4 0x140043860  gamebryo/corelibs/nimain/NiTArray.inl:53
namespace ns_NiTArray_GetSize_NiAVObject_NiTNewInterface {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
};

unsigned int NiTArray_GetSize_NiAVObject_NiTNewInterface(UnkObject* self) {
    return self->unk12;
}
}   // namespace ns_NiTArray_GetSize_NiAVObject_NiTNewInterface

// @f4 0x140043870  gamebryo/corelibs/nimain/NiAVObject.inl:341
namespace ns_NiAVObject_GetWorldTransform {
struct NiAVObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t m_spControllers;
    uint64_t pExtra;
    uint64_t m_pkParent;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint8_t unk70;
    void* GetWorldTransform();
};

void* NiAVObject::GetWorldTransform() {
    return &unk70;
}
}   // namespace ns_NiAVObject_GetWorldTransform

// @f4 0x140043880  shared/tesforms/world/TESObjectREFR.h:1518
namespace ns_TESObjectREFR_Has3D {
struct TESObjectREFR {
    char m_pad_0x0[0xf0];
    LOADED_REF_DATA* pLoadedData;
    bool Has3D();
};

bool TESObjectREFR::Has3D() { return pLoadedData != 0; }
}   // namespace ns_TESObjectREFR_Has3D

// @f4 0x140043890  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BGSKeyword_Hash_BGSObjectInstanceExtra {
void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_BGSKeyword_Hash_BGSObjectInstanceExtra(void* object, void* const& aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(hash, aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BGSKeyword_Hash_BGSObjectInstanceExtra

// @f4 0x140043900  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BGSMod_Container_BSScrapArrayAllocator_InitialReserve {
extern "C" void BSTArrayBase_InitialReserve(void* base, void* functor, uint32_t cap, uint32_t itemSize);
extern "C" void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

struct Functor { void* vtbl; void* alloc; };

void BSTArray_BGSMod_Container_BSScrapArrayAllocator_InitialReserve(void* self, uint32_t aiReserveSize)
{
    Functor f;
    f.vtbl = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    f.alloc = self;
    BSTArrayBase_InitialReserve((char*)self + 0x18, &f, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_BGSMod_Container_BSScrapArrayAllocator_InitialReserve

// @f4 0x140043940  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_InitialReserve {
extern "C" void BSTArrayBase_InitialReserve(void* base, void* functor, uint32_t cap, uint32_t itemSize);
extern "C" void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

struct Functor { void* vtbl; void* alloc; };

void BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_InitialReserve(void* self, uint32_t aiReserveSize)
{
    Functor f;
    f.vtbl = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    f.alloc = self;
    BSTArrayBase_InitialReserve((char*)self + 0x18, &f, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_InitialReserve

// @f4 0x1400439d0  game/ai/Actor.h:1821
struct Record
{
    unsigned char unknown[0x2d0];
    unsigned value;
};

unsigned Actor_IsPlayerTeammate(const Record* self)
{
    return (self->value >> 0x1a) & 1;
}

// @f4 0x140043a30  bscore/BSTScatterTable.h:148
void BSTScatterTableKernel_NoOpFunctor_BGSKeyword_BGSAttachParentArray()
{
}

// @f4 0x140043a40  shared/formcomponents/BGSMod_Container.h:186
namespace ns_BGSMod_Container_PropertyMods {
struct BSDataBufferHeapAllocator {
    uint8_t* pBuffer;
    uint32_t uiSize;
};

template <unsigned int SectionCount, class Allocator>
class BSTDataBuffer : public Allocator {
public:
    struct EntryHeader {
        uint32_t uiSize : 24;
        uint32_t uiType : 8;
    };

    const EntryHeader* GetHeaders() const {
        return this->pBuffer ? reinterpret_cast<const EntryHeader*>(this->pBuffer + this->uiSize) : nullptr;
    }

    template <class T>
    T* GetData(uint8_t aType, unsigned int& arCount) const {
        const EntryHeader* pHeader = GetHeaders();
        if (pHeader) {
            uint32_t uiOffset = 0;
            for (uint32_t i = 0; i < SectionCount; ++i) {
                if (pHeader->uiType == aType) {
                    T* pResult = reinterpret_cast<T*>(this->pBuffer + uiOffset);
                    arCount = pHeader->uiSize / sizeof(T);
                    return pResult;
                }
                if (pHeader->uiType == 0xFF)
                    break;
                uiOffset += pHeader->uiSize;
                ++pHeader;
            }
        }
        arCount = 0;
        return nullptr;
    }
};

namespace BGSMod {

namespace Property {
class Mod {
public:
    uint64_t Data;
    uint32_t uiTarget : 11;
    uint32_t eOp : 2;
    uint32_t eType : 3;
    int16_t sStep;
};
}

class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator> {
public:
    Property::Mod* PropertyMods(unsigned int& arCount) const;
};

// src: PC_PDB_2019 0x140043a40
Property::Mod* Container::PropertyMods(unsigned int& arCount) const
{
    return GetData<Property::Mod>(1, arCount);
}

}
}   // namespace ns_BGSMod_Container_PropertyMods

// @f4 0x140043aa0  shared/tesforms/objects/BGSMod_Object.h:110
namespace ns_BGSMod_Attachment_LoadDataT_100_Push {
struct NiAVObject {
    virtual void fn0() {}
    virtual void DeleteThis() {}
    int32_t m_uiRefCount;
};

struct Holder {
    void* pad0;
    NiAVObject* slots[103];
    uint32_t index;
};

void BGSMod_Attachment_LoadDataT_100_Push(Holder* self, NiAVObject* apObject)
{
    uint32_t idx = self->index;
    NiAVObject** slot = &self->slots[idx];
    ++self->index;
    NiAVObject* old = *slot;
    if (old == apObject)
        return;
    if (apObject)
        _InterlockedIncrement((long*)&apObject->m_uiRefCount);
    *slot = apObject;
    if (!old)
        return;
    if (_InterlockedDecrement((long*)&old->m_uiRefCount) != 0)
        return;
    old->DeleteThis();
}
}   // namespace ns_BGSMod_Attachment_LoadDataT_100_Push

// @f4 0x140043ae0  shared/tesforms/character/BGSBodyPart.h:161
namespace ns_BGSBodyPart_QActorValue {
// Object holding a pointer at +0x100.
class ActorValueInfo;
struct BGSBodyPart {
    uint8_t unk000[0x100];
    ActorValueInfo* Data_pActorValue;

    const ActorValueInfo* BGSBodyPart_QActorValue();
};

// Returns the pointer stored at +0x100.
const ActorValueInfo* BGSBodyPart::BGSBodyPart_QActorValue()
{
    return Data_pActorValue;
}
}   // namespace ns_BGSBodyPart_QActorValue

// @f4 0x140043af0  bscore/BSTArray.inl:367
namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_QAllocSize {
// The object this reads from; only the field it returns is known.
struct SlotObject
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

uint32_t BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_QAllocSize(SlotObject* self)
{
    return self->unk10;
}
}   // namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_QAllocSize

// @f4 0x140043b00  shared/formcomponents/BGSMod_Template.h:250
namespace ns_BGSMod_Template_Item_QAltLevelsPerTier {
struct Item {
    uint64_t unk00;
    uint64_t strFullName;
    uint64_t pBuffer;
    uint64_t unk18;
    uint64_t pParentTemplate;
    uint64_t pNameKeywordA;
    uint32_t unk30;
    uint16_t unk34;
    uint8_t cAltLevelsPerTier;
    unsigned int QAltLevelsPerTier();
};

unsigned int Item::QAltLevelsPerTier() {
    return cAltLevelsPerTier;
}
}   // namespace ns_BGSMod_Template_Item_QAltLevelsPerTier

// @f4 0x140043b10  shared/tesforms/objects/BGSMod_Object.h:277
namespace ns_BGSMod_Attachment_Mod_QAttachPoint {
    struct Mod { char m_pad[1];
    Mod* QAttachPoint();
};
Mod* Mod::QAttachPoint() { return (Mod*)(this + 0xc0); }
}   // namespace ns_BGSMod_Attachment_Mod_QAttachPoint

// @f4 0x140043b20  shared/formcomponents/BGSMod_Template.h:401
namespace ns_BGSMod_Template_Items_QCount {
// src: reasoned; reads the 32-bit field at 0x18.
uint32_t BGSMod_Template_Items_QCount(uint32_t const* self)
{
    return self[6];
}
}   // namespace ns_BGSMod_Template_Items_QCount

// @f4 0x140043b30  bsmain/bsdatabuffer.h:120
struct S {
    void* ptr;
    uint32_t off;
};

void* BSTDataBuffer_1_BSDataBufferHeapAllocator_QEnd(S* self)
{
    if (self->ptr) {
        return (char*)self->ptr + self->off;
    }
    return nullptr;
}

// @f4 0x140043b50  bsmain/bsdatabuffer.h:120
namespace ns_BSTDataBuffer_2_BSDataBufferHeapAllocator_QEnd {
struct S {
    void* ptr;
    uint32_t off;
};

void* BSTDataBuffer_2_BSDataBufferHeapAllocator_QEnd(S* self)
{
    if (self->ptr) {
        return (char*)self->ptr + self->off;
    }
    return nullptr;
}
}   // namespace ns_BSTDataBuffer_2_BSDataBufferHeapAllocator_QEnd

// @f4 0x140043b70  shared/tesforms/gameplay/BGSDefaultObject.h:58
namespace ns_BGSDefaultObject_QForm {
struct BGSDefaultObject
{
    uint8_t unk00[0x20];
    uint64_t pForm; // 0x20
    uint64_t QForm() const;
};

// Returns the 64-bit field at offset 0x20.
uint64_t BGSDefaultObject::QForm() const
{
    return pForm;
}
}   // namespace ns_BGSDefaultObject_QForm

// @f4 0x140043b80  shared/formcomponents/BGSMod_Template.h:224
namespace ns_BGSMod_Template_Item_QFullNameEditorOnly {
// Class carrying a byte of flags at offset 0x37.

class Item
{
public:
    unsigned char BGSMod_Template_Item_QFullNameEditorOnly();

    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int uiSize;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    char cKeywords;
    char cTierStartLevel;
    char cAltLevelsPerTier;
    unsigned char bit37_0 : 1;
    unsigned char bit37_1 : 1;
};

unsigned char Item::BGSMod_Template_Item_QFullNameEditorOnly()
{
    return bit37_1;
}
}   // namespace ns_BGSMod_Template_Item_QFullNameEditorOnly

// @f4 0x140043b90  bsshader/BSFadeNode.h:111
namespace ns_BSFadeNode_FlattenedGeometryData_QGeometry {
struct FlattenedGeometryData {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
    void* QGeometry();
};

void* FlattenedGeometryData::QGeometry() {
    return &unk10;
}
}   // namespace ns_BSFadeNode_FlattenedGeometryData_QGeometry

// @f4 0x140043ba0  shared/tesforms/character/BGSBodyPart.h:171
struct BGSBodyPart {
    uint64_t NodeName;
    uint64_t TargetName;
    uint64_t HitReactionVariablePrefix;
    uint64_t RuntimeHitReactionData_ChainStart;
    uint64_t RuntimeHitReactionData_ChainEnd;
    uint64_t RuntimeHitReactionData_VariableX;
    uint64_t RuntimeHitReactionData_VariableY;
    uint64_t RuntimeHitReactionData_VariableZ;
    uint64_t PartName;
    uint8_t unk48;
    void* QGoreObjectName();
};

void* BGSBodyPart::QGoreObjectName() {
    return &unk48;
}

// @f4 0x140043bb0  bsmain/bsdatabuffer.h:290
namespace ns_BSTDataBuffer_Block_QID_1 {
struct ByteFlags
{
    char unk00;
    char unk01;
    char unk02;
    unsigned char flags;
};

unsigned char BSTDataBuffer_Block_QID_1(ByteFlags* self)
{
    return self->flags;
}
}   // namespace ns_BSTDataBuffer_Block_QID_1

// @f4 0x140043bc0  bsmain/bsdatabuffer.h:290
namespace ns_BSTDataBuffer_Block_QID_2 {
// Reader of the unsigned byte at offset 3 of the object in rcx.
struct FlagByteHolder
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t flags;
};

uint8_t BSTDataBuffer_Block_QID_2(FlagByteHolder *self)
{
    return self->flags;
}
}   // namespace ns_BSTDataBuffer_Block_QID_2

// @f4 0x140043bd0  bshavok/BSConnectPoint.h:328
namespace ns_BSConnectPoint_ChildOrigin_QID {
// A read-only word at offset 0x28.
struct ChildOrigin
{
    uint64_t unk00;   // 00
    uint64_t unk08;   // 08
    uint64_t m_kName;   // 10
    uint64_t unk18;   // 18
    uint64_t pOrigin;   // 20
    uint32_t uiID;   // 28
    uint32_t QID();
};

uint32_t ChildOrigin::QID()
{
    return uiID;
}
}   // namespace ns_BSConnectPoint_ChildOrigin_QID

// @f4 0x140043be0  bshavok/BSConnectPoint.h:329
namespace ns_BSConnectPoint_ChildOrigin_QIndex {
struct ChildOrigin {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t unk18;
    uint64_t pOrigin;
    uint32_t uiID;
    uint8_t cIndex;
    unsigned int QIndex();
};

unsigned int ChildOrigin::QIndex() {
    return cIndex;
}
}   // namespace ns_BSConnectPoint_ChildOrigin_QIndex

// @f4 0x140043bf0  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_ModelLoader_BSTSingletonSDMOpStaticBuffer_QInstance {
// Global pointer at 0x1458cee90.
extern void* BSTSingletonSDMBase_pinstanceS_ModelLoader;

// Returns the value of that global pointer.
void* BSTSingletonSDM_ModelLoader_BSTSingletonSDMOpStaticBuffer_QInstance()
{
    return BSTSingletonSDMBase_pinstanceS_ModelLoader;
}
}   // namespace ns_BSTSingletonSDM_ModelLoader_BSTSingletonSDMOpStaticBuffer_QInstance

// @f4 0x140043c00  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_ProcessLists_BSTSingletonSDMOpStaticBuffer_QInstance {
extern uint64_t BSTSingletonSDMBase_pinstanceS_ProcessLists;

uint64_t BSTSingletonSDM_ProcessLists_BSTSingletonSDMOpStaticBuffer_QInstance()
{
    return BSTSingletonSDMBase_pinstanceS_ProcessLists;
}
}   // namespace ns_BSTSingletonSDM_ProcessLists_BSTSingletonSDMOpStaticBuffer_QInstance

// @f4 0x140043c10  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_ModelLoader {
extern void* BSTSingletonSDMBase_pinstanceS_ModelLoader;

void* BSTSingletonSDMBase_QInstance_ModelLoader()
{
    return BSTSingletonSDMBase_pinstanceS_ModelLoader;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_ModelLoader

// @f4 0x140043c20  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_ProcessLists {
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;

void* BSTSingletonSDMBase_QInstance_ProcessLists()
{
    return BSTSingletonSDMBase_pinstanceS_ProcessLists;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_ProcessLists

// @f4 0x140043c30  shared/formcomponents/BGSInstanceNamingRulesForm.h:54
namespace ns_BGSInstanceNamingRulesForm_QInstanceNamingRules {
struct BGSInstanceNamingRulesForm
{
    uint8_t unk00[0x8];
    uint64_t pInstanceNamingRules; // 0x08
    uint64_t QInstanceNamingRules() const;
};

// Returns the 64-bit field at offset 0x8.
uint64_t BGSInstanceNamingRulesForm::QInstanceNamingRules() const
{
    return pInstanceNamingRules;
}
}   // namespace ns_BGSInstanceNamingRulesForm_QInstanceNamingRules

// @f4 0x140043c40  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_ModelLoader {
// src: reasoned name

extern unsigned char BSTSingletonSDMBase_pinstanceS_ModelLoader[];

void* BSTSingletonSDMBase_QInstancePtr_ModelLoader()
{
    return BSTSingletonSDMBase_pinstanceS_ModelLoader;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_ModelLoader

// @f4 0x140043c50  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_ProcessLists {
// src: reasoned name

extern unsigned char BSTSingletonSDMBase_pinstanceS_ProcessLists[];

void* BSTSingletonSDMBase_QInstancePtr_ProcessLists()
{
    return BSTSingletonSDMBase_pinstanceS_ProcessLists;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_ProcessLists

// @f4 0x140043c60  bscore/BSTScatterTable.h:1615
// Returns the given object unchanged.
void* BSTScatterTableDefaultKVStorage_BGSKeyword_BGSAttachParentArray_QKey(void* object)
{
    return object;
}

// @f4 0x140043c70  bscore/BSTScatterTable.h:77
namespace ns_BSTScatterTableEntry_QKey_BGSKeyword_BGSAttachParentArray {
// Returns the given object unchanged.
void* BSTScatterTableEntry_QKey_BGSKeyword_BGSAttachParentArray(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BGSKeyword_BGSAttachParentArray

// @f4 0x140043c80  shared/formcomponents/BGSMod_Template.h:234
namespace ns_BGSMod_Template_Item_QLevelMax {
struct Item {
    uint64_t unk00;
    uint64_t strFullName;
    uint64_t pBuffer;
    uint64_t unk18;
    uint64_t pParentTemplate;
    uint64_t pNameKeywordA;
    uint16_t usParent;
    uint8_t cLevelMin;
    uint8_t cLevelMax;
    unsigned int QLevelMax();
};

unsigned int Item::QLevelMax() {
    return cLevelMax;
}
}   // namespace ns_BGSMod_Template_Item_QLevelMax

// @f4 0x140043c90  shared/formcomponents/BGSMod_Template.h:232
namespace ns_BGSMod_Template_Item_QLevelMin {
struct Item {
    uint64_t unk00;
    uint64_t strFullName;
    uint64_t pBuffer;
    uint64_t unk18;
    uint64_t pParentTemplate;
    uint64_t pNameKeywordA;
    uint16_t usParent;
    uint8_t cLevelMin;
    unsigned int QLevelMin();
};

unsigned int Item::QLevelMin() {
    return cLevelMin;
}
}   // namespace ns_BGSMod_Template_Item_QLevelMin

// @f4 0x140043ca0  bscore/bsstring.h:516
namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_QMaxLength {
struct UnkObject {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0A;
};

unsigned int BSStringT_char_1_DynamicMemoryManagementPol_QMaxLength(UnkObject* self) {
    return self->unk0A;
}
}   // namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_QMaxLength

// @f4 0x140043cb0  shared/tesforms/objects/BGSMod_Object.h:300
namespace ns_BGSMod_Attachment_Mod_QModCollection {
// Bit 7 of the flag word at offset 0x10, reported as a byte (0 or 1).
struct Mod {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t iFormFlags;

    bool BGSMod_Attachment_Mod_QModCollection();
};

static_assert(sizeof(Mod) == 0x14, "");

bool Mod::BGSMod_Attachment_Mod_QModCollection() {
    return (uint8_t)((iFormFlags & 0x80u) != 0);
}
}   // namespace ns_BGSMod_Attachment_Mod_QModCollection

// @f4 0x140043cc0  bshavok/BSConnectPoint.h:327
namespace ns_BSConnectPoint_ChildOrigin_QOrigin {
struct ChildOrigin
{
    uint8_t unk00[0x20];
    uint64_t pOrigin; // 0x20
    uint64_t QOrigin() const;
};

// Returns the 64-bit field at offset 0x20.
uint64_t ChildOrigin::QOrigin() const
{
    return pOrigin;
}
}   // namespace ns_BSConnectPoint_ChildOrigin_QOrigin

// @f4 0x140043cd0  shared/formcomponents/BGSMod_Template.h:247
namespace ns_BGSMod_Template_Item_QParentTemplate {
struct Item
{
    uint8_t unk00[0x20];
    uint64_t pParentTemplate; // 0x20
    uint64_t QParentTemplate() const;
};

// Returns the 64-bit field at offset 0x20.
uint64_t Item::QParentTemplate() const
{
    return pParentTemplate;
}
}   // namespace ns_BGSMod_Template_Item_QParentTemplate

// @f4 0x140043ce0  shared/extradata/ExtraDataList.h:1860
namespace ns_ExtraDataList_QReadWriteLock {
struct ExtraDataList {
    uint64_t unk00;
    uint64_t ExtraData_pHead;
    uint64_t ExtraData_ppTail;
    uint64_t ExtraData_pFlags;
    uint8_t unk20;
    void* QReadWriteLock();
};

void* ExtraDataList::QReadWriteLock() {
    return &unk20;
}
}   // namespace ns_ExtraDataList_QReadWriteLock

// @f4 0x140043cf0  bsmain/bsdatabuffer.h:289
namespace ns_BSTDataBuffer_Block_QSize_1 {
unsigned int BSTDataBuffer_Block_QSize_1(const unsigned int* value)
{
    return static_cast<unsigned int>(*value) & 0xffffffu;
}
}   // namespace ns_BSTDataBuffer_Block_QSize_1

// @f4 0x140043d00  bsmain/bsdatabuffer.h:289
namespace ns_BSTDataBuffer_Block_QSize_2 {
unsigned int BSTDataBuffer_Block_QSize_2(const unsigned int* value)
{
    return static_cast<unsigned int>(*value) & 0xffffffu;
}
}   // namespace ns_BSTDataBuffer_Block_QSize_2

// @f4 0x140043d10  bsmain/bsdatabuffer.h:119
namespace ns_BSTDataBuffer_1_BSDataBufferHeapAllocator_QStart {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTDataBuffer_1_BSDataBufferHeapAllocator_QStart(Owner* p) { return p->value; }
}   // namespace ns_BSTDataBuffer_1_BSDataBufferHeapAllocator_QStart

// @f4 0x140043d20  bsmain/bsdatabuffer.h:119
namespace ns_BSTDataBuffer_2_BSDataBufferHeapAllocator_QStart {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTDataBuffer_2_BSDataBufferHeapAllocator_QStart(Owner* p) { return p->value; }
}   // namespace ns_BSTDataBuffer_2_BSDataBufferHeapAllocator_QStart

// @f4 0x140043d30  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSKeyword_BGSAttachParentArray {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_BGSKeyword_BGSAttachParentArray[];

void* BSTScatterTableKernel_QTerminatorAddr_BGSKeyword_BGSAttachParentArray()
{
    return BSTScatterTableKernel_deadbeef_BGSKeyword_BGSAttachParentArray;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSKeyword_BGSAttachParentArray

// @f4 0x140043d40  shared/formcomponents/BGSMod_Template.h:249
namespace ns_BGSMod_Template_Item_QTierStartLevel {
struct Item {
    uint64_t unk00;
    uint64_t strFullName;
    uint64_t pBuffer;
    uint64_t unk18;
    uint64_t pParentTemplate;
    uint64_t pNameKeywordA;
    uint32_t unk30;
    uint8_t cKeywords;
    uint8_t cTierStartLevel;
    unsigned int QTierStartLevel();
};

unsigned int Item::QTierStartLevel() {
    return cTierStartLevel;
}
}   // namespace ns_BGSMod_Template_Item_QTierStartLevel

// @f4 0x140043d50  gamebryo/corelibs/nimain/NiAVObject.h:263
namespace ns_NiAVObject_QTopFadeNode {
struct RuntimeFlagOwner;

// src: reasoned name; extracts bit fourteen from the object's secondary runtime flags.
uint64_t GetSecondaryRuntimeFlag14(const RuntimeFlagOwner* object)
{
    const uint32_t* flags = reinterpret_cast<const uint32_t*>(
        reinterpret_cast<const uint8_t*>(object) + 0x108);
    return (static_cast<uint64_t>(*flags) >> 14) & 1;
}
}   // namespace ns_NiAVObject_QTopFadeNode

// @f4 0x140043d60  bsmain/bsdatabuffer.h:118
namespace ns_BSTDataBuffer_1_BSDataBufferHeapAllocator_QTotalSize {
// Returns the 32-bit value stored after the first pointer in the object.
int BSTDataBuffer_1_BSDataBufferHeapAllocator_QTotalSize(int* object)
{
    return object[2];
}
}   // namespace ns_BSTDataBuffer_1_BSDataBufferHeapAllocator_QTotalSize

// @f4 0x140043d70  bsmain/bsdatabuffer.h:118
namespace ns_BSTDataBuffer_2_BSDataBufferHeapAllocator_QTotalSize {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[8];
    int value;
};

// Reads the object's value field.
int BSTDataBuffer_2_BSDataBufferHeapAllocator_QTotalSize(Owner* p)
{
    return p->value;
}
}   // namespace ns_BSTDataBuffer_2_BSDataBufferHeapAllocator_QTotalSize

// @f4 0x140043d80  shared/tesforms/character/TESRace.h:526
namespace ns_TESRace_QUseSubsegmentDamage {
struct TESRace {
    char m_pad_0x0[0x1d8];
    unsigned Data_uiFlags2;
    unsigned QUseSubsegmentDamage();
};

unsigned TESRace::QUseSubsegmentDamage() { return (Data_uiFlags2 >> 12) & 1; }
}   // namespace ns_TESRace_QUseSubsegmentDamage

// @f4 0x140043d90  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_BGSKeyword_BGSAttachParentArray_QValue {
struct Inner;

struct OffsetHolder
{
    uint64_t unk00;
    Inner*   unk08;
};

Inner** BSTScatterTableDefaultKVStorage_BGSKeyword_BGSAttachParentArray_QValue(OffsetHolder* self)
{
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BGSKeyword_BGSAttachParentArray_QValue

// @f4 0x140043da0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSKeyword_BGSAttachParentArray {
struct Inner;

struct OffsetHolderB
{
    uint64_t unk00;
    Inner*   unk08;
};

Inner** BSTScatterTableEntry_QValue_BGSKeyword_BGSAttachParentArray(OffsetHolderB* self)
{
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSKeyword_BGSAttachParentArray

// @f4 0x140043db0  bscore/BSRandom.h:91
namespace ns_RandomFloat0To1 {
namespace BSRandom
{
    float Float0To1();
}

// src: PC_PDB_2019 0x140043db0
float RandomFloat0To1()
{
    return BSRandom::Float0To1();
}
}   // namespace ns_RandomFloat0To1

// @f4 0x140043dc0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSKeyword_BGSAttachParentArray {
// Element of the hashed array (0x18 bytes).
struct Node {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_BGSKeyword_BGSAttachParentArray();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_uint64(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_BGSObjectInstanceExtra_2(Cls*, Node*, int, Node*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls::BSTScatterTableBase_Rehash_BGSKeyword_BGSAttachParentArray()
{
    uint32_t count = f04;
    Node* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node* data = (Node*)ScrapHeap_Allocate(f18, (uint64_t)cap * sizeof(Node), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC_uint64(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_BGSObjectInstanceExtra_2(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSKeyword_BGSAttachParentArray

// @f4 0x140043f00  game/savegame/buffers/BGSSaveGameBuffer.h:84
namespace ns_BGSSaveGameBuffer_SaveData_uchar {
// The save game buffer type shared with the rest of the save code.
class BGSSaveGameBuffer;

// Byte block behind a save game stream.
struct BGSSaveLoadBuffer
{
    char* pBuffer;
};

// Growing save game buffer: the byte block at 8, capacity at 0x10, write position at 0x14.
struct BGSSaveGameBuffer
{
    void* vftable;
    BGSSaveLoadBuffer Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
    void SaveData(char* data, uint32_t size, uint32_t meta);
};

// Grows the buffer to the requested capacity.
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, uint32_t newSize);

// Writes a block with a data type tag and extra metadata.
void BGSSaveGameBuffer_SaveDataEndian(BGSSaveGameBuffer* buffer, char* data, uint32_t size, uint32_t dataType, uint32_t meta);

// Writes one byte directly, or hands a larger block to the typed writer.
void BGSSaveGameBuffer::SaveData(char* apData, uint32_t auiSize, uint32_t aiUnusuedMetaDataArg)
{
    if (auiSize == 1)
    {
        char value = *apData;
        uint32_t next = iBufferPosition + 1;
        if (next > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(this, next);
        Buffer.pBuffer[iBufferPosition] = value;
        iBufferPosition = next;
    }
    else
    {
        BGSSaveGameBuffer_SaveDataEndian(this, apData, auiSize, 1, aiUnusuedMetaDataArg);
    }
}
}   // namespace ns_BGSSaveGameBuffer_SaveData_uchar

// @f4 0x140043f70  game/savegame/buffers/BGSSaveGameBuffer.h:86
namespace ns_BGSSaveGameBuffer_SaveData_ushort {
    struct BGSSaveGameBuffer { char pad[8]; char* data; uint32_t cap; uint32_t pos;
    void SaveData(void* apData, uint32_t type, uint32_t aiUnusuedMetaDataArg);
};

extern "C" void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* self, uint32_t n);
extern "C" void BGSSaveGameBuffer_SaveDataEndian(BGSSaveGameBuffer* self, void* arg2, uint32_t type, uint32_t n, uint32_t arg5);

void BGSSaveGameBuffer::SaveData(void* apData, uint32_t auiSize, uint32_t aiUnusuedMetaDataArg)
{
    if (auiSize == 2) {
        uint16_t value = *(uint16_t*)apData;
        uint32_t n = pos + auiSize;
        if (n > cap)
            BGSSaveGameBuffer_ExpandBuffer(this, n);
        *(uint16_t*)(data + pos) = value;
        pos = n;
    } else {
        BGSSaveGameBuffer_SaveDataEndian(this, apData, auiSize, 2, aiUnusuedMetaDataArg);
    }
}
}   // namespace ns_BGSSaveGameBuffer_SaveData_ushort

// @f4 0x140043fe0  game/savegame/buffers/BGSSaveGameBuffer.h:88
    struct BGSSaveGameBuffer { char pad[8]; char* data; uint32_t cap; uint32_t pos;
    void SaveData(void* apData, uint32_t type, uint32_t aiUnusuedMetaDataArg);
};

extern "C" void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* self, uint32_t n);
extern "C" void BGSSaveGameBuffer_SaveDataEndian(BGSSaveGameBuffer* self, void* arg2, uint32_t type, uint32_t n, uint32_t arg5);

void BGSSaveGameBuffer::SaveData(void* apData, uint32_t type, uint32_t aiUnusuedMetaDataArg)
{
    if (type == 4) {
        uint32_t value = *(uint32_t*)apData;
        uint32_t n = pos + type;
        if (n > cap)
            BGSSaveGameBuffer_ExpandBuffer(this, n);
        *(uint32_t*)(data + pos) = value;
        pos = n;
    } else {
        BGSSaveGameBuffer_SaveDataEndian(this, apData, type, 4, aiUnusuedMetaDataArg);
    }
}

// @f4 0x140044040  bscore/bsstring.h:717
namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_Set {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
size_t __fastcall DynamicMemoryManagementPol_char_1_Allocate(void* self, size_t minCap, char** outPtr);
void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void __fastcall MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);
}

struct BSString {
    char* data;
    uint16_t len;
    uint16_t cap;

    bool Set(const char* src, size_t maxLen);
};

// Copies up to maxLen characters into a dynamically resized BSStringT buffer.
// src: PC_PDB_2019 0x140044040
bool BSString::Set(const char* apString, size_t auiMaxLen) {
    size_t slen = apString ? strlen(apString) : 0;
    if (!auiMaxLen) {
        auiMaxLen = slen + 1;
    } else {
        ++auiMaxLen;
    }
    char* oldData = data;
    if (auiMaxLen > cap) {
        size_t newCap = DynamicMemoryManagementPol_char_1_Allocate(this, auiMaxLen, &data);
        size_t clamped = static_cast<uint16_t>(newCap <= 0xffff ? newCap : 0xffff);
        cap = static_cast<uint16_t>(clamped);
        if (clamped < auiMaxLen) {
            auiMaxLen = clamped;
        }
    }
    if (auiMaxLen <= slen) {
        slen = auiMaxLen - 1;
    }
    if (data) {
        if (apString) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (apString + slen > data && data + copyCap > apString) {
                    memmove_s(data, copyCap * sizeof(char), apString, slen * sizeof(char));
                } else {
                    memcpy_s(data, copyCap * sizeof(char), apString, slen * sizeof(char));
                }
                data[slen] = 0;
                len = static_cast<uint16_t>(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (auiMaxLen) {
            *data = 0;
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
        if (oldData != data && oldData) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldData, false);
        }
    }
    return slen != 0;
}
}   // namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_Set

// @f4 0x1400441d0  bscore/BSTArray.inl:451
namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_SetAllocSize {
struct BGSMod_Attachment_Mod;  // BGSMod::Attachment::Mod
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BGSMod::Attachment::Mod*, BSScrapArrayAllocator>
struct BGSMod_Attachment_ModPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BGSMod_Attachment_ModPtrArrayScrap::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, sizeof(BGSMod_Attachment_Mod*));
}
}   // namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_SetAllocSize

// @f4 0x140044220  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSObjectInstanceExtra_2 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSKeyword_BGSAttachParentArray(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BGSObjectInstanceExtra_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSKeyword_BGSAttachParentArray(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSObjectInstanceExtra_2

// @f4 0x140044370  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSObjectInstanceExtra(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSKeyword_BGSAttachParentArray(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSObjectInstanceExtra_2(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSObjectInstanceExtra(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BGSKeyword_BGSAttachParentArray(map);
}

// @f4 0x140044460  bscore/BSTArray.inl:380
namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_SetSize {
struct BGSMod_Attachment_Mod;  // BGSMod::Attachment::Mod
class ScrapHeap;

// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BGSMod::Attachment::Mod*, BSScrapArrayAllocator>
struct BGSMod_Attachment_ModPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BGSMod_Attachment_ModPtrArrayScrap::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSScrapArrayAllocator_Allocate(this, aiNewSize, sizeof(BGSMod_Attachment_Mod*));
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(BGSMod_Attachment_Mod*));
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_SetSize

// @f4 0x140044570  bsmain/bsdatabuffer.h:369
namespace ns_BSTDataBuffer_1_BSDataBufferHeapAllocator_AllocateBlock {

template <unsigned int BlockCount, class Allocator>
class BSTDataBuffer {
    struct Block {
        unsigned int size : 24;
        unsigned int id : 8;
    };

    enum { unused = 0xff };

    char* pBuffer;
    unsigned int uiSize;

    Block* Blocks() const
    {
        return pBuffer ? reinterpret_cast<Block*>(pBuffer + uiSize) : 0;
    }

    Block* FindBlock(unsigned char id, unsigned int& offset) const
    {
        Block* block = Blocks();
        if (block) {
            unsigned int size = 0;
            for (unsigned int i = 0; i < BlockCount; ++i, ++block) {
                if (block->id == id) {
                    offset = size;
                    return block;
                }
                if (block->id == unused)
                    break;
                size += block->size;
            }
        }
        offset = 0;
        return 0;
    }

    char* _AllocateBlock(unsigned char aucID, unsigned int auiSize);
};

// src: PC_PDB_2019 0x140044570
template <>
char* BSTDataBuffer<1, BSDataBufferHeapAllocator>::_AllocateBlock(unsigned char aucID, unsigned int auiSize)
{
    unsigned int offset;
    // The existing-ID lookup does not prevent allocation in the release build.
    FindBlock(aucID, offset);
    Block* block = FindBlock(unused, offset);
    // Q14: Keep the prospective address as the result until the capacity check.
    char* result = 0;
    if (block) {
        result = pBuffer + offset;
        if (result + auiSize <= reinterpret_cast<char*>(Blocks())) {
            block->size = auiSize;
            block->id = aucID;
        } else {
            result = 0;
        }
    }
    return result;
}
}   // namespace ns_BSTDataBuffer_1_BSDataBufferHeapAllocator_AllocateBlock

// @f4 0x140044640  bsmain/bsdatabuffer.h:306
namespace ns_BSTDataBuffer_1_BSDataBufferHeapAllocator_AllocateBuffer {
// Source: disassembly of 0x140044640 + PC_PDB_2019 layouts of BSTDataBuffer<1,BSDataBufferHeapAllocator>, its Block and
// BSDataBufferHeapAllocator, PC_PDB_2019 parameter name auiSize; MemoryManager from the shared MemoryManager.h.

// src: PC_PDB_2019 BSDataBufferHeapAllocator (1 byte, 2 methods)
class BSDataBufferHeapAllocator {
public:
    // src: reasoned (heap allocation seen in disasm 0x140044640)
    static void* Allocate(unsigned int auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
};

// src: PC_PDB_2019 BSTDataBuffer<1,BSDataBufferHeapAllocator> (16 bytes)
template <unsigned int N, class Allocator>
class BSTDataBuffer {
public:
    // src: PC_PDB_2019 BSTDataBuffer<1,BSDataBufferHeapAllocator>::Block (4 bytes)
    class Block {
    public:
        // src: reasoned (end marker written by _AllocateBuffer, disasm 0x140044640)
        Block(unsigned char aucID, unsigned int auiSize) : uiSize(auiSize), ucID(aucID) {}

        unsigned int uiSize : 24;
        unsigned int ucID : 8;
    };

    // src: PC_PDB_2019 BSTDataBuffer::QEnd (body read from the disasm of the <2> copy)
    Block* QEnd() const { return pBuffer ? reinterpret_cast<Block*>(pBuffer + uiSize) : 0; }

private:
    void _AllocateBuffer(unsigned int auiSize);

    char* pBuffer;
    unsigned int uiSize;
};

template <unsigned int N, class Allocator>
void BSTDataBuffer<N, Allocator>::_AllocateBuffer(unsigned int auiSize)
{
    if (auiSize) {
        unsigned int uiAllocSize = auiSize + N * sizeof(Block);  // Q14: total size taken first (instruction order)
        uiSize = auiSize;
        pBuffer = static_cast<char*>(Allocator::Allocate(uiAllocSize));
        Block* pEnd = QEnd();
        Block kEnd(0xFF, 0);  // Q14: end marker built once and copied (one dword store)
        for (unsigned int i = 0; i < N; ++i)
            new (&pEnd[i]) Block(kEnd);
    }
}

// src: PC_PDB_2019 0x140044640
template void BSTDataBuffer<1, BSDataBufferHeapAllocator>::_AllocateBuffer(unsigned int);
}   // namespace ns_BSTDataBuffer_1_BSDataBufferHeapAllocator_AllocateBuffer

// @f4 0x1429a25b0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSObjectInstanceExtra {
extern float DEG_1_BGSObjectInstanceExtra;
extern float DEG_15_BGSObjectInstanceExtra;

// Derives one global setting from another at startup.
void init_DEG_15_BGSObjectInstanceExtra()
{
    DEG_15_BGSObjectInstanceExtra = DEG_1_BGSObjectInstanceExtra * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSObjectInstanceExtra

// @f4 0x1429a25d0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSObjectInstanceExtra {
extern float DEG_TO_RAD_BGSObjectInstanceExtra;
extern float DEG_1_BGSObjectInstanceExtra;

void init_DEG_1_BGSObjectInstanceExtra()
{
    DEG_1_BGSObjectInstanceExtra = DEG_TO_RAD_BGSObjectInstanceExtra;
}
}   // namespace ns_init_DEG_1_BGSObjectInstanceExtra

// @f4 0x1429a25f0  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSObjectInstanceExtra {
extern unsigned char EmptyIdentifierSC_BGSObjectInstanceExtra[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSObjectInstanceExtra()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSObjectInstanceExtra, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSObjectInstanceExtra

// @f4 0x1429a2600  shared/extradata/BGSObjectInstanceExtra.cpp:93
namespace ns_init_bWarnOnRemoveInvalidMod {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bWarnOnRemoveInvalidMod;   // INISetting "bWarnOnRemoveInvalidMod:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bWarnOnRemoveInvalidMod();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bWarnOnRemoveInvalidMod:General": registers it with the INISettingCollection.
// src: STRING "bWarnOnRemoveInvalidMod:General" (the key of the setting at bWarnOnRemoveInvalidMod)
void InitINISetting_bWarnOnRemoveInvalidMod_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bWarnOnRemoveInvalidMod);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bWarnOnRemoveInvalidMod);
}
}   // namespace ns_init_bWarnOnRemoveInvalidMod

// @f4 0x1429a2660  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSObjectInstanceExtra {
extern float fHk2BSScaleSC_BGSObjectInstanceExtra;
extern float fBS2HkScaleSC_BGSObjectInstanceExtra;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSObjectInstanceExtra()
{
    fBS2HkScaleSC_BGSObjectInstanceExtra = 1.0f / fHk2BSScaleSC_BGSObjectInstanceExtra;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSObjectInstanceExtra

// @f4 0x1429a2680  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSObjectInstanceExtra {
extern float DEG_15_BGSObjectInstanceExtra;
extern float fMaxAngleToConsiderForwardC_BGSObjectInstanceExtra;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSObjectInstanceExtra()
{
    fMaxAngleToConsiderForwardC_BGSObjectInstanceExtra = DEG_15_BGSObjectInstanceExtra;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSObjectInstanceExtra

// @f4 0x1429a26a0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSObjectInstanceExtra {
extern float DEG_15_BGSObjectInstanceExtra;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSObjectInstanceExtra;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSObjectInstanceExtra()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSObjectInstanceExtra = DEG_15_BGSObjectInstanceExtra;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSObjectInstanceExtra

// @f4 0x1429a26c0  bspathfinding/MovementDefines.h:205
extern float DEG_1_BGSObjectInstanceExtra;
extern float fSmallAngleS_BGSObjectInstanceExtra;

void init_Movement_Constants_fSmallAngleS_BGSObjectInstanceExtra()
{
    fSmallAngleS_BGSObjectInstanceExtra = DEG_1_BGSObjectInstanceExtra;
}

// @f4 0x1429a26e0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSObjectInstanceExtra {
extern float DEG_1_BGSObjectInstanceExtra;
extern float fSmallAngleSpeedS_BGSObjectInstanceExtra;

void init_Movement_Constants_fSmallAngleSpeedS_BGSObjectInstanceExtra()
{
    fSmallAngleSpeedS_BGSObjectInstanceExtra = DEG_1_BGSObjectInstanceExtra;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSObjectInstanceExtra

// @f4 0x1429a2700  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSObjectInstanceExtra {
extern "C" float fBS2HkScaleSC_BGSObjectInstanceExtra;
extern "C" float vBS2HkScaleSC_BGSObjectInstanceExtra;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSObjectInstanceExtra;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSObjectInstanceExtra;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSObjectInstanceExtra()
{
    float v = fBS2HkScaleSC_BGSObjectInstanceExtra;
    vBS2HkScaleSC_BGSObjectInstanceExtra = v;
    vBS2HkScaleSC_m128_f32_1_BGSObjectInstanceExtra = v;
    vBS2HkScaleSC_m128_f32_2_BGSObjectInstanceExtra = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSObjectInstanceExtra

// @f4 0x1429a2730  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSObjectInstanceExtra {
extern "C" float fHk2BSScaleSC_BGSObjectInstanceExtra;
extern "C" float vHk2BSScaleSC_BGSObjectInstanceExtra;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSObjectInstanceExtra;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSObjectInstanceExtra;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSObjectInstanceExtra()
{
    float v = fHk2BSScaleSC_BGSObjectInstanceExtra;
    vHk2BSScaleSC_BGSObjectInstanceExtra = v;
    vHk2BSScaleSC_m128_f32_1_BGSObjectInstanceExtra = v;
    vHk2BSScaleSC_m128_f32_2_BGSObjectInstanceExtra = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSObjectInstanceExtra

// @f4 0x142b52660
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSObjectInstanceExtra {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSObjectInstanceExtra

// @f4 0x142b52700
namespace ns_atexit_bWarnOnRemoveInvalidMod {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bWarnOnRemoveInvalidMod:General".
extern SettingT<INISettingCollection> bWarnOnRemoveInvalidMod;

// Exit-time destructor of the INI setting "bWarnOnRemoveInvalidMod:General".  src: STRING "bWarnOnRemoveInvalidMod:General" (the setting's key)
void DestroyINISetting_bWarnOnRemoveInvalidMod_General()
{
    bWarnOnRemoveInvalidMod.~SettingT();
}
}   // namespace ns_atexit_bWarnOnRemoveInvalidMod
