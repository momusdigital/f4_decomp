// hkaLookAtIkSolver: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkVector4f;

class hkaLookAtIkSolver : public hkReferencedObject
{
public:
    virtual ~hkaLookAtIkSolver();
    static void cartesianFromSpherical(hkVector4f &);
    static void sphericalFromCartesian(hkVector4f &);
};   // 0x10
