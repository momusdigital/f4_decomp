// Functions of gamebryo/corelibs/nimain/NiCullingProcess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <cmath>
#include <math.h>
#include "types/NiCamera.h"
#include "types/NiVisibleArray.h"

// @f4 0x141bc4ce0  gamebryo/corelibs/nimain/NiCullingProcess.cpp:159
namespace ns_NiCullingProcess_DoCulling {
struct NiPlane {
    NiPoint3 normal;
    float constant;
};

struct NiBound {
    NiPoint3 center;
    union {
        float radius;
        int32_t radiusBits;
    };
};

class NiCullingProcess;

struct NiFrustumPlanes {
    const NiPlane& GetPlane(uint32_t index) const { return planes[index]; }
    uint32_t GetActivePlanes() const { return activePlanes; }
    void SetActivePlanes(uint32_t planesMask) { activePlanes = planesMask; }
    bool IsPlaneActive(uint32_t index) const { return (activePlanes & (1 << index)) != 0; }
    void DisablePlane(uint32_t index) { activePlanes &= ~(1 << index); }

    NiPlane planes[6];
    uint32_t activePlanes;
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess& process);

    const NiBound& GetWorldBound() const { return *reinterpret_cast<const NiBound*>(reinterpret_cast<const uint8_t*>(this) + 0xb0); }
    uint64_t& GetFlags() { return *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(this) + 0x108); }
};

// src: RTTI
class NiCullingProcess {
public:
    void DoCulling(NiAVObject* object);

    // The byte at +0x11d asks the process to mirror the visibility result in the object flags.
    bool TracksVisibility() const { return *(reinterpret_cast<const uint8_t*>(this) + 0x11d) != 0; }

    const void* const* vtable;
    void* unk08;
    NiVisibleArray* m_pkVisibleSet;
    NiCamera* m_pkCamera;
    void* unk20;
    void* unk28;
    void* unk30;
    uint32_t unk38;
    NiFrustumPlanes frustumPlanes;
};

void NiCullingProcess::DoCulling(NiAVObject* apObject) {
    const NiBound& bound = apObject->GetWorldBound();
    if (bound.radiusBits == 0)
        return;
    uint32_t savedPlanes = frustumPlanes.GetActivePlanes();
    uint32_t i;
    for (i = 0; i < 6; ++i) {
        if (frustumPlanes.IsPlaneActive(i)) {
            const NiPlane& plane = frustumPlanes.GetPlane(i);
            float distance = plane.normal.x * bound.center.x + plane.normal.y * bound.center.y + plane.normal.z * bound.center.z - plane.constant;
            if (distance <= -bound.radius)
                break;
            if (distance >= bound.radius)
                frustumPlanes.DisablePlane(i);
        }
    }
    if (i == 6) {
        apObject->OnVisible(*this);
        if (TracksVisibility())
            apObject->GetFlags() |= 0x40000000000ULL;
    } else if (TracksVisibility()) {
        apObject->GetFlags() &= ~0x40000000000ULL;
    }
    frustumPlanes.SetActivePlanes(savedPlanes);
}
}   // namespace ns_NiCullingProcess_DoCulling

// @f4 0x142aef630  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiCullingProcess;

void init_ISQRT_ADDITIVE_CONSTANT_NiCullingProcess()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiCullingProcess = result;
}

// @f4 0x142aef650  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiCullingProcess;

void init_ISQRT_FACTOR_NiCullingProcess()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiCullingProcess = result;
}
