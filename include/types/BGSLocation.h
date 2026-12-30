// BGSLocation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "TESForm.h"
#include "types/BGSKeywordForm.h"
#include "types/TESFullName.h"

class BGSEncounterZone;
class BGSKeyword;
class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSLocationRefType;
class BGSMusicType;
class BGSSaveFormBuffer;
class BGSSaveGameBuffer;
struct OverrideData;
class QueuedPromoteLocationReferencesTask;
struct SpecialRefData;
struct SpecialRefMetaData;
class TESFaction;
class TESFile;
class TESObjectREFR;
struct UniqueNPCData;
struct UnloadedRefData;

class BGSLocation : public TESForm, public TESFullName, public BGSKeywordForm
{
public:
    virtual ~BGSLocation();
    virtual void InitializeData();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();
    BGSEncounterZone *GetEncounterZone(bool) const;
    BGSLocation *FindLocationWithKeyword(const BGSKeyword *);
    void SetLocationCleared(bool);
    void Reset();
    static bool IsBoss(const TESObjectREFR &);
    bool LoadPersistentRefChunk(BSTArray<UnloadedRefData,BSTArrayHeapAllocator> &);
    void LoadLocation();
    void HandleLocationLoad();
    void UnloadLocation();
    void FinishLoadingLocation();
    static void FillUnloadedRefDataForRef(TESObjectREFR *, UnloadedRefData &);
    bool HasRefType(BGSLocationRefType *, unsigned int *) const;
    bool IsRefAtLocation(const TESObjectREFR *, bool) const;
    void SetKeywordData(BGSKeyword *, float);
    unsigned int GetRefTypeFlagValueCount(BGSLocationRefType *, int, bool, unsigned int *, bool);
    bool CheckLocationCleared(unsigned int, bool);
    void AddSpecialRef(TESObjectREFR *);
    void AddNewSpecialRef(TESObjectREFR *, BGSLocationRefType *);
    static void RemoveNewRefFromInvalidLocations(TESObjectREFR &);
    static bool IsRefDisabled(unsigned int);
    static void ClearCreatedRef(TESObjectREFR &);
    static void SetRefMetaData(unsigned int, const SpecialRefMetaData &);
    static void SetRefMetaDataFlag(unsigned int, int, bool);
    static void SetRefMetaDataSeenTime(unsigned int, unsigned int);
    static TESFaction *GetUnreportedCrimeFactionForRef(TESObjectREFR *);
    static void AddLocationLink(const BGSLocation &, const BGSLocation &, const BGSKeyword &);
    static void RemoveLocationLink(const BGSLocation &, const BGSLocation &, const BGSKeyword &);
    static bool AreLocationsLinked(const BGSLocation &, const BGSLocation &, const BGSKeyword &);
    static void SaveGameStaticData(BGSSaveGameBuffer *);
    static void LoadGameStaticData(BGSLoadGameBuffer *);
    static void KillSDM();
    virtual void SaveGame(BGSSaveFormBuffer *);
    virtual void LoadGame(BGSLoadFormBuffer *);
    virtual void Revert(BGSLoadFormBuffer *);

    BGSLocation *pParentLoc;   // 0x50
    TESFaction *pUnreportedCrimeFaction;   // 0x58
    BGSMusicType *pMusicType;   // 0x60
    BGSEncounterZone *pZone;   // 0x68
    __declspec(align(4)) uint8_t hWorldLocMarker[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x70
    float fWorldLocRadius;   // 0x74
    float fActorFadeMult;   // 0x78
    __declspec(align(4)) uint8_t hHorseLocMarker[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x7c
    BSTArray<SpecialRefData,BSTArrayHeapAllocator> SpecialRefsA;   // 0x80
    BSTArray<UniqueNPCData,BSTArrayHeapAllocator> UniqueNPCsA;   // 0x98
    OverrideData *pOverrideData;   // 0xb0
    BSTArray<unsigned int,BSTArrayHeapAllocator> NewUnloadedRefsA;   // 0xb8
    __declspec(align(8)) uint8_t NewSpecialRefsA[0x18];   // BSTArray<BSTTuple<BGSLocationRefType *,unsigned int>,BSTArrayHeapAllocator>, 0xd0
    NiPointer<QueuedPromoteLocationReferencesTask> spPromoteRefsTask;   // 0xe8
    __declspec(align(8)) uint8_t PromotedRefsArray[0x18];   // BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocato, 0xf0
    int iLoadedCount;   // 0x108
    unsigned int uiFileOffset;   // 0x10c
    __declspec(align(8)) uint8_t KeywordDataA[0x18];   // BSTArray<BGSLocation::KEYWORD_DATA,BSTArrayHeapAllocator>, 0x110
    BSSpinLock LocLoadedLock;   // 0x128
    unsigned int uiLastChecked;   // 0x130
    bool bCleared;   // 0x134
    bool bEverCleared;   // 0x135
    BSReadWriteLock kLocker;   // 0x138

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetEncounterZone(BGSEncounterZone *);
    bool QLocationCleared() const;
    bool QLocationEverCleared() const;
    unsigned int GetBossCount() const;
    bool QLoaded() const;
    float GetKeywordData(BGSKeyword *) const;
    void OutputSpecialRefData() const;
    void AddNewUnloadedRef(TESObjectREFR *);
    static bool IsRefDead(unsigned int);
    static bool IsRefDestroyed(unsigned int);
    static void RevertStaticData(BGSLoadGameBuffer *);
};   // 0x140
