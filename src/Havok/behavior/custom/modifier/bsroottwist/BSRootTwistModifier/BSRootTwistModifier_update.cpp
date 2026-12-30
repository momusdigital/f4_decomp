#include "hkPlanarPrelude.h"
#include "hkbContext.h"

class hkbModifier
{
public:
    virtual void update(const hkbContext&, float);
private:
    unsigned char modifierState[0x50];
};

class BSRootTwistModifier : public hkbModifier
{
public:
    enum SetTwistMethod { Degrees, Normalized };
    float m_rootTwistAngle;
    hkEnum<SetTwistMethod, signed char> m_twistType;
    hkQsTransformf m_calculatedRotation;
    virtual void update(const hkbContext&, float);
};

// src: PC_PDB_2019 0x141f75530
void BSRootTwistModifier::update(const hkbContext&, float)
{
    const float pi = 3.14159265358979323846f;
    const float pitch = m_twistType == Degrees ? m_rootTwistAngle * (pi / 180.0f)
                                               : (m_rootTwistAngle * -2.0f) * pi;
    m_calculatedRotation.m_rotation.setFromEulerAngles(0.0f, pitch, 0.0f);
}
