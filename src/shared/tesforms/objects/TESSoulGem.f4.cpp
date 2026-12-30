// Functions of shared/tesforms/objects/TESSoulGem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "shared/FormFactoryBase.h"

// @f4 0x14035bbc0  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_TESSoulGem_54_97_9_ctor {
// The constructor of ConcreteObjectFormFactory<TESSoulGem, 54, 97, 9>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 54 (0x36); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESSoulGem;  // src: RTTI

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

template ConcreteObjectFormFactory<TESSoulGem, 54, 97, 9>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESSoulGem_54_97_9_ctor

// @f4 0x14035bc30
namespace ns_ConcreteObjectFormFactory_TESSoulGem_54_97_9_dtor {
// The destructor of ConcreteFormFactory<TESSoulGem, 54>: clears the factory slot of form type 54 (0x36), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESSoulGem;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESSoulGem_54_97_9_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESSoulGem_54_97_9_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESSoulGem, 54>::ConcreteObjectFormFactory_TESSoulGem_54_97_9_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESSoulGem_54_97_9_dtor

// @f4 0x142b67dd0
namespace ns_atexit_sSoulGemFactory {
// Destroys the global ConcreteFormFactory<TESSoulGem, 54>: clears the factory slot of form type 54 (0x36), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESSoulGem;  // src: RTTI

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

// The global factory for TESSoulGem (form type 54).
extern ConcreteFormFactory<TESSoulGem, 54> sSoulGemFactory;

// Destroys the global factory at shutdown.
void atexit_sSoulGemFactory()
{
    sSoulGemFactory.ConcreteFormFactory<TESSoulGem, 54>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sSoulGemFactory
