// Functions of gamebryo/corelibs/nianimation/NiBSplineCompColorInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <new>
#include <cfloat>
#include "types/NiCloningProcess.h"
#include "types/NiBSplineData.h"
#include "types/NiBSplineBasisData.h"

// @f4 0x141c36ab0  gamebryo/corelibs/nianimation/NiBSplineCompColorInterpolator.cpp:128
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};


extern __declspec(thread) unsigned int etMemContextS;
class MemoryContext {
public:
    explicit MemoryContext(unsigned int current) : previous(etMemContextS) { etMemContextS = current; }
    ~MemoryContext() { etMemContextS = previous; }
private:
    unsigned int previous;
};

class NiBSplineColorInterpolator : public NiObject {
public:
    NiBSplineColorInterpolator(NiBSplineData*, unsigned int, NiBSplineBasisData*);
public:
    void CopyMembers(NiBSplineColorInterpolator* clone, NiCloningProcess& process);
    unsigned char baseState[72-sizeof(NiObject)];
};
class NiBSplineCompColorInterpolator : public NiBSplineColorInterpolator {
public:
    NiBSplineCompColorInterpolator() : NiBSplineColorInterpolator(nullptr, 0xffff, nullptr) {
        for (int i = 0; i < 2; ++i) {
            m_afCompScalars[i] = FLT_MAX;
        }
     }
    virtual ~NiBSplineCompColorInterpolator();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    static void* operator new(size_t n) { return MemoryManager::GetSingleton()->Allocate(n,0,false); }
    float m_afCompScalars[2];
};
static_assert(sizeof(NiBSplineCompColorInterpolator) == 80, "class layout");
// src: PC_PDB_2019 0x141c36ab0
NiObject* NiBSplineCompColorInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContext context(116);
    NiBSplineCompColorInterpolator* clone = new NiBSplineCompColorInterpolator;
    CopyMembers(clone,kCloning);
    clone->m_afCompScalars[0] = m_afCompScalars[0];
    clone->m_afCompScalars[1] = m_afCompScalars[1];
    return clone;
}
