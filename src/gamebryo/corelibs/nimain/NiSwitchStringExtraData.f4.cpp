// Functions of gamebryo/corelibs/nimain/NiSwitchStringExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <new>

// @f4 0x141bd53a0  gamebryo/corelibs/nimain/NiSwitchStringExtraData.cpp:84
// src: checked FO4 clone template; target RTTI identifies NiSwitchStringExtraData. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct Clone;struct Ctor_NiExtraData_ctor{virtual ~Ctor_NiExtraData_ctor();void* field8;void* field10;Ctor_NiExtraData_ctor();void NiExtraData_CopyMembers(Ctor_NiExtraData_ctor*,Clone*);};struct NiSwitchStringExtraData:Ctor_NiExtraData_ctor{unsigned count;const char** data;int selected;NiSwitchStringExtraData(){data=0;count=0;selected=-1;}virtual ~NiSwitchStringExtraData();void CopyMembers(NiSwitchStringExtraData*,Clone*);NiSwitchStringExtraData* CreateClone(Clone&);};
NiSwitchStringExtraData* NiSwitchStringExtraData::CreateClone(Clone& kCloning){Tag tag(0x3c);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void* memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(NiSwitchStringExtraData),0,false);NiSwitchStringExtraData* result=memory?new(memory)NiSwitchStringExtraData:0;CopyMembers(result,&kCloning);return result;}
