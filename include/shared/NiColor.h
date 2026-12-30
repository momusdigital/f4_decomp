#pragma once
#include "f4_common.h"

class NiStream;
class NiColor
{
public:
    float r;
    float g;
    float b;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    NiColor Linearize() const;
    void ExtractRGB(unsigned char, unsigned char, unsigned char);
    void ExtractRGB(unsigned int);
    void Clamp();
    static void LoadBinary(NiStream &, NiColor *, unsigned int);
    void LoadBinary(NiStream &);
    static void SaveBinary(NiStream &, NiColor *, unsigned int);
    void SaveBinary(NiStream &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Scale();
    const float *QFloatPtr() const;
};
