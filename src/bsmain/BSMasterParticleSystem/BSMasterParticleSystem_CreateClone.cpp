#include "f4_common.h"
#include <intrin.h>
// src: PC_PDB_2019 0x141cf9cb0
extern __declspec(thread) int etMemContextS;
struct MemoryCategory{int old;MemoryCategory():old(etMemContextS){etMemContextS=0x3b;}~MemoryCategory(){etMemContextS=old;}};
extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void*MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
inline void*operator new(size_t n){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(n,16,true);}
class NiCloningProcess;
class NiObject{public:virtual void slot0();unsigned references;unsigned unk0c;void NiNode_CopyMembers(NiObject*,NiCloningProcess&);};
class NiTimeController;
class NiExtraDataContainer;
class NiNode;
class NiCollisionObject;
class BSMasterParticleSystem:public NiObject{public:
    void* m_kName_pData;
    NiTimeController* m_spControllers_m_pObject;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* unke0;
    void* unke8;
    void* unkf0;
    void* unkf8;
    NiCollisionObject* m_spCollisionObject_m_pObject;
    void* m_uFlags_Flags;
    void* uiUserData;
    void* unk118;
    void* unk120;
    void* m_kChildren_m_pBase;
    void* unk130;
    void* unk138;
    void* lEmitterObjList_pBuffer;
    void* unk148;
    void* unk150;
    void* ChildParticles_pBuffer;
    void* unk160;
    void* unk168;
    void* unk170;
    unsigned short usActiveEmitterObjCount,usMaxEmitterObj,usMaxParticlesPerFrame;bool bDestroyWhenNotInUse;
    BSMasterParticleSystem();virtual NiObject*CreateClone(NiCloningProcess&);
};
NiObject*BSMasterParticleSystem::CreateClone(NiCloningProcess&kCloning){MemoryCategory category;BSMasterParticleSystem*result=new BSMasterParticleSystem;NiNode_CopyMembers(result,kCloning);result->usMaxEmitterObj=usMaxEmitterObj;return result;}
