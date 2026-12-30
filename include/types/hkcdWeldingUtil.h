// hkcdWeldingUtil: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkSimdFloat32;
class hkVector4f;
struct hkcdManifold4;

struct hkcdWeldingUtil
{
public:
    static void applyModifiedNormal(const hkVector4f &, const hkSimdFloat32 &, hkcdManifold4 *);
    static void _applyModifiedNormal(const hkVector4f &, const hkSimdFloat32 &, hkcdManifold4 *);
};   // 0x1
