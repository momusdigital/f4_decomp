// Functions of gamebryo/corelibs/nicollision/NiBoxCapsuleIntersector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "NiTransform.h"
#include "shared/NiBoundingVolume.h"
#include "types/NiCapsuleBV.h"
#include "types/NiStream.h"

// @f4 0x141bfe0c0  gamebryo/corelibs/nicollision/NiBoxCapsuleIntersector.cpp:53
namespace ns_NiBoxCapsuleIntersector_ComputeContactInformation {
// src: PC_PDB_2019 0x141bfe0c0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts)

// src: PDB 1.10.155 (members, constructors, assignment and the operators used here, with their parameters)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& pt) const
    {
        NiPoint3 difference(*this);
        difference -= pt;
        return difference;
    }

    NiPoint3& operator+=(const NiPoint3& pt)
    {
        x += pt.x;
        y += pt.y;
        z += pt.z;
        return *this;
    }

    NiPoint3& operator-=(const NiPoint3& pt)
    {
        x -= pt.x;
        y -= pt.y;
        z -= pt.z;
        return *this;
    }

    NiPoint3& operator*=(float fScalar)
    {
        x *= fScalar;
        y *= fScalar;
        z *= fScalar;
        return *this;
    }

    friend NiPoint3 operator*(float fScalar, const NiPoint3& pt)
    {
        NiPoint3 scaled(pt);
        scaled *= fScalar;
        return scaled;
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (members)
class NiBox
{
public:
    NiPoint3 m_kCenter;
    NiPoint3 m_akAxis[3];
    float m_afExtent[3];
};


// src: PDB 1.10.155 (base, member, GetCenter, GetAxis, GetExtent, GetNormal and its parameters)
class NiBoxBV : public NiBoundingVolume
{
public:
    const NiPoint3& GetCenter() const { return m_kBox.m_kCenter; }
    const NiPoint3& GetAxis(int i) const { return m_kBox.m_akAxis[i]; }
    float GetExtent(int i) const { return m_kBox.m_afExtent[i]; }

    NiPoint3 GetNormal(int iSign0, int iSign1, int iSign2, const NiPoint3 kVelocity) const;

private:
    NiBox m_kBox;
};

// src: PDB 1.10.155 (members, virtual slots 0 to 4 and their names)
class NiIntersector
{
public:
    enum IntersectionType
    {
        IT_INVALID = 0,
        IT_EMPTY = 1,
        IT_CONTACT = 2,
        IT_OVERLAP = 3
    };

    virtual ~NiIntersector();
    virtual void Test(const NiPoint3&, const NiPoint3&);
    virtual void Find(const NiPoint3&, const NiPoint3&);
    virtual float Pseudodistance(const NiPoint3&, const NiPoint3&, float) const = 0;
    virtual void ComputeContactInformation(const NiPoint3&, const NiPoint3&) = 0;

protected:
    float m_fMaxTime;
    float m_fDerivativeTimeStep;
    float m_fInvDerivativeTimeStep;
    float m_fPseudodistanceThreshold;
    int m_iMaxIterations;
    IntersectionType m_eIntersectionType;
    float m_fContactTime;
    NiPoint3 m_kContactPoint;
    NiPoint3 m_kContactNormal;
};

// src: PDB 1.10.155 (base, members, Pseudodistance, ComputeContactInformation and its parameters)
class NiBoxCapsuleIntersector : public NiIntersector
{
public:
    virtual float Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime) const;
    virtual void ComputeContactInformation(const NiPoint3& kV0, const NiPoint3& kV1);

private:
    const NiBoxBV& m_kBox;
    const NiCapsuleBV& m_kCapsule;
    float m_fInvRadiusSqr;
    float m_afParameter[3];
};

// The contact of the box with the capsule: the closest point found in the box (its centre moved on to the contact
// time, then out along each axis by its parameter), and the box's normal at the faces that point lies on, chosen by
// the relative motion.
void NiBoxCapsuleIntersector::ComputeContactInformation(const NiPoint3& kV0, const NiPoint3& kV1)
{
    m_kContactPoint = kV0;
    m_kContactPoint *= m_fContactTime;
    m_kContactPoint += m_kBox.GetCenter();

    // for each axis: -1 or 1 when the point lies on the face at that end of the axis, otherwise 0
    int aiSign[3];
    for (int i = 0; i < 3; i++)
    {
        m_kContactPoint += m_afParameter[i] * m_kBox.GetAxis(i);

        if (m_afParameter[i] == -m_kBox.GetExtent(i))
        {
            aiSign[i] = -1;
        }
        else if (m_afParameter[i] == m_kBox.GetExtent(i))
        {
            aiSign[i] = 1;
        }
        else
        {
            aiSign[i] = 0;
        }
    }

    NiPoint3 relativeVelocity = kV1 - kV0;
    m_kContactNormal = m_kBox.GetNormal(aiSign[0], aiSign[1], aiSign[2], relativeVelocity);
}
}   // namespace ns_NiBoxCapsuleIntersector_ComputeContactInformation
