// MovementMessageBlocked: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/MovementMessage.h"

class BSPathingNumericIDVisitor;
class BSPathingStreamRead;
class BSPathingStreamWrite;

class MovementMessageBlocked : public MovementMessage
{
public:
    virtual ~MovementMessageBlocked();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite &) const;
    virtual void Read(BSPathingStreamRead &);
    virtual void FixupNumericID(BSPathingNumericIDVisitor &);
};   // 0x10
