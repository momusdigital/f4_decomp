// NiUnionBV: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiBoundingVolume.h"
#include "shared/NiTPrimitiveArray.h"

class NiBoundingVolume;
class NiPoint3;
class NiStream;

class NiUnionBV : public NiBoundingVolume
{
public:
    virtual ~NiUnionBV();
    static NiBoundingVolume *CreateFromStream(NiStream &);
    virtual void LoadBinary(NiStream &);
    virtual NiBoundingVolume *Create() const;
    virtual void Copy(const NiBoundingVolume &);
    static bool UnionOtherFindIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiBoundingVolume &, const NiPoint3 &, float &, NiPoint3 &, bool, NiPoint3 &, NiPoint3 &);
    static bool UnionUnionFindIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiBoundingVolume &, const NiPoint3 &, float &, NiPoint3 &, bool, NiPoint3 &, NiPoint3 &);

    NiTPrimitiveArray<NiBoundingVolume *> m_kBoundingVolume;   // 0x8
    unsigned int m_uiWhichObjectIntersect;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void AddBoundingVolume(NiBoundingVolume *);
    void RemoveAllBoundingVolumes();
    static bool UnionOtherTestIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiBoundingVolume &, const NiPoint3 &);
    static bool UnionUnionTestIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiBoundingVolume &, const NiPoint3 &);
    static bool UnionTriTestIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    static bool UnionTriFindIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, float &, NiPoint3 &, bool, NiPoint3 &, NiPoint3 &);
};   // 0x28
