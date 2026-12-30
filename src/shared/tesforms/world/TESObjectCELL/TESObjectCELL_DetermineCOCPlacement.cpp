#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include <float.h>
#include "types/TESFullName.h"
#include "types/EXTERIOR_DATA.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > DoorHandle;
template <class H> class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The handle lookup takes the input handle and output reference without a manager object.
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const DoorHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        BSHandleRefObject* object = rEntry.spPointer;
        spSmartPointerOut = static_cast<TESObjectREFR*>(object);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
            spSmartPointerOut = nullptr;
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut != nullptr;
}

static inline bool IsDeleted(const TESObjectREFR* ref) {
    return ((ref->iFormFlags >> 5) & 1) != 0;
}

class TESBoundObject : public TESForm {};
class DoorTeleportData {
public:
    TESObjectCELL* pTransitionCell;
    DoorHandle hLinkedDoor;
    DoorHandle GetLinkedDoor() const { return hLinkedDoor; }
    const NiPoint3& GetTeleportPosition();
};

// GetTeleport takes the reference as its only argument.
extern DoorTeleportData* TESObjectREFR_GetTeleport(const TESObjectREFR* self);
extern TESBoundObject* pCOCMarkerHeading;
extern TESBoundObject* pXMarker;
extern __declspec(thread) unsigned int etMemContextS;

struct MemoryContextScope {
    unsigned int saved;
    explicit MemoryContextScope(unsigned int context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
};

class TESObjectLAND : public TESForm {
public:
    TESObjectLAND();
    void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
    void SetCell(TESObjectCELL* apCell);
    bool GetLandHeight(const NiPoint3& coord, float& height);
    unsigned char landData[0x28];
};

class TESWorldSpace {
public:
    float GetDefaultWaterHeight();
};
class TESObjectCELL : public TESForm, public TESFullName {
    BSSpinLock GrassCreateLock, GrassTaskLock;
    unsigned short sCellFlags, sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded, bCellDetached;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    EXTERIOR_DATA* pCellDataExterior;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    class NavMeshArray* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;
    void* spAutoWater;
    unsigned char WaterSet[0x30];
    BSSpinLock kSpinLock;
    TESWorldSpace* pWorldSpace;

    void CellRefLockEnter();
    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    bool IsPersistent() const { return (iFormFlags & 0x2000) != 0; }
    bool HasWater() const { return (sCellFlags & 2) != 0; }

    static int CellCoordinate(float position) {
        float integral = float(int(position));
        // Round negative fractional positions down before selecting a cell.
        if (!(position - integral >= 0.0f))
            integral -= 1.0f;
        return int(integral) >> 12;
    }

    __forceinline bool ContainsTeleportPosition(const NiPoint3& position) const {
        if (IsInterior() || IsPersistent())
            return true;
        int x, y;
        if (pCellDataExterior) {
            x = pCellDataExterior->iCellX;
            y = pCellDataExterior->iCellY;
        } else {
            x = 0;
            y = 0;
        }
        return CellCoordinate(position.x) == x && CellCoordinate(position.y) == y;
    }

public:
    bool IsPointInCellExterior(const NiPoint3& aPt);
    void DetermineCOCPlacement(NiPoint3& aOutPos, NiPoint3& aOutRot);
};

// src: PC_PDB_2019 0x1403bb0b0
void TESObjectCELL::DetermineCOCPlacement(NiPoint3& aOutPos, NiPoint3& aOutRot) {
    CellRefLockEnter();
    TESObjectREFR* mapMarker = nullptr;
    TESObjectREFR* headingMarker = nullptr;
    TESObjectREFR* cocMarker = nullptr;
    TESObjectREFR* furniture = nullptr;
    TESObjectREFR* fallback = nullptr;
    bool foundDoor = false;

    for (int i = ReferencesA.size - 1; i >= 0; --i) {
        TESObjectREFR* ref = static_cast<NiPointer<TESObjectREFR>*>(ReferencesA.data)[i];
        if (!ref)
            continue;
        ref->IncRefCount();
        if (!IsDeleted(ref)) {
            if (!cocMarker && ref->data.pObjectReference == pCOCMarkerHeading &&
                (IsInterior() || IsPointInCellExterior(ref->data.Location)))
                cocMarker = ref;
            if (!mapMarker && ref->data.pObjectReference == pXMarker &&
                (IsInterior() || IsPointInCellExterior(ref->data.Location)))
                mapMarker = ref;
            if (!headingMarker && ref->data.pObjectReference->IsHeadingMarker() &&
                (IsInterior() || IsPointInCellExterior(ref->data.Location)))
                headingMarker = ref;

            DoorTeleportData* teleport = foundDoor ? nullptr : TESObjectREFR_GetTeleport(ref);
            if (teleport) {
                NiPointer<TESObjectREFR> spdoor;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(teleport->GetLinkedDoor(), spdoor);
                DoorTeleportData* linked = spdoor ? TESObjectREFR_GetTeleport(spdoor) : nullptr;
                if (linked) {
                    NiPoint3 position = linked->GetTeleportPosition();
                    if (ContainsTeleportPosition(position)) {
                        aOutPos = position;
                        foundDoor = true;
                    }
                }
            }

            if (!furniture && ref->data.pObjectReference->cFormType == 0x24 &&
                (IsInterior() || IsPointInCellExterior(ref->data.Location)))
                furniture = ref;
            if (IsInterior() || IsPointInCellExterior(ref->data.Location))
                fallback = ref;
        }
        ref->DecRefCount();
    }
    kSpinLock.Unlock();

    if (cocMarker) {
        aOutPos = cocMarker->data.Location;
        aOutRot = cocMarker->data.Angle;
    } else if (headingMarker) {
        aOutPos = headingMarker->data.Location;
        aOutRot = headingMarker->data.Angle;
    } else if (mapMarker) {
        aOutPos = mapMarker->data.Location;
    } else if (!foundDoor) {
        if (furniture)
            aOutPos = furniture->data.Location;
        else if (fallback)
            aOutPos = fallback->data.Location;
    }

    if (!IsInterior() && !(iFormFlags & 0x400) && !IsPersistent()) {
        if (!pCellLand) {
            MemoryContextScope context(0x69);
            pCellLand = new TESObjectLAND;
            pCellLand->SetCell(this);
        }
        if (pCellLand) {
            float flandheight = 0.0f;
            pCellLand->GetLandHeight(aOutPos, flandheight);
            float water = -FLT_MAX;
            if (HasWater() && !IsInterior()) {
                if (!(fWaterHeight >= 2147483648.0f))
                    water = fWaterHeight;
                else if (pWorldSpace)
                    water = pWorldSpace->GetDefaultWaterHeight();
            }
            if (!(flandheight >= water))
                flandheight = water;
            if (flandheight > aOutPos.z)
                aOutPos.z = flandheight;
        }
    }
}
