// Functions of gamebryo/corelibs/niparticle/NiPSysResetOnLoopCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <new>

// @f4 0x141c77c30  gamebryo/corelibs/niparticle/NiPSysResetOnLoopCtlr.cpp:60
// src: checked FO4 clone template; target RTTI identifies NiPSysResetOnLoopCtlr. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct Clone;struct Ctor_NiTimeController_ctor{virtual ~Ctor_NiTimeController_ctor();void* f8;void* f10;void* f18;void* f20;void* f28;void* f30;void* f38;void* f40;Ctor_NiTimeController_ctor();void NiTimeController_CopyMembers(Ctor_NiTimeController_ctor*,Clone*);};struct NiPSysResetOnLoopCtlr:Ctor_NiTimeController_ctor{float radius;NiPSysResetOnLoopCtlr():radius(-3.402823466e+38F){}virtual ~NiPSysResetOnLoopCtlr();NiPSysResetOnLoopCtlr* CreateClone(Clone&);};NiPSysResetOnLoopCtlr* NiPSysResetOnLoopCtlr::CreateClone(Clone& kCloning){Tag tag(0x3e);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void* memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(NiPSysResetOnLoopCtlr),0,false);NiPSysResetOnLoopCtlr* result=memory?new(memory)NiPSysResetOnLoopCtlr:0;NiTimeController_CopyMembers(result,&kCloning);return result;}
