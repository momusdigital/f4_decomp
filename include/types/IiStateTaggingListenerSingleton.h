// IiStateTaggingListenerSingleton: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkbContext;
class hkbStateMachine;

class IiStateTaggingListenerSingleton
{
public:
    virtual ~IiStateTaggingListenerSingleton();
    virtual void OnStateListenerEnterImpl(const hkbContext &, const hkbStateMachine &, int, int);
    virtual void OnStateListenerExitImpl(const hkbContext &, const hkbStateMachine &, int, int);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void OnStateListenerEnter(const hkbContext &, const hkbStateMachine &, int, int);
    static void OnStateListenerExit(const hkbContext &, const hkbStateMachine &, int, int);
};   // 0x8
