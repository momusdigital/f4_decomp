// BSPathingDoor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"

class BSPathingLocation;
class BSPathingNumericIDVisitor;
class BSPathingStreamRead;
class BSPathingStreamWrite;

class BSPathingDoor : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingDoor();
    virtual unsigned int GetType() const;
    virtual unsigned int GetNumericID() const;
    virtual void Write(BSPathingStreamWrite &) const;
    virtual void Read(BSPathingStreamRead &);
    virtual void FixupNumericID(BSPathingNumericIDVisitor &);
    virtual bool IsOpen() const;
    virtual bool IsClosed() const;
    virtual bool IsOpening() const;
    virtual bool IsClosing() const;
    virtual bool GetThisSideDoorLoc(BSPathingLocation &) const;
    virtual bool GetOtherSideDoorLoc(BSPathingLocation &) const;
    virtual bool GetThisSideHeading(float &) const;
    virtual bool GetOtherSideHeading(float &) const;
    virtual float GetApproachDistance() const;
    virtual float GetAdditionalPathingCost() const;
    virtual void GetOtherSideDoor();
    virtual void IsEqual();
    virtual void PrintDebugText(char *, int) const;
};   // 0x10
