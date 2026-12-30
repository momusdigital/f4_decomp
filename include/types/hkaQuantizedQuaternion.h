// hkaQuantizedQuaternion: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkQuaternionf;
class hkVector4f;

class hkaQuantizedQuaternion
{
public:
    static void packQuaternions48(unsigned short *, const hkQuaternionf &, const hkQuaternionf &, const hkQuaternionf &, const hkQuaternionf &);
    static void unpackQuaternions48(hkVector4f &, hkVector4f &, hkVector4f &, hkVector4f &, const unsigned short *);
};   // 0x1
