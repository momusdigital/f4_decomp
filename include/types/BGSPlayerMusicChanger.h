// BGSPlayerMusicChanger: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSingletonImplicit.h"
#include "types/BGSActorCellEvent.h"

class Actor;
struct BGSActorCellEvent;
struct BGSActorDeathEvent;
class BGSLoadGameBuffer;
class BGSMusicType;
class BGSSaveGameBuffer;
class PlayerCharacter;

class BGSPlayerMusicChanger : public BSTEventSink<BGSActorCellEvent>, public BSTEventSink<BGSActorDeathEvent>, public BSTSingletonImplicit<BGSPlayerMusicChanger>
{
public:
    virtual ~BGSPlayerMusicChanger();
    virtual int ProcessEvent(const BGSActorDeathEvent &, BSTEventSource<BGSActorDeathEvent> *);
    virtual int ProcessEvent(const BGSActorCellEvent &, BSTEventSource<BGSActorCellEvent> *);
    void SetPlayer(PlayerCharacter *);
    void Revert();
    void SaveGame(BGSSaveGameBuffer *);
    void LoadGame(BGSLoadGameBuffer *);

    Actor *pPlayer;   // 0x10
    BGSMusicType *pLastCellMusic;   // 0x18
};   // 0x20
