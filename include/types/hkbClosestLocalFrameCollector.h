// hkbClosestLocalFrameCollector: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkLocalFrameCollector.h"
#include "types/hkbHandle.h"

class hkLocalFrame;
class hkLocalFrameGroup;
class hkReferencedObject;
class hkbCharacter;

class hkbClosestLocalFrameCollector : public hkLocalFrameCollector
{
public:
    virtual ~hkbClosestLocalFrameCollector();
    virtual void addFrame(const hkLocalFrame *, float);
    void setRigidBody(hkReferencedObject *);
    void setCharacterAndBone(hkbCharacter *, short);
    void setMinimumDistance(float);
    void setGroup(const hkLocalFrameGroup *);

    hkbHandle m_handle;   // 0x10
    float m_closestDist;   // 0x40
    hkbHandle m_defaultHandle;   // 0x48
    float m_minDistance;   // 0x78
    const char *m_localFrameName;   // 0x80
    const hkLocalFrameGroup *m_group;   // 0x88
};   // 0x90
