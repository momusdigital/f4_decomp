// Functions of gamebryo/corelibs/nianimation/NiTransformController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include <float.h>
#include <math.h>
#include <cmath>
#include "NiPoint3.h"
#include "NiObjectNET.h"
#include "NiPointer.h"
#include "fields/NiTransformInterpolator.h"
#include "types/NiCamera.h"
#include "types/NiUpdateData.h"

// @f4 0x141c26390  gamebryo/corelibs/nianimation/NiTransformController.cpp:82
namespace ns_NiTransformController_Update {

// src: PC_PDB_2019 (class and member names)
class NiQuaternion {
public:
    void ToRotation(NiMatrix3& kRot) const;

    float m_fW, m_fX, m_fY, m_fZ;
};

// NiPoint3::ZERO, NiQuaternion::IDENTITY and the transform's invalid scale (unnamed data)
extern const NiPoint3 NiQuatTransform_INVALID_TRANSLATE;
extern const NiQuaternion NiQuatTransform_INVALID_ROTATE;
extern const float NiQuatTransform_INVALID_SCALE;
// NiTimeController's invalid time (unnamed data)
extern const float NiInterpController_INVALID_TIME;

// src: PC_PDB_2019 (class and member names)
class NiQuatTransform {
public:
    NiQuatTransform() : m_kTranslate(NiQuatTransform_INVALID_TRANSLATE), m_kRotate(NiQuatTransform_INVALID_ROTATE), m_fScale(NiQuatTransform_INVALID_SCALE) {}

    bool IsTranslateValid() const { return m_kTranslate.x != -FLT_MAX; }
    bool IsRotateValid() const { return m_kRotate.m_fX != -FLT_MAX; }
    bool IsScaleValid() const { return m_fScale != -FLT_MAX; }

    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
};

// src: PC_PDB_2019 (class and member names)
class NiAVObject {
public:
    void SetTranslate(const NiPoint3& kTranslate) { m_kLocal_Translate = kTranslate; }
    void SetScale(float fScale) { m_kLocal_fScale = fScale; }

    uint8_t unk00[0x30];
    NiMatrix3 m_kLocal_Rotate;
    NiPoint3 m_kLocal_Translate;
    float m_kLocal_fScale;
};

// src: PC_PDB_2019 (class and member names)


// src: PC_PDB_2019 (class name).  Reasoned: the transform Update is virtual slot 40, AlwaysUpdate slot 57.
class NiInterpolator {
public:
    virtual ~NiInterpolator();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue);   // slot 40
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void VirtualFunction45();
    virtual void VirtualFunction46();
    virtual void VirtualFunction47();
    virtual void VirtualFunction48();
    virtual void VirtualFunction49();
    virtual void VirtualFunction50();
    virtual void VirtualFunction51();
    virtual void VirtualFunction52();
    virtual void VirtualFunction53();
    virtual void VirtualFunction54();
    virtual void VirtualFunction55();
    virtual void VirtualFunction56();
    virtual bool AlwaysUpdate() const;   // slot 57
};


// src: PC_PDB_2019 (class and member names)
class NiTimeController {
public:
    virtual ~NiTimeController();

    bool GetManagerControlled() const { return (m_uFlags >> 5) & 1; }
    bool DontDoUpdate(float fTime);

    uint8_t unk08[0x10 - 0x08];
    uint16_t m_uFlags;
    uint8_t unk12[0x30 - 0x12];
    float m_fScaledTime;
    uint8_t unk34[0x38 - 0x34];
    NiObjectNET* m_pkTarget;
};

// src: PC_PDB_2019 (class name)
class NiSingleInterpController : public NiTimeController {
public:
    uint8_t unk40[0x48 - 0x40];
    NiPointer<NiInterpolator> m_spInterpolator;
};

// src: PC_PDB_2019 (class and member names)
class NiTransformController : public NiSingleInterpController {
public:
    virtual void Update(NiUpdateData& kUpdateData);
};

// src: PC_PDB_2019 0x141c26390
void NiTransformController::Update(NiUpdateData& UpdateData)
{
    if (GetManagerControlled()) {
        m_fScaledTime = NiInterpController_INVALID_TIME;
    } else if (DontDoUpdate(UpdateData.fTime) && (!m_spInterpolator || !m_spInterpolator->AlwaysUpdate())) {
        return;
    }

    if (m_spInterpolator && m_pkTarget) {
        NiQuatTransform kTransform;
        if (m_spInterpolator->Update(m_fScaledTime, m_pkTarget, kTransform)) {
            UpdateData.Flags |= 0x100000;
            NiAVObject* pkTarget = reinterpret_cast<NiAVObject*>(m_pkTarget);
            if (kTransform.IsTranslateValid()) {
                pkTarget->SetTranslate(kTransform.m_kTranslate);
            }
            if (kTransform.IsRotateValid()) {
                kTransform.m_kRotate.ToRotation(pkTarget->m_kLocal_Rotate);
            }
            if (kTransform.IsScaleValid()) {
                pkTarget->SetScale(fabsf(kTransform.m_fScale));
            }
        }
    }
}
}   // namespace ns_NiTransformController_Update

// @f4 0x141c26cf0  gamebryo/corelibs/nianimation/NiTransformInterpolator.inl:175
extern float real_ff7fffff;
extern void NiTransformData_ReplaceRotAnim(uint64_t, uint64_t, uint64_t, uint64_t);
extern void NiTransformData_ReplacePosAnim(uint64_t, uint64_t, uint64_t, uint64_t);
extern void NiTransformData_ReplaceScaleAnim(uint64_t, uint64_t, uint64_t, uint64_t);

void NiTransformInterpolator_SetPoseValue(int64_t self,float *kPoseValue)
{
  float value1;
  float value2;

  value1 = real_ff7fffff;
  if (real_ff7fffff != kPoseValue[4]) {
    ((fields::NiTransformInterpolator *)self)->m_kTransformValue_m_kRotate_m_fW = kPoseValue[3];
    ((fields::NiTransformInterpolator *)self)->m_kTransformValue_m_kRotate_m_fX = kPoseValue[4];
    ((fields::NiTransformInterpolator *)self)->m_kTransformValue_m_kRotate_m_fY = kPoseValue[5];
    ((fields::NiTransformInterpolator *)self)->m_kTransformValue_m_kRotate_m_fZ = kPoseValue[6];
    if (*(int64_t *)&((fields::NiTransformInterpolator *)self)->m_spData_m_pObject != 0) {
      NiTransformData_ReplaceRotAnim((uint64_t)(*(int64_t *)&((fields::NiTransformInterpolator *)self)->m_spData_m_pObject), (uint64_t)(0), (uint64_t)(0), (uint64_t)(0));
    }
  }
  if (kPoseValue[7] != value1) {
    ((fields::NiTransformInterpolator *)self)->m_kTransformValue_m_fScale = kPoseValue[7];
    if (*(int64_t *)&((fields::NiTransformInterpolator *)self)->m_spData_m_pObject != 0) {
      NiTransformData_ReplaceScaleAnim((uint64_t)(*(int64_t *)&((fields::NiTransformInterpolator *)self)->m_spData_m_pObject), (uint64_t)(0), (uint64_t)(0), (uint64_t)(0));
    }
  }
  if (*kPoseValue != value1) {
    value1 = kPoseValue[1];
    value2 = kPoseValue[2];
    ((fields::NiTransformInterpolator *)self)->m_kTransformValue_m_kTranslate_x = *kPoseValue;
    ((fields::NiTransformInterpolator *)self)->m_kTransformValue_m_kTranslate_y = value1;
    ((fields::NiTransformInterpolator *)self)->m_kTransformValue_m_kTranslate_z = value2;
    if (*(int64_t *)&((fields::NiTransformInterpolator *)self)->m_spData_m_pObject != 0) {
      NiTransformData_ReplacePosAnim((uint64_t)(*(int64_t *)&((fields::NiTransformInterpolator *)self)->m_spData_m_pObject), (uint64_t)(0), (uint64_t)(0), (uint64_t)(0));
    }
  }
  return;
}

// @f4 0x142af0ce0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiTransformController;

void init_ISQRT_ADDITIVE_CONSTANT_NiTransformController()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiTransformController = result;
}

// @f4 0x142af0d00  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiTransformController;

void init_ISQRT_FACTOR_NiTransformController()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiTransformController = result;
}
