// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiAVObject.h"
#include "shared/BGSEquipIndex.h"

// @f4 0x14040a190  shared/tesforms/world/TESObjectREFR.cpp:9301
class Actor;
class TESObjectREFR;

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
extern "C" TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern "C" __declspec(thread) NiAVObject* TESObjectREFR_pBackgroundLoading3D;
extern "C" __declspec(thread) const TESObjectREFR* TESObjectREFR_pBackgroundLoadingRef;

class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* allocation, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class BipedAnim {
public:
    ~BipedAnim();
    void RemoveBipedAmmo();

    static void operator delete(void* allocation) {
        MemoryManager::GetSingleton()->Deallocate(allocation, false);
    }

private:
    long refCount;

    template <class, class>
    friend class BSTSmartPointer;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    ~BSTSmartPointer() {
        if (pointer && _InterlockedDecrement(&pointer->refCount) == 0) {
            delete pointer;
        }
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        T* incoming = other.pointer;
        if (incoming != pointer) {
            T* outgoing = pointer;
            pointer = incoming;
            if (incoming) {
                _InterlockedIncrement(&incoming->refCount);
            }
            if (outgoing && _InterlockedDecrement(&outgoing->refCount) == 0) {
                delete outgoing;
            }
        }
        return *this;
    }

    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};


struct LOADED_REF_DATA {
    void* loadedState;
    NiAVObject* root;
};

class TESObjectREFR {
public:
    void RemoveAmmo(BGSEquipIndex equipIndex);

    NiAVObject* Get3D() const {
        if (this == TESObjectREFR_pBackgroundLoadingRef) {
            return TESObjectREFR_pBackgroundLoading3D;
        }
        return loadedData ? loadedData->root : nullptr;
    }

    const BSTSmartPointer<BipedAnim>& GetBiped(bool firstPerson) const {
        return vtable->getBipedForView(this, firstPerson);
    }
    const BSTSmartPointer<BipedAnim>& GetCurrentBiped() const { return vtable->getCurrentBiped(this); }

private:
    struct VTable {
        void* precedingBiped[0x508 / sizeof(void*)];
        const BSTSmartPointer<BipedAnim>& (*getBipedForView)(const TESObjectREFR*, bool);
        const BSTSmartPointer<BipedAnim>& (*getCurrentBiped)(const TESObjectREFR*);
    };

    const VTable* vtable;
    char beforeFormType[0x12];
    uint8_t formType;
    char beforeLoadedData[0xf0 - 0x1b];
    LOADED_REF_DATA* loadedData;
};

class Actor : public TESObjectREFR {
public:
    void InitLightingPropertyPtr(NiAVObject* object);
};

namespace TESAudio {
void LockAcousticSpace(bool lock);
}

// src: PC_PDB_2019 0x14040a190
void TESObjectREFR::RemoveAmmo(BGSEquipIndex) {
    if (!Get3D()) {
        return;
    }

    BSTSmartPointer<BipedAnim> biped;
    TESAudio::LockAcousticSpace(true);
    if (this == TESObjectREFR_pPlayerRefr) {
        biped = GetBiped(true);
        if (biped.get()) {
            biped->RemoveBipedAmmo();
        }
        biped = GetBiped(false);
    } else {
        biped = GetCurrentBiped();
    }
    if (biped.get()) {
        biped->RemoveBipedAmmo();
    }
    Actor* actor = formType == 0x41 ? static_cast<Actor*>(this) : nullptr;
    if (actor) {
        actor->InitLightingPropertyPtr(Get3D());
    }
    TESAudio::LockAcousticSpace(false);
}
