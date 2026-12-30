// BSAlignBoneModifierInterface: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "types/BSIAlignBoneModifierSingleton.h"

class hkBool;
class hkQsTransformf;
class hkbContext;

class BSAlignBoneModifierInterface : public BSIAlignBoneModifierSingleton, public BSTSingletonSDM<BSAlignBoneModifierInterface,BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSAlignBoneModifierInterface();
    virtual void GetTargetInfoImpl(const hkbContext &, int, const char *, hkBool, const hkQsTransformf &, hkQsTransformf &, const hkQsTransformf &, hkBool &, hkQsTransformf &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void InitSDM();
    static void KillSDM();
};   // 0x10
