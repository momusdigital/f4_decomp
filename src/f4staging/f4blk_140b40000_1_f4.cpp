// src/f4staging/f4blk_140b40000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"


// @f4 0x140b41440
namespace f4m_140b41440 {
namespace Scaleform {
namespace GFx {
class Movie;

class Value {
public:
    Value() : objectInterface(0), type(Undefined) {}
    Value(const char* str) : objectInterface(0), type(String) { data.string = str; }
    Value(unsigned int number) : objectInterface(0), type(UInt) { data.number = number; }
    ~Value() {
        if (IsManaged()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }

    bool SetMember(const char* name, const Value& value) {
        return objectInterface->SetMember(data.object, name, value, (type & TypeMask) == DisplayObject);
    }
    bool PushBack(const Value& value) { return objectInterface->PushBack(data.object, value); }

private:
    bool IsManaged() const { return (type & Managed) != 0; }
    enum { Undefined = 0, UInt = 4, String = 6, DisplayObject = 10, Managed = 0x40, TypeMask = 0x8F };
    class ObjectInterface {
    public:
        bool SetMember(void*, const char*, const Value&, bool);
        bool PushBack(void*, const Value&);
        void ObjectRelease(Value*, void*);
    };
    ObjectInterface* objectInterface;
    unsigned int type;
    union {
        unsigned int number;
        const char* string;
        void* object;
    } data;
    void* auxiliaryData;
};
static_assert(sizeof(Value) == 0x20, "GFx value layout");

void FUN_1420ff480(Movie* movie, Value* result, const char* className = 0, const Value* args = 0,
                   unsigned int argCount = 0);
}
}

class IMenu {
protected:
    unsigned char menuState[0x40];
    Scaleform::GFx::Movie* movie;
};

class LooksMenu : public IMenu {
protected:
    void AddControl(Scaleform::GFx::Value& controls, const char* text, unsigned int changeType);
};

// src: PC_PDB_2019 0x140b41440
void LooksMenu::AddControl(Scaleform::GFx::Value& controls, const char* text, unsigned int changeType) {
    Scaleform::GFx::Value control;
    Scaleform::GFx::FUN_1420ff480(movie, &control);
    control.SetMember("text", Scaleform::GFx::Value(text));
    control.SetMember("changeType", Scaleform::GFx::Value(changeType));
    controls.PushBack(control);
}
}   // namespace f4m_140b41440

// @f4 0x140b41580
namespace f4m_140b41580 {
namespace Scaleform {
namespace GFx {
class Movie;

class Value {
public:
    Value() : pObjectInterface(nullptr), Type(VT_Undefined) {}
    Value(bool value) : pObjectInterface(nullptr), Type(VT_Boolean) { mValue.boolean = value; }
    Value(unsigned value) : pObjectInterface(nullptr), Type(VT_UInt) { mValue.uint = value; }
    Value(double value) : pObjectInterface(nullptr), Type(VT_Number) { mValue.number = value; }
    Value(const char* value) : pObjectInterface(nullptr), Type(VT_String) { mValue.string = value; }
    ~Value()
    {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.object);
            pObjectInterface = nullptr;
        }
        Type = VT_Undefined;
    }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.object, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.object, name, value, IsDisplayObject());
    }
    bool RemoveElements(unsigned index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.object, index, count);
    }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.object, value); }

private:
    enum ValueType : unsigned {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTF_Managed = 0x40,
        VTF_TypeMask = 0x8f
    };
    class ObjectInterface {
    public:
        bool GetMember(void* object, const char* name, Value* value, bool displayObject) const;
        bool SetMember(void* object, const char* name, const Value& value, bool displayObject);
        bool RemoveElements(void* object, unsigned index, int count);
        bool PushBack(void* object, const Value& value);
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManagedValue() const { return (Type & VTF_Managed) != 0; }
    bool IsDisplayObject() const { return (Type & VTF_TypeMask) == VT_DisplayObject; }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        bool boolean;
        unsigned uint;
        double number;
        const char* string;
        void* object;
    } mValue;
    uint64_t DataAux;
};

class Movie {
public:
    void CreateObject(Value* value, const char* className = nullptr, const Value* args = nullptr, unsigned count = 0);
    void CreateArray(Value* value);
};
}
}

extern "C" void FUN_1420ff480(Scaleform::GFx::Movie* movie, Scaleform::GFx::Value* value, const char* className,
                             const Scaleform::GFx::Value* args, unsigned count);

inline void Scaleform::GFx::Movie::CreateObject(Value* value, const char* className, const Value* args, unsigned count)
{
    FUN_1420ff480(this, value, className, args, count);
}

namespace BGSCharacterMorph {
enum Axis {
    kTranslateX,
    kTranslateY,
    kTranslateZ,
    kRotateX,
    kRotateY,
    kRotateZ,
    kScaleX,
    kScaleY,
    kScaleZ
};

struct Group {
    BSFixedString name;
};
}

struct LooksMenuEvent {
    enum EventType : int;
};

class BGSHeadPart {
public:
    enum HeadPartType { kTotal = 10 };
};

class BGSChargenUtils {
public:
    unsigned GetFacialBoneRegionCount() const;
    unsigned GetFacialBoneRegionID(unsigned index) const;
    const char* GetFacialBoneRegionName(unsigned regionID) const;
    LooksMenuEvent::EventType GetBanterEventFromFacialRegion(unsigned regionID) const;
    const BGSCharacterMorph::Group* GetMorphGroupFromBoneRegion(unsigned regionID) const;
    bool GetValidBoneRegionScalingAxis(unsigned regionID, BGSCharacterMorph::Axis axis);
    bool GetValidBoneRegionSliderAxis(unsigned regionID, BGSCharacterMorph::Axis axis);
    float GetFacialBoneRegionSliderValue(unsigned regionID, BGSCharacterMorph::Axis axis);
    float GetFacialBoneRegionValue(unsigned regionID, BGSCharacterMorph::Axis axis) const;
    unsigned GetFacialMorphPresetCount(unsigned regionID) const;
    float GetFacialMorphPresetValue(unsigned regionID, unsigned& presetIndex) const;
    bool GetFacialRegionSupportsIntensity(unsigned regionID) const;
    unsigned GetFacePartCustomizationGroupIndexFromBoneRegion(unsigned regionID) const;
    unsigned GetFacePartCustomizationEntryCount(unsigned groupIndex) const;
    unsigned GetActiveFacePartCustomizationEntry(unsigned groupIndex);
    const char* GetFacePartCustomizationGroupName(unsigned groupIndex) const;
    BGSHeadPart::HeadPartType GetHeadPartTypeFromFacialRegion(unsigned regionID) const;
};

extern "C" BGSChargenUtils* DAT_145a67420[2];
extern "C" unsigned DAT_145a67440;
extern "C" const unsigned DAT_14377e170[9];

class IMenu {
protected:
    unsigned char inputHandlerState[0x20];
    Scaleform::GFx::Value menuObj;
    Scaleform::GFx::Movie* movie;
};

class LooksMenu : public IMenu {
protected:
    void InitializeBoneRegions();
};

// src: PC_PDB_2019 0x140b41580
void LooksMenu::InitializeBoneRegions()
{
    using Scaleform::GFx::Value;
    using namespace BGSCharacterMorph;

    Value facialBoneRegions;
    if (menuObj.GetMember("FacialBoneRegions", &facialBoneRegions)) {
        facialBoneRegions.RemoveElements(0);
        for (size_t characterIndex = 0; characterIndex < sizeof(DAT_145a67420) / sizeof(DAT_145a67420[0]); ++characterIndex) {
            BGSChargenUtils* const& chargen = DAT_145a67420[characterIndex];
            if (!chargen)
                continue;

            Value regions;
            movie->CreateArray(&regions);
            for (unsigned regionIndex = 0; regionIndex < chargen->GetFacialBoneRegionCount(); ++regionIndex) {
                Value region;
                Value axes;
                movie->CreateObject(&region);
                movie->CreateArray(&axes);
                const unsigned regionID = chargen->GetFacialBoneRegionID(regionIndex);
                region.SetMember("name", Value(chargen->GetFacialBoneRegionName(regionID)));
                region.SetMember("banterFlavor", Value(static_cast<unsigned>(chargen->GetBanterEventFromFacialRegion(regionID))));
                const Group* morphGroup = chargen->GetMorphGroupFromBoneRegion(regionID);
                for (unsigned axisIndex = kTranslateX; axisIndex <= kScaleX; ++axisIndex) {
                    if (axisIndex == kRotateY || axisIndex == kRotateZ)
                        continue;

                    const Axis axis = static_cast<Axis>(axisIndex);
                    Axis scalingAxis = axis;
                    bool isScalingAxis = chargen->GetValidBoneRegionScalingAxis(regionID, scalingAxis);
                    if (axis == kRotateX) {
                        if (!isScalingAxis) {
                            scalingAxis = kRotateY;
                            isScalingAxis = chargen->GetValidBoneRegionScalingAxis(regionID, scalingAxis);
                            if (!isScalingAxis) {
                                scalingAxis = kRotateZ;
                                goto checkFinalScalingAxis;
                            }
                        }
                    } else if (axis == kScaleX) {
                        scalingAxis = axis;
                        if (!isScalingAxis) {
                            scalingAxis = kScaleY;
                            isScalingAxis = chargen->GetValidBoneRegionScalingAxis(regionID, scalingAxis);
                            if (!isScalingAxis) {
                                scalingAxis = kScaleZ;
                            checkFinalScalingAxis:
                                isScalingAxis = chargen->GetValidBoneRegionScalingAxis(regionID, scalingAxis);
                            }
                        }
                    }

                    const bool isSlider = chargen->GetValidBoneRegionSliderAxis(regionID, axis);
                    Value axisEntry;
                    movie->CreateObject(&axisEntry);
                    if (isScalingAxis || isSlider) {
                        axisEntry.SetMember("buttonMapping", Value(DAT_14377e170[axisIndex]));
                        axisEntry.SetMember("axisIndex", Value(static_cast<unsigned>(scalingAxis)));
                        if (isSlider) {
                            axisEntry.SetMember("isSlider", Value(true));
                            axisEntry.SetMember("axisSliderValue", Value(chargen->GetFacialBoneRegionSliderValue(regionID, scalingAxis)));
                        }
                        if (isScalingAxis) {
                            axisEntry.SetMember("isScalingAxis", Value(true));
                            axisEntry.SetMember("axisScalingValue", Value(chargen->GetFacialBoneRegionValue(regionID, scalingAxis)));
                        }
                    }
                    axes.PushBack(axisEntry);
                }

                region.SetMember("axisArray", axes);
                region.SetMember("regionID", Value(regionID));
                if (morphGroup) {
                    region.SetMember("presetCount", Value(chargen->GetFacialMorphPresetCount(regionID)));
                    unsigned presetIndex = 0;
                    float intensity = chargen->GetFacialMorphPresetValue(regionID, presetIndex);
                    region.SetMember("presetIndex", Value(presetIndex));
                    if (presetIndex == 0)
                        intensity = -1.0f;
                    region.SetMember("presetIntensity", Value(intensity));
                    region.SetMember("presetsSupportIntensity", Value(chargen->GetFacialRegionSupportsIntensity(regionID)));
                    region.SetMember("associatedPresetGroup", Value(morphGroup->name.QString()));
                } else {
                    const unsigned groupIndex = chargen->GetFacePartCustomizationGroupIndexFromBoneRegion(regionID);
                    if (groupIndex != static_cast<unsigned>(-1)) {
                        region.SetMember("presetCount", Value(chargen->GetFacePartCustomizationEntryCount(groupIndex)));
                        DAT_145a67420[DAT_145a67440]->GetActiveFacePartCustomizationEntry(groupIndex);
                        region.SetMember("presetIntensity", Value(-1.0));
                        region.SetMember("associatedPresetGroup", Value(chargen->GetFacePartCustomizationGroupName(groupIndex)));
                    }
                }

                const BGSHeadPart::HeadPartType headPart = chargen->GetHeadPartTypeFromFacialRegion(regionID);
                if (headPart != BGSHeadPart::kTotal)
                    region.SetMember("headPart", Value(static_cast<unsigned>(headPart)));
                regions.PushBack(region);
            }
            facialBoneRegions.PushBack(regions);
        }
    }
}
}   // namespace f4m_140b41580
