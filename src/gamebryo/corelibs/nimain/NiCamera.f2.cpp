// Functions of gamebryo/corelibs/nimain/NiCamera in the original source (src: PDB 1.10.155).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <cmath>
#include <math.h>
#include "NiExtraData.h"
#include "BSFixedString.h"
#include "NiObjectNET.h"
#include "types/NiCloningProcess.h"
#include "types/NiAlphaProperty.h"
#include "types/NiRTTI.h"
#include "types/NiStream.h"
#include "types/NiObjectGroup.h"
#include "types/NiControllerManager.h"
#include "types/NiCullingProcess.h"

// @f4 0x141bac250  gamebryo/corelibs/nimain/NiCamera.cpp:999
// src: FO3 base-plus-float equality reference; target helper and eleven scalar comparison offsets/order recovered independently.
struct Object{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;float field160;float field164;float field168;float field16c;float field170;float field174;float field178;float field17c;float field180;float field184;float field188;float field18c;float field190;float field194;bool NiAVObject_IsEqual(Object*);bool NiCamera_IsEqual(Object*);};
bool Object::NiCamera_IsEqual(Object* pkObject){if(!NiAVObject_IsEqual(pkObject))return false;if(field160==pkObject->field160&&field164==pkObject->field164&&field168==pkObject->field168&&field16c==pkObject->field16c&&field170==pkObject->field170&&field174==pkObject->field174&&field184==pkObject->field184&&field188==pkObject->field188&&field18c==pkObject->field18c&&field190==pkObject->field190&&field194==pkObject->field194)return true;return false;}

// @f4 0x141bac740  gamebryo/corelibs/nimain/NiCamera.cpp:149
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

class NiNode;
class NiTimeController;
class PerformOpFunc;

// Four-float row of the engine's rotation matrix; copies go through Set.
class NiPoint4
{
public:
    void Set(float fX, float fY, float fZ, float fW) { x = fX; y = fY; z = fZ; w = fW; }
    NiPoint4& operator=(const NiPoint4& pt) { Set(pt.x, pt.y, pt.z, pt.w); return *this; }

    float x;
    float y;
    float z;
    float w;
};

// Rotation matrix: three NiPoint4 rows (w unused).
class NiMatrix3
{
public:
    NiMatrix3(const NiPoint3& col0, const NiPoint3& col1, const NiPoint3& col2)
    {
        m_pEntry[0].Set(col0.x, col0.y, col0.z, 0.0f);
        m_pEntry[1].Set(col1.x, col1.y, col1.z, 0.0f);
        m_pEntry[2].Set(col2.x, col2.y, col2.z, 0.0f);
    }

    NiMatrix3 TransposeTimes(const NiMatrix3& mat) const;

    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiUpdateData
{
public:
    NiUpdateData() : m_fTime(0.0f), m_pkCamera(0), m_uiFlags(0), m_uiRenderObjects(0), m_uiFadeNodeDepth(0) {}

    float m_fTime;
    class NiCamera* m_pkCamera;
    unsigned int m_uiFlags;
    unsigned int m_uiRenderObjects;
    unsigned int m_uiFadeNodeDepth;
};


class NiAVObject : public NiObjectNET
{
public:
    virtual void UpdateControllers(NiUpdateData& kData);
    virtual void PerformOp(PerformOpFunc& kOperation);
    virtual void AttachProperty(NiAlphaProperty* pkProperty);
    virtual void SetMaterialNeedsUpdate(bool bNeedsUpdate);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool bFlag);
    virtual void SetAppCulled(bool bAppCulled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& kName);
    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid);
    virtual void UpdateDownwardPass(NiUpdateData& kData, unsigned int uiFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& kData, unsigned int uiFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& kData, unsigned int uiFlags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* pkData);

    const NiMatrix3& GetWorldRotate() const { return m_kWorld.m_Rotate; }

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

class NiNode : public NiAVObject
{
};

class NiCamera : public NiAVObject
{
public:
    bool LookAtWorldPoint(const NiPoint3& kWorldPt, const NiPoint3& kWorldUp);
};

// src: PC_PDB_2019 0x141bac740
// src: Gamebryo 2.6 NiCamera.cpp (NiCamera::LookAtWorldPoint)
bool NiCamera::LookAtWorldPoint(const NiPoint3& kWorldPt, const NiPoint3& kWorldUp)
{
    NiPoint3 kDir = m_kWorld.m_Translate - kWorldPt;
    if (kDir.x * kDir.x + kDir.y * kDir.y + kDir.z * kDir.z < 1e-10f)
        return false;
    kDir.Unitize();

    NiPoint3 kRight(kWorldUp.y * kDir.z - kWorldUp.z * kDir.y,
                    kWorldUp.z * kDir.x - kWorldUp.x * kDir.z,
                    kWorldUp.x * kDir.y - kWorldUp.y * kDir.x);
    kRight.Unitize();
    if (kRight.x * kRight.x + kRight.y * kRight.y + kRight.z * kRight.z < 0.5f)
        return false;

    NiPoint3 kUp(kDir.y * kRight.z - kDir.z * kRight.y,
                 kDir.z * kRight.x - kDir.x * kRight.z,
                 kDir.x * kRight.y - kDir.y * kRight.x);
    kUp.Unitize();
    if (kUp.x * kUp.x + kUp.y * kUp.y + kUp.z * kUp.z < 0.5f)
        return false;

    NiMatrix3 kRot(-kDir, kUp, kRight);

    NiNode* pkParent = m_pkParent;
    if (pkParent)
        kRot = pkParent->GetWorldRotate().TransposeTimes(kRot);

    m_kLocal.m_Rotate = kRot;

    NiUpdateData UpdateData;
    UpdateWorldData(&UpdateData);
    UpdateWorldBound();
    return true;
}
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141bace50  gamebryo/corelibs/nimain/NiCamera.cpp:255
struct CameraPoint {
    float x, y, z;

    CameraPoint(float xx, float yy, float zz) : x(xx), y(yy), z(zz) {}
    CameraPoint() {}
    CameraPoint operator+(const CameraPoint& p) const {
        return CameraPoint(x + p.x, y + p.y, z + p.z);
    }
    CameraPoint operator-(const CameraPoint& p) const {
        return CameraPoint(x - p.x, y - p.y, z - p.z);
    }
    CameraPoint& operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
    float dot(const CameraPoint& p) const {
        return x * p.x + y * p.y + z * p.z;
    }
};

struct CameraRow {
    float value[4];

    void direction(CameraPoint& p) const {
        p.x = value[0];
        p.y = value[1];
        p.z = value[2];
    }

    float evaluate(const CameraPoint& point) const {
        return value[0] * point.x + value[1] * point.y +
               value[2] * point.z + value[3];
    }
};

struct NiBound {
    CameraPoint m_kCenter;
    float m_fRadius;
};

struct CameraProjection {
    unsigned char sceneObject[0x70];
    CameraRow forward, up, right;
    CameraPoint translation;
    unsigned char sceneState[0x120 - 0xac];
    CameraRow matrix[4];
    float left, rightEdge, top, bottom, nearDepth, farDepth;
    bool orthographic;
};

void NiCamera_ScreenSpaceBoundBound(const CameraProjection& camera, const NiBound& kSBound,
                   CameraPoint& kMinBound, CameraPoint& kMaxBound, float fZeroTolerance)
{
    const float radius = kSBound.m_fRadius;
    const CameraPoint center = kSBound.m_kCenter;
    const CameraPoint delta = center - camera.translation;
    const float nearDepth = camera.nearDepth;
    const float reciprocal = 1.0f / (camera.farDepth - nearDepth);
    CameraPoint forward;
    camera.forward.direction(forward);
    const float depth = delta.dot(forward) - nearDepth;
    if (camera.orthographic) {
        kMinBound.z = 0.0f;
        kMaxBound.z = 0.0f;
    } else {
        kMinBound.z = (depth - radius) * reciprocal;
        kMaxBound.z = (depth + radius) * reciprocal;
    }

    auto clip = [](float& low, float& high, float minimum) {
        if (low < minimum) {
            low = minimum;
            if (high < minimum)
                high = minimum;
            else if (high > 1.0f)
                high = 1.0f;
        } else if (high > 1.0f) {
            high = 1.0f;
            if (low > 1.0f)
                low = 1.0f;
        }
    };
    auto project = [&](const CameraPoint& point, unsigned row, float& screen) {
        float w = camera.matrix[3].evaluate(point);
        if (w > fZeroTolerance) {
            screen = camera.matrix[row].evaluate(point) / w;
            return true;
        }
        return false;
    };
    CameraPoint horizontal;
    camera.right.direction(horizontal);
    horizontal *= radius;
    if (project(center - horizontal, 0, kMinBound.x) &&
        project(center + horizontal, 0, kMaxBound.x)) {
        CameraPoint vertical;
        camera.up.direction(vertical);
        vertical *= radius;
        if (project(center - vertical, 1, kMinBound.y) &&
            project(center + vertical, 1, kMaxBound.y)) {
            clip(kMinBound.x, kMaxBound.x, -1.0f);
            clip(kMinBound.y, kMaxBound.y, -1.0f);
            clip(kMinBound.z, kMaxBound.z, 0.0f);
            return;
        }
    }
    kMinBound.x = kMinBound.y = -1.0f;
    kMaxBound.y = kMaxBound.x = 1.0f;
    clip(kMinBound.z, kMaxBound.z, 0.0f);
}

// @f4 0x142aef060  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern float real_3f758559;
extern float real_3f800a31;
extern float ISQRT_ADDITIVE_CONSTANT_NiCamera;

// Stores the factor globals' ratio, scaled by the square root of the first.
void init_ISQRT_ADDITIVE_CONSTANT_NiCamera()
{
    float divisor = real_3f758559;
    float factor = real_3f800a31;
    ISQRT_ADDITIVE_CONSTANT_NiCamera = factor / sqrtf(divisor);
}

// @f4 0x142aef080  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiCamera;

void init_ISQRT_FACTOR_NiCamera()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiCamera = result;
}
