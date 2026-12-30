#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/NiQuaternion.h"
#include "types/NiQuatTransform.h"

// CopyMembers: NiBlendAccumTransformInterpolator::CopyMembers  // src: PDB 1.10.155

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

void NiBlendInterpolator_CopyMembers(void* thisObj, void* destObj, void* cloning);
void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* initState);
void* MemoryManager_Allocate(void* cbuffer, size_t size, unsigned int alignment, bool clear);
void NiBlendAccumTransformInterpolator_AccumArrayItem_ctor(void* item);
void NiBlendAccumTransformInterpolator_AccumArrayItem_operator_assign(void* destItem, const void* srcItem);

inline void* operator new[](size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2u)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0u, false);
}




struct AccumArrayItem
{
    unsigned char unused[0x80];
};

struct NiBlendAccumTransformInterpolator
{
    unsigned char pad0[0x19];
    unsigned char m_ucArraySize;
    unsigned char pad1[0x2e];
    NiQuatTransform m_kAccumulatedTransformValue;
    AccumArrayItem* m_pkAccumArray;

    void CopyMembers(NiBlendAccumTransformInterpolator* destObj, void* cloning);
};

void NiBlendAccumTransformInterpolator::CopyMembers(
    NiBlendAccumTransformInterpolator* pkDest, void* kCloning)
{
    NiBlendInterpolator_CopyMembers(this, pkDest, kCloning);

    int arraySize = m_ucArraySize;
    AccumArrayItem* newArray = new AccumArrayItem[arraySize];

    if (newArray)
    {
        AccumArrayItem* item = newArray;
        for (int i = arraySize - 1; i >= 0; --i)
            NiBlendAccumTransformInterpolator_AccumArrayItem_ctor(item++);
    }
    else
    {
        newArray = nullptr;
    }
    pkDest->m_pkAccumArray = newArray;

    for (unsigned char i = 0; i < m_ucArraySize; ++i)
        NiBlendAccumTransformInterpolator_AccumArrayItem_operator_assign(&pkDest->m_pkAccumArray[i], &m_pkAccumArray[i]);

    NiQuatTransform& src = m_kAccumulatedTransformValue;
    NiQuatTransform& dst = pkDest->m_kAccumulatedTransformValue;
    dst.m_kTranslate.x = src.m_kTranslate.x;
    dst.m_kTranslate.y = src.m_kTranslate.y;
    dst.m_kTranslate.z = src.m_kTranslate.z;
    dst.m_kRotate.w = src.m_kRotate.w;
    dst.m_kRotate.x = src.m_kRotate.x;
    dst.m_kRotate.y = src.m_kRotate.y;
    dst.m_kRotate.z = src.m_kRotate.z;
    dst.m_fScale = src.m_fScale;
}
