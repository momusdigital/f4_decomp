// Functions of gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/Color.h"

// @f4 0x141c38550  gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator.cpp:139
// src: checked FO4 clone template; target RTTI identifies NiBSplineFloatInterpolator. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct Clone;struct Ctor_NiBSplineInterpolator_ctor{virtual ~Ctor_NiBSplineInterpolator_ctor();void* field8;void* field10;void* field18;void* field20;void* field28;Ctor_NiBSplineInterpolator_ctor(void*,void*);void NiBSplineInterpolator_CopyMembers(Ctor_NiBSplineInterpolator_ctor*,Clone*);};struct NiBSplineFloatInterpolator:Ctor_NiBSplineInterpolator_ctor{float value;unsigned handle;NiBSplineFloatInterpolator():Ctor_NiBSplineInterpolator_ctor(0,0),value(0.f),handle(0xffff){}virtual ~NiBSplineFloatInterpolator();NiBSplineFloatInterpolator* CreateClone(Clone&);};
NiBSplineFloatInterpolator* NiBSplineFloatInterpolator::CreateClone(Clone& kCloning){Tag tag(0x74);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void* memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(NiBSplineFloatInterpolator),0,false);NiBSplineFloatInterpolator* result=memory?new(memory)NiBSplineFloatInterpolator:0;NiBSplineInterpolator_CopyMembers(result,&kCloning);result->value=value;result->handle=handle;return result;}
