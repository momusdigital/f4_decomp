// Functions of shared/tesforms/character/BGSMovementType in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "shared/FormFactoryBase.h"
#include "TESForm.h"

// @f4 0x14056c830  shared/tesforms/character/BGSMovementType.cpp:54
// src: PC_PDB_2019 0x14056c830
// BGSMovementType::~BGSMovementType (Shared/TESForms/Character/BGSMovementType.cpp): takes the type out of the
// name -> movement type map before the form data is cleared.

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int seed);
}


class BGSMovementType;

// src: PC_PDB_2019 (BSTScatterTableEntry<BSFixedString, BGSMovementType*>)
struct MovementTypeMapEntry
{
    BSFixedString key;
    BGSMovementType* value;
    MovementTypeMapEntry* next;
};

// src: PC_PDB_2019 (BSTScatterTableKernel<BSFixedString, BGSMovementType*, ...>, reduced)
struct MovementTypeMap
{
    struct AlwaysMatchFunctor
    {
    };

    // src: PC_PDB_2019 (BSTScatterTableKernel::ConditionalRemoveAt<AlwaysMatchFunctor>)
    bool BSTScatterTableKernel_ConditionalRemoveAt_BGSMovementType_(MovementTypeMapEntry* entries, unsigned int hash, const BSFixedString& key,
                                           AlwaysMatchFunctor& functor);

    bool erase(const BSFixedString& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, (unsigned __int64)key.data, 0);
        AlwaysMatchFunctor functor;
        return BSTScatterTableKernel_ConditionalRemoveAt_BGSMovementType_(entries, hash, key, functor);
    }

    char unk00[0x20];
    MovementTypeMapEntry* entries;
};

extern MovementTypeMap BGSMovementType_MovementTypeMap_at_8;

namespace Movement
{
    // src: PC_PDB_2019 (Movement::TypeData, reduced)
    struct TypeData
    {
        BSFixedString typeName;
    };
}

class BGSMovementType : public TESForm
{
public:
    virtual ~BGSMovementType();

    Movement::TypeData MovementTypeData;
};

BGSMovementType::~BGSMovementType()
{
    BGSMovementType_MovementTypeMap_at_8.erase(MovementTypeData.typeName);
    TESForm::ClearData();
}

// @f4 0x14056d5e0  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSMovementType_131_91_5_ctor {
// The constructor of ConcreteObjectFormFactory<BGSMovementType, 131, 91, 5>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 131 (0x83); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSMovementType;  // src: RTTI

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

template ConcreteObjectFormFactory<BGSMovementType, 131, 91, 5>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSMovementType_131_91_5_ctor

// @f4 0x14056d7f0
namespace ns_ConcreteObjectFormFactory_BGSMovementType_131_91_5_dtor {
// The destructor of ConcreteFormFactory<BGSMovementType, 131>: clears the factory slot of form type 131 (0x83), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSMovementType;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSMovementType_131_91_5_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSMovementType_131_91_5_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSMovementType, 131>::ConcreteObjectFormFactory_BGSMovementType_131_91_5_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSMovementType_131_91_5_dtor

// @f4 0x142b6d480
namespace ns_atexit_sMovementTypeFactory {
// Destroys the global ConcreteFormFactory<BGSMovementType, 131>: clears the factory slot of form type 131 (0x83), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSMovementType;  // src: RTTI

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

// The global factory for BGSMovementType (form type 131).
extern ConcreteFormFactory<BGSMovementType, 131> sMovementTypeFactory;

// Destroys the global factory at shutdown.
void atexit_sMovementTypeFactory()
{
    sMovementTypeFactory.ConcreteFormFactory<BGSMovementType, 131>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sMovementTypeFactory
