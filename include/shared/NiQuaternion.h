#pragma once
#include "f4_common.h"

class NiMatrix3;
class NiStream;
class NiPoint3;
struct NiQuaternion {
  float w, x, y, z;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetX(float);
    float GetW() const;
    float GetX() const;
    float GetY() const;
    float GetZ() const;
    void SetValues(float, float, float, float);
    void Slerp(float, const NiQuaternion &, const NiQuaternion &);
    static float Dot(const NiQuaternion &, const NiQuaternion &);
    static NiQuaternion UnitInverse(const NiQuaternion &);
    static NiQuaternion Exp(const NiQuaternion &);
    static NiQuaternion Log(const NiQuaternion &);
    static NiQuaternion Intermediate(const NiQuaternion &, const NiQuaternion &, const NiQuaternion &);
    void FromAngleAxisZ(float);
    void FromEulerAnglesXYZ(float, float, float);
    void ToRotation(NiMatrix3 &) const;
    void FromRotation(const NiMatrix3 &);
    static void LoadBinary(NiStream &, NiQuaternion *, unsigned int);
    void LoadBinary(NiStream &);
    void Normalize();
    void FastNormalize();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void FromAngleAxis(float, const NiPoint3 &);
    void Squad(float, const NiQuaternion &, const NiQuaternion &, const NiQuaternion &, const NiQuaternion &);
    void ToAngleAxis(float &, NiPoint3 &) const;
    void FromAngleAxisX(float);
    void Snap();
    static void SaveBinary(NiStream &, NiQuaternion *, unsigned int);
    void SaveBinary(NiStream &);
};
