// Functions of bsscript/BSScriptIVirtualMachine in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <stdlib.h>
#include "MemoryManager.h"

// @f4 0x1426fcec0  bsscript/BSScriptIVirtualMachine.cpp:19
namespace ns_BSScript_ZeroFunctionArguments {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void DestructItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
    }

    void Clear(bool freeMemory)
    {
        if (this->data) {
            DestructItems(0, size);
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }

    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T();
        }
    }

    bool SetSize(uint32_t newSize)
    {
        bool result = true;
        if (newSize == 0) {
            Clear(false);
        } else if (newSize != size) {
            if (newSize > this->capacity) {
                if (this->capacity == 0) {
                    result = this->Allocate(newSize, sizeof(T));
                } else {
                    result = this->Reallocate(newSize, size, 0, 0, sizeof(T));
                }
                if (!result) {
                    return false;
                }
                ConstructDefaultItems(size, newSize - size);
            } else if (newSize < size) {
                DestructItems(newSize, size - newSize);
            } else {
                ConstructDefaultItems(size, newSize - size);
            }
        }
        size = newSize;
        return result;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

namespace BSScript
{
    class Variable
    {
    public:
        ~Variable() { Cleanup(); }

    private:
        void Cleanup();

        uint64_t varType;  // 00
        uint64_t value;    // 08
    };

    bool ZeroFunctionArguments(BSScrapArray<Variable>& args);
}

// src: PC_PDB_2019 0x1426fcec0
bool BSScript::ZeroFunctionArguments(BSScrapArray<Variable>& arArgs)
{
    return arArgs.SetSize(0);
}
}   // namespace ns_BSScript_ZeroFunctionArguments

// @f4 0x1426fcf30  bsscript/BSScriptIVirtualMachine.cpp:24
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char BSScript_IClientVM_vftable[];
}

void BSScript_IClientVM_dtor(void* self)
{
    *(void**)self = BSScript_IClientVM_vftable;
}

// @f4 0x1426fcf50  bsscript/BSScriptIVirtualMachine.cpp:26
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char BSScript_IStackCallbackSaveInterface_vftable[];
}

void BSScript_IStackCallbackSaveInterface_dtor(void* self)
{
    *(void**)self = BSScript_IStackCallbackSaveInterface_vftable;
}

// @f4 0x1426fcf70  bsscript/BSScriptIVirtualMachine.cpp:28
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char BSScript_ISavePatcherInterface_vftable[];
}

void BSScript_ISavePatcherInterface_dtor(void* self)
{
    *(void**)self = BSScript_ISavePatcherInterface_vftable;
}

// @f4 0x1426fcf90  bsscript/BSScriptIVirtualMachine.cpp:30
namespace ns_BSScript_ITypeLinkedCallback_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char BSScript_ITypeLinkedCallback_vftable[];
}

void BSScript_ITypeLinkedCallback_dtor(void* self)
{
    *(void**)self = BSScript_ITypeLinkedCallback_vftable;
}
}   // namespace ns_BSScript_ITypeLinkedCallback_dtor

// @f4 0x1426fcfb0  bsscript/BSScriptIVirtualMachine.cpp:32
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char BSScript_IVMSaveLoadInterface_vftable[];
}

void BSScript_IVMSaveLoadInterface_dtor(void* self)
{
    *(void**)self = BSScript_IVMSaveLoadInterface_vftable;
}

// @f4 0x1426fcfd0  bsscript/BSScriptIVirtualMachine.cpp:34
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char BSScript_IVMDebugInterface_vftable[];
}

void BSScript_IVMDebugInterface_dtor(void* self)
{
    *(void**)self = BSScript_IVMDebugInterface_vftable;
}

// @f4 0x1426fcff0  bsscript/BSScriptIVirtualMachine.cpp:36
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char BSScript_IVirtualMachine_vftable[];
}

void BSScript_IVirtualMachine_dtor(void* self)
{
    *(void**)self = BSScript_IVirtualMachine_vftable;
}

// @f4 0x1426fd1b0
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSScript_ITypeLinkedCallback_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSScript_ITypeLinkedCallback_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSScript_ITypeLinkedCallback_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x1426fd200
namespace ns_BSScript_IVMDebugInterface_scalar_deleting_dtor {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const BSScript_IVMDebugInterface_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct IVMDebugInterface {
    const void* const* vftable;

    IVMDebugInterface* BSScript_IVMDebugInterface_scalar_deleting_dtor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
IVMDebugInterface* IVMDebugInterface::BSScript_IVMDebugInterface_scalar_deleting_dtor(uint32_t flags)
{
    vftable = BSScript_IVMDebugInterface_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_IVMDebugInterface_scalar_deleting_dtor

// @f4 0x1426fd250
namespace ns_BSScript_IVMSaveLoadInterface_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSScript_IVMSaveLoadInterface_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSScript_IVMSaveLoadInterface_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSScript_IVMSaveLoadInterface_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSScript_IVMSaveLoadInterface_scalar_deleting_dtor

// @f4 0x1426fd2a0
namespace ns_BSScript_IVirtualMachine_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSScript_IVirtualMachine_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSScript_IVirtualMachine_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSScript_IVirtualMachine_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSScript_IVirtualMachine_scalar_deleting_dtor

// @f4 0x142b479f0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptIVirtualMachine {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BSScriptIVirtualMachine;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptIVirtualMachine();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BSScriptIVirtualMachine()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BSScriptIVirtualMachine, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BSScriptIVirtualMachine);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptIVirtualMachine

// @f4 0x142b47a20  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptIVirtualMachine {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BSScriptIVirtualMachine[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptIVirtualMachine();

void init_BSScript_Constants_sEmptyStateNameC_BSScriptIVirtualMachine()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BSScriptIVirtualMachine, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BSScriptIVirtualMachine);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptIVirtualMachine

// @f4 0x142b47a50  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptIVirtualMachine {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BSScriptIVirtualMachine;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BSScriptIVirtualMachine();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BSScriptIVirtualMachine()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BSScriptIVirtualMachine, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BSScriptIVirtualMachine);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptIVirtualMachine

// @f4 0x142b47a80  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptIVirtualMachine {
class BSFixedString;

extern BSFixedString sStateVarNameC_BSScriptIVirtualMachine;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BSScriptIVirtualMachine();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BSScriptIVirtualMachine()
{
    BSFixedString_ctor_char(&sStateVarNameC_BSScriptIVirtualMachine, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BSScriptIVirtualMachine);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptIVirtualMachine

// @f4 0x142b47ab0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptIVirtualMachine {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BSScriptIVirtualMachine[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptIVirtualMachine();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptIVirtualMachine()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BSScriptIVirtualMachine, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptIVirtualMachine);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptIVirtualMachine

// @f4 0x142c07440
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BSScriptIVirtualMachine;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptIVirtualMachine() { BSFixedString_dtor(&sBaseObjectNameC_BSScriptIVirtualMachine); }

// @f4 0x142c07450
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptIVirtualMachine {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BSScriptIVirtualMachine;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptIVirtualMachine() { BSFixedString_dtor(&sEmptyStateNameC_BSScriptIVirtualMachine); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptIVirtualMachine

// @f4 0x142c07460
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptIVirtualMachine {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BSScriptIVirtualMachine;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BSScriptIVirtualMachine() { BSFixedString_dtor(&sSelfVarNameC_BSScriptIVirtualMachine); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptIVirtualMachine

// @f4 0x142c07470
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptIVirtualMachine {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BSScriptIVirtualMachine;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BSScriptIVirtualMachine() { BSFixedString_dtor(&sStateVarNameC_BSScriptIVirtualMachine); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptIVirtualMachine

// @f4 0x142c07480
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptIVirtualMachine {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BSScriptIVirtualMachine;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptIVirtualMachine() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BSScriptIVirtualMachine); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptIVirtualMachine
