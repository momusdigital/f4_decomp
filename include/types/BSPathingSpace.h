// BSPathingSpace: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"

class NiPoint3;

class BSPathingSpace : public BSIntrusiveRefCounted
{
public:
    virtual unsigned int GetType() const;
    virtual void IsEqual();
    virtual bool GetFlightMaximumHeightAtPosition(const NiPoint3 &, float, float &) const;
    virtual ~BSPathingSpace();
};   // 0x10
