// hkcdPlanarGeometrySimplifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkcdPlanarGeometry;
class hkcdVertexGeometry;

class hkcdPlanarGeometrySimplifier
{
public:
    static void execute(hkcdPlanarGeometry *, const hkcdVertexGeometry *);
};   // 0x1
