// hkcdConvexPenetrationUtil: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkSimdFloat32.h"
#include "types/hkTransformf.h"
#include "types/hkVector4f.h"

struct hkResult;
class hkTransformf;
class hkVector4f;
class hkcdVertex;
class hkcdWingedEdge;

class hkcdConvexPenetrationUtil
{
public:
    void init(void *, const void *, const void *, const hkTransformf &, float, hkcdVertex *, hkcdVertex *, hkVector4f *, int);
    void case1To2();
    void case2To3();
    hkResult case3To4(const hkVector4f &);
    void getPointForSimplex(const hkVector4f &, void *);
    void _getPointForSimplex(const hkVector4f &, void *);
    void convertResultToFeature(hkcdWingedEdge &, void *, void *);
    hkResult tryToExpandPolytope(hkcdWingedEdge &, void *, void *, int &);
    static float rand01(int);
    static void randomVector(int, float, float, hkVector4f &);

    hkTransformf m_aTb;   // 0x0
    hkVector4f m_epsTol;   // 0x40
    __declspec(align(8)) uint8_t m_shapeInterface[0x8];   // hkPadSpu<hkcdGskBase::ShapeInterface const *>, 0x50
    hkSimdFloat32 m_epsTolSqrd;   // 0x60
    __declspec(align(8)) uint8_t m_shapeA[0x8];   // hkPadSpu<void const *>, 0x70
    __declspec(align(8)) uint8_t m_shapeB[0x8];   // hkPadSpu<void const *>, 0x78
    __declspec(align(4)) uint8_t m_backupTries[0x4];   // hkPadSpu<int>, 0x80
    __declspec(align(8)) uint8_t m_pointsAinA[0x8];   // hkPadSpu<hkcdVertex *>, 0x88
    __declspec(align(8)) uint8_t m_pointsBinA[0x8];   // hkPadSpu<hkcdVertex *>, 0x90
    __declspec(align(8)) uint8_t m_simplex[0x8];   // hkPadSpu<hkVector4f *>, 0x98
    __declspec(align(4)) uint8_t m_simplexSize[0x4];   // hkPadSpu<int>, 0xa0
};   // 0xb0
