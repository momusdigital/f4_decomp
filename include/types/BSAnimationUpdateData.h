// BSAnimationUpdateData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class IPostAnimationChannelUpdateFunctor;
class NiPoint3;

struct BSAnimationUpdateData
{
public:
    float fDeltaTime;   // 0x0
    const NiPoint3 *pOptionalEyePosition;   // 0x8
    IPostAnimationChannelUpdateFunctor *pUpdateFunctor;   // 0x10
    unsigned short usMinUpdateBones;   // 0x18
    bool bForceUpdate;   // 0x1a
    bool bCanInterpolate;   // 0x1b
    bool bVisible;   // 0x1c
    bool bEnableFootIK;   // 0x1d
};   // 0x20
