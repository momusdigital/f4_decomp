// Functions of shared/formcomponents/TESIcon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "shared/VtableObject.h"

// @f4 0x14015aed0  shared/formcomponents/TESIcon.cpp:20
extern char TESIcon_vftable;

void TESTexture_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* TESIcon_ctor(VtableObject* object)
{
    TESTexture_ctor(object);
    object->vtable = &TESIcon_vftable;
    return object;
}

// @f4 0x14015af00  shared/formcomponents/TESIcon.cpp:27
class TESIcon;

// src: TESIcon vtable slot 9 and its default texture directory literal.
const char* GetIconDefaultPath(const TESIcon*)
{
    return "Textures";
}

// @f4 0x14015af10
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESTexture_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESIcon_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESTexture_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
