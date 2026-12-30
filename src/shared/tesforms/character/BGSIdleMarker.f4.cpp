// Functions of shared/tesforms/character/BGSIdleMarker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "shared/FormFactoryBase.h"

// @f4 0x140568180  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSIdleMarker_49_30_4_ctor {
// The constructor of ConcreteObjectFormFactory<BGSIdleMarker, 49, 30, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 49 (0x31); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSIdleMarker;  // src: RTTI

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

template ConcreteObjectFormFactory<BGSIdleMarker, 49, 30, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSIdleMarker_49_30_4_ctor

// @f4 0x1405681f0
namespace ns_ConcreteObjectFormFactory_BGSIdleMarker_49_30_4_dtor {
// The destructor of ConcreteFormFactory<BGSIdleMarker, 49>: clears the factory slot of form type 49 (0x31), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSIdleMarker;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSIdleMarker_49_30_4_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSIdleMarker_49_30_4_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSIdleMarker, 49>::ConcreteObjectFormFactory_BGSIdleMarker_49_30_4_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSIdleMarker_49_30_4_dtor

// @f4 0x140568250
namespace ns_ConcreteFormFactory_BGSIdleMarker_49_scalar_deleting_dtor {
// Destroys, and when asked frees, ConcreteFormFactory<BGSIdleMarker, 49>: clears the factory slot of form type 49 (0x31), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSIdleMarker;  // src: RTTI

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

template void* ConcreteFormFactory<BGSIdleMarker, 49>::DeletingDestructor(uint32_t a_flags);
}   // namespace ns_ConcreteFormFactory_BGSIdleMarker_49_scalar_deleting_dtor

// @f4 0x142b6d370
namespace ns_atexit_sIdleMarkerFactory {
// Destroys the global ConcreteFormFactory<BGSIdleMarker, 49>: clears the factory slot of form type 49 (0x31), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSIdleMarker;  // src: RTTI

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

// The global factory for BGSIdleMarker (form type 49).
extern ConcreteFormFactory<BGSIdleMarker, 49> sIdleMarkerFactory;

// Destroys the global factory at shutdown.
void atexit_sIdleMarkerFactory()
{
    sIdleMarkerFactory.ConcreteFormFactory<BGSIdleMarker, 49>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sIdleMarkerFactory
