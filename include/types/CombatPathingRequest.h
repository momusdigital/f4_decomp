// CombatPathingRequest: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "types/BSPathingStart.h"
#include "BSTArray_inst.h"
#include "BSTArray.h"
#include "f4_common.h"
#include "NiPointer.h"
#include "types/BSPathingRequest.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSPathingAvoidNode;
class BSPathingRequest;
class BSPathingStart;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class CombatNavmeshSearch;
class CombatPathBuilder;
class CombatPathingSearchArea;
class NiPoint3;

class CombatPathingRequest : public BSPathingRequest
{
public:
    virtual ~CombatPathingRequest();
    virtual bool SetupSearch(CombatNavmeshSearch *);
    virtual bool StartSearch(CombatNavmeshSearch *);
    virtual bool FinishSearch(CombatNavmeshSearch *);
    virtual void FinishedPath();
    virtual void FinishedSearch(CombatNavmeshSearch *);
    virtual void FinishedBuilding(CombatPathBuilder *);
    virtual unsigned int GetBuilderType() const;
    virtual void CreateBuilder();
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    bool QFlag(int) const;
    virtual bool UpdateRequest();
    void SetSearchType(int);
    void AddAvoidNode(const BSPathingAvoidNode &);
    float GetSpeed() const;
    virtual void CopyTo(BSPathingRequest *) const;
    bool CheckLocationBlocked(const NiPoint3 &, float) const;
    bool CheckGoalLocation(const NiPoint3 &, float) const;
    bool CheckLocationPreferred(const NiPoint3 &) const;
    void AddAlternatePathStart(const BSPathingStart &);
    void AddSearchArea(const CombatPathingSearchArea *, unsigned short);
    void RemoveSearchAreas(unsigned short);
    void SetSearchArea(CombatPathingSearchArea *);
    const NiPointer<CombatPathingSearchArea> &QSearchArea() const;
    virtual void Write(BSPathingStreamWrite &) const;
    virtual void Read(BSPathingStreamRead &);

    __declspec(align(4)) uint8_t hActor[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x140
    __declspec(align(4)) uint8_t Flags[0x4];   // CombatFlagsT<int>, 0x144
    float fTargetHeight;   // 0x148
    float fSearchRadius;   // 0x14c
    float fSearchDistance;   // 0x150
    NiPointer<CombatPathingSearchArea> spSearchArea;   // 0x158
    __declspec(align(8)) uint8_t spUpdatingPath[0x8];   // BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>, 0x160

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetFlag(int, bool);
    static unsigned int GenerateClassType(const char *);
    bool CheckLocation(const NiPoint3 &) const;
    void AddAlternatePathStarts(const BSTArray<BSPathingStart,BSTArrayHeapAllocator> &);
};   // 0x168
