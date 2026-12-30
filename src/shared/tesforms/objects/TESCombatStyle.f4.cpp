// Functions of shared/tesforms/objects/TESCombatStyle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include <new>
#include "shared/BGSLocalizedString.h"
#include "shared/BGSNavmeshableObject.h"
#include "shared/BGSOpenCloseForm.h"
#include "shared/FormFactoryBase.h"
#include "shared/TESMagicTargetForm.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/DestructibleObjectData.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSPropertySheet.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSForcedLocRefType.h"
#include "types/BGSNativeTerminalForm.h"
#include "types/TESFullName.h"

// @f4 0x14030edc0  shared/tesforms/objects/TESCombatStyle.cpp:169
namespace ns_TESCombatStyle_ctor {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSTerminal;

// A combat style.  src: PC_PDB_2019 (class name, base, field and data type names); data field names src: modding
// community (CommonLibF4)
class TESCombatStyle : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESCombatStyle();
    virtual ~TESCombatStyle();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();

    // src: reasoned (default values from the game)
    struct CombatStyleGeneralData {
        CombatStyleGeneralData() : offensiveMult(0.5f), defensiveMult(0.5f), groupOffensiveMult(1.0f), meleeScoreMult(1.0f), magicScoreMult(1.0f), rangedScoreMult(1.0f), shoutScoreMult(1.0f), unarmedScoreMult(1.0f), staffScoreMult(1.0f), avoidThreatChance(0.2f), dodgeThreatChance(0.2f), evadeThreatChance(0.2f) {}
        float offensiveMult;
        float defensiveMult;
        float groupOffensiveMult;
        float meleeScoreMult;
        float magicScoreMult;
        float rangedScoreMult;
        float shoutScoreMult;
        float unarmedScoreMult;
        float staffScoreMult;
        float avoidThreatChance;
        float dodgeThreatChance;
        float evadeThreatChance;
    };
    // src: reasoned (default values from the game)
    struct CombatStyleMeleeData {
        CombatStyleMeleeData() : attackIncapacitatedMult(1.0f), powerAttackIncapacitatedMult(1.0f), powerAttackBlockingMult(1.0f), bashMult(1.0f), bashRecoilMult(1.0f), bashAttackMult(1.0f), bashPowerAttackMult(1.0f), specialAttackMult(0.1f), blockWhenStaggeredMult(1.0f), attackStaggeredMult(1.0f) {}
        float attackIncapacitatedMult;
        float powerAttackIncapacitatedMult;
        float powerAttackBlockingMult;
        float bashMult;
        float bashRecoilMult;
        float bashAttackMult;
        float bashPowerAttackMult;
        float specialAttackMult;
        float blockWhenStaggeredMult;
        float attackStaggeredMult;
    };
    // src: reasoned (default values from the game)
    struct CombatStyleRangedData {
        CombatStyleRangedData() : accuracyMult(0.75f) {}
        float accuracyMult;
    };
    // src: reasoned (default values from the game)
    struct CombatStyleCloseRangeData {
        CombatStyleCloseRangeData() : circleMult(0.2f), fallbackMult(0.2f), flankDistanceMult(0.2f), stalkTimeMult(0.2f), chargeDistanceMult(0.2f), flipThrowProbability(0.0f), sprintFastProbability(0.0f), sideStepProbability(0.0f), throwMaxTargets(1), flankVarianceMult(0.5f) {}
        float circleMult;
        float fallbackMult;
        float flankDistanceMult;
        float stalkTimeMult;
        float chargeDistanceMult;
        float flipThrowProbability;
        float sprintFastProbability;
        float sideStepProbability;
        float disengageProbability;
        uint32_t throwMaxTargets;
        float flankVarianceMult;
    };
    // src: reasoned (default values from the game)
    struct CombatStyleLongRangeData {
        CombatStyleLongRangeData() : strafeMult(0.5f), adjustRangeMult(0.5f), crouchMult(0.5f), waitMult(0.5f), rangeMult(0.5f) {}
        float strafeMult;
        float adjustRangeMult;
        float crouchMult;
        float waitMult;
        float rangeMult;
    };
    // src: reasoned (default values from the game)
    struct CombatStyleCoverData {
        CombatStyleCoverData() : coverSearchDistanceMult(0.5f) {}
        float coverSearchDistanceMult;
    };
    // src: reasoned (default values from the game)
    struct CombatStyleFlightData {
        CombatStyleFlightData() : hoverChance(0.5f), diveBombChance(1.0f), groundAttackChance(0.5f), hoverTime(0.5f), groundAttackTime(0.5f), perchAttackChance(0.5f), perchAttackTime(0.5f), flyingAttackChance(0.75f) {}
        float hoverChance;
        float diveBombChance;
        float groundAttackChance;
        float hoverTime;
        float groundAttackTime;
        float perchAttackChance;
        float perchAttackTime;
        float flyingAttackChance;
    };

    CombatStyleGeneralData GeneralData;        // +20
    CombatStyleMeleeData MeleeData;            // +50
    CombatStyleRangedData RangedData;          // +78
    CombatStyleCloseRangeData CloseRangeData;  // +7C
    CombatStyleLongRangeData LongRangeData;    // +A8
    CombatStyleCoverData CoverData;            // +BC
    CombatStyleFlightData FlightData;          // +C0
    uint32_t uiFlags;                          // +E0
};

// Builds a combat style with the default values.
// src: PC_PDB_2019 0x14030edc0
TESCombatStyle::TESCombatStyle() : uiFlags(1)
{
    formType = 0x53;
    // The reduced class declaration omits virtual slots before InitializeData.
    TESCombatStyle::InitializeData();
}
}   // namespace ns_TESCombatStyle_ctor

// @f4 0x14030fb30  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_TESCombatStyle_83_25_4_ctor {
// The constructor of ConcreteObjectFormFactory<TESCombatStyle, 83, 25, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 83 (0x53); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESCombatStyle;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) LocalIFormFactory {
public:
    LocalIFormFactory(const char* a_name) : name(a_name) {}
    virtual ~LocalIFormFactory();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, LocalIFormFactory* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public LocalIFormFactory {
public:
    ConcreteFormFactory(const char* a_name) : LocalIFormFactory(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<TESCombatStyle, 83, 25, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESCombatStyle_83_25_4_ctor

// @f4 0x14030fba0
namespace ns_ConcreteObjectFormFactory_TESCombatStyle_83_25_4_dtor {
// The destructor of ConcreteFormFactory<TESCombatStyle, 83>: clears the factory slot of form type 83 (0x53), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESCombatStyle;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESCombatStyle_83_25_4_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESCombatStyle_83_25_4_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESCombatStyle, 83>::ConcreteObjectFormFactory_TESCombatStyle_83_25_4_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESCombatStyle_83_25_4_dtor
