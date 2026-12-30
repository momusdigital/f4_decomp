// Functions of gamebryo/corelibs/nianimation/NiBSplineColorInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <new>
#include <cfloat>
#include "types/NiBSplineData.h"
#include "types/NiBSplineBasisData.h"

// @f4 0x141c36310  gamebryo/corelibs/nianimation/NiBSplineColorInterpolator.cpp:142
namespace ns_NiBSplineColorInterpolator_CreateClone {
// src: checked FO4 clone template; target RTTI identifies NiBSplineColorInterpolator. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct Clone;struct Ctor_NiBSplineInterpolator_ctor{virtual ~Ctor_NiBSplineInterpolator_ctor();void* field8;void* field10;void* field18;void* field20;void* field28;Ctor_NiBSplineInterpolator_ctor(void*,void*);void NiBSplineInterpolator_CopyMembers(Ctor_NiBSplineInterpolator_ctor*,Clone*);};struct NiColorA{float r,g,b,a;NiColorA(float v):r(v),g(v),b(v),a(v){}NiColorA& operator=(const NiColorA& c){r=c.r;g=c.g;b=c.b;a=c.a;return *this;}};
struct NiBSplineColorInterpolator:Ctor_NiBSplineInterpolator_ctor{NiColorA color;unsigned handle;NiBSplineColorInterpolator():Ctor_NiBSplineInterpolator_ctor(0,0),color(0.f),handle(0xffff){}virtual ~NiBSplineColorInterpolator();NiBSplineColorInterpolator* CreateClone(Clone&);};
NiBSplineColorInterpolator* NiBSplineColorInterpolator::CreateClone(Clone& kCloning){Tag tag(0x74);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void* memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(NiBSplineColorInterpolator),0,false);NiBSplineColorInterpolator* result=memory?new(memory)NiBSplineColorInterpolator:0;NiBSplineInterpolator_CopyMembers(result,&kCloning);result->color=color;result->handle=handle;return result;}
}   // namespace ns_NiBSplineColorInterpolator_CreateClone

// @f4 0x141c365a0  gamebryo/corelibs/nianimation/NiBSplineColorInterpolator.cpp:158
namespace ns_NiBSplineColorInterpolator_CreateObject {
// MemoryManager singleton storage (cbuffer, initialized data) and its init fence (uiinitFence, bss).
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t etMemContextS;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};


class NiBSplineInterpolator : public NiObject {
protected:
    NiBSplineInterpolator(NiBSplineData* apData, NiBSplineBasisData* apBasisData);
    void* pUnknown10;
    void* pUnknown18;
    NiBSplineData* pUnknown20;
    NiBSplineBasisData* pUnknown28;
};

class NiColorA {
public:
    NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}
    float r, g, b, a;
};

class NiBSplineColorInterpolator : public NiBSplineInterpolator {
public:
    NiBSplineColorInterpolator() : NiBSplineInterpolator(0, 0), m_kColorACPHandle(0xFFFF) {}
    virtual ~NiBSplineColorInterpolator();
    static NiObject* CreateObject();

    NiColorA m_kColorAValue;
    unsigned int m_kColorACPHandle;
    unsigned int m_kBasisHandle;
};

// src: PC_PDB_2019 0x141c365a0
NiObject* NiBSplineColorInterpolator::CreateObject() {
    ScopedMemoryContext kContext(0x74);
    void* pMem = MemoryManager::GetSingleton().Allocate(sizeof(NiBSplineColorInterpolator), 0, false);
    return pMem ? new (pMem) NiBSplineColorInterpolator : 0;
}
}   // namespace ns_NiBSplineColorInterpolator_CreateObject
