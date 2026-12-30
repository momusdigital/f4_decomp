// ActorCause: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

class ActorCause
{
public:
    bool IsValid();
    void DecRefCount();
    void IncRefCount();
    int GetActorCauseID();
    static ActorCause *GetActorCauseByID(int);
    static void ClearActor(Actor *);
    void SaveGame(BGSSaveGameBuffer *);
    static void SaveActorCausesList(BGSSaveGameBuffer *);
    static void LoadActorCausesList(BGSLoadGameBuffer *);
    static void InitLoadActorCausesList(BGSLoadGameBuffer *);

    __declspec(align(4)) uint8_t hActor[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x0
    NiPoint3 kOrigin;   // 0x4
    int iActorCauseID;   // 0x10
    int iRefCount;   // 0x14

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Invalidate();
    int GetRefCount();
    void LoadGame(BGSLoadGameBuffer *);
    static void RevertActorCausesList(BGSLoadGameBuffer *);
};   // 0x18
