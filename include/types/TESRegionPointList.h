// TESRegionPointList: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSimpleList.h"
#include "NiPoint2.h"

class NiPoint2;
class TESFile;
class TESRegionPoint;

class TESRegionPointList : public BSSimpleList<TESRegionPoint *>
{
public:
    bool LoadPoints(TESFile *);
    bool Add(TESRegionPoint *, float);
    bool AddBetweenPoints(TESRegionPoint *, float);
    bool RemoveRPL(TESRegionPoint *, float);
    bool Move(TESRegionPoint *, TESRegionPoint *, float, float);
    bool Find(const TESRegionPoint *, float) const;
    TESRegionPoint *Find(TESRegionPoint *, float) const;
    float GetMinX() const;
    float GetMaxX() const;
    float GetMinY() const;
    float GetMaxY() const;
    bool IntersectsRect(const NiPoint2 &, const NiPoint2 &) const;
    bool Validate(bool) const;
    bool CanAddBetweenPoints(const TESRegionPoint *, float) const;
    bool SelfIntersects(bool) const;
    bool IsInsideRegion(const TESRegionPoint *) const;
    float GetScaleBasedOnLocation(const TESRegionPoint *, float);
    bool SegmentIntersects(const TESRegionPoint *, const TESRegionPoint *) const;

    void *pLastScaleResult;   // TESRegionPointList::ScaleResult *, 0x10
    bool bOwnsPointMemory;   // 0x18
    NiPoint2 Minimums;   // 0x1c
    NiPoint2 Maximums;   // 0x24
    unsigned int iDistanceInsideAtMax;   // 0x2c
    unsigned int iCount;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int GetDistanceInsideAtMax() const;
    void SetDistanceInsideAtMax(unsigned int);
    void Clear();
    void RecalculateExtents();
    TESRegionPointList *Copy(TESRegionPointList *);
    TESRegionPoint *GetNearestPoint(const TESRegionPoint *) const;
    float CalcDistanceToPoint(const TESRegionPoint *) const;
};   // 0x38
