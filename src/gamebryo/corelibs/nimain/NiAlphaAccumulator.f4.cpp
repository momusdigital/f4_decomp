// Functions of gamebryo/corelibs/nimain/NiAlphaAccumulator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stddef.h>

// @f4 0x141bcf770  gamebryo/corelibs/nimain/NiAlphaAccumulator.cpp:47
// src: checked FO4 clone template; target RTTI identifies NiAlphaAccumulator. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct Clone;struct Ctor_NiBackToFrontAccumulator_ctor{virtual ~Ctor_NiBackToFrontAccumulator_ctor();void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;Ctor_NiBackToFrontAccumulator_ctor();void NiBackToFrontAccumulator_CopyMembers(Ctor_NiBackToFrontAccumulator_ctor*,Clone*);};struct NiAlphaAccumulator:Ctor_NiBackToFrontAccumulator_ctor{bool field50,field51,field52;NiAlphaAccumulator():field50(true),field51(false),field52(false){}virtual ~NiAlphaAccumulator();NiAlphaAccumulator* CreateClone(Clone&);};
NiAlphaAccumulator* NiAlphaAccumulator::CreateClone(Clone& kCloning){Tag tag(0x3b);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void* memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(NiAlphaAccumulator),0,false);NiAlphaAccumulator* result=memory?new(memory)NiAlphaAccumulator:0;NiBackToFrontAccumulator_CopyMembers(result,&kCloning);result->field50=field50;result->field51=field51;return result;}
