// BSSplatterExtraData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiExtraData.h"
#include "types/BSSplatterData.h"

class NiRTTI;

struct BSSplatterData;
class BSSplatterExtraData : public NiExtraData
{
public:
    virtual ~BSSplatterExtraData();
    virtual const NiRTTI *GetRTTI() const;
    static void InitSDM();
    static void KillSDM();

    BSSplatterData SplatterData;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    BSSplatterData &GetValue();
};   // 0x28
