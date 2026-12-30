// NiHalfSpaceBV: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/NiBoundingVolume.h"
#include "types/NiPlane.h"

class NiBoundingVolume;
class NiPlane;
class NiPoint3;
class NiStream;
class NiTransform;

class NiHalfSpaceBV : public NiBoundingVolume
{
public:
    virtual ~NiHalfSpaceBV();
    virtual void LoadBinary(NiStream &);
    virtual void SaveBinary(NiStream &);
    const NiPoint3 &GetCenter() const;
    virtual int Type() const;
    void SetPlane(const NiPlane &);
    const NiPlane &GetPlane() const;
    virtual void UpdateWorldData(const NiBoundingVolume &, const NiTransform &);
    virtual NiBoundingVolume *Create() const;
    virtual void Copy(const NiBoundingVolume &);
    virtual NiBoundingVolume *Clone() const;
    static bool HalfSpaceSphereTestIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiBoundingVolume &, const NiPoint3 &);
    static bool HalfSpaceBoxTestIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiBoundingVolume &, const NiPoint3 &);
    static bool HalfSpaceCapsuleTestIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiBoundingVolume &, const NiPoint3 &);
    static bool HalfSpaceTriTestIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    static bool HalfSpaceSphereFindIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiBoundingVolume &, const NiPoint3 &, float &, NiPoint3 &, bool, NiPoint3 &, NiPoint3 &);
    static bool HalfSpaceCapsuleFindIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiBoundingVolume &, const NiPoint3 &, float &, NiPoint3 &, bool, NiPoint3 &, NiPoint3 &);

    NiPlane m_kPlane;   // 0x8
    NiPoint3 m_kCenter;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiBoundingVolume *CreateFromStream(NiStream &);
    static bool HalfSpaceHalfSpaceTestIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiBoundingVolume &, const NiPoint3 &);
    static bool HalfSpaceBoxFindIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiBoundingVolume &, const NiPoint3 &, float &, NiPoint3 &, bool, NiPoint3 &, NiPoint3 &);
};   // 0x28
