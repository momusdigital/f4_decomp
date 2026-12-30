#include "f4_common.h"
#include <intrin.h>

extern "C"
{
    extern "C" unsigned char cbuffer_1136[0x40];
    extern "C" unsigned char MemoryManager_Instance_minus_10[0x40];
    extern "C" unsigned char vBS2HkScaleSC_m128_f32_2_TESIdleManager[0x20];
    void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apInitState);
    void* MemoryManager_Allocate(char* apBuffer, unsigned long long auiSize, unsigned int auiAlign, bool abUnknown);
}

struct AVWeightPairPoolNode;
extern __declspec(thread) AVWeightPairPoolNode* pthreadLocal;
extern __declspec(thread) unsigned int etMemContextS;

namespace NPCAutoCalc
{
    class AVWeightPair
    {
    public:
        AVWeightPair() : unk00(0), pad08(0), unk10(0), unk18(0) {}

        unsigned long long unk00;
        unsigned int pad08;
        unsigned long long unk10;
        unsigned long long unk18;
    };

    class AVWeightPairPool
    {
    public:
        AVWeightPairPool() : healthPair(), actionPointsPair(), staminaPair() {}

        AVWeightPair healthPair;
        AVWeightPair actionPointsPair;
        AVWeightPair staminaPair;
    };

    AVWeightPairPool* GetAVWeightPairPool();
}

struct AVWeightPairPoolNode
{
    AVWeightPairPoolNode();

    AVWeightPairPoolNode* pNext;
    NPCAutoCalc::AVWeightPairPool pool;
};

inline AVWeightPairPoolNode::AVWeightPairPoolNode() : pNext(0), pool()
{
}

inline void* operator new(size_t auiSize)
{
    if (*(unsigned int*)(cbuffer_1136 + 0x10) != 2)
        MemoryManager_UpdateInitState((char*)(MemoryManager_Instance_minus_10 + 0x10), &*(unsigned int*)(cbuffer_1136 + 0x10));
    return MemoryManager_Allocate((char*)(MemoryManager_Instance_minus_10 + 0x10), auiSize, 0, false);
}

class MemoryContext
{
public:
    MemoryContext() : m_uiPrevious(etMemContextS)
    {
        etMemContextS = 101;
    }

    ~MemoryContext() { etMemContextS = m_uiPrevious; }

private:
    unsigned int m_uiPrevious;
};

// Q14: statement order, temporaries and loop/condition forms in this function were chosen to reproduce the original code.
// src: PC_PDB_2019 0x1405c19f0
NPCAutoCalc::AVWeightPairPool* NPCAutoCalc::GetAVWeightPairPool()
{
    NPCAutoCalc::AVWeightPairPool * pResult = 0;
    if (!pthreadLocal)
    {
        MemoryContext context;
        AVWeightPairPoolNode * pNode = new AVWeightPairPoolNode;
        AVWeightPairPoolNode * pHead =(AVWeightPairPoolNode *) *(void * *)(vBS2HkScaleSC_m128_f32_2_TESIdleManager + 0x10);
        pthreadLocal = pNode;
        AVWeightPairPoolNode * pPrevious;
        do
        {
            pPrevious = pHead;
            pNode = pthreadLocal;
            pNode->pNext = pPrevious;
            pHead =(AVWeightPairPoolNode *) _InterlockedCompareExchange64((__int64 *)(vBS2HkScaleSC_m128_f32_2_TESIdleManager + 0x10),(__int64) pthreadLocal,(__int64) pPrevious);
        }
        while (pHead != pPrevious);
    }
    AVWeightPairPoolNode * pNode =pthreadLocal;
    if (pNode)
    {
        pResult = & pNode->pool;
    }
    return pResult;
}
