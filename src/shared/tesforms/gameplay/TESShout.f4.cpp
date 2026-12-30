// Functions of shared/tesforms/gameplay/TESShout in the original source (src: PDB 1.10.155).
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
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSForcedLocRefType.h"

// @f4 0x140558460  shared/tesforms/gameplay/TESShout.cpp:63
namespace ns_TESShout_ctor {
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
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class DestructibleObjectData;
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSLocationRefType;
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSTerminal;
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    BGSTerminal* terminal;
};

// A form's menu display object.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSMenuDisplayObject : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSMenuDisplayObject();
    virtual ~BGSMenuDisplayObject();
    uint8_t pad08[0x8];
};
// A form's equip slot.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSEquipType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSEquipType();
    virtual ~BGSEquipType();
    uint8_t pad08[0x8];
};
// A form's description.  src: PC_PDB_2019 (class name); size src: PC_PDB_2019 (field offsets of ActorValueInfo)
class TESDescription : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESDescription();
    virtual ~TESDescription();
    uint8_t pad08[0x10];
};

class TESWordOfPower;
class SpellItem;
// A shout.  src: PC_PDB_2019 (class name); bases src: the game's vtables
class TESShout : public TESForm, public TESFullName, public BGSMenuDisplayObject, public BGSEquipType,
                 public TESDescription {
public:
    // src: PC_PDB_2019 (bound name)
    TESShout();
    virtual ~TESShout();

    // One level of the shout.  src: PC_PDB_2019 (struct name); layout src: modding community (CommonLibF4)
    struct Variation {
        Variation() : word(0), spell(0), recoveryTime(0.0f) {}
        TESWordOfPower* word;
        SpellItem* spell;
        float recoveryTime;
    };

    Variation pVariationsA[3];   // +68  src: PC_PDB_2019 (layout)
};

// Builds an empty shout.
// src: PC_PDB_2019 0x140558460
TESShout::TESShout()
{
    formType = 0x7b;
}
}   // namespace ns_TESShout_ctor

// @f4 0x140559460  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_TESShout_123_79_9_ctor {
// The constructor of ConcreteObjectFormFactory<TESShout, 123, 79, 9>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 123 (0x7b); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESShout;  // src: RTTI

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

template ConcreteObjectFormFactory<TESShout, 123, 79, 9>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESShout_123_79_9_ctor

// @f4 0x1405594b0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESShout_123_dtor {
// The destructor of ConcreteFormFactory<TESShout, 123>: clears the factory slot of form type 123 (0x7b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESShout;  // src: RTTI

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

template ConcreteFormFactory<TESShout, 123>::~ConcreteFormFactory();
}   // namespace ns_ConcreteFormFactory_TESShout_123_dtor

// @f4 0x1405594e0
namespace ns_ConcreteObjectFormFactory_TESShout_123_79_9_dtor {
// The destructor of ConcreteFormFactory<TESShout, 123>: clears the factory slot of form type 123 (0x7b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESShout;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESShout_123_79_9_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESShout_123_79_9_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESShout, 123>::ConcreteObjectFormFactory_TESShout_123_79_9_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESShout_123_79_9_dtor

// @f4 0x1429d2470  shared/tesforms/gameplay/TESShout.cpp:43
namespace ns_init_fShoutRumbleBigMotorDurationV1 {
// src: PC_PDB_2019 0x1429d2470: fShoutRumbleBigMotorDurationV1. One definition, two functions: its dynamic initializer 0x1429d2470 and its atexit
// destructor 0x142b6cc60.
SettingT<GameSettingCollection> fShoutRumbleBigMotorDurationV1("fShoutRumbleBigMotorDurationV1", 0.0f);
}   // namespace ns_init_fShoutRumbleBigMotorDurationV1

// @f4 0x1429d24e0  shared/tesforms/gameplay/TESShout.cpp:45
namespace ns_init_fShoutRumbleBigMotorDurationV2 {
// src: PC_PDB_2019 0x1429d24e0: fShoutRumbleBigMotorDurationV2. One definition, two functions: its dynamic initializer 0x1429d24e0 and its atexit
// destructor 0x142b6cca0.
SettingT<GameSettingCollection> fShoutRumbleBigMotorDurationV2("fShoutRumbleBigMotorDurationV2", 0.0f);
}   // namespace ns_init_fShoutRumbleBigMotorDurationV2

// @f4 0x1429d2550  shared/tesforms/gameplay/TESShout.cpp:47
namespace ns_init_fShoutRumbleBigMotorDurationV3 {
// src: PC_PDB_2019 0x1429d2550: fShoutRumbleBigMotorDurationV3. One definition, two functions: its dynamic initializer 0x1429d2550 and its atexit
// destructor 0x142b6cce0.
SettingT<GameSettingCollection> fShoutRumbleBigMotorDurationV3("fShoutRumbleBigMotorDurationV3", 0.0f);
}   // namespace ns_init_fShoutRumbleBigMotorDurationV3

// @f4 0x1429d25c0  shared/tesforms/gameplay/TESShout.cpp:42
namespace ns_init_fShoutRumbleBigMotorFrequencyV1 {
// src: PC_PDB_2019 0x1429d25c0: fShoutRumbleBigMotorFrequencyV1. One definition, two functions: its dynamic initializer 0x1429d25c0 and its atexit
// destructor 0x142b6cd20.
SettingT<GameSettingCollection> fShoutRumbleBigMotorFrequencyV1("fShoutRumbleBigMotorFrequencyV1", 0.0f);
}   // namespace ns_init_fShoutRumbleBigMotorFrequencyV1

// @f4 0x1429d2630  shared/tesforms/gameplay/TESShout.cpp:44
namespace ns_init_fShoutRumbleBigMotorFrequencyV2 {
// src: PC_PDB_2019 0x1429d2630: fShoutRumbleBigMotorFrequencyV2. One definition, two functions: its dynamic initializer 0x1429d2630 and its atexit
// destructor 0x142b6cd60.
SettingT<GameSettingCollection> fShoutRumbleBigMotorFrequencyV2("fShoutRumbleBigMotorFrequencyV2", 0.0f);
}   // namespace ns_init_fShoutRumbleBigMotorFrequencyV2

// @f4 0x1429d26a0  shared/tesforms/gameplay/TESShout.cpp:46
namespace ns_init_fShoutRumbleBigMotorFrequencyV3 {
// src: PC_PDB_2019 0x1429d26a0: fShoutRumbleBigMotorFrequencyV3. One definition, two functions: its dynamic initializer 0x1429d26a0 and its atexit
// destructor 0x142b6cda0.
SettingT<GameSettingCollection> fShoutRumbleBigMotorFrequencyV3("fShoutRumbleBigMotorFrequencyV3", 0.0f);
}   // namespace ns_init_fShoutRumbleBigMotorFrequencyV3

// @f4 0x1429d2710  shared/tesforms/gameplay/TESShout.cpp:49
namespace ns_init_fShoutRumbleSmallMotorDurationV1 {
// src: PC_PDB_2019 0x1429d2710: fShoutRumbleSmallMotorDurationV1. One definition, two functions: its dynamic initializer 0x1429d2710 and its atexit
// destructor 0x142b6cde0.
SettingT<GameSettingCollection> fShoutRumbleSmallMotorDurationV1("fShoutRumbleSmallMotorDurationV1", 0.0f);
}   // namespace ns_init_fShoutRumbleSmallMotorDurationV1

// @f4 0x1429d2780  shared/tesforms/gameplay/TESShout.cpp:51
// src: PC_PDB_2019 0x1429d2780: fShoutRumbleSmallMotorDurationV2. One definition, two functions: its dynamic initializer 0x1429d2780 and its atexit
// destructor 0x142b6ce20.
SettingT<GameSettingCollection> fShoutRumbleSmallMotorDurationV2("fShoutRumbleSmallMotorDurationV2", 0.0f);

// @f4 0x1429d27f0  shared/tesforms/gameplay/TESShout.cpp:53
namespace ns_init_fShoutRumbleSmallMotorDurationV3 {
// src: PC_PDB_2019 0x1429d27f0: fShoutRumbleSmallMotorDurationV3. One definition, two functions: its dynamic initializer 0x1429d27f0 and its atexit
// destructor 0x142b6ce60.
SettingT<GameSettingCollection> fShoutRumbleSmallMotorDurationV3("fShoutRumbleSmallMotorDurationV3", 0.0f);
}   // namespace ns_init_fShoutRumbleSmallMotorDurationV3

// @f4 0x1429d2860  shared/tesforms/gameplay/TESShout.cpp:48
namespace ns_init_fShoutRumbleSmallMotorFrequencyV1 {
// src: PC_PDB_2019 0x1429d2860: fShoutRumbleSmallMotorFrequencyV1. One definition, two functions: its dynamic initializer 0x1429d2860 and its atexit
// destructor 0x142b6cea0.
SettingT<GameSettingCollection> fShoutRumbleSmallMotorFrequencyV1("fShoutRumbleSmallMotorFrequencyV1", 0.0f);
}   // namespace ns_init_fShoutRumbleSmallMotorFrequencyV1

// @f4 0x1429d28d0  shared/tesforms/gameplay/TESShout.cpp:50
namespace ns_init_fShoutRumbleSmallMotorFrequencyV2 {
// src: PC_PDB_2019 0x1429d28d0: fShoutRumbleSmallMotorFrequencyV2. One definition, two functions: its dynamic initializer 0x1429d28d0 and its atexit
// destructor 0x142b6cee0.
SettingT<GameSettingCollection> fShoutRumbleSmallMotorFrequencyV2("fShoutRumbleSmallMotorFrequencyV2", 0.0f);
}   // namespace ns_init_fShoutRumbleSmallMotorFrequencyV2

// @f4 0x1429d2940  shared/tesforms/gameplay/TESShout.cpp:52
namespace ns_init_fShoutRumbleSmallMotorFrequencyV3 {
// src: PC_PDB_2019 0x1429d2940: fShoutRumbleSmallMotorFrequencyV3. One definition, two functions: its dynamic initializer 0x1429d2940 and its atexit
// destructor 0x142b6cf20.
SettingT<GameSettingCollection> fShoutRumbleSmallMotorFrequencyV3("fShoutRumbleSmallMotorFrequencyV3", 0.0f);
}   // namespace ns_init_fShoutRumbleSmallMotorFrequencyV3

// @f4 0x142b6cc60
namespace ns_atexit_fShoutRumbleBigMotorDurationV1 {
// src: PC_PDB_2019 0x1429d2470: fShoutRumbleBigMotorDurationV1. One definition, two functions: its dynamic initializer 0x1429d2470 and its atexit
// destructor 0x142b6cc60.
SettingT<GameSettingCollection> fShoutRumbleBigMotorDurationV1("fShoutRumbleBigMotorDurationV1", 0.0f);
}   // namespace ns_atexit_fShoutRumbleBigMotorDurationV1

// @f4 0x142b6cca0
namespace ns_atexit_fShoutRumbleBigMotorDurationV2 {
// src: PC_PDB_2019 0x1429d24e0: fShoutRumbleBigMotorDurationV2. One definition, two functions: its dynamic initializer 0x1429d24e0 and its atexit
// destructor 0x142b6cca0.
SettingT<GameSettingCollection> fShoutRumbleBigMotorDurationV2("fShoutRumbleBigMotorDurationV2", 0.0f);
}   // namespace ns_atexit_fShoutRumbleBigMotorDurationV2

// @f4 0x142b6cce0
namespace ns_atexit_fShoutRumbleBigMotorDurationV3 {
// src: PC_PDB_2019 0x1429d2550: fShoutRumbleBigMotorDurationV3. One definition, two functions: its dynamic initializer 0x1429d2550 and its atexit
// destructor 0x142b6cce0.
SettingT<GameSettingCollection> fShoutRumbleBigMotorDurationV3("fShoutRumbleBigMotorDurationV3", 0.0f);
}   // namespace ns_atexit_fShoutRumbleBigMotorDurationV3

// @f4 0x142b6cd20
// src: PC_PDB_2019 0x1429d25c0: fShoutRumbleBigMotorFrequencyV1. One definition, two functions: its dynamic initializer 0x1429d25c0 and its atexit
// destructor 0x142b6cd20.
SettingT<GameSettingCollection> fShoutRumbleBigMotorFrequencyV1("fShoutRumbleBigMotorFrequencyV1", 0.0f);

// @f4 0x142b6cd60
namespace ns_atexit_fShoutRumbleBigMotorFrequencyV2 {
// src: PC_PDB_2019 0x1429d2630: fShoutRumbleBigMotorFrequencyV2. One definition, two functions: its dynamic initializer 0x1429d2630 and its atexit
// destructor 0x142b6cd60.
SettingT<GameSettingCollection> fShoutRumbleBigMotorFrequencyV2("fShoutRumbleBigMotorFrequencyV2", 0.0f);
}   // namespace ns_atexit_fShoutRumbleBigMotorFrequencyV2

// @f4 0x142b6cda0
namespace ns_atexit_fShoutRumbleBigMotorFrequencyV3 {
// src: PC_PDB_2019 0x1429d26a0: fShoutRumbleBigMotorFrequencyV3. One definition, two functions: its dynamic initializer 0x1429d26a0 and its atexit
// destructor 0x142b6cda0.
SettingT<GameSettingCollection> fShoutRumbleBigMotorFrequencyV3("fShoutRumbleBigMotorFrequencyV3", 0.0f);
}   // namespace ns_atexit_fShoutRumbleBigMotorFrequencyV3

// @f4 0x142b6cde0
namespace ns_atexit_fShoutRumbleSmallMotorDurationV1 {
// src: PC_PDB_2019 0x1429d2710: fShoutRumbleSmallMotorDurationV1. One definition, two functions: its dynamic initializer 0x1429d2710 and its atexit
// destructor 0x142b6cde0.
SettingT<GameSettingCollection> fShoutRumbleSmallMotorDurationV1("fShoutRumbleSmallMotorDurationV1", 0.0f);
}   // namespace ns_atexit_fShoutRumbleSmallMotorDurationV1

// @f4 0x142b6ce20
namespace ns_atexit_fShoutRumbleSmallMotorDurationV2 {
// src: PC_PDB_2019 0x1429d2780: fShoutRumbleSmallMotorDurationV2. One definition, two functions: its dynamic initializer 0x1429d2780 and its atexit
// destructor 0x142b6ce20.
SettingT<GameSettingCollection> fShoutRumbleSmallMotorDurationV2("fShoutRumbleSmallMotorDurationV2", 0.0f);
}   // namespace ns_atexit_fShoutRumbleSmallMotorDurationV2

// @f4 0x142b6ce60
namespace ns_atexit_fShoutRumbleSmallMotorDurationV3 {
// src: PC_PDB_2019 0x1429d27f0: fShoutRumbleSmallMotorDurationV3. One definition, two functions: its dynamic initializer 0x1429d27f0 and its atexit
// destructor 0x142b6ce60.
SettingT<GameSettingCollection> fShoutRumbleSmallMotorDurationV3("fShoutRumbleSmallMotorDurationV3", 0.0f);
}   // namespace ns_atexit_fShoutRumbleSmallMotorDurationV3

// @f4 0x142b6cea0
namespace ns_atexit_fShoutRumbleSmallMotorFrequencyV1 {
// src: PC_PDB_2019 0x1429d2860: fShoutRumbleSmallMotorFrequencyV1. One definition, two functions: its dynamic initializer 0x1429d2860 and its atexit
// destructor 0x142b6cea0.
SettingT<GameSettingCollection> fShoutRumbleSmallMotorFrequencyV1("fShoutRumbleSmallMotorFrequencyV1", 0.0f);
}   // namespace ns_atexit_fShoutRumbleSmallMotorFrequencyV1

// @f4 0x142b6cee0
namespace ns_atexit_fShoutRumbleSmallMotorFrequencyV2 {
// src: PC_PDB_2019 0x1429d28d0: fShoutRumbleSmallMotorFrequencyV2. One definition, two functions: its dynamic initializer 0x1429d28d0 and its atexit
// destructor 0x142b6cee0.
SettingT<GameSettingCollection> fShoutRumbleSmallMotorFrequencyV2("fShoutRumbleSmallMotorFrequencyV2", 0.0f);
}   // namespace ns_atexit_fShoutRumbleSmallMotorFrequencyV2

// @f4 0x142b6cf20
// src: PC_PDB_2019 0x1429d2940: fShoutRumbleSmallMotorFrequencyV3. One definition, two functions: its dynamic initializer 0x1429d2940 and its atexit
// destructor 0x142b6cf20.
SettingT<GameSettingCollection> fShoutRumbleSmallMotorFrequencyV3("fShoutRumbleSmallMotorFrequencyV3", 0.0f);

// @f4 0x142b6cf60
namespace ns_atexit_sShoutFactory {
// Destroys the global ConcreteFormFactory<TESShout, 123>: clears the factory slot of form type 123 (0x7b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESShout;  // src: RTTI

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

// The global factory for TESShout (form type 123).
extern ConcreteFormFactory<TESShout, 123> sShoutFactory;

// Destroys the global factory at shutdown.
void atexit_sShoutFactory()
{
    sShoutFactory.ConcreteFormFactory<TESShout, 123>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sShoutFactory
