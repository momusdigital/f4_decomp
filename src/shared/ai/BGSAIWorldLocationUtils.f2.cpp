// Functions of shared/ai/BGSAIWorldLocationUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <math.h>
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTArray_inst.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTScatterTableBase.h"
#include "types/TESObjectLAND.h"
#include "types/NavMeshArray.h"
#include "types/LOADED_CELL_DATA.h"
#include "types/LOADED_REF_DATA.h"
#include "types/BGSLightingTemplate.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/ExtraDataList.h"
#include "types/EXTERIOR_DATA.h"
#include "types/INTERIOR_DATA.h"
#include "types/TESFullName.h"

// @f4 0x1406a31d0  shared/ai/BGSAIWorldLocationUtils.cpp:45
namespace ns_BGSAIWorldLocationUtils_IsRefAtLocationRef {
class TESBoundObject {
public:
    virtual void v00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void v05(); virtual void v06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual bool IsHeadingMarker() const;
};

struct OBJ_REFR {
    NiPoint3 Angle;
    float unk0C;
    NiPoint3 Location;
    float unk1C;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR {
public:
    bool IsFurniture() const;

    uint8_t unk00[0xc0];
    OBJ_REFR data;
};

namespace TESObjectREFR_Util {
bool ExistInSameSpace(const TESObjectREFR* apRefA, const TESObjectREFR* apRefB, bool abCheckWorld);
}

namespace BGSAIWorldLocationUtils {
bool IsRefAtLocationRef(TESObjectREFR& arTestRef, TESObjectREFR& arLocRef, float afRadius);
}

template <class T>
inline T NiAbs(T a) { return a < 0 ? -a : a; }

extern TESBoundObject* pXMarker;
extern SettingT<GameSettingCollection> fAIMinLocationHeight;
extern SettingT<GameSettingCollection> fAIFurnitureDestinationRadius;
extern SettingT<GameSettingCollection> fAIDistanceRadiusMinLocation;
extern SettingT<GameSettingCollection> fAIMarkerDestinationRadius;

// src: PC_PDB_2019 0x1406a31d0
bool BGSAIWorldLocationUtils::IsRefAtLocationRef(TESObjectREFR& arTestRef, TESObjectREFR& arLocRef, float afRadius)
{
    bool bResult = false;
    if (TESObjectREFR_Util::ExistInSameSpace(&arTestRef, &arLocRef, true)) {
        float fMaxHeight = fAIMinLocationHeight.uValue.f;
        if (afRadius > fMaxHeight)
            fMaxHeight = afRadius;
        TESBoundObject* pObj = arLocRef.data.pObjectReference;
        if (pObj->IsHeadingMarker() || pObj == pXMarker) {
            if (afRadius <= fAIMarkerDestinationRadius.uValue.f)
                afRadius = fAIMarkerDestinationRadius.uValue.f;
        } else if (arLocRef.IsFurniture()) {
            if (afRadius <= fAIFurnitureDestinationRadius.uValue.f)
                afRadius = fAIFurnitureDestinationRadius.uValue.f;
        } else {
            if (afRadius <= fAIDistanceRadiusMinLocation.uValue.f)
                afRadius = fAIDistanceRadiusMinLocation.uValue.f;
        }
        if (NiAbs(arTestRef.data.Location.z - arLocRef.data.Location.z) <= fMaxHeight) {
            float dx = arTestRef.data.Location.x - arLocRef.data.Location.x;
            float dy = arTestRef.data.Location.y - arLocRef.data.Location.y;
            bResult = dx * dx + dy * dy <= afRadius * afRadius;
        }
    }
    return bResult;
}
}   // namespace ns_BGSAIWorldLocationUtils_IsRefAtLocationRef

// @f4 0x1406a32f0  shared/ai/BGSAIWorldLocationUtils.cpp:93
namespace ns_BGSAIWorldLocationUtils_IsRefAtLocationPoint {
// src: PC_PDB_2019 0x1406a32f0

class TESBoundObject;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
class BGSInventoryList;
class BSActiveGraphIfInactiveEvent;

namespace ActorValueEvents { class ActorValueChangedEvent; }
namespace BGSInventoryListEvent { class Event; }
namespace BGSWaterCollisionManager { class AutoWater; class BGSWaterUpdateI; }

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};









class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESWorldSpace* GetWorldspace();

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};


template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits { typedef K key_type; typedef V mapped_type; typedef BSTScatterTableEntry<K, V, Storage> entry_type; };
template <class K, class HashPolicy>
class BSTSet : public BSTScatterTableBase<BSTScatterTableTraits<K, void*, BSTScatterTableDefaultKVStorage, HashPolicy, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, void*, BSTScatterTableDefaultKVStorage> >, 8> > {};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    bool IsInteriorCell() const { return (sCellFlags & 1) != 0; }

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    union {
        INTERIOR_DATA* pCellData;
        EXTERIOR_DATA* pCellDataExterior;
        INTERIOR_DATA* pCellDataInterior;
    };
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;
    BSTSmartPointer<BGSWaterCollisionManager::AutoWater, BSTSmartPointerIntrusiveRefCount> spAutoWater;
    BSTSet<
        BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI, BSTSmartPointerIntrusiveRefCount>,
        BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI, BSTSmartPointerIntrusiveRefCount> >
    > WaterSet;
    BSSpinLock kSpinLock;
    union {
        TESWorldSpace* pWorldSpace;
        uint32_t iTempDataOffset;
    };
    LOADED_CELL_DATA* pLoadedData;
    BGSLightingTemplate* pLightingTemplate;
    uint64_t hVisibilityData;
    uint32_t RootVisibilityCellID;
    uint16_t usVisCalcDate;
    uint16_t usPreCombineDate;
};

extern SettingT<GameSettingCollection> fAIMinLocationHeight;

namespace BGSAIWorldLocationUtils {
    bool IsRefAtLocationPoint(
        TESObjectREFR& arTestRef,
        const NiPoint3& arLocPoint,
        TESObjectCELL* apLocCell,
        TESWorldSpace* apLocWorldSpace,
        float afRadius);
}

bool BGSAIWorldLocationUtils::IsRefAtLocationPoint(
    TESObjectREFR& arTestRef,
    const NiPoint3& arLocPoint,
    TESObjectCELL* apLocCell,
    TESWorldSpace* apLocWorldSpace,
    float afRadius)
{
    bool bResult = false;
    TESObjectCELL* pRefCell = arTestRef.pParentCell;
    if (apLocCell && !apLocCell->IsInteriorCell()) {
        apLocCell = 0;
    }
    if (pRefCell && !pRefCell->IsInteriorCell()) {
        pRefCell = 0;
    }
    bool bSame = false;
    if (pRefCell || apLocCell) {
        bSame = (pRefCell == apLocCell);
    } else if (apLocWorldSpace) {
        bSame = (arTestRef.GetWorldspace() == apLocWorldSpace);
    }
    if (bSame) {
        float fHeight = afRadius;
        float fRadiusSq = afRadius * afRadius;
        if (fHeight <= fAIMinLocationHeight.uValue.f) {
            fHeight = fAIMinLocationHeight.uValue.f;
        }
        if (fabsf(arTestRef.data.Location.z - arLocPoint.z) <= fHeight) {
            float fX = arTestRef.data.Location.x;
            float fY = arTestRef.data.Location.y;
            float fSq = (fY - arLocPoint.y) * (fY - arLocPoint.y);
            fSq += (fX - arLocPoint.x) * (fX - arLocPoint.x);
            bResult = (fSq <= fRadiusSq);
        }
    }
    return bResult;
}
}   // namespace ns_BGSAIWorldLocationUtils_IsRefAtLocationPoint
