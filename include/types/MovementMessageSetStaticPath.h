// MovementMessageSetStaticPath: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/MovementMessage.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;

class MovementMessageSetStaticPath : public MovementMessage
{
public:
    virtual ~MovementMessageSetStaticPath();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite &) const;
    virtual void Read(BSPathingStreamRead &);
    bool QStaticPath() const;

    bool bStaticPath;   // 0x10
};   // 0x18
