// Functions of game/ai/combat/CombatBehaviorAcquire in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include <float.h>
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "shared/CombatBehaviorAction.h"
#include "BSHandleRefObject.h"
#include "AIProcess.h"
#include "shared/BGSSaveGameBuffer.h"
#include "shared/BGSObjectInstance.h"
#include "shared/CombatBehaviorContext.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatBehavior.h"
#include "types/BGSAction.h"
#include "types/ActionOutput.h"
#include "types/BGSActionData.h"
#include "types/CombatInventory.h"
#include "types/CombatGroup.h"
#include "types/CombatBlackboard.h"

// @f4 0x1410cf900  game/ai/combat/CombatBehaviorAcquire.cpp:929
namespace ns_CombatBehaviorAcquireItem_Update {
template <class T> class NiPointer {
  public:
    T *m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer &other) : m_pObject(other.m_pObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() { Release(m_pObject); }
    T *Acquire(T *object) {
        if (object)
            object->IncRefCount();
        return object;
    }
    void Release(T *object) {
        if (object)
            object->DecRefCount();
    }
    NiPointer &operator=(const NiPointer &other) {
        if (m_pObject != other.m_pObject) {
            T *old = m_pObject;
            m_pObject = Acquire(other.m_pObject);
            Release(old);
        }
        return *this;
    }
    NiPointer &operator=(T *object) {
        if (m_pObject != object) {
            T *old = m_pObject;
            m_pObject = Acquire(object);
            Release(old);
        }
        return *this;
    }
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
};
template <int I, int J> class BSUntypedPointerHandle {
  public:
    unsigned int iBits;
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle &other) : iBits(other.iBits) {}
};
template <class T, class H> class BSPointerHandle : public H {
  public:
    BSPointerHandle() {}
    BSPointerHandle(const H &other) : H(other) {}
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
class TESBoundObject;
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject *pObjectReference;
};
class TESForm : public BaseFormComponent {
  public:
    uint64_t unmodeledSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    bool IsDisabled() const { return ((unsigned char)(iFormFlags >> 11) & 1) != 0; }
    bool IsDeleted() const { return ((unsigned char)(iFormFlags >> 5) & 1) != 0; }
};
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
  public:
    unsigned char unmodeledInterfaces[136];
    TESObjectCELL *pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    uint64_t unmodeledExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
    float GetModelBoundHeight() const;
};
class Actor : public TESObjectREFR {
  public:
    unsigned char unmodeledActorBasesAndState[496];
    AIProcess *pCurrentProcess;
    unsigned char unmodeledActorTail[392];
};
extern "C" void AIProcess_SetActivationHeight(AIProcess *, float);

template <class H> class BSPointerHandleManager {
  public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
  public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
    static bool GetSmartPointer(HandleType &, NiPointer<T> &);
    static bool GetSmartPointer(const HandleType &handle, NiPointer<T> &out) {
        unsigned int bits = handle.iBits;
        if (bits) {
            unsigned int index = bits & 0x1fffff;
            unsigned int age = bits & 0x3e00000;
            BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &entry =
                BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            out = static_cast<T *>(entry.spPointer.m_pObject);
            if (!(entry.iHandleEntryBits & 0x4000000) ||
                (entry.iHandleEntryBits & 0x3e00000) != age ||
                (out.m_pObject->m_uiRefCount >> 11) != index)
                out = 0;
        } else {
            out = 0;
        }
        return out.m_pObject != 0;
    }
};
template <class I> class BSPointerHandleSmartPointer : public NiPointer<typename I::ObjectType> {
  public:
    BSPointerHandleSmartPointer(typename I::HandleType handle) {
        I::GetSmartPointer(static_cast<const typename I::HandleType &>(handle), *this);
    }
};
extern "C" const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;
template <class T> class CombatHandlePtrProxy {
  public:
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> Handle;
    T *pObject;
    Handle hObject;
    CombatHandlePtrProxy(T *object, Handle handle)
        : pObject(object),
          hObject(object ? BSUntypedPointerHandle_21_5_hNull
                         : static_cast<const BSUntypedPointerHandle<21, 5> &>(handle)) {}
};
template <class T> class CombatHandlePtr {
  public:
    NiPointer<T> spObject;
    T *pObject;
    CombatHandlePtr(const CombatHandlePtrProxy<T> &proxy) {
        if (proxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(proxy.hObject,
                                                                               spObject);
            pObject = spObject.m_pObject;
        } else {
            pObject = proxy.pObject;
        }
    }
    operator T *() const { return pObject; }
    T *operator->() const { return pObject; }
};

extern "C" float AITimer_fTimer;
extern "C" float fCombatAcquireItemPickupAnimationDelay_uValue_str;
class AITimer {
  public:
    float fStartTime, fTargetTime;
    bool IsSet() const { return fTargetTime > -FLT_MAX; }
    bool IsExpired() const { return AITimer_fTimer - fStartTime >= fTargetTime; }
    void Start(float duration) {
        fStartTime = AITimer_fTimer;
        fTargetTime = duration;
    }
    void Clear() {
        fStartTime = -FLT_MAX;
        fTargetTime = -FLT_MAX;
    }
};
class CombatObjectBase : public NiRefObject {};
class CombatObject;
class CombatObjectSaveLoadManager;
template <class C, class M, class S, class L> class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager,
                                          BGSSaveGameBuffer, BGSLoadGameBuffer> {};
class CombatPathController;
class CombatPath : public CombatObject {
  public:
    // The unused pure virtual entry remains unnamed pending a shared interface.
    virtual void UnresolvedCallback2() = 0;
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual void Update();
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;
    enum STATE { kFirstActive = 1, kLastActive = 4, kFailed = 6 };
    // Reconstructed active-state predicate; enum member names are reasoned.
    bool IsRunning() const { return eState >= kFirstActive && eState <= kLastActive; }
    STATE eState;
    STATE eLastState;
    int eSpeed;
    AITimer RetryTimer;
    AITimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    int Flags;
};
class TBO_InstanceData;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class M> class BSTSmartPointer {
  public:
    T *ptr;
};
class CombatAcquireObject {
  public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
};
template <class C, class Base> class CombatBehaviorContextChild : public Base {
  public:
    C *GetContext() const;
};
template <class C>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<C, CombatBehaviorAction> {};
class CombatBehaviorContextAcquireObject
    : public CombatBehaviorContext<CombatBehaviorContextAcquireObject> {
  public:
    CombatAcquireObject Object;
    CombatAcquireObject SecondaryObject;
    NiPointer<CombatPath> spPath;
    bool AcquireObject(const CombatAcquireObject &object);
};
class CombatState;
class CombatBehaviorController;
class CombatController {
  public:
    unsigned char unmodeledEventSource[64];
    CombatGroup *pCombatGroup;
    CombatState *pCombatState;
    CombatInventory *pCombatInventory;
    CombatBlackboard *pCombatBlackboard;
    CombatBehaviorController *pBehaviorController;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hAttacker, hTarget, hLastTarget;
    unsigned char unmodeledControllerState[260];
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
    unsigned char unmodeledControllerFlags[8];
};
class CombatBehaviorController {
  public:
    unsigned char unmodeledResourcesAndThreads[104];
    CombatController *pCombatController;
    unsigned int uiNextThreadID;
};
class CombatBehaviorThread {
  public:
    unsigned char unmodeledThreadStackAndState[344];
    CombatBehaviorController *pController;
    unsigned char unmodeledThreadTail[56];
    void SetFailed(bool failed);
    void Ascend();
};
extern "C" __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
class CombatBehaviorAccessors {
  public:
    static void Fail();
};
extern "C" BSFixedString FixedStrings_strPickup;
class ActionInput {
  public:
    struct Data {
        union {
            float fData;
            int iData;
            unsigned int uiData;
        };
        Data() : fData(0.0f) {}
    };
    enum ACTIONPRIORITY {};
    virtual ~ActionInput();
    NiPointer<TESObjectREFR> spRef;
    NiPointer<TESObjectREFR> spTargetRef;
    BGSAction *pAction;
    ACTIONPRIORITY ePriority;
    Data ActionData;
};
class TESIdleForm;
class TESActionData : public BGSActionData {};
class ScrapHeap;
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};
namespace AnimationSystemUtils {
class UtilsClipData;
}
class CombatAnimation {
    enum STATE {};
    TESActionData ActionData;
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
    STATE eState;

  public:
    enum ANIM { kActivate = 13 };
    CombatAnimation(Actor *, TESObjectREFR *, ANIM, ActionInput::Data);
    ~CombatAnimation();
    bool Check();
    bool Execute();
    float GetEventTime(const BSFixedString &);
    float GetLength();
};
class CombatBehaviorAcquireItem
    : public CombatBehaviorContextAction<CombatBehaviorContextAcquireObject> {
  public:
    NiPointer<CombatPath> spPath;
    CombatAcquireObject Item;
    AITimer PickupTimer;
    AITimer WaitTimer;
    void Update();
};

// src: PC_PDB_2019 0x1410cf900
void CombatBehaviorAcquireItem::Update() {
    if (spPath) {
        spPath->Update();
        if (spPath->eState == CombatPath::kFailed) {
            CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
            thread->SetFailed(true);
            thread->Ascend();
        } else if (!spPath->IsRunning()) {
            spPath = 0;
        }
    } else if (WaitTimer.IsSet()) {
        if (PickupTimer.IsSet() && PickupTimer.IsExpired()) {
            if (GetContext()->AcquireObject(Item))
                CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatInventory
                    ->ForceEquipmentUpdate();
            else
                CombatBehaviorAccessors::Fail();
            PickupTimer.Clear();
            Item.fRadius = -1.0f;
        } else if (WaitTimer.IsExpired()) {
            if (Item.fRadius < 0.0f) {
                CombatBehaviorController_pCurrentThread->Ascend();
            } else {
                BSPointerHandleSmartPointer<
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>
                    spref(Item.hRef);
                if (spref && !spref->IsDisabled() && !spref->IsDeleted()) {
                    CombatController *controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
                    CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(
                        controller->spCachedAttacker.m_pObject, controller->hAttacker));
                    Actor *referenceActor =
                        spref->cFormType == 65 ? static_cast<Actor *>(spref.m_pObject) : 0;
                    float height = 0.0f;
                    if (!referenceActor)
                        height = spref->GetModelBoundHeight();
                    AIProcess_SetActivationHeight(spattacker->pCurrentProcess,
                                  spref->data.Location.z - spattacker->data.Location.z + height);
                    CombatAnimation activateAnim(spattacker, spref, CombatAnimation::kActivate,
                                                 ActionInput::Data());
                    if (activateAnim.Check()) {
                        float time = activateAnim.GetEventTime(FixedStrings_strPickup);
                        PickupTimer.Start(time > 0.01f ? time : 0.01f);
                        time = activateAnim.GetLength();
                        WaitTimer.Start(time > 0.01f ? time : 0.01f);
                        activateAnim.Execute();
                    } else {
                        PickupTimer.Start(0.01f);
                        WaitTimer.Start(0.01f);
                    }
                } else {
                    CombatBehaviorAccessors::Fail();
                }
            }
        }
    } else {
        WaitTimer.Start(fCombatAcquireItemPickupAnimationDelay_uValue_str);
    }
}
static_assert(sizeof(TESForm) == 32, "form layout");
static_assert(sizeof(TESObjectREFR) == 272, "reference layout");
static_assert(sizeof(Actor) == 1168, "actor layout");
static_assert(sizeof(CombatAcquireObject) == 48, "acquire object layout");
static_assert(sizeof(CombatController) == 400, "controller layout");
static_assert(sizeof(CombatAnimation) == 136, "animation layout");
static_assert(sizeof(CombatPath) == 64, "path layout");
static_assert(sizeof(CombatHandlePtr<Actor>) == 16, "actor pointer layout");
static_assert(sizeof(CombatBehaviorAcquireItem) == 72, "action layout");

static_assert(sizeof(ActionInput) == 40, "action input layout");
static_assert(sizeof(ActionOutput) == 48, "action output layout");
static_assert(sizeof(BGSActionData) == 96, "base action data layout");
static_assert(sizeof(TESActionData) == 96, "action data layout");
static_assert(sizeof(BSScrapArrayAllocator) == 24, "scrap allocator layout");
static_assert(sizeof(BSScrapArray<AnimationSystemUtils::UtilsClipData>) == 32, "clip array layout");
}   // namespace ns_CombatBehaviorAcquireItem_Update

// @f4 0x1410cfdf0  game/ai/combat/CombatBehaviorAcquire.cpp:1039
namespace ns_CombatBehaviorAcquireFurniture_Enter {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : m_handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const Handle& arHandle) : Handle(arHandle) {}
};

// src: RTTI (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }

    uint32_t QHandleIndex() const { return m_uiRefCount >> 11; }
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; 0x110 bytes)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t pSinksA_pBuffer;
    uint64_t field70;
    uint64_t field78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t field88;
    uint64_t field90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t fieldA0;
    uint64_t fieldA8;
    uint64_t fieldB0;
    uint64_t pParentCell;
    uint64_t fieldC0;
    uint64_t fieldC8;
    uint64_t fieldD0;
    uint64_t fieldD8;
    uint64_t data_pObjectReference;
    uint64_t fieldE8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t field108;
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
};


class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(entry.m_pObject));
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex)
            {
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 (CombatHandlePtr<Actor>)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(T* apObject, const BSPointerHandle<T>& ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}

    T* pObject;
    BSPointerHandle<T> hObject;
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arPtr.pObject;
        }
    }

    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// src: PC_PDB_2019 (CombatController)
class CombatController
{
public:
    CombatHandlePtr<Actor> GetAttacker() const
    {
        return CombatHandlePtr<Actor>(pAttacker, GetAttackerHandle());
    }

    BSPointerHandle<Actor> GetAttackerHandle() const { return hAttacker; }

    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t Map_pTerminator;
    uint64_t field20;
    uint64_t Map_pTable;
    uint64_t field30;
    uint64_t field38;
    uint64_t pCombatGroup;
    uint64_t pCombatState;
    uint64_t pCombatInventory;
    uint64_t pCombatBlackboard;
    uint64_t pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    uint32_t hTarget_iBits;
    uint64_t field70;
    uint64_t field78;
    uint64_t pCurrentCombatStyle;
    uint64_t field88;
    uint64_t field90;
    uint64_t AimControllerArray_pBuffer;
    uint64_t fieldA0;
    uint64_t fieldA8;
    uint64_t pActiveAimController;
    uint64_t pCurrentAimController;
    uint64_t ViewControllerArray_pBuffer;
    uint64_t fieldC8;
    uint64_t fieldD0;
    uint64_t pActiveViewController;
    uint64_t CombatAreaArray_pBuffer;
    uint64_t fieldE8;
    uint64_t fieldF0;
    uint64_t pActiveCombatArea;
    uint64_t TargetSelectorArray_pBuffer;
    uint64_t field108;
    uint64_t field110;
    uint64_t spDefaultTargetSelector_m_pObject;
    uint64_t pActiveTargetSelector;
    uint64_t CombatObjectArray_pBuffer;
    uint64_t field130;
    uint64_t field138;
    uint64_t field140;
    uint64_t field148;
    uint64_t field150;
    uint64_t BehaviorTreeMap_pTerminator;
    uint64_t field160;
    uint64_t BehaviorTreeMap_pTable;
    uint64_t field170;
    Actor* pAttacker;
};

// src: PC_PDB_2019 (CombatBehaviorController)
class CombatBehaviorController
{
public:
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t ResourceMap_pTerminator;
    uint64_t field20;
    uint64_t ResourceMap_pTable;
    uint64_t ThreadArray_pBuffer;
    uint64_t field38;
    uint64_t field40;
    uint64_t CurrentThreadStack_pBuffer;
    uint64_t field50;
    uint64_t field58;
    uint64_t pDefaultThread;
    CombatController* pCombatController;
};

// src: PC_PDB_2019 (CombatBehaviorThread)
class CombatBehaviorThread
{
public:
    uint64_t Stack_pBuffer;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    uint64_t field88;
    uint64_t field90;
    uint64_t field98;
    uint64_t fieldA0;
    uint64_t fieldA8;
    uint64_t fieldB0;
    uint64_t fieldB8;
    uint64_t fieldC0;
    uint64_t fieldC8;
    uint64_t fieldD0;
    uint64_t fieldD8;
    uint64_t fieldE0;
    uint64_t fieldE8;
    uint64_t fieldF0;
    uint64_t fieldF8;
    uint64_t field100;
    uint64_t field108;
    uint64_t field110;
    uint64_t field118;
    uint64_t field120;
    uint64_t ContextPtr_pThread;
    uint64_t field130;
    uint64_t pCurrentNode;
    uint64_t pPreviousNode;
    uint64_t field148;
    uint32_t Flags_Flags;
    uint32_t uiThreadID;
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

extern const float DEG_1_CombatBehaviorAcquire;
extern const float CombatPath_DEFAULT_RADIUS;
extern const float real_00800000;

// src: PC_PDB_2019 PathingRequest
class PathingRequest
{
public:
    void SetGoal(float afDistance, float afAngle)
    {
        cFlags &= ~0x8;
        cFlags |= 0x4;
        if (afAngle != real_00800000)
        {
            fGoalDistance = afDistance;
            fGoalAngle = afAngle;
        }
        else
        {
            fGoalDistance = afDistance;
        }
    }

    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t Start_Location_pNavMesh;
    uint64_t Start_Location_pNavMeshes;
    uint64_t Start_Location_spCell_pPtr;
    uint64_t field38;
    uint64_t field40;
    float fGoalDistance;
    uint32_t Goal_TargetPoint_y;
    uint32_t Goal_TargetPoint_z;
    float fGoalAngle;
    uint64_t field58;
    uint64_t field60;
    uint64_t Goal_Location_pNavMesh;
    uint64_t Goal_Location_pNavMeshes;
    uint64_t Goal_Location_spCell_pPtr;
    uint8_t field80;
    uint8_t field81;
    uint8_t Goal_Location_uiFlags;
    uint8_t cFlags;
};

// src: PC_PDB_2019 CombatPath
class CombatPath : public NiRefObject
{
public:
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void vfunc08();
    virtual void vfunc09();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void vfunc0D();
    virtual void vfunc0E();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual PathingRequest* GetPathingRequest();
};

class CombatAimController;

// src: PC_PDB_2019 CombatFlagsT<__int64>
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) { Flags[0] = aFlags; }
    T Flags[1];
};

// src: PC_PDB_2019 CombatPathUtilities
class CombatPathUtilities
{
public:
    static CombatPath* CreatePath(Actor* apActor, const NiPoint3& arDestination, float afRadius, CombatFlagsT<__int64> aParameters);
};

// src: PC_PDB_2019 CombatAcquireObject
class CombatAcquireObject
{
public:
    uint64_t field00;
    uint64_t Object_pObject;
    uint64_t Object_spInstanceData_pPtr;
    uint32_t fRadius;
    NiPoint3 kLocation;
    float fDistance;
    uint32_t field2C;
};

// src: PC_PDB_2019 CombatBehaviorAcquireFurniture
class CombatBehaviorAcquireFurniture : public CombatBehaviorAction
{
public:
    void Enter();

    NiPointer<CombatPath> spPath;
    NiPointer<CombatAimController> spAimController;
    CombatAcquireObject Furniture;
};

// Starts a path to the furniture.
// src: PC_PDB_2019 0x1410cfdf0
void CombatBehaviorAcquireFurniture::Enter()
{
    CombatHandlePtrProxy<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    spPath = CombatPathUtilities::CreatePath(spattacker.GetPointer(), Furniture.kLocation, CombatPath_DEFAULT_RADIUS, CombatFlagsT<__int64>(5));
    const float fDistance = Furniture.fDistance;
    const float fAngle = DEG_1_CombatBehaviorAcquire;
    spPath->GetPathingRequest()->SetGoal(fDistance, fAngle);
    spPath->Start();
}
}   // namespace ns_CombatBehaviorAcquireFurniture_Enter
