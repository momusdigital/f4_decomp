// BGSSaveLoadFormIDMap: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSSaveLoadFile;

class BGSSaveLoadFormIDMap
{
public:
    void Clear();
    void ClearMaps(bool);
    unsigned int AddFormID(unsigned int);
    unsigned int GetFormID(unsigned int);
    void Save(BGSSaveLoadFile *);
    void Load(BGSSaveLoadFile *);
    void Swap(BGSSaveLoadFormIDMap &);

    __declspec(align(8)) uint8_t FormIDToIndexMap[0x30];   // BSTHashMap<unsigned int,unsigned int,BSTDefaultScatterTable>, 0x0
    __declspec(align(8)) uint8_t IndexToFormIDMap[0x30];   // BSTHashMap<unsigned int,unsigned int,BSTDefaultScatterTable>, 0x30
    unsigned int iCurrentIndex;   // 0x60
};   // 0x68
