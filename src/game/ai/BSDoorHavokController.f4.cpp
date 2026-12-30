// Functions of game/ai/BSDoorHavokController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x140e909e0  game/ai/BSDoorHavokController.cpp:161
extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;void MemoryManager_UpdateInitState(MemoryManager*,int*);
struct Clone;
struct UnknownBase_NiTimeController_ctor {virtual void slot0();void* field8;unsigned short flags,field12;unsigned int field14;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
UnknownBase_NiTimeController_ctor();};
// src: original RTTI BSDoorHavokController.
struct BSDoorHavokController:UnknownBase_NiTimeController_ctor {unsigned char field48;BSDoorHavokController():field48(0){}void NiTimeController_CopyMembers(BSDoorHavokController*,Clone*);BSDoorHavokController* CreateClone(Clone*);};
BSDoorHavokController* BSDoorHavokController::CreateClone(Clone* kCloning){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);void* storage=MemoryManager_Instance_cbuffer.Allocate(sizeof(BSDoorHavokController),0,false);BSDoorHavokController* result=storage?new(storage)BSDoorHavokController:0;NiTimeController_CopyMembers(result,kCloning);result->flags&=(unsigned short)~8;return result;}
