// Functions of shared/misc/LocalMap in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include "shared/ArenaPage.h"
#include "shared/CountedList.h"
#include "shared/ManagedObject.h"
#include "shared/NodeQueue.h"
#include "shared/ObjectArena.h"
#include "shared/Point3.h"
#include "shared/PointerEntry.h"
#include "shared/PolymorphicObject.h"
#include "shared/QueueNode.h"
#include "shared/SortedRange.h"
#include "shared/Vector3.h"
#include "NiObjectNET.h"
#include "shared/BSTPointDefaultOps.h"
#include "shared/BSTPoint2.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/InputEvent.h"
#include "types/NiCamera.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiNode.h"
#include "types/NiTimeController.h"
#include "shared/TESCameraState.h"
#include "types/NiUpdateData.h"
#include "NiAVObject.h"
#include "types/TESObjectCELL.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/ShadowSceneNode.h"
#include "types/BSFadeNode.h"
#include "enums/BSContainer.h"

// @f4 0x1401dc720  bsmain/BSModelDB.h:365
namespace ns_LocalMap_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* LocalMap_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}
}   // namespace ns_LocalMap_lambda_3763db3e_ctor

// @f4 0x1401dc740  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool LocalMap_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::LocalMap_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1401dc780  bsmain/BSQueuedResourceCollection.h:216
namespace ns_LocalMap_lambda_3917b636_ctor {
struct FormHandle {
    uint32_t id;

    FormHandle* LocalMap_lambda_3917b636_ctor(const FormHandle& source);
};

FormHandle* FormHandle::LocalMap_lambda_3917b636_ctor(const FormHandle& _AeNewPriority)
{
    id = _AeNewPriority.id;
    return this;
}
}   // namespace ns_LocalMap_lambda_3917b636_ctor

// @f4 0x1401dc790  bsmain/BSQueuedResourceCollection.h:216
namespace ns_LocalMap_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool LocalMap_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_LocalMap_lambda_3917b636_operator_call

// @f4 0x1401dc7e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LocalMap_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool LocalMap_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_LocalMap_lambda_4b841932_operator_call

// @f4 0x1401dcb10  shared/misc/LocalMap.cpp:273
namespace ns_LocalMapCamera_Reset {
// LocalMapCamera_Reset: calls virtual function 9 of the object held at +0x28.
// src: reasoned (name unknown)
class TESCameraState {
public:
    virtual void Unk00();
    virtual void ShouldHandleEvent();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Begin();  // 48
};

struct LocalMapCamera {
    uint64_t unk00;  // 00
    uint64_t RotationInput;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t spCameraRoot;  // 20
    TESCameraState* inner;  // 28

    void LocalMapCamera_Reset();
};

void LocalMapCamera::LocalMapCamera_Reset()
{
    inner->Begin();
}
}   // namespace ns_LocalMapCamera_Reset

// @f4 0x1401dcb30  shared/misc/LocalMap.cpp:237
namespace ns_LocalMapCamera_SetInitialPosition {
// Height offset added to the stored z coordinate.
extern float fMapLocalHeight_G_uValue_str;

struct DefaultState
{
    char pad00[0x28];
    float x;
    float y;
    float z;
};

struct LocalMapCamera
{
    char pad00[0x50];
    DefaultState* spDefaultState;
    void SetInitialPosition(const Point3* source);
};

// Copies a position onto the holder's point, lifting z by the stored offset.
void LocalMapCamera::SetInitialPosition(const Point3* arInitialPos)
{
    DefaultState* point = spDefaultState;
    __m128 x = _mm_load_ss(&arInitialPos->x);
    float z = fMapLocalHeight_G_uValue_str + arInitialPos->z;
    float y = arInitialPos->y;
    _mm_store_ss(&point->x, x);
    point->z = z;
    point->y = y;
}
}   // namespace ns_LocalMapCamera_SetInitialPosition

// @f4 0x1401dcb60  shared/misc/LocalMap.cpp:246
namespace ns_LocalMapCamera_FocusOnPosition {
struct DefaultState
{
    uint8_t unknown000[0x28];
    Vector3 position;
    Vector3 delta;
};

struct LocalMapCamera
{
    uint8_t unknown000[0x50];
    DefaultState* spDefaultState;
    void FocusOnPosition(const Vector3* source);
};

void LocalMapCamera::FocusOnPosition(const Vector3* arFocusPos)
{
    DefaultState* offset010 = spDefaultState;
    float dz = arFocusPos->z - offset010->position.z;
    float dx = arFocusPos->x - offset010->position.x;
    float dy = arFocusPos->y - offset010->position.y;
    offset010->delta.z = dz;
    offset010->delta.x = dx;
    offset010->delta.y = dy;
}
}   // namespace ns_LocalMapCamera_FocusOnPosition

// @f4 0x1401dcba0  shared/misc/LocalMap.cpp:252
namespace ns_LocalMapCamera_SetZRotation {
extern const __m128 DirectX_g_XMIdentityR2;
extern const __m128 DirectX_g_XMNegateX;


template <class T>
class NiPointer
{
public:
    T* m_pObject;
};


template <class T, class Ops>
class BSTPoint3
{
public:
    T x;
    T y;
    T z;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class TESCamera
{
public:
    virtual ~TESCamera();

    BSTPoint2<float, BSTPointDefaultOps<float> > RotationInput;
    BSTPoint3<float, BSTPointDefaultOps<float> > TranslationInput;
    float fZoomInput;
    NiPointer<NiNode> spCameraRoot;
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> spCurrentState;
    bool bEnabled;
};

class LocalMapCamera : public TESCamera
{
public:
    void SetZRotation(float afRot);

    class DefaultState;
    NiPoint3 MaxExtent;
    NiPoint3 MinExtent;
    BSTSmartPointer<DefaultState, BSTSmartPointerIntrusiveRefCount> spDefaultState;
    NiPointer<NiCamera> spCamera;
    float fZRotation;
};


namespace DirectX
{
    void XMScalarSinCos(float* pSin, float* pCos, float Value);
}

static inline void MakeZRotationMatrix(NiMatrix3& arOut, float afAngle)
{
    float fSin;
    float fCos;
    DirectX::XMScalarSinCos(&fSin, &fCos, -afAngle);
    __m128 vSin = _mm_set_ss(fSin);
    __m128 vCos = _mm_set_ss(fCos);
    vCos = _mm_unpacklo_ps(vCos, vSin);
    _mm_store_ps(arOut.m_pEntry[0].m_pt, vCos);
    vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1));
    vCos = _mm_mul_ps(vCos, DirectX_g_XMNegateX);
    _mm_store_ps(arOut.m_pEntry[1].m_pt, vCos);
    _mm_store_ps(arOut.m_pEntry[2].m_pt, DirectX_g_XMIdentityR2);
}

// src: PC_PDB_2019 0x1401dcba0
void LocalMapCamera::SetZRotation(float afRot)
{
    fZRotation = afRot;

    // Q14: camRotation and updateData share stack slot [rbp-0x50] in the original binary.
    union
    {
        NiMatrix3 camRotation;
        NiUpdateData updateData;
    };

    __m128 zero = _mm_setzero_ps();
    _mm_store_ps(camRotation.m_pEntry[0].m_pt, zero);
    _mm_store_ps(camRotation.m_pEntry[1].m_pt, zero);
    _mm_store_ps(camRotation.m_pEntry[2].m_pt, zero);
    camRotation.m_pEntry[0].v.x = 0.0f;
    camRotation.m_pEntry[1].v.x = 0.0f;
    camRotation.m_pEntry[2].v.x = 1.0f;
    camRotation.m_pEntry[0].v.y = 0.0f;
    camRotation.m_pEntry[1].v.y = 1.0f;
    camRotation.m_pEntry[2].v.y = 0.0f;
    camRotation.m_pEntry[0].v.z = -1.0f;
    camRotation.m_pEntry[1].v.z = 0.0f;
    camRotation.m_pEntry[2].v.z = 0.0f;

    NiMatrix3 zRot;
    MakeZRotationMatrix(zRot, afRot);
    __m128 rot0 = _mm_load_ps(zRot.m_pEntry[0].m_pt);
    __m128 rot1 = _mm_load_ps(zRot.m_pEntry[1].m_pt);
    __m128 rot2 = _mm_load_ps(zRot.m_pEntry[2].m_pt);

    // Q14: match the inlined NiMatrix3::operator* SIMD schedule and NiMatrix3::operator= lane stores.
    __m128 col0 = _mm_load_ps(camRotation.m_pEntry[0].m_pt);
    __m128 col1 = _mm_load_ps(camRotation.m_pEntry[1].m_pt);
    NiPoint4 col0X;
    _mm_store_ps(col0X.m_pt, _mm_mul_ps(_mm_shuffle_ps(col0, col0, 0x00), rot0));
    __m128 out0 = _mm_add_ps(
        _mm_add_ps(_mm_load_ps(col0X.m_pt), _mm_mul_ps(_mm_shuffle_ps(col0, col0, 0x55), rot1)),
        _mm_mul_ps(_mm_shuffle_ps(col0, col0, 0xaa), rot2));
    __m128 out1 = _mm_add_ps(
        _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(col1, col1, 0x00), rot0), _mm_mul_ps(_mm_shuffle_ps(col1, col1, 0x55), rot1)),
        _mm_mul_ps(_mm_shuffle_ps(col1, col1, 0xaa), rot2));
    __m128 col2 = _mm_load_ps(camRotation.m_pEntry[2].m_pt);
    __m128 out2 = _mm_add_ps(
        _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(col2, col2, 0x00), rot0), _mm_mul_ps(_mm_shuffle_ps(col2, col2, 0x55), rot1)),
        _mm_mul_ps(_mm_shuffle_ps(col2, col2, 0xaa), rot2));

    NiMatrix3& localRotate = spCameraRoot.m_pObject->m_kLocal.m_Rotate;
    _mm_store_ss(&localRotate.m_pEntry[0].v.x, out0);
    _mm_store_ss(&localRotate.m_pEntry[1].v.x, out1);
    _mm_store_ss(&localRotate.m_pEntry[0].v.y, _mm_shuffle_ps(out0, out0, 0x55));
    _mm_store_ss(&localRotate.m_pEntry[0].v.z, _mm_shuffle_ps(out0, out0, 0xaa));
    _mm_store_ss(&localRotate.m_pEntry[0].v.w, _mm_shuffle_ps(out0, out0, 0xff));
    _mm_store_ss(&localRotate.m_pEntry[1].v.y, _mm_shuffle_ps(out1, out1, 0x55));
    _mm_store_ss(&localRotate.m_pEntry[1].v.z, _mm_shuffle_ps(out1, out1, 0xaa));
    _mm_store_ss(&localRotate.m_pEntry[1].v.w, _mm_shuffle_ps(out1, out1, 0xff));
    _mm_store_ss(&localRotate.m_pEntry[2].v.x, out2);
    _mm_store_ss(&localRotate.m_pEntry[2].v.y, _mm_shuffle_ps(out2, out2, 0x55));
    _mm_store_ss(&localRotate.m_pEntry[2].v.z, _mm_shuffle_ps(out2, out2, 0xaa));
    _mm_store_ss(&localRotate.m_pEntry[2].v.w, _mm_shuffle_ps(out2, out2, 0xff));

    updateData.fTime = 0.0f;
    updateData.pCamera = 0;
    updateData.Flags = 0;
    updateData.RenderObjects = 0;
    updateData.FadeNodeDepth = 0;
    spCameraRoot.m_pObject->Update(updateData);
}
}   // namespace ns_LocalMapCamera_SetZRotation

// @f4 0x1401dcd60  shared/misc/LocalMap.cpp:279
namespace ns_LocalMapCamera_SetExtents {
extern float fMapLocalHeight_G_uValue_str;

uint32_t LocalMapCamera_SetExtents(uint64_t self, uint64_t arMaxExtent, uint64_t arMinExtent)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arMaxExtent);
    *reinterpret_cast<uint32_t*>(self + 0x38) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arMaxExtent + 0x4);
    *reinterpret_cast<uint32_t*>(self + 0x3c) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arMaxExtent + 0x8);
    *reinterpret_cast<uint32_t*>(self + 0x40) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arMinExtent);
    *reinterpret_cast<uint32_t*>(self + 0x44) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arMinExtent + 0x4);
    *reinterpret_cast<uint32_t*>(self + 0x48) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arMinExtent + 0x8);
    *reinterpret_cast<uint32_t*>(self + 0x4c) = value11;
    const float value13 = fMapLocalHeight_G_uValue_str;
    const float value14 = *reinterpret_cast<const float*>(self + 0x40);
    *reinterpret_cast<float*>(self + 0x40) = (value13 + value14);
    return value11;
}
}   // namespace ns_LocalMapCamera_SetExtents

// @f4 0x1401dcda0  shared/misc/LocalMap.cpp:287
namespace ns_LocalMapCamera_SetMinFrustum {
struct LocalMapCamera;
struct DefaultState;

struct LocalMapCamera
{
	char pad00[0x50];
	DefaultState* spDefaultState;
    void SetMinFrustum(float afArg1, float afArg2);
};

struct DefaultState
{
	char pad00[0x44];
	float fMinFrustumHalfWidth;
	float fMinFrustumHalfHeight;
};

void LocalMapCamera::SetMinFrustum(float afWidth, float afHeight)
{
	DefaultState* p502 = spDefaultState;
	spDefaultState->fMinFrustumHalfWidth = afWidth * 0.5f;
	p502->fMinFrustumHalfHeight = afHeight * 0.5f;
}
}   // namespace ns_LocalMapCamera_SetMinFrustum

// @f4 0x1401dcdd0  shared/misc/LocalMap.cpp:294
namespace ns_LocalMapCamera_SetZoom {
// LocalMapCamera_SetZoom: sets the float at +0x40 of the object held at +0x50.
// src: reasoned (name unknown)
struct DefaultState {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t rCamera;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    float    value;  // 40
};

struct LocalMapCamera {
    uint64_t unk00;  // 00
    uint64_t RotationInput;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t spCameraRoot;  // 20
    uint64_t spCurrentState;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    DefaultState* spDefaultState;  // 50

    void LocalMapCamera_SetZoom(float a_value);
};

void LocalMapCamera::LocalMapCamera_SetZoom(float afZoom)
{
    spDefaultState->value = afZoom;
}
}   // namespace ns_LocalMapCamera_SetZoom

// @f4 0x1401ddc10  shared/misc/LocalMap.cpp:813
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_LocalMapRenderer_SetupFogOfWar {
#define NIPOINT3COPY_SPECIAL_MEMBERS

struct NiNode;
struct TES;
struct TESObjectCELL;
struct GridCellArray;

struct NiNode
{
    void** vtbl;             // +0x0
    long refCount;           // +0x8
    uint8_t pad0c[0x24];
    NiTransform m_kLocal;    // +0x30
    uint8_t pad70[0x4c];
    float m_fBoundRadius;    // +0xbc
    uint8_t padc0[0x48];
    uint64_t m_uiFlags;      // +0x108
};

struct TESObjectCELL
{
    uint8_t pad0[0x44];
    uint8_t flags;           // +0x44
};

struct GridCellArray
{
    uint8_t pad0[0x10];
    uint32_t count;          // +0x10
};

struct TES
{
    uint8_t pad0[0x18];
    GridCellArray* grid;     // +0x18
    uint8_t pad20[0x38];
    TESObjectCELL* currentCell; // +0x58
};

struct BuildOverlayFunctor
{
    NiNode* pparent;                // +0x0
    unsigned short ussampleDensity; // +0x8
    NiPoint3 minExtent;             // +0xc
    NiPoint3 maxExtent;             // +0x18
};


struct LocalMapRenderer
{
    uint8_t pad0[0x1d8];
    NiPoint3 CameraMaxExtent;    // +0x1d8
    NiPoint3 CameraMinExtent;    // +0x1e4
    uint8_t pad1f0[0xb8];
    NiNode* spFogOfWarOverlay;   // +0x2a8
    void SetupFogOfWar();
};

extern void* tes_2;
void* TES_GetSkyCell(void*);
void** GridCellArray_Get(void*, uint32_t, uint32_t);
__declspec(noalias) int BuildOverlayFunctor_operator_call(BuildOverlayFunctor*, TESObjectCELL*);
NiNode* NiNode_ctor(void*, int);
void* NiAVObject_Update(void*, void*);

void LocalMapRenderer::SetupFogOfWar()
{
    if (spFogOfWarOverlay != 0)
        return;

    void* mem = MemoryManager::Instance().Allocate(0x140, 0x10, true);
    NiNode* node = mem != 0 ? NiNode_ctor(mem, 0) : 0;
    NiNode* old = spFogOfWarOverlay;
    if (old != node)
    {
        if (node != 0)
            _InterlockedIncrement(&node->refCount);
        spFogOfWarOverlay = node;
        if (old != 0)
        {
            unsigned int count = (unsigned int)_InterlockedDecrement(&old->refCount);
            if (count == 0)
                ((void (*)(NiNode*))old->vtbl[1])(old);
        }
    }

    NiNode* overlay = spFogOfWarOverlay;
    overlay->m_uiFlags |= 0x800;
    overlay->m_fBoundRadius = 1.0f;

    TES* tes = (TES*)tes_2;
    TESObjectCELL* cell = tes->currentCell;
    bool hasCell = cell != 0;
    BuildOverlayFunctor builder;
    builder.pparent = spFogOfWarOverlay;
    builder.ussampleDensity = hasCell ? 0x20 : 0x10;
    if (hasCell)
    {
        builder.minExtent = CameraMinExtent;
        builder.maxExtent = CameraMaxExtent;
    }
    if (cell != 0)
    {
        BuildOverlayFunctor_operator_call(&builder, cell);
    }
    else
    {
        GridCellArray* grid = tes->grid;
        int keep = 1;
        for (uint32_t y = 0; y < grid->count; ++y)
        {
            if (keep != 1)
                break;
            for (uint32_t x = 0; x < grid->count; ++x)
            {
                if (keep != 1)
                    break;
                TESObjectCELL* gridCell = *(TESObjectCELL**)GridCellArray_Get(grid, y, x);
                if (gridCell != 0 && gridCell->flags == 8)
                    keep = BuildOverlayFunctor_operator_call(&builder, gridCell);
            }
        }
        if (keep == 1)
        {
            TESObjectCELL* sky = (TESObjectCELL*)TES_GetSkyCell(tes);
            if (sky != 0 && sky->flags == 8)
                BuildOverlayFunctor_operator_call(&builder, sky);
        }
    }

    NiPoint3 translate = spFogOfWarOverlay->m_kLocal.m_Translate;
    translate.z = (CameraMinExtent.z + CameraMaxExtent.z) * 0.5f;
    spFogOfWarOverlay->m_kLocal.m_Translate = translate;

    NiUpdateData upd = { 0.0f, 0, 0, 0, 0 };
    NiAVObject_Update(spFogOfWarOverlay, &upd);
}
}   // namespace ns_LocalMapRenderer_SetupFogOfWar
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x1401ddeb0  shared/misc/LocalMap.cpp:76
namespace ns_NearestCellSort {

// The reference point holder.  src: reasoned
struct PointHolder
{
    char pad000[0x8b8];
    NiPoint3 m_point;   // 0x8b8
};
extern "C" PointHolder* pPlayer_2;

// src: reasoned 0x1401ddeb0
int NearestCellSort(TESObjectCELL* apCell1, TESObjectCELL* apCell2)
{
    PointHolder* holder = pPlayer_2;
    float d1 = apCell1->GetDistanceFromPoint(holder->m_point);
    float d2 = apCell2->GetDistanceFromPoint(holder->m_point);
    return (d2 > d1) ? 1 : -1;
}
}   // namespace ns_NearestCellSort

// @f4 0x1401de6c0  shared/misc/LocalMap.cpp:127
namespace ns_LocalMapCamera_DefaultState_Begin {
extern "C" {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
}

// LocalMapCamera's default local-map view state.  src: RTTI (virtual function slot 9)
class LocalMapCamera {
public:
    void DefaultState();

private:
    uint64_t unk00; // 0x00
    uint64_t unk08; // 0x08
    uint64_t unk10; // 0x10
    uint64_t unk18; // 0x18
    uint64_t spCameraRoot_m_pObject; // 0x20
    uint64_t spCurrentState_pPtr; // 0x28
    uint32_t unk30; // 0x30
    float zoom;     // 0x34
    float yaw;      // 0x38
    float pitch;    // 0x3c
    float blend;    // 0x40
};

void LocalMapCamera::DefaultState() {
    zoom = NiPoint3_ZERO;
    yaw = NiPoint3_ZERO_y;
    pitch = NiPoint3_ZERO_z;
    float& blendRef = blend;
    blendRef = 0.5f;
}
}   // namespace ns_LocalMapCamera_DefaultState_Begin

// @f4 0x1401de700  shared/misc/LocalMap.cpp:375
namespace ns_RenderLocalMapScene {
// src: PC_PDB_2019 0x1401de700
class NiCamera;

namespace BSGraphics
{
    enum SetRenderTargetMode
    {
        SRTM_CLEAR = 0,
        SRTM_RESTORE = 5
    };

    class RenderTargetManager
    {
    public:
        void SetCurrentDepthStencilTarget(int aDepthStencilTarget, SetRenderTargetMode aMode, int aSlice, bool abReadOnly);
        void SetCurrentRenderTarget(int aIndex, int aRenderTarget, SetRenderTargetMode aMode);
        void SetCurrentViewportForceToRenderTargetDimensions();
    };

    class Renderer
    {
    public:
        void Flush();
        void SetClearColor(float afRed, float afGreen, float afBlue, float afAlpha);
        void ClearColor();
        void DoZPrePass(NiCamera* apFirstPersonCamera, NiCamera* apWorldCamera, float afFPNear, float afFPFar,
                        float afNear, float afFar);
    };

    class State
    {
    public:
        void SetCameraData(const NiCamera* apCamera, bool abUseJitter, float afNear, float afFar);
    };

    // Per-context render state shadow; a dirty bit is raised when a mode changes.
    struct RendererShadowState
    {
        uint32_t uiStateUpdateFlags; // 0x00
        char pad04[0xbc];
        uint32_t uiDepthStencilStencilMode; // 0xc0
        char padc4[0xc];
        uint32_t uiDepthStencilDepthMode; // 0xd0
    };

    struct Context
    {
        char pad0000[0x1b70];
        RendererShadowState kShadowState; // 0x1b70
    };
}

extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSGraphics::State BSGraphics_gState;
extern bool BSShaderManager_St_bDeferredRGBEmit;
extern float BSShaderManager_kBackgroundColor;
extern float BSShaderManager_kBackgroundColor_g;
extern float BSShaderManager_kBackgroundColor_b;
extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;

namespace BSGraphics
{
    inline RendererShadowState* GetRendererShadowState()
    {
        Context* pContext = BSGraphics_pCurContext;
        return pContext ? &pContext->kShadowState : &BSGraphics_pDefaultContext->kShadowState;
    }

    inline void SetDepthStencilDepthMode(uint32_t aMode)
    {
        RendererShadowState* pState = GetRendererShadowState();
        if (pState->uiDepthStencilDepthMode != aMode)
        {
            pState->uiStateUpdateFlags |= 0x10;
            pState->uiDepthStencilDepthMode = aMode;
        }
    }

    inline void SetDepthStencilStencilMode(uint32_t aMode)
    {
        RendererShadowState* pState = GetRendererShadowState();
        if (pState->uiDepthStencilStencilMode != aMode)
        {
            pState->uiStateUpdateFlags |= 8;
            pState->uiDepthStencilStencilMode = aMode;
        }
    }
}

class BSShaderAccumulator
{
public:
    void RenderOpaqueDecals();
    void RenderBlendedDecals();
    void ClearEffectPasses();
    void RenderBatches(int aGroup, bool abAlpha, int aSubGroup);
    void ClearActivePasses(bool abDrawDecals);
};

void RenderLocalMapScene(NiCamera* apCamera, BSShaderAccumulator* apAccumulator, int aAlbedoSpecRenderTarget,
                         int aNormalRenderTarget, int aDepthStencil)
{
    BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(aDepthStencil, BSGraphics::SRTM_RESTORE, 0, false);
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, aAlbedoSpecRenderTarget, BSGraphics::SRTM_CLEAR);
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, aNormalRenderTarget, BSGraphics::SRTM_CLEAR);
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(2, -1, BSGraphics::SRTM_CLEAR);
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(3, -1, BSGraphics::SRTM_CLEAR);
    if (BSShaderManager_St_bDeferredRGBEmit)
    {
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(4, -1, BSGraphics::SRTM_CLEAR);
    }
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(5, -1, BSGraphics::SRTM_CLEAR);
    BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();
    BSGraphics_gRenderer.SetClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    BSGraphics_gRenderer.ClearColor();
    BSGraphics_gRenderer.Flush();
    BSGraphics::SetDepthStencilDepthMode(0);
    BSGraphics_gState.SetCameraData(apCamera, false, 0.0f, 1.0f);
    BSGraphics_gRenderer.DoZPrePass(0, 0, 0.0f, 1.0f, 0.0f, 1.0f);
    apAccumulator->RenderOpaqueDecals();
    apAccumulator->RenderBatches(4, false, -1);
    apAccumulator->RenderBlendedDecals();
    BSGraphics::SetDepthStencilDepthMode(1);
    BSGraphics::SetDepthStencilStencilMode(0);
    BSGraphics_gRenderer.Flush();
    BSGraphics_gRenderer.SetClearColor(BSShaderManager_kBackgroundColor, BSShaderManager_kBackgroundColor_g, BSShaderManager_kBackgroundColor_b, 1.0f);
    BSGraphics::SetDepthStencilDepthMode(1);
    apAccumulator->ClearEffectPasses();
    apAccumulator->ClearActivePasses(false);
}
}   // namespace ns_RenderLocalMapScene

// @f4 0x1401de9e0  shared/misc/LocalMap.cpp:518
namespace ns_LocalMap_lambda_74ce9d00_operator_call {
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];  // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155

uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);  // BSTArrayBase::AddUninitialized  // src: PDB 1.10.155

// BSTArray<unsigned __int64, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct LocalMapArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// A local-map cell holds a pointer to its data-component array.  // src: PDB 1.10.155
struct LocalMapCell {
    LocalMapArray* mapArray;  // +0x00
};

// The allocator callback value passed to BSTArrayBase::AddUninitialized.  // src: PDB 1.10.155
struct AllocatorFunctor {
    const void* vftable;
    void* allocator;
};

// <lambda_74ce9d00abd68d954279d61887a28760>::operator()  // src: PDB 1.10.155
uint32_t LocalMap_lambda_74ce9d00_operator_call(LocalMapCell* apCell, uint64_t a2)
{
    LocalMapArray* array = apCell->mapArray;
    uint64_t value = a2;
    const void* vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    uint32_t capacity = array->allocator.capacity;
    AllocatorFunctor functorStorage;
    BSTArrayBase::IAllocatorFunctor* functor = reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functorStorage);
    BSTArrayBase* arrayBase = &array->base;
    uint32_t itemSize = 8;
    functorStorage.vftable = vtable;
    functorStorage.allocator = array;
    uint32_t index = BSTArrayBase_AddUninitialized(arrayBase, *functor, capacity, itemSize);
    if (index != 0xFFFFFFFFu) {
        uint64_t* slot = reinterpret_cast<uint64_t*>(array->allocator.data) + index;
        if (slot != nullptr) {
            *slot = value;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_LocalMap_lambda_74ce9d00_operator_call

// @f4 0x1401deac0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_LocalMap_lambda_74f3a443_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool LocalMap_lambda_74f3a443_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_LocalMap_lambda_74f3a443_operator_call

// @f4 0x1401deb40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_LocalMap_lambda_5f642e28_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool LocalMap_lambda_5f642e28_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_LocalMap_lambda_5f642e28_operator_call

// @f4 0x1401debd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LocalMap_lambda_40adb583_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool LocalMap_lambda_40adb583_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_LocalMap_lambda_40adb583_operator_call

// @f4 0x1401debf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LocalMap_lambda_40adb583_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool LocalMap_lambda_40adb583_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_LocalMap_lambda_40adb583_helper_func_cdecl

// @f4 0x1401dec40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LocalMap_lambda_6147eef8_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool LocalMap_lambda_6147eef8_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_LocalMap_lambda_6147eef8_operator_call

// @f4 0x1401dec90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LocalMap_lambda_6147eef8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool LocalMap_lambda_6147eef8_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_LocalMap_lambda_6147eef8_helper_func_cdecl

// @f4 0x1401ded50  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_TESObjectCELL {
class TESObjectCELL;

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef TESObjectCELL* ItemPtr;
typedef int (*ItemOrder)(TESObjectCELL*, TESObjectCELL*);

// src: PC_PDB_2019 0x1401ded50
template <>
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, const ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_TESObjectCELL

// @f4 0x1401dee40  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_TESObjectCELL {
unsigned int ArrayPartitionRecursive_TESObjectCELL(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_TESObjectCELL(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int split = ArrayPartitionRecursive_TESObjectCELL(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (split != 0) {
            ArrayQuickSortRecursive_TESObjectCELL(arArray, arFunctor, aiLowIndex, split - 1);
        }
        if (split >= arArray->count - 1) {
            break;
        }
        aiLowIndex = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_TESObjectCELL

// @f4 0x1401def00  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_lambda_596895a1 {
// BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::ForEach
// src: PDB 1.10.155

struct TESObjectCELL;

struct SceneBlock {
    TESObjectCELL* cells[32];
    SceneBlock* next;
};

struct SceneArena {
    void* owner;
    SceneBlock* currentBlock;
    void* heap;
    void* scrap;
    void* ring;
    void* freeList;
    TESObjectCELL** cursor;
    unsigned int remaining;
};

struct AccumulateSceneFunctor {
    int operator()(TESObjectCELL* cell);
};

int AccumulateSceneFunctor_operator_call(AccumulateSceneFunctor* self, TESObjectCELL* cell);

inline int AccumulateSceneFunctor::operator()(TESObjectCELL* cell)
{
    return AccumulateSceneFunctor_operator_call(this, cell);
}

int BSTObjectArena_ForEach_lambda_596895a1(SceneArena* arena, AccumulateSceneFunctor* aFunctor)
{
    SceneBlock* block = arena->currentBlock;
    unsigned int remaining = arena->remaining;
    TESObjectCELL** cursor = arena->cursor;
    TESObjectCELL** end = block->cells + 32;
    int keepGoing = 1;

    while (remaining != 0) {
        --remaining;
        if (keepGoing != 1)
            break;
        keepGoing = aFunctor->operator()(*cursor);
        ++cursor;
        if (cursor >= end) {
            block = block->next;
            if (block) {
                cursor = block->cells;
                end = block->cells + 32;
            }
        }
    }
    return keepGoing;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_596895a1

// @f4 0x1401def90  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_lambda_74ce9d00 {

// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<TESObjectCELL*> on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(TESObjectCELL* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(TESObjectCELL*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<TESObjectCELL**>(data) + index) TESObjectCELL*(item);
        }
    }
};

// The lambda visited on every cell: collects the cells into an array.
struct Unknown_Lambda {
    BSContainer::ForEachResult operator()(TESObjectCELL* const& apCell) const
    {
        TESObjectCELL* pCell = apCell;
        cells->Add(pCell);
        return BSContainer::kContinue;
    }

    Unknown_Array* cells;
};


// BSTObjectArena<TESObjectCELL*, BSTObjectArenaScrapAlloc, 32>: objects kept in pages of 32.
// src: PC_PDB_2019 0x1401def90
class Unknown_Arena : public BSTObjectArenaScrapAlloc {
public:
    // src: PC_PDB_2019 (BSTObjectArena<...>::Page)
    struct Page {
        TESObjectCELL* cBuffer[32];
        Page* pNext;
    };

    // A position in the pages.
    struct Iterator {
        Iterator(Page* apPage, TESObjectCELL** apPos) : pPage(apPage), pPos(apPos), pEnd(apPage->cBuffer + 32) {}
        Iterator& operator++()
        {
            ++pPos;
            if (pPos >= pEnd) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->cBuffer;
                    pEnd = pPage->cBuffer + 32;
                }
            }
            return *this;
        }

        Page* pPage;
        TESObjectCELL** pPos;
        TESObjectCELL** pEnd;
    };

    // Visits every cell from the head on; stops when the functor does not continue.
    BSContainer::ForEachResult BSTObjectArena_ForEach_lambda_74ce9d00(const Unknown_Lambda& aFunctor) const;

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    TESObjectCELL** pCurrAddPos;
    TESObjectCELL** pCurrHeadPos;
    uint32_t Size;
};

BSContainer::ForEachResult Unknown_Arena::BSTObjectArena_ForEach_lambda_74ce9d00(const Unknown_Lambda& aFunctor) const
{
    Iterator iter(pHead, pCurrHeadPos);
    uint32_t count = Size;
    while (count) {
        --count;
        aFunctor(*iter.pPos);
        ++iter;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_74ce9d00

// @f4 0x1401df080  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_AccumulateSceneFunctor {
// GridCellArray_ForEachAttachedCell_AccumulateSceneFunctor: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to AccumulateSceneFunctor_operator_call
// with the visitor, as long as it answers 1. When a start occupant is given, the walk begins at it (the occupants
// before it are passed over). Returns the last answer, 1 when the grid is empty. The grid, its occupants and the
// visitor are private stand-ins in own words.

struct TESObjectCELL
{
    uint8_t unknown000[0x44];
    uint8_t cCellState;
};

struct GridCellArray
{
    uint8_t unknown000[0x10];
    uint32_t iDimension;
};

class Visitor;

TESObjectCELL** GridCellArray_Get(GridCellArray* grid, uint32_t column, uint32_t row);
uint32_t AccumulateSceneFunctor_operator_call(Visitor* visitor, TESObjectCELL* occupant);

uint32_t GridCellArray_ForEachAttachedCell_AccumulateSceneFunctor(GridCellArray* grid, Visitor* arFunctor, TESObjectCELL* apStartCell)
{
    uint32_t result = 1;
    for (uint32_t column = 0; column < grid->iDimension && result == 1; ++column)
    {
        for (uint32_t row = 0; row < grid->iDimension && result == 1; ++row)
        {
            TESObjectCELL* occupant = *GridCellArray_Get(grid, column, row);
            if (occupant && occupant->cCellState == 8)
            {
                if (apStartCell)
                {
                    if (apStartCell != occupant)
                        continue;
                    apStartCell = 0;
                }
                result = AccumulateSceneFunctor_operator_call(arFunctor, occupant);
            }
        }
    }
    return result;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_AccumulateSceneFunctor

// @f4 0x1401df130  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_BuildOverlayFunctor {
// GridCellArray_ForEachAttachedCell_BuildOverlayFunctor: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to BuildOverlayFunctor_operator_call
// with the visitor, as long as it answers 1. When a start occupant is given, the walk begins at it (the occupants
// before it are passed over). Returns the last answer, 1 when the grid is empty. The grid, its occupants and the
// visitor are private stand-ins in own words.

struct TESObjectCELL
{
    uint8_t unknown000[0x44];
    uint8_t cCellState;
};

struct GridCellArray
{
    uint8_t unknown000[0x10];
    uint32_t iDimension;
};

class Visitor;

TESObjectCELL** GridCellArray_Get(GridCellArray* grid, uint32_t column, uint32_t row);
uint32_t BuildOverlayFunctor_operator_call(Visitor* visitor, TESObjectCELL* occupant);

uint32_t GridCellArray_ForEachAttachedCell_BuildOverlayFunctor(GridCellArray* grid, Visitor* arFunctor, TESObjectCELL* apStartCell)
{
    uint32_t result = 1;
    for (uint32_t column = 0; column < grid->iDimension && result == 1; ++column)
    {
        for (uint32_t row = 0; row < grid->iDimension && result == 1; ++row)
        {
            TESObjectCELL* occupant = *GridCellArray_Get(grid, column, row);
            if (occupant && occupant->cCellState == 8)
            {
                if (apStartCell)
                {
                    if (apStartCell != occupant)
                        continue;
                    apStartCell = 0;
                }
                result = BuildOverlayFunctor_operator_call(arFunctor, occupant);
            }
        }
    }
    return result;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_BuildOverlayFunctor

// @f4 0x1401df1e0  shared/fileio/TES.h:522
namespace ns_TES_ForEachLoadedCell_AccumulateSceneFunctor {
// addr: 0x140cf5760

namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct AccumulateSceneFunctor
{
    char data[8];
};

class TESObjectCELL
{
public:
    char pad00[0x44];
    uint8_t cCellState;
    bool IsAttached() const { return cCellState == 8; }
};

class LocalGridCellArray;
BSContainer::ForEachResult GridCellArray_ForEachAttachedCell_AccumulateSceneFunctor(LocalGridCellArray* apGrid, const AccumulateSceneFunctor& arFunc);   // GridCellArray::ForEachAttachedCell
BSContainer::ForEachResult AccumulateSceneFunctor_operator_call(const AccumulateSceneFunctor& arFunc, TESObjectCELL* apCell);   // lambda operator()

class TES
{
public:
    BSContainer::ForEachResult TES_ForEachLoadedCell_AccumulateSceneFunctor(const AccumulateSceneFunctor& arFunc, TESObjectCELL* apStartCell) const;

    char pad00[0x18];
    LocalGridCellArray* pGridCellA;
    char pad20[0x58 - 0x20];
    TESObjectCELL* pInteriorCell;
};

extern TES* tes_2;
TESObjectCELL* TES_GetSkyCell(const TES* apTES);   // TES::GetSkyCell

// src: public PC_PDB_2019 0x140cf5760 TES::ForEachLoadedCell
BSContainer::ForEachResult TES::TES_ForEachLoadedCell_AccumulateSceneFunctor(const AccumulateSceneFunctor& arFunc, TESObjectCELL* apStartCell) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* cell = tes_2->pInteriorCell;
    if (cell)
        result = AccumulateSceneFunctor_operator_call(arFunc, cell);
    else
    {
        result = GridCellArray_ForEachAttachedCell_AccumulateSceneFunctor(pGridCellA, arFunc);
        if (result == BSContainer::kContinue)
        {
            cell = TES_GetSkyCell(this);
            if (cell && cell->IsAttached())
                result = AccumulateSceneFunctor_operator_call(arFunc, cell);
        }
    }
    return result;
}
}   // namespace ns_TES_ForEachLoadedCell_AccumulateSceneFunctor

// @f4 0x1401df270  shared/fileio/TES.h:522
namespace ns_TES_ForEachLoadedCell_BuildOverlayFunctor {
// addr: 0x140cf5760

namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct BuildOverlayFunctor
{
    char data[8];
};

class TESObjectCELL
{
public:
    char pad00[0x44];
    uint8_t cCellState;
    bool IsAttached() const { return cCellState == 8; }
};

class LocalGridCellArray;
BSContainer::ForEachResult GridCellArray_ForEachAttachedCell_BuildOverlayFunctor(LocalGridCellArray* apGrid, const BuildOverlayFunctor& arFunc);   // GridCellArray::ForEachAttachedCell
BSContainer::ForEachResult BuildOverlayFunctor_operator_call(const BuildOverlayFunctor& arFunc, TESObjectCELL* apCell);   // lambda operator()

class TES
{
public:
    BSContainer::ForEachResult TES_ForEachLoadedCell_BuildOverlayFunctor(const BuildOverlayFunctor& arFunc, TESObjectCELL* apStartCell) const;

    char pad00[0x18];
    LocalGridCellArray* pGridCellA;
    char pad20[0x58 - 0x20];
    TESObjectCELL* pInteriorCell;
};

extern TES* tes_2;
TESObjectCELL* TES_GetSkyCell(const TES* apTES);   // TES::GetSkyCell

// src: public PC_PDB_2019 0x140cf5760 TES::ForEachLoadedCell
BSContainer::ForEachResult TES::TES_ForEachLoadedCell_BuildOverlayFunctor(const BuildOverlayFunctor& arFunc, TESObjectCELL* apStartCell) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* cell = tes_2->pInteriorCell;
    if (cell)
        result = BuildOverlayFunctor_operator_call(arFunc, cell);
    else
    {
        result = GridCellArray_ForEachAttachedCell_BuildOverlayFunctor(pGridCellA, arFunc);
        if (result == BSContainer::kContinue)
        {
            cell = TES_GetSkyCell(this);
            if (cell && cell->IsAttached())
                result = BuildOverlayFunctor_operator_call(arFunc, cell);
        }
    }
    return result;
}
}   // namespace ns_TES_ForEachLoadedCell_BuildOverlayFunctor

// @f4 0x1401df300  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_TESObjectCELL {
uint32_t ArrayPartitionRecursive_TESObjectCELL(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_TESObjectCELL(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_TESObjectCELL(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_TESObjectCELL(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_TESObjectCELL(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_TESObjectCELL(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_TESObjectCELL

// @f4 0x1401df380  bscore/BSTArray.inl:56
namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_ctor_uint {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_TESObjectCELL_BSTArrayHeapAllocator_ctor_uint(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_ctor_uint

// @f4 0x1401df3e0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x1401df450  shared/misc/LocalMap.cpp:328
namespace ns_AccumulateSceneFunctor_ctor {
extern uint64_t tes_2;
uint64_t TES_GetWorldSpace(uint64_t);

uint64_t * AccumulateSceneFunctor_ctor(uint64_t *self,uint64_t arRenderer)

{
  int64_t worldSpace;

  *self = arRenderer;
  *(uint8_t *)(self + 1) = 1;
  worldSpace = TES_GetWorldSpace((uint64_t)(tes_2));
  if (worldSpace != 0) {
    worldSpace = TES_GetWorldSpace((uint64_t)(tes_2));
    if ((*(uint8_t *)(worldSpace + 0x88) & 0x40) != 0) {
      *(uint8_t *)(self + 1) = 0;
      return self;
    }
  }
  *(uint8_t *)(self + 1) = 1;
  return self;
}
}   // namespace ns_AccumulateSceneFunctor_ctor

// @f4 0x1401df570  shared/misc/LocalMap.cpp:60
struct SourceObject
{
    long refCount;
    uint8_t unknown00C[0xFC];
    uint8_t flagState;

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
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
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
    virtual void unknown168(uint8_t flag);
};

struct TargetObject
{
    uint8_t unknown000;
    uint8_t unknown001[7];
    SourceObject* unknown008;
};

TargetObject* ScopedCull_ctor(TargetObject* object, SourceObject* source, uint8_t flag)
{
    object->unknown008 = source;
    if (source != NULL)
        _InterlockedIncrement(&source->refCount);
    object->unknown000 = source->flagState & 1;
    source->unknown168(flag);
    return object;
}

// @f4 0x1401df5e0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_dtor {
void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x1401df780  shared/misc/LocalMap.cpp:65
namespace ns_ScopedCull_dtor {
typedef uint64_t (*MemberCallback_17)(uint64_t, uint32_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_4c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

void ScopedCull_dtor(uint64_t self)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint64_t value171 = *reinterpret_cast<const uint64_t*>(value131);
    const uint8_t value201 = *reinterpret_cast<const uint8_t*>(self);
    (*reinterpret_cast<const MemberCallback_17*>(value171 + 0x168))(value131, static_cast<uint32_t>(value201));
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value291 == 0)) {
        *reinterpret_cast<uint64_t*>(self + 0x8) = 0;
        const uint32_t atomicValue461 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value291)->value));
        if (!(atomicValue461 != 0)) {
            const uint64_t value521 = *reinterpret_cast<const uint64_t*>(value291);
            reinterpret_cast<NiRefObject*>(value291)->DeleteThis();
        }
    }
    const uint64_t value581 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value581 == 0)) {
        const uint32_t atomicValue671 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value581)->value));
        if (!(atomicValue671 != 0)) {
            const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value581);
            reinterpret_cast<DispatchInterface_4c*>(value581)->DeleteThis();
        }
    }
}
}   // namespace ns_ScopedCull_dtor

// @f4 0x1401df7f0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_LocalMapCamera {
struct DefaultState
{
    virtual void unknown000(uint32_t decrement) = 0;
    uint8_t unknown008[0x8];
    long uiRefCount;
};

struct RefPointerSlot
{
    DefaultState* pointer;
};

RefPointerSlot* BSTSmartPointer_operator_assign_LocalMapCamera(RefPointerSlot* self, DefaultState* apRhs)
{
    DefaultState* previous = self->pointer;
    if (apRhs != previous)
    {
        if (apRhs != NULL)
            _InterlockedIncrement(&apRhs->uiRefCount);
        self->pointer = apRhs;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->uiRefCount) == 0)
                previous->unknown000(1);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_LocalMapCamera

// @f4 0x1401df830  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_LocalMap {
struct TESCameraState
{
    virtual void unknown000(uint32_t decrement) = 0;
    uint8_t unknown008[0x8];
    long uiRefCount;
};

struct RefPointerSlot
{
    TESCameraState* pointer;
};

RefPointerSlot* BSTSmartPointer_operator_assign_LocalMap(RefPointerSlot* self, TESCameraState* apRhs)
{
    TESCameraState* previous = self->pointer;
    if (apRhs != previous)
    {
        if (apRhs != NULL)
            _InterlockedIncrement(&apRhs->uiRefCount);
        self->pointer = apRhs;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->uiRefCount) == 0)
                previous->unknown000(1);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_LocalMap

// @f4 0x1401df870  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BSShaderAccumulator_operator_assign {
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
RefCell42a* NiPointer_BSShaderAccumulator_operator_assign(RefCell42a* self, NiRefObject* apObject)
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
}   // namespace ns_NiPointer_BSShaderAccumulator_operator_assign

// @f4 0x1401df8b0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_NiCamera_operator_assign {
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
RefCell42a* NiPointer_NiCamera_operator_assign(RefCell42a* self, NiRefObject* apObject)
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
}   // namespace ns_NiPointer_NiCamera_operator_assign

// @f4 0x1401df900  gamebryo/corelibs/nimain/nismartpointer.h:125
namespace ns_NiPointer_BSShaderAccumulator_operator_cast_BSShaderAccumulator {
void *NiPointer_BSShaderAccumulator_operator_cast_BSShaderAccumulator(void **self)
{
    return *self;
}
}   // namespace ns_NiPointer_BSShaderAccumulator_operator_cast_BSShaderAccumulator

// @f4 0x1401df910  bssystem/BSTSmartPointer.h:255
namespace ns_BSTSmartPointer_operator_arrow_LocalMapCamera {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTSmartPointer_operator_arrow_LocalMapCamera(Owner* p) { return p->value; }
}   // namespace ns_BSTSmartPointer_operator_arrow_LocalMapCamera

// @f4 0x1401df920  bssystem/BSTSmartPointer.h:255
namespace ns_BSTSmartPointer_operator_arrow_TESCameraState {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTSmartPointer_operator_arrow_TESCameraState(Owner* p) { return p->value; }
}   // namespace ns_BSTSmartPointer_operator_arrow_TESCameraState

// @f4 0x1401df930  gamebryo/corelibs/nimain/nismartpointer.h:137
namespace ns_NiPointer_BSShaderAccumulator_operator_arrow {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_BSShaderAccumulator_operator_arrow(Owner* p) { return p->value; }
}   // namespace ns_NiPointer_BSShaderAccumulator_operator_arrow

// @f4 0x1401df940  shared/misc/LocalMap.cpp:337
namespace ns_AccumulateSceneFunctor_operator_call {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}


// src: PC_PDB_2019 (NiAVObject, reduced)
class NiAVObject
{
public:
    virtual ~NiAVObject();

    bool GetAppCulled() const { return (uiFlags & 1) != 0; }

    // vtable slots 1..44 are not used here
    virtual void DeleteThis(); virtual void GetRTTI(); virtual void Slot03(); virtual void Slot04(); virtual void IsSwitchNode();
    virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape();
    virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight();
    virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject();
    virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary();
    virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void UpdateControllers();
    virtual void PerformOp(); virtual void AttachProperty(); virtual void SetMaterialNeedsUpdate(); virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled(bool abAppCulled);   // 45

    char unk08[0x108 - 0x08];
    unsigned long long uiFlags;   // 108
};

// src: PC_PDB_2019 (NiNode, reduced: its child array)
class NiNode : public NiAVObject
{
public:
    NiAVObject* GetAt(unsigned int uiIndex) const
    {
        if (uiIndex < usSize)
            return ppChildren[uiIndex];
        return 0;
    }

    char unk110[0x128 - 0x110];
    NiAVObject** ppChildren;   // 128
    unsigned short usMaxSize;  // 130
    unsigned short usSize;     // 132
};

// src: PC_PDB_2019 (BSCullingProcess, reduced)
class BSCullingProcess
{
public:
    char unk000[0x1f8];
    NiCamera* pCamera;   // 1f8
};

// src: PC_PDB_2019 (BSShaderUtil)
class BSShaderUtil
{
public:
    static void AccumulateScene(NiCamera* apCamera, NiAVObject* apScene, BSCullingProcess& arCuller, bool abFlag);
};

// src: PC_PDB_2019 (TESObjectCELL, reduced)
class TESObjectCELL
{
public:
    NiNode* Get3D() const;
};

namespace
{
// src: PC_PDB_2019 (`anonymous namespace'::AccumulateSceneFunctor, Shared/misc/LocalMap.cpp)
struct AccumulateSceneFunctor
{
    BSContainer::ForEachResult operator()(TESObjectCELL& arCell) const;

    BSCullingProcess* pCuller;   // 00
    bool bIncludeNode2;          // 08
};

// src: PC_PDB_2019 0x1401df940
BSContainer::ForEachResult AccumulateSceneFunctor::operator()(TESObjectCELL& arCell) const
{
    unsigned int renderNodes[4] = { 2, 3, 6, 7 };
    for (unsigned int i = 0; i < 4; ++i) {
        unsigned int uiNode = renderNodes[i];
        if (uiNode == 2 && !bIncludeNode2)
            continue;
        NiNode* pRoot = arCell.Get3D();
        if (!pRoot)
            continue;
        NiAVObject* pChild = pRoot->GetAt(uiNode);
        if (!pChild)
            continue;
        bool bAppCulled = pChild->GetAppCulled();
        pChild->SetAppCulled(false);
        BSShaderUtil::AccumulateScene(pCuller->pCamera, pChild, *pCuller, false);
        pChild->SetAppCulled(bAppCulled);
    }
    return BSContainer::kContinue;
}
}
}   // namespace ns_AccumulateSceneFunctor_operator_call

// @f4 0x1401e00b0
namespace ns_BSInputEventUser_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSInputEventUser_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSInputEventUser_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSInputEventUser_vftable;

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
}   // namespace ns_BSInputEventUser_scalar_deleting_dtor

// @f4 0x1401e0100
namespace ns_LocalMapCamera_DefaultState_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSInputEventUser_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* LocalMapCamera_DefaultState_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSInputEventUser_vftable;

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
}   // namespace ns_LocalMapCamera_DefaultState_scalar_deleting_dtor

// @f4 0x1401e0150
namespace ns_LocalMapCamera_scalar_deleting_dtor {
struct LocalMapCamera;
struct NiCamera;
struct DefaultState;

struct LocalMapCamera
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    DefaultState* spDefaultState; // +0x50
    NiCamera* spCamera; // +0x58
};

struct NiCamera
{
    virtual void vf0();
    virtual void* DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct DefaultState
{
    virtual void* vf0(int);
    uint8_t pad8[0x8];
    int uiRefCount; // +0x10
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char LocalMapCamera_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* TESCamera_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* LocalMapCamera_scalar_deleting_dtor(LocalMapCamera* apArg1, int apArg2)
{
    apArg1->m0 = LocalMapCamera_vftable;
    if (apArg1->spCamera != 0)
    {
        NiCamera* value = apArg1->spCamera;
        long count0 = _InterlockedDecrement((long*)&apArg1->spCamera->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    if (apArg1->spDefaultState != 0)
    {
        DefaultState* value3 = apArg1->spDefaultState;
        if (_InterlockedDecrement((long*)&apArg1->spDefaultState->uiRefCount) == 0)
        {
            value3->vf0(1);
        }
    }
    TESCamera_dtor(apArg1);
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
}   // namespace ns_LocalMapCamera_scalar_deleting_dtor

// @f4 0x1401e01f0
namespace ns_TESCameraState_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSInputEventUser_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESCameraState_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSInputEventUser_vftable;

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
}   // namespace ns_TESCameraState_scalar_deleting_dtor

// @f4 0x1401e0280  bscore/BSTArray.inl:584
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_TESObjectCELL_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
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

// @f4 0x1401e02e0  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_AddUninitialized {
struct TESObjectCELL;  // TESObjectCELL

// BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>
struct TESObjectCELLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESObjectCELLPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectCELL*));
}
}   // namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1401e0320  bsgraphics/win32/BSGraphicsRenderer.inl:352
namespace ns_BSGraphics_Renderer_AlphaBlendStateSetWriteMode {
// The thread-local object at .tls offset 0xb20.  src: reasoned name
extern "C" __declspec(thread) void* BSGraphics_pCurContext;

// The process-wide fallback object.  src: reasoned name
extern "C" void* BSGraphics_pDefaultContext;

// The settings sub-object.  src: reasoned name
struct Obj
{
    unsigned int m_uFlags;   // 0x00
    char pad004[0xcc];
    int m_iMode;             // 0xd0
};

// The settings of the current object.  src: reasoned name
__forceinline Obj* GetSettings()
{
    char* base = (char*)BSGraphics_pCurContext;
    if (base)
        return (Obj*)(base + 0x1b70);
    return (Obj*)((char*)BSGraphics_pDefaultContext + 0x1b70);
}

// Sets the mode on the current object, marking it dirty.
// src: reasoned name
void BSGraphics_Renderer_AlphaBlendStateSetWriteMode(void* self, int aeMode)
{
    Obj* s = GetSettings();
    if (s->m_iMode != aeMode)
    {
        s->m_uFlags |= 0x10;
        s->m_iMode = aeMode;
    }
}
}   // namespace ns_BSGraphics_Renderer_AlphaBlendStateSetWriteMode

// @f4 0x1401e0370  shared/camera/TESCameraState.h:36
// Does nothing (an empty override or callback).
void TESCameraState_Begin()
{
}

// @f4 0x1401e0380  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_Clear {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_Clear(BlockList* list, bool abFreeMemory)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, abFreeMemory);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, abFreeMemory);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (abFreeMemory) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x1401e04d0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_ClearFront {
// BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_ClearFront(bool abFreeMemory)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x1401e05d0  bsgraphics/win32/BSGraphicsRenderer.inl:374
namespace ns_BSGraphics_Renderer_DepthStencilStateSetDepthMode {
struct Renderer;

struct RenderState
{
    uint32_t dirtyFlags;

    uint32_t& CachedMode()
    {
        const size_t modeOffset = 0xa8;
        return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(this) + modeOffset);
    }
};

struct RenderContext
{
    RenderState& State()
    {
        const size_t stateOffset = 0x1b70;
        return *reinterpret_cast<RenderState*>(reinterpret_cast<char*>(this) + stateOffset);
    }
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

void BSGraphics_Renderer_DepthStencilStateSetDepthMode(Renderer*, uint32_t aeMode)
{
    RenderContext* context = BSGraphics_pCurContext;
    RenderState& state = context ? context->State() : BSGraphics_pDefaultContext->State();
    if (state.CachedMode() != aeMode)
    {
        const uint32_t modeChanged = 4;
        state.dirtyFlags |= modeChanged;
        state.CachedMode() = aeMode;
    }
}
}   // namespace ns_BSGraphics_Renderer_DepthStencilStateSetDepthMode

// @f4 0x1401e0620  bsshader/BSDistantObjectInstanceRenderer.h:43
namespace ns_BSDistantObjectInstanceRenderer_Enable {
struct BSDistantObjectInstanceRenderer
{
    uint64_t ObjectTypes_pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pPass;
    uint64_t pMaterial;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint8_t bEnabled;
    void Enable(bool value);
};

void BSDistantObjectInstanceRenderer::Enable(bool abEnable)
{
    bEnabled = abEnable;
}
}   // namespace ns_BSDistantObjectInstanceRenderer_Enable

// @f4 0x1401e0630  shared/camera/TESCameraState.h:37
namespace ns_TESCameraState_End {
class TESCameraState;

// src: RTTI and CommonLibF4, TESCameraState::End, slot 0x0A.
extern "C" void TESCameraState_End(TESCameraState*)
{
}
}   // namespace ns_TESCameraState_End

// @f4 0x1401e0640  gamebryo/corelibs/nimain/NiTArray.inl:144
void** NiTArray_ImageSpaceEffect_NiTMallocInterface_ImageSpaceEffect_GetAt(void** apThis, unsigned int auiIndex)
{
	return reinterpret_cast<void**>(apThis[1]) + auiIndex;
}

// @f4 0x1401e0650  bsshader/ShadowSceneNode.h:389
namespace ns_ShadowSceneNode_GetDisableLightUpdate {
// Stand-in for the object this getter reads. Only the byte at 0x225 is known;
// the preceding region is modelled with named fields at their offsets.
struct ShadowSceneNode {
    uintptr_t unk000;
    uintptr_t unk008;
    uintptr_t unk010;
    uintptr_t unk018;
    uintptr_t unk020;
    uintptr_t unk028;
    uintptr_t unk030;
    uintptr_t unk038;
    uintptr_t unk040;
    uintptr_t unk048;
    uintptr_t unk050;
    uintptr_t unk058;
    uintptr_t unk060;
    uintptr_t unk068;
    uintptr_t unk070;
    uintptr_t unk078;
    uintptr_t unk080;
    uintptr_t unk088;
    uintptr_t unk090;
    uintptr_t unk098;
    uintptr_t unk0a0;
    uintptr_t unk0a8;
    uintptr_t unk0b0;
    uintptr_t unk0b8;
    uintptr_t unk0c0;
    uintptr_t unk0c8;
    uintptr_t unk0d0;
    uintptr_t unk0d8;
    uintptr_t unk0e0;
    uintptr_t unk0e8;
    uintptr_t unk0f0;
    uintptr_t unk0f8;
    uintptr_t unk100;
    uintptr_t unk108;
    uintptr_t unk110;
    uintptr_t unk118;
    uintptr_t unk120;
    uintptr_t unk128;
    uintptr_t unk130;
    uintptr_t unk138;
    uintptr_t unk140;
    uintptr_t unk148;
    uintptr_t unk150;
    uintptr_t unk158;
    uintptr_t unk160;
    uintptr_t unk168;
    uintptr_t unk170;
    uintptr_t unk178;
    uintptr_t unk180;
    uintptr_t unk188;
    uintptr_t unk190;
    uintptr_t unk198;
    uintptr_t unk1a0;
    uintptr_t unk1a8;
    uintptr_t unk1b0;
    uintptr_t unk1b8;
    uintptr_t unk1c0;
    uintptr_t unk1c8;
    uintptr_t unk1d0;
    uintptr_t unk1d8;
    uintptr_t unk1e0;
    uintptr_t unk1e8;
    uintptr_t unk1f0;
    uintptr_t unk1f8;
    uintptr_t unk200;
    uintptr_t unk208;
    uintptr_t unk210;
    uintptr_t unk218;
    uint32_t AverageLightPos_z;
    uint8_t cSceneGraphIndex;
    uint8_t bDisableLightUpdate;
    uint8_t GetDisableLightUpdate() const;
};

static_assert(offsetof(ShadowSceneNode, bDisableLightUpdate) == 0x225, "byte field offset");

// Returns the byte flag stored at offset 0x225 of the object.
uint8_t ShadowSceneNode::GetDisableLightUpdate() const
{
    return bDisableLightUpdate;
}
}   // namespace ns_ShadowSceneNode_GetDisableLightUpdate

// @f4 0x1401e0660  bsshader/ImageSpaceManager.h:417
namespace ns_ImageSpaceManager_GetEffect {
class ImageSpaceEffect;
// ImageSpaceManager_GetEffect: returns entry a_index of the pointer array whose data is at +0x18.
// src: reasoned (name unknown)
struct ImageSpaceManager {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void**   pEffectList_m_pBase;  // 18

    void* ImageSpaceManager_GetEffect(uint32_t a_index);
};

void* ImageSpaceManager::ImageSpaceManager_GetEffect(uint32_t aiIndex)
{
    return pEffectList_m_pBase[aiIndex];
}
}   // namespace ns_ImageSpaceManager_GetEffect

// @f4 0x1401e0670  bsshader/BSFadeNode.h:172
namespace ns_BSFadeNode_GetFadeEnabled {
extern uint8_t BSFadeNode_bFadeEnabled;

uint32_t BSFadeNode_GetFadeEnabled()
{
    return BSFadeNode_bFadeEnabled;
}
}   // namespace ns_BSFadeNode_GetFadeEnabled

// @f4 0x1401e0680  bssystem/BSTSmartPointer.h:76
namespace ns_BSTSmartPointer_GetPtr_LocalMapCamera {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTSmartPointer_GetPtr_LocalMapCamera(Owner* p) { return p->value; }
}   // namespace ns_BSTSmartPointer_GetPtr_LocalMapCamera

// @f4 0x1401e0690  bsgraphics/win32/BSGraphicsRenderer.inl:61
namespace ns_BSGraphics_GetRendererShadowState {
extern __declspec(thread) uint64_t BSGraphics_pCurContext;
extern uint64_t BSGraphics_pDefaultContext;

uint64_t BSGraphics_GetRendererShadowState()
{
    const uint64_t value241 = BSGraphics_pCurContext;
    if (value241 != 0) {
        return (value241 + 0x1b70);
    } else {
        const uint64_t value331 = BSGraphics_pDefaultContext;
        return (value331 + 0x1b70);
    }
}
}   // namespace ns_BSGraphics_GetRendererShadowState

// @f4 0x1401e06c0  shared/camera/TESCameraState.h:40
struct CameraRotation {
    uint32_t x;
    uint32_t y;
    uint32_t z;
    uint32_t w;
};

extern uint32_t NiQuaternion_ZERO;
extern uint32_t NiQuaternion_ZERO_m_fX;
extern uint32_t NiQuaternion_ZERO_m_fY;
extern uint32_t NiQuaternion_ZERO_m_fZ;

void TESCameraState_GetRotation(const void*, CameraRotation* rotation)
{
    rotation->x = NiQuaternion_ZERO;
    rotation->y = NiQuaternion_ZERO_m_fX;
    rotation->z = NiQuaternion_ZERO_m_fY;
    rotation->w = NiQuaternion_ZERO_m_fZ;
}

// @f4 0x1401e06f0  shared/camera/TESCameraState.h:41
namespace ns_TESCameraState_GetTranslation {
// A camera state's translation: the zero point.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


extern NiPoint3 NiPoint3_ZERO;           // the zero point

// src: RTTI (TESCameraState); the target is its GetTranslation (src: CommonLibF4 TESCamera.h, slot 0D).
class TESCameraState
{
public:
    void GetTranslation(NiPoint3& translation) const;
};

void TESCameraState::GetTranslation(NiPoint3& arTranslation) const
{
    arTranslation.x = NiPoint3_ZERO.x;
    arTranslation.y = NiPoint3_ZERO.y;
    arTranslation.z = NiPoint3_ZERO.z;
}
}   // namespace ns_TESCameraState_GetTranslation

// @f4 0x1401e0720  bsdevices/BSInputEvent.h:403
namespace ns_BSInputEventUser_HandleEvent_ButtonEvent {
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 08: button events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 8 of BSInputEventUser
void BSInputEventUser::OnButtonEvent(const ButtonEvent*)
{
}
}   // namespace ns_BSInputEventUser_HandleEvent_ButtonEvent

// @f4 0x1401e0730  bsdevices/BSInputEvent.h:404
namespace ns_BSInputEventUser_HandleEvent_CharacterEvent {
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 07: character (text input) events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 7 of BSInputEventUser
void BSInputEventUser::OnCharacterEvent(const CharacterEvent*)
{
}
}   // namespace ns_BSInputEventUser_HandleEvent_CharacterEvent

// @f4 0x1401e0740  bsdevices/BSInputEvent.h:406
namespace ns_BSInputEventUser_HandleEvent_CursorMoveEvent {
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 05: cursor move events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 5 of BSInputEventUser
void BSInputEventUser::OnCursorMoveEvent(const CursorMoveEvent*)
{
}
}   // namespace ns_BSInputEventUser_HandleEvent_CursorMoveEvent

// @f4 0x1401e0750  bsdevices/BSInputEvent.h:408
namespace ns_BSInputEventUser_HandleEvent_DeviceConnectEvent {
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 08: button events are ignored unless a subclass overrides this.

// Vtable slot 03: device connect events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 3 of BSInputEventUser
void BSInputEventUser::OnDeviceConnectEvent(const DeviceConnectEvent*)
{
}
}   // namespace ns_BSInputEventUser_HandleEvent_DeviceConnectEvent

// @f4 0x1401e0760  bsdevices/BSInputEvent.h:409
namespace ns_BSInputEventUser_HandleEvent_KinectEvent {
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 08: button events are ignored unless a subclass overrides this.

// Vtable slot 02: Kinect events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 2 of BSInputEventUser
void BSInputEventUser::OnKinectEvent(const KinectEvent*)
{
}
}   // namespace ns_BSInputEventUser_HandleEvent_KinectEvent

// @f4 0x1401e0770  bsdevices/BSInputEvent.h:405
namespace ns_BSInputEventUser_HandleEvent_MouseMoveEvent {
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 06: mouse move events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 6 of BSInputEventUser
void BSInputEventUser::OnMouseMoveEvent(const MouseMoveEvent*)
{
}
}   // namespace ns_BSInputEventUser_HandleEvent_MouseMoveEvent

// @f4 0x1401e0780  bsdevices/BSInputEvent.h:407
namespace ns_BSInputEventUser_HandleEvent_ThumbstickEvent {
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 04: thumbstick events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 4 of BSInputEventUser
void BSInputEventUser::OnThumbstickEvent(const ThumbstickEvent*)
{
}
}   // namespace ns_BSInputEventUser_HandleEvent_ThumbstickEvent

// @f4 0x1401e0790  bscore/BSTArray.inl:1486
namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_InitialReserve {
// BSTArray_TESObjectCELL_BSTArrayHeapAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 8-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_TESObjectCELL_BSTArrayHeapAllocator_InitialReserve(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array::BSTArray_TESObjectCELL_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_InitialReserve

// @f4 0x1401e07d0  gamebryo/corelibs/nimain/NiColor.inl:150
namespace ns_NiColor_Linearize {
float powf_2(float, float);

extern float real_400ccccd;

uint64_t NiColor_Linearize(uint64_t arg1, uint64_t arg2)
{
    const float value1 = real_400ccccd;
    const float value2 = *reinterpret_cast<const float*>(arg1);
    const float callResult1 = powf_2(value2, value1);
    const float value4 = real_400ccccd;
    *reinterpret_cast<float*>(arg2) = callResult1;
    const float value6 = *reinterpret_cast<const float*>(arg1 + 0x4);
    const float callResult2 = powf_2(value6, value4);
    const float value8 = real_400ccccd;
    *reinterpret_cast<float*>(arg2 + 0x4) = callResult2;
    const float value10 = *reinterpret_cast<const float*>(arg1 + 0x8);
    const float callResult3 = powf_2(value10, value8);
    *reinterpret_cast<float*>(arg2 + 0x8) = callResult3;
    return arg2;
}
}   // namespace ns_NiColor_Linearize

// @f4 0x1401e0840  shared/camera/TESCameraState.h:44
namespace ns_TESCameraState_LoadGame {
// Does nothing (an empty override or callback).
void TESCameraState_LoadGame()
{
}
}   // namespace ns_TESCameraState_LoadGame

// @f4 0x1401e0850  gamebryo/corelibs/nimain/NiMatrix3.inl:419
namespace ns_NiMatrix3_MultiplyTranspose_NiPoint3 {
// src: PC_PDB_2019 0x1401e0850 (NiMatrix3)
class NiMatrix3
{
public:
    float m_pEntry[12];

    void MultiplyTranspose(const NiPoint3& arSrc, NiPoint3& arDest) const;
};

// NiMatrix3::MultiplyTranspose  // src: PC_PDB_2019 0x1401e0850
void NiMatrix3::MultiplyTranspose(const NiPoint3& arSrc, NiPoint3& arDest) const
{
    float fResX = arSrc.x * m_pEntry[0] + arSrc.y * m_pEntry[1] + arSrc.z * m_pEntry[2];
    float fResY = arSrc.x * m_pEntry[4] + arSrc.y * m_pEntry[5] + arSrc.z * m_pEntry[6];
    float fResZ = arSrc.x * m_pEntry[8] + arSrc.y * m_pEntry[9] + arSrc.z * m_pEntry[10];

    arDest.x = fResX;
    arDest.y = fResY;
    arDest.z = fResZ;
}
}   // namespace ns_NiMatrix3_MultiplyTranspose_NiPoint3

// @f4 0x1401e09a0  bsshader/BSDistantObjectInstanceRenderer.h:48
namespace ns_BSDistantObjectInstanceRenderer_QInstance {
class EffectManager;
struct MemoryManager;

extern EffectManager* BSDistantObjectInstanceRenderer_pInstance;
extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

EffectManager* BSDistantObjectInstanceRenderer_ctor(void* memory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateEffectManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x80, 0, false);
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

EffectManager* BSDistantObjectInstanceRenderer_QInstance()
{
    AllocationContextScope scope;
    scope.Enter(0x54);

    EffectManager* manager = BSDistantObjectInstanceRenderer_pInstance;
    if (!manager)
    {
        void* memory = AllocateEffectManager();
        if (memory)
        {
            manager = BSDistantObjectInstanceRenderer_ctor(memory);
            scope.Leave();
            BSDistantObjectInstanceRenderer_pInstance = manager;
            return manager;
        }
        BSDistantObjectInstanceRenderer_pInstance = 0;
        scope.Leave();
        return 0;
    }

    scope.Leave();
    return manager;
}
}   // namespace ns_BSDistantObjectInstanceRenderer_QInstance

// @f4 0x1401e0c00  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_RemoveHeadPage {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(NodeQueue* queue, bool abFreeMemory)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_RemoveHeadPage

// @f4 0x1401e0e00  shared/camera/TESCameraState.h:45
// Does nothing (an empty override or callback).
void TESCameraState_Revert()
{
}

// @f4 0x1401e0e10  shared/camera/TESCameraState.h:43
namespace ns_TESCameraState_SaveGame {
class TESCameraState;
class BGSSaveFormBuffer;

// src: RTTI and CommonLibF4, TESCameraState::SaveGame, slot 0x0E.
extern "C" void TESCameraState_SaveGame(TESCameraState*, BGSSaveFormBuffer*)
{
}
}   // namespace ns_TESCameraState_SaveGame

// @f4 0x1401e0e20  bsshader/shaders/BSEffectShaderProperty.h:213
uint32_t BSEffectShaderProperty_SetBaseColor_NiColor(uint64_t self, uint64_t aBaseColor)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x58);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(aBaseColor);
    *reinterpret_cast<uint32_t*>(value1 + 0x48) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x58);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(aBaseColor + 0x4);
    *reinterpret_cast<uint32_t*>(value4 + 0x4c) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(self + 0x58);
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(aBaseColor + 0x8);
    *reinterpret_cast<uint32_t*>(value7 + 0x50) = value8;
    return value8;
}

// @f4 0x1401e0e40  gamebryo/corelibs/nimain/NiCullingProcess.h:116
namespace ns_NiCullingProcess_SetCamera {
class NiCamera;
struct NiCullingProcess {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_pkVisibleSet;
    void* m_pkCamera;
    void SetCamera(void* value);
};

void NiCullingProcess::SetCamera(void* apCamera) {
    m_pkCamera = apCamera;
}
}   // namespace ns_NiCullingProcess_SetCamera

// @f4 0x1401e0e50  gamebryo/corelibs/nimain/NiCullingProcess.h:125
namespace ns_NiCullingProcess_SetCameraRelatedUpdates {
struct NiCullingProcess {
    char m_pad[0x11c];
    unsigned char m_bCameraRelatedUpdates;
    void SetCameraRelatedUpdates(bool v);
};

void NiCullingProcess::SetCameraRelatedUpdates(bool abCameraRelatedUpdates) { m_bCameraRelatedUpdates = abCameraRelatedUpdates; }
}   // namespace ns_NiCullingProcess_SetCameraRelatedUpdates

// @f4 0x1401e0e60  bsmain/BSCullingProcess.h:403
namespace ns_BSCullingProcess_SetCullMode {
struct BSCullingProcess {
    char m_pad[0x158];
    int kCullMode;
    void SetCullMode(int v);
};

void BSCullingProcess::SetCullMode(int abTF) { kCullMode = abTF; }
}   // namespace ns_BSCullingProcess_SetCullMode

// @f4 0x1401e0e70  bsshader/BSShaderManager.h:600
extern "C" char BSShaderManager_St_cSceneGraph;

// src: reasoned - stores a byte into a global
void BSShaderManager_SetCurrentSceneGraph(unsigned char value)
{
    BSShaderManager_St_cSceneGraph = value;
}

// @f4 0x1401e0e80  bsgraphics/win32/bsgraphicsrenderer_win32.h:842
// src: reasoned - sets the indexed bit in a 32-bit flag word.
void SetIndexedFlag(unsigned int* flags, unsigned int index)
{
    *flags |= 1u << index;
}

// @f4 0x1401e0e90  bsshader/ShadowSceneNode.h:390

void ShadowSceneNode::SetDisableLightUpdate(bool v) { bDisableLightUpdate = v; }

// @f4 0x1401e0ea0  bsshader/ImageSpaceEffect.h:105
namespace ns_ImageSpaceEffect_SetDynamicResolution {
struct ImageSpaceEffect {
    char m_pad[0xa8];
    unsigned char bUseDynamicResolution;
    void SetDynamicResolution(bool v);
};

void ImageSpaceEffect::SetDynamicResolution(bool abUseDynamicResolution) { bUseDynamicResolution = abUseDynamicResolution; }
}   // namespace ns_ImageSpaceEffect_SetDynamicResolution

// @f4 0x1401e0eb0  shared/misc/LocalMap.cpp:706
namespace ns_BuildOverlayFunctor_SetExtents {
struct NiPoint3;
struct BuildOverlayFunctor;
struct Arg2;

struct NiPoint3
{
	unsigned int x;
	unsigned int y;
	unsigned int z;
};

struct BuildOverlayFunctor
{
	char pad00[0xc];
	unsigned int minExtent_x;
	unsigned int minExtent_y;
	unsigned int minExtent_z;
	unsigned int maxExtent_x;
	unsigned int maxExtent_y;
	unsigned int maxExtent_z;
    void SetExtents(const NiPoint3& apArg1, Arg2* apArg2);
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

void BuildOverlayFunctor::SetExtents(const NiPoint3& aMin, Arg2* aMax)
{
	minExtent_x = aMin.x;
	minExtent_y = aMin.y;
	minExtent_z = aMin.z;
	maxExtent_x = aMax->u0;
	maxExtent_y = aMax->u4;
	unsigned int v0 = aMax->u8;
	maxExtent_z = v0;
}
}   // namespace ns_BuildOverlayFunctor_SetExtents

// @f4 0x1401e0ee0  bsshader/BSShaderAccumulator.h:368
namespace ns_BSShaderAccumulator_SetEyePosition {
struct BSShaderAccumulator {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_pkCamera;  // 10
    uint64_t m_kItems_m_pkHead;  // 18
    uint64_t m_kItems_m_pkTail;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t m_ppkItems;  // 38
    uint64_t m_pfDepths;  // 40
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
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t BatchRenderer_pAlphaGroup;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t BatchRenderer_pGroupingAlphasGroup;  // 4E8
    uint64_t BatchRenderer_CommandBufferPassesA_pBuffer;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t BatchRenderer_CommandBufferPasses_pTableA;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t BatchRenderer_pBufferPassesCurr;  // 528
    uint64_t BatchRenderer_pBufferPassesHead;  // 530
    uint64_t BatchRenderer_ppBufferPassesTail;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t pActiveShadowSceneNode;  // 558
    uint64_t unk560;  // 560
    uint64_t spShadowLight;  // 568
    Point3 point;  // 570

    void BSShaderAccumulator_SetEyePosition(const Point3& a_point);
};

void BSShaderAccumulator::BSShaderAccumulator_SetEyePosition(const Point3& aPosition)
{
    point = aPosition;
}
}   // namespace ns_BSShaderAccumulator_SetEyePosition

// @f4 0x1401e0f00  bsshader/BSFadeNode.h:167

// Stores the byte argument into two global flags and clears a third global.
extern uint8_t BSFadeNode_bFadeEnabled;
extern uint8_t BSFadeNode_bDrawFadingEnabled;
extern uint32_t BSFadeNode_iFadeEnableCounter;

void BSFadeNode::SetFadeEnabled(bool value)
{
    BSFadeNode_bFadeEnabled = value;
    BSFadeNode_bDrawFadingEnabled = value;
    BSFadeNode_iFadeEnableCounter = 0;
}


// @f4 0x1401e0f20  shared/misc/LocalMap.cpp:102
namespace ns_LocalMapCamera_DefaultState_SetInitialPosition {
struct DefaultState {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t rCamera;  // 18
    uint64_t unk20;  // 20
    Point3 point;  // 28

    void LocalMapCamera_DefaultState_SetInitialPosition(const Point3& a_point);
};

void DefaultState::LocalMapCamera_DefaultState_SetInitialPosition(const Point3& arInitialPos)
{
    point = arInitialPos;
}
}   // namespace ns_LocalMapCamera_DefaultState_SetInitialPosition

// @f4 0x1401e0f40  shared/misc/LocalMap.cpp:104
namespace ns_LocalMapCamera_DefaultState_SetMinFrustum {
struct DefaultState;

struct DefaultState
{
	char pad00[0x44];
	float fMinFrustumHalfWidth;
	float fMinFrustumHalfHeight;
    void SetMinFrustum(float afArg1, float afArg2);
};

void DefaultState::SetMinFrustum(float afWidth, float afHeight)
{
	fMinFrustumHalfWidth = afWidth * 0.5f;
	fMinFrustumHalfHeight = afHeight * 0.5f;
}
}   // namespace ns_LocalMapCamera_DefaultState_SetMinFrustum

// @f4 0x1401e0f60  bsshader/BSShaderAccumulator.h:216
namespace ns_BSShaderAccumulator_SetRenderMode {
struct BSShaderAccumulator {
    char m_pad[0x560];
    int eRenderMode;
    void SetRenderMode(int v);
};

void BSShaderAccumulator::SetRenderMode(int aeRenderMode) { eRenderMode = aeRenderMode; }
}   // namespace ns_BSShaderAccumulator_SetRenderMode

// @f4 0x1401e0f70  gamebryo/corelibs/nimain/NiTexture.h:138
namespace ns_NiTexture_SetRendererTexture {
struct NiTexture {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t unk18;
    uint64_t m_pkPrev;
    uint64_t m_pkNext;
    uint64_t spStream;
    void* pRendererTexture;
    void SetRendererTexture(void* value);
};

void NiTexture::SetRendererTexture(void* apRendererTexture) {
    pRendererTexture = apRendererTexture;
}
}   // namespace ns_NiTexture_SetRendererTexture

// @f4 0x1401e0f80  bsshader/BSShaderAccumulator.h:198
namespace ns_BSShaderAccumulator_SetShadowSceneNode {
void BSShaderAccumulator_SetShadowSceneNode(void* record, uintptr_t apShadowSceneNode)
{
    char* data = static_cast<char*>(record);
    *reinterpret_cast<uintptr_t*>(data + 0x558) = apShadowSceneNode;
}
}   // namespace ns_BSShaderAccumulator_SetShadowSceneNode

// @f4 0x1401e0f90  bsshader/BSShaderAccumulator.h:226
namespace ns_BSShaderAccumulator_SetSilhouetteColor {
struct NiColorA;
struct BSShaderAccumulator;

struct NiColorA
{
	unsigned int r;
	unsigned int g;
	unsigned int b;
	unsigned int a;
};

struct BSShaderAccumulator
{
	char pad00[0xb4];
	unsigned int kSilhouetteColor_r;
	unsigned int kSilhouetteColor_g;
	unsigned int kSilhouetteColor_b;
	unsigned int kSilhouetteColor_a;
    void SetSilhouetteColor(const NiColorA& apArg1);
};

void BSShaderAccumulator::SetSilhouetteColor(const NiColorA& aColor)
{
	kSilhouetteColor_r = aColor.r;
	kSilhouetteColor_g = aColor.g;
	kSilhouetteColor_b = aColor.b;
	unsigned int v0 = aColor.a;
	kSilhouetteColor_a = v0;
}
}   // namespace ns_BSShaderAccumulator_SetSilhouetteColor

// @f4 0x1401e0fc0  bsshader/BSShaderAccumulator.h:229
extern "C" char BSShaderAccumulator_bSimpleWaterMode;

// src: reasoned - stores a byte into a global
void BSShaderAccumulator_SetSimpleWaterMode(char value)
{
    BSShaderAccumulator_bSimpleWaterMode = value;
}

// @f4 0x1401e0fd0  bsgraphics/win32/bsgraphicsrenderer_win32.h:851
namespace ns_BSGraphics_RendererShadowState_SetTextureDirty {
struct RendererShadowState
{
    uint8_t unknown000[0x14];
    uint32_t uiPSTextureDirty;
    void SetTextureDirty(int bit);
};

void RendererShadowState::SetTextureDirty(int aiFlag)
{
    uiPSTextureDirty |= 1u << aiFlag;
}
}   // namespace ns_BSGraphics_RendererShadowState_SetTextureDirty

// @f4 0x1401e0ff0  shared/misc/LocalMap.cpp:106
namespace ns_LocalMapCamera_DefaultState_SetTranslation {
struct DefaultState {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t rCamera;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint32_t InitialPosition_z;  // 30
    Point3 point;  // 34

    void LocalMapCamera_DefaultState_SetTranslation(const Point3& a_point);
};

void DefaultState::LocalMapCamera_DefaultState_SetTranslation(const Point3& arTranslation)
{
    point = arTranslation;
}
}   // namespace ns_LocalMapCamera_DefaultState_SetTranslation

// @f4 0x1401e1010  bsshader/BSShaderAccumulator.h:150
namespace ns_BSShaderAccumulator_SetZPrePass {
struct BSShaderAccumulator {
    char m_pad[0xb1];
    unsigned char bZPrePass;
    void SetZPrePass(bool v);
};

void BSShaderAccumulator::SetZPrePass(bool abZPrePass) { bZPrePass = abZPrePass; }
}   // namespace ns_BSShaderAccumulator_SetZPrePass

// @f4 0x1401e1020  shared/misc/LocalMap.cpp:105
namespace ns_LocalMapCamera_DefaultState_SetZoom {
// LocalMapCamera_DefaultState_SetZoom: float setter at offset 0x40.
// src: reasoned â€” movss setter shape.
struct DefaultState {
    void* f00;
    void* f08;
    void* f10;
    void* rCamera;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    float fZoom;
    void SetZoom(float v);
};
void DefaultState::SetZoom(float afZoom) { fZoom = afZoom; }
}   // namespace ns_LocalMapCamera_DefaultState_SetZoom

// @f4 0x1401e1030  bsdevices/BSInputEvent.h:401
namespace ns_BSInputEventUser_ShouldHandleEvent {
// ShouldHandleEvent: virtual function slot 1 of BSInputEventUser (RTTI).
class BSInputEventUser {
public:
    virtual bool ShouldHandleEvent();
};

bool BSInputEventUser::ShouldHandleEvent()
{
    return false;
}
}   // namespace ns_BSInputEventUser_ShouldHandleEvent

// @f4 0x1401e1040  bscore/BSTArray.inl:1300
// name: solver name, address-suffixed

// src: reasoned name (swaps two elements of a pointer array held by a container)
void SwapArrayElements(void* container, uint32_t indexA, uint32_t indexB)
{
    void** items = *static_cast<void***>(container);
    void** slotA = &items[indexA];
    void** slotB = &items[indexB];
    void* a = *slotA;
    void* b = *slotB;
    *slotA = b;
    *slotB = a;
}

// @f4 0x1401e1060  bscore/BSTArray.inl:1286
void BSTArrayInternal_SwapItems_TESObjectCELL_8_Swap(void** a, void** b)
{
    void* temp = *a;
    *a = *b;
    *b = temp;
}

// @f4 0x1401e1070  shared/camera/TESCameraState.h:38
namespace ns_TESCameraState_Update {
struct TESCameraState
{
    virtual ~TESCameraState();

    void* owningCamera;
    long uiRefCount;
};

void TESCameraState_Update(TESCameraState*, TESCameraState** aspNextState)
{
    TESCameraState* state = *aspNextState;
    if (state)
    {
        *aspNextState = 0;
        if (_InterlockedDecrement(&state->uiRefCount) == 0)
            delete state;
    }
}
}   // namespace ns_TESCameraState_Update

// @f4 0x1429b2b40  shared/misc/LocalMap.cpp:54
namespace ns_init_BackgroundColor {
float powf_2(float, float, uint64_t, uint64_t);

extern float real_400ccccd;
extern float real_3f000000;
extern float BackgroundColor;
extern float BackgroundColor_g;
extern float BackgroundColor_b;

float init_BackgroundColor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const float value1 = real_400ccccd;
    const float value2 = real_3f000000;
    const float powf = powf_2(value2, value1, arg3, arg4);
    BackgroundColor = powf;
    BackgroundColor_g = powf;
    BackgroundColor_b = powf;
    return powf;
}
}   // namespace ns_init_BackgroundColor

// @f4 0x1429b2b80  bscore/bscoremath.h:47
namespace ns_init_DEG_15_LocalMap {
extern float DEG_1_LocalMap;
extern float real_41700000;
extern float DEG_15_LocalMap;

void init_DEG_15_LocalMap()
{
	DEG_15_LocalMap = real_41700000 * DEG_1_LocalMap;
}
}   // namespace ns_init_DEG_15_LocalMap

// @f4 0x1429b2ba0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_LocalMap {
extern float DEG_TO_RAD_LocalMap;
extern float DEG_1_LocalMap;

void init_DEG_1_LocalMap()
{
    DEG_1_LocalMap = DEG_TO_RAD_LocalMap;
}
}   // namespace ns_init_DEG_1_LocalMap

// @f4 0x1429b2bc0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_LocalMap[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_LocalMap()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_LocalMap, 0);
}

// @f4 0x1429b2c30  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_LocalMap {
extern float fHk2BSScaleSC_LocalMap;
extern float fBS2HkScaleSC_LocalMap;

float init_bhkConvert_fBS2HkScaleSC_LocalMap()
{
    fBS2HkScaleSC_LocalMap = 1.0f / fHk2BSScaleSC_LocalMap;
    return 1.0f / fHk2BSScaleSC_LocalMap;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_LocalMap

// @f4 0x1429b2c50  shared/misc/LocalMap.cpp:52
namespace ns_init_fLocalCameraFarPlane {
extern float fMapLocalHeight_G_uValue_str;
extern float fLocalCameraFarPlane;

void init_fLocalCameraFarPlane()
{
    fLocalCameraFarPlane = fMapLocalHeight_G_uValue_str;
}
}   // namespace ns_init_fLocalCameraFarPlane

// @f4 0x1429b2ce0  bspathfinding/MovementDefines.h:247
extern float DEG_15_LocalMap;
extern float fMaxAngleToConsiderForwardC_LocalMap;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_LocalMap()
{
    fMaxAngleToConsiderForwardC_LocalMap = DEG_15_LocalMap;
}

// @f4 0x1429b2d00  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_LocalMap {
extern float DEG_1_LocalMap;
extern float fSmallAngleS_LocalMap;

void init_Movement_Constants_fSmallAngleS_LocalMap()
{
    fSmallAngleS_LocalMap = DEG_1_LocalMap;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_LocalMap

// @f4 0x1429b2d20  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_LocalMap {
extern float DEG_1_LocalMap;
extern float fSmallAngleSpeedS_LocalMap;

void init_Movement_Constants_fSmallAngleSpeedS_LocalMap()
{
    fSmallAngleSpeedS_LocalMap = DEG_1_LocalMap;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_LocalMap

// @f4 0x1429b2da0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_LocalMap {
extern "C" float fBS2HkScaleSC_LocalMap;
extern "C" float vBS2HkScaleSC_LocalMap;
extern "C" float vBS2HkScaleSC_m128_f32_1_LocalMap;
extern "C" float vBS2HkScaleSC_m128_f32_2_LocalMap;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_LocalMap()
{
    float v = fBS2HkScaleSC_LocalMap;
    vBS2HkScaleSC_LocalMap = v;
    vBS2HkScaleSC_m128_f32_1_LocalMap = v;
    vBS2HkScaleSC_m128_f32_2_LocalMap = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_LocalMap

// @f4 0x1429b2dd0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_LocalMap {
extern "C" float fHk2BSScaleSC_LocalMap;
extern "C" float vHk2BSScaleSC_LocalMap;
extern "C" float vHk2BSScaleSC_m128_f32_1_LocalMap;
extern "C" float vHk2BSScaleSC_m128_f32_2_LocalMap;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_LocalMap()
{
    float v = fHk2BSScaleSC_LocalMap;
    vHk2BSScaleSC_LocalMap = v;
    vHk2BSScaleSC_m128_f32_1_LocalMap = v;
    vHk2BSScaleSC_m128_f32_2_LocalMap = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_LocalMap

// @f4 0x142b5ae00
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LocalMap {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LocalMap
