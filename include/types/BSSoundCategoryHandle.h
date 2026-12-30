// BSSoundCategoryHandle: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSISoundCategory;

class BSSoundCategoryHandle
{
public:
    void Pause(bool, unsigned short);
    void Unpause(bool, unsigned short);
    void Mute(bool, unsigned short);
    void Unmute(bool, unsigned short);
    void FadeTo(bool, unsigned short, unsigned short);
    void SetVolume(float);
    void SetFrequency(float);

    BSISoundCategory *pCategory;   // 0x0
};   // 0x8
