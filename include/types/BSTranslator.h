// BSTranslator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSFixedStringWCS;

class BSTranslator
{
public:
    void AddTranslation(const BSFixedStringWCS &, const BSFixedStringWCS &);
    bool GetTranslation(BSFixedStringWCS &, const BSFixedStringWCS &) const;

    __declspec(align(8)) uint8_t TranslationMap[0x30];   // BSTHashMap<BSFixedStringWCS,BSFixedStringWCS,BSTDefaultScatterTable>, 0x0
};   // 0x30
