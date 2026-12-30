// NiTextKeyMatch: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"

class BSFixedString;

class NiTextKeyMatch : public NiRefObject
{
public:
    virtual ~NiTextKeyMatch();
    virtual bool IsKeyMatch(const BSFixedString &);

    BSFixedString m_kLastKeyMatched;   // 0x10
    BSFixedString m_kMatchKey;   // 0x18
};   // 0x20
