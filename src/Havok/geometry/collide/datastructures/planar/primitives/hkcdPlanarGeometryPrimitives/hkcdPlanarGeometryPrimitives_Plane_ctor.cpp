#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141f34c50
hkcdPlanarGeometryPrimitives::Plane::Plane(hkFinishLoadedObjectFlag flag) {
    if (flag.m_finishing) computeApproxEquation();
}
