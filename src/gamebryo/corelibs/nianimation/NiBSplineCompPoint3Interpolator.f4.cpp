// Functions of gamebryo/corelibs/nianimation/NiBSplineCompPoint3Interpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <float.h>
#include <new>
#include <cfloat>
#include "NiPoint3.h"
#include "Setting.h"
#include "NiObject.h"
#include "types/NiCloningProcess.h"
#include "types/NiBSplineData.h"
#include "types/NiBSplineBasisData.h"

// @f4 0x141c376a0  gamebryo/corelibs/nianimation/NiBSplineCompPoint3Interpolator.cpp:127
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

class NiBSplinePoint3Interpolator : public NiObject {
public:
    NiBSplinePoint3Interpolator(NiBSplineData*, unsigned int, NiBSplineBasisData*);
public:
    void CopyMembers(NiBSplinePoint3Interpolator* clone, NiCloningProcess& process);
    unsigned char baseState[64-sizeof(NiObject)];
};
class NiBSplineCompPoint3Interpolator : public NiBSplinePoint3Interpolator {
public:
    NiBSplineCompPoint3Interpolator() : NiBSplinePoint3Interpolator(nullptr, 0xffff, nullptr) {
        for (int i = 0; i < 2; ++i) {
            m_afCompScalars[i] = FLT_MAX;
        }
     }
    virtual ~NiBSplineCompPoint3Interpolator();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    static void* operator new(size_t n) { return MemoryManager::GetSingleton()->Allocate(n,0,false); }
    float m_afCompScalars[2];
};
static_assert(sizeof(NiBSplineCompPoint3Interpolator) == 72, "class layout");
// src: PC_PDB_2019 0x141c376a0
NiObject* NiBSplineCompPoint3Interpolator::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContext context(116);
    NiBSplineCompPoint3Interpolator* clone = new NiBSplineCompPoint3Interpolator;
    CopyMembers(clone,kCloning);
    clone->m_afCompScalars[0] = m_afCompScalars[0];
    clone->m_afCompScalars[1] = m_afCompScalars[1];
    return clone;
}
