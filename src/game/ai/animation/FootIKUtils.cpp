// Functions of game/ai/animation/FootIKUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <cstdlib>
#include <cstring>
#include <new>
#include "shared/EntryManager.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "Setting.h"

// @f4 0x140fa1060  bsmain/BSQueuedResourceCollection.h:216
namespace ns_FootIKUtils_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FootIKUtils_lambda_3917b636_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_FootIKUtils_lambda_3917b636_operator_call

// @f4 0x140fa10b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FootIKUtils_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FootIKUtils_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_FootIKUtils_lambda_4b841932_operator_call

// @f4 0x140fa1670  game/ai/animation/FootIKUtils.cpp:268
struct FootIKUtils_SetPositionUsingCastResults_Point {
    float x;
    float y;
    float z;
};

struct FootIKUtils_SetPositionUsingCastResults_Reference {
    char unknown0[0x300];
    uint32_t flags;
};

struct FootIKUtils_SetPositionUsingCastResults_Object {
    char unknown0[0xd8];
    float height;

    void FootIKUtils_SetPositionUsingCastResults(const FootIKUtils_SetPositionUsingCastResults_Point* position);
};

FootIKUtils_SetPositionUsingCastResults_Reference* Actor_GetCharController(FootIKUtils_SetPositionUsingCastResults_Object* object);
void BGSFootIkRaycastInterfaceDB_GetCastResults(void* manager, FootIKUtils_SetPositionUsingCastResults_Object* object, bool* result);
void TESObjectREFR_SetLocationOnReference(FootIKUtils_SetPositionUsingCastResults_Object* object, FootIKUtils_SetPositionUsingCastResults_Point* position);

extern void* BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB;

// Applies the position, replacing its height with the object's own unless the reference opts out.
void FootIKUtils_SetPositionUsingCastResults_Object::FootIKUtils_SetPositionUsingCastResults(const FootIKUtils_SetPositionUsingCastResults_Point* position)
{
    FootIKUtils_SetPositionUsingCastResults_Point point;
    point.x = position->x;
    point.y = position->y;
    point.z = position->z;
    FootIKUtils_SetPositionUsingCastResults_Reference* reference = Actor_GetCharController(this);
    bool opted = reference ? ((reference->flags >> 0x11) & 1) != 0 : false;
    if (!opted) {
        bool found = false;
        BGSFootIkRaycastInterfaceDB_GetCastResults(BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB, this, &found);
        if (found) {
            point.z = height;
        }
    }
    TESObjectREFR_SetLocationOnReference(this, &point);
}

// @f4 0x140fa1710  bsmain/BSQueuedResourceCollection.h:216
namespace ns_FootIKUtils_lambda_00973156_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool FootIKUtils_lambda_00973156_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_FootIKUtils_lambda_00973156_operator_call

// @f4 0x140fa1790  bsmain/BSQueuedResourceCollection.h:216
namespace ns_FootIKUtils_lambda_0405c539_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool FootIKUtils_lambda_0405c539_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_FootIKUtils_lambda_0405c539_operator_call

// @f4 0x140fa1820  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FootIKUtils_lambda_b4af1787_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FootIKUtils_lambda_b4af1787_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_FootIKUtils_lambda_b4af1787_operator_call

// @f4 0x140fa1870  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FootIKUtils_lambda_b4af1787_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FootIKUtils_lambda_b4af1787_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_FootIKUtils_lambda_b4af1787_helper_func_cdecl

// @f4 0x140fa18f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FootIKUtils_lambda_0ef3ee0a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool FootIKUtils_lambda_0ef3ee0a_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_FootIKUtils_lambda_0ef3ee0a_operator_call

// @f4 0x140fa1910  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FootIKUtils_lambda_0ef3ee0a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool FootIKUtils_lambda_0ef3ee0a_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_FootIKUtils_lambda_0ef3ee0a_helper_func_cdecl

// @f4 0x140fa1980  bsanimation/BSAnimationGraphManager.h:183
namespace ns_BSAnimationGraphManager_VisitActiveGraph_FootIKUtils {
// The interlocked intrinsics take a pointer to a volatile long.
typedef volatile long InterlockedLong;

extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();
void** BShkbAnimationGraph_GetGraphTypeImpl(void* entry) throw();
void FootIKUtils_FootIKUtilFunctor_operator_call(void* target, void* entry) throw();

extern void* BShkbAnimationGraph_GraphTypeName;

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            if (count - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((InterlockedLong*)&lock->lockCount, 0, count);
            } else {
                _InterlockedDecrement((InterlockedLong*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

// Sets the thread's current context id for the lifetime of the scope.
struct ScopedThreadContext {
    ScopedThreadContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedThreadContext() { etMemContextS = saved; }
    uint32_t saved;
};

// A one-slot small array of entry pointers (inline storage while the top capacity bit is set).
struct EntrySmallArray {
    uint32_t capacity;
    union {
        void** heapData;
        void* localData[1];
    };
    BSTArrayBase count;

    void** GetData() { return (capacity & 0x80000000) ? localData : heapData; }
};

struct EntryQueue {
    char pad00[0x40];
    EntrySmallArray entries;
    char pad58[0xc8 - 0x58];
    BSSpinLock lock;
    char padD0[0x8];
    uint32_t currentIndex;
};

// src: reasoned name (passes the current queue entry to the target when it is of the expected type)
void ProcessCurrentEntry(EntryQueue* queue, void** arFunctorC)
{
    ScopedThreadContext context(0x73);
    BSAutoLock guard(&queue->lock);
    uint32_t index = queue->currentIndex;
    if (index < queue->entries.count.size) {
        void** slot = &queue->entries.GetData()[index];
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            FootIKUtils_FootIKUtilFunctor_operator_call(*arFunctorC, *slot);
    }
}
}   // namespace ns_BSAnimationGraphManager_VisitActiveGraph_FootIKUtils

// @f4 0x140fa1b20  shared/animation/animationsystemutils_visitor.h:38
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_FootIKUtils {
struct UnkTyped
{
    void* type;  // 00
};

struct UnkOwner
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int FootIKUtils_FootIKUtilFunctor_operator_call(void* handler, void* object, UnkTyped* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_operator_call_FootIKUtils(UnkOwner* owner, void** aspGraph)
{
    int result = 1;
    if (*aspGraph)
    {
        UnkTyped* typed = BShkbAnimationGraph_GetGraphTypeImpl(*aspGraph);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = FootIKUtils_FootIKUtilFunctor_operator_call(owner->handler, *aspGraph, typed);
        }
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_FootIKUtils

// @f4 0x142ab42c0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FootIKUtils {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FootIKUtils();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FootIKUtils() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FootIKUtils);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FootIKUtils

// @f4 0x142ab42f0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_FootIKUtils()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ab4300  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FootIKUtils {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FootIKUtils();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FootIKUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FootIKUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FootIKUtils

// @f4 0x142ab4310  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FootIKUtils {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FootIKUtils();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FootIKUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FootIKUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FootIKUtils

// @f4 0x142ab4320  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FootIKUtils();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FootIKUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FootIKUtils);
}

// @f4 0x142ab4330  bscore/bscoremath.h:47
namespace ns_init_DEG_15_FootIKUtils {
extern float DEG_1_FootIKUtils;
extern float DEG_15_FootIKUtils;

// Derives one global setting from another at startup.
void init_DEG_15_FootIKUtils()
{
    DEG_15_FootIKUtils = DEG_1_FootIKUtils * 15.0f;
}
}   // namespace ns_init_DEG_15_FootIKUtils

// @f4 0x142ab4350  bscore/bscoremath.h:44
namespace ns_init_DEG_1_FootIKUtils {
extern float DEG_TO_RAD_FootIKUtils;
extern float DEG_1_FootIKUtils;

void init_DEG_1_FootIKUtils()
{
    DEG_1_FootIKUtils = DEG_TO_RAD_FootIKUtils;
}
}   // namespace ns_init_DEG_1_FootIKUtils

// @f4 0x142ab4370  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_FootIKUtils[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_FootIKUtils()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_FootIKUtils, 0);
}

// @f4 0x142ab4380  game/ai/animation/FootIKUtils.cpp:34
namespace ns_init_FootIKUtils_WorldFromModelFeedbackGainSC {
class BSFixedString;

extern BSFixedString WorldFromModelFeedbackGainSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_FootIKUtils_WorldFromModelFeedbackGainSC();

// src: The initializer's string literal supplies the name.
void InitializeMWorldFromModelFeedbackGainFixedString()
{
    BSFixedString_ctor_char(&WorldFromModelFeedbackGainSC, "m_worldFromModelFeedbackGain");
    atexit_atonexit(atexit_FootIKUtils_WorldFromModelFeedbackGainSC);
}
}   // namespace ns_init_FootIKUtils_WorldFromModelFeedbackGainSC

// @f4 0x142ab43b0  game/ai/animation/FootIKUtils.cpp:30
namespace ns_init_FootIKUtils_alignWithGroundRotationNameSC {
class BSFixedString;

extern BSFixedString alignWithGroundRotationNameSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_FootIKUtils_alignWithGroundRotationNameSC();

// src: The initializer's string literal supplies the name.
void InitializeMAlignWithGroundRotationFixedString()
{
    BSFixedString_ctor_char(&alignWithGroundRotationNameSC, "m_alignWithGroundRotation");
    atexit_atonexit(atexit_FootIKUtils_alignWithGroundRotationNameSC);
}
}   // namespace ns_init_FootIKUtils_alignWithGroundRotationNameSC

// @f4 0x142ab43e0  game/ai/animation/FootIKUtils.cpp:147
namespace ns_init_FootIKUtils_bFootIKFeedback {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting FootIKUtils_bFootIKFeedback;   // INISetting "bFootIKFeedback:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_FootIKUtils_bFootIKFeedback();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bFootIKFeedback:Animation": registers it with the INISettingCollection.
// src: STRING "bFootIKFeedback:Animation" (the key of the setting at FootIKUtils_bFootIKFeedback)
void InitINISetting_bFootIKFeedback_Animation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&FootIKUtils_bFootIKFeedback);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_FootIKUtils_bFootIKFeedback);
}
}   // namespace ns_init_FootIKUtils_bFootIKFeedback

// @f4 0x142ab4440  game/ai/animation/FootIKUtils.cpp:31
namespace ns_init_FootIKUtils_errorOutTranslationNameSC {
class BSFixedString;

extern BSFixedString errorOutTranslationNameSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_FootIKUtils_errorOutTranslationNameSC();

// src: The initializer's string literal supplies the name.
void InitializeMErrorOutTranslationFixedString()
{
    BSFixedString_ctor_char(&errorOutTranslationNameSC, "m_errorOutTranslation");
    atexit_atonexit(atexit_FootIKUtils_errorOutTranslationNameSC);
}
}   // namespace ns_init_FootIKUtils_errorOutTranslationNameSC

// @f4 0x142ab4470  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_FootIKUtils;
extern float fBS2HkScaleSC_FootIKUtils;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_FootIKUtils()
{
    fBS2HkScaleSC_FootIKUtils = 1.0f / fHk2BSScaleSC_FootIKUtils;
}

// @f4 0x142ab4490  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_FootIKUtils {
extern float DEG_15_FootIKUtils;
extern float fMaxAngleToConsiderForwardC_FootIKUtils;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_FootIKUtils()
{
    fMaxAngleToConsiderForwardC_FootIKUtils = DEG_15_FootIKUtils;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_FootIKUtils

// @f4 0x142ab44b0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_FootIKUtils {
extern float DEG_1_FootIKUtils;
extern float fSmallAngleS_FootIKUtils;

void init_Movement_Constants_fSmallAngleS_FootIKUtils()
{
    fSmallAngleS_FootIKUtils = DEG_1_FootIKUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_FootIKUtils

// @f4 0x142ab44d0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_FootIKUtils {
extern float DEG_1_FootIKUtils;
extern float fSmallAngleSpeedS_FootIKUtils;

void init_Movement_Constants_fSmallAngleSpeedS_FootIKUtils()
{
    fSmallAngleSpeedS_FootIKUtils = DEG_1_FootIKUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_FootIKUtils

// @f4 0x142ab44f0  game/ai/animation/FootIKUtils.cpp:33
namespace ns_init_FootIKUtils_footIKPlantedGainSC {
class BSFixedString;

extern BSFixedString footIKPlantedGainSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_FootIKUtils_footIKPlantedGainSC();

// src: The initializer's string literal supplies the name.
void InitializeFikFootplantedgainFixedString()
{
    BSFixedString_ctor_char(&footIKPlantedGainSC, "fik_footplantedgain");
    atexit_atonexit(atexit_FootIKUtils_footIKPlantedGainSC);
}
}   // namespace ns_init_FootIKUtils_footIKPlantedGainSC

// @f4 0x142ab4520  game/ai/animation/FootIKUtils.cpp:32
namespace ns_init_FootIKUtils_humanoidFootIKDisableNameSC {
class BSFixedString;

extern BSFixedString humanoidFootIKDisableNameSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_FootIKUtils_humanoidFootIKDisableNameSC();

// src: The initializer's string literal supplies the name.
void InitializeBHumanoidFootIKDisableFixedString()
{
    BSFixedString_ctor_char(&humanoidFootIKDisableNameSC, "bHumanoidFootIKDisable");
    atexit_atonexit(atexit_FootIKUtils_humanoidFootIKDisableNameSC);
}
}   // namespace ns_init_FootIKUtils_humanoidFootIKDisableNameSC

// @f4 0x142ab4550  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_FootIKUtils {
extern float fBS2HkScaleSC_FootIKUtils;
extern float vBS2HkScaleSC_FootIKUtils;
extern float vBS2HkScaleSC_m128_f32_1_FootIKUtils;
extern float vBS2HkScaleSC_m128_f32_2_FootIKUtils;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_FootIKUtils()
{
    vBS2HkScaleSC_FootIKUtils = fBS2HkScaleSC_FootIKUtils;
    vBS2HkScaleSC_m128_f32_1_FootIKUtils = fBS2HkScaleSC_FootIKUtils;
    vBS2HkScaleSC_m128_f32_2_FootIKUtils = fBS2HkScaleSC_FootIKUtils;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_FootIKUtils

// @f4 0x142ab4580  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_FootIKUtils {
extern float fHk2BSScaleSC_FootIKUtils;
extern float vHk2BSScaleSC_FootIKUtils;
extern float vHk2BSScaleSC_m128_f32_1_FootIKUtils;
extern float vHk2BSScaleSC_m128_f32_2_FootIKUtils;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_FootIKUtils()
{
    vHk2BSScaleSC_FootIKUtils = fHk2BSScaleSC_FootIKUtils;
    vHk2BSScaleSC_m128_f32_1_FootIKUtils = fHk2BSScaleSC_FootIKUtils;
    vHk2BSScaleSC_m128_f32_2_FootIKUtils = fHk2BSScaleSC_FootIKUtils;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_FootIKUtils

// @f4 0x142be8150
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

// @f4 0x142be81b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FootIKUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FootIKUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FootIKUtils

// @f4 0x142be81c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FootIKUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FootIKUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FootIKUtils

// @f4 0x142be81d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FootIKUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FootIKUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FootIKUtils

// @f4 0x142be81e0
namespace ns_atexit_FootIKUtils_WorldFromModelFeedbackGainSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorldFromModelFeedbackGainSC;
void BSFixedString_dtor(void *object);

void atexit_FootIKUtils_WorldFromModelFeedbackGainSC() { BSFixedString_dtor(&WorldFromModelFeedbackGainSC); }
}   // namespace ns_atexit_FootIKUtils_WorldFromModelFeedbackGainSC

// @f4 0x142be81f0
namespace ns_atexit_FootIKUtils_alignWithGroundRotationNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char alignWithGroundRotationNameSC;
void BSFixedString_dtor(void *object);

void atexit_FootIKUtils_alignWithGroundRotationNameSC() { BSFixedString_dtor(&alignWithGroundRotationNameSC); }
}   // namespace ns_atexit_FootIKUtils_alignWithGroundRotationNameSC

// @f4 0x142be8200
namespace ns_atexit_FootIKUtils_bFootIKFeedback {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* FootIKUtils_bFootIKFeedback;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bFootIKFeedback:Animation" (the key of the setting at FootIKUtils_bFootIKFeedback)
void DestroyINISetting_bFootIKFeedback_Animation()
{
	FootIKUtils_bFootIKFeedback = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&FootIKUtils_bFootIKFeedback));
	Setting_dtor(&FootIKUtils_bFootIKFeedback);
}
}   // namespace ns_atexit_FootIKUtils_bFootIKFeedback

// @f4 0x142be8240
namespace ns_atexit_FootIKUtils_errorOutTranslationNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char errorOutTranslationNameSC;
void BSFixedString_dtor(void *object);

void atexit_FootIKUtils_errorOutTranslationNameSC() { BSFixedString_dtor(&errorOutTranslationNameSC); }
}   // namespace ns_atexit_FootIKUtils_errorOutTranslationNameSC

// @f4 0x142be8250
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char footIKPlantedGainSC;
void BSFixedString_dtor(void *object);

void atexit_FootIKUtils_footIKPlantedGainSC() { BSFixedString_dtor(&footIKPlantedGainSC); }

// @f4 0x142be8260
namespace ns_atexit_FootIKUtils_humanoidFootIKDisableNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char humanoidFootIKDisableNameSC;
void BSFixedString_dtor(void *object);

void atexit_FootIKUtils_humanoidFootIKDisableNameSC() { BSFixedString_dtor(&humanoidFootIKDisableNameSC); }
}   // namespace ns_atexit_FootIKUtils_humanoidFootIKDisableNameSC
