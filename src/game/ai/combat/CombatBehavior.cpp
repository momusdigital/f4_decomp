// Functions of game/ai/combat/CombatBehavior in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <math.h>
#include "hkPlanarPrelude.h"
#include <type_traits>
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "fields/CombatBehaviorThread.h"
#include "fields/CombatBehaviorTreeNode.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatBehaviorAccessors.h"

// @f4 0x1410bef60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehavior_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehavior_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehavior_lambda_3917b636_operator_call

// @f4 0x1410befb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehavior_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehavior_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehavior_lambda_4b841932_operator_call

// @f4 0x1410bf000  game/ai/combat/CombatBehavior.cpp:21
namespace ns_CombatBehavior_CheckTargetChanged {
class CombatGroup;
class CombatState;
class CombatInventory;
class CombatBlackboard;
struct CombatController
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* Map_pTerminator;
	void* m_unk20;
	void* Map_pTable;
	void* Lock;
	void* m_unk38;
	CombatGroup* pCombatGroup;
	CombatState* pCombatState;
	CombatInventory* pCombatInventory;
	CombatBlackboard* pCombatBlackboard;
	void* pBehaviorController;
	int hAttacker;
	int hTarget;  // 6C
	int hLastTarget;  // 70
};

struct CombatBehaviorController
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* ResourceMap_pTerminator;
	void* m_unk20;
	void* ResourceMap_pTable;
	void* ThreadArray_pBuffer;
	void* m_unk38;
	void* m_unk40;
	void* CurrentThreadStack_pBuffer;
	void* m_unk50;
	void* m_unk58;
	CombatBehaviorThread* pDefaultThread;
	CombatController* pCombatController;  // 68
};

class CombatBehaviorThread
{
public:
	bool GetInitialUpdate() const;

	void* m_unk000;
	void* m_unk008;
	void* m_unk010;
	void* m_unk018;
	void* m_unk020;
	void* m_unk028;
	void* m_unk030;
	void* m_unk038;
	void* m_unk040;
	void* m_unk048;
	void* m_unk050;
	void* m_unk058;
	void* m_unk060;
	void* m_unk068;
	void* m_unk070;
	void* m_unk078;
	void* m_unk080;
	void* m_unk088;
	void* m_unk090;
	void* m_unk098;
	void* m_unk0A0;
	void* m_unk0A8;
	void* m_unk0B0;
	void* m_unk0B8;
	void* m_unk0C0;
	void* m_unk0C8;
	void* m_unk0D0;
	void* m_unk0D8;
	void* m_unk0E0;
	void* m_unk0E8;
	void* m_unk0F0;
	void* m_unk0F8;
	void* m_unk100;
	void* m_unk108;
	void* m_unk110;
	void* m_unk118;
	void* m_unk120;
	CombatBehaviorThread* m_unk128;
	void* m_unk130;
	CombatBehaviorTreeNode* m_unk138;
	CombatBehaviorTreeNode* m_unk140;
	int m_unk148;
	int m_mode;  // 14C
	void* m_unk150;
	CombatBehaviorController* m_hub;  // 158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;


class CombatBehavior : public CombatBehaviorAccessors
{
protected:
	bool CheckTargetChanged();
};

// src: PC_PDB_2019 0x1410bf000
bool CombatBehavior::CheckTargetChanged()
{
	if (CombatBehaviorController_pCurrentThread->m_mode == 1 && !CombatBehaviorController_pCurrentThread->GetInitialUpdate()) {
		CombatController* state = CombatBehaviorController_pCurrentThread->m_hub->pCombatController;
		return state->hTarget != state->hLastTarget ? true : false;
	}
	return false;
}
}   // namespace ns_CombatBehavior_CheckTargetChanged

// @f4 0x1410bf070  game/ai/combat/CombatBehavior.cpp:34
namespace ns_CombatBehavior_CreateChildThread {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread;
extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void CombatBehaviorController_AddThread(int64_t a1,uint64_t a2);
uint64_t * CombatBehaviorThread_ctor(uint64_t *a1,int64_t a2,uint64_t a3);
void CombatBehaviorThread_Descend_CombatBehaviorTreeNode(int64_t a1,uint64_t a2);
uint64_t MemoryManager_Allocate(uint64_t, int, int, int);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);

int64_t CombatBehavior_CreateChildThread(uint64_t self,uint32_t auiChildIndex,bool abAddThread)
{
  int64_t l1;
  int64_t l2;

  l2 = *(int64_t *)(int64_t *) ((int64_t)&CombatBehaviorController_pCurrentThread);
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(&MemoryManager_Instance_cbuffer),(uint64_t)(&MemoryManager_Instance_uiinitFence));
  }
  l1 = MemoryManager_Allocate((uint64_t)(&MemoryManager_Instance_cbuffer),0x198,0,0);
  if (l1 != 0) {
    l2 = (int64_t)(CombatBehaviorThread_ctor((uint64_t *)(l1),*(uint64_t *)(l2 + 0x158),l2));
  } else {
    l2 = 0;
  }
  l1 = *(int64_t *)(*(int64_t *)(int64_t *) ((int64_t)&CombatBehaviorController_pCurrentThread) + 0x138);
  *(uint32_t *)(l2 + 0x148) = 0;
  CombatBehaviorThread_Descend_CombatBehaviorTreeNode(l2,*(uint64_t *)(*(int64_t *)(l1 + 0x18) + (uint64_t)auiChildIndex * 8));
  *(int64_t *)(l2 + 0x140) = l1;
  if (abAddThread != '\0') {
    CombatBehaviorController_AddThread(*(uint64_t *)(l2 + 0x158),l2);
  }
  return l2;
}
}   // namespace ns_CombatBehavior_CreateChildThread

// @f4 0x1410bf170  game/ai/combat/CombatBehavior.cpp:49
namespace ns_CombatBehavior_StartChildThread {
extern __declspec(thread) int64_t CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Descend_CombatBehaviorTreeNode(uint64_t, uint64_t);
void CombatBehaviorController_AddThread(uint64_t, uint64_t);

void CombatBehavior_StartChildThread(uint64_t self,int64_t apThread,uint32_t auiChildIndex,bool abAddThread)

{
  int64_t value1;
  value1 = *(int64_t *)
           (CombatBehaviorController_pCurrentThread + 0x138);
  *(uint32_t *)&((fields::CombatBehaviorThread *)apThread)->eStatus = 0;
  CombatBehaviorThread_Descend_CombatBehaviorTreeNode((uint64_t)(apThread),(uint64_t)(*(uint64_t *)(*(int64_t *)(value1 + 0x18) + (uint64_t)auiChildIndex * 8)))
  ;
  *(int64_t *)&((fields::CombatBehaviorThread *)apThread)->pPreviousNode = value1;
  if (abAddThread != '\0') {
    CombatBehaviorController_AddThread((uint64_t)(*(uint64_t *)&((fields::CombatBehaviorThread *)apThread)->pController),(uint64_t)(apThread));
  }
  return;
}
}   // namespace ns_CombatBehavior_StartChildThread

// @f4 0x1410bf200  game/ai/combat/CombatBehavior.cpp:81
struct Self {
    void* f00; void* f08; void* f10; void* f18;
    unsigned int value;
};

// src: reasoned — true when the dword field at 0x20 is non-zero
bool CombatBehaviorNode_Validate(Self* self)
{
    return self->value > 0;
}

// @f4 0x1410bf210  game/ai/combat/CombatBehavior.cpp:93
// CombatBehaviorBranch_Validate: true if the dword at 0x20 of self equals 1.
// src: reasoned â€” cmp immediate + sete bool test (Q4).
bool CombatBehaviorBranch_Validate(void* self) { return *(int *)&((fields::CombatBehaviorTreeNode *)self)->uiChildCount == 1; }

// @f4 0x1410bf220  game/ai/combat/CombatBehavior.cpp:105
// src: reasoned - negated dword field test at 0x20
bool CombatBehaviorAction_Validate(void* self)
{
    return !(*(int *)&((fields::CombatBehaviorTreeNode *)self)->uiChildCount);
}

// @f4 0x1410bf230  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* CombatBehavior_lambda_adf0a914_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1410bf240  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehavior_lambda_adf0a914_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehavior_lambda_adf0a914_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehavior_lambda_adf0a914_operator_call

// @f4 0x1410bf2c0  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehavior_lambda_64543b26_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x1410bf350  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehavior_lambda_7fa4746f_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatBehavior_lambda_7fa4746f_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehavior_lambda_7fa4746f_operator_call

// @f4 0x1410bf370  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehavior_lambda_7fa4746f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatBehavior_lambda_7fa4746f_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehavior_lambda_7fa4746f_helper_func_cdecl

// @f4 0x1410bf3c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehavior_lambda_76035701_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehavior_lambda_76035701_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehavior_lambda_76035701_operator_call

// @f4 0x1410bf410  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehavior_lambda_76035701_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehavior_lambda_76035701_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehavior_lambda_76035701_helper_func_cdecl

// @f4 0x142abb810  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehavior {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehavior();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehavior() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehavior);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehavior

// @f4 0x142abb840  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehavior()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142abb850  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehavior {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehavior();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehavior()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehavior);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehavior

// @f4 0x142abb860  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehavior();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehavior()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehavior);
}

// @f4 0x142abb870  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehavior {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehavior();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehavior()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehavior);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehavior

// @f4 0x142abb880  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatBehavior {
extern float DEG_1_CombatBehavior;
extern float DEG_15_CombatBehavior;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehavior()
{
    DEG_15_CombatBehavior = DEG_1_CombatBehavior * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehavior

// @f4 0x142abb8a0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatBehavior {
extern float DEG_TO_RAD_CombatBehavior;
extern float DEG_1_CombatBehavior;

void init_DEG_1_CombatBehavior()
{
    DEG_1_CombatBehavior = DEG_TO_RAD_CombatBehavior;
}
}   // namespace ns_init_DEG_1_CombatBehavior

// @f4 0x142abb8c0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatBehavior[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehavior()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehavior, 0);
}

// @f4 0x142abb8d0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehavior {
extern float fHk2BSScaleSC_CombatBehavior;
extern float fBS2HkScaleSC_CombatBehavior;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehavior()
{
    fBS2HkScaleSC_CombatBehavior = 1.0f / fHk2BSScaleSC_CombatBehavior;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehavior

// @f4 0x142abb8f0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehavior {
extern float DEG_15_CombatBehavior;
extern float fMaxAngleToConsiderForwardC_CombatBehavior;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehavior()
{
    fMaxAngleToConsiderForwardC_CombatBehavior = DEG_15_CombatBehavior;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehavior

// @f4 0x142abb910  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehavior {
extern float DEG_1_CombatBehavior;
extern float fSmallAngleS_CombatBehavior;

void init_Movement_Constants_fSmallAngleS_CombatBehavior()
{
    fSmallAngleS_CombatBehavior = DEG_1_CombatBehavior;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehavior

// @f4 0x142abb930  bspathfinding/MovementDefines.h:208
extern float DEG_1_CombatBehavior;
extern float fSmallAngleSpeedS_CombatBehavior;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehavior()
{
    fSmallAngleSpeedS_CombatBehavior = DEG_1_CombatBehavior;
}

// @f4 0x142abb950  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehavior {
extern float fBS2HkScaleSC_CombatBehavior;
extern float vBS2HkScaleSC_CombatBehavior;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehavior;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehavior;

void init_bhkConvert_vBS2HkScaleSC_CombatBehavior()
{
	vBS2HkScaleSC_CombatBehavior = fBS2HkScaleSC_CombatBehavior;
	vBS2HkScaleSC_m128_f32_1_CombatBehavior = fBS2HkScaleSC_CombatBehavior;
	vBS2HkScaleSC_m128_f32_2_CombatBehavior = fBS2HkScaleSC_CombatBehavior;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehavior

// @f4 0x142abb980  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehavior {
extern float fHk2BSScaleSC_CombatBehavior;
extern float vHk2BSScaleSC_CombatBehavior;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehavior;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehavior;

void init_bhkConvert_vHk2BSScaleSC_CombatBehavior()
{
	vHk2BSScaleSC_CombatBehavior = fHk2BSScaleSC_CombatBehavior;
	vHk2BSScaleSC_m128_f32_1_CombatBehavior = fHk2BSScaleSC_CombatBehavior;
	vHk2BSScaleSC_m128_f32_2_CombatBehavior = fHk2BSScaleSC_CombatBehavior;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehavior

// @f4 0x142beb2b0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehavior {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehavior()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehavior

// @f4 0x142beb310
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehavior {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehavior()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehavior

// @f4 0x142beb320
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehavior {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehavior()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehavior

// @f4 0x142beb330
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehavior {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehavior()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehavior
