// hkbBehaviorClientListener: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkbBehaviorClient;
class hkbBehaviorGraphInternalState;
class hkbBehaviorInfo;

class hkbBehaviorClientListener
{
public:
    virtual ~hkbBehaviorClientListener();
    virtual void onCharacterAdded(hkbBehaviorClient *, unsigned __int64, const char *);
    virtual void onCharacterRemoved(hkbBehaviorClient *, unsigned __int64, const char *);
    virtual void onCharacterHidden(hkbBehaviorClient *, unsigned __int64, const char *);
    virtual void onCharacterShown(hkbBehaviorClient *, unsigned __int64, const char *);
    virtual void onCharacterActivated(hkbBehaviorClient *, unsigned __int64, const char *);
    virtual void onCharacterDeactivated(hkbBehaviorClient *, unsigned __int64, const char *);
    virtual void onCharacterSkinChanged(hkbBehaviorClient *, unsigned __int64);
    virtual void onCharacterBehaviorChanged(hkbBehaviorClient *, unsigned __int64, const char *, const hkbBehaviorInfo &);
    virtual void OnCharacterStepped(hkbBehaviorClient *, unsigned __int64, float);
    virtual void onCharacterSelectedChanged(hkbBehaviorClient *, unsigned __int64, int);
    virtual void onSimulationStateChanged(hkbBehaviorClient *, int);
    virtual void onBehaviorEventsChanged(hkbBehaviorClient *, unsigned __int64, const char *);
    virtual void onEventRaised(hkbBehaviorClient *, unsigned __int64, const char *, bool, int);
    virtual void onVariableValueChanged(hkbBehaviorClient *, unsigned __int64, int);
    virtual void onActiveNodesChanged(hkbBehaviorClient *, unsigned __int64);
    virtual void onBehaviorInternalStateChanged(hkbBehaviorClient *, unsigned __int64, hkbBehaviorGraphInternalState *);
};   // 0x8
