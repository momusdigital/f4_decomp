// Functions of game/magic/ReferenceEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include <new>
#include "NiRefObject.h"
#include "TESForm.h"
#include <utility>
#include "shared/HandleManager.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "shared/ReferenceEffectController.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "types/TESObjectCELL.h"
#include "types/BSFadeNode.h"
#include "types/NiRTTI.h"
#include "types/NiNode.h"
#include "types/NiSwitchNode.h"
#include "types/BSTempEffect.h"

// @f4 0x140c7ba50  game/magic/ReferenceEffect.cpp:72
namespace ns_ReferenceEffect_ctor_ReferenceEffectController {
class TESObjectREFR {
public:
    bool IsHandleValid() const { return (uiRefCount & 0x3ff) != 0; }
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t uiRefCount;   // 28
    uint32_t unk2c;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    TESObjectCELL* parentCell;   // b8
};
template <int A, int B>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iHandle(0) {}
    uint32_t iHandle;
};
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};
extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;   // null reference handle
template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apPtr);
    static BSPointerHandle<T> GetHandle(T* apPtr) {
        if (apPtr && !apPtr->IsHandleValid())
            return BSUntypedPointerHandle_21_5_hNull;
        return CreateHandle(apPtr);
    }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefrHandleMgr;
class ReferenceEffectController {
public:
    virtual void v00();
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
    virtual TESObjectREFR* GetTargetReference();   // 58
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
    virtual bool GetUseAimAtTarget();   // b8
    virtual TESObjectREFR* GetAimAtTarget();   // c0
};
class BSTempEffect {
public:
    BSTempEffect(TESObjectCELL* apCell, float afLifetime);
    virtual ~BSTempEffect();
    uint64_t unk08;
    float fLifetime;   // 10
    uint32_t unk14;
    TESObjectCELL* pCell;   // 18
    uint64_t unk20;
    uint64_t unk28;
};
class ReferenceEffect : public BSTempEffect {
public:
    ReferenceEffect(ReferenceEffectController& arController);
    virtual ~ReferenceEffect();
    ReferenceEffectController* pController;      // 30
    BSPointerHandle<TESObjectREFR> hTarget;      // 38
    BSPointerHandle<TESObjectREFR> hAimAtTarget; // 3c
    bool bFinished;                              // 40
    bool bOwnController;                         // 41
};

// src: PC_PDB_2019 0x140c7ba50
ReferenceEffect::ReferenceEffect(ReferenceEffectController& arController)
    : BSTempEffect(0, 0.0f), pController(&arController), hTarget(), hAimAtTarget(BSUntypedPointerHandle_21_5_hNull), bFinished(false), bOwnController(false) {
    TESObjectREFR* pTarget = arController.GetTargetReference();
    hTarget = RefrHandleMgr::GetHandle(pTarget);
    if (pTarget)
        pCell = pTarget->parentCell;
    if (arController.GetUseAimAtTarget())
        hAimAtTarget = RefrHandleMgr::GetHandle(arController.GetAimAtTarget());
    fLifetime = 3.402823466e+38f;
}
}   // namespace ns_ReferenceEffect_ctor_ReferenceEffectController

// @f4 0x140c7bbb0  game/magic/ReferenceEffect.cpp:152
namespace ns_ReferenceEffect_InstantiateHitEffects {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned next) : previous(etMemContextS) {
    etMemContextS = next;
  }
  ~MemoryContext() { etMemContextS = previous; }
};

class ReferenceEffectController {
public:
  struct Operations {
    void *effectProperties[9];
    bool (*GetGoryVisuals)(ReferenceEffectController *);
    void *RemoveHitEffect;
    TESObjectREFR *(*GetTargetReference)(ReferenceEffectController *);
    void *(*GetHitEffectArt)(ReferenceEffectController *);
    void *(*GetHitEffectShader)(ReferenceEffectController *);
  } *methods;
};
class ReferenceEffect {
public:
  typedef BSSimpleList<ReferenceEffect *> EffectList;
  struct Operations {
    void (*destroy)(ReferenceEffect *, unsigned);
    void *effectMethods[57];
    bool (*initialize)(ReferenceEffect *);
  } *methods;
  static void InstantiateHitEffects(ReferenceEffectController &, EffectList *);
};
struct ModelReferenceEffect : ReferenceEffect {
  char modelData[0xd8 - sizeof(ReferenceEffect)];
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), size,
                         0, false);
  }
  ModelReferenceEffect(ReferenceEffectController &);
};
struct ShaderReferenceEffect : ReferenceEffect {
  char shaderData[0x120 - sizeof(ReferenceEffect)];
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), size,
                         0, false);
  }
  ShaderReferenceEffect(ReferenceEffectController &);
};
struct EffectNode : ReferenceEffect::EffectList {
  EffectNode(ReferenceEffect *item) {
    m_item = item;
    m_pkNext = 0;
  }
};
extern void *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern TESObjectREFR *TESObjectREFR_pPlayerRefr;
extern int Main_iSceneIsComplex;
extern bool bDisableAllGore_uValue_str;
extern void ProcessLists_AddTempEffect(void *, ReferenceEffect *);
// src: PC_PDB_2019 0x140c7bbb0
void ReferenceEffect::InstantiateHitEffects(
    ReferenceEffectController &arController, EffectList *apList) {
  MemoryContext context(92);
  if (arController.methods->GetGoryVisuals(&arController) && bDisableAllGore_uValue_str)
    return;
  TESObjectREFR *target =
      arController.methods->GetTargetReference(&arController);

  if (arController.methods->GetHitEffectArt(&arController) &&
      (!Main_iSceneIsComplex || (target && target == TESObjectREFR_pPlayerRefr))) {
    ReferenceEffect *effect = new ModelReferenceEffect(arController);
    if (effect->methods->initialize(effect)) {
      ProcessLists_AddTempEffect(BSTSingletonSDMBase_pinstanceS_ProcessLists, effect);
      if (apList) {
        if (apList->m_item) {
          if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
          void *storage =
              MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer),
                            sizeof(EffectNode), 0, false);
          EffectList *node =
              storage ? ::new (storage) EffectNode(apList->m_item) : 0;
          node->m_pkNext = apList->m_pkNext;
          apList->m_pkNext = node;
        }
        apList->m_item = effect;
      }
    } else {
      effect->methods->destroy(effect, 1);
    }
  }

  if (arController.methods->GetHitEffectShader(&arController)) {
    ReferenceEffect *effect = new ShaderReferenceEffect(arController);
    if (effect->methods->initialize(effect)) {
      ProcessLists_AddTempEffect(BSTSingletonSDMBase_pinstanceS_ProcessLists, effect);
      if (apList) {
        if (apList->m_item) {
          if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
          void *storage =
              MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer),
                            sizeof(EffectNode), 0, false);
          EffectList *node =
              storage ? ::new (storage) EffectNode(apList->m_item) : 0;
          node->m_pkNext = apList->m_pkNext;
          apList->m_pkNext = node;
        }
        apList->m_item = effect;
      }
    } else {
      effect->methods->destroy(effect, 1);
    }
  }
}
}   // namespace ns_ReferenceEffect_InstantiateHitEffects

// @f4 0x140c7c020  game/magic/ReferenceEffect.cpp:114
namespace ns_ReferenceEffect_Detach {
// src: PC_PDB_2019 0x140c7c020 (function name, local name)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts)

class TESObjectREFR;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, which the game's own copy of DecRefCount (0x14000aa20) tests, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};


// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the reference the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (member, GetBit and its parameter)
template <class T, class Holder>
class NiTFlags
{
public:
    bool GetBit(T aMask) const { return (Flags & aMask) != 0; }

    T Flags;
};

// src: PDB 1.10.155 (slots 0-6, member, QTopFadeNode, TOP_FADENODE; the mask's value as the game's own copy of
// QTopFadeNode, 0x140043d50, uses it)
class NiAVObject
{
public:
    static const unsigned __int64 TOP_FADENODE = 0x4000;

    virtual ~NiAVObject();
    virtual void DeleteThis();  // slot 1
    virtual const NiRTTI* GetRTTI() const;  // slot 2
    virtual NiNode* IsNode();  // slot 4
    virtual const NiNode* IsNode() const;  // slot 3
    virtual NiSwitchNode* IsSwitchNode();  // slot 5
    virtual BSFadeNode* IsFadeNode();  // slot 6

    bool QTopFadeNode() const { return m_uFlags.GetBit(TOP_FADENODE); }

private:
    uint8_t HandleEvent[0x100];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    uint8_t StreamCanSkip[0x10];
};



// src: PDB 1.10.155 (bases, the slots it adds to its primary vtable to 140, Get3D)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual NiAVObject* Get3D() const;  // slot 140
};

// src: PDB 1.10.155 (slots 0 and 10, RemoveHitEffect)
class ReferenceEffect;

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
    virtual void RemoveHitEffect(ReferenceEffect*);  // slot 10
};


// src: PDB 1.10.155 (base, members, Detach, the slots it adds to 67, DetachImpl)
class ReferenceEffect : public BSTempEffect
{
public:
    virtual void Detach();
    virtual void Init();
    virtual void Suspend();
    virtual void Resume();
    virtual void Update3D();
    virtual void ClearTarget();
    virtual void UpdateParentCell();
    virtual void UpdatePosition();
    virtual void GetAttachRoot();
    virtual void GetAttached();
    virtual void DetachImpl();  // slot 67

private:
    ReferenceEffectController* pController;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAimAtTarget;
    bool bFinished;
    bool bOwnController;
};

// Detaches the effect: lets its controller drop it (deleting the controller when the effect owns it), then has the
// target's top fade node rebuild its geometry array.
void ReferenceEffect::Detach()
{
    DetachImpl();
    if (pController)
    {
        pController->RemoveHitEffect(this);
        if (bOwnController && pController)
            delete pController;
    }
    pController = 0;

    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarget(hTarget);
    if (sptarget)
    {
        NiAVObject* target3D = sptarget->Get3D();
        if (target3D && target3D->QTopFadeNode())
        {
            BSFadeNode* fadeNode = target3D->IsFadeNode();
            if (fadeNode)
                fadeNode->AtomicUpdateGeomArray(false);
        }
    }
}
}   // namespace ns_ReferenceEffect_Detach

// @f4 0x140c7c130  game/magic/ReferenceEffect.cpp:210
namespace ns_ReferenceEffect_GetTargetActor {

class TESFileArray;
class TESForm : public BaseFormComponent {
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;

public:
    uint8_t formType;

    template <class T> T* As()
    {
        return formType == T::FORM_ID ? static_cast<T*>(this) : nullptr;
    }
};



class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
    enum { FORM_ID = 0x41 };
};

template <class T> class NiPointer {
public:
    NiPointer() : ptr(0) {}
    ~NiPointer()
    {
        if (ptr)
            ptr->DecRefCount();
    }
    T* get() const { return ptr; }

private:
    T* ptr;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
    Handle handle;
};

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& result);
};


class ReferenceEffect : public BSTempEffect {
public:
    Actor* GetTargetActor();

private:
    ReferenceEffectController* pController;
    BSPointerHandle<TESObjectREFR> hTarget;
};

// src: PC_PDB_2019 0x140c7c130
Actor* ReferenceEffect::GetTargetActor()
{
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    TESObjectREFR* target = sptarget.get();
    return target ? target->As<Actor>() : nullptr;
}
}   // namespace ns_ReferenceEffect_GetTargetActor

// @f4 0x140c7c1c0  game/magic/ReferenceEffect.cpp:220
namespace ns_ReferenceEffect_UpdateParentCell {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};




class NiNode;

class NiAVObject : public NiRefObject
{
public:
    virtual void Unused010();
    virtual void Unused018();
    virtual void Unused020();
    virtual void Unused028();
    virtual void Unused030();
    virtual void Unused038();
    virtual void Unused040();
    virtual void Unused048();
    virtual void Unused050();
    virtual void Unused058();
    virtual void Unused060();
    virtual void Unused068();
    virtual void Unused070();
    virtual void Unused078();
    virtual void Unused080();
    virtual void Unused088();
    virtual void Unused090();
    virtual void Unused098();
    virtual void Unused0A0();
    virtual void Unused0A8();
    virtual void Unused0B0();
    virtual void Unused0B8();
    virtual void Unused0C0();
    virtual void Unused0C8();
    virtual void Unused0D0();
    virtual void Unused0D8();
    virtual void Unused0E0();
    virtual void Unused0E8();
    virtual void Unused0F0();
    virtual void Unused0F8();
    virtual void Unused100();
    virtual void Unused108();
    virtual void Unused110();
    virtual void Unused118();
    virtual void Unused120();
    virtual void Unused128();
    virtual void Unused130();
    virtual void Unused138();
    virtual void Unused140();
    virtual void Unused148();
    virtual void Unused150();
    virtual void Unused158();
    virtual void Unused160();
    virtual void Unused168();
    virtual void Unused170();
    virtual void Unused178();
    virtual void Unused180();
    virtual void Unused188();
    virtual void Unused190();
    virtual void Unused198();
    virtual void Unused1A0();
    virtual void Unused1A8();
    virtual void Unused1B0();
    virtual void Unused1B8();
    virtual void Unused1C0();
    virtual void Unused1C8();

    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    NiNode* m_pkParent;     // +0x28
};

class NiNode : public NiAVObject
{
public:
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // +0x1D0
};

class TESObjectCELL
{
public:
    NiNode* Get3D() const;
    NiNode* DynamicNode() const;
};

class TESForm
{
public:
    virtual void Unused000();
    uint64_t uiUnknown8;    // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    TESObjectCELL* pParentCell;   // +0xB8
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class BSTempEffect
{
public:
    virtual ~BSTempEffect();

    uint32_t uiUnknown8;    // meaning unknown
    uint32_t uiUnknownC;    // meaning unknown
    float fUnknown10;       // meaning unknown
    uint32_t uiUnknown14;   // meaning unknown
    TESObjectCELL* pParentCell;   // +0x18 (name is a guess)
    float fUnknown20;       // meaning unknown
    uint32_t uiUnknown24;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
};

class ReferenceEffectController;

class ReferenceEffect : public BSTempEffect
{
public:
    virtual void UpdateParentCell(NiAVObject* apRoot);

    ReferenceEffectController* pController;   // +0x30
    BSPointerHandle<TESObjectREFR> hTarget;      // +0x38
    BSPointerHandle<TESObjectREFR> hAimAtTarget; // +0x3C
    bool bFinished;                              // +0x40
    bool bOwnController;                         // +0x41
};

// src: PC_PDB_2019 0x140c7c1c0
void ReferenceEffect::UpdateParentCell(NiAVObject* apRoot)
{
    NiPointer<TESObjectREFR> ptarget;
    // The game passes a copy of the handle.
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR>(hTarget), ptarget);
    if (ptarget)
    {
        pParentCell = ptarget->pParentCell;
        if (apRoot && pParentCell && pParentCell->Get3D())
        {
            NiNode* pParent = apRoot->m_pkParent;
            NiNode* pGrandParent = pParent ? pParent->m_pkParent : 0;
            if (!pParent || pParentCell->Get3D() != pGrandParent)
                pParentCell->DynamicNode()->AttachChild(apRoot, true);
        }
    }
}
}   // namespace ns_ReferenceEffect_UpdateParentCell

// @f4 0x140c7c630  game/magic/ReferenceEffect.cpp:236
namespace ns_ReferenceEffect_GetAttachRoot {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESObjectREFR;
struct ReferenceRootDispatch {void* earlier[140];NiAVObject* (*Get3D)(TESObjectREFR*);};
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:NiAVObject* Get3D(){return (*reinterpret_cast<const ReferenceRootDispatch* const*>(this))->Get3D(this);}
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    typedef T Object;
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


template<class Interface> class BSPointerHandleSmartPointer : public NiPointer<typename Interface::Object> {
public:
    typedef typename Interface::Object Object;
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<Object, BSUntypedPointerHandle<21,5> >& handle) {
        Interface::GetSmartPointer(handle, *this);
    }
};


class ReferenceEffectController;
struct EffectControllerDispatch {
 void* earlier[15];NiAVObject* (*GetAttachRoot)(ReferenceEffectController*);
 void* middle[12];bool (*GetAllowTargetRoot)(ReferenceEffectController*);
};
class ReferenceEffectController {
public:const EffectControllerDispatch* dispatch;
 NiAVObject* GetAttachRoot(){return dispatch->GetAttachRoot(this);}
 bool GetAllowTargetRoot(){return dispatch->GetAllowTargetRoot(this);}
};
typedef BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > ObjectRefHandle;
class ReferenceEffect {
 unsigned char effectState[40];
public:ReferenceEffectController* controller;ObjectRefHandle hTarget;
 virtual NiAVObject* GetAttachRoot();
};
// src: PC_PDB_2019 0x140c7c630
NiAVObject* ReferenceEffect::GetAttachRoot() {
 NiAVObject* root=controller?controller->GetAttachRoot():0;
 if(!root&&(!controller||controller->GetAllowTargetRoot())) {
  const ObjectRefHandle target(hTarget);
  NiPointer<TESObjectREFR> reference;
  BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer(target,reference);
  root=reference?reference->Get3D():0;
 }
 return root;
}
}   // namespace ns_ReferenceEffect_GetAttachRoot

// @f4 0x140c7c840  game/magic/ReferenceEffect.cpp:258
#pragma push_macro("LocalOwnedCameraEffectController")
#pragma push_macro("LocalOwnedController")
namespace ns_CreateOwnedController {
// addr: 0x140c7c840
// src: Fallout anonymous namespace CreateOwnedController (PC_PDB_2019 0x140c7c840)

#define LocalOwnedController OwnedController
#define LocalOwnedCameraEffectController OwnedCameraEffectController

extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)
extern uint32_t BSUntypedPointerHandle_21_5_hNull;  // default value copied into each new controller

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct OwnerRef {
    OwnerRef() : ptr(0), id(0), stamp(BSUntypedPointerHandle_21_5_hNull) // empty
    {
    }
    void* ptr;
    uint32_t id;
    uint32_t stamp;
};

class LocalOwnedController {
public:
    LocalOwnedController() : field08(0), field10(0) // no owner yet
    {
    }
    virtual ~LocalOwnedController();

    static void* operator new(size_t size) // from the game heap
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void*) // never reached here
    {
    }

    void* field08;
    void* field10;
    OwnerRef owner;
};

class LocalOwnedCameraEffectController : public LocalOwnedController {
public:
    LocalOwnedCameraEffectController() : field28(false) // inactive
    {
    }
    virtual ~LocalOwnedCameraEffectController();

    bool field28;
};

LocalOwnedController* CreateOwnedController(int aeType)
{
    LocalOwnedController* result = 0;
    switch (aeType) {
    case 1:
        result = new LocalOwnedController();
        break;
    case 2:
        result = new LocalOwnedCameraEffectController();
        break;
    }
    return result;
}
}   // namespace ns_CreateOwnedController
#pragma pop_macro("LocalOwnedCameraEffectController")
#pragma pop_macro("LocalOwnedController")
