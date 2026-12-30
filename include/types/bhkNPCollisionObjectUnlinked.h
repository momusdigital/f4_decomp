// bhkNPCollisionObjectUnlinked: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/bhkNPCollisionObject.h"

class NiAVObject;
class NiRTTI;

class bhkNPCollisionObjectUnlinked : public bhkNPCollisionObject
{
public:
    virtual ~bhkNPCollisionObjectUnlinked();
    virtual const NiRTTI *GetRTTI() const;
    virtual void SetSceneGraphObject(NiAVObject *);
};   // 0x30
