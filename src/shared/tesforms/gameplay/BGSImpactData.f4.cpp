// Functions of shared/tesforms/gameplay/BGSImpactData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <new>
#include "shared/FormFactoryBase.h"

// @f4 0x1404ac380  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSImpactData_103_44_6_ctor {
// The constructor of ConcreteObjectFormFactory<BGSImpactData, 103, 44, 6>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 103 (0x67); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSImpactData;  // src: RTTI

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

template ConcreteObjectFormFactory<BGSImpactData, 103, 44, 6>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSImpactData_103_44_6_ctor

// @f4 0x1404ac3f0
namespace ns_ConcreteObjectFormFactory_BGSImpactData_103_44_6_dtor {
// The destructor of ConcreteFormFactory<BGSImpactData, 103>: clears the factory slot of form type 103 (0x67), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSImpactData;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSImpactData_103_44_6_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSImpactData_103_44_6_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSImpactData, 103>::ConcreteObjectFormFactory_BGSImpactData_103_44_6_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSImpactData_103_44_6_dtor

// @f4 0x1429cfd00  shared/tesforms/gameplay/BGSImpactData.cpp:32
namespace ns_init_fDefaultFootstepParticleMaxDist {
// src: PC_PDB_2019 0x1429cfd00: fDefaultFootstepParticleMaxDist. One definition, two functions: its dynamic initializer 0x1429cfd00 and its atexit
// destructor 0x142b6ba30.
SettingT<GameSettingCollection> fDefaultFootstepParticleMaxDist("fDefaultFootstepParticleMaxDist", 800.0f);
}   // namespace ns_init_fDefaultFootstepParticleMaxDist

// @f4 0x142b6ba30
// src: PC_PDB_2019 0x1429cfd00: fDefaultFootstepParticleMaxDist. One definition, two functions: its dynamic initializer 0x1429cfd00 and its atexit
// destructor 0x142b6ba30.
SettingT<GameSettingCollection> fDefaultFootstepParticleMaxDist("fDefaultFootstepParticleMaxDist", 800.0f);

// @f4 0x142b6ba70
namespace ns_atexit_sImpactDataFactory {
// Destroys the global ConcreteFormFactory<BGSImpactData, 103>: clears the factory slot of form type 103 (0x67), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSImpactData;  // src: RTTI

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

// The global factory for BGSImpactData (form type 103).
extern ConcreteFormFactory<BGSImpactData, 103> sImpactDataFactory;

// Destroys the global factory at shutdown.
void atexit_sImpactDataFactory()
{
    sImpactDataFactory.ConcreteFormFactory<BGSImpactData, 103>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sImpactDataFactory
