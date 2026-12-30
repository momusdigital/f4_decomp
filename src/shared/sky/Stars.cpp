// Functions of shared/sky/Stars in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "types/SkyObject.h"
#include "types/Stars.h"

// @f4 0x140658e20  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int Stars_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x140658e80  bsmain/Setting.h:728
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int Stars_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}

// @f4 0x140658ec0  shared/sky/Stars.cpp:54
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned int u18;
};
extern void* Stars_vftable[];
void SkyObject_ctor(Object* apThis);

Object* Stars_ctor(Object* apThis)
{
	SkyObject_ctor(apThis);
	apThis->pVtable = Stars_vftable;
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}

// @f4 0x140658fc0  shared/sky/Stars.cpp:76
void SkyObject_InitSkyObj();

void Stars_Init(void)
{
    SkyObject_InitSkyObj();
    return;
}

// @f4 0x1406593e0  shared/sky/Stars.cpp:90
// Stars geometry handle shared with the model database.
extern unsigned char hStars[];

// Releases the model handle before a new request. // src: PDB 1.10.155
extern void BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(void* aHandle, void* aValue);

// BSModelDB::Request: filename, destination handle, arguments, full path flag. // src: PDB 1.10.155
extern void BSModelDB_Request(const char* aFilename, void* aHandle, void* aArgs, unsigned int aFullPath);

struct NiNode;



// NiNode layout up to the object flags and the detach virtual. // src: PDB 1.10.155
struct NiNode
{
    void* VTable;
    char Reserved[0x100];
    unsigned __int64 Flags;
};

// Vtable slots used by NiNode for detaching a child. // src: PDB 1.10.155
struct NiNodeVTable
{
    char Slots[0x1E8];
    void (*DetachChild_2)(NiNode* aParent, NiNode* aChild);
};

// Arguments passed to the model database request. // src: PDB 1.10.155
// The request header zeroes one 64-bit word; the following flag byte is
// updated in place by the database request.
struct ModelRequestArgs
{
    unsigned __int64 eLODFadeMult;
};

struct ModelRequestFlags
{
    unsigned __int64 eLODFadeMult;
    unsigned char Flags;
};

// Stars::LoadGeometry // src: PDB 1.10.155
void Stars::LoadGeometry(const char* apFilename)
{
    if (apFilename != nullptr && *apFilename != 0)
    {
        BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(hStars, nullptr);

        ModelRequestArgs args = {};
        ModelRequestFlags* request = (ModelRequestFlags*)&args;
        request->Flags = (request->Flags & 0xED) | 0x2D;

        BSModelDB_Request(apFilename, hStars, &args, 1);

        spRoot->Flags |= 0x20;

        NiNode* root = spRoot;
        NiNode* stars = spStars;
        ((NiNodeVTable*)root->VTable)->DetachChild_2(root, stars);
    }
    else
    {
        spRoot->Flags &= ~0x20ull;
    }
}

// @f4 0x140659480  shared/sky/Stars.cpp:68
class Stars_UnloadGeometry_Node {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void DetachChild(Stars_UnloadGeometry_Node* child);

    uint32_t refCount;
};

struct Stars_UnloadGeometry_Holder {
    void* vtable;
    Stars_UnloadGeometry_Node* root;
    Stars_UnloadGeometry_Node* child;

    void Stars_UnloadGeometry();
};

// Detaches the held child from the root node, then drops the holder's reference to it.
void Stars_UnloadGeometry_Holder::Stars_UnloadGeometry()
{
    if (root) {
        root->DetachChild(child);
    }
    Stars_UnloadGeometry_Node* held = child;
    if (held) {
        child = 0;
        if (_InterlockedDecrement((long*)&held->refCount) == 0) {
            held->DeleteThis();
        }
    }
}

// @f4 0x1406594e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Stars_lambda_7b0f98a4_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool Stars_lambda_7b0f98a4_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_Stars_lambda_7b0f98a4_operator_call

// @f4 0x140659560  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Stars_lambda_68c345a7_operator_call {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(__int64, __int64, int);

// <lambda_68c345a7a5b42f6955e45eadc4a08a68>::operator()  // src: PDB 1.10.155
bool Stars_lambda_68c345a7_operator_call(unsigned int* aHandle, __int64* aEntry)
{
    __int64 entry = *aEntry;
    if (entry)
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((__int64)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, *aHandle);
    return false;
}
}   // namespace ns_Stars_lambda_68c345a7_operator_call

// @f4 0x1406595f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Stars_lambda_20250c25_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool Stars_lambda_20250c25_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_Stars_lambda_20250c25_operator_call

// @f4 0x140659640  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Stars_lambda_20250c25_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1406596c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Stars_lambda_bb4f09b5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool Stars_lambda_bb4f09b5_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Stars_lambda_bb4f09b5_operator_call

// @f4 0x1406596e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Stars_lambda_bb4f09b5_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool Stars_lambda_bb4f09b5_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Stars_lambda_bb4f09b5_helper_func_cdecl

// @f4 0x140659740
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void Stars_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* Stars_scalar_deleting_dtor(void* object, uint32_t flags)
{
    Stars_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1429db8b0  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Stars();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Stars() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Stars);
}

// @f4 0x1429db8e0  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Stars(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429db8f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Stars {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Stars;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Stars(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Stars);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Stars

// @f4 0x1429db900  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Stars {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Stars;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Stars(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Stars);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Stars

// @f4 0x1429db910  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_Stars[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Stars()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Stars, 0);
}

// @f4 0x1429dbae0  shared/sky/Stars.cpp:49
namespace ns_init_hStars {
void atexit_hStars();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_hStars()
{
    atexit_atonexit(atexit_hStars);
}
}   // namespace ns_init_hStars

// @f4 0x142b71550
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Stars {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Stars()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Stars

// @f4 0x142b715b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Stars {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Stars()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Stars

// @f4 0x142b715c0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Stars()
{
}

// @f4 0x142b716d0
namespace ns_atexit_hStars {
struct EntryQueue {
    void BSResource_EntryQueue_Push_NiNode(void* apEntry);
};

struct EntryDB {
    uint8_t pad0[0x8b700];
    uint32_t uiQueueIndex;
};

extern EntryDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern void* hStars;

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* apEntry);

void atexit_hStars()
{
    void* pEntry = hStars;
    if (pEntry) {
        EntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry)) {
            uint32_t uiPrev = pDB->uiQueueIndex + 511;
            uint64_t uiSlot = uiPrev ^ (uiPrev & ~511u);
            ((EntryQueue*)&((void**)pDB)[uiSlot + uiSlot * 2 + 69856])[0].BSResource_EntryQueue_Push_NiNode(pEntry);
        }
    }
}
}   // namespace ns_atexit_hStars
