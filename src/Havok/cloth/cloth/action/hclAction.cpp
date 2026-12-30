// Functions of Havok/cloth/cloth/action/hclAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "enums/hclActionSpuDispatchId.h"

// @f4 0x141f89d90  Havok/cloth/cloth/action/hclAction.cpp:13
struct hclAction
{
	void** pVtable;
	unsigned int m_memSizeAndRefCount;
};
extern void* hclAction_vftable[];

hclAction* hclAction_ctor(hclAction* apThis)
{
	apThis->m_memSizeAndRefCount = 0xffff0001;
	apThis->pVtable = hclAction_vftable;
	return apThis;
}

// @f4 0x141f89db0  Havok/cloth/cloth/action/hclAction.cpp:18
class hclAction;

int hclAction_getSpuDispatchId(const hclAction*)
{
    return HCL_SPU_ACTION_NOT_IMPLEMENTED;
}

// @f4 0x141f89dc0  Havok/cloth/cloth/action/hclAction.cpp:23
unsigned char* hclAction_isActive(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
