// Functions of game/magic/ActiveEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "ActorValueOwner.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <new>
#include "BSSimpleList.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <limits.h>
#include "MagicTarget.h"
#include "shared/HandleManager.h"
#include "shared/ReferenceEffectController.h"
#include "ActorState.h"
#include "types/NiNode.h"
#include "types/ReferenceEffect.h"
#include "types/EffectItem.h"
#include "types/LOADED_REF_DATA.h"
#include "types/ExtraDataList.h"
#include "types/ScrapHeap.h"

// @f4 0x140c4ec30  game/magic/ActiveEffect.cpp:1077
namespace ns_ActiveEffect_Restart {
class MagicItem;
class TESBoundObject;


class BSHandleRefObject
{
public:
    virtual void VFunc0();
    virtual void DeleteThis();

    volatile long m_uiRefCount;

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3FF) == 0)
            DeleteThis();
    }

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    uint32_t GetHandleIndex() const
    {
        return static_cast<uint32_t>(m_uiRefCount) >> 11;
    }
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    uint64_t uiField08;
    uint64_t uiField10;
    uint64_t uiField18;
    BSHandleRefObject kRefCount;
    uint64_t uiField30;
    uint64_t uiField38;
    uint64_t uiField40;
    uint64_t uiField48;
    uint64_t uiField50;
};


class Actor : public TESObjectREFR, public ActorValueOwner
{
public:
    bool GetIsDualCasting() const;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->kRefCount.IncRefCount();
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->kRefCount.DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->kRefCount.IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->kRefCount.DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <uint32_t IndexBits, uint32_t GenerationBits>
class BSUntypedPointerHandle
{
public:
    uint32_t iBits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};

struct HandleEntry
{
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiBits = arHandle.iBits;
        if (uiBits == 0)
        {
            arSmartPointer = 0;
            return arSmartPointer.m_pObject != 0;
        }
        uint32_t uiIndex = uiBits & 0x1FFFFF;
        uint32_t uiGen = uiBits & 0x3E00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        T* pObj = rEntry.pObject ? reinterpret_cast<T*>(reinterpret_cast<char*>(rEntry.pObject) - 0x20) : 0;
        arSmartPointer = pObj;
        if ((rEntry.uiFlags & 0x4000000) == 0 ||
            (rEntry.uiFlags & 0x3E00000) != uiGen ||
            arSmartPointer->kRefCount.GetHandleIndex() != uiIndex)
        {
            arSmartPointer = 0;
        }
        return arSmartPointer.m_pObject != 0;
    }
};

struct EffectSetting
{
    uint64_t uiField00;
    uint64_t uiField08;
    uint64_t uiField10;
    uint64_t uiField18;
    uint64_t uiField20;
    uint64_t uiField28;
    uint64_t uiField30;
    uint64_t uiField38;
    uint64_t uiField40;
    uint64_t uiField48;
    uint64_t uiField50;
    uint64_t uiField58;
    uint64_t uiField60;
    uint64_t uiField68;
    uint32_t uiFlags;

    bool IsRecover() const
    {
        return (static_cast<uint8_t>(uiFlags >> 1) & 1) != 0;
    }
};

struct EffectItem
{
    uint64_t uiField00;
    uint64_t uiField08;
    EffectSetting* pBaseEffect;
};

class MagicItem
{
public:
    float GetCost(Actor* apActor) const;
};

float MagicFormulas_CalcDualCastingEffectivenessMult(ActorValueOwner* apOwner, float afCost);

class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    BSIntrusiveRefCounted kRefCount;
    uint64_t uiHitController0;
    uint64_t uiHitController1;
    uint64_t uiHitController2;
    uint64_t uiHitController3;
    uint64_t uiPersistentSound;
    BSPointerHandle<Actor> hCaster;
    uint64_t uiSourceNode;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicTarget* pTarget;
    TESBoundObject* pSource;
    void* pHitEffects;
    MagicItem* pDisplacementSpell;
    float fElapsedSeconds;
    float fDuration;
    float fMagnitude;
    uint32_t uiFlags;

    void Adjust(float afMagnitude, bool abFlag);
    void Restart();
};

// src: PC_PDB_2019 0x140c4ec30
void ActiveEffect::Restart()
{
    bool bWasDualCast = ((uiFlags >> 12) & 1) != 0;
    fElapsedSeconds = 0.0f;
    EffectSetting* pSetting = pEffect->pBaseEffect;
    if (!pSetting || pSetting->IsRecover())
        return;

    BSPointerHandle<Actor> hCasterCopy = hCaster;
    NiPointer<Actor> spcaster;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hCasterCopy, spcaster);
    if (!spcaster)
        return;

    bool bIsDualCast = spcaster->GetIsDualCasting();
    if (bIsDualCast)
        uiFlags |= 0x1000;
    else
        uiFlags &= ~0x1000u;

    if (bIsDualCast != bWasDualCast)
    {
        float fMult = MagicFormulas_CalcDualCastingEffectivenessMult(spcaster, pSpell->GetCost(spcaster));
        if (bWasDualCast)
            fMult = 1.0f / fMult;
        Adjust(fMult, false);
    }
}
}   // namespace ns_ActiveEffect_Restart

// @f4 0x140c4f1b0  game/magic/ActiveEffect.cpp:949
namespace ns_ActiveEffect_InstantiateHitEffects {

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};


// BSSimpleList<ReferenceEffect*>'s scalar deleting destructor.
void* BSSimpleList_ReferenceEffect_scalar_deleting_dtor(BSSimpleList<ReferenceEffect*>* apNode, unsigned int auiFlags);



class ActiveEffect {
public:
    void InstantiateHitEffects();

    unsigned char unknown0[0x10];
    ReferenceEffectController Controller;                  // 0x10
    unsigned char unknown18[0x50];
    BSSimpleList<ReferenceEffect*>* pHitEffects;           // 0x68
};

// src: PC_PDB_2019 0x140c4f1b0
// Rebuilds the effect's hit effects: empties the list (or creates it) and lets the reference effects fill it (memory
// context 92).
void ActiveEffect::InstantiateHitEffects()
{
    MemoryContextScope kContext(92);
    if (pHitEffects)
    {
        BSSimpleList<ReferenceEffect*>* pList = pHitEffects;
        while (pList->m_pkNext)
        {
            BSSimpleList<ReferenceEffect*>* pNext = pList->m_pkNext->m_pkNext;
            pList->m_pkNext->m_pkNext = 0;
            if (pList->m_pkNext)
                BSSimpleList_ReferenceEffect_scalar_deleting_dtor(pList->m_pkNext, 1);
            pList->m_pkNext = pNext;
        }
        pList->m_item = 0;
    }
    else
    {
        BSSimpleList<ReferenceEffect*>* pList = static_cast<BSSimpleList<ReferenceEffect*>*>(MemoryManager::Instance().Allocate(sizeof(BSSimpleList<ReferenceEffect*>), 0, false));
        if (pList)
        {
            pList->m_item = 0;
            pList->m_pkNext = 0;
        }
        else
        {
            pList = 0;
        }
        pHitEffects = pList;
    }
    ReferenceEffect::InstantiateHitEffects(Controller, pHitEffects);
}
}   // namespace ns_ActiveEffect_InstantiateHitEffects

// @f4 0x140c4f660  game/magic/ActiveEffect.cpp:676
namespace ns_ActiveEffect_LoadGame {
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(etMemContextS) {
    etMemContextS = id;
  }
  ~MemoryContext() { etMemContextS = previous; }
};

class BGSLoadGameBuffer;
extern void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer *self, void *apData,
                          unsigned int auiSize, unsigned int auiElementSize);
extern bool BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(BGSLoadGameBuffer *self, void *arhHandle);
extern bool BGSLoadGameBuffer_LoadFormID(BGSLoadGameBuffer *self, unsigned int &aiFormID);
extern class MagicTarget *MagicTarget_GetMagicTargetByNumericID(unsigned int aiFormID);
extern class TESForm *TESForm_GetFormByNumericID(unsigned int aiSearchID);
extern unsigned int BGSLoadGameBuffer_LoadVariableSizedValue(BGSLoadGameBuffer *self);
extern void SaveGameWarning_char(char const *arg0, ...);
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment, bool abAlignmentRequired);
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
struct HeapAllocated {
  static void *operator new(size_t bytes) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer),
                         bytes, 0, false);
  }
};
class TESBoundObject : public TESForm {};
class MagicItem : public TESBoundObject {};
class BGSLoadGameBuffer {
public:
  template <class T> void Read(T &field) {
    BGSLoadGameBuffer_LoadDataEndian(this, &field, sizeof(T), sizeof(T));
  }
  template <class T> T *LoadForm() {
    unsigned id = 0;
    BGSLoadGameBuffer_LoadFormID(this, id);
    return dynamic_cast<T *>(TESForm_GetFormByNumericID(id));
  }
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class ReferenceEffectController {
public:
  struct Methods {
    void *baseMethods[34];
    void (*LoadGame)(ReferenceEffectController *, BGSLoadFormBuffer *);
  } *methods;
};
struct ActiveEffectReferenceEffectController : ReferenceEffectController {
  char state[24];
};
struct ReferenceEffect : HeapAllocated {
  struct Methods {
    void *baseMethods[49];
    void (*LoadGame)(ReferenceEffect *, BGSLoadFormBuffer *);
  } *methods;
};
class ShaderReferenceEffect : public ReferenceEffect {
  char shaderState[0x118];

public:
  ShaderReferenceEffect(ReferenceEffectController &);
};
class ModelReferenceEffect : public ReferenceEffect {
  char modelState[0xd0];

public:
  ModelReferenceEffect(ReferenceEffectController &);
};
struct EffectNode : BSSimpleList<ReferenceEffect *>, HeapAllocated {
  EffectNode(ReferenceEffect *const &effect) {
    m_item = effect;
    m_pkNext = 0;
  }
};
class ActiveEffect {
  char refCount[8];
  ActiveEffectReferenceEffectController HitEffectController;
  char PersistentSound[8];
  unsigned hCaster;
  void *spSourceNode, *pSpell, *pEffect;
  MagicTarget *pTarget;
  TESBoundObject *pSource;
  EffectNode *pHitEffects;
  MagicItem *pDisplacementSpell;
  float fElapsedSeconds, fDuration, fMagnitude;
  unsigned uiFlags, eConditionStatus;
  unsigned short usUniqueID;
  unsigned eCastingSource;

public:
  virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x140c4f660
void ActiveEffect::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
  MemoryContext memory(0x5c);
  apLoadGameBuffer->Read(fElapsedSeconds);
  apLoadGameBuffer->Read(fMagnitude);
  apLoadGameBuffer->Read(fDuration);
  apLoadGameBuffer->Read(uiFlags);
  BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &hCaster);
  unsigned itargetID = 0;
  BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, itargetID);
  pTarget = MagicTarget_GetMagicTargetByNumericID(itargetID);
  pDisplacementSpell = apLoadGameBuffer->LoadForm<MagicItem>();
  pSource = apLoadGameBuffer->LoadForm<TESBoundObject>();
  unsigned count = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
  for (unsigned i = 0; i < count; ++i) {
    unsigned char chitEffectType = 0;
    apLoadGameBuffer->Read(chitEffectType);
    ReferenceEffect *effect = 0;
    switch (chitEffectType) {
    case 9:
      effect = new ModelReferenceEffect(HitEffectController);
      break;
    case 10:
      effect = new ShaderReferenceEffect(HitEffectController);
      break;
    default:
      SaveGameWarning_char("Unknown reference effect type: %i", chitEffectType);
      break;
    }
    if (effect) {
      effect->methods->LoadGame(effect, apLoadGameBuffer);
      if (!pHitEffects)
        pHitEffects = new EffectNode(effect);
      else {
        EffectNode *head = pHitEffects;
        if (!head->m_item) {
          head->m_item = effect;
          continue;
        }
        EffectNode *next = new EffectNode(head->m_item);
        next->m_pkNext = head->m_pkNext;
        head->m_pkNext = next;
        head->m_item = effect;
      }
    }
  }
  apLoadGameBuffer->Read(eConditionStatus);
  apLoadGameBuffer->Read(usUniqueID);
  HitEffectController.methods->LoadGame(&HitEffectController, apLoadGameBuffer);
  apLoadGameBuffer->Read(eCastingSource);
}
}   // namespace ns_ActiveEffect_LoadGame

// @f4 0x140c50080  game/magic/ActiveEffect.cpp:1337
namespace ns_ActiveEffect_GetDescription {
struct ActiveEffect;
struct EffectItem;
struct EffectSetting;

struct ActiveEffect
{
    uint8_t pad0[0x50];
    EffectItem* pEffect;
    void GetDescription(void* arBuffer, char* apBeginTagFormat, uint8_t* apEndTagFormat);
};

struct EffectItem
{
    uint8_t pad0[0x10];
    EffectSetting* pEffectSetting;
};

struct EffectSetting
{
    uint8_t pad0[0x198];
    unsigned char m198;
};

struct ReplaceTagsFunc
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    void* m10;
    void* m18;
    void* m20;
};

extern int MemoryManager_Instance_uiinitFence;
extern bool MemoryManager_Instance_cbuffer[];
extern __declspec(thread) int etMemContextS;

char* BGSLocalizedString_QString(void*) throw();
bool BSStringT_char_1_DynamicMemoryManagementPol_Set(void*, char*, uint64_t) throw();
__declspec(noalias) void ReplaceTagsWithText_ActiveEffectReplaceTagsFunc(void*, ReplaceTagsFunc*) throw();
__declspec(noalias) void MemoryManager_UpdateInitState(void*, void*) throw();
void MemoryManager_Deallocate(void*, void*, int);

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

void ActiveEffect::GetDescription(void* arBuffer, char* apBeginTagFormat, uint8_t* apEndTagFormat)
{
    ReplaceTagsFunc func;
    ContextGuard guard(0x5c);


    func.m0 = 0;
    func.m8 = 0;
    func.m10 = this;
    func.m18 = apBeginTagFormat;
    func.m20 = apEndTagFormat;
    {

    char* text = BGSLocalizedString_QString(&pEffect->pEffectSetting->m198);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(arBuffer, text, 0);
    }
    ReplaceTagsWithText_ActiveEffectReplaceTagsFunc(arBuffer, &func);

    void* allocated = func.m0;
    if (allocated != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, allocated, 0);
    }
}
}   // namespace ns_ActiveEffect_GetDescription

// @f4 0x140c50a00  game/magic/ActiveEffect.cpp:1176
namespace ns_ActiveEffect_DoStandardCustomSkillUsage {
class MagicItem;
class TESObjectCELL;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();         // 00

    TESFileArray* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 30-byte block: a 16-byte rotation, a 16-byte position
    // and the base object)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    TESForm* pObjectReference;              // e0
    uint64_t unke8;                         // e8  the last 8 bytes of the block
    // src: PC_PDB_2019 (TESObjectREFR: the members from f0 on; the three pointers stand for LOADED_REF_DATA*,
    // BGSInventoryList* and BSTSmartPointer<ExtraDataList>)
    LOADED_REF_DATA* pLoadedData;                      // f0
    BGSInventoryList* pInventoryList;                   // f8
    ExtraDataList* spExtraList;                      // 100
    uint16_t usRefScale;                    // 108
    uint8_t eModelState;                    // 10a
    bool bPredestroyed;                     // 10b
};



// src: PC_PDB_2019 (Actor: its base sub-objects; none of its own members is used here)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    // src: RTTI (numbered stand-ins for the virtual functions in front of UseSkill)
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00a();
    virtual void Unk00b();
    virtual void Unk00c();
    virtual void Unk00d();
    virtual void Unk00e();
    virtual void Unk00f();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01a();
    virtual void Unk01b();
    virtual void Unk01c();
    virtual void Unk01d();
    virtual void Unk01e();
    virtual void Unk01f();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02a();
    virtual void Unk02b();
    virtual void Unk02c();
    virtual void Unk02d();
    virtual void Unk02e();
    virtual void Unk02f();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03a();
    virtual void Unk03b();
    virtual void Unk03c();
    virtual void Unk03d();
    virtual void Unk03e();
    virtual void Unk03f();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04a();
    virtual void Unk04b();
    virtual void Unk04c();
    virtual void Unk04d();
    virtual void Unk04e();
    virtual void Unk04f();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05a();
    virtual void Unk05b();
    virtual void Unk05c();
    virtual void Unk05d();
    virtual void Unk05e();
    virtual void Unk05f();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06a();
    virtual void Unk06b();
    virtual void Unk06c();
    virtual void Unk06d();
    virtual void Unk06e();
    virtual void Unk06f();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07a();
    virtual void Unk07b();
    virtual void Unk07c();
    virtual void Unk07d();
    virtual void Unk07e();
    virtual void Unk07f();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08a();
    virtual void Unk08b();
    virtual void Unk08c();
    virtual void Unk08d();
    virtual void Unk08e();
    virtual void Unk08f();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk09a();
    virtual void Unk09b();
    virtual void Unk09c();
    virtual void Unk09d();
    virtual void Unk09e();
    virtual void Unk09f();
    virtual void Unk0a0();
    virtual void Unk0a1();
    virtual void Unk0a2();
    virtual void Unk0a3();
    virtual void Unk0a4();
    virtual void Unk0a5();
    virtual void Unk0a6();
    virtual void Unk0a7();
    virtual void Unk0a8();
    virtual void Unk0a9();
    virtual void Unk0aa();
    virtual void Unk0ab();
    virtual void Unk0ac();
    virtual void Unk0ad();
    virtual void Unk0ae();
    virtual void Unk0af();
    virtual void Unk0b0();
    virtual void Unk0b1();
    virtual void Unk0b2();
    virtual void Unk0b3();
    virtual void Unk0b4();
    virtual void Unk0b5();
    virtual void Unk0b6();
    virtual void Unk0b7();
    virtual void Unk0b8();
    virtual void Unk0b9();
    virtual void Unk0ba();
    virtual void Unk0bb();
    virtual void Unk0bc();
    virtual void Unk0bd();
    virtual void Unk0be();
    virtual void Unk0bf();
    virtual void Unk0c0();
    virtual void Unk0c1();
    virtual void Unk0c2();
    virtual void Unk0c3();
    virtual void Unk0c4();
    virtual void Unk0c5();
    virtual void Unk0c6();
    virtual void Unk0c7();
    virtual void Unk0c8();
    virtual void Unk0c9();
    virtual void Unk0ca();
    virtual void Unk0cb();
    virtual void Unk0cc();
    virtual void Unk0cd();
    virtual void Unk0ce();
    virtual void Unk0cf();
    virtual void Unk0d0();
    virtual void Unk0d1();
    virtual void Unk0d2();
    virtual void Unk0d3();
    virtual void Unk0d4();
    virtual void Unk0d5();
    virtual void Unk0d6();
    virtual void Unk0d7();
    virtual void Unk0d8();
    virtual void Unk0d9();
    virtual void Unk0da();
    virtual void Unk0db();
    virtual void Unk0dc();
    virtual void Unk0dd();
    virtual void Unk0de();
    virtual void Unk0df();
    virtual void Unk0e0();
    virtual void Unk0e1();
    virtual void Unk0e2();
    virtual void Unk0e3();
    virtual void Unk0e4();
    virtual void Unk0e5();
    virtual void Unk0e6();
    virtual void Unk0e7();
    virtual void Unk0e8();
    virtual void Unk0e9();
    virtual void Unk0ea();
    virtual void Unk0eb();
    virtual void Unk0ec();
    virtual void Unk0ed();
    virtual void Unk0ee();
    virtual void Unk0ef();
    virtual void Unk0f0();
    virtual void Unk0f1();
    virtual void Unk0f2();
    virtual void Unk0f3();
    virtual void Unk0f4();
    virtual void Unk0f5();
    virtual void Unk0f6();
    virtual void Unk0f7();
    virtual void Unk0f8();
    virtual void Unk0f9();
    virtual void Unk0fa();
    virtual void Unk0fb();
    virtual void Unk0fc();
    virtual void Unk0fd();
    virtual void Unk0fe();
    virtual void Unk0ff();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    // src: reasoned name (virtual slot 264: lets the actor use a skill by an amount, for a spell)
    virtual void UseSkill(void* apSkill, float afAmount, MagicItem* apSpell);
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (MagicItem::SkillUsageData)
struct SkillUsageData
{
    EffectItem* pEffect;            // 00
    void* pSkill;                   // 08  ActorValueInfo
    float fMagnitude;               // 10
    bool bCustom;                   // 14
};

// src: RTTI (MagicItem; numbered stand-ins for the virtual functions in front of the casting type getter)
class MagicItem
{
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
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
    virtual void Unk32();
    virtual void Unk33();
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
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void Unk4e();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void Unk52();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void Unk5e();
    virtual void Unk5f();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual void GetSpellType();
    virtual void SetCastingType();
    // src: reasoned name (virtual slot 105: how the spell is cast; 2 is the concentration type)
    virtual int GetCastingType() const;
    virtual void SetDelivery();
    virtual void GetDelivery();
    virtual void IsValidDelivery();
    virtual void GetFixedCastDuration();
    virtual void GetRange();
    virtual void IgnoreResistance();
    virtual void IgnoreLOS();
    virtual void IsFood();
    virtual void GetNoAbsorb();
    virtual void GetNoDualCastModifications();
    // src: PC_PDB_2019 (MagicItem::GetSkillUsageData; virtual slot 116)
    virtual bool GetSkillUsageData(SkillUsageData& arData) const;
};

// src: PC_PDB_2019 (ActiveEffect: the members; the count of its BSIntrusiveRefCounted base sits at 08)
// src: RTTI (numbered stand-ins for the virtual functions in front of CheckCustomSkillUseConditions)
class TESBoundObject;
class ActiveEffect
{
public:
    virtual void Unk00();
    virtual void AdjustForPerks();
    virtual void OnAdd();
    virtual void OnRemove();
    virtual void GetVisualsTarget();
    virtual void Update();
    virtual void EvaluateConditions();
    virtual void EvaluateActiveStatus();
    virtual void IsCausingHealthDamage();
    virtual void IsCausingRadDamage();
    virtual void SetLocation();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void Compare();
    virtual void HandleEvent();
    virtual void SwitchAttachedRoot();
    virtual void HandleQueuedStart();
    virtual void ShouldDispelOnDeath();
    virtual void GetAllowMultipleCastingSourceStacking();
    virtual void ClearTargetImpl();
    virtual void Start();
    virtual void Finish();
    virtual void CanFinish();
    // src: PC_PDB_2019 (ActiveEffect::CheckCustomSkillUseConditions, overridden by ValueModifierEffect;
    // virtual slot 25)
    virtual bool CheckCustomSkillUseConditions() const;
    // src: PC_PDB_2019 (ActiveEffect::GetCustomSkillUseMagnitudeMultiplier; virtual slot 26)
    virtual float GetCustomSkillUseMagnitudeMultiplier(float afSecondsElapsed) const;

    // src: reasoned name (the handle of the caster, by value)
    BSPointerHandle<Actor> GetCasterHandle() const { return hCaster; }

protected:
    bool CheckSkillUseConditions() const;
    void DoStandardCustomSkillUsage(float afSecondsElapsed);

public:
    uint32_t uiRefCount;                // 08
    uint32_t unk0C;                     // 0c
    // src: PC_PDB_2019 (HitEffectController, an ActiveEffectReferenceEffectController, 10 to 30)
    uint64_t unk10;                     // 10
    uint64_t HitEffectController_pEffect;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t PersistentSound;           // 30  sound handle
    BSPointerHandle<Actor> hCaster;     // 38
    NiNode* spSourceNode;                 // 40
    MagicItem* pSpell;                  // 48
    EffectItem* pEffect;                // 50
    MagicTarget* pTarget;                      // 58
    TESBoundObject* pSource;                      // 60
    void* pHitEffects;                  // 68
    MagicItem* pDisplacementSpell;      // 70
    float fElapsedSeconds;              // 78
    float fDuration;                    // 7c
    float fMagnitude;                   // 80
    uint32_t uiFlags;                   // 84
};

// src: PC_PDB_2019 0x140c50a00
void ActiveEffect::DoStandardCustomSkillUsage(float afSecondsElapsed)
{
    // Only a spell whose skill use conditions hold gives skill use.
    if (pSpell && CheckSkillUseConditions()) {
        // Ask the spell which skill it trains and by how much.
        SkillUsageData data;
        data.pEffect = pEffect;
        data.fMagnitude = 0.0f;
        data.pSkill = 0;
        data.bCustom = false;
        if (pSpell->GetSkillUsageData(data) && data.bCustom) {
            // A concentration spell gives skill use for the time it was held.
            if (pSpell->GetCastingType() == 2)
                data.fMagnitude *= afSecondsElapsed;
            data.fMagnitude *= GetCustomSkillUseMagnitudeMultiplier(afSecondsElapsed);
            // Hand the skill use to the caster; the reference is dropped at the end.
            // Q14: the lookup goes through an inline helper that returns the pointer; a holder handed straight to
            // GetSmartPointer changes which saved registers hold this and the caster.
            BSScopedHandleRef<Actor> spcaster(LookupActorByHandle(GetCasterHandle()));
            if (spcaster)
                spcaster->UseSkill(data.pSkill, data.fMagnitude, pSpell);
            // Mark the effect as having given its custom skill use.
            uiFlags |= 0x80000;
        }
    }
}
}   // namespace ns_ActiveEffect_DoStandardCustomSkillUsage

// @f4 0x140c50b30  game/magic/ActiveEffect.cpp:1202
namespace ns_ActiveEffect_CheckSkillUseConditions {
class MagicItem;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};



// src: PC_PDB_2019 (Actor: its base sub-objects; none of its own members is used here)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    // src: PC_PDB_2019 0x140e13750
    bool IsCasting(MagicItem* apSpell);
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (EffectArchetypes: the archetype ids and their flag table)
namespace EffectArchetypes
{
    enum ArchetypeID
    {
    };

    // src: PC_PDB_2019 0x14006c3c0
    bool IsFlagSet(ArchetypeID aeArchetype, unsigned int auiFlag);
}

// src: RTTI (EffectSetting: TESForm at 0; the members up to its archetype are not used here)
// src: modding-community layout (the archetype at d0)
class EffectSetting : public TESForm
{
public:
    // src: reasoned name (the archetype of the effect)
    EffectArchetypes::ArchetypeID GetArchetype() const { return eArchetype; }

    uint64_t unk20;         // 20
    uint64_t strFullName_StringData_pData;         // 28
    uint64_t unk30;         // 30
    uint64_t pMenuDispObject;         // 38
    uint64_t unk40;         // 40
    uint64_t unk48;         // 48
    uint64_t pKeywordsA;         // 50
    uint64_t unk58;         // 58
    uint64_t pFilterValidationFunction;         // 60
    uint64_t pFilterValidationItem;         // 68
    uint64_t unk70;         // 70
    uint64_t data_pAssociatedForm;         // 78
    uint64_t data_pAssociatedSkill;         // 80
    uint64_t data_pResistVariable;         // 88
    uint64_t unk90;         // 90
    uint64_t data_pLight;         // 98
    uint64_t unka0;         // a0
    uint64_t data_pEffectShader;         // a8
    uint64_t data_pEnchantEffect;         // b0
    uint64_t unkb8;         // b8
    uint64_t unkc0;         // c0
    uint64_t unkc8;         // c8
    EffectArchetypes::ArchetypeID eArchetype;   // d0
};

// src: PC_PDB_2019 (EffectItem)
// src: modding-community layout (magnitude, area and duration, then the base effect at 10)
class EffectItem
{
public:
    // src: reasoned name (the base effect of the item)
    EffectSetting* GetBaseObject() const { return pEffectSetting; }

    float fMagnitude;               // 00
    uint32_t uiArea;                // 04
    uint32_t uiDuration;            // 08
    uint32_t unk0C;                 // 0c
    EffectSetting* pEffectSetting;  // 10
};

// src: RTTI (MagicItem; numbered stand-ins for the virtual functions in front of the casting type getter)
class MagicItem
{
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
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
    virtual void Unk32();
    virtual void Unk33();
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
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void Unk4e();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void Unk52();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void Unk5e();
    virtual void Unk5f();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual void GetSpellType();
    virtual void SetCastingType();
    // src: reasoned name (virtual slot 105: how the spell is cast; 2 is the concentration type)
    virtual int GetCastingType() const;
};

// src: PC_PDB_2019 (ActiveEffect: the members; the count of its BSIntrusiveRefCounted base sits at 08)
// src: RTTI (numbered stand-ins for the virtual functions in front of CheckCustomSkillUseConditions)
class TESBoundObject;
class ActiveEffect
{
public:
    virtual void Unk00();
    virtual void AdjustForPerks();
    virtual void OnAdd();
    virtual void OnRemove();
    virtual void GetVisualsTarget();
    virtual void Update();
    virtual void EvaluateConditions();
    virtual void EvaluateActiveStatus();
    virtual void IsCausingHealthDamage();
    virtual void IsCausingRadDamage();
    virtual void SetLocation();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void Compare();
    virtual void HandleEvent();
    virtual void SwitchAttachedRoot();
    virtual void HandleQueuedStart();
    virtual void ShouldDispelOnDeath();
    virtual void GetAllowMultipleCastingSourceStacking();
    virtual void ClearTargetImpl();
    virtual void Start();
    virtual void Finish();
    virtual void CanFinish();
    // src: PC_PDB_2019 (ActiveEffect::CheckCustomSkillUseConditions, overridden by ValueModifierEffect;
    // virtual slot 25)
    virtual bool CheckCustomSkillUseConditions() const;

    // src: reasoned name (the handle of the caster, by value)
    BSPointerHandle<Actor> GetCasterHandle() const { return hCaster; }

    // src: reasoned name (flag 0x80000 of the effect's flags)
    bool IsFlag80000Set() const { return (uiFlags >> 19) & 1; }

protected:
    bool CheckSkillUseConditions() const;

public:
    uint32_t uiRefCount;                // 08
    uint32_t unk0C;                     // 0c
    // src: PC_PDB_2019 (HitEffectController, an ActiveEffectReferenceEffectController, 10 to 30)
    uint64_t unk10;                     // 10
    uint64_t HitEffectController_pEffect;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t PersistentSound;           // 30  sound handle
    BSPointerHandle<Actor> hCaster;     // 38
    NiNode* spSourceNode;                 // 40
    MagicItem* pSpell;                  // 48
    EffectItem* pEffect;                // 50
    MagicTarget* pTarget;                      // 58
    TESBoundObject* pSource;                      // 60
    void* pHitEffects;                  // 68
    MagicItem* pDisplacementSpell;      // 70
    float fElapsedSeconds;              // 78
    float fDuration;                    // 7c
    float fMagnitude;                   // 80
    uint32_t uiFlags;                   // 84
};

// src: PC_PDB_2019 0x140c50b30
bool ActiveEffect::CheckSkillUseConditions() const
{
    // Only effects whose archetype has flag 0x80 are tied to a skill.
    if (EffectArchetypes::IsFlagSet(pEffect->GetBaseObject()->GetArchetype(), 0x80)) {
        // Look up the caster; the reference is dropped at the end.
        // Q14: the lookup goes through an inline helper that returns the pointer; a holder handed straight to
        // GetSmartPointer swaps the saved registers of this and the caster.
        BSScopedHandleRef<Actor> spcaster(LookupActorByHandle(GetCasterHandle()));
        // The caster must still be casting a concentration spell, or flag 0x80000 must be clear for the others,
        // and the derived effect's own conditions must hold.
        if (spcaster
            && (pSpell->GetCastingType() == 2 ? spcaster->IsCasting(pSpell) : !IsFlag80000Set())
            && CheckCustomSkillUseConditions())
            return true;
        return false;
    }
    return false;
}
}   // namespace ns_ActiveEffect_CheckSkillUseConditions

// @f4 0x140c50c40  game/magic/ActiveEffect.cpp:1004
namespace ns_ActiveEffect_FindNextUniqueID {
class BSScrapArrayAllocator {
public:
    void Deallocate();

protected:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

// The shared array-base declaration does not expose its constructor, destructor, or reservation routine.
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);
extern "C" bool BSTArrayBase_InitialReserve(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator,
    unsigned int capacity, unsigned int itemSize);

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    explicit BSTArray(unsigned int capacity)
    {
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        BSTArrayBase_InitialReserve(this, allocator, capacity, sizeof(T));
    }

    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    const T* GetData() const { return static_cast<const T*>(this->data); }
};

template <class T, class Allocator>
void QuickSort(BSTArray<T, Allocator>& array);

typedef BSTArray<unsigned short, BSScrapArrayAllocator> EffectIDArray;
class ActiveEffectList;
extern "C" bool BSTArray_ForEach_CollectUsedUniqueIDsFunctor(ActiveEffectList* effects, EffectIDArray& ids);

class ActiveEffectList {
public:
    void CollectEffectIDs(EffectIDArray& ids)
    {
        ++iterationDepth;
        BSTArray_ForEach_CollectUsedUniqueIDsFunctor(this, ids);
        --iterationDepth;
    }

private:
    char beforeIterationDepth[0x18];
    unsigned char iterationDepth;
};

class MagicTarget {
public:
    ActiveEffectList* GetActiveEffectList()
    {
        return (*reinterpret_cast<const Dispatch* const*>(this))->getActiveEffectList(this);
    }

private:
    struct Dispatch {
        const void* precedingEntries[7];
        ActiveEffectList* (*getActiveEffectList)(MagicTarget*);
    };
};

class ActiveEffect {
private:
    unsigned short FindNextUniqueID() const;

    char beforeTarget[0x58];
    MagicTarget* pTarget;
};

// src: PC_PDB_2019 0x140c50c40
unsigned short ActiveEffect::FindNextUniqueID() const
{
    if (pTarget) {
        EffectIDArray kfunctor(256);
        if (ActiveEffectList* effects = pTarget->GetActiveEffectList())
            effects->CollectEffectIDs(kfunctor);
        QuickSort(kfunctor);

        const unsigned int count = kfunctor.size;
        const unsigned short* idsData = kfunctor.GetData();
        unsigned short nextID = 0;
        unsigned short lastID = 0;
        for (unsigned int i = 0; i < count && !nextID; ++i) {
            if (idsData[i] > lastID + 1)
                nextID = static_cast<unsigned short>(lastID + 1);
            else
                lastID = idsData[i];
        }
        if (!nextID && lastID < USHRT_MAX)
            nextID = static_cast<unsigned short>(lastID + 1);
        return nextID;
    }
    return 0;
}
}   // namespace ns_ActiveEffect_FindNextUniqueID
