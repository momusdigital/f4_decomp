// Functions of game/interface/hud/HUDMarkerData in the original source (src: PDB 1.10.155).
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>
#include <math.h>
#include <new>
#include <cmath>
#include "BSPointerHandle.h"
#include "NiPoint2.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "BSTArray_inst.h"
#include "BSTEventSource.h"
#include "types/DoorTeleportData.h"
#include "types/TESObjectCELL.h"
#include "types/BSAnimationGraphEvent.h"

// @f4 0x140a386e0  game/interface/hud/HUDMarkerData.cpp:175
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_HUDMarkerData_ctor_TESObjectREFR {
#define NIPOINT3_SPECIAL_MEMBERS


__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    NiPoint3A(float afX, float afY, float afZ) : NiPoint3(afX, afY, afZ) {}

    NiPoint3 operator-(const NiPoint3A& arRhs) const {
        __m128 diff = _mm_sub_ps(
            _mm_load_ps(&x),
            _mm_load_ps(&arRhs.x));
        return NiPoint3(
            _mm_cvtss_f32(diff),
            _mm_cvtss_f32(_mm_shuffle_ps(diff, diff, 0x55)),
            _mm_cvtss_f32(_mm_shuffle_ps(diff, diff, 0xAA)));
    }

    float w;
};

extern NiPoint3 NiPoint3_ZERO;
extern NiPoint2 NiPoint2_ZERO;

extern SettingT<GameSettingCollection> fDoorMarkerDisplayHeight;
extern SettingT<GameSettingCollection> fFloatQuestMarkerFloatHeight;
extern SettingT<GameSettingCollection> fQuestMarkerZDiffThreshold;
extern SettingT<GameSettingCollection> fArbUnits;

template <int Bits, int GenerationBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther)
        : iHandle(arOther.iHandle) {}

    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

enum MarkerIconTypes {
    kMarkerIconQuestDoor = 3,
    kMarkerIconMapMarker = 5,
    kMarkerIconPowerArmor = 7,
    kMarkerIconDogmeat = 8,
    kMarkerIconCompanion = 9
};

enum RelativeMarkerHeight {
    kRelativeHeightBelow = 1,
    kRelativeHeightSame = 2,
    kRelativeHeightAbove = 3
};

enum MapMarkerSubCategories {
    kMapMarkerSubCatNone = 0,
    kMapMarkerSubCatUndiscovered = 1,
    kMapMarkerSubCatDiscovered = 2
};

enum MARKER_TYPE {
    kMarkerTypePowerArmor = 0x57,
    kMarkerTypeDogmeat = 0x58,
    kMarkerTypeCompanion = 0x59,
    kMarkerTypeInvalid = 0x5A
};


class MapMarkerData {
public:
    MARKER_TYPE GetMarkerType() const;
    bool GetTravelLoc() const;
};




class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
class Event;
}
namespace ActorValueEvents {
class ActorValueChangedEvent;
}






struct OBJ_REFR {
    NiPoint3A angle;
    NiPoint3A location;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR
    : public TESForm,
      public BSHandleRefObject,
      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
      public BSTEventSink<BSAnimationGraphEvent>,
      public BSTEventSink<BGSInventoryListEvent::Event>,
      public IAnimationGraphManagerHolder,
      public IKeywordFormBase,
      public ActorValueOwner,
      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    virtual void Predestroy();
    virtual void GetEditorLocation();
    virtual void GetEditorLocation1();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialogueWithPlayer();
    virtual void GetFullLODRef();
    virtual void GetFullLODRefConst();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void HasKeywordHelper();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void PauseCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void RemoveByType();
    virtual void EquipItem();
    virtual void UnequipItem();
    virtual void AddObjectToContainer();
    virtual void GetWornItem();
    virtual void GetInventoryItemCount();
    virtual void RemoveAllItems();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetWorldSpace();
    virtual void GetCurrentLocation();
    virtual void GetActorValueOwner();
    virtual void GetKeywordFormBase();
    virtual void IsCrimeToActivate();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetScale();
    virtual void SetScale();
    virtual NiPoint3 GetDisplayLocation() const;

    BSPointerHandle<TESObjectREFR> GetHandle();
    DoorTeleportData* GetTeleport() const;
    MapMarkerData* GetMapMarkerData();

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

extern TESObjectREFR* pPlayer_2;

class HUDMarkerData {
public:
    HUDMarkerData(
        TESObjectREFR& arTargetREFR,
        MarkerIconTypes aeMarkerFrame,
        bool abShowFloatingQuestMarker,
        bool abHostile);

    BSPointerHandle<TESObjectREFR> hMarkerTarget;
    NiPoint3 tMarkerLocation;
    NiPoint2 MovieCoords;
    float fHeading;
    float fDistanceToPlayerSqr;
    float fMarkerDisplayDistance;
    MarkerIconTypes eMarkerIconType;
    RelativeMarkerHeight eRelativeMarkerHeight;
    MapMarkerSubCategories eMapMarkerSubCategories;
    MARKER_TYPE eMapMarkerType;
    bool bShowFloatingQuestMarker;
    bool bHostile;
};

static inline void SetMarkerLocation(
    NiPoint3& arDest,
    const NiPoint3& arBase,
    float afZOffset) {
    float fX = arBase.x;
    float fY = arBase.y;
    arDest.z = arBase.z + afZOffset;
    arDest.x = fX;
    arDest.y = fY;
}

// src: PC_PDB_2019 0x140a386e0
HUDMarkerData::HUDMarkerData(
    TESObjectREFR& arTargetREFR,
    MarkerIconTypes aeMarkerFrame,
    bool abShowFloatingQuestMarker,
    bool abHostile)
    : hMarkerTarget(arTargetREFR.GetHandle()) {
    tMarkerLocation.x = NiPoint3_ZERO.x;
    tMarkerLocation.y = NiPoint3_ZERO.y;
    tMarkerLocation.z = NiPoint3_ZERO.z;
    MovieCoords = NiPoint2_ZERO;
    fHeading = 0.0f;
    fDistanceToPlayerSqr = 0.0f;
    fMarkerDisplayDistance = 0.0f;
    eMarkerIconType = aeMarkerFrame;
    eRelativeMarkerHeight = kRelativeHeightSame;
    eMapMarkerSubCategories = kMapMarkerSubCatNone;
    eMapMarkerType = kMarkerTypeInvalid;
    bShowFloatingQuestMarker = abShowFloatingQuestMarker;
    bHostile = abHostile;

    float fZOffset = arTargetREFR.GetTeleport()
        ? fDoorMarkerDisplayHeight.uValue.f
        : fFloatQuestMarkerFloatHeight.uValue.f;

    SetMarkerLocation(tMarkerLocation, arTargetREFR.GetDisplayLocation(), fZOffset);

    NiPoint3 TargetDisplacementToPlayer =
        arTargetREFR.data.location - pPlayer_2->data.location;

    fDistanceToPlayerSqr = (eMarkerIconType == kMarkerIconQuestDoor)
        ? (TargetDisplacementToPlayer.x * TargetDisplacementToPlayer.x
           + TargetDisplacementToPlayer.y * TargetDisplacementToPlayer.y)
        : (TargetDisplacementToPlayer.x * TargetDisplacementToPlayer.x
           + TargetDisplacementToPlayer.y * TargetDisplacementToPlayer.y
           + TargetDisplacementToPlayer.z * TargetDisplacementToPlayer.z);
    fMarkerDisplayDistance = sqrtf(fDistanceToPlayerSqr) / fArbUnits.uValue.f;

    if (TargetDisplacementToPlayer.x != 0.0f || TargetDisplacementToPlayer.y != 0.0f) {
        fHeading = TargetDisplacementToPlayer.GetUnclampedZAngleFromVector();
        if (pPlayer_2->pParentCell) {
            fHeading += pPlayer_2->pParentCell->GetNorthRotation();
        }
    }

    if (eMarkerIconType != kMarkerIconQuestDoor) {
        float fZThreshold = fQuestMarkerZDiffThreshold.uValue.f;
        bool bBelow = (TargetDisplacementToPlayer.z < -fZThreshold);
        if (TargetDisplacementToPlayer.z > fZThreshold) {
            eRelativeMarkerHeight = kRelativeHeightAbove;
        }
        if (!(TargetDisplacementToPlayer.z > fZThreshold) && bBelow) {
            eRelativeMarkerHeight = kRelativeHeightBelow;
        }
    }

    if (eMarkerIconType == kMarkerIconMapMarker) {
        MapMarkerData* pMapMarker = arTargetREFR.GetMapMarkerData();
        if (pMapMarker) {
            eMapMarkerType = pMapMarker->GetMarkerType();
            eMapMarkerSubCategories = pMapMarker->GetTravelLoc()
                ? kMapMarkerSubCatDiscovered
                : kMapMarkerSubCatUndiscovered;
        }
    } else if (eMarkerIconType == kMarkerIconPowerArmor) {
        eMapMarkerType = kMarkerTypePowerArmor;
    } else if (eMarkerIconType == kMarkerIconDogmeat) {
        eMapMarkerType = kMarkerTypeDogmeat;
    } else if (eMarkerIconType == kMarkerIconCompanion) {
        eMapMarkerType = kMarkerTypeCompanion;
    }
}
}   // namespace ns_HUDMarkerData_ctor_TESObjectREFR
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140a38a20  game/interface/hud/HUDMarkerData.cpp:288
namespace ns_HUDMarkerData_GetMinorFrame {
class BSFixedStringCS {
public:
    BSFixedStringCS(const char*) throw();

private:
    void* entry;
};

class PowerArmorGeometry {
public:
    bool GetPowerArmorShouldBeVisible() const;
};

namespace nsHUDMarkerData {
const BSFixedStringCS& QCSTargeted();
const BSFixedStringCS& QCSDiscovered();
const BSFixedStringCS& QCSUndiscovered();
const BSFixedStringCS& QCSAbovePlayer();
const BSFixedStringCS& QCSBelowPlayer();
const BSFixedStringCS& QCSLevelWithPlayer();
}

extern unsigned BSFixedStringCS_QEmptyString_local_static_guard;
extern BSFixedStringCS BSFixedStringCS_QEmptyString_empty;
extern const char str_empty[];
extern const float real_42c80000;
extern PowerArmorGeometry* BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry;
extern void atexit_BSFixedStringCS_QEmptyString_empty();
extern "C" int atexit(void (*)());

class HUDMarkerData {
public:
    const BSFixedStringCS& GetMinorFrame() const;

private:
    uint32_t hMarkerTarget;
    float tMarkerLocation[3];
    float MovieCoords[2];
    float fHeading;
    float fDistanceToPlayerSqr;
    float fMarkerDisplayDistance;
    int eMarkerIconType;
    int eRelativeMarkerHeight;
    int eMapMarkerSubCategories;
};

// src: PC_PDB_2019 0x140a38a20
const BSFixedStringCS& HUDMarkerData::GetMinorFrame() const
{
    using namespace nsHUDMarkerData;
    const int icon = eMarkerIconType;
    switch (icon) {
    default:
    empty:
        if ((BSFixedStringCS_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedStringCS_QEmptyString_local_static_guard |= 1;
            new (&BSFixedStringCS_QEmptyString_empty) BSFixedStringCS(str_empty);
            atexit(atexit_BSFixedStringCS_QEmptyString_empty);
        }
        return BSFixedStringCS_QEmptyString_empty;
    case 5:
        switch (eMapMarkerSubCategories) {
        case 1: return QCSUndiscovered();
        case 2: return QCSDiscovered();
        case 3: return QCSTargeted();
        default: goto empty;
        }
    case 1: case 2: case 3: case 4:
    case 6: case 7: case 8: case 9: case 10:
        if (static_cast<unsigned>(icon - 1) <= 1 && real_42c80000 <= fMarkerDisplayDistance)
            return QCSLevelWithPlayer();
        if (BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry->GetPowerArmorShouldBeVisible())
            return QCSLevelWithPlayer();
        switch (eRelativeMarkerHeight) {
        case 1: return QCSBelowPlayer();
        case 2: return QCSLevelWithPlayer();
        case 3: return QCSAbovePlayer();
        default: goto empty;
        }
    }
}
}   // namespace ns_HUDMarkerData_GetMinorFrame

// @f4 0x140a39060  game/interface/hud/HUDMarkerData.cpp:511
namespace ns_HUDMarkerData_CalculateLocationMarkerScale {
// addr: 0x140a39060
// src: Fallout 4 PC_PDB_2019 0x140a39060 HUDMarkerData::CalculateLocationMarkerScale

extern float HUDMarkerData_fMarkerRevealDistSqr;
extern float fMapMarkerMaxPercentSize_uValue_str;
extern float fMapMarkerMinPercentSize_uValue_str;
extern float fCompMarkerHeight_uValue_str;
extern float real_3c23d70a;

struct HUDMarkerData {
    uint32_t hRef;
    float tMarkerLocation[3];
    float MovieCoords[2];
    float fHeading;
    float fDistanceToPlayerSqr;
    float fMarkerDisplayDistance;
    int eMarkerIconType;
    int eRelativeMarker;
    char pad[12];
    float CalculateLocationMarkerScale() const;
};

float HUDMarkerData::CalculateLocationMarkerScale() const
{
    float maxDist = HUDMarkerData_fMarkerRevealDistSqr;
    float scale;
    if (maxDist != 0.0f) {
        float dist = fDistanceToPlayerSqr;
        if (dist >= maxDist)
            dist = maxDist;
        float t = (dist - maxDist) / (0.0f - maxDist);
        scale = (fMapMarkerMaxPercentSize_uValue_str - fMapMarkerMinPercentSize_uValue_str) * t + fMapMarkerMinPercentSize_uValue_str;
    } else {
        scale = fMapMarkerMaxPercentSize_uValue_str;
    }
    return real_3c23d70a * fCompMarkerHeight_uValue_str * scale;
}
}   // namespace ns_HUDMarkerData_CalculateLocationMarkerScale

// @f4 0x140a390d0  game/interface/hud/HUDMarkerData.cpp:520
namespace ns_HUDMarkerData_CalculateLocationMarkerAlpha {
extern float fMapMarkerMinFadeAlpha_uValue_str;
extern float HUDMarkerData_fMarkerRevealDistSqr;
extern float HUDMarkerData_fMarkerFullAlphaDistanceSqr;

// src: PDB 1.10.155 HUDMarkerData::CalculateLocationMarkerAlpha
struct HUDMarkerData
{
    int hMarkerTarget;
    float tMarkerLocation[3];
    float MovieCoords[2];
    float fHeading;
    float fDistanceToPlayerSqr;

    float CalculateLocationMarkerAlpha();
};

float HUDMarkerData::CalculateLocationMarkerAlpha()
{
    float reveal = HUDMarkerData_fMarkerRevealDistSqr;
    float full = HUDMarkerData_fMarkerFullAlphaDistanceSqr;
    if (reveal != full)
    {
        float distance = fDistanceToPlayerSqr;
        if (distance >= reveal)
            distance = reveal;

        float alpha = (distance - reveal) / (full - reveal) * (100.0f - fMapMarkerMinFadeAlpha_uValue_str) + fMapMarkerMinFadeAlpha_uValue_str;
        if (alpha > 100.0f)
            return 100.0f;
        if (alpha < 0.0f)
            return 0.0f;
        return alpha;
    }
    return 100.0f;
}
}   // namespace ns_HUDMarkerData_CalculateLocationMarkerAlpha

// @f4 0x140a39170  game/interface/hud/HUDMarkerData.cpp:463
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_HUDMarkerData_CalculateFloatingMarkerPositionAndVisiblity {
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

namespace Scaleform { namespace Render {
template<class T> class Rect {
public:
    T x1, y1, x2, y2;
};
}}

namespace HUDMenuUtils {
void WorldPtToScreenPt3(const NiPoint3& arWorldPt, NiPoint3& arScreenPt);
}

class TESObjectREFR;

extern float fFloatQuestMarkerMaxDistance_uValue_str;
enum MarkerIconTypes { kMarkerIcon_None, kMarkerIcon_Quest, kMarkerIcon_QuestDoor };
enum RelativeMarkerHeight : int;
enum MapMarkerSubCategories : int;
enum MARKER_TYPE : int;

class HUDMarkerData {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hMarkerTarget;
    NiPoint3 tMarkerLocation;
    NiPoint2 MovieCoords;
    float fHeading, fDistanceToPlayerSqr, fMarkerDisplayDistance;
    MarkerIconTypes eMarkerIconType;
    RelativeMarkerHeight eRelativeMarkerHeight;
    MapMarkerSubCategories eMapMarkerSubCategories;
    MARKER_TYPE eMapMarkerType;
    bool bShowFloatingQuestMarker, bHostile;
    bool CalculateFloatingMarkerPositionAndVisiblity(const Scaleform::Render::Rect<float>& visibleRect);
};

// src: PC_PDB_2019 0x140a39170
bool HUDMarkerData::CalculateFloatingMarkerPositionAndVisiblity(const Scaleform::Render::Rect<float>& visibleRect) {
    bool result = false;
    const float distance = sqrtf(fDistanceToPlayerSqr);
    bool visible = true;
    if (eMarkerIconType == kMarkerIcon_Quest || eMarkerIconType == kMarkerIcon_QuestDoor)
        visible = distance <= fFloatQuestMarkerMaxDistance_uValue_str;
    if (visible) {
        NiPoint3 screenCoord(0.0f, 0.0f, 0.0f);
        HUDMenuUtils::WorldPtToScreenPt3(tMarkerLocation, screenCoord);
        const float left = visibleRect.x1, right = visibleRect.x2;
        const float top = visibleRect.y1, bottom = visibleRect.y2;
        MovieCoords = NiPoint2(
            left + (right - left) * screenCoord.x,
            top + (bottom - top) * (1.0f - screenCoord.y)
        );
        const bool onScreen = MovieCoords.x >= left && MovieCoords.x <= right &&
                              MovieCoords.y >= top && MovieCoords.y <= bottom;
        result = onScreen && screenCoord.z >= 0.0f;
    }
    return result;
}
}   // namespace ns_HUDMarkerData_CalculateFloatingMarkerPositionAndVisiblity
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140a392c0  game/interface/hud/HUDMarkerData.cpp:497
extern const float real_42c80000;
extern float fFloatQuestMarkerMinDistance_uValue_str;
extern float fFloatQuestMarkerMaxDistance_uValue_str;

class HUDMarkerData {
public:
    float CalculateFloatingQuestMarkerAlpha() const;

private:
    enum MarkerIconTypes {
        kQuestMarker = 1,
        kDoorQuestMarker = 2,
    };

    unsigned int hMarkerTarget;
    float tMarkerLocation[3];
    float movieCoords[2];
    float fHeading;
    float fDistanceToPlayerSqr;
    float fMarkerDisplayDistance;
    MarkerIconTypes eMarkerIconType;
};

// src: PC_PDB_2019 0x140a392c0
float HUDMarkerData::CalculateFloatingQuestMarkerAlpha() const {
    const float fullAlpha = real_42c80000;
    if (eMarkerIconType == kQuestMarker || eMarkerIconType == kDoorQuestMarker) {
        const float alpha = (std::sqrt(fDistanceToPlayerSqr) - fFloatQuestMarkerMaxDistance_uValue_str) /
                            (fFloatQuestMarkerMinDistance_uValue_str - fFloatQuestMarkerMaxDistance_uValue_str) * fullAlpha;
        if (!(alpha > fullAlpha)) {
            if (alpha < 0.0f) {
                return 0.0f;
            }
            return alpha;
        }
    }
    return fullAlpha;
}
