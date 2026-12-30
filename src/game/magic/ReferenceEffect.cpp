// Functions of game/magic/ReferenceEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <stddef.h>
#include <stdint.h>
#include <type_traits>
#include "NiObject.h"
#include <float.h>
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "TESForm.h"
#include "Actor.h"
#include "shared/HandleManager.h"
#include "NiPoint3.h"
#include "shared/ReferenceEffectController.h"
#include "types/TESObjectCELL.h"
#include "types/ReferenceEffect.h"
#include "enums/TEMP_EFFECT_TYPE.h"

// @f4 0x140c7b960  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ReferenceEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ReferenceEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ReferenceEffect_lambda_3917b636_operator_call

// @f4 0x140c7b9b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ReferenceEffect_lambda_4b841932_operator_call {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(AssetRegistry* registry, Asset* asset);

bool ReferenceEffect_lambda_4b841932_operator_call(const void*, Asset* const& aHandle)
{
    Asset* asset = aHandle;
    AssetManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    const uint32_t kindMask = 0x70000000u;
    const uint32_t kindStep = 0x10000000u;
    const uint32_t kind = asset->referenceState & kindMask;
    // The first two reference states can be registered.
    if (((kind - kindStep) & ~kindStep) == 0)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace ns_ReferenceEffect_lambda_4b841932_operator_call

// @f4 0x140c7ba00  game/magic/ReferenceEffect.cpp:64
namespace ns_ReferenceEffect_ctor {
class ReferenceEffectController;
struct ReferenceEffect
{
    void* m0;
    uint8_t pad8[0x8];
    uint32_t fLifetime;
    uint8_t pad14[0x1c];
    ReferenceEffectController* pController;
    uint32_t hTarget;
    uint32_t hAimAtTarget;
    bool bFinished;
    bool bOwnController;
};

extern unsigned char ReferenceEffect_vftable[];
void BSTempEffect_ctor_TESObjectCELL(void*, void*, float);

void* ReferenceEffect_ctor(ReferenceEffect* apArg1)
{
    BSTempEffect_ctor_TESObjectCELL(apArg1, 0, 0.0f);
    apArg1->m0 = ReferenceEffect_vftable;
    apArg1->pController = 0;
    (&apArg1->hTarget)[0] = 0;
    apArg1->hAimAtTarget = 0;
    apArg1->bFinished = false;
    apArg1->bOwnController = false;
    apArg1->fLifetime = 0x7f7fffff;
    return apArg1;
}
}   // namespace ns_ReferenceEffect_ctor

// @f4 0x140c7bb40  game/magic/ReferenceEffect.cpp:85
namespace ns_ReferenceEffect_dtor {
uint64_t BSTempEffect_dtor(uint64_t);
class ReferenceEffectController {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t RemoveHitEffect(uint64_t) = 0;
};
class DispatchInterface_4e {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char ReferenceEffect_vftable[];
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

uint64_t ReferenceEffect_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ReferenceEffect_vftable);
    const uint32_t value2 = BSUntypedPointerHandle_21_5_hNull;
    *reinterpret_cast<uint32_t*>(self + 0x38) = value2;
    const uint32_t value4 = BSUntypedPointerHandle_21_5_hNull;
    *reinterpret_cast<uint32_t*>(self + 0x3c) = value4;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(self + 0x30);
    if (value6 == 0) {
        *reinterpret_cast<uint64_t*>(self + 0x30) = 0;
        return BSTempEffect_dtor(self);
    }
    reinterpret_cast<ReferenceEffectController*>(value6)->RemoveHitEffect(self);
    const uint8_t value9 = *reinterpret_cast<const uint8_t*>(self + 0x41);
    if (value9 == 0) {
        *reinterpret_cast<uint64_t*>(self + 0x30) = 0;
        return BSTempEffect_dtor(self);
    }
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(self + 0x30);
    if (value10 == 0) {
        *reinterpret_cast<uint64_t*>(self + 0x30) = 0;
        return BSTempEffect_dtor(self);
    }
    reinterpret_cast<DispatchInterface_4e*>(value10)->Invoke(1);
    *reinterpret_cast<uint64_t*>(self + 0x30) = 0;
    return BSTempEffect_dtor(self);
}
}   // namespace ns_ReferenceEffect_dtor

// @f4 0x140c7be70  game/magic/ReferenceEffect.cpp:418
namespace ns_ReferenceEffect_InitializeTransientHitEffect {
extern "C" void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern "C" void ProcessLists_AddTempEffect(void* a, void* b);

struct ReferenceEffect {
    void** vtable;
    uint8_t unk08[8];
    float fLifetime;
    uint8_t unk14[0x2d];
    uint8_t bOwnController;
};

extern "C" void ReferenceEffect_InitializeTransientHitEffect(ReferenceEffect* apEffect, float afTime, bool abInterfaceEffect)
{
    void** vtbl = apEffect->vtable;
    apEffect->fLifetime = afTime;
    apEffect->bOwnController = 1;
    reinterpret_cast<void(__fastcall*)(ReferenceEffect*, uint8_t)>(vtbl[0x34])(apEffect, abInterfaceEffect);
    vtbl = apEffect->vtable;
    if (reinterpret_cast<bool(__fastcall*)(ReferenceEffect*)>(vtbl[0x3a])(apEffect)) {
        ProcessLists_AddTempEffect(BSTSingletonSDMBase_pinstanceS_ProcessLists, apEffect);
        return;
    }
    vtbl = apEffect->vtable;
    reinterpret_cast<void(__fastcall*)(ReferenceEffect*, int)>(vtbl[0])(apEffect, 1);
}
}   // namespace ns_ReferenceEffect_InitializeTransientHitEffect

// @f4 0x140c7bed0  game/magic/ReferenceEffect.cpp:437
namespace ns_ReferenceEffect_InitializeBipedAnimHitEffect {
void ProcessLists_AddTempEffect(char*, char*);
extern char* BSTSingletonSDMBase_pinstanceS_ProcessLists;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool ReferenceEffect_InitializeBipedAnimHitEffect(char* apEffect)
{
    char* value1 = *reinterpret_cast<char**>(apEffect);
    *reinterpret_cast<uint32_t*>((apEffect + 0x10)) = 0xBF800000;
    *((apEffect + 0x41)) = 1;
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(apEffect))[58](apEffect);
    if (result2 != 0) {
        char* value3 = BSTSingletonSDMBase_pinstanceS_ProcessLists;
        ProcessLists_AddTempEffect(value3, apEffect);
        return true;
    }
    return false;
}
}   // namespace ns_ReferenceEffect_InitializeBipedAnimHitEffect

// @f4 0x140c7c0f0  game/magic/ReferenceEffect.cpp:133
namespace ns_ReferenceEffect_Suspend {
class ModelReferenceEffect;

// src: RTTI (slot 59 of ModelReferenceEffect's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ReferenceEffect_Suspend(ModelReferenceEffect* object)
{
}
}   // namespace ns_ReferenceEffect_Suspend

// @f4 0x140c7c100  game/magic/ReferenceEffect.cpp:134
namespace ns_ReferenceEffect_Resume {
class ModelReferenceEffect;

// src: RTTI (slot 60 of ModelReferenceEffect's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ReferenceEffect_Resume(ModelReferenceEffect* object)
{
}
}   // namespace ns_ReferenceEffect_Resume

// @f4 0x140c7c110  game/magic/ReferenceEffect.cpp:137
namespace ns_ReferenceEffect_Update3D {
class ModelReferenceEffect;

// src: RTTI (slot 61 of ModelReferenceEffect's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ReferenceEffect_Update3D(ModelReferenceEffect* object)
{
}
}   // namespace ns_ReferenceEffect_Update3D

// @f4 0x140c7c120  game/magic/ReferenceEffect.cpp:203
namespace ns_ReferenceEffect_ClearTarget {
// Clears the effect's target: sets the handle at +0x38 to the null handle.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// Handles after CommonLibF4 BSPointerHandle.h.

class BSUntypedPointerHandle
{
public:
    uint32_t _handle;
};

template <class T>
class BSPointerHandle
{
public:
    BSPointerHandle& operator=(BSPointerHandle other)
    {
        _handle = other._handle;
        return *this;
    }

    BSUntypedPointerHandle _handle;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;   // the null handle

// src: RTTI (NiObject)
// src: RTTI (ReferenceEffect; base BSTempEffect)
class ReferenceEffect : public NiObject
{
public:
    void ClearTarget();

    unsigned char unknown010[0x28];
    ObjectRefHandle unknown038;   // 038
};

void ReferenceEffect::ClearTarget()
{
    unknown038 = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_ReferenceEffect_ClearTarget

// @f4 0x140c7c280  game/magic/ReferenceEffect.cpp:283
namespace ns_ReferenceEffect_SaveGame {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};


// src: PC_PDB_2019 (BSHandleRefObject; vtable slots from the code)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;              // 08
};

// src: PC_PDB_2019
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};


// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = aValue;
                const uint32_t uiSize = m_size + sizeof(T);
                if (uiSize > m_capacity)
                    ExpandBuffer(uiSize);
                *(T*)(m_buffer + m_size) = copy;
                m_size = uiSize;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (vtable slots from the code)
class ReferenceEffectController
{
public:
    virtual ~ReferenceEffectController();
    virtual void HandleEvent();
    virtual void GetElapsedTime();
    virtual void GetScale();
    virtual void SwitchAttachedRoot();
    virtual void GetSourcePosition();
    virtual void GetUseSourcePosition();
    virtual void GetNoInitialFlare();
    virtual void GetEffectPersists();
    virtual void GetGoryVisuals();
    virtual void RemoveHitEffect();
    virtual void GetTargetReference();
    virtual void GetHitEffectArt();
    virtual void GetHitEffectShader();
    virtual void GetManagerHandlesSaveLoad();
    virtual void GetAttachRoot();
    virtual void GetParticleAttachExtent();
    virtual void GetUseParticleAttachExtent();
    virtual void GetDoParticles();
    virtual void GetParticlesUseLocalSpace();
    virtual void GetUseRootWorldRotate();
    virtual void GetIsRootActor();
    virtual void GetClearWhenCellIsUnloaded();
    virtual void EffectShouldFaceTarget();
    virtual void GetFacingTarget();
    virtual void GetShaderUseParentCell();
    virtual bool GetIsOwnedType();     // slot 26 (reasoned name)
    virtual void EffectRotatesWithCamera();
    virtual void GetAllowTargetRoot();
    virtual void IsReadyForAttach();
    virtual void SetWindPoint();
    virtual void GetWindPoint();
    virtual void GetAllowNo3D();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);    // slot 33
};

// src: PC_PDB_2019 (vtable slots from the code)
class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void vt01();
    virtual void vt02();
    virtual void vt03();
    virtual void vt04();
    virtual void vt05();
    virtual void vt06();
    virtual void vt07();
    virtual void vt08();
    virtual void vt09();
    virtual void vt10();
    virtual void vt11();
    virtual void vt12();
    virtual void vt13();
    virtual void vt14();
    virtual void vt15();
    virtual void vt16();
    virtual void vt17();
    virtual void vt18();
    virtual void vt19();
    virtual void vt20();
    virtual void vt21();
    virtual void vt22();
    virtual void vt23();
    virtual void vt24();
    virtual void vt25();
    virtual void vt26();
    virtual void vt27();
    virtual void vt28();
    virtual void vt29();
    virtual void vt30();
    virtual void vt31();
    virtual void vt32();
    virtual void vt33();
    virtual void vt34();
    virtual void vt35();
    virtual void vt36();
    virtual void vt37();
    virtual void vt38();
    virtual void vt39();
    virtual void vt40();
    virtual void vt41();
    virtual void vt42();
    virtual void vt43();
    virtual void vt44();
    virtual void vt45();
    virtual void vt46();
    virtual void vt47();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);    // slot 48

    uint8_t pad08[0x30 - 0x08];
};

// src: PC_PDB_2019
class ReferenceEffect : public BSTempEffect
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    ReferenceEffectController* pController;     // 30
    ObjectRefHandle hTarget;                    // 38
    ObjectRefHandle hAimAtTarget;               // 3c
    bool bFinished;                             // 40
    bool bOwnController;                        // 41
};

// src: PC_PDB_2019 0x140c7c280
void ReferenceEffect::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    BSTempEffect::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(bFinished);
    HandlePointer<TESObjectREFR> sptarget = LookupHandle(hTarget);
    apSaveGameBuffer->SaveFormID(sptarget.m_pointer, 0);
    if (sptarget.m_pointer)
        sptarget.m_pointer->DecRefHandle();
    bool bsaveController;
    char cownedControllerType;
    if (bOwnController && pController) {
        bsaveController = true;
        cownedControllerType = pController->GetIsOwnedType() ? 2 : 1;
    } else {
        bsaveController = false;
        cownedControllerType = 0;
    }
    apSaveGameBuffer->Write(cownedControllerType);
    if (bsaveController)
        pController->SaveGame(apSaveGameBuffer);
}
}   // namespace ns_ReferenceEffect_SaveGame

// @f4 0x140c7c390  game/magic/ReferenceEffect.cpp:303
namespace ns_ReferenceEffect_LoadGame {
// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t BSUntypedPointerHandle_21_5_hNull;


// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();

    bool IsHandleValid() const { return (m_uiRefCount & 0x3ff) != 0; }

    uint32_t m_uiRefCount;      // 08
};

// src: PC_PDB_2019
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = BSUntypedPointerHandle_21_5_hNull; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}

    BSPointerHandle& operator=(const BSPointerHandle& other) { m_handle = other.m_handle; return *this; }

    Handle m_handle;
};


// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apPointer);

    // A handle to the object, or the invalid handle when it cannot have one.  src: reasoned name
    static BSPointerHandle<T> GetHandle(T* apPointer)
    {
        if (!apPointer || apPointer->IsHandleValid())
            return CreateHandle(apPointer);
        return BSPointerHandle<T>();
    }
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);
};

// src: PC_PDB_2019 (vtable slots from the code)
class ReferenceEffectController
{
public:
    virtual ~ReferenceEffectController();
    virtual void HandleEvent();
    virtual void GetElapsedTime();
    virtual void GetScale();
    virtual void SwitchAttachedRoot();
    virtual void GetSourcePosition();
    virtual void GetUseSourcePosition();
    virtual void GetNoInitialFlare();
    virtual void GetEffectPersists();
    virtual void GetGoryVisuals();
    virtual void RemoveHitEffect();
    virtual void GetTargetReference();
    virtual void GetHitEffectArt();
    virtual void GetHitEffectShader();
    virtual void GetManagerHandlesSaveLoad();
    virtual void GetAttachRoot();
    virtual void GetParticleAttachExtent();
    virtual void GetUseParticleAttachExtent();
    virtual void GetDoParticles();
    virtual void GetParticlesUseLocalSpace();
    virtual void GetUseRootWorldRotate();
    virtual void GetIsRootActor();
    virtual void GetClearWhenCellIsUnloaded();
    virtual bool GetUseAimAtTarget();                 // slot 23 (reasoned name)
    virtual TESObjectREFR* GetAimAtTarget();          // slot 24 (reasoned name)
    virtual void GetShaderUseParentCell();
    virtual void EffectAttachesToCamera();
    virtual void EffectRotatesWithCamera();
    virtual void GetAllowTargetRoot();
    virtual void IsReadyForAttach();
    virtual void SetWindPoint();
    virtual void GetWindPoint();
    virtual void GetAllowNo3D();
    virtual void SaveGame();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);    // slot 34
};

// src: PC_PDB_2019 (`anonymous namespace'::CreateOwnedController)
ReferenceEffectController* CreateOwnedController(uint32_t acType);

// src: PC_PDB_2019 (vtable slots from the code)
class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void vt01();
    virtual void vt02();
    virtual void vt03();
    virtual void vt04();
    virtual void vt05();
    virtual void vt06();
    virtual void vt07();
    virtual void vt08();
    virtual void vt09();
    virtual void vt10();
    virtual void vt11();
    virtual void vt12();
    virtual void vt13();
    virtual void vt14();
    virtual void vt15();
    virtual void vt16();
    virtual void vt17();
    virtual void vt18();
    virtual void vt19();
    virtual void vt20();
    virtual void vt21();
    virtual void vt22();
    virtual void vt23();
    virtual void vt24();
    virtual void vt25();
    virtual void vt26();
    virtual void vt27();
    virtual void vt28();
    virtual void vt29();
    virtual void vt30();
    virtual void vt31();
    virtual void vt32();
    virtual void vt33();
    virtual void vt34();
    virtual void vt35();
    virtual void vt36();
    virtual void vt37();
    virtual void vt38();
    virtual void vt39();
    virtual void vt40();
    virtual void vt41();
    virtual void vt42();
    virtual void vt43();
    virtual void vt44();
    virtual void vt45();
    virtual void vt46();
    virtual void vt47();
    virtual void SaveGame(void*);                     // slot 48
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);    // slot 49

    uint8_t pad08[0x30 - 0x08];
};

// src: PC_PDB_2019
class ReferenceEffect : public BSTempEffect
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    ReferenceEffectController* pController;     // 30
    ObjectRefHandle hTarget;                    // 38
    ObjectRefHandle hAimAtTarget;               // 3c
    bool bFinished;                             // 40
    bool bOwnController;                        // 41
};

// src: PC_PDB_2019 0x140c7c390
void ReferenceEffect::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    BSTempEffect::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&bFinished, sizeof(bFinished), sizeof(bFinished));
    apLoadGameBuffer->LoadFormID(hTarget);
    uint8_t cownedControllerType;
    apLoadGameBuffer->LoadDataEndian(&cownedControllerType, sizeof(cownedControllerType), sizeof(cownedControllerType));
    if (cownedControllerType) {
        bOwnController = true;
        pController = CreateOwnedController(cownedControllerType);
        if (pController) {
            pController->LoadGame(apLoadGameBuffer);
            if (pController->GetUseAimAtTarget())
                hAimAtTarget = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(pController->GetAimAtTarget());
        }
    } else {
        bOwnController = false;
    }
}
}   // namespace ns_ReferenceEffect_LoadGame

// @f4 0x140c7c700  game/magic/ReferenceEffect.cpp:409


bool ReferenceEffect::GetAttached() const
{
    return true;
}


// @f4 0x140c7c710  game/magic/ReferenceEffect.cpp:385
namespace ns_ReferenceEffect_GetAimVectorEndpoint {

extern const float real_3f000000; // 0.5f

class NiAVObject
{
public:
    char pad[0xb0];
    NiPoint3 m_kWorldTranslate; // +0xb0
};

class TESObjectREFR
{
public:
    virtual void V0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void V5();
    virtual void V6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void V50();
    virtual void V51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void V76();
    virtual void V77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void V112();
    virtual void V113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void V139();
    virtual NiAVObject* Get3D() const;     // slot 140 (+0x460)
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void V161();
    virtual void V162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void V179();
    virtual void V180();
    virtual void V181();
    virtual void V182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool IsSlot192(bool abFlag);   // slot 192 (+0x600)
    char pad08[0x12];
    unsigned char cFormType;               // +0x1a
    char pad1b[0xd0 - 0x1b];
    NiPoint3 kPosition;                    // +0xd0
};

class Actor : public TESObjectREFR
{
public:
    float GetHeight() const;
};

class ReferenceEffect
{
public:
    static void GetAimVectorEndpoint(TESObjectREFR* apReference, NiPoint3& arEndPointOut);
};

void ReferenceEffect::GetAimVectorEndpoint(TESObjectREFR* apReference, NiPoint3& arEndPointOut)
{
    if (apReference)
    {
        arEndPointOut = apReference->kPosition;
        Actor* pActor = apReference->cFormType == 0x41 ? (Actor*)apReference : 0;
        if (!pActor)
        {
            NiAVObject* p3D = apReference->Get3D();
            if (p3D)
                arEndPointOut = p3D->m_kWorldTranslate;
        }
        else if (!pActor->IsSlot192(false))
        {
            arEndPointOut.z += pActor->GetHeight() * real_3f000000;
        }
    }
}
}   // namespace ns_ReferenceEffect_GetAimVectorEndpoint

// @f4 0x140c7c7c0  game/magic/ReferenceEffect.cpp:130


// src: RTTI (slot 67 of ReferenceEffect's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ReferenceEffect::DetachImpl()
{
}


// @f4 0x140c7c7d0  game/magic/ReferenceEffect.cpp:458
struct Owner;

struct Listener {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void OnOwnerChanged(Owner* owner);
};

struct Owner {
    uint8_t unk00[0x30];
    Listener* listener;
};

// Tells the owner's listener, if it has one, that the owner changed.
void ReferenceEffect_HandleDeferredDeleteImpl(Owner* owner)
{
    if (owner->listener)
        owner->listener->OnOwnerChanged(owner);
}

// @f4 0x140c7c7f0  game/magic/ReferenceEffect.cpp:48
struct ReferenceEffect_ClearController_Sub {
    virtual void ReferenceEffect_ClearController_vt00(int flag);
    virtual void ReferenceEffect_ClearController_vt08();
    virtual void ReferenceEffect_ClearController_vt10();
    virtual void ReferenceEffect_ClearController_vt18();
    virtual void ReferenceEffect_ClearController_vt20();
    virtual void ReferenceEffect_ClearController_vt28();
    virtual void ReferenceEffect_ClearController_vt30();
    virtual void ReferenceEffect_ClearController_vt38();
    virtual void ReferenceEffect_ClearController_vt40();
    virtual void ReferenceEffect_ClearController_vt48();
    virtual void ReferenceEffect_ClearController_vt50(void* obj);
};

struct ReferenceEffect_ClearController_Struct {
    uint64_t unk00[6];
    ReferenceEffect_ClearController_Sub* unk30;
    uint64_t unk38;
    uint8_t unk40;
    uint8_t unk41;
};

extern "C" void ReferenceEffect_ClearController(ReferenceEffect_ClearController_Struct* self)
{
    ReferenceEffect_ClearController_Sub* sub = self->unk30;
    if (sub != nullptr) {
        sub->ReferenceEffect_ClearController_vt50(self);
        if (self->unk41 != 0) {
            ReferenceEffect_ClearController_Sub* sub2 = self->unk30;
            if (sub2 != nullptr) {
                sub2->ReferenceEffect_ClearController_vt00(1);
            }
        }
    }
    self->unk30 = nullptr;
}

// @f4 0x140c7c960  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool ReferenceEffect_lambda_04bd39df_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140c7c9e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ReferenceEffect_lambda_e572e500_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool ReferenceEffect_lambda_e572e500_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ReferenceEffect_lambda_e572e500_operator_call

// @f4 0x140c7ca70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ReferenceEffect_lambda_96173b6d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ReferenceEffect_lambda_96173b6d_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ReferenceEffect_lambda_96173b6d_operator_call

// @f4 0x140c7cac0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ReferenceEffect_lambda_96173b6d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ReferenceEffect_lambda_96173b6d_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_ReferenceEffect_lambda_96173b6d_helper_func_cdecl

// @f4 0x140c7cb40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ReferenceEffect_lambda_c47f962d_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ReferenceEffect_lambda_c47f962d_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ReferenceEffect_lambda_c47f962d_operator_call

// @f4 0x140c7cb60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ReferenceEffect_lambda_c47f962d_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool ReferenceEffect_lambda_c47f962d_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ReferenceEffect_lambda_c47f962d_helper_func_cdecl

// @f4 0x140c7cbd0  shared/tempeffects/BSTempEffect.h:89
namespace ns_ConcreteTempEffectFactory_ReferenceEffect_8_ctor {
void ITempEffectFactory_RegisterFactory(uint8_t kind, void* object);
extern char ConcreteTempEffectFactory_ReferenceEffect_8_vftable[];

// src: reasoned name (a constructor body written out: stores the vtable ConcreteTempEffectFactory_ReferenceEffect_8_vftable, then registers the object with
// ITempEffectFactory_RegisterFactory under kind 8).
void** ConcreteTempEffectFactory_ReferenceEffect_8_ctor(void** object)
{
    object[0] = ConcreteTempEffectFactory_ReferenceEffect_8_vftable;
    ITempEffectFactory_RegisterFactory(8, object);
    return object;
}
}   // namespace ns_ConcreteTempEffectFactory_ReferenceEffect_8_ctor

// @f4 0x140c7cc40  shared/tempeffects/BSTempEffect.h:96
namespace ns_ConcreteTempEffectFactory_ReferenceEffect_8_dtor {
uint64_t ITempEffectFactory_UnregisterFactory(uint8_t);

extern unsigned char ConcreteTempEffectFactory_ReferenceEffect_8_vftable[];
extern unsigned char ITempEffectFactory_vftable[];

uint64_t ConcreteTempEffectFactory_ReferenceEffect_8_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ConcreteTempEffectFactory_ReferenceEffect_8_vftable);
    ITempEffectFactory_UnregisterFactory(8);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ITempEffectFactory_vftable);
    return reinterpret_cast<uintptr_t>(ITempEffectFactory_vftable);
}
}   // namespace ns_ConcreteTempEffectFactory_ReferenceEffect_8_dtor

// @f4 0x140c7cc70
namespace ns_ConcreteTempEffectFactory_ReferenceEffect_8_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned) throw();
void ITempEffectFactory_UnregisterFactory(uint8_t id) throw();

class ITempEffectFactory
{
public:
    virtual ~ITempEffectFactory() throw() {}

    static void operator delete(void* memory) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }
};

class ReferenceEffect;

template <class T, int Id>
class ConcreteTempEffectFactory : public ITempEffectFactory
{
public:
    virtual ~ConcreteTempEffectFactory() throw() { ITempEffectFactory_UnregisterFactory(Id); }
    void* ConcreteTempEffectFactory_ReferenceEffect_8_scalar_deleting_dtor(uint32_t flags);
};

template <class T, int Id>
void* ConcreteTempEffectFactory<T, Id>::ConcreteTempEffectFactory_ReferenceEffect_8_scalar_deleting_dtor(uint32_t flags)
{
    this->ConcreteTempEffectFactory<T, Id>::~ConcreteTempEffectFactory();
    if (flags & 1)
        operator delete(this);
    return this;
}

template class ConcreteTempEffectFactory<ReferenceEffect, 8>;
}   // namespace ns_ConcreteTempEffectFactory_ReferenceEffect_8_scalar_deleting_dtor

// @f4 0x140c7cce0
namespace ns_ReferenceEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ReferenceEffect;

void ReferenceEffect_dtor(ReferenceEffect* object);  // ReferenceEffect's destructor

// src: RTTI (slot 0 of ReferenceEffect's vtable, .?AVReferenceEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ReferenceEffect* object, unsigned int flags)
{
    ReferenceEffect_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ReferenceEffect_scalar_deleting_dtor

// @f4 0x140c7cd40  shared/tempeffects/BSTempEffect.h:104
namespace ns_ConcreteTempEffectFactory_ReferenceEffect_8_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);


class BSTempEffect;
extern void BSTempEffect_ctor_TESObjectCELL(BSTempEffect*, TESObjectCELL*, float) throw();

class __declspec(novtable) NiRefObject {
    unsigned refCount;
public:
    virtual ~NiRefObject();
};
class __declspec(novtable) NiObject : public NiRefObject {};

class __declspec(novtable) BSTempEffect : public NiObject {
public:
    float lifetime;
    TESObjectCELL* cell;
    float age;
    bool initialized;
    unsigned effectID;
public:
    virtual ~BSTempEffect();
    BSTempEffect(TESObjectCELL* parent, float duration) { BSTempEffect_ctor_TESObjectCELL(this, parent, duration); }
};

template <class T>
class BSPointerHandle {
    unsigned handle;
public:
    BSPointerHandle() : handle(0) {}
};
class ReferenceEffect : public BSTempEffect {
    ReferenceEffectController* controller;
    BSPointerHandle<TESObjectREFR> target, aimAtTarget;
    bool finished, ownController;
public:
    ReferenceEffect() : BSTempEffect(0, 0.0f), controller(0),
                        finished(false), ownController(false) { lifetime = FLT_MAX; }
    virtual ~ReferenceEffect();
};
class ITempEffectFactory {
public:
    virtual BSTempEffect* Create() = 0;
};

template <class Effect, int Type>
class ConcreteTempEffectFactory : public ITempEffectFactory {
public:
    virtual BSTempEffect* Create();
};

template <>
// src: PC_PDB_2019 0x140c7cd40
BSTempEffect* ConcreteTempEffectFactory<ReferenceEffect, 8>::Create() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ReferenceEffect), 0, false);
    return new (storage) ReferenceEffect;
}
}   // namespace ns_ConcreteTempEffectFactory_ReferenceEffect_8_Create

// @f4 0x140c7cdc0  game/magic/ReferenceEffect.h:42
namespace ns_ReferenceEffect_GetRTTI {
struct NiRTTI;
extern const NiRTTI ReferenceEffect_ms_RTTI;

class ReferenceEffect {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* ReferenceEffect::GetRTTI() const
{
    return &ReferenceEffect_ms_RTTI;
}
}   // namespace ns_ReferenceEffect_GetRTTI

// @f4 0x140c7cdd0  game/magic/ReferenceEffect.h:133
namespace ns_ReferenceEffect_GetType {
class ReferenceEffect;

unsigned int ReferenceEffect_GetType(const ReferenceEffect*)
{
    return REFERENCE_EFFECT_DEFAULT;
}
}   // namespace ns_ReferenceEffect_GetType

// @f4 0x140c7cde0  game/magic/ReferenceEffect.h:102
class ReferenceEffect;

bool ReferenceEffect_Init(const ReferenceEffect*)
{
    return false;
}

// @f4 0x140c7cdf0  game/magic/ReferenceEffect.h:151
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
    uint8_t unk41;
};

unsigned int ReferenceEffect_QOwnController(UnkObject* self) {
    return self->unk41;
}

// @f4 0x140c7ce00  game/magic/ReferenceEffect.h:150
// Stand-in for the object whose flag byte this setter writes.
struct FlagObject
{
    void *unk00;
    void *unk08;
    void *unk10;
    void *unk18;
    void *unk20;
    void *unk28;
    void *unk30;
    void *unk38;
    unsigned char unk40;
    unsigned char unk41;
};

void ReferenceEffect_SetOwnController(FlagObject *self, unsigned char value)
{
    self->unk41 = value;
}

// @f4 0x140c7ce10  game/magic/ReferenceEffect.h:127


// src: RTTI (slot 64 of ReferenceEffect's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ReferenceEffect::UpdatePosition()
{
}


// @f4 0x142a97cc0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ReferenceEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ReferenceEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ReferenceEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ReferenceEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ReferenceEffect

// @f4 0x142a97cf0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ReferenceEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a97d00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ReferenceEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ReferenceEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ReferenceEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ReferenceEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ReferenceEffect

// @f4 0x142a97d10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ReferenceEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ReferenceEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ReferenceEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ReferenceEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ReferenceEffect

// @f4 0x142a97d20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ReferenceEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ReferenceEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ReferenceEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ReferenceEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ReferenceEffect

// @f4 0x142a97d30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ReferenceEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ReferenceEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ReferenceEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ReferenceEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ReferenceEffect

// @f4 0x142a97d40  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ReferenceEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ReferenceEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ReferenceEffect);
}

// @f4 0x142a97d50  game/magic/ReferenceEffect.cpp:36
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t ReferenceEffect_ms_RTTI;
extern uint8_t BSTempEffect_ms_RTTI;
}

// src: string ReferenceEffect; registers this Gamebryo type.
void RegisterType_ReferenceEffect()
{
    NiRTTI_ctor(&ReferenceEffect_ms_RTTI, "ReferenceEffect", &BSTempEffect_ms_RTTI);
}

// @f4 0x142a97d70  bsmain/BSAttachTechniques.h:86
namespace ns_init_BSAttachTechniques_AttachTechniqueM_ReferenceEffect {
void atexit_atonexit(void (*)());
void atexit_BSAttachTechniques_AttachTechniqueM_ReferenceEffect();

void init_BSAttachTechniques_AttachTechniqueM_ReferenceEffect()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_ReferenceEffect);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_ReferenceEffect

// @f4 0x142a97d80  bscore/bscoremath.h:47
namespace ns_init_DEG_15_ReferenceEffect {
extern float DEG_1_ReferenceEffect;
extern float real_41700000;
extern float DEG_15_ReferenceEffect;

void init_DEG_15_ReferenceEffect()
{
	DEG_15_ReferenceEffect = real_41700000 * DEG_1_ReferenceEffect;
}
}   // namespace ns_init_DEG_15_ReferenceEffect

// @f4 0x142a97da0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_ReferenceEffect {
extern float DEG_TO_RAD_ReferenceEffect;
extern float DEG_1_ReferenceEffect;

void init_DEG_1_ReferenceEffect()
{
    DEG_1_ReferenceEffect = DEG_TO_RAD_ReferenceEffect;
}
}   // namespace ns_init_DEG_1_ReferenceEffect

// @f4 0x142a97dc0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ReferenceEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ReferenceEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ReferenceEffect, 0);
}

// @f4 0x142a97dd0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_ReferenceEffect {
extern float fHk2BSScaleSC_ReferenceEffect;
extern float fBS2HkScaleSC_ReferenceEffect;

float init_bhkConvert_fBS2HkScaleSC_ReferenceEffect()
{
    fBS2HkScaleSC_ReferenceEffect = 1.0f / fHk2BSScaleSC_ReferenceEffect;
    return 1.0f / fHk2BSScaleSC_ReferenceEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ReferenceEffect

// @f4 0x142a97df0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ReferenceEffect {
extern float DEG_15_ReferenceEffect;
extern float fMaxAngleToConsiderForwardC_ReferenceEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ReferenceEffect()
{
    fMaxAngleToConsiderForwardC_ReferenceEffect = DEG_15_ReferenceEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ReferenceEffect

// @f4 0x142a97e10  bspathfinding/MovementDefines.h:205
extern float DEG_1_ReferenceEffect;
extern float fSmallAngleS_ReferenceEffect;

void init_Movement_Constants_fSmallAngleS_ReferenceEffect()
{
    fSmallAngleS_ReferenceEffect = DEG_1_ReferenceEffect;
}

// @f4 0x142a97e30  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ReferenceEffect {
extern float DEG_1_ReferenceEffect;
extern float fSmallAngleSpeedS_ReferenceEffect;

void init_Movement_Constants_fSmallAngleSpeedS_ReferenceEffect()
{
    fSmallAngleSpeedS_ReferenceEffect = DEG_1_ReferenceEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ReferenceEffect

// @f4 0x142a97e50  game/magic/ReferenceEffect.cpp:43
namespace ns_init_sDefaultMagicEffectFactory {
extern unsigned char sDefaultMagicEffectFactory[];
void ITempEffectFactory_RegisterFactory(unsigned char, void*);
void atexit_atonexit(void (*)());
void atexit_sDefaultMagicEffectFactory();

void init_sDefaultMagicEffectFactory()
{
    ITempEffectFactory_RegisterFactory(8, sDefaultMagicEffectFactory);
    atexit_atonexit(atexit_sDefaultMagicEffectFactory);
}
}   // namespace ns_init_sDefaultMagicEffectFactory

// @f4 0x142a97e80  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_ReferenceEffect {
extern float fBS2HkScaleSC_ReferenceEffect;
extern float vBS2HkScaleSC_ReferenceEffect;
extern float vBS2HkScaleSC_m128_f32_1_ReferenceEffect;
extern float vBS2HkScaleSC_m128_f32_2_ReferenceEffect;

void init_bhkConvert_vBS2HkScaleSC_ReferenceEffect()
{
	vBS2HkScaleSC_ReferenceEffect = fBS2HkScaleSC_ReferenceEffect;
	vBS2HkScaleSC_m128_f32_1_ReferenceEffect = fBS2HkScaleSC_ReferenceEffect;
	vBS2HkScaleSC_m128_f32_2_ReferenceEffect = fBS2HkScaleSC_ReferenceEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ReferenceEffect

// @f4 0x142a97eb0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_ReferenceEffect {
extern float fHk2BSScaleSC_ReferenceEffect;
extern float vHk2BSScaleSC_ReferenceEffect;
extern float vHk2BSScaleSC_m128_f32_1_ReferenceEffect;
extern float vHk2BSScaleSC_m128_f32_2_ReferenceEffect;

void init_bhkConvert_vHk2BSScaleSC_ReferenceEffect()
{
	vHk2BSScaleSC_ReferenceEffect = fHk2BSScaleSC_ReferenceEffect;
	vHk2BSScaleSC_m128_f32_1_ReferenceEffect = fHk2BSScaleSC_ReferenceEffect;
	vHk2BSScaleSC_m128_f32_2_ReferenceEffect = fHk2BSScaleSC_ReferenceEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ReferenceEffect

// @f4 0x142bd5ce0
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

// @f4 0x142bd5d40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ReferenceEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ReferenceEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ReferenceEffect

// @f4 0x142bd5d50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ReferenceEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ReferenceEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ReferenceEffect

// @f4 0x142bd5d60
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ReferenceEffect()
{
}

// @f4 0x142bd5d70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ReferenceEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ReferenceEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ReferenceEffect

// @f4 0x142bd5d80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ReferenceEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ReferenceEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ReferenceEffect

// @f4 0x142bd5d90
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_ReferenceEffect {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_ReferenceEffect;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_ReferenceEffect() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_ReferenceEffect); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_ReferenceEffect

// @f4 0x142bd5da0
namespace ns_atexit_sDefaultMagicEffectFactory {
extern unsigned char ITempEffectFactory_vftable[];
extern unsigned char ConcreteTempEffectFactory_ReferenceEffect_8_vftable[];
extern void* sDefaultMagicEffectFactory;
void ITempEffectFactory_UnregisterFactory(unsigned char);

void* atexit_sDefaultMagicEffectFactory()
{
    sDefaultMagicEffectFactory = ConcreteTempEffectFactory_ReferenceEffect_8_vftable;
    ITempEffectFactory_UnregisterFactory(8);
    sDefaultMagicEffectFactory = ITempEffectFactory_vftable;
    return ITempEffectFactory_vftable;
}
}   // namespace ns_atexit_sDefaultMagicEffectFactory
