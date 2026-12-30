// Functions of bsshader/BSPSysSimpleColorModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "shared/NiColorA.h"
#include "types/NiCloningProcess.h"

// @f4 0x1428c6b10  bsshader/BSPSysSimpleColorModifier.cpp:260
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



class NiPSysModifier : public NiObject
{
public:
    void CopyMembers(NiPSysModifier* clone, NiCloningProcess& kCloning);

protected:
    __declspec(nothrow) NiPSysModifier();

    unsigned char m_padding[0x30 - 0x10];
};

class BSPSysSimpleColorModifier : public NiPSysModifier
{
public:
    __declspec(nothrow) BSPSysSimpleColorModifier()
        : kColor1(), kColor2(), kColor3(),
          fFadeInPct(0), fFadeOutPct(0), fColor1EndPct(0),
          fColor2StartPct(0), fColor2EndPct(0), fColor3StartPct(0),
          bSetupSystem(false) {}

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(BSPSysSimpleColorModifier* clone, NiCloningProcess& kCloning);

private:
    NiColorA kColor1;
    NiColorA kColor2;
    NiColorA kColor3;
    float fFadeInPct;
    float fFadeOutPct;
    float fColor1EndPct;
    float fColor2StartPct;
    float fColor2EndPct;
    float fColor3StartPct;
    bool bSetupSystem;
    unsigned char m_padding[7];
};

// src: PC_PDB_2019 0x1428c6b10
NiObject* BSPSysSimpleColorModifier::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kSubTex);
    BSPSysSimpleColorModifier* clone = new BSPSysSimpleColorModifier;
    CopyMembers(clone, kCloning);
    return clone;
}
