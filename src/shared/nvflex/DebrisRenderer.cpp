// Functions of shared/nvflex/DebrisRenderer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/ManagedObject.h"
#include "shared/OwnedRef.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "NiAVObject.h"
#include "shared/NiRefObj.h"
#include "types/TESObjectCELL.h"

// @f4 0x140266160  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* DebrisRenderer_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x140266180  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool DebrisRenderer_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::DebrisRenderer_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1402661c0  shared/nvflex/DebrisRenderer.cpp:38
namespace ns_NVFlex_DebrisRenderer_ctor {
// NiRefObject vtable.  src: RTTI (??_7NiRefObject@@6B@)
extern "C" char NiRefObject_vftable[];

// DebrisRenderer vtable.  src: RTTI (??_7DebrisRenderer@NVFlex@@6B@)
extern "C" char NVFlex_DebrisRenderer_vftable[];

// The renderer's data table.  src: reasoned name
extern "C" char BSTScatterTableKernel_deadbeef_DebrisNode[];

// The global live-object counter.  src: reasoned name
extern "C" volatile long NiRefObject_ms_uiObjects;

#pragma pack(push, 4)
// The debris renderer.  src: RTTI (DebrisRenderer@NVFlex)
struct DebrisRenderer {
    void* m_pVTable;        // +0x00
    uint32_t m_uField08;    // +0x08
    uint8_t m_pad00c[0x10];
    uint64_t m_uField1c;    // +0x1c
    uint32_t m_uField24;    // +0x24
    void* m_pField28;       // +0x28
    uint8_t m_pad030[8];
    uint64_t m_uField38;    // +0x38
    void* m_pField40;       // +0x40
};
#pragma pack(pop)

// Constructs the debris renderer.  src: RTTI (DebrisRenderer@NVFlex)
DebrisRenderer* NVFlex_DebrisRenderer_ctor(DebrisRenderer* self, void* sim)
{
    void** pVTable = &self->m_pVTable;
    *pVTable = NiRefObject_vftable;
    self->m_uField08 = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);

    *pVTable = NVFlex_DebrisRenderer_vftable;
    self->m_uField1c = 0;

    void** pField28 = &self->m_pField28;
    *pField28 = BSTScatterTableKernel_deadbeef_DebrisNode;

    self->m_uField24 = 0;
    self->m_uField38 = 0;
    self->m_pField40 = sim;
    return self;
}
}   // namespace ns_NVFlex_DebrisRenderer_ctor

// @f4 0x140266210  shared/nvflex/DebrisRenderer.cpp:45
namespace ns_NVFlex_DebrisRenderer_dtor {
struct NiRefObject {
    virtual void s0();
    virtual void s1();
};

extern unsigned char NiRefObject_vftable_global[];
extern unsigned char NVFlex_DebrisRenderer_vftable_global[];
extern unsigned char bNVFlexInstanceDebris_uValue_str[];
extern unsigned char MemoryManager_Instance_cbuffer_global[];
extern unsigned char MemoryManager_Instance_uiinitFence_global[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData_global[];
extern unsigned char TaskQueueInterface_pInstance_global[];
extern unsigned char NiRefObject_ms_uiObjects_global[];
void BSTScatterTableBase_dtor_DebrisNode(__int64);
void TaskQueueInterface_QueueNodeDetach(__int64, __int64);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);
void BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(__int64, __int64);

__int64 NVFlex_DebrisRenderer_dtor(__int64 self)
{
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    unsigned int v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1026;
    __int64 v1027;
    __int64 v1041;
    __int64 v1056;
    __int64 v1058;
    __int64 v1059;
    __int64 v1073;
    unsigned int v1074;
    __int64 v1075;
    __int64 v1091;
    __int64 v1105;
    __int64 t11;
    int t13;
    __int64 t24;
    v1005 = (__int64)((__int64)NVFlex_DebrisRenderer_vftable_global);
    v1006 = (__int64)((__int64)(self));
    *(__int64*)((char*)((__int64)(self))) = (__int64)(v1005);
    if ((unsigned char)(*(unsigned char*)bNVFlexInstanceDebris_uValue_str) == (unsigned char)0) {
        v1007 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 56));
        v1008 = (unsigned int)((unsigned int)0);
        if (v1007 != (__int64)0) {
            v1009 = (unsigned int)(*(int*)((char*)((__int64)(self)) + 28));
            if (v1009 != (unsigned int)0) {
                v1010 = (__int64)(v1007 + (__int64)8);
                do {
                    v1009 = (unsigned int)(v1009 - (unsigned int)1);
                    if ((__int64)*(__int64*)((char*)(v1010) + 8) != v1008) {
                        v1011 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData_global));
                        if (v1011 != (__int64)0) {
                            v1012 = (__int64)(*(__int64*)((char*)(v1010)));
                            BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject((__int64)(v1011), (__int64)(v1012));
                        }
                        v1026 = (__int64)(*(__int64*)((char*)(v1010)));
                        v1027 = (__int64)((__int64)(*(__int64*)TaskQueueInterface_pInstance_global));
                        TaskQueueInterface_QueueNodeDetach((__int64)(v1027), (__int64)(v1026));
                        v1041 = (__int64)(*(__int64*)((char*)(v1010)));
                        *(__int64*)((char*)(v1010) + 8) = (__int64)(v1008);
                        if (v1041 != (__int64)0) {
                            t11 = (__int64)((__int64)&*(int*)((char*)(v1041) + 8));
                            t13 = (int)_InterlockedDecrement((long*)(t11));
                            if (t13 == (int)0) {
                                (*(__int64*)((char*)(v1041)));
                                ((NiRefObject*)(v1041))->s1();
                            }
                        }
                    }
                    v1010 = (__int64)(v1010 + (__int64)24);
                } while (v1009 != (unsigned int)0);
            }
            v1056 = (__int64)(*(__int64*)((char*)(v1006) + 56));
            if ((int)(*(int*)MemoryManager_Instance_uiinitFence_global) != (int)2) {
                v1058 = (__int64)((__int64)MemoryManager_Instance_uiinitFence_global);
                v1059 = (__int64)((__int64)MemoryManager_Instance_cbuffer_global);
                MemoryManager_UpdateInitState((__int64)(v1059), (__int64)(v1058));
            }
            v1073 = (__int64)((__int64)MemoryManager_Instance_cbuffer_global);
            v1074 = (unsigned int)((unsigned int)0);
            v1075 = (__int64)(v1056);
            MemoryManager_Deallocate((__int64)(v1073), (__int64)(v1075), (int)((int)(v1074)));
            *(int*)((char*)(v1006) + 28) = (int)((unsigned int)(v1008));
            *(__int64*)((char*)(v1006) + 56) = (__int64)(v1008);
        } else {
            *(int*)((char*)((__int64)(self)) + 28) = (int)((unsigned int)(v1008));
        }
        *(int*)((char*)(v1006) + 32) = (int)0;
        *(int*)((char*)(v1006) + 36) = (int)0;
    }
    v1091 = (__int64)(v1006 + (__int64)24);
    BSTScatterTableBase_dtor_DebrisNode((__int64)(v1091));
    v1105 = (__int64)((__int64)NiRefObject_vftable_global);
    *(__int64*)((char*)(v1006)) = (__int64)(v1105);
    t24 = (__int64)((__int64)NiRefObject_ms_uiObjects_global);
    _InterlockedDecrement((long*)(t24));
    return (__int64)(v1105);
}
}   // namespace ns_NVFlex_DebrisRenderer_dtor

// @f4 0x140266330  shared/nvflex/DebrisRenderer.cpp:63
// Does nothing (an empty override or callback).
void NVFlex_DebrisRenderer_BeginUpdateDebris()
{
}

// @f4 0x140266760  shared/nvflex/DebrisRenderer.cpp:121
struct RuntimeType
{
    const char* name;
    const RuntimeType* parent;
};

struct SceneObject
{
    virtual void Destroy();
    virtual void Delete();
    virtual const RuntimeType* GetType() const;
};

struct ObjectEvent
{
    void* source;
    void* target;
    void* eventData;
    uint64_t eventId;
    uint64_t eventFlags;
    SceneObject* object;
};

extern const RuntimeType NVFlex_DebrisNode_ms_RTTI;
void NVFlex_DebrisNode_DetachRigidBody(SceneObject* object, ObjectEvent* event);

void NVFlex_DebrisRenderer_RemoveDebris(void*, ObjectEvent* event)
{
    SceneObject* object = event->object;
    if (object)
    {
        for (const RuntimeType* type = object->GetType(); type; type = type->parent)
        {
            if (type == &NVFlex_DebrisNode_ms_RTTI)
            {
                NVFlex_DebrisNode_DetachRigidBody(object, event);
                break;
            }
        }
    }
}

// @f4 0x1402667d0  shared/nvflex/DebrisRenderer.cpp:134
// Does nothing (an empty override or callback).
void NVFlex_DebrisRenderer_EndUpdateDebris()
{
}

// @f4 0x1402667e0  shared/nvflex/DebrisRenderer.cpp:49
namespace ns_DebrisRenderer_lambda_3633d308_operator_call {
struct Arg2;

struct Arg2
{
	unsigned __int64 u0;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
extern unsigned __int64 TaskQueueInterface_pInstance;
void BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(unsigned __int64, unsigned __int64);
void TaskQueueInterface_QueueNodeDetach(unsigned __int64, unsigned __int64);

void DebrisRenderer_lambda_3633d308_operator_call(void*, void*, Arg2* debrisNode)
{
	unsigned __int64 v0 = BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
	if (v0)
	{
	BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(v0, debrisNode->u0);
	}
	TaskQueueInterface_QueueNodeDetach(TaskQueueInterface_pInstance, debrisNode->u0);
}
}   // namespace ns_DebrisRenderer_lambda_3633d308_operator_call

// @f4 0x140266820  shared/nvflex/DebrisRenderer.cpp:55
namespace ns_DebrisRenderer_lambda_3633d308_helper_func_cdecl {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
extern unsigned __int64 TaskQueueInterface_pInstance;
void BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(unsigned __int64, unsigned __int64);
void TaskQueueInterface_QueueNodeDetach(unsigned __int64, unsigned __int64);

void DebrisRenderer_lambda_3633d308_helper_func_cdecl(void*, Arg1* debrisNode)
{
	unsigned __int64 v0 = BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
	if (v0)
	{
	BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(v0, debrisNode->u0);
	}
	TaskQueueInterface_QueueNodeDetach(TaskQueueInterface_pInstance, debrisNode->u0);
}
}   // namespace ns_DebrisRenderer_lambda_3633d308_helper_func_cdecl

// @f4 0x140266880  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DebrisRenderer_lambda_ecd9c526_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool DebrisRenderer_lambda_ecd9c526_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_DebrisRenderer_lambda_ecd9c526_operator_call

// @f4 0x140266900  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DebrisRenderer_lambda_94c1c25f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool DebrisRenderer_lambda_94c1c25f_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_DebrisRenderer_lambda_94c1c25f_operator_call

// @f4 0x140266990  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DebrisRenderer_lambda_39a0dd81_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DebrisRenderer_lambda_39a0dd81_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_DebrisRenderer_lambda_39a0dd81_operator_call

// @f4 0x1402669e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DebrisRenderer_lambda_39a0dd81_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DebrisRenderer_lambda_39a0dd81_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_DebrisRenderer_lambda_39a0dd81_helper_func_cdecl

// @f4 0x140266a60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DebrisRenderer_lambda_ce260b4f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool DebrisRenderer_lambda_ce260b4f_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_DebrisRenderer_lambda_ce260b4f_operator_call

// @f4 0x140266a80  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool DebrisRenderer_lambda_ce260b4f_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140266af0  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_TESObjectCELL_DebrisRenderer: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_TESObjectCELL_DebrisRenderer(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x140266b10  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_TESObjectCELL_BSIntToType_DebrisRenderer {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_TESObjectCELL_BSIntToType_DebrisRenderer(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_TESObjectCELL_BSIntToType_DebrisRenderer

// @f4 0x140266b50  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

struct RefPtr
{
    NiRefObject* object;

    RefPtr& operator=(NiRefObject* rhs)
    {
        NiRefObject* old = object;
        if (old != rhs)
        {
            if (rhs)
                _InterlockedIncrement(&rhs->refCount);
            object = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

struct HashEntry
{
    unsigned __int64 key;
    NiRefObject* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned __int64 free;
    HashEntry* eol;

    bool Get(HashEntry* entries, unsigned int hash, const unsigned __int64* key, RefPtr& out);
};

bool HashTable::Get(HashEntry* apTable, unsigned int auiHashValue, const unsigned __int64* aKey, RefPtr& aValue)
{
    HashEntry* found = 0;
    if (apTable)
    {
        HashEntry* entry = &apTable[auiHashValue & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != eol);
        }
    }
    bool result = found != 0;
    if (result)
        aValue = found->value;
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer

// @f4 0x140266bf0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESObjectCELL_DebrisNode {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

class NiRefObject {
public:
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Entry {
    void* key;
    NiRefObject* shared;
    void* data;
};

typedef void (*EntryCallback)(Entry*, NiRefObject**);

class EntryTable {
public:
    void BSTScatterTableBase_KillTable_TESObjectCELL_DebrisNode(EntryCallback callback, bool freeMemory);

    uint32_t pad0;
    uint32_t count;
    uint32_t used;
    uint32_t used2;
    char pad10[0x10];
    Entry* entries;
};

void EntryTable::BSTScatterTableBase_KillTable_TESObjectCELL_DebrisNode(EntryCallback aFunctor, bool abFreeMemory)
{
    Entry* e = entries;
    if (e) {
        uint32_t i = count;
        if (i) {
            do {
                --i;
                if (e->data != 0) {
                    aFunctor(e, &e->shared);
                    NiRefObject* s = e->shared;
                    e->data = 0;
                    if (s && AtomicDecrement(&s->refCount) == 0)
                        s->DeleteThis();
                }
                ++e;
            } while (i != 0);
        }
        if (abFreeMemory) {
            Entry* block = entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(block, false);
            count = 0;
            entries = 0;
        }
    } else {
        count = 0;
    }
    uint32_t c = count;
    used = c;
    used2 = c;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESObjectCELL_DebrisNode

// @f4 0x140266cc0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_lambda_3633d308 {
class MemoryManager;
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData;
}
void BSTScatterTableBase_KillTable_lambda_3633d308(int64_t a1,uint64_t a2,char a3);
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData {
public:
    void UnregisterDynamicObject(NiAVObject *);
};
}
class MemoryManager {
    friend void BSTScatterTableBase_KillTable_lambda_3633d308(int64_t a1,uint64_t a2,char a3);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
extern uint8_t * TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueNodeDetach(uint8_t *, uint8_t *);

inline uint32_t decref_21(int64_t * v1, int64_t * v2)
{
    uint32_t count = _InterlockedDecrement((long *)&*v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v2 + 8))(v2);
    }
    return count;
}

void BSTScatterTableBase_KillTable_lambda_3633d308(int64_t self,uint64_t aFunctor,char abFreeMemory)
{
    int64_t *v1;
    int64_t *v2;
    uint8_t *v3;
    int64_t *v4;
    int v5;

    if (*(int64_t *)(self + 0x20) != 0) {
        v5 = *(int *)(self + 4);
        if (v5 != 0) {
            v4 = (int64_t *)(*(int64_t *)(self + 0x20) + 8);
            do {
                v5 = v5 + -1;
                if (v4[1] != 0) {
                    if (BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData != (uint8_t *)0x0) {
                        ((BSPrecomputedVisibility::MultiCellVisibilityData *)(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData))->UnregisterDynamicObject((NiAVObject *)((uint8_t *)*v4));
                    }
                    TaskQueueInterface_QueueNodeDetach(TaskQueueInterface_pInstance,(uint8_t *)*v4);
                    v2 = (int64_t *)*v4;
                    v4[1] = 0;
                    if (v2 != (int64_t *)0x0) {
                        v1 = v2 + 1;
                        decref_21(v1, v2);
                    }
                }
                v4 = v4 + 3;
            } while (v5 != 0);
        }
        if (abFreeMemory != '\0') {
            v3 = *(uint8_t **)(self + 0x20);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(v3), false);
            *(uint32_t *)(self + 4) = 0;
            *(uint64_t *)(self + 0x20) = 0;
        }
    }
    else {
        *(uint32_t *)(self + 4) = 0;
    }
    *(uint32_t *)(self + 8) = *(uint32_t *)(self + 4);
    *(uint32_t *)(self + 0xc) = *(uint32_t *)(self + 4);
    return;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_3633d308

// @f4 0x140266da0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer {

struct NiPtr {
    NiRefObj* ptr;

    __forceinline NiPtr& operator=(const NiPtr& other) {
        NiRefObj* old = ptr;
        NiRefObj* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr(const NiPtr& other) : ptr(other.ptr) {
        NiRefObj* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry {
    uint64_t key;
    NiPtr value;
    ScatterEntry* next;

    ScatterEntry(const uint64_t& newKey, const NiPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_DebrisNode(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const NiPtr* value);
};

// src: PC_PDB_2019 0x1402645c0
bool ScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const NiPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_DebrisNode(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer

// @f4 0x140266f70  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer {
void BSTScatterTableBase_Rehash_DebrisNode(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_DebrisNode(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer

// @f4 0x140267170  bsmain/Setting.h:1016
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(Object*);
};

extern Object2* SettingT_INIPrefSettingCollection_pCollection;
extern __declspec(thread) int etMemContextS;
extern unsigned char SettingT_INIPrefSettingCollection_vftable[];
void SettingT_INIPrefSettingCollection_InitCollection();

Object* SettingT_INIPrefSettingCollection_ctor_bool(Object* apID, void* abValue, unsigned char apArg1)
{
    apID->m10 = abValue;
    apID->m8 = 0;
    (*(unsigned char*)&apID->m8) = apArg1;
    apID->m0 = SettingT_INIPrefSettingCollection_vftable;
    int value = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->vf1(apID);
    etMemContextS = value;
    return apID;
}

// @f4 0x140267230  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_DebrisNode {
// addr: 0x140364e60
// src: reasoned from PC_PDB_2019 0x140364e60 (BSTScatterTableBase destructor, BSGeometry to NiPointer of BSFadeNode)

// src: reasoned from PC_PDB_2019 0x140364e60
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Entry
{
    void* key;
    NiRefObject* value;
    Entry* pNext;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Table
{
    unsigned int m_unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    unsigned long long m_unk10;
    unsigned long long m_unk18;
    Entry* pTable;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
void BSTScatterTableKernel_NoOpFunctor_DebrisNode(Entry* apEntry, NiRefObject** apValue);
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);
void MemoryManager_Deallocate(char* apMgr, void* apMemory, bool abAligned);

// src: reasoned from PC_PDB_2019 0x140364e60
void BSTScatterTableBase_dtor_DebrisNode(Table* apThis)
{
    if (apThis->pTable)
    {
        Entry* pEntry = apThis->pTable;
        for (unsigned int i = apThis->uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor_DebrisNode(pEntry, &pEntry->value);
                NiRefObject* pObj = pEntry->value;
                pEntry->pNext = 0;
                if (pObj)
                {
                    long count = _InterlockedDecrement(&pObj->m_uiRefCount);
                    if (count == 0)
                        pObj->DeleteThis();
                }
            }
            ++pEntry;
        }
        pEntry = apThis->pTable;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pEntry, false);
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->pTable = 0;
        apThis->uiLastFree = 0;
    }
    else
    {
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_DebrisNode

// @f4 0x140267390  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NVFlex_DebrisNode_operator_assign_DebrisRenderer(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x1402673d0  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NVFlex_DebrisNode_operator_assign_DebrisRenderer_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x140267450
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_DebrisNode {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* initFence);
void MemoryManager_Deallocate(unsigned char* cbuffer, void* block, bool aligned);


namespace NVFlex {
struct DebrisNode {
    virtual void dtr_NiRefObject(); // vtable slot 0
    virtual void DeleteThis();      // vtable slot 1
    volatile long m_uiRefCount;     // offset 8
};
} // namespace NVFlex

template <class T>
struct NiPointer {
    T* m_pObject;
};

template <class TKey, class TValue>
struct BSTScatterTableDefaultKVStorage {
    TKey Key;
    TValue Value;
};

template <class TKey, class TValue, template <class, class> class TStorage>
struct BSTScatterTableEntry : TStorage<TKey, TValue> {
    BSTScatterTableEntry* pNext;
};

typedef NiPointer<NVFlex::DebrisNode> DebrisNodePointer;
typedef BSTScatterTableDefaultKVStorage<TESObjectCELL*, DebrisNodePointer> DebrisNodeStorage;
typedef BSTScatterTableEntry<TESObjectCELL*, DebrisNodePointer, BSTScatterTableDefaultKVStorage> DebrisNodeEntry;

// BSTScatterTableEntry<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'  // src: PDB 1.10.155
DebrisNodeEntry* BSTScatterTableEntry_scalar_deleting_dtor_DebrisNode(DebrisNodeEntry* entry, int flags)
{
    entry->pNext = nullptr;

    NVFlex::DebrisNode* object = entry->Value.m_pObject;
    if (object != nullptr && _InterlockedDecrement(&object->m_uiRefCount) == 0)
        object->DeleteThis();

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, entry, false);
    }

    return entry;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_DebrisNode

// @f4 0x1402674c0
namespace ns_NVFlex_DebrisRenderer_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void NVFlex_DebrisRenderer_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* NVFlex_DebrisRenderer_scalar_deleting_dtor(void* object, uint32_t flags)
{
    NVFlex_DebrisRenderer_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_NVFlex_DebrisRenderer_scalar_deleting_dtor

// @f4 0x140267530  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_DebrisNode {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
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

// BSTScatterTableEntry<TESObjectCELL*, NiPointer<NVFlex::DebrisNode>>: one slot of the hash table.
struct TESObjectCELLNiPointerNVFlex_DebrisNodeEntry {
    void* key;
    void* value;
    TESObjectCELLNiPointerNVFlex_DebrisNodeEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL*, NiPointer<NVFlex::DebrisNode>>>
struct TESObjectCELLNiPointerNVFlex_DebrisNodeEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_DebrisNode(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESObjectCELLNiPointerNVFlex_DebrisNodeEntryAllocator::BSTScatterTableHeapAllocator_Allocate_DebrisNode(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(TESObjectCELLNiPointerNVFlex_DebrisNodeEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_DebrisNode

// @f4 0x1402675b0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_DebrisNode {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_DebrisNode(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_DebrisNode

// @f4 0x140267610  shared/tesforms/world/TESObjectCELL.h:1288
uint64_t TESObjectCELL_Get3D();

uint64_t TESObjectCELL_DynamicNode()
{
    const uint64_t callResult1 = TESObjectCELL_Get3D();
    if (!(callResult1 == 0)) {
        const uint16_t value2 = *reinterpret_cast<const uint16_t*>(callResult1 + 0x132);
        if (!(static_cast<uint16_t>(4) >= value2)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x128);
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0x20);
            return value4;
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}

// @f4 0x140267650  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_TESObjectCELL {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_TESObjectCELL(TableOwner* owner, void* const& aKey, void*& aValue)
{
    return owner->table.Lookup(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_TESObjectCELL

// @f4 0x1402676b0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer_2 {
struct Entry
{
    uint64_t key;                     // 0x00
    void* value;                      // 0x08
    Entry* next;            // 0x10: null when the slot is empty
};

struct Table
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    char pad08[0x8];
    Entry* sentinel;        // 0x10
};

// Finds the entry for the key in the hashed bucket chain, or null.
Entry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer_2(Table* table, Entry* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    Entry* result = 0;
    if (apTable)
    {
        Entry* entry = &apTable[aHashValue & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer_2

// @f4 0x140267710  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_DebrisNode {
struct MapEntry;
struct MapValue;

// Checksum of a 64-bit key.
void BSCRC32_GenerateCRC_uint64(uint32_t* checksum, uint64_t key, uint32_t seed);

// Hash map keyed by 64-bit values.
struct KeyedMap
{
    uint64_t reserved00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t growth;
    uint32_t reserved14;
    MapEntry* sentinel;
    MapEntry* entries;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer(MapEntry* table, uint32_t hash, const uint64_t& key, MapValue* value);
    bool BSTScatterTableBase_GetAtImpl_DebrisNode(const uint64_t& key, MapValue* value);
};

// Inserts or replaces the value stored under key.
bool KeyedMap::BSTScatterTableBase_GetAtImpl_DebrisNode(const uint64_t& aKey, MapValue* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
    return BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer(entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_DebrisNode

// @f4 0x140267770  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_DebrisNode {
// BSTScatterTableEntry<TESObjectCELL*, NiPointer<NVFlex::DebrisNode>>: one slot of the hash table.
struct TESObjectCELLNiPointerNVFlex_DebrisNodeEntry {
    void* key;
    void* value;
    TESObjectCELLNiPointerNVFlex_DebrisNodeEntry* next;
};

// BSTScatterTableKernel for keys TESObjectCELL* and values NiPointer<NVFlex::DebrisNode>: the counts of a hash table.
struct TESObjectCELLNiPointerNVFlex_DebrisNodeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESObjectCELLNiPointerNVFlex_DebrisNodeEntry* BSTScatterTableKernel_GetNewEntry_DebrisNode(TESObjectCELLNiPointerNVFlex_DebrisNodeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESObjectCELLNiPointerNVFlex_DebrisNodeEntry* TESObjectCELLNiPointerNVFlex_DebrisNodeEntryKernel::BSTScatterTableKernel_GetNewEntry_DebrisNode(TESObjectCELLNiPointerNVFlex_DebrisNodeEntry* apTable)
{
    TESObjectCELLNiPointerNVFlex_DebrisNodeEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_DebrisNode

// @f4 0x1402677d0  bscore/BSTScatterTable.h:1634
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_TESObjectCELL_Hash_DebrisRenderer(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, 0);
    return hash;
}

// @f4 0x140267860  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_DebrisNode {
void BSTScatterTableKernel_NoOpFunctor_DebrisNode()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_DebrisNode

// @f4 0x140267870  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_TESObjectCELL(void* value)
{
    return value;
}

// @f4 0x140267880  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_TESObjectCELL(void* value)
{
    return value;
}

// @f4 0x140267890  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_DebrisNode {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_DebrisNode[];

void* BSTScatterTableKernel_QTerminatorAddr_DebrisNode()
{
    return BSTScatterTableKernel_deadbeef_DebrisNode;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_DebrisNode

// @f4 0x1402678a0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_TESObjectCELL {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_TESObjectCELL(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_TESObjectCELL

// @f4 0x1402678b0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_TESObjectCELL {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_TESObjectCELL(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_TESObjectCELL

// @f4 0x1402678c0  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_DebrisNode {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_DebrisNode(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer_2(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_DebrisNode
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140267a00  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer_2 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_DebrisNode(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_DebrisNode(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer_2

// @f4 0x140267b50  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_DebrisNode(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_DebrisNode(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer_2

// @f4 0x1429bd5d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DebrisRenderer {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DebrisRenderer;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DebrisRenderer(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DebrisRenderer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DebrisRenderer

// @f4 0x1429bd5e0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DebrisRenderer;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DebrisRenderer(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DebrisRenderer);
}

// @f4 0x1429bd5f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DebrisRenderer {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DebrisRenderer;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DebrisRenderer(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DebrisRenderer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DebrisRenderer

// @f4 0x1429bd600  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DebrisRenderer {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DebrisRenderer;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DebrisRenderer(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DebrisRenderer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DebrisRenderer

// @f4 0x1429bd610  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_DebrisRenderer[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_DebrisRenderer()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_DebrisRenderer, 0);
}

// @f4 0x1429bd6e0  shared/nvflex/defaults.h:22
namespace ns_init_NVFlex_default_collisionDistance_DebrisRenderer {
extern float default_radius_DebrisRenderer;
extern float real_3f000000;
extern float default_collisionDistance_DebrisRenderer;

void init_NVFlex_default_collisionDistance_DebrisRenderer()
{
	default_collisionDistance_DebrisRenderer = real_3f000000 * default_radius_DebrisRenderer;
}
}   // namespace ns_init_NVFlex_default_collisionDistance_DebrisRenderer

// @f4 0x1429bd700  shared/nvflex/defaults.h:37
namespace ns_init_NVFlex_default_gravity_DebrisRenderer {
extern float fHk2BSScaleSC_DebrisRenderer;
extern float real_c11cf5c3;
extern float default_gravity_DebrisRenderer;

void init_NVFlex_default_gravity_DebrisRenderer()
{
	default_gravity_DebrisRenderer = real_c11cf5c3 * fHk2BSScaleSC_DebrisRenderer;
}
}   // namespace ns_init_NVFlex_default_gravity_DebrisRenderer

// @f4 0x1429bd720  shared/nvflex/defaults.h:28
namespace ns_init_NVFlex_default_maxSpeed_DebrisRenderer {
extern float fHk2BSScaleSC_DebrisRenderer;
extern float real_42480000;
extern float default_maxSpeed_DebrisRenderer;

void init_NVFlex_default_maxSpeed_DebrisRenderer()
{
	default_maxSpeed_DebrisRenderer = real_42480000 * fHk2BSScaleSC_DebrisRenderer;
}
}   // namespace ns_init_NVFlex_default_maxSpeed_DebrisRenderer

// @f4 0x1429bd740  shared/nvflex/defaults.h:20
namespace ns_init_NVFlex_default_radius_DebrisRenderer {
extern float fHk2BSScaleSC_DebrisRenderer;
extern float real_3d4ccccd;
extern float default_radius_DebrisRenderer;

void init_NVFlex_default_radius_DebrisRenderer()
{
	default_radius_DebrisRenderer = real_3d4ccccd * fHk2BSScaleSC_DebrisRenderer;
}
}   // namespace ns_init_NVFlex_default_radius_DebrisRenderer

// @f4 0x1429bd760  shared/nvflex/defaults.h:32
extern float default_radius_DebrisRenderer;
extern float real_3e99999a;
extern float default_sleepThreshold_DebrisRenderer;

void init_NVFlex_default_sleepThreshold_DebrisRenderer()
{
	default_sleepThreshold_DebrisRenderer = real_3e99999a * default_radius_DebrisRenderer;
}

// @f4 0x1429bd780  shared/nvflex/defaults.h:33
namespace ns_init_NVFlex_default_solidRestDistance_DebrisRenderer {
extern float default_radius_DebrisRenderer;
extern float default_solidRestDistance_DebrisRenderer;

void init_NVFlex_default_solidRestDistance_DebrisRenderer()
{
    default_solidRestDistance_DebrisRenderer = default_radius_DebrisRenderer;
}
}   // namespace ns_init_NVFlex_default_solidRestDistance_DebrisRenderer

// @f4 0x1429bd7a0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_DebrisRenderer {
extern float fHk2BSScaleSC_DebrisRenderer;
extern float fBS2HkScaleSC_DebrisRenderer;

float init_bhkConvert_fBS2HkScaleSC_DebrisRenderer()
{
    fBS2HkScaleSC_DebrisRenderer = 1.0f / fHk2BSScaleSC_DebrisRenderer;
    return 1.0f / fHk2BSScaleSC_DebrisRenderer;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_DebrisRenderer

// @f4 0x1429bd7c0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_DebrisRenderer {
extern "C" float fBS2HkScaleSC_DebrisRenderer;
extern "C" float vBS2HkScaleSC_DebrisRenderer;
extern "C" float vBS2HkScaleSC_m128_f32_1_DebrisRenderer;
extern "C" float vBS2HkScaleSC_m128_f32_2_DebrisRenderer;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_DebrisRenderer()
{
    float v = fBS2HkScaleSC_DebrisRenderer;
    vBS2HkScaleSC_DebrisRenderer = v;
    vBS2HkScaleSC_m128_f32_1_DebrisRenderer = v;
    vBS2HkScaleSC_m128_f32_2_DebrisRenderer = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_DebrisRenderer

// @f4 0x1429bd7f0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_DebrisRenderer {
extern "C" float fHk2BSScaleSC_DebrisRenderer;
extern "C" float vHk2BSScaleSC_DebrisRenderer;
extern "C" float vHk2BSScaleSC_m128_f32_1_DebrisRenderer;
extern "C" float vHk2BSScaleSC_m128_f32_2_DebrisRenderer;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_DebrisRenderer()
{
    float v = fHk2BSScaleSC_DebrisRenderer;
    vHk2BSScaleSC_DebrisRenderer = v;
    vHk2BSScaleSC_m128_f32_1_DebrisRenderer = v;
    vHk2BSScaleSC_m128_f32_2_DebrisRenderer = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_DebrisRenderer

// @f4 0x142b60cf0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DebrisRenderer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DebrisRenderer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DebrisRenderer

// @f4 0x142b60d00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DebrisRenderer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DebrisRenderer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DebrisRenderer

// @f4 0x142b60d10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DebrisRenderer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DebrisRenderer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DebrisRenderer

// @f4 0x142b60d20
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DebrisRenderer()
{
}
