// hkaCompression: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkVector4f;

class hkaCompression
{
public:
    static void approximateNURBSCurve(int, const float *, const hkVector4f *, int, float, int *, float *, int *, hkVector4f *);
    static const unsigned char *computePackedNurbsOffsets(const unsigned char *, const unsigned int *, unsigned int, unsigned int);
    static void sampleDynamicScalarsInternal(float *, int, const unsigned short *, const float *, const float *, const unsigned short *, int);
};   // 0x1
