// hknpSignedDistanceFieldChildCollisionCache: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "hknpCollisionTypes.h"

class hknpSignedDistanceFieldChildCollisionCache : public hknpManifoldCollisionCache
{
public:
    void init();
    void getPointIds(unsigned int *) const;

    unsigned short m_vertexIds[4];   // 0x50
    unsigned short m_shapeTag;   // 0x58
    unsigned char m_padding4[6];   // 0x5a
};   // 0x60
