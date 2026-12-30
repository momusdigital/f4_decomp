// hknpCompositeShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpSparseCompactMap.h"

class hkClass;

class hknpCompositeShape : public hknpShape
{
public:
    virtual ~hknpCompositeShape();
    virtual const hkClass *getClassType() const;
    void buildEdgeWeldingMap(void *, int);
    unsigned char getEdgeWeldingInfo(unsigned int) const;

    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;   // 0x30
    unsigned int m_shapeTagCodecInfo;   // 0x58
};   // 0x60
