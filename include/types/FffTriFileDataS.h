// FffTriFileDataS: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSFixedString;

struct FffTriFileDataS
{
public:
    void clearAll();
    const BSFixedString &GetDMName(unsigned int) const;
    const BSFixedString &GetSMName(unsigned int) const;

    __declspec(align(8)) uint8_t diffMorphList[0x18];   // CSArray<FffTriDiffMorphS>, 0x0
    __declspec(align(8)) uint8_t statMorphList[0x18];   // CSArray<FffTriStatMorphS>, 0x18
    __declspec(align(8)) uint8_t AdditionalVertA[0x18];   // CSArray<FR2Vect3TC<float> >, 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int NumAdditionalVerts() const;
    unsigned int GetDMVertexCount(unsigned int) const;
    unsigned int GetDMRunCount(unsigned int) const;
    unsigned int GetDMDestVertexCount(unsigned int) const;
    float GetDMScale(unsigned int) const;
    unsigned int GetSMVertexCount(unsigned int) const;
    unsigned int GetSMFirstVertex(unsigned int) const;
};   // 0x48
