// Functions of shared/formcomponents/FormComponentCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <stddef.h>
#include "shared/TESEnchantableForm.h"
#include "shared/TESLeveledList.h"
#include "shared/TESModel.h"
#include "types/TESAIForm.h"
#include "types/TESActorBaseData.h"
#include "types/TESAttackDamageForm.h"
#include "types/BGSBipedObjectForm.h"
#include "types/BGSIdleCollection.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSEquipType.h"
#include "types/BGSMessageIcon.h"
#include "types/BGSPickupPutdownSounds.h"
#include "types/BGSSkinForm.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSBlockBashData.h"
#include "types/BGSMenuDisplayObject.h"
#include "types/BGSAttackDataForm.h"
#include "types/BGSOverridePackCollection.h"
#include "types/BGSPerkRankArray.h"
#include "types/BGSInstanceNamingRulesForm.h"
#include "types/BGSPropertySheet.h"
#include "types/TESDescription.h"
#include "types/TESFullName.h"
#include "types/TESHealthForm.h"
#include "types/TESProduceForm.h"
#include "types/TESImageSpaceModifiableForm.h"

// @f4 0x140147480  shared/formcomponents/FormComponentCollection.cpp:63
extern "C" {
    void memset_2(void* dest, const void* src, size_t count);
}

void* FormComponentCollection_ctor(void* self) {
    memset(self, 0, 0x170);
    return self;
}

// @f4 0x1401474b0  shared/formcomponents/FormComponentCollection.cpp:69
// Does nothing (an empty override or callback).
void FormComponentCollection_dtor()
{
}

// @f4 0x1401474c0  shared/formcomponents/FormComponentCollection.cpp:75
namespace ns_FormComponentCollection_InitFormComponentArray {
class TESForm;
struct FormMethods {
    void* inherited[68];
    void* (*GetObjectTemplate)(TESForm*);
    void* (*GetPreviewTransform)(TESForm*);
    void* (*GetAttachParent)(TESForm*);
};
class TESForm {
public:
    virtual ~TESForm();
    FormMethods& Methods() { return **reinterpret_cast<FormMethods**>(this); }
};
class TESBipedModelForm {};
class TESTexture {};
class TESRaceForm {};
class TESSpellList {};
class TESValueForm {};
class TESWeightForm {};
class TESReactionForm {};
template<int Count> class TESImageSpaceModifiableCountForm {};

extern void* TESForm_GetFormComponent_2(TESForm*, unsigned);

struct FormComponentCollection {
    TESForm* form;
    TESAIForm* aiForm;
    TESActorBaseData* actorBaseData;
    TESAttackDamageForm* attackDamageForm;
    TESBipedModelForm* bipedModelForm;
    void* ccntComponent;
    TESDescription* description;
    TESEnchantableForm* enchantableForm;
    TESFullName* fullName;
    TESHealthForm* healthForm;
    TESTexture* texture;
    TESLeveledList* leveledList;
    TESModel* model;
    TESProduceForm* produceForm;
    TESRaceForm* raceForm;
    BGSBipedObjectForm* bipedObjectForm;
    TESSpellList* spellList;
    TESValueForm* valueForm;
    TESWeightForm* weightForm;
    TESReactionForm* reactionForm;
    BGSIdleCollection* idleCollection;
    BGSDestructibleObjectForm* destructibleObjectForm;
    BGSEquipType* equipType;
    void* reservedComponent;
    TESImageSpaceModifiableForm* imageSpaceModifiableForm;
    TESImageSpaceModifiableCountForm<4>* imageSpaceModifiableCountFormFour;
    BGSMessageIcon* messageIcon;
    BGSPickupPutdownSounds* pickupPutdownSounds;
    BGSSkinForm* skinForm;
    BGSKeywordForm* keywordForm;
    BGSBlockBashData* blockBashData;
    BGSMenuDisplayObject* menuDisplayObject;
    BGSAttackDataForm* attackDataForm;
    BGSOverridePackCollection* overridePackCollection;
    BGSPerkRankArray* perkRankArray;
    void* appaComponent;
    void* objtComponent;
    void* ptrnComponent;
    void* cmfiComponent;
    BGSInstanceNamingRulesForm* instanceNamingRulesForm;
    void* cprsComponent;
    void* cflrComponent;
    void* cntrComponent;
    void* ccusComponent;
    void* catcComponent;
    void* feimComponent;
    void InitFormComponentArray(TESForm* form);
};

void FormComponentCollection::InitFormComponentArray(TESForm* apForm)
{
    memset(this, 0, sizeof(*this));
    this->form = apForm;
    aiForm = dynamic_cast<TESAIForm*>(apForm);
    actorBaseData = dynamic_cast<TESActorBaseData*>(apForm);
    attackDamageForm = dynamic_cast<TESAttackDamageForm*>(apForm);
    bipedModelForm = dynamic_cast<TESBipedModelForm*>(apForm);
    bipedObjectForm = dynamic_cast<BGSBipedObjectForm*>(apForm);
    cflrComponent = TESForm_GetFormComponent_2(apForm, 'RLFC');
    ccntComponent = TESForm_GetFormComponent_2(apForm, 'TNCC');
    appaComponent = TESForm_GetFormComponent_2(apForm, 'APPA');
    objtComponent = TESForm_GetFormComponent_2(apForm, 'TJBO');
    if (!objtComponent) objtComponent = apForm->Methods().GetObjectTemplate(apForm);
    ptrnComponent = TESForm_GetFormComponent_2(apForm, 'NRTP');
    if (!ptrnComponent) ptrnComponent = apForm->Methods().GetPreviewTransform(apForm);
    cmfiComponent = TESForm_GetFormComponent_2(apForm, 'IFMC');
    description = dynamic_cast<TESDescription*>(apForm);
    enchantableForm = dynamic_cast<TESEnchantableForm*>(apForm);
    fullName = dynamic_cast<TESFullName*>(apForm);
    healthForm = dynamic_cast<TESHealthForm*>(apForm);
    texture = dynamic_cast<TESTexture*>(apForm);
    leveledList = dynamic_cast<TESLeveledList*>(apForm);
    model = dynamic_cast<TESModel*>(apForm);
    produceForm = dynamic_cast<TESProduceForm*>(apForm);
    raceForm = dynamic_cast<TESRaceForm*>(apForm);
    spellList = dynamic_cast<TESSpellList*>(apForm);
    valueForm = dynamic_cast<TESValueForm*>(apForm);
    weightForm = dynamic_cast<TESWeightForm*>(apForm);
    reactionForm = dynamic_cast<TESReactionForm*>(apForm);
    idleCollection = dynamic_cast<BGSIdleCollection*>(apForm);
    destructibleObjectForm = dynamic_cast<BGSDestructibleObjectForm*>(apForm);
    equipType = dynamic_cast<BGSEquipType*>(apForm);
    imageSpaceModifiableForm = dynamic_cast<TESImageSpaceModifiableForm*>(apForm);
    imageSpaceModifiableCountFormFour = dynamic_cast<TESImageSpaceModifiableCountForm<4>*>(apForm);
    messageIcon = dynamic_cast<BGSMessageIcon*>(apForm);
    pickupPutdownSounds = dynamic_cast<BGSPickupPutdownSounds*>(apForm);
    skinForm = dynamic_cast<BGSSkinForm*>(apForm);
    keywordForm = dynamic_cast<BGSKeywordForm*>(apForm);
    blockBashData = dynamic_cast<BGSBlockBashData*>(apForm);
    menuDisplayObject = dynamic_cast<BGSMenuDisplayObject*>(apForm);
    attackDataForm = dynamic_cast<BGSAttackDataForm*>(apForm);
    overridePackCollection = dynamic_cast<BGSOverridePackCollection*>(apForm);
    perkRankArray = dynamic_cast<BGSPerkRankArray*>(apForm);
    instanceNamingRulesForm = dynamic_cast<BGSInstanceNamingRulesForm*>(apForm);
    cprsComponent = TESForm_GetFormComponent_2(apForm, 'SRPC');
    if (!cprsComponent) cprsComponent = dynamic_cast<BGSPropertySheet*>(apForm);
    cntrComponent = TESForm_GetFormComponent_2(apForm, 'RTNC');
    ccusComponent = TESForm_GetFormComponent_2(apForm, 'SUCC');
    catcComponent = TESForm_GetFormComponent_2(apForm, 'CTAC');
    if (!catcComponent) catcComponent = apForm->Methods().GetAttachParent(apForm);
    feimComponent = TESForm_GetFormComponent_2(apForm, 'MIEF');
}
}   // namespace ns_FormComponentCollection_InitFormComponentArray

// @f4 0x140147ac0  shared/formcomponents/FormComponentCollection.cpp:156
extern "C" void FormComponentCollection_InitializeDataAllComponents(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint64_t count = 0x2E;
    do {
        void* obj = *reinterpret_cast<void**>(p);
        if (obj != nullptr) {
            void** vtable = *reinterpret_cast<void***>(obj);
            typedef void (*Func)(void*);
            Func fn = reinterpret_cast<Func>(vtable[2]);
            fn(obj);
        }
        p += 8;
    } while (--count);
}

// @f4 0x140147b00  shared/formcomponents/FormComponentCollection.cpp:166
struct Cls {
    void* ptr;
};

extern "C" void FormComponentCollection_ClearDataAllComponents(Cls* self)
{
    Cls* p = self;
    uint64_t count = 0x2E;
    do {
        void* obj = p->ptr;
        if (obj != nullptr) {
            void** vtable = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*)>(vtable[3])(obj);
        }
        ++p;
    } while (--count);
}

// @f4 0x140147b40  shared/formcomponents/FormComponentCollection.cpp:178
struct LinkedComponent
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Relink(LinkedComponent* source, LinkedComponent* root);
    virtual void Copy(LinkedComponent* source);
};

struct ComponentSlotSet
{
    LinkedComponent* components[46];
    void CopyAndRelink(ComponentSlotSet* source);
};

// src: reasoned name; copies 46 optional component slots and relinks each to the destination root.
void ComponentSlotSet::CopyAndRelink(ComponentSlotSet* sourceSet)
{
    if (sourceSet) {
        LinkedComponent** source = sourceSet->components;
        LinkedComponent** destination = components;
        LinkedComponent** root = destination;
        size_t remaining = 46;
        do {
            if (*destination && *source) {
                (*destination)->Copy(*source);
                if (*root)
                    (*destination)->Relink(*source, *root);
            }
            ++destination;
            ++source;
        } while (--remaining);
    }
}

// @f4 0x140147bd0  shared/formcomponents/FormComponentCollection.cpp:217
struct RecordVisitor;
struct RecordGroup {
    virtual void Release();
    virtual void Clear();
    virtual uint32_t GetSize();
    virtual bool IsEmpty();
    virtual void Accept(RecordVisitor*);
};

struct RecordGroups {
    RecordGroup* groups[46];
};

void FormComponentCollection_InitAllComponents(const RecordGroups* collection, RecordVisitor* visitor)
{
    if (visitor) {
        RecordGroup* const* slot = collection->groups;
        size_t remaining = sizeof(collection->groups) / sizeof(*slot);
        do {
            RecordGroup* group = *slot;
            if (group)
                group->Accept(visitor);
            ++slot;
        } while (--remaining);
    }
}
