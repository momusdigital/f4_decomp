// BSIFootIkRaycastInterfaceDB: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkbCharacter;
class hkbSpatialQueryInterface;

class BSIFootIkRaycastInterfaceDB
{
public:
    virtual ~BSIFootIkRaycastInterfaceDB();
    virtual hkbSpatialQueryInterface *RequestImpl(const hkbCharacter *);
    virtual float GetPhysicsToAnimConversionImpl() const;
    static float GetPhysicsToAnimConversion();
};   // 0x8
