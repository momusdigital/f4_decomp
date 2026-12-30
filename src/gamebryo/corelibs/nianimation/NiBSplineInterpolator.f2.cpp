// Functions of gamebryo/corelibs/nianimation/NiBSplineInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/NiBSplineData.h"

// @f4 0x141c55b80  gamebryo/corelibs/nianimation/NiBSplineInterpolator.cpp:177
namespace ns_NiBSplineInterpolator_IsEqual {
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void v4();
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
    virtual bool IsEqual(NiObject* other);
};

class NiInterpolator : public NiObject {
public:
    bool NiInterpolator_IsEqual(NiObject* other);
    char pad[0x18 - 8];
};


class NiBSplineInterpolator : public NiInterpolator {
public:
    virtual bool IsEqual(NiObject* other);

    float startTime;        // 0x18
    float endTime;          // 0x1c
    NiObject* data;         // 0x20
    NiObject* basis;        // 0x28
};

bool NiBSplineInterpolator::IsEqual(NiObject* pkOther)
{
    if (!NiInterpolator_IsEqual(pkOther))
        return false;
    NiBSplineInterpolator* o = (NiBSplineInterpolator*)pkOther;
    if (startTime == o->startTime && endTime == o->endTime)
        return true;
    if ((data && !o->data) || (!data && o->data))
        return false;
    if (data && !data->IsEqual(o->data))
        return false;
    if ((basis && !o->basis) || (!basis && o->basis))
        return false;
    if (basis && !basis->IsEqual(o->basis))
        return false;
    return false;
}
}   // namespace ns_NiBSplineInterpolator_IsEqual
