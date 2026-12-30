// Functions of shared/formcomponents/BGSOpenCloseForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiObject.h"
#include "TESObjectREFR.h"
#include "Setting.h"
#include "shared/HandleManager.h"
#include "BSPointerHandle.h"
#include "NiObjectNET.h"
#include "types/NiRTTI.h"
#include "types/NiTimeController.h"
#include "shared/BGSOpenCloseForm.h"
#include "types/MemoryManager.h"
#include "types/NiUpdateData.h"

// @f4 0x1401430f0  shared/formcomponents/BGSOpenCloseForm.cpp:656
namespace ns_BGSOpenCloseForm_HandleAnimEnd_bool {
class TESObjectREFR;
extern NiRTTI BSAutoCloseController_ms_RTTI;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer(const NiPointer &other) : m_pObject(other.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  NiPointer &operator=(T *object) {
    if (m_pObject != object) {
      T *previous = m_pObject;
      if (object)
        object->IncRefCount();
      m_pObject = object;
      if (previous)
        previous->DecRefCount();
    }
    return *this;
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};
template <int I, int A> class BSUntypedPointerHandle {
public:
  unsigned iBits;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle() { iBits = BSUntypedPointerHandle_21_5_hNull; }
  BSPointerHandle(const BSPointerHandle &other) { iBits = other.iBits; }
  NiPointer<T> Get();
  NiPointer<T> Get() const;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectHandle &, NiPointer<TESObjectREFR> &);
class ExtraDataList {
public:
  ObjectHandle GetOpenCloseActivateRef();
  void SetOpenCloseActivateRef(ObjectHandle);
};
enum OBJECT_ACTION { OpenAction = 4 };
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void Slot74();
  virtual void Slot75();
  virtual void Slot76();
  virtual void Slot77();
  virtual void Slot78();
  virtual void Slot79();
  virtual void Slot80();
  virtual void Slot81();
  virtual void Slot82();
  virtual void Slot83();
  virtual void Slot84();
  virtual void Slot85();
  virtual void Slot86();
  virtual void Slot87();
  virtual void Slot88();
  virtual void Slot89();
  virtual void Slot90();
  virtual void Slot91();
  virtual void Slot92();
  virtual void Slot93();
  virtual void Slot94();
  virtual void Slot95();
  virtual void Slot96();
  virtual void Slot97();
  virtual void Slot98();
  virtual void Slot99();
  virtual void Slot100();
  virtual void Slot101();
  virtual void Slot102();
  virtual void Slot103();
  virtual void Slot104();
  virtual void Slot105();
  virtual void Slot106();
  virtual void Slot107();
  virtual void Slot108();
  virtual void Slot109();
  virtual void Slot110();
  virtual void Slot111();
  virtual void Slot112();
  virtual void Slot113();
  virtual void Slot114();
  virtual void Slot115();
  virtual void Slot116();
  virtual void Slot117();
  virtual void Slot118();
  virtual void Slot119();
  virtual void Slot120();
  virtual void Slot121();
  virtual void Slot122();
  virtual void Slot123();
  virtual void Slot124();
  virtual void Slot125();
  virtual void Slot126();
  virtual void Slot127();
  virtual void Slot128();
  virtual void Slot129();
  virtual void Slot130();
  virtual void Slot131();
  virtual void Slot132();
  virtual void Slot133();
  virtual void Slot134();
  virtual void Slot135();
  virtual void Slot136();
  virtual void Slot137();
  virtual void Slot138();
  virtual void Slot139();
  virtual NiObjectNET *Get3D();
  char referenceState[0xe0 - 0x30];
  TESForm *pObjectReference;
  char cellState[0x18];
  ExtraDataList *spExtraList;
  void SetAction(OBJECT_ACTION);
  void ClearAction(OBJECT_ACTION);
  ObjectHandle GetHandle();
};
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
template <class T, class Base> NiPointer<T> BSPointerHandle<T, Base>::Get() {
  NiPointer<T> result;
  RefManager::GetSmartPointer(*this, result);
  return result;
}
template <class T, class Base>
NiPointer<T> BSPointerHandle<T, Base>::Get() const {
  NiPointer<T> result;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(*this, result);
  return result;
}
static inline NiPointer<TESObjectREFR> Resolve(const ObjectHandle &handle) {
  return handle.Get();
}
namespace TESObjectREFR_Events {
void SendOpenCloseEvent(const NiPointer<TESObjectREFR> &,
                        const NiPointer<TESObjectREFR> &, bool);
}
class BGSOpenCloseForm {
public:
  virtual ~BGSOpenCloseForm();
  virtual void HandleOpenStart(TESObjectREFR *, TESObjectREFR *, bool);
  virtual void HandleCloseStart(TESObjectREFR *, TESObjectREFR *, bool);
  virtual void HandleOpenFinish(TESObjectREFR *, TESObjectREFR *);
  virtual void HandleCloseFinish(TESObjectREFR *, TESObjectREFR *);
  static BGSOpenCloseForm *GetAsOpenCloseForm(TESForm *);
  static void HandleAnimEnd(TESObjectREFR *apAnimRef, bool abOpen);
};
// src: PC_PDB_2019 0x1401430f0
void BGSOpenCloseForm::HandleAnimEnd(TESObjectREFR *apAnimRef, bool abOpen) {
  if (!apAnimRef)
    return;
  if (abOpen) {
    apAnimRef->SetAction(OpenAction);
    ObjectHandle hopenerref = apAnimRef->spExtraList->GetOpenCloseActivateRef();
    if (hopenerref.iBits != BSUntypedPointerHandle_21_5_hNull) {
      NiPointer<TESObjectREFR> spactionref = hopenerref.Get();
      BGSOpenCloseForm *form = GetAsOpenCloseForm(apAnimRef->pObjectReference);
      if (form)
        form->HandleOpenFinish(apAnimRef, spactionref.m_pObject);
      apAnimRef->spExtraList->SetOpenCloseActivateRef(ObjectHandle());
    }
    TESObjectREFR_Events::SendOpenCloseEvent(Resolve(apAnimRef->GetHandle()),
                                             hopenerref.Get(), true);
  } else {
    apAnimRef->ClearAction(OpenAction);
    ObjectHandle hcloserref = apAnimRef->spExtraList->GetOpenCloseActivateRef();
    if (hcloserref.iBits != BSUntypedPointerHandle_21_5_hNull) {
      NiPointer<TESObjectREFR> spactionref = hcloserref.Get();
      BGSOpenCloseForm *form = GetAsOpenCloseForm(apAnimRef->pObjectReference);
      if (form)
        form->HandleCloseFinish(apAnimRef, spactionref.m_pObject);
      apAnimRef->spExtraList->SetOpenCloseActivateRef(ObjectHandle());
    }
    TESObjectREFR_Events::SendOpenCloseEvent(Resolve(apAnimRef->GetHandle()),
                                             hcloserref.Get(), false);
    if (apAnimRef->Get3D()) {
      NiTimeController *controller =
          apAnimRef->Get3D()->GetController(&BSAutoCloseController_ms_RTTI);
      if (controller)
        apAnimRef->Get3D()->RemoveController(controller);
    }
  }
}
}   // namespace ns_BGSOpenCloseForm_HandleAnimEnd_bool

// @f4 0x1401435d0  shared/formcomponents/BGSOpenCloseForm.cpp:410
typedef uint64_t vfunc_t(...);


extern float fAutoCloseDelay_uValue_str;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t BSAutoCloseController_ms_RTTI;
extern __declspec(thread) uint8_t tls_start;
extern __declspec(thread) uint32_t etMemContextS;
uint64_t BSAutoCloseController_ctor(uint8_t *, uint8_t *);
uint8_t * TESObjectREFR_GetHandle(uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1401435d0
void BGSOpenCloseForm::AutoCloseRef(TESObjectREFR * apRef)
{
    uint8_t * a1 = (uint8_t *)apRef;
    uint16_t *v1;
    int64_t v3;
    int64_t v4;
    uint8_t *self;
    uint8_t *v5;
    uint8_t *v6;
    uint8_t *handle;
    int64_t *v8;
    uint64_t v9;
    bool v10;
    uint64_t home_8;

    if ((a1 != (uint8_t *)0x0) && (v4 = (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)a1 + 0x460)))(), v4 != 0)) {
        self = (uint8_t *)(*(uint64_t (**)(uint8_t *))(*(int64_t *)a1 + 0x460))(a1);
        v5 = ((uint8_t *)(((NiObjectNET *)(self))->GetController((NiRTTI const *)((uint8_t *)&BSAutoCloseController_ms_RTTI))));
        if (v5 == (uint8_t *)0x0) {
            v10 = MemoryManager_Instance_uiinitFence != 2;
            v4 = (int64_t)&tls_start;
            MemoryContextScope ctx0(0x74);
            if (v10) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            v6 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x50, 0, false)));
            if (v6 != (uint8_t *)0x0) {
                handle = TESObjectREFR_GetHandle(a1,(uint8_t *)(&home_8));
                v8 = (int64_t *)BSAutoCloseController_ctor(v6,handle);
            }
            else {
                v8 = (int64_t *)0x0;
            }
            v3 = *v8;
            v9 = (*(uint64_t (**)(uint8_t *))(*(int64_t *)a1 + 0x460))(a1);
            (*(void (**)(int64_t *, uint64_t))(v3 + 0x158))(v8,v9);
            if (*(int64_t *)(a1 + 0xf0) != 0) {
                v1 = (uint16_t *)(*(int64_t *)(a1 + 0xf0) + 0x20);
                *v1 = *v1 & 0xffbf;
            }
            return;
        }
        *(float *)(v5 + 0x4c) = fAutoCloseDelay_uValue_str;
    }
    return;
}

// @f4 0x140143c30  shared/formcomponents/BGSOpenCloseForm.cpp:781
namespace ns_BGSOpenCloseForm_DoSetOpenState {
// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    uint32_t uiRefCount;
};
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};
// src: RTTI (BaseFormComponent)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
class TESFile;
class NiRTTI;
class NiTimeController;
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm : public BaseFormComponent {
public:
    TESFile** pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t iInGameFormFlags;
    uint8_t cFormType;
    bool IsFlag14() const { return ((iFormFlags >> 14) & 1) != 0; }
};
// src: PC_PDB_2019 NiObjectNET
class NiObjectNET {
public:
    // src: PC_PDB_2019 0x141b97e00
    NiTimeController* GetController(const NiRTTI* apRTTI) const;
    // src: PC_PDB_2019 0x141b97c30
    void RemoveController(NiTimeController* apController);
};
// src: PC_PDB_2019 NiAVObject
class NiAVObject : public NiObjectNET {
};
// src: PC_PDB_2019 BSAutoCloseController::ms_RTTI
extern const NiRTTI BSAutoCloseController_ms_RTTI;
// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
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
    BSUntypedPointerHandle() : iBits(0) {}
    // Handles are copied by value through the engine's own copy constructor.
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aHandle) : iBits(aHandle.iBits) {}
    bool operator==(const BSUntypedPointerHandle& aHandle) const { return iBits == aHandle.iBits; }
    bool operator!=(const BSUntypedPointerHandle& aHandle) const { return iBits != aHandle.iBits; }
    unsigned int iBits;
};
// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const Handle& aHandle) : Handle(aHandle) {}
};
// The handle that names no object.
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;
class TESObjectREFR;
// src: PC_PDB_2019 ExtraDataList
class ExtraDataList {
public:
    // src: PC_PDB_2019 0x14008f460
    BSPointerHandle<TESObjectREFR> GetOpenCloseActivateRef();
    // src: PC_PDB_2019 0x14008f490
    void SetOpenCloseActivateRef(BSPointerHandle<TESObjectREFR> ahRef);
};
// src: PC_PDB_2019 BSTSmartPointerIntrusiveRefCount
struct BSTSmartPointerIntrusiveRefCount {
};
// src: PC_PDB_2019 BSTSmartPointer
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};
// src: PC_PDB_2019 TESBoundObject
class TESBoundObject : public TESForm {
};
// A 16-byte aligned point.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};
// src: PC_PDB_2019 OBJ_REFR (size 0x30)
struct OBJ_REFR {
    NiPoint3A angle;  // +0x00
    NiPoint3A location;  // +0x10
    TESBoundObject* objectReference;  // +0x20
};
// src: PC_PDB_2019 OBJECT_ACTION
enum OBJECT_ACTION {
    OBJECT_ACTION_OPEN = 4
};
class TESObjectCELL;
class BGSInventoryList;
class NiControllerManager;
class NiControllerSequence;
// src: PC_PDB_2019 BSTEventSink<BSActiveGraphIfInactiveEvent>
class BSTEventSinkActiveGraph {
public:
    virtual ~BSTEventSinkActiveGraph();
};
// src: PC_PDB_2019 BSTEventSink<BSAnimationGraphEvent>
class BSTEventSinkAnimGraph {
public:
    virtual ~BSTEventSinkAnimGraph();
};
// src: PC_PDB_2019 BSTEventSink<BGSInventoryListEvent::Event>
class BSTEventSinkInventory {
public:
    virtual ~BSTEventSinkInventory();
};
// src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    // src: PC_PDB_2019 0x14081cdb0
    bool HasAnimationGraphManager() const;
};
// src: PC_PDB_2019 BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
class BSTEventSourceActorValue {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};
// src: PC_PDB_2019 LOADED_REF_DATA
class LOADED_REF_DATA {
public:
    uint8_t unk00[0x20];
    uint8_t flags20;
    bool IsFlag0() const { return flags20 & 1; }
};
// src: PC_PDB_2019 NiFixedString stand-in for a sequence name key
struct SequenceName {
    const char* pName;
};
extern const SequenceName FixedStrings_strOpenString;
extern const SequenceName FixedStrings_strCloseString;
extern bool bCutDoors_uValue_str;
// src: PC_PDB_2019 DoorTeleportData
class DoorTeleportData;
// A placed reference.  src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSinkActiveGraph, public BSTEventSinkAnimGraph, public BSTEventSinkInventory, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSourceActorValue {
public:
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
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
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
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
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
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
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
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
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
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
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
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
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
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
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void Unk07C();
    virtual void Unk07D();
    virtual void Unk07E();
    virtual void Unk07F();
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
    virtual void Unk08A();
    virtual void Unk08B();
    // src: PC_PDB_2019 TESObjectREFR::Get3D
    virtual NiAVObject* Get3D() const;
    // src: PC_PDB_2019 0x1403f91b0
    void SetAction(OBJECT_ACTION aeAction);
    // src: PC_PDB_2019 0x1403f9230
    void ClearAction(OBJECT_ACTION aeAction);
    // src: PC_PDB_2019 0x14047fc20
    DoorTeleportData* GetTeleport() const;
    // src: PC_PDB_2019 0x1403edd20
    void SetLastFinishedSequence(const char* asSequence);
    TESObjectCELL* pParentCell;  // +0xb8
    OBJ_REFR data;  // +0xc0
    LOADED_REF_DATA* pLoadedData;  // +0xf0
    bool Is3DLoaded() const { return pLoadedData ? pLoadedData->IsFlag0() : false; }
    BGSInventoryList* pInventoryList;  // +0xf8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +0x100
};
// src: PC_PDB_2019 NiControllerManager
class NiControllerManager : public NiObjectNET {
public:
    // src: PC_PDB_2019 0x141c0f840
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);
    // src: PC_PDB_2019 0x14013ec10
    NiControllerSequence* NiControllerManager_GetSequenceByName(const SequenceName& aName);
    NiControllerSequence* GetSequenceByName(const SequenceName& aName) { return NiControllerManager_GetSequenceByName(aName); }
};
// src: PC_PDB_2019 NavMeshObstacleManager
class NavMeshObstacleManager {
public:
    // src: PC_PDB_2019 0x140757450
    void OnDoorOpen(TESObjectREFR* apDoor);
    // src: PC_PDB_2019 0x1407575b0
    void OnDoorClose(TESObjectREFR* apDoor);
};
extern NavMeshObstacleManager* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;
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
    static bool GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut);
};
// Points the smart pointer at the handle's object; a stale handle is cleared.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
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
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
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
// Looks up the object a handle names.
inline NiPointer<TESObjectREFR> GetRefFromHandle(const BSPointerHandle<TESObjectREFR>& ahRef)
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spRef);
    return spRef;
}
// A form that opens and closes (doors, containers).  src: PC_PDB_2019 BGSOpenCloseForm
class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
    virtual void HandleOpenStart(TESObjectREFR* apRef, TESObjectREFR* apActionRef, bool abSnap);
    virtual void HandleCloseStart(TESObjectREFR* apRef, TESObjectREFR* apActionRef, bool abSnap);
    virtual void HandleOpenFinish(TESObjectREFR* apRef, TESObjectREFR* apActionRef);
    virtual void HandleCloseFinish(TESObjectREFR* apRef, TESObjectREFR* apActionRef);
    // src: PC_PDB_2019 0x140142ae0
    static BGSOpenCloseForm* GetAsOpenCloseForm(TESForm* apForm);
    static void DoSetOpenState(TESObjectREFR* apRef, bool abOpen, bool abSnap);
};
void PlayOpenCloseAnimHelper(TESObjectREFR* apRef, NiControllerManager* apManager, NiControllerSequence* apPlay, NiControllerSequence* apOther, bool abSnap);  // PlayOpenCloseAnimHelper
void AttemptOpenCloseAnimation(TESObjectREFR* apRef, bool abOpen);  // AttemptOpenCloseAnimation
void DequeueStateChange(const TESObjectREFR* apRef);  // DequeueStateChange
// src: PC_PDB_2019 0x140143c30
void BGSOpenCloseForm::DoSetOpenState(TESObjectREFR* apRef, bool abOpen, bool abSnap)
{
    if (!apRef) {
        return;
    }
    BGSOpenCloseForm* pForm = GetAsOpenCloseForm(apRef->data.objectReference);
    if (!pForm) {
        return;
    }
    if (abOpen) {
        apRef->SetAction(OBJECT_ACTION_OPEN);
    } else {
        apRef->ClearAction(OBJECT_ACTION_OPEN);
    }
    NiControllerManager* pManager = NiControllerManager::GetNiControllerManager(apRef->Get3D());
    NiControllerSequence* pOpenSeq;
    NiControllerSequence* pCloseSeq;
    if (pManager) {
        pOpenSeq = pManager->GetSequenceByName(FixedStrings_strOpenString);
        pCloseSeq = pManager->GetSequenceByName(FixedStrings_strCloseString);
    } else {
        pOpenSeq = nullptr;
        pCloseSeq = nullptr;
    }
    bool bHasGraph = false;
    if (pOpenSeq && pCloseSeq) {
        NiControllerSequence* pPlaySeq;
        NiControllerSequence* pOtherSeq;
        if (abOpen) {
            pPlaySeq = pOpenSeq;
            pOtherSeq = pCloseSeq;
            NiPointer<TESObjectREFR> spactionref = GetRefFromHandle(apRef->spExtraList->GetOpenCloseActivateRef());
            pForm->HandleOpenStart(apRef, spactionref, abSnap);
        } else {
            pPlaySeq = pCloseSeq;
            pOtherSeq = pOpenSeq;
            NiPointer<TESObjectREFR> spactionref = GetRefFromHandle(apRef->spExtraList->GetOpenCloseActivateRef());
            pForm->HandleCloseStart(apRef, spactionref, abSnap);
        }
        PlayOpenCloseAnimHelper(apRef, pManager, pPlaySeq, pOtherSeq, abSnap);
    } else {
        bHasGraph = apRef->HasAnimationGraphManager();
        if (bHasGraph == true) {
            AttemptOpenCloseAnimation(apRef, abOpen);
        } else {
            if (abOpen) {
                apRef->SetLastFinishedSequence("Open");
            } else {
                apRef->SetLastFinishedSequence("Close");
            }
        }
    }
    if (abSnap && !bHasGraph) {
        {
            NiPointer<TESObjectREFR> spactionref = GetRefFromHandle(apRef->spExtraList->GetOpenCloseActivateRef());
            if (abOpen) {
                pForm->HandleOpenFinish(apRef, spactionref);
            } else {
                pForm->HandleCloseFinish(apRef, spactionref);
            }
        }
        apRef->spExtraList->SetOpenCloseActivateRef(BSUntypedPointerHandle_21_5_hNull);
        if (bCutDoors_uValue_str && apRef->data.objectReference->cFormType == 0x20 && apRef->Get3D() && !apRef->GetTeleport()
            && !apRef->IsFlag14() && apRef->Is3DLoaded()) {
            if (abOpen) {
                BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager->OnDoorOpen(apRef);
            } else {
                BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager->OnDoorClose(apRef);
            }
        }
    }
    DequeueStateChange(apRef);
}
}   // namespace ns_BGSOpenCloseForm_DoSetOpenState

// @f4 0x140145990  shared/formcomponents/BGSOpenCloseForm.cpp:246
namespace ns_BSAutoCloseController_Update {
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
    BSUntypedPointerHandle() : iBits(0) {}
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
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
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
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}



// Forms that open and close.  src: PC_PDB_2019 BGSOpenCloseForm
class BGSOpenCloseForm {
public:
    // src: PC_PDB_2019 0x140143720
    static bool SetOpenState(TESObjectREFR* apRef, bool abOpen, bool abSnap);
};

// Seconds since the last frame.
extern float Main_fFrameAnimTime;

namespace {

// Closes a reference once its timer runs out.  src: RTTI (BSAutoCloseController, in an anonymous namespace)
class BSAutoCloseController : public NiTimeController {
public:
    virtual ~BSAutoCloseController();
    virtual void Update(NiUpdateData& arData);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    float fTimeLeft;
};

}

// Counts the timer down and closes the reference when it runs out.
// src: PC_PDB_2019 0x140145990
void BSAutoCloseController::Update(NiUpdateData&)
{
    if (fTimeLeft > 0.0f) {
        fTimeLeft -= Main_fFrameAnimTime;
        if (!(fTimeLeft >= 0.0f)) {
            NiPointer<TESObjectREFR> spref;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spref);
            if (spref) {
                BGSOpenCloseForm::SetOpenState(spref, false, false);
            }
        }
    }
}
}   // namespace ns_BSAutoCloseController_Update

// @f4 0x1429aafe0  shared/formcomponents/BGSOpenCloseForm.cpp:45
namespace ns_init_bAnimateDoorPhysics {
// src: PC_PDB_2019 0x1429aafe0: bAnimateDoorPhysics. One definition, two functions: its dynamic initializer 0x1429aafe0 and its atexit
// destructor 0x142b574c0.
SettingT<INISettingCollection> bAnimateDoorPhysics("bAnimateDoorPhysics:General", false);
}   // namespace ns_init_bAnimateDoorPhysics

// @f4 0x1429ab040  shared/formcomponents/BGSOpenCloseForm.cpp:46
namespace ns_init_fAutoCloseDelay {
// src: PC_PDB_2019 0x1429ab040: fAutoCloseDelay. One definition, two functions: its dynamic initializer 0x1429ab040 and its atexit
// destructor 0x142b57500.
SettingT<INISettingCollection> fAutoCloseDelay("fAutoCloseDelay:General", 0.5f);
}   // namespace ns_init_fAutoCloseDelay

// @f4 0x142b574c0
namespace ns_atexit_bAnimateDoorPhysics {
// src: PC_PDB_2019 0x1429aafe0: bAnimateDoorPhysics. One definition, two functions: its dynamic initializer 0x1429aafe0 and its atexit
// destructor 0x142b574c0.
SettingT<INISettingCollection> bAnimateDoorPhysics("bAnimateDoorPhysics:General", false);
}   // namespace ns_atexit_bAnimateDoorPhysics

// @f4 0x142b57500
// src: PC_PDB_2019 0x1429ab040: fAutoCloseDelay. One definition, two functions: its dynamic initializer 0x1429ab040 and its atexit
// destructor 0x142b57500.
SettingT<INISettingCollection> fAutoCloseDelay("fAutoCloseDelay:General", 0.5f);
