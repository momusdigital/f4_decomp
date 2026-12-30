// MovementMessage: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"

class BSPathingNumericIDVisitor;
class BSPathingStreamRead;
class BSPathingStreamWrite;
struct IPathFollowerAction;

class MovementMessage : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementMessage();
    virtual unsigned int GetMessageType() const;
    virtual unsigned int GetType() const;
    virtual void Write(BSPathingStreamWrite &) const;
    virtual void Read(BSPathingStreamRead &);
    virtual void FixupNumericID(BSPathingNumericIDVisitor &);
    virtual IPathFollowerAction *GetPathFollowerActionInterface();
    static unsigned int GetClassType();
};   // 0x10
