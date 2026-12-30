// bhkNPCollisionObjectBase: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiTFlags.h"
#include "types/NiCollisionObject.h"

class NiRTTI;
class NiTransform;

class bhkNPCollisionObjectBase : public NiCollisionObject
{
public:
    virtual ~bhkNPCollisionObjectBase();
    virtual void LockMotionImpl();
    virtual const NiRTTI *GetRTTI() const;
    void SetBit(bool, unsigned short);
    void SetSceneGraphTransformAndNotify(const NiTransform &);

    NiTFlags<unsigned short,bhkNPCollisionObjectBase> m_uFlags;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void SetTransChangeCallback(void *);
    void SetSetLocal(bool);
    void LockMotion();
    void NotifyTransChange(unsigned int);
};   // 0x20
