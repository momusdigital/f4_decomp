// Functions of shared/camera/CameraShake in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include <xmmintrin.h>
#include "shared/NiTObjectArray.h"
#include "types/NiTimeController.h"
#include "types/NiCamera.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiNode.h"

// @f4 0x14082dbe0  shared/camera/CameraShake.cpp:82
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_ShakeCamera {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arPointer) : m_pObject(arPointer.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiAVObject : public NiRefObject {
public:
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    uint64_t uiUnk28;   // 0x28
    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    uint64_t uiUnk40;   // 0x40
    uint64_t uiUnk48;   // 0x48
    uint64_t uiUnk50;   // 0x50
    uint64_t uiUnk58;   // 0x58
    NiPoint3 kLocalTranslate;   // 0x60
};


class NiNode : public NiAVObject {
public:
    uint64_t uiUnk70[22];         // 0x70
    NiTObjectArray<NiAVObject*> m_kChildren;   // 0x120
};

struct CameraShakeData {
    uint64_t uiUnk00;                 // 0x0
    uint64_t uiUnk08;                 // 0x8
    NiPointer<NiRefObject> spShake;   // 0x10
};

template <class T>
struct GlobalPtr {
    operator T*() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

extern CameraShakeData* BSTSingletonSDMBase_pinstanceS_ShakeData;
extern GlobalPtr<NiNode> Main_spWorldRoot;
extern float fCameraShakeMult;   // current shake strength
extern float fCameraShakeCurrentTime;   // current shake time
extern const float real_3f800000;   // 1.0f
extern SettingT<GameSettingCollection> fCameraShakeTime;
extern SettingT<GameSettingCollection> fCameraShakeMultMin;
extern SettingT<GameSettingCollection> fCameraShakeDistMin;
extern SettingT<GameSettingCollection> fCameraShakeDistFadeStart;
extern SettingT<GameSettingCollection> fCameraShakeDistFadeDelta;

// src: PC_PDB_2019 0x14082dbe0
void ShakeCamera(float afMult, const NiPoint3& arPos, float afDuration, float afDistanceMult)
{
    NiRefObject* pShake = BSTSingletonSDMBase_pinstanceS_ShakeData->spShake.m_pObject;
    if (pShake) {
        pShake->IncRefCount();
        if (afMult > 0.0f) {
            const NiAVObject* pCamera;
            if (Main_spWorldRoot->m_kChildren.m_usSize <= 0)
                pCamera = 0;
            else
                pCamera = Main_spWorldRoot->m_kChildren.m_pBase[0];
            const NiPoint3 kCameraPos = pCamera->kLocalTranslate;
            const float fDistance = (kCameraPos - arPos).Length();
            float fFadeStart = fCameraShakeDistFadeStart.uValue.f * afMult;
            float fFadeDelta = fCameraShakeDistFadeDelta.uValue.f * afMult;
            if (fFadeStart < fCameraShakeDistMin.uValue.f)
                fFadeStart = fCameraShakeDistMin.uValue.f;
            if (afDistanceMult != real_3f800000) {
                fFadeStart *= afDistanceMult;
                fFadeDelta *= afDistanceMult;
            }
            if (fDistance < fFadeDelta + fFadeStart) {
                if (fDistance > fFadeStart)
                    afMult *= real_3f800000 - (fDistance - fFadeStart) / fFadeDelta;
                if (afMult > real_3f800000)
                    afMult = real_3f800000;
                else if (afMult < fCameraShakeMultMin.uValue.f)
                    afMult = fCameraShakeMultMin.uValue.f;
                fCameraShakeMult = afMult;
                if (afDuration > 0.0f)
                    fCameraShakeCurrentTime = afDuration;
                else
                    fCameraShakeCurrentTime = fCameraShakeTime.uValue.f;
            }
        }
        pShake->DecRefCount();
    }
}
}   // namespace ns_ShakeCamera
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14082dd50  shared/camera/CameraShake.cpp:131
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_GetCameraShake {
#define NIPOINT4_SPECIAL_MEMBERS


class NiUpdateData {
  public:
    float fTime;
    NiCamera *pCamera;
    unsigned Flags, RenderObjects, FadeNodeDepth;
    NiUpdateData(float t) : fTime(t), pCamera(0), Flags(1), RenderObjects(0), FadeNodeDepth(0) {}
};

class NiAVObject : public NiRefObject {
  public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer *pExtra;
    NiNode *m_pkParent;
    NiTransform m_kLocal;
    void Update(NiUpdateData &arData);
};

struct ShakeAnimation {
    char animationState[16];
    NiPointer<NiAVObject> node;
};

template<int lane> static inline __m128 splat(__m128 v) {
    return _mm_shuffle_ps(v, v, _MM_SHUFFLE(lane, lane, lane, lane));
}

static inline __m128 axis(const NiMatrix3 &matrix, unsigned int index) {
    return _mm_load_ps(matrix.m_pEntry[index].m_pt);
}

static inline __m128 transformColumn(const NiMatrix3 &matrix, __m128 v) {
    const __m128 x = _mm_mul_ps(splat<0>(v), axis(matrix, 0));
    const __m128 y = _mm_mul_ps(splat<1>(v), axis(matrix, 1));
    const __m128 z = _mm_mul_ps(splat<2>(v), axis(matrix, 2));
    return _mm_add_ps(_mm_add_ps(x, y), z);
}

static inline NiMatrix3 multiply(const NiMatrix3 &left, const NiMatrix3 &right) {
    NiMatrix3 result;
    const __m128 basisX = axis(right, 0);
    const __m128 basisY = axis(right, 1);
    const __m128 basisZ = axis(right, 2);
    const __m128 rotatedX = transformColumn(left, basisX);
    const __m128 rotatedY = transformColumn(left, basisY);
    _mm_store_ps(result.m_pEntry[0].m_pt, rotatedX);
    _mm_store_ps(result.m_pEntry[1].m_pt, rotatedY);
    const __m128 rotatedZ = transformColumn(left, basisZ);
    _mm_store_ps(result.m_pEntry[2].m_pt, rotatedZ);
    return result;
}

extern ShakeAnimation *BSTSingletonSDMBase_pinstanceS_ShakeData;
extern float fCameraShakeMult, fCameraShakeCurrentTime, appTimer_fDelta, fCameraShakeFadeTime_uValue_str;

// src: PC_PDB_2019 0x14082dd50
float GetCameraShake(float afTime, NiMatrix3 &apReturnShake) {
    NiAVObject *node = BSTSingletonSDMBase_pinstanceS_ShakeData->node;
    if (node)
        node->IncRefCount();
    float strength;
    if (node && fCameraShakeMult != 0 && fCameraShakeCurrentTime != 0 && node->m_spControllers) {
        NiUpdateData UpdateData1(node->m_spControllers->m_fLoKeyTime);
        node->Update(UpdateData1);
        NiMatrix3 startRot;
        const NiMatrix3 &rotation = node->m_kLocal.m_Rotate;
        _mm_store_ps(startRot.m_pEntry[0].m_pt, _mm_load_ps(rotation.m_pEntry[0].m_pt));
        _mm_store_ps(startRot.m_pEntry[1].m_pt, _mm_load_ps(rotation.m_pEntry[1].m_pt));
        _mm_store_ps(startRot.m_pEntry[2].m_pt, _mm_load_ps(rotation.m_pEntry[2].m_pt));
        NiUpdateData UpdateData2(afTime);
        node->Update(UpdateData2);
        NiMatrix3 inverse;
        if (!startRot.Inverse(inverse)) {
            _mm_store_ps(inverse.m_pEntry[0].m_pt, _mm_setzero_ps());
            _mm_store_ps(inverse.m_pEntry[1].m_pt, _mm_setzero_ps());
            _mm_store_ps(inverse.m_pEntry[2].m_pt, _mm_setzero_ps());
        }
        const NiMatrix3 delta = multiply(inverse, rotation);

        // Q14: Write both leading X components before finishing the first column.
        const __m128 col1 = axis(delta, 1);
        const __m128 col2 = axis(delta, 2);
        _mm_store_ss(&apReturnShake.m_pEntry[0].v.x, axis(delta, 0));
        apReturnShake.m_pEntry[1].v.x = delta.m_pEntry[1].v.x;
        _mm_store_ss(&apReturnShake.m_pEntry[0].v.y, _mm_shuffle_ps(axis(delta, 0), axis(delta, 0), 0x55));
        _mm_store_ss(&apReturnShake.m_pEntry[0].v.z, _mm_shuffle_ps(axis(delta, 0), axis(delta, 0), 0xaa));
        _mm_store_ss(&apReturnShake.m_pEntry[0].v.w, _mm_shuffle_ps(axis(delta, 0), axis(delta, 0), 0xff));
        apReturnShake.m_pEntry[1].v.y = delta.m_pEntry[1].v.y;
        _mm_store_ss(&apReturnShake.m_pEntry[1].v.z, _mm_shuffle_ps(col1, col1, 0xaa));
        _mm_store_ss(&apReturnShake.m_pEntry[1].v.w, _mm_shuffle_ps(col1, col1, 0xff));
        apReturnShake.m_pEntry[2].v.x = delta.m_pEntry[2].v.x;
        _mm_store_ss(&apReturnShake.m_pEntry[2].v.y, _mm_shuffle_ps(col2, col2, 0x55));
        _mm_store_ss(&apReturnShake.m_pEntry[2].v.z, _mm_shuffle_ps(col2, col2, 0xaa));
        _mm_store_ss(&apReturnShake.m_pEntry[2].v.w, _mm_shuffle_ps(col2, col2, 0xff));

        fCameraShakeCurrentTime -= appTimer_fDelta;
        if (fCameraShakeCurrentTime >= 0) {
            strength =
                fCameraShakeCurrentTime < fCameraShakeFadeTime_uValue_str ? fCameraShakeCurrentTime * fCameraShakeMult / fCameraShakeFadeTime_uValue_str : fCameraShakeMult;
        } else {
            // Expiration and the missing animation case share the same reset.
            goto reset;
        }
    } else {
        if (fCameraShakeCurrentTime != 0 || fCameraShakeMult != 0) {
        reset:
            fCameraShakeCurrentTime = 0;
            fCameraShakeMult = 0;
        }
        strength = fCameraShakeMult;
    }
    if (node)
        node->DecRefCount();
    return strength;
}
}   // namespace ns_GetCameraShake
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
