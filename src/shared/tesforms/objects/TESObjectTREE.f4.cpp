// Functions of shared/tesforms/objects/TESObjectTREE in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "shared/FormFactoryBase.h"

// @f4 0x140347ad0  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_TESObjectTREE_40_10_3_ctor {
// The constructor of ConcreteObjectFormFactory<TESObjectTREE, 40, 10, 3>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 40 (0x28); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESObjectTREE;  // src: RTTI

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

template ConcreteObjectFormFactory<TESObjectTREE, 40, 10, 3>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESObjectTREE_40_10_3_ctor

// @f4 0x140347bc0
namespace ns_ConcreteObjectFormFactory_TESObjectTREE_40_10_3_dtor {
// The destructor of ConcreteFormFactory<TESObjectTREE, 40>: clears the factory slot of form type 40 (0x28), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESObjectTREE;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESObjectTREE_40_10_3_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESObjectTREE_40_10_3_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESObjectTREE, 40>::ConcreteObjectFormFactory_TESObjectTREE_40_10_3_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESObjectTREE_40_10_3_dtor

// @f4 0x142b65620
namespace ns_atexit_sTreeFactory_TESObjectTREE {
// Destroys the global ConcreteFormFactory<TESObjectTREE, 40>: clears the factory slot of form type 40 (0x28), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESObjectTREE;  // src: RTTI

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

// The global factory for TESObjectTREE (form type 40).
extern ConcreteFormFactory<TESObjectTREE, 40> sTreeFactory_TESObjectTREE;

// Destroys the global factory at shutdown.
void atexit_sTreeFactory_TESObjectTREE()
{
    sTreeFactory_TESObjectTREE.ConcreteFormFactory<TESObjectTREE, 40>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sTreeFactory_TESObjectTREE
