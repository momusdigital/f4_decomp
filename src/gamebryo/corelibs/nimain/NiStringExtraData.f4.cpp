// Functions of gamebryo/corelibs/nimain/NiStringExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141ba9df0  gamebryo/corelibs/nimain/NiStringExtraData.cpp:36
// src: checked FO4 clone template; target RTTI identifies NiStringExtraData. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct Clone;struct Ctor_NiExtraData_ctor{virtual ~Ctor_NiExtraData_ctor();void* field8;void* field10;Ctor_NiExtraData_ctor();void NiExtraData_CopyMembers(Ctor_NiExtraData_ctor*,Clone*);};struct BSFixedString{const char* value;BSFixedString();void BSFixedString_operator_assign(const BSFixedString*);};struct NiStringExtraData:Ctor_NiExtraData_ctor{BSFixedString value;NiStringExtraData(){}virtual ~NiStringExtraData();NiStringExtraData* CreateClone(Clone&);};
NiStringExtraData* NiStringExtraData::CreateClone(Clone& kCloning){Tag tag(0x3c);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void* memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(NiStringExtraData),0,false);NiStringExtraData* result=memory?new(memory)NiStringExtraData:0;NiExtraData_CopyMembers(result,&kCloning);result->value.BSFixedString_operator_assign(&value);return result;}
