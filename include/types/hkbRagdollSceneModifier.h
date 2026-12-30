// hkbRagdollSceneModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbSceneModifier.h"

class hkbPhysicsInterface;
struct hkbSceneCharacters;

class hkbRagdollSceneModifier : public hkbSceneModifier
{
public:
    virtual ~hkbRagdollSceneModifier();
    virtual void modify(hkbSceneCharacters &, float);

    hkbPhysicsInterface *m_physicsInterface;   // 0x10
};   // 0x18
