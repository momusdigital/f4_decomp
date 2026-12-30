// Functions of shared/tesforms/objects/BGSNavmeshableObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include <string.h>

// @f4 0x1402f7880  shared/tesforms/objects/BGSNavmeshableObject.cpp:22
struct Component {
    void* unk00;
};

struct Form {
    uint8_t unk000[0x1a];
    uint8_t formType;
    uint8_t unk01B[0xad];
    Component componentC8;
    uint8_t unk0D0[0x50];
    Component component120;
};

// The component for form types 0x1B, 0x24 and 0x2A, nothing for the others.
Component* BGSNavmeshableObject_GetAsNavmeshableObject(Form* form)
{
    int type = form->formType;
    switch (type) {
    case 0x1B:
    case 0x2A:
        return &form->component120;
    case 0x24:
        return &form->componentC8;
    default:
        return nullptr;
    }
}

// @f4 0x1402f78b0  shared/tesforms/objects/BGSNavmeshableObject.cpp:45
namespace ns_BGSNavmeshableObject_SetEmbeddedNavmesh {
struct NavMesh {
    virtual ~NavMesh();
    uintptr_t reserved08;
    uintptr_t reserved10;
    uintptr_t reserved18;
    uintptr_t reserved20;
    uintptr_t reserved28;
    volatile long referenceCount;
};

struct ObjectRef {
    NavMesh* object;
    void BGSNavmeshableObject_SetEmbeddedNavmesh(const ObjectRef& source);
};

void ObjectRef::BGSNavmeshableObject_SetEmbeddedNavmesh(const ObjectRef& arspNavmesh)
{
    NavMesh* incoming = arspNavmesh.object;
    NavMesh* previous = object;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(&incoming->referenceCount);
        object = incoming;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0)
            delete previous;
    }
}
}   // namespace ns_BGSNavmeshableObject_SetEmbeddedNavmesh

// @f4 0x1402f78f0  shared/tesforms/objects/BGSNavmeshableObject.cpp:52
struct RefCounted
{
    virtual void unknown000(int value);
    uint8_t unknown008[0x28];
    long refCount;
};

void BGSNavmeshableObject_GetEmbeddedNavmesh(RefCounted** target, RefCounted** source)
{
    RefCounted* current = *target;
    RefCounted* other = *source;
    if (current == other)
        return;
    if (current != NULL)
        _InterlockedIncrement(&current->refCount);
    *source = current;
    if (other != NULL)
    {
        if (_InterlockedDecrement(&other->refCount) == 0)
            other->unknown000(1);
    }
}

// @f4 0x1402f7930  shared/tesforms/objects/BGSNavmeshableObject.cpp:59
// BGSNavmeshableObject_HasEmbeddedNavmesh: null test of the first pointer in a block (src: reasoned from cmp [rcx],rax / setne al).
bool BGSNavmeshableObject_HasEmbeddedNavmesh(void* const* block)
{
    return block[0] != NULL;
}

// @f4 0x1402f7a90  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_operator_assign_BGSNavmeshableObject {
struct NavMesh
{
    virtual void unk00(int flags) = 0;

    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long uiRefCount;
};

struct RefHandle
{
    NavMesh* object;
};

RefHandle* BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_operator_assign_BGSNavmeshableObject(RefHandle* handle, NavMesh** aRhs)
{
    NavMesh* incoming = *aRhs;
    NavMesh* previous = handle->object;

    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->uiRefCount);

        handle->object = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->uiRefCount) == 0)
            previous->unk00(1);
    }

    return handle;
}
}   // namespace ns_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_operator_assign_BGSNavmeshableObject
