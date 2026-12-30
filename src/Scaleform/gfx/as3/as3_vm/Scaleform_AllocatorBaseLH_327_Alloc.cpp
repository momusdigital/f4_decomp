#include "f4_common.h"
// src: PC_PDB_2019 0x14207fe20

namespace Scaleform
{
    struct MemAllocInfo
    {
        int Type;      // +0x00
        int Unk04;     // +0x04
        int Unk08;     // +0x08
        int Unk0C;     // +0x0C
    };

    class MemAllocator
    {
    public:
        virtual void* p00();
        virtual void* p01();
        virtual void* p02();
        virtual void* p03();
        virtual void* p04();
        virtual void* p05();
        virtual void* p06();
        virtual void* p07();
        virtual void* p08();
        virtual void* p09();
        virtual void* p10();
        virtual void* p11();
        virtual void* p12();
        virtual void* p13();
        virtual void* Alloc(void const* pheapAddr, unsigned __int64 size, MemAllocInfo* pInfo);
    };

    template <int STAT>
    class AllocatorBaseLH
    {
    public:
        static void* Alloc(void const* pheapAddr, unsigned __int64 size, char const* __formal, unsigned int);
    };
}

extern Scaleform::MemAllocator* Scaleform_Memory_pGlobalHeap;

template <>
void* Scaleform::AllocatorBaseLH<327>::Alloc(void const* pheapAddr, unsigned __int64 size, char const*, unsigned int)
{
    MemAllocInfo info;
    info.Type = 327;
    return Scaleform_Memory_pGlobalHeap->Alloc(pheapAddr, size, &info);
}
