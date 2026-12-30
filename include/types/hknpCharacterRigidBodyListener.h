// hknpCharacterRigidBodyListener: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hknpCharacterRigidBody;

class hknpCharacterRigidBodyListener : public hkReferencedObject
{
public:
    virtual ~hknpCharacterRigidBodyListener();
    virtual void filterContactPoint();
    virtual void onPostCollide();
    virtual void onPostSolve(hknpCharacterRigidBody *);
};   // 0x10
