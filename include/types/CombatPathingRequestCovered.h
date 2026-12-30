// CombatPathingRequestCovered: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/CombatCoveredPathParameters.h"
#include "types/CombatPathingRequest.h"

class BGSLoadGameBuffer;
class CombatCoverSearch;
class CombatNavmeshSearch;

class CombatPathingRequestCovered : public CombatPathingRequest
{
public:
    virtual ~CombatPathingRequestCovered();
    virtual void FinishedSearch(CombatNavmeshSearch *);
    virtual void LoadGame(BGSLoadGameBuffer *);
    static unsigned int GetClassType();

    NiPointer<CombatCoverSearch> spCoverSearch;   // 0x168
    __declspec(align(8)) uint8_t spPath[0x8];   // BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>, 0x170
    CombatCoveredPathParameters Parameters;   // 0x178
    unsigned int uiPathNode;   // 0x188
};   // 0x190
