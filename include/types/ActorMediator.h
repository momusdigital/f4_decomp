// ActorMediator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"

class BGSActionData;
struct BSAnimationGraphEvent;

class ActorMediator : public BSTSingletonSDM<ActorMediator,BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<BSAnimationGraphEvent>
{
public:
    virtual ~ActorMediator();
    bool DoAction(BGSActionData &);
    static void SetEventTraceActorID(unsigned int);
    bool DoActionGetEvent(BGSActionData &);
    bool DoActionRunEvent(BGSActionData &);

    void *pCallback;   // function *, 0x10
};   // 0x18
