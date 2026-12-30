// Functions of game/magic/ShaderReferenceEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "NiObject.h"
#include "TESForm.h"
#include <stddef.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include "shared/EntryManager.h"
#include "shared/EntryNode.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/SourceStruct.h"
#include "BSFixedString.h"
#include "shared/HandleManager.h"
#include "NiAVObject.h"
#include "shared/ReferenceEffectController.h"
#include "NiPointer.h"
#include "fields/ShaderReferenceEffect.h"
#include "types/BSEffectShaderData.h"
#include "types/TESEffectShader.h"
#include "enums/TEMP_EFFECT_TYPE.h"

// @f4 0x140c7ff10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ShaderReferenceEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ShaderReferenceEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ShaderReferenceEffect_lambda_3917b636_operator_call

// @f4 0x140c7ff60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ShaderReferenceEffect_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool ShaderReferenceEffect_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_ShaderReferenceEffect_lambda_4b841932_operator_call

// @f4 0x140c80250  game/magic/ShaderReferenceEffect.cpp:132
namespace ns_ShaderReferenceEffect_dtor {
struct ShaderReferenceEffect;
struct NiRefObject;
struct Object3;
struct Object4;
struct Object5;

struct ShaderReferenceEffect
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    unsigned char m48; // +0x48
    uint8_t pad49[0x1f];
    unsigned char m68; // +0x68
    uint8_t pad69[0xf];
    unsigned char m78; // +0x78
    uint8_t pad79[0x7];
    unsigned char m80; // +0x80
    uint8_t pad81[0x17];
    unsigned char m98; // +0x98
    uint8_t pad99[0xf];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x7];
    unsigned char mb0; // +0xb0
    uint8_t padb1[0x1f];
    Object5* spTextureShaderTexture_m_pObject; // +0xd0
    Object4* spTextureBlockOutTexture_m_pObject; // +0xd8
    Object3* spTexturePaletteTexture_m_pObject; // +0xe0
    uint8_t pade8[0x18];
    NiRefObject* spLastRootNode_m_pObject; // +0x100
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern unsigned char ShaderReferenceEffect_vftable[];
void* BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(void*);
void* BSMagicShaderParticles_dtor(void*);
void* BSTArray_Clear_NiNode(void*, unsigned char);
void ReferenceEffect_dtor(void*);
void* ReferenceEffect_Detach(ShaderReferenceEffect*);
void* BSTArray_Clear_NiTexture(void*, unsigned char);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void ShaderReferenceEffect_dtor(ShaderReferenceEffect* apThis)
{
    apThis->m0 = ShaderReferenceEffect_vftable;
    ReferenceEffect_Detach(apThis);
    if (apThis->spLastRootNode_m_pObject != 0)
    {
        NiRefObject* value2 = apThis->spLastRootNode_m_pObject;
        long count0 = _InterlockedDecrement((long*)&apThis->spLastRootNode_m_pObject->m_uiRefCount);
        if (count0 == 0)
        {
            value2->DeleteThis();
        }
    }
    if (apThis->spTexturePaletteTexture_m_pObject != 0)
    {
        Object3* value4 = apThis->spTexturePaletteTexture_m_pObject;
        if (_InterlockedDecrement((long*)&apThis->spTexturePaletteTexture_m_pObject->m_uiRefCount) == 0)
        {
            value4->DeleteThis();
        }
    }
    if (apThis->spTextureBlockOutTexture_m_pObject != 0)
    {
        Object4* value6 = apThis->spTextureBlockOutTexture_m_pObject;
        if (_InterlockedDecrement((long*)&apThis->spTextureBlockOutTexture_m_pObject->m_uiRefCount) == 0)
        {
            value6->DeleteThis();
        }
    }
    if (apThis->spTextureShaderTexture_m_pObject != 0)
    {
        Object5* value8 = apThis->spTextureShaderTexture_m_pObject;
        if (_InterlockedDecrement((long*)&apThis->spTextureShaderTexture_m_pObject->m_uiRefCount) == 0)
        {
            value8->DeleteThis();
        }
    }
    BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(&apThis->mb0);
    BSTArray_Clear_NiNode(&apThis->m98, 1);
    BSTArrayBase_dtor(&apThis->ma8);
    BSTArrayHeapAllocator_dtor(&apThis->m98);
    BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(&apThis->m80);
    BSTArray_Clear_NiTexture(&apThis->m68, 1);
    BSTArrayBase_dtor(&apThis->m78);
    BSTArrayHeapAllocator_dtor(&apThis->m68);
    BSMagicShaderParticles_dtor(&apThis->m48);
    ReferenceEffect_dtor(apThis);
}
}   // namespace ns_ShaderReferenceEffect_dtor

// @f4 0x140c80350  game/magic/ShaderReferenceEffect.cpp:202
namespace ns_ShaderReferenceEffect_Init {
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
};
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() throw() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T> &aHandle,
                                                                  NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}


class NiAVObject;
class TESObjectREFR;
class TESFileArray;
struct TESForm {
    struct Methods {
        void *formMethods[140];
        NiAVObject *(*Get3D)(TESObjectREFR *);
    };
    virtual ~TESForm();
    TESFileArray* pSourceFiles;
    unsigned uiFormFlags;
    bool IsDisabled() const { return (static_cast<unsigned char>(uiFormFlags >> 14) & 1) != 0; }
    char remainingFormData[12];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceData[0xd0 - 0x30];
    NiPoint3 location;
    NiAVObject *Get3D() { return (*reinterpret_cast<Methods **>(this))->Get3D(this); }
};
struct ReferenceEffectController {
    struct Methods {
        void *baseMethods[2];
        float (*GetElapsedTime)(ReferenceEffectController*);
        void *effectMethods[4];
        bool (*GetNoInitialFlare)(ReferenceEffectController*);
        bool (*GetEffectPersists)(ReferenceEffectController*);
    } *methods;
};
class BSISoundDescriptor {
public:
    virtual ~BSISoundDescriptor();
    struct ExtraResolutionData;
};
struct SoundFormBase { virtual ~SoundFormBase(); char formData[24]; };
class BGSSoundDescriptorForm : public SoundFormBase, public BSISoundDescriptor {
};
class TESModel {
public:
    struct Methods {
        void *componentMethods[7];
        const char *(*GetModel)(TESModel*);
    } *methods;
    const char *GetModel() { return methods->GetModel(this); }
};
class TESEffectShader {
public:
    char formData[32];
    TESModel Model;
    char shaderData[0xc0-0x28];
    BGSSoundDescriptorForm *pAmbientSound;
};
class BSSoundHandle {
public:
    unsigned uiID;
    bool bAssumeSuccess;
    unsigned char uiState;
    void SetObjectToFollow(NiAVObject*);
    bool Play();
};
class BSAudioManager {
public:
    float GetListenerDistance(const NiPoint3&) const;
    bool GetSoundHandle(BSSoundHandle&, const BSISoundDescriptor&, float, unsigned, BSISoundDescriptor::ExtraResolutionData*);
};
class BSAudio : public BSAudioManager {};
extern BSAudio &BSAudioManager_QInstance();
class BSMagicShaderParticles {
public:
    char particleState[32];
    void Load(const char*, bool);
};
struct ReferenceEffect {
    virtual ~ReferenceEffect();
    char effectState[24];
    float fAge;
    char tempEffectState[12];
    ReferenceEffectController *pController;
    BSPointerHandle<TESObjectREFR> hTarget, hAimAtTarget;
    bool bFinished, bOwnController;
};
template <typename T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {};
class ShaderReferenceEffect : public ReferenceEffect {
public:
    BSMagicShaderParticles Particles;
    BSTArray<void*> TextureRequestA, AddOnObjects, ModelHandlesA, TargetArray;
    BSSoundHandle hSoundHandle;
    void *spTextureShaderTexture, *spTextureBlockOutTexture, *spTexturePaletteTexture, *pWornObject;
    TESEffectShader *pEffectData;
    void *pEffectShaderData, *spLastRootNode;
    float fAlphaTimer;
    virtual bool Init() throw();
private:
    void RequestTextures();
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned next) : previous(etMemContextS) { etMemContextS = next; }
    ~MemoryContext() { etMemContextS = previous; }
};

// src: PC_PDB_2019 0x140c80350
bool ShaderReferenceEffect::Init() throw() {
    MemoryContext context(92);
    if (pController) {
        fAge = pController->methods->GetElapsedTime(pController);
        bFinished = !pController->methods->GetEffectPersists(pController);
        if (pController->methods->GetNoInitialFlare(pController))
            fAlphaTimer = 100.0f;
    }
    bool initialized = false;
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    if (sptarget.pObject && pEffectData) {
        initialized = true;
        if (pEffectData->pAmbientSound && !sptarget.pObject->IsDisabled() && sptarget.pObject->Get3D()) {
            float distance = BSAudioManager_QInstance().GetListenerDistance(sptarget.pObject->location);
            BSAudioManager_QInstance().GetSoundHandle(hSoundHandle, *pEffectData->pAmbientSound, distance, 16, 0);
            hSoundHandle.SetObjectToFollow(sptarget.pObject->Get3D());
            hSoundHandle.Play();
        }
        RequestTextures();
        const char *model = pEffectData->Model.GetModel();
        if (model && *model)
            Particles.Load(pEffectData->Model.GetModel(), false);
    }
    return initialized;
}
}   // namespace ns_ShaderReferenceEffect_Init

// @f4 0x140c80ae0  game/magic/ShaderReferenceEffect.cpp:309
namespace ns_ShaderReferenceEffect_Suspend {
struct ShaderReferenceEffect;
struct Object2;
struct Object3;
struct NiRefObject;

class TESEffectShader;
class BSEffectShaderData;
struct ShaderReferenceEffect
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual void Update();
    virtual void Get3D();
    virtual void GetManagerHandlesSaveLoad();
    virtual void GetClearWhenCellIsUnloaded();
    virtual void GetType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void FinishLoadGame();
    virtual void IsInterfaceEffect();
    virtual void SetInterfaceEffect();
    virtual void GetStackable();
    virtual void GetStackableMatch();
    virtual void Push();
    virtual void Pop();
    virtual void HandleDeferredDeleteImpl();
    virtual void Init();
    virtual void Suspend();
    virtual void Resume();
    virtual void Update3D();
    virtual void ClearTarget();
    virtual void UpdateParentCell();
    virtual void UpdatePosition();
    virtual void* GetAttachRoot();
    uint8_t pad8[0x30];
    int hTarget_iBits; // +0x38
    uint8_t pad3c[0xc];
    unsigned char m48; // +0x48
    uint8_t pad49[0xf];
    unsigned char Particles_bHasData; // +0x58
    uint8_t pad59[0x97];
    TESEffectShader* pEffectData; // +0xf0
    BSEffectShaderData* pEffectShaderData; // +0xf8
    uint8_t pad100[0x18];
    unsigned int uiFlags; // +0x118
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned int m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*);
void* BSMagicShaderParticles_Remove(void*);
void* TESEffectShader_StopEffectShader(void*, void*, void*);

void ShaderReferenceEffect_Suspend(ShaderReferenceEffect* apThis)
{
    Object2* sptarget;
    int tmp2;
    if ((((uint8_t)(apThis->uiFlags >> 5) & 1)) == 0)
    {
        apThis->uiFlags = apThis->uiFlags | 0x20;
        if (apThis->pEffectData != 0 && apThis->pEffectShaderData != 0)
        {
            int value2 = apThis->hTarget_iBits;
            sptarget = 0;
            tmp2 = value2;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&tmp2, &sptarget);
            Object3* value9 = (Object3*)sptarget;
            if (sptarget != 0)
            {
                void* value8 = sptarget;
                if ((((uint8_t)(sptarget->m10 >> 11) & 1)) == 0)
                {
                    void* value7 = sptarget;
                    if ((((uint8_t)(sptarget->m10 >> 5) & 1)) == 0)
                    {
                        void* value4 = sptarget;
                        void* result2 = apThis->GetAttachRoot();
                        TESEffectShader_StopEffectShader(apThis->pEffectData, result2, apThis->pEffectShaderData);
                        value7 = value4;
                    }
                    value8 = value7;
                }
                value9 = (Object3*)value8;
            }
            if (apThis->Particles_bHasData != 0)
            {
                BSMagicShaderParticles_Remove(&apThis->m48);
            }
            if (value9 != 0)
            {
                NiRefObject* sub = (NiRefObject*)&value9->m20;
                long result5 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
                if (((result5 - 1) & 0x3ff) == 0)
                {
                    sub->DeleteThis();
                }
            }
        }
    }
}
}   // namespace ns_ShaderReferenceEffect_Suspend

// @f4 0x140c80bd0  game/magic/ShaderReferenceEffect.cpp:326
namespace ns_ShaderReferenceEffect_Resume {
namespace {

class SREBD0_Node;
class SREBD0_AVObject {
public:
    virtual void n0();
    virtual void n1();
    virtual void n2();
    virtual void n3();
    virtual SREBD0_Node* GetAsSREBD0_Node();
};
class SREBD0_ShaderData;
class SREBD0_Cell;

static __forceinline bool SREBD0_TestFlagBit(uint32_t value, uint32_t bit) { return (value >> bit) & 1; }

class SREBD0_HandleObj {
public:
    virtual void Reserved0();
    virtual void DeleteThis();
    volatile long refCount;
};

class SREBD0_Refr {
public:
    char pad0[0x10];
    uint32_t flags;
    bool IsDeleted() const { return (flags >> 5) & 1; }
    bool IsDisabled() const { return (flags >> 11) & 1; }
    char pad1[0xc];
    SREBD0_HandleObj refObject;
    char pad2[0x88];
    SREBD0_Cell* parentCell;
};

class SREBD0_EffectShader {
public:
    char pad[0xf4];
    uint8_t flagsByte;
    uint32_t StartEffectShader(SREBD0_AVObject* target, SREBD0_ShaderData* data, bool unused);
};

class SREBD0_Particles {
public:
    char pad[0x10];
    bool active;
    char padTail[0xf];
    void Apply(SREBD0_Node* node, uint32_t flags);
};

struct SREBD0_SmartRef {
    SREBD0_Refr* ptr;
};

bool __declspec(noalias) BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, SREBD0_SmartRef& out);
void TESObjectCELL_AttachReference3D(SREBD0_Cell* cell, SREBD0_Refr* ref, bool a, bool b);
void TESEffectShader_StartEffectShader(SREBD0_EffectShader* shader, SREBD0_AVObject* target, SREBD0_ShaderData* data, bool unused);
void BSMagicShaderParticles_Apply_NiNode(SREBD0_Particles* particles, SREBD0_Node* node, uint32_t flags);

class SREBD0_Base {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void Resume();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual SREBD0_AVObject* GetRootNode();

    char pad0[0x30];
    uint32_t hTarget;
    char pad1[0xc];
};

struct SREBD0_Owner : SREBD0_Base {

    SREBD0_Particles Particles;
    char pad2[0x88];
    SREBD0_EffectShader* pEffectData;
    SREBD0_ShaderData* pEffectShaderData;
    char pad3[0x18];
    uint32_t uiFlags;
};

// src: PC_PDB_2019 0x140c80bd0
void ShaderReferenceEffect_Resume(SREBD0_Owner* self)
{
    uint32_t flags = self->uiFlags;
    if (!SREBD0_TestFlagBit(flags, 5))
        return;
    flags &= ~0x20u;
    self->uiFlags = flags;
    if (!self->pEffectData || !self->pEffectShaderData)
        return;

    SREBD0_AVObject* root = self->GetRootNode();
    SREBD0_SmartRef sptarget = { 0 };
    uint32_t handle = self->hTarget;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle, sptarget);
    SREBD0_Refr* ref = sptarget.ptr;
    if (ref && !ref->IsDisabled() && !ref->IsDeleted())
        TESEffectShader_StartEffectShader(self->pEffectData, root, self->pEffectShaderData, false);

    if (self->Particles.active && root) {
        uint32_t shaderFlags = self->pEffectData->flagsByte;
        BSMagicShaderParticles_Apply_NiNode(&self->Particles, root->GetAsSREBD0_Node(), shaderFlags);
        if (ref && ref->parentCell)
            TESObjectCELL_AttachReference3D(ref->parentCell, ref, false, true);
    }
    if (ref) {
        SREBD0_HandleObj* object = &ref->refObject;
        if (((_InterlockedExchangeAdd(&object->refCount, -1) - 1) & 0x3ff) == 0)
            object->DeleteThis();
    }
}

} // namespace
}   // namespace ns_ShaderReferenceEffect_Resume

// @f4 0x140c80f70  game/magic/ShaderReferenceEffect.cpp:842
namespace ns_ShaderReferenceEffect_Get3D {
struct ShaderReferenceEffect;

struct ShaderReferenceEffect
{
    uint8_t pad0[0x48];
    unsigned char m48; // +0x48
};

void BSMagicShaderParticles_QParticleRoot(void*);

void ShaderReferenceEffect_Get3D(ShaderReferenceEffect* apArg1)
{
    BSMagicShaderParticles_QParticleRoot(&apArg1->m48);
}
}   // namespace ns_ShaderReferenceEffect_Get3D

// @f4 0x140c80f80  game/magic/ShaderReferenceEffect.cpp:293
class ChildObject {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void* GetTarget();
};

struct TargetOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    ChildObject* child;   // 0x30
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
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    uint32_t flags;   // 0x118

    bool IsDetached() const { return (flags >> 6) & 1; }

    void* ReferenceEffect_GetAttachRoot();
    void* ShaderReferenceEffect_GetAttachRoot();
};

// The child's target if it has one; otherwise the owner's own lookup unless detached.
void* TargetOwner::ShaderReferenceEffect_GetAttachRoot()
{
    void* result = child ? child->GetTarget() : 0;
    if (!result && !IsDetached())
        result = ReferenceEffect_GetAttachRoot();
    return result;
}

// @f4 0x140c80fe0  game/magic/ShaderReferenceEffect.cpp:733
namespace ns_ShaderReferenceEffect_SaveGame {

class TESBoundObject : public TESForm
{
};

class TESEffectShader : public TESForm
{
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: RTTI (ReferenceEffect)
class ReferenceEffect
{
public:
    virtual ~ReferenceEffect();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf03();
    virtual void vf04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual void Update();
    virtual void Get3D();
    virtual void GetManagerHandlesSaveLoad();
    virtual void GetClearWhenCellIsUnloaded();
    virtual void GetType();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);    // slot 48

    uint8_t pad08[0x48 - 0x08];
};

// src: PC_PDB_2019 (ShaderReferenceEffect)
class BSEffectShaderData;
class NiAVObject;
class ShaderReferenceEffect : public ReferenceEffect
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    uint8_t pad48[0xe8 - 0x48];
    TESBoundObject* pWornObject;        // e8
    TESEffectShader* pEffectData;       // f0
    BSEffectShaderData* pEffectShaderData;            // f8
    NiAVObject* spLastRootNode;               // 100
    float fAlphaTimer;                  // 108
    float fAddonAlpha;                  // 10c
    float fAddonScale;                  // 110
    float fEffectShaderAge;             // 114
    uint32_t uiFlags;                   // 118
    uint32_t uiPushCount;               // 11c
};

// src: PC_PDB_2019 0x140c80fe0
void ShaderReferenceEffect::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    ReferenceEffect::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fAlphaTimer);
    apSaveGameBuffer->Write(fAddonAlpha);
    apSaveGameBuffer->Write(fAddonScale);
    apSaveGameBuffer->Write(fEffectShaderAge);
    apSaveGameBuffer->Write(uiFlags);
    apSaveGameBuffer->SaveFormID(pWornObject, 0);
    apSaveGameBuffer->SaveFormID(pEffectData, 0);
    apSaveGameBuffer->Write(uiPushCount);
}
}   // namespace ns_ShaderReferenceEffect_SaveGame

// @f4 0x140c81140  game/magic/ShaderReferenceEffect.cpp:749
namespace ns_ShaderReferenceEffect_LoadGame {
// src: checked FO4 Buffer serialization reference; target fields, calls and TESForm downcasts reconstructed from assembly and RTTI.
struct BGSLoadGameBuffer{void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);void BGSLoadGameBuffer_LoadFormID(unsigned*);};
class TESBoundObject:public TESForm{};TESForm* TESForm_GetFormByNumericID(unsigned);
struct ShaderReferenceEffect{void* unk00;void* unk08;void* unk10;void* unk18;void* unk20;void* unk28;void* unk30;void* unk38;void* unk40;void* unk48;void* unk50;void* unk58;void* unk60;void* unk68;void* unk70;void* unk78;void* unk80;void* unk88;void* unk90;void* unk98;void* unka0;void* unka8;void* unkb0;void* unkb8;void* unkc0;void* unkc8;void* unkd0;void* unkd8;void* unke0;TESBoundObject* fieldE8;TESEffectShader* fieldF0;void* unkF8;void* unk100;unsigned field108,field10c,field110,field114,field118,field11c;void ShaderReferenceEffect_ClearTextureRequests();void ReferenceEffect_LoadGame(BGSLoadGameBuffer*);void ShaderReferenceEffect_LoadGame(BGSLoadGameBuffer*);};
void ShaderReferenceEffect::ShaderReferenceEffect_LoadGame(BGSLoadGameBuffer* apLoadGameBuffer){ShaderReferenceEffect_ClearTextureRequests();ReferenceEffect_LoadGame(apLoadGameBuffer);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field108,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field10c,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field110,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field114,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field118,4,4);field118&=~0x18u;{unsigned id=0;apLoadGameBuffer->BGSLoadGameBuffer_LoadFormID(&id);fieldE8=dynamic_cast<TESBoundObject*>(TESForm_GetFormByNumericID(id));id=0;apLoadGameBuffer->BGSLoadGameBuffer_LoadFormID(&id);fieldF0=dynamic_cast<TESEffectShader*>(TESForm_GetFormByNumericID(id));}apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field11c,4,4);}
}   // namespace ns_ShaderReferenceEffect_LoadGame

// @f4 0x140c81290  game/magic/ShaderReferenceEffect.cpp:771
void ReferenceEffect_FinishLoadGame();

void ShaderReferenceEffect_FinishLoadGame(void)
{
    ReferenceEffect_FinishLoadGame();
    return;
}

// @f4 0x140c812a0  game/magic/ShaderReferenceEffect.cpp:143
void ShaderReferenceEffect_ClearEffectShaderData(uint32_t*, char*, char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ShaderReferenceEffect_QueuedClear(char* arTask)
{
    uint32_t out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arTask + 0x8));
    char* value2 = *reinterpret_cast<char**>((arTask + 0x20));
    char* value3 = *reinterpret_cast<char**>((arTask + 0x18));
    char* value4 = *reinterpret_cast<char**>((arTask + 0x10));
    out1 = value1;
    ShaderReferenceEffect_ClearEffectShaderData(&out1, value4, value3, value2);
}

// @f4 0x140c812d0  game/magic/ShaderReferenceEffect.cpp:778
// Pushes the effect once more (the count at +0x11C) when it has the data at +0xF8.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (NiObject)
// src: RTTI (ShaderReferenceEffect; bases ReferenceEffect, BSTempEffect)
class ShaderReferenceEffect : public NiObject
{
public:
    void Push();

    unsigned char unknown010[0xE8];
    BSEffectShaderData* pEffectShaderData;   // 0F8
    unsigned char unknown100[0x1C];
    uint32_t uiPushCount;   // 11C
};

void ShaderReferenceEffect::Push()
{
    if (pEffectShaderData)
        ++uiPushCount;
}

// @f4 0x140c812f0  game/magic/ShaderReferenceEffect.cpp:787
namespace ns_ShaderReferenceEffect_Pop {
class ShaderReferenceEffect;

class ShaderReferenceEffect
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void V3();
	virtual void V4();
	virtual void IsSwitchNode();
	virtual void IsFadeNode();
	virtual void IsMultiBoundNode();
	virtual void IsGeometry();
	virtual void IsTriStrips();
	virtual void IsTriShape();
	virtual void IsDynamicTriShape();
	virtual void IsSegmentedTriShape();
	virtual void IsSubIndexTriShape();
	virtual void IsNiGeometry();
	virtual void IsNiTriBasedGeom();
	virtual void IsNiTriShape();
	virtual void IsParticlesGeom();
	virtual void IsParticleSystem();
	virtual void IsLinesGeom();
	virtual void IsLight();
	virtual void IsBhkNiCollisionObject();
	virtual void IsBhkBlendCollisionObject();
	virtual void IsBhkRigidBody();
	virtual void IsBhkLimitedHingeConstraint();
	virtual void IsbhkNPCollisionObject();
	virtual void CreateClone();
	virtual void LoadBinary();
	virtual void LinkObject();
	virtual void RegisterStreamables();
	virtual void SaveBinary();
	virtual void IsEqual();
	virtual void ProcessClone();
	virtual void PostLinkObject();
	virtual void StreamCanSkip();
	virtual void GetStreamableRTTI();
	virtual void GetBlockAllocationSize();
	virtual void GetGroup();
	virtual void SetGroup();
	virtual void IsNiControllerManager();
	virtual void Initialize();
	virtual void Attach();
	virtual void Detach();
	virtual void Update();
	virtual void Get3D();
	virtual void GetManagerHandlesSaveLoad();
	virtual void GetClearWhenCellIsUnloaded();
	virtual void GetType();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void FinishLoadGame();
	virtual void IsInterfaceEffect();
	virtual void SetInterfaceEffect();
	virtual void GetStackable();
	virtual void GetStackableMatch();
	virtual void Push();
	virtual void Pop();
	virtual void HandleDeferredDeleteImpl();
	virtual void Init();
	virtual void Suspend();
	virtual void Resume();
	virtual void Update3D();
	virtual void ClearTarget();
	virtual void UpdateParentCell();
	virtual void UpdatePosition();
	virtual unsigned __int64 GetAttachRoot();
	char pad08[0xc8];
	unsigned __int64 spTextureShaderTexture;
	unsigned __int64 spTextureBlockOutTexture;
	unsigned __int64 spTexturePaletteTexture;
	char pade8[0x8];
	unsigned __int64 pEffectData;
	unsigned __int64 pEffectShaderData;
	char pad100[0x14];
	unsigned int fEffectShaderAge;
	unsigned int uiFlags;
	unsigned int uiPushCount;
};

void TESEffectShader_ResetEffectShaderData(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);
void TESEffectShader_StartEffectShader(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

void ShaderReferenceEffect_Pop(ShaderReferenceEffect* apThis)
{
	unsigned int u11c2 = apThis->uiPushCount;
	if (u11c2)
	{
	apThis->uiPushCount = u11c2 - 1;
	if (!(u11c2 - 1))
	{
	if (apThis->pEffectShaderData)
	{
	unsigned __int64 r0 = apThis->GetAttachRoot();
	if (r0)
	{
	if (!((unsigned char)(apThis->uiFlags >> 5) & 1))
	{
	unsigned __int64 ud02 = apThis->spTextureShaderTexture;
	unsigned __int64 ue02 = apThis->spTexturePaletteTexture;
	unsigned __int64 ud82 = apThis->spTextureBlockOutTexture;
	apThis->fEffectShaderAge = 0;
	unsigned __int64 r1 = apThis->GetAttachRoot();
	TESEffectShader_ResetEffectShaderData(apThis->pEffectData, apThis->pEffectShaderData, r1, ud02, ud82, ue02);
	unsigned __int64 r3 = apThis->GetAttachRoot();
	TESEffectShader_StartEffectShader(apThis->pEffectData, r3, apThis->pEffectShaderData, 0);
	}
	}
	}
	}
	}
}
}   // namespace ns_ShaderReferenceEffect_Pop

// @f4 0x140c813f0  game/magic/ShaderReferenceEffect.cpp:805
namespace ns_ShaderReferenceEffect_GetStackable {
class ShaderReferenceEffect;

bool ShaderReferenceEffect_GetStackable(const ShaderReferenceEffect*)
{
    return true;
}
}   // namespace ns_ShaderReferenceEffect_GetStackable

// @f4 0x140c81710  game/magic/ShaderReferenceEffect.cpp:361
namespace ns_ShaderReferenceEffect_ClearTextureRequests {
class NiTexture;
class NiNode;
class TESObjectCELL;
class TESEffectShader;
class BSEffectShaderData;


namespace BSTextureDB { struct DBTraits; }
namespace BSModelDB { struct DBTraits; }

namespace BSResource {
struct EntryBase;
struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* entry);
};

template <class T, class Args> class Entry;
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };

template <class E> class EntryQueue {
public:
    void Push(E* entry);

private:
    long lock;
    E* head;
    E** tail;
};

typedef EntryDB<BSTextureDB::DBTraits> TextureDB;
typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, TextureDB>::CArgs> TextureEntry;
typedef EntryDB<BSModelDB::DBTraits> ModelDB;
typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;
template <> class EntryDB<BSTextureDB::DBTraits> {
public:
    enum { kReleaseQueueCount = 64 };
    void Release(TextureEntry* entry) {
        if (EntryDBBaseUtil::ReleaseEntryAction(reinterpret_cast<EntryBase*>(entry))) {
            const unsigned int& previous = readQueue + (kReleaseQueueCount - 1);
            releaseQueues[previous % kReleaseQueueCount].Push(entry);
        }
    }

private:
    unsigned char stateBeforeReleaseQueues[0x22700];
    EntryQueue<TextureEntry> releaseQueues[kReleaseQueueCount];
    unsigned int readQueue;
};
}

extern BSResource::TextureDB* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

namespace BSResource {
template <class E, class DB> class RHandleType {
public:
    ~RHandleType() {
        if (entry)
            BSTSingletonSDMBase_pinstanceS_BSTextureDB->Release(entry);
    }

    void Reset() {
        E* previous = entry;
        if (previous) {
            entry = 0;
            BSTSingletonSDMBase_pinstanceS_BSTextureDB->Release(previous);
        }
    }

private:
    E* entry;
};
}

template <class First, class Second> struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return this->size; }
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }

    void Clear(bool freeStorage) {
        T* item = static_cast<T*>(this->data);
        if (item) {
            unsigned int count = this->size;
            if (count) {
                size_t remaining = count;
                do {
                    item->~T();
                    ++item;
                } while (--remaining);
            }
            if (freeStorage)
                this->Deallocate();
            this->size = 0;
        }
    }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class BSTempEffect : public NiRefObject {
public:
    enum Type { kShaderReferenceEffect = 10 };
    Type GetType() const {
        return (*reinterpret_cast<const Dispatch* const*>(this))->getType(this);
    }

private:
    struct Dispatch {
        void (*priorSlots[47])();
        Type (*getType)(const BSTempEffect*);
    };

    float lifetime;
    TESObjectCELL* cell;
    float age;
    bool initialized;
    unsigned int effectID;
};

class ReferenceEffect : public BSTempEffect {
protected:
    ReferenceEffectController* controller;
    ObjectRefHandle target;
    ObjectRefHandle aimTarget;
    uint16_t referenceFlags;
};

class BSMagicShaderParticles {
    unsigned char particleState[0x20];
};

class TESBoundObject;
class ShaderReferenceEffect : public ReferenceEffect {
public:
    virtual bool GetStackableMatch(BSTempEffect* effect) const;

private:
    typedef BSResource::RHandleType<BSResource::TextureEntry, BSResource::TextureDB> TextureHandle;
    typedef BSResource::RHandleType<BSResource::ModelEntry, BSResource::ModelDB> ModelHandle;
    typedef BSTTuple<TextureHandle, NiPointer<NiTexture>*> TextureRequest;
    enum { kNonStackable = 1 << 6 };

    void ClearTextureRequests();

    BSMagicShaderParticles particles;
    BSTArray<TextureRequest> textureRequests;
    BSTArray<NiPointer<NiAVObject> > attachedNodes;
    BSTArray<ModelHandle> modelRequests;
    BSTArray<NiPointer<NiAVObject> > modelNodes;
    uint32_t particleHandle;
    uint16_t particleHandleFlags;
    NiPointer<NiTexture> fillTexture;
    NiPointer<NiTexture> particleTexture;
    NiPointer<NiTexture> holesTexture;
    TESBoundObject* textureState;
    TESEffectShader* effectShader;
    BSEffectShaderData* effectShaderData;
    NiPointer<NiAVObject> attachRoot;
    float shaderTimesAndScales[4];
    unsigned int shaderFlags;
};

static_assert(sizeof(ReferenceEffect) == 0x48, "Reference effect layout");
static_assert(sizeof(ShaderReferenceEffect) == 0x120, "Shader reference effect layout");

// src: PC_PDB_2019 0x140c81710
void ShaderReferenceEffect::ClearTextureRequests()
{
    for (unsigned int index = 0; index < textureRequests.GetSize(); ++index)
        textureRequests[index].first.Reset();
    textureRequests.Clear(true);
}
}   // namespace ns_ShaderReferenceEffect_ClearTextureRequests

// @f4 0x140c81830  game/magic/ShaderReferenceEffect.cpp:374
namespace ns_ShaderReferenceEffect_RequestTexture {
// src: PDB 1.10.155
class SRE1830_Texture {};

// src: PDB 1.10.155
template <class T>
class SRE1830_Pointer {
public:
	T* m_pObject;
};

namespace {


// src: PDB 1.10.155
class SRE1830_BaseForm {
public:
	virtual ~SRE1830_BaseForm();
};

// src: PDB 1.10.155
class SRE1830_TexForm : public SRE1830_BaseForm {
public:
	BSFixedString TextureName;
};

// An entry of the texture database (BSResource::Entry holding a SRE1830_Pointer<SRE1830_Texture>).  src: PDB 1.10.155
struct SRE1830_DbEntry;

// One entry of SRE1830_Owner::SRE1830_RequestA: the texture DB entry plus the handle the caller asked for.
// src: PDB 1.10.155
struct SRE1830_Request {
	SRE1830_DbEntry* pEntry;
	SRE1830_Pointer<SRE1830_Texture>* spTexture;
};

// SRE1830_Owner::SRE1830_RequestA (BSTArray<SRE1830_Request, BSTArrayHeapAllocator>).  src: PDB 1.10.155
struct SRE1830_RequestArray {
	BSTArrayHeapAllocator Allocator;
	BSTArrayBase Base;
};

// One bucket of the texture DB's release queue.  src: PDB 1.10.155
struct SRE1830_Bucket {
	BSSpinLock Lock;             // 0x00
	uint32_t uiPad08;            // 0x08
	uint32_t uiPad0C;            // 0x0C
	SRE1830_DbEntry* pWrite;      // 0x10
};

// The DB's release queue: 64 buckets taken round robin, uiStep is the bucket the next release goes to.
// src: PDB 1.10.155
struct SRE1830_Queue {
	SRE1830_Bucket Buckets[64];
	volatile uint32_t uiStep;
};

// BSTextureDB's singleton object; the release queue starts at +0x22700.  src: PDB 1.10.155
struct SRE1830_EntryDB {
	uint8_t m_entryTables[0x22700];
	SRE1830_Queue ReleaseQueue;
};

extern SRE1830_EntryDB* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

// A handle on a texture DB entry.  src: PDB 1.10.155
struct SRE1830_Handle {
	SRE1830_Handle() : pEntry(nullptr) {}

	SRE1830_DbEntry* pEntry;
};

// src: PC_PDB_2019 0x141b6e100 (BSResource::EntryDBBaseUtil::ReleaseEntryAction)
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(SRE1830_DbEntry* apEntry);
// src: PC_PDB_2019 0x1400f06c0 (BSResource::EntryQueue::Push)
void BSResource_EntryQueue_Push_NiTexture(SRE1830_Bucket* apBucket, SRE1830_DbEntry* apEntry);
// src: PC_PDB_2019 0x141c96040 (BSTextureDB::Request)
void BSTextureDB_Request_char(const char* apPath, SRE1830_Handle* apHandle, bool abArg3, bool abArg4, uint32_t auiArg5,
                   uint32_t auiArg6, bool abArg7, bool abSRGB, bool abArg9);

// src: PDB 1.10.155
struct SRE1830_Owner {

	// The ReferenceEffect base and BSMagicShaderParticles Particles take the first 0x68 bytes.
	uint8_t m_unknown00[0x68];
	SRE1830_RequestArray SRE1830_RequestA;
};

// src: PC_PDB_2019 0x140c81830
void ShaderReferenceEffect_RequestTexture(SRE1830_Owner* self, SRE1830_TexForm* apTexture, SRE1830_Pointer<SRE1830_Texture>* aspTexture, bool abSRGB)
{
	if (!apTexture)
		return;

	if (apTexture->TextureName.QLength() == 0)
		return;

	SRE1830_Handle hhandle;
	BSTextureDB_Request_char(apTexture->TextureName.QString(), &hhandle, true, false, 0, 0, false, abSRGB, true);

	if (hhandle.pEntry != nullptr)
	{
		SRE1830_DbEntry* pEntry = hhandle.pEntry;
		hhandle.pEntry = nullptr;

		SRE1830_RequestArray& kRequests = self->SRE1830_RequestA;
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(&kRequests.Allocator);
		uint32_t uiIndex = kRequests.Base.AddUninitialized(kFunctor, kRequests.Allocator.capacity,
		                                                  sizeof(SRE1830_Request));
		SRE1830_Request* pRequest = static_cast<SRE1830_Request*>(kRequests.Allocator.data) + uiIndex;
		if (pRequest)
		{
			pRequest->pEntry = pEntry;
			pRequest->spTexture = aspTexture;
		}
		else if (pEntry)
		{
			// The array did not take the entry, so it goes back to the database.
			SRE1830_EntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
			if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry))
			{
				uint32_t uiBucket = pDB->ReleaseQueue.uiStep + 63;
				uiBucket &= 0x3F;
				BSResource_EntryQueue_Push_NiTexture(&pDB->ReleaseQueue.Buckets[uiBucket], pEntry);
			}
		}
	}

	SRE1830_DbEntry* pUnqueuedEntry = hhandle.pEntry;
	if (pUnqueuedEntry)
	{
		SRE1830_EntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
		if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pUnqueuedEntry))
		{
			uint32_t uiBucket = pDB->ReleaseQueue.uiStep + 63;
			uiBucket &= 0x3F;
			BSResource_EntryQueue_Push_NiTexture(&pDB->ReleaseQueue.Buckets[uiBucket], pUnqueuedEntry);
		}
	}
}

} // namespace
}   // namespace ns_ShaderReferenceEffect_RequestTexture

// @f4 0x140c819b0  game/magic/ShaderReferenceEffect.cpp:404
namespace ns_ShaderReferenceEffect_RequestTextures {
extern "C" void ShaderReferenceEffect_RequestTexture(void* self, void* a, void* b, uint8_t flag);

class TESEffectShader;
struct ShaderReferenceEffect {
    uint8_t unk00[0xd0];
    uint8_t unk_d0[8];
    uint8_t unk_d8[8];
    uint8_t unk_e0[0x10];
    TESEffectShader* pEffectData;
};

extern "C" void ShaderReferenceEffect_RequestTextures(ShaderReferenceEffect* self)
{
    void* rdx = self->pEffectData;
    if ((*(reinterpret_cast<uint8_t*>(rdx) + 0xe8) & 1) != 0) {
        return;
    }
    ShaderReferenceEffect_RequestTexture(self, reinterpret_cast<uint8_t*>(rdx) + 0xf8, self->unk_d0, 1);
    rdx = self->pEffectData;
    ShaderReferenceEffect_RequestTexture(self, reinterpret_cast<uint8_t*>(rdx) + 0x108, self->unk_d8, 0);
    rdx = self->pEffectData;
    ShaderReferenceEffect_RequestTexture(self, reinterpret_cast<uint8_t*>(rdx) + 0x118, self->unk_e0, 1);
}
}   // namespace ns_ShaderReferenceEffect_RequestTextures

// @f4 0x140c81a30  game/magic/ShaderReferenceEffect.cpp:417
namespace ns_ShaderReferenceEffect_CheckTextures {
class ShaderReferenceEffect;
extern bool BSMagicShaderParticles_QReady(void* arg);
extern void ShaderReferenceEffect_ClearTextureRequests(void* self);
extern void ShaderReferenceEffect_StartParticleShaders(void* self);
extern void BSTArray_ConditionalRemove_BSResource(void* arg1, uint32_t** arg2, uint32_t arg3);

bool ShaderReferenceEffect_CheckTextures(ShaderReferenceEffect* self)
{
    uint32_t flags = ((fields::ShaderReferenceEffect *)self)->uiFlags;
    uint32_t shifted = flags >> 3;
    uint32_t* pShifted = &shifted;
    if ((*pShifted & 1) != 0 && BSMagicShaderParticles_QReady((uint8_t*)self + 0x48)) {
        void* result = ((void* (*)(void*))(*(void***)self)[65])(self);
        if (result == 0) {
            goto done;
        }
        {
            uint32_t flags2 = ((fields::ShaderReferenceEffect *)self)->uiFlags;
            uint32_t shifted2 = flags2 >> 4;
            uint32_t* pShifted2 = &shifted2;
            if ((*pShifted2 & 1) != 0) {
                goto done;
            }
        }
        ShaderReferenceEffect_StartParticleShaders(self);
        ShaderReferenceEffect_ClearTextureRequests(self);
        ((fields::ShaderReferenceEffect *)self)->uiFlags |= 0x10;
        {
            uint32_t outFlags = ((fields::ShaderReferenceEffect *)self)->uiFlags;
            uint8_t b = (uint8_t)(outFlags >> 4);
            b &= 1;
            return b ? true : false;
        }
    }

    if (((fields::ShaderReferenceEffect *)self)->TextureRequestA_iSize != 0) {
        uint32_t counter = 0;
        uint32_t* counterPtr = &counter;
        BSTArray_ConditionalRemove_BSResource((uint8_t*)self + 0x68, &counterPtr, 0);
        if (counter == ((fields::ShaderReferenceEffect *)self)->TextureRequestA_iSize) {
            ((fields::ShaderReferenceEffect *)self)->uiFlags |= 8;
        }
    }

done:
    {
        uint32_t outFlags = ((fields::ShaderReferenceEffect *)self)->uiFlags;
        uint8_t b = (uint8_t)(outFlags >> 4);
        b &= 1;
        return b ? true : false;
    }
}
}   // namespace ns_ShaderReferenceEffect_CheckTextures

// @f4 0x140c81af0  game/magic/ShaderReferenceEffect.cpp:496
namespace ns_ShaderReferenceEffect_StartParticleShaders {
struct NiNode;
struct NiTexture;

struct NiObject;

struct TargetPointer {
    TESObjectREFR* ptr;
    TargetPointer() : ptr(0) {}
};

struct Handle {
    uint64_t value;
};

__declspec(noalias) void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Handle& handle, TargetPointer& result);

struct NiNode {
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual NiNode* unk20();
};

struct BSMagicShaderParticles {
    uint8_t unk00[0x10];
    uint8_t bHasData;
    uint8_t unk11[0xf];
    void BSMagicShaderParticles_Apply_NiNode(NiNode* node, uint32_t value);
};

void TESObjectCELL_AttachReference3D(TESObjectCELL* cell, TESObjectREFR* reference, bool first, bool second);

struct NiObject {
    virtual void unk00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void unk18();
    virtual NiNode* unk20();
};

struct ReferenceEffectController {
    virtual void unk00(); virtual void HandleEvent(); virtual void GetElapsedTime(); virtual void GetScale();
    virtual void SwitchAttachedRoot(); virtual void GetSourcePosition(); virtual void GetUseSourcePosition(); virtual void GetNoInitialFlare();
    virtual void GetEffectPersists(); virtual void GetGoryVisuals(); virtual void RemoveHitEffect(); virtual void GetTargetReference();
    virtual void GetHitEffectArt(); virtual void GetHitEffectShader(); virtual void GetManagerHandlesSaveLoad(); virtual void GetAttachRoot();
    virtual void GetParticleAttachExtent(); virtual void GetUseParticleAttachExtent(); virtual void GetDoParticles(); virtual void GetParticlesUseLocalSpace();
    virtual void GetUseRootWorldRotate();
    virtual bool GetIsRootActor();
};

struct GlobalState {
    uint8_t unk00[0x108];
    uint8_t unk108;
};

struct PlayerCharacter {
    virtual void unk00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void unk28(); virtual void unk30(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void unk190(); virtual void unk198();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame();
    virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing();
    virtual void unk260(); virtual void unk268(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer();
    virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition();
    virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem();
    virtual void unk380(); virtual void unk388(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation();
    virtual void GetMagicCaster(); virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround();
    virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData();
    virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach();
    virtual GlobalState* unk458(int mode);
};

extern PlayerCharacter* pPlayer_2;


struct TESEffectShader {
    uint8_t unk00[0xe8];
    uint32_t Data_uiFlags;
    uint8_t unkEC[8];
    uint8_t Data_ucBoneDepth;
    BSEffectShaderData* CreateEffectShaderData(NiObject* obj, NiTexture* a, NiTexture* b, NiTexture* c);
    unsigned int TESEffectShader_StartEffectShader(NiObject* obj, BSEffectShaderData* data, bool flag);
};

struct ShaderReferenceEffect {
    virtual void unk00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void unk18();
    virtual void unk20(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary();
    virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void Initialize(); virtual void Attach(); virtual void Detach(); virtual void Update();
    virtual void Get3D(); virtual void GetManagerHandlesSaveLoad(); virtual void GetClearWhenCellIsUnloaded(); virtual void GetType();
    virtual void SaveGame(); virtual void LoadGame(); virtual void FinishLoadGame(); virtual void IsInterfaceEffect();
    virtual void SetInterfaceEffect(); virtual void GetStackable(); virtual void GetStackableMatch(); virtual void Push();
    virtual void Pop(); virtual void HandleDeferredDeleteImpl(); virtual void Init(); virtual void Suspend();
    virtual void Resume(); virtual void Update3D(); virtual void ClearTarget(); virtual void UpdateParentCell();
    virtual void UpdatePosition();
    virtual NiObject* GetAttachRoot();

    uint8_t pad08[0x28];
    ReferenceEffectController* targetObj;
    Handle targetHandle;
    uint8_t pad40[8];
    BSMagicShaderParticles Particles;
    uint8_t pad68[0x68];
    NiTexture* shaderTexture;
    NiTexture* blockOutTexture;
    NiTexture* paletteTexture;
    uint8_t padE8[8];
    TESEffectShader* effectShader;
    BSEffectShaderData* shaderData;
    uint8_t pad100[0x18];
    uint32_t flags118;

    void StartParticleShaders();
};

extern uint8_t MagicNodeFilterFunction_address;
void CombinedNodeFilterFunction();

// src: PC_PDB_2019 0x140c81af0
void ShaderReferenceEffect::StartParticleShaders()
{
    TESObjectREFR* target;
    TESObjectREFR* matched = 0;
    TargetPointer sptarget;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(targetHandle, sptarget);

    NiObject* root = GetAttachRoot();
    target = sptarget.ptr;

    if (Particles.bHasData && root)
    {
        uint32_t applyFlags = effectShader->Data_ucBoneDepth;
        NiNode* node = root->unk20();
        Particles.BSMagicShaderParticles_Apply_NiNode(node, applyFlags);
        if (target && target->pParentCell)
            TESObjectCELL_AttachReference3D(target->pParentCell, target, false, true);
    }

    bool flag = targetObj ? targetObj->GetIsRootActor() : false;

    if (target)
        matched = (target->cFormType == 0x41) ? target : 0;
    if (matched && !flag && !targetObj)
        flag = true;

    if (target == reinterpret_cast<TESObjectREFR*>(pPlayer_2))
    {
        if (pPlayer_2->unk458(0))
        {
            GlobalState* state = pPlayer_2->unk458(0);
            if ((static_cast<uint8_t>(~state->unk108) & 1) != 0)
                flags118 |= 1;
            else
                flags118 &= ~1u;
        }
    }

    if (!(effectShader->Data_uiFlags & 1))
    {
        if (!shaderData)
            shaderData = effectShader->CreateEffectShaderData(root, shaderTexture, blockOutTexture, paletteTexture);
        if (flag)
        {
            uint8_t selector = static_cast<uint8_t>(effectShader->Data_uiFlags >> 10) & 1;
            shaderData->pNodeFilterFunction = selector
                ? reinterpret_cast<void*>(&CombinedNodeFilterFunction) : &MagicNodeFilterFunction_address;
        }
        effectShader->TESEffectShader_StartEffectShader(root, shaderData, false);
    }

    if (target)
        target->DecRefCount();
}
}   // namespace ns_ShaderReferenceEffect_StartParticleShaders

// @f4 0x140c81e70  game/magic/ShaderReferenceEffect.cpp:437
namespace ns_ShaderReferenceEffect_lambda_37f25bcc_operator_call {
// Texture swap bookkeeping lambda from ShaderReferenceEffect: counts the
// textures whose resource entries are ready (fetching the texture when the
// slot is still empty) and flags failed / released entries for removal.

class NiTexture;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

namespace BSResource {

struct EntryBase {
    void* pUnknown00;
    unsigned int uiUnknown08;
    volatile unsigned int uiCtrl;  // shared control word; bits 28-30 hold the load state
};

template <class T, class CArgsT>
class Entry : public EntryBase {
public:
    T data;
};

template <class Traits>
class EntryDB;

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {
    };
};

template <class EntryT, class DB>
class RHandleType {
public:
    unsigned int GetState() const { return pEntry->uiCtrl & 0x70000000; }
    bool IsLoaded() const
    {
        if (!pEntry)
            return false;
        unsigned int uiState = GetState();
        return uiState == 0x30000000 || uiState == 0x40000000;
    }
    bool IsInvalid() const
    {
        bool bResult = false;
        if (pEntry) {
            unsigned int uiState = GetState();
            bResult = uiState == 0x50000000 || uiState == 0;
        }
        return bResult;
    }

    EntryT* pEntry;
};

}  // namespace BSResource

namespace BSTextureDB {
struct DBTraits {
};
typedef BSResource::EntryDB<DBTraits> DB;
typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<DBTraits, DB>::CArgs> EntryType;
typedef BSResource::RHandleType<EntryType, DB> Handle;

void GetTextureFromHandle(NiPointer<NiTexture>& arTexture, Handle& arHandle);
}  // namespace BSTextureDB

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

struct TexturePair {
    BSTextureDB::Handle first;
    NiPointer<NiTexture>* second;
};

struct ShaderReferenceEffect_lambda_37f25bcc_operator_call_Lambda {
    BSContainer::ForEachResult ShaderReferenceEffect_lambda_37f25bcc_operator_call(TexturePair& arPair, bool& arbRemove) const;

    unsigned int& uiLoadedCount;
};

// src: PC_PDB_2019 0x140c81e70
BSContainer::ForEachResult ShaderReferenceEffect_lambda_37f25bcc_operator_call_Lambda::ShaderReferenceEffect_lambda_37f25bcc_operator_call(TexturePair& arPair, bool& arbRemove) const
{
    if (arPair.first.IsLoaded()) {
        if (!arPair.second->m_pObject)
            BSTextureDB::GetTextureFromHandle(*arPair.second, arPair.first);
        ++uiLoadedCount;
        return BSContainer::kContinue;
    }
    arbRemove = arPair.first.IsInvalid();
    return BSContainer::kContinue;
}
}   // namespace ns_ShaderReferenceEffect_lambda_37f25bcc_operator_call

// @f4 0x140c81f00  game/magic/ShaderReferenceEffect.cpp:472
namespace ns_MagicNodeFilterFunction {
// Same code as 0x140ae29d0 (matched). Original name unknown.

extern void* FixedStrings_strHeadMagicNode;
extern void* FixedStrings_strLeftMagicNode;
extern void* FixedStrings_strRightMagicNode;

bool MagicNodeFilterFunction(void* const* arNodeName)
{
    void* value = *arNodeName;
    if (value == FixedStrings_strHeadMagicNode || value == FixedStrings_strLeftMagicNode || value == FixedStrings_strRightMagicNode) {
        return true;
    }
    return false;
}
}   // namespace ns_MagicNodeFilterFunction

// @f4 0x140c81f30  game/magic/ShaderReferenceEffect.cpp:487
namespace ns_CombinedNodeFilterFunction {
extern "C" bool WeaponUtils_IsWeaponAttachBone(void* self);
extern "C" void* FixedStrings_strHeadMagicNode;
extern "C" void* FixedStrings_strLeftMagicNode;
extern "C" void* FixedStrings_strRightMagicNode;

extern "C" bool CombinedNodeFilterFunction(void* arNodeName)
{
    if (WeaponUtils_IsWeaponAttachBone(arNodeName)) {
        return true;
    }
    void* v = *reinterpret_cast<void**>(arNodeName);
    if (v == FixedStrings_strHeadMagicNode || v == FixedStrings_strLeftMagicNode || v == FixedStrings_strRightMagicNode) {
        return true;
    }
    return false;
}
}   // namespace ns_CombinedNodeFilterFunction

// @f4 0x140c81f90  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool ShaderReferenceEffect_lambda_ac39cb0b_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140c82010  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ShaderReferenceEffect_lambda_8a093397_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool ShaderReferenceEffect_lambda_8a093397_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_ShaderReferenceEffect_lambda_8a093397_operator_call

// @f4 0x140c82090  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ShaderReferenceEffect_lambda_ff347edb_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ShaderReferenceEffect_lambda_ff347edb_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ShaderReferenceEffect_lambda_ff347edb_operator_call

// @f4 0x140c82120  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ShaderReferenceEffect_lambda_931a34ae_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ShaderReferenceEffect_lambda_931a34ae_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ShaderReferenceEffect_lambda_931a34ae_operator_call

// @f4 0x140c82140  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ShaderReferenceEffect_lambda_931a34ae_helper_func_cdecl {
struct GlobalManager;
struct ManagedItem;

extern GlobalManager* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(GlobalManager* manager, ManagedItem* item);

// Hands the item to the global manager; always succeeds.
bool ShaderReferenceEffect_lambda_931a34ae_helper_func_cdecl(ManagedItem* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ShaderReferenceEffect_lambda_931a34ae_helper_func_cdecl

// @f4 0x140c82190  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ShaderReferenceEffect_lambda_6a67d0fb_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ShaderReferenceEffect_lambda_6a67d0fb_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ShaderReferenceEffect_lambda_6a67d0fb_operator_call

// @f4 0x140c821e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ShaderReferenceEffect_lambda_6a67d0fb_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ShaderReferenceEffect_lambda_6a67d0fb_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ShaderReferenceEffect_lambda_6a67d0fb_helper_func_cdecl

// @f4 0x140c82280  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ShaderReferenceEffect_lambda_f48876d2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ShaderReferenceEffect_lambda_f48876d2_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ShaderReferenceEffect_lambda_f48876d2_operator_call

// @f4 0x140c822d0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ShaderReferenceEffect_lambda_f48876d2_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140c82330  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_BSResource {
struct SceneObject;
struct ResourceEntry {
  unsigned name[3];
  volatile unsigned control;
  unsigned state() const { return control & 0x70000000; }
};
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(ResourceEntry *);
struct ReleaseQueue {
  void *lock, *head, *tail;
};
extern void BSResource_EntryQueue_Push_NiTexture(ReleaseQueue *, ResourceEntry *);
struct ReleaseBuckets {
  ReleaseQueue releases[64];
  volatile unsigned step;
  void enqueue(ResourceEntry *entry, unsigned bucket) {
    BSResource_EntryQueue_Push_NiTexture(&releases[bucket % 64], entry);
  }
  void release(ResourceEntry *entry) { enqueue(entry, step + 63); }
};
struct ModelDatabase {
  char entryStorage[0x22700];
  ReleaseBuckets pending;
};
extern ModelDatabase *BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSTextureDB_GetTextureFromHandle(SceneObject *&, ResourceEntry *const &);
struct PendingModel {
  ResourceEntry *entry;
  SceneObject **output;
  bool ready() const {
    if (!entry)
      return false;
    unsigned state = entry->state();
    return state == 0x30000000 || state == 0x40000000;
  }
  bool failed() const {
    bool failed = false;
    if (entry) {
      unsigned state = entry->state();
      failed = state == 0x50000000 || state == 0;
    }
    return failed;
  }
  void release() {
    ResourceEntry *old = entry;
    if (old) {
      ModelDatabase *db = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(old))
        db->pending.release(old);
    }
  }
};
struct PendingModels;
struct ModelIterator {
  PendingModel *item;
  ModelIterator(PendingModels &models, unsigned index);
  ModelIterator(const ModelIterator &other) : item(other.item) {}
  ~ModelIterator() {}
  ModelIterator &operator=(const ModelIterator &other) {
    if (this != &other)
      item = other.item;
    return *this;
  }
  bool operator!=(const ModelIterator &other) const {
    return item != other.item;
  }
};
struct PendingModels {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  PendingModel *entries() const {
    return static_cast<PendingModel *>(storage.data);
  }
  bool empty() const { return count.size == 0; }
  void BSTArray_Remove_RHandleType(unsigned, unsigned);
};

inline ModelIterator::ModelIterator(PendingModels &models, unsigned index) {
  item = models.empty() ? 0 : models.entries() + index;
}
struct ModelVisitor {
  unsigned *completed;
  int operator()(PendingModel &item, bool &remove) const {
    remove = false;
    if (item.ready()) {
      if (!*item.output)
        BSTextureDB_GetTextureFromHandle(*item.output, item.entry);
      ++*completed;
    } else
      remove = item.failed();
    return 1;
  }
};
void BSTArray_ConditionalRemove_BSResource(PendingModels &models, const ModelVisitor &aFunctor,
                   bool abRemoveFast) {
  ModelIterator it(models, 0);
  int action = 1;
  while (it != ModelIterator(models, models.count.size) && action == 1) {
    bool remove;
    action = aFunctor(*it.item, remove);
    if (remove) {
      if (abRemoveFast) {
        unsigned index = static_cast<unsigned>(it.item - models.entries());
        unsigned remaining = models.count.size - index - 1;
        unsigned moved = remaining < 1 ? remaining : 1;
        models.entries()[index].release();
        unsigned source = models.count.size - moved;
        models.count.MoveItems(models.entries(), index, source, moved,
                               sizeof(PendingModel));
        --models.count.size;
        it = ModelIterator(models, index);
      } else {
        unsigned index = static_cast<unsigned>(it.item - models.entries());
        models.BSTArray_Remove_RHandleType(index, 1);
        it = ModelIterator(models, index);
      }
    } else {
      ++it.item;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_BSResource

// @f4 0x140c82570  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_NiTexture {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_NiTexture(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_NiTexture

// @f4 0x140c82590  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ShaderReferenceEffect {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_ShaderReferenceEffect(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_ShaderReferenceEffect

// @f4 0x140c82630  shared/tempeffects/BSTempEffect.h:89
namespace ns_ConcreteTempEffectFactory_ShaderReferenceEffect_10_ctor {
void ITempEffectFactory_RegisterFactory(uint8_t kind, void* object);
extern char ConcreteTempEffectFactory_ShaderReferenceEffect_10_vftable[];

// src: reasoned name (a constructor body written out: stores the vtable ConcreteTempEffectFactory_ShaderReferenceEffect_10_vftable, then registers the object with
// ITempEffectFactory_RegisterFactory under kind 10).
void** ConcreteTempEffectFactory_ShaderReferenceEffect_10_ctor(void** object)
{
    object[0] = ConcreteTempEffectFactory_ShaderReferenceEffect_10_vftable;
    ITempEffectFactory_RegisterFactory(10, object);
    return object;
}
}   // namespace ns_ConcreteTempEffectFactory_ShaderReferenceEffect_10_ctor

// @f4 0x140c82680  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_NiTexture {
void BSTArray_Clear_NiTexture(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_NiTexture(void* apArg1)
{
    BSTArray_Clear_NiTexture(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_NiTexture

// @f4 0x140c826d0
namespace ns_BSTTuple_dtor_BSResource {
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_NiTexture(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_NiTexture(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[64];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (64U - 1U);
        Buckets[s & (64U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr {
    uint64_t aHeader[17632];
    BucketQueue ReleaseQueue;
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

struct RHandle {
    EntryNode* pEntry;
    ~RHandle();
};

// src: PC_PDB_2019 0x140c826d0
RHandle::~RHandle() {
    EntryNode* entry = pEntry;
    if (entry) {
        EntryDBMgr* db = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace ns_BSTTuple_dtor_BSResource

// @f4 0x140c82730  shared/tempeffects/BSTempEffect.h:96
namespace ns_ConcreteTempEffectFactory_ShaderReferenceEffect_10_dtor {
class ShaderReferenceEffect;

void ITempEffectFactory_UnregisterFactory(uint8_t effectType);

class ITempEffectFactory
{
public:
    virtual ~ITempEffectFactory() throw() {}
};

template <class Effect, int Type>
class ConcreteTempEffectFactory : public ITempEffectFactory
{
public:
    virtual ~ConcreteTempEffectFactory() throw() { ITempEffectFactory_UnregisterFactory(Type); }
    void ConcreteTempEffectFactory_ShaderReferenceEffect_10_dtor();
};

template <>
void ConcreteTempEffectFactory<ShaderReferenceEffect, 10>::ConcreteTempEffectFactory_ShaderReferenceEffect_10_dtor()
{
    this->ConcreteTempEffectFactory::~ConcreteTempEffectFactory();
}
}   // namespace ns_ConcreteTempEffectFactory_ShaderReferenceEffect_10_dtor

// @f4 0x140c827b0
namespace ns_BSTTuple_scalar_deleting_dtor_BSResource {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
unsigned char BSResource_EntryDBBaseUtil_ReleaseEntryAction(void*);
void BSResource_EntryQueue_Push_NiTexture(void*, void*);

struct Tuple {
    void* entry;
};

struct DB {
    uint8_t pad0[0x22700];
    uint8_t queues[1];
    uint8_t pad22701[0x5ff];
    uint32_t counter;
};

void* BSTTuple_scalar_deleting_dtor_BSResource(Tuple* apArg1, uint32_t apArg2)
{
    void* entry = apArg1->entry;
    if (entry != 0)
    {
        DB* db = (DB*)BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry) != 0)
        {
            uint32_t c = db->counter;
            const uint32_t& q = c + 0x3f;
            uint64_t idx = q % 64;
            uint64_t offset = (idx + idx * 2) * 8;
            BSResource_EntryQueue_Push_NiTexture((uint8_t*)db + 0x22700 + offset, entry);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTTuple_scalar_deleting_dtor_BSResource

// @f4 0x140c82860
namespace ns_ConcreteTempEffectFactory_ShaderReferenceEffect_10_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char ITempEffectFactory_vftable[];
extern unsigned char ConcreteTempEffectFactory_ShaderReferenceEffect_10_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* ITempEffectFactory_UnregisterFactory(unsigned char, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ConcreteTempEffectFactory_ShaderReferenceEffect_10_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = ConcreteTempEffectFactory_ShaderReferenceEffect_10_vftable;
    ITempEffectFactory_UnregisterFactory(0xa, apArg2);
    apArg1->m0 = ITempEffectFactory_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ConcreteTempEffectFactory_ShaderReferenceEffect_10_scalar_deleting_dtor

// @f4 0x140c828d0
namespace ns_ShaderReferenceEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ShaderReferenceEffect;

void ShaderReferenceEffect_dtor(ShaderReferenceEffect* object);  // ShaderReferenceEffect's destructor

// src: RTTI (slot 0 of ShaderReferenceEffect's vtable, .?AVShaderReferenceEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ShaderReferenceEffect* object, unsigned int flags)
{
    ShaderReferenceEffect_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ShaderReferenceEffect_scalar_deleting_dtor

// @f4 0x140c82930  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_NiTexture {
// src: PC_PDB_2019 0x140c82930
struct Handle { uint64_t h; };
struct Tuple { Handle a; void* b; };
struct Functor { void** vtbl; void* allocator; };
struct Array { void* data; uint32_t capacity; uint32_t pad; BSTArrayBase base; };
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* self, Functor* f, uint32_t capacity, uint32_t itemSize);
uint32_t Add(Array* self, Tuple* amValue) {
    void** pb = &amValue->b;
    Functor f; f.vtbl = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable; f.allocator = self;
    uint32_t index = BSTArrayBase_AddUninitialized(&self->base, &f, self->capacity, 16);
    Tuple* dst = (Tuple*)((char*)self->data + (uint64_t)index * 16);
    if (dst) {
        uint64_t ha = amValue->a.h;
        dst->a.h = ha;
        amValue->a.h = 0;
        dst->b = *pb;
    }
    return index;
}
}   // namespace ns_BSTArray_Add_NiTexture

// @f4 0x140c829a0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_NiTexture {
struct BSTTupleBSResource_RHandleTypeBSResource_EntryNiPointerNiTextureBSResource_EntryDBTraitsBSTextureDB_DBTraitsBSResource_EntryDBBSTextureDB_DBTraits_CArgsBSResource_EntryDBBSTextureDB_DBTraitsNiPointerNiTexture;  // BSTTuple<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>,BSResource::EntryDB<BSTextureDB::DBTraits>>,NiPointer<NiTexture>*>

// BSTArray<BSTTuple<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>,BSResource::EntryDB<BSTextureDB::DBTraits>>,NiPointer<NiTexture>*>, BSTArrayHeapAllocator>
struct BSTTupleBSResource_RHandleTypeBSResource_EntryNiPointerNiTextureBSResource_EntryDBTraitsBSTextureDB_DBTraitsBSResource_EntryDBBSTextureDB_DBTraits_CArgsBSResource_EntryDBBSTextureDB_DBTraitsNiPointerNiTextureArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSResource_RHandleTypeBSResource_EntryNiPointerNiTextureBSResource_EntryDBTraitsBSTextureDB_DBTraitsBSResource_EntryDBBSTextureDB_DBTraits_CArgsBSResource_EntryDBBSTextureDB_DBTraitsNiPointerNiTextureArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>,BSResource::EntryDB<BSTextureDB::DBTraits>>,NiPointer<NiTexture>*>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_NiTexture

// @f4 0x140c829e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_NiTexture {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSTextureDB;

extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);               // ReleaseEntryAction
extern void BSResource_EntryQueue_Push_NiTexture(void* bucket, void* entry); // EntryQueue::Push

// A 16-byte element of the array: a handle to the entry and a texture pointer.
struct TextureElement {
    void* entry;
    void* texture;
};

// A 24-byte release-queue bucket.
struct ReleaseBucket {
    char data[24];
};

// The texture entry database singleton.  // src: PDB 1.10.155
struct EntryDbSingleton {
    char pad[0x22700];
    ReleaseBucket buckets[64];
    volatile unsigned int uiStep;
};

struct TextureArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// BSTArray<BSTTuple<...>, BSTArrayHeapAllocator>::Clear  // src: PDB 1.10.155
extern "C" void BSTArray_Clear_NiTexture(TextureArray* self, bool abFreeMemory)
{
    TextureElement* pBuffer = (TextureElement*)self->data;
    if (pBuffer == nullptr)
        return;
    uint32_t iSize = self->size;
    if (iSize != 0)
    {
        unsigned __int64 i = iSize;
        do
        {
            void* entry = pBuffer->entry;
            if (entry != nullptr)
            {
                EntryDbSingleton* db = (EntryDbSingleton*)BSTSingletonSDMBase_pinstanceS_BSTextureDB;
                if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
                {
                    unsigned int uiIndex = db->uiStep + 63;
                    uiIndex &= 0x3F;
                    ReleaseBucket* bucket = &db->buckets[uiIndex];
                    BSResource_EntryQueue_Push_NiTexture(bucket, entry);
                }
            }
            ++pBuffer;
        } while (--i != 0);
    }
    if (abFreeMemory)
        self->Deallocate();
    self->size = 0;
}
}   // namespace ns_BSTArray_Clear_NiTexture

// @f4 0x140c82a90  shared/tempeffects/BSTempEffect.h:104
namespace ns_ConcreteTempEffectFactory_ShaderReferenceEffect_10_Create {
class MemoryManager;
class ShaderReferenceEffect;
enum class TEMP_EFFECT_TYPE : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern ShaderReferenceEffect* ShaderReferenceEffect_ctor(void* storage);

template <class Effect, TEMP_EFFECT_TYPE Type>
class ConcreteTempEffectFactory;

template <>
class ConcreteTempEffectFactory<ShaderReferenceEffect, static_cast<TEMP_EFFECT_TYPE>(10)> {
public:
    virtual ~ConcreteTempEffectFactory();
    virtual ShaderReferenceEffect* Create();
};

// src: RTTI identifies the factory specialization. Create describes the guarded construction.
ShaderReferenceEffect* ConcreteTempEffectFactory<ShaderReferenceEffect, static_cast<TEMP_EFFECT_TYPE>(10)>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x120;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return ShaderReferenceEffect_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteTempEffectFactory_ShaderReferenceEffect_10_Create

// @f4 0x140c82ae0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_NiTexture {
class NiTexture;
namespace BSTextureDB { struct DBTraits; }
namespace BSResource {
    template<class T, class Args> class Entry;
    template<class Traits> class EntryDB {
    public:
        struct ReleaseQueue { size_t lock; void* head; void** tail; };
        struct EntryBucketQueue {
            ReleaseQueue buckets[64];
            volatile unsigned step;
            template<class T> void enqueue(T* entry, unsigned bucket) {
                BSResource_EntryQueue_Push_NiTexture(&buckets[bucket % 64], entry);
            }
            template<class T> void release(T* entry) { enqueue(entry, step + 63); }
        };
        unsigned char state[0x22700];
        EntryBucketQueue releaseQueue;
    };
    template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };
    template<class T, class DB> class RHandleType {
    public:
        T* entry;
        ~RHandleType();
    };
}
typedef BSResource::EntryDB<BSTextureDB::DBTraits> TextureDB;
typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, TextureDB>::CArgs> TextureEntry;
typedef BSResource::RHandleType<TextureEntry, TextureDB> TextureHandle;
extern TextureDB* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(TextureEntry*);
extern void BSResource_EntryQueue_Push_NiTexture(TextureDB::ReleaseQueue*, TextureEntry*);

template<> inline TextureHandle::~RHandleType() {
    if (entry) {
        TextureDB* db = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        TextureEntry* released = entry;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(released))
            db->releaseQueue.release(released);
    }
}

template<class A, class B> struct BSTTuple { A first; B second; };
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};
typedef BSTTuple<TextureHandle, NiPointer<NiTexture>*> Item;

template<>
// src: PC_PDB_2019 0x140c82ae0
void BSTArray<Item, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    Item* first = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~Item();
}
}   // namespace ns_BSTArray_DestructItems_NiTexture

// @f4 0x140c82ba0  game/magic/ShaderReferenceEffect.h:63
namespace ns_ShaderReferenceEffect_GetRTTI {
struct NiRTTI;
extern const NiRTTI ShaderReferenceEffect_ms_RTTI;

class ShaderReferenceEffect {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* ShaderReferenceEffect::GetRTTI() const
{
    return &ShaderReferenceEffect_ms_RTTI;
}
}   // namespace ns_ShaderReferenceEffect_GetRTTI

// @f4 0x140c82bb0  shared/tesforms/objects/TESEffectShader.h:172
namespace ns_TESEffectShader_GetTextureShaderTexture {
    struct TESEffectShader { char m_pad[1];
    TESEffectShader* GetTextureShaderTexture();
};
TESEffectShader* TESEffectShader::GetTextureShaderTexture() { return (TESEffectShader*)(this + 0xf8); }
}   // namespace ns_TESEffectShader_GetTextureShaderTexture

// @f4 0x140c82bc0  game/magic/ShaderReferenceEffect.h:99
namespace ns_ShaderReferenceEffect_GetType {
class ShaderReferenceEffect;

unsigned int ShaderReferenceEffect_GetType(const ShaderReferenceEffect*)
{
    return REFERENCE_EFFECT_SHADER;
}
}   // namespace ns_ShaderReferenceEffect_GetType

// @f4 0x140c82bd0  game/magic/ShaderReferenceEffect.h:110
// Reasoned: a flag word at 0x118 tested by bit index.
struct ShaderReferenceEffect_IsFlagSet_Object
{
    bool ShaderReferenceEffect_IsFlagSet(uint32_t bit) const;

    uint8_t  unk000[0x118];
    uint32_t flags; // 0x118
};

bool ShaderReferenceEffect_IsFlagSet_Object::ShaderReferenceEffect_IsFlagSet(uint32_t bit) const
{
    return ((flags & (1 << bit)) != 0) ? true : false;
}

// @f4 0x140c82be0  game/magic/ShaderReferenceEffect.h:107
// src: reasoned name (a flag test: bit 1 of the uint32_t at offset 0x118; its real name is not known yet).
uint8_t ShaderReferenceEffect_IsInterfaceEffect(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x118) & 0x2) != 0;
}

// @f4 0x140c82bf0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_RHandleType {
struct BSTTupleBSResource_RHandleTypeBSResource_EntryNiPointerNiTextureBSResource_EntryDBTraitsBSTextureDB_DBTraitsBSResource_EntryDBBSTextureDB_DBTraits_CArgsBSResource_EntryDBBSTextureDB_DBTraitsNiPointerNiTexture;  // BSTTuple<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>,BSResource::EntryDB<BSTextureDB::DBTraits>>,NiPointer<NiTexture>*>

// BSTArray<BSTTuple<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>,BSResource::EntryDB<BSTextureDB::DBTraits>>,NiPointer<NiTexture>*>, BSTArrayHeapAllocator>
struct BSTTupleBSResource_RHandleTypeBSResource_EntryNiPointerNiTextureBSResource_EntryDBTraitsBSTextureDB_DBTraitsBSResource_EntryDBBSTextureDB_DBTraits_CArgsBSResource_EntryDBBSTextureDB_DBTraitsNiPointerNiTextureArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleBSResource_RHandleTypeBSResource_EntryNiPointerNiTextureBSResource_EntryDBTraitsBSTextureDB_DBTraitsBSResource_EntryDBBSTextureDB_DBTraits_CArgsBSResource_EntryDBBSTextureDB_DBTraitsNiPointerNiTextureArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(BSTTuple<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>,BSResource::EntryDB<BSTextureDB::DBTraits>>,NiPointer<NiTexture>*>) */);
}
}   // namespace ns_BSTArray_MoveItems_RHandleType

// @f4 0x140c82c90  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_RHandleType {
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *apEntry);
extern void BSResource_EntryQueue_Push_NiTexture(void *self, void *apEntry);

class NiTexture;
namespace BSTextureDB { struct DBTraits; }
namespace BSResource {
    template<class T, class Args> class Entry;
    template<class Traits> class EntryDB {
    public:
        struct ReleaseQueue { size_t lock; void* head; void** tail; };
        struct EntryBucketQueue {
            ReleaseQueue buckets[64];
            volatile unsigned step;
            template<class T> void enqueue(T* entry, unsigned bucket) {
                BSResource_EntryQueue_Push_NiTexture(&buckets[bucket % 64], entry);
            }
            template<class T> void release(T* entry) { enqueue(entry, step + 63); }
        };
        unsigned char state[0x22700];
        EntryBucketQueue releaseQueue;
    };
    template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };
    template<class T, class DB> class RHandleType {
    public:
        T* entry;
        ~RHandleType();
    };
}
typedef BSResource::EntryDB<BSTextureDB::DBTraits> TextureDB;
typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, TextureDB>::CArgs> TextureEntry;
typedef BSResource::RHandleType<TextureEntry, TextureDB> TextureHandle;
extern TextureDB* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

template<> inline TextureHandle::~RHandleType() {
    if (entry) {
        TextureDB* db = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        TextureEntry* released = entry;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(released))
            db->releaseQueue.release(released);
    }
}

template<class A, class B> struct BSTTuple { A first; B second; };
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};
typedef BSTTuple<TextureHandle, NiPointer<NiTexture>*> Item;

extern void BSTArray_DestructItems_RHandleType(void* self, unsigned int aiStartIndex, unsigned int aiCount);

template<>
// src: PC_PDB_2019 0x140c82c90
void BSTArray<Item, BSTArrayHeapAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        Item* next = static_cast<Item*>(data);
        if (next) {
            for (unsigned i = 0, count = size; i < count; ++i, ++next)
                next->~Item();
            size = 0;
        }
    } else {
        BSTArray_DestructItems_RHandleType(this, aiIndex, aiHowMany);
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(Item));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_RHandleType

// @f4 0x140c82d70  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_RHandleType {
struct Entry {
    void* key;
    void* value;
};

struct Iterator {
    Iterator(Entry* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    Entry* ptr;
};

struct EntryArray {
    Iterator BSTArray_RemoveAt_BSResource(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void BSTArray_Remove_RHandleType(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator EntryArray::BSTArray_RemoveAt_BSResource(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    BSTArray_Remove_RHandleType(index, 1);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_RemoveAt_RHandleType

// @f4 0x140c82de0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_BSTTuple_BSResource_RHandleType_ShaderReferenceEffect {
struct Entry {
    void* key;
    void* value;
};

struct Iterator {
    Iterator(Entry* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    Entry* ptr;
};

struct EntryArray {
    Iterator BSTArray_RemoveFast_BSTTuple_BSResource_RHandleType_ShaderReferenceEffect(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void BSTArray_RemoveFast_BSTTuple_BSResource_RHandleType_ShaderReferenceEffect_2(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator EntryArray::BSTArray_RemoveFast_BSTTuple_BSResource_RHandleType_ShaderReferenceEffect(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    BSTArray_RemoveFast_BSTTuple_BSResource_RHandleType_ShaderReferenceEffect_2(index, 1);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_RemoveFast_BSTTuple_BSResource_RHandleType_ShaderReferenceEffect

// @f4 0x140c82e50  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTTuple_BSResource_RHandleType_ShaderReferenceEffect_2 {
// Stand-in for the array owner (Q5 flagged until include/ has the class).
class Array {
public:
    void* items;         // +0x00
    uint64_t unk08;      // +0x08
    BSTArrayBase base;   // +0x10

    void BSTArray_RemoveFast_BSTTuple_BSResource_RHandleType_ShaderReferenceEffect_2(int a2, int a3);
};

extern void BSTArray_DestructItems_RHandleType(Array*, int, int);

void Array::BSTArray_RemoveFast_BSTTuple_BSResource_RHandleType_ShaderReferenceEffect_2(int aiIndex, int aiHowMany)
{
    uint32_t t = base.size;
    uint32_t n = (uint32_t)aiHowMany;
    t = t - (uint32_t)aiIndex - (uint32_t)aiHowMany;
    if (t < (uint32_t)aiHowMany) {
        n = t;
    }
    BSTArray_DestructItems_RHandleType(this, aiIndex, aiHowMany);
    base.MoveItems(items, aiIndex, base.size - n, n, 0x10);
    base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTTuple_BSResource_RHandleType_ShaderReferenceEffect_2

// @f4 0x140c82f00  game/magic/ShaderReferenceEffect.h:108
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt118Mask2(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[70] |= 0x2;
    } else {
        fields[70] &= ~0x2;
    }
}

// @f4 0x140c82f20  bsshader/shaders/BSEffectShaderData.h:339
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void BSEffectShaderData_SetNodeFilterFunction(UnkObject* self, void* value) {
    self->unk08 = value;
}

// @f4 0x140c82f30  bscore/BSTArray.inl:286
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_RHandleType(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}

// @f4 0x140c82f50  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_end_RHandleType(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        *dest = self->unk_0x00 + offset;
    }

    return dest;
}

// @f4 0x142a982c0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ShaderReferenceEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ShaderReferenceEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ShaderReferenceEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ShaderReferenceEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ShaderReferenceEffect

// @f4 0x142a982f0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ShaderReferenceEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a98300  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ShaderReferenceEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ShaderReferenceEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ShaderReferenceEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ShaderReferenceEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ShaderReferenceEffect

// @f4 0x142a98310  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ShaderReferenceEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ShaderReferenceEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ShaderReferenceEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ShaderReferenceEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ShaderReferenceEffect

// @f4 0x142a98320  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ShaderReferenceEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ShaderReferenceEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ShaderReferenceEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ShaderReferenceEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ShaderReferenceEffect

// @f4 0x142a98330  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ShaderReferenceEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ShaderReferenceEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ShaderReferenceEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ShaderReferenceEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ShaderReferenceEffect

// @f4 0x142a98340  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ShaderReferenceEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ShaderReferenceEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ShaderReferenceEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ShaderReferenceEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ShaderReferenceEffect

// @f4 0x142a98350  game/magic/ShaderReferenceEffect.cpp:57
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t ShaderReferenceEffect_ms_RTTI;
extern uint8_t ReferenceEffect_ms_RTTI;
}

// src: string ShaderReferenceEffect; registers this Gamebryo type.
void RegisterType_ShaderReferenceEffect()
{
    NiRTTI_ctor(&ShaderReferenceEffect_ms_RTTI, "ShaderReferenceEffect", &ReferenceEffect_ms_RTTI);
}

// @f4 0x142a98370  bscore/bscoremath.h:47
namespace ns_init_DEG_15_ShaderReferenceEffect {
extern float DEG_1_ShaderReferenceEffect;
extern float real_41700000;
extern float DEG_15_ShaderReferenceEffect;

void init_DEG_15_ShaderReferenceEffect()
{
	DEG_15_ShaderReferenceEffect = real_41700000 * DEG_1_ShaderReferenceEffect;
}
}   // namespace ns_init_DEG_15_ShaderReferenceEffect

// @f4 0x142a98390  bscore/bscoremath.h:44
namespace ns_init_DEG_1_ShaderReferenceEffect {
extern float DEG_TO_RAD_ShaderReferenceEffect;
extern float DEG_1_ShaderReferenceEffect;

void init_DEG_1_ShaderReferenceEffect()
{
    DEG_1_ShaderReferenceEffect = DEG_TO_RAD_ShaderReferenceEffect;
}
}   // namespace ns_init_DEG_1_ShaderReferenceEffect

// @f4 0x142a983b0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ShaderReferenceEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ShaderReferenceEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ShaderReferenceEffect, 0);
}

// @f4 0x142a983c0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_ShaderReferenceEffect {
extern float fHk2BSScaleSC_ShaderReferenceEffect;
extern float fBS2HkScaleSC_ShaderReferenceEffect;

float init_bhkConvert_fBS2HkScaleSC_ShaderReferenceEffect()
{
    fBS2HkScaleSC_ShaderReferenceEffect = 1.0f / fHk2BSScaleSC_ShaderReferenceEffect;
    return 1.0f / fHk2BSScaleSC_ShaderReferenceEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ShaderReferenceEffect

// @f4 0x142a983e0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ShaderReferenceEffect {
extern float DEG_15_ShaderReferenceEffect;
extern float fMaxAngleToConsiderForwardC_ShaderReferenceEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ShaderReferenceEffect()
{
    fMaxAngleToConsiderForwardC_ShaderReferenceEffect = DEG_15_ShaderReferenceEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ShaderReferenceEffect

// @f4 0x142a98400  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_ShaderReferenceEffect {
extern float DEG_1_ShaderReferenceEffect;
extern float fSmallAngleS_ShaderReferenceEffect;

void init_Movement_Constants_fSmallAngleS_ShaderReferenceEffect()
{
    fSmallAngleS_ShaderReferenceEffect = DEG_1_ShaderReferenceEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ShaderReferenceEffect

// @f4 0x142a98420  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ShaderReferenceEffect {
extern float DEG_1_ShaderReferenceEffect;
extern float fSmallAngleSpeedS_ShaderReferenceEffect;

void init_Movement_Constants_fSmallAngleSpeedS_ShaderReferenceEffect()
{
    fSmallAngleSpeedS_ShaderReferenceEffect = DEG_1_ShaderReferenceEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ShaderReferenceEffect

// @f4 0x142a98440  game/magic/ShaderReferenceEffect.cpp:63
extern unsigned char sDefaultMagicShaderEffectFactory[];
void ITempEffectFactory_RegisterFactory(unsigned char, void*);
void atexit_atonexit(void (*)());
void atexit_sDefaultMagicShaderEffectFactory();

void init_sDefaultMagicShaderEffectFactory()
{
    ITempEffectFactory_RegisterFactory(0xa, sDefaultMagicShaderEffectFactory);
    atexit_atonexit(atexit_sDefaultMagicShaderEffectFactory);
}

// @f4 0x142a98470  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_ShaderReferenceEffect {
extern float fBS2HkScaleSC_ShaderReferenceEffect;
extern float vBS2HkScaleSC_ShaderReferenceEffect;
extern float vBS2HkScaleSC_m128_f32_1_ShaderReferenceEffect;
extern float vBS2HkScaleSC_m128_f32_2_ShaderReferenceEffect;

void init_bhkConvert_vBS2HkScaleSC_ShaderReferenceEffect()
{
	vBS2HkScaleSC_ShaderReferenceEffect = fBS2HkScaleSC_ShaderReferenceEffect;
	vBS2HkScaleSC_m128_f32_1_ShaderReferenceEffect = fBS2HkScaleSC_ShaderReferenceEffect;
	vBS2HkScaleSC_m128_f32_2_ShaderReferenceEffect = fBS2HkScaleSC_ShaderReferenceEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ShaderReferenceEffect

// @f4 0x142a984a0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_ShaderReferenceEffect {
extern float fHk2BSScaleSC_ShaderReferenceEffect;
extern float vHk2BSScaleSC_ShaderReferenceEffect;
extern float vHk2BSScaleSC_m128_f32_1_ShaderReferenceEffect;
extern float vHk2BSScaleSC_m128_f32_2_ShaderReferenceEffect;

void init_bhkConvert_vHk2BSScaleSC_ShaderReferenceEffect()
{
	vHk2BSScaleSC_ShaderReferenceEffect = fHk2BSScaleSC_ShaderReferenceEffect;
	vHk2BSScaleSC_m128_f32_1_ShaderReferenceEffect = fHk2BSScaleSC_ShaderReferenceEffect;
	vHk2BSScaleSC_m128_f32_2_ShaderReferenceEffect = fHk2BSScaleSC_ShaderReferenceEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ShaderReferenceEffect

// @f4 0x142bd5f10
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bd5f70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ShaderReferenceEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ShaderReferenceEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ShaderReferenceEffect

// @f4 0x142bd5f80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ShaderReferenceEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ShaderReferenceEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ShaderReferenceEffect

// @f4 0x142bd5f90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ShaderReferenceEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ShaderReferenceEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ShaderReferenceEffect

// @f4 0x142bd5fa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ShaderReferenceEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ShaderReferenceEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ShaderReferenceEffect

// @f4 0x142bd5fb0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ShaderReferenceEffect()
{
}

// @f4 0x142bd5fc0
namespace ns_atexit_sDefaultMagicShaderEffectFactory {
extern unsigned char ITempEffectFactory_vftable[];
extern unsigned char ConcreteTempEffectFactory_ShaderReferenceEffect_10_vftable[];
extern void* sDefaultMagicShaderEffectFactory;
void ITempEffectFactory_UnregisterFactory(unsigned char);

void* atexit_sDefaultMagicShaderEffectFactory()
{
    sDefaultMagicShaderEffectFactory = ConcreteTempEffectFactory_ShaderReferenceEffect_10_vftable;
    ITempEffectFactory_UnregisterFactory(0xa);
    sDefaultMagicShaderEffectFactory = ITempEffectFactory_vftable;
    return ITempEffectFactory_vftable;
}
}   // namespace ns_atexit_sDefaultMagicShaderEffectFactory
