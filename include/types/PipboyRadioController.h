// PipboyRadioController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class PipboyRadioController
{
public:
    void SetRadioStation(float, bool);
    void UpdateStationChase();

    float fChaseStation;   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float QRadioTargetFreq();
};   // 0x4
