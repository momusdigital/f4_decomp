// Functions of game/script/bindings/BGSInputEnableLayerBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "Setting.h"
#include "types/BSInputEnableLayer.h"

// @f4 0x1413cfe20  game/script/bindings/BGSInputEnableLayerBindings.cpp:26
namespace BSScript { class IVirtualMachine; }


extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern const char BSInputEnableManager_DebugNameFunctor_lambda_3f645720_vftable;

void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void MemoryManager_Deallocate(void* manager, void* address, bool aligned);

template <class T>
class IntrusivePointer {
public:
    IntrusivePointer() : object(0) {}

    ~IntrusivePointer() {
        T* current = object;
        if (current && current->DecRef() == 0) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, current, false);
        }
    }

    T* get() const { return object; }

private:
    T* object;
};

struct StackNameCapture {
    const unsigned int& stackID;
};

struct StackNameFunctor {
    explicit StackNameFunctor(const StackNameCapture& capture)
        : dispatchTable(&BSInputEnableManager_DebugNameFunctor_lambda_3f645720_vftable), capture(capture) {}

    const void* dispatchTable;
    const StackNameCapture& capture;
};

class BSInputEnableManager {
public:
    bool AllocateNewLayerImpl(IntrusivePointer<BSInputEnableLayer>& layer, const StackNameFunctor& name);
};

extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

namespace GameScript {
class HandlePolicy {
public:
    virtual ~HandlePolicy();
    virtual void Release();
    virtual void GetHandleType();
    virtual void IsHandleType();
    virtual void IsHandleObjectAvailable();
    virtual void EmptyHandle();
    virtual void ResolveHandle();
    virtual uint64_t GetHandleForObject(uint32_t type, BSInputEnableLayer* layer);

    void TemporaryPersistHandle(uint64_t handle);
};

struct VirtualMachine {
    uint8_t scriptState[0x1e0];
    HandlePolicy handlePolicy;
};

extern VirtualMachine* BSTSingletonSDMBase_pinstanceS_GameVM;

namespace {
// src: PC_PDB_2019 0x1413cfe20
BSInputEnableLayer* st_InputEnableLayer_Create(BSScript::IVirtualMachine* virtualMachine, unsigned int auiStackID, void* scriptContext)
{
    StackNameCapture capture = { auiStackID };
    StackNameFunctor name(capture);
    IntrusivePointer<BSInputEnableLayer> layer;
    BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->AllocateNewLayerImpl(layer, name);

    if (layer.get()) {
        VirtualMachine* machine = BSTSingletonSDMBase_pinstanceS_GameVM;
        const uint64_t handle = machine->handlePolicy.GetHandleForObject(0xa4, layer.get());
        machine->handlePolicy.TemporaryPersistHandle(handle);
    }
    return layer.get();
}
}
}

// @f4 0x1413d3410  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_QTypeInfo_GameScript_Internal_BSInputEnableLayerWrapper_BGSInputEnableLayerBindings {
struct ObjectTypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct TypePtr {
    ObjectTypeInfo* ptr;
    TypePtr() : ptr(0) {}
    ~TypePtr() {
        ObjectTypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct LocalVM {
    virtual void v0();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, ObjectTypeInfo** out);
};

struct VarType {
    uint32_t raw;
    uint32_t pad;
};

extern "C" VarType* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(VarType* out, TypePtr* ptr, bool arr);

// Resolves script object type 0xa4 with fallback to raw type 1.
// src: reasoned name
VarType* ResolveScriptVarType(VarType* out, LocalVM* vm) {
    TypePtr tp;
    VarType tmp;
    VarType def;
    VarType* p;
    if (vm->ResolveType(0xa4, &tp.ptr)) {
        p = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp, &tp, false);
    } else {
        *(uint64_t*)&def = 0;
        def.raw = 1;
        p = &def;
    }
    *out = *p;
    return out;
}
}   // namespace ns_BSScript_TypeTraits_QTypeInfo_GameScript_Internal_BSInputEnableLayerWrapper_BGSInputEnableLayerBindings

// @f4 0x1413d34b0  bsscript/bsscripttypetraitsobject.inl:371
namespace ns_BSScript_TypeTraits_QTypeInfo_GameScript_Internal_BSInputEnableLayerWrapper_BGSInputEnableLayerBindings_2 {
struct ObjectTypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct TypePtr {
    ObjectTypeInfo* ptr;
    TypePtr() : ptr(0) {}
    ~TypePtr() {
        ObjectTypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct LocalVM {
    virtual void v0();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, ObjectTypeInfo** out);
};

struct VarType {
    uint32_t raw;
    uint32_t pad;
};

extern "C" VarType* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(VarType* out, TypePtr* ptr, bool arr);

// Resolves script object type 0xa4 with fallback to raw type 1.
// src: reasoned name
VarType* ResolveScriptVarType(VarType* out, LocalVM* vm) {
    TypePtr tp;
    VarType tmp;
    VarType def;
    VarType* p;
    if (vm->ResolveType(0xa4, &tp.ptr)) {
        p = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp, &tp, false);
    } else {
        *(uint64_t*)&def = 0;
        def.raw = 1;
        p = &def;
    }
    *out = *p;
    return out;
}
}   // namespace ns_BSScript_TypeTraits_QTypeInfo_GameScript_Internal_BSInputEnableLayerWrapper_BGSInputEnableLayerBindings_2
