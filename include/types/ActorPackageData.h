// ActorPackageData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class ActorPackageLoadFormBuffer;
class BGSSaveFormBuffer;
class IProcedureTreeExecState;
class TESPackage;

class ActorPackageData
{
public:
    virtual ~ActorPackageData();
    virtual int GetPackageType();
    virtual IProcedureTreeExecState *GetProcedureExecState();
    virtual void SetProcedureExecState(IProcedureTreeExecState &);
    virtual void ClearProcedureExecState();
    virtual void SaveGame(BGSSaveFormBuffer *);
    virtual void LoadGame(ActorPackageLoadFormBuffer *);
    virtual void InitLoadGame(ActorPackageLoadFormBuffer *);
    virtual void ResetPackData(TESPackage *);
    static ActorPackageData *CreateActorPackageData(TESPackage *);
    static ActorPackageData *CreateActorPackageDataFromType(int);
};   // 0x8
