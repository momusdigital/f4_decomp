#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiExtraData.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "TESObjectREFR.h"

#include <xmmintrin.h>
#include "NiObjectNET.h"
#include "NiPointer.h"
#include "types/NiRTTI.h"
#include "types/BSXFlags.h"

namespace DirectX {
struct XMVECTORF32 { __m128 v; };
struct XMVECTORI32 { __m128 v; };
extern const XMVECTORF32 g_XMOne, g_XMIdentityR3;
extern const XMVECTORI32 g_XMMaskW, g_XMMask3;
}

static __forceinline __m128 TransformDirection(__m128 translation, __m128 x, __m128 y,
                                               __m128 z) {
    // Weight the rotation rows by the three translation components.
    translation =
        _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0xaa), z),
                   _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0), x),
                              _mm_mul_ps(_mm_shuffle_ps(translation, translation, 0x55), y)));
    return translation;
}
static __forceinline void InvertTransform(const NiTransform &source, NiTransform &dest) {
    __m128 x = _mm_load_ps(source.m_Rotate.m_pEntry[0].m_pt);
    __m128 y = _mm_load_ps(source.m_Rotate.m_pEntry[1].m_pt);
    __m128 z = _mm_load_ps(source.m_Rotate.m_pEntry[2].m_pt);
    __m128 w = DirectX::g_XMIdentityR3.v;
    const __m128 xy = _mm_shuffle_ps(x, y, 0x44);
    const __m128 xyHigh = _mm_shuffle_ps(x, y, 0xee);
    const __m128 zw = _mm_shuffle_ps(z, w, 0x44);
    __m128 translation = _mm_load_ps(&source.m_Translate.x);
    x = _mm_shuffle_ps(xy, zw, 0x88);
    y = _mm_shuffle_ps(xy, zw, 0xdd);
    const __m128 zwHigh = _mm_shuffle_ps(z, w, 0xee);
    z = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
    __m128 scale =
        _mm_div_ps(DirectX::g_XMOne.v, _mm_shuffle_ps(translation, translation, 0xff));
    translation = _mm_sub_ps(_mm_setzero_ps(), translation);
    __m128 inv = _mm_mul_ps(TransformDirection(translation, x, y, z), scale);
    // Store the reciprocal scale in the W component.
    inv = _mm_shuffle_ps(inv, inv, 0x27);
    inv = _mm_move_ss(inv, scale);
    inv = _mm_shuffle_ps(inv, inv, 0x27);
    _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, x);
    _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, y);
    _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, z);
    _mm_store_ps(&dest.m_Translate.x, inv);
}

struct TransformRows {
    __m128 row0, row1, row2, location;

    __forceinline NiTransform ToTransform() const {
        NiTransform result;
        result.m_fScale = 1.0f;
        _mm_store_ps(result.m_Rotate.m_pEntry[0].m_pt, row0);
        _mm_store_ps(result.m_Rotate.m_pEntry[1].m_pt, row1);
        _mm_store_ps(result.m_Rotate.m_pEntry[2].m_pt, row2);
        _mm_store_ps(&result.m_Translate.x, location);
        return result;
    }
};

static inline NiTransform ComposeTransforms(const NiTransform& left, const NiTransform& right) {
    const __m128 x = _mm_load_ps(left.m_Rotate.m_pEntry[0].m_pt);
    const __m128 y = _mm_load_ps(left.m_Rotate.m_pEntry[1].m_pt);
    const __m128 z = _mm_load_ps(left.m_Rotate.m_pEntry[2].m_pt);
    __m128 row0 = TransformDirection(_mm_load_ps(right.m_Rotate.m_pEntry[0].m_pt), x, y, z);
    __m128 row1 = TransformDirection(_mm_load_ps(right.m_Rotate.m_pEntry[1].m_pt), x, y, z);
    __m128 row2 = TransformDirection(_mm_load_ps(right.m_Rotate.m_pEntry[2].m_pt), x, y, z);
    __m128 origin = _mm_load_ps(&left.m_Translate.x);
    __m128 child = _mm_load_ps(&right.m_Translate.x);
    __m128 rotated = TransformDirection(child, x, y, z);
    __m128 packed = _mm_or_ps(_mm_and_ps(rotated, DirectX::g_XMMask3.v), _mm_and_ps(child, DirectX::g_XMMaskW.v));
    __m128 location = _mm_add_ps(_mm_mul_ps(packed, _mm_shuffle_ps(origin, origin, 0xff)), _mm_and_ps(origin, DirectX::g_XMMask3.v));
    TransformRows rows = {row0, row1, row2, location};
    return rows.ToTransform();
}

static inline void CopyRotation(NiMatrix3& dst, const NiMatrix3& src) {
    for (int i = 0; i < 3; ++i) {
        NiPoint4& row = dst.m_pEntry[i];
        const NiPoint4& from = src.m_pEntry[i];
        row.v.x = from.v.x;
        row.v.y = from.v.y;
        row.v.z = from.v.z;
        row.v.w = from.v.w;
    }
}

static inline void CopyTransform(NiTransform& dst, const NiTransform& src) {
    CopyRotation(dst.m_Rotate, src.m_Rotate);
    dst.m_Translate = src.m_Translate;
    dst.m_fScale = src.m_fScale;
}

static inline void CopyLocalTransform(NiTransform& dst, const NiTransform& src) {
    _mm_store_ps(dst.m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt));
    _mm_store_ps(dst.m_Rotate.m_pEntry[1].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt));
    _mm_store_ps(dst.m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt));
    _mm_store_ps(&dst.m_Translate.x, _mm_load_ps(&src.m_Translate.x));
}

class NiAVObject : public NiObjectNET {
public:
    NiTransform m_LocalTransform;
    NiTransform m_WorldTransform;
};


struct ControllerMethods {
    void* streamAndPlaybackMethods[43];
    void (*SetTarget)(class BSAttachRefController*, NiObjectNET*);
};
class BSAttachRefController {
public:
    ControllerMethods* methods;
    unsigned char controllerAndOffset[0x90];
    NiAVObject* pParent;
};
struct LOADED_REF_DATA {
    unsigned char loadedCellAndWater[0x20];
    unsigned short flags;
};
struct ReferenceMethods {
    void* formAndRefMethods[105];
    void (*GetAngle)(TESObjectREFR*, NiPoint3&);
    void (*GetPosition)(TESObjectREFR*, NiPoint3&);
    void* sceneMethods[33];
    NiAVObject* (*Get3D)(TESObjectREFR*);
    static const ReferenceMethods& of(TESObjectREFR& ref) {
        return **reinterpret_cast<const ReferenceMethods* const*>(&ref);
    }
};
struct CreateFlags { CreateFlags() {} };
struct MarkDynamicBodies {};
extern const NiRTTI BSAttachRefController_ms_RTTI;
extern BSFixedString BSXFlags_TagS;
extern BSAttachRefController* NiObjectNET_GetController(const NiObjectNET*, const NiRTTI*); // This controller search always supplies the attach-controller type.
extern void* operator_new(size_t);
extern BSAttachRefController* BSAttachRefController_ctor(void*);
extern void BSAttachRefController_SetParent(BSAttachRefController*, TESObjectREFR&, NiAVObject*);
extern bool ExtraDataList_GetAttachNodeInitialTransform(const ExtraDataList*, NiTransform&);
extern void ExtraDataList_SetAttachNodeInitialTransform(ExtraDataList*, const NiTransform&);
extern bool TESObjectREFR_IsMarker(const TESObjectREFR*);
extern void BSAttachRefController_SetOffset(BSAttachRefController*, const NiTransform&);
extern void TESObjectCELL_QueueAnimatedRefOperation(TESObjectREFR*, bool);
extern NiExtraData* NiObjectNET_GetExtraData(const NiObjectNET*, const BSFixedString&);
extern bool NiObjectNET_RemoveExtraData(NiObjectNET*, const BSFixedString&);
// The new extra data comes back as the flags object in both branches.
extern BSXFlags* NiObjectNET_GetOrCreateExtraData_lambda_24564d09(NiObjectNET*, const BSFixedString&, const CreateFlags&);
// The traversal passes a stateless visitor to each child and returns its status.
extern int BSVisit_TraverseScenegraphNPCollision_lambda_4361ad20(NiAVObject*, const MarkDynamicBodies&);

// src: PC_PDB_2019 0x140483d80
void CreateAttachRefController(TESObjectREFR& arParent, NiAVObject* apParent3D, TESObjectREFR& arChild) {
    NiAVObject* child = ReferenceMethods::of(arChild).Get3D(&arChild);
    if (!apParent3D || !child)
        return;
    BSAttachRefController* controller = NiObjectNET_GetController(child, &BSAttachRefController_ms_RTTI);
    if (controller) {
        if (controller->pParent == apParent3D)
            return;
    } else {
        void* storage = operator_new(sizeof(BSAttachRefController));
        controller = storage ? BSAttachRefController_ctor(storage) : 0;
    }
    controller->methods->SetTarget(controller, child);
    BSAttachRefController_SetParent(controller, arParent, apParent3D);
    NiTransform transform;
    NiTransform initialtransform;
    initialtransform.m_fScale = 1.0f;
    if (!ExtraDataList_GetAttachNodeInitialTransform(arParent.spExtraList.pPtr, initialtransform)) {
        CopyTransform(initialtransform, apParent3D->m_WorldTransform);
        ExtraDataList_SetAttachNodeInitialTransform(arParent.spExtraList.pPtr, initialtransform);
    }
    transform.m_fScale = 1.0f;
    CopyLocalTransform(transform, child->m_LocalTransform);
    if (TESObjectREFR_IsMarker(&arChild)) {
        NiPoint3 childangle, childloc;
        ReferenceMethods::of(arChild).GetAngle(&arChild, childangle);
        ReferenceMethods::of(arChild).GetPosition(&arChild, childloc);
        NiMatrix3 rot;
        rot.FromEulerAnglesXYZ(childangle.x, childangle.y, childangle.z);
        CopyRotation(transform.m_Rotate, rot);
        transform.m_Translate = childloc;
    }
    NiTransform invert;
    invert.m_fScale = 1.0f;
    InvertTransform(initialtransform, invert);
    BSAttachRefController_SetOffset(controller, ComposeTransforms(invert, transform));
    TESObjectCELL_QueueAnimatedRefOperation(&arChild, true);
    NiPointer<BSXFlags> flags = static_cast<BSXFlags*>(NiObjectNET_GetExtraData(child, BSXFlags_TagS));
    if (flags) {
        NiPointer<BSXFlags> oldFlags(flags);
        NiObjectNET_RemoveExtraData(child, BSXFlags_TagS);
        flags = NiObjectNET_GetOrCreateExtraData_lambda_24564d09(child, BSXFlags_TagS, CreateFlags());
        flags->m_iValue = oldFlags->m_iValue | 0x100;
    } else {
        flags = NiObjectNET_GetOrCreateExtraData_lambda_24564d09(child, BSXFlags_TagS, CreateFlags());
        flags->m_iValue |= 0x100;
    }
    if (arChild.pLoadedData)
        arChild.pLoadedData->flags |= 0x2000;
    if (TESObjectREFR_IsMarker(&arChild) && arParent.pLoadedData)
        arParent.pLoadedData->flags |= 0x100;
    BSVisit_TraverseScenegraphNPCollision_lambda_4361ad20(ReferenceMethods::of(arParent).Get3D(&arParent), MarkDynamicBodies());
}
