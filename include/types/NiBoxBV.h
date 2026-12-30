// NiBoxBV: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiBoundingVolume.h"
#include "types/NiBox.h"

class NiBoundingVolume;
class NiBox;
class NiPoint3;
class NiStream;
class NiTransform;

class NiBoxBV : public NiBoundingVolume
{
public:
    virtual ~NiBoxBV();
    static NiBoundingVolume *CreateFromStream(NiStream &);
    virtual void LoadBinary(NiStream &);
    const NiPoint3 &GetCenter() const;
    const NiPoint3 &GetAxis(int) const;
    const NiPoint3 *GetAxes() const;
    float GetExtent(int) const;
    const float *GetExtents() const;
    void SetBox(const NiBox &);
    const NiBox &GetBox() const;
    virtual void UpdateWorldData(const NiBoundingVolume &, const NiTransform &);
    virtual NiBoundingVolume *Create() const;
    virtual void Copy(const NiBoundingVolume &);
    virtual NiBoundingVolume *Clone() const;
    static bool BoxSphereTestIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiBoundingVolume &, const NiPoint3 &);
    static bool BoxBoxTestIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiBoundingVolume &, const NiPoint3 &);
    static bool BoxTriTestIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    static bool BoxSphereFindIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiBoundingVolume &, const NiPoint3 &, float &, NiPoint3 &, bool, NiPoint3 &, NiPoint3 &);
    static bool BoxBoxFindIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiBoundingVolume &, const NiPoint3 &, float &, NiPoint3 &, bool, NiPoint3 &, NiPoint3 &);
    static bool BoxCapsuleFindIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiBoundingVolume &, const NiPoint3 &, float &, NiPoint3 &, bool, NiPoint3 &, NiPoint3 &);
    static bool BoxTriFindIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, float &, NiPoint3 &, bool, NiPoint3 &, NiPoint3 &);
    NiPoint3 GetNormal(int, int, int, const NiPoint3) const;
    static void RefinePoint(float, const NiBoxBV *, const NiPoint3 *, const NiBoxBV *, const NiPoint3 *, float &, NiPoint3 &);

    NiBox m_kBox;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static bool BoxCapsuleTestIntersect(float, const NiBoundingVolume &, const NiPoint3 &, const NiBoundingVolume &, const NiPoint3 &);
};   // 0x48
