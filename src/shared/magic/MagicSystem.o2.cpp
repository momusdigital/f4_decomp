// Functions of shared/magic/MagicSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <stdint.h>
#include <new>
#include "shared/ManagedObject.h"
#include "shared/MatchContext.h"
#include "shared/PointerList.h"
#include "shared/MagicItemTraversalFunctor.h"
#include "fields/BGSEquipSlot.h"
#include "enums/BSContainer.h"
#include "enums/MagicSystem.h"

// @f4 0x14007b8a0  shared/magic/MagicSystem.cpp:239
namespace ns_MagicSystem_SetShowMagicStats {
extern "C" char bShowMagicStats;

// src: reasoned - stores a byte into a global
void MagicSystem_SetShowMagicStats(bool abShow)
{
    bShowMagicStats = abShow;
}
}   // namespace ns_MagicSystem_SetShowMagicStats

// @f4 0x14007b8b0  shared/magic/MagicSystem.cpp:246
namespace ns_MagicSystem_GetShowMagicStats {
extern uint8_t bShowMagicStats;

uint32_t MagicSystem_GetShowMagicStats()
{
    return bShowMagicStats;
}
}   // namespace ns_MagicSystem_GetShowMagicStats

// @f4 0x14007b8c0  shared/magic/MagicSystem.cpp:292
struct SharedMagicDefaults;
extern SharedMagicDefaults* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

// src: reasoned name; selects a default form by category and validates its form type.
TESForm* SelectDefaultMagicForm(uint32_t category)
{
    SharedMagicDefaults* defaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    TESForm* const* choices = reinterpret_cast<TESForm* const*>(reinterpret_cast<const uint8_t*>(defaults) + 0x590);
    TESForm* form = choices[category == 11];
    if (form && form->cFormType == 0x84)
        return form;
    return 0;
}

// @f4 0x14007b900  shared/magic/MagicSystem.cpp:302
extern float fInvisibilityMaxRefraction_uValue_str;

float MagicSystem_GetInvisibilityMaxRefraction()
{
    return fInvisibilityMaxRefraction_uValue_str;
}

// @f4 0x14007b910  shared/magic/MagicSystem.cpp:307
extern float fInvisibilityMinRefraction_uValue_str;

float MagicSystem_GetInvisibilityMinRefraction()
{
    return fInvisibilityMinRefraction_uValue_str;
}

// @f4 0x14007b920  shared/magic/MagicSystem.cpp:316
extern "C" float fMagicBallOptimalDistance_uValue_str, fMagicBallMaximumDistance_uValue_str, fMagicBoltOptimalDistance_uValue_str, fMagicBoltMaximumDistance_uValue_str;
extern "C" float fMagicSprayOptimalDistance_uValue_str, fMagicSprayMaximumDistance_uValue_str, fMagicFogOptimalDistance_uValue_str, fMagicFogMaximumDistance_uValue_str;

void MagicSystem_GetProjectileDistance(int mode, float* a, float* b)
{
    *a = 1000.0f;
    *b = 2000.0f;
    switch (mode) {
    case 1: *a = fMagicBoltOptimalDistance_uValue_str; *b = fMagicBoltMaximumDistance_uValue_str; break;
    case 2: *a = fMagicSprayOptimalDistance_uValue_str; *b = fMagicSprayMaximumDistance_uValue_str; break;
    case 3: *a = fMagicFogOptimalDistance_uValue_str; *b = fMagicFogMaximumDistance_uValue_str; break;
    default: *a = fMagicBallOptimalDistance_uValue_str; *b = fMagicBallMaximumDistance_uValue_str; break;
    }
}

// @f4 0x14007b9b0  shared/magic/MagicSystem.cpp:440
namespace ns_MagicSystem_GetMagicNodeName {
class BSFixedString;
extern BSFixedString FixedStrings_strHeadMagicNode;
extern BSFixedString FixedStrings_strLeftMagicNode;
extern BSFixedString FixedStrings_strRightMagicNode;

// src: the string initializers identify the left and right magic nodes and the head.
const BSFixedString& GetMagicCastingNodeName(unsigned int aeSource)
{
    switch (aeSource) {
    case MagicSystem::LEFT_HAND:
        return FixedStrings_strLeftMagicNode;
    case MagicSystem::RIGHT_HAND:
        return FixedStrings_strRightMagicNode;
    default:
        return FixedStrings_strHeadMagicNode;
    }
}
}   // namespace ns_MagicSystem_GetMagicNodeName

// @f4 0x14007b9e0  shared/magic/MagicSystem.cpp:257
extern const char* const pCastingSourceNames[];

// src: the table contains the names Left, Right, Voice, Instant.
const char* GetCastingSourceName(int source)
{
    if (source < 4)
        return pCastingSourceNames[source];
    return "unknown";
}

// @f4 0x14007ba10  shared/magic/MagicSystem.cpp:265
extern const char* const pWardStateNames[];

// src: the table contains the names None, Absorb, Break.
const char* GetWardStateName(int state)
{
    if (state < 3)
        return pWardStateNames[state];
    return "unknown";
}

// @f4 0x14007ba40  shared/magic/MagicSystem.cpp:419
struct Inner7040 { char pad[0x70]; unsigned int flags; };
struct Obj7040 { char pad[0x10]; Inner7040* inner; };
__inline bool bit18(unsigned int f) { unsigned int s = f >> 18; return (s & 1) != 0; }
bool MagicSystem_CheckBoundItemEffects(Obj7040* a, Obj7040* b)
{
    return a && b && bit18(a->inner->flags) && bit18(b->inner->flags);
}

// @f4 0x14007ba80  shared/magic/MagicSystem.cpp:502
extern float fMagicCasterTargetUpdateInterval_uValue_str;

float MagicSystem_GetMagicCasterTargetUpdateInterval()
{
    return fMagicCasterTargetUpdateInterval_uValue_str;
}

// @f4 0x14007ba90  shared/magic/MagicSystem.cpp:529
namespace ns_MagicSystem_GetCannotCastString {
typedef void* Ptr;
extern "C" Ptr sMagicCastOKText_uValue_str, sMagicCastInsufficientMagicka_uValue_str, sMagicCastPowerUsed_uValue_str, sMagicCastRangedUnderwater_uValue_str;
extern "C" Ptr sMagicCastMultiCast_uValue_str, sMagicCastShoutWhileCasting_uValue_str, sMagicCastCastWhileShouting_uValue_str, sMagicCastInsufficientItemCharge_uValue_str;
extern "C" uint32_t EffectNoCastReasonsA_iSize;

typedef void* (*Fn)();
extern "C" Fn* EffectNoCastReasonsA;

void* MagicSystem_GetCannotCastString(int aeReason)
{
    switch (aeReason) {
    case MagicSystem::NOCAST_MAGICKA: return sMagicCastInsufficientMagicka_uValue_str;
    case MagicSystem::NOCAST_POWERUSED: return sMagicCastPowerUsed_uValue_str;
    case MagicSystem::NOCAST_RANGEDUNDERWATER: return sMagicCastRangedUnderwater_uValue_str;
    case MagicSystem::NOCAST_MULTIPLECAST: return sMagicCastMultiCast_uValue_str;
    case MagicSystem::NOCAST_ITEM_CHARGE: return sMagicCastInsufficientItemCharge_uValue_str;
    case MagicSystem::NOCAST_SHOUTWHILECASTING: return sMagicCastShoutWhileCasting_uValue_str;
    case MagicSystem::NOCAST_CASTWHILESHOUTING: return sMagicCastCastWhileShouting_uValue_str;
    }
    if (aeReason >= MagicSystem::NOCAST_CUSTOMREASON_START) {
        uint32_t k = (uint32_t)(aeReason - 100);
        if (k < EffectNoCastReasonsA_iSize) {
            Fn f = EffectNoCastReasonsA[k];
            if (f) return f();
        }
    }
    return sMagicCastOKText_uValue_str;
}
}   // namespace ns_MagicSystem_GetCannotCastString

// @f4 0x14007bb40  shared/magic/MagicSystem.cpp:512
extern "C" {
extern BSTArrayHeapAllocator EffectNoCastReasonsA;
extern BSTArrayBase EffectNoCastReasonsA_iSize;
}

// src: reasoned name
uint32_t AppendPointerAndGetId(void* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&EffectNoCastReasonsA);
    uint32_t index = EffectNoCastReasonsA_iSize.AddUninitialized(
        allocator, EffectNoCastReasonsA.capacity, sizeof(void*));
    if (index != UINT32_MAX) {
        void** slot = static_cast<void**>(EffectNoCastReasonsA.data) + index;
        new (slot) void*(value);
    }
    return index + 100;
}

// @f4 0x14007bbd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MagicSystem_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool MagicSystem_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_MagicSystem_lambda_3917b636_operator_call

// @f4 0x14007bc20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicSystem_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MagicSystem_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_MagicSystem_lambda_4b841932_operator_call

// @f4 0x14007bc90  bsmain/Setting.h:704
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

int MagicSystem_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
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

// @f4 0x14007bcf0  bsmain/Setting.h:728
struct S { uint8_t* flag; void* obj; };
int MagicSystem_lambda_8070c6ed_operator_call(S* self, void* a, void* b) {
    if (b) {
        void* obj = self->obj;
        uint8_t* flag = self->flag;
        void** vt = *(void***)obj;
        bool r = ((bool(*)(void*, void*))vt[4])(obj, b);
        *flag &= (uint8_t)r;
    }
    return 1;
}

// @f4 0x14007bd40  shared/magic/MagicSystem.cpp:283
// mov eax, 5. // src: reasoned name

int MagicSystem_MagicSkillToSchool(void)
{
    return 5;
}

// @f4 0x14007bd50  shared/magic/MagicSystem.cpp:495
namespace ns_MagicSystem_GetMagicItemDescription {
struct MagicItem;
struct EffectItem;
struct DescriptionBuffer;

class MagicItemTraversalFunctor {
public:
    MagicItemTraversalFunctor() : traversalStateLow(0), traversalStateHigh(0) {}
    virtual ~MagicItemTraversalFunctor() {}
    virtual unsigned int GetMagicItemDescriptionFunctor_operator_call(EffectItem* effect) = 0;

private:
    unsigned int traversalStateLow;
    unsigned int traversalStateHigh;
};

class GetMagicItemDescriptionFunctor : public MagicItemTraversalFunctor {
public:
    GetMagicItemDescriptionFunctor(DescriptionBuffer* output, void* context, void* options)
        : description(output), effectContext(context), descriptionOptions(options), hasText(false) {}
    virtual unsigned int GetMagicItemDescriptionFunctor_operator_call(EffectItem* effect);

private:
    DescriptionBuffer* description;
    void* effectContext;
    void* descriptionOptions;
    bool hasText;
};

extern "C" unsigned int MagicItem_Traverse(MagicItem* item, MagicItemTraversalFunctor* visitor);

extern "C" void MagicSystem_GetMagicItemDescription(DescriptionBuffer* arBuffer, MagicItem* apMagicItem, void* apBeginTagFormat, void* apEndTagFormat)
{
    GetMagicItemDescriptionFunctor func(arBuffer, apBeginTagFormat, apEndTagFormat);
    MagicItem_Traverse(apMagicItem, &func);
}
}   // namespace ns_MagicSystem_GetMagicItemDescription

// @f4 0x14007bdb0  shared/magic/MagicSystem.cpp:369
// Returns zero.
int MagicSystem_CheckEffectFlares()
{
    return 0;
}

// @f4 0x14007bdc0  shared/magic/MagicSystem.cpp:395
uint32_t MagicSystem_CheckEffectTriggersFlare()
{
    return 0;
}

// @f4 0x14007bdd0  shared/tesforms/character/BGSEquipSlot.h:67
void* MagicSystem_lambda_37dac662_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x14007bde0  shared/tesforms/character/BGSEquipSlot.h:67
// Compares a doubly-dereferenced pointer with a field of another object. // src: reasoned name

int CompareNested(void* self, void* other)
{
    void* p = *(void**)self;
    p = *(void**)p;
    return *(void* *)&((fields::BGSEquipSlot *)other)->pConditionActorValue != p;
}

// @f4 0x14007be00  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* MagicSystem_lambda_ad1cfdba_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14007be10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MagicSystem_lambda_ad1cfdba_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool MagicSystem_lambda_ad1cfdba_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_MagicSystem_lambda_ad1cfdba_operator_call

// @f4 0x14007be90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MagicSystem_lambda_ef215d61_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool MagicSystem_lambda_ef215d61_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_MagicSystem_lambda_ef215d61_operator_call

// @f4 0x14007bf10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MagicSystem_lambda_39ad0faf_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool MagicSystem_lambda_39ad0faf_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_MagicSystem_lambda_39ad0faf_operator_call

// @f4 0x14007bfa0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicSystem_lambda_aa5dea73_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool MagicSystem_lambda_aa5dea73_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MagicSystem_lambda_aa5dea73_operator_call

// @f4 0x14007bfc0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MagicSystem_lambda_aa5dea73_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x14007bff0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicSystem_lambda_a16b2b78_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MagicSystem_lambda_a16b2b78_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_MagicSystem_lambda_a16b2b78_operator_call

// @f4 0x14007c040  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicSystem_lambda_a16b2b78_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MagicSystem_lambda_a16b2b78_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_MagicSystem_lambda_a16b2b78_helper_func_cdecl

// @f4 0x14007c0c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicSystem_lambda_bdfd0690_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MagicSystem_lambda_bdfd0690_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_MagicSystem_lambda_bdfd0690_operator_call

// @f4 0x14007c110  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicSystem_lambda_bdfd0690_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MagicSystem_lambda_bdfd0690_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_MagicSystem_lambda_bdfd0690_helper_func_cdecl

// @f4 0x14007c230  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_c92b0049 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_15c2dda6_lambda_37dac662(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_c92b0049(PointerList* list, MatchContext* functor) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_15c2dda6_lambda_37dac662(element, functor->first, functor->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_c92b0049

// @f4 0x14007c2b0  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_15c2dda6_lambda_37dac662 {
// Visits a tree of nodes: a leaf answers whether its value differs from the one wanted; an inner node that is
// switched off answers 1 at once, otherwise its children are visited in order until one answers other than 1.


class Visitor;
class Value;

class BGSEquipSlot
{
public:
    // The children, a BSTArray of node pointers.
    class ChildArray
    {
    public:
        bool empty() const { return items.size == 0; }
        BGSEquipSlot** begin() const { return empty() ? 0 : reinterpret_cast<BGSEquipSlot**>(allocator.data); }
        BGSEquipSlot** end() const { return empty() ? 0 : reinterpret_cast<BGSEquipSlot**>(allocator.data) + items.size; }

        BSTArrayHeapAllocator allocator;
        BSTArrayBase items;
    };

    bool IsEnabled() const { return (uiFlags & 2) == 0; }

    uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_15c2dda6_lambda_37dac662(Visitor* visitor, Value** const& wanted);

    unsigned char unknown000[0x20];
    ChildArray children;
    uint32_t uiFlags;
    Value* pConditionActorValue;
};

uint32_t BGSEquipSlot::BGSEquipSlot_ForEachBaseSlot_lambda_15c2dda6_lambda_37dac662(Visitor* arCheckSlotFunctor, Value** const& arFunctor)
{
    if (!children.empty())
    {
        if (IsEnabled())
        {
            uint32_t result = 1;
            for (BGSEquipSlot* child : children)
            {
                result = child->BGSEquipSlot_ForEachBaseSlot_lambda_15c2dda6_lambda_37dac662(arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return pConditionActorValue != *arFunctor;
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_15c2dda6_lambda_37dac662

// @f4 0x14007c380  bscore/BSTArray.inl:43
namespace ns_BSTArray_char_cdecl_void_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_char_cdecl_void_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_char_cdecl_void_BSTArrayHeapAllocator_ctor

// @f4 0x14007c3e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_char_cdecl_void_BSTArrayHeapAllocator_dtor {
struct Char_Void;  // char*_(*)(void)
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<char*_(*)(void), BSTArrayHeapAllocator>
struct Char_VoidArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Char_VoidArray::BSTArray()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_char_cdecl_void_BSTArrayHeapAllocator_dtor

// @f4 0x14007c480  shared/magic/MagicSystem.cpp:467
namespace ns_GetMagicItemDescriptionFunctor_operator_call {
// src: PC_PDB_2019 0x14007c480 (declaration types; members are read and written at byte offsets)

extern float real_7f7fffff;
extern uint8_t str_empty[];
extern uint8_t str_empty_11[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
uint8_t* BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(uint8_t*, uint8_t*);
void EffectItem_GetDescription(uint8_t*, uint8_t*, uint8_t*, uint8_t*, float, float);
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

int32_t GetMagicItemDescriptionFunctor_operator_call(uint8_t* self, uint8_t* apItem)
{
    uint64_t cbuf[2];
    uint64_t v0;
    uint64_t v1;
    uint8_t* v2;
    uint8_t* v3;
    uint64_t v4;
    float t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint8_t* assign;
    uint64_t t5;
    uint64_t t6;
    uint8_t* assign2;
    uint64_t t8;
    t0 = real_7f7fffff;
    t1 = *(uint64_t*)(self + 0x20);
    t2 = *(uint64_t*)(self + 0x18);
    ((uint64_t*)(cbuf))[0] = (uint64_t)0;
    *(uint32_t*)((uint8_t*)cbuf + 0x8) = 0;
    EffectItem_GetDescription(apItem, ((uint8_t*)cbuf), (uint8_t*)t2, (uint8_t*)t1, t0, t0);
    if (((uint16_t)*(uint16_t*)((uint8_t*)cbuf + 0x8) == (uint16_t)0xffff)) {
        v0 = ((uint64_t)(uint32_t)*(uint16_t*)(cbuf + 0x8) | 0xffffffffffffffffull);
        do {
            v0 = (v0 + (uint64_t)1);
        } while ((*(uint8_t*)(((uint8_t*)(uint8_t*)*(uint64_t*)(cbuf) + v0)) != (uint8_t)0x0));
        v1 = v0;
    } else {
        v1 = (uint64_t)(uint32_t)(uint16_t)*(uint16_t*)((uint8_t*)cbuf + 0x8);
    }
    if (((uint32_t)v1 != 0)) {
        if ((*(uint8_t*)(self + 0x28) != (uint8_t)0x0)) {
            t3 = *(uint64_t*)(self + 0x10);
            assign = BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign((uint8_t*)t3, str_empty_11);
            v2 = assign;
        } else {
            v2 = (uint8_t*)v1;
        }
        t5 = *(uint64_t*)(cbuf);
        t6 = *(uint64_t*)(self + 0x10);
        assign2 = BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign((uint8_t*)t6, (uint8_t*)((t5 != (uint64_t)0) ? t5 : (uint64_t)str_empty));
        *(uint8_t*)(self + 0x28) = (uint8_t)0x1;
        v3 = assign2;
    } else {
        v3 = 0;
    }
    t8 = *(uint64_t*)(cbuf);
    if ((t8 != (uint64_t)0)) {
        if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t8, false);
        v4 = t8;
    } else {
        v4 = (uint64_t)0;
    }
    return (int32_t)1;
}
}   // namespace ns_GetMagicItemDescriptionFunctor_operator_call

// @f4 0x14007c590
#pragma push_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")
namespace ns_GetMagicItemDescriptionFunctor_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
#define MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
#endif

MagicItemTraversalFunctor* GetMagicItemDescriptionFunctor_scalar_deleting_dtor(MagicItemTraversalFunctor* object, unsigned int flags)
{
    object->MagicItemTraversalFunctor::~MagicItemTraversalFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_GetMagicItemDescriptionFunctor_scalar_deleting_dtor
#pragma pop_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")

// @f4 0x14007c5e0  bscore/BSTArray.inl:584
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_char_cdecl_void_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}

// @f4 0x14007c640  bscore/BSTArray.inl:731
namespace ns_BSTArray_char_cdecl_void_BSTArrayHeapAllocator_AddUninitialized {
struct Char_Void;  // char*_(*)(void)

// BSTArray<char*_(*)(void), BSTArrayHeapAllocator>
struct Char_VoidArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Char_VoidArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(char*_(*)(void)) */);
}
}   // namespace ns_BSTArray_char_cdecl_void_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14007c680  bscore/BSTArray.inl:1188
namespace ns_BSTArray_char_cdecl_void_BSTArrayHeapAllocator_Clear {
struct Char_Void;  // char*_(*)(void)

// BSTArray<char*_(*)(void), BSTArrayHeapAllocator>
struct Char_VoidArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Char_VoidArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_char_cdecl_void_BSTArrayHeapAllocator_Clear

// @f4 0x14007c6b0  bscore/BSTArray.inl:1452
void BSTArray_char_cdecl_void_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x14007c6c0  shared/tesforms/character/BGSEquipSlot.h:60
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* BGSEquipSlot_QConditionActorValue(UnkObject* self) {
    return self->unk40;
}

// @f4 0x14007c6d0  shared/misc/GlobalFunc.h:570
namespace ns_FixedStrings_QHeadMagicNode {
// src: reasoned name

extern unsigned char FixedStrings_strHeadMagicNode[];

void* FixedStrings_QHeadMagicNode()
{
    return FixedStrings_strHeadMagicNode;
}
}   // namespace ns_FixedStrings_QHeadMagicNode

// @f4 0x14007c6e0  shared/misc/GlobalFunc.h:571
namespace ns_FixedStrings_QLeftMagicNode {
// src: reasoned name

extern unsigned char FixedStrings_strLeftMagicNode[];

void* FixedStrings_QLeftMagicNode()
{
    return FixedStrings_strLeftMagicNode;
}
}   // namespace ns_FixedStrings_QLeftMagicNode

// @f4 0x14007c6f0  shared/tesforms/character/BGSEquipSlot.h:98
// Returns the 32-bit field at offset 0x30 of the object.
int BGSEquipSlot_QParentCount(int* object)
{
    return object[12];
}

// @f4 0x14007c700  shared/tesforms/character/BGSEquipSlot.h:51
struct Object
{
    uint32_t BGSEquipSlot_QParentsOptional() const;

    uint8_t unk00[0x38];
    uint32_t unkBits : 1; // 0x38
    uint32_t flag : 1;    // bit 1
};

// Returns flag bit 1.
uint32_t Object::BGSEquipSlot_QParentsOptional() const
{
    return flag;
}

// @f4 0x14007c710  shared/misc/GlobalFunc.h:572
namespace ns_FixedStrings_QRightMagicNode {
// src: reasoned name

extern unsigned char FixedStrings_strRightMagicNode[];

void* FixedStrings_QRightMagicNode()
{
    return FixedStrings_strRightMagicNode;
}
}   // namespace ns_FixedStrings_QRightMagicNode

// @f4 0x14007c720  bscore/BSTArray.inl:276
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_begin(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}

// @f4 0x14007c740  bscore/BSTArray.inl:297
struct S740 { void** data; char pad[8]; uint32_t count; };

void** BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_end(S740* self, void** out)
{
    uint32_t n = self->count;
    if (n == 0) { *out = 0; return out; }
    *out = self->data + n;
    return out;
}

// @f4 0x1429a4400  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicSystem {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicSystem();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicSystem() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicSystem);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicSystem

// @f4 0x1429a4430  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MagicSystem(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429a4440  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicSystem {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicSystem();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicSystem()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicSystem);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicSystem

// @f4 0x1429a4450  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicSystem();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicSystem()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicSystem);
}

// @f4 0x1429a4460  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicSystem {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicSystem();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicSystem()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicSystem);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicSystem

// @f4 0x1429a4470  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MagicSystem {
extern float DEG_1_MagicSystem;
extern float DEG_15_MagicSystem;

// Derives one global setting from another at startup.
void init_DEG_15_MagicSystem()
{
    DEG_15_MagicSystem = DEG_1_MagicSystem * 15.0f;
}
}   // namespace ns_init_DEG_15_MagicSystem

// @f4 0x1429a4490  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MagicSystem {
extern float DEG_TO_RAD_MagicSystem;
extern float DEG_1_MagicSystem;

void init_DEG_1_MagicSystem()
{
    DEG_1_MagicSystem = DEG_TO_RAD_MagicSystem;
}
}   // namespace ns_init_DEG_1_MagicSystem

// @f4 0x1429a44b0  shared/magic/MagicSystem.cpp:506
namespace ns_init_EffectNoCastReasonsA {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void BSTArrayHeapAllocator_ctor(void* object);
void BSTArrayBase_ctor(void* object);
void atexit_EffectNoCastReasonsA();
void atexit_atonexit(void (*destructor)());

extern unsigned char EffectNoCastReasonsA[];
extern unsigned char EffectNoCastReasonsA_iSize[];

void init_EffectNoCastReasonsA()
{
    BSTArrayHeapAllocator_ctor(EffectNoCastReasonsA);
    BSTArrayBase_ctor(EffectNoCastReasonsA_iSize);
    atexit_atonexit(atexit_EffectNoCastReasonsA);
}
}   // namespace ns_init_EffectNoCastReasonsA

// @f4 0x1429a44e0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_MagicSystem[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MagicSystem()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MagicSystem, 0);
}

// @f4 0x1429a44f0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_MagicSystem {
extern float fHk2BSScaleSC_MagicSystem;
extern float fBS2HkScaleSC_MagicSystem;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_MagicSystem()
{
    fBS2HkScaleSC_MagicSystem = 1.0f / fHk2BSScaleSC_MagicSystem;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_MagicSystem

// @f4 0x1429a4a50  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MagicSystem {
extern float DEG_15_MagicSystem;
extern float fMaxAngleToConsiderForwardC_MagicSystem;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MagicSystem()
{
    fMaxAngleToConsiderForwardC_MagicSystem = DEG_15_MagicSystem;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MagicSystem

// @f4 0x1429a4a70  bspathfinding/MovementDefines.h:205
extern float DEG_1_MagicSystem;
extern float fSmallAngleS_MagicSystem;

void init_Movement_Constants_fSmallAngleS_MagicSystem()
{
    fSmallAngleS_MagicSystem = DEG_1_MagicSystem;
}

// @f4 0x1429a4a90  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MagicSystem {
extern float DEG_1_MagicSystem;
extern float fSmallAngleSpeedS_MagicSystem;

void init_Movement_Constants_fSmallAngleSpeedS_MagicSystem()
{
    fSmallAngleSpeedS_MagicSystem = DEG_1_MagicSystem;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MagicSystem

// @f4 0x1429a5b30  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_MagicSystem {
extern "C" float fBS2HkScaleSC_MagicSystem;
extern "C" float vBS2HkScaleSC_MagicSystem;
extern "C" float vBS2HkScaleSC_m128_f32_1_MagicSystem;
extern "C" float vBS2HkScaleSC_m128_f32_2_MagicSystem;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_MagicSystem()
{
    float v = fBS2HkScaleSC_MagicSystem;
    vBS2HkScaleSC_MagicSystem = v;
    vBS2HkScaleSC_m128_f32_1_MagicSystem = v;
    vBS2HkScaleSC_m128_f32_2_MagicSystem = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_MagicSystem

// @f4 0x1429a5b60  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_MagicSystem {
extern "C" float fHk2BSScaleSC_MagicSystem;
extern "C" float vHk2BSScaleSC_MagicSystem;
extern "C" float vHk2BSScaleSC_m128_f32_1_MagicSystem;
extern "C" float vHk2BSScaleSC_m128_f32_2_MagicSystem;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_MagicSystem()
{
    float v = fHk2BSScaleSC_MagicSystem;
    vHk2BSScaleSC_MagicSystem = v;
    vHk2BSScaleSC_m128_f32_1_MagicSystem = v;
    vHk2BSScaleSC_m128_f32_2_MagicSystem = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_MagicSystem

// @f4 0x142b532f0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicSystem {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicSystem

// @f4 0x142b53350
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicSystem {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicSystem()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicSystem

// @f4 0x142b53360
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicSystem {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicSystem()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicSystem

// @f4 0x142b53370
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicSystem {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicSystem()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicSystem

// @f4 0x142b53380
namespace ns_atexit_EffectNoCastReasonsA {
struct Entry;

struct BSTArrayHeapAllocator
{
    Entry* pBuffer;
    uint32_t iAllocSize;
};

struct EntryArray
{
    BSTArrayHeapAllocator allocator;
    uint32_t count;
};

extern EntryArray EffectNoCastReasonsA;

void BSTArray_char_cdecl_void_BSTArrayHeapAllocator_DestructItems(EntryArray* array, uint32_t first, uint32_t count);
void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

void atexit_EffectNoCastReasonsA()
{
    EntryArray& array = EffectNoCastReasonsA;
    if (array.allocator.pBuffer)
    {
        BSTArray_char_cdecl_void_BSTArrayHeapAllocator_DestructItems(&array, 0, array.count);
        BSTArrayHeapAllocator_Deallocate(&array.allocator);
        array.count = 0;
    }
    BSTArrayBase_dtor(&array.count);
    BSTArrayHeapAllocator_dtor(&array.allocator);
}
}   // namespace ns_atexit_EffectNoCastReasonsA
