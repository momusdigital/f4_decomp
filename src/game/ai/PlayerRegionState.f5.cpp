// Functions of game/ai/PlayerRegionState in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <new>
#include "types/TESRegionSound.h"
#include "types/TESWeather.h"
#include "types/TESRegionList.h"

// @f4 0x140f01e40  game/ai/PlayerRegionState.cpp:74
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

struct RegionContext {
    unsigned previous;
    RegionContext() : previous(etMemContextS) { etMemContextS = 102; }
    ~RegionContext() { etMemContextS = previous; }
};

class TESRegionPoint {
  public:
    float x, y;
    TESRegionPoint(float, float);
    TESRegionPoint(const NiPoint3 &);
};
extern void TESRegionPoint_ctor_NiPoint3(TESRegionPoint *, const NiPoint3 *);
inline TESRegionPoint::TESRegionPoint(const NiPoint3 &p) { TESRegionPoint_ctor_NiPoint3(this, &p); }
class TESRegionPointList {
  public:
    bool IsInsideRegion(const TESRegionPoint *) const;
};
class TESWorldSpace;
class TESRegion;
class TESObjectCELL {
  public:
    char formState[0x40];
    unsigned short flags;
    char cellData[0x86];
    TESWorldSpace *worldSpace;
    bool IsInterior() const { return (flags & 1) != 0; }
    __forceinline TESWorldSpace *GetWorldSpace() const { return IsInterior() ? 0 : worldSpace; }
    void GetWorldXandY(float &, float &) const;
    TESRegionList *GetRegionList(bool);
};
template <class T> class RegionArray : public BSTArrayHeapAllocator, public BSTArrayBase {
  public:
    struct iterator {
        T *p;
        iterator(T *it) : p(it) {}
        T &operator*() const { return *p; }
        iterator &operator++() {
            ++p;
            return *this;
        }
        bool operator!=(const iterator &other) const { return p != other.p; }
    };
    iterator begin() const { return !size ? 0 : static_cast<T *>(data); }
    iterator end() const { return !size ? 0 : static_cast<T *>(data) + size; }
    __forceinline void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    __forceinline void Reserve(unsigned count) {
        SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity, count, sizeof(T));
    }
    __forceinline void Add(const T &value) {
        unsigned alloc = capacity;
        unsigned i =
            AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), alloc, sizeof(T));
        if (i != ~0u)
            new (static_cast<T *>(data) + i) T(value);
    }
};
class BGSMusicType {
  public:
    char musicData[0x2c];
    unsigned char priority;
};
class TESRegionData {
  public:
    virtual ~TESRegionData();
    unsigned char overrideData, flags, priority;
};
class TESRegionDataSound : public TESRegionData {
  public:
    BGSMusicType *pMusicType;
    RegionArray<TESRegionSound *> SoundsA;
};
enum REGION_DATA_ID { kWeather = 3, kSound = 7 };
class TESRegionDataList {
  public:
    TESRegionData *Find(REGION_DATA_ID);
};
typedef BSSimpleList<TESRegionPointList *> BoundList;
class TESRegion {
  public:
    char formHeader[16];
    unsigned flags;
    char formFields[12];
    TESRegionDataList *pDataList;
    BoundList *pPointLists;
    TESWorldSpace *pWorldSpace;
    TESWeather* pCurrentWeather;
    float EmittanceColor[3], LODDistanceModifier, OcclusionAccuracy;
    bool IsDeleted() const { return ((flags >> 5) & 1) != 0; }
    bool IsBorder() const { return ((flags >> 6) & 1) != 0; }
};
class PlayerRegionState {
  public:
    struct Data {
        RegionArray<TESRegionSound *> RegionSoundsA;
        RegionArray<TESRegion *> BorderRegions;
        TESRegion *pLastKnownWeatherRegion;
        BGSMusicType *pLastKnownRegionMusic;
        float OcclusionAccuracy, LODMult;
        bool bPlayerCellFullyBorderContained, bLastTestInBorderRegion;
    };
    static void DetermineRegionStateFromLocation(TESObjectCELL &arCell, const NiPoint3 &arCoordinates,
                                                 Data &arTargetData);
};
// The call takes no threshold and returns the float stored in OcclusionAccuracy.
extern float BSPrecomputedVisibility_QDefaultAccurateOcclusionThreshold();
extern const float CELL_WIDTH_FLOAT;
// src: PC_PDB_2019 0x140f01e40
void PlayerRegionState::DetermineRegionStateFromLocation(TESObjectCELL &arCell, const NiPoint3 &arCoordinates,
                                                         Data &arTargetData) {
    RegionContext context;
    if (!arCell.IsInterior())
        arTargetData.pLastKnownWeatherRegion = 0;
    arTargetData.pLastKnownRegionMusic = 0;
    float flowX, flowY;
    arCell.GetWorldXandY(flowX, flowY);
    float highX = CELL_WIDTH_FLOAT + flowX, highY = CELL_WIDTH_FLOAT + flowY;
    TESRegionPoint sw(flowX, flowY), nw(flowX, highY), se(highX, flowY), ne(highX, highY);
    TESRegionPoint testPoint(arCoordinates);
    arTargetData.OcclusionAccuracy = BSPrecomputedVisibility_QDefaultAccurateOcclusionThreshold();
    arTargetData.LODMult = 1.0f;
    TESRegionDataSound *overridingSound = 0;
    TESRegionList *list = arCell.GetRegionList(true);
    if (!list)
        return;
    for (BSSimpleList<TESRegion *> *entry = list; entry && entry->m_item; entry = entry->m_pkNext) {
        TESRegion *region = entry->m_item;
        if (region->IsDeleted() || (region->pWorldSpace && region->pWorldSpace != arCell.GetWorldSpace()))
            continue;
        BoundList *areas = region->pPointLists;
        if (!areas || (!areas->m_pkNext && !areas->m_item))
            continue;
        bool inside = false;
        for (BoundList *area = areas; !inside && area && area->m_item; area = area->m_pkNext) {
            TESRegionPointList *bounds = area->m_item;
            float accuracy = region->OcclusionAccuracy;
            arTargetData.OcclusionAccuracy =
                arTargetData.OcclusionAccuracy > accuracy ? arTargetData.OcclusionAccuracy : accuracy;
            float lod = region->LODDistanceModifier != 0.0f ? region->LODDistanceModifier : 1.0f;
            arTargetData.LODMult = arTargetData.LODMult < lod ? arTargetData.LODMult : lod;
            if (!bounds->IsInsideRegion(&testPoint))
                continue;
            TESRegionDataSound *sound = static_cast<TESRegionDataSound *>(region->pDataList->Find(kSound));
            if (sound) {
                if (sound->overrideData &&
                    (!overridingSound ||
                     (overridingSound != sound && overridingSound->priority < sound->priority))) {
                    arTargetData.RegionSoundsA.Clear();
                    overridingSound = sound;
                    if (sound->pMusicType)
                        arTargetData.pLastKnownRegionMusic = sound->pMusicType;
                }
                if (!overridingSound || overridingSound == sound) {
                    arTargetData.RegionSoundsA.Reserve(arTargetData.RegionSoundsA.size + sound->SoundsA.size);
                    for (TESRegionSound *entrySound : sound->SoundsA)
                        arTargetData.RegionSoundsA.Add(entrySound);
                    BGSMusicType *music = sound->pMusicType;
                    if (music && (!arTargetData.pLastKnownRegionMusic ||
                                  music->priority < arTargetData.pLastKnownRegionMusic->priority))
                        arTargetData.pLastKnownRegionMusic = music;
                }
            }
            if (region->IsBorder()) {
                arTargetData.bLastTestInBorderRegion = true;
                if (bounds->IsInsideRegion(&sw) && bounds->IsInsideRegion(&nw) &&
                    bounds->IsInsideRegion(&se) && bounds->IsInsideRegion(&ne))
                    arTargetData.bPlayerCellFullyBorderContained = true;
            }
            TESRegionData *weather = region->pDataList->Find(kWeather);
            TESRegion *old = arTargetData.pLastKnownWeatherRegion;
            if (old) {
                TESRegionData *oldWeather = old->pDataList->Find(kWeather);
                if (weather && (!oldWeather || (weather->overrideData && !oldWeather->overrideData) ||
                                (weather->overrideData == oldWeather->overrideData &&
                                 weather->priority > oldWeather->priority)))
                    arTargetData.pLastKnownWeatherRegion = region;
            } else if (weather)
                arTargetData.pLastKnownWeatherRegion = region;
            inside = true;
        }
        if (region->IsBorder())
            arTargetData.BorderRegions.Add(region);
    }
}
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
