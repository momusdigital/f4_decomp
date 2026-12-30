// Functions of shared/misc/BSAttachRefController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "shared/ManagedObject.h"
#include "shared/RefCounted.h"
#include "TESObjectREFR.h"
#include "NiMatrix3.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "types/NiCamera.h"
#include "types/NiCollisionObject.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiNode.h"
#include "types/BSFadeNode.h"
#include "types/NiRTTI.h"
#include "types/BSAttachRefController.h"

// @f4 0x1401c8f80  bsmain/BSModelDB.h:365
namespace ns_BSAttachRefController_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSAttachRefController_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}
}   // namespace ns_BSAttachRefController_lambda_3763db3e_ctor

// @f4 0x1401c8fa0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BSAttachRefController_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BSAttachRefController_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1401c8fe0  shared/misc/BSAttachRefController.cpp:33
namespace ns_BSAttachRefController_ctor {
extern "C" void NiTimeController_ctor(void* self);
extern "C" void NiTransform_MakeIdentity(void* self);
extern "C" void* BSAttachRefController_vftable;

struct BSAttachRefController {
    void* vtable;
    uint64_t unk08;
    uint16_t flags10;
    uint8_t unk12[0x36];
    uint16_t m_uFlags_Flags;
    uint8_t unk4a[0x42];
    float Offset_m_fScale;
    void* spParentRef_m_pObject;
    void* spParentNode_m_pObject;
};

extern "C" BSAttachRefController* BSAttachRefController_ctor(BSAttachRefController* self)
{
    void* vtable = &BSAttachRefController_vftable;
    uint16_t zero = 0;
    NiTimeController_ctor(self);
    uint16_t* pfield48 = &self->m_uFlags_Flags;
    void** pfield90 = &self->spParentRef_m_pObject;
    void** pfield98 = &self->spParentNode_m_pObject;
    float* pfield8c = &self->Offset_m_fScale;
    self->vtable = vtable;
    *pfield48 = zero;
    *pfield90 = nullptr;
    *pfield98 = nullptr;
    *pfield8c = 1.0f;
    NiTransform_MakeIdentity(&self->m_uFlags_Flags + 4);
    self->m_uFlags_Flags = zero;
    self->flags10 &= 0xffbf;
    return self;
}
}   // namespace ns_BSAttachRefController_ctor

// @f4 0x1401c9050  shared/misc/BSAttachRefController.cpp:43
namespace ns_BSAttachRefController_Update {
class NiTimeController;

template <class T>
class NiPointer
{
public:
    T* ptr;
};

template <class T, class Owner>
class NiTFlags
{
public:
    T flags;
};


class NiTransform
{
public:
    void MakeIdentity();
    NiTransform operator*(const NiTransform& rhs) const;

    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};


class NiUpdateData
{
public:
    bool RecomputeWorldTransform() const { return ((Flags >> 1) & 1) != 0; }

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};



class NiAVObject : public NiObjectNET
{
public:
    bool GetSelectiveUpdateTransforms() const
    {
        return ((flags.flags >> 2) & 1) != 0;
    }
    void SetLocalTransform(const NiTransform& transform);

    NiNode* parent;
    NiTransform local;
    NiTransform world;
    NiBound worldBound;
    NiTransform previousWorld;
    NiPointer<NiCollisionObject> collisionObject;
    NiTFlags<unsigned __int64, NiAVObject> flags;
};

class NiTimeController : public NiObject
{
public:
    virtual void Update(NiUpdateData& UpdateData) = 0;

protected:
    NiTFlags<unsigned short, NiTimeController> flags;
    float frequency;
    float phase;
    float loKeyTime;
    float hiKeyTime;
    float startTime;
    float lastTime;
    float weightedLastTime;
    float scaledTime;
    NiObjectNET* target;
    NiPointer<NiTimeController> next;
};

class BSAttachRefController : public NiTimeController
{
public:
    virtual void Update(NiUpdateData& UpdateData);

protected:
    void ComputeWorldTransform(NiAVObject* node, NiTransform& transform);

private:
    NiTFlags<unsigned short, BSAttachRefController> m_uFlags;
    NiTransform Offset;
    NiPointer<TESObjectREFR> spParentRef;
    NiPointer<NiAVObject> spParentNode;
};

// src: PC_PDB_2019 0x1401c9050
void BSAttachRefController::Update(NiUpdateData& UpdateData)
{
    NiAVObject* object = static_cast<NiAVObject*>(target);
    if (object && spParentNode.ptr && object->GetSelectiveUpdateTransforms())
    {
        NiTransform transform;
        const NiTransform* parentWorld;
        if (UpdateData.RecomputeWorldTransform())
        {
            transform.scale = 1.0f;
            transform.MakeIdentity();
            ComputeWorldTransform(spParentNode.ptr, transform);
            parentWorld = &transform;
        }
        else
        {
            parentWorld = &spParentNode.ptr->world;
        }
        object->SetLocalTransform(*parentWorld * Offset);
    }
}
}   // namespace ns_BSAttachRefController_Update

// @f4 0x1401c9100  shared/misc/BSAttachRefController.cpp:74
namespace ns_BSAttachRefController_SetParent {
struct TESObjectREFR {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct BSAttachRefController {
    uint8_t unk00[0x90];
    TESObjectREFR* spParentRef;
    RefCounted* spParentNode;
};

extern "C" void BSAttachRefController_SetParent(BSAttachRefController* self, TESObjectREFR* arParentRef, RefCounted* apParentNode)
{
    RefCounted* rcx = self->spParentNode;
    if (rcx != apParentNode) {
        if (apParentNode != nullptr) {
            _InterlockedIncrement(&apParentNode->refCount);
        }
        self->spParentNode = apParentNode;
        if (rcx != nullptr) {
            long count28 = _InterlockedDecrement(&rcx->refCount);
            if (count28 == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx);
            }
        }
    }
    TESObjectREFR* rcx2 = self->spParentRef;
    if (rcx2 != arParentRef) {
        if (arParentRef != nullptr) {
            _InterlockedIncrement(&arParentRef->refCount);
        }
        self->spParentRef = arParentRef;
        if (rcx2 != nullptr) {
            RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(rcx2) + 0x20);
            long old = _InterlockedDecrement(&rc->refCount);
            long val = old;
            if ((val & 0x3ff) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
        }
    }
}
}   // namespace ns_BSAttachRefController_SetParent

// @f4 0x1401c91a0  shared/misc/BSAttachRefController.cpp:83
// addr: 0x1401c91a0
// src: reasoned name

struct LocalG { int a; float b,c,d; };
struct LocalS { LocalG g[3]; int m,n,o,p; };

struct LocalD {
    char pad[0x50];
    LocalG g[3];
    int m,n,o,p;
    void BSAttachRefController_SetOffset(const LocalS* src);
};

static inline void SetG(LocalG* dst, int a, float b, float c, float dd) { dst->a=a; dst->b=b; dst->c=c; dst->d=dd; }

void LocalD::BSAttachRefController_SetOffset(const LocalS* src)
{
    for(int i=0;i<3;++i){ const LocalG& s=src->g[i]; LocalG& d=g[i]; SetG(&d,s.a,s.b,s.c,s.d); }

    m = src->m; n = src->n; o = src->o; p = src->p;
}

// @f4 0x1401c9240  shared/misc/BSAttachRefController.cpp:112
namespace ns_BSAttachRefController_TargetIsRequiredType {
struct Node;

struct NiObjectNET
{
    virtual void unknown000();
    virtual void DeleteThis();
    virtual Node* GetRTTI();
};

struct BSAttachRefController
{
    uint8_t unknown000[0x38];
    NiObjectNET* m_pkTarget;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node NiAVObject_ms_RTTI;

bool BSAttachRefController_TargetIsRequiredType(const BSAttachRefController* object)
{
    NiObjectNET* child = object->m_pkTarget;
    if (child == nullptr)
        return false;
    Node* node = child->GetRTTI();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &NiAVObject_ms_RTTI)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace ns_BSAttachRefController_TargetIsRequiredType

// @f4 0x1401c9290  shared/misc/BSAttachRefController.cpp:91
namespace ns_BSAttachRefController_ComputeWorldTransform {
struct NiPoint4 {
  float x, y, z, w;
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &rhs) {
    Set(rhs.x, rhs.y, rhs.z, rhs.w);
    return *this;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 entry[3];
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
  NiTransform NiTransform_operator_mul_BGSInteractionUtils(const NiTransform &arxform) const;
};

extern const NiTransform NiTransform_IDENTITY;

struct NiAVObject {
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  virtual void *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  char objectData[0x20];
  NiNode *parent;
  NiTransform local;
  char rest[0x108 - 0x70];
  unsigned long long flags;
  bool GetFlag(unsigned int uiBit) const { return ((flags >> uiBit) & 1) != 0; }
};

class BSAttachRefController {
public:
  void *vtable;
  char timeController[0x40];
  unsigned short m_uFlags;
  NiTransform Offset;
  TESObjectREFR *spParentRef;
  NiAVObject *spParentNode;

protected:
  void ComputeWorldTransform(NiAVObject *apNode, NiTransform &arTransform);
};

// src: PC_PDB_2019 0x1401c9290
void BSAttachRefController::ComputeWorldTransform(NiAVObject *apNode,
                                                  NiTransform &arTransform) {
  if (apNode) {
    if (!apNode->GetFlag(14) || !apNode->IsFadeNode())
      ComputeWorldTransform((NiAVObject *)apNode->parent, arTransform);
    if (!apNode->GetFlag(45))
      arTransform = arTransform.NiTransform_operator_mul_BGSInteractionUtils(apNode->local);
  } else {
    arTransform = NiTransform_IDENTITY;
  }
}
}   // namespace ns_BSAttachRefController_ComputeWorldTransform

// @f4 0x1401c94a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSAttachRefController_lambda_3317954f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BSAttachRefController_lambda_3317954f_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BSAttachRefController_lambda_3317954f_operator_call

// @f4 0x1401c9520  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSAttachRefController_lambda_ffe574b2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BSAttachRefController_lambda_ffe574b2_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BSAttachRefController_lambda_ffe574b2_operator_call

// @f4 0x1401c95b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSAttachRefController_lambda_d0e237ef_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSAttachRefController_lambda_d0e237ef_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BSAttachRefController_lambda_d0e237ef_operator_call

// @f4 0x1401c9600  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSAttachRefController_lambda_d0e237ef_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSAttachRefController_lambda_d0e237ef_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BSAttachRefController_lambda_d0e237ef_helper_func_cdecl

// @f4 0x1401c9680  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSAttachRefController_lambda_04756931_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BSAttachRefController_lambda_04756931_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSAttachRefController_lambda_04756931_operator_call

// @f4 0x1401c96a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSAttachRefController_lambda_04756931_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BSAttachRefController_lambda_04756931_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSAttachRefController_lambda_04756931_helper_func_cdecl

// @f4 0x1401c96e0
namespace ns_BSAttachRefController_dtor {
// A reference-counted engine object: vtable pointer at offset 0, count at offset 8.
struct NiRefObject {
    virtual void deconstruct() = 0;   // vtable slot 0
    virtual void release() = 0;       // vtable slot 1
    long m_uiRefCount;                    // offset 8
};

struct BSAttachRefController {
    char before[0x90];
    NiRefObject* spParentRef;              // offset 0x90
    NiRefObject* spParentNode;            // offset 0x98
};

extern "C" void NiTimeController_dtor(BSAttachRefController* self);

// Small wrappers around the interlocked primitives, as used by the engine's
// refcount helpers.
inline long decRefCount(volatile long* count) {
    long result = _InterlockedDecrement(count);
    return result;
}

inline long addRefCount(volatile long* count, long amount) {
    long previous = amount;
    return _InterlockedExchangeAdd(count, previous);
}

void BSAttachRefController_dtor(BSAttachRefController* self) {
    long adjustment = -1;
    NiRefObject* strong = self->spParentNode;
    if (strong) {
        if (decRefCount(&strong->m_uiRefCount) == 0)
            strong->release();
    }
    NiRefObject* weak = self->spParentRef;
    if (weak) {
        NiRefObject* object = (NiRefObject*)((char*)weak + 0x20);
        if (((addRefCount(&object->m_uiRefCount, adjustment) - 1) & 0x3ff) == 0)
            object->release();
    }
    NiTimeController_dtor(self);
}
}   // namespace ns_BSAttachRefController_dtor

// @f4 0x1401c9750
namespace ns_BSAttachRefController_scalar_deleting_dtor {
struct BSAttachRefController;
struct NiAVObject;
struct TESObjectREFR;
struct NiRefObject;

struct BSAttachRefController
{
    uint8_t pad0[0x90];
    TESObjectREFR* spParentRef; // +0x90
    NiAVObject* spParentNode; // +0x98
};

struct NiAVObject
{
    virtual void vf0();
    virtual void* DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct TESObjectREFR
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiTimeController_dtor(void*);

void* BSAttachRefController_scalar_deleting_dtor(BSAttachRefController* apArg1, int apArg2)
{
    if (apArg1->spParentNode != 0)
    {
        NiAVObject* value = apArg1->spParentNode;
        long count0 = _InterlockedDecrement((long*)&apArg1->spParentNode->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    int value6 = -1;
    if (apArg1->spParentRef != 0)
    {
        NiRefObject* sub = (NiRefObject*)&apArg1->spParentRef->m20;
        long result2 = _InterlockedDecrement((long*)&sub->m_uiRefCount);
        if (((result2) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
        value6 = result2;
    }
    NiTimeController_dtor(apArg1);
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
}   // namespace ns_BSAttachRefController_scalar_deleting_dtor

// @f4 0x1401c9810  shared/misc/BSAttachRefController.h:51
extern const NiRTTI BSAttachRefController_ms_RTTI;


const NiRTTI* BSAttachRefController::GetRTTI() const
{
    return &BSAttachRefController_ms_RTTI;
}

// @f4 0x1401c9820  gamebryo/corelibs/nimain/NiAVObject.inl:44
namespace ns_NiAVObject_GetSelectiveUpdateTransforms {
// An object with packed flags at +0x108.  src: reasoned name
struct NiAVObject {
    char unknown000[0x108];
    uint64_t m_uFlags;

    uint32_t NiAVObject_GetSelectiveUpdateTransforms() const;
};

// The 1-bit field at bit 2.
uint32_t NiAVObject::NiAVObject_GetSelectiveUpdateTransforms() const
{
    return (m_uFlags >> 2) & 1;
}
}   // namespace ns_NiAVObject_GetSelectiveUpdateTransforms

// @f4 0x1401c9830  gamebryo/corelibs/nimain/NiAVObject.inl:85
namespace ns_NiAVObject_GetTransIsIdentity {
struct NiAVObject
{
	char pad00[0x108];
	unsigned __int64 m_uFlags;
    unsigned int GetTransIsIdentity() const;
};

unsigned int NiAVObject::GetTransIsIdentity() const
{
	return static_cast<unsigned int>((m_uFlags >> 45) & 0x1);
}
}   // namespace ns_NiAVObject_GetTransIsIdentity

// @f4 0x1401c9840  gamebryo/corelibs/nimain/NiTimeController.inl:206
namespace ns_NiTimeController_SetComputeScaledTime {
// An object with 16-bit flags at +0x10.  src: reasoned name
struct NiTimeController {
    char unknown000[0x10];
    uint16_t m_uFlags;

    void NiTimeController_SetComputeScaledTime(bool on);
};

// Turns flag 0x40 on or off.
void NiTimeController::NiTimeController_SetComputeScaledTime(bool bComputeScaledTime)
{
    if (bComputeScaledTime)
        m_uFlags |= 0x40;
    else
        m_uFlags &= ~0x40;
}
}   // namespace ns_NiTimeController_SetComputeScaledTime

// @f4 0x1429af8e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSAttachRefController {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSAttachRefController;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSAttachRefController(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSAttachRefController);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSAttachRefController

// @f4 0x1429af8f0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSAttachRefController;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSAttachRefController(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSAttachRefController);
}

// @f4 0x1429af900  shared/misc/BSAttachRefController.cpp:25
namespace ns_init_BSAttachRefController_ms_RTTI {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BSAttachRefController_ms_RTTI;
extern uint8_t NiTimeController_ms_RTTI;
}

// src: string BSAttachRefController; registers this Gamebryo type.
void RegisterType_BSAttachRefController()
{
    NiRTTI_ctor(&BSAttachRefController_ms_RTTI, "BSAttachRefController", &NiTimeController_ms_RTTI);
}
}   // namespace ns_init_BSAttachRefController_ms_RTTI

// @f4 0x1429af920  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BSAttachRefController[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSAttachRefController()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSAttachRefController, 0);
}

// @f4 0x142b59b60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSAttachRefController {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSAttachRefController()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSAttachRefController

// @f4 0x142b59b70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSAttachRefController {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSAttachRefController()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSAttachRefController
