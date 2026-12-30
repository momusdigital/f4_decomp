// PathingRequest: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSPathingRequest.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;

class PathingRequest : public BSPathingRequest
{
public:
    virtual ~PathingRequest();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite &) const;
    virtual void Read(BSPathingStreamRead &);
};   // 0x140
