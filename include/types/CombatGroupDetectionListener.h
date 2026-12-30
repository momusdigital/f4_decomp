// CombatGroupDetectionListener: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/DetectionListener.h"

class ActorKnowledge;
class CombatGroup;

class CombatGroupDetectionListener : public DetectionListener
{
public:
    virtual ~CombatGroupDetectionListener();
    virtual void ClearCombatGroup();
    virtual int DetectionUpdated(ActorKnowledge *);

    CombatGroup *pCombatGroup;   // 0x10
};   // 0x18
