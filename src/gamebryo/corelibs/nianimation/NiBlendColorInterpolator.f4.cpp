// Functions of gamebryo/corelibs/nianimation/NiBlendColorInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stddef.h>
#include "shared/NiColorA.h"

// @f4 0x141c31990  gamebryo/corelibs/nianimation/NiBlendColorInterpolator.cpp:141
namespace ns_NiBlendColorInterpolator_CreateClone {
extern __declspec(thread) int etMemContextS;
struct Context { int previous;Context(int value):previous(etMemContextS){etMemContextS=value;}~Context(){etMemContextS=previous;} };

extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
extern void* NiBlendColorInterpolator_vftable[];extern NiColorA NiInterpolator_INVALID_COLORA;
struct Base_NiBlendInterpolator_ctor {void** vtable;char rest[0x40];Base_NiBlendInterpolator_ctor();};
struct NiBlendColorInterpolator:Base_NiBlendInterpolator_ctor { NiColorA value;bool enabled;NiBlendColorInterpolator(){vtable=NiBlendColorInterpolator_vftable;value=NiInterpolator_INVALID_COLORA;enabled=false;}static void* operator new(size_t size){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(size,0,false);}void NiBlendInterpolator_CopyMembers(NiBlendColorInterpolator*,void*);NiBlendColorInterpolator* NiBlendColorInterpolator_CreateClone(void*);};
NiBlendColorInterpolator* NiBlendColorInterpolator::NiBlendColorInterpolator_CreateClone(void* kCloning){Context context(0x74);NiBlendColorInterpolator* result=new NiBlendColorInterpolator;NiBlendInterpolator_CopyMembers(result,kCloning);result->value=value;result->enabled=enabled;return result;}
}   // namespace ns_NiBlendColorInterpolator_CreateClone

// @f4 0x141c31c50  gamebryo/corelibs/nianimation/NiBlendColorInterpolator.cpp:156
namespace ns_NiBlendColorInterpolator_CreateObject {
extern __declspec(thread) int etMemContextS;
struct Context { int previous;Context(int value):previous(etMemContextS){etMemContextS=value;}~Context(){etMemContextS=previous;} };

extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
extern void* NiBlendColorInterpolator_vftable[];struct Values {unsigned x,y,z,w;};extern Values NiInterpolator_INVALID_COLORA;
struct Base_NiBlendInterpolator_ctor {void** vtable;char rest[0x40];Base_NiBlendInterpolator_ctor();};
struct Object_NiBlendColorInterpolator_CreateClone:Base_NiBlendInterpolator_ctor { Values value;bool enabled;Object_NiBlendColorInterpolator_CreateClone(){vtable=NiBlendColorInterpolator_vftable;value=NiInterpolator_INVALID_COLORA;enabled=false;}static void* operator new(size_t size){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(size,0,false);}void NiBlendInterpolator_CopyMembers(Object_NiBlendColorInterpolator_CreateClone*,void*);Object_NiBlendColorInterpolator_CreateClone* NiBlendColorInterpolator_CreateClone(void*);};
Object_NiBlendColorInterpolator_CreateClone* NiBlendColorInterpolator_CreateObject(){Context context(0x74);return new Object_NiBlendColorInterpolator_CreateClone;}
}   // namespace ns_NiBlendColorInterpolator_CreateObject
