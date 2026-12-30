// Functions of shared/tesforms/character/BGSPerk in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include "Setting.h"
#include "shared/BGSLocalizedString.h"
#include "shared/BGSNavmeshableObject.h"
#include "shared/BGSOpenCloseForm.h"
#include "shared/FormFactoryBase.h"
#include "shared/TESMagicTargetForm.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSPropertySheet.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSForcedLocRefType.h"
#include "types/BGSNativeTerminalForm.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/DestructibleObjectData.h"

// @f4 0x1405703f0  shared/tesforms/character/BGSPerk.cpp:778
namespace ns_BGSPerk_ctor {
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
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSTerminal;

// A form's description.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESDescription : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESDescription();
    virtual ~TESDescription();
    uint8_t pad08[0x10];
};
// A form's icon.  src: PC_PDB_2019 (class name)
class TESIcon : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESIcon();
    virtual ~TESIcon();
    uint8_t pad08[0x8];
};
// A list of conditions.  src: PC_PDB_2019 (class name)
class TESConditionItem;
class TESCondition {
public:
    // src: PC_PDB_2019 (bound name)
    TESCondition();
    ~TESCondition();
    TESConditionItem* head;
};
// A shared, case-sensitive string.  src: PC_PDB_2019 (class name)
class BSFixedStringCS {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedStringCS();
    ~BSFixedStringCS();
    const char* data;
};
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);
// A BSTArray on the heap.  src: PC_PDB_2019 (class name BSTArray)
struct PerkArray {
    PerkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A perk: ranks of effects the player picks.  src: PC_PDB_2019 (class name, field names)
class BGSPerk : public TESForm, public TESFullName, public TESDescription, public TESIcon {
public:
    // src: PC_PDB_2019 (bound name)
    BGSPerk();
    virtual ~BGSPerk();
    // The perk's values.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct PerkData {
        uint8_t ucTrait;
        uint8_t ucLevel;
        uint8_t ucNumRanks;
        uint8_t ucPlayable;
        uint8_t ucHidden;
    } Data;
    TESCondition PerkConditions;
    PerkArray PerkEntries;
    BGSPerk* pNextPerk;
    BGSSoundDescriptorForm* pSound;
    BSFixedStringCS SWFFile;
};

BGSPerk::BGSPerk()
{
    formType = 0x5f;
    Data.ucTrait = 0;
    Data.ucLevel = 0;
    Data.ucNumRanks = 1;
    Data.ucPlayable = 1;
    Data.ucHidden = 0;
    pNextPerk = 0;
    pSound = 0;
}
}   // namespace ns_BGSPerk_ctor

// @f4 0x1405729e0  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSPerk_95_39_0_ctor {
// The constructor of ConcreteObjectFormFactory<BGSPerk, 95, 39, 0>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 95 (0x5f); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSPerk;  // src: RTTI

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

template ConcreteObjectFormFactory<BGSPerk, 95, 39, 0>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSPerk_95_39_0_ctor

// @f4 0x140572d00
namespace ns_ConcreteObjectFormFactory_BGSPerk_95_39_0_dtor {
// The destructor of ConcreteFormFactory<BGSPerk, 95>: clears the factory slot of form type 95 (0x5f), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSPerk;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSPerk_95_39_0_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSPerk_95_39_0_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSPerk, 95>::ConcreteObjectFormFactory_BGSPerk_95_39_0_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSPerk_95_39_0_dtor

// @f4 0x142b6d720
namespace ns_atexit_sPerkFactory {
// Destroys the global ConcreteFormFactory<BGSPerk, 95>: clears the factory slot of form type 95 (0x5f), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSPerk;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSPerk (form type 95).
extern ConcreteFormFactory<BGSPerk, 95> sPerkFactory;

// Destroys the global factory at shutdown.
void atexit_sPerkFactory()
{
    sPerkFactory.ConcreteFormFactory<BGSPerk, 95>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sPerkFactory
