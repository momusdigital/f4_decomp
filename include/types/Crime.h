// Crime: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "BSReadWriteLock.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class TESBoundObject;
class TESFaction;
class TESForm;

class AITimeStamp;
class Crime
{
public:
    int GetCrimeType() const;
    float QWeight() const;
    void ClearActorKnowList();
    bool ShouldCrimeBeRemoved();
    void SaveGame(BGSSaveGameBuffer *);
    void LoadGame(BGSLoadGameBuffer *);
    unsigned int CalculateValueofStolenItem() const;

    unsigned int iRefCount;   // 0x0
    int ecrime;   // 0x4
    __declspec(align(4)) uint8_t hCrimetarget[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x8
    __declspec(align(4)) uint8_t hCriminal[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0xc
    bool breported;   // 0x10
    TESBoundObject *pObjectStolen;   // 0x18
    unsigned int iNumberstolen;   // 0x20
    __declspec(align(8)) uint8_t pActorsknowofCrime[0x18];   // BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>, 0x28
    TESForm *pOwnership;   // 0x40
    unsigned int iCrimeNumber;   // 0x48
    bool bguardrespond;   // 0x4c
    unsigned int iCrimeStamp;   // 0x50
    AITimeStamp fCrimeTimeStamp;   // 0x54
    unsigned int iCrimeGoldAdded;   // 0x58
    TESFaction *pCrimeFaction;   // 0x60
    bool bCanNotRemove;   // 0x68
    unsigned short iNumberComments;   // 0x6a
    unsigned int iValue;   // 0x6c
    float fWeight;   // 0x70
    bool bProcessed;   // 0x74
    unsigned int iCrimeDay;   // 0x78
    BSReadWriteLock Lock;   // 0x7c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool GetReportedflag() const;
    void SetCrimeGoldAdded(unsigned int);
    void SetCrimeFaction(TESFaction *);
    void SetGuardResponding(bool);
    AITimeStamp GetCrimeStamp();
    bool IsCrimeViolent();
};   // 0x88
