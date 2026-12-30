// src/f4staging/f4blk_140400000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSSpinLock.h"

// @f4 0x14040f080
namespace f4m_14040f080 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    float x, y, z;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

struct OBJ_REFR {
    NiPoint3A angle;
    NiPoint3A location;
};

class BGSLocation;

class BGSEncounterZone {
public:
    char beforeLocation[0x28];
    BGSLocation* pLocation;
};

class TESWorldSpace {
public:
    BGSLocation* GetLocationForWorldCoord(const NiPoint3& position) const;
};

class TESObjectCELL {
public:
    BGSLocation* GetLocation();
    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    TESWorldSpace* GetWorldSpace() const { return IsInterior() ? nullptr : pWorldSpace; }

private:
    char beforeCellFlags[0x40];
    unsigned short sCellFlags;
    char beforeWorldSpace[0xc8 - 0x42];
    TESWorldSpace* pWorldSpace;
};

class ExtraStartingPosition : public BSExtraData {
public:
    NiPoint3 position;
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;

private:
    char extraListFields[0x18];
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    unsigned int state[2];
};

template <class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class ExtraDataList {
public:
    BGSEncounterZone* GetEncounterZone() const;
    BGSLocation* GetEditorLocation() const;
    BGSLocation* GetLocation() const;

    enum { kStartingPosition = 0xe };
    char beforeExtraList[8];
    BaseExtraList extraList;
    mutable BSReadWriteLock extraLock;
};

class TESObjectREFR {
public:
    virtual BGSLocation* GetEditorLocation() const;

private:
    struct VTable {
        void* beforeGetSaveParentCell[0x5f0 / sizeof(void*)];
        TESObjectCELL* (*GetSaveParentCell)(const TESObjectREFR*);
    };

    TESObjectCELL* GetSaveParentCell() const
    {
        return (*reinterpret_cast<const VTable* const*>(this))->GetSaveParentCell(this);
    }

    char beforeParentCell[0xb8 - sizeof(void*)];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    char beforeExtraList[0x100 - 0xe0];
    ExtraDataList* spExtraList;
};

// src: PC_PDB_2019 0x14040f080
BGSLocation* TESObjectREFR::GetEditorLocation() const
{
    BGSEncounterZone* zone = spExtraList->GetEncounterZone();
    if (zone && zone->pLocation)
        return zone->pLocation;

    if (pParentCell && pParentCell->IsInterior())
        return pParentCell->GetLocation();

    TESObjectCELL* cell = pParentCell;
    if (!cell)
        cell = GetSaveParentCell();
    TESWorldSpace* world = cell ? cell->GetWorldSpace() : nullptr;
    if (world) {
        NiPoint3 position = data.location;
        const ExtraStartingPosition* startingPosition;
        {
            ExtraDataList* extra = spExtraList;
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(extra->extraLock);
            startingPosition = static_cast<ExtraStartingPosition*>(extra->extraList.GetExtraData(ExtraDataList::kStartingPosition));
        }
        if (startingPosition)
            position = startingPosition->position;
        return world->GetLocationForWorldCoord(position);
    }

    BGSLocation* location = spExtraList->GetEditorLocation();
    return location ? location : spExtraList->GetLocation();
}
}   // namespace f4m_14040f080
