// BSStreamParserData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NiBinaryStream;

class BSStreamParserData
{
public:
    virtual ~BSStreamParserData();
    virtual bool Begin();
    virtual void End();
    virtual NiBinaryStream *GetStream() const;
};   // 0x8
