// Functions of Havok/cloth/cloth/buffer/scratchbuffer/hclScratchBufferDefinition in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141f898e0  Havok/cloth/cloth/buffer/scratchbuffer/hclScratchBufferDefinition.cpp:14
struct hclScratchBufferDefinition
{
	void** pVtable;
	char pad08[0x10];
	volatile unsigned int u18;
	char pad1c[0x2c];
	volatile unsigned __int64 u48;
	volatile unsigned int u50;
	volatile unsigned int u54;
	volatile unsigned short u58;
};
extern void* hclScratchBufferDefinition_vftable[];
void hclBufferDefinition_ctor(hclScratchBufferDefinition* apThis);

hclScratchBufferDefinition* hclScratchBufferDefinition_ctor(hclScratchBufferDefinition* apThis)
{
	hclBufferDefinition_ctor(apThis);
	apThis->pVtable = hclScratchBufferDefinition_vftable;
	apThis->u54 = 0x80000000;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u18 = 6;
	apThis->u58 = 0;
	return apThis;
}
