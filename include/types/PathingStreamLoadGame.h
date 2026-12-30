// PathingStreamLoadGame: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSPathingStreamRead.h"

class BGSLoadGameBuffer;

class PathingStreamLoadGame : public BSPathingStreamRead
{
public:
    virtual ~PathingStreamLoadGame();
    virtual unsigned int GetDynamicDataVersionNumber() const;

    BGSLoadGameBuffer *apLoadGameBuffer;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetClassType();
};   // 0x10
