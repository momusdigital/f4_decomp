// EscortActorPackageData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ActorPackageData.h"

class Actor;
class TESBoundObject;
class TESEscortPackageData;
class TESPackage;

class EscortActorPackageData : public ActorPackageData
{
public:
    virtual ~EscortActorPackageData();
    int GetNumEscortedActorsOfType(Actor *, TESBoundObject *);

    __declspec(align(4)) uint8_t hActor[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x8
    TESPackage *pPackage;   // 0x10
    const TESEscortPackageData *pPackageData;   // 0x18
    __declspec(align(8)) uint8_t EscortedActors[0x10];   // BSSimpleList<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >, 0x20
};   // 0x30
