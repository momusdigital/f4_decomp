// NiCloningProcess: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class NiPoint3;

class NiCloningProcess
{
public:
    void SetScale(float);
    void SetScale(NiPoint3 &);

    __declspec(align(8)) uint8_t m_kCloneMap[0x30];   // BSTHashMap<NiObject *,NiObject *,NiCloningProcess::TableType>, 0x0
    __declspec(align(8)) uint8_t m_kProcessMap[0x30];   // BSTHashMap<NiObject *,bool,NiCloningProcess::TableType>, 0x30
    int m_eCopyType;   // 0x60
    char m_cAppendChar;   // 0x64
    NiPoint3 Scale;   // 0x68

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float QScaleU();
};   // 0x78
