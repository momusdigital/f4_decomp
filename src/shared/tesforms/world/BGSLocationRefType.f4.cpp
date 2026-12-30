// Functions of shared/tesforms/world/BGSLocationRefType in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "shared/FormFactoryBase.h"
#include "TESForm.h"

// @f4 0x14038d3c0  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSLocationRefType_5_72_7_ctor {
// The constructor of ConcreteObjectFormFactory<BGSLocationRefType, 5, 72, 7>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 5 (0x5); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSLocationRefType;  // src: RTTI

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

template ConcreteObjectFormFactory<BGSLocationRefType, 5, 72, 7>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSLocationRefType_5_72_7_ctor

// @f4 0x14038d430
namespace ns_ConcreteObjectFormFactory_BGSLocationRefType_5_72_7_dtor {
// The destructor of ConcreteFormFactory<BGSLocationRefType, 5>: clears the factory slot of form type 5 (0x5), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSLocationRefType;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSLocationRefType_5_72_7_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSLocationRefType_5_72_7_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSLocationRefType, 5>::ConcreteObjectFormFactory_BGSLocationRefType_5_72_7_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSLocationRefType_5_72_7_dtor

// @f4 0x14038d680  shared/tesforms/character/BGSKeyword.h:165
// Sets the keyword's editor ID from a text: always succeeds.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 BSFixedString.h; constructor and destructor bound by the f4decomp symbol map
class BSFixedString
{
public:
    BSFixedString(const char* string);
    ~BSFixedString();

    BSFixedString& BSFixedString_operator_assign_2(const BSFixedString& other);   // assigns another fixed string

    void* data;
};


// src: RTTI (BGSKeyword); formEditorID after CommonLibF4 TESForms.h
class BGSKeyword : public TESForm
{
public:
    bool SetFormEditorID(const char* editorID);   // SetFormEditorID

    BSFixedString formEditorID;   // 020
};

bool BGSKeyword::SetFormEditorID(const char* editorID)
{
    formEditorID.BSFixedString_operator_assign_2(BSFixedString(editorID));
    return true;
}
