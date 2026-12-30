#pragma once
#include "f4_common.h"

// A stream a pathing object is read from.  src: RTTI (BSPathingStreamRead), f4decomp_symbols.json (BSPathingStream::Trait<float>::Read)
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& arValue);
    virtual bool Unknown10();
    virtual bool Unknown18();
    virtual bool ReadUInt32(uint32_t& arValue);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool ReadNumericID(unsigned int &, bool &);
    bool ReadNumericID(unsigned int &);
};
