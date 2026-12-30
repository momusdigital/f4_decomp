// Functions of Havok/cloth/cloth/buffer/staticshadow/hclStaticShadowBufferDefinition in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141f8b8a0  Havok/cloth/cloth/buffer/staticshadow/hclStaticShadowBufferDefinition.cpp:14
struct hclStaticShadowBufferDefinition
{
	void** pVtable;
	char pad08[0x10];
	volatile unsigned int u18;
	char pad1c[0x2c];
	volatile unsigned __int64 u48;
	volatile unsigned int u50;
	volatile unsigned int u54;
	volatile unsigned __int64 u58;
	volatile unsigned int u60;
	volatile unsigned int u64;
	volatile unsigned __int64 u68;
	volatile unsigned int u70;
	volatile unsigned int u74;
	volatile unsigned __int64 u78;
	volatile unsigned int u80;
	volatile unsigned int u84;
	volatile unsigned __int64 u88;
	volatile unsigned int u90;
	volatile unsigned int u94;
};
extern void* hclStaticShadowBufferDefinition_vftable[];
void hclBufferDefinition_ctor(hclStaticShadowBufferDefinition* apThis);

hclStaticShadowBufferDefinition* hclStaticShadowBufferDefinition_ctor(hclStaticShadowBufferDefinition* apThis)
{
	hclBufferDefinition_ctor(apThis);
	apThis->pVtable = hclStaticShadowBufferDefinition_vftable;
	apThis->u54 = 0x80000000;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u58 = 0;
	apThis->u60 = 0;
	apThis->u64 = 0x80000000;
	apThis->u68 = 0;
	apThis->u70 = 0;
	apThis->u74 = 0x80000000;
	apThis->u78 = 0;
	apThis->u80 = 0;
	apThis->u84 = 0x80000000;
	apThis->u88 = 0;
	apThis->u90 = 0;
	apThis->u94 = 0x80000000;
	apThis->u18 = 8;
	return apThis;
}

// @f4 0x141f8b930  Havok/cloth/cloth/buffer/staticshadow/hclStaticShadowBufferDefinition.cpp:19
void hclBufferDefinition_checkBufferValidity(void*, void*);

void* hclStaticShadowBufferDefinition_checkBufferValidity(void* apArg1, void* apArg2)
{
    hclBufferDefinition_checkBufferValidity(apArg1, apArg2);
    return apArg2;
}
