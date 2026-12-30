// Functions of game/interface/companionapp/commands/SetCustomMapMarkerCommand in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include "TESForm.h"
#include "types/TESObjectCELL.h"

// @f4 0x1409fa080  game/interface/companionapp/commands/SetCustomMapMarkerCommand.cpp:56
namespace ns_SetCustomMapMarkerCommand_DoExecute {


class TESWorldSpace : public TESForm {
public:
    enum { kNoMapCoordinateAdjustment = 0x40 };
    void AdjustMapMarkerCoord(NiPoint3&, bool);

    unsigned char worldData[0x68];
    unsigned char worldFlags;
};

class TESObjectREFR : public TESForm {
public:
    TESWorldSpace* GetWorldspace();

    unsigned char referenceData[0x98];
    TESObjectCELL* parentCell;
};

class PlayerCharacter : public TESObjectREFR {
public:
    void SetPlayerMapMarker(const NiPoint3&, TESForm*);
};

extern "C" PlayerCharacter* pPlayer_2;

class WorldCameraMode {
public:
    static TESWorldSpace* DetermineMapWorld();
};

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
protected:
    static void UpdateInitState(char*, unsigned int*);

public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t, unsigned int, bool);
};

class PipboyCommandResult {
public:
    PipboyCommandResult(unsigned int, bool, bool);

private:
    void* resultData;
    unsigned int commandID;
    bool succeeded;
    bool complete;
};

class PipboyCommand {
public:
    virtual ~PipboyCommand();
    virtual const PipboyCommandResult* DoExecute() = 0;

protected:
    unsigned int commandID;
    unsigned char commandData[0x1c];
};

class SetCustomMapMarkerCommand : public PipboyCommand {
public:
    const PipboyCommandResult* DoExecute() override;

private:
    float x, y;
    bool localMap;
};

// src: PC_PDB_2019 0x1409fa080
const PipboyCommandResult* SetCustomMapMarkerCommand::DoExecute()
{
    TESForm* area;
    if (localMap) {
        if (pPlayer_2->GetWorldspace())
            area = pPlayer_2->GetWorldspace();
        else
            area = pPlayer_2->parentCell;
    } else {
        area = WorldCameraMode::DetermineMapWorld();
    }
    if (area) {
        NiPoint3 markerMapCoord = { x, y, 0.0f };
        if (!localMap && !(static_cast<TESWorldSpace*>(area)->worldFlags & TESWorldSpace::kNoMapCoordinateAdjustment))
            static_cast<TESWorldSpace*>(area)->AdjustMapMarkerCoord(markerMapCoord, true);
        pPlayer_2->SetPlayerMapMarker(markerMapCoord, area);
    }
    void* storage = MemoryManager::GetSingleton().Allocate(sizeof(PipboyCommandResult), 0, false);
    return storage ? new (storage) PipboyCommandResult(commandID, true, false) : nullptr;
}
}   // namespace ns_SetCustomMapMarkerCommand_DoExecute
