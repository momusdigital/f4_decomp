// Functions of shared/tesforms/objects/TESLevCharacter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "Setting.h"
#include "shared/FormFactoryBase.h"

// @f4 0x14031c270  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_TESLevCharacter_46_14_0_ctor {
// The constructor of ConcreteObjectFormFactory<TESLevCharacter, 46, 14, 0>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 46 (0x2e); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESLevCharacter;  // src: RTTI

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

template ConcreteObjectFormFactory<TESLevCharacter, 46, 14, 0>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESLevCharacter_46_14_0_ctor

// @f4 0x14031c2e0
namespace ns_ConcreteObjectFormFactory_TESLevCharacter_46_14_0_dtor {
// The destructor of ConcreteFormFactory<TESLevCharacter, 46>: clears the factory slot of form type 46 (0x2e), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESLevCharacter;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESLevCharacter_46_14_0_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESLevCharacter_46_14_0_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESLevCharacter, 46>::ConcreteObjectFormFactory_TESLevCharacter_46_14_0_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESLevCharacter_46_14_0_dtor

// @f4 0x14031c4a0  shared/formcomponents/TESLeveledList.h:333
// src: the import's mangled name
class MemoryManager
{
public:
    void* Allocate(uint64_t size, uint32_t alignment, bool aligned);
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// One slot of the table (24 bytes; the array keeps its count in front, so the slot has a destructor).
struct TESLeveledList_AllocateNewLeveledListArray_Slot
{
    TESLeveledList_AllocateNewLeveledListArray_Slot() : unk00(NULL), unk08(NULL), unk10(0x10001), unk14(0) {}
    ~TESLeveledList_AllocateNewLeveledListArray_Slot() {}

    static void* operator new[](size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void  operator delete[](void*) {}

    void*    unk00;
    void*    unk08;
    uint32_t unk10;
    uint8_t  unk14;
};

// Reasoned: allocates the slot table on first use.
struct TESLeveledList_AllocateNewLeveledListArray_Table
{
    uint8_t             unk00[0x18];
    TESLeveledList_AllocateNewLeveledListArray_Slot* slots;     // 0x18
    uint8_t             unk20[9];
    uint8_t             slotCount; // 0x29

    void TESLeveledList_AllocateNewLeveledListArray(uint8_t count);
};

void TESLeveledList_AllocateNewLeveledListArray_Table::TESLeveledList_AllocateNewLeveledListArray(uint8_t count)
{
    if (!slots)
    {
        slots = new TESLeveledList_AllocateNewLeveledListArray_Slot[count];
        memset(slots, 0, count * sizeof(TESLeveledList_AllocateNewLeveledListArray_Slot));
        slotCount = count;
    }
}

// @f4 0x142b641a0
namespace ns_atexit_sLeveledCharacterFactory {
// Destroys the global ConcreteFormFactory<TESLevCharacter, 46>: clears the factory slot of form type 46 (0x2e), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESLevCharacter;  // src: RTTI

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

// The global factory for TESLevCharacter (form type 46).
extern ConcreteFormFactory<TESLevCharacter, 46> sLeveledCharacterFactory;

// Destroys the global factory at shutdown.
void atexit_sLeveledCharacterFactory()
{
    sLeveledCharacterFactory.ConcreteFormFactory<TESLevCharacter, 46>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sLeveledCharacterFactory
