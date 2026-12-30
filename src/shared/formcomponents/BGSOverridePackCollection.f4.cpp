// Functions of shared/formcomponents/BGSOverridePackCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "NiObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140145b20  shared/formcomponents/BGSOverridePackCollection.cpp:69
// src: PC_PDB_2019 0x140145b20
extern __declspec(thread) unsigned int etMemContextS;

class TESFile {};

class BGSOverridePackCollection {
public:
    void LoadOverridePack(TESFile* apFile);
    unsigned __int64 base;
    unsigned __int64 pSpectatorOverRidePackList;
    unsigned __int64 pObserveCorpseOverRidePackList;
    unsigned __int64 pGuardWarnOverRidePackList;
    unsigned __int64 pEnterCombatOverRidePackList;
    unsigned __int64 pFollowerCommandPackList;
    unsigned __int64 pElevatorOverRidePackList;
};

int TESFile_GetTESChunk(TESFile* apFile);
bool TESFile_GetChunkData_uint(TESFile* apFile, void* apOut, unsigned int aSize);

// src: PC_PDB_2019 0x140145b20
struct ScopedTag {
    ScopedTag() : saved(etMemContextS) { etMemContextS = 0x62; }
    ~ScopedTag() { etMemContextS = saved; }
    unsigned int saved;
};

void BGSOverridePackCollection::LoadOverridePack(TESFile* apFile)
{
    ScopedTag scope;
    if (!apFile)
        return;
    unsigned int uitempint;
    switch (TESFile_GetTESChunk(apFile)) {
    case 0x524f434f: uitempint = 0; TESFile_GetChunkData_uint(apFile, &uitempint, 4); pObserveCorpseOverRidePackList = uitempint; break;
    case 0x524f4345: uitempint = 0; TESFile_GetChunkData_uint(apFile, &uitempint, 4); pEnterCombatOverRidePackList = uitempint; break;
    case 0x4c504346: uitempint = 0; TESFile_GetChunkData_uint(apFile, &uitempint, 4); pFollowerCommandPackList = uitempint; break;
    case 0x524c4352: uitempint = 0; TESFile_GetChunkData_uint(apFile, &uitempint, 4); pElevatorOverRidePackList = uitempint; break;
    case 0x524f5053: uitempint = 0; TESFile_GetChunkData_uint(apFile, &uitempint, 4); pSpectatorOverRidePackList = uitempint; break;
    case 0x524f5747: uitempint = 0; TESFile_GetChunkData_uint(apFile, &uitempint, 4); pGuardWarnOverRidePackList = uitempint; break;
    }
}
