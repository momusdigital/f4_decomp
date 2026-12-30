// Functions of shared/ai/PackageDataUseWeapon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "types/PackageLocation.h"

// @f4 0x1407241c0  shared/ai/PackageDataUseWeapon.cpp:116
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

class UseWeaponData;
void PackageTarget_dtor(UseWeaponData* data);


// Package data base.  src: RTTI
class TESPackageData {
public:
    virtual ~TESPackageData() {}
};

// Package data of the use-weapon procedure.  src: RTTI
class TESUseWeaponPackageData : public TESPackageData {
public:
    virtual ~TESUseWeaponPackageData();

    UseWeaponData* weaponData;
    PackageLocation* target;
};

TESUseWeaponPackageData::~TESUseWeaponPackageData() {
    if (UseWeaponData* data = weaponData) {
        PackageTarget_dtor(data);
        GetMemoryManager().Deallocate(data, false);
    }
    weaponData = 0;
    delete target;
    target = 0;
}
