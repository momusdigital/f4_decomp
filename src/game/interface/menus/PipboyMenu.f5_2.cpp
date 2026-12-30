// Functions of game/interface/menus/PipboyMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "shared/HandleManager.h"
#include "types/BGSListForm.h"
#include "Actor.h"

// @f4 0x140b969b0  game/interface/menus/PipboyMenu.cpp:208
namespace ns_nsPipboyMenu_CheckHardcoreFastTravel {

class TESGlobal : public TESForm {
public:
    char globalData[0x10];
    float value;
};





template <class T> class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    NiPointer(NiPointer&& other) : object(other.object) { other.object = nullptr; }

    NiPointer& operator=(NiPointer&& other)
    {
        if (this != &other) {
            if (object)
                object->DecRefCount();
            object = other.object;
            other.object = nullptr;
        }
        return *this;
    }

    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
    NiPointer<T> get() const;
};

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

template <class T, class Handle>
NiPointer<T> BSPointerHandle<T, Handle>::get() const
{
    NiPointer<T> result;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, result);
    return result;
}

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class PipboyMapData {
public:
    ObjectRefHandle GetTravelLocationRefr(unsigned int locationIndex) const;
};

class PipboyDataManager {
    char dataGroups[0x7f0];

public:
    PipboyMapData mapData;
};

enum DifficultyLevel { kSurvival = 6 };


class PlayerCharacter : public Actor {
public:
    DifficultyLevel GetDifficultyLevel() const;
};

extern "C" PlayerCharacter* pPlayer_2;
extern "C" TESGlobal* HardcoreAllowFastTravelGlobal_DO_pForm;
extern "C" BGSListForm* HardcoreAllowFastTravelList_DO_pForm;
extern "C" const PipboyDataManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;

namespace nsPipboyMenu {

// src: PC_PDB_2019 0x140b969b0
bool CheckHardcoreFastTravel(unsigned int markerID)
{
    bool allowFastTravel = true;
    if (pPlayer_2->GetDifficultyLevel() == kSurvival && markerID != UINT32_MAX) {
        const TESGlobal* restriction = HardcoreAllowFastTravelGlobal_DO_pForm;
        const BGSListForm* travelLocations = HardcoreAllowFastTravelList_DO_pForm;
        bool allowedLocation = false;
        if (restriction)
            allowedLocation = 0.0f == restriction->value;
        if (!allowedLocation && travelLocations) {
            NiPointer<TESObjectREFR> location;
            location = BSTSingletonSDMBase_pinstanceS_PipboyDataManager->mapData.GetTravelLocationRefr(markerID).get();
            allowedLocation = travelLocations->GetItemIndex(location.get()) >= 0;
        }
        if (!pPlayer_2->IsOnMount() && !allowedLocation)
            allowFastTravel = false;
    }
    return allowFastTravel;
}

} // namespace nsPipboyMenu
}   // namespace ns_nsPipboyMenu_CheckHardcoreFastTravel
