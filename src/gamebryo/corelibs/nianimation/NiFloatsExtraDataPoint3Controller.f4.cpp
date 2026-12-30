// Functions of gamebryo/corelibs/nianimation/NiFloatsExtraDataPoint3Controller in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x141c3a9e0  gamebryo/corelibs/nianimation/NiFloatsExtraDataPoint3Controller.cpp:148
extern __declspec(thread) int etMemContextS;
struct Context { int previous;Context(int value):previous(etMemContextS){etMemContextS=value;}~Context(){etMemContextS=previous;} };

extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;

extern void* NiFloatsExtraDataPoint3Controller_vftable[];
struct Base_NiExtraDataController_ctor {void** vtable;char rest[0x58];Base_NiExtraDataController_ctor();};
struct Member_BSFixedString_ctor {void* data;void BSFixedString_ctor();};
struct NiFloatsExtraDataPoint3Controller:Base_NiExtraDataController_ctor {int index;Member_BSFixedString_ctor member;NiFloatsExtraDataPoint3Controller(){vtable=NiFloatsExtraDataPoint3Controller_vftable;index=-1;member.BSFixedString_ctor();}static void* operator new(size_t size){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(size,0,false);}void NiExtraDataController_CopyMembers(NiFloatsExtraDataPoint3Controller*,void*);NiFloatsExtraDataPoint3Controller* NiFloatsExtraDataPoint3Controller_CreateClone(void*);};
NiFloatsExtraDataPoint3Controller* NiFloatsExtraDataPoint3Controller::NiFloatsExtraDataPoint3Controller_CreateClone(void* kCloning){Context context(0x74);NiFloatsExtraDataPoint3Controller* result=new NiFloatsExtraDataPoint3Controller;NiExtraDataController_CopyMembers(result,kCloning);result->index=index;return result;}
