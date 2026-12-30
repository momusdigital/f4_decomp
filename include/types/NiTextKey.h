// NiTextKey: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"

class BSFixedString;
class NiStream;

class NiTextKey
{
public:
    float GetTime() const;
    void SetText(const BSFixedString &);
    const BSFixedString &GetText() const;
    NiTextKey *Copy();
    void LoadBinary(NiStream &);

    float m_fTime;   // 0x0
    BSFixedString m_kText;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetTime(float);
    void SaveBinary(NiStream &);
    void RegisterStreamables(NiStream &);
};   // 0x10
