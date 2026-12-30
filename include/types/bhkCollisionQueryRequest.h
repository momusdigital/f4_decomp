// bhkCollisionQueryRequest: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"

class hkRotationf;
struct hknpRayCastQuery;
struct hknpShapeCastQuery;

class bhkCollisionQueryRequest
{
public:
    int GetQueryType() const;
    unsigned int GetResultCount() const;
    bool InitializeCommand(hknpShapeCastQuery &, hkRotationf &) const;
    bool InitializeCommand(hknpRayCastQuery &) const;
    void SetResultIndex(unsigned int);

    hkVector4f From;   // 0x0
    hkVector4f To;   // 0x10
    hkVector4f Vec;   // 0x20
    unsigned __int64 CustomCollideLayers;   // 0x30
    __declspec(align(8)) uint8_t spShape[0x8];   // hkRefPtr<hknpShape const >, 0x38
    unsigned int uiFilter;   // 0x40
    unsigned int uiFlags;   // 0x44
    unsigned int uiResultIdx;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Cancel();
};   // 0x50
