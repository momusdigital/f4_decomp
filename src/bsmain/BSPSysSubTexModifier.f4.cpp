// Functions of bsmain/BSPSysSubTexModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "NiRefObject.h"
#include "MemoryManager.h"

// @f4 0x141cfda20  bsmain/BSPSysSubTexModifier.cpp:99
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


enum MEM_CONTEXT : int
{
    kSubTex = 0x3b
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
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory);
};

class NiCloningProcess;

class NiPSysModifier : public NiObject
{
public:
    void CopyMembers(NiPSysModifier* clone, NiCloningProcess& kCloning);

protected:
    __declspec(nothrow) NiPSysModifier();

    unsigned char m_padding[0x30 - 0x10];
};

class BSPSysSubTexModifier : public NiPSysModifier
{
public:
    __declspec(nothrow) BSPSysSubTexModifier() {}

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    float fStartFrame;
    float fStartFrameFudge;
    float fEndFrame;
    float fLoopStartFrame;
    float fLoopStartFrameFudge;
    float fFrameCount;
    float fFrameCountFudge;
};

// src: PC_PDB_2019 0x141cfda20
NiObject* BSPSysSubTexModifier::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kSubTex);
    BSPSysSubTexModifier* clone = new BSPSysSubTexModifier;
    NiPSysModifier::CopyMembers(clone, kCloning);
    clone->fStartFrame = fStartFrame;
    clone->fStartFrameFudge = fStartFrameFudge;
    clone->fEndFrame = fEndFrame;
    clone->fLoopStartFrame = fLoopStartFrame;
    clone->fLoopStartFrameFudge = fLoopStartFrameFudge;
    clone->fFrameCount = fFrameCount;
    clone->fFrameCountFudge = fFrameCountFudge;
    return clone;
}
