// Functions of shared/tesforms/objects/BGSAddonNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "Setting.h"
#include "shared/FormFactoryBase.h"
#include "NiObject.h"
#include "shared/EntryBase.h"
#include "types/BSMasterParticleSystem.h"
#include "types/BSValueNode.h"
#include "types/BSParticleSystemManager.h"
#include "types/TESModel.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BGSSoundDescriptorForm.h"

// @f4 0x1402e12c0  shared/tesforms/objects/BGSAddonNode.cpp:81
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    void __fastcall TESForm_LoadForm(void* form, void* file);
    int32_t __fastcall TESFile_GetTESChunk(void* file);
    void __fastcall TESModel_LoadModelChunk(void* modl, void* file);
    void __fastcall TESForm_LoadVMData(void* form, void* file);
    void __fastcall TESFile_GetChunkData_uint(void* file, void* dst, uint32_t sz);
    void* __fastcall MemoryManager_AutoScrapBuffer_ctor_uint64(void* outBuf, uint32_t sz, uint32_t align);
    void __fastcall MemoryManager_AutoScrapBuffer_dtor(void* buf);
    void __fastcall TESForm_LoadSoundTagComponent(void* form, void* file);
    void __fastcall BGSMod_Template_Items_Load(void* obj, void* file);
    bool __fastcall TESFile_NextChunk(void* file);
    char __fastcall TESFile_GetTESForm(void* file);
}

struct Model {
    uint8_t pad00[0x30];
    uint64_t f30;
    float f38;
    uint32_t pad3C;
};

struct File {
    uint8_t pad00[0x2b8];
    uint32_t chunkSize;
};

struct TlsGuard {
    uint32_t saved;
    TlsGuard(uint32_t v) { saved = etMemContextS; etMemContextS = v; }
    ~TlsGuard() { etMemContextS = saved; }
};

struct Buf {
    void* p;
    Buf(uint32_t sz) { MemoryManager_AutoScrapBuffer_ctor_uint64(this, sz, 8); }
    ~Buf() { MemoryManager_AutoScrapBuffer_dtor(this); }
};

struct Form {
    virtual void v00() {}
    virtual void v08() {}
    virtual void v10() {}
    virtual void v18() {}
    virtual void v20() {}
    virtual void v28() {}
    virtual void v30() {}
    virtual void v38() {}
    virtual void v40() {}
    virtual void v48() {}
    virtual void v50() {}
    virtual void v58() {}
    virtual void v60() {}
    virtual void v68() {}
    virtual void v70() {}
    virtual void v78() {}
    virtual void v80() {}
    virtual void v88() {}
    virtual void v90() {}
    virtual void v98() {}
    virtual void va0() {}
    virtual void va8() {}
    virtual void vb0() {}
    virtual void vb8() {}
    virtual void vc0() {}
    virtual void vc8() {}
    virtual void vd0() {}
    virtual void vd8() {}
    virtual void ve0() {}
    virtual void ve8() {}
    virtual void vf0() {}
    virtual void vf8() {}
    virtual void v100() {}
    virtual void v108() {}
    virtual void v110() {}
    virtual void v118() {}
    virtual void v120() {}
    virtual void v128() {}
    virtual void v130() {}
    virtual void v138() {}
    virtual void v140() {}
    virtual void v148() {}
    virtual void v150() {}
    virtual void __fastcall Call158(void* f) {}
    virtual void v160() {}
    virtual void __fastcall Call168(void* f) {}
    virtual void v170() {}
    virtual void v178() {}
    virtual void v180() {}
    virtual void v188() {}
    virtual void v190() {}
    virtual void v198() {}
    virtual void v1a0() {}
    virtual void v1a8() {}
    virtual void v1b0() {}
    virtual void v1b8() {}
    virtual void v1c0() {}
    virtual void v1c8() {}
    virtual void v1d0() {}
    virtual void __fastcall Call1D8(void* edid) {}
    virtual void v1e0() {}
    virtual void v1e8() {}
    virtual void v1f0() {}
    virtual void v1f8() {}
    virtual void v200() {}
    virtual void v208() {}
    virtual void v210() {}
    virtual void v218() {}
    virtual void* __fastcall Call220() { return 0; }
    uint8_t pad08[96];
    Model modl;
    float dataA8;
    uint32_t padAC;
    uint64_t fB0;
    uint64_t fB8;
    uint32_t fC0;

    // src: reasoned name
    bool __fastcall Load(File* file);
};

bool __fastcall Form::Load(File* file) {
    if (TESFile_GetTESForm(file) != 'a') return false;
    TESForm_LoadForm(this, file);
    for (int32_t tag = TESFile_GetTESChunk(file); tag != 0; tag = TESFile_NextChunk(file) ? TESFile_GetTESChunk(file) : 0) {
        switch (tag) {
        case 0x44444f4d:
        case 0x44534f4d:
        case 0x4c444f4d:
        case 0x54444f4d:
            TESModel_LoadModelChunk(this ? &modl : 0, file);
            break;
        case 0x44414d56:
            TESForm_LoadVMData(this, file);
            break;
        case 0x43444f4d: {
            float v = 0.0f;
            TESFile_GetChunkData_uint(file, &v, 4);
            Model* m = this ? &modl : 0;
            m->f38 = v;
            break;
        }
        case 0x44494445: {
            TlsGuard guard(0x62);
            Buf buf(file->chunkSize);
            void* p = buf.p;
            TESFile_GetChunkData_uint(file, p, file->chunkSize);
            Call1D8(p);
            break;
        }
        case 0x444e424f:
            Call158(file);
            break;
        case 0x4554424f:
        case 0x4c4d424f:
        case 0x544c424f: {
            void* o = Call220();
            if (o) BGSMod_Template_Items_Load(o, file);
            break;
        }
        case 0x4e525450:
            Call168(file);
            break;
        case 0x50435453:
            TESForm_LoadSoundTagComponent(this, file);
            break;
        case 0x53444f4d: {
            uint32_t v = 0;
            TESFile_GetChunkData_uint(file, &v, 4);
            Model* m = this ? &modl : 0;
            m->f30 = v;
            break;
        }
        case 0x41544144:
            TESFile_GetChunkData_uint(file, &dataA8, 4);
            break;
        case 0x4d414e44:
            TESFile_GetChunkData_uint(file, &fC0, 4);
            break;
        case 0x4d414e4c: {
            uint32_t v = 0;
            TESFile_GetChunkData_uint(file, &v, 4);
            fB8 = v;
            break;
        }
        case 0x4d414e53: {
            uint32_t v = 0;
            TESFile_GetChunkData_uint(file, &v, 4);
            fB0 = v;
            break;
        }
        }
    }
    return true;
}

// @f4 0x1402e17a0  shared/tesforms/objects/BGSAddonNode.cpp:140
namespace ns_BGSAddonNode_AddMasterParticleSystemToManager {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

struct BSNonReentrantSpinLock {
  volatile long value;
  void acquire() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
      spin.wait();
    }
    _mm_mfence();
  }
  void release() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};

struct QueueGuard {
  BSNonReentrantSpinLock* lock;
  QueueGuard(BSNonReentrantSpinLock& mutex) : lock(&mutex) { lock->acquire(); }
  ~QueueGuard() {
    if (lock) {
      lock->release();
    }
  }
};


struct ReleaseQueue {
  unsigned __int64 lock;
  EntryBase* head;
  EntryBase** tail;
};
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* apEntry);
extern void BSResource_EntryQueue_Push_NiNode(void* self, void* apEntry);
struct ModelDB {
  char resourceState[0x88700];
  struct {
    ReleaseQueue Buckets[512];
    volatile unsigned uiStep;
    void Push(EntryBase* entry, unsigned delay) {
      delay += uiStep;
      delay &= 511;
      BSResource_EntryQueue_Push_NiNode(&Buckets[delay], entry);
    }
  } ReleaseQueueData;
};
extern ModelDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;
struct ModelHandleType {
  EntryBase* entry;
  ~ModelHandleType() {
    EntryBase* released = entry;
    if (released) {
      ModelDB* db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(released))
        db->ReleaseQueueData.Push(released, 511);
    }
  }
};

struct ArgsType {
  int lod;
  unsigned loadLevel;
  unsigned char prepareAfterLoad : 1, faceGenModel : 1, useErrorMarker : 1, performProcess : 1, createFadeNode : 1,
      loadTextures : 1;
  ArgsType(int aLod = 0, unsigned aLoadLevel = 0, bool aPrepare = true, bool aFaceGen = false,
           bool aErrorMarker = true, bool aProcess = true, bool aFade = false, bool aTextures = true)
      : lod(aLod), loadLevel(aLoadLevel), prepareAfterLoad(aPrepare), faceGenModel(aFaceGen),
        useErrorMarker(aErrorMarker), performProcess(aProcess), createFadeNode(aFade), loadTextures(aTextures) {}
};

extern BSMasterParticleSystem* BSParticleSystemManager_GetMasterParticleSystem(const BSParticleSystemManager* self, unsigned int auiIndex);
extern void BSValueNode_ReserveAssociatedObject(BSValueNode* self, NiObject* apObject);
extern int BSModelDB_Request(const char* apNameText, void* arResult, void* arArgs, unsigned int auiPriority);
extern void BSParticleSystemManager_QueueMPS(BSParticleSystemManager* self, void* aHandle, bool abAlwaysLoaded, unsigned int auiIndex,
                          unsigned int auiParticleCap, BSValueNode* apValueNode);
extern BSParticleSystemManager* BSParticleSystemManager_spInstance;

class TESBoundObject {
public:
  virtual ~TESBoundObject();
  char boundState[0x68 - 8];
};
class TESObjectLIGH;

struct ADDON_DATA {
  unsigned short usMasterParticleSystemCap;
  unsigned char ucFlags;
  unsigned char ucPad;
  bool Test(unsigned bit) const { return ((ucFlags >> bit) & 1) != 0; }
};

class BGSAddonNode : public TESBoundObject, public BGSModelMaterialSwap {
public:
  void AddMasterParticleSystemToManager(BSValueNode* apValueNode);

  unsigned int iIndex;
  BGSSoundDescriptorForm* pSound;
  TESObjectLIGH* pLight;
  ADDON_DATA Data;
  BSNonReentrantSpinLock MasterParticleLock;
};

// src: PC_PDB_2019 0x1402e17a0
void BGSAddonNode::AddMasterParticleSystemToManager(BSValueNode* apValueNode)
{
  QueueGuard guard(MasterParticleLock);
  BSMasterParticleSystem* pMPS = BSParticleSystemManager_GetMasterParticleSystem(BSParticleSystemManager_spInstance, iIndex);
  if (pMPS) {
    if (apValueNode)
      BSValueNode_ReserveAssociatedObject(apValueNode, pMPS);
  } else {
    ModelHandleType handle = {0};
    ArgsType args;
    BSModelDB_Request(GetModel(), &handle, &args, 1);
    BSParticleSystemManager_QueueMPS(BSParticleSystemManager_spInstance, &handle, Data.Test(1), iIndex, Data.usMasterParticleSystemCap, apValueNode);
  }
}
}   // namespace ns_BGSAddonNode_AddMasterParticleSystemToManager

// @f4 0x1402e3490  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSAddonNode_97_41_6_ctor {
// The constructor of ConcreteObjectFormFactory<BGSAddonNode, 97, 41, 6>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 97 (0x61); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSAddonNode;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) LocalIFormFactory {
public:
    LocalIFormFactory(const char* a_name) : name(a_name) {}
    virtual ~LocalIFormFactory();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, LocalIFormFactory* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public LocalIFormFactory {
public:
    ConcreteFormFactory(const char* a_name) : LocalIFormFactory(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<BGSAddonNode, 97, 41, 6>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSAddonNode_97_41_6_ctor

// @f4 0x1402e3830
namespace ns_ConcreteObjectFormFactory_BGSAddonNode_97_41_6_dtor {
// The destructor of ConcreteFormFactory<BGSAddonNode, 97>: clears the factory slot of form type 97 (0x61), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSAddonNode;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSAddonNode_97_41_6_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSAddonNode_97_41_6_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSAddonNode, 97>::ConcreteObjectFormFactory_BGSAddonNode_97_41_6_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSAddonNode_97_41_6_dtor

// @f4 0x142b62780
namespace ns_atexit_sAddOnFactory {
// Destroys the global ConcreteFormFactory<BGSAddonNode, 97>: clears the factory slot of form type 97 (0x61), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSAddonNode;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSAddonNode (form type 97).
extern ConcreteFormFactory<BGSAddonNode, 97> sAddOnFactory;

// Destroys the global factory at shutdown.
void atexit_sAddOnFactory()
{
    sAddOnFactory.ConcreteFormFactory<BGSAddonNode, 97>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sAddOnFactory
