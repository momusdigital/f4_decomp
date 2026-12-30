// Functions of game/misc/Main in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdlib.h>
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "types/ExtraDataList.h"
#include "types/GridCellArray.h"
#include "types/BGSStoryTeller.h"
#include "types/TESObjectLAND.h"
#include "types/NavMeshArray.h"
#include "types/TESFullName.h"
#include "types/INTERIOR_DATA.h"

// @f4 0x140d3f5c0  game/misc/Main.cpp:7941
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Main_InitStartCell {
#define NIPOINT3_SPECIAL_MEMBERS

class TESFile;
class TESWorldSpace;

// src: PC_PDB_2019
class BSFixedString {
public:
    BSFixedString(const char* text);
    ~BSFixedString();

private:
    const char* data;
};




// src: PC_PDB_2019
class TESObjectCELL : public TESForm, public TESFullName {
public:
    void GetWorldXandY(float& x, float& y) const;
    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    TESWorldSpace* GetWorldSpace() const { if (IsInterior()) return 0; return pWorldSpace; }

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    ExtraDataList* spExtraList;
    INTERIOR_DATA* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    struct {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase count;
    } ReferencesA;
    void* spAutoWater;
    struct {
        void* allocationContext;
        unsigned int size;
        unsigned int capacity;
        unsigned int freeCount;
        unsigned int freeIndex;
        const void* sentinel;
        void* allocator;
        void* entries;
    } WaterSet;
    BSSpinLock kSpinLock;
    union {
        TESWorldSpace* pWorldSpace;
        unsigned int iTempDataOffset;
    };
};

// src: PC_PDB_2019
class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* LoadCell(int x, int y) throw();
};

// src: PC_PDB_2019
class TESDataHandler {
public:
    TESForm* GetFormOfTypeAtIndex(unsigned char type, unsigned int index);
    TESWorldSpace* GetExtCellDataFromFileByEditorID(const char* editorID, int& x, int& y);
    TESObjectCELL* GetCellFromCellCoord(int x, int y, TESWorldSpace* world, bool load) throw();
    void SetMasterFileLargeBuffer(int size);
};


// src: PC_PDB_2019
class TES {
public:
    void CancelMasterFileLoads();
    void ResumeMasterFileLoads();
    void LoadInterior(TESObjectCELL* cell, const NiPoint3* position);
    void LeaveInterior(const NiPoint3* position);
    void InitGridCells(const NiPoint3& position, bool attach);

    TESObjectCELL* bufferedCell;
    GridCellArray* distantGrid;
    GridCellArray* loadedGrid;
    GridCellArray* gridCells;
};


// src: PC_PDB_2019
class Main {
public:
    static void DoBeforeNewOrLoad();
};

namespace SendHUDMessage {
    void ShowHUD();  // src: PC_PDB_2019
}

extern TES* tes_2;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern bool Main_bGameSystemsShouldUpdate;
extern const char* sStartingCell_uValue_str;
extern const char* sStartingWorld_uValue_str;
extern const char* sStartingCellX_uValue_str;
extern const char* sStartingCellY_uValue_str;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern const float real_45000000;
extern const float HALF_CELL_WIDTH_FLOAT;

namespace {

// src: PC_PDB_2019
struct FindStartingWorld {
    TESWorldSpace* world;
    BSFixedString editorID;
};

}  // namespace

TESForm* TESForm_GetFormByEditorID_char(const char* editorID);
void TES_SetWorldSpace(TES* tes, TESWorldSpace* world, bool load);
void TESDataHandler_ForEachFormOfType_FindStartingWorld(TESDataHandler* dataHandler, unsigned int type, FindStartingWorld& func) throw();

namespace {

// src: PC_PDB_2019 0x140d3f5c0
bool Main_InitStartCell(TESObjectCELL*& apOutStartCell)
{
    tes_2->CancelMasterFileLoads();
    bool initGrid = true;
    apOutStartCell = nullptr;
    NiPoint3 pos(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z);

    if (strlen(sStartingCell_uValue_str)) {
        apOutStartCell = static_cast<TESObjectCELL*>(TESForm_GetFormByEditorID_char(sStartingCell_uValue_str));
        if (!apOutStartCell) {
            int iy;
            int ix;
            ix = 0;
            iy = 0;
            TESWorldSpace* world = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetExtCellDataFromFileByEditorID(sStartingCell_uValue_str, ix, iy);
            if (world) {
                Main::DoBeforeNewOrLoad();
                SendHUDMessage::ShowHUD();
                Main_bGameSystemsShouldUpdate = true;
                BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->RunStartUpQuests();
                TES_SetWorldSpace(tes_2, world, true);
                pos.x = static_cast<float>(ix * 4096) + real_45000000;
                pos.y = static_cast<float>(iy * 4096) + real_45000000;
                pos.z = 0.0f;
                tes_2->LeaveInterior(&pos);
                apOutStartCell = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetCellFromCellCoord(ix, iy, world, false);
                goto finish;
            }
        }
    } else if (strlen(sStartingCellX_uValue_str) && strlen(sStartingCellY_uValue_str)) {
        int ix = atoi(sStartingCellX_uValue_str);
        int iy = atoi(sStartingCellY_uValue_str);
        TESWorldSpace* world = static_cast<TESWorldSpace*>(BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetFormOfTypeAtIndex(0x4a, 0));
        FindStartingWorld func = {world, sStartingWorld_uValue_str};
        TESDataHandler_ForEachFormOfType_FindStartingWorld(BSTSingletonSDMBase_pinstanceS_TESDataHandler, WRLD_ID, func);
        if (world) {
            apOutStartCell = world->LoadCell(ix, iy);
            if (!apOutStartCell) {
                apOutStartCell = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetCellFromCellCoord(ix, iy, world, true);
            }
        }
    }

    if (apOutStartCell) {
        Main::DoBeforeNewOrLoad();
        SendHUDMessage::ShowHUD();
        Main_bGameSystemsShouldUpdate = true;
        if (apOutStartCell) {
            if (apOutStartCell->IsInterior()) {
                tes_2->LoadInterior(apOutStartCell, &pos);
            } else {
                TES_SetWorldSpace(tes_2, apOutStartCell->GetWorldSpace(), true);
                apOutStartCell->GetWorldXandY(pos.x, pos.y);
                pos.x += HALF_CELL_WIDTH_FLOAT;
                pos.y += HALF_CELL_WIDTH_FLOAT;
                pos.z = 0.0f;
                tes_2->LeaveInterior(&pos);
            }
            initGrid = false;
        }
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->SetMasterFileLargeBuffer(-1);
        if (initGrid) {
            tes_2->InitGridCells(pos, true);
            tes_2->gridCells->AttachAllLand3D();
        }
    }

finish:
    tes_2->ResumeMasterFileLoads();
    return apOutStartCell == nullptr;
}

}  // namespace
}   // namespace ns_Main_InitStartCell
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
