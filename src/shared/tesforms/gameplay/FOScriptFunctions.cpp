// Functions of shared/tesforms/gameplay/FOScriptFunctions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ManagedObject.h"

// @f4 0x1404c6150  bsmain/BSQueuedResourceCollection.h:216
namespace ns_FOScriptFunctions_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FOScriptFunctions_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_FOScriptFunctions_lambda_3917b636_operator_call

// @f4 0x1404c61a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FOScriptFunctions_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool FOScriptFunctions_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_FOScriptFunctions_lambda_4b841932_operator_call

// @f4 0x1404c61f0  shared/tesforms/gameplay/FOScriptFunctions.cpp:54
// Script function descriptor.  src: PC_PDB_2019 0x1404c61f0
struct FUNCTION_DATA {
	unsigned short iFunction;
	unsigned char unk02[6];
	// PDB: void*[16B] pParam at +8; this function reads the first dword.
	unsigned int pParam[4];
};

class FOScriptFunctions {
public:
	// True when parameter aiParam is a TESForm-typed slot.
	// src: PC_PDB_2019 0x1404c61f0
	static bool GetParamIsTESForm(FUNCTION_DATA const& arFuncData, unsigned int aiParam);
};

// Accepted parameter type values: 0-3, 9, 10.
bool FOScriptFunctions::GetParamIsTESForm(FUNCTION_DATA const& arFuncData, unsigned int aiParam)
{
	bool bIsForm = false;
	if (aiParam == 1) {
		switch (arFuncData.pParam[0]) {
		case 0:
		case 1:
		case 2:
		case 3:
		case 9:
		case 10:
			bIsForm = true;
			break;
		}
	}
	return bIsForm;
}

// @f4 0x1404c6210  shared/tesforms/gameplay/FOScriptFunctions.cpp:79
struct QueryOwner;
struct QueryArea;
struct QueryResult;

// Iterator over the cells a query touches.
struct CellIterator
{
    uint8_t iteratorData[0x70];
};

bool Script_ParseParameters(QueryOwner* owner, void* request, void* filter, QueryArea* area, void* first, void* second, void* third,
                   int* column, int* row);
void ConditionCheckParams_ctor_TESObjectREFR(CellIterator* iterator, QueryArea* area);
bool FOScriptFunctions_GetVATSValueConditionFunction(CellIterator* iterator, int64_t column, int64_t row, QueryResult* result);

// Resolves the cell the request starts in, then runs the query from there; false if the start cannot be found.
bool FOScriptFunctions_GetVATSValueFunction(QueryOwner* owner, void* request, QueryArea* area, void* first, void* second, void* third, QueryResult* result,
                   void* filter)
{
    int column = 0;
    int row = 0;
    if (!Script_ParseParameters(owner, request, filter, area, first, second, third, &column, &row))
        return false;

    CellIterator iterator;
    ConditionCheckParams_ctor_TESObjectREFR(&iterator, area);
    return FOScriptFunctions_GetVATSValueConditionFunction(&iterator, column, row, result);
}

// @f4 0x1404c6880  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FOScriptFunctions_lambda_13528328_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x1404c6900  bsmain/BSQueuedResourceCollection.h:216
namespace ns_FOScriptFunctions_lambda_95f5d35c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FOScriptFunctions_lambda_95f5d35c_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_FOScriptFunctions_lambda_95f5d35c_operator_call

// @f4 0x1404c6980  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FOScriptFunctions_lambda_b6a1f49a_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x1404c6a10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FOScriptFunctions_lambda_ea4cfa79_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool FOScriptFunctions_lambda_ea4cfa79_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_FOScriptFunctions_lambda_ea4cfa79_operator_call

// @f4 0x1404c6a30  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FOScriptFunctions_lambda_ea4cfa79_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x1404c6a80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FOScriptFunctions_lambda_4a332a25_operator_call {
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

bool FOScriptFunctions_lambda_4a332a25_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_FOScriptFunctions_lambda_4a332a25_operator_call

// @f4 0x1404c6ad0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FOScriptFunctions_lambda_4a332a25_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FOScriptFunctions_lambda_4a332a25_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_FOScriptFunctions_lambda_4a332a25_helper_func_cdecl

// @f4 0x1404c6b30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FOScriptFunctions_lambda_0c93692c_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool FOScriptFunctions_lambda_0c93692c_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_FOScriptFunctions_lambda_0c93692c_operator_call

// @f4 0x1404c6b80  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FOScriptFunctions_lambda_0c93692c_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1429d0c20  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FOScriptFunctions {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FOScriptFunctions();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FOScriptFunctions() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FOScriptFunctions);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FOScriptFunctions

// @f4 0x1429d0c50  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_FOScriptFunctions()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429d0c60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FOScriptFunctions {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FOScriptFunctions();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FOScriptFunctions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FOScriptFunctions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FOScriptFunctions

// @f4 0x1429d0c70  bsresource/bsresourcestreamer.h:162
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FOScriptFunctions();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FOScriptFunctions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FOScriptFunctions);
}

// @f4 0x1429d0c80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FOScriptFunctions {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FOScriptFunctions();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FOScriptFunctions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FOScriptFunctions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FOScriptFunctions

// @f4 0x1429d0c90  bsmain/BSAttachTechniques.h:86
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSAttachTechniques_AttachTechniqueM_FOScriptFunctions();

void init_BSAttachTechniques_AttachTechniqueM_FOScriptFunctions()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_FOScriptFunctions);
}

// @f4 0x1429d0ca0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_FOScriptFunctions {
extern float DEG_1_FOScriptFunctions;
extern float real_41700000;
extern float DEG_15_FOScriptFunctions;

void init_DEG_15_FOScriptFunctions()
{
	DEG_15_FOScriptFunctions = real_41700000 * DEG_1_FOScriptFunctions;
}
}   // namespace ns_init_DEG_15_FOScriptFunctions

// @f4 0x1429d0cc0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_FOScriptFunctions;
extern float DEG_1_FOScriptFunctions;

void init_DEG_1_FOScriptFunctions()
{
    DEG_1_FOScriptFunctions = DEG_TO_RAD_FOScriptFunctions;
}

// @f4 0x1429d0ce0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_FOScriptFunctions[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_FOScriptFunctions()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_FOScriptFunctions, 0);
}

// @f4 0x1429d0cf0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_FOScriptFunctions;
extern float fBS2HkScaleSC_FOScriptFunctions;

float init_bhkConvert_fBS2HkScaleSC_FOScriptFunctions()
{
    fBS2HkScaleSC_FOScriptFunctions = 1.0f / fHk2BSScaleSC_FOScriptFunctions;
    return 1.0f / fHk2BSScaleSC_FOScriptFunctions;
}

// @f4 0x1429d0d10  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_FOScriptFunctions {
extern float DEG_15_FOScriptFunctions;
extern float fMaxAngleToConsiderForwardC_FOScriptFunctions;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_FOScriptFunctions()
{
    fMaxAngleToConsiderForwardC_FOScriptFunctions = DEG_15_FOScriptFunctions;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_FOScriptFunctions

// @f4 0x1429d0d30  bspathfinding/MovementDefines.h:205
extern float DEG_1_FOScriptFunctions;
extern float fSmallAngleS_FOScriptFunctions;

void init_Movement_Constants_fSmallAngleS_FOScriptFunctions()
{
    fSmallAngleS_FOScriptFunctions = DEG_1_FOScriptFunctions;
}

// @f4 0x1429d0d50  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_FOScriptFunctions {
extern float DEG_1_FOScriptFunctions;
extern float fSmallAngleSpeedS_FOScriptFunctions;

void init_Movement_Constants_fSmallAngleSpeedS_FOScriptFunctions()
{
    fSmallAngleSpeedS_FOScriptFunctions = DEG_1_FOScriptFunctions;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_FOScriptFunctions

// @f4 0x1429d0d70  bshavok/bhkconvert.h:61
extern "C" float fBS2HkScaleSC_FOScriptFunctions;
extern "C" float vBS2HkScaleSC_FOScriptFunctions;
extern "C" float vBS2HkScaleSC_m128_f32_1_FOScriptFunctions;
extern "C" float vBS2HkScaleSC_m128_f32_2_FOScriptFunctions;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_FOScriptFunctions()
{
    float v = fBS2HkScaleSC_FOScriptFunctions;
    vBS2HkScaleSC_FOScriptFunctions = v;
    vBS2HkScaleSC_m128_f32_1_FOScriptFunctions = v;
    vBS2HkScaleSC_m128_f32_2_FOScriptFunctions = v;
}

// @f4 0x1429d0da0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_FOScriptFunctions {
extern "C" float fHk2BSScaleSC_FOScriptFunctions;
extern "C" float vHk2BSScaleSC_FOScriptFunctions;
extern "C" float vHk2BSScaleSC_m128_f32_1_FOScriptFunctions;
extern "C" float vHk2BSScaleSC_m128_f32_2_FOScriptFunctions;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_FOScriptFunctions()
{
    float v = fHk2BSScaleSC_FOScriptFunctions;
    vHk2BSScaleSC_FOScriptFunctions = v;
    vHk2BSScaleSC_m128_f32_1_FOScriptFunctions = v;
    vHk2BSScaleSC_m128_f32_2_FOScriptFunctions = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_FOScriptFunctions

// @f4 0x142b6c120
// A reference-counted object: vtable pointer at offset 0, count at offset 8.
struct RefCounted {
    virtual void addRef();
    virtual void releaseRef();
    long refCount;
};

// One entry in the global table: object pointer followed by its spin lock.
struct Slot {
    RefCounted* object;
    BSSpinLock lock;
};

// One-past-the-end marker of the 0x200000-entry table.
extern Slot BSTSingletonSDMBase_pinstanceS_Pathing[];

// Releases every table reference by decrementing object counts and invoking the zero-count hook.
// src: reasoned name
void ReleaseAllTableRefs()
{
    int i = 0x1fffff;
    Slot* slot = BSTSingletonSDMBase_pinstanceS_Pathing;
    do {
        RefCounted* obj = (--slot)->object;
        if (obj) {
            if ((_InterlockedDecrement(&obj->refCount) & 0x3ff) == 0)
                obj->releaseRef();
        }
    } while (--i >= 0);
}

// @f4 0x142b6c180
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FOScriptFunctions()
{
}

// @f4 0x142b6c190
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FOScriptFunctions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FOScriptFunctions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FOScriptFunctions

// @f4 0x142b6c1a0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FOScriptFunctions()
{
}

// @f4 0x142b6c1b0
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_FOScriptFunctions {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_FOScriptFunctions;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_FOScriptFunctions() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_FOScriptFunctions); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_FOScriptFunctions
