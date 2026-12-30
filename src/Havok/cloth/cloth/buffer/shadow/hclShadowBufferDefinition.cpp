// Functions of Havok/cloth/cloth/buffer/shadow/hclShadowBufferDefinition in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141f89c80  Havok/cloth/cloth/buffer/shadow/hclShadowBufferDefinition.cpp:14
struct hclShadowBufferDefinition
{
	void** pVtable;
	char pad08[0x10];
	volatile unsigned int u18;
	char pad1c[0x2c];
	volatile unsigned __int64 u48;
	volatile unsigned int u50;
	volatile unsigned int u54;
	volatile unsigned int u58;
};
extern void* hclShadowBufferDefinition_vftable[];
void hclBufferDefinition_ctor(hclShadowBufferDefinition* apThis);

hclShadowBufferDefinition* hclShadowBufferDefinition_ctor(hclShadowBufferDefinition* apThis)
{
	hclBufferDefinition_ctor(apThis);
	apThis->pVtable = hclShadowBufferDefinition_vftable;
	apThis->u54 = 0x80000000;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u18 = 7;
	apThis->u58 = 0;
	return apThis;
}

// @f4 0x141f89cd0  Havok/cloth/cloth/buffer/shadow/hclShadowBufferDefinition.cpp:24
void hclBufferDefinition_checkBufferValidity(void*, void*);

void* hclShadowBufferDefinition_checkBufferValidity(void* apArg1, void* apArg2)
{
    hclBufferDefinition_checkBufferValidity(apArg1, apArg2);
    return apArg2;
}
