// hknpBackfaceCollisionModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "hknpCollisionTypes.h"

class hkRotationf;
class hkSimdFloat32;
class hkVector4f;
struct hknpCdBody;
class hknpTriangleShape;

class hknpBackfaceCollisionModifier : public hknpModifier, public BSTSingletonSDM<hknpBackfaceCollisionModifier,BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~hknpBackfaceCollisionModifier();
    static hkSimdFloat32 GetDotProductAgainstShape(const hknpTriangleShape &, const hkRotationf &, const hkVector4f &);
    static unsigned int CheckBackface(const hknpCdBody *, const hkVector4f &, bool);
    virtual int getEnabledFunctions();
};   // 0x10
