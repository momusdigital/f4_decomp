// Functions of game/ai/combat/Explosion in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSExtraData.h"
#include "BSSoundHandle.h"
#include "BSTArray.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <stddef.h>
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSHandleRefObject.h"
#include <utility>
#include "havok_base.h"
#include <float.h>
#include <atomic>
#include <stdint.h>
#include <cstdlib>
#include <cstring>
#include "shared/ChildBounds.h"
#include "shared/ChildCollection.h"
#include "shared/ChildData.h"
#include "shared/ChildListener.h"
#include "shared/ChildShape.h"
#include "shared/Collector.h"
#include "shared/CollisionDetector.h"
#include "shared/CollisionQuery.h"
#include "shared/DispatchField.h"
#include "shared/DispatchSource.h"
#include "shared/EntryManager.h"
#include "shared/Filter.h"
#include "shared/Form.h"
#include "shared/HandleOwner.h"
#include "shared/ListNode.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/QueryFilterData.h"
#include "shared/Shape.h"
#include "shared/ValueChainNode.h"
#include "shared/Walker.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeKeyPath.h"
#include "Setting.h"
#include "NiPointer.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "shared/BSISoundDescriptor.h"
#include "Actor.h"
#include "shared/TreeNode.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/ActorCause.h"
#include "types/NonActorMagicCaster.h"
#include "BSTArray_inst.h"
#include "enums/BSContainer.h"

// @f4 0x140fa9b50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Explosion_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool Explosion_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_Explosion_lambda_3917b636_operator_call

// @f4 0x140fa9ba0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Explosion_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Explosion_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_Explosion_lambda_4b841932_operator_call

// @f4 0x140fa9c10  bsmain/Setting.h:704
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

int Explosion_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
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

// @f4 0x140fa9c70  bsmain/Setting.h:728
namespace ns_Explosion_lambda_8070c6ed_operator_call {
// Explosion_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t Explosion_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::Explosion_lambda_8070c6ed_operator_call(void* a_key, Item* apSetting)
{
    if (apSetting) {
        *result &= checker->Unk04(apSetting);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Explosion_lambda_8070c6ed_operator_call

// @f4 0x140fa9cb0  game/ai/combat/Explosion.cpp:159
namespace ns_IExplosionFactory_dtor {
// src: RTTI
class IExplosionFactory
{
public:
    IExplosionFactory() {}
    virtual ~IExplosionFactory();

    void IExplosionFactory_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IExplosionFactory::IExplosionFactory_dtor()
{
    this->IExplosionFactory::IExplosionFactory();
}
}   // namespace ns_IExplosionFactory_dtor

// @f4 0x140fa9cd0  game/ai/combat/Explosion.cpp:165
namespace ns_IExplosionFactory_GetFactory {
extern uint8_t bExplosionFactoriesInitialized;
extern uint64_t pExplosionFactoriesA;
extern uint64_t pExplosionFactoriesA_1;

uint64_t IExplosionFactory_GetFactory(uint8_t aucType)
{
    if (bExplosionFactoriesInitialized == 0)
    {
        bExplosionFactoriesInitialized = 1;
        pExplosionFactoriesA = 0;
        pExplosionFactoriesA_1 = 0;
    }
    if (aucType < 2)
        return (&pExplosionFactoriesA)[aucType];
    return 0;
}
}   // namespace ns_IExplosionFactory_GetFactory

// @f4 0x140fa9d10  game/ai/combat/Explosion.cpp:180
namespace ns_IExplosionFactory_RegisterFactory {
extern uint8_t bExplosionFactoriesInitialized;
extern uint64_t pExplosionFactoriesA;
extern uint64_t pExplosionFactoriesA_1;

void IExplosionFactory_RegisterFactory(uint8_t aucType, uint64_t apFactory)
{
    if (bExplosionFactoriesInitialized == 0)
    {
        bExplosionFactoriesInitialized = 1;
        pExplosionFactoriesA = 0;
        pExplosionFactoriesA_1 = 0;
    }

    if (aucType < 2)
    {
        uint64_t* slots = &pExplosionFactoriesA;
        slots[aucType] = apFactory;
    }
}
}   // namespace ns_IExplosionFactory_RegisterFactory

// @f4 0x140fa9d50  game/ai/combat/Explosion.cpp:190
namespace ns_IExplosionFactory_UnregisterFactory {
extern bool bExplosionFactoriesInitialized;
extern void* pExplosionFactoriesA[2];

void IExplosionFactory_UnregisterFactory(uint8_t aucType)
{
    if (!bExplosionFactoriesInitialized)
    {
        bExplosionFactoriesInitialized = true;
        memset(pExplosionFactoriesA, 0, sizeof(pExplosionFactoriesA));
    }
    if (aucType < 2)
        pExplosionFactoriesA[aucType] = 0;
}
}   // namespace ns_IExplosionFactory_UnregisterFactory

// @f4 0x140faa0b0  game/ai/combat/Explosion.cpp:274
namespace ns_Explosion_Manager_AddTransientRef {
// Under the lock, stores a float value for the reference's handle in the value map.

struct ObjectRefHandle
{
	uint32_t handle;  // 00
};

struct TESObjectREFR
{
	ObjectRefHandle* TESObjectREFR_GetHandle(ObjectRefHandle* a_out) throw();  // the object's handle
};

struct HandleValueMap
{
	void BSTArray_Add_Manager(const ObjectRefHandle& a_handle, float a_value) throw();
};

struct LockedSpinLock : BSSpinLock
{
	void BSSpinLock_Lock(const char* a_name) throw();  // lock

	void Unlock()
	{
		uint32_t expected = lockCount;
		uint32_t desired = expected - 1;
		if (desired == 0) {
			owningThread = 0;
			_mm_mfence();
			_InterlockedCompareExchange((long*)&lockCount, desired, expected);
		} else {
			_InterlockedDecrement((long*)&lockCount);
		}
	}
};

// Holds a spin lock for the lifetime of the guard.
struct SpinLockGuard
{
	explicit SpinLockGuard(LockedSpinLock* a_lock) :
		lock(a_lock)
	{
		lock->BSSpinLock_Lock(0);
	}

	~SpinLockGuard()
	{
		if (lock)
			lock->Unlock();
	}

	LockedSpinLock* lock;
};

struct Manager
{
	void Explosion_Manager_AddTransientRef(TESObjectREFR* a_source, float a_value);

	uint32_t unk00;          // 00
	LockedSpinLock lock;     // 04
	uint32_t unk0C;          // 0C
	uint64_t unk10;          // 10
	uint64_t unk18;          // 18
	uint64_t unk20;          // 20
	HandleValueMap values;   // 28
};

void Manager::Explosion_Manager_AddTransientRef(TESObjectREFR* arRef, float afDelay)
{
	SpinLockGuard guard(&lock);
	ObjectRefHandle handle;
	values.BSTArray_Add_Manager(*arRef->TESObjectREFR_GetHandle(&handle), afDelay);
}
}   // namespace ns_Explosion_Manager_AddTransientRef

// @f4 0x140faa140  game/ai/combat/Explosion.cpp:283
extern float appTimer_fDelta;
void Explosion_Manager_Update_float(void*, float);

void Explosion_Manager_Update(void* apArg1)
{
    Explosion_Manager_Update_float(apArg1, appTimer_fDelta);
}

// @f4 0x140faa620  game/ai/combat/Explosion.cpp:381
namespace ns_Explosion_Manager_LoadGame {
class BGSLoadGameBuffer;
struct Record {
    uint32_t first;
    uint32_t second;
};

struct Manager {
    uint8_t unk00[0x28];
    Record* records;
    void LoadGame(BGSLoadGameBuffer* stream);
};

uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void* stream);
void BSTArray_SetSize_Explosion(Record** array, uint32_t count);
void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(void* stream, Record* record);
void BGSLoadGameBuffer_LoadDataEndian(void* stream, void* destination, uint32_t size, uint32_t count);

void Manager::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    BSTArray_SetSize_Explosion(&records, count);
    for (uint32_t i = 0; i < count; i++)
    {
        Record* record = &records[i];
        BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, record);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &record->second, 4, 4);
    }
}
}   // namespace ns_Explosion_Manager_LoadGame

// @f4 0x140faa6c0  game/ai/combat/Explosion.cpp:392
struct HeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Clear()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }
};

// Explosion_Manager_Revert: frees the array at offset 0x28.  src: reasoned name (placeholder kept)
void Explosion_Manager_Revert(char* self)
{
    ((HeapArray*)(self + 0x28))->Clear();
}

// @f4 0x140faa7d0  game/ai/combat/Explosion.cpp:404
namespace ns_operator_eq_Explosion {
// A hazard keeps a live handle target in the low bits of its reference count.
// src: PDB 1.10.155
struct Hazard {
    char pad[0x28];
    unsigned int m_uiRefCount;
};

// Null bit pattern shared by untyped pointer handles.
extern unsigned BSUntypedPointerHandle_21_5_hNull;

// Builds a pointer handle for a live object.
// src: PDB 1.10.155 (BSPointerHandleManagerInterface<Hazard,HandleManager>::CreateHandle)
void BSPointerHandleManagerInterface_Explosion_HandleManager_CreateHandle(unsigned int* outHandle, Hazard* hazard);

// Compares a stored handle against a hazard object.
// src: PDB 1.10.155 (operator==)
bool operator_eq_Explosion(unsigned int* aHandle, Hazard* apHazard)
{
    unsigned int iBits;

    if (apHazard != nullptr) {
        if ((apHazard->m_uiRefCount & 0x3FF) == 0)
            iBits = BSUntypedPointerHandle_21_5_hNull;
        else
            BSPointerHandleManagerInterface_Explosion_HandleManager_CreateHandle(&iBits, apHazard);
        if (iBits == *aHandle)
            goto equal;
    } else if (*aHandle == BSUntypedPointerHandle_21_5_hNull) {
        goto equal;
    }
    return false;

equal:
    return true;
}
}   // namespace ns_operator_eq_Explosion

// @f4 0x140faa830  game/ai/combat/Explosion.cpp:417
namespace ns_Explosion_ctor {
class NiLight;
class NonActorMagicCaster;
struct Explosion
{
    void* vt0;
    uint8_t pad8[0x18];
    void* __restrict vt20;
    char pad28[0x8];
    void* __restrict vt30;
    void* vt38;
    void* vt40;
    void* vt48;
    void* vt50;
    void* vt58;
    uint8_t Collector[0x410];
    bool pad60[0xb0];
    void* hExplosionDBHandle;
    float fAge;
    float fAudioLifetime;
    float f3dLifetime;
    float fBuildTime;
    float fInnerRadius;
    float fOuterRadius;
    float fImageSpaceRadius;
    float fDamageMult;
    void* __restrict TargetListHead;
    void* TargetListTail;
    int8_t pad580[0x8];
    uint8_t SoundHandleA[0x28];
    NiLight* spLight;
    uint32_t hOwner;
    uint32_t hExplodedRef;
    int32_t hCreatedRef;
    uint8_t pad59c[0x4];
    void* __restrict pCaster;
    NonActorMagicCaster* spActorCause;
    uint8_t WeaponSource[0x10];
    int iFrameCount;
    uint8_t pad5c4[0xc];
    float ClosestPointX;
    float ClosestPointY;
    float ClosestPointZ;
    uint8_t pad5dc[0x4];
    float ClosestPointNormalX;
    float ClosestPointNormalY;
    float ClosestPointNormalZ;
    uint8_t pad5ec[0x4];
    float fCalculatedDamage;
    float fScale;
    uint32_t uiFlags;
};

extern void* Explosion_vftable_TESForm[];
extern void* Explosion_vftable_BSHandleRefObject[];
extern void* Explosion_vftable_BSActiveGraphIfInactiveEvent[];
extern void* Explosion_vftable_BSAnimationGraphEvent[];
extern void* Explosion_vftable_BGSInventoryListEvent[];
extern void* Explosion_vftable_IAnimationGraphManagerHolder[];
extern void* Explosion_vftable_IKeywordFormBase[];
extern void* Explosion_vftable_ActorValueOwner[];
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

void TESObjectREFR_ctor(void*) throw();
void hknpClosestUniqueBodyIdHitCollector_ctor(void*);
void BSTArrayBase_ctor(void*) throw();
void BGSObjectInstance_ctor_TESForm(void*, void*, void*);

Explosion* Explosion_ctor(Explosion* apExplosion)
{
    TESObjectREFR_ctor(apExplosion);
    apExplosion->vt0 = Explosion_vftable_TESForm;
    (&apExplosion->vt20)[0] = Explosion_vftable_BSHandleRefObject;
    apExplosion->vt30 = Explosion_vftable_BSActiveGraphIfInactiveEvent;
    apExplosion->vt38 = Explosion_vftable_BSAnimationGraphEvent;
    apExplosion->vt40 = Explosion_vftable_BGSInventoryListEvent;
    (&apExplosion->vt48)[0] = Explosion_vftable_IAnimationGraphManagerHolder;
    apExplosion->vt50 = Explosion_vftable_IKeywordFormBase;
    (&apExplosion->vt58)[0] = Explosion_vftable_ActorValueOwner;
    hknpClosestUniqueBodyIdHitCollector_ctor(0x110 + (((((int8_t*)apExplosion)))));
    apExplosion->hExplosionDBHandle = 0;
    apExplosion->fAge = 0;
    apExplosion->f3dLifetime = 0;
    apExplosion->fAudioLifetime = 0;
    (&apExplosion->fInnerRadius)[0] = 0;
    (&apExplosion->fBuildTime)[0] = 0;
    apExplosion->fOuterRadius = 0;
    (&apExplosion->fImageSpaceRadius)[0] = 0;
    (&apExplosion->fDamageMult)[0] = 1.0f;
    apExplosion->TargetListHead = 0;
    (&apExplosion->TargetListTail)[0] = 0;
    *(uint32_t*)(0x558 + ((bool*)apExplosion)) = 0x80000000;
    BSTArrayBase_ctor(0x580 + ((((((uint8_t*)apExplosion))))));
    apExplosion->spLight = 0;
    (&apExplosion->hOwner)[0] = 0;
    (&apExplosion->hCreatedRef)[0] = 0;
    (&apExplosion->hExplodedRef)[0] = 0;
    apExplosion->pCaster = 0;
    (&apExplosion->spActorCause)[0] = 0;
    BGSObjectInstance_ctor_TESForm(0x5b0 + (((char*)apExplosion)), (void*)0, (void*)0);
    apExplosion->iFrameCount = 0;
    (&apExplosion->ClosestPointX)[0] = NiPoint3_ZERO;
    apExplosion->ClosestPointY = NiPoint3_ZERO_y;
    apExplosion->ClosestPointZ = NiPoint3_ZERO_z;
    (&apExplosion->ClosestPointNormalX)[0] = NiPoint3_ZERO;
    apExplosion->ClosestPointNormalY = NiPoint3_ZERO_y;
    apExplosion->ClosestPointNormalZ = NiPoint3_ZERO_z;
    (&apExplosion->fCalculatedDamage)[0] = -1.0f;
    apExplosion->fScale = 1.0f;
    apExplosion->uiFlags = 0;
    return apExplosion;
}
}   // namespace ns_Explosion_ctor

// @f4 0x140fab6c0  game/ai/combat/Explosion.cpp:529
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_Explosion_dtor {
#define BSTARRAY_SPECIAL_MEMBERS


template <class T> class BSTSmartPointer {
public:
  ~BSTSmartPointer() {
    T *pObject = pPtr;
    if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
      delete pObject;
  }
  T *pPtr;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  ~BSTArray() { Clear(); }
  void Clear() {
    T *pItems = static_cast<T *>(data);
    if (pItems) {
      uint32_t uiCount = size;
      for (uint32_t i = 0; i < uiCount; ++i)
        pItems[i].~T();
      Deallocate();
      size = 0;
    }
  }
};

class BSTSmallArrayHeapAllocatorCore {
public:
  void Deallocate();
  uint32_t uiAllocSize;
};
template <int Bytes>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
  union {
    void *pHeap;
    char Local[Bytes];
  };
  void *GetBuffer() { return (uiAllocSize & 0x80000000) ? Local : pHeap; }
};
template <class T, int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>,
                      public BSTArrayBase {
public:
  ~BSTSmallArray() {
    if (this->GetBuffer()) {
      this->Deallocate();
      size = 0;
    }
  }
};

namespace BSResource {
struct EntryBase;
struct EntryDBBaseUtil {
  static bool ReleaseEntryAction(EntryBase *apEntry);
};
template <class DB> class RHandleType {
public:
  ~RHandleType() {
    EntryBase *entry = pEntry;
    if (entry)
      DB::Release(entry);
  }
  EntryBase *pEntry;
};
} // namespace BSResource

struct ModelEntryQueue {
  char data[0x18];
};
extern void BSResource_EntryQueue_Push_NiNode(ModelEntryQueue *self,
                          BSResource::EntryBase *apEntry);
struct ModelEntryDB {
  char pad[0x88700];
  struct {
    ModelEntryQueue Buckets[512];
    volatile unsigned int uiStep;
    void Push(BSResource::EntryBase *apEntry, unsigned int auiStepDelay) {
      auiStepDelay += uiStep;
      auiStepDelay &= 511;
      BSResource_EntryQueue_Push_NiNode(&Buckets[auiStepDelay], apEntry);
    }
  } ReleaseQueueData;
  static void Release(BSResource::EntryBase *apEntry);
};
extern ModelEntryDB *BSTSingletonSDMBase_pinstanceS_BSModelDB;
inline void ModelEntryDB::Release(BSResource::EntryBase *apEntry) {
  ModelEntryDB *db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
  if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(apEntry))
    db->ReleaseQueueData.Push(apEntry, 511);
}

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned current) : previous(etMemContextS) {
    etMemContextS = current;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
struct Event;
}

class hknpUniqueBodyIdHitCollector {
public:
  virtual ~hknpUniqueBodyIdHitCollector();
  char hitBuffer[0x408];
};
struct ActorCausePtr {
  ActorCause *pPtr;
  void Clear() {
    ActorCause *old = pPtr;
    if (old) {
      pPtr = 0;
      old->DecRefCount();
    }
  }
  ~ActorCausePtr() {
    if (pPtr)
      pPtr->DecRefCount();
  }
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long uiRefCount;
};
struct WeaponSourceData {
  void *pObject;
  BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T> class TargetListOwner : public BSSimpleList<T> {
public:
  ~TargetListOwner();
  __forceinline bool Empty() const { return !this->m_pkNext && !this->m_item; }
  void PopFront();
};
class NiLight : public NiRefObject {};
class hknpClosestUniqueBodyIdHitCollector
    : public hknpUniqueBodyIdHitCollector {};
class Explosion : public TESObjectREFR {
public:
  struct ExplodedLimb {
    unsigned eLimb;
    const class ActorValueInfo *pLimbCondition;
    float fDistance;
  };
  class ExplosionTarget {
  public:
    unsigned hRef, uiFlags;
    float fHitFromExplosionSqrLen;
    BSTArray<ExplodedLimb> LimbArray;
    static void operator delete(void *p) {
      MemoryManager::Instance().Deallocate(p, false);
    }
  };
  virtual ~Explosion() throw();
  hknpClosestUniqueBodyIdHitCollector Collector;
  BSResource::RHandleType<ModelEntryDB> hExplosionDBHandle;
  float fAge, f3dLifetime, fAudioLifetime, fBuildTime, fInnerRadius,
      fOuterRadius, fImageSpaceRadius, fDamageMult;
  TargetListOwner<ExplosionTarget *> TargetList;
  BSTSmallArray<BSSoundHandle, 4> SoundHandleA;
  NiPointer<NiLight> spLight;
  unsigned hOwner, hExplodedRef, hCreatedRef;
  ActorCausePtr spActorCause;
  NonActorMagicCaster *pCaster;
  WeaponSourceData WeaponSource;
};
extern void BSSimpleList_Explosion_ExplosionTarget_dtor(BSSimpleList<Explosion::ExplosionTarget *> *);

template <class T> inline void TargetListOwner<T>::PopFront() {
  BSSimpleList<T> *next = this->m_pkNext;
  if (next) {
    this->m_pkNext = next->m_pkNext;
    this->m_item = next->m_item;
    next->m_pkNext = 0;
    BSSimpleList_Explosion_ExplosionTarget_dtor(next);
    MemoryManager::Instance().Deallocate(next, false);
  } else {
    this->m_item = 0;
  }
}

template <class T> inline TargetListOwner<T>::~TargetListOwner() {
  BSSimpleList_Explosion_ExplosionTarget_dtor(this);
}

// src: PC_PDB_2019 0x140fab6c0
Explosion::~Explosion() throw() {
  {
    MemoryContext context(93);
    TargetListOwner<ExplosionTarget *> &targets = TargetList;
    while (!targets.Empty()) {
      delete targets.m_item;
      targets.PopFront();
    }
    spActorCause.Clear();
    if (pCaster) {
      delete pCaster;
      pCaster = 0;
    }
  }
}
}   // namespace ns_Explosion_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140fac070  game/ai/combat/Explosion.cpp:586
namespace ns_Explosion_Kill {
class Explosion;

class Explosion
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual unsigned int V40(unsigned char);
	char pad08[0x8];
	unsigned int iFormFlags;
public:
    unsigned int Kill();
};

extern unsigned __int64 TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueSet3DNull(unsigned __int64, Explosion*);

unsigned int Explosion::Kill()
{
	if (!((unsigned char)(iFormFlags >> 5) & 1))
	{
	TaskQueueInterface_QueueSet3DNull(TaskQueueInterface_pInstance, this);
	return V40(1);

	}
	return iFormFlags >> 5;
}
}   // namespace ns_Explosion_Kill

// @f4 0x140fac400  game/ai/combat/Explosion.cpp:982
extern "C" void Explosion_InitHavok(void* rcx)
{
    struct Source {
        uint64_t unk00[31];
        uintptr_t target_ptr;
    };

    Source* self = (Source*)rcx;
    uintptr_t rax = self->unk00[0x78 / 8];

    uintptr_t* ptr_field = (uintptr_t*)((uint8_t*)rcx + 0xf0);
    uintptr_t rax_val = *ptr_field;

    if (rax_val != 0)
    {
        uint16_t* target = (uint16_t*)rax_val;
        target[0x20 / 2] |= 1;
    }
}

// @f4 0x140fac420  game/ai/combat/Explosion.cpp:675
namespace ns_Explosion_AttachDistant {
class Explosion;
class NiNode;

class Explosion
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual unsigned __int64 V140();
public:
    void AttachDistant();
};

class NiNode
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58(unsigned __int64, unsigned char);
};

extern unsigned __int64 tes_2;
extern NiNode* BGSTerrainManager_spLODRoot;
unsigned __int64 TES_GetWorldSpace(unsigned __int64);
unsigned __int64 TESWorldSpace_GetTerrainManager(unsigned __int64, unsigned int);

void Explosion::AttachDistant()
{
	unsigned __int64 r0 = V140();
	if (r0)
	{
	unsigned __int64 worldSpace = TES_GetWorldSpace(tes_2);
	if (worldSpace)
	{
	unsigned __int64 worldSpace2 = TES_GetWorldSpace(tes_2);
	unsigned __int64 terrainManager = TESWorldSpace_GetTerrainManager(worldSpace2, 0);
	if (terrainManager)
	{
	NiNode* v0 = BGSTerrainManager_spLODRoot;
	if (v0)
	{
	v0->V58(r0, 1);
	return;
	}
	}
	}
	}
}
}   // namespace ns_Explosion_AttachDistant

// @f4 0x140fac490  game/ai/combat/Explosion.cpp:987
namespace ns_Explosion_Update {
struct VTable
{
    void* slots[0x650 / 8];
};

struct RefFlags
{
    unsigned int b0to4 : 5;
    unsigned int b5 : 1;
    unsigned int rest : 26;
    bool bit5() const { return b5 ? true : false; }
};

struct ExplFlags
{
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2to8 : 7;
    unsigned int b9 : 1;
    unsigned int rest : 22;
    bool bit1() const { return b1 ? true : false; }
    bool bit9() const { return b9 ? true : false; }
};

class NiLight;
class Explosion
{
public:
    char unused00[8];
    RefFlags refrFlags;
    char unused14[0x528 - 0x14];
    float fAge;
    float f3dLifetime;
    float fAudioLifetime;
    float fBuildTime;
    char unused538[0x588 - 0x538];
    NiLight* spLight;
    char unused590[0x5c0 - 0x590];
    int iFrameCount;
    char unused5c4[0x5f8 - 0x5c4];
    ExplFlags uiFlags;

    // src: PC_PDB_2019 0x140fac490
    virtual void Update(float afDelta);
};

extern char TaskQueueInterface_pInstance[];
extern char real_3f800000[];

bool Explosion_CheckInit3D(Explosion* self);
void Explosion_UpdateAudioLifetime(Explosion* self);
void TaskQueueInterface_QueueSet3DNull(void* queue, Explosion* ref);
void Explosion_ApplyImpactDecals(Explosion* self);

// src: PC_PDB_2019 0x140fac490
void Explosion::Update(float afDelta)
{
    if (!Explosion_CheckInit3D(this))
        return;

    if (fAge >= fBuildTime && !uiFlags.bit1())
    {
        VTable* vt = *(VTable**)this;
        ((void(__cdecl*)(Explosion*))vt->slots[0x640 / 8])(this);
    }

    void* light = spLight;
    ++iFrameCount;
    if (light)
    {
        void* holder = *(void**)((char*)this + 0xe0);
        void* data = *(void**)((char*)holder + 0xd8);
        float value = fAge * 2.0f / f3dLifetime;
        value = *(float*)real_3f800000 - value;
        value *= *(float*)((char*)data + 0x180);
        float stored = 0.0f;
        if (value >= 0.0f)
            stored = value;
        *(float*)((char*)light + 0x144) = stored;
    }

    if (!uiFlags.bit9())
        Explosion_UpdateAudioLifetime(this);

    float age = fAge;
    float audio = fAudioLifetime;
    float limit = f3dLifetime > audio ? f3dLifetime : audio;
    if (age > limit)
    {
        if (!refrFlags.bit5())
        {
            TaskQueueInterface_QueueSet3DNull(*(void**)TaskQueueInterface_pInstance, this);
            VTable* vt = *(VTable**)this;
            ((void(__cdecl*)(Explosion*, bool))vt->slots[0x140 / 8])(this, true);
        }
    }
    else
    {
        Explosion_ApplyImpactDecals(this);
    }
    fAge += afDelta;
}
}   // namespace ns_Explosion_Update

// @f4 0x140fac5d0  game/ai/combat/Explosion.cpp:2473
// Explosion_GetExplosionBase: qword field getter at far offset 0xe0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long Explosion_GetExplosionBase(void* self) { return *(long long*)((char*)self + 0xe0); }

// @f4 0x140fac5e0  game/ai/combat/Explosion.cpp:2479
namespace ns_Explosion_GetAllowPromoteToPersistent {
class ChainExplosion;

bool Explosion_GetAllowPromoteToPersistent(const ChainExplosion*)
{
    return false;
}
}   // namespace ns_Explosion_GetAllowPromoteToPersistent

// @f4 0x140fac5f0  game/ai/combat/Explosion.cpp:596
namespace ns_Explosion_IsExplosion {
class ChainExplosion;

ChainExplosion* Explosion_IsExplosion(ChainExplosion* self)
{
    return self;
}
}   // namespace ns_Explosion_IsExplosion

// @f4 0x140fac600  game/ai/combat/Explosion.cpp:602
namespace ns_Explosion_IsExplosion_2 {
class ChainExplosion;

ChainExplosion* Explosion_IsExplosion_2(ChainExplosion* self)
{
    return self;
}
}   // namespace ns_Explosion_IsExplosion_2

// @f4 0x140fac610  game/ai/combat/Explosion.cpp:608
struct Explosion_IsDistant_Data
{
    uint8_t  unk00[0x10];
    uint32_t unkLow : 13; // 0x10
    uint32_t bit13 : 1;
    uint32_t unkHigh : 18;
    bool IsBit13() const { return bit13 ? true : false; }
};

// Reasoned: whether there is no data (0xb8) or its bit 13 is set.
struct Explosion_IsDistant_Owner
{
    bool Explosion_IsDistant() const;

    uint8_t             unk00[0xb8];
    Explosion_IsDistant_Data* data; // 0xb8
};

bool Explosion_IsDistant_Owner::Explosion_IsDistant() const
{
    if (!data || data->IsBit13())
        return true;
    return false;
}

// @f4 0x140fac640  game/ai/combat/Explosion.cpp:2282
namespace ns_Explosion_SaveGame {
class BGSSaveFormBuffer;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : m_handle(arOther.m_handle) {}

    Handle m_handle;
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSHandleRefObject; vtable slots from the code)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;              // 08
};

// src: PC_PDB_2019
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t pad30[0x110 - 0x30];
};


class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class __declspec(align(16)) NiPoint3A
{
public:
    float x, y, z, w;
};

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveData(const NiPoint3A* apData, uint32_t auiSize, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = aValue;
                const uint32_t uiSize = m_size + sizeof(T);
                if (uiSize > m_capacity)
                    ExpandBuffer(uiSize);
                *(T*)(m_buffer + m_size) = copy;
                m_size = uiSize;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};


// src: PC_PDB_2019 (MagicCaster; vtable slots from the code)
class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update();
    virtual void CastSpellImmediate();
    virtual void FindTouchTarget();
    virtual void RequestCastImpl();
    virtual void StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl();
    virtual void SpellCast();
    virtual void CheckCast();
    virtual void GetCasterStatsObject();
    virtual void GetCasterAsActor();
    virtual void GetCasterObjectReference();
    virtual void GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl();
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual void GetCastingSource();
    virtual void GetIsDualCasting();
    virtual void SetDualCasting();
    // src: reasoned name (slot 25, writes the caster to the save)
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019
class NonActorMagicCaster : public BSExtraData, public MagicCaster
{
};

// src: PC_PDB_2019 (ActorCause; layout from the code)
class ActorCause
{
public:
    uint8_t pad00[0x10];
    uint32_t uiActorCauseID;    // 10  src: reasoned name
};

// src: symbol map (BSTSmartPointerGamebryoRefCount)
struct BSTSmartPointerGamebryoRefCount
{
};

// src: symbol map (BSTSmartPointer<T, RefManager>)
template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* m_pointer;
};

class TESObjectWEAP;

// src: PC_PDB_2019
class TBO_InstanceData;
class BGSObjectInstance
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer, ObjectRefHandle ahOwner) const;

    TESForm* pObject;           // 00
    TBO_InstanceData* spInstanceData;       // 08
};

// src: PC_PDB_2019 (BGSObjectInstanceT<T>)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

// src: PC_PDB_2019
class NiLight;
class Explosion : public TESObjectREFR
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t Collector[0x520 - 0x110];                                           // 110
    void* hExplosionDBHandle;                                                   // 520
    float fAge;                                                                 // 528
    float f3dLifetime;                                                          // 52c
    float fAudioLifetime;                                                       // 530
    float fBuildTime;                                                           // 534
    float fInnerRadius;                                                         // 538
    float fOuterRadius;                                                         // 53c
    float fImageSpaceRadius;                                                    // 540
    float fDamageMult;                                                          // 544
    uint8_t TargetList[0x10];                                                   // 548
    uint8_t SoundHandleA[0x588 - 0x558];                                        // 558
    NiLight* spLight;                                                              // 588
    ObjectRefHandle hOwner;                                                     // 590
    ObjectRefHandle hExplodedRef;                                               // 594
    ObjectRefHandle hCreatedRef;                                                // 598
    BSTSmartPointer<ActorCause, BSTSmartPointerGamebryoRefCount> spActorCause;  // 5a0
    NonActorMagicCaster* pCaster;                                               // 5a8
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;                             // 5b0
    int32_t iFrameCount;                                                        // 5c0
    NiPoint3A ClosestPoint;                                                     // 5d0
    NiPoint3A ClosestPointNormal;                                               // 5e0
    float fCalculatedDamage;                                                    // 5f0
    float fScale;                                                               // 5f4
    uint32_t uiFlags;                                                           // 5f8
};

// src: PC_PDB_2019 0x140fac640
void Explosion::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    TESObjectREFR::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fAge);
    apSaveGameBuffer->Write(f3dLifetime);
    apSaveGameBuffer->Write(fInnerRadius);
    apSaveGameBuffer->Write(fOuterRadius);
    apSaveGameBuffer->Write(fImageSpaceRadius);
    apSaveGameBuffer->Write(uiFlags);
    apSaveGameBuffer->Write(iFrameCount);
    apSaveGameBuffer->Write(fBuildTime);
    apSaveGameBuffer->Write(fDamageMult);
    apSaveGameBuffer->SaveData(&ClosestPoint, sizeof(NiPoint3A), 0);
    apSaveGameBuffer->SaveData(&ClosestPointNormal, sizeof(NiPoint3A), 0);
    apSaveGameBuffer->Write(fCalculatedDamage);
    HandlePointer<TESObjectREFR> spowner = LookupHandle(hOwner);
    apSaveGameBuffer->SaveFormID(spowner.m_pointer, 0);
    if (spowner.m_pointer)
        spowner.m_pointer->DecRefHandle();
    HandlePointer<TESObjectREFR> spexplodedRef = LookupHandle(hExplodedRef);
    apSaveGameBuffer->SaveFormID(spexplodedRef.m_pointer, 0);
    if (spexplodedRef.m_pointer)
        spexplodedRef.m_pointer->DecRefHandle();
    HandlePointer<TESObjectREFR> spcreatedRef = LookupHandle(hCreatedRef);
    apSaveGameBuffer->SaveFormID(spcreatedRef.m_pointer, 0);
    if (spcreatedRef.m_pointer)
        spcreatedRef.m_pointer->DecRefHandle();
    WeaponSource.SaveGame(apSaveGameBuffer, hOwner);
    apSaveGameBuffer->Write(fScale);
    const int32_t iactorCauseID = spActorCause.m_pointer ? spActorCause.m_pointer->uiActorCauseID : -1;
    apSaveGameBuffer->Write(iactorCauseID);
    const bool bhasCaster = pCaster != 0;
    apSaveGameBuffer->Write(bhasCaster);
    if (bhasCaster)
        pCaster->SaveGame(apSaveGameBuffer);
}
}   // namespace ns_Explosion_SaveGame

// @f4 0x140facd20  game/ai/combat/Explosion.cpp:2375
// The object queried for the flag word at +0x10.  src: reasoned name
struct FlagSource {
    char pad00[0x10];
    uint32_t m_uiFlags;   // +0x10
};

// The step object: a flag source at +0xb8 and the tail dispatch at vtable
// slot 0x630.  src: reasoned name
class StepBase;

class StepVtable
{
public:
    void* m_apSlots[0xc6];                    // 0x000..0x62f
    void (*m_pfnDispatch)(StepBase* pSelf);   // 0x630
};

class StepBase
{
public:
    StepVtable* m_pVtable;                    // +0x00
    char pad08[0xb0];                         // +0x08
    FlagSource* m_pFlags;                     // +0xb8
};

// The step's per-frame update.  src: reasoned name
extern "C" void TESObjectREFR_InitLoadGame(StepBase* pSelf);

// Runs the base update, then dispatches unless the object's bit 13 is clear.
// src: reasoned name
void Explosion_InitLoadGame(StepBase* pSelf)
{
    TESObjectREFR_InitLoadGame(pSelf);

    FlagSource* pFlags = pSelf->m_pFlags;
    if (pFlags != NULL)
    {
        uint8_t uiBit = (uint8_t)(pFlags->m_uiFlags >> 0x0d) & 1;
        if (uiBit == 0)
            return;
    }

    pSelf->m_pVtable->m_pfnDispatch(pSelf);
}

// @f4 0x140facd70  game/ai/combat/Explosion.cpp:2386
extern void* BSTSingletonSDMBase_pinstanceS_Explosion;
void TESObjectREFR_FinishLoadGame(void*);
void Explosion_Manager_Add(void*, void*);

void Explosion_FinishLoadGame(void* apArg1)
{
    TESObjectREFR_FinishLoadGame(apArg1);
    Explosion_Manager_Add(BSTSingletonSDMBase_pinstanceS_Explosion, apArg1);
}

// @f4 0x140fad0d0  game/ai/combat/Explosion.cpp:2486
namespace ns_Explosion_GetOwnerActor {
struct Explosion;
struct Object2;
struct NiRefObject;

struct Explosion
{
    uint8_t pad0[0x590];
    unsigned char m590; // +0x590
    void* GetOwnerActor();
};

struct Object2
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
    uint8_t pad1b[0x5];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void unk0();
    virtual void* unk8();
    int m_uiRefCount; // +0x8
};


extern "C" void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*);

// src: PC_PDB_2019 0x140fad0d0
void* Explosion::GetOwnerActor()
{
    Object2* spowner = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&m590, &spowner);
    Object2* value6;
    if (spowner != 0)
    {
        NiRefObject* sub = (NiRefObject*)&spowner->m20;
        value6 = (spowner->m1a == 0x41 ? spowner : 0);
        long result2 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result2 - 1) & 0x3ff) == 0)
        {
            sub->unk8();
        }
    }
    else
    {
        value6 = 0;
    }
    return value6;
}
}   // namespace ns_Explosion_GetOwnerActor

// @f4 0x140fad130  game/ai/combat/Explosion.cpp:2482
// Explosion_GetActorCause: qword field getter at far offset 0x5a0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long Explosion_GetActorCause(void* self) { return *(long long*)((char*)self + 0x5a0); }

// @f4 0x140faf910  game/ai/combat/Explosion.cpp:1800
namespace ns_Explosion_PushActor {
struct Actor;
struct Explosion;

struct Actor
{
	char pad00[0x300];
	unsigned __int64 pCurrentProcess;
};

struct NiPoint3A
{
	char data[0x8];
};

struct Explosion
{
	char pad00[0xd0];
	NiPoint3A data_Location;
    void PushActor(Actor* apArg1, float afArg2);
};

void AIProcess_KnockExplosion(unsigned __int64, Actor*, void*, float);

void Explosion::PushActor(Actor* apTargetActor, float afExplosionPower)
{
	if (apTargetActor)
	{
	unsigned __int64 u3002 = apTargetActor->pCurrentProcess;
	if (u3002)
	{
	if (afExplosionPower > 0.15f)
	{
	AIProcess_KnockExplosion(u3002, apTargetActor, &data_Location, 0.0f);
	return;
	}
	}
	}
}
}   // namespace ns_Explosion_PushActor

// @f4 0x140faf950  game/ai/combat/Explosion.cpp:1898
namespace ns_Explosion_AddSound {
extern const unsigned char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable[];

struct NiAVObject {
    char pad[0xa0];
    NiPoint3 position;  // 0xa0
};
struct BGSSoundDescriptorForm;


struct TESObjectREFR {
    char vftable[8];
};

// The 31-bit allocation size and the internal-buffer flag.  src: PDB 1.10.155
struct SmallArrayCore {
    unsigned uiAllocSize : 31;
    unsigned uiUsingInternalBuffer : 1;
};

// The allocator callback handed to AddUninitialized.  src: PDB 1.10.155
struct AllocatorFunctor {
    const unsigned char* vftable;
    void* allocator;

    explicit AllocatorFunctor(void* a) : vftable(BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable), allocator(a) {}
};

// BSTSmallArray<BSSoundHandle, 4> as embedded in an Explosion.  src: PDB 1.10.155
struct SoundHandleArray {
    SmallArrayCore core;   // 0x00
    char pad0[4];          // 0x04
    void* buffer;          // 0x08
    char pad1[0x18];       // 0x10
    BSTArrayBase base;     // 0x28
};

struct Explosion : TESObjectREFR {
    char pad[0x550];
    SoundHandleArray SoundHandleA;  // 0x558
    bool AddSound(const BGSSoundDescriptorForm& arSound);
};

extern "C" void* TESObjectREFR_Get3D(void* object);
extern "C" void* BSAudioManager_QInstance();
extern "C" float BSAudioManager_GetListenerDistance(void* manager, const void* point);
extern "C" unsigned int BSTArrayBase_AddUninitialized(void* array, void* functor, unsigned int capacity, unsigned int itemSize);
extern "C" void BSAudioManager_GetSoundHandle(void* manager, void* handle, const void* descriptor, float distance, unsigned int flags, void* extra);
extern "C" bool BSSoundHandle_IsValid(void* handle);
extern "C" void BSSoundHandle_SetObjectToFollow(void* handle, void* object);
extern "C" void BSSoundHandle_Play(void* handle);

// Explosion::AddSound  // src: PC_PDB_2019 0x140faf950
bool Explosion::AddSound(const BGSSoundDescriptorForm& arSound)
{
    NiAVObject* object3D = (NiAVObject*)TESObjectREFR_Get3D(this);
    float listenerDistance;
    if (object3D != nullptr) {
        const NiPoint3* point = &object3D->position;
        listenerDistance = BSAudioManager_GetListenerDistance(BSAudioManager_QInstance(), point);
    } else {
        listenerDistance = 0.0f;
    }

    BSSoundHandle newHandle;
    newHandle.iSoundID = 0xFFFFFFFF;
    newHandle.bAssumeSuccess = false;
    newHandle.eState = 0;

    const BGSSoundDescriptorForm* sound = &arSound;
    if (sound != nullptr)
        sound = (const BGSSoundDescriptorForm*)((const char*)sound + 0x20);

    BSAudioManager_GetSoundHandle(BSAudioManager_QInstance(), &newHandle, sound, listenerDistance, 0x10, nullptr);

    bool isValid = BSSoundHandle_IsValid(&newHandle);
    if (isValid) {
        if (object3D != nullptr)
            BSSoundHandle_SetObjectToFollow(&newHandle, object3D);
        BSSoundHandle_Play(&newHandle);

        SoundHandleArray* array = &SoundHandleA;
        AllocatorFunctor functor(array);
        unsigned int index = BSTArrayBase_AddUninitialized(&array->base, &functor, array->core.uiAllocSize, 8);
        if (index != 0xFFFFFFFFu) {
            BSSoundHandle* buffer;
            if (array->core.uiUsingInternalBuffer)
                buffer = (BSSoundHandle*)&array->buffer;
            else
                buffer = (BSSoundHandle*)array->buffer;
            BSSoundHandle* slot = buffer + (unsigned __int64)index;
            if (slot != nullptr)
                *slot = newHandle;
        }
    }
    return isValid;
}
}   // namespace ns_Explosion_AddSound

// @f4 0x140fafa90  game/ai/combat/Explosion.cpp:1928
namespace ns_Explosion_StartSounds {
struct Explosion;

struct Unk_Pair
{
    void* first;   // 0xE0
    void* second;  // 0xE8
};

struct Unk_Owner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    Unk_Pair pair;  // 0xE0
};

extern Unk_Owner* pWaterExplosion;

void Explosion_StopSounds(Explosion* self);
bool Explosion_AddSound(Explosion* self, void* entry);

class TESObjectCELL;
struct Explosion
{
    bool Explosion_StartSounds();

    bool HasFlag20() const { return (uiFlags >> 5) & 1; }

    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    TESObjectCELL* pParentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    Unk_Owner* owner;
    uint64_t unkE8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t Collector_m_hits_m_data;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t Collector_spLatentWorld;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t hExplosionDBHandle;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t TargetList_m_item;
    uint64_t TargetList_m_pkNext;
    uint64_t unk558;
    uint64_t SoundHandleA_ExtendedBuffer_Core_Buffer;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t spLight;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t spActorCause;
    uint64_t pCaster;
    uint64_t WeaponSource_pObject;
    uint64_t WeaponSource_spInstanceData;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint32_t uiFlags;
};

bool Explosion::Explosion_StartSounds()
{
    Explosion_StopSounds(this);
    bool found = false;
    if (owner)
    {
        void* first = owner->pair.first;
        void* second = owner->pair.second;
        found = first && Explosion_AddSound(this, first);
        found = (second && Explosion_AddSound(this, second)) || found;
    }
    if (pParentCell && HasFlag20() && pWaterExplosion)
    {
        void* first = pWaterExplosion->pair.first;
        void* second = pWaterExplosion->pair.second;
        found = (first && Explosion_AddSound(this, first)) || found;
        found = (second && Explosion_AddSound(this, second)) || found;
    }
    return found;
}
}   // namespace ns_Explosion_StartSounds

// @f4 0x140fafba0  game/ai/combat/Explosion.cpp:1958
namespace ns_Explosion_StopSounds {
extern "C" bool BSSoundHandle_IsValid(void* self);
extern "C" void BSSoundHandle_Stop(void* self);

struct Explosion {
    uint8_t unk00[0x558];
    uint32_t flags;
    uint8_t unk55c[4];
    void* SoundHandleA_ExtendedBuffer_Core_Buffer;
    uint8_t unk568[0x18];
    uint32_t SoundHandleA_iSize;
};

extern "C" void Explosion_StopSounds(Explosion* self)
{
    uint32_t eax = self->SoundHandleA_iSize;
    void* rbx;
    if (eax == 0) {
        rbx = nullptr;
    } else if (self->flags & 0x80000000U) {
        rbx = &self->SoundHandleA_ExtendedBuffer_Core_Buffer;
    } else {
        rbx = self->SoundHandleA_ExtendedBuffer_Core_Buffer;
    }
    void* rdi = nullptr;
    if (eax != 0) {
        void* rcx;
        if (self->flags & 0x80000000U) {
            rcx = &self->SoundHandleA_ExtendedBuffer_Core_Buffer;
        } else {
            rcx = self->SoundHandleA_ExtendedBuffer_Core_Buffer;
        }
        rdi = reinterpret_cast<uint8_t*>(rcx) + static_cast<uint64_t>(eax) * 8;
    }
    if (rbx != rdi) {
        do {
            if (BSSoundHandle_IsValid(rbx)) {
                BSSoundHandle_Stop(rbx);
            }
            rbx = reinterpret_cast<uint8_t*>(rbx) + 8;
        } while (rbx != rdi);
    }
}
}   // namespace ns_Explosion_StopSounds

// @f4 0x140fafc30  game/ai/combat/Explosion.cpp:1970
namespace ns_Explosion_UpdateAudioLifetime {
struct TrackedItem;

// Small array of item pointers: up to four inline (flag bit 31 set), otherwise on the heap.
struct ItemSmallArray
{
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        TrackedItem** heapItems;
        TrackedItem* localItems[4];
    };                  // 0x08
    uint32_t size;      // 0x28

    TrackedItem** data() { return (capacityAndFlags & 0x80000000) ? localItems : heapItems; }
    TrackedItem** begin() { return size == 0 ? 0 : data(); }
    TrackedItem** end() { return size == 0 ? 0 : data() + size; }
};

// Visitor that clears allValid when an item fails.
struct ValidityVisitor
{
    bool* allValid;
};

// Owner of the tracked items and the timing derived from them.
struct Explosion
{
    uint8_t headerData[0x528];
    float fAge;          // 0x528
    uint8_t pad52c[4];
    float fAudioLifetime;              // 0x530
    uint8_t pad534[0x24];
    ItemSmallArray SoundHandleA;     // 0x558
    uint8_t pad588[0x70];
    uint32_t uiFlags;           // 0x5f8
    void UpdateAudioLifetime();
};

void BSTArray_ForEach_lambda_6b8bcab9(ItemSmallArray* items, ValidityVisitor* visitor);
uint64_t BSSoundHandle_GetDuration(TrackedItem* const* item);

// When every item is valid, marks the tracker ready and sets the delay from the longest item time (in ms).
void Explosion::UpdateAudioLifetime()
{
    bool bready = true;
    ValidityVisitor visitor = { &bready };
    BSTArray_ForEach_lambda_6b8bcab9(&SoundHandleA, &visitor);
    if (bready)
    {
        uiFlags |= 0x200;
        uint64_t longest = 0;
        TrackedItem** item = SoundHandleA.begin();
        TrackedItem** end = SoundHandleA.end();
        for (; item != end; ++item)
        {
            if (BSSoundHandle_GetDuration(item) > longest)
                longest = BSSoundHandle_GetDuration(item);
        }
        fAudioLifetime = (float)longest * 0.001f + fAge;
    }
}
}   // namespace ns_Explosion_UpdateAudioLifetime

// @f4 0x140fafe70  game/ai/combat/Explosion.cpp:2013
namespace ns_Explosion_DetachLight {
// A reference-counted scene object (refcount after the vtable, deleted through DeleteThis).
class NiLight
{
public:
    virtual ~NiLight();
    virtual void DeleteThis();

    volatile long refCount;
};

struct Explosion {
    uint8_t unknown000[0x588];
    NiLight* spLight;
    void DetachLight();
};

extern void* BSShaderManager_St;
void ShadowSceneNode_RemoveLight_NiLight(void* manager, NiLight* object);

// src: reasoned name (unregisters the attached object from its manager and drops the owner's reference)
void Explosion::DetachLight()
{
    if (spLight) {
        ShadowSceneNode_RemoveLight_NiLight(BSShaderManager_St, spLight);
        NiLight* object = spLight;
        if (object) {
            spLight = nullptr;
            if (_InterlockedDecrement(&object->refCount) == 0) {
                object->DeleteThis();
            }
        }
    }
}
}   // namespace ns_Explosion_DetachLight

// @f4 0x140fafed0  game/ai/combat/Explosion.cpp:2071
namespace ns_Explosion_GetAffectedLimbArray {

struct BSPointerHandle {
    uint32_t iBits;
};

extern "C" {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(BSPointerHandle* ahTarget, TESObjectREFR* apTarget);
}

class Explosion {
public:
    struct ExplodedLimb {
        uint8_t pad00[0x10];
    };

    struct ExplosionTarget {
        BSPointerHandle hRef;
        uint8_t pad04[0x0c];
        BSTArray<ExplodedLimb, BSTArrayHeapAllocator> LimbArray;
    };

    uint8_t pad00[0x548];
    BSSimpleList<ExplosionTarget*> TargetList;

    BSTArray<ExplodedLimb, BSTArrayHeapAllocator> const* GetAffectedLimbArray(TESObjectREFR* apTarget);
};

// src: PC_PDB_2019 0x140fafed0
BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator> const* Explosion::GetAffectedLimbArray(TESObjectREFR* apTarget)
{
    BSTArray<ExplodedLimb, BSTArrayHeapAllocator>* p_LimbArray = 0;
    BSPointerHandle hTarget;
    if (apTarget != 0 && (apTarget->m_uiRefCount & 0x3FF) == 0) {
        hTarget.iBits = BSUntypedPointerHandle_21_5_hNull;
    } else {
        BSPointerHandle ahTarget;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&ahTarget, apTarget);
        hTarget = ahTarget;
    }

    BSSimpleList<ExplosionTarget*>* p_TargetList = &TargetList;
    do {
        if (p_TargetList == 0 || (p_TargetList->m_pkNext == 0 && p_TargetList->m_item == 0))
            break;
        ExplosionTarget* m_item = p_TargetList->m_item;
        if (m_item != 0 && m_item->hRef.iBits == hTarget.iBits)
            p_LimbArray = &m_item->LimbArray;
        p_TargetList = p_TargetList->m_pkNext;
    } while (p_LimbArray == 0);

    return p_LimbArray;
}
}   // namespace ns_Explosion_GetAffectedLimbArray

// @f4 0x140faff50  game/ai/combat/Explosion.cpp:2468
namespace ns_Explosion_GetMagicCaster {
// src: reasoned name
struct MagicCaster {
    char unknown000[1];
};

// The part's member at +0x18.  src: reasoned name
struct NonActorMagicCaster {
    char unknown000[0x18];
    MagicCaster member;
};

// An object with an optional part at +0x5a8.  src: reasoned name
struct Explosion {
    char unknown000[0x5a8];
    NonActorMagicCaster* part;

    MagicCaster* Explosion_GetMagicCaster() const;
};

// The part's member, or the default when there is no part.
MagicCaster* Explosion::Explosion_GetMagicCaster() const
{
    return part ? &part->member : 0;
}
}   // namespace ns_Explosion_GetMagicCaster

// @f4 0x140faff70  game/ai/combat/Explosion.cpp:550
namespace ns_Explosion_Release3DRelatedData {
extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

class bhkWorld;

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

struct NiLight {
    virtual void Unk00();
    virtual void Destroy();
    uint32_t m_uiRefCount;
};

class TESFileArray;
class TESBoundObject;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class hknpCollisionResult;
class hknpBSWorld;
struct Explosion {
    void** vtable;
    TESFileArray* SourceFiles;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* mLock;
    void* pSinksA_pBuffer;
    void* unk70;
    void* unk78;
    void* pPendingRegistersA_pBuffer;
    void* unk88;
    void* unk90;
    void* pPendingUnregistersA_pBuffer;
    void* unka0;
    void* unka8;
    void* unkb0;
    TESObjectCELL* pParentCell;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    TESBoundObject* data_pObjectReference;
    void* unk0e8;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    hknpCollisionResult* Collector_m_hits_m_data;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1a0;
    void* unk1a8;
    void* unk1b0;
    void* unk1b8;
    void* unk1c0;
    void* unk1c8;
    void* unk1d0;
    void* unk1d8;
    void* unk1e0;
    void* unk1e8;
    void* unk1f0;
    void* unk1f8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2a0;
    void* unk2a8;
    void* unk2b0;
    void* unk2b8;
    void* unk2c0;
    void* unk2c8;
    void* unk2d0;
    void* unk2d8;
    void* unk2e0;
    void* unk2e8;
    void* unk2f0;
    void* unk2f8;
    void* unk300;
    void* unk308;
    void* unk310;
    void* unk318;
    void* unk320;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    void* unk348;
    void* unk350;
    void* unk358;
    void* unk360;
    void* unk368;
    void* unk370;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3a0;
    void* unk3a8;
    void* unk3b0;
    void* unk3b8;
    void* unk3c0;
    void* unk3c8;
    void* unk3d0;
    void* unk3d8;
    void* unk3e0;
    void* unk3e8;
    void* unk3f0;
    void* unk3f8;
    void* unk400;
    void* unk408;
    void* unk410;
    void* unk418;
    void* unk420;
    void* unk428;
    void* unk430;
    void* unk438;
    void* unk440;
    void* unk448;
    void* unk450;
    void* unk458;
    void* unk460;
    void* unk468;
    void* unk470;
    void* unk478;
    void* unk480;
    void* unk488;
    void* unk490;
    void* unk498;
    void* unk4a0;
    void* unk4a8;
    void* unk4b0;
    void* unk4b8;
    void* unk4c0;
    void* unk4c8;
    void* unk4d0;
    void* unk4d8;
    void* unk4e0;
    void* unk4e8;
    void* unk4f0;
    void* unk4f8;
    hknpBSWorld* Collector_spLatentWorld;
    void* unk508;
    void* unk510;
    void* unk518;
    void* hExplosionDBHandle;
    void* unk528;
    void* unk530;
    void* unk538;
    void* unk540;
    void* TargetList_m_item;
    void* TargetList_m_pkNext;
    void* unk558;
    void* SoundHandleA_ExtendedBuffer_Core_Buffer;
    void* unk568;
    void* unk570;
    void* unk578;
    void* unk580;
    NiLight* spLight;
};

extern void* BSShaderManager_St;
void TESObjectREFR_Release3DRelatedData(Explosion* self);
bool TESObjectREFR_HasAddonFlags(void* p);
void TESObjectREFR_RemoveMasterParticleAddonNodes(void* p);
void ShadowSceneNode_RemoveLight_NiLight(void* a, void* b);
void Explosion_StopSounds(Explosion* self);
void* TESObjectCELL_GetPortalGraph(TESObjectCELL* cell);
void BSPortalGraph_DetachAlwaysRenderChild(void* a, void* b);
void bhkWorld_RemoveObjects(void* p, bool a, uint32_t b);

void Explosion_Release3DRelatedData(Explosion* self)
{
    TESObjectREFR_Release3DRelatedData(self);
    void* target = ((void* (*)(Explosion*))self->vtable[0x460 / 8])(self);
    if (target) {
        ContextSave context(0x5d);
        void* part = ((void* (*)(void*))(*(void***)target)[4])(target);
        if (part && TESObjectREFR_HasAddonFlags(part))
            TESObjectREFR_RemoveMasterParticleAddonNodes(part);
        if (self->spLight) {
            ShadowSceneNode_RemoveLight_NiLight(BSShaderManager_St, self->spLight);
            if (self->spLight) {
                NiLight* old = self->spLight;
                self->spLight = 0;
                uint32_t n = _InterlockedDecrement((long*)&old->m_uiRefCount);
                if (n == 0)
                    old->Destroy();
            }
        }
        Explosion_StopSounds(self);
        TESObjectCELL* cell = self->pParentCell;
        if (cell) {
            void* thing = TESObjectCELL_GetPortalGraph(cell);
            if (thing)
                BSPortalGraph_DetachAlwaysRenderChild(thing, target);
            if (cell->GetHavokWorld())
                bhkWorld_RemoveObjects(target, true, 0);
        }
        context.Restore();
    }
}
}   // namespace ns_Explosion_Release3DRelatedData

// @f4 0x140fb0510  game/ai/combat/Explosion.cpp:2495
namespace ns_Explosion_OnAddCellPerformQueueReference {
class ChainExplosion;

bool Explosion_OnAddCellPerformQueueReference(const ChainExplosion*)
{
    return false;
}
}   // namespace ns_Explosion_OnAddCellPerformQueueReference

// @f4 0x140fb11c0  game/ai/AIProcess.h:1380
namespace ns_Explosion_lambda_675214b8_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Explosion_lambda_675214b8_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_Explosion_lambda_675214b8_operator_call

// @f4 0x140fb11f0  game/ai/AIProcess.h:1395
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Explosion_lambda_573db4ab_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}

// @f4 0x140fb1280  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:450
namespace ns_hknpClosestPointFuncs_convexVsConvex_Explosion {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class hkRefCountedProperties;
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    hkRefCountedProperties* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f g_vectorfConstants_2_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_38_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_3_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_33_m128_f32_0;
extern "C" const float real_3fb33333;

extern "C" const __m128 hkMath_hkSse_floatThree;
extern "C" const __m128 hkMath_hkSse_floatHalf;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}

struct hknpCollisionQueryContext;

namespace anon {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x140fb1280
void convexVsConvex(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_38_m128_f32_0);
        hkVector4f hi; hi.setXYZ_W(g_vectorfConstants_3_m128_f32_0, g_vectorfConstants_33_m128_f32_0);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f ty; ty.setBroadcast<1>(t);
            hkVector4f q1; q1.setSubMul(d1, ty, e1);
            hkVector4f tz; tz.setBroadcast<2>(t);
            hkVector4f tx; tx.setBroadcast<0>(t);
            hkVector4f q2; q2.setSubMul(d2, tz, e2);
            hkVector4f q0; q0.setSubMul(d0, tx, e0);

            q0.setSelect(q1.dot<3>(q1).greater(q0.dot<3>(q0)), q0, q1);
            q0.setSelect(q0.dot<3>(q0).less(q2.dot<3>(q2)), q0, q2);
            closest.setSub(p, q0);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(hkMath_hkSse_floatThree, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = real_3fb33333;
        input.m_coreCollisionTolerance.m_real = g_vectorfConstants_33_m128_f32_0.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon
}   // namespace ns_hknpClosestPointFuncs_convexVsConvex_Explosion

// @f4 0x140fb1ce0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:588
namespace ns_hknpClosestPointFuncs_externMeshVsShape_Explosion {
class hknpCollisionQueryCollector;
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct hknpShapeKeyPath
{
    // Appends a child index in the next numBits bits; the unused low bits stay set.
    void Append(int index, int numBits)
    {
        int newSize = size + numBits;
        key = (key & hknpShapeKeyPath_usedBitsMaskTable[size]) | (((index + 1) << (sizeof(key) * 8 - newSize)) - 1);
        size += numBits;
    }

    unsigned int key;           // 0x00
    int size;                   // 0x04
};

// The query being run (0x38 bytes).
class hknpCollisionFilter;
class hknpShape;
class hknpBody;
struct hknpClosestPointsQuery
{
    hknpCollisionFilter* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    void* unk18;                // 0x18
    void* shape;                // 0x20
    void* unk28;                // 0x28
    hknpBody* unk30;                // 0x30
};

// The per-shape context of the query (0x60 bytes).
class hkTransformf;
class hknpShapeKeyMask;
struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    hknpBody* unk00;                // 0x00
    hknpShape* unk08;                // 0x08
    hknpShape* unk10;                // 0x10
    hknpShapeKeyPath path;     // 0x18
    hkTransformf* unk20;                // 0x20
    hknpShapeKeyMask* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

void hknpTriangleShape_setVertices(ChildShape* child, ChildData* data, ChildData* out0,
                   ChildData* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker* walker, hknpClosestPointsQuery* query, hknpShapeQueryInfo* context,
                   const Filter* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape_Explosion(Walker* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
                   const Filter* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    Shape* shape = (Shape*)query.shape;
    ChildCollection* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData triangleVertices;
        children->GetChild(i, &triangleVertices);
        ChildShape* child = queryContext->childShape;
        ChildBounds bounds;
        hknpTriangleShape_setVertices(child, &triangleVertices, &bounds.lower, &bounds.upper);
        child->filterInfo = targetShape->filterInfo;

        hknpShapeQueryInfo triangleShapeInfo(queryShapeInfo);
        triangleShapeInfo.path.Append(i, shape->keyBits);

        hknpClosestPointsQuery childQuery = query;
        childQuery.shape = child;

        if (queryContext->listener)
        {
            unsigned short childKey = children->GetChildKey(i);
            queryContext->listener->OnChild(childKey, 4, queryShapeInfo.unk00, queryShapeInfo.unk08, shape, triangleShapeInfo.path.key, child,
                                      &childQuery.unk08);
        }
        hknpCollisionQueryDispatcherBase_getClosestPoints(queryContext->dispatcher, queryContext, &childQuery, &triangleShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    }
}
}   // namespace ns_hknpClosestPointFuncs_externMeshVsShape_Explosion

// @f4 0x140fb1f20  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:635
namespace ns_hknpClosestPointFuncs_compoundVsShape_Explosion {
class hknpCollisionQueryCollector;
// stand-in: hkVector4 (Havok SIMD vector)
struct hkVector4 {
    hkVector4() {}
    hkVector4(const hkVector4& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// stand-in: hkTransform (rotation columns, then the translation)
struct hkTransformf {
    // sets this to the transform from the query space into the instance space (not bound yet)
    void hkTransformf_setMul(const hkTransformf& a, const hkTransformf& b);

    hkVector4 m_col[4];
};

// aTc = aTb * bTc
inline void SetMul(hkTransformf& out, const hkTransformf& aTb, const hkTransformf& bTc)
{
    const __m128 c0 = aTb.m_col[0].m_quad;
    const __m128 c1 = aTb.m_col[1].m_quad;
    const __m128 c2 = aTb.m_col[2].m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4& b = bTc.m_col[i];
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_col[i].m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.m_col[3].m_quad = _mm_add_ps(out.m_col[3].m_quad, aTb.m_col[3].m_quad);
}

extern const hkVector4 g_vectorfConstants_3_m128_f32_0;   // (1, 1, 1, 1)
extern const hkVector4 g_vectorfConstants_35_m128_f32_0;   // the scale tolerance
extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];  // key masks by the number of bits used

// stand-in: hknpShape
struct hknpShape {
    uint8_t pad00[0x12];
    uint8_t m_numShapeKeyBits;          // 12
    uint8_t pad13;
    float m_convexRadius;               // 14
};

// stand-in: hknpShapeInstance (0x80 bytes)
struct hknpShapeInstance {
    hkTransformf m_transform;            // 00 (w of the first column holds flags)
    hkVector4 m_scale;                  // 40
    const hknpShape* m_shape;           // 50
    uint16_t m_shapeTag;                // 58
    uint8_t pad5a[0x60 - 0x5a];
    uint8_t m_isFree;                   // 60
    uint8_t pad61[0x80 - 0x61];
};

// stand-in: hknpStaticCompoundShape
struct hknpStaticCompoundShape : hknpShape {
    uint8_t pad18[0x60 - 0x18];
    // walks the instances in use (free slots are skipped)
    struct Iterator {
        Iterator(const hknpStaticCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
        void next()
        {
            while (++m_index < m_shape.m_instanceCount) {
                if (!m_shape.m_instances[(int16_t)m_index].m_isFree)
                    return;
            }
            m_index = -1;
        }
        bool isValid() const { return m_index != -1; }
        int16_t getIndex() const { return (int16_t)m_index; }

        const hknpStaticCompoundShape& m_shape;
        int m_index;
    };

    hknpShapeInstance* m_instances;     // 60
    int m_instanceCount;                // 68
};

// stand-in: the shape key path of a query
struct hknpShapeKeyPath {
    // appends the key of a child to the path
    void appendSubKey(uint32_t subKey, uint8_t numBits)
    {
        const int newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }

    uint32_t m_key;
    int m_size;
};


// stand-in: hknpShapeQueryInfo
struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeAabb = other.m_shapeAabb;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeHasFlippedFaces = other.m_shapeHasFlippedFaces;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const void*> m_body;                 // 00
    hkPadSpu<const hknpShape*> m_rootShape;       // 08
    hkPadSpu<const hknpShape*> m_parentShape;     // 10
    hknpShapeKeyPath m_shapeKeyPath;    // 18
    hkPadSpu<const hkTransformf*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4 m_shapeScale;             // 40
    hkVector4 m_shapeScaleOffset;       // 50
};


struct hknpClosestPointsQuery {
    uint64_t m_filter;                       // 00
    hknpQueryFilterData m_filterData;   // 08
    uint64_t q18;                       // 18
    const hknpShape* m_shape;           // 20
    uint64_t q28;                       // 28
    uint64_t m_body;                       // 30
};

// stand-in: hknpShapeTagCodec
struct hknpShapeTagCodec {
    virtual void vf00();
    virtual void vf08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void overrideInitialFilterData();
    virtual void decode(uint16_t shapeTag, int context, const void* body, const hknpShape* rootShape,
        const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData);
};

struct hknpCollisionQueryContext;

// stand-in: the dispatcher of shape queries
struct hknpCollisionQueryDispatcher {
    // runs the query against a shape (not bound yet)
    void hknpCollisionQueryDispatcherBase_getClosestPoints(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& target, const hknpShapeQueryInfo& targetInfo,
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransformf& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape_Explosion(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape, const void* targetShapeFilterData, const void* targetShapeInfo, const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)query.m_shape;
    for (hknpStaticCompoundShape::Iterator iter(*shape); iter.isValid(); iter.next()) {
        const hknpShapeInstance& instance = shape->m_instances[iter.getIndex()];

        hkTransformf queryChildToTarget;
        queryChildToTarget.hkTransformf_setMul(queryToTarget, instance.m_transform);

        hkTransformf queryChildToWorld;
        SetMul(queryChildToWorld, *queryShapeInfo.m_shapeToWorld, instance.m_transform);

        const hknpShape* childShape = instance.m_shape;
        hknpShapeQueryInfo instanceShapeInfo = queryShapeInfo;
        instanceShapeInfo.m_shapeKeyPath.appendSubKey(iter.getIndex(), shape->m_numShapeKeyBits);
        instanceShapeInfo.m_shapeToWorld = &queryChildToWorld;
        instanceShapeInfo.m_shapeAabb = 0;
        instanceShapeInfo.m_shapeConvexRadius = childShape->m_convexRadius;

        __m128 scale = instance.m_scale.m_quad;
        __m128 diff = _mm_sub_ps(scale, g_vectorfConstants_3_m128_f32_0.m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        if ((_mm_movemask_ps(_mm_cmple_ps(diff, g_vectorfConstants_35_m128_f32_0.m_quad)) & 7) != 7) {
            instanceShapeInfo.m_shapeIsScaled = 1;
            instanceShapeInfo.m_shapeHasFlippedFaces = ~(instance.m_transform.m_col[0].m_quad.m128_u32[3] >> 5) & 1;
            instanceShapeInfo.m_shapeScale.m_quad = scale;
            instanceShapeInfo.m_shapeScaleOffset.m_quad = _mm_setzero_ps();
        }

        hknpClosestPointsQuery childQuery = query;
        childQuery.m_shape = childShape;
        if (queryContext->m_shapeTagCodec)
            queryContext->m_shapeTagCodec->decode(instance.m_shapeTag, 4, queryShapeInfo.m_body, queryShapeInfo.m_rootShape, shape,
                instanceShapeInfo.m_shapeKeyPath.m_key, childShape, &childQuery.m_filterData);

        queryContext->m_dispatcher->hknpCollisionQueryDispatcherBase_getClosestPoints(queryContext, childQuery, instanceShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
            queryChildToTarget, queryAndTargetSwapped, collector);
    }
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsShape_Explosion

// @f4 0x140fb2260  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:694
namespace ns_hknpClosestPointFuncs_compoundVsCompound_Explosion {
struct hknpCollisionQueryContext;
void hknpClosestPointFuncs_getClosestPointsFlipped_Explosion(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape_Explosion(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound_Explosion(hknpCollisionQueryContext* queryContext, DispatchSource* query, void* queryShapeInfo, DispatchField* targetShape, uint64_t targetShapeFilterData, uint64_t targetShapeInfo, uint64_t queryToTarget, bool queryAndTargetSwapped, uint64_t collector)
{
    if (query->unknown020->unknown012 > targetShape->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped_Explosion(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    else
        hknpClosestPointFuncs_compoundVsShape_Explosion(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsCompound_Explosion

// @f4 0x140fb22d0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:785
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCastShapeFuncs_castShapeConvex_Explosion {
#define HK_DISABLE_MATH_CONSTRUCTORS

typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpQueryFilterData {
    hknpMaterialId m_materialId;             // 0x00
    hkUint16 m_pad02;                        // 0x02
    hkUint32 m_collisionFilterInfo;          // 0x04
    hkUint64 m_userData;                     // 0x08
};

struct hknpCollisionQuery {
    const class hknpCollisionFilter* m_filter; // 0x00
    hknpQueryFilterData m_filterData;          // 0x08
    hkUint8 m_levelOfDetail;                   // 0x18
    hkUint8 m_pad19[7];                        // 0x19
};

struct hknpShapeKeyPath {
    hkUint32 m_key;  // 0x00
    hkInt32 m_size;  // 0x04
};

class hknpBody {
public:
    hkTransformf m_transform;                 // 0x00
    hkUint32 m_flags;                         // 0x40
    hkUint32 m_collisionFilterInfo;           // 0x44
    const class hknpShape* m_shape;           // 0x48
    hkUint8 m_aabb[16];                       // 0x50
    hknpBodyId m_id;                          // 0x60
    __forceinline hknpBodyId getId() const { return m_id; }
    hkUint8 m_pad64[0x2c];                    // 0x64
};

class hkcdVertex : public hkVector4f {
};

struct hkRelArrayHeader {
    hkUint16 m_size;
    hkUint16 m_offset;
    __forceinline const hkcdVertex* begin() const {
        return reinterpret_cast<const hkcdVertex*>(
            reinterpret_cast<const char*>(this) + m_offset);
    }
};

class hknpConvexShape {
public:
    hkUint8 m_pad00[0x14];                    // 0x00
    hkFloat32 m_convexRadius;                 // 0x14
    hkUint8 m_pad18[0x18];                    // 0x18
    union {
        struct {
            hkUint16 m_numVertices;                   // 0x30
            hkUint16 m_verticesOffset;                // 0x32
        };
        hkRelArrayHeader m_vertices;
    };

    __forceinline const hkcdVertex* getVertices() const {
        return m_vertices.begin();
    }
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    const hknpConvexShape* m_shape;           // 0x20
    hkUint8 m_pad28[0x18];                    // 0x28
    hkVector4f m_ray;                         // 0x40
    hkUint8 m_pad50[0x10];                    // 0x50
    hkFloat32 m_maxExtraPenetration;          // 0x60
    hkFloat32 m_startFraction;                // 0x64
    hkFloat32 m_accuracy;                     // 0x68
};

class hknpShapeKeyMask;
struct hknpShapeQueryInfo {
    const hknpBody* m_body;                   // 0x00
    const class hknpShape* m_rootShape;       // 0x08
    const class hknpShape* m_parentShape;     // 0x10
    hknpShapeKeyPath m_shapeKeyPath;          // 0x18
    const hkTransformf* m_shapeToWorld;       // 0x20
    const hknpShapeKeyMask* m_scalingInternals;           // 0x28
    hkFloat32 m_scaledRadius;                 // 0x30
    hkBool32 m_isScaled;                      // 0x34
    hkUint64 m_pad38;                         // 0x38
    hkVector4f m_scale;                       // 0x40
    hkVector4f m_offset;                      // 0x50
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;                  // 0x00
        hknpMaterialId m_shapeMaterialId;     // 0x04
        hkUint16 m_pad06;                     // 0x06
        hkUint32 m_shapeKey;                  // 0x08
        hkUint32 m_shapeCollisionFilterInfo;  // 0x0c
        hkUint64 m_shapeUserData;             // 0x10

        __forceinline BodyInfo()
            : m_bodyId(0x7fffffff)
            , m_shapeKey(0xffffffffU)
        {
            m_shapeMaterialId = hknpMaterialId(0xffff);
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;                    // 0x00
    hkVector4f m_normal;                      // 0x10
    hkFloat32 m_fraction;                     // 0x20
    hkUint32 m_pad24;                         // 0x24
    BodyInfo m_queryBodyInfo;                 // 0x28
    BodyInfo m_hitBodyInfo;                   // 0x40
    hkUint64 m_queryType;                     // 0x58

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.402820018375656e38f;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset() = 0;                                  // 0x10
    virtual void addHit(const hknpCollisionResult& hit) = 0;   // 0x18
    virtual bool hasHit() const = 0;                           // 0x20
    virtual int getNumHits() const = 0;                        // 0x28
    virtual const hknpCollisionResult* getHits() const = 0;    // 0x30

    hkInt32 m_numHits;                        // 0x08
    hkSimdFloat32 m_earlyOutThreshold;        // 0x10
};

namespace hkcdGsk {
    enum GetClosestPointStatus {
        GET_CLOSEST_POINT_STATUS_OK = 0
    };

    struct GetClosestPointInput {
        hkTransformf m_aTb;                   // 0x00
        hkUint32 m_enableGjk;                 // 0x40
        hkUint32 m_pad44[3];                  // 0x44
        hkSimdFloat32 m_maxDistance;          // 0x50
        hkFloat32 m_tolerance;                // 0x60
        hkUint32 m_pad64[3];                  // 0x64
    };

    struct Cache {
        hkUint8 m_data[4];                    // 0x00
        hkUint8 m_gskFlags;                   // 0x04
    };

    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;             // 0x00
        hkVector4f m_normalInA;               // 0x10
        hkVector4f m_closestPointOnA;         // 0x20
    };

    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA,
        int numVertsA,
        const hkcdVertex* vertsB,
        int numVertsB,
        const GetClosestPointInput& input,
        Cache* __restrict cache,
        GetClosestPointOutput& output);
}

class hknpCollisionQueryContext;

extern "C" {
    extern const __m128 hkMath_hkSse_floatThree;
    extern const __m128 hkMath_hkSse_floatHalf;
}
static __forceinline __m128 quadRsqrt23(const __m128& r)
{
    const __m128 e = _mm_rsqrt_ps(r);
    const __m128 he = _mm_mul_ps(e, *&hkMath_hkSse_floatHalf);
    const __m128 ree = _mm_mul_ps(_mm_mul_ps(r, e), e);
    return _mm_mul_ps(he, _mm_sub_ps(*&hkMath_hkSse_floatThree, ree));
}

static __forceinline hkSimdFloat32 rsqrt23SetZero(const hkSimdFloat32& r)
{
    const __m128 equalsZero = _mm_cmple_ps(r.m_real, _mm_setzero_ps());
    hkSimdFloat32 rNonZero = r;
    const __m128 e = quadRsqrt23(rNonZero.m_real);
    hkSimdFloat32 out; out.m_real = _mm_andnot_ps(equalsZero, e);
    return out;
}

static __forceinline void setDiv12ZeroP_B(hkSimdFloat32& self, hkSimdFloat32Parameter a, hkSimdFloat32Parameter b, hkSimdFloat32Parameter z) {
    hkSimdFloat32 bNonZero = b;
    const hkSingleFloat32 equalsZero = _mm_cmpeq_ps(bNonZero.m_real, z.m_real);
    hkSingleFloat32 e;
    hkSimdReal_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_real = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP_B(hkVector4f& self, hkVector4fParameter a, hkVector4fParameter b, hkSimdFloat32Parameter z) {
    hkVector4f bNonZero = b;
    const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(bNonZero.m_quad, z.m_real);
    hkQuadFloat32 e;
    hkVector4_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_quad = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP(hkSimdFloat32& self, hkSimdFloat32Parameter a, hkSimdFloat32Parameter b, hkSimdFloat32Parameter z) {
    const hkSingleFloat32 equalsZero = _mm_cmpeq_ps(b.m_real, z.m_real);
    hkSimdFloat32 bNonZero = b;
    hkSingleFloat32 e;
    hkSimdReal_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_real = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP(hkVector4f& self, hkVector4fParameter a, hkVector4fParameter b, hkSimdFloat32Parameter z) {
    const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(b.m_quad, z.m_real);
    hkVector4f bNonZero = b;
    hkQuadFloat32 e;
    hkVector4_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_quad = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void closestPointOnTriangleRef(
    const hkVector4f& p,
    const hkcdVertex* targetVerts,
    hkVector4f& closestPoint,
    hkSimdFloat32Parameter zeroParam)
{
    hkVector4f zeroVec;
    zeroVec.setXYZ_W(
        hkVector4f::getConstant<HK_QUADREAL_0>(),
        hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>());
    hkVector4f oneVec;
    oneVec.setXYZ_W(
        hkVector4f::getConstant<HK_QUADREAL_1>(),
        hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());

    const hkVector4f v0 = targetVerts[0];
    const hkVector4f v1 = targetVerts[1];
    const hkVector4f v2 = targetVerts[2];

    hkVector4f e01; e01.setSub(v1, v0);
    hkVector4f e12; e12.setSub(v2, v1);
    hkVector4f e20; e20.setSub(v0, v2);
    hkVector4f p0; p0.setSub(p, v0);
    hkVector4f p2; p2.setSub(p, v2);
    hkVector4f p1; p1.setSub(p, v1);

    hkVector4f n; n.setCross(e01, e12);
    hkVector4f c0; c0.setCross(e01, p0);
    hkVector4f c1; c1.setCross(e12, p1);
    hkVector4f c2; c2.setCross(e20, p2);

    hkVector4f dots;
    hkVector4fUtil::dot3_3vs3(c0, n, c1, n, c2, n, dots);

    if (dots.greater(zeroVec).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        const hkSimdFloat32 nLenSq = n.lengthSquared<3>();
        const hkSimdFloat32 nDotP0 = n.dot<3>(p0);
        hkSimdFloat32 d;
        setDiv12ZeroP_B(d, nDotP0, nLenSq, zeroParam);
        closestPoint.setSubMul(p, n, d);
    } else {
        hkVector4f edgeLenSq;
        hkVector4fUtil::dot3_3vs3(e01, e01, e12, e12, e20, e20, edgeLenSq);
        hkVector4f edgeDots;
        hkVector4fUtil::dot3_3vs3(p0, e01, p1, e12, p2, e20, edgeDots);

        hkVector4f t;
        setDiv12ZeroP_B(t, edgeDots, edgeLenSq, zeroParam);
        hkVector4fComparison cmp = t.less(oneVec);
        t.setSelect(cmp, t, oneVec);
        t.setMax(zeroVec, t);

        hkVector4f d1; d1.setSubMul(p1, e12, t.getComponent<1>());
        hkVector4f d2; d2.setSubMul(p2, e20, t.getComponent<2>());
        hkVector4f d0; d0.setSubMul(p0, e01, t.getComponent<0>());

        const hkSimdFloat32 len0 = d0.lengthSquared<3>();
        const hkSimdFloat32 len1 = d1.lengthSquared<3>();
        hkVector4fComparison cmp01 = len0.less(len1);
        hkVector4f bestD;
        bestD.setSelect(cmp01, d0, d1);
        const hkSimdFloat32 len2 = d2.lengthSquared<3>();
        const hkSimdFloat32 lenBest = bestD.lengthSquared<3>();
        hkVector4fComparison cmp2 = lenBest.less(len2);
        bestD.setSelect(cmp2, bestD, d2);
        closestPoint.setSub(p, bestD);
    }
}

static __forceinline bool sphereVsTriangleStep(
    const hkTransformf& curBToA,
    const hkcdVertex* queryVerts,
    const hkcdVertex* targetVerts,
    const hkSimdFloat32& zero,
    const hkSimdFloat32& combinedRadius,
    const hkSimdFloat32& radB,
    hkSimdFloat32& bestFrac,
    hkVector4f& hitPos,
    hkVector4f& hitNormal)
{
    hkVector4f b0; b0.setMul(curBToA.getColumn<0>(), queryVerts[0].getComponent<0>());
    hkVector4f b1; b1.setMul(curBToA.getColumn<1>(), queryVerts[0].getComponent<1>());
    hkVector4f b2; b2.setMul(curBToA.getColumn<2>(), queryVerts[0].getComponent<2>());
    hkVector4f p;
    p.setAdd(b0, b1);
    p.add(b2);
    p.add(curBToA.getTranslation());
    hkVector4f closestPoint;
    closestPointOnTriangleRef(p, targetVerts, closestPoint, zero);
    hkVector4f normalInA;
    normalInA.setSub(p, closestPoint);
    const hkSimdFloat32 len2 = normalInA.lengthSquared<3>();
    const hkSimdFloat32 lenInv = rsqrt23SetZero(len2);
    normalInA.mul(lenInv);
    const hkSimdFloat32 rawDist = len2 * lenInv;
    hkSimdFloat32 dist;
    dist.setSub(rawDist, combinedRadius);
    if (dist >= bestFrac) {
        return false;
    }
    hitPos.setAddMul(closestPoint, normalInA, radB);
    hitNormal = normalInA;
    bestFrac = dist;
    return true;
}

static __forceinline void loadBothRadiiSwapOrder(
    hkFloat32 t, hkFloat32 q,
    hkSimdFloat32& combined, hkSimdFloat32& radB)
{
    __m128 tb = _mm_load_ss(&t);
    __m128 qa = _mm_load_ss(&q);
    qa = _mm_shuffle_ps(qa, qa, 0);
    tb = _mm_shuffle_ps(tb, tb, 0);
    radB.m_real = tb;
    combined.m_real = _mm_add_ps(qa, tb);
}

static __forceinline hkSimdFloat32 byvalFromFloat(hkFloat32 val)
{
    return hkSimdFloat32::fromFloat(val);
}

static __forceinline hkSimdFloat32 simdFromFloatVal(hkFloat32 val)
{
    hkSimdFloat32 r;
    r.m_real = _mm_set1_ps(val);
    return r;
}

static __forceinline const hkcdVertex* scaleVerticesPtr(
    const hkcdVertex* srcVerts,
    int numVerts,
    const hknpShapeQueryInfo& info)
{
    hkcdVertex* dst = hkAllocateStack<hkcdVertex>(numVerts);
    const hkcdVertex* src = srcVerts;
    hkInt64 n = numVerts;
    if (numVerts > 0) {
        hkInt64 diff = reinterpret_cast<const char*>(dst) - reinterpret_cast<const char*>(src);
        do {
            const __m128 sc = _mm_load_ps(reinterpret_cast<const float*>(&info.m_scale));
            const hkcdVertex cur = *src;
            hkVector4f v;
            v.m_quad = _mm_mul_ps(sc, cur.m_quad);
            v.add(info.m_offset);
            reinterpret_cast<hkcdVertex*>(const_cast<char*>(reinterpret_cast<const char*>(src) + diff))->setXYZ_W(v, cur);
            ++src;
            --n;
        } while (n != 0);
    }
    return dst;
}

static __forceinline void freeScaledVertices(
    const hkcdVertex* verts,
    int numVerts,
    const hknpShapeQueryInfo& info)
{
    if (info.m_isScaled) {
        hkDeallocateStack<hkcdVertex>(const_cast<hkcdVertex*>(verts), numVerts);
    }
}

static __forceinline void fillCollisionResult(
    hknpCollisionResult& hit,
    const hkVector4f& posLocal,
    const hkVector4f& normalLocal,
    hkSimdFloat32Parameter fraction,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpConvexShape* targetShape,
    const hknpQueryFilterData& targetFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    hkUint64 queryType)
{
    (void)targetShape;
    hit.m_queryType = queryType;
    hit.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld, posLocal);
    hit.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), normalLocal);
    hit.m_fraction = fraction.getReal();
    {
        const hknpBodyId& qBodyId = queryShapeInfo.m_body ? queryShapeInfo.m_body->getId() : hknpBodyId(0x7fffffff);
        hit.m_queryBodyInfo.m_bodyId = qBodyId;
    }
    hit.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
    hit.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
    hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
    hit.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;
    {
        const hknpBodyId& tBodyId = targetShapeInfo.m_body ? targetShapeInfo.m_body->getId() : hknpBodyId(0x7fffffff);
        hit.m_hitBodyInfo.m_bodyId = tBodyId;
    }
    hit.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
    hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
    hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
    hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
}

// src: PC_PDB_2019 0x140fb22d0
void hknpCastShapeFuncs_castShapeConvex_Explosion(
    hknpCollisionQueryContext* /*queryContext*/,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpConvexShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool /*queryAndTargetSwapped*/,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    bool hitFound = false;
    const hknpConvexShape* queryShape = query.m_shape;
    hkTransformf curBToA = queryToTarget;
    hkSimdFloat32 bestFrac = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    const hkcdVertex* queryVerts = queryShape->getVertices();
    int numTargetVerts = targetShape->m_numVertices;
    hkSimdFloat32 frac; frac.setZero();
    hkSimdFloat32 maxPen = byvalFromFloat(query.m_maxExtraPenetration);
    hkFloat32 targetRadius = targetShape->m_convexRadius;
    int numQueryVerts = queryShape->m_numVertices;
    hkVector4f hitNormal; hitNormal.setZero();
    hkSimdFloat32 zero; zero.setZero();
    hkFloat32 queryRadius = queryShape->m_convexRadius;
    hkVector4f hitPos; hitPos.setZero();
    const hkcdVertex* targetVerts = targetShape->getVertices();
    hkSimdFloat32 startThresh = byvalFromFloat(query.m_startFraction);
    if (queryShapeInfo.m_isScaled) {
        queryVerts = scaleVerticesPtr(queryVerts, numQueryVerts, queryShapeInfo);
        queryRadius = queryShapeInfo.m_scaledRadius;
    }
    if (targetShapeInfo.m_isScaled) {
        targetVerts = scaleVerticesPtr(targetVerts, numTargetVerts, targetShapeInfo);
        targetRadius = targetShapeInfo.m_scaledRadius;
    }

    int iter = 0;
    hkSimdFloat32 radB, combinedRadius;
    loadBothRadiiSwapOrder(targetRadius, queryRadius, combinedRadius, radB);

    do {
        if (numQueryVerts == 1 && numTargetVerts == 3) {
            if (!sphereVsTriangleStep(curBToA, queryVerts, targetVerts, zero, combinedRadius, radB, bestFrac, hitPos, hitNormal)) {
                break;
            }
        } else {
            hkcdGsk::GetClosestPointInput input;
            input.m_maxDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
            input.m_aTb = curBToA;
            input.m_enableGjk = 1;
            input.m_tolerance = 1.4f;

            hkcdGsk::Cache cache;
            *reinterpret_cast<hkUint32*>(cache.m_data) = 0;
            cache.m_gskFlags = 0x41;

            hkcdGsk::GetClosestPointOutput result;
            hkcdGsk::GetClosestPointStatus st = hkcdGsk::getClosestPoint(
                targetVerts, numTargetVerts,
                queryVerts, numQueryVerts,
                input, &cache, result);
            hkSimdFloat32 dist;
            dist.setSub(result.m_distance, combinedRadius);
            if (st > 4 || dist >= bestFrac) {
                break;
            }
            hitPos.setSubMul(result.m_closestPointOnA, result.m_normalInA, radB);
            hitNormal.setNeg<4>(result.m_normalInA);
            bestFrac = dist;
        }

        hkSimdFloat32 accuracy = byvalFromFloat(query.m_accuracy);
        hkSimdFloat32 distWithAcc;
        distWithAcc.setAdd(bestFrac, accuracy);

        if (iter == 0 && startCollector != 0 && bestFrac <= startThresh) {
            hknpCollisionResult hit;
            fillCollisionResult(
                hit, hitPos, hitNormal, bestFrac,
                query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, 4);
            startCollector->addHit(hit);
        }

        if (distWithAcc <= maxPen) {
            hitFound = true;
            break;
        }
        curBToA.getTranslation() = query.m_ray;
        hkSimdFloat32 proj = curBToA.getTranslation().dot3(hitNormal);
        if (proj >= zero) {
            break;
        }
        hkSimdFloat32 step;
        step.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(distWithAcc, proj);
        hkSimdFloat32 nextFrac;
        nextFrac.setSub(frac, step);
        if (nextFrac > collector->m_earlyOutThreshold) {
            break;
        }
        curBToA.getTranslation().mul(nextFrac);
        curBToA.getTranslation().add(queryToTarget.getTranslation());
        frac = nextFrac;
        ++iter;
    } while (iter < 0x100);

    freeScaledVertices(targetVerts, numTargetVerts, targetShapeInfo);
    freeScaledVertices(queryVerts, numQueryVerts, queryShapeInfo);

    if (hitFound) {
        hknpCollisionResult hit;
        fillCollisionResult(
            hit, hitPos, hitNormal, frac,
            query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, 2);
        collector->addHit(hit);
    }
}
}   // namespace ns_hknpCastShapeFuncs_castShapeConvex_Explosion
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x140fb34c0  game/ai/combat/Explosion.cpp:1961
namespace ns_Explosion_lambda_78e2b824_operator_call {
void BSSoundHandle_Stop(void*);
uint8_t BSSoundHandle_IsValid(void*);

uint32_t Explosion_lambda_78e2b824_operator_call(void*, void* arHandle)
{
    if (BSSoundHandle_IsValid(arHandle) != 0) {
        BSSoundHandle_Stop(arHandle);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Explosion_lambda_78e2b824_operator_call

// @f4 0x140fb34f0  game/ai/combat/Explosion.cpp:1965
namespace ns_Explosion_lambda_78e2b824_helper_func_cdecl {
void BSSoundHandle_Stop(void*);
uint8_t BSSoundHandle_IsValid(void*);

uint32_t Explosion_lambda_78e2b824_helper_func_cdecl(void* arHandle)
{
    if (BSSoundHandle_IsValid(arHandle) != 0) {
        BSSoundHandle_Stop(arHandle);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Explosion_lambda_78e2b824_helper_func_cdecl

// @f4 0x140fb3540  game/ai/combat/Explosion.cpp:1974
namespace ns_Explosion_lambda_6b8bcab9_operator_call {
bool BSSoundHandle_IsValid(void* o);
bool BSSoundHandle_IsPlaying(void* o);

struct Closure
{
    char* flag;
    bool Explosion_lambda_6b8bcab9_operator_call(void* o);
};

bool Closure::Explosion_lambda_6b8bcab9_operator_call(void* arHandle)
{
    if (BSSoundHandle_IsValid(arHandle) && !BSSoundHandle_IsPlaying(arHandle))
        *flag = 0;
    return *flag != 0;
}
}   // namespace ns_Explosion_lambda_6b8bcab9_operator_call

// @f4 0x140fb35a0  game/ai/combat/Explosion.cpp:1986
namespace ns_Explosion_lambda_6e39fe28_operator_call {
extern "C" uint64_t BSSoundHandle_GetDuration(void* self);

extern "C" uint32_t Explosion_lambda_6e39fe28_operator_call(void** self, void* arHandle)
{
    uint64_t v = BSSoundHandle_GetDuration(arHandle);
    uint64_t* p = static_cast<uint64_t*>(*self);
    if (v > *p) {
        uint64_t duration = BSSoundHandle_GetDuration(arHandle);
        *static_cast<uint64_t*>(*self) = duration;
    }
    return BSContainer::Continue;
}
}   // namespace ns_Explosion_lambda_6e39fe28_operator_call

// @f4 0x140fb35f0  game/ai/combat/Explosion.cpp:2034
namespace ns_LimbSortFunction {
struct ExplodedLimb
{
    uint64_t unk00, unk08;
    float sortValue;        // 0x10
};

// Sort comparison of the limbs hit by an explosion: smallest value first.
int LimbSortFunction(const ExplodedLimb& arLimb1, const ExplodedLimb& arLimb2)
{
    if (arLimb1.sortValue > arLimb2.sortValue)
        return 1;
    return arLimb2.sortValue > arLimb1.sortValue ? -1 : 0;
}
}   // namespace ns_LimbSortFunction

// @f4 0x140fb3680  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Explosion_lambda_392ac1f4_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool Explosion_lambda_392ac1f4_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_Explosion_lambda_392ac1f4_operator_call

// @f4 0x140fb3700  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Explosion_lambda_36d8fdf2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool Explosion_lambda_36d8fdf2_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_Explosion_lambda_36d8fdf2_operator_call

// @f4 0x140fb3780  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Explosion_lambda_e42b8485_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool Explosion_lambda_e42b8485_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_Explosion_lambda_e42b8485_operator_call

// @f4 0x140fb3810  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Explosion_lambda_072d4706_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool Explosion_lambda_072d4706_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_Explosion_lambda_072d4706_operator_call

// @f4 0x140fb3860  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Explosion_lambda_072d4706_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Explosion_lambda_072d4706_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_Explosion_lambda_072d4706_helper_func_cdecl

// @f4 0x140fb38e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Explosion_lambda_1d098455_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool Explosion_lambda_1d098455_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Explosion_lambda_1d098455_operator_call

// @f4 0x140fb3900  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool Explosion_lambda_1d098455_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x140fb3950  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Explosion_lambda_adc9ff7d_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool Explosion_lambda_adc9ff7d_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_Explosion_lambda_adc9ff7d_operator_call

// @f4 0x140fb39a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Explosion_lambda_adc9ff7d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Explosion_lambda_adc9ff7d_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_Explosion_lambda_adc9ff7d_helper_func_cdecl

// @f4 0x140fb3a60  game/ai/AIProcess.h:1441
namespace ns_Explosion_lambda_17004079_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int Explosion_lambda_17004079_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_Explosion_lambda_17004079_operator_call

// @f4 0x140fb3aa0  game/ai/AIProcess.h:1453
namespace ns_Explosion_lambda_6c9791ba_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int Explosion_lambda_6c9791ba_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_Explosion_lambda_6c9791ba_operator_call

// @f4 0x140fb3ae0  game/ai/AIProcess.h:1441
namespace ns_Explosion_lambda_4249ffbd_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t Explosion_lambda_4249ffbd_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_Explosion_lambda_4249ffbd_operator_call

// @f4 0x140fb3ba0  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_hknpBodyId {

struct ListNode
{
	uint8_t unk00[0x20];
	ListNode* next;
};

struct NodeContainer
{
	void* vtable;
	int32_t count;
	TreeNode* root;
	ListNode* pending;
};

void BSTBTreePolicy_ClearNode_hknpBodyId(NodeContainer* container, TreeNode** root, void* context, bool releaseNodes);
void BSTObjectArenaScrapAlloc_Deallocate(NodeContainer* container, ListNode* node);

// Clears the tree, optionally releases the pending node list, then resets the count.
void BSTBTreePolicy_ClearEachImpl_hknpBodyId(NodeContainer* container, void* arFunctor, bool abFreeMemory)
{
	BSTBTreePolicy_ClearNode_hknpBodyId(container, &container->root, arFunctor, abFreeMemory);
	if (abFreeMemory)
	{
		ListNode* node = container->pending;
		while (node)
		{
			ListNode* current = node;
			node = node->next;
			BSTObjectArenaScrapAlloc_Deallocate(container, current);
		}
	}
	container->count = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_hknpBodyId

// @f4 0x140fb3c00  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_hknpBodyId {
struct Node;

struct Pool {
  unsigned int field_0x00;
  unsigned int field_0x04;
  unsigned int field_0x08;
  unsigned int used_bytes_0x0c;
  unsigned __int64 field_0x10;
  Node* free_head_0x18;
};

struct Node {
  unsigned __int64 field_0x00;
  unsigned __int64 field_0x08;
  unsigned __int64 field_0x10;
  unsigned __int64 field_0x18;
  Node* children_0x20[9];
  unsigned int count_0x68;
};

void BSTObjectArenaScrapAlloc_Deallocate(Pool* pool, Node* node);

// Releases the node held in *slot together with its children.
int BSTBTreePolicy_ClearNode_hknpBodyId(Pool* pool, Node** appNode, void* arFunctor, bool abFreeMemory) {
  Node* node = *appNode;
  if (node != nullptr) {
    unsigned int count = node->count_0x68;
    if (count != 0) {
      Node** cursor = node->children_0x20;
      do {
        BSTBTreePolicy_ClearNode_hknpBodyId(pool, cursor, arFunctor, abFreeMemory);
        ++cursor;
      } while (--count != 0);
      BSTBTreePolicy_ClearNode_hknpBodyId(pool, cursor, arFunctor, abFreeMemory);
    }
    if (abFreeMemory) {
      BSTObjectArenaScrapAlloc_Deallocate(pool, node);
      pool->used_bytes_0x0c -= 8;
      *appNode = nullptr;
      return 0;
    }
    node->children_0x20[0] = pool->free_head_0x18;
    node->count_0x68 = 0;
    pool->free_head_0x18 = node;
    *appNode = nullptr;
    return 0;
  }
  *appNode = nullptr;
  return 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_hknpBodyId

// @f4 0x140fb3d90  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_Manager {

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : iBits(arRhs.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arRhs) : Handle(arRhs) {}
};

namespace Explosion
{
    struct Manager
    {
        struct TransientRefData
        {
            BSPointerHandle<TESObjectREFR> hRef;  // 00
            float fTime;                          // 04

            TransientRefData(const BSPointerHandle<TESObjectREFR>& ahRef, float afTime) : hRef(ahRef), fTime(afTime) {}
        };
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() { return static_cast<T*>(Allocator::data); }

private:
    template <class P0, class P1>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0, P1 aP1)
    {
        T* pItem = GetData() + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i, ++pItem)
            new (pItem) T(aP0, aP1);
    }
};

// src: PC_PDB_2019 0x140fb3d90
template void BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>::ConstructItems<BSPointerHandle<TESObjectREFR>, float>(
    unsigned int aiStartIndex, unsigned int aiCount, BSPointerHandle<TESObjectREFR> aP0, float aP1);
}   // namespace ns_BSTArray_ConstructItems_Manager

// @f4 0x140fb3e50  bscore/bstarrayalg.h:197
namespace ns_Find_ExplodedLimb {
struct Entry { uint8_t unknown0[8]; void* f8; uint8_t unknown10[8]; };
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
struct ExplodedLimb { void* f0; void* f8; };
// Finds the first entry at or after start whose key matches, returning its index or -1.
int Find_Explosion(Arr* arArray, ExplodedLimb* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        Entry* e = (Entry*)((char*)arArray->data + (size_t)i * 24);
        if (e->f8 == arValue->f8)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_ExplodedLimb

// @f4 0x140fb3ea0  bscore/bstarrayalg.h:197
namespace ns_Find_BSPointerHandle_Explosion_BSUntypedPointerHandle_Explosion {
class TESFileArray;
class Explosion : public TESObjectREFR {};
template<unsigned IndexBits, unsigned AgeBits>
struct BSUntypedPointerHandle {
    unsigned value;
};
template<class T, class Handle>
struct BSPointerHandle : Handle {
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { value = other.value; }
};
typedef BSPointerHandle<Explosion, BSUntypedPointerHandle<21,5> > ExplosionHandle;
extern ExplosionHandle BSUntypedPointerHandle_21_5_hNull;
extern ExplosionHandle BSPointerHandleManagerInterface_Explosion_HandleManager_CreateHandle(Explosion* apPtr);

static inline ExplosionHandle GetHandle(Explosion* ptr) {
    if (!(ptr->m_uiRefCount & 0x3ff))
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface_Explosion_HandleManager_CreateHandle(ptr);
}
template<class T, class U> struct ArrayEqualFunctor {
    bool operator()(T handle, U ptr) const {
        return (ptr && GetHandle(ptr).value == handle.value) ||
               (!ptr && handle.value == BSUntypedPointerHandle_21_5_hNull.value);
    }
};
template<class T, class F, class A, class U>
unsigned Find(const BSTArray<T,A>&, const U&, unsigned, const F&);
typedef ArrayEqualFunctor<ExplosionHandle, Explosion*> ExplosionEqual;
template<>
// src: PC_PDB_2019 0x140fb3ea0
unsigned Find<ExplosionHandle, ExplosionEqual, BSTArrayHeapAllocator, Explosion*>(
    const BSTArray<ExplosionHandle,BSTArrayHeapAllocator>& arArray, Explosion* const& arValue,
    unsigned aiStartIndex, const ExplosionEqual& arFunctor)
{
    unsigned found = -1;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == -1; ++i)
        if (arFunctor(static_cast<const ExplosionHandle*>(arArray.data)[i], arValue))
            found = i;
    return found;
}
}   // namespace ns_Find_BSPointerHandle_Explosion_BSUntypedPointerHandle_Explosion

// @f4 0x140fb3f60  bscore/bstarrayalg.h:197
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride4FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result;
}

// @f4 0x140fb3fc0  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_Explosion {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    const T& operator[](unsigned int index) const {
        const T* elements = static_cast<const T*>(this->data);
        return *(index + elements);
    }
};

class TESQuest;
class BGSRefAlias;
class TESPackage;

// src: PC_PDB_2019 BGSRefAliasInstanceData
struct BGSRefAliasInstanceData {
    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    const BSTArray<TESPackage*, BSTArrayHeapAllocator>* pInstancedPackagesA;
};

typedef int CompareAliasInstanceData(const BGSRefAliasInstanceData&, const BGSRefAliasInstanceData&);

// src: PC_PDB_2019 0x140fb3fc0
template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
    const Key& arValue, const Compare& arFunctor);

template <>
unsigned int FindFirstGreaterEqualSorted<BGSRefAliasInstanceData, CompareAliasInstanceData,
    BSTArrayHeapAllocator, BGSRefAliasInstanceData>(
    const BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>& arArray,
    const BGSRefAliasInstanceData& arValue, CompareAliasInstanceData& arFunctor) {
    int match = -1;
    int lower = 0;
    const unsigned int count = arArray.GetSize();
    if (count == 0) {
        match = lower;
    } else {
        int upper = count - 1;
        while (lower <= upper && match == -1) {
            unsigned int middle = lower + ((upper - lower) >> 1);
            int comparison = arFunctor(arValue, arArray[middle]);
            if (comparison > 0) {
                lower = middle + 1;
            } else if (comparison < 0) {
                upper = middle - 1;
            } else {
                match = middle;
            }
        }
        if (match == -1)
            match = lower;
    }

    return match;
}
}   // namespace ns_FindFirstGreaterEqualSorted_Explosion

// @f4 0x140fb4060  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_Explosion_ExplodedLimb_int_bool {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    const T& operator[](unsigned int index) const {
        const T* elements = static_cast<const T*>(this->data);
        return *(index + elements);
    }
};

class ActorValueInfo;

namespace BGSBodyPartDefs {
enum LIMB_ENUM : int;
}

class Explosion {
public:
    // src: PC_PDB_2019 Explosion::ExplodedLimb
    struct ExplodedLimb {
        BGSBodyPartDefs::LIMB_ENUM eLimb;
        const ActorValueInfo* pLimbCondition;
        float fDistance;
    };
};

typedef int CompareExplodedLimbs(const Explosion::ExplodedLimb&, const Explosion::ExplodedLimb&);

// src: PC_PDB_2019 0x140fb4060
template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
    const Key& arValue, const Compare& arFunctor, bool& arbFoundExact);

template <>
unsigned int FindFirstGreaterEqualSorted<Explosion::ExplodedLimb, CompareExplodedLimbs,
    BSTArrayHeapAllocator, Explosion::ExplodedLimb>(
    const BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>& arArray,
    const Explosion::ExplodedLimb& arValue, CompareExplodedLimbs& arFunctor, bool& arbFoundExact) {
    arbFoundExact = false;
    int match = -1;
    int lower = 0;
    const unsigned int count = arArray.GetSize();
    if (count == 0) {
        match = lower;
    } else {
        int upper = count - 1;
        while (lower <= upper && match == -1) {
            unsigned int middle = lower + ((upper - lower) >> 1);
            int comparison = arFunctor(arValue, arArray[middle]);
            if (comparison > 0) {
                lower = middle + 1;
            } else if (comparison < 0) {
                upper = middle - 1;
            } else {
                match = middle;
                arbFoundExact = true;
            }
        }
        if (match == -1)
            match = lower;
    }

    return match;
}
}   // namespace ns_FindFirstGreaterEqualSorted_Explosion_ExplodedLimb_int_bool

// @f4 0x140fb4100  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_6b8bcab9 {
// BSTArray<BSSoundHandle,BSTSmallArrayHeapAllocator<32> >::ForEach<<lambda_6b8bcab96e4a6fe27364a0b74a53b3f9> >
// src: PC_PDB_2019 0x140fb4100
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class BSSoundHandle
{
public:
    bool IsPlaying() const;
    bool BSSoundHandle_IsValid() const; // BSSoundHandle::GetSoundType (bool use)
    unsigned int uiID;
    unsigned int uiFlags;
};

template <unsigned int N> class BSTSmallArrayHeapAllocator
{
public:
    unsigned int uiCapacityAndFlag;
    unsigned int pad04;
    union
    {
        void* pHeap;
        char cBuffer[N];
    };
    void* GetData() { return (uiCapacityAndFlag & 0x80000000) ? cBuffer : pHeap; }
};

template <class T, class A> class Array : public A
{
public:
    unsigned int uiSize; // +0x28
    T* begin() { return uiSize == 0 ? NULL : (T*)A::GetData(); }
    T* end() { return uiSize == 0 ? NULL : (T*)A::GetData() + uiSize; }
    template <class F> BSContainer::ForEachResult ForEach(const F& functor)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (T* it = begin(), *last = end(); it != last; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }
};

struct Lambda
{
    bool* pbAllStopped;
    BSContainer::ForEachResult operator()(BSSoundHandle& arHandle) const
    {
        if (arHandle.BSSoundHandle_IsValid() && !arHandle.IsPlaying())
            *pbAllStopped = false;
        return (BSContainer::ForEachResult)(*pbAllStopped != false);
    }
};

template BSContainer::ForEachResult Array<BSSoundHandle, BSTSmallArrayHeapAllocator<32> >::ForEach<Lambda>(const Lambda&);
}   // namespace ns_BSTArray_ForEach_lambda_6b8bcab9

// @f4 0x140fb41b0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_6e39fe28 {
struct Item
{
    uint64_t BSSoundHandle_GetDuration() const; // the item value

    void* data;
};

// A small array: the items live inline while the top bit of capacity is set.
struct SmallArray
{
    Item* Data() { return (capacity & 0x80000000) ? reinterpret_cast<Item*>(&heap) : heap; }
    Item* begin() { return size == 0 ? NULL : Data(); }
    Item* end() { return size == 0 ? NULL : Data() + size; }

    uint32_t        capacity; // 0x00
    uint32_t        unk04;
    Item* heap;     // 0x08
    uint8_t         unk10[0x18];
    uint32_t        size;     // 0x28
};

// Raises the running maximum to the largest item value; always returns 1.
uint32_t BSTArray_ForEach_lambda_6e39fe28(SmallArray* items, uint64_t** functor)
{
    for (Item& item : *items)
    {
        if (item.BSSoundHandle_GetDuration() > **functor)
        {
            **functor = item.BSSoundHandle_GetDuration();
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_6e39fe28

// @f4 0x140fb4240  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_78e2b824 {
struct SmallArray
{
    uint32_t capacityAndStorage;
    uint32_t unk04;
    union
    {
        void** heapEntries;
        uint64_t inlineStorage[2];
    };
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t count;

    void** begin()
    {
        if (!count)
            return 0;
        if (capacityAndStorage & 0x80000000)
            return (void**)inlineStorage;
        return heapEntries;
    }

    void** end()
    {
        if (!count)
            return 0;
        void** entries;
        if (capacityAndStorage & 0x80000000)
            entries = (void**)inlineStorage;
        else
            entries = heapEntries;
        return entries + count;
    }
};

bool BSSoundHandle_IsValid(void** item);
void BSSoundHandle_Stop(void** item);

int BSTArray_ForEach_lambda_78e2b824(SmallArray* self)
{
    void** it = self->begin();
    void** end = self->end();
    for (; it != end; ++it)
    {
        if (BSSoundHandle_IsValid(it))
            BSSoundHandle_Stop(it);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_78e2b824

// @f4 0x140fb42c0  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_hknpBodyId_PreviousValueInvokedDetect {
struct hknpBodyId {
    uint32_t m_value;
};

struct BTreeNode {
    hknpBodyId entries[8];
    BTreeNode* children[9];
    uint32_t count;
};

struct EntryAccum {
    hknpBodyId entry;
    uint32_t unk04;
    BTreeNode* rightChild;
};

struct PrevValDetect {
    uint64_t unk00;
    uint32_t notFound;
};

struct BTree {
    bool InsertEntry(BTreeNode* node, uint32_t& splitFlag, EntryAccum& outAccum,
                     const hknpBodyId& key, const hknpBodyId& val,
                     PrevValDetect& prevVal, bool failIfPresent);
};

extern "C" {
void BSTBTreePolicy_ShiftRight_hknpBodyId(BTreeNode* node, uint32_t idx, uint32_t count);
BTreeNode* BSTBTreePolicy_NewNode_hknpBodyId(BTree* self);
void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_hknpBodyId(EntryAccum* accum, BTreeNode* node, uint32_t idx);
void BSTBTreePolicy_MoveToNode_hknpBodyId(BTreeNode* dst, uint32_t dstIdx, BTreeNode* src, uint32_t srcIdx, uint32_t count);
}

// src: PC_PDB_2019 0x140fb42c0
bool BTree::InsertEntry(BTreeNode* apNode, uint32_t& aruiHeightModified, EntryAccum& arAccum,
                                  const hknpBodyId& arKey, const hknpBodyId& arValue,
                                  PrevValDetect& arPreviousValue, bool abRequireUnique) {
    uint32_t count = apNode->count;
    uint32_t lo = 0;
    uint32_t hi = count;
    if (count != 0) {
        uint32_t k = arKey.m_value;
        do {
            uint32_t mid = (lo + hi) >> 1;
            if (k <= apNode->entries[mid].m_value) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        } while (lo < hi);
        if (hi < count && apNode->entries[hi].m_value == k) {
            if (!abRequireUnique) {
                arPreviousValue.notFound = 0;
                return true;
            }
            arPreviousValue.notFound = 0;
            return false;
        }
    }

    EntryAccum accum;
    accum.rightChild = 0;
    BTreeNode* child = apNode->children[hi];
    if (child) {
        bool ret = InsertEntry(child, aruiHeightModified, accum, arKey, arValue, arPreviousValue, abRequireUnique);
        if (aruiHeightModified == 0) {
            return ret;
        }
    } else {
        accum.entry.m_value = arKey.m_value;
        aruiHeightModified = 1;
    }

    if (count < 8) {
        BSTBTreePolicy_ShiftRight_hknpBodyId(apNode, hi, count);
        new (&apNode->entries[hi]) hknpBodyId(accum.entry);
        apNode->children[hi + 1] = accum.rightChild;
        apNode->count = count + 1;
        aruiHeightModified = 0;
        return true;
    }

    BTreeNode* newNode = BSTBTreePolicy_NewNode_hknpBodyId(this);
    if (hi < 4) {
        BSTBTreePolicy_EntryAccum_AdoptNodeEntry_hknpBodyId(&arAccum, apNode, 3);
        uint32_t moveCount = 3 - hi;
        if (moveCount != 0) {
            hknpBodyId* ep = &apNode->entries[hi];
            memmove_s(ep + 1, moveCount * sizeof(hknpBodyId),
                      ep, moveCount * sizeof(hknpBodyId));
            memmove_s((apNode->children + 2) + hi, moveCount * sizeof(BTreeNode*),
                      (apNode->children + 1) + hi, moveCount * sizeof(BTreeNode*));
        }
        new (&apNode->entries[hi]) hknpBodyId(accum.entry);
        apNode->children[hi + 1] = accum.rightChild;
        memcpy_s(&newNode->entries[0], 4 * sizeof(hknpBodyId),
                 &apNode->entries[4], 4 * sizeof(hknpBodyId));
        memcpy_s(&newNode->children[1], 4 * sizeof(BTreeNode*),
                 &apNode->children[5], 4 * sizeof(BTreeNode*));
    } else {
        uint32_t rIdx = hi - 4;
        uint32_t copyStart = 0;
        if (rIdx != 0) {
            BSTBTreePolicy_EntryAccum_AdoptNodeEntry_hknpBodyId(&arAccum, apNode, 4);
            uint32_t insIdx = rIdx - 1;
            BSTBTreePolicy_MoveToNode_hknpBodyId(newNode, 0, apNode, 5, insIdx);
            new (&newNode->entries[insIdx]) hknpBodyId(accum.entry);
            newNode->children[insIdx + 1] = accum.rightChild;
            copyStart = rIdx;
        } else {
            arAccum.entry = accum.entry;
            arAccum.rightChild = accum.rightChild;
        }
        if (copyStart < 4) {
            BSTBTreePolicy_MoveToNode_hknpBodyId(newNode, copyStart, apNode, copyStart + 4, 4 - copyStart);
        }
    }
    apNode->count = 4;
    newNode->count = 4;
    newNode->children[0] = arAccum.rightChild;
    arAccum.rightChild = newNode;
    return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_hknpBodyId_PreviousValueInvokedDetect

// @f4 0x140fb45a0  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_hknpBodyId_BSTScrapSet {
// Inserts a key into a B-tree; when the root splits, a new root holding the promoted entry is made.

struct hknpBodyId
{
    uint32_t serialAndIndex;
};

class ScrapHeap;
struct BSTObjectArenaScrapAlloc
{
    void* Allocate(unsigned int size) const;

    ScrapHeap* pScrapHeap;
};

template <class Key>
struct BSTScrapSet
{
    struct Entry
    {
        Key key;
    };
};

template <class Key, class Value, class Entry, class Allocator, unsigned int NodeSize, unsigned int Flags>
class BSTBTreePolicy : public Allocator
{
public:
    // src: reasoned name
    enum
    {
        kMaxEntries = ((NodeSize - sizeof(void*) - sizeof(uint32_t)) / (sizeof(Entry) + sizeof(void*))) & ~1u
    };

    struct Node
    {
        Entry entries[kMaxEntries];
        Node* children[kMaxEntries + 1];
        uint32_t count;
    };

    struct EntryAccum
    {
        EntryAccum() : right(0) {}

        Entry entry;
        Node* right;
    };

    struct NoOpFunctor
    {
    };

    template <class Functor>
    struct PreviousValueInvokedDetect
    {
        PreviousValueInvokedDetect(Functor& f) : functor(f), added(1) {}

        Functor& functor;
        uint32_t added;
    };

private:
    Node* NewNode()
    {
        Node* node = freeList;
        if (node)
        {
            freeList = node->children[0];
        }
        else
        {
            node = static_cast<Node*>(this->Allocate(NodeSize));
            capacity += kMaxEntries;
        }
        node->children[0] = 0;
        node->count = 0;
        return node;
    }

    template <class Functor>
    bool InsertEntry(Node*& root, const Key& key, const Value& value, Functor& functor, bool replace);

    template <class Functor>
    bool InsertEntry(Node* node, unsigned int& promoted, EntryAccum& accum, const Key& key, const Value& value, Functor& functor, bool replace);

    uint32_t size;
    uint32_t capacity;
    Node* root;
    Node* freeList;
};

// src: PC_PDB_2019 0x140fb45a0
template <class Key, class Value, class Entry, class Allocator, unsigned int NodeSize, unsigned int Flags>
template <class Functor>
bool BSTBTreePolicy<Key, Value, Entry, Allocator, NodeSize, Flags>::InsertEntry(Node*& arpNode, const Key& arKey, const Value& arValue, Functor& arPreviousValue, bool abRequireUnique)
{
    EntryAccum accum;
    unsigned int uiheightModified = 0;
    Node* oldRoot = arpNode;
    PreviousValueInvokedDetect<Functor> pvhid(arPreviousValue);
    bool result = InsertEntry(oldRoot, uiheightModified, accum, arKey, arValue, pvhid, abRequireUnique);
    if (uiheightModified)
    {
        Node* newRoot = NewNode();
        newRoot->count = 1;
        newRoot->children[0] = oldRoot;
        new (&newRoot->entries[0]) Entry(accum.entry);
        newRoot->children[1] = accum.right;
        arpNode = newRoot;
    }
    size += pvhid.added;
    return result;
}

typedef BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0> BodyIdTreePolicy;

template bool BodyIdTreePolicy::InsertEntry<BodyIdTreePolicy::NoOpFunctor>(BodyIdTreePolicy::Node*&, const hknpBodyId&, const hknpBodyId&, BodyIdTreePolicy::NoOpFunctor&, bool);
}   // namespace ns_BSTBTreePolicy_InsertEntry_hknpBodyId_BSTScrapSet

// @f4 0x140fb4680  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_hknpBodyId {
extern "C" void *BSTObjectArenaScrapAlloc_Allocate(void *pool, unsigned int size);
extern "C" void BSTBTreePolicy_InsertEntry_hknpBodyId_BSTScrapSet(void *pool, void *slot, unsigned long long a3,
                              unsigned long long a4, unsigned long long a5, bool a6);

// Pool node handed out by the allocator; links via the next pointer.
struct PoolNode {
    char pad_a[0x20];
    PoolNode *next;
    char pad_b[0x40];
    unsigned int state;
};

// Owner holding the active slot and the free list head.
struct SlotPool {
    char pad_a[0xc];
    unsigned int node_count;
    PoolNode *slot;
    PoolNode *free_list;
};

// Acquires the pool slot from the free list or a fresh allocation,
// then forwards the arguments to the per-type handler.
// src: reasoned name
void AcquireSlotAndDispatch(SlotPool *pool, unsigned long long arKey,
                             unsigned long long arValue, unsigned long long arPreviousValue, bool abRequireUnique) {
    if (pool->slot == 0) {
        PoolNode *node = pool->free_list;
        if (node != 0) {
            pool->free_list = node->next;
        } else {
            node = (PoolNode *)BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->node_count += 0x8;
        }
        node->state = 0;
        pool->slot = node;
        node->next = 0;
    }
    BSTBTreePolicy_InsertEntry_hknpBodyId_BSTScrapSet(pool, (void *)&pool->slot, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_hknpBodyId

// @f4 0x140fb4720  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSPointerHandle_Explosion_BSUntypedPointerHandle_21_5_ArrayEqualFunctor {
// src: REASONED reports whether an entry has a matching key.
bool ContainsDwordKeyAt0Stride4(const BSTArrayHeapAllocator* arArray, const uint32_t* arValue) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(arArray + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(arArray->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *arValue) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}
}   // namespace ns_IsInArray_BSPointerHandle_Explosion_BSUntypedPointerHandle_21_5_ArrayEqualFunctor

// @f4 0x140fb4780  bscore/bstarrayalg.h:310
namespace ns_IsInArray_Explosion {
// src: REASONED reports whether an entry has a matching key.
bool ContainsDwordKeyAt0Stride4(const BSTArrayHeapAllocator* arArray, const uint32_t* arValue) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(arArray + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(arArray->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *arValue) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}
}   // namespace ns_IsInArray_Explosion

// @f4 0x140fb47e0  bscore/bstbtree.h:966
namespace ns_BSTBTreePolicy_Search_hknpBodyId {
// src: PC_PDB_2019 0x140fb47e0

// Stand-in declarations for the classes this unit needs; include/ does not define them yet.

// A Havok body identifier: a 32-bit handle.
struct hknpBodyId
{
    unsigned int uiValue;
};

// A set of scrap entries keyed by a handle.
template <typename Key>
struct BSTScrapSet
{
    struct Entry
    {
        unsigned int uiKey;
    };
};

// Arena allocator the B-tree policy derives from.
struct BSTObjectArenaScrapAlloc
{
};

// B-tree policy over a fixed-size node.
template <typename Key, typename Value, typename Entry, typename Alloc, unsigned int uiNodeSize, unsigned int uiFlags>
struct BSTBTreePolicy : Alloc
{
    struct Node
    {
        Entry Entries[8];
        Node* pNodes[9];
        unsigned int uiUsedEntries;
    };

    // Functor that does nothing: Search only reports whether the key is present.
    struct NoOpFunctor
    {
    };

private:
    template <typename Functor>
    static bool Search(Node const* apNode, Key const& arKey, Functor& arFunctor);
};

typedef BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry,
                       BSTObjectArenaScrapAlloc, 128, 0> ScrapBodyBTree;

// Looks a body id up in the B-tree, descending through the child at the lower bound.
template <>
template <>
bool ScrapBodyBTree::Search<ScrapBodyBTree::NoOpFunctor>(ScrapBodyBTree::Node const* apNode,
                                                         hknpBodyId const& arKey,
                                                         ScrapBodyBTree::NoOpFunctor& arFunctor)
{
    ScrapBodyBTree::Node* node = const_cast<ScrapBodyBTree::Node*>(apNode);
    do
    {
        unsigned int count = node->uiUsedEntries;
        unsigned int low = 0;
        unsigned int index = node->uiUsedEntries;
        if (count != 0)
        {
            unsigned int target = arKey.uiValue;
            while (low < index)
            {
                unsigned int mid = (low + index) / 2;
                if (target <= node->Entries[mid].uiKey)
                    index = mid;
                else
                    low = mid + 1;
            }
            if (index < count && node->Entries[index].uiKey == target)
                return true;
        }
        node = node->pNodes[index];
    } while (node);
    return false;
}
}   // namespace ns_BSTBTreePolicy_Search_hknpBodyId

// @f4 0x140fb4860  bscore/bstbtree.h:251
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_hknpBodyId(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_hknpBodyId_NoOpFunctor(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot_hknpBodyId(a, b, c, d, false);
}

// @f4 0x140fb4880  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_Explosion {
class SortedArray;
struct ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry& left, const ArrayEntry& right);

extern int32_t FindFirstGreaterEqualSorted_Explosion(const SortedArray* entries, const ArrayEntry& entry, EntryCompare compare);
extern void BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_Insert(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_Explosion(SortedArray* arArray, const ArrayEntry& arValue, EntryCompare arFunctor)
{
    const int32_t index = FindFirstGreaterEqualSorted_Explosion(arArray, arValue, arFunctor);
    if (index != -1)
        BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_Insert(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_Explosion

// @f4 0x140fb48c0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_306420c5 {
struct NiAVObject;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    NiAVObject* (*getOwner)(NiAVObject* self);
    void* slots_28_c7[20];
    void* (*queryChild)(NiAVObject* self);
};

struct NiAVObject {
    NodeVtable* vtable;
    char pad_08[0xf8];
    NiAVObject* m_spCollisionObject;
    char pad_108[0x20];
    NiAVObject** items;
    char pad_130[2];
    unsigned short itemCount;
};

int Explosion_lambda_306420c5_operator_call(Context* context, NiAVObject* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_306420c5(NiAVObject* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        NiAVObject* child = apAVObject->m_spCollisionObject;
        if (child && child->vtable->queryChild(child)) {
            result = Explosion_lambda_306420c5_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            NiAVObject* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    NiAVObject* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_306420c5(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_306420c5

// @f4 0x140fb49a0  bssystem/BSTSmartPointer.h:91
namespace ns_TryAtomicUpdate_ActorCause {
extern "C" void ActorCause_DecRefCount(void* self);

struct Cls {
    uint8_t unk00[0x14];
    volatile long refCount;
};

extern "C" bool TryAtomicUpdate_ActorCause(void** apTarget, void** apSource, void** apWitness)
{
    Cls* rdi = static_cast<Cls*>(*apSource);
    if (rdi != nullptr) {
        _InterlockedIncrement(&rdi->refCount);
    }
    Cls* rbx = static_cast<Cls*>(*apTarget);
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
    }
    bool sil = false;
    void** r14 = apWitness;
    Cls* rax = static_cast<Cls*>(
        _InterlockedCompareExchangePointer(apTarget, rdi, rbx));
    Cls* rcx = static_cast<Cls*>(*r14);
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        *r14 = rax;
        if (rcx != nullptr) {
            ActorCause_DecRefCount(rcx);
        }
    }
    if (*r14 == rbx) {
        if (rbx != rdi) {
            if (rdi != nullptr) {
                _InterlockedIncrement(&rdi->refCount);
            }
            if (rbx != nullptr) {
                ActorCause_DecRefCount(rbx);
            }
        }
        sil = true;
    }
    if (rbx != nullptr) {
        ActorCause_DecRefCount(rbx);
    }
    if (rdi != nullptr) {
        ActorCause_DecRefCount(rdi);
    }
    return sil;
}
}   // namespace ns_TryAtomicUpdate_ActorCause

// @f4 0x140fb4a50  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_Explosion {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransformf
{
    hkVector4 m_rotation;
    hkVector4 m_rotation_m_col1;
    hkVector4 m_rotation_m_col2;
    hkVector4 m_translation;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

void hknpClosestPointFuncs_compoundVsShape_Explosion(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransformf* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_Explosion(CollisionDetector* queryContext, const CollisionQuery* query, void* queryShapeInfo, void* targetShape,
                   const QueryFilterData* targetShapeFilterData, void* targetShapeInfo, const hkTransformf* queryToTarget,
                   bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hkTransformf targetToQuery;
    __m128 c0 = queryToTarget->m_rotation.m_quad;
    __m128 c1 = queryToTarget->m_rotation_m_col1.m_quad;
    __m128 c2 = queryToTarget->m_rotation_m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_rotation.m_quad = c0;
    targetToQuery.m_rotation_m_col1.m_quad = c1;
    targetToQuery.m_rotation_m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShape;
    flippedQuery.filterData.materialId = targetShapeFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetShapeFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetShapeFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(queryContext->shapeA, queryContext->shapeB);

    hknpClosestPointFuncs_compoundVsShape_Explosion(queryContext, &flippedQuery, targetShapeInfo, query->shapeInfo, &query->filterData,
                  queryShapeInfo, &targetToQuery, !queryAndTargetSwapped, &flippedCollector);

    std::swap(queryContext->shapeA, queryContext->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_Explosion

// @f4 0x140fb4ca0  bscore/BSTArray.inl:43
namespace ns_BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_ctor

// @f4 0x140fb4cc0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_ctor {
void BSTArrayBase_ctor(void*);

void* BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace ns_BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_ctor

// @f4 0x140fb4cf0  bscore/bstbtree.h:1214
namespace ns_BSTBTree_ctor_hknpBodyId_uint {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTree_ctor_hknpBodyId_uint(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace ns_BSTBTree_ctor_hknpBodyId_uint

// @f4 0x140fb4d40  bscore/bstbtree.h:227
namespace ns_BSTBTreePolicy_ctor_hknpBodyId_uint {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTreePolicy_ctor_hknpBodyId_uint(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace ns_BSTBTreePolicy_ctor_hknpBodyId_uint

// @f4 0x140fb4d90  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_hknpBodyId_BSTBTreePolicy_BSTScrapSet_Entry_BSTObjectArenaScrapAlloc_128_0_uint {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTHashMapBase_ctor_hknpBodyId_BSTBTreePolicy_BSTScrapSet_Entry_BSTObjectArenaScrapAlloc_128_0_uint(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace ns_BSTHashMapBase_ctor_hknpBodyId_BSTBTreePolicy_BSTScrapSet_Entry_BSTObjectArenaScrapAlloc_128_0_uint

// @f4 0x140fb4de0  bscore/bstscrapset.h:49
namespace ns_BSTScrapSet_hknpBodyId_ctor_uint {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTScrapSet_hknpBodyId_ctor(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace ns_BSTScrapSet_hknpBodyId_ctor_uint

// @f4 0x140fb4e30  bscore/BSTSmallArray.inl:129
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_BSSoundHandle_4_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}

// @f4 0x140fb4f40  game/ai/combat/Explosion.cpp:2095
#pragma push_macro("g_vectorfConstants")
namespace ns_ExplosionClosestHitCollector_ctor {
#define g_vectorfConstants g_vectorfConstants_2

typedef hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
    BodyId;
typedef hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>
    MaterialId;
struct hknpCollisionResult {
  struct BodyInfo {
    BodyId m_bodyId;
    MaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
    __forceinline void reset() {
      m_bodyId = BodyId::invalid();
      m_shapeKey = 0xffffffff;
      m_shapeMaterialId = MaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
  };
  hkVector4f m_position, m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo, m_hitBodyInfo;
  unsigned m_queryType, m_hitResult;
  __forceinline void reset() {
    m_queryType = 0;
    m_hitResult = 0;
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.reset();
    m_hitBodyInfo.reset();
  }
};
struct CollectorMethods;
extern const CollectorMethods hknpCollisionQueryCollector_vftable;
extern const CollectorMethods hknpClosestHitCollector_vftable;
class hknpCollisionQueryCollector {
protected:
  const CollectorMethods *methods;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
  hknpCollisionQueryCollector()
      : methods(&hknpCollisionQueryCollector_vftable), m_hints(0),
        m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}
};
class hknpClosestHitCollector : public hknpCollisionQueryCollector {
protected:
  hknpCollisionResult m_hit;
  hkBool m_hasHit;
  __forceinline hknpClosestHitCollector() {
    methods = &hknpClosestHitCollector_vftable;
    m_hit.reset();
    reset();
  }
  __forceinline void reset() {
    m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    m_hit.reset();
    m_hasHit = false;
  }
};

struct BSPointerHandle {
    unsigned handle;
    BSPointerHandle(const BSPointerHandle &aOther) : handle(aOther.handle) {}
};
extern const BSPointerHandle BSUntypedPointerHandle_21_5_hNull;

class Explosion {
public:
    char pad000[0x590];
    BSPointerHandle hOwner;
};

struct SmartPtr;
bool ResolveHandle(const unsigned *, SmartPtr &);
struct SmartPtr {
    TESObjectREFR *p;
    __forceinline SmartPtr(BSPointerHandle ahHandle) : p(0) { ResolveHandle(&ahHandle.handle, *this); }
    ~SmartPtr() { if (p) p->DecRefCount(); }
};

class hknpBSWorld;
extern const CollectorMethods ExplosionClosestHitCollector_vftable;

class ExplosionClosestHitCollector : public hknpClosestHitCollector {
public:
    ExplosionClosestHitCollector(const Explosion *apExplosion, const hknpBSWorld &arWorld);
    const Explosion *pExplosion;
    const TESObjectREFR *pExplosionOwner;
    const hknpBSWorld &rWorld;
};

// src: PC_PDB_2019 0x140fb4f40
ExplosionClosestHitCollector::ExplosionClosestHitCollector(const Explosion *apExplosion, const hknpBSWorld &arWorld)
    : pExplosion(apExplosion), rWorld(arWorld) {
    methods = &ExplosionClosestHitCollector_vftable;
    SmartPtr spOwner(apExplosion ? BSPointerHandle(apExplosion->hOwner) : BSPointerHandle(BSUntypedPointerHandle_21_5_hNull));
    pExplosionOwner = spOwner.p;
}
}   // namespace ns_ExplosionClosestHitCollector_ctor
#pragma pop_macro("g_vectorfConstants")

// @f4 0x140fb50a0  game/ai/combat/Explosion.h:169
namespace ns_Explosion_ExplosionTarget_ctor {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    LocalBSTArray() throw() {}
};

template <uint32_t A, uint32_t B> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() throw() : uiHandle(0) {}
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H
{
};

class Explosion
{
public:
    struct ExplodedLimb { char pad[0x10]; };
    class ExplosionTarget
    {
    public:
        ExplosionTarget();

        BSPointerHandle<TESObjectREFR> hRef;                    // 0x00
        uint32_t uiFlags;                                       // 0x04
        float fHitFromExplosionSqrLen;                          // 0x08
        LocalBSTArray<ExplodedLimb> LimbArray;             // 0x10
    };
};

// src: PC_PDB_2019 0x140fb50a0
Explosion::ExplosionTarget::ExplosionTarget()
: uiFlags(0), fHitFromExplosionSqrLen(FLT_MAX)
{
}
}   // namespace ns_Explosion_ExplosionTarget_ctor

// @f4 0x140fb5110  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_Explosion_ExplosionTarget_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_Explosion_ExplosionTarget_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_Explosion_ExplosionTarget_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_Explosion_ExplosionTarget_dtor

// @f4 0x140fb51b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_dtor {
struct Explosion_ExplodedLimb;  // Explosion::ExplodedLimb
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>
struct Explosion_ExplodedLimbArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Explosion_ExplodedLimbArray::BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_dtor

// @f4 0x140fb51f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_dtor {
// BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray::BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_dtor

// @f4 0x140fb5240  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_hknpBodyId {
struct Node {
    uint8_t unk00[0x20];
    union {
        void* children[9];
        Node* next;
    };
    uint32_t count;
};

struct Tree;
extern "C" void BSTBTreePolicy_ClearNode_hknpBodyId(Tree* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree* self);

struct Tree {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node* root;
    Node* freeList;

    void BSTBTreePolicy_dtor_hknpBodyId();
};

void Tree::BSTBTreePolicy_dtor_hknpBodyId() {
    Node* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode_hknpBodyId(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode_hknpBodyId(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 8;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node* cur = freeList; cur != nullptr; ) {
        Node* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTBTreePolicy_dtor_hknpBodyId

// @f4 0x140fb5320
namespace ns_BSTSmallArray_BSSoundHandle_4_dtor {
// BSTSmallArray_BSSoundHandle_4_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_BSSoundHandle_4_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray::BSTSmallArray_BSSoundHandle_4_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_BSSoundHandle_4_dtor

// @f4 0x140fb53e0
namespace ns_Explosion_ExplosionTarget_dtor {
struct Array {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};
struct ExplosionTarget {
    char pad00[0x10];
    Array LimbArray;  // 10
};
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Frees the array's block, then runs the base and allocator destructors.
inline void DestroyArray(Array* array)
{
    if (array->allocator.data) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Destroys the array at +0x10.
void Explosion_ExplosionTarget_dtor(ExplosionTarget* object)
{
    DestroyArray(&object->LimbArray);
}
}   // namespace ns_Explosion_ExplosionTarget_dtor

// @f4 0x140fb5430  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_ActorCause {
// A reference-counted object with its count at +0x14; ActorCause_DecRefCount drops one reference to it.
struct CountedObject
{
	void*         m_unk00;     // 00
	unsigned int  m_unk08;     // 08
	unsigned int  m_unk0C;     // 0C
	unsigned int  m_unk10;     // 10
	volatile long m_refCount;  // 14
};

void ActorCause_DecRefCount(CountedObject* a_object);

// A counted pointer to such an object.
struct CountedPointer
{
	CountedObject* m_object;  // 00

	CountedPointer& BSTSmartPointer_operator_assign_ActorCause(CountedObject* a_object);
};

// Assigns a new object: takes a reference to it, stores it and drops the reference to the old one.
CountedPointer& CountedPointer::BSTSmartPointer_operator_assign_ActorCause(CountedObject* apRhs)
{
	CountedObject* old = m_object;
	if (apRhs != old) {
		if (apRhs) {
			_InterlockedIncrement(&apRhs->m_refCount);
		}
		m_object = apRhs;
		if (old) {
			ActorCause_DecRefCount(old);
		}
	}
	return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_ActorCause

// @f4 0x140fb5550  bscore/bstarrayalg.h:184
namespace ns_ArrayEqualFunctor_operator_call_Explosion {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// The part of a handle-bearing object this comparison inspects.  src: reasoned
// name (BSHandleRefObject and its handle word)
struct HandleRefObject {
    unsigned char pad00[0x28];
    uint32_t handleBits;             // 0x28
};

// The handle value that means "no object".  src: modded community
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull_address;

// Gets the object's handle, creating one when it does not have it yet.
// src: reasoned name (handle get-or-create)
extern "C" void BSPointerHandleManagerInterface_Explosion_HandleManager_CreateHandle(uint32_t* apHandle, HandleRefObject* apObject);

// Compares a stored handle with the handle of the given object.  src: reasoned
// name (handle equality test)
// ArrayEqualFunctor<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >,Explosion * __ptr64>::operator() in the 2019 PC symbols; placeholder name kept (unspellable name (lambda/anonymous/operator): ArrayEqualFunctor<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >)
bool ArrayEqualFunctor_operator_call_Explosion(void* unused, const uint32_t* value, HandleRefObject** arTwo)
{
    (void)unused;

    uint32_t stored = *value;
    HandleRefObject* object = *arTwo;

    if (object) {
        uint32_t handle;
        if ((object->handleBits & 0x3ff) == 0)
            handle = BSUntypedPointerHandle_21_5_hNull_address;
        else
            BSPointerHandleManagerInterface_Explosion_HandleManager_CreateHandle(&handle, object);

        if (handle == stored)
            goto pass;
    } else if (stored == BSUntypedPointerHandle_21_5_hNull_address) {
        // A null object only matches the "no object" handle.
        goto pass;
    }

    return false;

pass:
    return true;
}
}   // namespace ns_ArrayEqualFunctor_operator_call_Explosion

// @f4 0x140fb55c4
namespace ns_Explosion_vector_deleting_dtor {
struct ExplosionPrimaryBase {
    virtual ~ExplosionPrimaryBase();
    char pad[0x18];
};

struct ExplosionSecondaryBase {
    virtual ~ExplosionSecondaryBase();
};

class Explosion : public ExplosionPrimaryBase, public ExplosionSecondaryBase {
public:
    // src: RTTI 0x140fb55c4
    virtual ~Explosion();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Explosion>();
}   // namespace ns_Explosion_vector_deleting_dtor

// @f4 0x140fb55d0
namespace ns_Explosion_vector_deleting_dtor_2 {
struct ExplosionPrimaryBase {
    virtual ~ExplosionPrimaryBase();
    char pad[0x28];
};

struct ExplosionSecondaryBase {
    virtual ~ExplosionSecondaryBase();
};

class Explosion : public ExplosionPrimaryBase, public ExplosionSecondaryBase {
public:
    // src: RTTI 0x140fb55d0
    virtual ~Explosion();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Explosion>();
}   // namespace ns_Explosion_vector_deleting_dtor_2

// @f4 0x140fb55dc
namespace ns_Explosion_vector_deleting_dtor_3 {
struct ExplosionPrimaryBase {
    virtual ~ExplosionPrimaryBase();
    char pad[0x30];
};

struct ExplosionSecondaryBase {
    virtual ~ExplosionSecondaryBase();
};

class Explosion : public ExplosionPrimaryBase, public ExplosionSecondaryBase {
public:
    // src: RTTI 0x140fb55dc
    virtual ~Explosion();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Explosion>();
}   // namespace ns_Explosion_vector_deleting_dtor_3

// @f4 0x140fb55e8
namespace ns_Explosion_vector_deleting_dtor_4 {
struct ExplosionPrimaryBase {
    virtual ~ExplosionPrimaryBase();
    char pad[0x38];
};

struct ExplosionSecondaryBase {
    virtual ~ExplosionSecondaryBase();
};

class Explosion : public ExplosionPrimaryBase, public ExplosionSecondaryBase {
public:
    // src: RTTI 0x140fb55e8
    virtual ~Explosion();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Explosion>();
}   // namespace ns_Explosion_vector_deleting_dtor_4

// @f4 0x140fb55f4
namespace ns_Explosion_vector_deleting_dtor_5 {
struct ExplosionPrimaryBase {
    virtual ~ExplosionPrimaryBase();
    char pad[0x40];
};

struct ExplosionSecondaryBase {
    virtual ~ExplosionSecondaryBase();
};

class Explosion : public ExplosionPrimaryBase, public ExplosionSecondaryBase {
public:
    // src: RTTI 0x140fb55f4
    virtual ~Explosion();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Explosion>();
}   // namespace ns_Explosion_vector_deleting_dtor_5

// @f4 0x140fb5600
namespace ns_Explosion_vector_deleting_dtor_6 {
struct ExplosionPrimaryBase {
    virtual ~ExplosionPrimaryBase();
    char pad[0x48];
};

struct ExplosionSecondaryBase {
    virtual ~ExplosionSecondaryBase();
};

class Explosion : public ExplosionPrimaryBase, public ExplosionSecondaryBase {
public:
    // src: RTTI 0x140fb5600
    virtual ~Explosion();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Explosion>();
}   // namespace ns_Explosion_vector_deleting_dtor_6

// @f4 0x140fb560c
namespace ns_Explosion_vector_deleting_dtor_7 {
struct ExplosionPrimaryBase {
    virtual ~ExplosionPrimaryBase();
    char pad[0x50];
};

struct ExplosionSecondaryBase {
    virtual ~ExplosionSecondaryBase();
};

class Explosion : public ExplosionPrimaryBase, public ExplosionSecondaryBase {
public:
    // src: RTTI 0x140fb560c
    virtual ~Explosion();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Explosion>();
}   // namespace ns_Explosion_vector_deleting_dtor_7

// @f4 0x140fb5620
namespace ns_BSSimpleList_Explosion_ExplosionTarget_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSSimpleList_Explosion_ExplosionTarget_RemoveAll(void*, int, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSSimpleList_Explosion_ExplosionTarget_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSSimpleList_Explosion_ExplosionTarget_RemoveAll(apArg1, 0, 0);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSSimpleList_Explosion_ExplosionTarget_scalar_deleting_dtor

// @f4 0x140fb5680
namespace ns_ConcreteExplosionFactory_Explosion_0_scalar_deleting_dtor {
// src: PC_PDB_2019 0x140fb5680
// Game/AI/Combat/Explosion.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class Explosion;
class IExplosionFactory;

// In Explosion.cpp these two are file statics; they are declared here by their placeholders so the
// relocations resolve. A file static cannot be aliased by a store through the object pointer, which
// the __restrict on the destructor's object pointer below stands in for.
extern bool bExplosionFactoriesInitialized;                   // bExplosionFactoriesInitialized
extern IExplosionFactory* pExplosionFactoriesA[2];  // pExplosionFactoriesA (0 Explosion, 1 ChainExplosion)

class IExplosionFactory
{
public:
    virtual ~IExplosionFactory() {}

    static void InitFactories()
    {
        if (!bExplosionFactoriesInitialized)
        {
            bExplosionFactoriesInitialized = true;
            memset(pExplosionFactoriesA, 0, sizeof(pExplosionFactoriesA));
        }
    }

    static void UnregisterFactory(unsigned char cType)
    {
        InitFactories();
        pExplosionFactoriesA[cType] = 0;
    }
};

template <class T, unsigned char TYPE>
class ConcreteExplosionFactory : public IExplosionFactory
{
public:
    virtual ~ConcreteExplosionFactory() { UnregisterFactory(TYPE); }
};

// ConcreteExplosionFactory<Explosion,0>::`scalar deleting destructor'
void* ConcreteExplosionFactory_Explosion_0_scalar_deleting_dtor(ConcreteExplosionFactory<Explosion, 0>* __restrict p, unsigned int uiFlags)
{
    p->ConcreteExplosionFactory<Explosion, 0>::~ConcreteExplosionFactory();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace ns_ConcreteExplosionFactory_Explosion_0_scalar_deleting_dtor

// @f4 0x140fb5710
namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_hknpBodyId {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_dtor_hknpBodyId(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_hknpBodyId

// @f4 0x140fb5760
namespace ns_Explosion_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Explosion;

void Explosion_dtor(Explosion* object);  // Explosion's destructor

// src: RTTI (slot 0 of Explosion's vtable, .?AVExplosion@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(Explosion* object, unsigned int flags)
{
    Explosion_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, true);
    }
    return object;
}
}   // namespace ns_Explosion_scalar_deleting_dtor

// @f4 0x140fb57c0
namespace ns_ExplosionClosestHitCollector_scalar_deleting_dtor {
// Target: the hkBaseObject constructor at 0x140fb57c0 (ExplosionClosestHitCollector's
// base subobject).  src: RTTI (??_7hkBaseObject@@6B@) and the Havok hkBaseObject
// construction pattern.  The constructor installs its vtable, then registers this
// object with the thread-local memory tracker when the finish-loaded flag is set.

extern "C" {
extern int hkMemoryRouter_s_memoryRouter;
__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
}

// Thread-local memory tracker reached through TlsGetValue's slot.
struct hkMemoryAllocator {
    virtual void trackerSlot0();
    virtual void trackerSlot1();
    virtual void registerObject(void* object, unsigned long long size);
};

struct HavokThreadMemory {
    unsigned char gap00[0x58];
    hkMemoryAllocator* tracker;
};

// src: RTTI
struct hkBaseObject {
    virtual void hkBaseVirtual();

    hkBaseObject(bool registerWithTracker);
};

hkBaseObject::hkBaseObject(bool registerWithTracker)
{
    if (registerWithTracker & 1) {
        HavokThreadMemory* threadMemory = (HavokThreadMemory*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        threadMemory->tracker->registerObject(this, 0x90);
    }
}
}   // namespace ns_ExplosionClosestHitCollector_scalar_deleting_dtor

// @f4 0x140fb5800
namespace ns_Explosion_ExplosionTarget_scalar_deleting_dtor {
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct ItemArray : BSTArrayHeapAllocator {
    BSTArrayBase items;

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct ExplosionTarget {
    uint64_t unk00;
    uint64_t unk08;
    ItemArray items;
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);

ExplosionTarget* Explosion_ExplosionTarget_scalar_deleting_dtor(ExplosionTarget* object, int flags)
{
    object->items.Destroy();

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(object, false);
    }

    return object;
}
}   // namespace ns_Explosion_ExplosionTarget_scalar_deleting_dtor

// @f4 0x140fb5990  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_Explosion_ExplosionTarget_AddHead {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_Explosion_ExplosionTarget_AddHead(ValueChainNode* head, void** item, ValueChainNode* (*apAllocateFn)(void* value, void* apArg),
                   void* apArg)
{
    void* value = *item;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (apAllocateFn != 0) {
        node = apAllocateFn(head->value, apArg);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *item;
}
}   // namespace ns_BSSimpleList_Explosion_ExplosionTarget_AddHead

// @f4 0x140fb5af0  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_hknpBodyId {
struct StateResource;

struct IndexedState
{
    uint32_t values[8];
    StateResource* resources[9];
};

struct SelectedState
{
    uint32_t value;
    StateResource* resource;
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_hknpBodyId(SelectedState* destination, const IndexedState* apNode, uint32_t auiIndex)
{
    memcpy_s(&destination->value, sizeof(destination->value),
             &apNode->values[auiIndex], sizeof(apNode->values[auiIndex]));
    destination->resource = apNode->resources[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_hknpBodyId

// @f4 0x140fb5b50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_Clear {
struct Explosion_ExplodedLimb;  // Explosion::ExplodedLimb

// BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>
struct Explosion_ExplodedLimbArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Explosion_ExplodedLimbArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_Clear

// @f4 0x140fb5b80  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_Clear {
// BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

struct SmallArray {
    void BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray::BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_Clear(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_Clear

// @f4 0x140fb5bc0  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_hknpBodyId {
extern void BSTBTreePolicy_ClearNode_hknpBodyId(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_hknpBodyId(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_hknpBodyId(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x20);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_hknpBodyId

// @f4 0x140fb5c20  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_Explosion {
class TESObjectREFR;
extern const uint32_t BSUntypedPointerHandle_21_5_hNull_address;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(BSUntypedPointerHandle_21_5_hNull_address) {}

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
    Handle handle;
};

class Explosion {
public:
    class Manager {
    public:
        struct TransientRefData {
            TransientRefData() : remainingTime(0.0f) {}

            BSPointerHandle<TESObjectREFR> reference;
            float remainingTime;
        };
    };
};

static_assert(sizeof(Explosion::Manager::TransientRefData) == 8, "transient reference stride");

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(uint32_t first, uint32_t count);
};

// src: PC_PDB_2019 0x140fb5c20
template <class T, class Allocator>
void BSTArray<T, Allocator>::ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    T* item = static_cast<T*>(this->data) + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i, ++item)
        ::new (item) T;
}

template void BSTArray<Explosion::Manager::TransientRefData>::ConstructDefaultItems(uint32_t, uint32_t);
}   // namespace ns_BSTArray_ConstructDefaultItems_Explosion

// @f4 0x140fb5c50  game/ai/combat/Explosion.h:126
namespace ns_ConcreteExplosionFactory_Explosion_0_Create {
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state
void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void* Explosion_ctor_SpawnExplosionData(void* object, void* source);

// Factory method (the creator itself is unused): allocates a 0x600-byte, 16-aligned object from the memory manager
// and constructs it from source.
void* ConcreteExplosionFactory_Explosion_0_Create(void* creator, void* arData)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x600, 0x10, true);
    if (memory)
        return Explosion_ctor_SpawnExplosionData(memory, arData);
    return 0;
}
}   // namespace ns_ConcreteExplosionFactory_Explosion_0_Create

// @f4 0x140fb5cb0  bsmain/bspointerhandlemanager.h:269
namespace ns_BSPointerHandleManagerInterface_Explosion_HandleManager_CreateHandle {
struct VolU32 {
    volatile uint32_t v;
};

struct HandleEntry {
    union {
        uint32_t uiEntryBits;
        struct {
            uint32_t uiNextFree : 21;
            uint32_t uiAge : 5;
            uint32_t bInUse : 1;
        };
    };
    uint32_t pad04;
    void* pObject;

    uint32_t GetAge() const { return uiAge << 21; }
    uint32_t GetNextFree() const { return uiEntryBits & 0x1FFFFFu; }
    void SetInUse() {
        uiEntryBits = (((uiEntryBits + 0x200000u) & 0x3E00000u) | (uiEntryBits & 0xFC1FFFFFu)) | 0x04000000u;
    }
};

struct BSHandleRefObject {
    uint8_t pad00[0x08];
    uint32_t uiRefCount;

    bool IsHandleValid() const { return ((uiRefCount >> 10) & 1) != 0; }
    uint32_t GetHandleEntryIndex() const { return uiRefCount >> 11; }
    void SetHandleEntryIndex(uint32_t idx) {
        uiRefCount &= 0x3FFu;
        uiRefCount |= (idx << 11) | 0x400u;
    }
};

struct Explosion {
    uint8_t pad00[0x20];
    BSHandleRefObject kRefObj;
};

struct BSPointerHandle {
    uint32_t uiHandle;
    BSPointerHandle() : uiHandle(0) {}
    BSPointerHandle(uint32_t idx, uint32_t age) : uiHandle(idx | age) {}
    bool operator==(const BSPointerHandle& rhs) const { return uiHandle == rhs.uiHandle; }
    bool operator!=(const BSPointerHandle& rhs) const { return uiHandle != rhs.uiHandle; }
};

extern "C" {
extern VolU32 BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead;
extern uint32_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail;
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
extern BSPointerHandle BSUntypedPointerHandle_21_5_hNull;
void __fastcall BSReadWriteLock_LockForWrite(void* lock);
void __fastcall BSReadWriteLock_UnlockWrite(void* lock);
void __fastcall NiPointer_BSHandleRefObject_operator_assign(void** dst, BSHandleRefObject* obj);
}

__forceinline BSPointerHandle GetHandle(Explosion* apObject) {
    BSPointerHandle h;
    if (apObject->kRefObj.IsHandleValid()) {
        uint32_t idx = apObject->kRefObj.GetHandleEntryIndex();
        h.uiHandle = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[idx].GetAge() | idx;
    }
    return h;
}

// Acquires or allocates a managed pointer handle for the target handle-ref object.
// src: PC_PDB_2019 0x140fb5cb0
BSPointerHandle __fastcall CreateHandle(Explosion* apPtr) {
    BSPointerHandle outHandle;
    if (apPtr) {
        outHandle = GetHandle(apPtr);
        if (outHandle == BSUntypedPointerHandle_21_5_hNull) {
            BSReadWriteLock_LockForWrite(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);

            outHandle = GetHandle(apPtr);
            if (outHandle == BSUntypedPointerHandle_21_5_hNull) {
                if (BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v == 0xFFFFFFFFu) {
                    outHandle.uiHandle = 0;
                } else {
                    HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v];
                    entry.SetInUse();
                    uint32_t age = entry.GetAge();
                    outHandle.uiHandle = BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v | age;
                    NiPointer_BSHandleRefObject_operator_assign(&entry.pObject, &apPtr->kRefObj);
                    apPtr->kRefObj.SetHandleEntryIndex(BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v);
                    uint32_t nextFree = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v].GetNextFree();
                    if (nextFree == BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v) {
                        BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v = 0xFFFFFFFFu;
                        BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail = 0xFFFFFFFFu;
                    } else {
                        BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v = nextFree;
                    }
                }
            }

            BSReadWriteLock_UnlockWrite(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
        }
    }
    return outHandle;
}
}   // namespace ns_BSPointerHandleManagerInterface_Explosion_HandleManager_CreateHandle

// @f4 0x140fb5e30  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_hknpBodyId {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* self);

struct Node {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct List {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    Node* head;
};

extern "C" void BSTBTreePolicy_DeleteNode_hknpBodyId(List* self, Node* apNode, uint8_t abFreeMemory)
{
    if (abFreeMemory) {
        BSTObjectArenaScrapAlloc_Deallocate(self);
        self->unk0c += 0xFFFFFFF8;
        return;
    }
    Node* head = self->head;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(apNode) + 0x68) = 0;
    *reinterpret_cast<Node**>(reinterpret_cast<uint8_t*>(apNode) + 0x20) = head;
    self->head = apNode;
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_hknpBodyId

// @f4 0x140fb5e70  bsmain/bspointerhandlemanager.h:383
namespace ns_BSPointerHandleManagerInterface_Explosion_HandleManager_Destroy {
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);

struct NiRefObject {
    union {
        volatile long refCountRaw;
        struct {
            uint32_t refCount : 10;
            uint32_t flags : 22;
        };
    };
    virtual ~NiRefObject();
    virtual void Destroy();
};

struct PoolEntry {
    uint32_t next : 21;
    uint32_t gen : 5;
    uint32_t valid : 1;
    uint32_t pad : 5;
    NiRefObject* obj;
};

struct Handle {
    uint32_t value;
    void Release();
};

extern "C" uint32_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead_address;
extern "C" volatile uint32_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail_address;
extern "C" uint64_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_address;
extern "C" PoolEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_address[];

// Releases a pooled handle and pushes its slot onto the free list under the pool write lock.
// src: reasoned name
void Handle::Release() {
    if (value != 0) {
        BSReadWriteLock_LockForWrite(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_address);
        uint32_t h = value;
        uint32_t idx = h & 0x1fffff;
        PoolEntry* entry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_address[idx];
        if (entry->valid && ((entry->gen ^ (h >> 21)) & 0x1f) == 0) {
            entry->obj->flags = 0;
            NiRefObject* obj = entry->obj;
            if (obj) {
                entry->obj = NULL;
                if ((_InterlockedDecrement(&obj->refCountRaw) & 0x3ff) == 0) {
                    obj->Destroy();
                }
            }
            entry->valid = 0;
            if (BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail_address == 0xffffffffu) {
                BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead_address = idx;
            } else {
                BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_address[BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail_address].next = idx;
            }
            entry->next = idx;
            BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail_address = idx;
        }
        value = 0;
        BSReadWriteLock_UnlockWrite(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_address);
    }
}
}   // namespace ns_BSPointerHandleManagerInterface_Explosion_HandleManager_Destroy

// @f4 0x140fb5fd0  shared/tesforms/world/TESImageSpaceModifier.h:468
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern uint64_t TESImageSpaceModifier_pExplosionInFace;
extern unsigned char TESImageSpaceModifier_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

uint64_t TESImageSpaceModifier_GetExplosionInFace()
{
    const uint64_t value1 = TESImageSpaceModifier_pExplosionInFace;
    if (value1 != 0) {
        return value1;
    }
    const uint64_t callResult1 = TESForm_GetFormByNumericID(0x166);
    const uint64_t callResult2 = RTDynamicCast(callResult1, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(TESImageSpaceModifier_RTTI_Type_Descriptor), 0);
    TESImageSpaceModifier_pExplosionInFace = callResult2;
    return callResult2;
}

// @f4 0x140fb6020  bsmain/bspointerhandlemanager.h:534
namespace ns_BSPointerHandleManagerInterface_Explosion_HandleManager_GetHandle {
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" void BSPointerHandleManagerInterface_Explosion_HandleManager_CreateHandle(void* self);

struct Param {
    uint8_t unk00[0x28];
    uint32_t unk28;
};

extern "C" uint32_t* BSPointerHandleManagerInterface_Explosion_HandleManager_GetHandle(uint32_t* self, Param* apPtr)
{
    if (apPtr != nullptr && (apPtr->unk28 & 0x3FF) == 0) {
        *self = BSUntypedPointerHandle_21_5_hNull;
        return self;
    }
    BSPointerHandleManagerInterface_Explosion_HandleManager_CreateHandle(self);
    return self;
}
}   // namespace ns_BSPointerHandleManagerInterface_Explosion_HandleManager_GetHandle

// @f4 0x140fb6240  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_Manager {
struct Explosion_Manager_TransientRefData;  // Explosion::Manager::TransientRefData

// BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>
struct Explosion_Manager_TransientRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Explosion_Manager_TransientRefDataArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(Explosion::Manager::TransientRefData) */);
}
}   // namespace ns_BSTArray_MoveItems_Manager

// @f4 0x140fb6270  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSPointerHandle_Explosion {
struct BSPointerHandleExplosionBSUntypedPointerHandle215;  // BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleExplosionBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPointerHandleExplosionBSUntypedPointerHandle215Array::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 4  /* sizeof(BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace ns_BSTArray_MoveItems_BSPointerHandle_Explosion

// @f4 0x140fb62a0  bscore/bstbtree.h:952
namespace ns_BSTBTreePolicy_MoveToNode_hknpBodyId {
// Parallel record table: 32-bit words from the start, 64-bit entries from offset 0x28.
struct ParallelTable
{
    uint32_t words[1];
    uint8_t unk_04[0x24];
    uint64_t entries[1];
};

// Copies a run of words and a run of 64-bit entries between two tables.
void BSTBTreePolicy_MoveToNode_hknpBodyId(ParallelTable* apDestNode, uint32_t auiDestIndex, ParallelTable* apSourceNode, uint32_t auiSourceIndex, uint32_t auiCount)
{
    if (auiCount != 0)
    {
        memcpy_s(&apDestNode->words[auiDestIndex], auiCount * sizeof(uint32_t), &apSourceNode->words[auiSourceIndex], auiCount * sizeof(uint32_t));
        memcpy_s(&apDestNode->entries[auiDestIndex], auiCount * sizeof(uint64_t), &apSourceNode->entries[auiSourceIndex], auiCount * sizeof(uint64_t));
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_hknpBodyId

// @f4 0x140fb6330  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_hknpBodyId {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_hknpBodyId(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x20);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 8;
    }
    *reinterpret_cast<void**>(node + 0x20) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace ns_BSTBTreePolicy_NewNode_hknpBodyId

// @f4 0x140fb63a0  bscore/bstbtree.h:347
namespace ns_BSTBTreePolicy_QContainsKeyImpl_hknpBodyId {
struct BTreeNode
{
    uint32_t keys[8];
    BTreeNode* children[9];
    uint32_t count;
};

struct BTree
{
    uint64_t unk00;
    uint64_t unk08;
    BTreeNode* root;
};

bool BSTBTreePolicy_QContainsKeyImpl_hknpBodyId(BTree* tree, const uint32_t* arKey)
{
    if (tree->root)
    {
        BTreeNode* node = tree->root;
        bool found = false;
        do
        {
            uint32_t count = node->count;
            uint32_t lo = 0;
            uint32_t hi = count;
            if (count)
            {
                do
                {
                    uint32_t mid = (hi + lo) >> 1;
                    if (*arKey <= node->keys[mid])
                        hi = mid;
                    else
                        lo = mid + 1;
                } while (lo < hi);
                if (hi < count && node->keys[hi] == *arKey)
                {
                    found = true;
                    break;
                }
            }
            node = node->children[hi];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace ns_BSTBTreePolicy_QContainsKeyImpl_hknpBodyId

// @f4 0x140fb6580  game/ai/combat/Explosion.h:324
namespace ns_Explosion_QWeaponSource {
struct Object;

struct Member5b0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x5b0];
	Member5b0_Object k5b0;
};

void BGSObjectInstance_ctor(unsigned __int64, void*);

unsigned __int64 Explosion_QWeaponSource(Object* apThis, unsigned __int64 auiArg1)
{
	BGSObjectInstance_ctor(auiArg1, &apThis->k5b0);
	return auiArg1;
}
}   // namespace ns_Explosion_QWeaponSource

// @f4 0x140fb65c0  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_Explosion_ExplosionTarget_RemoveAll {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSSimpleList_Explosion_ExplosionTarget_RemoveAll(void** self, void (*apDeallocateFn)(void*, void*), void* apArg) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (apDeallocateFn != nullptr) {
                apDeallocateFn(self[1], apArg);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    BSSimpleList_Explosion_ExplosionTarget_RemoveAll(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace ns_BSSimpleList_Explosion_ExplosionTarget_RemoveAll

// @f4 0x140fb66a0  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_Manager(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x140fb6700  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSPointerHandle_Explosion(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 4);
    array->elements.size -= count;
}

// @f4 0x140fb6760  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_Explosion_ExplosionTarget_RemoveHead {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void BSSimpleList_Explosion_ExplosionTarget_RemoveAll(ListNode* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSSimpleList_Explosion_ExplosionTarget_RemoveHead(ItemList* list, NodeCallback apDeallocateFn, void* apArg)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (apDeallocateFn != NULL)
        {
            apDeallocateFn(node, apArg);
        }
        else
        {
            BSSimpleList_Explosion_ExplosionTarget_RemoveAll(node, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace ns_BSSimpleList_Explosion_ExplosionTarget_RemoveHead

// @f4 0x140fb6830  bscore/bstbtree.h:259
namespace ns_BSTBTreePolicy_SetAtImpl_hknpBodyId_BSTScrapSet {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x40];
    int m68; // +0x68
};

struct Object4
{
    int m0; // +0x0
    uint8_t pad4[0x1c];
    void* m20; // +0x20
    void* m28; // +0x28
    uint8_t pad30[0x38];
    int m68; // +0x68
};

struct StackObj40
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct StackObj50
{
    void* m0; // +0x0
    int m8; // +0x8
};

unsigned char BSTBTreePolicy_InsertEntry_hknpBodyId_PreviousValueInvokedDetect(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* BSTObjectArenaScrapAlloc_Allocate(void*, int);

int BSTBTreePolicy_SetAtImpl_hknpBodyId_BSTScrapSet(Object* apArg1, void* arKey, void* arValue)
{
    char tmp;
    StackObj50 tmp2;
    StackObj40 tmp3;
    int tmp4;
    if (apArg1->m10 == 0)
    {
        Object3* value4;
        if (apArg1->m18 != 0)
        {
            void* value = apArg1->m18;
            apArg1->m18 = (Object2*)apArg1->m18->m20;
            value4 = (Object3*)value;
        }
        else
        {
            void* result = BSTObjectArenaScrapAlloc_Allocate(apArg1, 0x80);
            apArg1->mc += 8;
            value4 = (Object3*)result;
        }
        value4->m68 = 0;
        apArg1->m10 = value4;
        value4->m20 = 0;
    }
    void* value5 = apArg1->m10;
    tmp2.m0 = &tmp;
    tmp3.m8 = 0;
    tmp4 = 0;
    tmp2.m8 = 1;
    unsigned char result2 = BSTBTreePolicy_InsertEntry_hknpBodyId_PreviousValueInvokedDetect(apArg1, value5, &tmp4, &tmp3, arKey, arValue, &tmp2, 0);
    if (tmp4 != 0)
    {
        Object4* value9;
        if (apArg1->m18 != 0)
        {
            void* value7 = apArg1->m18;
            apArg1->m18 = (Object2*)apArg1->m18->m20;
            value9 = (Object4*)value7;
        }
        else
        {
            void* result3 = BSTObjectArenaScrapAlloc_Allocate(apArg1, 0x80);
            apArg1->mc += 8;
            value9 = (Object4*)result3;
        }
        value9->m68 = 1;
        value9->m20 = value5;
        value9->m0 = tmp3.m0;
        value9->m28 = tmp3.m8;
        apArg1->m10 = value9;
    }
    apArg1->m8 += tmp2.m8;
    return result2;
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_hknpBodyId_BSTScrapSet

// @f4 0x140fb6a30  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_Explosion {
struct Explosion_Manager_TransientRefData;  // Explosion::Manager::TransientRefData
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>
struct Explosion_Manager_TransientRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems_Explosion(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool Explosion_Manager_TransientRefDataArray::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 8  /* sizeof(Explosion::Manager::TransientRefData) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 8  /* sizeof(Explosion::Manager::TransientRefData) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems_Explosion(size, aiNewSize - size);
        }
    } else if (aiNewSize >= size) {
        BSTArray_ConstructDefaultItems_Explosion(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_SetSize_Explosion

// @f4 0x140fb6ae0  bscore/bstbtree.h:883
namespace ns_BSTBTreePolicy_ShiftRight_hknpBodyId {
struct Object
{
    uint32_t unknown000[10];
    uint64_t unknown028[2];
};

extern void (*imp_memmove_s)(void*, uint64_t, const void*, uint64_t);

void BSTBTreePolicy_ShiftRight_hknpBodyId(Object* apNode, uint32_t auiStart, uint32_t auiEnd)
{
    uint32_t count = auiEnd - auiStart;
    if (count == 0)
        return;
    uint64_t bytes = (uint64_t)count * 4;
    imp_memmove_s(apNode->unknown000 + auiStart + 1, bytes, apNode->unknown000 + auiStart, bytes);
    uint64_t otherBytes = (uint64_t)count * 8;
    imp_memmove_s(apNode->unknown028 + auiStart + 1, otherBytes, apNode->unknown028 + auiStart, otherBytes);
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_hknpBodyId

// @f4 0x140fb6b50  game/ai/combat/Explosion.cpp:2100
// src: reasoned layout from this function: a ray hit (its fraction at +0x20, the hit body's ID at +0x40)
struct ExplosionRayHit {
    uint8_t unk00[0x20];
    float hitFraction;  // 20
    uint8_t unk24[0x1c];
    uint32_t bodyID;    // 40
};

void* bhkUtilFunctions_GetAVObjectFromBodyID(void* world, uint32_t bodyID);  // the world's body for an ID
void* TESObjectREFR_FindReferenceFor3D(void* body);                    // the reference that owns a body

// src: RTTI (.?AVExplosionClosestHitCollector@@, a closest-hit ray collector); fields from this function
struct ExplosionClosestHitCollectorView {
    uint8_t unk00[0x40];
    float earlyOutHitFraction;  // 40
    uint32_t unk44;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* ignoredA;             // 90
    void* ignoredB;             // 98
    void* world;                // A0
};

void hknpClosestHitCollector_addHit(ExplosionClosestHitCollectorView* collector, const ExplosionRayHit& hit);  // the base collector's addition

// src: RTTI (slot 3 of ExplosionClosestHitCollector's vtable); the function's name is not known. Takes a closer hit
// unless it belongs to one of the two references the explosion ignores.
void ExplosionClosestHitCollector_addHit(ExplosionClosestHitCollectorView* collector, const ExplosionRayHit& hit)
{
    if (collector->earlyOutHitFraction > hit.hitFraction) {
        if (!collector->ignoredA) {
            hknpClosestHitCollector_addHit(collector, hit);
        } else {
            void* owner = TESObjectREFR_FindReferenceFor3D(bhkUtilFunctions_GetAVObjectFromBodyID(collector->world, hit.bodyID));
            if (owner != collector->ignoredA && owner != collector->ignoredB) {
                hknpClosestHitCollector_addHit(collector, hit);
            }
        }
    }
}

// @f4 0x142ab4c50  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Explosion {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Explosion();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Explosion() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Explosion);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Explosion

// @f4 0x142ab4c80  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Explosion {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Explosion()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Explosion

// @f4 0x142ab4c90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Explosion {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Explosion();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Explosion()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Explosion);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Explosion

// @f4 0x142ab4ca0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Explosion();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Explosion()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Explosion);
}

// @f4 0x142ab4cb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Explosion {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Explosion();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Explosion()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Explosion);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Explosion

// @f4 0x142ab4cc0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Explosion {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Explosion();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Explosion()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Explosion);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Explosion

// @f4 0x142ab4cd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Explosion {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Explosion();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Explosion()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Explosion);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Explosion

// @f4 0x142ab4ce0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Explosion {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Explosion();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Explosion()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Explosion);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Explosion

// @f4 0x142ab4cf0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_Explosion {
extern float DEG_1_Explosion;
extern float DEG_15_Explosion;

// Derives one global setting from another at startup.
void init_DEG_15_Explosion()
{
    DEG_15_Explosion = DEG_1_Explosion * 15.0f;
}
}   // namespace ns_init_DEG_15_Explosion

// @f4 0x142ab4d10  bscore/bscoremath.h:44
namespace ns_init_DEG_1_Explosion {
extern float DEG_TO_RAD_Explosion;
extern float DEG_1_Explosion;

void init_DEG_1_Explosion()
{
    DEG_1_Explosion = DEG_TO_RAD_Explosion;
}
}   // namespace ns_init_DEG_1_Explosion

// @f4 0x142ab4d30  bscore/bscoremath.h:58
namespace ns_init_DEG_360_Explosion {
extern float DEG_1_Explosion;
extern float DEG_360_Explosion;

// Derives one global setting from another at startup.
void init_DEG_360_Explosion()
{
    DEG_360_Explosion = DEG_1_Explosion * 360.0f;
}
}   // namespace ns_init_DEG_360_Explosion

// @f4 0x142ab4d50  bscore/bscoremath.h:52
extern float DEG_1_Explosion;
extern float DEG_90_Explosion;

// Derives one global setting from another at startup.
void init_DEG_90_Explosion()
{
    DEG_90_Explosion = DEG_1_Explosion * 90.0f;
}

// @f4 0x142ab4d70  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_Explosion[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Explosion()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Explosion, 0);
}

// @f4 0x142ab4d80  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_Explosion {
extern float fHk2BSScaleSC_Explosion;
extern float fBS2HkScaleSC_Explosion;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_Explosion()
{
    fBS2HkScaleSC_Explosion = 1.0f / fHk2BSScaleSC_Explosion;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_Explosion

// @f4 0x142ab4e10  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Explosion {
extern float DEG_15_Explosion;
extern float fMaxAngleToConsiderForwardC_Explosion;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_Explosion()
{
    fMaxAngleToConsiderForwardC_Explosion = DEG_15_Explosion;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Explosion

// @f4 0x142ab4e30  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Explosion {
extern float DEG_15_Explosion;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_Explosion;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Explosion()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_Explosion = DEG_15_Explosion;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Explosion

// @f4 0x142ab4ec0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_Explosion {
extern float DEG_1_Explosion;
extern float fSmallAngleS_Explosion;

void init_Movement_Constants_fSmallAngleS_Explosion()
{
    fSmallAngleS_Explosion = DEG_1_Explosion;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_Explosion

// @f4 0x142ab4ee0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Explosion {
extern float DEG_1_Explosion;
extern float fSmallAngleSpeedS_Explosion;

void init_Movement_Constants_fSmallAngleSpeedS_Explosion()
{
    fSmallAngleSpeedS_Explosion = DEG_1_Explosion;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Explosion

// @f4 0x142ab4f60  game/ai/combat/Explosion.cpp:197
namespace ns_init_sDefaultExplosionFactory {
class IExplosionFactory;

struct ExplosionFactoryLink
{
    const void* first;
    const void* last;
};

extern bool bExplosionFactoriesInitialized;
extern ExplosionFactoryLink pExplosionFactoriesA;
extern IExplosionFactory sDefaultExplosionFactory;
extern "C" void atexit_sDefaultExplosionFactory();

// src: reasoned from the explosion factory storage and its exit handler
void RegisterDefaultExplosionFactory()
{
    if (!bExplosionFactoriesInitialized)
    {
        bExplosionFactoriesInitialized = true;
        std::memset(&pExplosionFactoriesA, 0, sizeof pExplosionFactoriesA);
    }
    pExplosionFactoriesA.first = &sDefaultExplosionFactory;
    std::atexit(atexit_sDefaultExplosionFactory);
}
}   // namespace ns_init_sDefaultExplosionFactory

// @f4 0x142ab4fa0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_Explosion {
extern float fBS2HkScaleSC_Explosion;
extern float vBS2HkScaleSC_Explosion;
extern float vBS2HkScaleSC_m128_f32_1_Explosion;
extern float vBS2HkScaleSC_m128_f32_2_Explosion;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_Explosion()
{
    vBS2HkScaleSC_Explosion = fBS2HkScaleSC_Explosion;
    vBS2HkScaleSC_m128_f32_1_Explosion = fBS2HkScaleSC_Explosion;
    vBS2HkScaleSC_m128_f32_2_Explosion = fBS2HkScaleSC_Explosion;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_Explosion

// @f4 0x142ab4fd0  bshavok/bhkconvert.h:55
extern const float fHk2BSScaleSC_Explosion;
extern float vHk2BSScaleSC_Explosion;
extern float vHk2BSScaleSC_m128_f32_1_Explosion;
extern float vHk2BSScaleSC_m128_f32_2_Explosion;

// Static initialiser: sets the three components of a vector to the same value.
void init_bhkConvert_vHk2BSScaleSC_Explosion()
{
    float value = fHk2BSScaleSC_Explosion;
    vHk2BSScaleSC_Explosion = value;
    vHk2BSScaleSC_m128_f32_1_Explosion = value;
    vHk2BSScaleSC_m128_f32_2_Explosion = value;
}

// @f4 0x142be8560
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

// @f4 0x142be85c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Explosion {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Explosion()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Explosion

// @f4 0x142be85d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Explosion {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Explosion()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Explosion

// @f4 0x142be85e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Explosion {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Explosion()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Explosion

// @f4 0x142be85f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Explosion {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Explosion()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Explosion

// @f4 0x142be8600
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Explosion {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Explosion()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Explosion

// @f4 0x142be8610
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Explosion {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Explosion()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Explosion

// @f4 0x142be8620


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fDebrisDecalTimer;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fDebrisDecalTimer:Decals" (the key of the setting at fDebrisDecalTimer)
void DestroyINISetting_fDebrisDecalTimer_Decals()
{
	fDebrisDecalTimer = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fDebrisDecalTimer));
	Setting_dtor(&fDebrisDecalTimer);
}

// @f4 0x142be8660
namespace ns_atexit_fMaxLinearSpeedAfterExplosion {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fMaxLinearSpeedAfterExplosion;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxLinearSpeedAfterExplosion:Explosion" (the key of the setting at fMaxLinearSpeedAfterExplosion)
void DestroyINISetting_fMaxLinearSpeedAfterExplosion_Explosion()
{
	fMaxLinearSpeedAfterExplosion = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fMaxLinearSpeedAfterExplosion));
	Setting_dtor(&fMaxLinearSpeedAfterExplosion);
}
}   // namespace ns_atexit_fMaxLinearSpeedAfterExplosion

// @f4 0x142be86e0
namespace ns_atexit_sDefaultExplosionFactory {
class IExplosionFactory
{
public:
    virtual ~IExplosionFactory() {}
};

// Keeps the factory that makes the explosions.
class ExplosionManager
{
public:
    ExplosionManager() { memset(this, 0, sizeof(*this)); }
    void SetFactory(IExplosionFactory* factory) { pFactory = factory; }

    IExplosionFactory* pFactory;
    IExplosionFactory* pDefault;
};
extern bool bExplosionFactoriesInitialized;          // set once the manager exists
extern ExplosionManager pExplosionFactoriesA;

inline ExplosionManager& GetExplosionManager()
{
    if (!bExplosionFactoriesInitialized)
    {
        bExplosionFactoriesInitialized = true;
        new (&pExplosionFactoriesA) ExplosionManager;
    }
    return pExplosionFactoriesA;
}

class DefaultExplosionFactory : public IExplosionFactory
{
public:
    virtual ~DefaultExplosionFactory() { GetExplosionManager().SetFactory(0); }
};
extern DefaultExplosionFactory sDefaultExplosionFactory;

// Exit-time destructor of the default explosion factory: takes it out of the manager.
void atexit_sDefaultExplosionFactory()
{
    sDefaultExplosionFactory.DefaultExplosionFactory::~DefaultExplosionFactory();
}
}   // namespace ns_atexit_sDefaultExplosionFactory
