// NiPick: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPointer.h"

class NiAVObject;
class NiPoint3;

class NiPick
{
public:
    // src: PC_PDB_2019
    enum CoordinateType
    {
        MODEL_COORDINATES,
        WORLD_COORDINATES,
    };

    // src: PC_PDB_2019
    enum PickType
    {
        FIND_ALL,
        FIND_FIRST,
    };

    // src: PC_PDB_2019
    enum SortType
    {
        SORT,
        NO_SORT,
    };

    // src: PC_PDB_2019
    enum IntersectType
    {
        BOUND_INTERSECT,
        TRIANGLE_INTERSECT,
    };

    bool GetFrontOnly() const;
    bool GetReturnNormal() const;
    bool PickObjects(const NiPoint3 &, const NiPoint3 &, bool);
    void *Add(NiAVObject *);
    unsigned int GetSize();

    int m_ePickType;   // 0x0
    int m_eSortType;   // 0x4
    int m_eIntersectType;   // 0x8
    int m_eCoordinateType;   // 0xc
    bool m_bFrontOnly;   // 0x10
    bool m_bObserveAppCullFlag;   // 0x11
    NiPointer<NiAVObject> m_spRoot;   // 0x18
    __declspec(align(8)) uint8_t m_pickResults[0x20];   // NiPick::Results, 0x20
    void *m_pLastAddedRecord;   // NiPick::Record *, 0x40
    bool m_bReturnTexture;   // 0x48
    bool m_bReturnNormal;   // 0x49
    bool m_bReturnSmoothNormal;   // 0x4a
    bool m_bReturnColor;   // 0x4b

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    NiAVObject *GetTarget();
};   // 0x50
