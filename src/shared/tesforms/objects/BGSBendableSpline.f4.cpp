// Functions of shared/tesforms/objects/BGSBendableSpline in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "shared/FormFactoryBase.h"

// @f4 0x1402e7210  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSBendableSpline_53_105_4_ctor {
// The constructor of ConcreteObjectFormFactory<BGSBendableSpline, 53, 105, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 53 (0x35); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSBendableSpline;  // src: RTTI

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

template ConcreteObjectFormFactory<BGSBendableSpline, 53, 105, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSBendableSpline_53_105_4_ctor

// @f4 0x1402e7280
namespace ns_ConcreteObjectFormFactory_BGSBendableSpline_53_105_4_dtor {
// The destructor of ConcreteFormFactory<BGSBendableSpline, 53>: clears the factory slot of form type 53 (0x35), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSBendableSpline;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSBendableSpline_53_105_4_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSBendableSpline_53_105_4_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSBendableSpline, 53>::ConcreteObjectFormFactory_BGSBendableSpline_53_105_4_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSBendableSpline_53_105_4_dtor

// @f4 0x1429c0f80  shared/tesforms/objects/BGSBendableSpline.cpp:19
namespace ns_init_fDefaultSplineColorB {
// src: PC_PDB_2019 0x1429c0f80: fDefaultSplineColorB. One definition, two functions: its dynamic initializer 0x1429c0f80 and its atexit
// destructor 0x142b62830.
SettingT<INISettingCollection> fDefaultSplineColorB("fDefaultSplineColorB:General", 0.1f);
}   // namespace ns_init_fDefaultSplineColorB

// @f4 0x1429c0ff0  shared/tesforms/objects/BGSBendableSpline.cpp:18
// src: PC_PDB_2019 0x1429c0ff0: fDefaultSplineColorG. One definition, two functions: its dynamic initializer 0x1429c0ff0 and its atexit
// destructor 0x142b62870.
SettingT<INISettingCollection> fDefaultSplineColorG("fDefaultSplineColorG:General", 0.1f);

// @f4 0x1429c1060  shared/tesforms/objects/BGSBendableSpline.cpp:17
namespace ns_init_fDefaultSplineColorR {
// src: PC_PDB_2019 0x1429c1060: fDefaultSplineColorR. One definition, two functions: its dynamic initializer 0x1429c1060 and its atexit
// destructor 0x142b628b0.
SettingT<INISettingCollection> fDefaultSplineColorR("fDefaultSplineColorR:General", 0.1f);
}   // namespace ns_init_fDefaultSplineColorR

// @f4 0x1429c10d0  shared/tesforms/objects/BGSBendableSpline.cpp:21
// src: PC_PDB_2019 0x1429c10d0: fDefaultSplineFlexibility. One definition, two functions: its dynamic initializer 0x1429c10d0 and its atexit
// destructor 0x142b628f0.
SettingT<INISettingCollection> fDefaultSplineFlexibility("fDefaultSplineFlexibility:General", 0.0f);

// @f4 0x1429c1140  shared/tesforms/objects/BGSBendableSpline.cpp:20
namespace ns_init_fDefaultSplineWindSensibility {
// src: PC_PDB_2019 0x1429c1140: fDefaultSplineWindSensibility. One definition, two functions: its dynamic initializer 0x1429c1140 and its atexit
// destructor 0x142b62930.
SettingT<INISettingCollection> fDefaultSplineWindSensibility("fDefaultSplineWindSensibility:General", 0.0f);
}   // namespace ns_init_fDefaultSplineWindSensibility

// @f4 0x142b62830
// src: PC_PDB_2019 0x1429c0f80: fDefaultSplineColorB. One definition, two functions: its dynamic initializer 0x1429c0f80 and its atexit
// destructor 0x142b62830.
SettingT<INISettingCollection> fDefaultSplineColorB("fDefaultSplineColorB:General", 0.1f);

// @f4 0x142b62870
namespace ns_atexit_fDefaultSplineColorG {
// src: PC_PDB_2019 0x1429c0ff0: fDefaultSplineColorG. One definition, two functions: its dynamic initializer 0x1429c0ff0 and its atexit
// destructor 0x142b62870.
SettingT<INISettingCollection> fDefaultSplineColorG("fDefaultSplineColorG:General", 0.1f);
}   // namespace ns_atexit_fDefaultSplineColorG

// @f4 0x142b628b0
// src: PC_PDB_2019 0x1429c1060: fDefaultSplineColorR. One definition, two functions: its dynamic initializer 0x1429c1060 and its atexit
// destructor 0x142b628b0.
SettingT<INISettingCollection> fDefaultSplineColorR("fDefaultSplineColorR:General", 0.1f);

// @f4 0x142b628f0
namespace ns_atexit_fDefaultSplineFlexibility {
// src: PC_PDB_2019 0x1429c10d0: fDefaultSplineFlexibility. One definition, two functions: its dynamic initializer 0x1429c10d0 and its atexit
// destructor 0x142b628f0.
SettingT<INISettingCollection> fDefaultSplineFlexibility("fDefaultSplineFlexibility:General", 0.0f);
}   // namespace ns_atexit_fDefaultSplineFlexibility

// @f4 0x142b62930
// src: PC_PDB_2019 0x1429c1140: fDefaultSplineWindSensibility. One definition, two functions: its dynamic initializer 0x1429c1140 and its atexit
// destructor 0x142b62930.
SettingT<INISettingCollection> fDefaultSplineWindSensibility("fDefaultSplineWindSensibility:General", 0.0f);

// @f4 0x142b62970
namespace ns_atexit_sBendableSplineFactory {
// Destroys the global ConcreteFormFactory<BGSBendableSpline, 53>: clears the factory slot of form type 53 (0x35), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSBendableSpline;  // src: RTTI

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

// The global factory for BGSBendableSpline (form type 53).
extern ConcreteFormFactory<BGSBendableSpline, 53> sBendableSplineFactory;

// Destroys the global factory at shutdown.
void atexit_sBendableSplineFactory()
{
    sBendableSplineFactory.ConcreteFormFactory<BGSBendableSpline, 53>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sBendableSplineFactory
