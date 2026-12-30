// CachedRaycastData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hkbSpatialQueryInterface.h"

class bhkWorld;
class hkBool;
class hkVector4f;

class CachedRaycastData : public hkbSpatialQueryInterface
{
public:
    virtual ~CachedRaycastData();
    virtual hkBool castRay(const hkVector4f &, const hkVector4f &, unsigned int, float &, hkVector4f &);
    virtual hkBool castRay(const hkVector4f &, const hkVector4f &, float &, hkVector4f &);
    bool QGraphCastResults() const;

    __declspec(align(4)) uint8_t hRefr[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x8
    bhkWorld *pWorld;   // 0x10
    unsigned int uiGroup;   // 0x18
    bool bUseWorldRaycast;   // 0x1c
    bool bFree;   // 0x1d
    bool bGraphSynced;   // 0x1e
    bool bGraphCastResults;   // 0x1f
    bool bGraphFootIKEnable;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool QFree() const;
};   // 0x28
