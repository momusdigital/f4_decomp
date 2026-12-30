// Functions of shared/sky/Clouds in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/EntryBase.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"

// @f4 0x140645920  bsmain/Setting.h:704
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

int Clouds_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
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

// @f4 0x140645980  bsmain/Setting.h:728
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
int Clouds_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}

// @f4 0x140646600  shared/sky/Clouds.cpp:236
// addr: 0x140646600
// src: PC_PDB_2019 0x140646600
// src: reasoned layout
// Clouds::ClearTransTextures
//
// Give back the transparency texture of every active cloud layer: drop the
// texture database handle, release the layer's texture pointer and reset the
// transparency slot of the shader property of the layer's geometry.

// One recycle queue of the texture entry database.
struct EntryQueue
{
    void* pFirst;    // 0x00
    void* pLast;     // 0x08
    void* pEnd;      // 0x10
};

// The texture entry database: its ring of recycle queues and the index of the
// current queue.
struct EntryDB
{
    uint8_t aucUnk00[0x22700];
    EntryQueue aQueues[64];   // 0x22700
    uint32_t uiQueueIndex;              // 0x22d00
};

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase* apEntry);
void BSResource_EntryQueue_Push_NiTexture(EntryQueue* apQueue, EntryBase* apEntry);

extern EntryDB* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

// A reference-counted engine object.
class NiRefObject
{
public:
    virtual void Unused00();     // 0x00
    virtual void DeleteThis();   // 0x08

    void DecRef()
    {
        uint32_t uiNewCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiNewCount == 0)
            DeleteThis();
    }

    long m_uiRefCount;           // 0x08
};

// A counted texture pointer.
struct TexturePointer
{
    void SetNull()
    {
        if (m_pObject != 0)
        {
            NiRefObject* pObject = m_pObject;
            m_pObject = 0;
            pObject->DecRef();
        }
    }

    NiRefObject* m_pObject;
};

// A texture database handle: the entry it holds and the release path that
// hands the entry back to the previous recycle queue of the database.
struct TransTextureHandle
{
    void Release()
    {
        EntryBase* pEntry = m_pEntry;
        if (pEntry != 0)
        {
            m_pEntry = 0;
            EntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 63;
                uiPrev = ((uiPrev & 63) ? uiPrev : uiPrev) & 63;
                BSResource_EntryQueue_Push_NiTexture(&pDB->aQueues[uiPrev], pEntry);
            }
        }
    }

    EntryBase* m_pEntry;    // 0x00
};

// The shader property of a cloud layer: the transparency texture it shows and
// the slot that texture was bound to.
struct ShaderProperty
{
    uint8_t aucUnk00[0x88];
    TexturePointer spTexture;     // 0x88
    uint8_t aucUnk90[0x10];
    uint32_t uiTextureSlot;                 // 0xa0
};

// A cloud layer's geometry.
struct Geometry
{
    uint8_t aucUnk00[0x138];
    ShaderProperty* pShaderProperty;  // 0x138
};

class LocalClouds
{
public:
    void Clouds_ClearTransTextures();

    uint8_t aucUnk00[0x10];                             // 0x000
    Geometry* spClouds[32];                   // 0x010
    TransTextureHandle hTransTexture[32];     // 0x110
    TexturePointer spTransTexture[32];        // 0x210
    float pColors[32][3];                               // 0x310
    float fAlpha[32];                                   // 0x490
    uint16_t usNumLayers;                               // 0x510
    bool bForceUpdate;                                  // 0x512
};

void LocalClouds::Clouds_ClearTransTextures()
{
    for (int i = 0; i < usNumLayers; i++)
    {
        hTransTexture[i].Release();
        spTransTexture[i].SetNull();

        Geometry* pGeometry = spClouds[i];
        if (pGeometry != 0)
        {
            ShaderProperty* pShaderProperty = pGeometry->pShaderProperty;
            pShaderProperty->spTexture.SetNull();
            pShaderProperty->uiTextureSlot = 0;
        }
    }
}

// @f4 0x140646950  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Clouds_lambda_ffe0791a_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool Clouds_lambda_ffe0791a_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_Clouds_lambda_ffe0791a_operator_call

// @f4 0x1406469d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Clouds_lambda_0fb60b51_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool Clouds_lambda_0fb60b51_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_Clouds_lambda_0fb60b51_operator_call

// @f4 0x140646a60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Clouds_lambda_4fa8d12b_operator_call {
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

bool Clouds_lambda_4fa8d12b_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_Clouds_lambda_4fa8d12b_operator_call

// @f4 0x140646ab0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Clouds_lambda_4fa8d12b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Clouds_lambda_4fa8d12b_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_Clouds_lambda_4fa8d12b_helper_func_cdecl

// @f4 0x140646b30  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool Clouds_lambda_c973a2c3_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x140646b50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Clouds_lambda_c973a2c3_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool Clouds_lambda_c973a2c3_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Clouds_lambda_c973a2c3_helper_func_cdecl

// @f4 0x140646bc0
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void Clouds_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* Clouds_scalar_deleting_dtor(void* object, uint32_t flags)
{
    Clouds_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x140646db0  bsshader/shaders/BSSkyShaderProperty.h:71
extern "C" void BSSkyShaderProperty_SetTexture(void* self, uint32_t index, void* value)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    void** slot = reinterpret_cast<void**>(base + 0x80 + static_cast<uint64_t>(index) * 8);
    void* old = *slot;
    if (old == value) {
        return;
    }
    if (value != nullptr) {
        _InterlockedIncrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(value) + 8));
    }
    *slot = value;
    if (old != nullptr) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(old) + 8)) == 0) {
            void** vtable = *reinterpret_cast<void***>(old);
            reinterpret_cast<void(*)(void*)>(vtable[1])(old);
        }
    }
}

// @f4 0x140646df0  bsshader/shaders/BSSkyShaderProperty.h:63
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void BSFixedString_operator_assign(void*);

void BSSkyShaderProperty_SetTextureFile(Object* apArg1)
{
    BSFixedString_operator_assign(&apArg1->m98);
}

// @f4 0x140646e00  shared/sky/Clouds.h:56
struct RefCountedObject
{
    virtual void Unk00();
    virtual void Release();

    long refCount;
};

struct SlotTable
{
    uint8_t unk00[0x10];
    RefCountedObject* slots[0x20];
};

void Clouds_ZeroGeo(SlotTable* table)
{
    for (int i = 0; i < 0x20; ++i)
    {
        RefCountedObject* object = table->slots[i];
        if (object != 0)
        {
            table->slots[i] = 0;
            long count0 = _InterlockedDecrement(&object->refCount);
            if (count0 == 0)
                object->Release();
        }
    }
}

// @f4 0x1429da230  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Clouds();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Clouds() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Clouds);
}

// @f4 0x1429da260  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Clouds(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429da270  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Clouds {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Clouds;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Clouds(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Clouds);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Clouds

// @f4 0x1429da280  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Clouds {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Clouds;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Clouds(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Clouds);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Clouds

// @f4 0x1429da290  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_Clouds[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Clouds()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Clouds, 0);
}

// @f4 0x142b70890
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142b708f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Clouds {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Clouds()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Clouds

// @f4 0x142b70900
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Clouds {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Clouds()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Clouds
