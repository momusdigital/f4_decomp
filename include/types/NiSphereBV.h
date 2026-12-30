// NiSphereBV: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiBoundingVolume.h"
#include "types/NiSphere.h"

class NiBoundingVolume;
class NiPoint3;
class NiSphere;
class NiStream;
class NiTransform;

class NiSphereBV : public NiBoundingVolume
{
public:
    virtual ~NiSphereBV();
    static NiBoundingVolume *CreateFromStream(NiStream &);
    virtual void LoadBinary(NiStream &);
    const NiSphere &GetSphere() const;
    void SetCenter(const NiPoint3 &);
    const NiPoint3 &GetCenter() const;
    void SetRadius(float);
    float GetRadius() const;
    static NiBoundingVolume *ConvertLozengeToSphereBoundingVolume(NiStream &);
    virtual void UpdateWorldData(const NiBoundingVolume &, const NiTransform &);
    virtual NiBoundingVolume *Create() const;
    static bool SphereSphereTestIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiBoundingVolume &, const NiPoint3 &);
    static bool SphereTriTestIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    static bool SphereTriFindIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, float &, NiPoint3 &, bool, NiPoint3 &, NiPoint3 &);

    NiSphere m_kSphere;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static bool SphereSphereFindIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiBoundingVolume &, const NiPoint3 &, float &, NiPoint3 &, bool, NiPoint3 &, NiPoint3 &);
};   // 0x18
