// hknpFirstPersonGunBulletListener: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkVector4f;
struct hknpBodyId;
class hknpFirstPersonGun;
class hknpWorld;

class hknpFirstPersonGunBulletListener : public hkReferencedObject
{
public:
    virtual ~hknpFirstPersonGunBulletListener();
    virtual void bulletCreatedCallback(hknpBodyId, hknpWorld *);
    virtual void bulletDeletedCallback(hknpBodyId, hknpWorld *);
    virtual void gunFiredCallback(const hkVector4f *, const hkVector4f *);
    virtual void gunStateChangedCallback(hknpFirstPersonGun *);
};   // 0x10
