// Functions of shared/formcomponents/BGSAttackDataForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "ActorValueOwner.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BaseFormComponent.h"
#include "NiPointer.h"
#include "TESFileContainer.h"
#include "types/BGSBipedObjectForm.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSPerkRankArray.h"
#include "types/BGSPropertySheet.h"
#include "types/BGSSkinForm.h"

// @f4 0x140138260  shared/formcomponents/BGSAttackDataForm.cpp:76
class TESForm;




class BGSAttackDataMap : public NiRefObject
{
public:
    void InitItem(TESForm* apOwner);
};


// form types (only the values used here; enumerator names are guesses)
enum ENUM_FORM_ID
{
    FORM_TYPE_RACE = 0x11,
    FORM_TYPE_NPC_ = 0x2D
};

class TESForm : public BaseFormComponent
{
public:
    ENUM_FORM_ID GetFormType() const { return (ENUM_FORM_ID)cFormType; }

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BGSAttackDataForm : public BaseFormComponent
{
public:
    virtual void InitComponent(TESForm* apOwner);
    void AllocateData();

    NiPointer<BGSAttackDataMap> spAttackDataMap;
};

// TESRace bases before BGSAttackDataForm (pdb offsets 0x20..0x98); their fields are not used here
class TESFullName : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;   // meaning unknown
};

class TESDescription : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

class TESSpellList : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;   // meaning unknown
};




class TESRace : public TESForm, public TESFullName, public TESDescription, public TESSpellList,
                public BGSSkinForm, public BGSBipedObjectForm, public BGSKeywordForm, public BGSAttackDataForm
{
};

// TESActorBase bases (pdb offsets); their fields are not used here
class TESBoundAnimObject : public TESForm
{
public:
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
};

class TESActorBaseData : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
};

class TESContainer : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

class TESAIForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
};





class TESActorBase : public TESBoundAnimObject, public TESActorBaseData, public TESContainer, public TESSpellList,
                     public TESAIForm, public TESFullName, public ActorValueOwner, public BGSDestructibleObjectForm,
                     public BGSSkinForm, public BGSKeywordForm, public BGSAttackDataForm, public BGSPerkRankArray,
                     public BGSPropertySheet
{
};

class TESRaceForm : public BaseFormComponent
{
public:
    TESRace* pFormRace;   // name is a guess
};

class TESNPC : public TESActorBase, public TESRaceForm
{
};

// src: PC_PDB_2019 0x140138260
void BGSAttackDataForm::InitComponent(TESForm* apOwner)
{
    if (spAttackDataMap)
    {
        spAttackDataMap->InitItem(apOwner);
        return;
    }

    switch (apOwner->GetFormType())
    {
    case FORM_TYPE_RACE:
        AllocateData();
        break;
    case FORM_TYPE_NPC_:
        {
            TESRace* pRace = static_cast<TESNPC*>(apOwner)->pFormRace;
            spAttackDataMap = pRace ? pRace->spAttackDataMap : 0;
        }
        break;
    }
}
