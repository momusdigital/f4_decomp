// AlarmPackage: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSimpleList.h"
#include "types/TESPackage.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class Crime;
class TESForm;

class AlarmPackage : public TESPackage
{
public:
    virtual ~AlarmPackage();
    virtual void Copy(TESForm *);
    BSSimpleList<Crime *> *GetCrimeList();
    bool IsCrimeInList(Crime *);
    virtual void SaveGame(BGSSaveFormBuffer *);
    virtual void LoadGame(BGSLoadFormBuffer *);

    BSSimpleList<Crime *> Crimes;   // 0xc8
    bool bForceGreet;   // 0xd8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void AddCrime(Crime *);
};   // 0xe0
