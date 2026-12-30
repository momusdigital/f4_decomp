// Functions of shared/animation/BSLimbIKModifierUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "types/bhkWorld.h"

// @f4 0x14081c330  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSLimbIKModifierUtility_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool BSLimbIKModifierUtility_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_BSLimbIKModifierUtility_lambda_3917b636_operator_call

// @f4 0x14081c380  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSLimbIKModifierUtility_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSLimbIKModifierUtility_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BSLimbIKModifierUtility_lambda_4b841932_operator_call

// @f4 0x14081c3d0  shared/animation/BSLimbIKModifierUtility.cpp:30
namespace ns_BSLimbIKModifierUtilityCastInfo_ctor {
struct BSLimbIKModifierUtilityCastInfo
{
	void** pVtable;
	unsigned int uiGroup;
	char pad0c[0x4];
	unsigned __int64 pWorld;
};
extern void* BSLimbIKModifierUtilityCastInfo_vftable[];
void BSLimbIKModifierCastInfo_ctor(BSLimbIKModifierUtilityCastInfo* apThis);

BSLimbIKModifierUtilityCastInfo* BSLimbIKModifierUtilityCastInfo_ctor(BSLimbIKModifierUtilityCastInfo* apThis)
{
	BSLimbIKModifierCastInfo_ctor(apThis);
	apThis->pVtable = BSLimbIKModifierUtilityCastInfo_vftable;
	apThis->uiGroup = 0;
	apThis->pWorld = 0;
	return apThis;
}
}   // namespace ns_BSLimbIKModifierUtilityCastInfo_ctor

// @f4 0x14081c420  shared/animation/BSLimbIKModifierUtility.cpp:44
namespace ns_BSLimbIKModifierUtilityCastInfo_SetCastInfo {
struct Resource;

struct TypedObject
{
    uint8_t unk00[0x1a];
    uint8_t type;
    uint8_t unk1b[0x9d];
    Resource* resource;
};

struct SceneNode
{
    uint8_t unk00[0x380];
    TypedObject* object;
};

struct hkbBehaviorGraph
{
    uint8_t unk00[0x30];
    SceneNode* node;
};

struct hkbCharacter
{
    uint8_t unk00[0x80];
    hkbBehaviorGraph* holder;
};

struct hkbContext
{
    hkbCharacter* parent;
    hkbBehaviorGraph* holder;
};

struct Description
{
    uint16_t unk00;
    uint16_t value;
};

class bhkWorld;
struct BSLimbIKModifierUtilityCastInfo
{
    uint8_t unk00[8];
    uint32_t uiGroup;
    uint8_t unk0c[4];
    void* pWorld;

    bool BSLimbIKModifierUtilityCastInfo_SetCastInfo(const hkbContext& source);
};

Description* Actor_GetCollisionFilter(TypedObject* object, void** scratch);
void* TESObjectCELL_GetbhkWorld(Resource* resource);

// Looks up the typed object reachable from the source and loads its description value and resource handle.
bool BSLimbIKModifierUtilityCastInfo::BSLimbIKModifierUtilityCastInfo_SetCastInfo(const hkbContext& source)
{
    bool result = false;
    hkbBehaviorGraph* holder = source.holder ? source.holder : source.parent->holder;
    if (holder)
    {
        SceneNode* node = holder->node;
        if (node)
        {
            TypedObject* object = node->object;
            if (object)
            {
                TypedObject* typed = object->type == 0x41 ? object : 0;
                if (typed)
                {
                    void* scratch;
                    Resource* resource = typed->resource;
                    uiGroup = Actor_GetCollisionFilter(typed, &scratch)->value;
                    if (resource)
                    {
                        pWorld = TESObjectCELL_GetbhkWorld(resource);
                        if (pWorld)
                        {
                            result = true;
                        }
                    }
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSLimbIKModifierUtilityCastInfo_SetCastInfo

// @f4 0x14081c4f0  shared/animation/BSLimbIKModifierUtility.cpp:89
namespace ns_BSLimbIKModifierUtility_ctor {
// The limb IK modifier utility's virtual table.
extern const void* const BSLimbIKModifierUtility_vftable[];

struct BSILimbIKModifierSingleton
{
    const void* const* vtable; // 0x00
};

struct UtilityPart
{
    uint64_t unk00;
};

// A limb IK modifier utility: the part singled out by the shared instance pointer follows the base.
struct BSLimbIKModifierUtility
{
    BSILimbIKModifierSingleton base;          // 0x00
    UtilityPart part;          // 0x08
    uint64_t unk10;
};

extern BSLimbIKModifierUtility* BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility;

void BSILimbIKModifierSingleton_ctor(BSILimbIKModifierSingleton* base);

BSLimbIKModifierUtility* BSLimbIKModifierUtility_ctor(BSLimbIKModifierUtility* object)
{
    BSILimbIKModifierSingleton_ctor(&object->base);
    UtilityPart* part = &object->part;
    BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility = part ? (BSLimbIKModifierUtility*)(part - 1) : 0;
    object->base.vtable = BSLimbIKModifierUtility_vftable;
    return object;
}
}   // namespace ns_BSLimbIKModifierUtility_ctor

// @f4 0x14081c570  shared/animation/BSLimbIKModifierUtility.cpp:100
namespace ns_BSLimbIKModifierUtility_GetConversionScaleImpl {
extern float fHk2BSScaleSC_BSLimbIKModifierUtility;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float BSLimbIKModifierUtility_GetConversionScaleImpl()
{
    return fHk2BSScaleSC_BSLimbIKModifierUtility;
}
}   // namespace ns_BSLimbIKModifierUtility_GetConversionScaleImpl

// @f4 0x14081c580  shared/animation/BSLimbIKModifierUtility.cpp:113
namespace ns_BSLimbIKModifierUtility_ConstructPickCacheImpl {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for the cast-info base; its constructor is BSLimbIKModifierCastInfo_ctor.
class CastInfoBase_BSLimbIKModifierCastInfo_ctor
{
public:
    CastInfoBase_BSLimbIKModifierCastInfo_ctor() throw();
    virtual ~CastInfoBase_BSLimbIKModifierCastInfo_ctor();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* memory);
};

// src: RTTI (vtable ??_7BSLimbIKModifierUtilityCastInfo@@6B@)
class BSLimbIKModifierUtilityCastInfo : public CastInfoBase_BSLimbIKModifierCastInfo_ctor
{
public:
    BSLimbIKModifierUtilityCastInfo() throw() : count(0), data(0) {}
    virtual ~BSLimbIKModifierUtilityCastInfo();

    uint32_t count;             // 0x08
    bhkWorld* data;                 // 0x10
};

struct Status
{
    explicit Status(uint8_t code) : value(code) {}

    uint8_t value;
};

void BSLimbIKModifierUtilityCastInfo_SetCastInfo(BSLimbIKModifierUtilityCastInfo* info, void* source);

// src: RTTI (BSLimbIKModifierUtility, virtual slot 2)
class BSLimbIKModifierUtility
{
public:
    Status ConstructPickCacheImpl(BSLimbIKModifierUtilityCastInfo** info, void* source);
};

// Creates the cast info for the source and returns status 0.
Status BSLimbIKModifierUtility::ConstructPickCacheImpl(BSLimbIKModifierUtilityCastInfo** aprCastInfo, void* arContext)
{
    BSLimbIKModifierUtilityCastInfo* created = new BSLimbIKModifierUtilityCastInfo;
    BSLimbIKModifierUtilityCastInfo_SetCastInfo(created, arContext);
    *aprCastInfo = created;
    return Status(0);
}
}   // namespace ns_BSLimbIKModifierUtility_ConstructPickCacheImpl

// @f4 0x14081c8a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSLimbIKModifierUtility_lambda_962ca6bc_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool BSLimbIKModifierUtility_lambda_962ca6bc_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_BSLimbIKModifierUtility_lambda_962ca6bc_operator_call

// @f4 0x14081c920  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSLimbIKModifierUtility_lambda_fa563f56_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool BSLimbIKModifierUtility_lambda_fa563f56_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_BSLimbIKModifierUtility_lambda_fa563f56_operator_call

// @f4 0x14081c9f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSLimbIKModifierUtility_lambda_81b1d30c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSLimbIKModifierUtility_lambda_81b1d30c_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BSLimbIKModifierUtility_lambda_81b1d30c_operator_call

// @f4 0x14081ca40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSLimbIKModifierUtility_lambda_81b1d30c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSLimbIKModifierUtility_lambda_81b1d30c_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BSLimbIKModifierUtility_lambda_81b1d30c_helper_func_cdecl

// @f4 0x14081cac0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSLimbIKModifierUtility_lambda_654da1c9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BSLimbIKModifierUtility_lambda_654da1c9_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSLimbIKModifierUtility_lambda_654da1c9_operator_call

// @f4 0x14081cae0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSLimbIKModifierUtility_lambda_654da1c9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BSLimbIKModifierUtility_lambda_654da1c9_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSLimbIKModifierUtility_lambda_654da1c9_helper_func_cdecl

// @f4 0x14081cbc0
namespace ns_BSLimbIKModifierUtility_scalar_deleting_dtor {
struct MemoryManager;
class BSLimbIKModifierUtility;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised
extern BSLimbIKModifierUtility* BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility; // the shared utility instance

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, int32_t alignment) throw();
void BSILimbIKModifierSingleton_dtor(BSLimbIKModifierUtility* utility) throw();

class BSLimbIKModifierUtility
{
public:
    virtual ~BSLimbIKModifierUtility() throw()
    {
        BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility = 0;
        BSILimbIKModifierSingleton_dtor(this);
    }

    BSLimbIKModifierUtility* BSLimbIKModifierUtility_scalar_deleting_dtor(uint32_t flags);
};

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Scalar deleting destructor: tears the utility down and frees it when bit 0 of the flags is set.
BSLimbIKModifierUtility* BSLimbIKModifierUtility::BSLimbIKModifierUtility_scalar_deleting_dtor(uint32_t flags)
{
    this->BSLimbIKModifierUtility::~BSLimbIKModifierUtility();
    if (flags & 1)
    {
        FreeMemory(this);
    }
    return this;
}
}   // namespace ns_BSLimbIKModifierUtility_scalar_deleting_dtor

// @f4 0x14081cc30
namespace ns_BSLimbIKModifierUtilityCastInfo_scalar_deleting_dtor {
// The v stamped on this object.  src: RTTI (??_7BSLimbIKModifierUtilityCastInfo@@6B@)
extern "C" char BSLimbIKModifierUtilityCastInfo_vftable;
// The shared scrap heap and its one-time initialisation state.  src: reasoned name
// (the lazy singleton and heap helpers used across this family).
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

extern "C" void BSLimbIKModifierCastInfo_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
extern "C" void MemoryManager_Deallocate(void* heap, void* self, uint32_t zero);

// BSLimbIKModifierUtilityCastInfo.  src: RTTI
struct BSLimbIKModifierUtilityCastInfo {
    void* vtable;
};

// Virtual slot 0 / construction: stamp the vtable, run the base set-up, and
// register with the scrap heap when the flags ask for it.  src: RTTI (slot 0)
void* BSLimbIKModifierUtilityCastInfo_scalar_deleting_dtor(BSLimbIKModifierUtilityCastInfo* self, uint32_t flags)
{
    self->vtable = &BSLimbIKModifierUtilityCastInfo_vftable;
    BSLimbIKModifierCastInfo_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSLimbIKModifierUtilityCastInfo_scalar_deleting_dtor

// @f4 0x142a6c890  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSLimbIKModifierUtility();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSLimbIKModifierUtility() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSLimbIKModifierUtility);
}

// @f4 0x142a6c8c0  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSLimbIKModifierUtility(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a6c8d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSLimbIKModifierUtility {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSLimbIKModifierUtility;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSLimbIKModifierUtility(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSLimbIKModifierUtility);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSLimbIKModifierUtility

// @f4 0x142a6c8e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSLimbIKModifierUtility {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSLimbIKModifierUtility;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSLimbIKModifierUtility(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSLimbIKModifierUtility);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSLimbIKModifierUtility

// @f4 0x142a6c8f0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSLimbIKModifierUtility;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSLimbIKModifierUtility(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSLimbIKModifierUtility);
}

// @f4 0x142a6c900  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSLimbIKModifierUtility {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSLimbIKModifierUtility;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSLimbIKModifierUtility(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSLimbIKModifierUtility);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSLimbIKModifierUtility

// @f4 0x142a6c910  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSLimbIKModifierUtility {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSLimbIKModifierUtility;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSLimbIKModifierUtility(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSLimbIKModifierUtility);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSLimbIKModifierUtility

// @f4 0x142a6c920  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BSLimbIKModifierUtility {
extern float DEG_1_BSLimbIKModifierUtility;
extern float DEG_15_BSLimbIKModifierUtility;

// Derives one global setting from another at startup.
void init_DEG_15_BSLimbIKModifierUtility()
{
    DEG_15_BSLimbIKModifierUtility = DEG_1_BSLimbIKModifierUtility * 15.0f;
}
}   // namespace ns_init_DEG_15_BSLimbIKModifierUtility

// @f4 0x142a6c940  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BSLimbIKModifierUtility;
extern float DEG_1_BSLimbIKModifierUtility;

void init_DEG_1_BSLimbIKModifierUtility()
{
    DEG_1_BSLimbIKModifierUtility = DEG_TO_RAD_BSLimbIKModifierUtility;
}

// @f4 0x142a6c960  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BSLimbIKModifierUtility[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSLimbIKModifierUtility()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSLimbIKModifierUtility, 0);
}

// @f4 0x142a6c970  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSLimbIKModifierUtility {
extern float fHk2BSScaleSC_BSLimbIKModifierUtility;
extern float fBS2HkScaleSC_BSLimbIKModifierUtility;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BSLimbIKModifierUtility()
{
    fBS2HkScaleSC_BSLimbIKModifierUtility = 1.0f / fHk2BSScaleSC_BSLimbIKModifierUtility;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSLimbIKModifierUtility

// @f4 0x142a6c990  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSLimbIKModifierUtility {
extern float DEG_15_BSLimbIKModifierUtility;
extern float fMaxAngleToConsiderForwardC_BSLimbIKModifierUtility;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSLimbIKModifierUtility()
{
    fMaxAngleToConsiderForwardC_BSLimbIKModifierUtility = DEG_15_BSLimbIKModifierUtility;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSLimbIKModifierUtility

// @f4 0x142a6c9b0  bspathfinding/MovementDefines.h:205
extern float DEG_1_BSLimbIKModifierUtility;
extern float fSmallAngleS_BSLimbIKModifierUtility;

void init_Movement_Constants_fSmallAngleS_BSLimbIKModifierUtility()
{
    fSmallAngleS_BSLimbIKModifierUtility = DEG_1_BSLimbIKModifierUtility;
}

// @f4 0x142a6c9d0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSLimbIKModifierUtility {
extern float DEG_1_BSLimbIKModifierUtility;
extern float fSmallAngleSpeedS_BSLimbIKModifierUtility;

void init_Movement_Constants_fSmallAngleSpeedS_BSLimbIKModifierUtility()
{
    fSmallAngleSpeedS_BSLimbIKModifierUtility = DEG_1_BSLimbIKModifierUtility;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSLimbIKModifierUtility

// @f4 0x142a6c9f0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BSLimbIKModifierUtility {
extern float fBS2HkScaleSC_BSLimbIKModifierUtility;
extern float vBS2HkScaleSC_BSLimbIKModifierUtility;
extern float vBS2HkScaleSC_m128_f32_1_BSLimbIKModifierUtility;
extern float vBS2HkScaleSC_m128_f32_2_BSLimbIKModifierUtility;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BSLimbIKModifierUtility()
{
    vBS2HkScaleSC_BSLimbIKModifierUtility = fBS2HkScaleSC_BSLimbIKModifierUtility;
    vBS2HkScaleSC_m128_f32_1_BSLimbIKModifierUtility = fBS2HkScaleSC_BSLimbIKModifierUtility;
    vBS2HkScaleSC_m128_f32_2_BSLimbIKModifierUtility = fBS2HkScaleSC_BSLimbIKModifierUtility;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BSLimbIKModifierUtility

// @f4 0x142a6ca20  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BSLimbIKModifierUtility {
extern float fHk2BSScaleSC_BSLimbIKModifierUtility;
extern float vHk2BSScaleSC_BSLimbIKModifierUtility;
extern float vHk2BSScaleSC_m128_f32_1_BSLimbIKModifierUtility;
extern float vHk2BSScaleSC_m128_f32_2_BSLimbIKModifierUtility;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BSLimbIKModifierUtility()
{
    vHk2BSScaleSC_BSLimbIKModifierUtility = fHk2BSScaleSC_BSLimbIKModifierUtility;
    vHk2BSScaleSC_m128_f32_1_BSLimbIKModifierUtility = fHk2BSScaleSC_BSLimbIKModifierUtility;
    vHk2BSScaleSC_m128_f32_2_BSLimbIKModifierUtility = fHk2BSScaleSC_BSLimbIKModifierUtility;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BSLimbIKModifierUtility

// @f4 0x142bc2a40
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

// @f4 0x142bc2aa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSLimbIKModifierUtility {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSLimbIKModifierUtility()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSLimbIKModifierUtility

// @f4 0x142bc2ab0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSLimbIKModifierUtility {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSLimbIKModifierUtility()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSLimbIKModifierUtility

// @f4 0x142bc2ac0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSLimbIKModifierUtility {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSLimbIKModifierUtility()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSLimbIKModifierUtility

// @f4 0x142bc2ad0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSLimbIKModifierUtility()
{
}

// @f4 0x142bc2ae0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSLimbIKModifierUtility {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSLimbIKModifierUtility()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSLimbIKModifierUtility
