// Functions of gamebryo/corelibs/nimain/BSLines in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "types/NiCloningProcess.h"

// @f4 0x142976510  gamebryo/corelibs/nimain/BSLines.cpp:49
namespace ns_BSLines_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


enum MEM_CONTEXT : int
{
    kCamera = 0x3b
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0x10, true);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, true);
    }
};


class BSGeometry : public NiObject
{
public:
    __declspec(nothrow) BSGeometry();

protected:
    unsigned char m_padding[344 - 16];
    unsigned char ucType;

private:
    unsigned char m_tail[352 - 345];
};

class BSLines : public BSGeometry
{
public:
    BSLines() : usLineCount(0), usVertexCount(0)
    {
        ucType = 0xc;
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(BSLines* clone, NiCloningProcess& kCloning);

private:
    unsigned short usLineCount;
    unsigned short usVertexCount;
    unsigned char m_padding[12];
};

static_assert(sizeof(BSLines) == 368, "layout");

// src: PC_PDB_2019 0x142976510
NiObject* BSLines::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kCamera);
    BSLines* clone = new BSLines;
    CopyMembers(clone, kCloning);
    return clone;
}
}   // namespace ns_BSLines_CreateClone
