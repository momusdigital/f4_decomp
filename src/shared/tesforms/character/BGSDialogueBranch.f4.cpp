// Functions of shared/tesforms/character/BGSDialogueBranch in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "shared/FormFactoryBase.h"

// @f4 0x140560a40
namespace ns_ConcreteFormFactory_BGSDialogueBranch_119_scalar_deleting_dtor {
// Destroys, and when asked frees, ConcreteFormFactory<BGSDialogueBranch, 119>: clears the factory slot of form type 119 (0x77), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSDialogueBranch;  // src: RTTI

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

template void* ConcreteFormFactory<BGSDialogueBranch, 119>::DeletingDestructor(uint32_t a_flags);
}   // namespace ns_ConcreteFormFactory_BGSDialogueBranch_119_scalar_deleting_dtor

// @f4 0x142b6d180
namespace ns_atexit_sDialogBranchFactory {
// Destroys the global ConcreteFormFactory<BGSDialogueBranch, 119>: clears the factory slot of form type 119 (0x77), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSDialogueBranch;  // src: RTTI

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

// The global factory for BGSDialogueBranch (form type 119).
extern ConcreteFormFactory<BGSDialogueBranch, 119> sDialogBranchFactory;

// Destroys the global factory at shutdown.
void atexit_sDialogBranchFactory()
{
    sDialogBranchFactory.ConcreteFormFactory<BGSDialogueBranch, 119>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sDialogBranchFactory
