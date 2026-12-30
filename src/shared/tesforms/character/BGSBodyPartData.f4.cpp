// Functions of shared/tesforms/character/BGSBodyPartData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "shared/FormFactoryBase.h"

// @f4 0x14055f080  shared/tesforms/character/BGSBodyPartData.cpp:60
namespace ns_BGSBodyPartData_dtor {
void BGSBodyPartData_ClearParts();
void BSFixedString_dtor(void*);
void TESModel_dtor(void*);
void TESForm_dtor(void*);
extern char BGSBodyPartData_vftable_TESForm[];
extern char BGSBodyPartData_vftable_TESModel[];
extern char BGSBodyPartData_vftable_BGSPreloadable[];
extern char BaseFormComponent_vftable[];

class BSFixedString
{
public:
    void* pData;
    ~BSFixedString() { BSFixedString_dtor(this); }
};

class HitReactionData
{
public:
    BSFixedString s0;
    BSFixedString s1;
    BSFixedString s2;
    BSFixedString s3;
    BSFixedString s4;
};

class __declspec(novtable) FormStub
{
public:
    virtual ~FormStub() { TESForm_dtor(this); }
    unsigned char pad[0x18];
};

class __declspec(novtable) ModelStub
{
public:
    virtual ~ModelStub() { TESModel_dtor(this); }
    unsigned char pad[0x28];
};

class __declspec(novtable) PreloadStub
{
public:
    virtual ~PreloadStub() { ((void**)this)[0] = (void*)&BaseFormComponent_vftable; }
};

class __declspec(novtable) BGSBodyPartData : public FormStub, public ModelStub, public PreloadStub
{
public:
    virtual ~BGSBodyPartData();
    unsigned char pPartArray[0xD0];
    HitReactionData DefaultHitReactionData;
};

BGSBodyPartData::~BGSBodyPartData()
{
    ((void**)this)[0] = (void*)&BGSBodyPartData_vftable_TESForm;
    ((void**)((unsigned char*)this + 0x20))[0] = (void*)&BGSBodyPartData_vftable_TESModel;
    ((void**)((unsigned char*)this + 0x50))[0] = (void*)&BGSBodyPartData_vftable_BGSPreloadable;
    BGSBodyPartData_ClearParts();
}
}   // namespace ns_BGSBodyPartData_dtor

// @f4 0x14055fe70  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSBodyPartData_96_40_0_ctor {
// The constructor of ConcreteObjectFormFactory<BGSBodyPartData, 96, 40, 0>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 96 (0x60); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSBodyPartData;  // src: RTTI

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

template ConcreteObjectFormFactory<BGSBodyPartData, 96, 40, 0>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSBodyPartData_96_40_0_ctor

// @f4 0x14055fee0
namespace ns_ConcreteObjectFormFactory_BGSBodyPartData_96_40_0_dtor {
// The destructor of ConcreteFormFactory<BGSBodyPartData, 96>: clears the factory slot of form type 96 (0x60), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSBodyPartData;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSBodyPartData_96_40_0_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSBodyPartData_96_40_0_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSBodyPartData, 96>::ConcreteObjectFormFactory_BGSBodyPartData_96_40_0_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSBodyPartData_96_40_0_dtor

// @f4 0x14055ff80
namespace ns_ConcreteFormFactory_BGSBodyPartData_96_scalar_deleting_dtor {
// Destroys, and when asked frees, ConcreteFormFactory<BGSBodyPartData, 96>: clears the factory slot of form type 96 (0x60), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSBodyPartData;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
    void* DeletingDestructor(uint32_t a_flags);
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

// Vtable slot 0 (the scalar deleting destructor): destroys the factory and, when bit 0 of the flags is set,
// returns its memory to the heap.
template <class T, uint32_t FORM_TYPE>
void* ConcreteFormFactory<T, FORM_TYPE>::DeletingDestructor(uint32_t a_flags)
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}

template void* ConcreteFormFactory<BGSBodyPartData, 96>::DeletingDestructor(uint32_t a_flags);
}   // namespace ns_ConcreteFormFactory_BGSBodyPartData_96_scalar_deleting_dtor

// @f4 0x142b6d140
namespace ns_atexit_sBodyPartDataFactory {
// Destroys the global ConcreteFormFactory<BGSBodyPartData, 96>: clears the factory slot of form type 96 (0x60), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSBodyPartData;  // src: RTTI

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

// The global factory for BGSBodyPartData (form type 96).
extern ConcreteFormFactory<BGSBodyPartData, 96> sBodyPartDataFactory;

// Destroys the global factory at shutdown.
void atexit_sBodyPartDataFactory()
{
    sBodyPartDataFactory.ConcreteFormFactory<BGSBodyPartData, 96>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sBodyPartDataFactory
