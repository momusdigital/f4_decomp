// hkColor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkPseudoRandomGenerator;

class hkClass;
class hkColor
{
public:
    static unsigned int rgbFromChars(unsigned char, unsigned char, unsigned char, unsigned char);
    static unsigned int rgbFromFloats(const float, const float, const float, const float);
    static unsigned int rgbFromHSV(const float, const float, const float, const float);
    static unsigned int getRandomColor(hkPseudoRandomGenerator &);
    static unsigned int getRandomColor();
    static unsigned int getSpectrumColor(float);
    static unsigned int darken(unsigned int, int);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x1
