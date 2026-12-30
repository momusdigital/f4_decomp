// hkbCharacterControllerSceneModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbSceneModifier.h"

class hkbPhysicsInterface;
struct hkbSceneCharacters;

class hkbCharacterControllerSceneModifier : public hkbSceneModifier
{
public:
    virtual ~hkbCharacterControllerSceneModifier();
    virtual void modify(hkbSceneCharacters &, float);

    hkbPhysicsInterface *m_physicsInterface;   // 0x10
    bool m_stepPhysicsOnlyIfNecessary;   // 0x18
};   // 0x20
