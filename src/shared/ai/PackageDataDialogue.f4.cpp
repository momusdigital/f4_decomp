// Functions of shared/ai/PackageDataDialogue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <stddef.h>
#include "types/TESTopic.h"

// @f4 0x140722c00  shared/ai/PackageDataDialogue.cpp:265
struct BGSLoadFormBuffer{void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);void BGSLoadGameBuffer_LoadFormID(unsigned*);};
TESForm* TESForm_GetFormByNumericID(unsigned);
extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Allocator MemoryManager_Instance_cbuffer;
struct Part_PackageLocation_ctor{char data[32];Part_PackageLocation_ctor();void PackageLocation_LoadGame(BGSLoadFormBuffer*);static void* operator new(size_t n){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(n,0,false);}};
struct TESDialoguePackageData{void* p0;unsigned f8,fc;TESTopic* topic;Part_PackageLocation_ctor* part;unsigned char f20,f21,f22,f23;unsigned f24;unsigned char f28;unsigned f2c;void TESDialoguePackageData_LoadGame(BGSLoadFormBuffer*);};
void TESDialoguePackageData::TESDialoguePackageData_LoadGame(BGSLoadFormBuffer* apLoadGameBuffer){apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&f8,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&f20,1,1);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&f21,1,1);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&f22,1,1);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&f24,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&f28,1,1);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&f2c,4,4);unsigned id=0;apLoadGameBuffer->BGSLoadGameBuffer_LoadFormID(&id);topic=dynamic_cast<TESTopic*>(TESForm_GetFormByNumericID(id));bool bhasLocation=false;apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&bhasLocation,1,1);if(bhasLocation){part=new Part_PackageLocation_ctor;part->PackageLocation_LoadGame(apLoadGameBuffer);}}
