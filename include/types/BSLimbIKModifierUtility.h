// BSLimbIKModifierUtility: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "types/BSILimbIKModifierSingleton.h"

class BSLimbIKModifierCastInfo;
class hkBool;
class hkVector4f;
class hkbContext;

class BSLimbIKModifierUtility : public BSILimbIKModifierSingleton, public BSTSingletonSDM<BSLimbIKModifierUtility,BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSLimbIKModifierUtility();
    virtual hkBool ConstructPickCacheImpl(BSLimbIKModifierCastInfo *&, const hkbContext &, const hkVector4f &, const hkVector4f &);
    virtual hkBool CastRayImpl(BSLimbIKModifierCastInfo *, const hkVector4f &, const hkVector4f &, float &, hkVector4f &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void InitSDM();
    static void KillSDM();
};   // 0x10
