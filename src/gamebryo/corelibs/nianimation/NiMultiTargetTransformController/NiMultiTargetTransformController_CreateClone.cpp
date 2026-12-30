#include "f4_common.h"
#include "NiObject.h"
#include "MemoryManager.h"
#include "NiAVObject.h"
#include "types/NiCloningProcess.h"
#include "types/NiBlendTransformInterpolator.h"

// src: PC_PDB_2019 0x141c1c0e0 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, enumerators)

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


// src: PDB 1.10.155 (the game's global new over the memory manager, and its parameter)
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GB_ANIMATION = 0x74
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (the virtual destructor)
// src: PDB 1.10.155 (base, the protected constructor)
class NiInterpController : public NiObject
{
protected:
    NiInterpController();

    uint8_t unknown010[0x38];
};


// src: PDB 1.10.155 (base, members, the constructor, CreateClone, CopyMembers and their parameters)
class NiMultiTargetTransformController : public NiInterpController
{
public:
    NiMultiTargetTransformController() : m_pkBlendInterps(0), m_ppkTargets(0), m_usNumInterps(0) {}

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(NiMultiTargetTransformController* pkDest, NiCloningProcess& kCloning);

private:
    NiBlendTransformInterpolator* m_pkBlendInterps;
    NiAVObject** m_ppkTargets;
    unsigned short m_usNumInterps;
};

// A new controller with this one's members, made under the animation memory context.
NiObject* NiMultiTargetTransformController::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext memContext(MC_GB_ANIMATION, false, __FILE__, __LINE__);

    NiMultiTargetTransformController* pkObject = new NiMultiTargetTransformController;
    CopyMembers(pkObject, kCloning);
    return pkObject;
}
