// PathingStreamSaveGame: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSPathingStreamWrite.h"

class BGSSaveGameBuffer;

class PathingStreamSaveGame : public BSPathingStreamWrite
{
public:
    virtual ~PathingStreamSaveGame();
    virtual bool DoWriteNumericID(unsigned int);

    BGSSaveGameBuffer *apSaveGameBuffer;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetClassType();
};   // 0x10
