// Functions of game/misc/MiscStatsSL in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/BGSLoadGameBuffer.h"

// @f4 0x140d558e0  game/misc/MiscStatsSL.cpp:69
// An interned string.  src: f4decomp_symbols.json (BSFixedString constructor and destructor)
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* pData;
};


// BGSLoadGameBuffer::LoadStringA(BSFixedStringCS&).  src: PC_PDB_2019 0x140d06d40
void BGSLoadGameBuffer_LoadStringA_BSFixedString(BGSLoadGameBuffer* apLoadGameBuffer, BSFixedString& arFixedString);

// PlayerCharacter::OnLoadGameCompleted().  src: PC_PDB_2019 0x140eb07f0
class PlayerCharacter;
void PlayerCharacter_OnMiscStatsLoaded(PlayerCharacter* apPlayer);

// The player.  src: PC_PDB_2019 0x140eb07f0 (this of OnLoadGameCompleted)
extern PlayerCharacter* pPlayer_2;

// The miscellaneous statistics shown in the Pip-Boy.  src: PC_PDB_2019 MiscStatManager
namespace MiscStatManager {
    bool QueryStat(const BSFixedString& arStatID, int& arValue);
    int SetVal(const BSFixedString& arStatID, int aiValue);
    void LoadGame(BGSLoadGameBuffer& arLoadGameBuffer);
}

// Reads the saved statistics and sets each one that still exists, then tells the player the load is done.
// src: PC_PDB_2019 0x140d558e0
void MiscStatManager::LoadGame(BGSLoadGameBuffer& arLoadGameBuffer)
{
    uint32_t numStats = 0;
    arLoadGameBuffer.LoadDataEndian(&numStats, sizeof(numStats), sizeof(numStats));
    BSFixedString arStatID;
    int ivalue = 0;
    for (uint32_t i = 0; i < numStats; ++i) {
        BGSLoadGameBuffer_LoadStringA_BSFixedString(&arLoadGameBuffer, arStatID);
        char ctype = 0;
        arLoadGameBuffer.LoadDataEndian(&ctype, sizeof(ctype), sizeof(ctype));
        arLoadGameBuffer.LoadDataEndian(&ivalue, sizeof(ivalue), sizeof(ivalue));
        int iunused;
        if (QueryStat(arStatID, iunused)) {
            SetVal(arStatID, ivalue);
        }
    }
    PlayerCharacter_OnMiscStatsLoaded(pPlayer_2);
}
