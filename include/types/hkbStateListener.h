// hkbStateListener: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkbContext;
class hkbStateMachine;

class hkbStateListener : public hkReferencedObject
{
public:
    virtual ~hkbStateListener();
    virtual void onEnterImplementation(const hkbContext &, hkbStateMachine &);
    virtual void onUpdateImplementation(const hkbContext &, float, hkbStateMachine &);
    virtual void onExitImplementation(const hkbContext &, hkbStateMachine &);
    virtual hkbStateListener *clone();
};   // 0x10
