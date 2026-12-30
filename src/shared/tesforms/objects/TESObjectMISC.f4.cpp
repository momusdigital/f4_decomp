// Functions of shared/tesforms/objects/TESObjectMISC in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "Setting.h"
#include "shared/FormFactoryBase.h"
#include "shared/BGSLocalizedString.h"
#include "types/BSFixedStringCS.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BGSMessageIcon.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSMessage.h"
#include "types/BGSFeaturedItemMessage.h"
#include "types/BGSKeywordForm.h"
#include "types/DestructibleObjectData.h"

// @f4 0x1403444d0  shared/tesforms/objects/TESObjectMISC.cpp:64
namespace ns_TESObjectMISC_dtor {
class BaseFormComponent {
public:
  virtual ~BaseFormComponent() {}
};
class TESBoundObject {
  char boundState[0x60];

public:
  virtual ~TESBoundObject();
};
class TESFullName : public BaseFormComponent {
  BGSLocalizedString fullName;
};
class TESTexture {
  BSFixedStringCS textureName;

public:
  virtual ~TESTexture();
};
class TESIcon : public TESTexture {};
class TESValueForm {
  unsigned value;

public:
  virtual ~TESValueForm();
};
class BGSPickupPutdownSounds;
extern void BGSPickupPutdownSounds_dtor(BGSPickupPutdownSounds *self);
class __declspec(novtable) BGSPickupPutdownSounds {
  BGSSoundDescriptorForm* pickupSound;
  BGSSoundDescriptorForm* putdownSound;

public:
  virtual ~BGSPickupPutdownSounds() { BGSPickupPutdownSounds_dtor(this); }
};
class TESWeightForm {
  float weight;

public:
  virtual ~TESWeightForm();
};
class TESObjectMISC : public TESBoundObject,
                      public TESFullName,
                      public BGSModelMaterialSwap,
                      public TESIcon,
                      public TESValueForm,
                      public TESWeightForm,
                      public BGSDestructibleObjectForm,
                      public BGSMessageIcon,
                      public BGSPickupPutdownSounds,
                      public BGSKeywordForm,
                      public BGSFeaturedItemMessage {
  void *pComponentDataA;
  unsigned char *pDisplayIndexA;

public:
  virtual ~TESObjectMISC();
  virtual void ClearData();
};

// src: PC_PDB_2019 0x1403444d0
TESObjectMISC::~TESObjectMISC() { TESObjectMISC::ClearData(); }
}   // namespace ns_TESObjectMISC_dtor

// @f4 0x140345720  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_TESObjectMISC_35_7_1_ctor {
// The constructor of ConcreteObjectFormFactory<TESObjectMISC, 35, 7, 1>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 35 (0x23); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESObjectMISC;  // src: RTTI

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

template ConcreteObjectFormFactory<TESObjectMISC, 35, 7, 1>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESObjectMISC_35_7_1_ctor

// @f4 0x1403458c0
namespace ns_ConcreteObjectFormFactory_TESObjectMISC_35_7_1_dtor {
// The destructor of ConcreteFormFactory<TESObjectMISC, 35>: clears the factory slot of form type 35 (0x23), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESObjectMISC;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESObjectMISC_35_7_1_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESObjectMISC_35_7_1_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESObjectMISC, 35>::ConcreteObjectFormFactory_TESObjectMISC_35_7_1_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESObjectMISC_35_7_1_dtor

// @f4 0x142b65580
namespace ns_atexit_sMiscItemFactory {
// Destroys the global ConcreteFormFactory<TESObjectMISC, 35>: clears the factory slot of form type 35 (0x23), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESObjectMISC;  // src: RTTI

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

// The global factory for TESObjectMISC (form type 35).
extern ConcreteFormFactory<TESObjectMISC, 35> sMiscItemFactory;

// Destroys the global factory at shutdown.
void atexit_sMiscItemFactory()
{
    sMiscItemFactory.ConcreteFormFactory<TESObjectMISC, 35>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sMiscItemFactory
