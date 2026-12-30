// HighActorCuller: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/BSFadeNodeCuller.h"
#include "types/MobIterOperator.h"

class Actor;
class BSMultiBound;
class BSMultiBoundNode;
class BSMultiBoundSphere;
class NiCamera;

class HighActorCuller : public MobIterOperator
{
public:
    virtual ~HighActorCuller();
    void Init(NiCamera *);
    virtual void Operate(Actor *);
    void Run(NiCamera *);

    BSFadeNodeCuller Culler;   // 0x10
    NiPointer<BSMultiBoundNode> spMBNode;   // 0x130
    NiPointer<BSMultiBound> spMB;   // 0x138
    NiPointer<BSMultiBoundSphere> spMBSphere;   // 0x140
};   // 0x148
