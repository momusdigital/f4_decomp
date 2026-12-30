// Functions of gamebryo/corelibs/nimain/NiDirectionalLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include "NiRefObject.h"

// @f4 0x141bc2ae0  gamebryo/corelibs/nimain/NiDirectionalLight.cpp:39
namespace ns_NiDirectionalLight_CreateClone {
// src: checked FO4 clone template; target RTTI identifies NiDirectionalLight. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct Clone;struct __declspec(align(16)) Ctor_NiLight_ctor{virtual ~Ctor_NiLight_ctor();void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;Ctor_NiLight_ctor();void NiLight_CopyMembers(Ctor_NiLight_ctor*,Clone*);};struct Point{float x,y,z;Point& operator=(const Point& p){x=p.x;y=p.y;z=p.z;return *this;}Point(){}Point(float a,float b,float c):x(a),y(b),z(c){}};
struct NiDirectionalLight:Ctor_NiLight_ctor{Point direction,other;NiDirectionalLight(){other=Point(0,0,0);direction=Point(1,0,0);}virtual ~NiDirectionalLight();NiDirectionalLight* CreateClone(Clone&);};
NiDirectionalLight* NiDirectionalLight::CreateClone(Clone& kCloning){Tag tag(0x3b);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void* memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(NiDirectionalLight),16,true);NiDirectionalLight* result=memory?new(memory)NiDirectionalLight:0;NiLight_CopyMembers(result,&kCloning);result->direction=direction;return result;}
}   // namespace ns_NiDirectionalLight_CreateClone

// @f4 0x141bc2ca0  gamebryo/corelibs/nimain/NiDirectionalLight.cpp:53
namespace ns_NiDirectionalLight_CreateObject {
class MemoryManager
{
public:
    static MemoryManager& GetSingleton();

    void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initState);
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

enum MEM_CONTEXT
{
    MC_DIRECTIONAL_LIGHT = 0x3b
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
    static void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0x10, true);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::GetSingleton().Deallocate(memory, true);
    }
};


class NiColor
{
public:
    NiColor(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f) : r(fR), g(fG), b(fB) {}

    float r, g, b;
};

class __declspec(align(16)) NiLight : public NiObject
{
public:
    NiLight();

    unsigned char unk10[0x160];
};

class NiDirectionalLight : public NiLight
{
public:
    static NiObject* CreateObject();
    virtual ~NiDirectionalLight();

protected:
    NiDirectionalLight();

    NiPoint3 m_kWorldDir;
    NiColor kEffectColor;
};

inline NiDirectionalLight::NiDirectionalLight()
{
    m_kWorldDir.x = 1.0f;
    m_kWorldDir.y = 0.0f;
    m_kWorldDir.z = 0.0f;
}

// src: PC_PDB_2019 0x141bc2ca0
NiObject* NiDirectionalLight::CreateObject()
{
    AutoMemContext context(MC_DIRECTIONAL_LIGHT);
    return new NiDirectionalLight;
}
}   // namespace ns_NiDirectionalLight_CreateObject
