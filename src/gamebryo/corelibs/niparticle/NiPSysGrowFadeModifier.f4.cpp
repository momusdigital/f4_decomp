// Functions of gamebryo/corelibs/niparticle/NiPSysGrowFadeModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include <new>

// @f4 0x141c738c0  gamebryo/corelibs/niparticle/NiPSysGrowFadeModifier.cpp:95
namespace ns_NiPSysGrowFadeModifier_CreateClone {
extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;void MemoryManager_UpdateInitState(MemoryManager*,int*);
extern __declspec(thread) unsigned int etMemContextS;
struct TagScope {unsigned old;TagScope(unsigned tag):old(etMemContextS){etMemContextS=tag;}~TagScope(){etMemContextS=old;}};
struct Clone;
struct UnknownBase_NiPSysModifier_ctor {virtual void slot0();
int field8;
int fieldc;
int field10;
int field14;
int field18;
int field1c;
int field20;
int field24;
int field28;
int field2c;
UnknownBase_NiPSysModifier_ctor() throw();void NiPSysModifier_CopyMembers(UnknownBase_NiPSysModifier_ctor*,Clone*);};
struct NiPSysGrowFadeModifier: UnknownBase_NiPSysModifier_ctor {virtual void slot0();float a;short b;float c;short d;float e;
 NiPSysGrowFadeModifier() throw():a(0),b(0),c(0),d(0),e(0){}
 UnknownBase_NiPSysModifier_ctor* CreateClone(Clone*);
};
UnknownBase_NiPSysModifier_ctor* NiPSysGrowFadeModifier::CreateClone(Clone* kCloning){
 TagScope scope(0x3e);
 if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);
 void* memory=MemoryManager_Instance_cbuffer.Allocate(sizeof(NiPSysGrowFadeModifier),0,false);
 NiPSysGrowFadeModifier* p=memory?new(memory)NiPSysGrowFadeModifier:0;
 NiPSysModifier_CopyMembers(p,kCloning);
 p->a=a;p->b=b;p->c=c;p->d=d;p->e=e;
 return p;
}
}   // namespace ns_NiPSysGrowFadeModifier_CreateClone

// @f4 0x141c73c40  gamebryo/corelibs/niparticle/NiPSysGrowFadeModifier.cpp:117
namespace ns_NiPSysGrowFadeModifier_CreateObject {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
// src: RTTI
class NiPSysModifier : public NiObject {
protected:
    // NiPSysModifier::NiPSysModifier  // src: PC_PDB_2019 0x141c65180
    NiPSysModifier();
    uint8_t pad010[0x20];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiPSysGrowFadeModifier : public NiPSysModifier {
public:
    NiPSysGrowFadeModifier() : m_fGrowTime(0), m_usGrowGeneration(0), m_fFadeTime(0), m_usFadeGeneration(0), m_fBaseScale(0.0f) {}
    static NiObject* CreateObject();

    uint32_t m_fGrowTime;  // src: reasoned (+0x30)
    uint16_t m_usGrowGeneration;  // src: reasoned (+0x34)
    uint8_t unk036;  // src: reasoned (not set by the constructor)
    uint8_t unk037;  // src: reasoned (not set by the constructor)
    uint32_t m_fFadeTime;  // src: reasoned (+0x38)
    uint16_t m_usFadeGeneration;  // src: reasoned (+0x3c)
    uint8_t unk03e;  // src: reasoned (not set by the constructor)
    uint8_t unk03f;  // src: reasoned (not set by the constructor)
    float m_fBaseScale;  // src: reasoned (+0x40)
    uint32_t unk044;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c73c40
NiObject* NiPSysGrowFadeModifier::CreateObject()
{
    MemoryContextScope context(0x3E);
    void* memory = GetMemoryManager().MemoryManager_Allocate(sizeof(NiPSysGrowFadeModifier), 0, false);
    if (memory) {
        return new (memory) NiPSysGrowFadeModifier;
    }
    return 0;
}
}   // namespace ns_NiPSysGrowFadeModifier_CreateObject

// @f4 0x141c73d00  gamebryo/corelibs/niparticle/NiPSysGrowFadeModifier.cpp:31
struct Object;

class BSFixedString
{
public:
	BSFixedString(const char*);
	~BSFixedString();

	void* data;
};

struct Object
{
	void** pVtable;
	char pad08[0x28];
	float f30;
	unsigned short u34;
	char pad36[0x2];
	float f38;
	unsigned short u3c;
	char pad3e[0x2];
	float f40;
};

extern void* NiPSysGrowFadeModifier_vftable[];
void NiPSysModifier_ctor_BSFixedString(Object*, const BSFixedString&, unsigned int);

Object* NiPSysGrowFadeModifier_ctor_char(Object* apThis, const char* apArg1, float afArg2, unsigned short auiArg3, float afArg4, unsigned short auiArg5, float afArg6)
{
	NiPSysModifier_ctor_BSFixedString(apThis, BSFixedString(apArg1), 0xbb8);
	apThis->u34 = (unsigned short)((unsigned short)auiArg3);
	apThis->f30 = afArg2;
	apThis->f38 = afArg4;
	apThis->pVtable = NiPSysGrowFadeModifier_vftable;
	apThis->f40 = afArg6;
	apThis->u3c = (unsigned short)((unsigned short)auiArg5);
	return apThis;
}
