// BSFaceGenModelExtraData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiExtraData.h"
#include "NiPointer.h"

class BSFaceGenModel;
class BSFixedString;
class NiRTTI;

class BSFaceGenModelExtraData : public NiExtraData
{
public:
    virtual ~BSFaceGenModelExtraData();
    virtual const NiRTTI *GetRTTI() const;
    void SetBoneName(unsigned int, const BSFixedString &);
    const BSFixedString &GetBoneName(unsigned int);
    static void InitSDM();
    static void KillSDM();

    NiPointer<BSFaceGenModel> spModel;   // 0x18
    BSFixedString sBoneNames[128];   // 0x20
};   // 0x420
