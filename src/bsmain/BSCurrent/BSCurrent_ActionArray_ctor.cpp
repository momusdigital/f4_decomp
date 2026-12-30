#include "f4_common.h"
#include <intrin.h>

extern uint32_t BSCurrent_Action_Size;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(void* pool, int* initFlag) throw();
extern void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned) throw();
extern "C" __declspec(dllimport) errno_t __stdcall memcpy_s(void* destination, size_t numberOfElements, const void* source, size_t count);

namespace BSCurrent {

class ActionArray {
public:
    ActionArray(__m128* apBuffer, unsigned int auiSize);

    __m128* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiEffectiveSize;
    unsigned int uiCount;
};

// src: PC_PDB_2019 0x141ca9900
ActionArray::ActionArray(__m128* apBuffer, unsigned int auiSize)
{
    pBuffer = nullptr;

    unsigned int bufferSize = BSCurrent_Action_Size;
    bufferSize += auiSize;

    uiEffectiveSize = auiSize;
    uiCount = 0;
    uiBufferSize = bufferSize;

    unsigned int copyBytes = auiSize << 4;
    bufferSize <<= 4;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    pBuffer = (__m128*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, bufferSize, 16, true);
    memcpy_s(pBuffer, bufferSize, apBuffer, copyBytes);

    __m128* current = pBuffer;
    while (current)
    {
        ++uiCount;

        float actionValue = *(float*)((uint8_t*)current + 0x2c);
        int actionIndex = (int&)actionValue;
        __m128* next = current + (&BSCurrent_Action_Size)[actionIndex];
        __m128* limit = pBuffer + uiEffectiveSize;

        current = next < limit ? next : nullptr;
    }
}

}
