// DetectionListener: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiRefObject.h"

class ActorKnowledge;

class DetectionListener : public NiRefObject
{
public:
    virtual ~DetectionListener();
    virtual int DetectionUpdated(ActorKnowledge *);
    virtual void DetectionListenerAdded(ActorKnowledge *);
    virtual void DetectionListenerRemoved(ActorKnowledge *);
};   // 0x10
