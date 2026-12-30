// Functions of game/ai/combat/CombatBehaviorFindAttackLocation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "AITimeStamp.h"

// @f4 0x142abd3b0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatBehaviorFindAttackLocation[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorFindAttackLocation()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorFindAttackLocation, 0);
}

// @f4 0x142abd3c0  game/ai/combat/CombatBehaviorFindAttackLocation.cpp:48
namespace ns_init_FindAttackLocationFailedTimeStampKey {

// Named key into a combat blackboard holding a value of type T.
template <class T>
class CombatBlackboardKey {
public:
    virtual ~CombatBlackboardKey();

    const char* name;
};

class CombatBlackboardKeyRegistry;

extern __declspec(thread) uint32_t etMemContextS;   // per-thread allocation context
extern uint8_t FindAttackLocationFailedTimeStampKey[];                     // the FindAttackLocationFailedTimeStamp key
void CombatBlackboardMemberBase_ctor(void* key, const char* name);    // initializes the key's name
CombatBlackboardKeyRegistry* BSTSingletonImplicit_CombatBlackboardManager_QInstance();       // returns the key registry
void CombatBlackboardManager_AddMember(CombatBlackboardKeyRegistry* registry, void* key);
void atexit_FindAttackLocationFailedTimeStampKey();                               // destroys the key at exit
int atexit_atonexit(void (*func)());

// src: STRING "FindAttackLocationFailedTimeStamp" (dynamic initializer of the combat blackboard key)
int InitFindAttackLocationFailedTimeStampKey()
{
    CombatBlackboardMemberBase_ctor(FindAttackLocationFailedTimeStampKey, "FindAttackLocationFailedTimeStamp");
    new (FindAttackLocationFailedTimeStampKey) CombatBlackboardKey<AITimeStamp>;
    uint32_t savedContext = etMemContextS;
    etMemContextS = 0x71;
    CombatBlackboardManager_AddMember(BSTSingletonImplicit_CombatBlackboardManager_QInstance(), FindAttackLocationFailedTimeStampKey);
    etMemContextS = savedContext;
    return atexit_atonexit(atexit_FindAttackLocationFailedTimeStampKey);
}
}   // namespace ns_init_FindAttackLocationFailedTimeStampKey

// @f4 0x142abd440  game/ai/combat/CombatBehaviorFindAttackLocation.cpp:74
namespace ns_init_FindAttackLocationTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeFindAttackLocation {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeFindAttackLocation FindAttackLocationTree;
// vtable of CombatBehaviorTreeFindAttackLocation (src: RTTI)
extern const void* const CombatBehaviorTreeFindAttackLocation_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_FindAttackLocationTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "FindAttackLocation": dynamic initializer of the global CombatBehaviorTreeFindAttackLocation
void InitCombatBehaviorTreeFindAttackLocation()
{
    CombatBehaviorTree_ctor(&FindAttackLocationTree, "FindAttackLocation");
    FindAttackLocationTree.vtable = CombatBehaviorTreeFindAttackLocation_vftable;
    atexit_atonexit(atexit_FindAttackLocationTree);
}
}   // namespace ns_init_FindAttackLocationTree

// @f4 0x142abd480  game/ai/combat/CombatBehaviorFindAttackLocation.cpp:226
namespace ns_init_autoRegisterCombatPathingRequestFindAttackLocation {

struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindAttackLocation(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFindAttackLocation(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindAttackLocation(StaticSlot* slot);
int atexit_atonexit(void (*callback)());
void atexit_autoRegisterCombatPathingRequestFindAttackLocation();

extern StaticSlot autoRegisterCombatPathingRequestFindAttackLocation;
extern StaticSlot autoRegisterCombatPathingRequestFindAttackLocation_at_8;
extern StaticSlot autoRegisterCombatPathingRequestFindAttackLocation_at_10;
extern StaticSlot autoRegisterCombatPathingRequestFindAttackLocation_at_18;
extern StaticSlot autoRegisterCombatPathingRequestFindAttackLocation_at_20;
extern StaticSlot autoRegisterCombatPathingRequestFindAttackLocation_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_27;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_29;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_30;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_31;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_32;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestFindAttackLocation() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindAttackLocation(&autoRegisterCombatPathingRequestFindAttackLocation, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFindAttackLocation(&autoRegisterCombatPathingRequestFindAttackLocation_at_8, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindAttackLocation(&autoRegisterCombatPathingRequestFindAttackLocation_at_10);
    autoRegisterCombatPathingRequestFindAttackLocation.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_27;
    autoRegisterCombatPathingRequestFindAttackLocation_at_8.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_28;
    autoRegisterCombatPathingRequestFindAttackLocation_at_10.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_29;
    autoRegisterCombatPathingRequestFindAttackLocation_at_18.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_30;
    autoRegisterCombatPathingRequestFindAttackLocation_at_20.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_31;
    autoRegisterCombatPathingRequestFindAttackLocation_at_28.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_32;
    atexit_atonexit(atexit_autoRegisterCombatPathingRequestFindAttackLocation);
}
}   // namespace ns_init_autoRegisterCombatPathingRequestFindAttackLocation

// @f4 0x142abd520  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_CombatBehaviorFindAttackLocation;
extern float fBS2HkScaleSC_CombatBehaviorFindAttackLocation;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorFindAttackLocation()
{
    fBS2HkScaleSC_CombatBehaviorFindAttackLocation = 1.0f / fHk2BSScaleSC_CombatBehaviorFindAttackLocation;
}

// @f4 0x142abd540  bspathfinding/MovementDefines.h:247
extern float DEG_15_CombatBehaviorFindAttackLocation;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorFindAttackLocation;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorFindAttackLocation()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorFindAttackLocation = DEG_15_CombatBehaviorFindAttackLocation;
}

// @f4 0x142abd560  bspathfinding/MovementDefines.h:205
extern float DEG_1_CombatBehaviorFindAttackLocation;
extern float fSmallAngleS_CombatBehaviorFindAttackLocation;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorFindAttackLocation()
{
    fSmallAngleS_CombatBehaviorFindAttackLocation = DEG_1_CombatBehaviorFindAttackLocation;
}

// @f4 0x142abd580  bspathfinding/MovementDefines.h:208
extern float DEG_1_CombatBehaviorFindAttackLocation;
extern float fSmallAngleSpeedS_CombatBehaviorFindAttackLocation;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorFindAttackLocation()
{
    fSmallAngleSpeedS_CombatBehaviorFindAttackLocation = DEG_1_CombatBehaviorFindAttackLocation;
}

// @f4 0x142abd5a0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_CombatBehaviorFindAttackLocation;
extern float vBS2HkScaleSC_CombatBehaviorFindAttackLocation;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorFindAttackLocation;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorFindAttackLocation;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorFindAttackLocation()
{
	vBS2HkScaleSC_CombatBehaviorFindAttackLocation = fBS2HkScaleSC_CombatBehaviorFindAttackLocation;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorFindAttackLocation = fBS2HkScaleSC_CombatBehaviorFindAttackLocation;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorFindAttackLocation = fBS2HkScaleSC_CombatBehaviorFindAttackLocation;
}

// @f4 0x142abd5d0  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_CombatBehaviorFindAttackLocation;
extern float vHk2BSScaleSC_CombatBehaviorFindAttackLocation;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorFindAttackLocation;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorFindAttackLocation;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorFindAttackLocation()
{
	vHk2BSScaleSC_CombatBehaviorFindAttackLocation = fHk2BSScaleSC_CombatBehaviorFindAttackLocation;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorFindAttackLocation = fHk2BSScaleSC_CombatBehaviorFindAttackLocation;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorFindAttackLocation = fHk2BSScaleSC_CombatBehaviorFindAttackLocation;
}

// @f4 0x142bec000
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

// @f4 0x142bec060
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFindAttackLocation()
{
}

// @f4 0x142bec070
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFindAttackLocation()
{
}

// @f4 0x142bec080
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFindAttackLocation()
{
}

// @f4 0x142bec090
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FindAttackLocationFailedTimeStampKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_FindAttackLocationFailedTimeStampKey() { CombatBlackboardMemberBase_dtor(&FindAttackLocationFailedTimeStampKey); }

// @f4 0x142bec0a0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FindAttackLocationTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_FindAttackLocationTree() { CombatBehaviorTree_dtor(&FindAttackLocationTree); }

// @f4 0x142bec0b0
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IPathBuilderFactoryBase_vftable[];
extern unsigned char IBSTCreator_BSPathingRequest_vftable[];
extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* autoRegisterCombatPathingRequestFindAttackLocation;
extern void* autoRegisterCombatPathingRequestFindAttackLocation_at_8;
extern void* autoRegisterCombatPathingRequestFindAttackLocation_at_10;
extern void* autoRegisterCombatPathingRequestFindAttackLocation_at_18;
extern void* autoRegisterCombatPathingRequestFindAttackLocation_at_20;
extern void* autoRegisterCombatPathingRequestFindAttackLocation_at_28;

void* atexit_autoRegisterCombatPathingRequestFindAttackLocation()
{
    autoRegisterCombatPathingRequestFindAttackLocation_at_28 = IBSTCreator_CombatObjectBase_vftable;
    autoRegisterCombatPathingRequestFindAttackLocation_at_20 = IBSTCreator_CombatObjectBase_vftable;
    autoRegisterCombatPathingRequestFindAttackLocation_at_18 = IBSTCreator_CombatObjectBase_vftable;
    autoRegisterCombatPathingRequestFindAttackLocation_at_10 = IBSTCreator_CombatObjectBase_vftable;
    autoRegisterCombatPathingRequestFindAttackLocation_at_8 = IPathBuilderFactoryBase_vftable;
    autoRegisterCombatPathingRequestFindAttackLocation = IBSTCreator_BSPathingRequest_vftable;
    return IBSTCreator_BSPathingRequest_vftable;
}

// @f4 0x142bec0f0
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSTSingletonImplicit_instance_CombatBehaviorContextFindAttackLocation;
void BSTArray_DestructItems_CombatStaticBlackboardMemberBase(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextFindAttackLocation()
{
    if (BSTSingletonImplicit_instance_CombatBehaviorContextFindAttackLocation.heap.data) {
        BSTArray_DestructItems_CombatStaticBlackboardMemberBase(&BSTSingletonImplicit_instance_CombatBehaviorContextFindAttackLocation, 0, BSTSingletonImplicit_instance_CombatBehaviorContextFindAttackLocation.base.size);
        BSTSingletonImplicit_instance_CombatBehaviorContextFindAttackLocation.heap.Deallocate();
        BSTSingletonImplicit_instance_CombatBehaviorContextFindAttackLocation.base.size = 0;
    }
    BSTArrayBase_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextFindAttackLocation.base);
    BSTArrayHeapAllocator_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextFindAttackLocation.heap);
}

// @f4 0x142bec150
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindAllyAttackLocation;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindAllyAttackLocation() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindAllyAttackLocation); }

// @f4 0x142bec160
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindAttackLocation;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindAttackLocation() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindAttackLocation); }

// @f4 0x142bec170
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindHoldPositionAttackLocation;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindHoldPositionAttackLocation() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindHoldPositionAttackLocation); }

// @f4 0x142bec180
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindLateralAttackLocation;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindLateralAttackLocation() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindLateralAttackLocation); }

// @f4 0x142bec190
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSetBlackboardData;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSetBlackboardData() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSetBlackboardData); }
