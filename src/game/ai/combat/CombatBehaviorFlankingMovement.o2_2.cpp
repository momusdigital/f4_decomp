// Functions of game/ai/combat/CombatBehaviorFlankingMovement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/IPathBuilderFactoryBase.h"
#include "shared/BSPathingRequest.h"
#include "shared/CombatObjectBase.h"
#include "fields/CombatBehaviorTreeNode.h"

// @f4 0x14113a230  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyDistract {
// CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyDistract: asks the part at +0x98 about the object (CombatPathDestinationRef_Update); on answer 1 runs CombatPath_SetState with 6, on
// answer 2 runs CombatPath_Restart.
// src: reasoned (name unknown)

struct Object;

struct Part {
    uint64_t unk00;  // 00

    int32_t CombatPathDestinationRef_Update(Object* a_owner);
};

struct Object {
    void CombatPath_SetState(uint32_t a_value);
    void CombatPath_Restart();
    void CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyDistract();

    uint64_t       unk00;  // 00
    uint64_t       unk08;  // 08
    uint64_t       unk10;  // 10
    uint64_t       unk18;  // 18
    uint64_t       unk20;  // 20
    uint64_t       unk28;  // 28
    uint64_t       unk30;  // 30
    uint64_t       unk38;  // 38
    uint64_t       unk40;  // 40
    uint64_t       unk48;  // 48
    uint64_t       unk50;  // 50
    uint64_t       unk58;  // 58
    uint64_t       unk60;  // 60
    uint64_t       unk68;  // 68
    uint64_t       unk70;  // 70
    uint64_t       unk78;  // 78
    uint64_t       unk80;  // 80
    uint64_t       unk88;  // 88
    uint64_t       unk90;  // 90
    Part part;   // 98
};

void Object::CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyDistract()
{
    switch (part.CombatPathDestinationRef_Update(this)) {
    case 1:
        CombatPath_SetState(6);
        break;
    case 2:
        CombatPath_Restart();
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyDistract

// @f4 0x14113a280  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlank {
struct FlankCombatPath;

enum FlankUpdateResult
{
    kFlankBlocked = 1,
    kFlankComplete = 2
};

struct FlankRequest
{
};

FlankUpdateResult CombatPathDestinationRef_Update(FlankRequest* request, FlankCombatPath* path);
void CombatPath_Restart(FlankCombatPath* path);
void CombatPath_SetState(FlankCombatPath* path, int state);

struct FlankCombatPath
{
    void* vtable;
    uint64_t pathData08;
    uint32_t actorHandle;
    int state;
    uint64_t pathData18;
    float lastUpdateTime;
    uint32_t pathData24;
    uint64_t pathData28;
    void* listeners;
    uint32_t flags;
    uint32_t pathData3c;
    uint64_t pathData40;
    uint64_t pathData48;
    uint64_t pathData50;
    uint64_t pathData58;
    uint64_t pathData60;
    uint64_t pathData68;
    uint64_t pathData70;
    uint64_t pathData78;
    uint64_t pathData80;
    uint64_t pathData88;
    uint64_t pathData90;
    FlankRequest request;

    void CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlank();
};

void FlankCombatPath::CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlank()
{
    switch (CombatPathDestinationRef_Update(&request, this))
    {
    case kFlankBlocked:
        return CombatPath_SetState(this, 6);
    case kFlankComplete:
        return CombatPath_Restart(this);
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlank

// @f4 0x14113a2d0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlankDistant {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlankDistant(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlankDistant

// @f4 0x14113a300  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyDistract {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x78];
    uint8_t unknown078;
};

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyDistract(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown078, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyDistract

// @f4 0x14113a350  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlank {
struct FlankCombatPath;

enum FlankUpdateResult
{
    kFlankBlocked = 1,
    kFlankComplete = 2
};

struct FlankRequest
{
};

FlankUpdateResult CombatPathDestinationRef_Update(FlankRequest* request, FlankCombatPath* path);
void CombatPath_Restart(FlankCombatPath* path);
void CombatPath_SetState(FlankCombatPath* path, int state);

struct FlankCombatPath
{
    void* vtable;
    uint64_t pathData08;
    uint32_t actorHandle;
    int state;
    uint64_t pathData18;
    float lastUpdateTime;
    uint32_t pathData24;
    uint64_t pathData28;
    void* listeners;
    uint32_t flags;
    uint32_t pathData3c;
    uint64_t pathData40;
    uint64_t pathData48;
    uint64_t pathData50;
    uint64_t pathData58;
    uint64_t pathData60;
    uint64_t pathData68;
    uint64_t pathData70;
    FlankRequest request;

    void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlank();
};

void FlankCombatPath::CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlank()
{
    switch (CombatPathDestinationRef_Update(&request, this))
    {
    case kFlankBlocked:
        return CombatPath_SetState(this, 6);
    case kFlankComplete:
        return CombatPath_Restart(this);
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlank

// @f4 0x14113a3a0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlankDistant {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlankDistant(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlankDistant

// @f4 0x14113a3d0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyDistract {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyDistract(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown040, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyDistract

// @f4 0x14113a420  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlank {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlank(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown040, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlank

// @f4 0x14113a470  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlankDistant {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlankDistant(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlankDistant

// @f4 0x14113a4a0  game/ai/combat/CombatBehaviorTreeNode.inl:231
// CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextFlankingMovement: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextFlankingMovement(void* self, void* other) { return *(int *)&((fields::CombatBehaviorTreeNode *)other)->uiChildCount == 1; }

// @f4 0x14113a4b0  game/ai/combat/CombatBehaviorTreeNode.inl:319
// CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextFlankingMovement: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextFlankingMovement(void* self, void* other) { return *(int *)&((fields::CombatBehaviorTreeNode *)other)->uiChildCount == 1; }

// @f4 0x14113a4c0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_Validate {
class CombatBehaviorChase;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChase>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChase>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_Validate

// @f4 0x14113a4d0  game/ai/combat/CombatBehaviorTreeNode.h:89
class CombatBehaviorDistract;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorDistract>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDistract>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}

// @f4 0x14113a4e0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_Validate {
class CombatBehaviorFlank;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlank>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlank>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_Validate

// @f4 0x14113a4f0  game/ai/combat/CombatBehaviorTreeNode.h:89
class CombatBehaviorFlankDistant;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlankDistant>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlankDistant>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}

// @f4 0x14113a500  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_Validate {
class CombatBehaviorStalk;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorStalk>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorStalk>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_Validate

// @f4 0x14113a510  game/ai/combat/CombatBehaviorTreeNode.h:89
class CombatBehaviorWatchTarget;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorWatchTarget>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorWatchTarget>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}

// @f4 0x142abd600  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlankingMovement {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlankingMovement();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlankingMovement() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlankingMovement);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlankingMovement

// @f4 0x142abd630  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorFlankingMovement()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142abd640  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlankingMovement {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlankingMovement();
int atexit_atonexit(void (*function)());

// Registers the exit-time cleanup routine.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlankingMovement()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlankingMovement);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlankingMovement

// @f4 0x142abd650  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFlankingMovement();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFlankingMovement()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFlankingMovement);
}

// @f4 0x142abd660  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlankingMovement {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlankingMovement();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlankingMovement()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlankingMovement);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlankingMovement

// @f4 0x142abd670  bscore/bscoremath.h:47
extern float DEG_1_CombatBehaviorFlankingMovement;
extern float DEG_15_CombatBehaviorFlankingMovement;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorFlankingMovement()
{
    DEG_15_CombatBehaviorFlankingMovement = DEG_1_CombatBehaviorFlankingMovement * 15.0f;
}

// @f4 0x142abd690  bscore/bscoremath.h:56
namespace ns_init_DEG_180_CombatBehaviorFlankingMovement {
extern float DEG_1_CombatBehaviorFlankingMovement;
extern float DEG_180_CombatBehaviorFlankingMovement;

// Derives one global setting from another at startup.
void init_DEG_180_CombatBehaviorFlankingMovement()
{
    DEG_180_CombatBehaviorFlankingMovement = DEG_1_CombatBehaviorFlankingMovement * 180.0f;
}
}   // namespace ns_init_DEG_180_CombatBehaviorFlankingMovement

// @f4 0x142abd6b0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_CombatBehaviorFlankingMovement;
extern float DEG_1_CombatBehaviorFlankingMovement;

void init_DEG_1_CombatBehaviorFlankingMovement()
{
    DEG_1_CombatBehaviorFlankingMovement = DEG_TO_RAD_CombatBehaviorFlankingMovement;
}

// @f4 0x142abd6d0  bscore/bscoremath.h:58
namespace ns_init_DEG_360_CombatBehaviorFlankingMovement {
extern float DEG_1_CombatBehaviorFlankingMovement;
extern float DEG_360_CombatBehaviorFlankingMovement;

// Derives one global setting from another at startup.
void init_DEG_360_CombatBehaviorFlankingMovement()
{
    DEG_360_CombatBehaviorFlankingMovement = DEG_1_CombatBehaviorFlankingMovement * 360.0f;
}
}   // namespace ns_init_DEG_360_CombatBehaviorFlankingMovement

// @f4 0x142abd6f0  bscore/bscoremath.h:49
extern float DEG_1_CombatBehaviorFlankingMovement;
extern float DEG_45_CombatBehaviorFlankingMovement;

// Derives one global setting from another at startup.
void init_DEG_45_CombatBehaviorFlankingMovement()
{
    DEG_45_CombatBehaviorFlankingMovement = DEG_1_CombatBehaviorFlankingMovement * 45.0f;
}

// @f4 0x142abd710  bscore/bscoremath.h:50
namespace ns_init_DEG_60_CombatBehaviorFlankingMovement {
extern float DEG_1_CombatBehaviorFlankingMovement;
extern float DEG_60_CombatBehaviorFlankingMovement;

// Derives one global setting from another at startup.
void init_DEG_60_CombatBehaviorFlankingMovement()
{
    DEG_60_CombatBehaviorFlankingMovement = DEG_1_CombatBehaviorFlankingMovement * 60.0f;
}
}   // namespace ns_init_DEG_60_CombatBehaviorFlankingMovement

// @f4 0x142abd730  bscore/bscoremath.h:52
extern float DEG_1_CombatBehaviorFlankingMovement;
extern float DEG_90_CombatBehaviorFlankingMovement;

// Derives one global setting from another at startup.
void init_DEG_90_CombatBehaviorFlankingMovement()
{
    DEG_90_CombatBehaviorFlankingMovement = DEG_1_CombatBehaviorFlankingMovement * 90.0f;
}

// @f4 0x142abd750  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatBehaviorFlankingMovement[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorFlankingMovement()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorFlankingMovement, 0);
}

// @f4 0x142abd760  game/ai/combat/CombatBehaviorFlankingMovement.cpp:112
namespace ns_init_FlankingMovementTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeFlankingMovement {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeFlankingMovement FlankingMovementTree;
// vtable of CombatBehaviorTreeFlankingMovement (src: RTTI)
extern const void* const CombatBehaviorTreeFlankingMovement_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_FlankingMovementTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "FlankingMovement": dynamic initializer of the global CombatBehaviorTreeFlankingMovement
void InitCombatBehaviorTreeFlankingMovement()
{
    CombatBehaviorTree_ctor(&FlankingMovementTree, "FlankingMovement");
    FlankingMovementTree.vtable = CombatBehaviorTreeFlankingMovement_vftable;
    atexit_atonexit(atexit_FlankingMovementTree);
}
}   // namespace ns_init_FlankingMovementTree

// @f4 0x142abd7a0  game/ai/combat/CombatBehaviorFlankingMovement.cpp:1409
namespace ns_init_autoRegisterCombatPathDistract {

struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyDistract();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyDistract(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyDistract(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyDistract(StaticSlot* slot);
int atexit_atonexit(void (*callback)());
void atexit_autoRegisterCombatPathDistract();

extern StaticSlot autoRegisterCombatPathDistract;
extern StaticSlot autoRegisterCombatPathDistract_at_8;
extern StaticSlot autoRegisterCombatPathDistract_at_10;
extern StaticSlot autoRegisterCombatPathDistract_at_18;
extern StaticSlot autoRegisterCombatPathDistract_at_20;
extern StaticSlot autoRegisterCombatPathDistract_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_45;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_46;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_47;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_48;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_49;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_50;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathDistract() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyDistract(&autoRegisterCombatPathDistract, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyDistract());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyDistract(&autoRegisterCombatPathDistract_at_8, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyDistract());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyDistract(&autoRegisterCombatPathDistract_at_10);
    autoRegisterCombatPathDistract.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_45;
    autoRegisterCombatPathDistract_at_8.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_46;
    autoRegisterCombatPathDistract_at_10.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_47;
    autoRegisterCombatPathDistract_at_18.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_48;
    autoRegisterCombatPathDistract_at_20.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_49;
    autoRegisterCombatPathDistract_at_28.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_50;
    atexit_atonexit(atexit_autoRegisterCombatPathDistract);
}
}   // namespace ns_init_autoRegisterCombatPathDistract

// @f4 0x142abd840  game/ai/combat/CombatBehaviorFlankingMovement.cpp:794
// Registers the combat-pathing request specialization whose goal/selection/destination
// policies are all the flanking variants.  src: RTTI 0x1437d4f40

extern "C" {
extern void* autoRegisterCombatPathFlank;
extern void* autoRegisterCombatPathFlank_at_8;
extern void* autoRegisterCombatPathFlank_at_10;
extern void* autoRegisterCombatPathFlank_at_18;
extern void* autoRegisterCombatPathFlank_at_20;
extern void* autoRegisterCombatPathFlank_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_33[];
extern char AutoRegisterCombatPathingRequestGeneric_vftable_34[];
extern char AutoRegisterCombatPathingRequestGeneric_vftable_35[];
extern char AutoRegisterCombatPathingRequestGeneric_vftable_36[];
extern char AutoRegisterCombatPathingRequestGeneric_vftable_37[];
extern char AutoRegisterCombatPathingRequestGeneric_vftable_38[];
extern char atexit_autoRegisterCombatPathFlank[];

unsigned int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFlank();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFlank(void* slot, unsigned int id);
void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFlank(void* slot, unsigned int id);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFlank(void* slot);
void atexit_atonexit(void* instance);
}

void init_autoRegisterCombatPathFlank()
{
    unsigned int firstId = CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFlank();
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFlank(&autoRegisterCombatPathFlank, firstId);
    unsigned int secondId = CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFlank();
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFlank(&autoRegisterCombatPathFlank_at_8, secondId);
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFlank(&autoRegisterCombatPathFlank_at_10);

    autoRegisterCombatPathFlank = AutoRegisterCombatPathingRequestGeneric_vftable_33;
    autoRegisterCombatPathFlank_at_8 = AutoRegisterCombatPathingRequestGeneric_vftable_34;
    autoRegisterCombatPathFlank_at_10 = AutoRegisterCombatPathingRequestGeneric_vftable_35;
    autoRegisterCombatPathFlank_at_18 = AutoRegisterCombatPathingRequestGeneric_vftable_36;
    autoRegisterCombatPathFlank_at_20 = AutoRegisterCombatPathingRequestGeneric_vftable_37;
    autoRegisterCombatPathFlank_at_28 = AutoRegisterCombatPathingRequestGeneric_vftable_38;

    atexit_atonexit(&atexit_autoRegisterCombatPathFlank);
}

// @f4 0x142abd8e0  game/ai/combat/CombatBehaviorFlankingMovement.cpp:1101
namespace ns_init_autoRegisterCombatPathingGoalPolicyFlankDistant {

struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFlankDistant();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFlankDistant(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFlankDistant(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFlankDistant(StaticSlot* slot);
int atexit_atonexit(void (*callback)());
void atexit_autoRegisterCombatPathingGoalPolicyFlankDistant();

extern StaticSlot autoRegisterCombatPathingGoalPolicyFlankDistant;
extern StaticSlot autoRegisterCombatPathingGoalPolicyFlankDistant_at_8;
extern StaticSlot autoRegisterCombatPathingGoalPolicyFlankDistant_at_10;
extern StaticSlot autoRegisterCombatPathingGoalPolicyFlankDistant_at_18;
extern StaticSlot autoRegisterCombatPathingGoalPolicyFlankDistant_at_20;
extern StaticSlot autoRegisterCombatPathingGoalPolicyFlankDistant_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_39;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_40;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_41;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_42;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_43;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_44;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingGoalPolicyFlankDistant() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFlankDistant(&autoRegisterCombatPathingGoalPolicyFlankDistant, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFlankDistant());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFlankDistant(&autoRegisterCombatPathingGoalPolicyFlankDistant_at_8, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFlankDistant());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFlankDistant(&autoRegisterCombatPathingGoalPolicyFlankDistant_at_10);
    autoRegisterCombatPathingGoalPolicyFlankDistant.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_39;
    autoRegisterCombatPathingGoalPolicyFlankDistant_at_8.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_40;
    autoRegisterCombatPathingGoalPolicyFlankDistant_at_10.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_41;
    autoRegisterCombatPathingGoalPolicyFlankDistant_at_18.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_42;
    autoRegisterCombatPathingGoalPolicyFlankDistant_at_20.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_43;
    autoRegisterCombatPathingGoalPolicyFlankDistant_at_28.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_44;
    atexit_atonexit(atexit_autoRegisterCombatPathingGoalPolicyFlankDistant);
}
}   // namespace ns_init_autoRegisterCombatPathingGoalPolicyFlankDistant

// @f4 0x142abd980  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorFlankingMovement {
extern float fHk2BSScaleSC_CombatBehaviorFlankingMovement;
extern float fBS2HkScaleSC_CombatBehaviorFlankingMovement;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorFlankingMovement()
{
    fBS2HkScaleSC_CombatBehaviorFlankingMovement = 1.0f / fHk2BSScaleSC_CombatBehaviorFlankingMovement;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorFlankingMovement

// @f4 0x142abd9a0  bspathfinding/MovementDefines.h:247
extern float DEG_15_CombatBehaviorFlankingMovement;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorFlankingMovement;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorFlankingMovement()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorFlankingMovement = DEG_15_CombatBehaviorFlankingMovement;
}

// @f4 0x142abd9c0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorFlankingMovement {
extern float DEG_1_CombatBehaviorFlankingMovement;
extern float fSmallAngleS_CombatBehaviorFlankingMovement;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorFlankingMovement()
{
    fSmallAngleS_CombatBehaviorFlankingMovement = DEG_1_CombatBehaviorFlankingMovement;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorFlankingMovement

// @f4 0x142abd9e0  bspathfinding/MovementDefines.h:208
extern float DEG_1_CombatBehaviorFlankingMovement;
extern float fSmallAngleSpeedS_CombatBehaviorFlankingMovement;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorFlankingMovement()
{
    fSmallAngleSpeedS_CombatBehaviorFlankingMovement = DEG_1_CombatBehaviorFlankingMovement;
}

// @f4 0x142abda00  game/ai/combat/CombatBehaviorFlankingMovement.cpp:260
namespace ns_init_registerCombatFlankingSearchData {
struct GlobalObject;
extern GlobalObject registerCombatFlankingSearchData;
void AutoRegisterCombatObject_CombatFlankingSearchData_ctor(GlobalObject* object);
void atexit_registerCombatFlankingSearchData();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatFlankingSearchData()
{
    AutoRegisterCombatObject_CombatFlankingSearchData_ctor(&registerCombatFlankingSearchData);
    return atexit_atonexit(atexit_registerCombatFlankingSearchData);
}
}   // namespace ns_init_registerCombatFlankingSearchData

// @f4 0x142abda20  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_CombatBehaviorFlankingMovement;
extern float vBS2HkScaleSC_CombatBehaviorFlankingMovement;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorFlankingMovement;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorFlankingMovement;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorFlankingMovement()
{
	vBS2HkScaleSC_CombatBehaviorFlankingMovement = fBS2HkScaleSC_CombatBehaviorFlankingMovement;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorFlankingMovement = fBS2HkScaleSC_CombatBehaviorFlankingMovement;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorFlankingMovement = fBS2HkScaleSC_CombatBehaviorFlankingMovement;
}

// @f4 0x142abda50  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorFlankingMovement {
extern float fHk2BSScaleSC_CombatBehaviorFlankingMovement;
extern float vHk2BSScaleSC_CombatBehaviorFlankingMovement;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorFlankingMovement;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorFlankingMovement;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorFlankingMovement()
{
	vHk2BSScaleSC_CombatBehaviorFlankingMovement = fHk2BSScaleSC_CombatBehaviorFlankingMovement;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorFlankingMovement = fHk2BSScaleSC_CombatBehaviorFlankingMovement;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorFlankingMovement = fHk2BSScaleSC_CombatBehaviorFlankingMovement;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorFlankingMovement

// @f4 0x142bec1a0
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlankingMovement()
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

// @f4 0x142bec200
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlankingMovement {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlankingMovement()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlankingMovement

// @f4 0x142bec210
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFlankingMovement()
{
}

// @f4 0x142bec220
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlankingMovement {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlankingMovement()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlankingMovement

// @f4 0x142bec230
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FlankingMovementTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_FlankingMovementTree() { CombatBehaviorTree_dtor(&FlankingMovementTree); }

// @f4 0x142bec240
namespace ns_atexit_autoRegisterCombatPathDistract {

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations autoRegisterCombatPathDistract;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_autoRegisterCombatPathDistract()
{
    autoRegisterCombatPathDistract.~CreatorRegistrations();
}
}   // namespace ns_atexit_autoRegisterCombatPathDistract

// @f4 0x142bec280
namespace ns_atexit_autoRegisterCombatPathFlank {

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations autoRegisterCombatPathFlank;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_autoRegisterCombatPathFlank()
{
    autoRegisterCombatPathFlank.~CreatorRegistrations();
}
}   // namespace ns_atexit_autoRegisterCombatPathFlank

// @f4 0x142bec2c0
namespace ns_atexit_autoRegisterCombatPathingGoalPolicyFlankDistant {

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations autoRegisterCombatPathingGoalPolicyFlankDistant;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_autoRegisterCombatPathingGoalPolicyFlankDistant()
{
    autoRegisterCombatPathingGoalPolicyFlankDistant.~CreatorRegistrations();
}
}   // namespace ns_atexit_autoRegisterCombatPathingGoalPolicyFlankDistant

// @f4 0x142bec300
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSTSingletonImplicit_instance_CombatBehaviorContextFlankingMovement;
void BSTArray_DestructItems_CombatStaticBlackboardMemberBase(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextFlankingMovement()
{
    if (BSTSingletonImplicit_instance_CombatBehaviorContextFlankingMovement.heap.data) {
        BSTArray_DestructItems_CombatStaticBlackboardMemberBase(&BSTSingletonImplicit_instance_CombatBehaviorContextFlankingMovement, 0, BSTSingletonImplicit_instance_CombatBehaviorContextFlankingMovement.base.size);
        BSTSingletonImplicit_instance_CombatBehaviorContextFlankingMovement.heap.Deallocate();
        BSTSingletonImplicit_instance_CombatBehaviorContextFlankingMovement.base.size = 0;
    }
    BSTArrayBase_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextFlankingMovement.base);
    BSTArrayHeapAllocator_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextFlankingMovement.heap);
}

// @f4 0x142bec360
namespace ns_atexit_registerCombatFlankingSearchData {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatFlankingSearchData;

void atexit_registerCombatFlankingSearchData()
{
    registerCombatFlankingSearchData = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatFlankingSearchData

// @f4 0x142bec370
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextFlankingMovement;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextFlankingMovement() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextFlankingMovement); }

// @f4 0x142bec380
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChase {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChase() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChase

// @f4 0x142bec390
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDistract;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDistract() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDistract); }

// @f4 0x142bec3a0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlank {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlank() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlank

// @f4 0x142bec3b0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankDistant;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankDistant() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankDistant); }

// @f4 0x142bec3c0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorStalk {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorStalk() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorStalk

// @f4 0x142bec3d0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWatchTarget;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWatchTarget() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWatchTarget); }
