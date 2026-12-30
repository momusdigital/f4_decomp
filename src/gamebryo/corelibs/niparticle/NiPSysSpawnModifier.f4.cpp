// Functions of gamebryo/corelibs/niparticle/NiPSysSpawnModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141c78cd0  gamebryo/corelibs/niparticle/NiPSysSpawnModifier.cpp:249
// src: checked FO4 clone template; target RTTI identifies NiPSysSpawnModifier. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct Clone;struct Ctor_NiPSysModifier_ctor{virtual ~Ctor_NiPSysModifier_ctor();void* field8;void* field10;void* field18;void* field20;void* field28;Ctor_NiPSysModifier_ctor();void NiPSysModifier_CopyMembers(Ctor_NiPSysModifier_ctor*,Clone*);};
struct NiPSysSpawnModifier:Ctor_NiPSysModifier_ctor{unsigned short field30,field32;float field34;unsigned short field38,field3a;unsigned field3c,field40,field44,field48;NiPSysSpawnModifier():field30(1),field34(1.f),field38(1),field3a(1),field3c(0),field40(0),field44(0),field48(0){}virtual ~NiPSysSpawnModifier();NiPSysSpawnModifier* CreateClone(Clone&);};
NiPSysSpawnModifier* NiPSysSpawnModifier::CreateClone(Clone& kCloning){Tag tag(0x3e);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void* memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(NiPSysSpawnModifier),0,false);NiPSysSpawnModifier* result=memory?new(memory)NiPSysSpawnModifier:0;NiPSysModifier_CopyMembers(result,&kCloning);result->field30=field30;result->field34=field34;result->field38=field38;result->field3a=field3a;result->field3c=field3c;result->field40=field40;result->field44=field44;result->field48=field48;return result;}
