// Functions of bsmain/BSGeometryConstructor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include <math.h>
#include "shared/NiColorA.h"
#include "shared/BSShapeConstructor.h"

// @f4 0x141ce21a0  bsmain/BSGeometryConstructor.cpp:100
namespace ns_BSGeometryConstructor_AddCone {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3 operator+(const NiPoint3& arPt) const { return NiPoint3(x + arPt.x, y + arPt.y, z + arPt.z); }
    NiPoint3 operator-(const NiPoint3& arPt) const { return NiPoint3(x - arPt.x, y - arPt.y, z - arPt.z); }
    NiPoint3 operator*(float afScalar) const { return NiPoint3(x * afScalar, y * afScalar, z * afScalar); }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
};

__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(const NiPoint3& arPt) { x = arPt.x; y = arPt.y; z = arPt.z; }
    float w;
};


class BSUtilities {
public:
    static void GetRotationZToVectorTranspose(const NiPoint3A& arVector, NiMatrix3& arMatrix);
};


class BSCylinderConstructor : public BSShapeConstructor {
public:
    BSCylinderConstructor(float afRadius1, float afRadius2, float afHeight, unsigned int auiSegments = 36)
        : fRadius1(afRadius1), fRadius2(afRadius2), fHeight(afHeight), uiSegments(auiSegments), bTube(0) {}

    float fRadius1;         // +0x08
    float fRadius2;         // +0x0c
    float fHeight;          // +0x10
    unsigned int uiSegments;// +0x14
    uint8_t bTube;          // +0x18
};

class BSGeometryConstructor {
public:
    void AddShape(BSShapeConstructor& arShape, const NiPoint3& arCenter, const NiColorA& arColor, const NiMatrix3& arOrientation);
    void AddCone(float afRadius2, float afRadius1, const NiPoint3& arPoint1, const NiPoint3& arPoint2, const NiColorA& arColor);
};

// src: PC_PDB_2019 0x141ce21a0
void BSGeometryConstructor::AddCone(float afRadius1, float afRadius2, const NiPoint3& arPoint1, const NiPoint3& arPoint2, const NiColorA& arColor)
{
    NiMatrix3 orientation;
    BSUtilities::GetRotationZToVectorTranspose(NiPoint3A(arPoint2 - arPoint1), orientation);
    BSCylinderConstructor coneConstructor(afRadius2, afRadius1, (arPoint1 - arPoint2).Length());
    AddShape(coneConstructor, (arPoint1 + arPoint2) * 0.5f, arColor, orientation);
}
}   // namespace ns_BSGeometryConstructor_AddCone

// @f4 0x141ce2330  bsmain/BSGeometryConstructor.cpp:115
namespace ns_BSGeometryConstructor_AddWireCone {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3 operator+(const NiPoint3& arPt) const { return NiPoint3(x + arPt.x, y + arPt.y, z + arPt.z); }
    NiPoint3 operator-(const NiPoint3& arPt) const { return NiPoint3(x - arPt.x, y - arPt.y, z - arPt.z); }
    NiPoint3 operator*(float afScalar) const { return NiPoint3(x * afScalar, y * afScalar, z * afScalar); }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
};

__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(const NiPoint3& arPt) { x = arPt.x; y = arPt.y; z = arPt.z; }
    float w;
};


class BSUtilities {
public:
    static void GetRotationZToVectorTranspose(const NiPoint3A& arVector, NiMatrix3& arMatrix);
};


class BSCylinderConstructor : public BSShapeConstructor {
public:
    BSCylinderConstructor(float afRadius1, float afRadius2, float afHeight, unsigned int auiSegments = 36)
        : fRadius1(afRadius1), fRadius2(afRadius2), fHeight(afHeight), uiSegments(auiSegments), bTube(0) {}

    float fRadius1;         // +0x08
    float fRadius2;         // +0x0c
    float fHeight;          // +0x10
    unsigned int uiSegments;// +0x14
    uint8_t bTube;          // +0x18
};

class BSGeometryConstructor {
public:
    void AddWireShape(BSShapeConstructor& arShape, const NiPoint3& arCenter, const NiColorA& arColor, const NiMatrix3& arOrientation);
    void AddWireCone(float afRadius1, float afRadius2, const NiPoint3& arPoint1, const NiPoint3& arPoint2, const NiColorA& arColor);
};

// src: PC_PDB_2019 0x141ce2330
void BSGeometryConstructor::AddWireCone(float afRadius1, float afRadius2, const NiPoint3& arPoint1, const NiPoint3& arPoint2, const NiColorA& arColor)
{
    NiMatrix3 orientation;
    BSUtilities::GetRotationZToVectorTranspose(NiPoint3A(arPoint2 - arPoint1), orientation);
    BSCylinderConstructor coneConstructor(afRadius2, afRadius1, (arPoint1 - arPoint2).Length());
    AddWireShape(coneConstructor, (arPoint1 + arPoint2) * 0.5f, arColor, orientation);
}
}   // namespace ns_BSGeometryConstructor_AddWireCone

// @f4 0x141ce2580  bsmain/BSGeometryConstructor.cpp:155
namespace ns_BSGeometryConstructor_AddCapsule {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3 operator+(const NiPoint3& arPt) const { return NiPoint3(x + arPt.x, y + arPt.y, z + arPt.z); }
    NiPoint3 operator-(const NiPoint3& arPt) const { return NiPoint3(x - arPt.x, y - arPt.y, z - arPt.z); }
    NiPoint3 operator*(float afScalar) const { return NiPoint3(x * afScalar, y * afScalar, z * afScalar); }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
};

__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(const NiPoint3& arPt) { x = arPt.x; y = arPt.y; z = arPt.z; }
    float w;
};


class BSUtilities {
public:
    static void GetRotationZToVectorTranspose(const NiPoint3A& arVector, NiMatrix3& arMatrix);
};


class BSCapsuleConstructor : public BSShapeConstructor {
public:
    BSCapsuleConstructor(float afRadius, float afLength, unsigned int auiSegments = 36)
        : fRadius(afRadius), fLength(afLength), uiSegments(auiSegments) {}

    float fRadius;         // +0x08
    float fLength;         // +0x0c
    unsigned int uiSegments; // +0x10
    unsigned int unk14;      // +0x14

    float unk18;             // +0x18
};

class BSGeometryConstructor {
public:
    void AddShape(BSShapeConstructor& arShape, const NiPoint3& arCenter, const NiColorA& arColor, const NiMatrix3& arOrientation);
    void AddCapsule(float afRadius, const NiPoint3& arPoint1, const NiPoint3& arPoint2, const NiColorA& arColor);
};

// src: PC_PDB_2019 0x141ce2580
void BSGeometryConstructor::AddCapsule(float afRadius, const NiPoint3& arPoint1, const NiPoint3& arPoint2, const NiColorA& arColor)
{
    NiMatrix3 orientation;
    BSUtilities::GetRotationZToVectorTranspose(NiPoint3A(arPoint2 - arPoint1), orientation);
    BSCapsuleConstructor capsuleConstructor(afRadius, (arPoint1 - arPoint2).Length() + afRadius * 2.0f);
    AddShape(capsuleConstructor, (arPoint1 + arPoint2) * 0.5f, arColor, orientation);
}
}   // namespace ns_BSGeometryConstructor_AddCapsule
