// Functions of shared/tesforms/gameplay/BGSReverbParameters in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "Setting.h"
#include "shared/FormFactoryBase.h"

// @f4 0x1404bccc0  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSReverbParameters_138_102_8_ctor {
// The constructor of ConcreteObjectFormFactory<BGSReverbParameters, 138, 102, 8>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 138 (0x8a); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSReverbParameters;  // src: RTTI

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

template ConcreteObjectFormFactory<BGSReverbParameters, 138, 102, 8>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSReverbParameters_138_102_8_ctor

// @f4 0x1404bcd40
namespace ns_ConcreteObjectFormFactory_BGSReverbParameters_138_102_8_dtor {
// The destructor of ConcreteFormFactory<BGSReverbParameters, 138>: clears the factory slot of form type 138 (0x8a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSReverbParameters;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSReverbParameters_138_102_8_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSReverbParameters_138_102_8_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSReverbParameters, 138>::ConcreteObjectFormFactory_BGSReverbParameters_138_102_8_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSReverbParameters_138_102_8_dtor

// @f4 0x142b6bec0
namespace ns_atexit_sReverbFactory {
// Destroys the global ConcreteFormFactory<BGSReverbParameters, 138>: clears the factory slot of form type 138 (0x8a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSReverbParameters;  // src: RTTI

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

// The global factory for BGSReverbParameters (form type 138).
extern ConcreteFormFactory<BGSReverbParameters, 138> sReverbFactory;

// Destroys the global factory at shutdown.
void atexit_sReverbFactory()
{
    sReverbFactory.ConcreteFormFactory<BGSReverbParameters, 138>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sReverbFactory
