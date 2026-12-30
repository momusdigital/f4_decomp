// CombatPathingRequestAdapter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/CombatPathingRequest.h"

class BGSSaveGameBuffer;

class BSPathingRequest;
class CombatPathingRequestAdapter : public CombatPathingRequest
{
public:
    virtual ~CombatPathingRequestAdapter();
    virtual void SaveGame(BGSSaveGameBuffer *) const;

    __declspec(align(8)) uint8_t spRequest[0x8];   // BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x168

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    BSPathingRequest *GetAdaptedRequest();
};   // 0x170
