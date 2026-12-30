// Functions of game/ai/combat/CombatBehaviorChargingMovement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "AITimer.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <float.h>
#include "BSPointerHandle.h"
#include "shared/BGSSaveGameBuffer.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorEventSink.h"
#include "types/CombatBehaviorContextChargingMovement.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/CombatNonSupportContactEvent.h"

// @f4 0x14084e230  game/ai/combat/CombatBehaviorChargingMovement.cpp:3295
namespace ns_CombatBehaviorFlipDynamicObject_LoadGame {
class NiPoint3A;
// An untyped handle to a reference.  src: PC_PDB_2019 BSUntypedPointerHandle
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};


// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    virtual void Unk_00();
    virtual uint8_t GetVersion();

    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
    void LoadData(class NiPoint3A* apData, uint32_t auiSize);

    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};




// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatAimController)
class CombatAimController : public CombatObject {
};

class TESObjectREFR;

// A point in game time.  src: PC_PDB_2019 AITimeStamp
class AITimeStamp {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fTimeStamp;
};


// A 16-byte aligned point.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

// src: PC_PDB_2019 (CombatBehaviorContextChargingMovement)

// The action base of a behavior with a charging-movement context.  src: PC_PDB_2019 CombatBehaviorContextAction
template <class Context>
class CombatBehaviorContextAction {
};

// src: PC_PDB_2019 (CombatNonSupportContactEvent)


// Flips a dynamic object out of the way.  src: PC_PDB_2019 CombatBehaviorFlipDynamicObject
class CombatBehaviorFlipDynamicObject : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>, public CombatBehaviorEventSink<CombatBehaviorFlipDynamicObject, const CombatNonSupportContactEvent> {
public:
    // src: PC_PDB_2019 CombatBehaviorFlipDynamicObject::FLIP_STATE
    enum FLIP_STATE {
    };

    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    NiPointer<CombatAimController> spAimController;
    AITimer fFlipTimer;
    AITimeStamp AllowRecheckPath;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefToFlip;
    FLIP_STATE ePhase;
    NiPoint3A FlipPoint;
};

// Reads the path, the aim controller, the object, the phase and the flip point from a save game.
// src: PC_PDB_2019 0x14084e230
void CombatBehaviorFlipDynamicObject::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spAimController = static_cast<CombatAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    apLoadGameBuffer->LoadFormID(hRefToFlip);
    AllowRecheckPath.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&ePhase, sizeof(ePhase), sizeof(ePhase));
    if (apLoadGameBuffer->GetVersion() >= 6) {
        apLoadGameBuffer->LoadData(&FlipPoint, sizeof(FlipPoint));
    }
}
}   // namespace ns_CombatBehaviorFlipDynamicObject_LoadGame
