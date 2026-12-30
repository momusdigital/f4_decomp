// hknpQueryAabbNmpUtil: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkAabb;

class hkSimdFloat32;
class hknpQueryAabbNmpUtil
{
public:
    static void resetNmp(hkAabb *);
    static bool checkNmpStillValid(unsigned char *);
    static bool checkNmpStillValid(const hkAabb &, const hkAabb &, unsigned char *);
    static unsigned int checkOverlapWithNmp(const hkAabb &, const hkAabb &, hkAabb *);
    static void clearNmp(hkAabb *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static hkSimdFloat32 calcTIMWithNmp(const hkAabb &, const hkAabb &);
};   // 0x1
