// Functions of shared/ai/BGSAIWorldLocationPrimitive in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "TESForm.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <float.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/FindTriangleForLocationFilter.h"
#include "shared/HandleManager.h"
#include "shared/ManagedObject.h"
#include "shared/PolymorphicObject.h"
#include "shared/RefCounted.h"
#include "shared/BGSTypedItem.h"
#include "BSPointerHandle.h"
#include "types/BGSPrimitive.h"
#include "types/BGSWorldLocation.h"

// @f4 0x1400089f0  shared/ai/BGSAIWorldLocationPrimitive.cpp:48
namespace ns_BGSAIWorldLocationPrimitive_ctor {
extern "C" float NiPoint3_INFINITY_POINT3;  // src: global data, FLT_MAX
extern "C" float NiPoint3_INFINITY_POINT3_y;  // src: global data, FLT_MAX
extern "C" float NiPoint3_INFINITY_POINT3_z;  // src: global data, FLT_MAX
extern "C" __m128 NiTransform_IDENTITY;  // src: zero-filled global data
extern "C" __m128 NiTransform_IDENTITY_m_Rotate_m_pEntry_1_v_x;  // src: zero-filled global data
extern "C" __m128 NiTransform_IDENTITY_m_Rotate_m_pEntry_2_v_x;  // src: zero-filled global data
extern "C" __m128 NiTransform_IDENTITY_m_Translate_x;  // src: zero-filled global data

class BGSAIWorldLocationPrimitive  // src: RTTI ??_7BGSAIWorldLocationPrimitive@@6B@
{
public:
    BGSAIWorldLocationPrimitive();
    virtual ~BGSAIWorldLocationPrimitive() {}

    uint32_t hRef_iBits;
    uint32_t unk0c;
    uint64_t pPrim;
    float radiusInner;
    float radiusOuter;
    float radiusFallback;
    uint8_t pad24[0x0c];
    __m128 m30;
    __m128 m40;
    __m128 m50;
    union
    {
        __m128 m60;
        struct
        {
            uint8_t pad60[0x0c];
            float unit;
        } split;
    } u60;
    uint8_t flag70;
};

BGSAIWorldLocationPrimitive::BGSAIWorldLocationPrimitive()
{
    hRef_iBits = 0;
    pPrim = 0;
    radiusInner = NiPoint3_INFINITY_POINT3;
    radiusOuter = NiPoint3_INFINITY_POINT3_y;
    radiusFallback = NiPoint3_INFINITY_POINT3_z;
    _mm_store_ps((float*)&m30, NiTransform_IDENTITY);
    _mm_store_ps((float*)&m40, NiTransform_IDENTITY_m_Rotate_m_pEntry_1_v_x);
    _mm_store_ps((float*)&m50, NiTransform_IDENTITY_m_Rotate_m_pEntry_2_v_x);
    u60.split.unit = 1.0f;
    _mm_store_ps((float*)&u60.m60, NiTransform_IDENTITY_m_Translate_x);
    flag70 = 0;
}

// BGSAIWorldLocationPrimitive_ctor: construct a world-location primitive.
BGSAIWorldLocationPrimitive* BGSAIWorldLocationPrimitive_ctor(BGSAIWorldLocationPrimitive* self)
{
    self->BGSAIWorldLocationPrimitive::BGSAIWorldLocationPrimitive();
    return self;
}
}   // namespace ns_BGSAIWorldLocationPrimitive_ctor

// @f4 0x140008a70  shared/ai/BGSAIWorldLocationPrimitive.cpp:58
namespace ns_BGSAIWorldLocationPrimitive_ctor_NiPointer {
struct BGSAIWorldLocationPrimitive;

extern "C" {
    extern const uintptr_t BGSAIWorldLocationPrimitive_vftable[];
    extern const float NiPoint3_INFINITY_POINT3;
    extern const float NiPoint3_INFINITY_POINT3_y;
    extern const float NiPoint3_INFINITY_POINT3_z;
    extern const __m128 NiTransform_IDENTITY;
    extern const __m128 NiTransform_IDENTITY_m_Rotate_m_pEntry_1_v_x;
    extern const __m128 NiTransform_IDENTITY_m_Rotate_m_pEntry_2_v_x;
    extern const __m128 NiTransform_IDENTITY_m_Translate_x;

    void TESObjectREFR_GetHandle(void* source, void* destination);
    void BGSAIWorldLocationPrimitive_Setup(BGSAIWorldLocationPrimitive* self);
}

struct BGSAIWorldLocationPrimitive {
    const uintptr_t* vtable;
    void* reference;
    BGSPrimitive* primitive;
    float x;
    float y;
    float z;
    __m128 transform[4];
    uint8_t flags;
};

// src: BGSAIWorldLocationPrimitive vtable
BGSAIWorldLocationPrimitive* ConstructBGSAIWorldLocationPrimitive(
    BGSAIWorldLocationPrimitive* self, void* const* aspRef)
{
    self->vtable = BGSAIWorldLocationPrimitive_vftable;
    TESObjectREFR_GetHandle(*aspRef, &self->reference);
    self->primitive = 0;
    self->x = NiPoint3_INFINITY_POINT3;
    self->y = NiPoint3_INFINITY_POINT3_y;
    self->z = NiPoint3_INFINITY_POINT3_z;
    self->transform[0] = NiTransform_IDENTITY;
    self->transform[1] = NiTransform_IDENTITY_m_Rotate_m_pEntry_1_v_x;
    self->transform[2] = NiTransform_IDENTITY_m_Rotate_m_pEntry_2_v_x;
    self->transform[3].m128_f32[3] = 1.0f;
    self->transform[3] = NiTransform_IDENTITY_m_Translate_x;
    self->flags = 0;
    BGSAIWorldLocationPrimitive_Setup(self);
    return self;
}
}   // namespace ns_BGSAIWorldLocationPrimitive_ctor_NiPointer

// @f4 0x140008e70  shared/ai/BGSAIWorldLocationPrimitive.cpp:210
extern "C" {
    void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*);
}

struct Ref {
    virtual void f0() {}
    virtual void f1() {}
    long refs;    // 0x08
};

struct PObj {
    char pad[0x20];
    Ref ref;                 // 0x20
    char pad2[0xc8 - 0x30];
    float value;             // 0xc8
};

float BGSAIWorldLocationPrimitive_GetOrientation(void* self)
{
    PObj* p = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2((char*)self + 8, &p);
    float v = 0.0f;
    if (p) {
        Ref* r = &p->ref;
        v = p->value;
        long old = _InterlockedExchangeAdd(&r->refs, -1);
        if (((old - 1) & 0x3ff) == 0)
            r->f1();
    }
    return v;
}

// @f4 0x140008ee0  shared/ai/BGSAIWorldLocationPrimitive.cpp:217
namespace ns_BGSAIWorldLocationPrimitive_GetLocationCoord {
extern "C" {
    void BGSAIWorldLocationPrimitive_Resolve(void*);
}

struct BGSAIWorldLocationPrimitive {
    char pad0[0x18];
    float Point_x;      // 0x18
    char pad1[0x70 - 0x1c];
    uint8_t bResolved;     // 0x70
};

float* BGSAIWorldLocationPrimitive_GetLocationCoord(BGSAIWorldLocationPrimitive* self)
{
    if (self->bResolved == 0)
        BGSAIWorldLocationPrimitive_Resolve(self);
    return &self->Point_x;
}
}   // namespace ns_BGSAIWorldLocationPrimitive_GetLocationCoord

// @f4 0x140008f10  shared/ai/BGSAIWorldLocationPrimitive.cpp:228
namespace ns_BGSAIWorldLocationPrimitive_GetParentCell {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void* self, void** out);

struct Cls {
    uint8_t unk00[8];
    uint8_t unk08[0xb0];
    void* unk_b8;
};

extern "C" void* BGSAIWorldLocationPrimitive_GetParentCell(Cls* self)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(self->unk08, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(ptr) + 0xb8);
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
        return rbx;
    }
    return nullptr;
}
}   // namespace ns_BGSAIWorldLocationPrimitive_GetParentCell

// @f4 0x140009230  shared/ai/BGSAIWorldLocationPrimitive.cpp:304
namespace ns_BGSAIWorldLocationPrimitive_GetAsRef {
// BGSAIWorldLocationPrimitive_GetAsRef: returns the 32-bit handle at +0x08 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct BGSAIWorldLocationPrimitive {
    uint64_t unk00;  // 00
    uint32_t hRef;  // 08

    Handle BGSAIWorldLocationPrimitive_GetAsRef();
};

Handle BGSAIWorldLocationPrimitive::BGSAIWorldLocationPrimitive_GetAsRef()
{
    return Handle(hRef);
}
}   // namespace ns_BGSAIWorldLocationPrimitive_GetAsRef

// @f4 0x140009240  shared/ai/BGSAIWorldLocationPrimitive.cpp:315
extern float fDefaultAngleTolerance_uValue_str, DEG_TO_RAD_BGSAIWorldLocationPrimitive;

// Angle tolerance in radians, from a base value the base class stores in degrees.
float BGSAIWorldLocationPrimitive_GetPathingOrientAtEndTolerance()
{
    return (DEG_TO_RAD_BGSAIWorldLocationPrimitive * fDefaultAngleTolerance_uValue_str);
}

// @f4 0x140009260  shared/ai/BGSAIWorldLocationPrimitive.cpp:326
namespace ns_BGSAIWorldLocationPrimitive_GetWorldLocation {
extern float NiPoint3_INFINITY_POINT3;
extern float NiPoint3_INFINITY_POINT3_y;
extern float NiPoint3_INFINITY_POINT3_z;

struct NiRefObject {
    virtual void Func0() throw();
    virtual void DeleteThis() throw();
    long m_uiRefCount;
};

struct Obj {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    NiRefObject counter;
};


struct BGSWorldLocation {
    NiPoint3 Point;
    uint8_t padc[0x4];
    TESForm* pSpace;
};

struct Ptr {
    Obj* ptr;
    Ptr(Obj* p) throw() : ptr(p) {}
    ~Ptr() throw() {
        if (ptr) {
            NiRefObject* c = &ptr->counter;
            if ((_InterlockedDecrement(&c->m_uiRefCount) & 0x3ff) == 0) {
                c->DeleteThis();
            }
        }
    }
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void* self, Obj** out) throw();
BGSWorldLocation* TESObjectREFR_GetWorldLocation(Obj* obj, BGSWorldLocation* tmp) throw();

class BGSAIWorldLocationPrimitive {
public:
    bool BGSAIWorldLocationPrimitive_GetWorldLocation(BGSWorldLocation& out);
};

bool BGSAIWorldLocationPrimitive::BGSAIWorldLocationPrimitive_GetWorldLocation(BGSWorldLocation& arWorldLocation)
{
    Obj* spref = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(this + 8, &spref);
    Ptr h(spref);
    BGSWorldLocation tmp;
    BGSWorldLocation tmp2;
    BGSWorldLocation* src;
    if (h.ptr) {
        src = TESObjectREFR_GetWorldLocation(h.ptr, &tmp2);
    } else {
        tmp.Point.x = NiPoint3_INFINITY_POINT3;
        tmp.Point.y = NiPoint3_INFINITY_POINT3_y;
        tmp.Point.z = NiPoint3_INFINITY_POINT3_z;
        tmp.pSpace = nullptr;
        src = &tmp;
    }
    arWorldLocation.Point = src->Point;
    arWorldLocation.pSpace = src->pSpace;
    return h.ptr != nullptr;
}
}   // namespace ns_BGSAIWorldLocationPrimitive_GetWorldLocation

// @f4 0x140009330  shared/ai/BGSAIWorldLocationPrimitive.cpp:334
namespace ns_BGSAIWorldLocationPrimitive_IsValid {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
protected:
    volatile uint32_t refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    uint32_t HandleIndex() const { return refCount >> 11; }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t value;
    uint32_t Index() const { return value & ((1u << IndexBits) - 1); }
    bool SameAge(const BSUntypedPointerHandle& other) const
    {
        return ((value ^ other.value) & (((1u << AgeBits) - 1) << IndexBits)) == 0;
    }
};

typedef BSUntypedPointerHandle<21, 5> UntypedHandle;
template <class T, class Handle = UntypedHandle> class BSPointerHandle : public Handle {};

struct HandleEntry {
    enum { kInUse = 1u << 26 };
    UntypedHandle handle;
    BSHandleRefObject* object;
};

extern "C" HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool IsValid(const BSPointerHandle<T>& handle)
    {
        const uint32_t index = handle.Index();
        const HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        bool valid = false;
        if ((entry.handle.value & HandleEntry::kInUse) && entry.handle.SameAge(handle))
            valid = entry.object->HandleIndex() == index;
        return valid;
    }
};

class TESObjectREFR;
class TESObjectCELL;
class TESWorldSpace;
class NiPoint3;

// Interface prefix through IsValid. The unnamed accessors are identified by
// their implementations in the two reference-backed location classes.
class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    virtual IAIWorldLocation* Clone() const;
    virtual void RecycleChildren() const;
    virtual bool IsRefInSameCellOrWorld(TESObjectREFR* ref) const;
    virtual float GetRefDistanceSqFrom(TESObjectREFR* ref) const;
    virtual bool IsRefAt(TESObjectREFR* ref) const;
    virtual float GetHeading() const;
    virtual const NiPoint3& GetPosition() const;
    virtual TESObjectCELL* GetCell() const;
    virtual TESWorldSpace* GetWorldSpace() const;
    virtual float GetOuterBoundRadius() const;
    virtual float GetRadius() const;
    virtual bool IsMobile() const;
    virtual bool GetPathingShouldOrientAtEnd() const;
    virtual bool UsesMinimumRadius() const;
    virtual float GetAngleTolerance() const;
    virtual bool GetWorldLocation(BGSWorldLocation& location) const;
    virtual bool IsRadiusLocation() const;
    virtual BSPointerHandle<TESObjectREFR> GetRefHandle() const;
    virtual bool IsValid() const;
};

class BGSAIWorldLocation : public IAIWorldLocation {};


class BGSAIWorldLocationPrimitive : public BGSTypedItem<BGSAIWorldLocationPrimitive, BGSAIWorldLocation> {
public:
    virtual bool IsValid() const;
private:
    BSPointerHandle<TESObjectREFR> refHandle;
    BGSPrimitive* primitive;
};

// src: PC_PDB_2019 0x140009330
bool BGSAIWorldLocationPrimitive::IsValid() const
{
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::IsValid(refHandle) &&
        (GetWorldSpace() || GetCell()) && primitive;
}
}   // namespace ns_BGSAIWorldLocationPrimitive_IsValid

// @f4 0x1400093c0  shared/ai/BGSAIWorldLocationPrimitive.cpp:340
// Always false (a trivial override).
bool BGSAIWorldLocationPrimitive_IsSpherical()
{
    return false;
}

// @f4 0x1400093d0  shared/ai/BGSAIWorldLocationPrimitive.cpp:346
// Always reports true; BGSAIWorldLocationPrimitive virtual slot 14.
bool BGSAIWorldLocationPrimitive_GetPreferSoftPathing()
{
	return true;
}

// @f4 0x140009510  shared/ai/BGSAIWorldLocationPrimitive.cpp:377
extern "C" {
void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(void* context, void* member);
void BGSLoadGameBuffer_LoadDataEndian(void* context, void* member, uint32_t first, uint32_t second);
}

void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5_wrapper(uint8_t* self, void* context)
{
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(context, self + 0x08);
    BGSLoadGameBuffer_LoadDataEndian(context, self + 0x70, 1, 1);
}

// @f4 0x140009560  shared/ai/BGSAIWorldLocationPrimitive.cpp:385
namespace ns_BGSAIWorldLocationPrimitive_InitLoadGame {
class BGSAIWorldLocationPrimitive;
class BGSLoadFormBuffer;
extern "C" void BGSAIWorldLocationPrimitive_Setup(void* self);

// src: PC_PDB_2019 0x140009560
void BGSAIWorldLocationPrimitive_InitLoadGame(BGSAIWorldLocationPrimitive* self, BGSLoadFormBuffer* aBuffer)
{
    BGSAIWorldLocationPrimitive_Setup(self);
}
}   // namespace ns_BGSAIWorldLocationPrimitive_InitLoadGame

// @f4 0x140009570  shared/ai/BGSAIWorldLocationPrimitive.cpp:65
namespace ns_BGSAIWorldLocationPrimitive_Allocate {
struct ObjectRefHandle
{
	uint32_t handle;  // 00
};

class TESObjectREFR
{
public:
	ObjectRefHandle* GetHandle(ObjectRefHandle* a_out) throw();  // the reference's handle
};

struct BGSAIWorldLocationPrimitive
{
	void BGSAIWorldLocationPrimitive_Setup() throw();  // queue

	uint64_t        unk00;   // 00
	ObjectRefHandle hRef;  // 08
};

class ITaskFactory
{
public:
	virtual void Unk00();
	virtual BGSAIWorldLocationPrimitive* Create();  // 08
};

extern ITaskFactory* BGSAIWorldLocationPrimitive_LocFactory;

// src: reasoned - creates a task aimed at the reference and queues it.
struct TaskRequest
{
	BGSAIWorldLocationPrimitive* BGSAIWorldLocationPrimitive_Allocate();

	TESObjectREFR* ref;  // 00
};

BGSAIWorldLocationPrimitive* TaskRequest::BGSAIWorldLocationPrimitive_Allocate()
{
	BGSAIWorldLocationPrimitive* task = BGSAIWorldLocationPrimitive_LocFactory->Create();
	ObjectRefHandle handle;
	task->hRef = *ref->GetHandle(&handle);
	task->BGSAIWorldLocationPrimitive_Setup();
	return task;
}
}   // namespace ns_BGSAIWorldLocationPrimitive_Allocate

// @f4 0x140009c40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAIWorldLocationPrimitive_lambda_d221eec0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSAIWorldLocationPrimitive_lambda_d221eec0_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSAIWorldLocationPrimitive_lambda_d221eec0_operator_call

// @f4 0x140009cc0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAIWorldLocationPrimitive_lambda_79b9f86e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSAIWorldLocationPrimitive_lambda_79b9f86e_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSAIWorldLocationPrimitive_lambda_79b9f86e_operator_call

// @f4 0x140009d90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAIWorldLocationPrimitive_lambda_903e78be_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAIWorldLocationPrimitive_lambda_903e78be_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSAIWorldLocationPrimitive_lambda_903e78be_operator_call

// @f4 0x140009de0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAIWorldLocationPrimitive_lambda_903e78be_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAIWorldLocationPrimitive_lambda_903e78be_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSAIWorldLocationPrimitive_lambda_903e78be_helper_func_cdecl

// @f4 0x140009e60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAIWorldLocationPrimitive_lambda_4634837b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSAIWorldLocationPrimitive_lambda_4634837b_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSAIWorldLocationPrimitive_lambda_4634837b_operator_call

// @f4 0x140009e80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAIWorldLocationPrimitive_lambda_4634837b_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSAIWorldLocationPrimitive_lambda_4634837b_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSAIWorldLocationPrimitive_lambda_4634837b_helper_func_cdecl

// @f4 0x140009eb0  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_TESObjectREFR {

// Stand-in owner of BGSLoadGameBuffer_LoadFormID_TESObjectREFR.  src: reasoned (staging file, no RTTI for it yet)
class BGSLoadGameBuffer {
public:
    bool BGSLoadGameBuffer_LoadFormID_TESObjectREFR(TESObjectREFR** out);
};

// Placeholder callees (Q9 debt): bound by address, signatures inferred from this call site.
extern bool     BGSLoadGameBuffer_LoadFormID(BGSLoadGameBuffer* helper, uint32_t* outHandle);
extern TESForm* TESForm_GetFormByNumericID(uint32_t handle);

bool BGSLoadGameBuffer::BGSLoadGameBuffer_LoadFormID_TESObjectREFR(TESObjectREFR** out)
{
    uint32_t handle = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(this, &handle);
    TESForm* form = TESForm_GetFormByNumericID(handle);
    *out = dynamic_cast<TESObjectREFR*>(form);
    return ok;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESObjectREFR

// @f4 0x140009f10  game/savegame/buffers/BGSLoadGameBuffer.h:136
namespace ns_BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5 {
struct TESForm;

// The reference the cast produces; only the flag word at +0x28 is looked at.
struct LocalTESObjectREFR
{
    char unk00[0x28];
    unsigned int flags28;
};

// The game's own type descriptors: TESForm (the source type) and the target type.
extern "C" const unsigned char TESForm_RTTI_Type_Descriptor[];
extern "C" const unsigned char TESObjectREFR_RTTI_Type_Descriptor[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
// Value written when the object carries none of the flags below.
extern "C" int BSUntypedPointerHandle_21_5_hNull;
extern "C" bool BGSLoadGameBuffer_LoadFormID(void* a_object, int* a_id);
extern "C" TESForm* TESForm_GetFormByNumericID(int a_id);
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(int* a_out, void* a_ref);

// Writes the value that goes with this object into a_out; a_id comes back from the object.
bool BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(void* a_object, int* a_out)
{
    int* dst = a_out;
    int id = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(a_object, &id);
    LocalTESObjectREFR* ref = (LocalTESObjectREFR*)RTDynamicCast(
        TESForm_GetFormByNumericID(id), 0, TESForm_RTTI_Type_Descriptor, TESObjectREFR_RTTI_Type_Descriptor, 0);
    if (ref && (ref->flags28 & 0x3ff) == 0) {
        *dst = BSUntypedPointerHandle_21_5_hNull;
        return ok;
    }
    int value;
    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&value, ref);
    *dst = value;
    return ok;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5

// @f4 0x140009fb0  game/savegame/buffers/BGSSaveGameBuffer.h:139
namespace ns_BGSSaveGameBuffer_SaveFormID_TESObjectREFR_BSUntypedPointerHandle_21_5 {

class TESForm {
public:
	virtual ~TESForm();
};

// Intrusive handle-ref base at +0x20 in TESObjectREFR.  src: PC_PDB_2019 0x140009fb0
class BSHandleRefObject {
public:
	virtual ~BSHandleRefObject();
	virtual void DeleteThis();

	uint32_t m_uiRefCount;
};

class TESObjectREFR : public TESForm {
public:
	char _pad[0x18];
	BSHandleRefObject handleRef;
};

template <class T>
class NiPointer {
public:
	T* m_pObject;
};

template <uint32_t FREE, uint32_t AGE>
class BSUntypedPointerHandle {
public:
	// Non-trivial copy forces MSVC x64 to pass this UDT by invisible reference.
	BSUntypedPointerHandle() {}
	BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : m_bits(other.m_bits) {}

	uint32_t m_bits;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
	// noalias: Library L0335 — game treats the out-pointer as not escaping.
	__declspec(noalias) static bool GetSmartPointer(
		BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle,
		NiPointer<T>& aspPointer);
};

// src: PC_PDB_2019 0x140009fb0
class BGSSaveGameBuffer {
public:
	virtual ~BGSSaveGameBuffer();

	void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

	template <class T, class Handle>
	void SaveFormID(BSPointerHandle<T, Handle> ahHandle, unsigned int aiUnusuedMetaDataArg);

	char Buffer[8];
	unsigned int iBufferSize;
	unsigned int iBufferPosition;
};

// Resolves the handle to a smart pointer, writes its form id, then releases.
// src: PC_PDB_2019 0x140009fb0
template <>
void BGSSaveGameBuffer::SaveFormID<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(
	BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahHandle,
	unsigned int aiUnusuedMetaDataArg)
{
	NiPointer<TESObjectREFR> spForm;
	spForm.m_pObject = 0;
	BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spForm);
	TESObjectREFR* pObject = spForm.m_pObject;
	SaveFormID(pObject, aiUnusuedMetaDataArg);
	if (pObject) {
		BSHandleRefObject* pRef = &pObject->handleRef;
		uint32_t uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&pRef->m_uiRefCount));
		if ((uiNewRefCount & 0x3FF) == 0) {
			pRef->DeleteThis();
		}
	}
}
}   // namespace ns_BGSSaveGameBuffer_SaveFormID_TESObjectREFR_BSUntypedPointerHandle_21_5

// @f4 0x14000a030  bscore/bsautolock.h:99
namespace ns_BSAutoLock_BSReadWriteLock_BSAutoLockWriteLockPolicy_ctor {
extern "C" {
    void BSReadWriteLock_LockForWrite(void*);
}

struct Holder {
    void* ptr;
};

Holder* BSAutoLock_BSReadWriteLock_BSAutoLockWriteLockPolicy_ctor(Holder* self, void* arLock)
{
    self->ptr = arLock;
    BSReadWriteLock_LockForWrite(arLock);
    return self;
}
}   // namespace ns_BSAutoLock_BSReadWriteLock_BSAutoLockWriteLockPolicy_ctor

// @f4 0x14000a080  bsmain/bspointerhandlesmartpointer.h:69
namespace ns_BSPointerHandleSmartPointer_ctor_TESObjectREFR_BGSAIWorldLocationPrimitive {
extern "C" {
    void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
}

struct Holder {
    void* ptr;
};

Holder* BSPointerHandleSmartPointer_ctor_TESObjectREFR_BGSAIWorldLocationPrimitive(Holder* self, void* ahHandle)
{
    self->ptr = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahHandle, self);
    return self;
}
}   // namespace ns_BSPointerHandleSmartPointer_ctor_TESObjectREFR_BGSAIWorldLocationPrimitive

// @f4 0x14000a0b0  bsmain/bspointerhandlesmartpointer.h:79
namespace ns_BSPointerHandleSmartPointer_ctor_TESObjectREFR_BGSAIWorldLocationPrimitive_2 {
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void* obj, void* out);

struct Holder0b0 {
    void* ptr;
};

Holder0b0* BSPointerHandleSmartPointer_ctor_TESObjectREFR_BGSAIWorldLocationPrimitive_2(Holder0b0* self, void* ahHandle)
{
    self->ptr = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ahHandle, self);
    return self;
}
}   // namespace ns_BSPointerHandleSmartPointer_ctor_TESObjectREFR_BGSAIWorldLocationPrimitive_2

// @f4 0x14000a2c0  gamebryo/corelibs/nimain/nismartpointer.h:119
struct HandleReference
{
    virtual void Destroy();
    virtual void DeleteThis();
    long referenceState;
};

struct ObjectReference
{
    HandleReference* GetHandleReference()
    {
        const size_t handleReferenceOffset = 0x20;
        return reinterpret_cast<HandleReference*>(
            this + handleReferenceOffset);
    }
};

void NiPointer_TESObjectREFR_dtor(ObjectReference* const* reference)
{
    ObjectReference* object = *reference;
    if (object)
    {
        HandleReference* handle = object->GetHandleReference();
        const long countMask = 0x3ff;
        long state = _InterlockedExchangeAdd(&handle->referenceState, -1) - 1;
        if ((state & countMask) == 0)
            return handle->DeleteThis();
    }
}

// @f4 0x14000a2f0
namespace ns_BGSAIWorldLocationPrimitive_dtor {
extern "C" void BGSAIWorldLocation_dtor(void* self);

// src: PC_PDB_2019 0x14000a2f0
void BGSAIWorldLocationPrimitive_dtor(void* self)
{
    BGSAIWorldLocation_dtor(self);
}
}   // namespace ns_BGSAIWorldLocationPrimitive_dtor

// @f4 0x14000a300
struct RefObj_a300 {
    virtual void vfunc0();
    virtual void vfunc1();
    volatile long refCount;
};

struct Holder_a300 {
    void* pad;
    RefObj_a300* obj;
};

void BSPointerHandleManager_Entry_dtor(Holder_a300* self)
{
    RefObj_a300* ref = self->obj;
    if (!ref)
        return;
    long n = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
    if ((n & 0x3ff) != 0)
        return;
    ref->vfunc1();
}

// @f4 0x14000a330  bspathfinding/BSPathfind.h:124
namespace ns_FindTriangleForLocationFilter_dtor {
// The destructor of FindTriangleForLocationFilter: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class FindTriangleForLocationFilter {
public:
    virtual ~FindTriangleForLocationFilter();
};

FindTriangleForLocationFilter::~FindTriangleForLocationFilter()
{
}
}   // namespace ns_FindTriangleForLocationFilter_dtor

// @f4 0x14000a340
namespace ns_FindTriangleForLocationFilterCheckDeltaZ_dtor {
// vtable of FindTriangleForLocationFilter (src: RTTI .?AUFindTriangleForLocationFilter@@)
extern const void* const FindTriangleForLocationFilter_vftable[];

// src: RTTI (constructor of FindTriangleForLocationFilter with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructFindTriangleForLocationFilter(FindTriangleForLocationFilter* object)
{
    object->vtable = FindTriangleForLocationFilter_vftable;
}
}   // namespace ns_FindTriangleForLocationFilterCheckDeltaZ_dtor

// @f4 0x14000a350  bsmain/BSPointerHandle.h:283
// Copies a 32-bit value from source to destination and returns the destination.
uint32_t* BSPointerHandle_operator_assign(uint32_t* destination, const uint32_t* source)
{
    *destination = *source;
    return destination;
}

// @f4 0x14000a360  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BSHandleRefObject_operator_assign {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

class BSHandleRefObjectPtr
{
public:
    BSHandleRefObjectPtr& operator=(BSHandleRefObject* object);

    BSHandleRefObject* object;
};

// src: reasoned name (smart-pointer assignment; the handle count lives in the low 10 bits of the reference count)
BSHandleRefObjectPtr& BSHandleRefObjectPtr::operator=(BSHandleRefObject* newObject)
{
    BSHandleRefObject* oldObject = object;
    if (oldObject != newObject) {
        if (newObject) {
            newObject->IncRefCount();
        }
        object = newObject;
        if (oldObject) {
            oldObject->DecRefCount();
        }
    }
    return *this;
}
}   // namespace ns_NiPointer_BSHandleRefObject_operator_assign

// @f4 0x14000a3b0  gamebryo/corelibs/nimain/nismartpointer.h:155
struct Ref3b0 {
    virtual void f0() {}
    virtual void f1() {}
    long refcount;
};

struct Big3b0 {
    char pad[0x20];
    Ref3b0 ref;
};

struct Holder3b0 {
    Big3b0* ptr;
};

Holder3b0* NiPointer_TESObjectREFR_operator_assign_BGSAIWorldLocationPrimitive(Holder3b0* self, Big3b0* obj)
{
    Big3b0* old = self->ptr;
    if (old == obj)
        return self;
    if (obj)
        _InterlockedIncrement(&obj->ref.refcount);
    self->ptr = obj;
    if (!old)
        return self;
    Ref3b0* r = &old->ref;
    long n = _InterlockedDecrement(&r->refcount);
    if ((n & 0x3ff) == 0)
        r->f1();
    return self;
}

// @f4 0x14000a490  gamebryo/corelibs/nimain/NiMatrix3.inl:274
namespace ns_NiMatrix3_operator_mul_NiPoint3 {
// src: RTTI (NiMatrix3Array allocates 0x30-byte elements); three rows of
// four floats, the fourth lane padding each row to a 16-byte stride.
struct NiMatrix3
{
    float row0[4];
    float row1[4];
    float row2[4];

    NiPoint3 operator*(const NiPoint3& v) const;
};

// Matrix times column vector.
NiPoint3 NiMatrix3::operator*(const NiPoint3& v) const
{
    NiPoint3 out;
    out.x = row0[0] * v.x + row1[0] * v.y + row2[0] * v.z;
    out.y = row0[1] * v.x + row1[1] * v.y + row2[1] * v.z;
    out.z = row0[2] * v.x + row1[2] * v.y + row2[2] * v.z;
    return out;
}
}   // namespace ns_NiMatrix3_operator_mul_NiPoint3

// @f4 0x14000a540  gamebryo/corelibs/nimain/NiTransform.h:193
namespace ns_NiTransform_operator_mul_NiPoint3 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    float x;
    float y;
    float z;
};

// A point padded and aligned for packed arithmetic.
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& akPoint) : NiPoint3(akPoint.x, akPoint.y, akPoint.z) {}
    NiPoint3A(float afX, float afY, float afZ) : NiPoint3(afX, afY, afZ) {}
    NiPoint3A(const __m128& akQuad) { _mm_store_ps(&x, akQuad); }

    __m128 Quad() const { return _mm_load_ps(&x); }

    NiPoint3A operator+(const NiPoint3A& akOther) const { return NiPoint3A(_mm_add_ps(Quad(), akOther.Quad())); }
    NiPoint3A operator*(float afScale) const { return NiPoint3A(_mm_mul_ps(_mm_set1_ps(afScale), Quad())); }
};

class NiMatrix3 {
public:
    NiPoint3A operator*(const NiPoint3& akPoint) const
    {
        NiPoint3A kResult;
        kResult.x = akPoint.x * m_pEntry[0][0] + akPoint.y * m_pEntry[1][0] + akPoint.z * m_pEntry[2][0];
        kResult.y = akPoint.x * m_pEntry[0][1] + akPoint.y * m_pEntry[1][1] + akPoint.z * m_pEntry[2][1];
        kResult.z = akPoint.x * m_pEntry[0][2] + akPoint.y * m_pEntry[1][2] + akPoint.z * m_pEntry[2][2];
        return kResult;
    }

    __declspec(align(16)) float m_pEntry[3][4];
};

class NiTransform {
public:
    NiPoint3A operator*(const NiPoint3& arPoint) const;

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PC_PDB_2019 0x14000a540
NiPoint3A NiTransform::operator*(const NiPoint3& arPoint) const
{
    return NiPoint3A(m_Rotate * arPoint) * m_fScale + NiPoint3A(m_Translate);
}
}   // namespace ns_NiTransform_operator_mul_NiPoint3

// @f4 0x14000a6a0
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSAIWorldLocationPrimitive {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSAIWorldLocation_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSAIWorldLocationPrimitive(void* object, uint32_t flags)
{
    BGSAIWorldLocation_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSAIWorldLocationPrimitive

// @f4 0x14000a700
namespace ns_BGSAIWorldLocationPrimitive_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSAIWorldLocation_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSAIWorldLocationPrimitive_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSAIWorldLocation_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSAIWorldLocationPrimitive_scalar_deleting_dtor

// @f4 0x14000a760
namespace ns_FindTriangleForLocationFilter_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char FindTriangleForLocationFilter_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FindTriangleForLocationFilter_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &FindTriangleForLocationFilter_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_FindTriangleForLocationFilter_scalar_deleting_dtor

// @f4 0x14000a7b0
namespace ns_FindTriangleForLocationFilterCheckDeltaZ_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char FindTriangleForLocationFilter_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FindTriangleForLocationFilterCheckDeltaZ_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &FindTriangleForLocationFilter_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_FindTriangleForLocationFilterCheckDeltaZ_scalar_deleting_dtor

// @f4 0x14000a800
typedef void (*ElementConstructor)(void* element);

void vector_constructor_iterator(void* storage, size_t elementSize, int32_t count,
                   ElementConstructor construct)
{
    char* current = static_cast<char*>(storage);
    while (--count >= 0)
    {
        construct(current);
        current += elementSize;
    }
}

// @f4 0x14000a8a0  bsmain/bspointerhandlemanager.h:269
namespace ns_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle {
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

struct TESObjectREFR {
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

__forceinline BSPointerHandle GetHandle(TESObjectREFR* apObject) {
    BSPointerHandle h;
    if (apObject->kRefObj.IsHandleValid()) {
        uint32_t idx = apObject->kRefObj.GetHandleEntryIndex();
        h.uiHandle = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[idx].GetAge() | idx;
    }
    return h;
}

// Acquires or allocates a managed pointer handle for the target handle-ref object.
// src: PC_PDB_2019 0x14000a8a0
BSPointerHandle __fastcall CreateHandle(TESObjectREFR* apPtr) {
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
}   // namespace ns_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle

// @f4 0x14000aac0  bsmain/bspointerhandlemanager.h:534
namespace ns_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_GetHandle {
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull_address;

struct RefObjAac0 {
    char pad[0x28];
    uint32_t ref;
};

struct SelfAac0 {
    uint32_t field;
};

void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(SelfAac0* self);

SelfAac0* BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_GetHandle(SelfAac0* self, RefObjAac0* apPtr)
{
    if (!apPtr || (apPtr->ref & 0x3ff)) {
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(self);
        return self;
    }
    self->field = BSUntypedPointerHandle_21_5_hNull_address;
    return self;
}
}   // namespace ns_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_GetHandle

// @f4 0x14000ab60  bsmain/bspointerhandlemanager.h:460
namespace ns_BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive {
// src: PC_PDB_2019 0x14000ab60

// Base of every object a pointer handle can hold: a vtable, then the reference count.  The low ten
// bits of the count hold the number of handle references, the owning handle's index sits above bit 11.
class BSHandleRefObject
{
public:
	virtual void Unk_00();
	virtual void DeleteThis() throw();

	void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
	void DecRef() throw()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
			DeleteThis();
	}
	uint32_t GetHandleIndex() const { return static_cast<uint32_t>(m_uiRefCount) >> 11; }

	volatile long m_uiRefCount;	// 0x08
};


// A reference keeps its handle-counted part at 0x20.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRef();
	}

	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRef();
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
		return *this;
	}

	// Takes apObject, reading the held object out first and releasing it last.
	void Set(T* apObject) throw()
	{
		T* pOld = m_pObject;
		if (pOld != apObject)
		{
			if (apObject)
				apObject->IncRef();
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
	}

	operator T*() const { return m_pObject; }

	T* m_pObject;	// 0x00
};

// A handle: 21 bits of slot index, 5 bits of age and a used flag.
template <int kBlockBits, int kHandleBits>
class BSUntypedPointerHandle
{
public:
	uint32_t uiHandle;	// 0x00
};


struct HandleEntry
{
	uint32_t uiHandle;		// 0x00
	uint32_t uiUnk04;		// 0x04
	BSHandleRefObject* pObject;	// 0x08, points 0x20 into the object
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_address[];

template <class T, class HandleManagerT>
class BSPointerHandleManagerInterface
{
public:
	typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > Handle;

	static bool GetSmartPointer(Handle& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Resolves aHandle into spSmartPointerOut and clears the handle if the slot no longer belongs to it.
template <>
bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Handle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
	uint32_t uiHandle = aHandle.uiHandle;
	if (uiHandle)
	{
		uint32_t uiIndex = uiHandle & 0x1fffff;
		uint32_t uiAge = uiHandle & 0x3e00000;
		HandleEntry* pEntry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_address[uiIndex];
		spSmartPointerOut.Set(pEntry->pObject ? static_cast<TESObjectREFR*>(pEntry->pObject) : 0);
		if ((pEntry->uiHandle & 0x4000000) == 0
			|| (pEntry->uiHandle & 0x3e00000) != uiAge
			|| static_cast<TESObjectREFR*>(spSmartPointerOut)->GetHandleIndex() != uiIndex)
		{
			aHandle.uiHandle = 0;
			spSmartPointerOut = 0;
		}
	}
	else
	{
		spSmartPointerOut = 0;
	}
	return spSmartPointerOut != 0;
}
}   // namespace ns_BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive

// @f4 0x14000ac90  bsmain/bspointerhandlemanager.h:427
namespace ns_BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2 {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;

    void IncRef() {
        _InterlockedIncrement(&refCount);
    }

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TargetObj {
    uint8_t pad[0x20];
    NiRefObject ref;
};

struct HandleEntry {
    uint32_t flags;
    uint32_t pad;
    NiRefObject* objRef;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_address[];

struct SmartPtr {
    TargetObj* ptr;

    void Assign(TargetObj* p) {
        TargetObj* old = ptr;
        if (old != p) {
            if (p) {
                p->ref.IncRef();
            }
            ptr = p;
            if (old) {
                old->ref.DecRef();
            }
        }
    }

    void Clear() {
        TargetObj* old = ptr;
        ptr = NULL;
        if (old) {
            old->ref.DecRef();
        }
    }
};

// Resolves a handle into a ref-counted smart pointer and clears stale entries.
// src: reasoned name
bool __fastcall ResolveHandle(const uint32_t* aHandle, SmartPtr& spSmartPointerOut) {
    uint32_t id = *aHandle;
    if (id != 0) {
        uint32_t index = id & 0x1FFFFF;
        uint32_t age = id & 0x3E00000;
        HandleEntry* entry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_address[index];
        NiRefObject* r = entry->objRef;
        TargetObj* target = r ? reinterpret_cast<TargetObj*>(reinterpret_cast<uintptr_t>(r) - 0x20) : NULL;
        spSmartPointerOut.Assign(target);
        uint32_t flags = entry->flags;
        if ((flags & 0x4000000) == 0 || (flags & 0x3E00000) != age || (static_cast<uint32_t>(spSmartPointerOut.ptr->ref.refCount) >> 11) != index) {
            spSmartPointerOut.Assign(NULL);
        }
    } else {
        if (spSmartPointerOut.ptr) {
            spSmartPointerOut.Clear();
        }
    }
    return spSmartPointerOut.ptr != NULL;
}
}   // namespace ns_BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2

// @f4 0x14000aef0  bsmain/bspointerhandlemanager.h:502
namespace ns_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_IsValid {
extern "C" char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_address[];

struct HandleEntry_aef0 {
    uint32_t flags;
    uint32_t pad;
    void* ptr;
};

bool BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_IsValid(uint32_t* aHandle)
{
    uint32_t h = *aHandle;
    uint32_t idx = h & 0x1fffff;
    HandleEntry_aef0* entry = (HandleEntry_aef0*)(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_address + (uint64_t)idx * 16);
    uint32_t flags = entry->flags;
    if ((flags & (1u << 26)) == 0 || ((flags ^ h) & 0x3e00000) != 0)
        return false;
    uint32_t v = *(uint32_t*)((char*)entry->ptr + 8);
    return (v >> 11) == idx ? true : false;
}
}   // namespace ns_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_IsValid

// @f4 0x14000af40  bsmain/bspointerhandlemanager.h:193
bool BSPointerHandleManager_Entry_IsValid(uint32_t* handlePtr, uint32_t idx)
{
    uint32_t v = *handlePtr;
    if ((v & (1u << 26)) == 0 || (v & 0x3e00000) != idx)
        return false;
    return true;
}

// @f4 0x14000af90  bscore/bsautolock.h:79
namespace ns_BSAutoLockWriteLockPolicy_BSReadWriteLock_Lock {

template <class T>
struct BSAutoLockWriteLockPolicy;

template <>
struct BSAutoLockWriteLockPolicy<BSReadWriteLock>
{
    static void Lock(BSReadWriteLock& aLock);
};

// src: PC_PDB_2019 0x14000af90
void BSAutoLockWriteLockPolicy<BSReadWriteLock>::Lock(BSReadWriteLock& aLock)
{
    aLock.LockForWrite();
}
}   // namespace ns_BSAutoLockWriteLockPolicy_BSReadWriteLock_Lock

// @f4 0x14000afb0  bsmain/BSPointerHandle.h:186
// A 32-bit flags word.
struct Flags {
    uint32_t flags;

    uint32_t BSUntypedPointerHandle_21_5_QAge() const;
};

// Returns bits 21-25 of the flags word, left in place.
uint32_t Flags::BSUntypedPointerHandle_21_5_QAge() const
{
    return flags & 0x3E00000;
}

// @f4 0x14000afc0  bsmain/bspointerhandlemanager.h:196
// Returns bits 21-25 of a 32-bit flags word, left in place.
uint32_t BSPointerHandleManager_Entry_QAge(const uint32_t* flags)
{
    return *flags & 0x3E00000;
}

// @f4 0x14000afd0  shared/tesforms/world/TESObjectREFR.h:675
// Returns the pointer stored at offset 0x100 of an object.
void* TESObjectREFR_QExtra_BGSAIWorldLocationPrimitive(void* const* object)
{
    return object[0x100 / sizeof(void*)];
}

// @f4 0x14000afe0  bsmain/BSHandleRefObject.inl:130
namespace ns_BSHandleRefObject_QHandleEntryIndex {
struct BSHandleRefObject {
    void* f000;
    unsigned int m_uiRefCount;
    unsigned int QHandleEntryIndex();
};

// src: reasoned - shift of the dword at 0x8
unsigned int BSHandleRefObject::QHandleEntryIndex()
{
    return m_uiRefCount >> 0xb;
}
}   // namespace ns_BSHandleRefObject_QHandleEntryIndex

// @f4 0x14000aff0  bsmain/BSPointerHandle.h:189
// Returns the low 21 bits of a 32-bit flags word.
uint32_t BSUntypedPointerHandle_21_5_QIndex(const uint32_t* flags)
{
    return *flags & 0x1FFFFF;
}

// @f4 0x14000b000  bscore/bstsingleton.h:200
extern void* BSTSingletonSDMBase_pinstanceS_Pathing;

// Returns the global pointer stored at BSTSingletonSDMBase_pinstanceS_Pathing.
void* BSTSingletonSDM_Pathing_BSTSingletonSDMOpStaticBuffer_QInstance()
{
    return BSTSingletonSDMBase_pinstanceS_Pathing;
}

// @f4 0x14000b010  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_Pathing {
extern void* BSTSingletonSDMBase_pinstanceS_Pathing;

// Returns the global pointer stored at BSTSingletonSDMBase_pinstanceS_Pathing.
void* BSTSingletonSDMBase_QInstance_Pathing()
{
    return BSTSingletonSDMBase_pinstanceS_Pathing;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_Pathing

// @f4 0x14000b020  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_Pathing {
extern void* BSTSingletonSDMBase_pinstanceS_Pathing;

// Returns the address of the global slot BSTSingletonSDMBase_pinstanceS_Pathing.
void** BSTSingletonSDMBase_QInstancePtr_Pathing()
{
    return &BSTSingletonSDMBase_pinstanceS_Pathing;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_Pathing

// @f4 0x14000b030  bsmain/bspointerhandlemanager.h:211
// Returns the low 21 bits of a 32-bit flags word.
uint32_t BSPointerHandleManager_Entry_QNextFreeEntry(const uint32_t* flags)
{
    return *flags & 0x1FFFFF;
}

// @f4 0x14000b040  shared/misc/BGSPrimitive.h:82
namespace ns_BGSPrimitive_QRadii {
struct BGSPrimitive
{
    uint8_t unk00[0xC];
    uint8_t value; // 0x0C
    uint8_t* QRadii();
};

// Returns the address of the member at offset 0xC.
uint8_t* BGSPrimitive::QRadii()
{
    return &value;
}
}   // namespace ns_BGSPrimitive_QRadii

// @f4 0x14000b050  bsmain/BSHandleRefObject.inl:120
// Returns the low 10 bits of the word stored at offset 8.
struct Unk {
    void* unk00;
    unsigned int unk08;
};

unsigned int BSHandleRefObject_QRefCount(Unk* obj) {
    return obj->unk08 & 0x3ff;
}

// @f4 0x14000b060  gamebryo/corelibs/nimain/NiTransform.h:86
struct Record
{
    __m128 field00, field10, field20;
    __m128 value;
};

// src: reasoned - copies the record's aligned vector to the destination.
__m128* CopyRecordVector(const Record* record, __m128* destination)
{
    *destination = record->value;
    return destination;
}

// @f4 0x14000b070  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_QType {
struct StaticTypeIdentity;
extern const StaticTypeIdentity BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName;

class BGSAIWorldLocationPrimitive;
class BGSAIWorldLocation;

template <class Item, class Base>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSAIWorldLocationPrimitive, BGSAIWorldLocation> {
public:
    virtual const void* QType() const;
};

const void* BGSTypedItem<BGSAIWorldLocationPrimitive, BGSAIWorldLocation>::QType() const
{
    return &BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_QType

// @f4 0x14000b080  gamebryo/corelibs/nimain/NiMatrix3.h:217
void* NiMatrix3_QXMCol(__m128* src, void* dest, uint32_t idx)
{
    __m128 v = src[idx];
    _mm_store_ps((float*)dest, v);
    return dest;
}

// @f4 0x14000b0a0  gamebryo/corelibs/nimain/NiPoint4.h:79
void* NiPoint4_QXMVector(const float* source, float* destination)
{
    _mm_store_ps(destination, _mm_load_ps(source));
    return destination;
}

// @f4 0x14000b0b0  gamebryo/corelibs/nimain/nismartpointer.h:82
struct RefObj_b0b0 {
    virtual void vfunc0();
    virtual void vfunc1();
    volatile long refCount;
};

void NiPointer_BSHandleRefObject_Release(void* unused, RefObj_b0b0* obj)
{
    if (!obj)
        return;
    long n = _InterlockedExchangeAdd(&obj->refCount, -1) - 1;
    if ((n & 0x3ff) != 0)
        return;
    obj->vfunc1();
}

// @f4 0x14000b0e0  gamebryo/corelibs/nimain/nismartpointer.h:82
struct RefObj_b0e0 {
    virtual void vfunc0();
    virtual void vfunc1();
    volatile long refCount;
};

struct Holder_b0e0 {
    char pad[0x20];
    RefObj_b0e0 ref;
};

void NiPointer_TESObjectREFR_Release(void* unused, Holder_b0e0* holder)
{
    if (!holder)
        return;
    RefObj_b0e0* ref = &holder->ref;
    long n = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
    if ((n & 0x3ff) != 0)
        return;
    ref->vfunc1();
}

// @f4 0x14000b110  bsmain/BSPointerHandle.h:203
// BSUntypedPointerHandle_21_5_Set: OR two masks and store to the out dword.
// src: reasoned â€” register operands show a plain int-or combine.
void BSUntypedPointerHandle_21_5_Set(int* out, int a, int b) { *out = a | b; }

// @f4 0x14000b120  bsmain/BSPointerHandle.h:196
namespace ns_BSUntypedPointerHandle_21_5_SetBitwiseNull {
struct Obj {
    int m_value;
};

void BSUntypedPointerHandle_21_5_SetBitwiseNull(Obj* self) { self->m_value = 0; }
}   // namespace ns_BSUntypedPointerHandle_21_5_SetBitwiseNull

// @f4 0x14000b130  bsmain/BSHandleRefObject.inl:141
struct Holder130a { void* ptr; uint32_t raw; };

void BSHandleRefObject_SetHandleEntryIndex(Holder130a* self, uint32_t value)
{
    self->raw &= 0x3ff;
    self->raw |= (value << 11) | (1u << 10);
}

// @f4 0x14000b150  bsmain/bspointerhandlemanager.h:202
struct Self {

    unsigned int value;
};

// src: reasoned - sets flag bits in the dword at 0x0
void BSPointerHandleManager_Entry_SetInUse(Self* self)
{
    self->value |= 0x4000000;
}

// @f4 0x14000b160  gamebryo/corelibs/nimain/NiTransform.h:87
struct VectorHolder
{
    uint8_t header[0x30];
    __m128 value;   // 0x30
};

// Stores a 16-byte aligned vector into the member at offset 0x30.
void NiTransform_SetTranslateScale(VectorHolder* holder, const __m128* value)
{
    holder->value = *value;
}

// @f4 0x14000b170  gamebryo/corelibs/nimain/NiMatrix3.h:224
// Stores the vector at index.
void NiMatrix3_SetXMCol(__m128* vectors, uint32_t index, const __m128& value)
{
    vectors[index] = value;
}

// @f4 0x14000b180  gamebryo/corelibs/nimain/NiPoint4.h:87
// NiPoint4_SetXMVector: copy one aligned 16-byte SSE vector from src to dst.
void NiPoint4_SetXMVector(__m128* dst, const __m128* src) {
    *dst = *src;
}

// @f4 0x14000b190  bscore/bsautolock.h:80
namespace ns_BSAutoLockWriteLockPolicy_BSReadWriteLock_Unlock {

template <class T>
struct BSAutoLockWriteLockPolicy;

template <>
struct BSAutoLockWriteLockPolicy<BSReadWriteLock>
{
    static void Unlock(BSReadWriteLock& aLock);
};

// src: PC_PDB_2019 0x14000b190
void BSAutoLockWriteLockPolicy<BSReadWriteLock>::Unlock(BSReadWriteLock& aLock)
{
    aLock.UnlockWrite();
}
}   // namespace ns_BSAutoLockWriteLockPolicy_BSReadWriteLock_Unlock

// @f4 0x14000b1a0  gamebryo/corelibs/nimain/NiMatrix3.h:258
// Does nothing (an empty override or callback).
void NiMatrix3_Verify()
{
}

// @f4 0x14000b1b0  WindowsKits/8.0/include/um/directxmathconvert.inl:728
// Returns the 128-bit vector stored at the argument.
__m128 DirectX_XMLoadFloat4A(__m128* p)
{
    return *p;
}

// @f4 0x14000b1c0  WindowsKits/8.0/include/um/directxmathconvert.inl:1611
void DirectX_XMStoreFloat4A(__m128* destination, const __m128* source)
{
    *destination = *source;
}

// @f4 0x14000b1d0  WindowsKits/8.0/include/um/directxmathvector.inl:2737
__m128 DirectX_XMVectorAdd(const __m128* left, const __m128* right)
{
    return _mm_add_ps(*left, *right);
}

// @f4 0x14000b1e0  WindowsKits/8.0/include/um/directxmathvector.inl:2907
__m128 DirectX_XMVectorMultiply(const __m128* left, const __m128* right)
{
    return _mm_mul_ps(*left, *right);
}

// @f4 0x14000b1f0  WindowsKits/8.0/include/um/directxmathvector.inl:99
// Broadcast a scalar float across all four lanes of the vector.
__m128 DirectX_XMVectorReplicate(float f)
{
    return _mm_set1_ps(f);
}

// @f4 0x14000b200  gamebryo/corelibs/nimain/nismartpointer.h:191
// Holds one pointer as its first member.
struct FirstPointer
{
    void* unk00;   // 00
};

void* NiPointer_BSHandleRefObject_getPtr(FirstPointer* self)
{
    return self->unk00;
}

// @f4 0x14299fed0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationPrimitive {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationPrimitive();
void atexit_atonexit(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationPrimitive()
{
    int count = 0x1fffff;
    Entry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationPrimitive);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationPrimitive

// @f4 0x14299ff00  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSAIWorldLocationPrimitive {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void BSReadWriteLock_ctor(void* object);

// Forwards the address of a global object to BSReadWriteLock_ctor in tail position.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSAIWorldLocationPrimitive() {
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSAIWorldLocationPrimitive

// @f4 0x14299ff10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationPrimitive {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationPrimitive();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationPrimitive()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationPrimitive);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationPrimitive

// @f4 0x14299ff20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocationPrimitive {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocationPrimitive();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocationPrimitive()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocationPrimitive);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocationPrimitive

// @f4 0x14299ff30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationPrimitive {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationPrimitive();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationPrimitive()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationPrimitive);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationPrimitive

// @f4 0x14299ff40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocationPrimitive {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocationPrimitive();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocationPrimitive()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocationPrimitive);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocationPrimitive

// @f4 0x14299ff50  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName();
extern uint64_t BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName() {
    BSFixedString_ctor(&BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName

// @f4 0x14299ff70  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSAIWorldLocationPrimitive[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSAIWorldLocationPrimitive()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSAIWorldLocationPrimitive, 0);
}

// @f4 0x142b51680
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationPrimitive {
// Reference-counted object: virtual slots, then a 32-bit count.
struct NiRefObject {
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    long m_uiRefCount;
};

// One table entry: an object pointer and an unused 64-bit field.
struct CountedEntry {
    NiRefObject* object;
    uint64_t field_8;
};

extern CountedEntry BSTSingletonSDMBase_pinstanceS_Pathing;

// Walks the table backwards from its end, releasing each object reference.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationPrimitive() {
    int index = 0x1fffff;
    CountedEntry* cursor = &BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; index >= 0; --index) {
        --cursor;
        NiRefObject* object = cursor->object;
        if (object != 0) {
            if ((_InterlockedDecrement(&object->m_uiRefCount) & 0x3ff) == 0) {
                object->VirtualSlot1();
            }
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationPrimitive

// @f4 0x142b516e0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationPrimitive()
{
}

// @f4 0x142b516f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocationPrimitive {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocationPrimitive()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocationPrimitive

// @f4 0x142b51700
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationPrimitive {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationPrimitive()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationPrimitive

// @f4 0x142b51710
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocationPrimitive {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocationPrimitive()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocationPrimitive

// @f4 0x142b51720
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName
