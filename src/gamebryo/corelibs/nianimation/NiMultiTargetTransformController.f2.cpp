// Functions of gamebryo/corelibs/nianimation/NiMultiTargetTransformController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include <float.h>
#include <math.h>
#include <cmath>
#include "NiObjectNET.h"
#include "types/NiCamera.h"
#include "types/NiUpdateData.h"
#include "types/NiInterpolator.h"
#include "types/NiBlendTransformInterpolator.h"
#include "NiAVObject.h"

// @f4 0x141c1c5f0  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.cpp:45
namespace ns_NiMultiTargetTransformController_Update {
// src: PC_PDB_2019 (class names)
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt)
    {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        return *this;
    }

    float x, y, z;
};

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
    bool GetSelectiveUpdate() const { return (m_uFlags >> 1) & 1; }

    void SetTranslate(const NiPoint3& kTranslate) { m_kLocal_Translate = kTranslate; }
    void SetScale(float fScale) { m_kLocal_fScale = fScale; }

    uint8_t unk00[0x30];
    NiMatrix3 m_kLocal_Rotate;
    NiPoint3 m_kLocal_Translate;
    float m_kLocal_fScale;
    uint8_t unk70[0x108 - 0x70];
    uint64_t m_uFlags;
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

// src: PC_PDB_2019 (class name)
class NiBlendTransformInterpolator : public NiInterpolator {
public:
    uint8_t unk08[0x48 - 0x08];
};

// src: PC_PDB_2019 (class and member names)
class NiTimeController {
public:
    virtual ~NiTimeController();

    bool GetActive() const { return (m_uFlags >> 3) & 1; }

    uint8_t unk08[0x10 - 0x08];
    uint16_t m_uFlags;
    uint8_t unk12[0x48 - 0x12];
};

// src: PC_PDB_2019 (class and member names)
class NiMultiTargetTransformController : public NiTimeController {
public:
    virtual void Update(NiUpdateData& kUpdateData);

    NiBlendTransformInterpolator* m_pkBlendInterps;
    NiAVObject** m_ppkTargets;
    unsigned short m_usNumInterps;
};

// src: PC_PDB_2019 0x141c1c5f0
void NiMultiTargetTransformController::Update(NiUpdateData& UpdateData)
{
    if (!GetActive()) {
        return;
    }

    NiQuatTransform kTransform;
    for (int us = 0; us < m_usNumInterps; us++) {
        NiAVObject* pkTarget = m_ppkTargets[us];
        if (pkTarget && pkTarget->GetSelectiveUpdate()) {
            if (m_pkBlendInterps[us].Update(UpdateData.fTime, reinterpret_cast<NiObjectNET*>(pkTarget), kTransform)) {
                UpdateData.Flags |= 0x100000;
                if (kTransform.IsTranslateValid()) {
                    m_ppkTargets[us]->SetTranslate(kTransform.m_kTranslate);
                }
                if (kTransform.IsRotateValid()) {
                    kTransform.m_kRotate.ToRotation(m_ppkTargets[us]->m_kLocal_Rotate);
                }
                if (kTransform.IsScaleValid()) {
                    m_ppkTargets[us]->SetScale(fabsf(kTransform.m_fScale));
                }
            }
        }
    }
}
}   // namespace ns_NiMultiTargetTransformController_Update

// @f4 0x141c1c920  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.cpp:129
namespace ns_NiMultiTargetTransformController_ResetTimeExtrema {


// src: PC_PDB_2019 (class name)
class NiTimeController {
public:
    virtual ~NiTimeController();

    bool GetManagerControlled() const { return (m_uFlags >> 5) & 1; }

    uint8_t unk08[0x10 - 0x08];
    uint16_t m_uFlags;
    uint8_t unk12[0x1c - 0x12];
    float m_fLoKeyTime;
    float m_fHiKeyTime;
};

// src: PC_PDB_2019 (class name)
class NiInterpController : public NiTimeController {
public:
    virtual void ResetTimeExtrema();
};


// src: PC_PDB_2019 (class name)
class NiMultiTargetTransformController : public NiInterpController {
public:
    virtual void ResetTimeExtrema();

    uint8_t unk28[0x48 - 0x28];
    NiBlendTransformInterpolator* m_pkBlendInterps;
    NiAVObject** m_ppkTargets;
    unsigned short m_usNumInterps;
};

extern const float real_7f7fffff;   // NI_INFINITY

// src: PC_PDB_2019 0x141c1c920
void NiMultiTargetTransformController::ResetTimeExtrema()
{
    if (GetManagerControlled()) {
        return;
    }
    m_fLoKeyTime = 3.402823466e+38F;
    m_fHiKeyTime = -3.402823466e+38F;
    for (unsigned short us = 0; us < m_usNumInterps; us++) {
        float fHi = -3.402823466e+38F;
        float fLo = real_7f7fffff;
        m_pkBlendInterps[us].GetActiveTimeRange(fLo, fHi, true);
        if (fLo < m_fLoKeyTime) {
            m_fLoKeyTime = fLo;
        }
        if (fHi > m_fHiKeyTime) {
            m_fHiKeyTime = fHi;
        }
    }
    if (m_fLoKeyTime == 3.402823466e+38F && m_fHiKeyTime == -3.402823466e+38F) {
        NiInterpController::ResetTimeExtrema();
    }
}
}   // namespace ns_NiMultiTargetTransformController_ResetTimeExtrema

// @f4 0x142af09d0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiMultiTargetTransformController;

void init_ISQRT_ADDITIVE_CONSTANT_NiMultiTargetTransformController()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiMultiTargetTransformController = result;
}

// @f4 0x142af09f0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiMultiTargetTransformController;

void init_ISQRT_FACTOR_NiMultiTargetTransformController()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiMultiTargetTransformController = result;
}
