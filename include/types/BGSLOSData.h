// BGSLOSData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiRefObject.h"

class BGSLOSData : public NiRefObject
{
public:
    virtual ~BGSLOSData();
    bool CheckLOS(unsigned int, unsigned short) const;
    void GetFullLOSData(unsigned int, unsigned char *, unsigned int, unsigned int) const;
    unsigned short QQuadOffset(unsigned int) const;
    bool QHasOffsets() const;
    unsigned short QIndexCount() const;
    void SetLOSData(unsigned char *, unsigned int, unsigned short);
    void SetQuadGridOffsetArray(unsigned short *);

    unsigned char *pLOSData;   // 0x10
    unsigned short *pQuadGridOffsetArray;   // 0x18
    unsigned int uiLOSDataSize;   // 0x20
    unsigned short usIndexCount;   // 0x24
};   // 0x28
