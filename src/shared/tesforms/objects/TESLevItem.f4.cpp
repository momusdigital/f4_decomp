// Functions of shared/tesforms/objects/TESLevItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "Setting.h"
#include "shared/FormFactoryBase.h"
#include "MemoryManager.h"
#include "types/LEVELED_OBJECT.h"

// @f4 0x14031d500  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_TESLevItem_56_18_1_ctor {
// The constructor of ConcreteObjectFormFactory<TESLevItem, 56, 18, 1>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 56 (0x38); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESLevItem;  // src: RTTI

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

template ConcreteObjectFormFactory<TESLevItem, 56, 18, 1>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESLevItem_56_18_1_ctor

// @f4 0x14031d6f0
namespace ns_ConcreteObjectFormFactory_TESLevItem_56_18_1_dtor {
// The destructor of ConcreteFormFactory<TESLevItem, 56>: clears the factory slot of form type 56 (0x38), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESLevItem;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESLevItem_56_18_1_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESLevItem_56_18_1_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESLevItem, 56>::ConcreteObjectFormFactory_TESLevItem_56_18_1_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESLevItem_56_18_1_dtor

// @f4 0x14031d980  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESLevItem_56_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class TESForm;
class TESBoundObject;
class TESLeveledList;
extern void TESBoundObject_ctor(TESBoundObject*);
extern void TESLeveledList_ctor(TESLeveledList*);
extern void TESForm_InitializeData(TESForm*);

class TESFileArray;
class __declspec(novtable) TESForm {
public:
    virtual ~TESForm();
    TESFileArray* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};
class __declspec(novtable) TESBoundObject : public TESForm {
public:
    TESBoundObject() { TESBoundObject_ctor(this); }
    short boundData[2][3];
    __declspec(align(8)) unsigned char objectTemplate[32];
    unsigned char previewTransform[16];
    unsigned char soundTagComponent[8];
};

class TESGlobal;
class __declspec(novtable) TESLeveledList {
public:
    TESLeveledList() { TESLeveledList_ctor(this); }
    virtual bool GetMultCalc();
    TESGlobal* chanceGlobal;
    void* keywordChances;
    LEVELED_OBJECT* leveledLists;
    void* scriptAddedLists;
    signed char scriptListCount, baseListCount, chanceNone, llFlags, maxUseAllCount;
};

class TESLevItem : public TESBoundObject, public TESLeveledList {
public:
    virtual ~TESLevItem();
    virtual bool GetMultCalc();
    TESLevItem() {
        formType = 56;
        TESForm_InitializeData(this);
    }
};
class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};
template<class Form, int ID> class ConcreteFormFactory : public IFormFactory {
public:
    virtual TESForm* Create();
    const char* pName;
};
template<>
// src: PC_PDB_2019 0x14031d980
TESForm* ConcreteFormFactory<TESLevItem, 56>::Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(TESLevItem), 0, false);
    return new (storage) TESLevItem;
}
}   // namespace ns_ConcreteFormFactory_TESLevItem_56_Create

// @f4 0x142b64220
namespace ns_atexit_sLeveledItemFactory {
// Destroys the global ConcreteFormFactory<TESLevItem, 56>: clears the factory slot of form type 56 (0x38), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESLevItem;  // src: RTTI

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

// The global factory for TESLevItem (form type 56).
extern ConcreteFormFactory<TESLevItem, 56> sLeveledItemFactory;

// Destroys the global factory at shutdown.
void atexit_sLeveledItemFactory()
{
    sLeveledItemFactory.ConcreteFormFactory<TESLevItem, 56>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sLeveledItemFactory
