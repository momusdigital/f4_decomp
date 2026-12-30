// Functions of bsshader/BSShaderTextureSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <new>

// @f4 0x1427bd1d0  bsshader/BSShaderTextureSet.cpp:147
// src: PC_PDB_2019 0x1427bd1d0
extern __declspec(thread) int etMemContextS;
struct Context { int previous;Context(int value):previous(etMemContextS){etMemContextS=value;}~Context(){etMemContextS=previous;} };

extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
extern void* BSShaderTextureSet_vftable[];struct String_BSFixedString_ctor{void* value;String_BSFixedString_ctor();};struct Base_NiObject_ctor{virtual void Slot0();unsigned count;Base_NiObject_ctor();};
class BSShaderTextureSet:Base_NiObject_ctor{public:virtual void Slot0();String_BSFixedString_ctor strings[10];BSShaderTextureSet(){}static void* operator new(size_t n){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(n,0,false);}};
BSShaderTextureSet* BSShaderTextureSet_CreateObject(){Context context(0x3b);return new BSShaderTextureSet;}
