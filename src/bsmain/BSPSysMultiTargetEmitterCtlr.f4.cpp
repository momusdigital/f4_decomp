// Functions of bsmain/BSPSysMultiTargetEmitterCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <new>
#include "BSTArray.h"
#include "NiObject.h"
#include "types/BSMasterParticleSystem.h"

// @f4 0x141ce50f0  bsmain/BSPSysMultiTargetEmitterCtlr.cpp:310
namespace ns_BSPSysMultiTargetEmitterCtlr_CreateClone {
extern __declspec(thread) int etMemContextS;
struct Context { int previous;Context(int value):previous(etMemContextS){etMemContextS=value;}~Context(){etMemContextS=previous;} };

extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;

extern void* BSPSysMultiTargetEmitterCtlr_vftable[];
struct Base_NiPSysEmitterCtlr_ctor{void** vtable;char rest[0x78];Base_NiPSysEmitterCtlr_ctor();};
struct BSPSysMultiTargetEmitterCtlr:Base_NiPSysEmitterCtlr_ctor {void* pointer;unsigned short flags;BSPSysMultiTargetEmitterCtlr(){vtable=BSPSysMultiTargetEmitterCtlr_vftable;pointer=0;flags=0;}static void* operator new(size_t size){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(size,0,false);}void NiPSysEmitterCtlr_CopyMembers(BSPSysMultiTargetEmitterCtlr*,void*);BSPSysMultiTargetEmitterCtlr* BSPSysMultiTargetEmitterCtlr_CreateClone(void*);};
BSPSysMultiTargetEmitterCtlr* BSPSysMultiTargetEmitterCtlr::BSPSysMultiTargetEmitterCtlr_CreateClone(void* kCloning){Context context(0x3b);BSPSysMultiTargetEmitterCtlr* result=new BSPSysMultiTargetEmitterCtlr;NiPSysEmitterCtlr_CopyMembers(result,kCloning);result->flags=flags;return result;}
}   // namespace ns_BSPSysMultiTargetEmitterCtlr_CreateClone

// @f4 0x141ce53a0  bsmain/BSPSysMultiTargetEmitterCtlr.cpp:338
namespace ns_BSPSysMultiTargetEmitterCtlr_CreateObject {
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
class NiPSysEmitterCtlr : public NiObject {
protected:
    // NiPSysEmitterCtlr::NiPSysEmitterCtlr  // src: PC_PDB_2019 0x141c5e270
    NiPSysEmitterCtlr();
    uint8_t pad010[0x70];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class BSPSysMultiTargetEmitterCtlr : public NiPSysEmitterCtlr {
public:
    BSPSysMultiTargetEmitterCtlr() : pMasterParticleSystem(0), usMaxFullEmitters(0) {}
    static NiObject* CreateObject();

    BSMasterParticleSystem* pMasterParticleSystem;  // src: reasoned (+0x80)
    uint16_t usMaxFullEmitters;  // src: reasoned (+0x88)
    uint8_t unk08a;  // src: reasoned (not set by the constructor)
    uint8_t unk08b;  // src: reasoned (not set by the constructor)
    uint32_t unk08c;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141ce53a0
NiObject* BSPSysMultiTargetEmitterCtlr::CreateObject()
{
    MemoryContextScope context(0x3B);
    void* memory = GetMemoryManager().MemoryManager_Allocate(sizeof(BSPSysMultiTargetEmitterCtlr), 0, false);
    if (memory) {
        return new (memory) BSPSysMultiTargetEmitterCtlr;
    }
    return 0;
}
}   // namespace ns_BSPSysMultiTargetEmitterCtlr_CreateObject

// @f4 0x141ce5840  bsmain/BSPSysMultiTargetEmitterCtlr.cpp:223
extern unsigned short BSPSysMultiTargetEmitterCtlr_usMaxParticlesPerEmitterS;extern void* BSTArrayBase_IAllocatorFunctor_vftable[];
class BSScrapArrayAllocator{public:void* arena;float* data;unsigned capacity;BSScrapArrayAllocator():arena(0),data(0),capacity(0){}void Deallocate();};
void BSTArrayBase_ctor(BSTArrayBase*);void BSTArrayBase_dtor(BSTArrayBase*);void BSTArrayBase_InitialReserve(BSTArrayBase*,BSTArrayBase::IAllocatorFunctor&,unsigned,unsigned);
struct ArrayCount:BSTArrayBase{ArrayCount(){BSTArrayBase_ctor(this);}~ArrayCount(){BSTArrayBase_dtor(this);}void Clear(){size=0;}};
struct Times:BSScrapArrayAllocator,ArrayCount{Times(){}~Times(){if(data){Deallocate();Clear();}}void Reserve(unsigned n){BSTArrayAllocatorFunctor<BSScrapArrayAllocator> f(this);BSTArrayBase_InitialReserve(this,f,n,4);}void Add(float v){BSTArrayAllocatorFunctor<BSScrapArrayAllocator> f(this);unsigned i=AddUninitialized(f,capacity,4);*reinterpret_cast<void***>(&f)=BSTArrayBase_IAllocatorFunctor_vftable;new(data+i) float(v);}};
struct System {virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual void v22();virtual void v23();virtual void v24();virtual void v25();virtual void v26();virtual void v27();virtual void v28();virtual void v29();virtual void v30();virtual void v31();virtual void v32();virtual void v33();virtual void v34();virtual void v35();virtual void v36();virtual void v37();virtual void v38();virtual void v39();virtual void v40();virtual void v41();virtual void v42();virtual void v43();virtual void v44();virtual void v45();virtual void v46();virtual void v47();virtual void v48();virtual void SetCurrent(void*);void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;unsigned f68;float time;void* current;};struct Emitter{void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;void* p78;void* p80;void* p88;void* p90;void* p98;void* pa0;void* pa8;void* pb0;void* pb8;void* pc0;void* pc8;void* pd0;void* pd8;void* pe0;void* pe8;void* pf0;void* pf8;void* p100;void* p108;void* p110;void* p118;void* p120;void* p128;void* p130;void* p138;void* p140;void* p148;void* p150;void* p158;void* p160;void* p168;void* p170;unsigned short count;unsigned short GetCount()const{return count;}void BSMasterParticleSystem_EmitParticles(System*,float,unsigned,float*,unsigned);};struct Controller{void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;System* system;void* p60;void* p68;void* p70;void* p78;Emitter* emitter;unsigned short maxCount;void BSPSysMultiTargetEmitterCtlr_EmitParticles(float,float,float,float,float,float);};
void Controller::BSPSysMultiTargetEmitterCtlr_EmitParticles(float now,float start,float end,float emitStart,float emitEnd,float rate){
 if(!emitter||!(rate>0)||emitStart>=emitEnd||!(start>emitStart)||end>=emitEnd)return;{float duration=start;if(start>emitEnd)duration=emitEnd;duration-=emitStart;float elapsed=0;if(end>=emitStart)elapsed=end-emitStart;
 if(emitter->GetCount()){unsigned previous=(unsigned)(rate*elapsed);unsigned added=(unsigned)(rate*duration)-previous;if(added){unsigned available=emitter->count;unsigned a=maxCount*added,b=available*added;unsigned total=a<b?a:b;unsigned steps=total/available;if(steps>BSPSysMultiTargetEmitterCtlr_usMaxParticlesPerEmitterS)steps=BSPSysMultiTargetEmitterCtlr_usMaxParticlesPerEmitterS;if(!steps)steps=1;float interval=1.0f/rate;Times times;times.Reserve(steps);for(unsigned i=0;i<steps;++i){++previous;times.Add(duration-previous*interval);}System* ps=system;void* saved=ps->current;float savedTime=ps->time;emitter->BSMasterParticleSystem_EmitParticles(ps,now,steps,times.data,maxCount);ps->SetCurrent(saved);ps->time=savedTime;}}}}
