// NiCapsuleBV: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/NiBoundingVolume.h"
#include "types/NiCapsule.h"

class NiBoundingVolume;
class NiCapsule;
class NiPoint3;
class NiSegment;
class NiTransform;

class NiStream;
class NiCapsuleBV : public NiBoundingVolume
{
public:
    virtual ~NiCapsuleBV();
    const NiPoint3 &GetCenter() const;
    float GetExtent() const;
    float GetRadius() const;
    const NiCapsule &GetCapsule() const;
    const NiSegment &GetSegment() const;
    const NiPoint3 &GetOrigin() const;
    const NiPoint3 &GetDirection() const;
    virtual void UpdateWorldData(const NiBoundingVolume &, const NiTransform &);
    static bool CapsuleCapsuleTestIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiBoundingVolume &, const NiPoint3 &);
    static bool CapsuleTriTestIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    static bool CapsuleSphereFindIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiBoundingVolume &, const NiPoint3 &, float &, NiPoint3 &, bool, NiPoint3 &, NiPoint3 &);
    static bool CapsuleCapsuleFindIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiBoundingVolume &, const NiPoint3 &, float &, NiPoint3 &, bool, NiPoint3 &, NiPoint3 &);
    static bool CapsuleTriFindIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, float &, NiPoint3 &, bool, NiPoint3 &, NiPoint3 &);
    void CalculateCapsule();

    NiPoint3 m_kCenter;   // 0x8
    NiPoint3 m_kAxis;   // 0x14
    float m_fExtent;   // 0x20
    NiCapsule m_kCapsule;   // 0x24

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiBoundingVolume *CreateFromStream(NiStream &);
    static bool CapsuleSphereTestIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiBoundingVolume &, const NiPoint3 &);
};   // 0x40
