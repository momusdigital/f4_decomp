#pragma once
#include "f4_common.h"

class NiStream;
class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Set(float, float, float, float);
    NiColorA Linearize() const;
    void GetRGBA(unsigned int *, float) const;
    void GetRGBA(unsigned int *) const;
    static void LoadBinary(NiStream &, NiColorA *, unsigned int);
    void LoadBinary(NiStream &);
    static void SaveBinary(NiStream &, NiColorA *, unsigned int);
    void SaveBinary(NiStream &);
};
