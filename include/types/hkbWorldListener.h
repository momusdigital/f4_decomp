// hkbWorldListener: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkbBehaviorGraph;
class hkbCharacter;
class hkbEvent;
class hkbWorld;

class hkbWorldListener
{
public:
    virtual ~hkbWorldListener();
    virtual void characterAddedCallback(hkbCharacter *);
    virtual void characterRemovedCallback(hkbCharacter *);
    virtual void characterBehaviorChangedCallback(hkbCharacter *, hkbBehaviorGraph *);
    virtual void activeNodesChangedCallback(hkbCharacter *);
    virtual void characterActivatedCallback(hkbCharacter *);
    virtual void characterDeactivatedCallback(hkbCharacter *);
    virtual void eventRaisedCallback(hkbCharacter *, const hkbEvent &, bool);
    virtual void postGenerateCallback(hkbCharacter *, float);
    virtual void postLinkCallback(hkbCharacter *, hkbBehaviorGraph *);
    virtual void worldDeletedCallback(hkbWorld *);
};   // 0x8
