// Functions of game/interface/hud/HUDCompassMarker in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint2.h"
#include "MemoryManager.h"
#include "Scaleform_GFx_Value.h"
#include <memory>
#include "shared/ScaleformHeap.h"
#include "enums/MarkerIconTypes.h"

// @f4 0x140a216c0  game/interface/hud/HUDCompassMarker.cpp:109
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#define NIPOINT3COPY_SPECIAL_MEMBERS

namespace BSStringPool {
class Entry;
}
class BSFixedStringCS {
  public:
    BSStringPool::Entry *pData;
    BSFixedStringCS &operator=(const BSFixedStringCS &);
    const char *QString() const;
    unsigned QLength() const;
    ~BSFixedStringCS();
};
class HUDMarkerData {
  public:
    unsigned hMarkerTarget;
    NiPoint3 tMarkerLocation;
    NiPoint2 MovieCoords;
    float fHeading, fDistanceToPlayerSqr, fMarkerDisplayDistance;
    unsigned eMarkerIconType, eRelativeMarkerHeight, eMapMarkerSubCategories, eMapMarkerType;
    bool bShowFloatingQuestMarker, bHostile;
    const BSFixedStringCS &GetMajorFrame() const;
    const BSFixedStringCS &GetMinorFrame() const;
    const BSFixedStringCS &GetFlashSymbolNameForMapMarker() const;
    float CalculateLocationMarkerScale() const;
    float CalculateLocationMarkerAlpha() const;
    float CalculateQuestMarkerDisplayScale() const;
};
using Scaleform::GFx::Value;
extern void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value::ObjectInterface *, Value *, void *);
extern void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value::ObjectInterface *, Value *, void *);

class ManagedValue : public Value {
  public:
    bool IsManaged() const { return ((unsigned(Type) >> 6) & 1) != 0; }
    ManagedValue(const ManagedValue &rhs) {
        pObjectInterface = 0;
        Type = rhs.Type;
        mValue = rhs.mValue;
        DataAux = rhs.DataAux;
        if (rhs.IsManaged()) {
            pObjectInterface = rhs.pObjectInterface;
            Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(pObjectInterface, this, mValue.pData);
        }
    }
    ~ManagedValue() {
        if (IsManaged()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = VT_Undefined;
    }
};
class BSGFxObject : public ManagedValue {
    char handler[24];

  public:
    // GetMember returns a Value whose managed object is released after display construction.
    ManagedValue GetMember(const char *) const;
    void SetMemberString(const char *, const char *);
};
// The array destructor takes its member buffer and count. Its elements are opaque here.
extern void Scaleform_ConstructorCPP_Scaleform_GFx_MemberValue_DestructArray(void *, size_t);
extern ScaleformHeap *Scaleform_Memory_pGlobalHeap;
class BSGFxDisplayObject : public BSGFxObject {
    BSGFxDisplayObject *pParentDisplayObject;
    unsigned __int64 InitialState;

  public:
    struct DisplayObjectInit {
        __declspec(align(16)) char initDisplayInfo[224];
        BSFixedStringCS symbolName, instanceName;
        int depth;
        void *data;
        size_t size, capacity;
        DisplayObjectInit(const char *);
        ~DisplayObjectInit() {
            Scaleform_ConstructorCPP_Scaleform_GFx_MemberValue_DestructArray(data, size);
            if (data)
                Scaleform_Memory_pGlobalHeap->Free(data);
        }
    };
    static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void *);
    BSGFxDisplayObject(BSGFxDisplayObject &, const DisplayObjectInit &);
    BSGFxDisplayObject(const Value &);
    virtual ~BSGFxDisplayObject();
};
extern bool BSGFxDisplayObject_GotoAndStop(BSGFxDisplayObject *, const char *);
extern bool BSGFxDisplayObject_SetText(BSGFxDisplayObject *, const char *);
class BSGFxDisplayObjectScopedUpdate {
    __declspec(align(16)) char displayInfo[464];

  public:
    enum VERTICAL_ALIGNMENT { Top };
    BSGFxDisplayObjectScopedUpdate(BSGFxDisplayObject &);
    ~BSGFxDisplayObjectScopedUpdate();
    void ScaleToHeight(float);
    void SetAlpha(float);
    void AlignVertical(VERTICAL_ALIGNMENT, float);
    void SetYScale(float);
};
extern void BSGFxDisplayObjectScopedUpdate_SetXScale(BSGFxDisplayObjectScopedUpdate *, float);
class BSGFxShaderFXTarget : public BSGFxDisplayObject {
    char shaderState[96];

  public:
    void SetToHUDColor(bool);
};
class HUDCompassMarkerBase : public BSGFxShaderFXTarget {
  protected:
    bool bShowHUDWarningColor;
};
class HUDCompassMarker : public HUDCompassMarkerBase {
    HUDMarkerData CompassMarkerData;
    BSFixedStringCS MajorFrameLabel, MinorFrameLabel;
    std::unique_ptr<BSGFxDisplayObject> spLocationIcon_mc, spMarkerShape_mc;
    float MarkerDistanceSqr;
    unsigned eMapMarkerType;

  public:
    void SetCompassMarkerData(const HUDMarkerData &);
};
extern float fCompMarkerY_uValue_str;
class PowerArmorGeometry;
extern PowerArmorGeometry *BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry;
extern bool PowerArmorGeometry_GetPowerArmorShouldBeVisible(const PowerArmorGeometry *);
extern const char str_empty_11[], str_empty[];
struct DistanceText {
    char buffer[32];
    const char *text;
    unsigned short length, capacity;
    DistanceText() : text(0), length(0), capacity(0) {}
};
// The formatter uses a 32-byte fixed string with two adjacent 16-bit fields.
extern int BSStringT_char_32_FixedLengthMemoryManagementPol_SPrintF(DistanceText *, const char *, ...);

template <class T> inline bool UpdateMarkerField(T &field, const T &value) {
    if (!(field == value)) {
        field = value;
        return true;
    }
    return false;
}
inline bool operator==(const BSFixedStringCS &lhs, const BSFixedStringCS &rhs) { return lhs.pData == rhs.pData; }

// src: PC_PDB_2019 0x140a216c0
void HUDCompassMarker::SetCompassMarkerData(const HUDMarkerData &arMarkerData) {
    HUDMarkerData &marker = CompassMarkerData;
    marker = arMarkerData;
    bool major = UpdateMarkerField(MajorFrameLabel, CompassMarkerData.GetMajorFrame());
    bool distance = UpdateMarkerField(MarkerDistanceSqr, CompassMarkerData.fDistanceToPlayerSqr) || major;
    bool color = UpdateMarkerField(bShowHUDWarningColor, CompassMarkerData.bHostile);
    bool type = UpdateMarkerField(eMapMarkerType, CompassMarkerData.eMapMarkerType);
    bool minor = UpdateMarkerField(MinorFrameLabel, CompassMarkerData.GetMinorFrame()) || major || type;
    if (major)
        BSGFxDisplayObject_GotoAndStop(this, MajorFrameLabel.QString());
    if (type) {
        spLocationIcon_mc = std::unique_ptr<BSGFxDisplayObject>(
            eMapMarkerType == 90 ? 0
                                 : new BSGFxDisplayObject(
                                       *this, BSGFxDisplayObject::DisplayObjectInit(
                                                  CompassMarkerData.GetFlashSymbolNameForMapMarker().QString())));
    }
    BSGFxDisplayObject MarkerIcon_mc(spLocationIcon_mc ? ManagedValue(*spLocationIcon_mc)
                                                       : GetMember("MarkerIcon_mc"));
    if (major) {
        spMarkerShape_mc = std::unique_ptr<BSGFxDisplayObject>(
            marker.eMarkerIconType >= MIT_MARKER_QUEST && marker.eMarkerIconType <= MIT_MARKER_PLAYERSET
                ? new BSGFxDisplayObject(MarkerIcon_mc.GetMember("MarkerShape_mc"))
                : 0);
    }
    if (minor && MinorFrameLabel.QLength())
        BSGFxDisplayObject_GotoAndStop(&MarkerIcon_mc, MinorFrameLabel.QString());
    if (spLocationIcon_mc && (type || distance)) {
        {
            BSGFxDisplayObjectScopedUpdate displayInfo(*spLocationIcon_mc);
            displayInfo.ScaleToHeight(CompassMarkerData.CalculateLocationMarkerScale());
            displayInfo.SetAlpha(CompassMarkerData.CalculateLocationMarkerAlpha());
        }
        {
            BSGFxDisplayObjectScopedUpdate displayInfo(*spLocationIcon_mc);
            displayInfo.AlignVertical(BSGFxDisplayObjectScopedUpdate::Top, fCompMarkerY_uValue_str);
        }
    }
    if (distance && marker.eMarkerIconType >= MIT_MARKER_QUEST && marker.eMarkerIconType <= MIT_MARKER_PLAYERSET) {
        BSGFxDisplayObject Distance_tf(MarkerIcon_mc.GetMember("Distance_tf"));
        Distance_tf.SetMemberString("autoSize", "center");
        unsigned meters = static_cast<unsigned>(CompassMarkerData.fMarkerDisplayDistance);
        if (meters <= 99 && !PowerArmorGeometry_GetPowerArmorShouldBeVisible(BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry)) {
            DistanceText distanceText;
            BSStringT_char_32_FixedLengthMemoryManagementPol_SPrintF(&distanceText, "%02u", meters);
            BSGFxDisplayObject_SetText(&Distance_tf, distanceText.text ? distanceText.text : str_empty);
        } else
            BSGFxDisplayObject_SetText(&Distance_tf, str_empty_11);
        float scale = CompassMarkerData.CalculateQuestMarkerDisplayScale();
        BSGFxDisplayObjectScopedUpdate displayInfo(*spMarkerShape_mc);
        BSGFxDisplayObjectScopedUpdate_SetXScale(&displayInfo, scale);
        displayInfo.SetYScale(scale);
    }
    if (color)
        SetToHUDColor(bShowHUDWarningColor);
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
