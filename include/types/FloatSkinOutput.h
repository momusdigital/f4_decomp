// FloatSkinOutput: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkMatrix4f;
class hkQuaternionf;
class hkVector4f;

class FloatSkinOutput
{
public:
    static void prefetchNext(const void *, unsigned int);
    static void transformPosition(const hkVector4f &, const hkMatrix4f &, hkVector4f &);
    static void transformDirection(const hkVector4f &, const hkQuaternionf &, hkVector4f &);
    static void transformDirection(const hkVector4f &, const hkQuaternionf &, const hkQuaternionf &, const hkVector4f &, hkQuaternionf &);
    static void transformDirection(const hkVector4f &, const hkMatrix4f &, hkVector4f &);
    static void storeBlend(void *, const hkVector4f &);
    static void next(void *&, unsigned int);
};   // 0x1
