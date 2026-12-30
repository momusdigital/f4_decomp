// Functions of bsshader/BSMeshCombinerComputeShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x14286df30  bsshader/BSMeshCombinerComputeShader.cpp:152
extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned __int64 BSMeshCombinerComputeShader_pMeshCombinerCS;
extern unsigned __int64 BSMeshCombinerComputeShader_pVertexBufferCopyCS;
extern unsigned __int64 BSMeshCombinerComputeShader_pIndexBufferOffsetCS;
extern unsigned __int64 BSMeshCombinerComputeShader_pMergeInstancedVertexBufferCopyCS;
extern char str_MeshCombinerCompute[];
extern char str_VertexBufferCopyCS[];
extern char str_IndexBufferOffsetCS[];
extern char str_MergeInstancedVertexBufferCopyCS[];
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 BSComputeShader_ctor(unsigned __int64, void*);
void BSComputeShader_LoadTechniquesFromStream(unsigned __int64, unsigned __int64);

void BSMeshCombinerComputeShader_InitSDM(unsigned __int64 auiArg0)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x50, 0, false);
	if (r1)
	{
	unsigned __int64 r2 = BSComputeShader_ctor(r1, str_MeshCombinerCompute);
	BSMeshCombinerComputeShader_pMeshCombinerCS = r2;
	}
	else
	{
	BSMeshCombinerComputeShader_pMeshCombinerCS = 0;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r4 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x50, 0, false);
	if (r4)
	{
	unsigned __int64 r5 = BSComputeShader_ctor(r4, str_VertexBufferCopyCS);
	BSMeshCombinerComputeShader_pVertexBufferCopyCS = r5;
	}
	else
	{
	BSMeshCombinerComputeShader_pVertexBufferCopyCS = 0;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r7 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x50, 0, false);
	if (r7)
	{
	unsigned __int64 r8 = BSComputeShader_ctor(r7, str_IndexBufferOffsetCS);
	BSMeshCombinerComputeShader_pIndexBufferOffsetCS = r8;
	}
	else
	{
	BSMeshCombinerComputeShader_pIndexBufferOffsetCS = 0;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r10 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x50, 0, false);
	if (r10)
	{
	unsigned __int64 r11 = BSComputeShader_ctor(r10, str_MergeInstancedVertexBufferCopyCS);
	BSMeshCombinerComputeShader_pMergeInstancedVertexBufferCopyCS = r11;
	}
	else
	{
	BSMeshCombinerComputeShader_pMergeInstancedVertexBufferCopyCS = 0;
	}
	BSComputeShader_LoadTechniquesFromStream(BSMeshCombinerComputeShader_pMeshCombinerCS, auiArg0);
	BSComputeShader_LoadTechniquesFromStream(BSMeshCombinerComputeShader_pVertexBufferCopyCS, auiArg0);
	BSComputeShader_LoadTechniquesFromStream(BSMeshCombinerComputeShader_pIndexBufferOffsetCS, auiArg0);
	BSComputeShader_LoadTechniquesFromStream(BSMeshCombinerComputeShader_pMergeInstancedVertexBufferCopyCS, auiArg0);
}

// @f4 0x14286e0f0  bsshader/BSMeshCombinerComputeShader.cpp:143
void BSMeshCombinerComputeShader_ClearShaders();

void BSMeshCombinerComputeShader_ReloadShaders(void)
{
    BSMeshCombinerComputeShader_ClearShaders();
    return;
}

// @f4 0x14286e100  bsshader/BSMeshCombinerComputeShader.cpp:184
void BSMeshCombinerComputeShader_ClearShaders();

void BSMeshCombinerComputeShader_KillSDM(void)
{
    BSMeshCombinerComputeShader_ClearShaders();
    return;
}

// @f4 0x14286e110  bsshader/BSMeshCombinerComputeShader.cpp:123
namespace ns_BSMeshCombinerComputeShader_ClearShaders {
struct BSComputeShader
{
    uint8_t pad00[0x2c];
    volatile uint32_t uiSize; // ComputeShaderMap.uiSize // src: PDB 1.10.155
    uint32_t uiFree; // ComputeShaderMap.uiFree // src: PDB 1.10.155

    void FreeComputeShaders(); // src: PDB 1.10.155
};

extern BSComputeShader* BSMeshCombinerComputeShader_pMeshCombinerCS;
extern BSComputeShader* BSMeshCombinerComputeShader_pVertexBufferCopyCS;
extern BSComputeShader* BSMeshCombinerComputeShader_pIndexBufferOffsetCS;
extern BSComputeShader* BSMeshCombinerComputeShader_pMergeInstancedVertexBufferCopyCS;

struct BSMeshCombinerComputeShader
{
    static void ClearShaders();
};

// src: PC_PDB_2019 0x14286e110
void BSMeshCombinerComputeShader::ClearShaders()
{
    BSComputeShader* shader = BSMeshCombinerComputeShader_pMeshCombinerCS;
    if (shader && shader->uiSize != shader->uiFree)
        shader->FreeComputeShaders();

    shader = BSMeshCombinerComputeShader_pVertexBufferCopyCS;
    if (shader && shader->uiSize != shader->uiFree)
        shader->FreeComputeShaders();

    shader = BSMeshCombinerComputeShader_pIndexBufferOffsetCS;
    if (shader && shader->uiSize != shader->uiFree)
        shader->FreeComputeShaders();

    shader = BSMeshCombinerComputeShader_pMergeInstancedVertexBufferCopyCS;
    if (shader && shader->uiSize != shader->uiFree)
        shader->FreeComputeShaders();
}
}   // namespace ns_BSMeshCombinerComputeShader_ClearShaders

// @f4 0x14286e190  bsshader/BSMeshCombinerComputeShader.cpp:111
extern uint32_t BSMeshCombinerComputeShader_Threads2ExponentS;
void BSMeshCombinerComputeShader_ClearShaders();

// Stores the value in the global at 0x1438c99b8, then runs BSMeshCombinerComputeShader_ClearShaders.
void BSMeshCombinerComputeShader_SetThreadsPerGroup(uint32_t value)
{
    BSMeshCombinerComputeShader_Threads2ExponentS = value;
    BSMeshCombinerComputeShader_ClearShaders();
}

// @f4 0x14286e1b0  bsshader/BSMeshCombinerComputeShader.cpp:196
namespace ns_BSMeshCombinerComputeShader_PrepareMeshCombinerMacros {
// A preprocessor define handed to the shader compiler (the layout of D3D_SHADER_MACRO): name and value.
struct ShaderMacro
{
	const char* m_name;        // 00
	const char* m_definition;  // 08
};

int FormatTextBuffer(char* a_buffer, size_t a_size, const char* a_format, ...);

// The thread-group size, as a power of two.
extern int BSMeshCombinerComputeShader_Threads2ExponentS;
// The text of the group size define, written here.
extern char BSMeshCombinerComputeShader_ThreadsPerGroupDefinitionS[10];
// The names of the five optional defines, one per flag bit.
extern const char* Macros_BSMeshCombinerComputeShader[5];

// Fills the defines of a compute shader variant: GROUP_DIM_X with the group size, then one define per flag bit set
// (bits 0 to 4), and ends the list with an empty name.
void BSMeshCombinerComputeShader_PrepareMeshCombinerMacros(unsigned int aTechnique, ShaderMacro* apMacros)
{
	unsigned int count = 1;
	apMacros[0].m_name = "GROUP_DIM_X";
	FormatTextBuffer(BSMeshCombinerComputeShader_ThreadsPerGroupDefinitionS, 10, "%u", 1 << BSMeshCombinerComputeShader_Threads2ExponentS);
	apMacros[0].m_definition = BSMeshCombinerComputeShader_ThreadsPerGroupDefinitionS;
	if (aTechnique & 1)
	{
		apMacros[1].m_name = Macros_BSMeshCombinerComputeShader[0];
		apMacros[1].m_definition = "";
		count = 2;
	}
	if (aTechnique & 2)
	{
		apMacros[count].m_name = Macros_BSMeshCombinerComputeShader[1];
		apMacros[count].m_definition = "";
		++count;
	}
	if (aTechnique & 4)
	{
		apMacros[count].m_name = Macros_BSMeshCombinerComputeShader[2];
		apMacros[count].m_definition = "";
		++count;
	}
	if (aTechnique & 8)
	{
		apMacros[count].m_name = Macros_BSMeshCombinerComputeShader[3];
		apMacros[count].m_definition = "";
		++count;
	}
	if (aTechnique & 0x10)
	{
		apMacros[count].m_name = Macros_BSMeshCombinerComputeShader[4];
		apMacros[count].m_definition = "";
		++count;
	}
	apMacros[count].m_name = 0;
}
}   // namespace ns_BSMeshCombinerComputeShader_PrepareMeshCombinerMacros

// @f4 0x14286e2d0  bsshader/BSMeshCombinerComputeShader.cpp:271
namespace ns_BSMeshCombinerComputeShader_PrepareIndexBufferCopyMacros {
extern int BSMeshCombinerComputeShader_Threads2ExponentS;
extern const char* Macros_BSMeshCombinerComputeShader_2;
extern const char* Macros_1;
extern const char* Macros_2;
extern const char str_empty[];
extern const char str_u[];
extern char BSMeshCombinerComputeShader_ThreadsPerGroupDefinitionS[16];

int FormatTextBuffer(char* buffer, unsigned __int64 size, const char* fmt, ...); // src: symbol in executable

struct ShaderMacro
{
    const char* Name;
    const char* Definition;
};

void BSMeshCombinerComputeShader_PrepareIndexBufferCopyMacros(unsigned int aTechnique, ShaderMacro* apMacros)
{
    unsigned int idx = 1;
    apMacros[0].Name = "GROUP_DIM_X";
    FormatTextBuffer(BSMeshCombinerComputeShader_ThreadsPerGroupDefinitionS, 10, str_u, 1u << BSMeshCombinerComputeShader_Threads2ExponentS);
    apMacros[0].Definition = BSMeshCombinerComputeShader_ThreadsPerGroupDefinitionS;
    if (aTechnique & 1u)
    {
        apMacros[idx].Name = Macros_BSMeshCombinerComputeShader_2;
        apMacros[idx].Definition = str_empty;
        ++idx;
    }
    if (aTechnique & 2u)
    {
        apMacros[idx].Name = Macros_1;
        apMacros[idx].Definition = str_empty;
        ++idx;
    }
    if (aTechnique & 4u)
    {
        apMacros[idx].Name = Macros_2;
        apMacros[idx].Definition = str_empty;
        ++idx;
    }
    apMacros[idx].Name = nullptr;
}
}   // namespace ns_BSMeshCombinerComputeShader_PrepareIndexBufferCopyMacros

// @f4 0x14286e3b0  bsshader/BSMeshCombinerComputeShader.cpp:308
namespace ns_BSMeshCombinerComputeShader_PrepareMergeInstancedVertexBufferCopyMacros {
extern "C" int BSsprintf_char_uint64(char* buffer, uint64_t size, const char* format, ...);
extern "C" uint32_t BSMeshCombinerComputeShader_Threads2ExponentS;
extern "C" char BSMeshCombinerComputeShader_ThreadsPerGroupDefinitionS[];
extern "C" const char str_u[];
extern "C" const char str_empty[];

struct Cls {
    const char* unk00;
    char* unk08;
    const char* unk10;
    const char* unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" void BSMeshCombinerComputeShader_PrepareMergeInstancedVertexBufferCopyMacros(uint32_t aTechnique, Cls* apMacros)
{
    apMacros->unk00 = "GROUP_DIM_X";
    uint32_t shift = BSMeshCombinerComputeShader_Threads2ExponentS;
    uint32_t value = 1U << shift;
    char* buffer = BSMeshCombinerComputeShader_ThreadsPerGroupDefinitionS;
    BSsprintf_char_uint64(buffer, 0xa, str_u, value);
    apMacros->unk08 = buffer;
    if (aTechnique != 0) {
        apMacros->unk10 = nullptr;
        apMacros->unk18 = nullptr;
    } else {
        apMacros->unk10 = "ADD_COLOR_ATTRIBUTE";
        apMacros->unk18 = str_empty;
    }
    apMacros->unk20 = 0;
    apMacros->unk28 = 0;
}
}   // namespace ns_BSMeshCombinerComputeShader_PrepareMergeInstancedVertexBufferCopyMacros
