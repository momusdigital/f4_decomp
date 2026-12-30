// QuestPathingRequest: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSPathingRequest.h"
#include "types/TeleportPath.h"

class BSPathingLocation;

class QuestPathingRequest : public BSPathingRequest
{
public:
    virtual ~QuestPathingRequest();
    void SetStraightLinePath(bool);
    void SetFallbackStartAndEnd(BSPathingLocation &, BSPathingLocation &);

    TeleportPath TelPath;   // 0x140

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetClassType();
    bool GetStraightLinePath();
    void AddOptionalStart(const BSPathingLocation &, bool, float, const bool);
};   // 0x190
