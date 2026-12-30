// Functions of gamebryo/corelibs/nianimation/NiBlendBoolInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stddef.h>

// @f4 0x141c31290  gamebryo/corelibs/nianimation/NiBlendBoolInterpolator.cpp:155
// src: checked FO4 clone template; target RTTI identifies NiBlendBoolInterpolator. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
extern unsigned char NiInterpolator_INVALID_BOOL;
struct Clone;struct Ctor_NiBlendInterpolator_ctor{virtual ~Ctor_NiBlendInterpolator_ctor();void* f8;void* f10;void* f18;void* f20;void* f28;void* f30;void* f38;void* f40;Ctor_NiBlendInterpolator_ctor();void NiBlendInterpolator_CopyMembers(Ctor_NiBlendInterpolator_ctor*,Clone*);};struct NiBlendBoolInterpolator:Ctor_NiBlendInterpolator_ctor{unsigned char value;NiBlendBoolInterpolator():value(NiInterpolator_INVALID_BOOL){}virtual ~NiBlendBoolInterpolator();NiBlendBoolInterpolator* CreateClone(Clone&);};
NiBlendBoolInterpolator* NiBlendBoolInterpolator::CreateClone(Clone& kCloning){Tag tag(0x74);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void* memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(NiBlendBoolInterpolator),0,false);NiBlendBoolInterpolator* result=memory?new(memory)NiBlendBoolInterpolator:0;NiBlendInterpolator_CopyMembers(result,&kCloning);result->value=value;return result;}
