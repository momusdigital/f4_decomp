// Functions of Scaleform/gfx/GFx_ZlibSupport in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <string.h>
#include <new>
#include "BSFixedString.h"

// @f4 0x1422e5680  Scaleform/gfx/GFx_ZlibSupport.cpp:35
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
    class File
    {
    };

    namespace GFx
    {
        class ZLibFile : public Scaleform::File
        {
        public:
            ZLibFile(Scaleform::File* file);
        };

        class ZlibSupport
        {
        };
    }
}

class MemoryHeap
{
public:
    virtual void unknown000();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unknown048();
    virtual void unknown050();
    virtual void Realloc();
    virtual void Free();
    virtual void unknown068();
    virtual void* unknown070(void* object, uint32_t size, uint32_t* flags);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

Scaleform::File* Scaleform_GFx_ZlibSupport_CreateZlibFile(Scaleform::GFx::ZlibSupport* object, Scaleform::File* in)
{
    uint32_t flags = 2;
    void* memory = Scaleform_Memory_pGlobalHeap->unknown070(object, 0x18, &flags);
    if (memory != nullptr)
        return new (memory) Scaleform::GFx::ZLibFile(in);
    return nullptr;
}
