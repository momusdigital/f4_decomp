// Functions of bsshader/BSSkinnedDecalCompute in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include <windows.h>

// @f4 0x1428604b0  bsshader/BSSkinnedDecalCompute.cpp:54
namespace ns_BSSkinnedDecalCompute_InitSDM {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned __int64 BSSkinnedDecalCompute_pSkinnedDecalCS;
extern char str_SkinnedDecalCS[];
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 BSComputeShader_ctor(unsigned __int64, void*);
void BSComputeShader_LoadTechniquesFromStream(unsigned __int64, unsigned __int64);

void BSSkinnedDecalCompute_InitSDM(unsigned __int64 apStream)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x50, 0, false);
	unsigned __int64 v0;
	v0 = r1;
	if (r1)
	{
	unsigned __int64 r2 = BSComputeShader_ctor(r1, str_SkinnedDecalCS);
	v0 = r2;
	}
	BSSkinnedDecalCompute_pSkinnedDecalCS = v0;
	BSComputeShader_LoadTechniquesFromStream(v0, apStream);
}
}   // namespace ns_BSSkinnedDecalCompute_InitSDM

// @f4 0x142860520  bsshader/BSSkinnedDecalCompute.cpp:40
extern void* BSSkinnedDecalCompute_pSkinnedDecalCS;
void BSComputeShader_FreeComputeShaders(void*);

void BSSkinnedDecalCompute_ReloadShaders()
{
    BSComputeShader_FreeComputeShaders(BSSkinnedDecalCompute_pSkinnedDecalCS);
}

// @f4 0x142860540  bsshader/BSSkinnedDecalCompute.cpp:68
extern void* BSSkinnedDecalCompute_pSkinnedDecalCS;
void BSComputeShader_FreeComputeShaders(void*);

void BSSkinnedDecalCompute_KillSDM()
{
    BSComputeShader_FreeComputeShaders(BSSkinnedDecalCompute_pSkinnedDecalCS);
}

// @f4 0x142860560  bsshader/BSSkinnedDecalCompute.cpp:22
// Does nothing (an empty override or callback).
void BSSkinnedDecalCompute_CompileShaders()
{
}
