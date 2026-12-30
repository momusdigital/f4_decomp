// Functions of shared/water/TESWater in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIREFOBJECT_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint2.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include <stddef.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <utility>
#include <string.h>
#include "MemoryManager.h"
#include "shared/ChildBounds.h"
#include "shared/ChildCollection.h"
#include "shared/ChildData.h"
#include "shared/ChildListener.h"
#include "shared/ChildShape.h"
#include "shared/CollisionDetector.h"
#include "shared/CollisionQuery.h"
#include "shared/DispatchField.h"
#include "shared/DispatchSource.h"
#include "shared/Filter.h"
#include "shared/ManagedObject.h"
#include "shared/NiTNewInterface.h"
#include "shared/OwnedRef.h"
#include "shared/OwnerStandIn.h"
#include "shared/QueryFilterData.h"
#include "shared/RefBase.h"
#include "shared/Shape.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "shared/Vector4.h"
#include "shared/Walker.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeKeyPath.h"
#include "Setting.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "shared/NiTMapItem.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "shared/RefCounted.h"
#include "fields/TESWaterReflections.h"
#include "fields/TESWaterSystem.h"
#include "fields/ImageSpaceEffectDepthOfField.h"
#include "types/NiRTTI.h"
#include "types/TESWaterForm.h"
#include "types/TESObjectCELL.h"
#include "types/ImageSpaceEffectParam.h"
#include "BSFixedString.h"
#include "types/NiNode.h"
#include "types/TESWaterReflections.h"
#include "types/TESWaterNormals.h"
#include "types/TESWaterDisplacement.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSWaterShaderMaterial.h"
#include "types/BSShaderMaterial.h"
#include "enums/BSVisit.h"

// @f4 0x1407db450  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESWater_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1407db470  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TESWater_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::TESWater_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1407db4b0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:74
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_TESWater(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}

// @f4 0x1407db4d0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_TESWater(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}

// @f4 0x1407db500  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:691
// Reasoned: the absolute value of four floats (clears the sign bits).
__m128i hkMath_quadFabs_TESWater(const __m128i& value)
{
    return _mm_srli_epi32(_mm_slli_epi32(value, 1), 1);
}

// @f4 0x1407db520  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESWater_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1407db530  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESWater_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESWater_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESWater_lambda_3917b636_operator_call

// @f4 0x1407db580  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESWater_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESWater_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESWater_lambda_4b841932_operator_call

// @f4 0x1407db5d0  shared/water/TESWater.cpp:281
namespace ns_TESWaterObject_ctor {
extern uint32_t NiRefObject_ms_uiObjects;
void NiPlane_ctor(void*) throw();
void BSTArrayHeapAllocator_ctor(void*) throw();
void BSTArrayBase_ctor(void*) throw();

class NiRefObject {
public:
    NiRefObject() throw() : m_uiRefCount(0) {
        _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject() throw() {}
    virtual void DeleteThis() throw() {}

    uint32_t m_uiRefCount;
};

struct NiPlane {
    NiPlane() throw() {
        NiPlane_ctor(this);
    }
    uint64_t a;
    uint64_t b;
};

template <class T>
class NiPointer {
public:
    NiPointer() throw() : ptr(0) {}
    NiPointer& operator=(T* p) throw() {
        T* old = ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement((long*)&p->m_uiRefCount);
            }
            ptr = p;
            if (old) {
                long fc_t1 = _InterlockedDecrement ( ( long * ) & old -> m_uiRefCount ) ;
                if ( fc_t1 == 0 ) {
                    old->DeleteThis();
                }
            }
        }
        return *this;
    }
    T* ptr;
};

class ObjArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ObjArray() throw() {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor((uint8_t*)this + 0x10);
    }
};

class TESWaterObject : public NiRefObject {
public:
    TESWaterObject(NiRefObject* param) throw();

    NiPlane m10;
    NiPointer<NiRefObject> m20;
    NiPointer<NiRefObject> m28;
    uint64_t pWaterType;
    NiPointer<NiRefObject> m38;
    NiPointer<NiRefObject> m40;
    NiPointer<NiRefObject> m48;
    ObjArray m50;
    uint8_t ucFlags;
};

TESWaterObject::TESWaterObject(NiRefObject* apObj) throw()
{
    m20 = apObj;
    ucFlags = 0;
    pWaterType = 0;
}
}   // namespace ns_TESWaterObject_ctor

// @f4 0x1407db690  shared/water/TESWater.cpp:288
namespace ns_TESWaterObject_dtor {
// addr: 0x1407db690
// src: PC_PDB_2019 0x1407db690 (TESWaterObject::~TESWaterObject)
// src: reasoned from the member layout and the destructor order

// TESWaterObject vftable
extern void* TESWaterObject_vftable[];
// NiRefObject vftable
extern void* NiRefObject_vftable[];
// NiRefObject::ms_uiObjects
extern long NiRefObject_ms_uiObjects;

struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    unsigned int DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }

    long m_uiRefCount;
};

struct LocalNiPointer
{
    void Release()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiRefObject* m_pObject;
};

struct BSWaterShaderMaterial
{
    void* vtable;
    int uiRefCount;
};

struct BSWaterShaderMaterial;

struct TESWaterForm
{
    // TESWaterForm::SetWaterMaterial
    void TESWaterForm_SetWaterMaterial(BSWaterShaderMaterial* apMaterial);

    uint8_t unk000[0x1f8];
    BSWaterShaderMaterial* pWaterShaderMaterial;
};

struct LocalBSTArray
{
    // BSTArray<NiPointer<BSMultiBoundAABB>>::~BSTArray
    void BSTArray_NiPointer_BSMultiBoundAABB_BSTArrayHeapAllocator_dtor();

    void* pBuffer;
    uint32_t uiCapacity;
    uint32_t uiSize;
};

struct TESWaterObject
{
    void TESWaterObject_dtor();

    void* vtable;
    long m_uiRefCount;
    float kWaterPlane[4];
    LocalNiPointer spWaterObject;
    LocalNiPointer spWaterRipples;
    TESWaterForm* pWaterType;
    LocalNiPointer spWaterReflections;
    LocalNiPointer spWaterNormals;
    LocalNiPointer spWaterDisplacement;
    LocalBSTArray kMultiBounds;
};

// Destructor: drops the water material, then releases the members in reverse order.
void TESWaterObject::TESWaterObject_dtor()
{
    vtable = TESWaterObject_vftable;
    if (pWaterType && pWaterType->pWaterShaderMaterial && pWaterType->pWaterShaderMaterial->uiRefCount == 2)
        pWaterType->TESWaterForm_SetWaterMaterial(0);

    kMultiBounds.BSTArray_NiPointer_BSMultiBoundAABB_BSTArrayHeapAllocator_dtor();

    spWaterDisplacement.Release();
    spWaterNormals.Release();
    spWaterReflections.Release();
    spWaterRipples.Release();
    spWaterObject.Release();

    vtable = NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_TESWaterObject_dtor

// @f4 0x1407db760  shared/water/TESWater.cpp:303
namespace ns_TESWaterObject_SetPosition {
uint64_t TESWaterDisplacement_SetPosition(uint64_t, uint64_t, uint64_t, uint64_t);

void TESWaterObject_SetPosition(uint64_t self, uint64_t arPos, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arPos + 0x8);
    *reinterpret_cast<uint32_t*>(self + 0x1c) = value101;
    const uint64_t value221 = *reinterpret_cast<const uint64_t*>(self + 0x48);
    if (!(value221 == 0)) {
        TESWaterDisplacement_SetPosition(value221, arPos, arg3, arg4);
    }
    const uint64_t value361 = *reinterpret_cast<const uint64_t*>(self + 0x38);
    if (!(value361 == 0)) {
        const uint32_t value451 = *reinterpret_cast<const uint32_t*>(arPos + 0x8);
        *reinterpret_cast<uint32_t*>(value361 + 0x20) = value451;
    }
}
}   // namespace ns_TESWaterObject_SetPosition

// @f4 0x1407db9b0  shared/water/TESWater.cpp:2591
namespace ns_TESWaterReflections_dtor {
// src: PC_PDB_2019 0x1407db9b0 (declaration types; members are read and written at byte offsets)

extern uint8_t NiRefObject_vftable[];
extern uint8_t TESWaterReflections_vftable[];
extern uint8_t NiRefObject_ms_uiObjects[];

uint64_t TESWaterReflections_dtor(uint8_t* self)
{
    uint64_t t0;
    int32_t interlockedDecrement;
    uint64_t t2;
    int32_t interlockedDecrement2;
    uint64_t t4;
    int32_t interlockedDecrement3;
    *(uint64_t*)(self) = (uint64_t)TESWaterReflections_vftable;
    if ((*(uint64_t *)&((fields::TESWaterReflections *)self)->pCullingProcess != (uint64_t)0)) {
        ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::TESWaterReflections *)self)->pCullingProcess) + 0xc0))(*(uint64_t *)&((fields::TESWaterReflections *)self)->pCullingProcess, 1);
        *(uint64_t *)&((fields::TESWaterReflections *)self)->pCullingProcess = (uint64_t)0;
    }
    t0 = *(uint64_t *)&((fields::TESWaterReflections *)self)->spWaterMaterial_pPtr;
    if ((t0 != (uint64_t)0)) {
        interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
        if ((interlockedDecrement == 0)) {
            ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0)))(t0, 1);
        }
    }
    t2 = *(uint64_t *)&((fields::TESWaterReflections *)self)->spSorter_m_pObject;
    if ((t2 != (uint64_t)0)) {
        interlockedDecrement2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t2 + 0x8));
        if ((interlockedDecrement2 == 0)) {
            ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2) + 0x8))(t2);
        }
    }
    t4 = *(uint64_t *)&((fields::TESWaterReflections *)self)->spCubeMapCamera_m_pObject;
    if ((t4 != (uint64_t)0)) {
        interlockedDecrement3 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
        if ((interlockedDecrement3 == 0)) {
            ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t4) + 0x8))(t4);
        }
    }
    *(uint64_t*)(self) = (uint64_t)NiRefObject_vftable;
    _InterlockedDecrement((long*)NiRefObject_ms_uiObjects);
    return (uint64_t)NiRefObject_vftable;
}
}   // namespace ns_TESWaterReflections_dtor

// @f4 0x1407dc230  shared/water/TESWater.cpp:2163
namespace ns_TESWaterDisplacement_dtor {
struct TESWaterDisplacement;
struct Object2;
struct NiNode;
struct NiAVObject;
struct BSWaterShaderMaterial;

struct TESWaterDisplacement
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    BSWaterShaderMaterial* spWaterMaterial; // +0x10
    uint8_t pad18[0x18];
    NiAVObject* spDisplacementGeometry; // +0x30
};

struct Object2
{
    uint8_t pad0[0x88];
    NiNode* m88; // +0x88
};

struct NiNode
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61(void*);
};

struct NiAVObject
{
    virtual void vf0();
    virtual void vf1();
    int m_uiRefCount; // +0x8
};

struct BSWaterShaderMaterial
{
    virtual void vf0(int);
    int uiRefCount; // +0x8
};


extern Object2* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char TESWaterDisplacement_vftable[];

void* TESWaterDisplacement_dtor(TESWaterDisplacement* apArg1)
{
    apArg1->m0 = TESWaterDisplacement_vftable;
    if (BSTSingletonSDMBase_pinstanceS_TESWaterSystem != 0)
    {
        BSTSingletonSDMBase_pinstanceS_TESWaterSystem->m88->vf61(apArg1->spDisplacementGeometry);
    }
    if (apArg1->spDisplacementGeometry != 0)
    {
        NiAVObject* value2 = apArg1->spDisplacementGeometry;
        apArg1->spDisplacementGeometry = 0;
        long count0 = _InterlockedDecrement((long*)&value2->m_uiRefCount);
        if (count0 == 0)
        {
            value2->vf1();
        }
    }
    if (apArg1->spDisplacementGeometry != 0)
    {
        NiAVObject* value4 = apArg1->spDisplacementGeometry;
        if (_InterlockedDecrement((long*)&apArg1->spDisplacementGeometry->m_uiRefCount) == 0)
        {
            value4->vf1();
        }
    }
    if (apArg1->spWaterMaterial != 0)
    {
        BSWaterShaderMaterial* value6 = apArg1->spWaterMaterial;
        if (_InterlockedDecrement((long*)&apArg1->spWaterMaterial->uiRefCount) == 0)
        {
            value6->vf0(1);
        }
    }
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    return NiRefObject_vftable;
}
}   // namespace ns_TESWaterDisplacement_dtor

// @f4 0x1407dc2e0  shared/water/TESWater.cpp:2075
namespace ns_TESWaterDisplacement_SetPosition {
// addr: 0x1407dc2e0
// src: public symbol name, PC_PDB_2019 0x1407dc2e0


extern NiRTTI BSWaterShaderProperty_ms_RTTI;

struct BSShaderProperty
{
    virtual void unk00();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    uint8_t pad08[0x7c];
    float fWaterHeight;
};

struct BSGeometry
{
    uint8_t pad00[0x138];
    BSShaderProperty* spShaderProperty;
};

struct NiAVObject
{
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    uint8_t pad08[0x58];
    NiPoint3 kLocalTranslate;
};

// function-local static update data and its init flag
extern float ud_TESWater;
extern void* ud_pCamera;
extern void* ud_Flags;
extern unsigned int ud_FadeNodeDepth;
extern unsigned int S20_TESWater;

void ProcessForwardableRequest(void* a, void* b);

struct TESWaterDisplacement
{
    uint8_t pad00[0x20];
    float fHeight;
    unsigned int uiStencilBit;
    unsigned char ucFlags;
    NiAVObject* spDisplacement;
    void SetPosition(const NiPoint3& arPos);
};

void TESWaterDisplacement::SetPosition(const NiPoint3& arPos)
{
    fHeight = arPos.z;
    if (spDisplacement)
    {
        NiAVObject* obj = spDisplacement;
        NiPoint3 pos;
        pos.x = obj->kLocalTranslate.x;
        pos.y = obj->kLocalTranslate.y;
        pos.z = arPos.z;
        obj->kLocalTranslate = pos;
        BSGeometry* geom = spDisplacement->IsGeometry();
        if (geom)
        {
            BSShaderProperty* prop = geom->spShaderProperty;
            if (prop && prop->GetRTTI() == &BSWaterShaderProperty_ms_RTTI)
                prop->fWaterHeight = arPos.z;
        }
        if (!(S20_TESWater & 1))
        {
            S20_TESWater |= 1;
            ud_pCamera = 0;
            ud_Flags = 0;
            ud_FadeNodeDepth = 0;
            ud_TESWater = 0.0f;
        }
        ProcessForwardableRequest(spDisplacement, &ud_TESWater);
    }
}
}   // namespace ns_TESWaterDisplacement_SetPosition

// @f4 0x1407dc3c0  shared/water/TESWater.cpp:2171
namespace ns_TESWaterDisplacement_SetStencilBit {
extern "C" uint32_t TESWaterDisplacement_uiCurrentStencilBit;

class NiAVObject;
struct TESWaterDisplacement {
    uint8_t unk00[0x24];
    int uiStencilBit;
    uint8_t unk28[0x8];
    NiAVObject* spDisplacementGeometry;
};

struct Vtbl {
    uint8_t unk00[0x40];
    void* (__fastcall* fn40)(void*);
};

struct Obj {
    uint8_t unk00[0x138];
    void* field138;
};

extern "C" int TESWaterDisplacement_SetStencilBit(TESWaterDisplacement* self)
{
    if (self->uiStencilBit == 0) {
        uint32_t eax = TESWaterDisplacement_uiCurrentStencilBit;
        if (eax < 7U) {
            eax = eax + 1;
            TESWaterDisplacement_uiCurrentStencilBit = eax;
            self->uiStencilBit = eax;
            void* p = self->spDisplacementGeometry;
            if (p != nullptr) {
                Vtbl* vtbl = *reinterpret_cast<Vtbl**>(p);
                void* r = vtbl->fn40(p);
                if (r != nullptr) {
                    uint32_t ecx = self->uiStencilBit;
                    Obj* o = *reinterpret_cast<Obj**>(static_cast<uint8_t*>(r) + 0x138);
                    int edx = 1;
                    edx = edx << ecx;
                    *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(o) + 0x74) = edx;
                }
            }
        }
    }
    return self->uiStencilBit;
}
}   // namespace ns_TESWaterDisplacement_SetStencilBit

// @f4 0x1407dc5d0  shared/water/TESWater.cpp:760
#pragma push_macro("NIREFOBJECT_SPECIAL_MEMBERS")
namespace ns_TESWaterNormals_dtor {
#define NIREFOBJECT_SPECIAL_MEMBERS

class NiTexture;
class BSWaterShaderMaterial {
public:
    virtual ~BSWaterShaderMaterial();
    volatile long uiRefCount;
};
class TESWaterForm;

template <class T> class NiPointer {
public:
    T *m_pObject;
};

template <class T> class BSTSmartPointer {
public:
    T *pPointer;
    ~BSTSmartPointer() throw() {
        T *old = pPointer;
        if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
            delete old;
    }
};

namespace BSTextureDB { struct DBTraits; }
namespace BSResource {
struct EntryBase {};
class EntryDBBaseUtil {
public:
    static bool ReleaseEntryAction(EntryBase *apEntry) throw();
};
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
template <class T, class Args> class Entry : public EntryBase {};
template <class T> class EntryQueue {
    unsigned lock;
    T *head;
    T **tail;
public:
    void Push(T *apEntry) throw();
};
template <class T, unsigned Count> struct EntryBucketQueue {
    EntryQueue<T> Buckets[Count];
    volatile unsigned uiStep;
    void PushAbsolute(T *apEntry, unsigned step) { Buckets[step % Count].Push(apEntry); }
    void Push(T *apEntry, unsigned auiStepDelay) { PushAbsolute(apEntry, uiStep + auiStepDelay); }
};
typedef EntryDB<BSTextureDB::DBTraits> TextureDB;
typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, TextureDB>::CArgs> TextureEntry;
template <> class EntryDB<BSTextureDB::DBTraits> {
    unsigned char dbState[0x22700];
public:
    EntryBucketQueue<TextureEntry, 64> ReleaseQueue;
    static EntryDB *Instance();
};
}
extern BSResource::TextureDB *BSTSingletonSDMBase_pinstanceS_BSTextureDB;
inline BSResource::TextureDB *BSResource::TextureDB::Instance() { return BSTSingletonSDMBase_pinstanceS_BSTextureDB; }
namespace BSResource {
template <class T, class DB> class RHandleType {
    T *pEntry;
public:
    RHandleType &operator=(T *apEntry) throw();
    ~RHandleType() throw() {
        T *entry = pEntry;
        if (entry) {
            DB *db = DB::Instance();
            if (EntryDBBaseUtil::ReleaseEntryAction(entry))
                db->ReleaseQueue.Push(entry, 63);
        }
    }
};
}

class TESWaterNormals : public NiRefObject {
public:
    unsigned char ucFlags;
    TESWaterForm *pWaterType;
    float fNoiseScale;
    BSTSmartPointer<BSWaterShaderMaterial> spWaterMaterial;
    BSResource::RHandleType<BSResource::TextureEntry, BSResource::TextureDB> hNormalMap01;
    BSResource::RHandleType<BSResource::TextureEntry, BSResource::TextureDB> hNormalMap02;
    BSResource::RHandleType<BSResource::TextureEntry, BSResource::TextureDB> hNormalMap03;

    virtual ~TESWaterNormals();
};

// src: PC_PDB_2019 0x1407dc5d0
TESWaterNormals::~TESWaterNormals() {
    hNormalMap01 = 0;
    hNormalMap02 = 0;
    hNormalMap03 = 0;
}
}   // namespace ns_TESWaterNormals_dtor
#pragma pop_macro("NIREFOBJECT_SPECIAL_MEMBERS")

// @f4 0x1407dd080  shared/water/TESWater.cpp:267
namespace ns_TESWaterSystem_dtor {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
  static MemoryManager &GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
      UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
  }
  void Deallocate(void *mem, bool alignmentRequired) throw();

protected:
  static void UpdateInitState(char *storage, unsigned *state) throw();
};

class BSFixedString {
public:
  ~BSFixedString() throw();
  static void operator delete(void *mem) {
    MemoryManager::GetSingleton().Deallocate(mem, false);
  }
  const char *data;
};

class NiRefObject {
public:
  virtual ~NiRefObject() throw();
  virtual void DeleteThis() throw();
  void DecRefCount() throw() {
    unsigned count = _InterlockedDecrement(&m_uiRefCount);
    if (count == 0)
      DeleteThis();
  }
  long m_uiRefCount;
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *rhs) throw() {
    if (m_pObject != rhs) {
      if (rhs)
        _InterlockedIncrement(&rhs->m_uiRefCount);
      T *old = m_pObject;
      m_pObject = rhs;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};

template <class T, class Allocator> class BSTArray {
public:
  ~BSTArray() throw();
  void *data;
  unsigned capacity;
  char pad[4];
  unsigned size;
  char pad2[4];
};

class NiAVObject : public NiRefObject {};
class NiNode : public NiAVObject {};
class TESWaterObject;
class TESWaterReflections;
class TESWaterNormals;
class TESWaterDisplacement;
class TESWaterForm;
class TESWorldSpace;
class TESObjectCELL;
class WadingWaterData;

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle &operator=(unsigned bits) throw() {
    this->value = bits;
    return *this;
  }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

void NiFree(void *p) throw();

class BSPointerAllocator {
public:
  void Deallocate(void *p) throw();
  unsigned m_uiCount;
};
template <class T> class NiTPointerAllocator {};

template <class T> struct NiTListItem {
  NiTListItem *m_pkNext;
  NiTListItem *m_pkPrev;
  T m_element;
};

template <class Allocator, class T> class NiTPointerListBase {
public:
  NiTListItem<T> *m_pkHead;
  NiTListItem<T> *m_pkTail;
  BSPointerAllocator m_kAllocator;
  ~NiTPointerListBase() throw() { RemoveAll(); }
  void DeleteItem(NiTListItem<T> *pkItem) throw() {
    pkItem->m_element = 0;
    m_kAllocator.Deallocate(pkItem);
  }
  void RemoveAll() throw() {
    NiTListItem<T> *pkCurr = m_pkHead;
    while (pkCurr) {
      NiTListItem<T> *pkDel = pkCurr;
      pkCurr = pkCurr->m_pkNext;
      DeleteItem(pkDel);
    }
    m_kAllocator.m_uiCount = 0;
    m_pkHead = 0;
    m_pkTail = 0;
  }
};
template <class T>
class NiTPointerListSingleThread
    : public NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, T> {};

template <class Allocator, class Key, class Val> class NiTMapBase {
public:
  virtual ~NiTMapBase() throw() {
    RemoveAll();
    NiFree(m_ppkHashTable);
  }
  void RemoveAll() throw();
  unsigned m_uiHashSize;
  void **m_ppkHashTable;
  unsigned m_uiCount;
};
template <class Key, class Val>
class NiTPointerMap
    : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, Key, Val> {
public:
  virtual ~NiTPointerMap() throw() { this->RemoveAll(); }
};

class BGSWaterAudio {
public:
  ~BGSWaterAudio() throw();
};
extern BGSWaterAudio *BSTSingletonSDMBase_pinstanceS_BGSWaterAudio;
static inline void DestroyWaterAudio() {
  if (BSTSingletonSDMBase_pinstanceS_BGSWaterAudio) {
    BSTSingletonSDMBase_pinstanceS_BGSWaterAudio->~BGSWaterAudio();
    BSTSingletonSDMBase_pinstanceS_BGSWaterAudio = 0;
  }
}

class TESWaterSystem;
extern TESWaterSystem *BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
struct BSTSingletonSDMOpStaticBuffer;
template <class T, class Policy> class BSTSingletonSDM {
public:
  ~BSTSingletonSDM() throw() { BSTSingletonSDMBase_pinstanceS_TESWaterSystem = 0; }
  char padding;
};

class TESWaterSystem
    : public BSTSingletonSDM<TESWaterSystem, BSTSingletonSDMOpStaticBuffer> {
public:
  ~TESWaterSystem();
  bool DisableWaterSystem(bool abFreeMemory, bool abFinal) throw();

  BSFixedString *pTag;
  int iAccumulationCount;
  int iGlobalGetWaterGeometryCount;
  BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator> WaterObjects;
  BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator>
      WaterReflections;
  BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator> WaterNormals;
  BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator>
      WaterDisplacements;
  float fBlendTimer;
  float fLastDisplaceOffset[2];
  NiPointer<NiNode> spWaterRoot;
  TESWaterForm *pCurrentWaterType;
  unsigned uiNumExteriorReflectionsAllowed;
  unsigned uiNumInteriorReflectionsAllowed;
  TESWorldSpace *pCustomWorldSpace;
  bool bWaterEnabled;
  int iLODWaterObjects;
  bool bUnderWater;
  bool bPartiallyUnderWater;
  bool bWaterVisible;
  unsigned iLastFrameCounter;
  float fCameraWaterHeight;
  bool bForceWaterUpdate;
  bool bDisplayWaterSoundPlacement;
  bool bForceWaterSettings;
  bool bWaterRipplesEnabled;
  bool bClearDisplacementSimulation;
  int iMaxActorDisplacement;
  int iActiveWaterGroups;
  float fTimeSinceLastRipplePlaced;
  NiTPointerMap<ActorHandle, WadingWaterData *> WadingWaterMap;
  NiTPointerListSingleThread<ActorHandle> ActorsInWaterList;
  bool bSkipNextUpdate;
  TESObjectCELL *pLastWaterCell;
  BSSpinLock WaterLock;
  NiPointer<NiAVObject> spDefaultDisplacementWaterObject;
};

// src: PC_PDB_2019 0x1407dd080
TESWaterSystem::~TESWaterSystem() {
  DisableWaterSystem(true, true);
  spDefaultDisplacementWaterObject = 0;
  delete pTag;
  pTag = 0;
  DestroyWaterAudio();
}
}   // namespace ns_TESWaterSystem_dtor

// @f4 0x1407de210  shared/water/TESWater.cpp:2373
namespace ns_TESWaterSystem_UpdateWaterDisplacementSimulation {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESWorldSpace;

namespace BSGraphics {
    // How a render target is bound.  src: PC_PDB_2019 BSGraphics::SetRenderTargetMode
    enum SetRenderTargetMode {
        SRTM_CLEAR = 0,
        SRTM_RESTORE = 3
    };

    // The renderer.  src: f4decomp_symbols.json
    class Renderer {
    public:
        void SetClearColor(float afRed, float afGreen, float afBlue, float afAlpha);
        void Flush();
    };

    // The render target manager.  src: f4decomp_symbols.json
    class RenderTargetManager {
    public:
        void SetCurrentRenderTarget(int aiIndex, int aiTarget, SetRenderTargetMode aeMode);
        void SetCurrentViewportForceToRenderTargetDimensions();
    };
}


// The image space manager.  src: f4decomp_symbols.json
class ImageSpaceManager {
public:
    // The image space effects.  src: PC_PDB_2019 ImageSpaceManager::ImageSpaceEffectEnum
    enum ImageSpaceEffectEnum {
        ISWaterDisplacementClearSimulation = 61
    };

    void RenderEffect(ImageSpaceEffectEnum aeEffect, int aiSource, int aiTarget, ImageSpaceEffectParam* apParam);
};

// The renderer, the render target manager and the image space manager.  src: f4decomp_symbols.json
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern ImageSpaceManager* ImageSpaceManager_pInstance;

// The frame time.
extern float BSShaderManager_St_fTimerValues_1;

// A BSTArray of pointers.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(void* const& apItem)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(void*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            void** slot = static_cast<void**>(data) + index;
            if (slot) {
                *slot = apItem;
            }
        }
    }
};

// The state of the displacement simulation shader.
extern bool ImageSpaceEffectWaterDisplacement_bWadingWater;
extern bool ImageSpaceEffectWaterDisplacement_bRanSimulationThisFrame;
extern int ImageSpaceEffectWaterDisplacement_uiCurrDestRenderTarget;
extern int ImageSpaceEffectWaterDisplacement_uiCurrSwapRenderTarget;
extern Unknown_Array ImageSpaceEffectWaterDisplacement_fDisplaceOffset;
extern Unknown_Array ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset;
extern float ImageSpaceEffectWaterDisplacement_WadingVariables;
extern float ImageSpaceEffectWaterDisplacement_WadingVariables_g;
extern float ImageSpaceEffectWaterDisplacement_WadingVariables_b;
extern float ImageSpaceEffectWaterDisplacement_WadingVariables_a;

// A handle.  src: PC_PDB_2019 BSUntypedPointerHandle
template <int A, int B>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

// A handle to an actor.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() { this->iHandle = 0; }
    BSPointerHandle(const BSPointerHandle& other) { this->iHandle = other.iHandle; }
    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        this->iHandle = other.iHandle;
        return *this;
    }
};

// The displacement data of an actor wading in water.  src: PC_PDB_2019 WadingWaterData
struct WadingWaterData {
    void* pDisplacement;
    void* pWaterObject;
};

// A hash map of pointers.  src: PC_PDB_2019 NiTPointerMap (NiTMapBase layout)
template <class K, class V>
class NiTPointerMap {
public:
    // One entry of a bucket's chain.  src: PC_PDB_2019 NiTMapItem
    struct NiTMapItem {
        NiTMapItem* m_pkNext;
        K m_key;
        V m_val;
    };

    virtual ~NiTPointerMap();
    virtual uint32_t KeyToHashIndex(K key) const;

    NiTMapItem* GetFirstPos() const
    {
        for (uint32_t i = 0; i < m_uiHashSize; ++i) {
            if (m_ppkHashTable[i]) {
                return m_ppkHashTable[i];
            }
        }
        return nullptr;
    }

    void GetNext(NiTMapItem*& pos, K& key, V& val) const
    {
        NiTMapItem* item = pos;
        key = item->m_key;
        val = item->m_val;
        if (item->m_pkNext) {
            pos = item->m_pkNext;
            return;
        }
        uint32_t i = KeyToHashIndex(item->m_key);
        for (++i; i < m_uiHashSize; ++i) {
            item = m_ppkHashTable[i];
            if (item) {
                pos = item;
                return;
            }
        }
        pos = nullptr;
    }

    uint32_t m_uiHashSize;
    NiTMapItem** m_ppkHashTable;
    uint32_t m_uiCount;
};

// A BSTArray of references.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_RefArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};


// The singleton base.  src: PC_PDB_2019 BSTSingletonSDM<TESWaterSystem,BSTSingletonSDMOpStaticBuffer>
struct Unknown_Singleton {
    uint8_t unk00;
};

// The water system.  src: PC_PDB_2019 TESWaterSystem
class TESWaterSystem : public Unknown_Singleton {
public:
    void UpdateWaterDisplacementSimulation();

    BSFixedString* pTag;
    int iAccumulationCount;
    int iGlobalGetWaterGeometryCount;
    Unknown_RefArray WaterObjects;
    Unknown_RefArray WaterReflections;
    Unknown_RefArray WaterNormals;
    Unknown_RefArray WaterDisplacements;
    float fBlendTimer;
    NiPoint2 fLastDisplaceOffset;
    NiNode* spWaterRoot;
    TESWaterForm* pCurrentWaterType;
    uint32_t uiNumExteriorReflectionsAllowed;
    uint32_t uiNumInteriorReflectionsAllowed;
    TESWorldSpace* pCustomWorldSpace;
    bool bWaterEnabled;
    int iLODWaterObjects;
    bool bUnderWater;
    bool bPartiallyUnderWater;
    bool bWaterVisible;
    uint32_t iLastFrameCounter;
    float fCameraWaterHeight;
    bool bForceWaterUpdate;
    bool bDisplayWaterSoundPlacement;
    bool bForceWaterSettings;
    bool bWaterRipplesEnabled;
    bool bClearDisplacementSimulation;
    int iMaxActorDisplacement;
    int iActiveWaterGroups;
    float fTimeSinceLastRipplePlaced;
    NiTPointerMap<BSPointerHandle<Actor>, WadingWaterData*> WadingWaterMap;
};

// Runs the water displacement simulation for this frame: clears it when asked and adds the wading actors.
// src: PC_PDB_2019 0x1407de210
void TESWaterSystem::UpdateWaterDisplacementSimulation()
{
    if (fTimeSinceLastRipplePlaced < 10.0f) {
        if (bClearDisplacementSimulation) {
            BSGraphics_gRenderer.SetClearColor(0.5f, 0.5f, 0.5f, 0.5f);
            BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 10, BSGraphics::SRTM_CLEAR);
            BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, -1, BSGraphics::SRTM_RESTORE);
            BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();
            BSGraphics_gRenderer.Flush();
            ImageSpaceEffectWaterDisplacement_uiCurrDestRenderTarget = 10;
            ImageSpaceEffectWaterDisplacement_uiCurrSwapRenderTarget = 11;
            bClearDisplacementSimulation = false;
        }
        ImageSpaceEffectWaterDisplacement_bWadingWater = true;
        ImageSpaceEffectWaterDisplacement_WadingVariables = 0.2f;
        ImageSpaceEffectWaterDisplacement_WadingVariables_g = 1.7f;
        ImageSpaceEffectWaterDisplacement_WadingVariables_b = 0.99f;
        ImageSpaceEffectWaterDisplacement_WadingVariables_a = 0.01f;
        NiTPointerMap<BSPointerHandle<Actor>, WadingWaterData*>::NiTMapItem* pos = WadingWaterMap.GetFirstPos();
        while (pos) {
            BSPointerHandle<Actor> key;
            WadingWaterData* data;
            WadingWaterMap.GetNext(pos, key, data);
            if (data) {
                ImageSpaceEffectWaterDisplacement_fDisplaceOffset.Add(data->pDisplacement);
                ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset.Add(data->pWaterObject);
            }
        }
        if (ImageSpaceEffectWaterDisplacement_fDisplaceOffset.size) {
            fTimeSinceLastRipplePlaced = 0.0f;
        } else {
            fTimeSinceLastRipplePlaced += BSShaderManager_St_fTimerValues_1;
        }
        ImageSpaceManager_pInstance->RenderEffect(ImageSpaceManager::ISWaterDisplacementClearSimulation, ImageSpaceEffectWaterDisplacement_uiCurrDestRenderTarget, ImageSpaceEffectWaterDisplacement_uiCurrDestRenderTarget, nullptr);
        ImageSpaceEffectWaterDisplacement_bWadingWater = false;
    } else {
        ImageSpaceEffectWaterDisplacement_bRanSimulationThisFrame = false;
        bClearDisplacementSimulation = true;
    }
}
}   // namespace ns_TESWaterSystem_UpdateWaterDisplacementSimulation

// @f4 0x1407de530  shared/water/TESWater.cpp:2449
namespace ns_TESWaterSystem_ResetWaterDisplacementSimulation {
struct TESWaterSystem;

struct Memberd0_Object
{
	char data[0x8];
};

struct TESWaterSystem
{
	char pad00[0xcc];
	unsigned int fTimeSinceLastRipplePlaced;
	Memberd0_Object WadingWaterMap;
    void ResetWaterDisplacementSimulation();
};

void NiTMapBase_RemoveAll_Actor(void*);

void TESWaterSystem::ResetWaterDisplacementSimulation()
{
	fTimeSinceLastRipplePlaced = 0x41200000;
	NiTMapBase_RemoveAll_Actor(&WadingWaterMap);
}
}   // namespace ns_TESWaterSystem_ResetWaterDisplacementSimulation

// @f4 0x1407de550  shared/water/TESWater.cpp:1005
namespace ns_TESWaterSystem_AddWaterRecurse {
class NiAVObject;
class TESWaterForm;
class TESWaterSystem;
extern "C" void BSVisit_TraverseScenegraphAVObjects_DoAddWater(void* a, void* b);

struct Stack {
    void* unk00;
    float unk08;
    uint32_t unk0c;
    void* unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk_field_1[6];
};

extern "C" void TESWaterSystem_AddWaterRecurse(TESWaterSystem* a, NiAVObject* apScene, TESWaterForm* apWaterType, float afForcedHeight, void* apMultiBoundShapeA, bool abNoDisplacements, bool abProceduralWater)
{
    Stack processAddWaterFunctor;
    processAddWaterFunctor.unk00 = apWaterType;
    processAddWaterFunctor.unk08 = afForcedHeight;
    processAddWaterFunctor.unk10 = apMultiBoundShapeA;
    processAddWaterFunctor.unk18 = abNoDisplacements;
    processAddWaterFunctor.unk19 = abProceduralWater;
    BSVisit_TraverseScenegraphAVObjects_DoAddWater(apScene, &processAddWaterFunctor);
}
}   // namespace ns_TESWaterSystem_AddWaterRecurse

// @f4 0x1407df190  shared/water/TESWater.cpp:1068
namespace ns_TESWaterSystem_MoveWater {
class NiAVObject;
void DoMoveWater(); // the callback
void BSVisit_TraverseScenegraphGeometries_BSGeometry(void* object, void (*callback)());

// Reasoned: runs BSVisit_TraverseScenegraphGeometries_BSGeometry on the object with the fixed callback (the owner is not used).
struct TESWaterSystem
{
    void TESWaterSystem_MoveWater(NiAVObject* object);
};

void TESWaterSystem::TESWaterSystem_MoveWater(NiAVObject* apScene)
{
    if (apScene)
        BSVisit_TraverseScenegraphGeometries_BSGeometry(apScene, DoMoveWater);
}
}   // namespace ns_TESWaterSystem_MoveWater

// @f4 0x1407df1b0  shared/water/TESWater.cpp:1540
namespace ns_TESWaterSystem_RemoveWaterRecurse {
class NiAVObject;
class TESWaterSystem;
extern "C" void BSVisit_TraverseScenegraphAVObjects_DoRemoveWater(void* param_rcx, void* param_rdx);

void TESWaterSystem_RemoveWaterRecurse(TESWaterSystem* self, NiAVObject* apScene)
{
    void* processRemoveWaterFunctor;
    BSVisit_TraverseScenegraphAVObjects_DoRemoveWater(apScene, &processRemoveWaterFunctor);
}
}   // namespace ns_TESWaterSystem_RemoveWaterRecurse

// @f4 0x1407df680  shared/water/TESWater.cpp:1889
namespace ns_TESWaterSystem_DisplayWater {
// NiAVObject stand-in; slot 45 (0x168) is SetAppCulled, bit 0 of flags is the app-culled flag.
struct NiAVObject { // src: CommonLibF4 NiAVObject.h
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkF0();
    virtual void unkF8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void SetAppCulled(bool appCulled); // 0x168 slot // src: CommonLibF4 NiAVObject.h

    uint8_t pad08[0x100];
    uint64_t m_uFlags; // 0x108, bit 0 = app culled // src: CommonLibF4 NiAVObject.h
};

// TESWaterObject: NiRefObject base, NiPlane kWaterPlane, spWaterObject at 0x20. // src: PDB 1.10.155
struct LocalTESWaterObject { // src: PDB 1.10.155
    uint8_t unk00[0x20];
    NiAVObject* spWaterObject; // +0x20
};

// WaterObjects: element buffer at 0x18, element count at 0x28 of the system.
struct WaterObjectArray { // src: reasoned
    LocalTESWaterObject** data; // +0x18
    uint32_t capacity;               // +0x20
    uint32_t pad24;                  // +0x24
    uint32_t size;                   // +0x28
    uint32_t pad2C;                  // +0x2c
};

class BSFixedString;
class TESWaterSystem { // src: PDB 1.10.155
public:
    void DisplayWater(bool abVisible, bool abLOD, bool abInverseCull); // src: PC_PDB_2019 0x1407df680

    uint8_t unk00[8];               // singleton base
    BSFixedString* pTag;                     // 0x08
    int iAccumulationCount;         // 0x10
    int iGlobalGetWaterGeometryCount; // 0x14
    WaterObjectArray WaterObjects; // 0x18
    uint8_t unk30[0x82];            // 0x30..0xb2
    bool bWaterVisible;             // 0xb2
};

// src: reasoned
static __forceinline void ApplyNodeVisibility(NiAVObject* node, bool abVisible, bool lod, bool abInverseCull)
{
    if (lod) {
        if (abInverseCull)
            node->SetAppCulled(!(node->m_uFlags & 1));
        else
            node->SetAppCulled(!abVisible);
    } else {
        if (abInverseCull)
            node->SetAppCulled(!(node->m_uFlags & 1));
        else
            node->SetAppCulled(!abVisible);
    }
}

// src: PC_PDB_2019 0x1407df680
void TESWaterSystem::DisplayWater(bool abVisible, bool abLOD, bool abInverseCull)
{
    bWaterVisible = abVisible;

    for (uint32_t i = 0; i < WaterObjects.size; ++i) {
        NiAVObject* node = WaterObjects.data[i]->spWaterObject;
        ApplyNodeVisibility(node, abVisible, abLOD, abInverseCull);
    }
}
}   // namespace ns_TESWaterSystem_DisplayWater

// @f4 0x1407df720  shared/water/TESWater.cpp:2012
namespace ns_TESWaterSystem_GetWaterRoot {
class NiNode;
struct TESWaterSystem {
    char m_pad_0x0[0x88];
    NiNode* spWaterRoot;
    NiNode* GetWaterRoot();
};

NiNode* TESWaterSystem::GetWaterRoot() { return spWaterRoot; }
}   // namespace ns_TESWaterSystem_GetWaterRoot

// @f4 0x1407df730  shared/water/TESWater.cpp:2018
namespace ns_TESWaterSystem_ClearWaterRoot {
extern "C" void* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
extern "C" void BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(void* a, void* b);
extern "C" void NiNode_DetachAllChildren(void* p);


struct TESWaterSystem {
    uint8_t unk00[0x88];
    RefCounted* spWaterRoot;
};

extern "C" void TESWaterSystem_ClearWaterRoot(TESWaterSystem* self)
{
    RefCounted* p = self->spWaterRoot;
    if (p != nullptr) {
        BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData, p);
        NiNode_DetachAllChildren(self->spWaterRoot);
    }
    RefCounted* q = self->spWaterRoot;
    if (q != nullptr) {
        self->spWaterRoot = nullptr;
        if (_InterlockedDecrement(&q->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(q);
            typedef void (*Fn)(RefCounted*);
            Fn fn = reinterpret_cast<Fn>(vtbl[1]);
            fn(q);
        }
    }
}
}   // namespace ns_TESWaterSystem_ClearWaterRoot

// @f4 0x1407df7a0  shared/water/TESWater.cpp:2030
namespace ns_TESWaterSystem_SetCurrentWaterType {
class TESWaterForm;
struct TESWaterSystem {
    char m_pad_0x0[0x90];
    void* pCurrentWaterType;
    void SetCurrentWaterType(TESWaterForm* v);
};

void TESWaterSystem::SetCurrentWaterType(TESWaterForm* apType) { pCurrentWaterType = apType; }
}   // namespace ns_TESWaterSystem_SetCurrentWaterType

// @f4 0x1407df7b0  shared/water/TESWater.cpp:2036
namespace ns_TESWaterSystem_GetWaterGeometry {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t);

uint64_t TESWaterSystem_GetWaterGeometry(int64_t self,int64_t *apWaterRef)

{

  int64_t *value1;

  int64_t value2;

  if (apWaterRef != (int64_t *)0x0) {

    value1 = (int64_t *)(*reinterpret_cast<const StoredCallback1*>((*apWaterRef + 0x460)))((uint64_t)(apWaterRef));

    if (value1 != (int64_t *)0x0) {

      ((fields::TESWaterSystem *)self)->iGlobalGetWaterGeometryCount = ((fields::TESWaterSystem *)self)->iGlobalGetWaterGeometryCount + 1;

      value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x20)))((uint64_t)(value1));

      if ((value2 != 0) && (value1 = *(int64_t **)value1[0x25], value1 != (int64_t *)0x0)) {

        value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0x20)))((uint64_t)(value1));

        if (value2 != 0) {

          return *(uint64_t *)value1[0x25];

        }

      }

    }

  }

  return 0;

}
}   // namespace ns_TESWaterSystem_GetWaterGeometry

// @f4 0x1407df830  shared/water/TESWater.cpp:1653
namespace ns_TESWaterSystem_IsWaterObjectVisible {
extern uint8_t BSMultiBoundNode_ms_RTTI[]; // the NiRTTI of the graph type checked for

struct TESWaterSystem_IsWaterObjectVisible_State
{
    uint8_t unk00[0x10];
    int32_t mode; // 0x10
};

struct TESWaterSystem_IsWaterObjectVisible_Inner
{
    uint8_t              unk00[0x18];
    TESWaterSystem_IsWaterObjectVisible_State* state; // 0x18
};

// The reference's 3D/graph object (GetRTTI is virtual 0x10).
class TESWaterSystem_IsWaterObjectVisible_Graph
{
public:
    virtual void  Unk00();
    virtual void  Unk01();
    virtual void* GetRTTI();

    uint8_t              unk08[0x138];
    TESWaterSystem_IsWaterObjectVisible_Inner* inner; // 0x140
};

struct NiAVObject
{
    uint8_t              unk00[0x28];
    TESWaterSystem_IsWaterObjectVisible_Graph* m_pkParent; // 0x28
};

void* Main_WorldRootCamera();
bool  NodeInFrustum(NiAVObject* ref, void* value);

// Reasoned: for a graph of the checked type, whether its state is mode 1; otherwise the general check.
struct TESWaterSystem
{
    bool TESWaterSystem_IsWaterObjectVisible(NiAVObject* ref);
};

bool TESWaterSystem::TESWaterSystem_IsWaterObjectVisible(NiAVObject* apWaterObj)
{
    if (apWaterObj)
    {
        if (apWaterObj->m_pkParent && apWaterObj->m_pkParent->GetRTTI() == BSMultiBoundNode_ms_RTTI)
            return apWaterObj->m_pkParent->inner->state->mode == 1;
        return NodeInFrustum(apWaterObj, Main_WorldRootCamera());
    }
    return false;
}
}   // namespace ns_TESWaterSystem_IsWaterObjectVisible

// @f4 0x1407df8a0  shared/water/TESWater.cpp:1693
namespace ns_TESWaterSystem_ComputeWaterVisibility {
struct NiRTTI;
class BSGeometry;
class NiNode;
class NiSwitchNode;
class NiCamera;
class NiVisibleArray;
class BSMultiBoundRoom;
class TESObjectCELL;


class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual NiSwitchNode* IsSwitchNode();
    virtual void ReservedVirtual5();
    virtual void ReservedVirtual6();
    virtual void ReservedVirtual7();
    virtual BSGeometry* IsGeometry();
};

class NiObjectNET : public NiObject {
    unsigned char reserved[0x18];
};

class NiAVObject : public NiObjectNET {
public:
    enum { kAppCulled = 1 };
    NiNode* parent;
    unsigned char localAndWorldTransforms[0x80];
    NiBound worldBound;
    unsigned char previousWorldTransform[0x48];
    uint64_t flags;
    unsigned char reserved[0x10];
};

class NiNode : public NiAVObject {
    unsigned char children[0x20];
};

class BSFadeNode : public NiNode {
public:
    unsigned char fadeData[0x60];
    float currentFade;
};

class BSShaderProperty {
public:
    unsigned char shaderState[0x48];
    BSFadeNode* fadeNode;
};

class BSGeometry : public NiAVObject {
public:
    NiBound modelBound;
    void* alphaProperty;
    BSShaderProperty* shaderProperty;
};

class BSPortal : public NiAVObject {
public:
    unsigned char portalData[0x10];
    BSMultiBoundRoom* rooms[2];
};

class BSPortalSharedNode : public NiNode {
public:
    unsigned char sharedNodeData[0x18];
    BSPortal* portal;
};

class BSMultiBoundShape : public NiObject {
public:
    enum Visibility { kUntested, kVisible, kCulled };
    Visibility visibility;
};

class BSMultiBoundAABB : public BSMultiBoundShape {};

class BSMultiBound {
public:
    unsigned char baseData[0x18];
    BSMultiBoundShape* shape;
};

class BSMultiBoundNode : public NiNode {
public:
    BSMultiBound* multiBound;
};

class BSMultiBoundRoom : public BSMultiBoundNode {};

class NiCullingProcess {
public:
    virtual ~NiCullingProcess();

private:
    // Slots preceding the visibility interface are not needed here.
    virtual void ReservedVirtual01();
    virtual void ReservedVirtual02();
    virtual void ReservedVirtual03();
    virtual void ReservedVirtual04();
    virtual void ReservedVirtual05();
    virtual void ReservedVirtual06();
    virtual void ReservedVirtual07();
    virtual void ReservedVirtual08();
    virtual void ReservedVirtual09();
    virtual void ReservedVirtual10();
    virtual void ReservedVirtual11();
    virtual void ReservedVirtual12();
    virtual void ReservedVirtual13();
    virtual void ReservedVirtual14();
    virtual void ReservedVirtual15();
    virtual void ReservedVirtual16();
    virtual void ReservedVirtual17();
    virtual void ReservedVirtual18();
    virtual void ReservedVirtual19();
    virtual void ReservedVirtual20();
    virtual void ReservedVirtual21();
    virtual void ReservedVirtual22();
    virtual void ReservedVirtual23();
    virtual void ReservedVirtual24();

public:
    virtual void Process(NiAVObject* object);
    virtual void Process(const NiCamera* camera, NiAVObject* object, NiVisibleArray* visible);
    virtual void AppendVirtual(BSGeometry& geometry);

    unsigned char cullingData[0x94];
    uint32_t activePlaneState;
};

class BSCullingProcess : public NiCullingProcess {
    virtual void ReservedVirtual28();
    virtual void ReservedVirtual29();
    virtual void ReservedVirtual30();

public:
    virtual bool TestBaseVisibility(const NiBound& bound) const;
    bool TestBaseVisibility(BSMultiBoundShape& bound);
};

class TreeContext;

class ConditionTree {
public:
    bool WalkToLeaf(TreeContext* context);

    unsigned char treeData[0xcc];
    bool includesBaseFrustum;
    unsigned char reserved[3];
};

class BSCompoundFrustum : public ConditionTree {
public:
    void GetActivePlaneState(int* __restrict state, unsigned int capacity);
    void SetActivePlaneState(int* state, unsigned int capacity);
    bool Process(NiAVObject* object);
};

extern const NiRTTI BSMultiBoundRoom_ms_RTTI; // BSMultiBoundRoom
extern const NiRTTI BSPortalSharedNode_ms_RTTI; // BSPortalSharedNode
extern const NiRTTI BSMultiBoundNode_ms_RTTI; // BSMultiBoundNode

class BSPortalGraphEntry {
    friend class TESWaterSystem;

protected:
    BSCompoundFrustum* GetVisibilityFromMap(const void* key) const;

private:
    unsigned char visibilityData[0x68];
    BSCompoundFrustum exteriorFrustum;
    bool hasExteriorFrustum;
};

class TESWorldSpace {
public:
    enum { kNoSky = 0x40 };
    unsigned char worldSpaceData[0x88];
    uint8_t flags;
};

class TES {
public:
    TESWorldSpace* GetWorldSpace() const;

    unsigned char cellData[0x58];
    TESObjectCELL* interiorCell;
};

class Main {
public:
    BSPortalGraphEntry* GetCameraPortalGraphEntry();
};

class ShadowSceneNode {
public:
    void UpdateMultiboundVisibility(BSMultiBoundShape* shape, const NiPoint3& eye, BSCullingProcess& culler);
    void UpdateMultiboundVisibility(BSMultiBoundNode* node, const NiPoint3& eye, BSCullingProcess& culler);
};

class BSShaderUtil {
public:
    static bool GetMultiBoundVisibleAgainstActiveOccluders(const NiPoint3& eye, NiCullingProcess& culler,
                                                         BSMultiBoundShape* shape);
    static bool GetMultiBoundVisibleAgainstActiveOccluders(const NiPoint3& eye, NiCullingProcess& culler,
                                                         BSMultiBound* bound);
};

class WaterBounds : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSMultiBoundAABB* operator[](uint32_t index) const {
        return static_cast<BSMultiBoundAABB* const*>(data)[index];
    }
};

class TESWaterObject {
public:
    unsigned char waterData[0x20];
    NiAVObject* object;
    unsigned char reflectionData[0x28];
    WaterBounds bounds;
};

class TESWaterSystem {
public:
    bool ComputeWaterVisibility(TESWaterObject* water, const NiPoint3& eye, BSCullingProcess* culler);
    bool IsWaterObjectVisible(NiAVObject* object);

private:
    unsigned char waterSystemData[0xa0];
    TESWorldSpace* worldSpace;
};

extern TES* tes_2;
extern Main* appMain;
extern ShadowSceneNode* BSShaderManager_St;

// src: PC_PDB_2019 0x1407df8a0
bool TESWaterSystem::ComputeWaterVisibility(TESWaterObject* apWaterObject, const NiPoint3& arViewPoint, BSCullingProcess* apCullingProcess) {
    NiAVObject* object = apWaterObject->object;
    BSGeometry* geometry = object->IsGeometry();
    BSMultiBoundNode* boundNode = static_cast<BSMultiBoundNode*>(object->parent);
    bool passesFade = true;
    BSFadeNode* fadeNode = nullptr;
    if (geometry && geometry->m_uiRefCount > 1 && geometry->shaderProperty) {
        fadeNode = geometry->shaderProperty->fadeNode;
        passesFade = !(fadeNode->currentFade <= 0.01f);
    }

    TESWorldSpace* currentWorld = worldSpace;
    if (!currentWorld) {
        currentWorld = tes_2->GetWorldSpace();
    }

    bool visible;
    if (fadeNode && (tes_2->interiorCell || (currentWorld && (currentWorld->flags & TESWorldSpace::kNoSky)))) {
        if (fadeNode->parent) {
            BSPortalGraphEntry* cameraEntry = appMain->GetCameraPortalGraphEntry();
            NiNode* parent = fadeNode->parent;
            BSCompoundFrustum* frustum;
            if (parent && parent->GetRTTI() == &BSMultiBoundRoom_ms_RTTI) {
                frustum = cameraEntry->GetVisibilityFromMap(parent);
            } else if (parent && parent->GetRTTI() == &BSPortalSharedNode_ms_RTTI) {
                BSPortalSharedNode* sharedNode = static_cast<BSPortalSharedNode*>(parent);
                frustum = cameraEntry->GetVisibilityFromMap(sharedNode);
                if (!frustum) {
                    const BSPortal* portal = sharedNode->portal;
                    const BSMultiBoundRoom* room = portal->rooms[0];
                    frustum = cameraEntry->GetVisibilityFromMap(room);
                }
                if (!frustum) {
                    const BSPortal* portal = sharedNode->portal;
                    const BSMultiBoundRoom* room = portal->rooms[1];
                    frustum = cameraEntry->GetVisibilityFromMap(room);
                }
            } else {
                frustum = cameraEntry->hasExteriorFrustum ? &cameraEntry->exteriorFrustum : nullptr;
            }
            if (frustum) {
                int puisaveActive[256];
                if (apWaterObject->bounds.size > 0) {
                    uint32_t index = 0;
                    visible = false;
                    do {
                        frustum->GetActivePlaneState(puisaveActive, 256);
                        BSMultiBoundShape* shape = apWaterObject->bounds[index];
                        const uint32_t basePlaneState = apCullingProcess->activePlaneState;
                        bool shapeVisible = frustum->includesBaseFrustum || apCullingProcess->TestBaseVisibility(*shape);
                        if (shapeVisible) {
                            shapeVisible = frustum->WalkToLeaf(reinterpret_cast<TreeContext*>(shape));
                        }
                        shape->visibility = shapeVisible ? BSMultiBoundShape::kVisible : BSMultiBoundShape::kCulled;
                        visible |= shapeVisible;
                        frustum->SetActivePlaneState(puisaveActive, 256);
                        apCullingProcess->activePlaneState = basePlaneState;
                    } while (++index < apWaterObject->bounds.size && !visible);
                } else {
                    frustum->GetActivePlaneState(puisaveActive, 256);
                    const uint32_t basePlaneState = apCullingProcess->activePlaneState;
                    if (!frustum->includesBaseFrustum && !apCullingProcess->TestBaseVisibility(object->worldBound)) {
                        goto culled;
                    }
                    visible = true;
                    if (!frustum->Process(object)) {
                    culled:
                        visible = false;
                    }
                    frustum->SetActivePlaneState(puisaveActive, 256);
                    apCullingProcess->activePlaneState = basePlaneState;
                }
            } else {
                visible = false;
            }
        } else {
            visible = false;
            for (uint32_t index = 0; index < apWaterObject->bounds.size && !visible; ++index) {
                BSMultiBoundShape* shape = apWaterObject->bounds[index];
                visible = apCullingProcess->TestBaseVisibility(*shape);
                shape->visibility = visible ? BSMultiBoundShape::kVisible : BSMultiBoundShape::kCulled;
            }
        }
        if (boundNode) {
            boundNode->multiBound->shape->visibility = visible ? BSMultiBoundShape::kVisible : BSMultiBoundShape::kCulled;
        }
    } else {
        ShadowSceneNode* shadowScene = BSShaderManager_St;
        if (!(object->flags & NiAVObject::kAppCulled) && passesFade && object->parent &&
            object->parent->GetRTTI() == &BSMultiBoundNode_ms_RTTI) {
            visible = true;
            if (apWaterObject->bounds.size > 0) {
                if (boundNode) {
                    boundNode->multiBound->shape->visibility = BSMultiBoundShape::kCulled;
                }
                for (uint32_t index = 0; index < apWaterObject->bounds.size; ++index) {
                    BSMultiBoundShape* shape = apWaterObject->bounds[index];
                    shape->visibility = BSMultiBoundShape::kUntested;
                    shadowScene->UpdateMultiboundVisibility(shape, arViewPoint, *apCullingProcess);
                    if (shape->visibility == BSMultiBoundShape::kVisible) {
                        visible = BSShaderUtil::GetMultiBoundVisibleAgainstActiveOccluders(arViewPoint, *apCullingProcess, shape);
                        if (visible) {
                            if (boundNode) {
                                boundNode->multiBound->shape->visibility = BSMultiBoundShape::kVisible;
                            }
                            break;
                        }
                    } else {
                        visible = false;
                    }
                }
            } else if (boundNode) {
                boundNode->multiBound->shape->visibility = BSMultiBoundShape::kUntested;
                shadowScene->UpdateMultiboundVisibility(boundNode, arViewPoint, *apCullingProcess);
                visible = IsWaterObjectVisible(apWaterObject->object);
                if (visible) {
                    visible = BSShaderUtil::GetMultiBoundVisibleAgainstActiveOccluders(arViewPoint, *apCullingProcess, boundNode->multiBound);
                }
            }
        } else {
            visible = false;
        }
    }
    return visible;
}
}   // namespace ns_TESWaterSystem_ComputeWaterVisibility

// @f4 0x1407dfe70  shared/water/TESWater.cpp:900
namespace ns_TESWaterSystem_FindWaterReflectionSkyOnly {
// src: PC_PDB_2019 0x1407dfe70

struct TESWaterReflections
{
    uint8_t unk00[0x10];
    uint16_t flags;
};

struct TESWaterSystem
{
    uint8_t unk00[0x30];
    TESWaterReflections** reflectionList;
    uint8_t unk38[8];
    uint32_t reflectionCount;

    TESWaterReflections* FindWaterReflectionSkyOnly();
};

TESWaterReflections* TESWaterSystem::FindWaterReflectionSkyOnly()
{
    uint32_t count = this->reflectionCount;
    for (uint32_t i = 0; i < count; ++i)
    {
        TESWaterReflections* reflection = this->reflectionList[i];
        uint16_t flags = reflection->flags;
        const bool isSky = ((flags >> 8) & 1) != 0;
        const bool bit5 = ((flags >> 5) & 1) != 0;
        const bool bit6 = ((flags >> 6) & 1) != 0;
        const bool bit7 = ((flags >> 7) & 1) != 0;
        const bool bit10 = ((flags >> 10) & 1) != 0;
        const bool bit9 = ((flags >> 9) & 1) != 0;
        if (isSky && !bit5 && !bit6 && !bit7 && !bit10 && !bit9)
        {
            return this->reflectionList[i];
        }
    }
    return 0;
}
}   // namespace ns_TESWaterSystem_FindWaterReflectionSkyOnly

// @f4 0x1407dfef0  shared/water/TESWater.cpp:886
namespace ns_TESWaterSystem_FindWaterReflectionCubeMap {
struct TESWaterReflections
{
    char pad[0x10];
    uint8_t flags;
};

struct Arr : BSTArrayHeapAllocator, BSTArrayBase
{
    TESWaterReflections*& operator[](uint32_t i) { return ((TESWaterReflections**)data)[i]; }
};
struct TESWaterSystem
{
    char pad[0x30];
    Arr WaterReflections;
    TESWaterReflections* FindWaterReflectionCubeMap(bool alt);
};

TESWaterReflections* TESWaterSystem::FindWaterReflectionCubeMap(bool abFindStaticCubeMap)
{
    for (uint32_t i = 0; i < WaterReflections.size; ++i) {
        uint8_t bit = !abFindStaticCubeMap ? WaterReflections[i]->flags >> 2 : WaterReflections[i]->flags >> 1;
        if (bit & 1) return WaterReflections[i];
    }
    return 0;
}
}   // namespace ns_TESWaterSystem_FindWaterReflectionCubeMap

// @f4 0x1407dff50  shared/water/TESWater.cpp:939

struct TESWaterSystem
{
    uint8_t unknown000[0x48];
    TESWaterNormals** WaterNormals_pBuffer;
    uint8_t unknown050[0x8];
    uint32_t WaterNormals_iSize;
    TESWaterNormals* FindWaterNormals(const TESWaterForm* value);
};

TESWaterNormals* TESWaterSystem::FindWaterNormals(const TESWaterForm* value)
{
    uint32_t count = WaterNormals_iSize;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (WaterNormals_pBuffer[index]->pWaterType == value)
            return WaterNormals_pBuffer[index];
    }
    return 0;
}

// @f4 0x1407dfff0  shared/water/TESWater.cpp:1464
namespace ns_TESWaterSystem_AddLODWater {
class NiAVObject;
class TESWaterSystem;
struct ExtraData;
struct Handler;
struct Queue;

struct LocalData
{
    float weight;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

struct TESWorldSpace
{
    uint8_t unk00[0x1a8];
    float weight;
};

bool TESWorldSpace_GetNoLODWater(TESWorldSpace* target);
void NiAVObject_Update(ExtraData* extra, LocalData* data);

struct VTableBase
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1a0() = 0;
    virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;
    virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;
    virtual void unk1c8() = 0;
};

struct NiNode : VTableBase
{
    virtual void setData(ExtraData* extra, bool flag) = 0;
};

struct TESObjectACTI : VTableBase
{
    virtual void unk1d0() = 0;
    virtual void unk1d8() = 0;
    virtual void unk1e0() = 0;
    virtual void unk1e8() = 0;
    virtual void unk1f0() = 0;
    virtual void unk1f8() = 0;
    virtual void unk200() = 0;
    virtual void unk208() = 0;
    virtual void unk210() = 0;
    virtual void unk218() = 0;
    virtual void unk220() = 0;
    virtual void unk228() = 0;
    virtual void unk230() = 0;
    virtual void unk238() = 0;
    virtual void unk240() = 0;
    virtual void unk248() = 0;
    virtual void unk250() = 0;
    virtual void* getValue() = 0;
};

Handler* TESWorldSpace_GetLODWaterType(TESWorldSpace* target);
TESObjectACTI* TESWaterForm_GetPlaceableLODWater(Handler* handler);

void TESWaterSystem_AddWater(void* output, void* context, void* value, float weight, uint64_t arg5, uint8_t arg6, uint8_t arg7);

struct TESWaterReflections
{
    uint8_t unk00[0x20];
    float weight;
};

TESWaterReflections* TESWaterSystem_FindWaterReflectionSkyOnly(void* output);

extern float real_7f7fffff;
extern Queue* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;

void BSPrecomputedVisibility_MultiCellVisibilityData_RegisterDynamicObject(Queue* queue, ExtraData* extra);
void TESWaterSystem_EnableWaterSystem(void* output);

void TESWaterSystem_AddLODWater(TESWaterSystem* output, NiAVObject* apLODWater, TESWorldSpace* apWorldSpace, NiNode* apWaterLODRoot, ExtraData* apBound, bool abLODWaterHeight)
{
    if (!apWorldSpace)
        return;

    if (TESWorldSpace_GetNoLODWater(apWorldSpace))
        return;

    uint64_t zero = 0;

    if (apBound)
    {
        LocalData foo;
        foo.unk08 = zero;
        foo.unk10 = zero;
        foo.unk18 = (uint32_t)zero;
        foo.weight = 0.0f;
        NiAVObject_Update(apBound, &foo);
    }

    TESObjectACTI* value = TESWaterForm_GetPlaceableLODWater(TESWorldSpace_GetLODWaterType(apWorldSpace));
    void* result = value->getValue();

    if (abLODWaterHeight != (uint8_t)zero)
    {
        TESWaterSystem_AddWater(output, apLODWater, result, apWorldSpace->weight, zero, (uint8_t)zero, (uint8_t)zero);
    }
    else
    {
        float weight = real_7f7fffff;
        TESWaterReflections* config = TESWaterSystem_FindWaterReflectionSkyOnly(output);
        if (config)
            weight = config->weight;
        TESWaterSystem_AddWater(output, apLODWater, result, weight, zero, (uint8_t)zero, (uint8_t)zero);
    }

    apWaterLODRoot->setData(apBound, true);
    BSPrecomputedVisibility_MultiCellVisibilityData_RegisterDynamicObject(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData, apBound);
    TESWaterSystem_EnableWaterSystem(output);
}
}   // namespace ns_TESWaterSystem_AddLODWater

// @f4 0x1407e0160  shared/water/TESWater.cpp:1547
namespace ns_TESWaterSystem_RemoveLODWater {
class BSMultiBoundNode;
class TESWaterSystem;
extern "C" {
void TESWaterSystem_RemoveWater(void* a, void* b, void* c, void* d);
void BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(void* global, void* item);
extern void* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
}

// Object whose field at 0x28 is handed to the virtual dispatch below.
class NiTimeController;
class NiExtraDataContainer;
struct NiAVObject {
    void* reserved00;
    void* reserved08;
    void* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;  // +0x28
};

// Polymorphic interface; dispatch occupies virtual slot 61 (+0x1e8).
struct NiNode {
    virtual void slot00() {}
    virtual void slot01() {}
    virtual void slot02() {}
    virtual void slot03() {}
    virtual void slot04() {}
    virtual void slot05() {}
    virtual void slot06() {}
    virtual void slot07() {}
    virtual void slot08() {}
    virtual void slot09() {}
    virtual void slot10() {}
    virtual void slot11() {}
    virtual void slot12() {}
    virtual void slot13() {}
    virtual void slot14() {}
    virtual void slot15() {}
    virtual void slot16() {}
    virtual void slot17() {}
    virtual void slot18() {}
    virtual void slot19() {}
    virtual void slot20() {}
    virtual void slot21() {}
    virtual void slot22() {}
    virtual void slot23() {}
    virtual void slot24() {}
    virtual void slot25() {}
    virtual void slot26() {}
    virtual void slot27() {}
    virtual void slot28() {}
    virtual void slot29() {}
    virtual void slot30() {}
    virtual void slot31() {}
    virtual void slot32() {}
    virtual void slot33() {}
    virtual void slot34() {}
    virtual void slot35() {}
    virtual void slot36() {}
    virtual void slot37() {}
    virtual void slot38() {}
    virtual void slot39() {}
    virtual void slot40() {}
    virtual void slot41() {}
    virtual void slot42() {}
    virtual void slot43() {}
    virtual void slot44() {}
    virtual void slot45() {}
    virtual void slot46() {}
    virtual void slot47() {}
    virtual void slot48() {}
    virtual void slot49() {}
    virtual void slot50() {}
    virtual void slot51() {}
    virtual void slot52() {}
    virtual void slot53() {}
    virtual void slot54() {}
    virtual void slot55() {}
    virtual void slot56() {}
    virtual void slot57() {}
    virtual void slot58() {}
    virtual void slot59() {}
    virtual void slot60() {}
    virtual void dispatch(void* item) {}
};

void TESWaterSystem_RemoveLODWater(TESWaterSystem* a, NiAVObject* apLODWater, NiNode* apWaterLODRoot, BSMultiBoundNode* apBound) {
    TESWaterSystem_RemoveWater(a, apLODWater, apWaterLODRoot, apBound);
    apWaterLODRoot->dispatch(apLODWater->m_pkParent);
    BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData, apBound);
}
}   // namespace ns_TESWaterSystem_RemoveLODWater

// @f4 0x1407e01e0  shared/water/TESWater.cpp:1959
namespace ns_TESWaterSystem_EnableWaterSystem {
extern uint8_t BSWaterShaderProperty_bEnabled;
extern uint8_t TESWaterSystem_bUseWater_uValue_str;

class NiAVObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168(uint32_t);
};

struct ArrayElement
{
    uint8_t unknown000[0x20];
    NiAVObject* unknown020;
};

struct TESWaterSystem
{
    uint8_t unknown000[0x18];
    ArrayElement** WaterObjects_pBuffer;
    uint8_t unknown020[8];
    uint32_t WaterObjects_iSize;
    uint8_t unknown02c[0x7c];
    uint8_t bWaterEnabled;
    uint8_t unknown0a9[9];
    uint8_t bWaterVisible;
    bool EnableWaterSystem();
};

bool TESWaterSystem::EnableWaterSystem()
{
    BSWaterShaderProperty_bEnabled = 1;
    if (bWaterEnabled == 0 && TESWaterSystem_bUseWater_uValue_str != 0)
    {
        bWaterEnabled = 1;
        bWaterVisible = 1;
        for (uint32_t index = 0; index < WaterObjects_iSize; ++index)
        {
            ArrayElement* element = WaterObjects_pBuffer[index];
            element->unknown020->unknown168(0);
        }
        return true;
    }
    return false;
}
}   // namespace ns_TESWaterSystem_EnableWaterSystem

// @f4 0x1407e0260  shared/water/TESWater.cpp:1974
namespace ns_TESWaterSystem_DisableWaterSystem {


template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T &operator[](uint32_t i) { return static_cast<T *>(data)[i]; }
  __forceinline void Clear(bool abFreeMemory) {
    if (data) {
      T *p = static_cast<T *>(data);
      uint32_t n = size;
      for (uint32_t i = 0; i < n; ++i)
        p[i].~T();
      Deallocate();
      size = 0;
    }
  }
};


class TESWaterObject : public NiRefObject {
public:
  char pad10[0x10];
  NiPointer<NiAVObject> spWaterGeometry;  // +0x20
};

extern bool BSWaterShaderProperty_bEnabled;

class TESWaterSystem {
public:
  void *vtbl;
  BSFixedString* pTag;
  int iAccumulationCount;
  int iGlobalGetWaterGeometryCount;
  BSTArray<NiPointer<TESWaterObject> > WaterObjects;
  BSTArray<NiPointer<TESWaterReflections> > WaterReflections;
  BSTArray<NiPointer<TESWaterNormals> > WaterNormals;
  BSTArray<NiPointer<TESWaterDisplacement> > WaterDisplacements;
  char pad78[0xa8 - 0x78];
  bool bWaterEnabled;
  int iLODWaterObjects;
  bool bUnderWater;
  bool bPartiallyUnderWater;
  bool bWaterVisible;
  char padb3[0xc8 - 0xb3];
  int iActiveWaterGroups;

  bool DisableWaterSystem(bool abFreeMemory, bool abFinal);
};

// src: PC_PDB_2019 0x1407e0260
bool TESWaterSystem::DisableWaterSystem(bool abFreeMemory, bool abFinal) {
  if (bWaterEnabled) {
    bWaterEnabled = false;
    BSWaterShaderProperty_bEnabled = false;
    if (abFreeMemory && abFinal) {
      WaterObjects.Clear(true);
      WaterReflections.Clear(true);
      WaterDisplacements.Clear(true);
    }
    iActiveWaterGroups = 0;
    if (!abFinal) {
      bWaterVisible = false;
      for (uint32_t i = 0; i < WaterObjects.size; ++i)
        WaterObjects[i]->spWaterGeometry->SetAppCulled(true);
    }
    bWaterEnabled = false;
  }
  return bWaterEnabled;
}
}   // namespace ns_TESWaterSystem_DisableWaterSystem

// @f4 0x1407e03f0  shared/water/TESWater.cpp:725
namespace ns_TESWaterSystem_SetUnderwaterVariables {
extern void* BSTSingletonSDMBase_pinstanceS_BGSWaterAudio;
extern bool BSWaterShader_bUnderWater;
void BGSWaterAudio_SetUnderWater(void*, bool);
struct TESWaterSystem {
    char pad[0xb0]; bool enabled; char pad2[7]; float value;
    void TESWaterSystem_SetUnderwaterVariables(bool enable, float v);
};
void TESWaterSystem::TESWaterSystem_SetUnderwaterVariables(bool abUnderwater, float afCameraZ) {
    if (abUnderwater) value = afCameraZ;
    if (abUnderwater != enabled) BGSWaterAudio_SetUnderWater(BSTSingletonSDMBase_pinstanceS_BGSWaterAudio, abUnderwater);
    enabled = abUnderwater;
    BSWaterShader_bUnderWater = abUnderwater;
}
}   // namespace ns_TESWaterSystem_SetUnderwaterVariables

// @f4 0x1407e0460  shared/water/TESWater.cpp:2817
namespace ns_TESWaterSystem_UpdateWaterSystemCallback {
class BSGeometryListCullingProcess;
// Same code as 0x1400e33f0 (matched). Original name unknown.

extern void* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
void TESWaterSystem_UpdateWaterSystem(void*, void*);

void TESWaterSystem_UpdateWaterSystemCallback(BSGeometryListCullingProcess* apGeometryListCullingProcess)
{
    TESWaterSystem_UpdateWaterSystem(BSTSingletonSDMBase_pinstanceS_TESWaterSystem, apGeometryListCullingProcess);
}
}   // namespace ns_TESWaterSystem_UpdateWaterSystemCallback

// @f4 0x1407e0480  shared/water/TESWater.cpp:2194
namespace ns_TESWaterSystem_AddRipple {
struct NiPoint3
{
    float x;
    float y;

    NiPoint3() {}
    NiPoint3(float x, float y) : x(x), y(y) {}
};

struct WorldOrigin
{
    uint8_t unk00[0xd0];
    NiPoint3 position;
};

struct TESWaterSystem
{
    uint8_t unk00[0xcc];
    uint32_t fTimeSinceLastRipplePlaced;
    void AddRipple(const NiPoint3& position, float extent);
};

struct PointArray : BSTArrayHeapAllocator, BSTArrayBase
{
    inline void Append(const NiPoint3& point)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(this);
        uint32_t slotIndex = AddUninitialized(reserve, capacity, sizeof(NiPoint3));
        NiPoint3* slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<NiPoint3*>(data) + slotIndex))
            *slot = point;
    }
};

extern bool TESWaterSystem_bUseBulletWaterDisplacements_uValue_str;
extern float TESWaterSystem_fWadingWaterQuadSize_uValue_str;
extern WorldOrigin* pPlayer_2;
extern PointArray ImageSpaceEffectWaterDisplacement_fDisplaceOffset;
extern PointArray ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset;

// Records the start and the far corner of an area around position at the two
// points queued for the next update, unless position is outside the current
// world origin's radius.
void TESWaterSystem::AddRipple(const NiPoint3& arPosition, float afSize)
{
    if (!TESWaterSystem_bUseBulletWaterDisplacements_uValue_str)
        return;

    NiPoint3 origin;
    origin = NiPoint3(pPlayer_2->position.x, pPlayer_2->position.y);
    const float deltaY = origin.y - arPosition.y;
    const float deltaX = origin.x - arPosition.x;
    if (deltaX * deltaX + deltaY * deltaY > TESWaterSystem_fWadingWaterQuadSize_uValue_str * TESWaterSystem_fWadingWaterQuadSize_uValue_str)
        return;

    fTimeSinceLastRipplePlaced = 0;
    const WorldOrigin* world = pPlayer_2;
    const float startX = (arPosition.x - world->position.x - (-512.0f)) * 0.0009765625f - 0.5f;
    const float startY = (arPosition.y - world->position.y - (-512.0f)) * 0.0009765625f - 0.5f;
    const float halfExtent = afSize * 0.5f;
    NiPoint3 end(halfExtent + startX, halfExtent + startY);
    NiPoint3 ripplepos(startX, startY);
    ImageSpaceEffectWaterDisplacement_fDisplaceOffset.Append(end);
    ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset.Append(ripplepos);
}
}   // namespace ns_TESWaterSystem_AddRipple

// @f4 0x1407e0980  shared/water/TESWater.cpp:2290
namespace ns_TESWaterSystem_HideAllDisplacementWater {
struct TESWaterSystem {
    uint8_t unk00[0x28];
    uint8_t flags28;
    uint8_t unk29[0x7];
    void* WaterReflections_pBuffer;
    uint8_t unk38[0x28];
    void** WaterDisplacements_pBuffer;
    uint8_t unk68[0x8];
    uint32_t WaterDisplacements_iSize;
};

extern "C" void TESWaterSystem_HideAllDisplacementWater(TESWaterSystem* self)
{
    uint32_t i = 0;
    if (self->WaterDisplacements_iSize > 0) {
        do {
            void* item = self->WaterDisplacements_pBuffer[i];
            void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(item) + 0x30);
            void** vtbl = *reinterpret_cast<void***>(obj);
            typedef void (*Fn)(void*, uint8_t);
            reinterpret_cast<Fn>(vtbl[0x168 / 8])(obj, 1);
            reinterpret_cast<uint8_t*>(item)[0x28] &= 0xFE;
            ++i;
        } while (i < self->WaterDisplacements_iSize);
    }
}
}   // namespace ns_TESWaterSystem_HideAllDisplacementWater

// @f4 0x1407e09e0  shared/water/TESWater.cpp:2303
namespace ns_TESWaterSystem_ResetAllStencilBits {
struct Item
{
    uint8_t unknown000[0x24];
    uint32_t unknown024;
};

struct TESWaterSystem
{
    uint8_t unknown000[0x60];
    Item** WaterDisplacements_pBuffer;
    uint8_t unknown068[0x8];
    uint32_t WaterDisplacements_iSize;
    void ResetAllStencilBits();
};

extern uint32_t TESWaterDisplacement_uiCurrentStencilBit;

void TESWaterSystem::ResetAllStencilBits()
{
    uint32_t index = 0;
    TESWaterDisplacement_uiCurrentStencilBit = 0;
    if (WaterDisplacements_iSize > index)
    {
        do
        {
            Item* item = WaterDisplacements_pBuffer[index];
            item->unknown024 = 0;
            ++index;
        } while (index < WaterDisplacements_iSize);
    }
}
}   // namespace ns_TESWaterSystem_ResetAllStencilBits

// @f4 0x1407e0b70  shared/water/TESWater.cpp:2099
namespace ns_TESWaterSystem_CreateDisplacementGeometry {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *apInstanceBuffer,
                          unsigned *apuiInitFence) throw();
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize,
                           unsigned auiAlignment,
                           bool abAlignmentRequired) throw();


class NiCloningProcess;
class NiObject : public NiRefObject {};
extern NiObject *NiObject_Clone_NiCloningProcess(NiObject *self, NiCloningProcess &kCloning) throw();

class NiCamera;
class NiUpdateData {
public:
  NiUpdateData() : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
  float time;
  NiCamera* camera;
  unsigned flags, renderObjects, fadeNodeDepth;
};

class NiProperty : public NiObject {};
class BSShaderProperty : public NiProperty {
public:
  char propertyData[0x70 - 0x10];
  unsigned flags;
};
class BSWaterShaderProperty : public BSShaderProperty {
public:
  char waterData[0xc0 - 0x78];
  BSWaterShaderProperty() throw();
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
  }
};

class BSGeometry;
class NiAVObject;
struct NiAVObjectMethods {
  const void *m00[8];
  BSGeometry *(*IsGeometry)(NiAVObject *);
  const void *m09[49];
  void (*AttachChild)(NiAVObject *, NiAVObject *, bool);
};

class NiAVObject : public NiObject {
public:
  char objectData[0x60 - 0x10];
  NiPoint3 kLocalTranslate;
  const NiAVObjectMethods *Methods() const {
    return *reinterpret_cast<const NiAVObjectMethods *const *>(this);
  }
  BSGeometry *IsGeometry() { return Methods()->IsGeometry(this); }
  void AttachChild(NiAVObject *apChild, bool abFirstAvail) {
    Methods()->AttachChild(this, apChild, abFirstAvail);
  }
};
extern void NiAVObject_Update(NiAVObject *self, NiUpdateData &arData) throw();

class BSGeometry : public NiAVObject {
public:
  char geometryData[0x128 - 0x70];
  NiPointer<BSShaderProperty> spShaderProperty;
  NiPointer<NiProperty> spProperties[2];
};

extern void BSTScatterTableBase_dtor_NiObject_bool_256(void *table) throw();
extern void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(void *table) throw();

template <class Value> class CloneTable {
public:
  struct TableBase {
    unsigned flags, capacity, freeCount, lastFree;
    const void *sentinel;
    void *allocator, *entries;
    TableBase(const void *end) throw()
        : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
    ~TableBase() throw();
  };
  void *tablePolicy;
  TableBase base;
  explicit CloneTable(const void *end) throw() : base(end) {}
};
template <> inline CloneTable<NiObject *>::TableBase::~TableBase() throw() {
  BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(this);
}
template <> inline CloneTable<bool>::TableBase::~TableBase() throw() {
  BSTScatterTableBase_dtor_NiObject_bool_256(this);
}

extern const unsigned char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256[];
extern const unsigned char BSTScatterTableKernel_deadbeef_NiObject_bool_256[];
extern unsigned NiObjectNET_ms_eCopyType;
extern unsigned char NiObjectNET_ms_cAppendCharacter;

class NiCloningProcess {
public:
  CloneTable<NiObject *> m_kCloneMap;
  CloneTable<bool> m_kProcessMap;
  unsigned m_eCopyType;
  char m_cAppendChar;
  NiPoint3 Scale;
  NiCloningProcess(float scaleFactor) throw()
      : m_kCloneMap(BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256), m_kProcessMap(BSTScatterTableKernel_deadbeef_NiObject_bool_256),
        m_eCopyType(NiObjectNET_ms_eCopyType), m_cAppendChar(NiObjectNET_ms_cAppendCharacter) {
    Scale.z = scaleFactor;
    Scale.y = scaleFactor;
    Scale.x = scaleFactor;
  }
};

class TESWaterSystem {
public:
  char pad00[0x88];
  NiPointer<NiAVObject> spWaterRoot;
  char pad90[0x120 - 0x90];
  NiPointer<NiAVObject> spDefaultDisplacementWaterObject;
  NiAVObject *CreateDisplacementGeometry(const NiPoint3 &arInitialPosition);
};

// src: PC_PDB_2019 0x1407e0b70
NiAVObject *TESWaterSystem::CreateDisplacementGeometry(const NiPoint3 &arInitialPosition) {
  NiAVObject *pdisplacement = 0;
  if (spDefaultDisplacementWaterObject) {
    {
      NiCloningProcess cloneData(1.0f);
      pdisplacement = static_cast<NiAVObject *>(
          NiObject_Clone_NiCloningProcess(spDefaultDisplacementWaterObject, cloneData));
    }
    if (pdisplacement) {
      NiAVObject *pwaterRoot = spWaterRoot;
      pdisplacement->kLocalTranslate = arInitialPosition;
      pwaterRoot->AttachChild(pdisplacement, true);
      BSGeometry *pgeometry = static_cast<BSGeometry *>(pdisplacement);
      BSShaderProperty *pshader = static_cast<BSShaderProperty *>(
          pdisplacement->IsGeometry()
              ? static_cast<NiProperty *>(pdisplacement->IsGeometry()->spProperties[1])
              : 0);
      if (!pshader) {
        pshader = new BSWaterShaderProperty;
        pgeometry->spShaderProperty = pshader;
      }
      pshader->flags |= 1;
      NiUpdateData UpdateData;
      NiAVObject_Update(pdisplacement, UpdateData);
    }
  }
  return pdisplacement;
}
}   // namespace ns_TESWaterSystem_CreateDisplacementGeometry

// @f4 0x1407e0d80  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:450
namespace ns_hknpClosestPointFuncs_convexVsConvex_TESWater {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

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

// src: PC_PDB_2019 0x1407e0d80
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
}   // namespace ns_hknpClosestPointFuncs_convexVsConvex_TESWater

// @f4 0x1407e17e0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:588
namespace ns_hknpClosestPointFuncs_externMeshVsShape_TESWater {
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

void hknpClosestPointFuncs_externMeshVsShape_TESWater(Walker* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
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
}   // namespace ns_hknpClosestPointFuncs_externMeshVsShape_TESWater

// @f4 0x1407e1a20  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:635
namespace ns_hknpClosestPointFuncs_compoundVsShape_TESWater {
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
void hknpClosestPointFuncs_compoundVsShape_TESWater(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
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
}   // namespace ns_hknpClosestPointFuncs_compoundVsShape_TESWater

// @f4 0x1407e1d60  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:694
namespace ns_hknpClosestPointFuncs_compoundVsCompound_TESWater {
struct hknpCollisionQueryContext;
void hknpClosestPointFuncs_getClosestPointsFlipped_TESWater(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape_TESWater(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound_TESWater(hknpCollisionQueryContext* queryContext, DispatchSource* query, void* queryShapeInfo, DispatchField* targetShape, uint64_t targetShapeFilterData, uint64_t targetShapeInfo, uint64_t queryToTarget, bool queryAndTargetSwapped, uint64_t collector)
{
    if (query->unknown020->unknown012 > targetShape->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped_TESWater(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    else
        hknpClosestPointFuncs_compoundVsShape_TESWater(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsCompound_TESWater

// @f4 0x1407e1dd0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:785
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCastShapeFuncs_castShapeConvex_TESWater {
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

// src: PC_PDB_2019 0x1407e1dd0
void hknpCastShapeFuncs_castShapeConvex_TESWater(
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
}   // namespace ns_hknpCastShapeFuncs_castShapeConvex_TESWater
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1407e2c50  shared/water/TESWater.cpp:1020
namespace ns_MovePlane {
class NiObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char BSWaterShaderProperty_ms_RTTI[];

uint8_t MovePlane(uint64_t apGeometry, uint64_t arPos)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(apGeometry + 0x138);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
        const uint64_t callResult1 = reinterpret_cast<NiObject*>(value1)->Invoke();
        if (!(callResult1 != reinterpret_cast<uintptr_t>(BSWaterShaderProperty_ms_RTTI))) {
            const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arPos + 0x8);
            *reinterpret_cast<uint32_t*>(value1 + 0x84) = value4;
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace ns_MovePlane

// @f4 0x1407e2cb0  shared/water/TESWater.cpp:1040
namespace ns_DoMoveWater {
struct Position { float x, y; uint32_t height; };
struct SceneObject;
struct RuntimeType;

struct ObjectExtension
{
    virtual void Destroy();
    virtual void Update();
    virtual const RuntimeType* GetType();
    uintptr_t unknown8;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    uint32_t extensionFlags;
    uint32_t height;
};

struct SceneObject
{
    uintptr_t unknown0;
    uintptr_t unknown8;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    uintptr_t unknown80;
    uintptr_t unknown88;
    uintptr_t unknown90;
    uintptr_t unknown98;
    Position position;
    uint32_t positionFlags;
    uintptr_t unknownb0;
    uintptr_t unknownb8;
    uintptr_t unknownc0;
    uintptr_t unknownc8;
    uintptr_t unknownd0;
    uintptr_t unknownd8;
    uintptr_t unknowne0;
    uintptr_t unknowne8;
    uintptr_t unknownf0;
    uintptr_t unknownf8;
    uintptr_t unknown100;
    uintptr_t unknown108;
    uintptr_t unknown110;
    uintptr_t unknown118;
    uintptr_t unknown120;
    uintptr_t unknown128;
    uintptr_t unknown130;
    ObjectExtension* extension;
};

struct HeightState
{
    uintptr_t unknown0;
    uintptr_t unknown8;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uint32_t height;
};

struct Binding
{
    uintptr_t unknown0;
    uintptr_t unknown8;
    uintptr_t unknown10;
    uint32_t bindingFlags;
    uint32_t height;
    SceneObject* owner;
    uintptr_t unknown28;
    uintptr_t unknown30;
    HeightState* secondaryState;
    uintptr_t unknown40;
    HeightState* primaryState;
};

struct BindingRegistry
{
    uintptr_t unknown0;
    uintptr_t unknown8;
    uintptr_t unknown10;
    Binding** entries;
    uintptr_t unknown20;
    uint32_t count;

    Binding* Find(SceneObject* object)
    {
        for (uint32_t index = 0; index < count; ++index)
        {
            if (entries[index]->owner == object)
                return entries[index];
        }
        return 0;
    }
};

extern const RuntimeType BSWaterShaderProperty_ms_RTTI;
extern BindingRegistry* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
void TESWaterDisplacement_SetPosition(HeightState* state, const Position* position);

uint32_t DoMoveWater(SceneObject* apGeometry)
{
    if (apGeometry)
    {
        ObjectExtension* extension = apGeometry->extension;
        const Position& position = apGeometry->position;
        if (extension && extension->GetType() == &BSWaterShaderProperty_ms_RTTI)
        {
            extension->height = position.height;
            Binding* binding = BSTSingletonSDMBase_pinstanceS_TESWaterSystem->Find(apGeometry);
            if (binding)
            {
                HeightState* primary = binding->primaryState;
                binding->height = position.height;
                if (primary)
                    TESWaterDisplacement_SetPosition(primary, &position);
                HeightState* secondary = binding->secondaryState;
                if (secondary)
                    secondary->height = position.height;
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_DoMoveWater

// @f4 0x1407e2d90  shared/water/TESWater.cpp:2526
struct ReflectionFace
{
    unsigned int face;
    float priority;   // 0x04
};

// src: reasoned name (the qsort callback for the six entries TESWaterReflections::Update sorts)
int CompareReflectionFaces(const void* left, const void* right)
{
    const float leftPriority = static_cast<const ReflectionFace*>(left)->priority;
    const float rightPriority = static_cast<const ReflectionFace*>(right)->priority;
    if (!(leftPriority >= rightPriority))
        return -1;
    return leftPriority > rightPriority;
}

// @f4 0x1407e2dd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESWater_lambda_e94a87dc_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESWater_lambda_e94a87dc_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESWater_lambda_e94a87dc_operator_call

// @f4 0x1407e2e50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESWater_lambda_e1e839db_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESWater_lambda_e1e839db_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESWater_lambda_e1e839db_operator_call

// @f4 0x1407e2ee0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESWater_lambda_28d4abf1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESWater_lambda_28d4abf1_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESWater_lambda_28d4abf1_operator_call

// @f4 0x1407e2f30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESWater_lambda_28d4abf1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESWater_lambda_28d4abf1_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESWater_lambda_28d4abf1_helper_func_cdecl

// @f4 0x1407e2fb0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESWater_lambda_8ae627fd_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x1407e2fd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESWater_lambda_8ae627fd_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESWater_lambda_8ae627fd_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESWater_lambda_8ae627fd_helper_func_cdecl

// @f4 0x1407e3040  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_TESWaterObject {
struct TESWaterObject {
    void* field_00;
    unsigned int m_uiRefCount;
};

struct RefPointer {
    RefPointer(TESWaterObject* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->m_uiRefCount));
        }
    }
    TESWaterObject* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_TESWaterObject(RefArray* array, TESWaterObject* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(aP0);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_TESWaterObject

// @f4 0x1407e3320  bsmain/bsnodevisitation.h:394
namespace ns_BSVisit_TraverseScenegraphAVObjects_DoAddWater {
struct TraversalVisitor;

int DoAddWater_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_DoAddWater(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        result = DoAddWater_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = apAVObject->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_DoAddWater(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_DoAddWater

// @f4 0x1407e33f0  bsmain/bsnodevisitation.h:394
namespace ns_BSVisit_TraverseScenegraphAVObjects_DoRemoveWater {
struct TraversalVisitor;

int DoRemoveWater_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_DoRemoveWater(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        result = DoRemoveWater_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = apAVObject->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_DoRemoveWater(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_DoRemoveWater

// @f4 0x1407e34c0  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_DoFadeWaterRipples {
// Walks a scene graph depth first and hands every geometry to the visitor until the visitor asks to stop.
// This instance hands the ripple fade value to the material of every water geometry.

class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSGeometry;
class BSShaderProperty;
class NiAlphaProperty;

// src: PC_PDB_2019 (BSVisit::BSVisitControl)
namespace BSVisit {
enum BSVisitControl {
    kContinue = 0,
    kStop = 1
};
}

// The root of the scene-graph classes.  src: RTTI (NiObject); virtual function names: modding community
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

// src: RTTI (NiObjectNET)
class NiObjectNET : public NiObject {
public:
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
};

// src: RTTI (NiAVObject)
class NiAVObject : public NiObjectNET {
public:
    uint64_t m_pkParent;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t m_uFlags_Flags;
    uint64_t uiUserData;
    uint64_t unk118;
};


// src: PC_PDB_2019 (class name)
template <class T, class TAlloc>
class NiTArray {
public:
    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int index) const { return m_pBase[index]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
};

// src: RTTI (NiNode)
class NiNode : public NiAVObject {
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int index) const { return m_kChildren.GetAt(index); }

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;  // 120
};


// src: RTTI (BSShaderMaterial)
class BSShaderMaterial : public BSIntrusiveRefCounted {
public:
    virtual ~BSShaderMaterial();

    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

// src: RTTI (BSWaterShaderMaterial)
class BSWaterShaderMaterial : public BSShaderMaterial {
public:
    uint64_t spStaticReflectionMap_m_pObject;
    uint64_t spNormalMap01_m_pObject;
    uint64_t spNormalMap02_m_pObject;
    uint32_t unk50;
    float unk54;
};

// src: RTTI (NiProperty)
class NiProperty : public NiObjectNET {
};

// src: RTTI (NiShadeProperty)
class NiShadeProperty : public NiProperty {
};

// src: RTTI (BSShaderProperty)
class BSShaderProperty : public NiShadeProperty {
public:
    uint64_t unk28;
    uint64_t ulFlags;
    uint64_t kRenderPassList_pPassList;
    uint64_t kDebugRenderPassList_pPassList;
    uint64_t pFadeNode;
    uint64_t pEffectData;
    BSShaderMaterial* material;  // 58
};

// src: RTTI (BSGeometry)
class BSGeometry : public NiAVObject {
public:
    uint64_t unk120;
    uint64_t unk128;
    NiPointer<NiAlphaProperty> alphaProperty;  // 130
    NiPointer<BSShaderProperty> shaderProperty;  // 138
};

// src: PC_PDB_2019 (DoFadeWaterRipples)
class DoFadeWaterRipples {
public:
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry)
    {
        BSShaderProperty* shaderProperty = apGeometry->shaderProperty;
        if (shaderProperty) {
            static_cast<BSWaterShaderMaterial*>(shaderProperty->material)->unk54 = fFadeAmount;
        }
        return BSVisit::kContinue;
    }

    float fFadeAmount;  // 00  src: reasoned name
};

namespace BSVisit {
// src: PC_PDB_2019 0x1407e34c0
template <class T>
BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, T& visitor)
{
    BSVisitControl result = kContinue;
    if (apAVObject) {
        BSGeometry* geometry = apAVObject->IsGeometry();
        if (geometry) {
            result = visitor(geometry);
        } else {
            NiNode* node = apAVObject->IsNode();
            if (node) {
                unsigned int count = node->GetArrayCount();
                for (unsigned int i = 0; i < count && result != kStop; ++i) {
                    result = TraverseScenegraphGeometries(node->GetAt(i), visitor);
                }
            }
        }
    }
    return result;
}

template BSVisitControl TraverseScenegraphGeometries<DoFadeWaterRipples>(NiAVObject* apAVObject,
                                                                         DoFadeWaterRipples& visitor);
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_DoFadeWaterRipples

// @f4 0x1407e3580  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_TESWater {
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

void hknpClosestPointFuncs_compoundVsShape_TESWater(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransformf* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_TESWater(CollisionDetector* queryContext, const CollisionQuery* query, void* queryShapeInfo, void* targetShape,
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

    hknpClosestPointFuncs_compoundVsShape_TESWater(queryContext, &flippedQuery, targetShapeInfo, query->shapeInfo, &query->filterData,
                  queryShapeInfo, &targetToQuery, !queryAndTargetSwapped, &flippedCollector);

    std::swap(queryContext->shapeA, queryContext->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_TESWater

// @f4 0x1407e3700  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_TESWaterDisplacement_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_TESWaterDisplacement_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_TESWaterDisplacement_BSTArrayHeapAllocator_ctor

// @f4 0x1407e3720  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_TESWaterNormals_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_TESWaterNormals_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_TESWaterNormals_BSTArrayHeapAllocator_ctor

// @f4 0x1407e3740  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_TESWaterObject_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_TESWaterObject_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_TESWaterObject_BSTArrayHeapAllocator_ctor

// @f4 0x1407e3760  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_TESWaterReflections_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_TESWaterReflections_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_TESWaterReflections_BSTArrayHeapAllocator_ctor

// @f4 0x1407e3920  gamebryo/corelibs/nimain/nitmapbase.inl:21
namespace ns_NiTMapBase_ctor_Actor {
extern "C" void *NiMalloc_uint64(unsigned int bytes);
extern "C" char NiTMapBase_vftable_Actor;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *NiTMapBase_ctor_Actor(unsigned int buckets_);
};

MapStub *MapStub::NiTMapBase_ctor_Actor(unsigned int uiHashSize)
{
    this->bucketCount = uiHashSize;
    this->vtable = &NiTMapBase_vftable_Actor;
    this->size = 0;

    void *table = NiMalloc_uint64(uiHashSize * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace ns_NiTMapBase_ctor_Actor

// @f4 0x1407e3990  gamebryo/corelibs/nimain/nitpointermap.h:29
namespace ns_NiTPointerMap_ctor {
class Actor;
class WadingWaterData;
template <int A, int B> class BSUntypedPointerHandle;
template <class T, class Handle> class BSPointerHandle;
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* NiMalloc_uint64(unsigned int size);
void* memset_2(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(NiMalloc_uint64(hashSize * 8));
        memset_2(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, K, V>
{
public:
    NiTPointerMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTPointerMap@V?$BSPointerHandle@VActor@@V?$BSUntypedPointerHandle@$0BF@$04@@@@PEAVWadingWaterData@@@@6B@)
template <>
NiTPointerMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, WadingWaterData*>::NiTPointerMap(unsigned int hashSize) : NiTMapBase<NiTPointerAllocator<unsigned __int64>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, WadingWaterData*>(hashSize)
{
}
}   // namespace ns_NiTPointerMap_ctor

// @f4 0x1407e3a80  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_TESWaterDisplacement_BSTArrayHeapAllocator_dtor {
struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_TESWaterDisplacement_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_TESWaterDisplacement_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_TESWaterDisplacement_BSTArrayHeapAllocator_dtor

// @f4 0x1407e3af0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_TESWaterNormals_BSTArrayHeapAllocator_dtor {
struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_TESWaterNormals_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_TESWaterNormals_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_TESWaterNormals_BSTArrayHeapAllocator_dtor

// @f4 0x1407e3b60  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_TESWaterObject_BSTArrayHeapAllocator_dtor {
struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_TESWaterObject_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_TESWaterObject_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_TESWaterObject_BSTArrayHeapAllocator_dtor

// @f4 0x1407e3bd0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_TESWaterReflections_BSTArrayHeapAllocator_dtor {
struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_TESWaterReflections_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_TESWaterReflections_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_TESWaterReflections_BSTArrayHeapAllocator_dtor

// @f4 0x1407e3d50  gamebryo/corelibs/nimain/nitmapbase.inl:34
namespace ns_NiTMapBase_dtor_Actor {
uint64_t NiTMapBase_RemoveAll_Actor();
uint64_t NiFree_NiMemoryDefines(uint64_t);

extern unsigned char NiTMapBase_vftable_Actor[];

uint64_t NiTMapBase_dtor_Actor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiTMapBase_vftable_Actor);
    NiTMapBase_RemoveAll_Actor();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    return NiFree_NiMemoryDefines(value3);
}
}   // namespace ns_NiTMapBase_dtor_Actor

// @f4 0x1407e3d80  gamebryo/corelibs/nimain/nitpointerlistbase.inl:33
namespace ns_NiTPointerListBase_dtor_BSPointerHandle {
// Stand-in for the node and owner (Q5 flagged until include/ has the classes).
struct Node {
    Node* next;   // +0x00
    void* unk08;           // +0x08
    uint32_t f10;          // +0x10
};

class Owner {
public:
    Node* head;    // +0x00
    void* f08;              // +0x08
    uint32_t f10;           // +0x10

    void NiTPointerListBase_dtor_BSPointerHandle();
};

extern void BSPointerAllocator_Deallocate(uint32_t*, Node*);

void Owner::NiTPointerListBase_dtor_BSPointerHandle()
{
    Node* node = head;
    while (node) {
        Node* cur = node;
        node = node->next;
        cur->f10 = 0;
        BSPointerAllocator_Deallocate(&f10, cur);
    }
    f10 = 0;
    head = 0;
    f08 = 0;
}
}   // namespace ns_NiTPointerListBase_dtor_BSPointerHandle

// @f4 0x1407e3de0
namespace ns_NiTPointerListSingleThread_dtor {
// Stand-in for the node and owner (Q5 flagged until include/ has the classes).
struct Node {
    Node* next;   // +0x00
    void* unk08;           // +0x08
    uint32_t f10;          // +0x10
};

class Owner {
public:
    Node* head;    // +0x00
    void* f08;              // +0x08
    uint32_t f10;           // +0x10

    void NiTPointerListSingleThread_dtor();
};

extern void BSPointerAllocator_Deallocate(uint32_t*, Node*);

void Owner::NiTPointerListSingleThread_dtor()
{
    Node* node = head;
    while (node) {
        Node* cur = node;
        node = node->next;
        cur->f10 = 0;
        BSPointerAllocator_Deallocate(&f10, cur);
    }
    f10 = 0;
    head = 0;
    f08 = 0;
}
}   // namespace ns_NiTPointerListSingleThread_dtor

// @f4 0x1407e3e40  gamebryo/corelibs/nimain/nitpointermap.inl:18
namespace ns_NiTPointerMap_dtor {
// NiTPointerMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, WadingWaterData*> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTPointerMap_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_WadingWaterData {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTPointerMap and of its NiTMapBase (src: RTTI)
extern const void* const NiTPointerMap_vftable[];
extern const void* const NiTMapBase_vftable_Actor[];
// RemoveAll of this map type
void NiTMapBase_RemoveAll_Actor(NiTPointerMap_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_WadingWaterData* map);
// NiFree
void NiFree_NiMemoryDefines(void* memory);

// src: RTTI: destructor of NiTPointerMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, WadingWaterData*> (NiTMapBase destructor inlined)
void DestroyNiTPointerMap_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_WadingWaterData(NiTPointerMap_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_WadingWaterData* map)
{
    map->vtable = NiTPointerMap_vftable;
    NiTMapBase_RemoveAll_Actor(map);
    map->vtable = NiTMapBase_vftable_Actor;
    NiTMapBase_RemoveAll_Actor(map);
    NiFree_NiMemoryDefines(map->m_ppkHashTable);
}
}   // namespace ns_NiTPointerMap_dtor

// @f4 0x1407e3eb0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BSWaterShaderMaterial {
struct BSWaterShaderMaterial
{
	virtual void* Dtor(unsigned int auiFlags);
	long uiRefCount;
};

BSWaterShaderMaterial** BSTSmartPointer_operator_assign_BSWaterShaderMaterial(BSWaterShaderMaterial** apThis, BSWaterShaderMaterial* apRhs)
{
	BSWaterShaderMaterial* pOld = *apThis;
	if (apRhs != pOld)
	{
		if (apRhs)
			_InterlockedIncrement(&apRhs->uiRefCount);
		*apThis = apRhs;
		if (pOld && !_InterlockedDecrement(&pOld->uiRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSWaterShaderMaterial

// @f4 0x1407e3ef0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BSCubeMapCamera_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSCubeMapCamera_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSCubeMapCamera_operator_assign

// @f4 0x1407e3f30  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_TESWaterDisplacement_operator_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x1407e3f70  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_TESWaterDisplacement_operator_assign_2 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_TESWaterDisplacement_operator_assign_2(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_TESWaterDisplacement_operator_assign_2

// @f4 0x1407e3fb0  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_TESWaterNormals_operator_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x1407e3ff0  gamebryo/corelibs/nimain/nismartpointer.h:155
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_TESWaterNormals_operator_assign_2(OwnedRef** destination, OwnedRef* other) {
    auto next = other;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x1407e4030  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_TESWaterReflections_operator_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x1407e4070  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_TESWaterReflections_operator_assign_2 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_TESWaterReflections_operator_assign_2(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_TESWaterReflections_operator_assign_2

// @f4 0x1407e4270  shared/water/TESWater.cpp:962
namespace ns_DoAddWater_operator_call {
extern "C" void TESWaterSystem_AddWater(void* a, void* b, void* c, float d, void* e, uint8_t f, uint8_t g);
extern "C" bool BGSWaterAudio_IsSoundNode(void* a, void* b);
extern "C" void BGSWaterAudio_RegisterWaterAudioEmitter(void* a, void* b, void* c);
extern "C" void* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BGSWaterAudio;
extern "C" uint8_t BSWaterShaderProperty_ms_RTTI;

struct Cls {
    void* unk00;
    float unk08;
    uint8_t unk0c[0xc];
    uint8_t unk18;
    uint8_t unk19;
};

struct Vtbl {
    uint8_t unk00[0x20];
    void* (*unk20)(void*);
    uint8_t unk28[0x28];
    void* (*unk50)(void*);
};

struct Obj {
    Vtbl* vtbl;
};

struct Obj2 {
    uint8_t unk00[0x138];
    void* unk138;
};

struct Vtbl2 {
    uint8_t unk00[0x10];
    void* (*unk10)(void*);
};

extern "C" int DoAddWater_operator_call(Cls* self, Obj* apAVObject)
{
    void* r = apAVObject->vtbl->unk50(apAVObject);
    void* rdi = r;
    if (r != nullptr) {
        void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x138);
        if (p != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(p);
            void* type = reinterpret_cast<void*(*)(void*)>(vtbl[2])(p);
            if (type == &BSWaterShaderProperty_ms_RTTI) {
                uint8_t b19 = self->unk19;
                void* r8 = self->unk00;
                void* rcx = BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
                float xmm3 = self->unk08;
                uint8_t b18 = self->unk18;
                void* rax = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10);
                TESWaterSystem_AddWater(rcx, rdi, r8, xmm3, rax, b18, b19);
                return BSVisit::Continue;
            }
        }
    } else {
        void* rax = self->unk00;
        if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0xa8) != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(apAVObject);
            void* r = reinterpret_cast<NiObject*>(apAVObject)->IsNode();
            void* rdi2 = r;
            if (BGSWaterAudio_IsSoundNode(BSTSingletonSDMBase_pinstanceS_BGSWaterAudio, r)) {
                void* r8 = self->unk00;
                void* rcx = BSTSingletonSDMBase_pinstanceS_BGSWaterAudio;
                r8 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r8) + 0xa8);
                BGSWaterAudio_RegisterWaterAudioEmitter(rcx, rdi2, r8);
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_DoAddWater_operator_call

// @f4 0x1407e4380  shared/water/TESWater.cpp:1508
namespace ns_DoRemoveWater_operator_call {
class DispatchInterface_f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke() = 0;
};
class NiObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BGSWaterAudio_IsSoundNode(uint64_t, uint64_t);
uint64_t BGSWaterAudio_UnRegisterWaterAudioEmitter(uint64_t, uint64_t);
uint64_t TESWaterSystem_RemoveWater(uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_BGSWaterAudio;
extern uint64_t BSTSingletonSDMBase_pinstanceS_TESWaterSystem;

uint32_t DoRemoveWater_operator_call(uint64_t arg1, uint64_t apAVObject)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_f*>(apAVObject)->Invoke();
    if (!(callResult1 == 0)) {
        const uint64_t value3 = BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
        const uint64_t callResult2 = TESWaterSystem_RemoveWater(value3, callResult1);
        return BSVisit::Continue;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(apAVObject);
    const uint64_t callResult2 = reinterpret_cast<NiObject*>(apAVObject)->Invoke();
    const uint64_t value5 = BSTSingletonSDMBase_pinstanceS_BGSWaterAudio;
    const uint64_t callResult3 = BGSWaterAudio_IsSoundNode(value5, callResult2);
    if (!(static_cast<uint8_t>(callResult3) == 0)) {
        const uint64_t value7 = BSTSingletonSDMBase_pinstanceS_BGSWaterAudio;
        BGSWaterAudio_UnRegisterWaterAudioEmitter(value7, callResult2);
        return BSVisit::Continue;
    }
    return BSVisit::Continue;
}
}   // namespace ns_DoRemoveWater_operator_call

// @f4 0x1407e43f0
namespace ns_NiPointer_TESWaterDisplacement_scalar_deleting_dtor {
// Destroys a holder of one counted reference (releasing it) and, when bit 0 of the flags is set, frees the holder to
// the game heap; returns the holder.

class NiRefObject  // src: RTTI
{
public:
	virtual void Unk00();
	virtual void DeleteThis();

	long refCount;  // 08
};

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

struct RefHolder
{
	RefHolder* NiPointer_TESWaterDisplacement_scalar_deleting_dtor(uint32_t a_flags);

	NiRefObject* object;  // 00
};

RefHolder* RefHolder::NiPointer_TESWaterDisplacement_scalar_deleting_dtor(uint32_t a_flags)
{
	NiRefObject* held = object;
	if (held && _InterlockedDecrement(&held->refCount) == 0)
		held->DeleteThis();
	if (a_flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_NiPointer_TESWaterDisplacement_scalar_deleting_dtor

// @f4 0x1407e4460
namespace ns_NiPointer_TESWaterNormals_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct TESWaterNormals {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

struct Holder {
    TESWaterNormals* object;
};

// Releases the held object, then frees the holder when the low flag bit is set.
Holder* NiPointer_TESWaterNormals_scalar_deleting_dtor(Holder* holder, uint32_t flags)
{
    TESWaterNormals* object = holder->object;
    if (object) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->m_uiRefCount)) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, holder, 0);
    }

    return holder;
}
}   // namespace ns_NiPointer_TESWaterNormals_scalar_deleting_dtor

// @f4 0x1407e44d0
namespace ns_NiPointer_TESWaterObject_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct TESWaterObject {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

struct Holder {
    TESWaterObject* object;
};

// Releases the held object, then frees the holder when the low flag bit is set.
Holder* NiPointer_TESWaterObject_scalar_deleting_dtor(Holder* holder, uint32_t flags)
{
    TESWaterObject* object = holder->object;
    if (object) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->m_uiRefCount)) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, holder, 0);
    }

    return holder;
}
}   // namespace ns_NiPointer_TESWaterObject_scalar_deleting_dtor

// @f4 0x1407e4540
namespace ns_NiPointer_TESWaterReflections_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct TESWaterReflections {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

struct Holder {
    TESWaterReflections* object;
};

// Releases the held object, then frees the holder when the low flag bit is set.
Holder* NiPointer_TESWaterReflections_scalar_deleting_dtor(Holder* holder, uint32_t flags)
{
    TESWaterReflections* object = holder->object;
    if (object) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->m_uiRefCount)) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, holder, 0);
    }

    return holder;
}
}   // namespace ns_NiPointer_TESWaterReflections_scalar_deleting_dtor

// @f4 0x1407e45b0
namespace ns_NiTMapBase_scalar_deleting_dtor_Actor {
// Deleting destructor of the actor-handle to wading-water-data map: removes all entries, frees the bucket table and
// frees the map to the game heap when asked to.  src: RTTI (vtable name)

class Actor;            // src: RTTI
class WadingWaterData;  // src: RTTI

template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle;  // src: RTTI

template <class T, class Handle>
class BSPointerHandle;  // src: RTTI

template <class T>
class NiTPointerAllocator;  // src: RTTI

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void NiFree_NiMemoryDefines(void* a_memory);  // NiFree

template <class Allocator, class Key, class Value>
class NiTMapBase  // src: RTTI
{
public:
	NiTMapBase() {}

	virtual ~NiTMapBase()
	{
		NiTMapBase_RemoveAll_Actor();
		NiFree_NiMemoryDefines(hashTable);
	}

	static void operator delete(void* a_memory)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(a_memory, false);
	}

	void NiTMapBase_RemoveAll_Actor();  // RemoveAll

	uint32_t hashSize;   // 08
	uint32_t unk0C;      // 0C
	void** hashTable;    // 10
	uint32_t count;      // 18
	uint32_t unk1C;      // 1C
};

// Instantiating the constructor emits the vtable and with it the deleting destructor.
template NiTMapBase<NiTPointerAllocator<uint64_t>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >,
                    WadingWaterData*>::NiTMapBase();
}   // namespace ns_NiTMapBase_scalar_deleting_dtor_Actor

// @f4 0x1407e4620
namespace ns_NiTPointerMap_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiTMapBase_vftable_Actor[];
extern unsigned char NiTPointerMap_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* NiTMapBase_RemoveAll_Actor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiFree_NiMemoryDefines(void*);

void* NiTPointerMap_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = NiTPointerMap_vftable;
    NiTMapBase_RemoveAll_Actor(apArg1);
    apArg1->m0 = NiTMapBase_vftable_Actor;
    NiTMapBase_RemoveAll_Actor(apArg1);
    NiFree_NiMemoryDefines(apArg1->m10);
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
}   // namespace ns_NiTPointerMap_scalar_deleting_dtor

// @f4 0x1407e46a0
namespace ns_BGSWaterAudio_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSWaterAudio_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSWaterAudio_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSWaterAudio_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSWaterAudio_scalar_deleting_dtor

// @f4 0x1407e4700
namespace ns_TESWaterDisplacement_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESWaterDisplacement_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESWaterDisplacement_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESWaterDisplacement_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESWaterDisplacement_scalar_deleting_dtor

// @f4 0x1407e4760
namespace ns_TESWaterNormals_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESWaterNormals_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESWaterNormals_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESWaterNormals_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESWaterNormals_scalar_deleting_dtor

// @f4 0x1407e47c0
namespace ns_TESWaterObject_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESWaterObject_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESWaterObject_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESWaterObject_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESWaterObject_scalar_deleting_dtor

// @f4 0x1407e4820
namespace ns_TESWaterReflections_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESWaterReflections_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESWaterReflections_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESWaterReflections_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESWaterReflections_scalar_deleting_dtor

// @f4 0x1407e4880
namespace ns_WadingWaterData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* WadingWaterData_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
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
}   // namespace ns_WadingWaterData_scalar_deleting_dtor

// @f4 0x1407e4930  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiPointer_BSMultiBoundAABB_BSTArrayHeapAllocator_Add {
// The same machine code as BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::Add(NiPointer<NiAVObject>&) (0x140174a10); the declarations below are named after that copy's types.


// BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>
struct NiAVObjectNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_NiPointer_BSMultiBoundAABB_BSTArrayHeapAllocator_Add(const NiPointer<NiAVObject>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t NiAVObjectNiPtrArray::BSTArray_NiPointer_BSMultiBoundAABB_BSTArrayHeapAllocator_Add(const NiPointer<NiAVObject>& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<NiAVObject>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<NiAVObject>*>(data)[index]) NiPointer<NiAVObject>(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_BSMultiBoundAABB_BSTArrayHeapAllocator_Add

// @f4 0x1407e49a0  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiPointer_TESWaterDisplacement_BSTArrayHeapAllocator_Add {



// BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator>
struct TESWaterDisplacementNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<TESWaterDisplacement>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t TESWaterDisplacementNiPtrArray::Add(const NiPointer<TESWaterDisplacement>& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<TESWaterDisplacement>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<TESWaterDisplacement>*>(data)[index]) NiPointer<TESWaterDisplacement>(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_TESWaterDisplacement_BSTArrayHeapAllocator_Add

// @f4 0x1407e4a10  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiPointer_TESWaterNormals_BSTArrayHeapAllocator_Add {

// src: RTTI (class key)
class TESWaterNormals : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        T* pointer = other.object;
        if (pointer) {
            pointer->IncRefCount();
        }
        object = pointer;
    }

    T* object;
};

// BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator>
struct TESWaterNormalsNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<TESWaterNormals>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t TESWaterNormalsNiPtrArray::Add(const NiPointer<TESWaterNormals>& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<TESWaterNormals>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<TESWaterNormals>*>(data)[index]) NiPointer<TESWaterNormals>(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_TESWaterNormals_BSTArrayHeapAllocator_Add

// @f4 0x1407e4a80  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiPointer_TESWaterReflections_BSTArrayHeapAllocator_Add {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class TESWaterReflections : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        T* pointer = other.object;
        if (pointer) {
            pointer->IncRefCount();
        }
        object = pointer;
    }

    T* object;
};

// BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator>
struct TESWaterReflectionsNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<TESWaterReflections>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t TESWaterReflectionsNiPtrArray::Add(const NiPointer<TESWaterReflections>& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<TESWaterReflections>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<TESWaterReflections>*>(data)[index]) NiPointer<TESWaterReflections>(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_TESWaterReflections_BSTArrayHeapAllocator_Add

// @f4 0x1407e4af0  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiPoint2_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_NiPoint2_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_NiPoint2_BSTArrayHeapAllocator_Add

// @f4 0x1407e4b50  bsshader/BSCubeMapCamera.h:70
namespace ns_BSCubeMapCamera_AddCubeMapScene {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern uint32_t __fastcall BSTArrayBase_AddUninitialized(void* pBase, void* pFunctor, uint32_t capacity, uint32_t elemSize);

struct Functor {
    void* m_o0;
    void* m_o8;
};

struct NiAVObject {
    uint8_t m_o0[8];
    long m_uiRefCount;
};

struct Array {
    NiAVObject** m_o0;
    uint32_t m_o8;
    uint32_t m_oC;
    uint8_t m_o10[8];
};

struct BSCubeMapCamera {
    uint8_t m_o0[0x1a0];
    Array spCubeMapSceneA;
};

void __fastcall BSCubeMapCamera_AddCubeMapScene(BSCubeMapCamera* pThis, NiAVObject* apObject) {
    Array* pArr = &pThis->spCubeMapSceneA;
    Functor functor;
    functor.m_o0 = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.m_o8 = pArr;
    uint32_t idx = BSTArrayBase_AddUninitialized(pArr->m_o10, &functor, pArr->m_o8, 8);
    if (idx != 0xFFFFFFFF) {
        NiAVObject** pDst = pArr->m_o0 + idx;
        if (pDst) {
            *pDst = apObject;
            if (apObject) {
                _InterlockedIncrement(&apObject->m_uiRefCount);
            }
        }
    }
}
}   // namespace ns_BSCubeMapCamera_AddCubeMapScene

// @f4 0x1407e4bc0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESWaterDisplacement {
struct NiPointerTESWaterDisplacement;  // NiPointer<TESWaterDisplacement>

// BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator>
struct NiPointerTESWaterDisplacementArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerTESWaterDisplacementArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<TESWaterDisplacement>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_TESWaterDisplacement

// @f4 0x1407e4c00  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESWaterNormals {
struct NiPointerTESWaterNormals;  // NiPointer<TESWaterNormals>

// BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator>
struct NiPointerTESWaterNormalsArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerTESWaterNormalsArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<TESWaterNormals>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_TESWaterNormals

// @f4 0x1407e4c40  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPointer_TESWaterObject_BSTArrayHeapAllocator_AddUninitialized {
struct NiPointerTESWaterObject;  // NiPointer<TESWaterObject>

// BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator>
struct NiPointerTESWaterObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerTESWaterObjectArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<TESWaterObject>) */);
}
}   // namespace ns_BSTArray_NiPointer_TESWaterObject_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1407e4c80  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESWaterReflections {
struct NiPointerTESWaterReflections;  // NiPointer<TESWaterReflections>

// BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator>
struct NiPointerTESWaterReflectionsArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerTESWaterReflectionsArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<TESWaterReflections>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_TESWaterReflections

// @f4 0x1407e4cc0  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPoint2_BSTArrayHeapAllocator_AddUninitialized {
struct NiPoint2;  // NiPoint2

// BSTArray<NiPoint2, BSTArrayHeapAllocator>
struct NiPoint2Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPoint2Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPoint2) */);
}
}   // namespace ns_BSTArray_NiPoint2_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1407e4d40  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_TESWaterDisplacement_BSTArrayHeapAllocator_Clear {
struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_TESWaterDisplacement_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_TESWaterDisplacement_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    Elem8* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_TESWaterDisplacement_BSTArrayHeapAllocator_Clear

// @f4 0x1407e4dc0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_TESWaterNormals_BSTArrayHeapAllocator_Clear {
struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_TESWaterNormals_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_TESWaterNormals_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    Elem8* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_TESWaterNormals_BSTArrayHeapAllocator_Clear

// @f4 0x1407e4e40  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_TESWaterObject_BSTArrayHeapAllocator_Clear {
struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_TESWaterObject_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_TESWaterObject_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    Elem8* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_TESWaterObject_BSTArrayHeapAllocator_Clear

// @f4 0x1407e4ec0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_TESWaterReflections_BSTArrayHeapAllocator_Clear {
struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_TESWaterReflections_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_TESWaterReflections_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    Elem8* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_TESWaterReflections_BSTArrayHeapAllocator_Clear

// @f4 0x1407e4f40  gamebryo/corelibs/nimain/nitmapbase.inl:197
// Empty stub: performs no work and returns to the caller.
void __stdcall NiTMapBase_ClearValue_Actor() {}

// @f4 0x1407e4f50  bscore/bstsingleton.h:217
extern uint8_t BSTSingletonSDMOpStaticBuffer_BGSWaterAudio_QBuffer_cBuffer;
void* BGSWaterAudio_ctor(void*);

void* BSTSingletonSDMOpStaticBuffer_BGSWaterAudio_Create(void) {
    return BGSWaterAudio_ctor(&BSTSingletonSDMOpStaticBuffer_BGSWaterAudio_QBuffer_cBuffer);
}

// @f4 0x1407e4f60  gamebryo/corelibs/nimain/nitpointerlistbase.inl:50
namespace ns_NiTPointerListBase_DeleteItem_BSPointerHandle {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

void BSPointerAllocator_Deallocate(unsigned __int64);

void NiTPointerListBase_DeleteItem_BSPointerHandle(unsigned __int64 auiArg0, Arg1* pkItem)
{
	pkItem->u10 = 0;
	BSPointerAllocator_Deallocate(auiArg0 + 0x10);
}
}   // namespace ns_NiTPointerListBase_DeleteItem_BSPointerHandle

// @f4 0x1407e4f70  gamebryo/corelibs/nimain/nitpointermap.inl:34
namespace ns_NiTPointerMap_DeleteItem {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void BSPointerAllocator_Deallocate(unsigned __int64);

void NiTPointerMap_DeleteItem(unsigned __int64 auiArg0, Arg1* pkItem)
{
	pkItem->u10 = 0;
	BSPointerAllocator_Deallocate(auiArg0 + 0x18);
}
}   // namespace ns_NiTPointerMap_DeleteItem

// @f4 0x1407e4f90  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_BGSWaterAudio_Destroy {
void BGSWaterAudio_dtor();

void BSTSingletonSDMOpStaticBuffer_BGSWaterAudio_Destroy(void)
{
    BGSWaterAudio_dtor();
    return;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BGSWaterAudio_Destroy

// @f4 0x1407e4fa0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_TESWaterDisplacement {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void BSTArray_DestructItems_TESWaterDisplacement(NiRefObject*** apThis, unsigned int aiStartIndex, unsigned int aiCount)
{
	NiRefObject** ppEntry = *apThis + aiStartIndex;
	for (unsigned int i = 0; i < aiCount; ++i)
	{
		NiRefObject* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->m_uiRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_DestructItems_TESWaterDisplacement

// @f4 0x1407e4ff0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_NiPointer_TESWaterNormals_BSTArrayHeapAllocator_DestructItems {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void BSTArray_NiPointer_TESWaterNormals_BSTArrayHeapAllocator_DestructItems(NiRefObject*** apThis, unsigned int aiStartIndex, unsigned int aiCount)
{
	NiRefObject** ppEntry = *apThis + aiStartIndex;
	for (unsigned int i = 0; i < aiCount; ++i)
	{
		NiRefObject* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->m_uiRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_NiPointer_TESWaterNormals_BSTArrayHeapAllocator_DestructItems

// @f4 0x1407e5040  bscore/BSTArray.inl:1452
namespace ns_BSTArray_NiPointer_TESWaterObject_BSTArrayHeapAllocator_DestructItems {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void BSTArray_NiPointer_TESWaterObject_BSTArrayHeapAllocator_DestructItems(NiRefObject*** apThis, unsigned int aiStartIndex, unsigned int aiCount)
{
	NiRefObject** ppEntry = *apThis + aiStartIndex;
	for (unsigned int i = 0; i < aiCount; ++i)
	{
		NiRefObject* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->m_uiRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_NiPointer_TESWaterObject_BSTArrayHeapAllocator_DestructItems

// @f4 0x1407e5090  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_TESWaterReflections {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void BSTArray_DestructItems_TESWaterReflections(NiRefObject*** apThis, unsigned int aiStartIndex, unsigned int aiCount)
{
	NiRefObject** ppEntry = *apThis + aiStartIndex;
	for (unsigned int i = 0; i < aiCount; ++i)
	{
		NiRefObject* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->m_uiRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_DestructItems_TESWaterReflections

// @f4 0x1407e50e0  bsshader/ImageSpaceEffectDepthOfField.h:116
// src: PC_PDB_2019 0x1407e50e0 (declaration types; members are read and written at byte offsets)

void ImageSpaceEffectDepthOfField_DoFog(uint8_t* self)
{
    uint64_t v0;
    uint64_t v1;
    if (((uint16_t)0x0 >= ((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_usSize)) {
        ((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_usSize = (uint16_t)(0 + 0x1);
        ((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_usESize = (uint16_t)(((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_usESize + (uint16_t)0x1);
        v0 = 0;
    } else {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_pBase) == (uint8_t)0x0)) {
            ((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_usESize = (uint16_t)(((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_usESize + (uint16_t)0x1);
        }
        v0 = *(uint64_t *)&((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_pBase;
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_pBase) = (uint8_t)(0 + 0x1);
    if (((uint16_t)(0 + 0x1) >= ((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_usSize)) {
        ((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_usSize = (uint16_t)0x2;
        ((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_usESize = (uint16_t)(((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_usESize + (uint16_t)0x1);
    } else {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_pBase + 0x1) == (uint8_t)0x0)) {
            ((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_usESize = (uint16_t)(((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_usESize + (uint16_t)0x1);
        }
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_pBase + 0x1) = (uint8_t)(0 + 0x1);
    if (((uint16_t)0x2 >= ((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_usSize)) {
        ((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_usSize = (uint16_t)0x3;
    } else {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_pBase + 0x2) != (uint8_t)0x0)) {
            ((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_usESize = (uint16_t)(((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_usESize + (uint16_t)0xffff);
        }
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_pBase + 0x2) = (uint8_t)0x0;
    if (((uint16_t)0x3 >= ((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_usSize)) {
        ((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_usSize = (uint16_t)0x4;
    } else {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_pBase + 0x3) != (uint8_t)0x0)) {
            ((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_usESize = (uint16_t)(((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_usESize + (uint16_t)0xffff);
        }
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_pBase + 0x3) = (uint8_t)0x0;
    if (((uint16_t)0x4 >= ((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_usSize)) {
        ((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_usSize = (uint16_t)0x5;
        ((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_usESize = (uint16_t)(((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_usESize + (uint16_t)0x1);
        v1 = 5;
    } else {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_pBase + 0x4) == (uint8_t)0x0)) {
            ((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_usESize = (uint16_t)(((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_usESize + (uint16_t)0x1);
        }
        v1 = *(uint64_t *)&((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_pBase;
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectDepthOfField *)self)->pEffectOn_m_pBase + 0x4) = (uint8_t)0x1;
    *(uint8_t *)&((fields::ImageSpaceEffectDepthOfField *)self)->UseFog = (uint8_t)0x1;
}

// @f4 0x1407e5200  bsshader/ImageSpaceEffectDepthOfField.h:103
struct FlagState
{
    uint8_t unk000[0xb8];
    uint8_t* flags;
    uint16_t unkC0;
    uint16_t lastSet;
    uint16_t count;
    uint8_t unkC6[0x168 - 0xc6];
    uint8_t unk168;
};

static inline void SetFlag(FlagState* state, uint16_t index)
{
    if (index >= state->lastSet) {
        state->lastSet = index + 1;
        ++state->count;
    } else if (state->flags[index] == 0) {
        ++state->count;
    }
    state->flags[index] = 1;
}

static inline void ClearFlag(FlagState* state, uint16_t index)
{
    if (index >= state->lastSet) {
        state->lastSet = index + 1;
    } else if (state->flags[index] != 0) {
        --state->count;
    }
    state->flags[index] = 0;
}

void ImageSpaceEffectDepthOfField_DoStandard(FlagState* state)
{
    SetFlag(state, 0);
    SetFlag(state, 1);
    SetFlag(state, 2);
    ClearFlag(state, 3);
    ClearFlag(state, 4);
    state->unk168 = 0;
}

// @f4 0x1407e5340  gamebryo/corelibs/nimain/NiFrustumPlanes.inl:109
// A holder whose 32-bit field at 0x60 is read here.
struct UnkHolder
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
    uint32_t unk60;
};

// Returns the holder's field at 0x60.
uint32_t NiFrustumPlanes_GetActivePlaneState(const UnkHolder* object)
{
    return object->unk60;
}

// @f4 0x1407e5350  bscore/BSTArray.inl:481
namespace ns_BSTArray_NiPointer_TESWaterDisplacement_BSTArrayHeapAllocator_GetAt {
// BSTArray_NiPointer_TESWaterDisplacement_BSTArrayHeapAllocator_GetAt: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_NiPointer_TESWaterDisplacement_BSTArrayHeapAllocator_GetAt(uint32_t a_index);
};

uint64_t* Object::BSTArray_NiPointer_TESWaterDisplacement_BSTArrayHeapAllocator_GetAt(uint32_t aiIndex)
{
    return &data[aiIndex];
}
}   // namespace ns_BSTArray_NiPointer_TESWaterDisplacement_BSTArrayHeapAllocator_GetAt

// @f4 0x1407e5360  bscore/BSTArray.inl:481
namespace ns_BSTArray_NiPointer_TESWaterNormals_BSTArrayHeapAllocator_GetAt {
// BSTArray_NiPointer_TESWaterNormals_BSTArrayHeapAllocator_GetAt: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_NiPointer_TESWaterNormals_BSTArrayHeapAllocator_GetAt(uint32_t a_index);
};

uint64_t* Object::BSTArray_NiPointer_TESWaterNormals_BSTArrayHeapAllocator_GetAt(uint32_t aiIndex)
{
    return &data[aiIndex];
}
}   // namespace ns_BSTArray_NiPointer_TESWaterNormals_BSTArrayHeapAllocator_GetAt

// @f4 0x1407e5370  bscore/BSTArray.inl:481
namespace ns_BSTArray_NiPointer_TESWaterObject_BSTArrayHeapAllocator_GetAt {
// BSTArray_NiPointer_TESWaterObject_BSTArrayHeapAllocator_GetAt: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_NiPointer_TESWaterObject_BSTArrayHeapAllocator_GetAt(uint32_t a_index);
};

uint64_t* Object::BSTArray_NiPointer_TESWaterObject_BSTArrayHeapAllocator_GetAt(uint32_t aiIndex)
{
    return &data[aiIndex];
}
}   // namespace ns_BSTArray_NiPointer_TESWaterObject_BSTArrayHeapAllocator_GetAt

// @f4 0x1407e5380  bscore/BSTArray.inl:481
namespace ns_BSTArray_NiPointer_TESWaterReflections_BSTArrayHeapAllocator_GetAt {
// BSTArray_NiPointer_TESWaterReflections_BSTArrayHeapAllocator_GetAt: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_NiPointer_TESWaterReflections_BSTArrayHeapAllocator_GetAt(uint32_t a_index);
};

uint64_t* Object::BSTArray_NiPointer_TESWaterReflections_BSTArrayHeapAllocator_GetAt(uint32_t aiIndex)
{
    return &data[aiIndex];
}
}   // namespace ns_BSTArray_NiPointer_TESWaterReflections_BSTArrayHeapAllocator_GetAt

// @f4 0x1407e5390  gamebryo/corelibs/nimain/nitmapbase.inl:148
namespace ns_NiTMapBase_GetAt_BSPointerHandle {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);

uint8_t NiTMapBase_GetAt_BSPointerHandle(int64_t *self,uint32_t *key,uint64_t *val)
{
  uint64_t *value1;
  uint64_t value2;
  uint64_t value3;
  uint32_t buffer8 [2];
  uint32_t buffer10 [2];

  buffer8[0] = *key;
  value3 = ((Callback2R)(*(uint64_t *)(*self + 8)))((uint64_t)(self), (uint64_t)(buffer8));
  value1 = *(uint64_t **)(self[2] + (value3 & 0xffffffff) * 8);
  while( true ) {
    if (value1 == (uint64_t *)0x0) {
      return (uint8_t)(value3 & 0xffffffffffffff00);
    }
    buffer8[0] = *(uint32_t *)(value1 + 1);
    buffer10[0] = *key;
    value3 = ((Callback3R)(*(uint64_t *)(*self + 0x10)))((uint64_t)(self), (uint64_t)(buffer10), (uint64_t)(buffer8));
    if ((char)value3 != '\0') break;
    value1 = (uint64_t *)*value1;
  }
  value2 = value1[2];
  *val = value2;
  return (1);
}
}   // namespace ns_NiTMapBase_GetAt_BSPointerHandle

// @f4 0x1407e54f0  gamebryo/corelibs/nimain/nitmapbase.inl:214
struct TreeNode {
    TreeNode* next;
    uint32_t key;
    uint32_t unk0C;
    void* value;
    uint64_t unk18;
};

struct FreeNodeList {
    virtual void unk00();
    virtual void* unk08(uint32_t* key);
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();

    uint32_t capacity;
    uint32_t unk04;
    TreeNode** buckets;
};

void NiTMapBase_GetNext_NiTPointerAllocator(FreeNodeList* list, TreeNode** cursorSlot, uint32_t* outKey, void** outValue)
{
    TreeNode* node = *cursorSlot;
    *outKey = node->key;
    *outValue = node->value;

    TreeNode* next = node->next;
    if (next != 0)
    {
        *cursorSlot = next;
        return;
    }

    uint32_t key = node->key;
    uint32_t index = (uint32_t)list->unk08(&key) + 1;
    uint32_t capacity = list->capacity;

    for (; index < capacity; ++index)
    {
        TreeNode* bucket = list->buckets[index];
        if (bucket != 0)
        {
            *cursorSlot = bucket;
            return;
        }
    }

    *cursorSlot = 0;
}

// @f4 0x1407e5670  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_BGSWaterAudio_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSWaterAudio;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSWaterAudio_QBuffer_cBuffer;
Singleton* BGSWaterAudio_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_BGSWaterAudio_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSWaterAudio)
        BSTSingletonSDMBase_pinstanceS_BGSWaterAudio = BGSWaterAudio_ctor(&BSTSingletonSDMOpStaticBuffer_BGSWaterAudio_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_BGSWaterAudio_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x1407e56a0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BGSWaterAudio {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSWaterAudio;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSWaterAudio_QBuffer_cBuffer;
Singleton* BGSWaterAudio_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BGSWaterAudio()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSWaterAudio)
        BSTSingletonSDMBase_pinstanceS_BGSWaterAudio = BGSWaterAudio_ctor(&BSTSingletonSDMOpStaticBuffer_BGSWaterAudio_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSWaterAudio

// @f4 0x1407e56d0  gamebryo/corelibs/nimain/nitmapbase.inl:181
bool NiTMapBase_IsKeysEqual_Actor(const uint32_t& first, const uint32_t& second, const uint32_t& third)
{
    return second == third;
}

// @f4 0x1407e56e0  shared/water/TESWater.h:367
namespace ns_TESWaterSystem_IsWaterVisible {
// TESWaterSystem_IsWaterVisible: returns the byte at +0xB2.
// src: reasoned (name unknown)
struct TESWaterSystem {
    uint64_t unk00;  // 00
    uint64_t pTag;  // 08
    uint64_t unk10;  // 10
    uint64_t WaterObjects_pBuffer;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t WaterReflections_pBuffer;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t WaterNormals_pBuffer;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t WaterDisplacements_pBuffer;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t spWaterRoot;  // 88
    uint64_t pCurrentWaterType;  // 90
    uint64_t unk98;  // 98
    uint64_t pCustomWorldSpace;  // A0
    uint64_t unkA8;  // A8
    uint16_t unkB0;  // B0
    uint8_t  bWaterVisible;  // B2

    uint8_t TESWaterSystem_IsWaterVisible();
};

uint8_t TESWaterSystem::TESWaterSystem_IsWaterVisible()
{
    return bWaterVisible;
}
}   // namespace ns_TESWaterSystem_IsWaterVisible

// @f4 0x1407e56f0  gamebryo/corelibs/nimain/nitmapbase.inl:171
// Reasoned: the bucket of a 32-bit key (key modulo the bucket count at 0x08).
struct NiTMapBase_KeyToHashIndex_Actor_Table
{
    uint32_t NiTMapBase_KeyToHashIndex_Actor(const uint32_t& key) const;

    uint64_t unk00;
    uint32_t bucketCount; // 0x08
};

uint32_t NiTMapBase_KeyToHashIndex_Actor_Table::NiTMapBase_KeyToHashIndex_Actor(const uint32_t& key) const
{
    return (uint32_t)((uint64_t)key % (uint64_t)bucketCount);
}

// @f4 0x1407e5700  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_BGSWaterAudio_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_BGSWaterAudio;
void BGSWaterAudio_dtor(void*);

void BSTSingletonSDM_BGSWaterAudio_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSWaterAudio != 0)
    {
        BGSWaterAudio_dtor(BSTSingletonSDMBase_pinstanceS_BGSWaterAudio);
        BSTSingletonSDMBase_pinstanceS_BGSWaterAudio = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_BGSWaterAudio_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x1407e5730  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BGSWaterAudio {
extern void* BSTSingletonSDMBase_pinstanceS_BGSWaterAudio;
void BGSWaterAudio_dtor(void*);

void BSTSingletonSDMBase_KillSDM_BGSWaterAudio()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSWaterAudio != 0)
    {
        BGSWaterAudio_dtor(BSTSingletonSDMBase_pinstanceS_BGSWaterAudio);
        BSTSingletonSDMBase_pinstanceS_BGSWaterAudio = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSWaterAudio

// @f4 0x1407e5760  bscore/BSTArray.inl:1478
namespace ns_BSTArray_NiPointer_TESWaterDisplacement_BSTArrayHeapAllocator_MoveItems {
struct NiPointerTESWaterDisplacement;  // NiPointer<TESWaterDisplacement>

// BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator>
struct NiPointerTESWaterDisplacementArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerTESWaterDisplacementArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(NiPointer<TESWaterDisplacement>) */);
}
}   // namespace ns_BSTArray_NiPointer_TESWaterDisplacement_BSTArrayHeapAllocator_MoveItems

// @f4 0x1407e5790  bscore/BSTArray.inl:1478
namespace ns_BSTArray_NiPointer_TESWaterNormals_BSTArrayHeapAllocator_MoveItems {
struct NiPointerTESWaterNormals;  // NiPointer<TESWaterNormals>

// BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator>
struct NiPointerTESWaterNormalsArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerTESWaterNormalsArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(NiPointer<TESWaterNormals>) */);
}
}   // namespace ns_BSTArray_NiPointer_TESWaterNormals_BSTArrayHeapAllocator_MoveItems

// @f4 0x1407e57c0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_NiPointer_TESWaterObject_BSTArrayHeapAllocator_MoveItems {
struct NiPointerTESWaterObject;  // NiPointer<TESWaterObject>

// BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator>
struct NiPointerTESWaterObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerTESWaterObjectArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(NiPointer<TESWaterObject>) */);
}
}   // namespace ns_BSTArray_NiPointer_TESWaterObject_BSTArrayHeapAllocator_MoveItems

// @f4 0x1407e57f0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_NiPointer_TESWaterReflections_BSTArrayHeapAllocator_MoveItems {
struct NiPointerTESWaterReflections;  // NiPointer<TESWaterReflections>

// BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator>
struct NiPointerTESWaterReflectionsArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerTESWaterReflectionsArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(NiPointer<TESWaterReflections>) */);
}
}   // namespace ns_BSTArray_NiPointer_TESWaterReflections_BSTArrayHeapAllocator_MoveItems

// @f4 0x1407e5820  gamebryo/corelibs/nimain/nitpointermap.inl:27
namespace ns_NiTPointerMap_NewItem {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void* BSPointerAllocator_Allocate(void*) throw();

void NiTPointerMap_NewItem(Object* apArg1)
{
    BSPointerAllocator_Allocate(&apArg1->m18);
}
}   // namespace ns_NiTPointerMap_NewItem

// @f4 0x1407e5830  bscore/BSTArray.inl:367
namespace ns_BSTArray_NiPointer_BSMultiBoundAABB_BSTArrayHeapAllocator_QAllocSize {
// Holds the value this accessor returns.
struct Holder
{
    uint64_t unk00; // 00
    uint32_t value; // 08
};

// Returns the held value.
uint32_t BSTArray_NiPointer_BSMultiBoundAABB_BSTArrayHeapAllocator_QAllocSize(Holder* self)
{
    return self->value;
}
}   // namespace ns_BSTArray_NiPointer_BSMultiBoundAABB_BSTArrayHeapAllocator_QAllocSize

// @f4 0x1407e5840  gamebryo/corelibs/nimain/NiAVObject.h:148
struct Flags
{
	char pad00[0x108];
	unsigned int uiFlags;
};

unsigned int NiAVObject_QAlwaysDraw(const Flags* apThis)
{
	return static_cast<unsigned int>((static_cast<unsigned __int64>(apThis->uiFlags) >> 11) & 0x1);
}

// @f4 0x1407e5850  bscore/bstsingleton.h:212
namespace ns_BSTSingletonSDMOpStaticBuffer_BGSWaterAudio_QBuffer {
// src: reasoned name

extern unsigned char BSTSingletonSDMOpStaticBuffer_BGSWaterAudio_QBuffer_cBuffer[];

void* BSTSingletonSDMOpStaticBuffer_BGSWaterAudio_QBuffer()
{
    return BSTSingletonSDMOpStaticBuffer_BGSWaterAudio_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BGSWaterAudio_QBuffer

// @f4 0x1407e5860  game/misc/Main.h:304
extern uint32_t Main_iFrameCounter;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the 32-bit global 0x14378e3a8.
uint32_t Main_QFrameCount()
{
    return Main_iFrameCounter;
}

// @f4 0x1407e5870  bsshader/ImageSpaceManager.h:468
// src: reasoned - reads an indexed float after thirty-two leading elements.
float GetIndexedFloat32(const float* values, unsigned int index)
{
    return values[static_cast<unsigned __int64>(index) + 32];
}

// @f4 0x1407e5880  bscore/bstsingleton.h:98
namespace ns_BSTSingletonSDMBase_QInitialized_TESWaterSystem {
extern void* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;

bool BSTSingletonSDMBase_QInitialized_TESWaterSystem()
{
    return BSTSingletonSDMBase_pinstanceS_TESWaterSystem != 0;
}
}   // namespace ns_BSTSingletonSDMBase_QInitialized_TESWaterSystem

// @f4 0x1407e5890  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_BGSWaterAudio_BSTSingletonSDMOpStaticBuffer_QInstance {
extern void* BSTSingletonSDMBase_pinstanceS_BGSWaterAudio;

void* BSTSingletonSDM_BGSWaterAudio_BSTSingletonSDMOpStaticBuffer_QInstance()
{
    return BSTSingletonSDMBase_pinstanceS_BGSWaterAudio;
}
}   // namespace ns_BSTSingletonSDM_BGSWaterAudio_BSTSingletonSDMOpStaticBuffer_QInstance

// @f4 0x1407e58a0  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_BGSWaterAudio {
extern void* BSTSingletonSDMBase_pinstanceS_BGSWaterAudio;

void* BSTSingletonSDMBase_QInstance_BGSWaterAudio()
{
    return BSTSingletonSDMBase_pinstanceS_BGSWaterAudio;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_BGSWaterAudio

// @f4 0x1407e58b0  bsmain/BSPortal.h:128
namespace ns_BSPortal_QMultiBoundRoomLeft {
class BSMultiBoundRoom;
struct BSPortal {
    char m_pad_0x0[0x130];
    void* m_value;
    void* QMultiBoundRoomLeft();
};

void* BSPortal::QMultiBoundRoomLeft() { return m_value; }
}   // namespace ns_BSPortal_QMultiBoundRoomLeft

// @f4 0x1407e58c0  bsmain/BSPortal.h:131
uintptr_t BSPortal_QMultiBoundRoomRight(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const uintptr_t*>(data + 0x138);
}

// @f4 0x1407e58d0  shared/tesforms/world/TESWaterForm.h:242
namespace ns_TESWaterForm_QNoiseWindDirection0 {
// TESWaterForm_QNoiseWindDirection0: returns the float at +0x130.
// src: reasoned (name unknown)
struct TESWaterForm {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t strFullName;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t NoiseTexture0_TextureName;  // 70
    uint64_t unk78;  // 78
    uint64_t NoiseTexture1_TextureName;  // 80
    uint64_t unk88;  // 88
    uint64_t NoiseTexture2_TextureName;  // 90
    uint64_t unk98;  // 98
    uint64_t pMaterialType;  // A0
    uint64_t pWaterSound;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    float    value;  // 130

    float TESWaterForm_QNoiseWindDirection0();
};

float TESWaterForm::TESWaterForm_QNoiseWindDirection0()
{
    return value;
}
}   // namespace ns_TESWaterForm_QNoiseWindDirection0

// @f4 0x1407e58e0  shared/tesforms/world/TESWaterForm.h:243
namespace ns_TESWaterForm_QNoiseWindDirection1 {
// TESWaterForm_QNoiseWindDirection1: returns the float at +0x134.
// src: reasoned (name unknown)
struct TESWaterForm {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t strFullName;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t NoiseTexture0_TextureName;  // 70
    uint64_t unk78;  // 78
    uint64_t NoiseTexture1_TextureName;  // 80
    uint64_t unk88;  // 88
    uint64_t NoiseTexture2_TextureName;  // 90
    uint64_t unk98;  // 98
    uint64_t pMaterialType;  // A0
    uint64_t pWaterSound;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint32_t unk130;  // 130
    float    value;  // 134

    float TESWaterForm_QNoiseWindDirection1();
};

float TESWaterForm::TESWaterForm_QNoiseWindDirection1()
{
    return value;
}
}   // namespace ns_TESWaterForm_QNoiseWindDirection1

// @f4 0x1407e58f0  shared/tesforms/world/TESWaterForm.h:244
namespace ns_TESWaterForm_QNoiseWindDirection2 {
// TESWaterForm_QNoiseWindDirection2: returns the float at +0x138.
// src: reasoned (name unknown)
struct TESWaterForm {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t strFullName;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t NoiseTexture0_TextureName;  // 70
    uint64_t unk78;  // 78
    uint64_t NoiseTexture1_TextureName;  // 80
    uint64_t unk88;  // 88
    uint64_t NoiseTexture2_TextureName;  // 90
    uint64_t unk98;  // 98
    uint64_t pMaterialType;  // A0
    uint64_t pWaterSound;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    float    value;  // 138

    float TESWaterForm_QNoiseWindDirection2();
};

float TESWaterForm::TESWaterForm_QNoiseWindDirection2()
{
    return value;
}
}   // namespace ns_TESWaterForm_QNoiseWindDirection2

// @f4 0x1407e5900  shared/tesforms/world/TESWaterForm.h:245
namespace ns_TESWaterForm_QNoiseWindSpeed0 {
// TESWaterForm_QNoiseWindSpeed0: returns the float at +0x13C.
// src: reasoned (name unknown)
struct TESWaterForm {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t strFullName;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t NoiseTexture0_TextureName;  // 70
    uint64_t unk78;  // 78
    uint64_t NoiseTexture1_TextureName;  // 80
    uint64_t unk88;  // 88
    uint64_t NoiseTexture2_TextureName;  // 90
    uint64_t unk98;  // 98
    uint64_t pMaterialType;  // A0
    uint64_t pWaterSound;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint32_t unk138;  // 138
    float    value;  // 13C

    float TESWaterForm_QNoiseWindSpeed0();
};

float TESWaterForm::TESWaterForm_QNoiseWindSpeed0()
{
    return value;
}
}   // namespace ns_TESWaterForm_QNoiseWindSpeed0

// @f4 0x1407e5910  shared/tesforms/world/TESWaterForm.h:246
namespace ns_TESWaterForm_QNoiseWindSpeed1 {
// TESWaterForm_QNoiseWindSpeed1: returns the float at +0x140.
// src: reasoned (name unknown)
struct TESWaterForm {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t strFullName;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t NoiseTexture0_TextureName;  // 70
    uint64_t unk78;  // 78
    uint64_t NoiseTexture1_TextureName;  // 80
    uint64_t unk88;  // 88
    uint64_t NoiseTexture2_TextureName;  // 90
    uint64_t unk98;  // 98
    uint64_t pMaterialType;  // A0
    uint64_t pWaterSound;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    float    value;  // 140

    float TESWaterForm_QNoiseWindSpeed1();
};

float TESWaterForm::TESWaterForm_QNoiseWindSpeed1()
{
    return value;
}
}   // namespace ns_TESWaterForm_QNoiseWindSpeed1

// @f4 0x1407e5920  shared/tesforms/world/TESWaterForm.h:247
namespace ns_TESWaterForm_QNoiseWindSpeed2 {
// TESWaterForm_QNoiseWindSpeed2: returns the float at +0x144.
// src: reasoned (name unknown)
struct TESWaterForm {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t strFullName;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t NoiseTexture0_TextureName;  // 70
    uint64_t unk78;  // 78
    uint64_t NoiseTexture1_TextureName;  // 80
    uint64_t unk88;  // 88
    uint64_t NoiseTexture2_TextureName;  // 90
    uint64_t unk98;  // 98
    uint64_t pMaterialType;  // A0
    uint64_t pWaterSound;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint32_t unk140;  // 140
    float    value;  // 144

    float TESWaterForm_QNoiseWindSpeed2();
};

float TESWaterForm::TESWaterForm_QNoiseWindSpeed2()
{
    return value;
}
}   // namespace ns_TESWaterForm_QNoiseWindSpeed2

// @f4 0x1407e5930  bsmain/BSPortal.h:74
namespace ns_BSPortalSharedNode_QPortal {
class BSPortal;
struct BSPortalSharedNode {
    char m_pad_0x0[0x158];
    BSPortal* pPortal;
    BSPortal* QPortal();
};

BSPortal* BSPortalSharedNode::QPortal() { return pPortal; }
}   // namespace ns_BSPortalSharedNode_QPortal

// @f4 0x1407e5940  shared/tesforms/world/TESWaterForm.h:280
namespace ns_TESWaterForm_QResetNoiseTextures {
// TESWaterForm_QResetNoiseTextures: returns the byte at +0x200.
// src: reasoned (name unknown)
struct TESWaterForm {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t strFullName;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t NoiseTexture0_TextureName;  // 70
    uint64_t unk78;  // 78
    uint64_t NoiseTexture1_TextureName;  // 80
    uint64_t unk88;  // 88
    uint64_t NoiseTexture2_TextureName;  // 90
    uint64_t unk98;  // 98
    uint64_t pMaterialType;  // A0
    uint64_t pWaterSound;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t pConsumeSpell;  // 1C0
    uint64_t pContactSpell;  // 1C8
    uint64_t spNoiseTexture0;  // 1D0
    uint64_t spNoiseTexture1;  // 1D8
    uint64_t spNoiseTexture2;  // 1E0
    uint64_t pPlaceableAutoWater;  // 1E8
    uint64_t pPlaceableLODWater;  // 1F0
    uint64_t pWaterShaderMaterial;  // 1F8
    uint8_t  bResetNoiseTextures;  // 200

    uint8_t TESWaterForm_QResetNoiseTextures();
};

uint8_t TESWaterForm::TESWaterForm_QResetNoiseTextures()
{
    return bResetNoiseTextures;
}
}   // namespace ns_TESWaterForm_QResetNoiseTextures

// @f4 0x1407e5950  bsmain/BSCompoundFrustum.h:147
namespace ns_BSCompoundFrustum_QSkipViewFrustum {
// BSCompoundFrustum_QSkipViewFrustum: returns the byte at +0xCC.
// src: reasoned (name unknown)
struct BSCompoundFrustum {
    uint64_t kPlanes_pBuffer;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t kFunctionOperators_pBuffer;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t kViewFrustum_m_Pad;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t pCamera;  // B0
    uint64_t pCPUFeatures;  // B8
    uint64_t unkC0;  // C0
    uint32_t iFirstOp;  // C8
    uint8_t  bSkipViewFrustum;  // CC

    uint8_t BSCompoundFrustum_QSkipViewFrustum();
};

uint8_t BSCompoundFrustum::BSCompoundFrustum_QSkipViewFrustum()
{
    return bSkipViewFrustum;
}
}   // namespace ns_BSCompoundFrustum_QSkipViewFrustum

// @f4 0x1407e5960  bsshader/shaders/BSWaterShaderMaterial.h:64
namespace ns_BSWaterShaderMaterial_QStaticReflectionTexture {
class NiTexture;
struct BSWaterShaderMaterial {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    NiTexture* spStaticReflectionMap;
    NiTexture* QStaticReflectionTexture();
};

NiTexture* BSWaterShaderMaterial::QStaticReflectionTexture() {
    return spStaticReflectionMap;
}
}   // namespace ns_BSWaterShaderMaterial_QStaticReflectionTexture

// @f4 0x1407e5970  bsmain/BSPortalGraph.h:120
namespace ns_BSPortalGraphEntry_QUnboundCompoundFrustum {
class BSCompoundFrustum;
struct BSPortalGraphEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pPortalGraph;
    uint64_t lMultiBoundRoomAccumList_pBuffer;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spMultiBoundRoomRoot;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t kVisibilityMap_pTerminator;
    uint64_t unk58;
    uint64_t kVisibilityMap_pTable;
    uint8_t unk68;
    void* QUnboundCompoundFrustum();
};

void* BSPortalGraphEntry::QUnboundCompoundFrustum() {
    return &unk68;
}
}   // namespace ns_BSPortalGraphEntry_QUnboundCompoundFrustum

// @f4 0x1407e5980  shared/tesforms/world/TESWaterForm.h:212
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    float value;
};
float TESWaterForm_QUnderwaterFogAmount(const Record* record)
{
    return record->value;
}

// @f4 0x1407e5990  shared/tesforms/world/TESWaterForm.h:214
namespace ns_TESWaterForm_QUnderwaterFogDistFar {
// TESWaterForm_QUnderwaterFogDistFar: returns the float at +0xE0.
// src: reasoned (name unknown)
struct TESWaterForm {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t strFullName;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t NoiseTexture0_TextureName;  // 70
    uint64_t unk78;  // 78
    uint64_t NoiseTexture1_TextureName;  // 80
    uint64_t unk88;  // 88
    uint64_t NoiseTexture2_TextureName;  // 90
    uint64_t unk98;  // 98
    uint64_t pMaterialType;  // A0
    uint64_t pWaterSound;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    float    Data_UnderwaterFogDistFar;  // E0

    float TESWaterForm_QUnderwaterFogDistFar();
};

float TESWaterForm::TESWaterForm_QUnderwaterFogDistFar()
{
    return Data_UnderwaterFogDistFar;
}
}   // namespace ns_TESWaterForm_QUnderwaterFogDistFar

// @f4 0x1407e59a0  shared/tesforms/world/TESWaterForm.h:213
float TESWaterForm_QUnderwaterFogDistNear(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const float*>(data + 0xdc);
}

// @f4 0x1407e59b0  bsmain/BSPortalGraph.h:123
namespace ns_BSPortalGraphEntry_QVisibleUnboundSpace {
// BSPortalGraphEntry_QVisibleUnboundSpace: returns the byte at +0x138.
// src: reasoned (name unknown)
struct BSPortalGraphEntry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t pPortalGraph;  // 10
    uint64_t lMultiBoundRoomAccumList_pBuffer;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t spMultiBoundRoomRoot;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t kVisibilityMap_pTerminator;  // 50
    uint64_t unk58;  // 58
    uint64_t kVisibilityMap_pTable;  // 60
    uint64_t kCompoundFrustum_kPlanes_pBuffer;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t kCompoundFrustum_kFunctionOperators_pBuffer;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t kCompoundFrustum_kViewFrustum_m_Pad;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t kCompoundFrustum_pCamera;  // 118
    uint64_t kCompoundFrustum_pCPUFeatures;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint8_t  bVisibleUnboundSpace;  // 138

    uint8_t BSPortalGraphEntry_QVisibleUnboundSpace();
};

uint8_t BSPortalGraphEntry::BSPortalGraphEntry_QVisibleUnboundSpace()
{
    return bVisibleUnboundSpace;
}
}   // namespace ns_BSPortalGraphEntry_QVisibleUnboundSpace

// @f4 0x1407e59c0  shared/tesforms/world/TESWaterForm.h:286
namespace ns_TESWaterForm_QWaterMaterial {
class BSWaterShaderMaterial;
struct TESWaterForm {
    char m_pad_0x0[0x1f8];
    BSWaterShaderMaterial* pWaterShaderMaterial;
    BSWaterShaderMaterial* QWaterMaterial();
};

BSWaterShaderMaterial* TESWaterForm::QWaterMaterial() { return pWaterShaderMaterial; }
}   // namespace ns_TESWaterForm_QWaterMaterial

// @f4 0x1407e59d0  bsshader/shaders/BSWaterShaderProperty.h:127
struct BSWaterShaderProperty {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t m_spControllers;
    uint64_t pExtra;
    uint64_t unk28;
    uint64_t ulFlags;
    uint64_t kRenderPassList;
    uint64_t kDebugRenderPassList;
    uint64_t pFadeNode;
    uint64_t pEffectData;
    BSShaderMaterial* pMaterial;
    void* QWaterShaderMaterial();
};

void* BSWaterShaderProperty::QWaterShaderMaterial() {
    return pMaterial;
}

// @f4 0x1407e59e0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_BSWaterShaderMaterial_Release {
struct BSWaterShaderMaterial
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long uiRefCount;
};

void BSTSmartPointerIntrusiveRefCount_BSWaterShaderMaterial_Release(BSWaterShaderMaterial* apPtr)
{
	if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
		apPtr->Dtor(1);
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BSWaterShaderMaterial_Release

// @f4 0x1407e5a00  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_BSCubeMapCamera_Release {
// NiPointer_BSCubeMapCamera_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class BSCubeMapCamera {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_BSCubeMapCamera_Release(BSCubeMapCamera* a_object);
};

void Object::NiPointer_BSCubeMapCamera_Release(BSCubeMapCamera* apObject)
{
    if (apObject && _InterlockedDecrement(&apObject->refCount) == 0) {
        apObject->Unk01();
    }
}
}   // namespace ns_NiPointer_BSCubeMapCamera_Release

// @f4 0x1407e5a20  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_TESWaterDisplacement_Release {
// NiPointer_TESWaterDisplacement_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class TESWaterDisplacement {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_TESWaterDisplacement_Release(TESWaterDisplacement* a_object);
};

void Object::NiPointer_TESWaterDisplacement_Release(TESWaterDisplacement* apObject)
{
    if (apObject && _InterlockedDecrement(&apObject->refCount) == 0) {
        apObject->Unk01();
    }
}
}   // namespace ns_NiPointer_TESWaterDisplacement_Release

// @f4 0x1407e5a40  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_TESWaterNormals_Release {
// NiPointer_TESWaterNormals_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class TESWaterNormals {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_TESWaterNormals_Release(TESWaterNormals* a_object);
};

void Object::NiPointer_TESWaterNormals_Release(TESWaterNormals* apObject)
{
    if (apObject && _InterlockedDecrement(&apObject->refCount) == 0) {
        apObject->Unk01();
    }
}
}   // namespace ns_NiPointer_TESWaterNormals_Release

// @f4 0x1407e5a60  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_TESWaterObject_Release {
// NiPointer_TESWaterObject_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class TESWaterObject {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_TESWaterObject_Release(TESWaterObject* a_object);
};

void Object::NiPointer_TESWaterObject_Release(TESWaterObject* apObject)
{
    if (apObject && _InterlockedDecrement(&apObject->refCount) == 0) {
        apObject->Unk01();
    }
}
}   // namespace ns_NiPointer_TESWaterObject_Release

// @f4 0x1407e5a80  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_TESWaterReflections_Release {
// NiPointer_TESWaterReflections_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class TESWaterReflections {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_TESWaterReflections_Release(TESWaterReflections* a_object);
};

void Object::NiPointer_TESWaterReflections_Release(TESWaterReflections* apObject)
{
    if (apObject && _InterlockedDecrement(&apObject->refCount) == 0) {
        apObject->Unk01();
    }
}
}   // namespace ns_NiPointer_TESWaterReflections_Release

// @f4 0x1407e5aa0  gamebryo/corelibs/nimain/nitmapbase.inl:130
namespace ns_NiTMapBase_RemoveAll_Actor {
struct HashEntry
{
    HashEntry* next;
};

struct HashTable
{
    virtual void Destroy(uint32_t flags);
    virtual uint32_t Hash(const void* key);
    virtual bool KeysEqual(const void* first, const void* second);
    virtual void SetEntry(HashEntry* entry);
    virtual void ClearEntry(HashEntry* entry);
    virtual HashEntry* CreateEntry();
    virtual void DeleteEntry(HashEntry* entry);

    uint32_t bucketCount;
    HashEntry** buckets;
    uint32_t entryCount;

    void NiTMapBase_RemoveAll_Actor();
};

void HashTable::NiTMapBase_RemoveAll_Actor()
{
    for (uint32_t bucket = 0; bucket < bucketCount; ++bucket)
    {
        while (buckets[bucket])
        {
            HashEntry* entry = buckets[bucket];
            buckets[bucket] = entry->next;
            ClearEntry(entry);
            DeleteEntry(entry);
        }
    }
    entryCount = 0;
}
}   // namespace ns_NiTMapBase_RemoveAll_Actor

// @f4 0x1407e5b50  gamebryo/corelibs/nimain/nitpointerlistbase.inl:16
namespace ns_NiTPointerListBase_RemoveAll_BSPointerHandle {
// Stand-in for the node and owner (Q5 flagged until include/ has the classes).
struct Node {
    Node* next;   // +0x00
    void* unk08;           // +0x08
    uint32_t f10;          // +0x10
};

class Owner {
public:
    Node* head;    // +0x00
    void* f08;              // +0x08
    uint32_t f10;           // +0x10

    void NiTPointerListBase_RemoveAll_BSPointerHandle();
};

extern void BSPointerAllocator_Deallocate(uint32_t*, Node*);

void Owner::NiTPointerListBase_RemoveAll_BSPointerHandle()
{
    Node* node = head;
    while (node) {
        Node* cur = node;
        node = node->next;
        cur->f10 = 0;
        BSPointerAllocator_Deallocate(&f10, cur);
    }
    f10 = 0;
    head = 0;
    f08 = 0;
}
}   // namespace ns_NiTPointerListBase_RemoveAll_BSPointerHandle

// @f4 0x1407e5bb0  gamebryo/corelibs/nimain/nitmapbase.inl:82
namespace ns_NiTMapBase_RemoveAt_Actor {
// RemoveAt: 276 bytes.
// Real name (PC_PDB_2019): NiTMapBase<NiTPointerAllocator<unsigned __int64>,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,WadingWaterData * __ptr64>::RemoveAt
// Declaration: bool NiTMapBase<NiTPointerAllocator<unsigned __int64>,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,WadingWaterData*>::RemoveAt(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > key)
// Decorated: ?RemoveAt@?$NiTMapBase@V?$NiTPointerAllocator@_K@@V?$BSPointerHandle@VActor@@V?$BSUntypedPointerHandle@$0BF@$04@@@@PEAVWadingWaterData@@@@QEAA_NV?$BSPointerHandle@VActor@@V?$BSUntypedPointerHandle@$0BF@$04@@@@@Z
// Original source file: Shared/Water/TESWater.cpp
// Tag it: // src: PC_PDB_2019 0x1407e5bb0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1407e5bb0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

template <class T>
class NiTPointerAllocator {
};

template <int IndexBits, int RefBits>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;

    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iBits(other.iBits) {}
};


class WadingWaterData;

template <class Key, class Value>
class NiTMapItem {
public:
    NiTMapItem* next;
    Key first;
    Value second;
};

template <class Allocator, class Key, class Value>
class NiTMapBase {
public:
    typedef NiTMapItem<Key, Value> value_type;

    class AntiBloatAllocator : public Allocator {
    public:
        unsigned int size;
    };

    virtual ~NiTMapBase() {}
    virtual unsigned int hash_function(Key key) const = 0;
    virtual bool key_eq(Key lhs, Key rhs) const = 0;
    virtual void assign_value(value_type* value, Key key, Value mapped) = 0;
    virtual void clear_value(value_type* value) = 0;
    virtual value_type* malloc_value() = 0;
    virtual void free_value(value_type* value) = 0;

    bool RemoveAt(Key key);

private:
    unsigned int m_uiHashSize;
    value_type** m_ppkHashTable;
    AntiBloatAllocator m_kAllocator;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef NiTMapBase<NiTPointerAllocator<unsigned __int64>, ActorHandle, WadingWaterData*> WadingWaterMap;

// src: PC_PDB_2019 0x1407e5bb0
template <>
bool WadingWaterMap::RemoveAt(ActorHandle key)
{
    unsigned int bucket = hash_function(key);
    value_type* item = m_ppkHashTable[bucket];
    if (item == 0)
        return false;

    if (key_eq(key, item->first)) {
        m_ppkHashTable[bucket] = item->next;
        clear_value(item);
        free_value(item);
        --m_kAllocator.size;
        return true;
    }

    value_type* previous = item;
    item = item->next;
    while (item != 0) {
        if (key_eq(key, item->first)) {
            previous->next = item->next;
            clear_value(item);
            free_value(item);
            --m_kAllocator.size;
            return true;
        }
        previous = item;
        item = item->next;
    }
    return false;
}
}   // namespace ns_NiTMapBase_RemoveAt_Actor

// @f4 0x1407e5cd0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_NiPointer_TESWaterDisplacement_BSTArrayHeapAllocator_RemoveFast {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A BSTArray of counted pointers.
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void BSTArray_NiPointer_TESWaterDisplacement_BSTArrayHeapAllocator_RemoveFast(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray::BSTArray_NiPointer_TESWaterDisplacement_BSTArrayHeapAllocator_RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
	uint32_t tail = size - aiIndex - aiHowMany;
	uint32_t moveCount = tail < aiHowMany ? tail : aiHowMany;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + aiIndex;
	for (uint32_t i = 0; i < aiHowMany; ++i)
		items[i].Release();
	MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= aiHowMany;
}
}   // namespace ns_BSTArray_NiPointer_TESWaterDisplacement_BSTArrayHeapAllocator_RemoveFast

// @f4 0x1407e5d70  bscore/BSTArray.inl:1146
namespace ns_BSTArray_NiPointer_TESWaterNormals_BSTArrayHeapAllocator_RemoveFast {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A BSTArray of counted pointers.
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void BSTArray_NiPointer_TESWaterNormals_BSTArrayHeapAllocator_RemoveFast(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray::BSTArray_NiPointer_TESWaterNormals_BSTArrayHeapAllocator_RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
	uint32_t tail = size - aiIndex - aiHowMany;
	uint32_t moveCount = tail < aiHowMany ? tail : aiHowMany;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + aiIndex;
	for (uint32_t i = 0; i < aiHowMany; ++i)
		items[i].Release();
	MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= aiHowMany;
}
}   // namespace ns_BSTArray_NiPointer_TESWaterNormals_BSTArrayHeapAllocator_RemoveFast

// @f4 0x1407e5e10  bscore/BSTArray.inl:1146
namespace ns_BSTArray_NiPointer_TESWaterObject_BSTArrayHeapAllocator_RemoveFast {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A BSTArray of counted pointers.
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void BSTArray_NiPointer_TESWaterObject_BSTArrayHeapAllocator_RemoveFast(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray::BSTArray_NiPointer_TESWaterObject_BSTArrayHeapAllocator_RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
	uint32_t tail = size - aiIndex - aiHowMany;
	uint32_t moveCount = tail < aiHowMany ? tail : aiHowMany;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + aiIndex;
	for (uint32_t i = 0; i < aiHowMany; ++i)
		items[i].Release();
	MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= aiHowMany;
}
}   // namespace ns_BSTArray_NiPointer_TESWaterObject_BSTArrayHeapAllocator_RemoveFast

// @f4 0x1407e5eb0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_NiPointer_TESWaterReflections_BSTArrayHeapAllocator_RemoveFast {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A BSTArray of counted pointers.
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void BSTArray_NiPointer_TESWaterReflections_BSTArrayHeapAllocator_RemoveFast(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray::BSTArray_NiPointer_TESWaterReflections_BSTArrayHeapAllocator_RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
	uint32_t tail = size - aiIndex - aiHowMany;
	uint32_t moveCount = tail < aiHowMany ? tail : aiHowMany;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + aiIndex;
	for (uint32_t i = 0; i < aiHowMany; ++i)
		items[i].Release();
	MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= aiHowMany;
}
}   // namespace ns_BSTArray_NiPointer_TESWaterReflections_BSTArrayHeapAllocator_RemoveFast

// @f4 0x1407e5f70  bscore/BSTArray.inl:451
namespace ns_BSTArray_NiPointer_BSMultiBoundAABB_BSTArrayHeapAllocator_SetAllocSize {
struct NiPointerBSMultiBoundAABB;  // NiPointer<BSMultiBoundAABB>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>
struct NiPointerBSMultiBoundAABBArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void NiPointerBSMultiBoundAABBArray::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 8  /* sizeof(NiPointer<BSMultiBoundAABB>) */);
}
}   // namespace ns_BSTArray_NiPointer_BSMultiBoundAABB_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1407e6020  gamebryo/corelibs/nimain/nitmapbase.inl:53
namespace ns_NiTMapBase_SetAt_Actor {
class WadingWaterData;

template <int N, int M>
class BSUntypedPointerHandle {
public:
    unsigned int m_uiHandle;
    BSUntypedPointerHandle() : m_uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : m_uiHandle(other.m_uiHandle) {}
};


template <class T>
class NiTPointerAllocator {
public:
};


template <class TheAllocator, class TKey, class TVAL>
class NiTMapBase {
public:
    struct AntiBloatAllocator : public TheAllocator {
        unsigned int m_uiCount;
    };

    virtual ~NiTMapBase();
    virtual unsigned int KeyToHashIndex(TKey key) const;
    virtual bool IsKeysEqual(TKey key1, TKey key2) const;
    virtual void SetValue(NiTMapItem<TKey, TVAL>* pkItem, TKey key, TVAL val);
    virtual void ClearValue(NiTMapItem<TKey, TVAL>* pkItem);
    virtual NiTMapItem<TKey, TVAL>* NewItem();
    virtual void DeleteItem(NiTMapItem<TKey, TVAL>* pkItem);

    void SetAt(TKey key, TVAL val);

    unsigned int m_uiHashSize;
    NiTMapItem<TKey, TVAL>** m_ppkHashTable;
    AntiBloatAllocator m_kAllocator;
};

// src: PC_PDB_2019 0x1407e6020
template <class TheAllocator, class TKey, class TVAL>
void NiTMapBase<TheAllocator, TKey, TVAL>::SetAt(TKey key, TVAL val)
{
    unsigned int uiIndex = KeyToHashIndex(key);
    NiTMapItem<TKey, TVAL>* pkItem = m_ppkHashTable[uiIndex];
    while (pkItem != 0)
    {
        if (IsKeysEqual(key, pkItem->m_key))
        {
            pkItem->m_val = val;
            return;
        }
        pkItem = pkItem->m_pkNext;
    }

    pkItem = NewItem();
    SetValue(pkItem, key, val);
    pkItem->m_pkNext = m_ppkHashTable[uiIndex];
    m_ppkHashTable[uiIndex] = pkItem;
    m_kAllocator.m_uiCount++;
}

template void NiTMapBase<NiTPointerAllocator<unsigned __int64>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, WadingWaterData*>::SetAt(
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > key, WadingWaterData* val);
}   // namespace ns_NiTMapBase_SetAt_Actor

// @f4 0x1407e61a0  gamebryo/corelibs/nimain/nitmapbase.inl:189
namespace ns_NiTMapBase_SetValue_Actor {
// The map this vtable slot belongs to: NiTMapBase<NiTPointerAllocator<unsigned __int64>,
// BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, WadingWaterData *>, named for the class key its
// own vtable carries. The map built on this one, NiTPointerMap with the same key and value, reaches this
// slot through the same entry, so the code is the base's.
// src: RTTI (??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@V?$BSPointerHandle@VActor@@V?$BSUntypedPointerHandle@$0BF@$04@@@@PEAVWadingWaterData@@@@6B@)
// The table's other entries hash a key, say whether two keys are the same, and pass entries to and back
// from an allocator: filling an entry in is the work left here, and it is why the map itself is not read.
// The member keeps its placeholder name - RTTI gives the class, and nothing in the executable names the slot.

struct WadingWaterData;                       // the map's value; never looked inside here

// One actor handle, the key entries are found under.
// src: RTTI (BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >)
struct ActorHandle {
    uint32_t id;
};

// An entry of the map, as far as filling one in goes: the key it stands for and the data behind it.
struct WadingWaterMapEntry {
    void* field_00;                           // +0x00: not written here
    ActorHandle key;                          // +0x08
    WadingWaterData* data;                    // +0x10: cleared again when the entry goes back to the allocator
};

struct NiTMapBaseWadingWaterData {
    void NiTMapBase_SetValue_Actor(WadingWaterMapEntry* entry, const ActorHandle& key, WadingWaterData* data);
};

// Fills an entry with a key and the data found under it. The map is not consulted.
void NiTMapBaseWadingWaterData::NiTMapBase_SetValue_Actor(WadingWaterMapEntry* pkItem, const ActorHandle& key, WadingWaterData* val)
{
    // Written through a reference to the entry's own key, which takes the key first and only then points
    // the entry at its data; a plain member write here is free to move behind the write below.
    ActorHandle& slot = pkItem->key;
    slot = key;
    pkItem->data = val;
}
}   // namespace ns_NiTMapBase_SetValue_Actor

// @f4 0x1407e61b0  bscore/BSSpinLock.h:63
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// BSSpinLock::try_lock: takes the lock without waiting; the owning thread may take it again.  src: CommonLibF4 (BSLock.h)
bool BSSpinLock_TryLock(BSSpinLock* lock)
{
    const uint32_t id = GetCurrentThreadId();
    if (lock->owningThread == id) {
        _InterlockedIncrement((long*)&lock->lockCount);
        return true;
    }
    const bool locked = _InterlockedCompareExchange((long*)&lock->lockCount, 1, 0) == 0;
    if (locked) {
        lock->owningThread = id;
        _mm_mfence();
    }
    return locked;
}

// @f4 0x142a685e0  shared/water/TESWater.cpp:162
namespace ns_init_TESWaterReflections_ExplosionsList {
extern unsigned char TESWaterReflections_ExplosionsList[];
extern unsigned char TESWaterReflections_ExplosionsList_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_TESWaterReflections_ExplosionsList();

void init_TESWaterReflections_ExplosionsList()
{
    BSTArrayHeapAllocator_ctor(TESWaterReflections_ExplosionsList);
    BSTArrayBase_ctor(TESWaterReflections_ExplosionsList_iSize);
    atexit_atonexit(atexit_TESWaterReflections_ExplosionsList);
}
}   // namespace ns_init_TESWaterReflections_ExplosionsList

// @f4 0x142a686f0  shared/water/TESWater.cpp:134
namespace ns_init_TESWaterSystem_bAutoWaterSilhouetteReflections {
struct RegistryEntry;
struct Registry
{
    virtual void Reset() = 0;
    virtual void Register(RegistryEntry* entry) = 0;
};

extern Registry* SettingT_INISettingCollection_pCollection;
extern RegistryEntry TESWaterSystem_bAutoWaterSilhouetteReflections;
extern __declspec(thread) int32_t etMemContextS;

void SettingT_INISettingCollection_InitCollection();
int atexit_atonexit(void (*callback)());
void atexit_TESWaterSystem_bAutoWaterSilhouetteReflections();

int init_TESWaterSystem_bAutoWaterSilhouetteReflections()
{
    int32_t* context = &etMemContextS;
    const int32_t previousContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Register(&TESWaterSystem_bAutoWaterSilhouetteReflections);
    *context = previousContext;
    return atexit_atonexit(atexit_TESWaterSystem_bAutoWaterSilhouetteReflections);
}
}   // namespace ns_init_TESWaterSystem_bAutoWaterSilhouetteReflections

// @f4 0x142a68750  shared/water/TESWater.cpp:135
namespace ns_init_TESWaterSystem_bForceHighDetailReflections {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_bForceHighDetailReflections;   // INISetting "bForceHighDetailReflections:Water"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TESWaterSystem_bForceHighDetailReflections();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bForceHighDetailReflections:Water": registers it with the INISettingCollection.
// src: STRING "bForceHighDetailReflections:Water" (the key of the setting at TESWaterSystem_bForceHighDetailReflections)
void InitINISetting_bForceHighDetailReflections_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TESWaterSystem_bForceHighDetailReflections);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESWaterSystem_bForceHighDetailReflections);
}
}   // namespace ns_init_TESWaterSystem_bForceHighDetailReflections

// @f4 0x142a687b0  shared/water/TESWater.cpp:136
namespace ns_init_TESWaterSystem_bForceLowDetailReflections {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_bForceLowDetailReflections;   // INISetting "bForceLowDetailReflections:Water"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TESWaterSystem_bForceLowDetailReflections();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bForceLowDetailReflections:Water": registers it with the INISettingCollection.
// src: STRING "bForceLowDetailReflections:Water" (the key of the setting at TESWaterSystem_bForceLowDetailReflections)
void InitINISetting_bForceLowDetailReflections_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TESWaterSystem_bForceLowDetailReflections);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESWaterSystem_bForceLowDetailReflections);
}
}   // namespace ns_init_TESWaterSystem_bForceLowDetailReflections

// @f4 0x142a68810  shared/water/TESWater.cpp:133
namespace ns_init_TESWaterSystem_bReflectExplosions {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_bReflectExplosions;   // INISetting "bReflectExplosions:Water"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TESWaterSystem_bReflectExplosions();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bReflectExplosions:Water": registers it with the INISettingCollection.
// src: STRING "bReflectExplosions:Water" (the key of the setting at TESWaterSystem_bReflectExplosions)
void InitINISetting_bReflectExplosions_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TESWaterSystem_bReflectExplosions);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESWaterSystem_bReflectExplosions);
}
}   // namespace ns_init_TESWaterSystem_bReflectExplosions

// @f4 0x142a68870  shared/water/TESWater.cpp:138
namespace ns_init_TESWaterSystem_bReflectLODLand {
// Static initializer of an INI setting: registers the setting with the INISettingCollection singleton while the
// thread's memory context is set to 99, then queues the setting's destructor with atexit.

// The thread's memory-context id.
extern __declspec(thread) int etMemContextS;

class Setting;

// Collection of INI settings.  src: RTTI
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void AddSetting(Setting* setting);
};

void SettingT_INISettingCollection_InitCollection();
extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern Setting TESWaterSystem_bReflectLODLand;

int atexit_atonexit(void (*func)());
void atexit_TESWaterSystem_bReflectLODLand();

void init_TESWaterSystem_bReflectLODLand()
{
    int savedContext = etMemContextS;
    etMemContextS = 99;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->AddSetting(&TESWaterSystem_bReflectLODLand);
    etMemContextS = savedContext;
    atexit_atonexit(atexit_TESWaterSystem_bReflectLODLand);
}
}   // namespace ns_init_TESWaterSystem_bReflectLODLand

// @f4 0x142a688d0  shared/water/TESWater.cpp:139
namespace ns_init_TESWaterSystem_bReflectLODObjects {
struct Registry;
struct Registration;
typedef void (*RegisterEntry)(Registry*, Registration*);

struct RegistryDispatch
{
    void* destructor;
    RegisterEntry registerEntry;
};

struct Registry
{
    const RegistryDispatch* dispatchTable;
};

extern __declspec(thread) int32_t etMemContextS;
extern Registry* SettingT_INISettingCollection_pCollection;
extern Registration TESWaterSystem_bReflectLODObjects;

void SettingT_INISettingCollection_InitCollection();
void atexit_TESWaterSystem_bReflectLODObjects();
int atexit_atonexit(void (*cleanup)());

void init_TESWaterSystem_bReflectLODObjects()
{
    int32_t* context = &etMemContextS;
    int32_t previous = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    Registry* registry = SettingT_INISettingCollection_pCollection;
    registry->dispatchTable->registerEntry(registry, &TESWaterSystem_bReflectLODObjects);
    *context = previous;
    atexit_atonexit(atexit_TESWaterSystem_bReflectLODObjects);
}
}   // namespace ns_init_TESWaterSystem_bReflectLODObjects

// @f4 0x142a68930  shared/water/TESWater.cpp:140
namespace ns_init_TESWaterSystem_bReflectLODTrees {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_bReflectLODTrees;   // INISetting "bReflectLODTrees:Water"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TESWaterSystem_bReflectLODTrees();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bReflectLODTrees:Water": registers it with the INISettingCollection.
// src: STRING "bReflectLODTrees:Water" (the key of the setting at TESWaterSystem_bReflectLODTrees)
void InitINISetting_bReflectLODTrees_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TESWaterSystem_bReflectLODTrees);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESWaterSystem_bReflectLODTrees);
}
}   // namespace ns_init_TESWaterSystem_bReflectLODTrees

// @f4 0x142a68990  shared/water/TESWater.cpp:141
namespace ns_init_TESWaterSystem_bReflectSky {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_bReflectSky;   // INISetting "bReflectSky:Water"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TESWaterSystem_bReflectSky();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bReflectSky:Water": registers it with the INISettingCollection.
// src: STRING "bReflectSky:Water" (the key of the setting at TESWaterSystem_bReflectSky)
void InitINISetting_bReflectSky_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TESWaterSystem_bReflectSky);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESWaterSystem_bReflectSky);
}
}   // namespace ns_init_TESWaterSystem_bReflectSky

// @f4 0x142a689f0  shared/water/TESWater.cpp:157
namespace ns_init_TESWaterSystem_bUseBulletWaterDisplacements {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_bUseBulletWaterDisplacements;   // INISetting "bUseBulletWaterDisplacements:Water"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TESWaterSystem_bUseBulletWaterDisplacements();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseBulletWaterDisplacements:Water": registers it with the INISettingCollection.
// src: STRING "bUseBulletWaterDisplacements:Water" (the key of the setting at TESWaterSystem_bUseBulletWaterDisplacements)
void InitINISetting_bUseBulletWaterDisplacements_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TESWaterSystem_bUseBulletWaterDisplacements);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESWaterSystem_bUseBulletWaterDisplacements);
}
}   // namespace ns_init_TESWaterSystem_bUseBulletWaterDisplacements

// @f4 0x142a68a50  shared/water/TESWater.cpp:130
namespace ns_init_TESWaterSystem_bUseCubeMapReflections {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_bUseCubeMapReflections;   // INISetting "bUseCubeMapReflections:Water"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TESWaterSystem_bUseCubeMapReflections();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseCubeMapReflections:Water": registers it with the INISettingCollection.
// src: STRING "bUseCubeMapReflections:Water" (the key of the setting at TESWaterSystem_bUseCubeMapReflections)
void InitINISetting_bUseCubeMapReflections_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TESWaterSystem_bUseCubeMapReflections);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESWaterSystem_bUseCubeMapReflections);
}
}   // namespace ns_init_TESWaterSystem_bUseCubeMapReflections

// @f4 0x142a68ab0  shared/water/TESWater.cpp:123
namespace ns_init_TESWaterSystem_bUsePerWorldSpaceWaterNoise {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_bUsePerWorldSpaceWaterNoise;   // INISetting "bUsePerWorldSpaceWaterNoise:Water"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TESWaterSystem_bUsePerWorldSpaceWaterNoise();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUsePerWorldSpaceWaterNoise:Water": registers it with the INISettingCollection.
// src: STRING "bUsePerWorldSpaceWaterNoise:Water" (the key of the setting at TESWaterSystem_bUsePerWorldSpaceWaterNoise)
void InitINISetting_bUsePerWorldSpaceWaterNoise_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TESWaterSystem_bUsePerWorldSpaceWaterNoise);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESWaterSystem_bUsePerWorldSpaceWaterNoise);
}
}   // namespace ns_init_TESWaterSystem_bUsePerWorldSpaceWaterNoise

// @f4 0x142a68b10  shared/water/TESWater.cpp:118
namespace ns_init_TESWaterSystem_bUseWater {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_bUseWater;   // INISetting "bUseWater:Water"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TESWaterSystem_bUseWater();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseWater:Water": registers it with the INISettingCollection.
// src: STRING "bUseWater:Water" (the key of the setting at TESWaterSystem_bUseWater)
void InitINISetting_bUseWater_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TESWaterSystem_bUseWater);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESWaterSystem_bUseWater);
}
}   // namespace ns_init_TESWaterSystem_bUseWater

// @f4 0x142a68b70  shared/water/TESWater.cpp:122
namespace ns_init_TESWaterSystem_bUseWaterDepth {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;   // the INIPrefSettingCollection singleton
extern Setting TESWaterSystem_bUseWaterDepth;   // INIPrefSetting "bUseWaterDepth:Water"
void SettingT_INIPrefSettingCollection_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void atexit_TESWaterSystem_bUseWaterDepth();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "bUseWaterDepth:Water": registers it with the INIPrefSettingCollection.
// src: STRING "bUseWaterDepth:Water" (the key of the setting at TESWaterSystem_bUseWaterDepth)
void InitINIPrefSetting_bUseWaterDepth_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Add(&TESWaterSystem_bUseWaterDepth);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESWaterSystem_bUseWaterDepth);
}
}   // namespace ns_init_TESWaterSystem_bUseWaterDepth

// @f4 0x142a68bd0  shared/water/TESWater.cpp:156
namespace ns_init_TESWaterSystem_bUseWaterDisplacements {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;   // the INIPrefSettingCollection singleton
extern Setting TESWaterSystem_bUseWaterDisplacements;   // INIPrefSetting "bUseWaterDisplacements:Water"
void SettingT_INIPrefSettingCollection_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void atexit_TESWaterSystem_bUseWaterDisplacements();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "bUseWaterDisplacements:Water": registers it with the INIPrefSettingCollection.
// src: STRING "bUseWaterDisplacements:Water" (the key of the setting at TESWaterSystem_bUseWaterDisplacements)
void InitINIPrefSetting_bUseWaterDisplacements_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Add(&TESWaterSystem_bUseWaterDisplacements);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESWaterSystem_bUseWaterDisplacements);
}
}   // namespace ns_init_TESWaterSystem_bUseWaterDisplacements

// @f4 0x142a68c30  shared/water/TESWater.cpp:121
namespace ns_init_TESWaterSystem_bUseWaterHDR {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_bUseWaterHDR;   // INISetting "bUseWaterHDR"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TESWaterSystem_bUseWaterHDR();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseWaterHDR": registers it with the INISettingCollection.
// src: STRING "bUseWaterHDR" (the key of the setting at TESWaterSystem_bUseWaterHDR)
void InitINISetting_bUseWaterHDR()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TESWaterSystem_bUseWaterHDR);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESWaterSystem_bUseWaterHDR);
}
}   // namespace ns_init_TESWaterSystem_bUseWaterHDR

// @f4 0x142a68c90  shared/water/TESWater.cpp:120
namespace ns_init_TESWaterSystem_bUseWaterHiRes {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_bUseWaterHiRes;   // INISetting "bUseWaterHiRes:Water"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TESWaterSystem_bUseWaterHiRes();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseWaterHiRes:Water": registers it with the INISettingCollection.
// src: STRING "bUseWaterHiRes:Water" (the key of the setting at TESWaterSystem_bUseWaterHiRes)
void InitINISetting_bUseWaterHiRes_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TESWaterSystem_bUseWaterHiRes);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESWaterSystem_bUseWaterHiRes);
}
}   // namespace ns_init_TESWaterSystem_bUseWaterHiRes

// @f4 0x142a68cf0  shared/water/TESWater.cpp:158
namespace ns_init_TESWaterSystem_bUseWaterLOD {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_bUseWaterLOD;   // INISetting "bUseWaterLOD:Water"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TESWaterSystem_bUseWaterLOD();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseWaterLOD:Water": registers it with the INISettingCollection.
// src: STRING "bUseWaterLOD:Water" (the key of the setting at TESWaterSystem_bUseWaterLOD)
void InitINISetting_bUseWaterLOD_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TESWaterSystem_bUseWaterLOD);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESWaterSystem_bUseWaterLOD);
}
}   // namespace ns_init_TESWaterSystem_bUseWaterLOD

// @f4 0x142a68d50  shared/water/TESWater.cpp:129
namespace ns_init_TESWaterSystem_bUseWaterReflectionBlur {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_bUseWaterReflectionBlur;   // INISetting "bUseWaterReflectionBlur:Water"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TESWaterSystem_bUseWaterReflectionBlur();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseWaterReflectionBlur:Water": registers it with the INISettingCollection.
// src: STRING "bUseWaterReflectionBlur:Water" (the key of the setting at TESWaterSystem_bUseWaterReflectionBlur)
void InitINISetting_bUseWaterReflectionBlur_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TESWaterSystem_bUseWaterReflectionBlur);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESWaterSystem_bUseWaterReflectionBlur);
}
}   // namespace ns_init_TESWaterSystem_bUseWaterReflectionBlur

// @f4 0x142a68db0  shared/water/TESWater.cpp:128
namespace ns_init_TESWaterSystem_bUseWaterReflections {
struct IniSetting;

struct IniSettings
{
    virtual void Destroy();
    virtual void Add(IniSetting* setting);
};

extern __declspec(thread) int32_t etMemContextS;
extern IniSettings* SettingT_INIPrefSettingCollection_pCollection;
extern IniSetting TESWaterSystem_bUseWaterReflections;

void SettingT_INIPrefSettingCollection_InitCollection();
void atexit_TESWaterSystem_bUseWaterReflections();
int atexit_atonexit(void (*cleanup)());

int init_TESWaterSystem_bUseWaterReflections()
{
    int32_t* context = &etMemContextS;
    int32_t previous = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Add(&TESWaterSystem_bUseWaterReflections);
    *context = previous;

    return atexit_atonexit(atexit_TESWaterSystem_bUseWaterReflections);
}
}   // namespace ns_init_TESWaterSystem_bUseWaterReflections

// @f4 0x142a68e10  shared/water/TESWater.cpp:132
namespace ns_init_TESWaterSystem_bUseWaterRefractions {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;   // the INIPrefSettingCollection singleton
extern Setting TESWaterSystem_bUseWaterRefractions;   // INIPrefSetting "bUseWaterRefractions:Water"
void SettingT_INIPrefSettingCollection_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void atexit_TESWaterSystem_bUseWaterRefractions();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "bUseWaterRefractions:Water": registers it with the INIPrefSettingCollection.
// src: STRING "bUseWaterRefractions:Water" (the key of the setting at TESWaterSystem_bUseWaterRefractions)
void InitINIPrefSetting_bUseWaterRefractions_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Add(&TESWaterSystem_bUseWaterRefractions);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESWaterSystem_bUseWaterRefractions);
}
}   // namespace ns_init_TESWaterSystem_bUseWaterRefractions

// @f4 0x142a68e70  shared/water/TESWater.cpp:119
namespace ns_init_TESWaterSystem_bUseWaterShader {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_bUseWaterShader;   // INISetting "bUseWaterShader:Water"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TESWaterSystem_bUseWaterShader();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseWaterShader:Water": registers it with the INISettingCollection.
// src: STRING "bUseWaterShader:Water" (the key of the setting at TESWaterSystem_bUseWaterShader)
void InitINISetting_bUseWaterShader_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TESWaterSystem_bUseWaterShader);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESWaterSystem_bUseWaterShader);
}
}   // namespace ns_init_TESWaterSystem_bUseWaterShader

// @f4 0x142a69250  shared/water/TESWater.cpp:160
namespace ns_init_TESWaterSystem_iAnimFPS {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_iAnimFPS;   // INISetting "uSurfaceFPS:Water"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TESWaterSystem_iAnimFPS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uSurfaceFPS:Water": registers it with the INISettingCollection.
// src: STRING "uSurfaceFPS:Water" (the key of the setting at TESWaterSystem_iAnimFPS)
void InitINISetting_uSurfaceFPS_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TESWaterSystem_iAnimFPS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESWaterSystem_iAnimFPS);
}
}   // namespace ns_init_TESWaterSystem_iAnimFPS

// @f4 0x142a692b0  shared/water/TESWater.cpp:131
namespace ns_init_TESWaterSystem_iWaterBlurAmount {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_iWaterBlurAmount;   // INISetting "iWaterBlurAmount:Water"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TESWaterSystem_iWaterBlurAmount();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iWaterBlurAmount:Water": registers it with the INISettingCollection.
// src: STRING "iWaterBlurAmount:Water" (the key of the setting at TESWaterSystem_iWaterBlurAmount)
void InitINISetting_iWaterBlurAmount_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TESWaterSystem_iWaterBlurAmount);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESWaterSystem_iWaterBlurAmount);
}
}   // namespace ns_init_TESWaterSystem_iWaterBlurAmount

// @f4 0x142a69310  shared/water/TESWater.cpp:147
namespace ns_init_TESWaterSystem_uMaxExteriorWaterReflections {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_uMaxExteriorWaterReflections;   // INISetting "uMaxExteriorWaterReflections:Water"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TESWaterSystem_uMaxExteriorWaterReflections();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uMaxExteriorWaterReflections:Water": registers it with the INISettingCollection.
// src: STRING "uMaxExteriorWaterReflections:Water" (the key of the setting at TESWaterSystem_uMaxExteriorWaterReflections)
void InitINISetting_uMaxExteriorWaterReflections_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TESWaterSystem_uMaxExteriorWaterReflections);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESWaterSystem_uMaxExteriorWaterReflections);
}
}   // namespace ns_init_TESWaterSystem_uMaxExteriorWaterReflections

// @f4 0x142a69370  shared/water/TESWater.cpp:148
namespace ns_init_TESWaterSystem_uMaxInteriorWaterReflections {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterSystem_uMaxInteriorWaterReflections;   // INISetting "uMaxInteriorWaterReflections:Water"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TESWaterSystem_uMaxInteriorWaterReflections();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uMaxInteriorWaterReflections:Water": registers it with the INISettingCollection.
// src: STRING "uMaxInteriorWaterReflections:Water" (the key of the setting at TESWaterSystem_uMaxInteriorWaterReflections)
void InitINISetting_uMaxInteriorWaterReflections_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TESWaterSystem_uMaxInteriorWaterReflections);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESWaterSystem_uMaxInteriorWaterReflections);
}
}   // namespace ns_init_TESWaterSystem_uMaxInteriorWaterReflections

// @f4 0x142a693d0  shared/water/TESWater.cpp:166
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float TESWaterDisplacement_vLastValidPosition;
extern float TESWaterDisplacement_vLastValidPosition_y;
extern float TESWaterDisplacement_vLastValidPosition_z;

void init_TESWaterDisplacement_vLastValidPosition()
{
    TESWaterDisplacement_vLastValidPosition = NiPoint3_ZERO;
    TESWaterDisplacement_vLastValidPosition_y = NiPoint3_ZERO_y;
    TESWaterDisplacement_vLastValidPosition_z = NiPoint3_ZERO_z;
}

// @f4 0x142a69410  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESWater {
extern float DEG_1_TESWater;
extern float DEG_15_TESWater;

// Derives one global setting from another at startup.
void init_DEG_15_TESWater()
{
    DEG_15_TESWater = DEG_1_TESWater * 15.0f;
}
}   // namespace ns_init_DEG_15_TESWater

// @f4 0x142a69430  bscore/bscoremath.h:44
extern float DEG_TO_RAD_TESWater;
extern float DEG_1_TESWater;

void init_DEG_1_TESWater()
{
    DEG_1_TESWater = DEG_TO_RAD_TESWater;
}

// @f4 0x142a69450  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESWater[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESWater()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESWater, 0);
}

// @f4 0x142a69460  gamebryo/corelibs/nianimation/nianimation.h:134
extern uint8_t NiAnimationSDMObject;
void* NiAnimationSDM_ctor(void*);

void* init_NiAnimationSDMObject(void) {
    return NiAnimationSDM_ctor(&NiAnimationSDMObject);
}

// @f4 0x142a69470  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESWater {
extern float fHk2BSScaleSC_TESWater;
extern float fBS2HkScaleSC_TESWater;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_TESWater()
{
    fBS2HkScaleSC_TESWater = 1.0f / fHk2BSScaleSC_TESWater;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESWater

// @f4 0x142a69490  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESWater {
extern float DEG_15_TESWater;
extern float fMaxAngleToConsiderForwardC_TESWater;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESWater()
{
    fMaxAngleToConsiderForwardC_TESWater = DEG_15_TESWater;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESWater

// @f4 0x142a69520  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESWater {
extern float DEG_1_TESWater;
extern float fSmallAngleS_TESWater;

void init_Movement_Constants_fSmallAngleS_TESWater()
{
    fSmallAngleS_TESWater = DEG_1_TESWater;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESWater

// @f4 0x142a69540  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESWater {
extern float DEG_1_TESWater;
extern float fSmallAngleSpeedS_TESWater;

void init_Movement_Constants_fSmallAngleSpeedS_TESWater()
{
    fSmallAngleSpeedS_TESWater = DEG_1_TESWater;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESWater

// @f4 0x142a695c0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESWater {
extern float fBS2HkScaleSC_TESWater;
extern float vBS2HkScaleSC_TESWater;
extern float vBS2HkScaleSC_m128_f32_1_TESWater;
extern float vBS2HkScaleSC_m128_f32_2_TESWater;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_TESWater()
{
    vBS2HkScaleSC_TESWater = fBS2HkScaleSC_TESWater;
    vBS2HkScaleSC_m128_f32_1_TESWater = fBS2HkScaleSC_TESWater;
    vBS2HkScaleSC_m128_f32_2_TESWater = fBS2HkScaleSC_TESWater;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESWater

// @f4 0x142a695f0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESWater {
extern float fHk2BSScaleSC_TESWater;
extern float vHk2BSScaleSC_TESWater;
extern float vHk2BSScaleSC_m128_f32_1_TESWater;
extern float vHk2BSScaleSC_m128_f32_2_TESWater;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_TESWater()
{
    vHk2BSScaleSC_TESWater = fHk2BSScaleSC_TESWater;
    vHk2BSScaleSC_m128_f32_1_TESWater = fHk2BSScaleSC_TESWater;
    vHk2BSScaleSC_m128_f32_2_TESWater = fHk2BSScaleSC_TESWater;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESWater

// @f4 0x142bbf6f0
namespace ns_atexit_TESWaterReflections_ExplosionsList {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray TESWaterReflections_ExplosionsList;
void BSTArray_DestructItems_BGSProcedureStayAway(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_TESWaterReflections_ExplosionsList()
{
    if (TESWaterReflections_ExplosionsList.heap.data) {
        BSTArray_DestructItems_BGSProcedureStayAway(&TESWaterReflections_ExplosionsList, 0, TESWaterReflections_ExplosionsList.base.size);
        TESWaterReflections_ExplosionsList.heap.Deallocate();
        TESWaterReflections_ExplosionsList.base.size = 0;
    }
    BSTArrayBase_dtor(&TESWaterReflections_ExplosionsList.base);
    BSTArrayHeapAllocator_dtor(&TESWaterReflections_ExplosionsList.heap);
}
}   // namespace ns_atexit_TESWaterReflections_ExplosionsList

// @f4 0x142bbf750
// Object whose reference count is kept in the low ten bits of a flags word.
struct CountedObject
{
    virtual ~CountedObject();
    virtual void DeleteThis();

    long refCountAndFlags;  // 0x08

    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&refCountAndFlags, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

// One slot of the global table.
struct TableSlot
{
    CountedObject* object;
    uint64_t data;

    ~TableSlot()
    {
        if (object)
            object->DecRef();
    }
};

extern TableSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// Releases the global table's slots at exit, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESWater()
{
    int i = 0x1fffff;
    TableSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --slot;
        slot->~TableSlot();
    }
}

// @f4 0x142bbf800
namespace ns_atexit_TESWaterSystem_bAutoWaterSilhouetteReflections {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bAutoWaterSilhouetteReflections:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bAutoWaterSilhouetteReflections;

// Exit-time destructor of the INI setting "bAutoWaterSilhouetteReflections:Water".  src: STRING "bAutoWaterSilhouetteReflections:Water" (the setting's key)
void DestroyINISetting_bAutoWaterSilhouetteReflections_Water()
{
    TESWaterSystem_bAutoWaterSilhouetteReflections.~SettingT();
}
}   // namespace ns_atexit_TESWaterSystem_bAutoWaterSilhouetteReflections

// @f4 0x142bbf840
namespace ns_atexit_TESWaterSystem_bForceHighDetailReflections {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bForceHighDetailReflections:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bForceHighDetailReflections;

// Exit-time destructor of the INI setting "bForceHighDetailReflections:Water".  src: STRING "bForceHighDetailReflections:Water" (the setting's key)
void DestroyINISetting_bForceHighDetailReflections_Water()
{
    TESWaterSystem_bForceHighDetailReflections.~SettingT();
}
}   // namespace ns_atexit_TESWaterSystem_bForceHighDetailReflections

// @f4 0x142bbf880
namespace ns_atexit_TESWaterSystem_bForceLowDetailReflections {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bForceLowDetailReflections:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bForceLowDetailReflections;

// Exit-time destructor of the INI setting "bForceLowDetailReflections:Water".  src: STRING "bForceLowDetailReflections:Water" (the setting's key)
void DestroyINISetting_bForceLowDetailReflections_Water()
{
    TESWaterSystem_bForceLowDetailReflections.~SettingT();
}
}   // namespace ns_atexit_TESWaterSystem_bForceLowDetailReflections

// @f4 0x142bbf8c0
namespace ns_atexit_TESWaterSystem_bReflectExplosions {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bReflectExplosions:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bReflectExplosions;

// Exit-time destructor of the INI setting "bReflectExplosions:Water".  src: STRING "bReflectExplosions:Water" (the setting's key)
void DestroyINISetting_bReflectExplosions_Water()
{
    TESWaterSystem_bReflectExplosions.~SettingT();
}
}   // namespace ns_atexit_TESWaterSystem_bReflectExplosions

// @f4 0x142bbf900
namespace ns_atexit_TESWaterSystem_bReflectLODLand {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bReflectLODLand:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bReflectLODLand;

// Exit-time destructor of the INI setting "bReflectLODLand:Water".  src: STRING "bReflectLODLand:Water" (the setting's key)
void DestroyINISetting_bReflectLODLand_Water()
{
    TESWaterSystem_bReflectLODLand.~SettingT();
}
}   // namespace ns_atexit_TESWaterSystem_bReflectLODLand

// @f4 0x142bbf940
namespace ns_atexit_TESWaterSystem_bReflectLODObjects {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bReflectLODObjects:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bReflectLODObjects;

// Exit-time destructor of the INI setting "bReflectLODObjects:Water".  src: STRING "bReflectLODObjects:Water" (the setting's key)
void DestroyINISetting_bReflectLODObjects_Water()
{
    TESWaterSystem_bReflectLODObjects.~SettingT();
}
}   // namespace ns_atexit_TESWaterSystem_bReflectLODObjects

// @f4 0x142bbf980
namespace ns_atexit_TESWaterSystem_bReflectLODTrees {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bReflectLODTrees:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bReflectLODTrees;

// Exit-time destructor of the INI setting "bReflectLODTrees:Water".  src: STRING "bReflectLODTrees:Water" (the setting's key)
void DestroyINISetting_bReflectLODTrees_Water()
{
    TESWaterSystem_bReflectLODTrees.~SettingT();
}
}   // namespace ns_atexit_TESWaterSystem_bReflectLODTrees

// @f4 0x142bbf9c0
namespace ns_atexit_TESWaterSystem_bReflectSky {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bReflectSky:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bReflectSky;

// Exit-time destructor of the INI setting "bReflectSky:Water".  src: STRING "bReflectSky:Water" (the setting's key)
void DestroyINISetting_bReflectSky_Water()
{
    TESWaterSystem_bReflectSky.~SettingT();
}
}   // namespace ns_atexit_TESWaterSystem_bReflectSky

// @f4 0x142bbfa00
namespace ns_atexit_TESWaterSystem_bUseBulletWaterDisplacements {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseBulletWaterDisplacements:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bUseBulletWaterDisplacements;

// Exit-time destructor of the INI setting "bUseBulletWaterDisplacements:Water".  src: STRING "bUseBulletWaterDisplacements:Water" (the setting's key)
void DestroyINISetting_bUseBulletWaterDisplacements_Water()
{
    TESWaterSystem_bUseBulletWaterDisplacements.~SettingT();
}
}   // namespace ns_atexit_TESWaterSystem_bUseBulletWaterDisplacements

// @f4 0x142bbfa40
namespace ns_atexit_TESWaterSystem_bUseCubeMapReflections {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseCubeMapReflections:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bUseCubeMapReflections;

// Exit-time destructor of the INI setting "bUseCubeMapReflections:Water".  src: STRING "bUseCubeMapReflections:Water" (the setting's key)
void DestroyINISetting_bUseCubeMapReflections_Water()
{
    TESWaterSystem_bUseCubeMapReflections.~SettingT();
}
}   // namespace ns_atexit_TESWaterSystem_bUseCubeMapReflections

// @f4 0x142bbfa80
namespace ns_atexit_TESWaterSystem_bUsePerWorldSpaceWaterNoise {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUsePerWorldSpaceWaterNoise:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bUsePerWorldSpaceWaterNoise;

// Exit-time destructor of the INI setting "bUsePerWorldSpaceWaterNoise:Water".  src: STRING "bUsePerWorldSpaceWaterNoise:Water" (the setting's key)
void DestroyINISetting_bUsePerWorldSpaceWaterNoise_Water()
{
    TESWaterSystem_bUsePerWorldSpaceWaterNoise.~SettingT();
}
}   // namespace ns_atexit_TESWaterSystem_bUsePerWorldSpaceWaterNoise

// @f4 0x142bbfac0
namespace ns_atexit_TESWaterSystem_bUseWater {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseWater:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bUseWater;

// Exit-time destructor of the INI setting "bUseWater:Water".  src: STRING "bUseWater:Water" (the setting's key)
void DestroyINISetting_bUseWater_Water()
{
    TESWaterSystem_bUseWater.~SettingT();
}
}   // namespace ns_atexit_TESWaterSystem_bUseWater

// @f4 0x142bbfb00
namespace ns_atexit_TESWaterSystem_bUseWaterDepth {
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INIPrefSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INIPrefSettingCollection_pCollection;

// src: STRING "bUseWaterDepth:Water" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESWaterSystem_bUseWaterDepth;

void SettingDestructor_bUseWaterDepth_Water()
{
    TESWaterSystem_bUseWaterDepth = &SettingT_INIPrefSettingCollection_vftable;

    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Remove(&TESWaterSystem_bUseWaterDepth);

    Setting_dtor(&TESWaterSystem_bUseWaterDepth);
}
}   // namespace ns_atexit_TESWaterSystem_bUseWaterDepth

// @f4 0x142bbfb40
namespace ns_atexit_TESWaterSystem_bUseWaterDisplacements {
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INIPrefSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INIPrefSettingCollection_pCollection;

// src: STRING "bUseWaterDisplacements:Water" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESWaterSystem_bUseWaterDisplacements;

void SettingDestructor_bUseWaterDisplacements_Water()
{
    TESWaterSystem_bUseWaterDisplacements = &SettingT_INIPrefSettingCollection_vftable;

    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Remove(&TESWaterSystem_bUseWaterDisplacements);

    Setting_dtor(&TESWaterSystem_bUseWaterDisplacements);
}
}   // namespace ns_atexit_TESWaterSystem_bUseWaterDisplacements

// @f4 0x142bbfb80
namespace ns_atexit_TESWaterSystem_bUseWaterHDR {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseWaterHDR".
extern SettingT<INISettingCollection> TESWaterSystem_bUseWaterHDR;

// Exit-time destructor of the INI setting "bUseWaterHDR".  src: STRING "bUseWaterHDR" (the setting's key)
void DestroyINISetting_bUseWaterHDR()
{
    TESWaterSystem_bUseWaterHDR.~SettingT();
}
}   // namespace ns_atexit_TESWaterSystem_bUseWaterHDR

// @f4 0x142bbfbc0
namespace ns_atexit_TESWaterSystem_bUseWaterHiRes {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseWaterHiRes:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bUseWaterHiRes;

// Exit-time destructor of the INI setting "bUseWaterHiRes:Water".  src: STRING "bUseWaterHiRes:Water" (the setting's key)
void DestroyINISetting_bUseWaterHiRes_Water()
{
    TESWaterSystem_bUseWaterHiRes.~SettingT();
}
}   // namespace ns_atexit_TESWaterSystem_bUseWaterHiRes

// @f4 0x142bbfc00
namespace ns_atexit_TESWaterSystem_bUseWaterLOD {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseWaterLOD:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bUseWaterLOD;

// Exit-time destructor of the INI setting "bUseWaterLOD:Water".  src: STRING "bUseWaterLOD:Water" (the setting's key)
void DestroyINISetting_bUseWaterLOD_Water()
{
    TESWaterSystem_bUseWaterLOD.~SettingT();
}
}   // namespace ns_atexit_TESWaterSystem_bUseWaterLOD

// @f4 0x142bbfc40
namespace ns_atexit_TESWaterSystem_bUseWaterReflectionBlur {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseWaterReflectionBlur:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bUseWaterReflectionBlur;

// Exit-time destructor of the INI setting "bUseWaterReflectionBlur:Water".  src: STRING "bUseWaterReflectionBlur:Water" (the setting's key)
void DestroyINISetting_bUseWaterReflectionBlur_Water()
{
    TESWaterSystem_bUseWaterReflectionBlur.~SettingT();
}
}   // namespace ns_atexit_TESWaterSystem_bUseWaterReflectionBlur

// @f4 0x142bbfc80
namespace ns_atexit_TESWaterSystem_bUseWaterReflections {
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INIPrefSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INIPrefSettingCollection_pCollection;

// src: STRING "bUseWaterReflections:Water" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESWaterSystem_bUseWaterReflections;

void SettingDestructor_bUseWaterReflections_Water()
{
    TESWaterSystem_bUseWaterReflections = &SettingT_INIPrefSettingCollection_vftable;

    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Remove(&TESWaterSystem_bUseWaterReflections);

    Setting_dtor(&TESWaterSystem_bUseWaterReflections);
}
}   // namespace ns_atexit_TESWaterSystem_bUseWaterReflections

// @f4 0x142bbfcc0
namespace ns_atexit_TESWaterSystem_bUseWaterRefractions {
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INIPrefSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INIPrefSettingCollection_pCollection;

// src: STRING "bUseWaterRefractions:Water" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESWaterSystem_bUseWaterRefractions;

void SettingDestructor_bUseWaterRefractions_Water()
{
    TESWaterSystem_bUseWaterRefractions = &SettingT_INIPrefSettingCollection_vftable;

    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Remove(&TESWaterSystem_bUseWaterRefractions);

    Setting_dtor(&TESWaterSystem_bUseWaterRefractions);
}
}   // namespace ns_atexit_TESWaterSystem_bUseWaterRefractions

// @f4 0x142bbfd00
namespace ns_atexit_TESWaterSystem_bUseWaterShader {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseWaterShader:Water".
extern SettingT<INISettingCollection> TESWaterSystem_bUseWaterShader;

// Exit-time destructor of the INI setting "bUseWaterShader:Water".  src: STRING "bUseWaterShader:Water" (the setting's key)
void DestroyINISetting_bUseWaterShader_Water()
{
    TESWaterSystem_bUseWaterShader.~SettingT();
}
}   // namespace ns_atexit_TESWaterSystem_bUseWaterShader

// @f4 0x142bbfd40
namespace ns_atexit_TESWaterSystem_fCubeMapRefreshRate {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fCubeMapRefreshRate:Water".
extern SettingT<INISettingCollection> TESWaterSystem_fCubeMapRefreshRate;

// Exit-time destructor of the INI setting "fCubeMapRefreshRate:Water".  src: STRING "fCubeMapRefreshRate:Water" (the setting's key)
void DestroyINISetting_fCubeMapRefreshRate_Water()
{
    TESWaterSystem_fCubeMapRefreshRate.~SettingT();
}
}   // namespace ns_atexit_TESWaterSystem_fCubeMapRefreshRate

// @f4 0x142bbfd80
namespace ns_atexit_TESWaterSystem_fExteriorWaterReflectionThreshold {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fExteriorWaterReflectionThreshold:Water".
extern SettingT<INISettingCollection> TESWaterSystem_fExteriorWaterReflectionThreshold;

// Exit-time destructor of the INI setting "fExteriorWaterReflectionThreshold:Water".  src: STRING "fExteriorWaterReflectionThreshold:Water" (the setting's key)
void DestroyINISetting_fExteriorWaterReflectionThreshold_Water()
{
    TESWaterSystem_fExteriorWaterReflectionThreshold.~SettingT();
}
}   // namespace ns_atexit_TESWaterSystem_fExteriorWaterReflectionThreshold

// @f4 0x142bbfdc0
namespace ns_atexit_TESWaterSystem_fInteriorWaterReflectionThreshold {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fInteriorWaterReflectionThreshold:Water".
extern SettingT<INISettingCollection> TESWaterSystem_fInteriorWaterReflectionThreshold;

// Exit-time destructor of the INI setting "fInteriorWaterReflectionThreshold:Water".  src: STRING "fInteriorWaterReflectionThreshold:Water" (the setting's key)
void DestroyINISetting_fInteriorWaterReflectionThreshold_Water()
{
    TESWaterSystem_fInteriorWaterReflectionThreshold.~SettingT();
}
}   // namespace ns_atexit_TESWaterSystem_fInteriorWaterReflectionThreshold

// @f4 0x142bbfe00
namespace ns_atexit_TESWaterSystem_fSurfaceTileSize {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fSurfaceTileSize:Water".
extern SettingT<INISettingCollection> TESWaterSystem_fSurfaceTileSize;

// Exit-time destructor of the INI setting "fSurfaceTileSize:Water".  src: STRING "fSurfaceTileSize:Water" (the setting's key)
void DestroyINISetting_fSurfaceTileSize_Water()
{
    TESWaterSystem_fSurfaceTileSize.~SettingT();
}
}   // namespace ns_atexit_TESWaterSystem_fSurfaceTileSize

// @f4 0x142bbfe40
namespace ns_atexit_TESWaterSystem_fTileTextureDivisor {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fTileTextureDivisor:Water".
extern SettingT<INISettingCollection> TESWaterSystem_fTileTextureDivisor;

// Exit-time destructor of the INI setting "fTileTextureDivisor:Water".  src: STRING "fTileTextureDivisor:Water" (the setting's key)
void DestroyINISetting_fTileTextureDivisor_Water()
{
    TESWaterSystem_fTileTextureDivisor.~SettingT();
}
}   // namespace ns_atexit_TESWaterSystem_fTileTextureDivisor

// @f4 0x142bbfe80
namespace ns_atexit_TESWaterSystem_fWadingWaterQuadSize {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWadingWaterQuadSize:Water".
extern SettingT<INISettingCollection> TESWaterSystem_fWadingWaterQuadSize;

// Exit-time destructor of the INI setting "fWadingWaterQuadSize:Water".  src: STRING "fWadingWaterQuadSize:Water" (the setting's key)
void DestroyINISetting_fWadingWaterQuadSize_Water()
{
    TESWaterSystem_fWadingWaterQuadSize.~SettingT();
}
}   // namespace ns_atexit_TESWaterSystem_fWadingWaterQuadSize

// @f4 0x142bbfec0
namespace ns_atexit_TESWaterSystem_fWadingWaterTextureRes {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWadingWaterTextureRes:Water".
extern SettingT<INISettingCollection> TESWaterSystem_fWadingWaterTextureRes;

// Exit-time destructor of the INI setting "fWadingWaterTextureRes:Water".  src: STRING "fWadingWaterTextureRes:Water" (the setting's key)
void DestroyINISetting_fWadingWaterTextureRes_Water()
{
    TESWaterSystem_fWadingWaterTextureRes.~SettingT();
}
}   // namespace ns_atexit_TESWaterSystem_fWadingWaterTextureRes

// @f4 0x142bbff00
namespace ns_atexit_TESWaterSystem_fWaterGroupHeightRange {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWaterGroupHeightRange:Water".
extern SettingT<INISettingCollection> TESWaterSystem_fWaterGroupHeightRange;

// Exit-time destructor of the INI setting "fWaterGroupHeightRange:Water".  src: STRING "fWaterGroupHeightRange:Water" (the setting's key)
void DestroyINISetting_fWaterGroupHeightRange_Water()
{
    TESWaterSystem_fWaterGroupHeightRange.~SettingT();
}
}   // namespace ns_atexit_TESWaterSystem_fWaterGroupHeightRange

// @f4 0x142bbff40
namespace ns_atexit_TESWaterSystem_iAnimFPS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uSurfaceFPS:Water".
extern SettingT<INISettingCollection> TESWaterSystem_iAnimFPS;

// Exit-time destructor of the INI setting "uSurfaceFPS:Water".  src: STRING "uSurfaceFPS:Water" (the setting's key)
void DestroyINISetting_uSurfaceFPS_Water()
{
    TESWaterSystem_iAnimFPS.~SettingT();
}
}   // namespace ns_atexit_TESWaterSystem_iAnimFPS

// @f4 0x142bbff80
namespace ns_atexit_TESWaterSystem_iWaterBlurAmount {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "iWaterBlurAmount:Water".
extern SettingT<INISettingCollection> TESWaterSystem_iWaterBlurAmount;

// Exit-time destructor of the INI setting "iWaterBlurAmount:Water".  src: STRING "iWaterBlurAmount:Water" (the setting's key)
void DestroyINISetting_iWaterBlurAmount_Water()
{
    TESWaterSystem_iWaterBlurAmount.~SettingT();
}
}   // namespace ns_atexit_TESWaterSystem_iWaterBlurAmount

// @f4 0x142bbffc0
namespace ns_atexit_TESWaterSystem_uMaxExteriorWaterReflections {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uMaxExteriorWaterReflections:Water".
extern SettingT<INISettingCollection> TESWaterSystem_uMaxExteriorWaterReflections;

// Exit-time destructor of the INI setting "uMaxExteriorWaterReflections:Water".  src: STRING "uMaxExteriorWaterReflections:Water" (the setting's key)
void DestroyINISetting_uMaxExteriorWaterReflections_Water()
{
    TESWaterSystem_uMaxExteriorWaterReflections.~SettingT();
}
}   // namespace ns_atexit_TESWaterSystem_uMaxExteriorWaterReflections

// @f4 0x142bc0000
namespace ns_atexit_TESWaterSystem_uMaxInteriorWaterReflections {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uMaxInteriorWaterReflections:Water".
extern SettingT<INISettingCollection> TESWaterSystem_uMaxInteriorWaterReflections;

// Exit-time destructor of the INI setting "uMaxInteriorWaterReflections:Water".  src: STRING "uMaxInteriorWaterReflections:Water" (the setting's key)
void DestroyINISetting_uMaxInteriorWaterReflections_Water()
{
    TESWaterSystem_uMaxInteriorWaterReflections.~SettingT();
}
}   // namespace ns_atexit_TESWaterSystem_uMaxInteriorWaterReflections
