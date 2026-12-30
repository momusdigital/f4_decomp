// Functions of gamebryo/corelibs/nimain/NiFloatsExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <new>
#include <stddef.h>

// @f4 0x141bd15d0  gamebryo/corelibs/nimain/NiFloatsExtraData.cpp:87
extern __declspec(thread) int etMemContextS;
struct Context { int previous;Context(int value):previous(etMemContextS){etMemContextS=value;}~Context(){etMemContextS=previous;} };

extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
extern void* NiFloatsExtraData_vftable[];
struct Base_NiExtraData_ctor {void** vtable;char fields[0x10];Base_NiExtraData_ctor();};
struct NiFloatsExtraData:Base_NiExtraData_ctor {unsigned count;void* data;NiFloatsExtraData(){data=0;vtable=NiFloatsExtraData_vftable;count=0;}static void* operator new(size_t n){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(n,0,false);}void NiFloatsExtraData_CopyMembers(NiFloatsExtraData*,void*);NiFloatsExtraData* NiFloatsExtraData_CreateClone(void*);};
NiFloatsExtraData* NiFloatsExtraData::NiFloatsExtraData_CreateClone(void* kCloning){Context context(0x3c);NiFloatsExtraData* result=new NiFloatsExtraData;NiFloatsExtraData_CopyMembers(result,kCloning);return result;}
