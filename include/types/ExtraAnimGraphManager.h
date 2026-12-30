// ExtraAnimGraphManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class ExtraAnimGraphManager : public BSExtraData
{
public:
    virtual ~ExtraAnimGraphManager();

    __declspec(align(8)) uint8_t spAnimGraphMgr[0x8];   // BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>, 0x18
    float fAnimatedRefMapTimer;   // 0x20
    bool bForceUpdateOnce;   // 0x24
};   // 0x28
