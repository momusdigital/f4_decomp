// Functions of game/ai/combat/CombatViewController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <float.h>
#include "NiRefObject.h"
#include "TESForm.h"
#include "shared/BGSSaveGameBuffer.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "AITimer.h"
#include "shared/HandleManager.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatController.h"

// @f4 0x1409bc4a0  game/ai/combat/CombatViewController.cpp:226
namespace ns_CombatViewControllerGlance_ctor_BSPointerHandle {
extern long NiRefObject_ms_uiObjects;
extern float AITimer_fTimer;
class NiRefObject {
public:
 virtual ~NiRefObject();
 unsigned int m_uiRefCount;
 NiRefObject():m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
};
template<class T,class Manager,class Save,class Load> class CombatObjectT : public NiRefObject {};
class CombatObject : public CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer> {};
template<class T> class CombatFlagsT { public: T bits; CombatFlagsT():bits(0) {} };
class CombatViewController;
class CombatController { public: void AddViewController(CombatViewController*); };
namespace BSRandom { float Float(float,float); }
template<int I,int A> class BSUntypedPointerHandle {
public: unsigned int iBits;
 BSUntypedPointerHandle(const BSUntypedPointerHandle& other):iBits(other.iBits) {}
};
class AITimer {
public:
 float fStartTime,fTargetTime;
 AITimer():fStartTime(-FLT_MAX),fTargetTime(-FLT_MAX) {}
 void Start(float duration,float delay) { float start=AITimer_fTimer+delay; fTargetTime=duration; fStartTime=start-duration; }
};
class CombatViewController : public CombatObject {
public:
 enum PRIORITY { PRIORITY_DEFAULT=0 };
 virtual ~CombatViewController();
 NiPoint3 ViewLocation;
 CombatController* pCombatController;
 PRIORITY ePriority;
 CombatFlagsT<int> Flags;
 CombatViewController(CombatController* controller,PRIORITY priority):pCombatController(controller),ePriority(priority) { pCombatController->AddViewController(this); }
};
class CombatViewControllerGlance : public CombatViewController {
public:
 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hRef;
 AITimer Timer;
 CombatViewControllerGlance(CombatController*,PRIORITY,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,float,float);
 virtual ~CombatViewControllerGlance();
};
// src: PC_PDB_2019 0x1409bc4a0
CombatViewControllerGlance::CombatViewControllerGlance(CombatController* apCombatController,PRIORITY aePriority,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > ahRef,float afStartTime,float afTime)
 :CombatViewController(apCombatController,aePriority),hRef(ahRef)
{
 if(!(afTime>0)) afTime=BSRandom::Float(0.25f,0.4f);
 Timer.Start(afTime,afStartTime);
}
}   // namespace ns_CombatViewControllerGlance_ctor_BSPointerHandle

// @f4 0x1409bc5e0  game/ai/combat/CombatViewController.cpp:285
namespace ns_CombatViewControllerGlance_SaveGame {
class BGSSaveGameBuffer;
// addr: 0x1409bc5e0
// src: reasoned; PC_PDB_2019 0x1409bc5e0 (CombatViewControllerGlance::SaveGame, param apSaveGameBuffer)

struct BSHandleRefObject {
    virtual void V00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct TESObjectREFR {
    char pad00[0x20];
    BSHandleRefObject handleRef;
};

struct NiPointer {
    TESObjectREFR* m_pObject;

    ~NiPointer() throw() {
        if (m_pObject) {
            BSHandleRefObject* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct BSPointerHandle {
    uint32_t uiHandle;
};


struct CombatViewControllerGlance {
    char pad00[0x30];
    BSPointerHandle hRef;
    AITimer Timer;
};

void CombatViewController_SaveGame(const CombatViewControllerGlance* apThis, void* apSaveGameBuffer);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(BSPointerHandle& ahRef, TESObjectREFR*& aspOut);
void BGSSaveGameBuffer_SaveFormID_TESForm(void* apSaveGameBuffer, const TESObjectREFR* apForm, uint32_t auiFlags);
void AITimer_SaveGame(const AITimer* apTimer, void* apSaveGameBuffer);

void CombatViewControllerGlance_SaveGame(const CombatViewControllerGlance* apThis, BGSSaveGameBuffer* apSaveGameBuffer) {
    CombatViewController_SaveGame(apThis, apSaveGameBuffer);
    {
        BSPointerHandle hRef = apThis->hRef;
        TESObjectREFR* raw = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hRef, raw);
        NiPointer spRef;
        spRef.m_pObject = raw;
        BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, spRef.m_pObject, 0);
    }
    AITimer_SaveGame(&apThis->Timer, apSaveGameBuffer);
}
}   // namespace ns_CombatViewControllerGlance_SaveGame

// @f4 0x1409bc730  game/ai/combat/CombatViewController.cpp:258
namespace ns_CombatViewControllerGlance_UpdateViewLocation {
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

// A point in space.  src: PC_PDB_2019 NiPoint3
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& aPoint)
    {
        x = aPoint.x;
        y = aPoint.y;
        z = aPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    // vtable slots 0x008-0x3d0 are not used here
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk028();
    virtual void Unk030();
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
    virtual void Unk190();
    virtual void Unk198();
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
    virtual void Unk260();
    virtual void Unk268();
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
    virtual void Unk380();
    virtual void Unk388();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual NiPoint3 GetLookingAtLocation() const;

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases; TESObjectREFR::GetLookingAtLocation at vtable slot 0x3d8)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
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
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};


// Combat flag bits.  src: PC_PDB_2019 CombatFlagsT<int>
template <class T>
class CombatFlagsT {
public:
    T Flags;
};


// Where a combat actor looks.  src: PC_PDB_2019 CombatViewController
class CombatViewController : public CombatObject {
public:
    // src: PC_PDB_2019 CombatViewController::PRIORITY
    enum PRIORITY {
    };

    NiPoint3 ViewLocation;
    CombatController* pCombatController;
    PRIORITY ePriority;
    CombatFlagsT<int> Flags;
};

// Glances at a reference.  src: PC_PDB_2019 CombatViewControllerGlance
class CombatViewControllerGlance : public CombatViewController {
protected:
    void UpdateViewLocation();

public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    AITimer Timer;
};

// Looks where the glanced-at reference is looking, and marks the view location as set.
// src: PC_PDB_2019 0x1409bc730
void CombatViewControllerGlance::UpdateViewLocation()
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spref);
    if (spref) {
        ViewLocation = spref->GetLookingAtLocation();
        Flags.Flags |= 1;
    }
}
}   // namespace ns_CombatViewControllerGlance_UpdateViewLocation

// @f4 0x1409bc8d0  game/ai/combat/CombatViewController.cpp:321
namespace ns_CombatViewControllerPath_Update {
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

// src: PC_PDB_2019 (NiPoint3A)
__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
    }
};

// NiPoint3::ZERO
extern const NiPoint3 NiPoint3_ZERO;

class TESFile;

// src: RTTI (Actor; its BSHandleRefObject base sits at +0x20)
class Actor : public TESForm, public BSHandleRefObject {
public:
    // src: PC_PDB_2019 0x140db05a0
    bool ComputePathLookAtPoint(float afMinDistance, float afMaxDistance, float afLookAhead, NiPoint3A& arPoint) const;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<Actor>)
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

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    // Handles are copied by value.
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aHandle) : iBits(aHandle.iBits) {}

    bool IsValid() const { return iBits != 0; }

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const Handle& aHandle) : Handle(aHandle) {}
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// The handle that names no object.
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 HandleManager

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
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

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870 (Actor)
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

// A cached object pointer, or the handle to look it up through when nothing is cached.
// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>)
template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* apObject, const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}

    T* pObject;                                                   // 00
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;   // 08
};

// Resolves a CombatHandlePtrProxy: the looked-up object (kept alive) or the cached one.
// src: PC_PDB_2019 (CombatHandlePtr<Actor>)
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.IsValid()) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject.m_pObject;
        } else {
            pObject = arProxy.pObject;
        }
    }

    T* const& GetPtr() const { return pObject; }
    operator T*() const { return GetPtr(); }
    T* operator->() const { return GetPtr(); }

    NiPointer<T> spObject;   // 00
    T* pObject;              // 08
};

// src: PC_PDB_2019 (CombatController, reduced)
class CombatController {
public:
    ActorHandle GetAttackerHandle() const { return hAttacker; }
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, GetAttackerHandle()); }

    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t Map_pTerminator;
    uint64_t unk20;
    uint64_t Map_pTable;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t pCombatGroup;
    uint64_t pCombatState;
    uint64_t pCombatInventory;
    uint64_t pCombatBlackboard;
    uint64_t pBehaviorController;
    ActorHandle hAttacker;                    // 068
    uint32_t hTarget_iBits;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pCurrentCombatStyle;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t AimControllerArray_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t pActiveAimController;
    uint64_t pCurrentAimController;
    uint64_t ViewControllerArray_pBuffer;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t pActiveViewController;
    uint64_t CombatAreaArray_pBuffer;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t pActiveCombatArea;
    uint64_t TargetSelectorArray_pBuffer;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t spDefaultTargetSelector_m_pObject;
    uint64_t pActiveTargetSelector;
    uint64_t CombatObjectArray_pBuffer;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t BehaviorTreeMap_pTerminator;
    uint64_t unk160;
    uint64_t BehaviorTreeMap_pTable;
    uint64_t unk170;
    Actor* spCachedAttacker;                  // 178
};

// src: PC_PDB_2019 BSRandom
namespace BSRandom {
    // src: PC_PDB_2019 0x141b12e50
    float Float(float afMin, float afMax);
}

// The current game time.
extern float AITimer_fTimer;

extern float fCombatViewGlanceTimeMin_uValue_str;
extern float fCombatViewGlanceTimeMax_uValue_str;
extern float fCombatViewPathWaitTimeMin_uValue_str;
extern float fCombatViewPathWaitTimeMax_uValue_str;
extern float fCombatViewPathDistanceMin_uValue_str;
extern float fCombatViewPathDistanceMax_uValue_str;
extern float fCombatViewPathLookAheadTime_uValue_str;
extern float fCombatViewPathUpdateTime_uValue_str;

// src: PC_PDB_2019 (AITimer)
class AITimer {
public:
    void Start(float afDuration)
    {
        fStartTime = AITimer_fTimer;
        fTargetTime = afDuration;
    }
    bool Expired() const { return AITimer_fTimer - fStartTime >= fTargetTime; }

    float fStartTime;    // 00
    float fTargetTime;   // 04
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject {
public:
    virtual ~CombatObject();

    uint32_t uiRefCount;   // 08
};

// A word of flag bits with inline set/clear/test.
class CombatFlags {
public:
    bool IsSet(uint32_t aiFlag) const { return (iFlags & aiFlag) != 0; }
    void Set(uint32_t aiFlag) { iFlags |= aiFlag; }
    void Clear(uint32_t aiFlag) { iFlags &= ~aiFlag; }

    uint32_t iFlags;
};

// src: PC_PDB_2019 (CombatViewController)
class CombatViewController : public CombatObject {
public:
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void Update();

    NiPoint3 ViewLocation;                 // 10
    CombatController* pCombatController;   // 20
    int32_t ePriority;                     // 28
    CombatFlags Flags;                     // 2c
};

// src: PC_PDB_2019 (CombatViewController::CombatViewControllerPath)
class CombatViewControllerPath : public CombatViewController {
public:
    virtual void Update();

    AITimer Timer;   // 30
};

// Looks along the attacker's path; a found point is held for a while, a miss retries sooner.
// src: PC_PDB_2019 0x1409bc8d0
void CombatViewControllerPath::Update()
{
    if (Timer.Expired()) {
        if (Flags.IsSet(1)) {
            Flags.Clear(1);
            Timer.Start(BSRandom::Float(fCombatViewPathWaitTimeMin_uValue_str, fCombatViewPathWaitTimeMax_uValue_str));
        } else {
            CombatHandlePtr<Actor> spattacker(pCombatController->GetAttacker());
            NiPoint3A viewLocation(NiPoint3_ZERO);
            if (spattacker->ComputePathLookAtPoint(fCombatViewPathDistanceMin_uValue_str, fCombatViewPathDistanceMax_uValue_str, fCombatViewPathLookAheadTime_uValue_str, viewLocation)) {
                ViewLocation = viewLocation;
                Flags.Set(1);
            }
            Timer.Start(Flags.IsSet(1) ? BSRandom::Float(fCombatViewGlanceTimeMin_uValue_str, fCombatViewGlanceTimeMax_uValue_str) : fCombatViewPathUpdateTime_uValue_str);
        }
    }
}
}   // namespace ns_CombatViewControllerPath_Update
