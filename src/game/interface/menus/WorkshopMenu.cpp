// Functions of game/interface/menus/WorkshopMenu in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include <new>
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include <intrin.h>
#include "TESForm.h"
#include <string.h>
#include <cstdint>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <type_traits>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <math.h>
#include <cstring>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/AllocatorStub.h"
#include "shared/ArrayCount.h"
#include "shared/HandleEntry.h"
#include "shared/HandleOwner.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/Part.h"
#include "shared/RefCounted.h"
#include "ENUM_FORM_ID.h"
#include "shared/FixedString.h"
#include "Actor.h"
#include "shared/HandleManager.h"
#include "BSTEventSource.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "fields/TESForm.h"
#include "TESFileContainer.h"
#include "shared/BSTArrayIterator.h"
#include "types/ControlMap.h"
#include "types/BSGameDataSystemUtility.h"
#include "types/BGSKeyword.h"
#include "types/BGSConstructibleObject.h"
#include "NiAVObject.h"
#include "types/GameMenuBase.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/BSVisit.h"
#include "enums/MENU_RENDER_CONTEXT.h"
#include "enums/UI_MESSAGE_TYPE.h"
#include "shared/IOTask.h"

// @f4 0x140beddf0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_WorkshopMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool WorkshopMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_WorkshopMenu_lambda_3917b636_operator_call

// @f4 0x140bede40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_WorkshopMenu_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool WorkshopMenu_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_WorkshopMenu_lambda_4b841932_operator_call

// @f4 0x140befce0  game/interface/menus/WorkshopMenu.cpp:871
namespace ns_WorkshopMenu_PreDisplay {
struct WorkshopMenu;

struct WorkshopMenu
{
    uint8_t pad0[0x1b0];
    unsigned char m8; // +0x8
};

void Inventory3DManager_Display(void*);

void WorkshopMenu_PreDisplay(WorkshopMenu* apArg1)
{
    Inventory3DManager_Display(&apArg1->m8);
}
}   // namespace ns_WorkshopMenu_PreDisplay

// @f4 0x140befe30  game/interface/menus/WorkshopMenu.cpp:910
void Workshop_RequestExitWorkshop();

void WorkshopMenu_CloseWorkshop(void)
{
    Workshop_RequestExitWorkshop();
    return;
}

// @f4 0x140befe40  game/interface/menus/WorkshopMenu.cpp:989
namespace ns_WorkshopMenu_ShouldHandleEvent {
struct Manager
{
    char pad00[0x1e0];
    uint32_t count;                   // 0x1e0
};

extern Manager* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

void* InterfaceStrings_QWorkshop_CaravanMenu();
bool UI_GetMenuOpen_BSFixedString(Manager* self, void* arg);

bool WorkshopMenu_ShouldHandleEvent()
{
    Manager* mgr = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (!(mgr->count > 0))
    {
        if (!UI_GetMenuOpen_BSFixedString(mgr, InterfaceStrings_QWorkshop_CaravanMenu()))
            return true;
    }
    return false;
}
}   // namespace ns_WorkshopMenu_ShouldHandleEvent

// @f4 0x140bf1950  game/interface/menus/WorkshopMenu.cpp:859
namespace ns_WorkshopMenu_AdvanceMovie {
// The object ExamineConfirmMenu_pConfirmCallback points to; slot 1 is called when the workshop closes.
struct ICallback {
    virtual void Slot0();
    virtual void OnWorkshopClosed();
};

struct WorkshopMenu {
    void WorkshopMenu_AdvanceMovie();
};

extern bool ExamineConfirmMenu_ConfirmDebounce;
extern ICallback* ExamineConfirmMenu_pConfirmCallback;
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
// The base menu's slot 4.
void IMenu_AdvanceMovie(WorkshopMenu* menu);
void* InterfaceStrings_QExamineConfirmMenu();
bool UI_GetMenuOpen_BSFixedString(void* manager, void* menuName);
bool ExamineConfirmMenu_QLastResult();
void ExamineConfirmMenu_SetConfirmCallback(bool value);

// src: RTTI - WorkshopMenu, virtual function slot 4: after the base menu's handling, notify the listener once
// (unless suppressed by ExamineConfirmMenu_ConfirmDebounce or the menu is still open) and reset the workshop state.
void WorkshopMenu::WorkshopMenu_AdvanceMovie()
{
    IMenu_AdvanceMovie(this);
    bool suppressed = ExamineConfirmMenu_ConfirmDebounce;
    ExamineConfirmMenu_ConfirmDebounce = false;
    if (suppressed || ExamineConfirmMenu_pConfirmCallback == NULL)
    {
        return;
    }
    void* manager = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (!UI_GetMenuOpen_BSFixedString(manager, InterfaceStrings_QExamineConfirmMenu()))
    {
        if (ExamineConfirmMenu_QLastResult())
        {
            ExamineConfirmMenu_pConfirmCallback->OnWorkshopClosed();
        }
        ExamineConfirmMenu_SetConfirmCallback(false);
    }
}
}   // namespace ns_WorkshopMenu_AdvanceMovie

// @f4 0x140bf19d0  game/interface/menus/WorkshopMenu.cpp:2864
namespace ns_WorkshopMenu_PassesRenderConditionText {
void BSReadWriteLock_LockForRead(void* lock) throw();
void BSReadWriteLock_UnlockRead(void* lock) throw();
uint32_t BSFixedString_QLength(void* arg) throw();
extern void* strWorkshopMenu3D;

// Stand-in for the menu base class; IMenu_PassesRenderConditionText / IMenu_IsMenuDisplayEnabled are its members.
class MenuBase_IMenu_PassesRenderConditionText
{
public:
    virtual ~MenuBase_IMenu_PassesRenderConditionText();
    bool IMenu_PassesRenderConditionText() throw();
    bool IMenu_IsMenuDisplayEnabled() throw();

    char pad08[0x58 - 0x8];
    uint32_t menuFlags;             // 0x58
    char pad5C[0x63 - 0x5C];
    bool flag63;                    // 0x63
    char pad64[0x188 - 0x64];
    uint32_t count188;              // 0x188
    char pad18C[0x1a0 - 0x18C];
    uint32_t count1a0;              // 0x1A0
    char pad1A4[4];
    char lock[8];                   // 0x1A8
};

// src: RTTI (class name; virtual slot 7)
class WorkshopMenu : public MenuBase_IMenu_PassesRenderConditionText
{
public:
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText(int message, void** arg);
};

bool WorkshopMenu::PassesRenderConditionText(int aeReason, void** arCustomRendererName)
{
    bool result = IMenu_PassesRenderConditionText();
    if (aeReason == MRC_RENDER_COPYQUADS && IMenu_IsMenuDisplayEnabled() && flag63 && (menuFlags & 0x8000) > 0 && BSFixedString_QLength(arCustomRendererName) && *arCustomRendererName == strWorkshopMenu3D)
    {
        void* guard = lock;
        BSReadWriteLock_LockForRead(guard);
        result |= (count188 != 0 || count1a0 != 0);
        if (guard)
            BSReadWriteLock_UnlockRead(guard);
    }
    return result;
}
}   // namespace ns_WorkshopMenu_PassesRenderConditionText

// @f4 0x140bf1a90  game/interface/menus/WorkshopMenu.cpp:2941
namespace ns_WorkshopMenu_TransferCachedShaderFXQuadsForRenderer {
class WorkshopMenu;
class WorkshopEventSource;
class WorkshopEventTarget;

void BSReadWriteLock_LockForRead(void* lock) throw(); // BSSpinLock::Lock (the lock's out-of-line acquire)
void BSReadWriteLock_UnlockRead(void* lock) throw(); // BSSpinLock::Unlock (the lock's out-of-line release)

// src: modding community (BSAutoLock: holds the lock for its scope)
struct WorkshopAutoLock {
    void* lock;

    explicit WorkshopAutoLock(void* l) throw() : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~WorkshopAutoLock() throw()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

// src: reasoned layout from this function: the event (its source first)
struct BSFixedString {
    void* source;   // 00
};

// src: RTTI (.?AVWorkshopMenu@@); fields from this function
struct WorkshopMenu {
    uint8_t unk000[0x48];
    void* source;          // 48 (the menu's own source)
    uint8_t unk050[0x128];
    uint8_t unk178[0x18];  // 178
    uint8_t unk190[0x18];  // 190
    uint8_t lock[8];       // 1A8
};

extern void* strWorkshopMenu3D;                                                // the workshop event source
WorkshopEventTarget* Interface3D_Renderer_GetByName(void* source) throw();                        // the source's current target
void Interface3D_Renderer_TransferCachedShaderFXQuadsForRenderer(WorkshopEventTarget* target, void* first, void* second) throw(); // fills the target from the two lists
void GameMenuBase_TransferCachedShaderFXQuadsForRenderer(WorkshopMenu* menu, const BSFixedString* event); // the menu's own event handling

// src: RTTI (slot 17 of WorkshopMenu's vtable); the function's name is not known. Handles events from the menu's own
// source; for workshop events, fills the current target from the lists at +0x178 and +0x190 under the lock at +0x1A8.
void WorkshopMenu_TransferCachedShaderFXQuadsForRenderer(WorkshopMenu* menu, const BSFixedString& arRendererName)
{
    if (arRendererName.source == menu->source) {
        GameMenuBase_TransferCachedShaderFXQuadsForRenderer(menu, &arRendererName);
        return;
    }
    if (arRendererName.source == strWorkshopMenu3D) {
        WorkshopEventTarget* target = Interface3D_Renderer_GetByName(&strWorkshopMenu3D);
        if (target) {
            WorkshopAutoLock locker(menu->lock);
            Interface3D_Renderer_TransferCachedShaderFXQuadsForRenderer(target, menu->unk178, menu->unk190);
        }
    }
}
}   // namespace ns_WorkshopMenu_TransferCachedShaderFXQuadsForRenderer

// @f4 0x140bf1bf0  game/interface/menus/WorkshopMenu.cpp:2762
namespace ns_WorkshopMenu_ResetOnInput {
struct Localm38;
struct WorkshopMenu;

struct Localm38
{
	char pad00[0x30];
};

struct WorkshopMenu
{
	char pad00[0x42e];
	unsigned char bInEditMode;
    void ResetOnInput();
};

extern unsigned __int64 pPlayer_2;
extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern unsigned char Workshop_bMenuModeFlag;
extern unsigned int Workshop_hPlacementItem;
void Workshop_ContextData_ctor(void*, unsigned __int64);
unsigned char Workshop_QNewItemMode();
void Workshop_ToggleEditMode(void*);
unsigned char Workshop_HasActiveEditItem();
void Workshop_CancelActiveEdit(void*);

void WorkshopMenu::ResetOnInput()
{
	Localm38 workshopContext;
	Workshop_ContextData_ctor(&workshopContext, pPlayer_2);
	unsigned char newItemMode = Workshop_QNewItemMode();
	if ((unsigned char)newItemMode)
	{
	Workshop_ToggleEditMode(&workshopContext);
	}
	else
	{
	unsigned char hasActiveEditItem = Workshop_HasActiveEditItem();
	if ((unsigned char)hasActiveEditItem)
	{
	Workshop_CancelActiveEdit(&workshopContext);
	}
	}
	bInEditMode = 0;
	unsigned int v0 = BSUntypedPointerHandle_21_5_hNull;
	Workshop_bMenuModeFlag = 0;
	Workshop_hPlacementItem = v0;
}
}   // namespace ns_WorkshopMenu_ResetOnInput

// @f4 0x140bf2130  game/interface/menus/WorkshopMenu.cpp:2909
namespace ns_WorkshopMenu_CheckAndSetItemForPlacement {

// src: PC_PDB_2019 NiPointer (reference-counted smart pointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    // Q14: no destructor declared; CheckAndSetItemForPlacement releases its reference explicitly.
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 BSPointerHandleManagerInterface
template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& arHandle, NiPointer<T>& arSmartPointer);
};

class WorkshopMenu
{
public:
    void CheckAndSetItemForPlacement();
};

namespace Workshop
{
    // src: PC_PDB_2019 Workshop::WorkshopMenuNode
    class WorkshopMenuNode
    {
    public:
        char pad00[0x28];
        TESForm* pForm;   // +0x28
    };

    // src: PC_PDB_2019 Workshop::ContextData
    struct ContextData
    {
        ContextData(const Actor& arActor);
        char pad00[0x30];
    };

    WorkshopMenuNode* GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int& auiColumn);
    bool HasActiveEditItem();
    bool CanScrapPlacementRef(bool abFlag);
    float GetBudgetFraction();
    bool GetAvailableCount(unsigned int& auiCount, unsigned int auiRow, unsigned int auiColumn);
    void ToggleEditMode(const ContextData& arContext);
}

extern unsigned short Workshop_uiCurrentRow;
extern Actor* pPlayer_2;
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > Workshop_hPlacementItem;
extern bool Workshop_bEditMode;
extern const float real_3f800000;

// src: PC_PDB_2019 0x140bf2130
void WorkshopMenu::CheckAndSetItemForPlacement()
{
    unsigned int uicolumn = 0;
    Workshop::WorkshopMenuNode* pNode = Workshop::GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, uicolumn);
    if (Workshop::HasActiveEditItem() && !Workshop::CanScrapPlacementRef(true))
        return;
    if (pNode && pNode->pForm && !(Workshop::GetBudgetFraction() >= real_3f800000))
    {
        Workshop::ContextData workshopContext(*pPlayer_2);
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hPlacementItem, spref);
        unsigned int uiCount;
        unsigned int uiAvailable = !Workshop::GetAvailableCount(uiCount, Workshop_uiCurrentRow, uicolumn) ? 0 : uiCount;
        // Q14: the reference is released by hand from a register copy. The game keeps the pointer in a
        // nonvolatile register across the calls and never reloads spref (likely whole-program knowledge
        // that the callees do not write it); an inline NiPointer destructor here reloads it from the stack.
        TESObjectREFR* pRef = spref;
        bool bKeep = uiAvailable ? (pRef && Workshop::HasActiveEditItem()) : Workshop_bEditMode;
        if (!bKeep)
            Workshop::ToggleEditMode(workshopContext);
        if (pRef)
            pRef->DecRefCount();
    }
}
}   // namespace ns_WorkshopMenu_CheckAndSetItemForPlacement

// @f4 0x140bf2f50  game/interface/menus/WorkshopMenu.cpp:2793
namespace ns_WorkshopMenu_ProcessEvent_BuildableAreaEvent {
class WorkshopMenu;

int WorkshopMenu_ProcessEvent_BuildableAreaEvent(const WorkshopMenu*)
{
    return Continue;
}
}   // namespace ns_WorkshopMenu_ProcessEvent_BuildableAreaEvent

// @f4 0x140bf2f60  game/interface/menus/WorkshopMenu.cpp:2824
namespace ns_WorkshopMenu_ProcessEvent_PickRefUpdateEvent {
class Actor;
class TESFileArray;
class TESForm {
protected:
    const void* vtable;
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class NiRefObject {
protected:
    void DeleteThis() { vtable->deleteThis(this); }

    struct VTable {
        void* destructor;
        void (*deleteThis)(NiRefObject*);
    };
    const VTable* vtable;
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    const Actor* AsActor() const;
    bool IsDead(bool includeDying) const { return static_cast<const VTable*>(TESForm::vtable)->isDead(this, includeDying); }
    bool IsSpline() const;

private:
    struct VTable {
        void* precedingMethods[0x600 / sizeof(void*)];
        bool (*isDead)(const TESObjectREFR*, bool);
    };
};

class Actor : public TESObjectREFR {};
inline const Actor* TESObjectREFR::AsActor() const
{
    return formType == 0x41 ? static_cast<const Actor*>(this) : nullptr;
}

template <class T> class NiPointer {
public:
    NiPointer() : pointer(nullptr) {}
    T* get() const { return pointer; }

private:
    T* pointer;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
    uint32_t value;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5>> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& result);
};

struct PickRefUpdateEvent {
    ObjectRefHandle pickedRef;
    bool referenceChanged;
    bool pickupRangeChanged;
    bool placementReferenceChanged;
};

enum BSEventNotifyControl { kContinue };
template <class T> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T&, BSTEventSource<T>*) = 0;
};


class WorkshopMenu : public GameMenuBase, public BSTEventSink<PickRefUpdateEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const PickRefUpdateEvent& event, BSTEventSource<PickRefUpdateEvent>* source);

private:
    char workshopState[0x42f - 0xf8];
    bool powerConnectionContext;
};

enum UI_MESSAGE_TYPE { kUpdate = 6 };
class BSUIMessageData {
public:
    static void SendUIStringMessage(const BSFixedString& menuName, UI_MESSAGE_TYPE message, const BSFixedString& data);
};

namespace InterfaceStrings {
const BSFixedString& QWorkshopMenu();
}
namespace PowerUtils {
bool ItemIsPowerConnection(const TESObjectREFR& reference);
}
namespace Workshop {
const Actor* IsTurret(const TESObjectREFR* reference);
}
namespace UserEvents {
enum INPUT_CONTEXT_ID { kWorkshopPower = 0x14 };
}

extern "C" ObjectRefHandle Workshop_hPlacementItem;
extern "C" BSFixedString strUpdateButtons; // src: STRING "Update Buttons"
extern "C" ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;

// src: PC_PDB_2019 0x140bf2f60
BSEventNotifyControl WorkshopMenu::ProcessEvent(const PickRefUpdateEvent& event, BSTEventSource<PickRefUpdateEvent>*)
{
    NiPointer<TESObjectREFR> pickedRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hPlacementItem, pickedRef);
    TESObjectREFR* reference = pickedRef.get();
    if (event.referenceChanged || event.pickupRangeChanged || event.placementReferenceChanged) {
        if (!reference || !reference->AsActor() || !reference->IsDead(false) || Workshop::IsTurret(reference))
            BSUIMessageData::SendUIStringMessage(InterfaceStrings::QWorkshopMenu(), kUpdate, strUpdateButtons);
    }

    const bool powerConnection = reference && (PowerUtils::ItemIsPowerConnection(*reference) || reference->IsSpline());
    if (event.referenceChanged && powerConnectionContext != powerConnection) {
        BSTSingletonSDMBase_pinstanceS_ControlMap->PopInputContext(UserEvents::kWorkshopPower);
        if (powerConnection)
            BSTSingletonSDMBase_pinstanceS_ControlMap->PushInputContext(UserEvents::kWorkshopPower);
        powerConnectionContext = powerConnection;
    }
    if (reference)
        reference->DecRefCount();
    return kContinue;
}
}   // namespace ns_WorkshopMenu_ProcessEvent_PickRefUpdateEvent

// @f4 0x140bf30a0  game/interface/menus/WorkshopMenu.cpp:2816
namespace ns_WorkshopMenu_ProcessEvent_PlacementStatusEvent {

extern unsigned char strPlacementStatusChanged[];

void* InterfaceStrings_QWorkshopMenu();
void BSUIMessageData_SendUIStringMessage(void*, uint32_t, void*);

int WorkshopMenu_ProcessEvent_PlacementStatusEvent()
{
    BSUIMessageData_SendUIStringMessage(InterfaceStrings_QWorkshopMenu(), UIMT_USER_EVENT, strPlacementStatusChanged);
    return Continue;
}
}   // namespace ns_WorkshopMenu_ProcessEvent_PlacementStatusEvent

// @f4 0x140bf3160  game/interface/menus/WorkshopMenu.cpp:2849
namespace ns_WorkshopMenu_OnMenuStackChanged {
extern unsigned char strWorkshopMenu3D[];

void Interface3D_Renderer_Enable(void*, int);
void Interface3D_Renderer_Disable(void*);
void* Interface3D_Renderer_GetByName(void*);
void IMenu_OnMenuStackChanged(void*);
uint8_t IMenu_IsMenuDisplayEnabled(void*);

void WorkshopMenu_OnMenuStackChanged(void* object)
{
    IMenu_OnMenuStackChanged(object);
    void* result = Interface3D_Renderer_GetByName(strWorkshopMenu3D);
    if (result != 0) {
        if (IMenu_IsMenuDisplayEnabled(object) != 0) {
            Interface3D_Renderer_Enable(result, 0);
            return;
        }
        Interface3D_Renderer_Disable(result);
    }
}
}   // namespace ns_WorkshopMenu_OnMenuStackChanged

// @f4 0x140bf5480  game/interface/menus/WorkshopMenu.cpp:2406
namespace ns_WorkshopMenu_PlaceAndAttachItem {
class NiAVObject;
class TESBoundObject;
struct NiNode
{
    virtual void slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void slot03();
    virtual void slot04();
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
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void Notify(void* item, bool flag);
};

struct WorkshopMenuGeometry
{
    char pad00[0x28];
    NiNode* target;       // 0x28
};

struct WorkshopMenu
{
    char pad00[0x380];
    WorkshopMenuGeometry* spDisplayGeometry;       // 0x380

    void WorkshopMenu_SetPositionRotationAndStoredItemCount(void* a, void* b, void* c, uint32_t d, float e);
    void WorkshopMenu_PlaceAndAttachItem(TESBoundObject* a, NiAVObject* b, void* c, uint32_t d, float e);
};

void WorkshopMenu::WorkshopMenu_PlaceAndAttachItem(TESBoundObject* pboundObj, NiAVObject* pobj, void* uirow, uint32_t uicolumn, float afItemRotation)
{
    WorkshopMenu_SetPositionRotationAndStoredItemCount(pboundObj, pobj, uirow, uicolumn, afItemRotation);
    spDisplayGeometry->target->Notify(pobj, true);
}
}   // namespace ns_WorkshopMenu_PlaceAndAttachItem

// @f4 0x140bf5ae0  game/interface/menus/WorkshopMenu.cpp:2559
namespace ns_WorkshopMenu_SetItemIsNew {
struct ValueUnion {
    uint32_t IValue;
    uint32_t aux;
};

struct Value {
    void* value;
    uint32_t kind;
    uint32_t reserved;
    ValueUnion handle;
    uint64_t spare;
    bool NeedsCleanup() const { return ((kind >> 6) & 1) != 0; }
};

struct ScriptHandle {
    uint32_t id;
    uint32_t aux;
};

struct WorkshopMenu {
    char pad[0x20];
    void* MenuObj_pObjectInterface;
    uint32_t MenuObj_Type;
    void* MenuObj_mValue;
    void SetItemIsNew(uint32_t id);
};

void Scaleform_GFx_Value_ObjectInterface_Invoke(void* vm, void* object, void* result, const char* name, Value* args, int64_t count, bool flag);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* value, Value* arg, ValueUnion extra);

void WorkshopMenu::SetItemIsNew(uint32_t aOriginFile) {
    Value args;
    args.value = 0;
    args.kind = 4;
    args.handle.IValue = aOriginFile;
    bool flag = (MenuObj_Type & 0x8f) == 10;
    Scaleform_GFx_Value_ObjectInterface_Invoke(MenuObj_pObjectInterface, MenuObj_mValue, 0, "SetItemIsNew", &args, 1, flag);
    if (args.NeedsCleanup()) Scaleform_GFx_Value_ObjectInterface_ObjectRelease(args.value, &args, args.handle);
}
}   // namespace ns_WorkshopMenu_SetItemIsNew

// @f4 0x140bf5e60  game/interface/menus/WorkshopMenu.cpp:2092
namespace ns_WorkshopMenu_GetWorkshopPickRef {
template <int A, int B> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    operator const uint32_t*() const { return &uiHandle; }
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle
{
public:
    H handle;
    operator const uint32_t*() const { return handle; }
};

class TESObjectREFR;

class ViewCasterBase
{
public:
    BSPointerHandle<TESObjectREFR> QActivatePickRef() const;
};


class TESObjectREFR
{
public:
    char pad0[0x20];
    BSHandleRefObject handleRefObject;
};

struct SmartPtr
{
    TESObjectREFR* p;
    SmartPtr() : p(0) {}
};

bool ResolveHandle(const uint32_t* apHandle, SmartPtr& arPtr);

extern ViewCasterBase* BSTSingletonSDMBase_pinstanceS_ViewCaster;

class WorkshopMenu
{
public:
    static TESObjectREFR* GetWorkshopPickRef(void* apUnused);
};

// src: PC_PDB_2019 0x140bf5e60
TESObjectREFR* WorkshopMenu::GetWorkshopPickRef(void*)
{
    const uint32_t* handle = BSTSingletonSDMBase_pinstanceS_ViewCaster->QActivatePickRef();
    SmartPtr spPickRef;
    ResolveHandle(handle, spPickRef);
    if (spPickRef.p)
        spPickRef.p->handleRefObject.DecRefCount();
    return spPickRef.p;
}
}   // namespace ns_WorkshopMenu_GetWorkshopPickRef

// @f4 0x140bf5ec0  game/interface/menus/WorkshopMenu.cpp:2898
namespace ns_WorkshopMenu_CanBuildCurrentItem {
class WorkshopMenu;
extern "C" bool Workshop_GetAvailableCount(uint32_t* puiOut, uint32_t uiId, uint32_t uiValue);

bool WorkshopMenu_CanBuildCurrentItem(WorkshopMenu* pUnused, uint16_t uiId, uint32_t uicolumn)
{
    uint32_t uiOut;
    bool bFound = Workshop_GetAvailableCount(&uiOut, uiId, uicolumn);
    uint32_t uiValue2 = uiOut;
    if (!bFound) uiValue2 = 0;
    return uiValue2 != 0;
}
}   // namespace ns_WorkshopMenu_CanBuildCurrentItem

// @f4 0x140bf66b0  game/interface/menus/WorkshopMenu.cpp:536
namespace ns_WorkshopMenu_FXWorkshopMenu_ctor {
// WorkshopMenu::FXWorkshopMenu constructor (src: RTTI vtable and the clip name strings): builds the
// shader-effect menu base, installs the vtables, looks up every effect clip of the workshop menu,
// sets two default effect values on them and registers them in the effect list.

struct ShaderTarget;

// The menu's movie view that owns the effect clips.
struct ShaderMovieView {
    void* movie;
    char viewState[0x40];
};

void BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_23(ShaderMovieView* view, ShaderTarget** target, const char* path);
void BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_20(ShaderMovieView* view, ShaderTarget** target, const char* path);
void BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_38(ShaderMovieView* view, ShaderTarget** target, const char* path);
void BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_50(ShaderMovieView* view, ShaderTarget** target, const char* path);
void BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_21(ShaderMovieView* view, ShaderTarget** target, const char* path);
void BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_22(ShaderMovieView* view, ShaderTarget** target, const char* path);
void BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_36(ShaderMovieView* view, ShaderTarget** target, const char* path);
void BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_35(ShaderMovieView* view, ShaderTarget** target, const char* path);
void BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_24(ShaderMovieView* view, ShaderTarget** target, const char* path);
void BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_16(ShaderMovieView* view, ShaderTarget** target, const char* path);
void BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_17(ShaderMovieView* view, ShaderTarget** target, const char* path);
void BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_33(ShaderMovieView* view, ShaderTarget** target, const char* path);
void BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_53(ShaderMovieView* view, ShaderTarget** target, const char* path);
void BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_34(ShaderMovieView* view, ShaderTarget** target, const char* path);
void BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_15(ShaderMovieView* view, ShaderTarget** target, const char* path);
void BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_19(ShaderMovieView* view, ShaderTarget** target, const char* path);
void BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_14(ShaderMovieView* view, ShaderTarget** target, const char* path);
void BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_18(ShaderMovieView* view, ShaderTarget** target, const char* path);
void BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes(ShaderTarget* target, int32_t mode, float value);
void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(ShaderTarget* target, int32_t mode, float value);

typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> TargetAllocator;

struct ShaderTargetArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Push(ShaderTarget* target) {
        TargetAllocator allocator(&heap);
        const uint32_t index = base.AddUninitialized(allocator, heap.capacity, sizeof(ShaderTarget*));
        new (static_cast<ShaderTarget**>(heap.data) + index) ShaderTarget*(target);
    }
};

extern const void* WorkshopMenu_FXWorkshopMenu_vftable_BSGFxDisplayObject[];
extern const void* WorkshopMenu_FXWorkshopMenu_vftable_BSTEventSink[];

struct FXWorkshopMenu {
    const void** vtable;
    ShaderMovieView view;
    const void** eventVtable;
    char eventState[0x38];
    ShaderTargetArray effects;
    uint32_t effectsReserved;

    ShaderTarget* happyBarBackground1;  // 0xb0
    ShaderTarget* happyBarBackground2;  // 0xb8
    ShaderTarget* happyBarBackground3;  // 0xc0
    ShaderTarget* happyBarBackground4;  // 0xc8
    ShaderTarget* happyBarBackground5;  // 0xd0
    ShaderTarget* happyBarBackground6;  // 0xd8
    ShaderTarget* happyBarBackground7;  // 0xe0
    ShaderTarget* happyBarBackground8;  // 0xe8
    ShaderTarget* buttonBackground;  // 0xf0
    ShaderTarget* iconBackgroundClip;  // 0xf8
    ShaderTarget* requirementsListBackground;  // 0x100
    ShaderTarget* happinessPeopleBase;  // 0x108
    ShaderTarget* happinessFoodBase;  // 0x110
    ShaderTarget* happinessWaterBase;  // 0x118
    ShaderTarget* happinessPowerBase;  // 0x120
    ShaderTarget* happinessSafetyBase;  // 0x128
    ShaderTarget* happinessBedsBase;  // 0x130
    ShaderTarget* happyValueText;  // 0x138
    ShaderTarget* happyLabelText;  // 0x140
    ShaderTarget* happyIcon;  // 0x148
    ShaderTarget* happyArrow;  // 0x150
    ShaderTarget* happinessSizeBase;  // 0x158
    ShaderTarget* happinessBarBrackets;  // 0x160
    ShaderTarget* requirementsBase;  // 0x168
    ShaderTarget* itemNameBase;  // 0x170
    ShaderTarget* selectionBracket;  // 0x178
    ShaderTarget* builtItemCountText;  // 0x180
    ShaderTarget* newRecipeIcon;  // 0x188
    ShaderTarget* iconCardBaseIconBackgroundClip;  // 0x190
    ShaderTarget* producesIcons;  // 0x198
    ShaderTarget* requiresIcon1;  // 0x1a0
    ShaderTarget* requiresIcon2;  // 0x1a8
    ShaderTarget* assignmentIcon;  // 0x1b0
    ShaderTarget* rowBrackets;  // 0x1b8
    ShaderTarget* displayPathBase;  // 0x1c0
    ShaderTarget* perkPanel0;  // 0x1c8
    ShaderTarget* perkPanel1;  // 0x1d0
    ShaderTarget* descriptionBase;  // 0x1d8
    ShaderTarget* iconBackground;  // 0x1e0
};

void BSGFxShaderFXTarget_ctor_Scaleform_Value(FXWorkshopMenu* menu);

FXWorkshopMenu* WorkshopMenu_FXWorkshopMenu_ctor(FXWorkshopMenu* menu) {
    BSGFxShaderFXTarget_ctor_Scaleform_Value(menu);
    menu->vtable = WorkshopMenu_FXWorkshopMenu_vftable_BSGFxDisplayObject;
    menu->eventVtable = WorkshopMenu_FXWorkshopMenu_vftable_BSTEventSink;
    ShaderMovieView* view = &menu->view;
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_23(view, &menu->happyBarBackground1, "HappyBarBackground1_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_23(view, &menu->happyBarBackground2, "HappyBarBackground2_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_23(view, &menu->happyBarBackground3, "HappyBarBackground3_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_23(view, &menu->happyBarBackground4, "HappyBarBackground4_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_23(view, &menu->happyBarBackground5, "HappyBarBackground5_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_23(view, &menu->happyBarBackground6, "HappyBarBackground6_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_23(view, &menu->happyBarBackground7, "HappyBarBackground7_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_23(view, &menu->happyBarBackground8, "HappyBarBackground8_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_20(view, &menu->buttonBackground, "ButtonBackground_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_38(view, &menu->iconBackgroundClip, "IconCardBase_mc.IconBackgroundClip_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_50(view, &menu->requirementsListBackground, "RequirementsBase_mc.RequirementsListBackground_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_23(view, &menu->happinessPeopleBase, "HappinessPeopleBase_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_21(view, &menu->happinessFoodBase, "HappinessFoodBase_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_22(view, &menu->happinessWaterBase, "HappinessWaterBase_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_22(view, &menu->happinessPowerBase, "HappinessPowerBase_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_23(view, &menu->happinessSafetyBase, "HappinessSafetyBase_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_21(view, &menu->happinessBedsBase, "HappinessBedsBase_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_36(view, &menu->happyValueText, "HappinessHappyBase_mc.HappyValue_tf");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_36(view, &menu->happyLabelText, "HappinessHappyBase_mc.HappyLabel_tf");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_35(view, &menu->happyIcon, "HappinessHappyBase_mc.HappyIcon_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_36(view, &menu->happyArrow, "HappinessHappyBase_mc.HappyArrow_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_21(view, &menu->happinessSizeBase, "HappinessSizeBase_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_24(view, &menu->happinessBarBrackets, "HappinessBarBrackets_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_20(view, &menu->requirementsBase, "RequirementsBase_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_16(view, &menu->itemNameBase, "ItemNameBase_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_20(view, &menu->selectionBracket, "SelectionBracket_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_22(view, &menu->builtItemCountText, "BuiltItemCountText_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_17(view, &menu->newRecipeIcon, "NewRecipeIcon_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_38(view, &menu->iconCardBaseIconBackgroundClip, "IconCardBase_mc.IconBackgroundClip_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_33(view, &menu->producesIcons, "IconCardBase_mc.ProducesIcons_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_53(view, &menu->requiresIcon1, "IconCardBase_mc.RequirementIcons_mc.RequiresIcon1_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_53(view, &menu->requiresIcon2, "IconCardBase_mc.RequirementIcons_mc.RequiresIcon2_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_34(view, &menu->assignmentIcon, "IconCardBase_mc.AssignmentIcon_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_15(view, &menu->rowBrackets, "RowBrackets_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_19(view, &menu->displayPathBase, "DisplayPathBase_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_14(view, &menu->perkPanel0, "PerkPanel0_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_14(view, &menu->perkPanel1, "PerkPanel1_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_19(view, &menu->descriptionBase, "DescriptionBase_mc");
    BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_18(view, &menu->iconBackground, "IconBackground_mc");
    BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes(menu->happyBarBackground1, 1, 1.0f);
    BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes(menu->happyBarBackground2, 1, 1.0f);
    BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes(menu->happyBarBackground3, 1, 1.0f);
    BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes(menu->happyBarBackground4, 1, 1.0f);
    BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes(menu->happyBarBackground5, 1, 1.0f);
    BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes(menu->happyBarBackground6, 1, 1.0f);
    BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes(menu->happyBarBackground7, 1, 1.0f);
    BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes(menu->happyBarBackground8, 1, 1.0f);
    BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes(menu->buttonBackground, 1, 1.0f);
    BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes(menu->iconBackgroundClip, 1, 1.0f);
    BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes(menu->requirementsListBackground, 1, 1.0f);
    BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes(menu->perkPanel0, 1, 1.0f);
    BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes(menu->perkPanel1, 1, 1.0f);
    BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes(menu->descriptionBase, 1, 1.0f);
    BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes(menu->iconBackground, 1, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(menu->requirementsBase, 2, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(menu->itemNameBase, 2, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(menu->selectionBracket, 2, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(menu->builtItemCountText, 2, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(menu->newRecipeIcon, 2, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(menu->requiresIcon1, 2, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(menu->requiresIcon2, 2, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(menu->assignmentIcon, 2, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(menu->iconCardBaseIconBackgroundClip, 2, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(menu->producesIcons, 2, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(menu->rowBrackets, 2, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(menu->displayPathBase, 2, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(menu->perkPanel0, 2, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(menu->perkPanel1, 2, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(menu->descriptionBase, 2, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(menu->happinessPeopleBase, 2, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(menu->happinessFoodBase, 2, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(menu->happinessWaterBase, 2, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(menu->happinessPowerBase, 2, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(menu->happinessSafetyBase, 2, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(menu->happinessBedsBase, 2, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(menu->happinessBarBrackets, 2, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(menu->happinessSizeBase, 2, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(menu->happyValueText, 2, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(menu->happyLabelText, 2, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(menu->happyIcon, 2, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(menu->happyArrow, 2, 1.0f);
    menu->effects.Push(menu->happyBarBackground1);
    menu->effects.Push(menu->happyBarBackground2);
    menu->effects.Push(menu->happyBarBackground3);
    menu->effects.Push(menu->happyBarBackground4);
    menu->effects.Push(menu->happyBarBackground5);
    menu->effects.Push(menu->happyBarBackground6);
    menu->effects.Push(menu->happyBarBackground7);
    menu->effects.Push(menu->happyBarBackground8);
    menu->effects.Push(menu->buttonBackground);
    menu->effects.Push(menu->iconBackgroundClip);
    menu->effects.Push(menu->requirementsListBackground);
    menu->effects.Push(menu->happinessPeopleBase);
    menu->effects.Push(menu->happinessFoodBase);
    menu->effects.Push(menu->happinessWaterBase);
    menu->effects.Push(menu->happinessPowerBase);
    menu->effects.Push(menu->happinessSafetyBase);
    menu->effects.Push(menu->happinessBedsBase);
    menu->effects.Push(menu->happinessBarBrackets);
    menu->effects.Push(menu->happinessSizeBase);
    menu->effects.Push(menu->happyValueText);
    menu->effects.Push(menu->happyLabelText);
    menu->effects.Push(menu->happyIcon);
    menu->effects.Push(menu->happyArrow);
    menu->effects.Push(menu->requirementsBase);
    menu->effects.Push(menu->itemNameBase);
    menu->effects.Push(menu->selectionBracket);
    menu->effects.Push(menu->builtItemCountText);
    menu->effects.Push(menu->newRecipeIcon);
    menu->effects.Push(menu->requiresIcon1);
    menu->effects.Push(menu->requiresIcon2);
    menu->effects.Push(menu->assignmentIcon);
    menu->effects.Push(menu->iconCardBaseIconBackgroundClip);
    menu->effects.Push(menu->producesIcons);
    menu->effects.Push(menu->rowBrackets);
    menu->effects.Push(menu->displayPathBase);
    menu->effects.Push(menu->perkPanel0);
    menu->effects.Push(menu->perkPanel1);
    menu->effects.Push(menu->descriptionBase);
    return menu;
}
}   // namespace ns_WorkshopMenu_FXWorkshopMenu_ctor

// @f4 0x140bf79b0  game/interface/menus/WorkshopMenu.cpp:2786
extern void BaseLoadedInventoryModel_ctor_TESForm(void *object, void *first, void *second, void *third,
                          float scale);
// src: reasoned — initializes a base object and its trailing identifier and
// word fields.
void *InitializeTrailingWordRecord(void *object, void *first, void *second,
                                   void *third, float scale,
                                   uint32_t identifier, uint16_t low,
                                   uint16_t middle, uint16_t high) {
  BaseLoadedInventoryModel_ctor_TESForm(object, first, second, third, scale);
  uint8_t *data = static_cast<uint8_t *>(object);
  *reinterpret_cast<uint32_t *>(data + 0x40) = 0;
  *reinterpret_cast<uint32_t *>(data + 0x44) = identifier;
  *reinterpret_cast<uint16_t *>(data + 0x48) = low;
  *reinterpret_cast<uint16_t *>(data + 0x4A) = middle;
  *reinterpret_cast<uint16_t *>(data + 0x4C) = high;
  return object;
}

// @f4 0x140bf7a10  game/interface/menus/WorkshopMenu.cpp:151
namespace ns_Workshop_GetWorkshopMenuNodeOriginFileIndex {
// src: PC_PDB_2019 (TESFile: the file name at 0x70)
class TESFile
{
public:
    char cData00[0x70];
    char cFilename[0x104];   // 0x70
};

// src: PC_PDB_2019 (TESDataHandler)
class TESDataHandler
{
public:
    TESFile* GetCompiledFileForFormID(unsigned int auiFormID);
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // the data handler singleton




namespace Workshop
{
    class WorkshopMenuNode;

    // src: PC_PDB_2019 (BSTArray<Workshop::WorkshopMenuNode*, BSTArrayHeapAllocator>: data, capacity, size)
    class WorkshopMenuNodeArray
    {
    public:
        class const_iterator
        {
        public:
            explicit const_iterator(WorkshopMenuNode* const* apItem) : pItem(apItem) {}
            bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
            const_iterator& operator++()
            {
                ++pItem;
                return *this;
            }
            WorkshopMenuNode* operator*() const { return *pItem; }

            WorkshopMenuNode* const* pItem;
        };

        bool empty() const { return size == 0; }
        const_iterator begin() const { return const_iterator(size == 0 ? 0 : data); }
        const_iterator end() const { return const_iterator(size == 0 ? 0 : data + size); }

        WorkshopMenuNode** data;   // 0x00
        unsigned int capacity;     // 0x08
        unsigned int pad0C;
        unsigned int size;         // 0x10
    };

    // src: PC_PDB_2019 (Workshop::WorkshopMenuNode, 0x50 bytes)
    class WorkshopMenuNode
    {
    public:
        BGSKeyword* pFilterKeyword;                       // 0x00
        WorkshopMenuNode* pParent;                        // 0x08
        WorkshopMenuNodeArray ChildA;                     // 0x10
        BGSConstructibleObject* pRecipe;                  // 0x28
        BGSConstructibleObject* pSourceFormListRecipe;    // 0x30
        TESForm* pForm;                                   // 0x38
        unsigned int uiUniqueID;                          // 0x40
        unsigned short uiRow;                             // 0x44
        unsigned short uiColumn;                          // 0x46
        bool bSelected;                                   // 0x48
    };

    unsigned int GetWorkshopMenuNodeOriginFileIndex(const WorkshopMenuNode& arNode);
}

enum
{
    ORIGIN_BASE_GAME = 0,
    ORIGIN_CREATION_CLUB = 8,
    ORIGIN_MIXED = 0xfffffffe,
    DLC_MASTER_COUNT = 7,
};

// The lambda the function below keeps as getIsFormNew (it captures nothing): the file a form comes from.
struct GetIsFormNew
{
    unsigned int WorkshopMenu_lambda_60567912_operator_call(const TESForm* apForm) const
    {
        unsigned int uiIndex = ORIGIN_BASE_GAME;
        if (apForm && (apForm->iFormID & 0xff000000) > 0)
        {
            const char* pFilename = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetCompiledFileForFormID(apForm->iFormID)->cFilename;
            if (BSGameDataSystemUtility::IsCCFile(pFilename))
            {
                uiIndex = ORIGIN_CREATION_CLUB;
            }
            else
            {
                uiIndex = static_cast<unsigned int>(-1);
                for (unsigned int i = 0; uiIndex == static_cast<unsigned int>(-1) && i < DLC_MASTER_COUNT; ++i)
                {
                    if (!_stricmp(pFilename, BSGameDataSystemUtility::GetDLCMasterFile(i)))
                        uiIndex = i + 1;
                }
            }
        }
        return uiIndex;
    }
};

// The file a workshop menu node's content comes from: 0 for the base game, 1-7 for a DLC master, 8 for a Creation Club
// file (-1 for any other plugin); -2 when its children come from different ones.
// src: PC_PDB_2019 0x140bf7a10
unsigned int Workshop::GetWorkshopMenuNodeOriginFileIndex(const WorkshopMenuNode& arNode)
{
    const GetIsFormNew getIsFormNew = {};

    unsigned int uiIndex;
    if (arNode.ChildA.empty() && arNode.pRecipe)
    {
        uiIndex = getIsFormNew.WorkshopMenu_lambda_60567912_operator_call(arNode.pRecipe);
        if (!uiIndex)
            uiIndex = getIsFormNew.WorkshopMenu_lambda_60567912_operator_call(arNode.pForm);
    }
    else
    {
        uiIndex = getIsFormNew.WorkshopMenu_lambda_60567912_operator_call(arNode.pFilterKeyword);
    }
    if (!uiIndex)
    {
        for (WorkshopMenuNodeArray::const_iterator it = arNode.ChildA.begin(), itEnd = arNode.ChildA.end(); it != itEnd; ++it)
        {
            const unsigned int uiChildIndex = GetWorkshopMenuNodeOriginFileIndex(**it);
            if (uiChildIndex)
            {
                if (!uiIndex)
                    uiIndex = uiChildIndex;
                else if (uiIndex != uiChildIndex)
                    return ORIGIN_MIXED;
            }
        }
    }
    return uiIndex;
}
}   // namespace ns_Workshop_GetWorkshopMenuNodeOriginFileIndex

// @f4 0x140bf7bb0  game/interface/menus/WorkshopMenu.cpp:152
namespace ns_WorkshopMenu_lambda_60567912_operator_call {
struct Form {
    uint8_t pad0[0x14];
    uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
uint8_t* TESDataHandler_GetCompiledFileForFormID(void*, uint32_t);
uint8_t BSGameDataSystemUtility_IsCCFile(const char*);
const char* BSGameDataSystemUtility_GetDLCMasterFile(uint32_t);
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char*, const char*);

static inline uint8_t Cond_1(const char* name)
{
    return BSGameDataSystemUtility_IsCCFile(name) != 0;
}

uint32_t WorkshopMenu_lambda_60567912_operator_call(void* apArg1, Form* apForm)
{
    uint32_t result = 0;
    if (apForm && ((&apForm->flags)[0] & 0xff000000) > 0u)
    {
        auto t1 = (&apForm->flags)[0];
        uint8_t* __restrict base = TESDataHandler_GetCompiledFileForFormID(BSTSingletonSDMBase_pinstanceS_TESDataHandler, t1);
        const char* name = (const char*)(0x70 + base);
        if (Cond_1(name))
        {
            result = 8;
        }
        else
        {
            int i = 0;
            uint32_t found = -1;
            do
            {
                if ((uint32_t)i >= 7)
                    break;
                const char* s = BSGameDataSystemUtility_GetDLCMasterFile((uint32_t)i);
                if (_stricmp(name, s) == 0)
                    found = i + 1;
                i++;
            } while (found == -1);
            result = found;
        }
    }
    return result;
}
}   // namespace ns_WorkshopMenu_lambda_60567912_operator_call

// @f4 0x140bf7c70  game/interface/menus/WorkshopMenu.cpp:330
namespace ns_nsWorkshopMenu_ItemCanBeRepaired {
class Inner050
{
public:
    virtual void unknown000();
    virtual bool GetFormComponentType(uint64_t value, bool flag);
};

class TESObjectREFR
{
public:
    uint8_t unknown000[0x1a];
    uint8_t cFormType;
    uint8_t unknown01b[0x35];
    Inner050 unknown050;
};

extern "C" uint64_t WorkshopNoRepairKeyword_DO_pForm;

uint64_t Workshop_IsTurret(TESObjectREFR* object);

bool nsWorkshopMenu_ItemCanBeRepaired(TESObjectREFR* apItem)
{
    if (apItem)
    {
        TESObjectREFR* checked = (apItem->cFormType == 0x41) ? apItem : nullptr;
        if (checked && !Workshop_IsTurret(apItem))
            return false;
        uint64_t value = WorkshopNoRepairKeyword_DO_pForm;
        if (!value || !apItem->unknown050.GetFormComponentType(value, false))
            return true;
    }
    return false;
}
}   // namespace ns_nsWorkshopMenu_ItemCanBeRepaired

// @f4 0x140bf7cd0  game/interface/menus/WorkshopMenu.cpp:340
namespace ns_nsWorkshopMenu_Fade3D {
class NiAVObject;
class Object;

struct AlphaProperty {
    void* vtable;
    uint32_t refCount;
    uint32_t unk0c;
    uint8_t unk10[0x18];
    uint16_t flags;
    uint8_t unk2a;
    uint8_t unk2b;
    uint32_t unk2c;
};

struct AlphaVtable {
    void* unk00;
    void (*Release)(AlphaProperty* object);
};

struct PropertyHolder {
    AlphaProperty** property;
    float alpha;
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t NiAlphaProperty_vftable;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* allocator, uint32_t size, uint32_t flags, uint32_t extra);
void NiObjectNET_ctor(void* object);
int BSVisit_TraverseScenegraphGeometries_lambda_aedd03bc(Object*, void*);

void nsWorkshopMenu_Fade3D(NiAVObject* apObj, float aAlpha)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    AlphaProperty* created = (AlphaProperty*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, 0);
    if (created) {
        NiObjectNET_ctor(created);
        created->vtable = &NiAlphaProperty_vftable;
        (&created->flags)[0] = 0xec;
        created->unk2a = 0;
    } else {
        created = 0;
    }

    AlphaProperty* spprop = created;

    if (created)
        _InterlockedIncrement(reinterpret_cast<long*>(&created->refCount));

    spprop->flags |= 1;

    PropertyHolder holder;
    holder.alpha = aAlpha;
    holder.property = &spprop;

    BSVisit_TraverseScenegraphGeometries_lambda_aedd03bc(reinterpret_cast<Object*>(apObj), &holder);

    AlphaProperty* released = spprop;
    if (released && _InterlockedDecrement(reinterpret_cast<long*>(&released->refCount)) == 0)
        ((AlphaVtable*)released->vtable)->Release(released);
}
}   // namespace ns_nsWorkshopMenu_Fade3D

// @f4 0x140bf7dd0  game/interface/menus/WorkshopMenu.cpp:344
namespace ns_WorkshopMenu_lambda_aedd03bc_operator_call {
extern "C" void BSShaderProperty_SetMaterial(void* self, void* ptr, bool flag);

extern "C" uint32_t WorkshopMenu_lambda_aedd03bc_operator_call(void* self, void* apGeom)
{
    void* vtable = *reinterpret_cast<void**>(apGeom);
    void* inner = *reinterpret_cast<void**>(self);
    void* target = *reinterpret_cast<void**>(inner);
    void* obj = apGeom;
    reinterpret_cast<void(*)(void*, void*)>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x150))(obj, target);
    void* node = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(apGeom) + 0x138);
    if (node != nullptr) {
        void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node) + 0x58);
        BSShaderProperty_SetMaterial(node, p, true);
        void* nvtable = *reinterpret_cast<void**>(node);
        float f = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 8);
        reinterpret_cast<void(*)(void*, float)>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(nvtable) + 0x190))(node, f);
    }
    return BSVisit::Continue;
}
}   // namespace ns_WorkshopMenu_lambda_aedd03bc_operator_call

// @f4 0x140bf82f0  game/interface/menus/WorkshopMenu.cpp:1052
namespace ns_Workshop_NewItemQueued {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void** out);
extern "C" bool Workshop_QNewItemMode();
extern "C" char Workshop_hPlacementItem;

extern "C" bool Workshop_NewItemQueued()
{
    void* spref = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&Workshop_hPlacementItem, &spref);
    bool flag = Workshop_QNewItemMode();
    void* ptr = spref;
    bool bl;
    if (flag && ptr != nullptr) {
        bl = *(reinterpret_cast<uint8_t*>(ptr) + 0x10a) == 1;
    } else {
        bl = false;
    }
    if (ptr != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return bl;
}
}   // namespace ns_Workshop_NewItemQueued

// @f4 0x140bf8390  game/interface/menus/WorkshopMenu.cpp:1479
namespace ns_WorkshopMenu_lambda_7802e7d6_operator_call {
typedef unsigned char (*Callback)(__int64);
typedef unsigned char (*Callback2)(__int64, __int64);

extern volatile __int64 BSTSingletonSDMBase_pinstanceS_FavoritesManager;
__int64 TESFullName_GetFullName_TESForm(__int64);
int TESObjectREFR_GetInventoryObjectCount(__int64, __int64);
int TESObjectREFR_GetComponentItemCount(__int64, __int64, unsigned char);
void* FavoritesManager_ToggleComponentFavorite(__int64, __int64);
unsigned char FavoritesManager_IsComponentFavorite(__int64, __int64);

static inline void Help_1(__int64& index, __int64 ptr)
{
    do {
        ++index;
    } while (*(unsigned char*)(ptr + index) != 0);
}

static __forceinline void Help_2(__int64& ptr, __int64 obj2, __int64& index)
{
    ptr = TESFullName_GetFullName_TESForm(obj2);
    index = -1;
    Help_1(index, ptr);
}

int WorkshopMenu_lambda_7802e7d6_operator_call(__int64 obj, __int64 apForm, int auiCount)
{
    __int64 index;
    __int64 ptr;
    __int64 ptr2;
    __int64 value2;
    unsigned int value3;

    if (((Callback)*(__int64*)((char*)*(__int64*)apForm + 0x170))(apForm) != 0) {
        Help_2(ptr, apForm, index);
        if (index != 0) {
            ptr2 = *(__int64*)obj;
            value2 = 0;
            if (*(__int64*)ptr2 != value2) {
                if (((Callback2)*(__int64*)((char*)*(__int64*)apForm + 0x170))(apForm, index) != 0) {
                    auto t2 = *(__int64*)obj;
                    auto t1 = *(__int64*)(t2);
                    value2 = (unsigned int)TESObjectREFR_GetInventoryObjectCount(t1, apForm);
                }
                if (((fields::TESForm *)apForm)->cFormType == 8) {
                    value2 = (unsigned int)value2 + TESObjectREFR_GetComponentItemCount(*(__int64*)*(__int64*)obj, apForm, 1);
                }
            }
            value3 = *(unsigned int*)*(__int64*)(obj + 8);
            if (((unsigned char)value3 & 2) != 0) {
                if (FavoritesManager_IsComponentFavorite(BSTSingletonSDMBase_pinstanceS_FavoritesManager, apForm) != 0) goto done;
                if ((unsigned int)value2 < (unsigned int)auiCount) {
                    FavoritesManager_ToggleComponentFavorite(BSTSingletonSDMBase_pinstanceS_FavoritesManager, apForm);
                }
            } else {
                if (((unsigned char)value3 & 1) == 0) goto done;
                if (FavoritesManager_IsComponentFavorite(BSTSingletonSDMBase_pinstanceS_FavoritesManager, apForm) == 0) goto done;
                FavoritesManager_ToggleComponentFavorite(BSTSingletonSDMBase_pinstanceS_FavoritesManager, apForm);
            }
        }
    }
done:
    return BSContainer::Continue;
}
}   // namespace ns_WorkshopMenu_lambda_7802e7d6_operator_call

// @f4 0x140bf84d0  game/interface/menus/WorkshopMenu.cpp:1674
namespace ns_nsWorkshopMenu_CollectPerksFromRecipe {
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void* pArrayBase, void* pFunctor, uint32_t uiCapacity, uint32_t uiElementSize);

struct Functor {
    void* vftable;
    void* allocator;
};

struct TESConditionItem {
    TESConditionItem* pNext;
    uint64_t Data_pGlobal;
    uint64_t m_o10;
    uint16_t Data_FunctionData_iFunction;
    uint16_t m_o1a;
    uint32_t m_o1c;
    void* m_o20;
};

struct BGSConstructibleObject {
    uint8_t m_o0[0x58];
    TESConditionItem* Conditions;
};

struct Array {
    uint64_t m_o0;
    void** m_o8;
    uint32_t m_o10;
    uint32_t m_o14;
    uint32_t m_o18;
};

void nsWorkshopMenu_CollectPerksFromRecipe(const BGSConstructibleObject& arRecipe, Array* arOutA) {
    TESConditionItem* node = arRecipe.Conditions;
    while (node) {
        if (static_cast<uint32_t>(node->Data_FunctionData_iFunction) + 0x1000u == 0x11C0u) {
            void* val = node->m_o20;
            if (val) {
                Functor functor;
                functor.vftable = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                functor.allocator = arOutA;
                uint32_t idx = BSTArrayBase_AddUninitialized(&arOutA->m_o18, &functor, arOutA->m_o10, 8);
                functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
                if (idx != 0xFFFFFFFFu) {
                    void** slot = arOutA->m_o8 + idx;
                    if (slot) {
                        *slot = val;
                    }
                }
            }
        }
        node = node->pNext;
    }
}
}   // namespace ns_nsWorkshopMenu_CollectPerksFromRecipe

// @f4 0x140bf85b0  game/interface/menus/WorkshopMenu.cpp:1755
namespace ns_WorkshopMenu_lambda_9946887a_operator_call {

// Reference counted object whose upper count bits hold the handle data.
class BSHandleRefObject : public NiRefObject {
public:
    uint32_t GetHandleEntryIndex() const throw() { return m_uiRefCount >> 11; }
    void IncRefCount() throw() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};


template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() throw() : m_handle(0) {}
    bool operator==(const BSUntypedPointerHandle& other) const throw() { return m_handle == other.m_handle; }

    uint32_t m_handle;
};

template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public HANDLE {
public:
    BSPointerHandle() throw() {}
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool IsSpline() const throw();
    const char* GetDisplayFullName() throw();
    BSPointerHandle<TESObjectREFR> GetHandle() throw();
};

template <class T>
class NiPointer {
public:
    NiPointer(T* object = nullptr) throw() : m_pObject(object)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() throw()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* object) throw()
    {
        if (m_pObject != object) {
            if (object) {
                object->IncRefCount();
            }
            T* old = m_pObject;
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    operator T*() const throw() { return m_pObject; }
    T* operator->() const throw() { return m_pObject; }
    T& operator*() const throw() { return *m_pObject; }

    T* m_pObject;
};

// One slot of the handle table: the handle bits (index, age, in use) and the object.
struct BSHandleEntry {
    uint32_t m_uiHandle;
    BSHandleRefObject* m_pPointer;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager {
public:
    static BSHandleEntry* GetEntries() throw() { return BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries; }
};

template <class T, class MANAGER>
class BSPointerHandleManagerInterface {
public:
    enum {
        INDEX_MASK = 0x1FFFFF,
        AGE_MASK = 0x3E00000,
        IN_USE_BIT = 0x4000000
    };

    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject) throw()
    {
        const uint32_t handle = ahHandle.m_handle;
        if (handle) {
            const uint32_t index = handle & INDEX_MASK;
            const uint32_t age = handle & AGE_MASK;
            BSHandleEntry& entry = MANAGER::GetEntries()[index];
            aspObject = static_cast<T*>(entry.m_pPointer);
            const uint32_t bits = entry.m_uiHandle;
            if (!(bits & IN_USE_BIT) || (bits & AGE_MASK) != age || aspObject->GetHandleEntryIndex() != index) {
                ahHandle.m_handle = 0;
                aspObject = nullptr;
            }
        } else {
            aspObject = nullptr;
        }
        return aspObject != nullptr;
    }
};

namespace SplineUtils {
void GetEndPointsForSpline(const TESObjectREFR& arSpline, BSPointerHandle<TESObjectREFR>& ahEndPoint1,
                           uint32_t& auiLinkType1, BSPointerHandle<TESObjectREFR>& ahEndPoint2,
                           uint32_t& auiLinkType2) throw();
}

namespace Scaleform {
namespace GFx {
class Movie;

class Value {
public:
    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* pdata) throw();
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj) throw();
        bool PushBack(void* pdata, const Value& value) throw();
    };

    enum ValueType {
        VT_Undefined = 0x00,
        VT_DisplayObject = 0x0A,
        VTC_TypeMask = 0x8F,
        VTC_ManagedBit = 0x40
    };

    Value() throw() : pObjectInterface(nullptr), Type(VT_Undefined) {}
    ~Value() throw()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const throw() { return ((Type >> 6) & 1) != 0; }
    bool IsDisplayObject() const throw() { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() throw()
    {
        pObjectInterface->ObjectRelease(this, pData);
        pObjectInterface = nullptr;
    }
    bool SetMember(const char* name, const Value& value) throw()
    {
        return pObjectInterface->SetMember(pData, name, value, IsDisplayObject());
    }
    bool PushBack(const Value& value) throw() { return pObjectInterface->PushBack(pData, value); }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    void* pData;
    void* DataAux;
};
} // namespace GFx
} // namespace Scaleform

extern "C" void Scaleform_GFx_Movie_CreateObject(Scaleform::GFx::Movie* movie, Scaleform::GFx::Value* value, const char* className,
                              const Scaleform::GFx::Value* args, uint32_t argCount) throw();

namespace UIUtils {
void CreateManagedString(Scaleform::GFx::Movie& arMovie, Scaleform::GFx::Value* apValue, const char* apString) throw();
}

int BSsprintf(char* apBuffer, size_t auiSize, const char* apFormat, ...) throw();

extern const char* sIn_uValue_str;

namespace Workshop {
bool IsPowered(TESObjectREFR& arRef) throw();
}
namespace PowerUtils {
bool ItemInterruptsPower(TESObjectREFR& arRef) throw();
}

// The workshop menu, as far as the lambda reads it.
class WorkshopMenu {
public:
    virtual ~WorkshopMenu();

    uint64_t refCount;
    void* inputEventUser;
    bool inputEventHandlingEnabled;
    Scaleform::GFx::Value menuObj;
    Scaleform::GFx::Movie* uiMovie;
};

// Lambda that adds the item at the other end of each connector spline linked to the reference.
struct WorkshopMenuConnectedPowerVisitor {
    NiPointer<TESObjectREFR>& rpReference;
    WorkshopMenu* pMenu;
    Scaleform::GFx::Value& rList;

    int operator()(BSPointerHandle<TESObjectREFR>& ahChild, uint32_t aLinkType) const;
};

// src: reasoned name; 0x140bf85b0, the powered-state sibling of the PC_PDB_2019 0x140bf88f0 lambda in WorkshopMenu.cpp
int WorkshopMenuConnectedPowerVisitor::operator()(BSPointerHandle<TESObjectREFR>& ahChild, uint32_t aLinkType) const
{
    if (aLinkType == 1) {
        NiPointer<TESObjectREFR> spconnector;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahChild, spconnector);
        if (spconnector && spconnector->IsSpline()) {
            BSPointerHandle<TESObjectREFR> hendpoint1;
            uint32_t linkType1 = 0;
            BSPointerHandle<TESObjectREFR> hendpoint2;
            uint32_t linkType2 = 0;
            SplineUtils::GetEndPointsForSpline(*spconnector, hendpoint1, linkType1, hendpoint2, linkType2);
            BSPointerHandle<TESObjectREFR>& houtput = hendpoint1 == rpReference->GetHandle() ? hendpoint2 : hendpoint1;
            NiPointer<TESObjectREFR> spoutputItem;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(houtput, spoutputItem);
            if (spoutputItem) {
                Scaleform::GFx::Value tmp;
                char str[260] = "/0";
                Scaleform::GFx::Value obj;
                Scaleform_GFx_Movie_CreateObject(pMenu->uiMovie, &obj, nullptr, nullptr, 0);
                strcpy_s(str, spoutputItem->GetDisplayFullName());
                UIUtils::CreateManagedString(*pMenu->uiMovie, &tmp, str);
                obj.SetMember("text", tmp);
                BSsprintf(str, 260, "%s: %s", sIn_uValue_str,
                          Workshop::IsPowered(*spoutputItem) && !PowerUtils::ItemInterruptsPower(*spoutputItem) ? "1" : "0");
                UIUtils::CreateManagedString(*pMenu->uiMovie, &tmp, str);
                obj.SetMember("counts", tmp);
                rList.PushBack(obj);
            }
        }
    }
    return 1;
}
}   // namespace ns_WorkshopMenu_lambda_9946887a_operator_call

// @f4 0x140bf88f0  game/interface/menus/WorkshopMenu.cpp:1792
namespace ns_WorkshopMenu_lambda_94233652_operator_call {
// Reference counted object whose upper count bits hold the handle data.
class BSHandleRefObject : public NiRefObject {
public:
    uint32_t GetHandleEntryIndex() const throw() { return m_uiRefCount >> 11; }
    void IncRefCount() throw() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() throw() : m_handle(0) {}
    bool operator==(const BSUntypedPointerHandle& other) const throw() { return m_handle == other.m_handle; }

    uint32_t m_handle;
};

template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public HANDLE {
public:
    BSPointerHandle() throw() {}
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool IsSpline() const throw();
    const char* GetDisplayFullName() throw();
    BSPointerHandle<TESObjectREFR> GetHandle() throw();
};

template <class T>
class NiPointer {
public:
    NiPointer(T* object = nullptr) throw() : m_pObject(object)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() throw()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* object) throw()
    {
        if (m_pObject != object) {
            if (object) {
                object->IncRefCount();
            }
            T* old = m_pObject;
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    operator T*() const throw() { return m_pObject; }
    T* operator->() const throw() { return m_pObject; }
    T& operator*() const throw() { return *m_pObject; }

    T* m_pObject;
};

// One slot of the handle table: the handle bits (index, age, in use) and the object.
struct BSHandleEntry {
    uint32_t m_uiHandle;
    BSHandleRefObject* m_pPointer;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager {
public:
    static BSHandleEntry* GetEntries() throw() { return BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries; }
};

template <class T, class MANAGER>
class BSPointerHandleManagerInterface {
public:
    enum {
        INDEX_MASK = 0x1FFFFF,
        AGE_MASK = 0x3E00000,
        IN_USE_BIT = 0x4000000
    };

    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject) throw()
    {
        const uint32_t handle = ahHandle.m_handle;
        if (handle) {
            const uint32_t index = handle & INDEX_MASK;
            const uint32_t age = handle & AGE_MASK;
            BSHandleEntry& entry = MANAGER::GetEntries()[index];
            aspObject = static_cast<T*>(entry.m_pPointer);
            const uint32_t bits = entry.m_uiHandle;
            if (!(bits & IN_USE_BIT) || (bits & AGE_MASK) != age || aspObject->GetHandleEntryIndex() != index) {
                ahHandle.m_handle = 0;
                aspObject = nullptr;
            }
        } else {
            aspObject = nullptr;
        }
        return aspObject != nullptr;
    }
};

namespace SplineUtils {
void GetEndPointsForSpline(const TESObjectREFR& arSpline, BSPointerHandle<TESObjectREFR>& ahEndPoint1,
                           uint32_t& auiLinkType1, BSPointerHandle<TESObjectREFR>& ahEndPoint2,
                           uint32_t& auiLinkType2) throw();
}

namespace Scaleform {
namespace GFx {
class Movie;

class Value {
public:
    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* pdata) throw();
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj) throw();
        bool PushBack(void* pdata, const Value& value) throw();
    };

    enum ValueType {
        VT_Undefined = 0x00,
        VT_DisplayObject = 0x0A,
        VTC_TypeMask = 0x8F,
        VTC_ManagedBit = 0x40
    };

    Value() throw() : pObjectInterface(nullptr), Type(VT_Undefined) {}
    ~Value() throw()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const throw() { return ((Type >> 6) & 1) != 0; }
    bool IsDisplayObject() const throw() { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() throw()
    {
        pObjectInterface->ObjectRelease(this, pData);
        pObjectInterface = nullptr;
    }
    bool SetMember(const char* name, const Value& value) throw()
    {
        return pObjectInterface->SetMember(pData, name, value, IsDisplayObject());
    }
    bool PushBack(const Value& value) throw() { return pObjectInterface->PushBack(pData, value); }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    void* pData;
    void* DataAux;
};
} // namespace GFx
} // namespace Scaleform

extern "C" void Scaleform_GFx_Movie_CreateObject(Scaleform::GFx::Movie* movie, Scaleform::GFx::Value* value, const char* className,
                              const Scaleform::GFx::Value* args, uint32_t argCount) throw();

namespace UIUtils {
void CreateManagedString(Scaleform::GFx::Movie& arMovie, Scaleform::GFx::Value* apValue, const char* apString) throw();
}

int BSsprintf(char* apBuffer, size_t auiSize, const char* apFormat, ...) throw();

extern const char* sOut_uValue_str;

// The workshop menu, as far as the lambda reads it.
class WorkshopMenu {
public:
    virtual ~WorkshopMenu();

    uint64_t refCount;
    void* inputEventUser;
    bool inputEventHandlingEnabled;
    Scaleform::GFx::Value menuObj;
    Scaleform::GFx::Movie* uiMovie;
};

// Lambda that adds the item at the other end of each connector spline linked to the reference.
struct WorkshopMenuConnectedItemVisitor {
    NiPointer<TESObjectREFR>& rpReference;
    WorkshopMenu* pMenu;
    bool& rbFirst;
    float& rfCount;
    Scaleform::GFx::Value& rList;

    int operator()(BSPointerHandle<TESObjectREFR>& ahChild, uint32_t aLinkType) const;
};

// src: reasoned name; PC_PDB_2019 0x140bf88f0 names this the operator() of a lambda in WorkshopMenu.cpp
int WorkshopMenuConnectedItemVisitor::operator()(BSPointerHandle<TESObjectREFR>& ahChild, uint32_t aLinkType) const
{
    if (aLinkType == 2) {
        NiPointer<TESObjectREFR> spconnector;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahChild, spconnector);
        if (spconnector && spconnector->IsSpline()) {
            BSPointerHandle<TESObjectREFR> hendpoint1;
            uint32_t linkType1 = 0;
            BSPointerHandle<TESObjectREFR> hendpoint2;
            uint32_t linkType2 = 0;
            SplineUtils::GetEndPointsForSpline(*spconnector, hendpoint1, linkType1, hendpoint2, linkType2);
            BSPointerHandle<TESObjectREFR>& houtput = hendpoint1 == rpReference->GetHandle() ? hendpoint2 : hendpoint1;
            NiPointer<TESObjectREFR> spoutputItem;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(houtput, spoutputItem);
            if (spoutputItem) {
                Scaleform::GFx::Value tmp;
                char str[260] = "/0";
                Scaleform::GFx::Value obj;
                Scaleform_GFx_Movie_CreateObject(pMenu->uiMovie, &obj, nullptr, nullptr, 0);
                strcpy_s(str, spoutputItem->GetDisplayFullName());
                UIUtils::CreateManagedString(*pMenu->uiMovie, &tmp, str);
                obj.SetMember("text", tmp);
                if (rbFirst) {
                    rbFirst = false;
                    BSsprintf(str, 260, "%s: %s", sOut_uValue_str, !(rfCount > 0.0f) ? "0" : "1");
                    UIUtils::CreateManagedString(*pMenu->uiMovie, &tmp, str);
                    obj.SetMember("counts", tmp);
                }
                rList.PushBack(obj);
            }
        }
    }
    return 1;
}
}   // namespace ns_WorkshopMenu_lambda_94233652_operator_call

// @f4 0x140bf8c50  game/interface/menus/WorkshopMenu.cpp:1847
namespace ns_WorkshopMenu_lambda_5eb2d4b7_operator_call {
// src: PDB 1.10.155 (Scaleform::GFx::Value)
enum GFxValueType : unsigned int
{
    kUndefined = 0,
    kBoolean = 2,
    kUInt = 4,
    kDisplayObject = 10,
    kManagedBit = 0x40,
    kTypeMask = 0x8F,
};

union ValueUnion
{
    bool BValue;
    unsigned int UIValue;
    const char* pString;
    void* pData;
};

// src: PDB 1.10.155 (Scaleform::GFx::Value)
struct Value
{
    void* pObjectInterface;    // 0x00
    unsigned int Type;         // 0x08
    unsigned int pad0C;        // 0x0C
    ValueUnion mValue;       // 0x10
    unsigned __int64 DataAux;  // 0x18
};

extern "C"
{
    extern const char* sWorkshopThousandsAbbreviation_uValue_str;       // sWorkshopThousandsAbbreviation.uValue.str
    extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_FavoritesManager;  // FavoritesManager singleton instance
    extern const char str_text[];      // "text"
    extern const char str_taggedForSearch[];      // "taggedForSearch"
    extern const char str_0_2[];      // "/0"
    extern const char str_counts[];      // "counts"
    extern const char str_font_color_6X_s_font[];      // "<font color='#%.6X'>%s</font>"
    extern const char str_font_color_6X_u_font[];      // "<font color='#%.6X'>%u</font>"
    extern const char str_font_color_6X_u_u_font[];      // "<font color='#%.6X'>%u/%u</font>"
    extern const char str_font_color_6X_u_s_u_font[];      // "<font color='#%.6X'>%u%s/%u</font>"

    int BSsprintf_char_uint64(char* apBuffer, unsigned int auiSize, const char* apFormat, ...);   // BSsprintf
    const char* TESFullName_GetFullName_TESForm(void* apForm);                                             // TESFullName::GetFullName
    bool Workshop_FreeBuild();                                                                // Workshop::FreeBuild
    unsigned int Workshop_AdjustScrapComponentCount_TESObjectREFR(void* pWorkshop, void* apForm, unsigned int auiCount);     // Workshop::AdjustScrapComponentCount
    unsigned int Workshop_AdjustComponentCount(bool abFree, unsigned int auiCount);                       // Workshop::AdjustComponentCount
    unsigned int TESObjectREFR_GetInventoryObjectCount(void* pRef, void* apForm);                                 // TESObjectREFR::GetInventoryObjectCount
    unsigned int TESObjectREFR_GetComponentItemCount(void* pRef, void* apForm, bool abIncludeScrap);            // TESObjectREFR::GetComponentItemCount
    bool PlayerCharacter_IsGodMode();                                                                // PlayerCharacter::IsGodMode
    bool FavoritesManager_IsComponentFavorite(void* pFavoritesManager, void* apForm);                            // FavoritesManager::IsComponentFavorite
    void UIUtils_CreateManagedString(void* pMovie, Value* pValue, const char* apText);               // UIUtils::CreateManagedString
    void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* pObjectInterface, void* pValue, void* pData);                // GFx::Value::ObjectInterface::ObjectRelease
    void Scaleform_GFx_Value_ObjectInterface_PushBack(void* pObjectInterface, void* pData, const Value* pValue);      // GFx::Value::ObjectInterface::PushBack
    void Scaleform_GFx_Value_ObjectInterface_SetMember(void* pObjectInterface, void* pData, const char* apName, const Value* pValue, bool abIsDisplayObject);  // SetMember
    void Scaleform_GFx_Movie_CreateObject(void* pMovie, Value* pValue, const char* apClassName, const void* apArgs, int aiArgCount);  // Movie::CreateObject
    void memset_2(void* apDest, int aiValue, unsigned int auiCount);                 // memset
}

// src: CommonLibF4 (TESForm vtable slot 0x2E)
struct TESFormVTable
{
    unsigned char reserved[0x170];
    bool (*IsBoundObject)(void* apForm);
};

// src: CommonLibF4 (ENUM_FORM_ID)
enum FormType : unsigned char
{
    kCMPO = 8,
};

struct TESObjectMISC;

// src: PDB 1.10.155
struct BGSComponent
{
    TESFormVTable* vtable;      // 0x00
    char pad08[0x12];           // 0x08
    FormType formType;          // 0x1A
    char pad1B[0x7D];           // 0x1B
    TESObjectMISC* scrapItem;   // 0x98
};

// src: PDB 1.10.155
struct TESObjectREFR
{
    unsigned int GetInventoryObjectCount(void* apForm)
    {
        return TESObjectREFR_GetInventoryObjectCount(this, apForm);
    }
};

// src: PDB 1.10.155
struct Workshop
{
    unsigned int AdjustScrapComponentCount(void* apForm, unsigned int auiCount)
    {
        return Workshop_AdjustScrapComponentCount_TESObjectREFR(this, apForm, auiCount);
    }
};

// src: CommonLibF4 (IMenu::uiMovie at 0x40)
struct IMenu
{
    char pad00[0x40];   // 0x00
    void* pMovie;       // 0x40
};

// One row of the workshop requirements list: the lambda holds the menu state and the row list it fills.
// src: PC_PDB_2019 0x140bf8c50
struct lambda_5eb2d4b77f96aff595f427b1c2191fe2
{
    const bool& rbScrapping;               // 0x00
    IMenu& rMenu;                          // 0x08
    TESObjectREFR*& rpInventoryRef;        // 0x10
    const bool& rbShowComponentCounts;     // 0x18
    Workshop*& rpWorkshop;                 // 0x20
    const int& riMode;                     // 0x28
    Value& rArray;                      // 0x30

    // src: PC_PDB_2019 0x140bf8c50
    unsigned int operator()(BGSComponent* apComponent, unsigned int auiCount) const;
};

// src: PC_PDB_2019 0x140bf8c50
unsigned int lambda_5eb2d4b77f96aff595f427b1c2191fe2::operator()(BGSComponent* apComponent,
                                                                 unsigned int auiCount) const
{
    if (apComponent == nullptr || auiCount == 0 ||
        (rbScrapping && apComponent->formType == kCMPO && apComponent->scrapItem == nullptr))
        return 1;

    Value obj;
    obj.pObjectInterface = nullptr;
    obj.Type = kUndefined;
    Scaleform_GFx_Movie_CreateObject(rMenu.pMovie, &obj, nullptr, nullptr, 0);

    unsigned int uiInventoryCount;
    if (PlayerCharacter_IsGodMode() || Workshop_FreeBuild())
    {
        uiInventoryCount = 999;
    }
    else
    {
        uiInventoryCount = 0;
        if (rpInventoryRef)
        {
            if (apComponent->vtable->IsBoundObject(apComponent))
                uiInventoryCount = rpInventoryRef->GetInventoryObjectCount(apComponent);
            if (apComponent->formType == kCMPO)
                uiInventoryCount += TESObjectREFR_GetComponentItemCount(rpInventoryRef, apComponent, true);
        }
    }

    if (rbShowComponentCounts)
        auiCount = Workshop_AdjustComponentCount(true, auiCount);
    else if (rbScrapping)
        auiCount = rpWorkshop->AdjustScrapComponentCount(apComponent, auiCount);

    if (riMode != 3)
    {
        Value str;
        Value value;
        char tmp[260];

        strcpy(tmp, "/0");
        str.pObjectInterface = nullptr;
        str.Type = kUndefined;
        memset_2(&tmp[3], 0, sizeof(tmp) - 3);

        unsigned int uiNameColor;
        if (rbScrapping || uiInventoryCount >= auiCount)
            uiNameColor = 0xFFFFFF;
        else
            uiNameColor = 0x888888;
        unsigned int uiCountColor = 0xFFFFFF;

        BSsprintf_char_uint64(tmp, sizeof(tmp), str_font_color_6X_s_font, uiNameColor, TESFullName_GetFullName_TESForm(apComponent));

        UIUtils_CreateManagedString(rMenu.pMovie, &str, tmp);
        Scaleform_GFx_Value_ObjectInterface_SetMember(obj.pObjectInterface, obj.mValue.pData, str_text, &str,
                      (obj.Type & kTypeMask) == kDisplayObject);

        value.mValue.BValue = FavoritesManager_IsComponentFavorite((void*)BSTSingletonSDMBase_pinstanceS_FavoritesManager, apComponent);
        value.pObjectInterface = nullptr;
        value.Type = kBoolean;
        Scaleform_GFx_Value_ObjectInterface_SetMember(obj.pObjectInterface, obj.mValue.pData, str_taggedForSearch, &value,
                      (obj.Type & kTypeMask) == kDisplayObject);
        if ((unsigned char)(value.Type >> 6) & 1)
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value.pObjectInterface, &value, value.mValue.pData);

        unsigned int uiNeeded = 99999;
        if (auiCount < uiNeeded)
            uiNeeded = auiCount;
        if (uiInventoryCount > 999999)
            uiInventoryCount = 999999;

        if (rbScrapping)
        {
            BSsprintf_char_uint64(tmp, sizeof(tmp), str_font_color_6X_u_font, 0xFFFFFF, uiNeeded);
        }
        else if (uiInventoryCount < 10000)
        {
            if (uiInventoryCount < uiNeeded)
                uiCountColor = 0x888888;
            BSsprintf_char_uint64(tmp, sizeof(tmp), str_font_color_6X_u_u_font, uiCountColor, uiInventoryCount, uiNeeded);
        }
        else
        {
            unsigned int uiThousands = uiInventoryCount / 1000;
            if (uiInventoryCount < uiNeeded)
                uiCountColor = 0x888888;
            BSsprintf_char_uint64(tmp, sizeof(tmp), str_font_color_6X_u_s_u_font, uiCountColor, uiThousands,
                          sWorkshopThousandsAbbreviation_uValue_str, uiNeeded);
        }

        UIUtils_CreateManagedString(rMenu.pMovie, &str, tmp);
        Scaleform_GFx_Value_ObjectInterface_SetMember(obj.pObjectInterface, obj.mValue.pData, str_counts, &str,
                      (obj.Type & kTypeMask) == kDisplayObject);
        Scaleform_GFx_Value_ObjectInterface_PushBack(rArray.pObjectInterface, rArray.mValue.pData, &obj);

        if ((unsigned char)(str.Type >> 6) & 1)
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(str.pObjectInterface, &str, str.mValue.pData);
    }

    if ((unsigned char)(obj.Type >> 6) & 1)
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(obj.pObjectInterface, &obj, obj.mValue.pData);

    return 1;
}
}   // namespace ns_WorkshopMenu_lambda_5eb2d4b7_operator_call

// @f4 0x140bf9380  game/interface/menus/WorkshopMenu.cpp:2263
namespace ns_WorkshopMenu_lambda_f900566a_operator_call {
struct Holder {
    uint8_t* ptr;
};

bool Workshop_GetAvailableCount(uint32_t* out, uint32_t a, uint32_t b);
void WorkshopMenu_AddLoadTask(void* obj, void* sub, void* b, uint16_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g);

uint32_t WorkshopMenu_lambda_f900566a_operator_call(Holder* self, void* apForm, uint16_t c, uint32_t auiColumn, uint32_t auiUniqueIndex, bool abVisible)
{
    uint32_t out = 0;
    uint32_t val = abVisible ? (auiColumn + 5) : 12;
    uint8_t* obj = self->ptr;
    uint32_t x;
    if (!Workshop_GetAvailableCount(&out, c, auiColumn))
    {
        x = 1;
    }
    else
    {
        x = out;
    }
    WorkshopMenu_AddLoadTask(obj, obj + 0x2f0, apForm, (uint16_t)(c + 2), val, x, auiColumn, auiUniqueIndex);
    return BSContainer::Continue;
}
}   // namespace ns_WorkshopMenu_lambda_f900566a_operator_call

// @f4 0x140bf9580  game/interface/menus/WorkshopMenu.cpp:2310
namespace ns_WorkshopMenu_lambda_030bd659_operator_call {
// addr: 0x140bf9580
// src: public PC_PDB_2019 0x140bf9580

struct Point
{
    float x, y, z;
    Point& operator=(const Point& o) { x = o.x; y = o.y; z = o.z; return *this; }
};
struct Task { char pad0[0xd0]; void* node; char pad1[0x10]; uint32_t value; };
struct Entry { Task* task; Point pos; };
struct EntryArray { Entry* data; };
struct Lambda { EntryArray* array; };
struct FindFunc { char pad; };
extern unsigned int Find_lambda_248698bd(EntryArray* a, Entry* item, unsigned int start, FindFunc* out);

int WorkshopMenu_lambda_030bd659_operator_call(Lambda* self, Entry* aItem, bool* abRemove)
{
    FindFunc findFunc;
    unsigned int idx = Find_lambda_248698bd(self->array, aItem, 0, &findFunc);
    *abRemove = idx == 0xFFFFFFFF || !aItem->task || !aItem->task->node;
    if (!*abRemove) {
        Entry& src = self->array->data[idx];
        aItem->task->value = src.task->value;
        aItem->pos = src.pos;
    }
    return BSContainer::Continue;
}
}   // namespace ns_WorkshopMenu_lambda_030bd659_operator_call

// @f4 0x140bf96d0  game/interface/menus/WorkshopMenu.cpp:2336
namespace ns_WorkshopMenu_lambda_2bc305e1_operator_call {
struct Item;
struct Arg;

struct Owner {
    char unknown000[0x2f0];
    Part part;
};

// Captured state.  src: reasoned name
struct Capture {
    Owner* owner;
    Arg* arg;
};

void AddUnique_BSTTuple(Part* part, Item* item, Arg* arg);

// Hands each item to the owner's part; always continues.
int WorkshopMenu_lambda_2bc305e1_operator_call(Capture* capture, Item* aItem)
{
    AddUnique_BSTTuple(&capture->owner->part, aItem, capture->arg);
    return BSContainer::Continue;
}
}   // namespace ns_WorkshopMenu_lambda_2bc305e1_operator_call

// @f4 0x140bf9830  game/interface/menus/WorkshopMenu.cpp:2312
namespace ns_WorkshopMenu_lambda_248698bd_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object4* m0; // +0x0
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int iRefCount; // +0x30
    uint8_t pad34[0x9c];
    void* md0; // +0xd0
    uint8_t padd8[0x14];
    int mec; // +0xec
};

struct Object4
{
    virtual void* vf0(int, Object2*);
    uint8_t pad8[0x28];
    int iRefCount; // +0x30
    uint8_t pad34[0x9c];
    void* md0; // +0xd0
    uint8_t padd8[0x14];
    int mec; // +0xec
};

unsigned char WorkshopMenu_lambda_248698bd_operator_call(void* apArg1, Object* apArg2, Object2* aItem)
{
    unsigned char value;
    if (((apArg2->m0 != 0 && aItem->m0 != 0) && apArg2->m0->md0 == aItem->m0->md0) && apArg2->m0->mec == aItem->m0->mec)
    {
        value = 1;
    }
    else
    {
        value = 0;
    }
    if (apArg2->m0 != 0)
    {
        Object4* value2 = apArg2->m0;
        long result = _InterlockedExchangeAdd((long*)&apArg2->m0->iRefCount, -1);
        if ((result - 1) == 0)
        {
            value2->vf0(-1 + 2, aItem);
        }
    }
    if (aItem->m0 != 0)
    {
        Object3* value6 = aItem->m0;
        long count0 = _InterlockedDecrement((long*)&aItem->m0->iRefCount);
        if (count0 == 0)
        {
            value6->vf0(1);
        }
    }
    return value;
}
}   // namespace ns_WorkshopMenu_lambda_248698bd_operator_call

// @f4 0x140bf98d0  game/interface/menus/WorkshopMenu.cpp:2312
namespace ns_WorkshopMenu_lambda_248698bd_helper_func_cdecl {
extern "C" bool WorkshopMenu_lambda_248698bd_operator_call(void* self, void* a, void* b);

struct Cls {
    void* ptr00;
    float f08;
    float f0c;
    float f10;
};

struct Ref {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct Pair {
    void* ptr;
    float f08;
    float f0c;
    float f10;
};

extern "C" bool WorkshopMenu_lambda_248698bd_helper_func_cdecl(Cls* self, Cls* aItem)
{
    void* a = aItem->ptr00;
    if (a != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<Ref*>(a)->refCount);
    }
    Pair p1;
    p1.ptr = a;
    p1.f08 = aItem->f08;
    p1.f0c = aItem->f0c;
    p1.f10 = aItem->f10;

    void* b = self->ptr00;
    if (b != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<Ref*>(b)->refCount);
    }
    Pair p2;
    p2.ptr = b;
    p2.f08 = self->f08;
    p2.f0c = self->f0c;
    p2.f10 = self->f10;

    bool result = WorkshopMenu_lambda_248698bd_operator_call(nullptr, &p2, &p1);

    void* c = self->ptr00;
    if (c != nullptr) {
        if (_InterlockedDecrement(&reinterpret_cast<Ref*>(c)->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(c);
            delete reinterpret_cast<IOTask*>(c);
        }
    }
    void* d = aItem->ptr00;
    if (d != nullptr) {
        long count57 = _InterlockedDecrement(&reinterpret_cast<Ref*>(d)->refCount);
        if (count57 == 0) {
            void** vtbl = *reinterpret_cast<void***>(d);
            delete reinterpret_cast<IOTask*>(d);
        }
    }
    return result;
}
}   // namespace ns_WorkshopMenu_lambda_248698bd_helper_func_cdecl

// @f4 0x140bf99e0  game/interface/menus/WorkshopMenu.cpp:2982
namespace ns_WorkshopMenu_lambda_bce7471d_operator_call {
struct TESForm
{
    virtual void unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk28();
    virtual void unk30();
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
    virtual bool IsBoundObject();
    uint64_t data08;
    uint64_t data10;
    uint16_t data18;
    uint8_t data1a;
};

struct TESObjectREFR
{
    uint32_t TESObjectREFR_GetInventoryObjectCount(const TESForm* apObject) const;
    uint32_t TESObjectREFR_GetComponentItemCount(TESForm* apComponent, bool abFlag) const;
};

struct FavoritesManager
{
    bool FavoritesManager_IsComponentFavorite(const TESForm* apObject) const;
};

extern FavoritesManager* BSTSingletonSDMBase_pinstanceS_FavoritesManager;

struct Lambda
{
    TESObjectREFR** ppRef;
    uint32_t* pFlags;
};

// addr: 0x140bf99e0
// src: PC_PDB_2019 0x140bf99e0
// src: public symbol name, PC_PDB_2019 0x140bf99e0
uint32_t WorkshopMenu_lambda_bce7471d_operator_call(Lambda* self, TESForm* apForm, uint32_t auiCount)
{
    uint32_t count = 0;
    if (*self->ppRef) {
        if (apForm->IsBoundObject())
        {
            TESObjectREFR* ref = *self->ppRef;
            count = ref->TESObjectREFR_GetInventoryObjectCount(apForm);
        }
        if (apForm->data1a == 8)
            count += (*self->ppRef)->TESObjectREFR_GetComponentItemCount(apForm, true);
    }
    if (BSTSingletonSDMBase_pinstanceS_FavoritesManager->FavoritesManager_IsComponentFavorite(apForm)) {
        *self->pFlags |= 1;
    } else if (count < auiCount) {
        *self->pFlags |= 2;
    }
    return *self->pFlags == 0 ? 1 : 0;
}
}   // namespace ns_WorkshopMenu_lambda_bce7471d_operator_call

// @f4 0x140bf9ab0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_WorkshopMenu_lambda_639634d0_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool WorkshopMenu_lambda_639634d0_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_WorkshopMenu_lambda_639634d0_operator_call

// @f4 0x140bf9b30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_WorkshopMenu_lambda_a19fbef3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool WorkshopMenu_lambda_a19fbef3_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_WorkshopMenu_lambda_a19fbef3_operator_call

// @f4 0x140bf9bb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_WorkshopMenu_lambda_dd38faa9_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool WorkshopMenu_lambda_dd38faa9_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_WorkshopMenu_lambda_dd38faa9_operator_call

// @f4 0x140bf9c30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_WorkshopMenu_lambda_bca58df6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool WorkshopMenu_lambda_bca58df6_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_WorkshopMenu_lambda_bca58df6_operator_call

// @f4 0x140bf9cb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_WorkshopMenu_lambda_6eceace3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool WorkshopMenu_lambda_6eceace3_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_WorkshopMenu_lambda_6eceace3_operator_call

// @f4 0x140bf9d40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_WorkshopMenu_lambda_5cc3d3e4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool WorkshopMenu_lambda_5cc3d3e4_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_WorkshopMenu_lambda_5cc3d3e4_operator_call

// @f4 0x140bf9d90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_WorkshopMenu_lambda_5cc3d3e4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool WorkshopMenu_lambda_5cc3d3e4_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_WorkshopMenu_lambda_5cc3d3e4_helper_func_cdecl

// @f4 0x140bf9df0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_WorkshopMenu_lambda_88470b57_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool WorkshopMenu_lambda_88470b57_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_WorkshopMenu_lambda_88470b57_operator_call

// @f4 0x140bf9e40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_WorkshopMenu_lambda_88470b57_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool WorkshopMenu_lambda_88470b57_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_WorkshopMenu_lambda_88470b57_helper_func_cdecl

// @f4 0x140bf9ea0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_WorkshopMenu_lambda_fe78ffa1_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool WorkshopMenu_lambda_fe78ffa1_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_WorkshopMenu_lambda_fe78ffa1_operator_call

// @f4 0x140bf9ec0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_WorkshopMenu_lambda_fe78ffa1_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool WorkshopMenu_lambda_fe78ffa1_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_WorkshopMenu_lambda_fe78ffa1_helper_func_cdecl

// @f4 0x140bf9ef0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_WorkshopMenu_lambda_083309fe_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool WorkshopMenu_lambda_083309fe_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_WorkshopMenu_lambda_083309fe_operator_call

// @f4 0x140bf9f10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_WorkshopMenu_lambda_083309fe_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool WorkshopMenu_lambda_083309fe_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_WorkshopMenu_lambda_083309fe_helper_func_cdecl

// @f4 0x140bf9f60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_WorkshopMenu_lambda_94bf4b68_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool WorkshopMenu_lambda_94bf4b68_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_WorkshopMenu_lambda_94bf4b68_operator_call

// @f4 0x140bf9f80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_WorkshopMenu_lambda_94bf4b68_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool WorkshopMenu_lambda_94bf4b68_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_WorkshopMenu_lambda_94bf4b68_helper_func_cdecl

// @f4 0x140bfa030  shared/misc/Workshop.h:603
namespace ns_WorkshopMenu_lambda_15081e6c_operator_call {
struct Inner {
    uint64_t unk0[5];
    uint64_t f28;
};

struct Self {
    Inner** f00;
    char** f08;
    void* f10;
    void* f18;
    uint64_t f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
};

void BGSKeywordForm_ForEachKeyword_lambda_e9665da7(void* obj, void** args);

uint32_t WorkshopMenu_lambda_15081e6c_operator_call(Self* self, void* apForm) {
    uint32_t res = 1;
    void* partObj = apForm;
    if ((*self->f00)->f28 != 0) {
        void* args[11];
        args[0] = &partObj;
        args[1] = self->f10;
        args[2] = self->f18;
        args[3] = &apForm;
        args[4] = &self->f20;
        args[5] = self->f28;
        args[6] = self->f30;
        args[7] = self->f38;
        args[8] = self->f40;
        args[9] = self->f48;
        args[10] = &res;
        BGSKeywordForm_ForEachKeyword_lambda_e9665da7(*self->f08 + 0x158, args);
    }
    return res;
}
}   // namespace ns_WorkshopMenu_lambda_15081e6c_operator_call

// @f4 0x140bfa110  shared/misc/Workshop.h:631
namespace ns_WorkshopMenu_lambda_039ecf35_operator_call {
class TESForm;

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct WorkshopRecipeEntry
{
    uint64_t uiField00;
    uint64_t uiField08;
    uint64_t uiField10;
    uint64_t uiField18;
    uint64_t uiField20;
    uint64_t uiField28;
    uint64_t uiField30;
    uint64_t uiField38;
    uint32_t uiField40;
    uint16_t usField44;
    uint16_t usField46;
};

struct WorkshopAddFormLambda
{
    BSContainer::ForEachResult WorkshopMenu_lambda_f900566a_operator_call(TESForm* apForm, uint16_t ausField44, uint32_t auiField46, uint32_t auiField40, bool abFlag) const;
};

bool Workshop_GetIsWireArt(TESForm* apForm);

struct WorkshopWireArtVisitor
{
    const WorkshopAddFormLambda& rAddLambda;
    WorkshopRecipeEntry*& rpEntry;
    bool& rbFlag;
    uint16_t& rusCount;

    BSContainer::ForEachResult operator()(TESForm* apForm) const;
};

// src: PC_PDB_2019 0x140bfa110
BSContainer::ForEachResult WorkshopWireArtVisitor::operator()(TESForm* apForm) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    if (Workshop_GetIsWireArt(apForm))
    {
        eResult = BSContainer::kStop;
        rAddLambda.WorkshopMenu_lambda_f900566a_operator_call(
            apForm,
            rpEntry->usField44,
            rpEntry->usField46,
            rpEntry->uiField40,
            rbFlag);
        ++rusCount;
    }
    return eResult;
}
}   // namespace ns_WorkshopMenu_lambda_039ecf35_operator_call

// @f4 0x140bfa1d0  shared/misc/Workshop.h:659
namespace ns_WorkshopMenu_lambda_6041d409_operator_call {
typedef uint64_t code_t(...);


extern "C" void WorkshopMenu_lambda_f900566a_operator_call(void*, void*, uint16_t, uint16_t, uint32_t, uint8_t);

uint64_t WorkshopMenu_lambda_6041d409_operator_call(uint64_t *self,void *apForm)
{
  uint16_t u1;
  {
  int64_t l2;
  char c3;

  c3 = (char)((**(code_t **)(*(int64_t *)((int64_t)apForm + 0x70) + 8)) ((int64_t)apForm + 0x70,**(uint64_t **)*self,0));
  if ((c3 & c3) != '\0') {
    u1 = *(uint16_t *)self[4];
    *(uint16_t *)self[4] = u1 + 1;
    l2 = *(int64_t *)(*(int64_t *)(self[2] + 0x10) + (uint64_t)*(uint32_t *)self[3] * 8);
    WorkshopMenu_lambda_f900566a_operator_call((void *)self[1],apForm,*(uint16_t *)(l2 + 0x44),u1,*(uint32_t *)(l2 + 0x40) ,*(uint8_t *)self[5]);
    *(uint8_t *)self[6] = 1;
    return BSContainer::Stop;
  }
  }
  return BSContainer::Continue;
}
}   // namespace ns_WorkshopMenu_lambda_6041d409_operator_call

// @f4 0x140bfa500  shared/misc/Workshop.h:603
namespace ns_WorkshopMenu_lambda_9d17101f_operator_call {
struct Inner {
    uint64_t unk0[5];
    uint64_t f28;
};

struct Self {
    Inner** f00;
    char** f08;
    void* f10;
    void* f18;
    uint64_t f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
};

void BGSKeywordForm_ForEachKeyword_lambda_000af948(void* obj, void** args);

uint32_t WorkshopMenu_lambda_9d17101f_operator_call(Self* self, void* apForm) {
    uint32_t res = 1;
    void* partObj = apForm;
    if ((*self->f00)->f28 != 0) {
        void* args[11];
        args[0] = &partObj;
        args[1] = self->f10;
        args[2] = self->f18;
        args[3] = &apForm;
        args[4] = &self->f20;
        args[5] = self->f28;
        args[6] = self->f30;
        args[7] = self->f38;
        args[8] = self->f40;
        args[9] = self->f48;
        args[10] = &res;
        BGSKeywordForm_ForEachKeyword_lambda_000af948(*self->f08 + 0x158, args);
    }
    return res;
}
}   // namespace ns_WorkshopMenu_lambda_9d17101f_operator_call

// @f4 0x140bfa5e0  shared/misc/Workshop.h:631
namespace ns_WorkshopMenu_lambda_bd00ecd3_operator_call {
// src: PC_PDB_2019 (class name)
class BGSArtObject : public TESForm
{
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct WorkshopRecipeEntry
{
    uint64_t uiField00;
    uint64_t uiField08;
    uint64_t uiField10;
    uint64_t uiField18;
    uint64_t uiField20;
    uint64_t uiField28;
    uint64_t uiField30;
    uint64_t uiField38;
    uint32_t uiField40;
    uint16_t usField44;
    uint16_t usField46;
};

struct WorkshopAddFormLambda
{
    BSContainer::ForEachResult WorkshopMenu_lambda_433b68d9_operator_call(TESForm* apForm, uint16_t ausField44, uint16_t ausField46, uint32_t auiField40, bool abFlag) const;
};

namespace Workshop
{
    bool GetIsWireArt(BGSArtObject* apArt);
}

struct WorkshopWireArtVisitor
{
    const WorkshopAddFormLambda& rAddLambda;
    WorkshopRecipeEntry*& rpEntry;
    bool& rbFlag;
    uint16_t& rusCount;

    BSContainer::ForEachResult operator()(TESForm* apForm) const;
};

// src: PC_PDB_2019 0x140bfa5e0
BSContainer::ForEachResult WorkshopWireArtVisitor::operator()(TESForm* apForm) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    if (Workshop::GetIsWireArt(static_cast<BGSArtObject*>(apForm)))
    {
        eResult = BSContainer::kStop;
        rAddLambda.WorkshopMenu_lambda_433b68d9_operator_call(
            apForm,
            rpEntry->usField44,
            rpEntry->usField46,
            rpEntry->uiField40,
            rbFlag);
        ++rusCount;
    }
    return eResult;
}
}   // namespace ns_WorkshopMenu_lambda_bd00ecd3_operator_call

// @f4 0x140bfa6a0  shared/misc/Workshop.h:659
namespace ns_WorkshopMenu_lambda_0ff4a838_operator_call {
typedef uint64_t code_t(...);


extern "C" void WorkshopMenu_lambda_433b68d9_operator_call(void*, void*, uint16_t, uint16_t, uint32_t, uint8_t);

uint64_t WorkshopMenu_lambda_0ff4a838_operator_call(uint64_t *self,void *apForm)
{
  uint16_t u1;
  {
  int64_t l2;
  char c3;

  c3 = (char)((**(code_t **)(*(int64_t *)((int64_t)apForm + 0x70) + 8)) ((int64_t)apForm + 0x70,**(uint64_t **)*self,0));
  if ((c3 & c3) != '\0') {
    u1 = *(uint16_t *)self[4];
    *(uint16_t *)self[4] = u1 + 1;
    l2 = *(int64_t *)(*(int64_t *)(self[2] + 0x10) + (uint64_t)*(uint32_t *)self[3] * 8);
    WorkshopMenu_lambda_433b68d9_operator_call((void *)self[1],apForm,*(uint16_t *)(l2 + 0x44),u1,*(uint32_t *)(l2 + 0x40) ,*(uint8_t *)self[5]);
    *(uint8_t *)self[6] = 1;
    return BSContainer::Stop;
  }
  }
  return BSContainer::Continue;
}
}   // namespace ns_WorkshopMenu_lambda_0ff4a838_operator_call

// @f4 0x140bfa9d0  shared/misc/Workshop.h:609
namespace ns_WorkshopMenu_lambda_e9665da7_operator_call {
// src: reasoned name unknown; kept as the placeholder.

// The filter the visitor asks first.
class BGSKeywordForm {
public:
    virtual void V00();
    virtual bool Accept(void* apItem, int aiMode);
};

struct Owner {
    uint8_t unk00[0x70];
    BGSKeywordForm Filter;
};

// One node: its id and two indices.
struct Node {
    uint8_t unk00[0x40];
    uint32_t uiID;
    uint16_t usFirst;
    uint16_t usSecond;
};

struct Graph {
    uint8_t unk00[0x10];
    Node** ppNodes;
    uint8_t unk18[0x40 - 0x18];
    uint32_t uiID;
};

struct Builder;

void WorkshopMenu_lambda_f900566a_operator_call(Builder* apBuilder, void* apTarget, uint16_t ausFirst, uint16_t ausSecond, uint32_t auiID,
                   uint8_t aucKind);

// The captured state of the visitor (all by reference).
struct Visitor {
    Owner** ppOwner;
    const bool* pbUseNode;
    Builder* pBuilder;
    void** ppTarget;
    Graph** ppGraph;
    const uint32_t* puiNode;
    const uint8_t* pucKind;
    uint16_t* pusCounter;
    const uint16_t* pusFirst;
    bool* pbAdded;
    uint32_t* puiResult;

    uint32_t WorkshopMenu_lambda_e9665da7_operator_call(void* apItem) const;
};

// Adds an accepted item, either from the current node or as the next numbered entry.
uint32_t Visitor::WorkshopMenu_lambda_e9665da7_operator_call(void* pkeyword) const
{
    if ((*ppOwner)->Filter.Accept(pkeyword, 0)) {
        if (*pbUseNode) {
            Node* pNode = (*ppGraph)->ppNodes[*puiNode];
            WorkshopMenu_lambda_f900566a_operator_call(pBuilder, *ppTarget, pNode->usFirst, pNode->usSecond, pNode->uiID, *pucKind);
            ++*pusCounter;
        } else {
            WorkshopMenu_lambda_f900566a_operator_call(pBuilder, *ppTarget, *pusFirst, (*pusCounter)++, (*ppGraph)->uiID, *pucKind);
        }
        *pbAdded = true;
        *puiResult = 0;
    }
    return *puiResult;
}
}   // namespace ns_WorkshopMenu_lambda_e9665da7_operator_call

// @f4 0x140bfaaf0  shared/misc/Workshop.h:690
namespace ns_WorkshopMenu_lambda_364e9d12_operator_call {
// addr: 0x140bfaaf0
// src: public PC_PDB_2019 0x140bfaaf0

struct PartVisitor
{
    void **partObj;
    void *a;
    int *eresult;
    void *b;
    void **apForm;
    void *c;
    void *d;
    void *e;
    void *f;
};

struct FormVisitor
{
    char **owner;
    void *a;
    void *b;
    void *c;
    void *d;
    void *e;
    void *f;
};

void BGSTypedKeywordValueArray_9_ForEachKeyword_lambda_3161e915(char *list, PartVisitor *visitor);

int WorkshopMenu_lambda_364e9d12_operator_call(FormVisitor *self, void *apForm)
{
    void *partObj = apForm;
    int eresult = BSContainer::Continue;
    PartVisitor visitor;
    visitor.partObj = &partObj;
    visitor.a = self->a;
    visitor.eresult = &eresult;
    visitor.b = self->b;
    visitor.apForm = &apForm;
    visitor.c = self->c;
    visitor.d = self->d;
    visitor.e = self->e;
    visitor.f = self->f;
    BGSTypedKeywordValueArray_9_ForEachKeyword_lambda_3161e915(*self->owner + 0x78, &visitor);
    return eresult;
}
}   // namespace ns_WorkshopMenu_lambda_364e9d12_operator_call

// @f4 0x140bfabe0  shared/misc/Workshop.h:609
namespace ns_WorkshopMenu_lambda_000af948_operator_call {
extern void WorkshopMenu_lambda_433b68d9_operator_call(
    void* functor,
    void* target,
    uint16_t categoryIndex,
    uint16_t itemIndex,
    uint32_t formId,
    bool flag);

struct BGSKeywordForm {
    virtual void Unused0();
    virtual bool HasKeyword(void* keyword, void* extra) const;
};

struct WorkshopObject {
    uint8_t pad0[0x70];
    BGSKeywordForm keywordForm;
};

struct WorkshopNode {
    uint8_t pad0[0x10];
    WorkshopNode** children;
    uint8_t pad18[0x28];
    uint32_t formId;
    uint16_t categoryIndex;
    uint16_t itemIndex;
};

struct WorkshopKeywordVisitor {
    WorkshopObject** objectPtr;
    bool* useChildNode;
    void* addItemFunctor;
    void** targetPtr;
    WorkshopNode** nodePtr;
    uint32_t* childIndex;
    bool* extraFlag;
    uint16_t* itemCounter;
    uint16_t* fallbackCategory;
    bool* matched;
    uint32_t* result;

    // src: PC_PDB_2019 0x140bfabe0
    uint32_t WorkshopMenu_lambda_000af948_operator_call(void* pkeyword) const;
};

uint32_t WorkshopKeywordVisitor::WorkshopMenu_lambda_000af948_operator_call(void* pkeyword) const {
    if ((*objectPtr)->keywordForm.HasKeyword(pkeyword, nullptr)) {
        if (*useChildNode) {
            WorkshopNode* child = (*nodePtr)->children[*childIndex];
            WorkshopMenu_lambda_433b68d9_operator_call(
                addItemFunctor,
                *targetPtr,
                child->categoryIndex,
                child->itemIndex,
                child->formId,
                *extraFlag);
            ++(*itemCounter);
        } else {
            uint16_t index = (*itemCounter)++;
            WorkshopMenu_lambda_433b68d9_operator_call(
                addItemFunctor,
                *targetPtr,
                *fallbackCategory,
                index,
                (*nodePtr)->formId,
                *extraFlag);
        }
        *matched = true;
        *result = 0;
    }
    return *result;
}
}   // namespace ns_WorkshopMenu_lambda_000af948_operator_call

// @f4 0x140bfad00  shared/misc/Workshop.h:690
namespace ns_WorkshopMenu_lambda_0cff1439_operator_call {
struct Target_WorkshopMenu_lambda_0cff1439_operator_call {
    void* field00;
};

struct Holder_WorkshopMenu_lambda_0cff1439_operator_call {
    Target_WorkshopMenu_lambda_0cff1439_operator_call** owner;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
};

struct Args_WorkshopMenu_lambda_0cff1439_operator_call {
    void* slot0;
    void* field08;
    void* slot2;
    void* field10;
    void* slot4;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
};

void BGSTypedKeywordValueArray_9_ForEachKeyword_lambda_9ec0138a(void* target, Args_WorkshopMenu_lambda_0cff1439_operator_call* args) throw();

uint32_t WorkshopMenu_lambda_0cff1439_operator_call(Holder_WorkshopMenu_lambda_0cff1439_operator_call* self, void* apForm)
{
    uint32_t result = 1;
    void* partObj = apForm;
    Args_WorkshopMenu_lambda_0cff1439_operator_call args;
    args.slot0 = &partObj;
    args.field08 = self->field08;
    args.slot2 = &result;
    args.field10 = self->field10;
    args.slot4 = &apForm;
    args.field18 = self->field18;
    args.field20 = self->field20;
    args.field28 = self->field28;
    args.field30 = self->field30;
    BGSTypedKeywordValueArray_9_ForEachKeyword_lambda_9ec0138a((char*)*self->owner + 0x78, &args);
    return result;
}
}   // namespace ns_WorkshopMenu_lambda_0cff1439_operator_call

// @f4 0x140bfade0  shared/misc/Workshop.h:695
namespace ns_WorkshopMenu_lambda_3161e915_operator_call {
struct BGSKeywordForm {
    virtual void f0();
    virtual bool GetFormComponentType(void* a, int b);
};

struct Holder {
    uint8_t pad[0x70];
    BGSKeywordForm sub;
};

struct Item {
    uint8_t pad0[0x40];
    uint32_t value;
    uint16_t id;
};

struct ItemList {
    uint8_t pad0[0x10];
    Item** items;
};

struct Closure {
    Holder** holder;
    uint8_t* flag;
    uint32_t* outValue;
    void* target;
    void** argPtr;
    ItemList** list;
    uint32_t* index;
    uint16_t* counter;
    uint8_t* extra;
};

extern "C" void WorkshopMenu_lambda_f900566a_operator_call(void*, void*, uint16_t, uint16_t, uint32_t, uint8_t);

int WorkshopMenu_lambda_3161e915_operator_call(Closure* self, void* pkeyword)
{
    Holder* h = *self->holder;
    if (h->sub.GetFormComponentType(pkeyword, 0))
    {
        *self->flag = 1;
        *self->outValue = 0;
        uint16_t old = *self->counter;
        *self->counter = (uint16_t)(old + 1);
        Item* item = (*self->list)->items[*self->index];
        WorkshopMenu_lambda_f900566a_operator_call(self->target, *self->argPtr, item->id, old, item->value, *self->extra);
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_WorkshopMenu_lambda_3161e915_operator_call

// @f4 0x140bfaed0  shared/misc/Workshop.h:695
namespace ns_WorkshopMenu_lambda_9ec0138a_operator_call {
typedef uint8_t (*VirtFn)(void*, void*, int);

struct VTable {
    void* pTraits;
    VirtFn slot1;
};

struct Sub {
    VTable* vt;
};

struct Obj {
    uint8_t pad0[0x70];
    Sub sub;
};

struct Elem {
    uint8_t pad0[0x40];
    uint32_t value;
    uint16_t small;
};

struct ElemList {
    uint8_t pad0[0x10];
    Elem** items;
};

struct Context {
    Obj** obj;
    uint8_t* flag;
    uint32_t* index0;
    void* arg18;
    void** arg20;
    ElemList** lists;
    uint32_t* index;
    uint16_t* counter;
    uint8_t* extra;
};

void WorkshopMenu_lambda_433b68d9_operator_call(void*, void*, uint16_t, uint16_t, uint32_t, uint8_t);

int WorkshopMenu_lambda_9ec0138a_operator_call(Context* ctx, void* pkeyword)
{
    Sub* sub = &(*ctx->obj)->sub;
    if (sub->vt->slot1(sub, pkeyword, 0))
    {
        *ctx->flag = 1;
        *ctx->index0 = 0;
        uint16_t old = *ctx->counter;
        *ctx->counter = (uint16_t)(old + 1);
        Elem* elem = (*ctx->lists)->items[*ctx->index];
        WorkshopMenu_lambda_433b68d9_operator_call(ctx->arg18, *ctx->arg20, elem->small, old, elem->value, *ctx->extra);
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_WorkshopMenu_lambda_9ec0138a_operator_call

// @f4 0x140bfaf80  bsmenu/components/BSGFxObject.h:97
namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_16 {
struct Object;

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_16(void* first, Object** result, void* arParam1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = BSGFxShaderFXTarget_ctor_Value_char(memory, first, arParam1);
    *result = object;
    return result;
}
}   // namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_16

// @f4 0x140bfb010  bsmenu/components/BSGFxObject.h:97
namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_17 {
struct Object;

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_17(void* first, Object** result, void* arParam1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = BSGFxShaderFXTarget_ctor_Value_char(memory, first, arParam1);
    *result = object;
    return result;
}
}   // namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_17

// @f4 0x140bfb0a0  bsmenu/components/BSGFxObject.h:97
namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_18 {
struct Object;

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_18(void* first, Object** result, void* arParam1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = BSGFxShaderFXTarget_ctor_Value_char(memory, first, arParam1);
    *result = object;
    return result;
}
}   // namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_18

// @f4 0x140bfb130  bsmenu/components/BSGFxObject.h:97
namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_19 {
struct Object;

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_19(void* first, Object** result, void* arParam1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = BSGFxShaderFXTarget_ctor_Value_char(memory, first, arParam1);
    *result = object;
    return result;
}
}   // namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_19

// @f4 0x140bfb1c0  bsmenu/components/BSGFxObject.h:97
namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_20 {
struct Object;

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_20(void* first, Object** result, void* arParam1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = BSGFxShaderFXTarget_ctor_Value_char(memory, first, arParam1);
    *result = object;
    return result;
}
}   // namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_20

// @f4 0x140bfb250  bsmenu/components/BSGFxObject.h:97
namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_21 {
struct Object;

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_21(void* first, Object** result, void* arParam1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = BSGFxShaderFXTarget_ctor_Value_char(memory, first, arParam1);
    *result = object;
    return result;
}
}   // namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_21

// @f4 0x140bfb2e0  bsmenu/components/BSGFxObject.h:97
namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_22 {
struct Object;

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_22(void* first, Object** result, void* arParam1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = BSGFxShaderFXTarget_ctor_Value_char(memory, first, arParam1);
    *result = object;
    return result;
}
}   // namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_22

// @f4 0x140bfb370  bsmenu/components/BSGFxObject.h:97
namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_23 {
struct Object;

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_23(void* first, Object** result, void* arParam1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = BSGFxShaderFXTarget_ctor_Value_char(memory, first, arParam1);
    *result = object;
    return result;
}
}   // namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_23

// @f4 0x140bfb400  bsmenu/components/BSGFxObject.h:97
namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_24 {
struct Object;

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_24(void* first, Object** result, void* arParam1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = BSGFxShaderFXTarget_ctor_Value_char(memory, first, arParam1);
    *result = object;
    return result;
}
}   // namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_24

// @f4 0x140bfb490  bsmenu/components/BSGFxObject.h:97
namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_33 {
struct Object;

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_33(void* first, Object** result, void* arParam1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = BSGFxShaderFXTarget_ctor_Value_char(memory, first, arParam1);
    *result = object;
    return result;
}
}   // namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_33

// @f4 0x140bfb520  bsmenu/components/BSGFxObject.h:97
namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_34 {
struct Object;

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_34(void* first, Object** result, void* arParam1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = BSGFxShaderFXTarget_ctor_Value_char(memory, first, arParam1);
    *result = object;
    return result;
}
}   // namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_34

// @f4 0x140bfb5b0  bsmenu/components/BSGFxObject.h:97
namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_35 {
struct Object;

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_35(void* first, Object** result, void* arParam1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = BSGFxShaderFXTarget_ctor_Value_char(memory, first, arParam1);
    *result = object;
    return result;
}
}   // namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_35

// @f4 0x140bfb640  bsmenu/components/BSGFxObject.h:97
namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_36 {
struct Object;

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_36(void* first, Object** result, void* arParam1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = BSGFxShaderFXTarget_ctor_Value_char(memory, first, arParam1);
    *result = object;
    return result;
}
}   // namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_36

// @f4 0x140bfb6d0  bsmenu/components/BSGFxObject.h:97
namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_38 {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class BSGFxObject;

// Stand-in for the created object; its constructor is BSGFxShaderFXTarget_ctor_Value_char.
class Created_BSGFxShaderFXTarget_ctor_Value_char
{
public:
    Created_BSGFxShaderFXTarget_ctor_Value_char(BSGFxObject* owner, void* argument) throw();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* memory);

    char data[0xb0];
};

struct Handle
{
    Created_BSGFxShaderFXTarget_ctor_Value_char* object;

    Handle(Created_BSGFxShaderFXTarget_ctor_Value_char* created) : object(created) {}
};

class BSGFxObject
{
public:
    Handle BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_38(void* argument);
};

// Creates the owner's 0xB0-byte object for the argument.
Handle BSGFxObject::BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_38(void* arParam1)
{
    return Handle(new Created_BSGFxShaderFXTarget_ctor_Value_char(this, arParam1));
}
}   // namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_38

// @f4 0x140bfb760  bsmenu/components/BSGFxObject.h:97
namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_50 {
struct Object;

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_50(void* first, Object** result, void* arParam1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = BSGFxShaderFXTarget_ctor_Value_char(memory, first, arParam1);
    *result = object;
    return result;
}
}   // namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_50

// @f4 0x140bfb7f0  bsmenu/components/BSGFxObject.h:97
namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_53 {
struct Object;

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_53(void* first, Object** result, void* arParam1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = BSGFxShaderFXTarget_ctor_Value_char(memory, first, arParam1);
    *result = object;
    return result;
}
}   // namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_53

// @f4 0x140bfb880  bsmenu/components/BSGFxObject.h:97
namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_14 {
struct Object;

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_14(void* first, Object** result, void* arParam1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = BSGFxShaderFXTarget_ctor_Value_char(memory, first, arParam1);
    *result = object;
    return result;
}
}   // namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_14

// @f4 0x140bfb910  bsmenu/components/BSGFxObject.h:97
namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_15 {
struct Object;

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_15(void* first, Object** result, void* arParam1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = BSGFxShaderFXTarget_ctor_Value_char(memory, first, arParam1);
    *result = object;
    return result;
}
}   // namespace ns_BSGFxObject_AcquireMember_BSGFxShaderFXTarget_char_15

// @f4 0x140bfb9a0  bscore/BSTArray.inl:653
namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_Add_float_float_float {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	float f0;
	float f4;
	float f8;
};

unsigned int BSTArray_NiPoint3_BSTArrayHeapAllocator_Add_float_float_float(Object* apThis, float aP0, float aP1, float aP2)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm48(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm48, capacity2, 0xc);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->f0 = aP0;
	v1->f4 = aP1;
	v1->f8 = aP2;
	}
	}
	return r0;
}
}   // namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_Add_float_float_float

// @f4 0x140bfba30  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_WorkshopMenu {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_WorkshopMenu(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_WorkshopMenu

// @f4 0x140bfba90  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_WorkshopMenuItemLoadTask {
// addr: 0x140bfba90
// src: PC_PDB_2019 0x140bfba90
// src: public symbol BSTArray Add of a workshop menu item load task and a point


class WorkshopMenuItemLoadTask;

struct LoadTaskArray : public BSTArrayHeapAllocator
{
    BSTArrayBase base;  // 0x10
};

void BSTArray_ConstructItems_nsInventory3DManager(LoadTaskArray* arr, unsigned int auiIndex, unsigned int auiCount,
                   WorkshopMenuItemLoadTask* aP0, NiPoint3 const& aP1);

unsigned int BSTArray_Add_WorkshopMenuItemLoadTask(LoadTaskArray* arr, WorkshopMenuItemLoadTask* aP0,
                           NiPoint3 aP1)
{
    unsigned int cap = arr->capacity;
    unsigned int index = arr->base.AddUninitialized(
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(arr), cap, 0x18);
    if (index != 0xffffffff)
    {
        NiPoint3 point;
        point.x = aP1.x;
        point.y = aP1.y;
        point.z = aP1.z;
        BSTArray_ConstructItems_nsInventory3DManager(arr, index, 1, aP0, point);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_WorkshopMenuItemLoadTask

// @f4 0x140bfbb40  bscore/bstarrayalg.h:381
namespace ns_AddUnique_NiPointer {
// src: public symbol name, PC_PDB_2019 0x140bfbb40
// addr: 0x140bfbb40

struct NewInventoryMenuItemLoadTask {
    uint8_t pad0[0xD0];
    void* key;
    uint8_t pad1[0x14];
    uint32_t sub;
};

struct Elem {
    NewInventoryMenuItemLoadTask* task;
    float v[3];
};

struct ElemArray {
    Elem* data;
    uint32_t cap;
    uint32_t pad;
    uint32_t size;
};

extern "C" uint32_t BSTArray_Add_nsInventory3DManager_NewInventoryMenuItemLoadTask(ElemArray* arr, const Elem* v);

uint32_t AddUnique_BSTTuple(ElemArray* arArray, const Elem* arValue) {
    uint32_t found = 0xFFFFFFFF;
    uint32_t i = 0;
    while (i < arArray->size) {
        if (found != 0xFFFFFFFF) break;
        NewInventoryMenuItemLoadTask* a = arArray->data[i].task;
        NewInventoryMenuItemLoadTask* b = arValue->task;
        if (a->key == b->key && a->sub == b->sub) found = i;
        ++i;
    }
    uint32_t r = found;
    if (r == 0xFFFFFFFF) r = BSTArray_Add_nsInventory3DManager_NewInventoryMenuItemLoadTask(arArray, arValue);
    return r;
}
}   // namespace ns_AddUnique_NiPointer

// @f4 0x140bfbbe0  bscore/BSTArray.h:614
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BSTArray_ConditionalRemove_nsInventory3DManager {
#define NIPOINT3COPY_SPECIAL_MEMBERS

namespace nsInventory3DManager {
class NewInventoryMenuItemLoadTask {
public:
  virtual ~NewInventoryMenuItemLoadTask();
  char pad8[0x30 - 8];
  long iRefCount;
  char pad34[0xd0 - 0x34];
  void *pModel;
  char padD8[0xe8 - 0xd8];
  unsigned uiCount;
};
}

template <class T> class NiPointer {
public:
  T *pObject;
  ~NiPointer() {
    T *pTask = pObject;
    if (pTask && _InterlockedDecrement(&pTask->iRefCount) == 0)
      delete pTask;
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
};

template <class K, class V> struct BSTTuple {
  K first;
  V second;
};

typedef BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> LoadTaskItem;


template <>
class BSTArray<LoadTaskItem, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  LoadTaskItem *entries() const { return static_cast<LoadTaskItem *>(data); }
  void Remove(unsigned int aiIndex, unsigned int aiHowMany);
};
typedef BSTArray<LoadTaskItem, BSTArrayHeapAllocator> LoadTaskList;

struct LoadTaskIterator {
  LoadTaskItem *entry;
  LoadTaskIterator(LoadTaskList &list, unsigned index) {
    entry = !list.size ? 0 : list.entries() + index;
  }
  LoadTaskIterator(const LoadTaskIterator &other) : entry(other.entry) {}
  ~LoadTaskIterator() {}
  LoadTaskIterator &operator=(const LoadTaskIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const LoadTaskIterator &other) const { return entry != other.entry; }
};

// the comparison lambda passed to Find (no captures)
struct SameTaskLambda {};
extern unsigned Find_lambda_248698bd(const LoadTaskList &arArray, const LoadTaskItem &arValue, unsigned aiStartIndex,
                              const SameTaskLambda &arFunctor);

enum VisitAction { Stop, Continue };

// the removal lambda: captures the new list by reference
struct RemoveStaleTaskLambda {
  LoadTaskList &arNewList;
  VisitAction operator()(LoadTaskItem &arItem, bool &arRemove) const {
    SameTaskLambda sameTask;
    unsigned uiIndex = Find_lambda_248698bd(arNewList, arItem, 0, sameTask);
    if (uiIndex != 0xffffffff && arItem.first && arItem.first->pModel) {
      const LoadTaskItem &arNewItem = arNewList.entries()[uiIndex];
      arItem.first->uiCount = arNewItem.first->uiCount;
      arItem.second = arNewItem.second;
      arRemove = false;
    } else {
      arRemove = true;
    }
    return Continue;
  }
};

// src: PC_PDB_2019 0x140bfbbe0
// BSTArray<BSTTuple<NiPointer<NewInventoryMenuItemLoadTask>,NiPoint3>>::ConditionalRemove<lambda>
void BSTArray_ConditionalRemove_nsInventory3DManager(LoadTaskList *self, const RemoveStaleTaskLambda &aFunctor, bool abRemoveFast) {
  LoadTaskList &list = *self;
  VisitAction action = Continue;
  LoadTaskIterator curr(list, 0u);
  while (curr != LoadTaskIterator(list, list.size) && action == Continue) {
    bool remove;
    action = aFunctor(*curr.entry, remove);
    if (remove) {
      if (abRemoveFast) {
        LoadTaskItem *entries = list.entries();
        unsigned index = static_cast<unsigned>(curr.entry - entries);
        unsigned remaining = list.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        entries[index].~LoadTaskItem();
        list.MoveItems(list.data, index, list.size - moved, moved, sizeof(LoadTaskItem));
        --list.size;
        curr = LoadTaskIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        list.Remove(index, 1);
        curr = LoadTaskIterator(list, index);
      }
    } else {
      ++curr.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_nsInventory3DManager
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140bfbe00  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_DisplayItemModel {
struct BaseLoadedInventoryModel;
extern void BaseLoadedInventoryModel_ctor_WorkshopMenu(BaseLoadedInventoryModel*, const BaseLoadedInventoryModel&) throw();

struct __declspec(align(16)) BaseLoadedInventoryModel {
    unsigned char data[64];
    BaseLoadedInventoryModel(const BaseLoadedInventoryModel& source) { BaseLoadedInventoryModel_ctor_WorkshopMenu(this, source); }
};

struct DisplayItemModel : public BaseLoadedInventoryModel {
    float itemRotation;
    unsigned uniqueIndex;
    unsigned short column, index, row;
};

template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

typedef BSTTuple<DisplayItemModel, TESObjectREFR*> DisplayEntry;
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140bfbe00
void BSTArray<DisplayEntry, BSTArrayHeapAllocator>::ConstructItems<const DisplayEntry&>(unsigned aiStartIndex, unsigned aiCount, const DisplayEntry& aP0) {
    DisplayEntry* next = static_cast<DisplayEntry*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) DisplayEntry(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_DisplayItemModel

// @f4 0x140bfbf50  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_nsInventory3DManager {
namespace nsInventory3DManager {
class NewInventoryMenuItemLoadTask {
public:
    virtual ~NewInventoryMenuItemLoadTask();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long DecRefCount() {
        return _InterlockedDecrement(&refCount);
    }

private:
    unsigned char taskState[0x28];
    long refCount;
};
class WorkshopMenuItemLoadTask : public NewInventoryMenuItemLoadTask {};
}

template <class T> class NiPointer {
public:
    NiPointer(T* task) : ptr(task) {
        if (task)
            task->IncRefCount();
    }
    NiPointer(const NiPointer& other) : ptr(other.ptr) {
        T* task = other.ptr;
        if (task)
            task->IncRefCount();
        ptr = task;
    }

    ~NiPointer() {
        T* task = ptr;
        if (task) {
            const long newRefCount = task->DecRefCount();
            if (newRefCount == 0)
                delete task;
        }
    }

private:
    T* ptr;
};

template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
    BSTTuple(const First& a, const Second& b) : first(a), second(b) {}
};
typedef BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> LoadEntry;

typedef nsInventory3DManager::WorkshopMenuItemLoadTask WorkshopTask;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1);
};

template<> template<>
// src: PC_PDB_2019 0x140bfbf50
void BSTArray<LoadEntry, BSTArrayHeapAllocator>::ConstructItems<WorkshopTask*, NiPoint3>(
    unsigned aiStartIndex, unsigned aiCount, WorkshopTask* aP0, NiPoint3 aP1)
{
    LoadEntry* next = static_cast<LoadEntry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) LoadEntry(aP0, aP1);
}
}   // namespace ns_BSTArray_ConstructItems_nsInventory3DManager

// @f4 0x140bfc030  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_09f6a210 {

class TESBoundObject;
struct BaseLoadedInventoryModel {
    BaseLoadedInventoryModel(const BaseLoadedInventoryModel&);
    ~BaseLoadedInventoryModel();

    TESForm* m_p0;
    TESBoundObject* m_p8;
    NiAVObject* m_p10;
    void* m_p18;
    void* m_p20;
    unsigned int m_u28;
    unsigned int m_u2c;
    unsigned int m_u30;
    unsigned int m_u34;
    unsigned int m_u38;
    unsigned int m_u3c;
};

struct DisplayItemModel : BaseLoadedInventoryModel {
    float fItemRotation;
    unsigned int m_u44;
    unsigned short m_u48;
    unsigned short m_u4a;
    unsigned short m_u4c;
    void* m_p50;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const {
        return ((const T*)data)[index];
    }
};

struct FunctorPlaceholder {};

extern "C" bool WorkshopMenu_lambda_09f6a210_operator_call(const FunctorPlaceholder* arFunctor, DisplayItemModel item, unsigned short arValue);

// src: PC_PDB_2019 0x140bfc110
unsigned int Find_lambda_09f6a210(
    const BSTArray<BSTTuple<DisplayItemModel, TESObjectREFR*>, BSTArrayHeapAllocator>& arArray,
    const unsigned short& arValue,
    unsigned int aiStartIndex,
    const FunctorPlaceholder& arFunctor)
{
    unsigned int result = 0xFFFFFFFFu;
    const unsigned int count = arArray.size;
    for (unsigned int i = aiStartIndex; i < count && result == 0xFFFFFFFFu; ++i) {
        if (WorkshopMenu_lambda_09f6a210_operator_call(&arFunctor, arArray[i].first, arValue)) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_lambda_09f6a210

// @f4 0x140bfc110  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_75145c06 {

class TESBoundObject;
struct BaseLoadedInventoryModel {
    BaseLoadedInventoryModel(const BaseLoadedInventoryModel&);
    ~BaseLoadedInventoryModel();

    TESForm* m_p0;
    TESBoundObject* m_p8;
    NiAVObject* m_p10;
    void* m_p18;
    void* m_p20;
    unsigned int m_u28;
    unsigned int m_u2c;
    unsigned int m_u30;
    unsigned int m_u34;
    unsigned int m_u38;
    unsigned int m_u3c;
};

struct DisplayItemModel : BaseLoadedInventoryModel {
    float fItemRotation;
    unsigned int m_u44;
    unsigned short m_u48;
    unsigned short m_u4a;
    unsigned short m_u4c;
    void* m_p50;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const {
        return ((const T*)data)[index];
    }
};

struct FunctorPlaceholder {};

extern "C" bool WorkshopMenu_lambda_75145c06_operator_call(const FunctorPlaceholder* arFunctor, DisplayItemModel item, unsigned short arValue);

// src: PC_PDB_2019 0x140bfc110
unsigned int Find_lambda_75145c06(
    const BSTArray<BSTTuple<DisplayItemModel, TESObjectREFR*>, BSTArrayHeapAllocator>& arArray,
    const unsigned short& arValue,
    unsigned int aiStartIndex,
    const FunctorPlaceholder& arFunctor)
{
    unsigned int result = 0xFFFFFFFFu;
    const unsigned int count = arArray.size;
    for (unsigned int i = aiStartIndex; i < count && result == 0xFFFFFFFFu; ++i) {
        if (WorkshopMenu_lambda_75145c06_operator_call(&arFunctor, arArray[i].first, arValue)) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_lambda_75145c06

// @f4 0x140bfc1f0  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_248698bd {
// src: PC_PDB_2019 0x140bfc1f0
namespace nsInventory3DManager {
class NewInventoryMenuItemLoadTask {
public:
    char unk30[0x30];
    volatile long uiRefCount;
};
}

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& other)
    {
        T* p = other.m_pObject;
        if (p)
            _InterlockedIncrement(&p->uiRefCount);
        m_pObject = p;
    }
    T* m_pObject;
};


template <class A, class B> struct BSTTuple {
    A First;
    B Second;
};

typedef BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> LoadTaskEntry;

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int auiIndex) const { return ((T*)this->data)[auiIndex]; }
};
typedef BSTArray<LoadTaskEntry, BSTArrayHeapAllocator> LoadTaskArray;

struct LoadTaskMatch { };

extern "C" bool WorkshopMenu_lambda_248698bd_operator_call(const LoadTaskMatch* functor, const LoadTaskEntry* element, const LoadTaskEntry* value);

unsigned int Find_lambda_248698bd(const LoadTaskArray& arArray, const LoadTaskEntry& arValue,
    unsigned int aiStartIndex, const LoadTaskMatch& arFunctor)
{
    unsigned int result = 0xffffffff;
    unsigned int index = aiStartIndex;
    unsigned int size = arArray.size;
    if (index < size)
    {
        for (; index < size && result == 0xffffffff; ++index)
        {
            LoadTaskEntry a = arValue;
            const LoadTaskEntry* __restrict src = &arArray[index];
            LoadTaskEntry b = *src;
            if (WorkshopMenu_lambda_248698bd_operator_call(&arFunctor, &b, &a))
                result = index;
        }
    }
    return result;
}
}   // namespace ns_Find_lambda_248698bd

// @f4 0x140bfc300  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_b7182151 {
struct NewInventoryMenuItemLoadTask
{
    char pad000[0xd0];
    void* owner;                // 0xD0
    char pad0D8[0x14];
    uint32_t slot;              // 0xEC
};

struct Entry
{
    NewInventoryMenuItemLoadTask* object;   // 0x00
    char pad08[0x10];
};

struct EntryArray
{
    Entry* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10
};

int Find_lambda_b7182151(EntryArray* arArray, const Entry* arValue, uint32_t aiStartIndex)
{
    int index = -1;
    uint32_t count = arArray->size;
    for (uint32_t i = aiStartIndex; i < count; ++i)
    {
        if (index != -1)
            break;
        const Entry& entry = arArray->data[i];
        if (entry.object->owner == arValue->object->owner && entry.object->slot == arValue->object->slot)
            index = i;
    }
    return index;
}
}   // namespace ns_Find_lambda_b7182151

// @f4 0x140bfc370  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_DisplayItemModel {
struct Element
{
    uint8_t unknown000[0x60];
};

class Visitor
{
public:
    uint32_t WorkshopMenu_lambda_1292e8de_operator_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_DisplayItemModel(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_DisplayItemModel(Visitor* functor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = functor->WorkshopMenu_lambda_1292e8de_operator_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_DisplayItemModel

// @f4 0x140bfc3e0  bscore/BSTArray.h:700
namespace ns_BSTArray_BGSPerk_BSScrapArrayAllocator_ForEach_lambda_2aeb1de8 {
class Item;

class ItemVisitor
{
public:
    uint32_t WorkshopMenu_lambda_2aeb1de8_operator_call(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_BGSPerk_BSScrapArrayAllocator_ForEach_lambda_2aeb1de8(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_BGSPerk_BSScrapArrayAllocator_ForEach_lambda_2aeb1de8(ItemVisitor* functor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = functor->WorkshopMenu_lambda_2aeb1de8_operator_call(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSPerk_BSScrapArrayAllocator_ForEach_lambda_2aeb1de8

// @f4 0x140bfc450  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_nsInventory3DManager {
struct LoadTask
{
    uint8_t pad00[0xD0];
    uint64_t keyPtr;
    uint8_t padD8[0x14];
    uint32_t keyId;
};

struct TupleItem
{
    LoadTask* task;
    float x;
    float y;
    float z;
    uint32_t pad14;
    bool operator==(const TupleItem& rhs) const { return task->keyPtr == rhs.task->keyPtr && task->keyId == rhs.task->keyId; }
};

struct TupleArray;
uint32_t BSTArray_Add_nsInventory3DManager_NewInventoryMenuItemLoadTask(TupleArray* arr, const TupleItem& item);

struct WorkshopMenu;

struct AddTaskFunctor
{
    WorkshopMenu* mgr;
};

struct TupleArray
{
    TupleItem* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
    uint32_t pad14;

    TupleItem* begin() { return (size == 0) ? 0 : data; }
    TupleItem* end() { return (size == 0) ? 0 : (data + size); }

    uint32_t BSTArray_ForEach_nsInventory3DManager(const AddTaskFunctor& functor);
};

struct WorkshopMenu
{
    uint8_t pad00[0x2F0];
    TupleArray spLoadTaskA;
};

uint32_t TupleArray::BSTArray_ForEach_nsInventory3DManager(const AddTaskFunctor& functor)
{
    TupleItem* it = begin();
    TupleItem* endIt = end();
    for (; it != endIt; ++it)
    {
        TupleArray& tasks = functor.mgr->spLoadTaskA;
        uint32_t found = 0xFFFFFFFF;
        for (uint32_t i = 0; i < tasks.size && found == 0xFFFFFFFF; ++i)
        {
            if (tasks.data[i] == *it)
            {
                found = i;
            }
        }
        if (found == 0xFFFFFFFF)
        {
            BSTArray_Add_nsInventory3DManager_NewInventoryMenuItemLoadTask(&tasks, *it);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_nsInventory3DManager

// @f4 0x140bfc540  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_039ecf35 {

struct WorkshopMenuNode {
    uint8_t unknown00[0x40];
    uint32_t uiUniqueID;
    uint16_t uiRow;
    uint16_t uiColumn;
};

struct WorkshopLambda {
    void* field_0;
    WorkshopMenuNode** field_8;
    uint8_t* field_10;
    uint16_t* field_18;
};

struct FormArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TESDataHandler {
    uint8_t unknown00[0x68];
    FormArray formArrays[1];
    void ForEachFormOfType(ENUM_FORM_ID aeType, WorkshopLambda const& arFunc);
};

bool Workshop_GetIsWireArt(void* object);
void WorkshopMenu_lambda_f900566a_operator_call(void* a1, void* item, uint16_t a3, uint32_t a4, uint32_t a5, uint8_t a6);

// src: PC_PDB_2019 0x140bfc540
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, WorkshopLambda const& arFunc)
{
    FormArray& array = formArrays[static_cast<int32_t>(aeType)];
    void** current = array.base.size == 0 ? nullptr : static_cast<void**>(array.allocator.data);
    void** end = array.base.size == 0 ? nullptr : static_cast<void**>(array.allocator.data) + array.base.size;
    for (; current != end; ++current) {
        void* form = *current;
        if (form && Workshop_GetIsWireArt(form)) {
            WorkshopMenuNode* extra = *arFunc.field_8;
            uint8_t flag = *arFunc.field_10;
            uint32_t value = extra->uiUniqueID;
            uint16_t field44 = extra->uiRow;
            uint16_t field46 = extra->uiColumn;
            WorkshopMenu_lambda_f900566a_operator_call(arFunc.field_0, form, field44, field46, value, flag);
            ++*arFunc.field_18;
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_039ecf35

// @f4 0x140bfc5f0  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_0cff1439 {
enum ENUM_FORM_ID : int;

class TESFile;




template <unsigned int N>
struct BGSTypedKeywordValueArray
{
    unsigned short* pKeywordIndices;
    unsigned int uiCount;
};

class TESFormWithKeywords : public TESForm
{
public:
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint64_t uiUnknown40;
    uint64_t uiUnknown48;
    uint64_t uiUnknown50;
    uint64_t uiUnknown58;
    uint64_t uiUnknown60;
    uint64_t uiUnknown68;
    uint64_t uiUnknown70;
    BGSTypedKeywordValueArray<9> kKeywords;
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

struct lambda_9ec0138a123946a8c9f928cd1dd9ad59
{
    TESForm*& rpForm;
    bool& rbFound;
    int& reResult;
    void* pCapture18;
    TESForm*& rpForm2;
    void* pCapture28;
    void* pCapture30;
    void* pCapture38;
    void* pCapture40;
};

extern "C" void BGSTypedKeywordValueArray_9_ForEachKeyword_lambda_9ec0138a(const BGSTypedKeywordValueArray<9>* apKeywords, const lambda_9ec0138a123946a8c9f928cd1dd9ad59* arFunc);

struct lambda_0cff143973844d3e1b05509b97adb27c
{
    TESFormWithKeywords*& rpOwner;
    bool& rbFound;
    void* pCapture10;
    void* pCapture18;
    void* pCapture20;
    void* pCapture28;
    void* pCapture30;

    int operator()(TESForm* apForm) const
    {
        TESForm* pForm2 = apForm;
        TESForm* pForm = apForm;
        int eResult = 1;
        lambda_9ec0138a123946a8c9f928cd1dd9ad59 kInner = { pForm, rbFound, eResult, pCapture10, pForm2, pCapture18, pCapture20, pCapture28, pCapture30 };
        BGSTypedKeywordValueArray_9_ForEachKeyword_lambda_9ec0138a(&rpOwner->kKeywords, &kInner);
        return eResult;
    }
};

class TESDataHandler
{
public:
    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, const Functor& arFunc);

    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint64_t uiUnknown40;
    uint64_t uiUnknown48;
    uint64_t uiUnknown50;
    uint64_t uiUnknown58;
    void* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
};

template <class Functor>
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, const Functor& arFunc)
{
    BSTArray<TESForm*>& forms = pFormArrayA[aeType];
    BSTArray<TESForm*>::iterator it = forms.begin();
    BSTArray<TESForm*>::iterator end = forms.end();
    for (; it != end; ++it) {
        if (*it && !arFunc(*it))
            break;
    }
}

template void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID, const lambda_0cff143973844d3e1b05509b97adb27c&);
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_0cff1439

// @f4 0x140bfc6f0  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_0ff4a838 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int WorkshopMenu_lambda_0ff4a838_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && WorkshopMenu_lambda_0ff4a838_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_0ff4a838

// @f4 0x140bfc760  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_15081e6c {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int WorkshopMenu_lambda_15081e6c_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && WorkshopMenu_lambda_15081e6c_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_15081e6c

// @f4 0x140bfc7d0  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_364e9d12 {
enum ENUM_FORM_ID : int;

class TESFile;



template <unsigned int N>
struct BGSTypedKeywordValueArray
{
    unsigned short* pKeywordIndices;
    unsigned int uiCount;
};

class TESFormWithKeywords : public TESForm
{
public:
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint64_t uiUnknown40;
    uint64_t uiUnknown48;
    uint64_t uiUnknown50;
    uint64_t uiUnknown58;
    uint64_t uiUnknown60;
    uint64_t uiUnknown68;
    uint64_t uiUnknown70;
    BGSTypedKeywordValueArray<9> kKeywords;
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

struct lambda_3161e9153230e07aef0cc4c16c6d3c65
{
    TESForm*& rpForm;
    bool& rbFound;
    int& reResult;
    void* pCapture18;
    TESForm*& rpForm2;
    void* pCapture28;
    void* pCapture30;
    void* pCapture38;
    void* pCapture40;
};

extern "C" void BGSTypedKeywordValueArray_9_ForEachKeyword_lambda_3161e915(void* apKeywords, const lambda_3161e9153230e07aef0cc4c16c6d3c65& arFunc);

struct lambda_364e9d120db458f83811d7eccd6fed47
{
    TESFormWithKeywords*& rpOwner;
    bool& rbFound;
    void* pCapture10;
    void* pCapture18;
    void* pCapture20;
    void* pCapture28;
    void* pCapture30;

    int operator()(TESForm* apForm) const
    {
        TESForm* pForm2 = apForm;
        int eResult = 1;
        TESForm* pForm = apForm;
        lambda_3161e9153230e07aef0cc4c16c6d3c65 kInner = { pForm, rbFound, eResult, pCapture10, pForm2, pCapture18, pCapture20, pCapture28, pCapture30 };
        BGSTypedKeywordValueArray_9_ForEachKeyword_lambda_3161e915(&rpOwner->kKeywords, kInner);
        return eResult;
    }
};

class TESDataHandler
{
public:
    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, const Functor& arFunc);

    char pad[0x60];
    void* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
};

// src: PC_PDB_2019 0x140bfc7d0
template <class Functor>
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, const Functor& arFunc)
{
    BSTArray<TESForm*>& forms = pFormArrayA[aeType];
    BSTArray<TESForm*>::iterator it = forms.begin();
    BSTArray<TESForm*>::iterator end = forms.end();
    for (; it != end; ++it) {
        if (*it && !arFunc(*it))
            break;
    }
}

template void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID, const lambda_364e9d120db458f83811d7eccd6fed47&);
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_364e9d12

// @f4 0x140bfc8d0  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_6041d409 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int WorkshopMenu_lambda_6041d409_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && WorkshopMenu_lambda_6041d409_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_6041d409

// @f4 0x140bfc940  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_6287f404 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int WorkshopMenu_lambda_6287f404_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && WorkshopMenu_lambda_6287f404_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_6287f404

// @f4 0x140bfc9b0  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_9d17101f {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int WorkshopMenu_lambda_9d17101f_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && WorkshopMenu_lambda_9d17101f_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_9d17101f

// @f4 0x140bfca20  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_bd00ecd3 {

struct WorkshopMenuNode
{
    uint8_t pad0[0x40];
    uint32_t uiUniqueID;
    uint16_t uiRow;
    uint16_t uiColumn;
};

struct Lambda
{
    void* m0;
    WorkshopMenuNode** m8;
    uint8_t* m10;
    uint16_t* m18;
};

class FormArray
{
public:
    bool empty() const { return count == 0; }
    TESForm** begin() const { return empty() ? 0 : entries; }
    TESForm** end() const { return empty() ? 0 : entries + count; }

    TESForm** entries;
    void* pad08;
    uint32_t count;
    uint32_t pad14;
};

unsigned char Workshop_GetIsWireArt(void*);
void WorkshopMenu_lambda_433b68d9_operator_call(void*, void*, uint16_t, uint16_t, uint32_t, uint8_t);

class TESDataHandler
{
public:
    void ForEachFormOfType(int aeType, Lambda& arFunc);

    uint8_t pad[0x68];
    FormArray pFormArrayA[3816];
};

void TESDataHandler::ForEachFormOfType(int aeType, Lambda& arFunc)
{
    for (TESForm* form : pFormArrayA[aeType])
    {
        if (form != 0 && Workshop_GetIsWireArt(form) != 0)
        {
            WorkshopMenuNode* item = *arFunc.m8;
            WorkshopMenu_lambda_433b68d9_operator_call(arFunc.m0, form, item->uiRow, item->uiColumn, item->uiUniqueID, *arFunc.m10);
            ++*arFunc.m18;
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_bd00ecd3

// @f4 0x140bfcad0  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_d1ab9ddc {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int WorkshopMenu_lambda_d1ab9ddc_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && WorkshopMenu_lambda_d1ab9ddc_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_d1ab9ddc

// @f4 0x140bfcb40  shared/formcomponents/BGSKeywordForm.h:81
namespace ns_BGSKeywordForm_ForEachKeyword_lambda_000af948 {
struct Subobject
{
    virtual void unk00() {}
    virtual bool GetFormComponentType(void* item, int flags) { return false; }
};

struct Middle
{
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    Subobject sub;
};

struct Holder
{
    Middle* middle;
};

struct Element
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t dword40;
    uint16_t word44;
    uint16_t word46;
};

struct Table
{
    uint64_t unk00;
    uint64_t unk08;
    Element** entries;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t dword40;
};

struct Wrapper
{
    Table* table;
};

struct Context
{
    Holder* holder;
    uint8_t* flag;
    void* target;
    void** source;
    Wrapper* wrapper;
    uint32_t* otherIndex;
    uint8_t* byteArg;
    uint16_t* counter;
    uint16_t* wordArg;
    uint8_t* changed;
    uint32_t* continueFlag;
};

struct BGSKeywordForm
{
    virtual void unk00() = 0;
    virtual void GetFormComponentType() = 0;
    virtual void InitializeDataComponent() = 0;
    virtual void ClearDataComponent() = 0;
    virtual void InitComponent() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void* GetDefaultKeyword() = 0;
    uint64_t reserved;
    Element** pKeywordsA;
    uint32_t uiNumKeywords;
};

void WorkshopMenu_lambda_433b68d9_operator_call(void* arg1, void* arg2, uint16_t arg3, uint16_t arg4, uint32_t arg5, uint8_t arg6);
void WorkshopMenu_lambda_000af948_operator_call(void* context, void* item);

void BGSKeywordForm_ForEachKeyword_lambda_000af948(BGSKeywordForm* container, Context* arFunc)
{
    for (uint32_t index = 0; index < container->uiNumKeywords; )
    {
        Element* item = container->pKeywordsA[index];
        if (arFunc->holder->middle->sub.GetFormComponentType(item, 0))
        {
            if (*arFunc->flag != 0)
            {
                uint32_t otherIndex = *arFunc->otherIndex;
                Table* table = arFunc->wrapper->table;
                Element* other = table->entries[otherIndex];
                uint8_t arg6 = *arFunc->byteArg;
                uint16_t arg4 = other->word46;
                uint16_t arg3 = other->word44;
                void* arg2 = *arFunc->source;
                WorkshopMenu_lambda_433b68d9_operator_call(arFunc->target, arg2, arg3, arg4, other->dword40, arg6);
                ++*arFunc->counter;
            }
            else
            {
                uint16_t oldCount = (*arFunc->counter)++;
                Table* table = arFunc->wrapper->table;
                uint8_t arg6 = *arFunc->byteArg;
                uint16_t arg3 = *arFunc->wordArg;
                void* arg1 = arFunc->target;
                void* arg2 = *arFunc->source;
                WorkshopMenu_lambda_433b68d9_operator_call(arg1, arg2, arg3, oldCount, table->dword40, arg6);
            }
            *arFunc->changed = 1;
            *arFunc->continueFlag = 0;
        }
        if (*arFunc->continueFlag != 1)
            index = container->uiNumKeywords;
        ++index;
    }
    void* next = container->GetDefaultKeyword();
    if (next != 0)
        WorkshopMenu_lambda_000af948_operator_call(arFunc, next);
}
}   // namespace ns_BGSKeywordForm_ForEachKeyword_lambda_000af948

// @f4 0x140bfcc80  shared/tesforms/character/BGSKeyword.h:463
namespace ns_BGSTypedKeywordValueArray_9_ForEachKeyword_lambda_3161e915 {
// src: PC_PDB_2019 0x140bfcc80

class BGSKeyword {
public:
    enum KeywordType {
        kKeywordTypeNone = 0
    };
    static BGSKeyword* GetTypedKeywordByIndex(KeywordType type, unsigned short index);
};

class BGSKeywordForm {
public:
    virtual void Unused();
    virtual bool Visit(BGSKeyword* keyword, unsigned int flags);
};

class CapturedTarget {
public:
    char m_pad[0x70];
    BGSKeywordForm m_visitor;
};

class CapturedRoot {
public:
    CapturedTarget* m_target;
};

class ElementData {
public:
    char m_pad[0x40];
    unsigned int m_index;
    unsigned short m_type;
};

class ElementStore {
public:
    char m_pad[0x10];
    ElementData** m_items;
};

class ElementOwner {
public:
    ElementStore* m_store;
};

typedef unsigned short KeywordValue;

class KeywordArray {
public:
    KeywordValue* pArray;
    unsigned int uiSize;
};

class KeywordCallback {
public:
    CapturedRoot* m_root;
    bool* m_flag;
    int* m_zero;
    void* m_self;
    void** m_owner;
    ElementOwner* m_elements;
    unsigned int* m_position;
    unsigned short* m_counter;
    unsigned char* m_value;
};

extern void WorkshopMenu_lambda_f900566a_operator_call(void* self, void* owner, unsigned short type, unsigned short sequence,
    unsigned int index, unsigned char value);

void BGSTypedKeywordValueArray_9_ForEachKeyword_lambda_3161e915(KeywordArray const* self, KeywordCallback const& aFunc) {
    for (unsigned int i = 0; i < self->uiSize; ++i) {
        BGSKeyword* keyword = BGSKeyword::GetTypedKeywordByIndex(static_cast<BGSKeyword::KeywordType>(9),
            self->pArray[i]);
        if (aFunc.m_root->m_target->m_visitor.Visit(keyword, 0)) {
            *aFunc.m_flag = true;
            *aFunc.m_zero = 0;
            unsigned short oldCounter = (*aFunc.m_counter)++;
            unsigned int position = *aFunc.m_position;
            ElementData* data = aFunc.m_elements->m_store->m_items[position];
            WorkshopMenu_lambda_f900566a_operator_call(aFunc.m_self, *aFunc.m_owner, data->m_type, oldCounter, data->m_index,
                *aFunc.m_value);
            return;
        }
    }
}
}   // namespace ns_BGSTypedKeywordValueArray_9_ForEachKeyword_lambda_3161e915

// @f4 0x140bfcd50  shared/tesforms/character/BGSKeyword.h:463
namespace ns_BGSTypedKeywordValueArray_9_ForEachKeyword_lambda_9ec0138a {
struct BGSKeywordForm
{
    virtual void v00();
    virtual bool Matches(void* key, int flags);     // 0x08
};

struct BGSArtObject
{
    char pad00[0x70];
    BGSKeywordForm matcher;                      // 0x70
};

struct Entry
{
    char pad00[0x40];
    uint32_t valueA;                                // 0x40
    uint16_t valueB;                                // 0x44
};

struct WorkshopMenuNode
{
    char pad00[0x10];
    Entry** ChildA_pBuffer;                      // 0x10
};

struct Context
{
    BGSArtObject** owner;                        // 0x00
    bool* found;                                    // 0x08
    int* result;                                    // 0x10
    void* sink;                                     // 0x18
    void** argument;                                // 0x20
    WorkshopMenuNode** table;                        // 0x28
    uint32_t* index;                                // 0x30
    uint16_t* counter;                              // 0x38
    uint8_t* extra;                                 // 0x40
};

struct Array
{
    uint16_t* data;
    uint32_t size;
};

void* BGSKeyword_GetTypedKeywordByIndex(int kind, uint32_t id);
void WorkshopMenu_lambda_433b68d9_operator_call(void* sink, void* argument, uint32_t b, uint32_t c, uint32_t a, uint8_t extra);

void BGSTypedKeywordValueArray_9_ForEachKeyword_lambda_9ec0138a(Array* array, Context* aFunc)
{
    for (uint32_t i = 0; i < array->size; ++i)
    {
        void* key = BGSKeyword_GetTypedKeywordByIndex(9, array->data[i]);
        if ((*aFunc->owner)->matcher.Matches(key, 0))
        {
            *aFunc->found = true;
            *aFunc->result = 0;
            uint32_t order = *aFunc->counter; *aFunc->counter = (uint16_t)(order + 1);
            Entry* entry = (*aFunc->table)->ChildA_pBuffer[*aFunc->index];
            WorkshopMenu_lambda_433b68d9_operator_call(aFunc->sink, *aFunc->argument, entry->valueB, order, entry->valueA, *aFunc->extra);
            return;
        }
    }
}
}   // namespace ns_BGSTypedKeywordValueArray_9_ForEachKeyword_lambda_9ec0138a

// @f4 0x140bfce20  shared/formcomponents/BGSKeywordForm.h:81
namespace ns_BGSKeywordForm_ForEachKeyword_lambda_e9665da7 {
struct SubObject
{
    virtual void unk00(void* item, uint32_t flags);
    virtual bool GetFormComponentType(void* item, uint32_t flags);
};

struct BGSArtObject
{
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk68;
    SubObject subObject;
};

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t field40;
    uint16_t field44;
    uint16_t field46;
};

struct WorkshopMenuNode
{
    uint64_t pFilterKeyword;
    uint64_t pParent;
    Object** ChildA_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t pRecipe;
    uint64_t pSourceFormListRecipe;
    uint64_t pForm;
    uint32_t uiUniqueID;
};

struct BGSKeywordForm
{
    virtual void unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk28();
    virtual void unk30();
    virtual void* GetDefaultKeyword();
    uint64_t opaque08;
    void** pKeywordsA;
    uint32_t uiNumKeywords;
};

struct Context
{
    BGSArtObject** wrapperPtr;
    uint8_t* flag;
    void* ptr10;
    void** ptr18;
    WorkshopMenuNode** containerPtr;
    uint32_t* indexPtr;
    uint8_t* bytePtr;
    uint16_t* counterPtr;
    uint16_t* ptr40;
    uint8_t* flag48Ptr;
    uint32_t* flag50Ptr;
};

void WorkshopMenu_lambda_f900566a_operator_call(void* a, void* b, uint16_t c, uint16_t d, uint32_t e, uint8_t f);
void WorkshopMenu_lambda_e9665da7_operator_call(void* a, void* b);

void BGSKeywordForm_ForEachKeyword_lambda_e9665da7(BGSKeywordForm* owner, Context* arFunc)
{
    for (uint32_t index = 0; index < owner->uiNumKeywords; ++index)
    {
        void* item = owner->pKeywordsA[index];
        BGSArtObject* wrapper = *arFunc->wrapperPtr;
        if (wrapper->subObject.GetFormComponentType(item, 0))
        {
            if (*arFunc->flag)
            {
                Object* entry = (*arFunc->containerPtr)->ChildA_pBuffer[*arFunc->indexPtr];
                WorkshopMenu_lambda_f900566a_operator_call(arFunc->ptr10, *arFunc->ptr18, entry->field44, entry->field46, entry->field40, *arFunc->bytePtr);
                ++*arFunc->counterPtr;
            }
            else
            {
                uint16_t oldCount = *arFunc->counterPtr;
                *arFunc->counterPtr = oldCount + 1;
                WorkshopMenu_lambda_f900566a_operator_call(arFunc->ptr10, *arFunc->ptr18, *arFunc->ptr40, oldCount, (*arFunc->containerPtr)->uiUniqueID, *arFunc->bytePtr);
            }
            *arFunc->flag48Ptr = 1;
            *arFunc->flag50Ptr = 0;
        }
        if (*arFunc->flag50Ptr != 1)
            index = owner->uiNumKeywords;
    }
    void* result = owner->GetDefaultKeyword();
    if (result)
        WorkshopMenu_lambda_e9665da7_operator_call(arFunc, result);
}
}   // namespace ns_BGSKeywordForm_ForEachKeyword_lambda_e9665da7

// @f4 0x140bfcf60  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_5eb2d4b7 {
extern "C" int WorkshopMenu_lambda_5eb2d4b7_operator_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_lambda_5eb2d4b7(void* arFunc, Arr* apPairs) {
    if (!apPairs) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = apPairs->size;
    if (n) {
        begin = apPairs->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!WorkshopMenu_lambda_5eb2d4b7_operator_call(arFunc, it->first, it->second)) break;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_5eb2d4b7

// @f4 0x140bfcfd0  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_7802e7d6 {
extern "C" int WorkshopMenu_lambda_7802e7d6_operator_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_lambda_7802e7d6(void* arFunc, Arr* apPairs) {
    if (!apPairs) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = apPairs->size;
    if (n) {
        begin = apPairs->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!WorkshopMenu_lambda_7802e7d6_operator_call(arFunc, it->first, it->second)) break;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_7802e7d6

// @f4 0x140bfd040  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_bce7471d {
extern "C" int WorkshopMenu_lambda_bce7471d_operator_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_lambda_bce7471d(void* arFunc, Arr* apPairs) {
    if (!apPairs) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = apPairs->size;
    if (n) {
        begin = apPairs->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!WorkshopMenu_lambda_bce7471d_operator_call(arFunc, it->first, it->second)) break;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_bce7471d

// @f4 0x140bfd320  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_88470b57 {
// src: reasoned from the reference count and queued load state.
struct ModelResource {
    const void* vtable;
    uint32_t referenceCount;
    volatile uint32_t state;

    bool IsQueued() const
    {
        return IsQueued(state);
    }

    static bool IsQueued(uint32_t state)
    {
        const uint32_t loadState = state & 0x70000000;
        return loadState == 0x10000000 || loadState == 0x20000000;
    }
};

// src: PC_PDB_2019 0x1402e5f40
struct BSQueuedResourceCollectionBase {
    std::aligned_storage<0x78, 8>::type queuedTaskState;
    volatile uint32_t busyCount;
    uint32_t bucketCount;
    void* buckets;
};

// src: PC_PDB_2019 0x1402e5f40
struct BSQueuedResourceCollection : BSQueuedResourceCollectionBase {
    struct HandleEntry {
        ModelResource* resource;
        uint64_t key;
        uint32_t next;
        uint32_t generation;
    };

    struct HandleArray {
        uint32_t capacity;
        union {
            HandleEntry* allocatedEntries;
            HandleEntry inlineEntry;
        };
        BSTArrayBase count;

        HandleEntry* Entries()
        {
            return capacity & 0x80000000 ? &inlineEntry : allocatedEntries;
        }
    } HandlesA;
    uint32_t BusyList;

    uint32_t ProcessBusyHandles();
};

// src: PC_PDB_2019 0x1402e5f40
struct CArgs {
    CArgs(void* output, bool read, bool wait, bool cache, bool write, bool track)
        : result(output)
    {
        if (read) {
            this->read = true;
        } else {
            this->read = false;
        }
        if (wait) {
            this->wait = true;
        } else {
            this->wait = false;
        }
        if (cache) {
            cachePolicy = 3;
        } else {
            cachePolicy = 0;
        }
        if (write) {
            this->write = true;
        } else {
            this->write = false;
        }
        if (track) {
            this->track = true;
        } else {
            this->track = false;
        }
    }

    void* result;
    bool read : 1;
    bool wait : 1;
    uint8_t cachePolicy : 2;
    bool write : 1;
    bool track : 1;
};

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

// The options precede the string in the queue arguments.
struct LoadArguments : CArgs {
    LoadArguments() : CArgs(NULL, true, false, true, false, true) {}

    BSFixedString name;
};

struct ModelLoadQueue;

extern "C" ModelResource* BSResource_Streamer_PopMatchingEntry_NiNode(void* streamer, const ModelResource* resource, LoadArguments& args);
extern "C" bool BSResource_EntryDBBase_LoadEntryFromQueue_BSModelDB(ModelLoadQueue* database, ModelResource* resource, const LoadArguments& args,
                            bool background);

// src: reasoned from the database and streamer calls.
struct ModelLoadQueue {
    __forceinline uint32_t LoadIfQueued(ModelResource* resource)
    {
        const uint32_t state = resource->state;
        if (ModelResource::IsQueued(state)) {
            {
                LoadArguments args;
                if (BSResource_Streamer_PopMatchingEntry_NiNode(&streamer, resource, args)) {
                    BSResource_EntryDBBase_LoadEntryFromQueue_BSModelDB(this, resource, args, false);
                }
            }
            return resource->state;
        }
        return state;
    }

    std::aligned_storage<0x100, 8>::type queueState;
    std::aligned_storage<0x100, 8>::type streamer;
};

// src: reasoned from the database and streamer calls.
struct ModelDatabase {
    std::aligned_storage<0x100, 8>::type registry;
    ModelLoadQueue entryDatabase;
};

extern "C" ModelDatabase* BSTSingletonSDMBase_pinstanceS_BSModelDB;

// src: PC_PDB_2019 0x1402e5f40
uint32_t BSQueuedResourceCollection::ProcessBusyHandles()
{
    uint32_t index = BusyList;
    if (index != UINT32_MAX) {
        do {
            ModelResource* resource = HandlesA.Entries()[index].resource;
            if (resource && resource->IsQueued()) {
                resource = HandlesA.Entries()[index].resource;
                ModelDatabase* database = BSTSingletonSDMBase_pinstanceS_BSModelDB;
                database->entryDatabase.LoadIfQueued(resource);
            }
            index = BusyList = HandlesA.Entries()[index].next;
            --busyCount;
        } while (index != UINT32_MAX);
    }
    return busyCount;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_88470b57

// @f4 0x140bfd490  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_a19fbef3 {
struct ResourceEntry {
    uint32_t pad00[3];
    volatile uint32_t uiFlags;
};

struct HandleEntry {
    ResourceEntry* pEntry;
    uint64_t uiTimestamp;
    uint32_t uiNext;
    uint32_t pad14;
};

struct SmallArray {
    uint32_t uiFlags;
    uint32_t pad04;
    union {
        HandleEntry* pHeap;
        HandleEntry Local[1];
    };
    uint32_t uiSize;
    uint32_t pad24;

    HandleEntry* Data() {
        return (uiFlags & 0x80000000u) ? Local : pHeap;
    }
};

struct RescheduleFunctor {
    uint32_t uiPriority;
};

extern "C" {
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apStreamer, ResourceEntry* apEntry, uint32_t auiPriority);
}

class BSQueuedResourceCollection {
public:
    uint8_t pad00[0x78];
    uint32_t uiBusyCount;
    uint8_t pad7C[0x0C];
    SmallArray HandlesA;
    uint32_t BusyList;

    uint32_t ProcessBusyHandles(const RescheduleFunctor& aFunctor);
};

// Processes busy resource handles, rescheduling active entries and unlinking completed ones.
// src: PC_PDB_2019 0x140bfd490
uint32_t BSQueuedResourceCollection::ProcessBusyHandles(const RescheduleFunctor& aFunctor) {
    uint32_t* pCur = &BusyList;
    uint32_t idx = *pCur;
    while (idx != 0xFFFFFFFFu) {
        ResourceEntry* pEntry = HandlesA.Data()[idx].pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiFlags & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                ResourceEntry* pResched = HandlesA.Data()[idx].pEntry;
                if (pResched) {
                    BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, pResched, aFunctor.uiPriority);
                }
                pCur = &HandlesA.Data()[idx].uiNext;
                idx = *pCur;
                continue;
            }
        }
        *pCur = HandlesA.Data()[idx].uiNext;
        --uiBusyCount;
        idx = *pCur;
    }
    return uiBusyCount;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_a19fbef3

// @f4 0x140bfd5b0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_aedd03bc {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int WorkshopMenu_lambda_aedd03bc_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_aedd03bc(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = WorkshopMenu_lambda_aedd03bc_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_aedd03bc(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_aedd03bc

// @f4 0x140bfe160  bsmenu/components/BSGFxObject.h:85
namespace ns_BSGFxObject_make_unique_ptr_WorkshopMenu {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class FXWorkshopMenu
{
public:
    FXWorkshopMenu(void* arg) throw();
    virtual ~FXWorkshopMenu() throw();
    char body[0x1e8 - 8];
};

struct OwnedPtr
{
    FXWorkshopMenu* p;

    explicit OwnedPtr(FXWorkshopMenu* object) throw() : p(object) {}
    ~OwnedPtr() throw() { if (p) delete p; }
    OwnedPtr& operator=(OwnedPtr& other) throw()
    {
        if (this != &other)
        {
            if (other.p != p)
            {
                if (p) delete p;
                p = other.p;
            }
            other.p = 0;
        }
        return *this;
    }
};

void BSGFxObject_make_unique_ptr_WorkshopMenu(OwnedPtr* dst, void* arParam1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x1e8, 0, false);
    OwnedPtr made(memory ? new (memory) FXWorkshopMenu(arParam1) : 0);
    *dst = made;
}
}   // namespace ns_BSGFxObject_make_unique_ptr_WorkshopMenu

// @f4 0x140bfe210  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BGSPerk_ctor {
extern void BSTArrayBase_ctor(void*);

// Record whose tail storage is handed to the allocator.
struct Rec {
    void* unk00;        // +0x00
    void* unk08;        // +0x08
    uint32_t unk10;     // +0x10
    uint32_t unk14;     // +0x14
    char slot18[1];     // +0x18, storage handed to the allocator
};

Rec* BSScrapArray_BGSPerk_ctor(Rec* rec)
{
    rec->unk00 = 0;
    rec->unk08 = 0;
    rec->unk10 = 0;
    BSTArrayBase_ctor(rec->slot18);
    return rec;
}
}   // namespace ns_BSScrapArray_BGSPerk_ctor

// @f4 0x140bfe240  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSPerk_BSScrapArrayAllocator_ctor {
extern void BSTArrayBase_ctor(void*);

// Record whose tail storage is handed to the allocator.
struct Rec {
    void* unk00;        // +0x00
    void* unk08;        // +0x08
    uint32_t unk10;     // +0x10
    uint32_t unk14;     // +0x14
    char slot18[1];     // +0x18, storage handed to the allocator
};

Rec* BSTArray_BGSPerk_BSScrapArrayAllocator_ctor(Rec* rec)
{
    rec->unk00 = 0;
    rec->unk08 = 0;
    rec->unk10 = 0;
    BSTArrayBase_ctor(rec->slot18);
    return rec;
}
}   // namespace ns_BSTArray_BGSPerk_BSScrapArrayAllocator_ctor

// @f4 0x140bfe270  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_DisplayItemModel {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor60ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, aiReserveSize, 0x60);
    return fields;
}
}   // namespace ns_BSTArray_ctor_DisplayItemModel

// @f4 0x140bfe2d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_nsInventory3DManager {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_nsInventory3DManager(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_nsInventory3DManager

// @f4 0x140bfe3b0  bssystem/BSTSmartPointer.h:126
namespace ns_BSTSmartPointer_ctor_WorkshopMenu {
uint8_t TESForm_IsCreated(char*);
void BGSCreatedObjectManager_IncrementRef(char*, char*);
extern char* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTSmartPointer_ctor_WorkshopMenu(char* self, char* aRhs)
{
    char* value1 = *reinterpret_cast<char**>(aRhs);
    *reinterpret_cast<char**>(self) = value1;
    char* value2 = *reinterpret_cast<char**>(aRhs);
    if (value2 != 0) {
        uint8_t result3 = TESForm_IsCreated(value2);
        if (result3 != 0) {
            uint8_t value4 = *((value2 + 0x1A));
            if (value4 == 0x30) {
                char* value5 = BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
                BGSCreatedObjectManager_IncrementRef(value5, value2);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_ctor_WorkshopMenu

// @f4 0x140bfe410  bscore/bsttuple.h:31
namespace ns_BSTTuple_DisplayItemModel_TESObjectREFR_ctor_WorkshopMenu {
void BaseLoadedInventoryModel_ctor_WorkshopMenu(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSTTuple_DisplayItemModel_TESObjectREFR_ctor_WorkshopMenu(char* self, char* arOtherPair)
{
    BaseLoadedInventoryModel_ctor_WorkshopMenu(self);
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arOtherPair + 0x40));
    *reinterpret_cast<uint32_t*>((self + 0x40)) = value2;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arOtherPair + 0x44));
    *reinterpret_cast<uint32_t*>((self + 0x44)) = value3;
    uint16_t value4 = *reinterpret_cast<uint16_t*>((arOtherPair + 0x48));
    *reinterpret_cast<uint16_t*>((self + 0x48)) = value4;
    uint16_t value5 = *reinterpret_cast<uint16_t*>((arOtherPair + 0x4A));
    *reinterpret_cast<uint16_t*>((self + 0x4A)) = value5;
    uint16_t value6 = *reinterpret_cast<uint16_t*>((arOtherPair + 0x4C));
    *reinterpret_cast<uint16_t*>((self + 0x4C)) = value6;
    char* value7 = *reinterpret_cast<char**>((arOtherPair + 0x50));
    *reinterpret_cast<char**>((self + 0x50)) = value7;
    return self;
}
}   // namespace ns_BSTTuple_DisplayItemModel_TESObjectREFR_ctor_WorkshopMenu

// @f4 0x140bfe460  bscore/bsttuple.h:30
namespace ns_BSTTuple_DisplayItemModel_TESObjectREFR_ctor_WorkshopMenu_2 {
void BaseLoadedInventoryModel_ctor_WorkshopMenu(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSTTuple_DisplayItemModel_TESObjectREFR_ctor_WorkshopMenu_2(char* self, char* arFirst, char* arSecond)
{
    BaseLoadedInventoryModel_ctor_WorkshopMenu(self);
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arFirst + 0x40));
    *reinterpret_cast<uint32_t*>((self + 0x40)) = value2;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arFirst + 0x44));
    *reinterpret_cast<uint32_t*>((self + 0x44)) = value3;
    uint16_t value4 = *reinterpret_cast<uint16_t*>((arFirst + 0x48));
    *reinterpret_cast<uint16_t*>((self + 0x48)) = value4;
    uint16_t value5 = *reinterpret_cast<uint16_t*>((arFirst + 0x4A));
    *reinterpret_cast<uint16_t*>((self + 0x4A)) = value5;
    uint16_t value6 = *reinterpret_cast<uint16_t*>((arFirst + 0x4C));
    *reinterpret_cast<uint16_t*>((self + 0x4C)) = value6;
    char* value7 = *reinterpret_cast<char**>(arSecond);
    *reinterpret_cast<char**>((self + 0x50)) = value7;
    return self;
}
}   // namespace ns_BSTTuple_DisplayItemModel_TESObjectREFR_ctor_WorkshopMenu_2

// @f4 0x140bfe590  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_WorkshopMenu_g_pWorkshopMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_WorkshopMenu_g_pWorkshopMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the WorkshopMenu creator with the UI, creating the UI on first use.  src: STRING "WorkshopMenu"
Registration* TMenuFactory_WorkshopMenu_g_pWorkshopMenuNameA_ctor(Registration* registration, Argument* apfStaticUpdate)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "WorkshopMenu", TMenuFactory_WorkshopMenu_g_pWorkshopMenuNameA_CreateMenu, apfStaticUpdate);
    return registration;
}
}   // namespace ns_TMenuFactory_WorkshopMenu_g_pWorkshopMenuNameA_ctor

// @f4 0x140bfe630
namespace ns_BaseLoadedInventoryModel_ctor_WorkshopMenu {
extern "C" bool TESForm_IsCreated(void* self);
extern "C" void BGSCreatedObjectManager_IncrementRef(void* self, void* ptr);
extern "C" void* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;

class TESBoundObject;
struct BaseLoadedInventoryModel {
    TESForm* spItemBase;
    TESBoundObject* pModelObj;
    void* spModel;
    void* PanMinima;
    void* PanMaxima;
    uint32_t fInitialDistance;
    uint32_t fBoundRadius;
    uint32_t HorizontalBound;
    uint32_t VerticalBound;
    uint32_t VerticalBoundOffset;
};

extern "C" BaseLoadedInventoryModel* BaseLoadedInventoryModel_ctor_WorkshopMenu(BaseLoadedInventoryModel* self, const BaseLoadedInventoryModel& src)
{
    self->spItemBase = src.spItemBase;
    void* rsi = src.spItemBase;
    if (rsi != nullptr && TESForm_IsCreated(rsi) && *(reinterpret_cast<uint8_t*>(rsi) + 0x1a) == 0x30) {
        BGSCreatedObjectManager_IncrementRef(BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager, rsi);
    }
    self->pModelObj = src.pModelObj;
    self->spModel = src.spModel;
    void* rax = src.spModel;
    if (rax != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(rax);
        _InterlockedIncrement(&rc->refCount);
    }
    self->spModel = rax;
    self->PanMinima = src.PanMinima;
    self->PanMaxima = src.PanMaxima;
    self->fInitialDistance = src.fInitialDistance;
    self->fBoundRadius = src.fBoundRadius;
    self->HorizontalBound = src.HorizontalBound;
    self->VerticalBound = src.VerticalBound;
    self->VerticalBoundOffset = src.VerticalBoundOffset;
    return self;
}
}   // namespace ns_BaseLoadedInventoryModel_ctor_WorkshopMenu

// @f4 0x140bfe6e0
namespace ns_DisplayItemModel_ctor_WorkshopMenu {
extern "C" void BaseLoadedInventoryModel_ctor_WorkshopMenu(void* self, void* other);

struct DisplayItemModel {
    uint8_t unk00[0x40];
    uint32_t fItemRotation;
    uint32_t uiUniqueIndex;
    uint16_t uiColumn;
    uint16_t uiIndex;
    uint16_t uiRow;
};

extern "C" DisplayItemModel* DisplayItemModel_ctor(DisplayItemModel* self, DisplayItemModel* other)
{
    BaseLoadedInventoryModel_ctor_WorkshopMenu(self, other);
    self->fItemRotation = other->fItemRotation;
    self->uiUniqueIndex = other->uiUniqueIndex;
    self->uiColumn = other->uiColumn;
    self->uiIndex = other->uiIndex;
    self->uiRow = other->uiRow;
    return self;
}
}   // namespace ns_DisplayItemModel_ctor_WorkshopMenu

// @f4 0x140bfe740  game/interface/menus/WorkshopMenu.cpp:227
uint32_t Workshop_GetGeneratedPower(char*);
uint32_t Workshop_GetFood(char*);
uint32_t Workshop_GetWater(char*);
uint32_t Workshop_GetBeds(char*);
uint32_t Workshop_GetSafety(char*);
uint32_t Workshop_GetPopulation(char*);
uint32_t Workshop_GetHappiness(char*);
uint32_t Workshop_GetFoodRating(char*);
uint32_t Workshop_GetWaterRating(char*);
uint32_t Workshop_GetSafetyRating(char*);
uint32_t Workshop_GetBedsRating(char*);
uint32_t Workshop_GetHappinessTarget(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* HappinessBarData_ctor(char* self, char* arWorkshop)
{
    uint32_t result1 = Workshop_GetGeneratedPower(arWorkshop);
    *reinterpret_cast<uint32_t*>(self) = result1;
    uint32_t result2 = Workshop_GetFood(arWorkshop);
    *reinterpret_cast<uint32_t*>((self + 0x4)) = result2;
    uint32_t result3 = Workshop_GetWater(arWorkshop);
    *reinterpret_cast<uint32_t*>((self + 0x8)) = result3;
    uint32_t result4 = Workshop_GetBeds(arWorkshop);
    *reinterpret_cast<uint32_t*>((self + 0xC)) = result4;
    uint32_t result5 = Workshop_GetSafety(arWorkshop);
    *reinterpret_cast<uint32_t*>((self + 0x10)) = result5;
    uint32_t result6 = Workshop_GetPopulation(arWorkshop);
    *reinterpret_cast<uint32_t*>((self + 0x14)) = result6;
    uint32_t result7 = Workshop_GetHappiness(arWorkshop);
    *reinterpret_cast<uint32_t*>((self + 0x18)) = result7;
    uint32_t result8 = Workshop_GetFoodRating(arWorkshop);
    *reinterpret_cast<uint32_t*>((self + 0x1C)) = result8;
    uint32_t result9 = Workshop_GetWaterRating(arWorkshop);
    *reinterpret_cast<uint32_t*>((self + 0x20)) = result9;
    uint32_t result10 = Workshop_GetSafetyRating(arWorkshop);
    *reinterpret_cast<uint32_t*>((self + 0x24)) = result10;
    uint32_t result11 = Workshop_GetBedsRating(arWorkshop);
    *reinterpret_cast<uint32_t*>((self + 0x2C)) = result11;
    uint32_t result12 = Workshop_GetHappinessTarget(arWorkshop);
    *reinterpret_cast<uint32_t*>((self + 0x28)) = result12;
    return self;
}

// @f4 0x140bfe820  game/interface/Inventory3DManager.h:258
namespace ns_nsInventory3DManager_NewInventoryMenuItemLoadTask_ctor {
class TESBoundObject;
class TESForm;
class TESObjectREFR;
struct NewInventoryMenuItemLoadTask;

struct NewInventoryMenuItemLoadTask
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    void* m60; // +0x60
    uint8_t pad68[0x20];
    unsigned int m88; // +0x88
    uint8_t pad8c[0x1c];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x7];
    unsigned int mb0; // +0xb0
    uint8_t padb4[0x4];
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    void* mc8; // +0xc8
    void* md0; // +0xd0
    void* md8; // +0xd8
    void* me0; // +0xe0
    float me8; // +0xe8
    int mec; // +0xec
    int mf0; // +0xf0
};

extern unsigned char BSQueuedResourceCollection_vftable_BSModelDB_1_QueuedFile[];
extern unsigned char BSQueuedResourceCollection_vftable_BSModelDB_1_IEntryDB[];
extern unsigned char nsInventory3DManager_NewInventoryMenuItemLoadTask_vftable_QueuedFile[];
extern unsigned char nsInventory3DManager_NewInventoryMenuItemLoadTask_vftable_BSResource[];
void BSTArrayBase_ctor(void*);
void BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(void*, int, int, unsigned char);

void* nsInventory3DManager_NewInventoryMenuItemLoadTask_ctor(NewInventoryMenuItemLoadTask* apThis, TESForm* apFormToLoad, TESBoundObject* apBound, TESObjectREFR* apTempRef, unsigned int auiUniqueIndex, float afAlpha, unsigned int aCount)
{
    BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(apThis, 0 + 3, 0, 1);
    apThis->m0 = BSQueuedResourceCollection_vftable_BSModelDB_1_QueuedFile;
    apThis->m60 = BSQueuedResourceCollection_vftable_BSModelDB_1_IEntryDB;
    apThis->m88 = 0x80000000;
    BSTArrayBase_ctor(&apThis->ma8);
    apThis->mb0 = 0xffffffff;
    apThis->m0 = nsInventory3DManager_NewInventoryMenuItemLoadTask_vftable_QueuedFile;
    apThis->m60 = nsInventory3DManager_NewInventoryMenuItemLoadTask_vftable_BSResource;
    apThis->mb8 = 0;
    apThis->mc0 = 0;
    apThis->mc8 = 0;
    (&apThis->me8)[0] = afAlpha;
    apThis->md0 = apFormToLoad;
    apThis->mec = auiUniqueIndex;
    apThis->md8 = apBound;
    apThis->me0 = apTempRef;
    apThis->mf0 = aCount;
    return apThis;
}
}   // namespace ns_nsInventory3DManager_NewInventoryMenuItemLoadTask_ctor

// @f4 0x140bfe910  game/interface/Inventory3DManager.h:299
namespace ns_nsInventory3DManager_WorkshopMenuItemLoadTask_ctor {
uint64_t nsInventory3DManager_NewInventoryMenuItemLoadTask_ctor(float, uint64_t, uint64_t, uint64_t, uint32_t, float, uint32_t);

extern unsigned char nsInventory3DManager_WorkshopMenuItemLoadTask_vftable_QueuedFile[];
extern unsigned char nsInventory3DManager_WorkshopMenuItemLoadTask_vftable_BSResource[];

uint64_t nsInventory3DManager_WorkshopMenuItemLoadTask_ctor(uint64_t self, uint64_t apFormToLoad, uint64_t apBound, uint64_t apTempRef, uint64_t auiUniqueIndex, float afAlpha, uint64_t aCount)
{
    nsInventory3DManager_NewInventoryMenuItemLoadTask_ctor(afAlpha, apFormToLoad, apBound, apTempRef, static_cast<uint32_t>(auiUniqueIndex), afAlpha, static_cast<uint32_t>(aCount));
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(nsInventory3DManager_WorkshopMenuItemLoadTask_vftable_QueuedFile);
    *reinterpret_cast<uint64_t*>(self + 0x60) = reinterpret_cast<uintptr_t>(nsInventory3DManager_WorkshopMenuItemLoadTask_vftable_BSResource);
    return self;
}
}   // namespace ns_nsInventory3DManager_WorkshopMenuItemLoadTask_ctor

// @f4 0x140bfe960  game/interface/menus/WorkshopMenu.cpp:301
namespace ns_nsWorkshopMenu_WorkshopMenuPromptRequest_ctor {

struct WorkshopMenuPromptRequest {
    const void* dispatch;
    void* messageData;
    FixedString inputAction;
    FixedString prompt;
    float duration;
    bool visible;
};

extern const void* const nsWorkshopMenu_WorkshopMenuPromptRequest_vftable[];
extern FixedString UserEvents_QTogglePOV_TogglePOVStr;
extern uint32_t UserEvents_QTogglePOV_local_static_guard;
extern const char* sWorkshopMenuPromptText_uValue_str;
extern float fWorkshopReenterTime_uValue_str;

void IPromptMenuRequest_ctor(WorkshopMenuPromptRequest*);
void BSFixedString_ctor_char(FixedString*, const char*);
void BSFixedString_operator_assign(FixedString*, const FixedString*);
void BSFixedStringCS_operator_shl(FixedString*, const char*);
void atexit_UserEvents_QTogglePOV_TogglePOVStr();
int atexit_atonexit(void (*cleanup)());

WorkshopMenuPromptRequest* nsWorkshopMenu_WorkshopMenuPromptRequest_ctor(WorkshopMenuPromptRequest* request)
{
    IPromptMenuRequest_ctor(request);
    request->dispatch = nsWorkshopMenu_WorkshopMenuPromptRequest_vftable;

    const uint32_t initialized = UserEvents_QTogglePOV_local_static_guard;
    if (!(initialized & 1)) {
        UserEvents_QTogglePOV_local_static_guard = initialized | 1;
        BSFixedString_ctor_char(&UserEvents_QTogglePOV_TogglePOVStr, "TogglePOV");
        atexit_atonexit(atexit_UserEvents_QTogglePOV_TogglePOVStr);
    }

    BSFixedString_operator_assign(&request->inputAction, &UserEvents_QTogglePOV_TogglePOVStr);
    BSFixedStringCS_operator_shl(&request->prompt, sWorkshopMenuPromptText_uValue_str);
    request->visible = true;
    request->duration = fWorkshopReenterTime_uValue_str;
    return request;
}
}   // namespace ns_nsWorkshopMenu_WorkshopMenuPromptRequest_ctor

// @f4 0x140bfe9f0
namespace ns_BSScrapArray_BGSPerk_dtor {
struct BGSPerk;  // BGSPerk
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BGSPerk*, BSScrapArrayAllocator>
struct BGSPerkPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BGSPerk_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSPerkPtrArrayScrap::BSScrapArray_BGSPerk_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BGSPerk_dtor

// @f4 0x140bfea20  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSPerk_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BGSPerk_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BGSPerk_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BGSPerk_BSScrapArrayAllocator_dtor

// @f4 0x140bfea50  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_DisplayItemModel {
extern void BaseLoadedInventoryModel_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor_DisplayItemModel(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BaseLoadedInventoryModel_dtor(data);
                data += 0x60;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_dtor_DisplayItemModel

// @f4 0x140bfeac0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_nsInventory3DManager {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();

class IOTask
{
public:
    virtual void* Delete(uint32_t flags);
    char pad08[0x28];
    volatile long refCount;     // 0x30
};

struct Element
{
    IOTask* object;
    char pad08[0x10];

    ~Element() throw()
    {
        IOTask* p = object;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->Delete(1);
    }
};

struct StoredArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void BSTArray_dtor_nsInventory3DManager();
};

void StoredArray::BSTArray_dtor_nsInventory3DManager()
{
    if (allocator.data)
    {
        Element* it = (Element*)allocator.data;
        if (entries.size)
        {
            uint64_t i = entries.size;
            do
            {
                it->~Element();
                ++it;
                --i;
            } while (i != 0);
        }
        allocator.Deallocate();
        entries.size = 0;
    }
    BSTArrayBase_dtor(&entries);
    BSTArrayHeapAllocator_dtor(&allocator);
}
}   // namespace ns_BSTArray_dtor_nsInventory3DManager

// @f4 0x140bfebd0  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_TESForm {
uint8_t TESForm_IsCreated(char*);
void BGSCreatedObjectManager_DecrementRef(char*, char*);
extern char* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointer_dtor_TESForm(char* self)
{
    char* value1 = *reinterpret_cast<char**>(self);
    if (value1 != 0) {
        uint8_t result2 = TESForm_IsCreated(value1);
        if (result2 != 0) {
            uint8_t value3 = *((value1 + 0x1A));
            if (value3 == 0x30) {
                char* value4 = BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
                BGSCreatedObjectManager_DecrementRef(value4, value1);
            }
            return;
        }
    }
}
}   // namespace ns_BSTSmartPointer_dtor_TESForm

// @f4 0x140bfecf0
namespace ns_WorkshopMenu_FXWorkshopMenu_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct FXWorkshopMenu;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct BSGFxShaderFXTarget;
struct Object11;
struct Object12;
struct Object13;
struct Object14;
struct Object15;
struct Object16;
struct Object17;
struct Object18;
struct Object19;
struct Object20;
struct Object21;
struct Object22;
struct Object23;
struct Object24;
struct Object25;
struct Object26;
struct Object27;
struct Object28;
struct Object29;
struct Object30;
struct Object31;
struct Object32;
struct Object33;
struct Object34;
struct Object35;
struct Object36;
struct Object37;
struct Object38;
struct Object39;
struct Object40;

struct FXWorkshopMenu
{
    ~FXWorkshopMenu();
    uint8_t pad0[0xb0];
    Object40* HappyBackground1__Myptr; // +0xb0
    Object39* HappyBackground2__Myptr; // +0xb8
    Object38* HappyBackground3__Myptr; // +0xc0
    Object37* HappyBackground4__Myptr; // +0xc8
    Object36* HappyBackground5__Myptr; // +0xd0
    Object35* HappyBackground6__Myptr; // +0xd8
    Object34* HappyBackground7__Myptr; // +0xe0
    Object33* HappyBackground8__Myptr; // +0xe8
    Object32* ButtonBackground__Myptr; // +0xf0
    Object31* IconCardBackground__Myptr; // +0xf8
    Object30* RequirementsListBackground__Myptr; // +0x100
    Object29* HappinessPeopleBase__Myptr; // +0x108
    Object28* HappinessFoodBase__Myptr; // +0x110
    Object27* HappinessWaterBase__Myptr; // +0x118
    Object26* HappinessPowerBase__Myptr; // +0x120
    Object25* HappinessSafetyBase__Myptr; // +0x128
    Object24* HappinessBedsBase__Myptr; // +0x130
    Object23* HappinessHappyValue__Myptr; // +0x138
    Object22* HappinessHappyLabel__Myptr; // +0x140
    Object21* HappinessHappyIcon__Myptr; // +0x148
    Object20* HappinessHappyArrow__Myptr; // +0x150
    Object19* HappinessSizeBase__Myptr; // +0x158
    Object18* HappinessBarBrackets__Myptr; // +0x160
    Object17* RequirementsBase__Myptr; // +0x168
    Object16* ItemName__Myptr; // +0x170
    Object15* SelectionBracket__Myptr; // +0x178
    Object14* ItemCounts__Myptr; // +0x180
    Object13* NewRecipeIcon__Myptr; // +0x188
    Object12* IconCardBracketsAndText__Myptr; // +0x190
    Object11* ProducesIcons__Myptr; // +0x198
    BSGFxShaderFXTarget* RequiresIcon1__Myptr; // +0x1a0
    Object9* RequiresIcon2__Myptr; // +0x1a8
    Object8* AssignmentIcon__Myptr; // +0x1b0
    Object7* RowBrackets__Myptr; // +0x1b8
    Object6* DisplayPath__Myptr; // +0x1c0
    Object5* PerkPanel1__Myptr; // +0x1c8
    Object4* PerkPanel2__Myptr; // +0x1d0
    Object3* DescriptionBase__Myptr; // +0x1d8
    Object2* IconBackground__Myptr; // +0x1e0
};

struct Object2
{
    virtual void vf0(int);
};

struct Object3
{
    virtual void vf0(int);
};

struct Object4
{
    virtual void vf0(int);
};

struct Object5
{
    virtual void vf0(int);
};

struct Object6
{
    virtual void vf0(int);
};

struct Object7
{
    virtual void vf0(int);
};

struct Object8
{
    virtual void vf0(int);
};

struct Object9
{
    virtual void vf0(int);
};

struct BSGFxShaderFXTarget
{
    virtual void vf0(int);
};

struct Object11
{
    virtual void vf0(int);
};

struct Object12
{
    virtual void vf0(int);
};

struct Object13
{
    virtual void vf0(int);
};

struct Object14
{
    virtual void vf0(int);
};

struct Object15
{
    virtual void vf0(int);
};

struct Object16
{
    virtual void vf0(int);
};

struct Object17
{
    virtual void vf0(int);
};

struct Object18
{
    virtual void vf0(int);
};

struct Object19
{
    virtual void vf0(int);
};

struct Object20
{
    virtual void vf0(int);
};

struct Object21
{
    virtual void vf0(int);
};

struct Object22
{
    virtual void vf0(int);
};

struct Object23
{
    virtual void vf0(int);
};

struct Object24
{
    virtual void vf0(int);
};

struct Object25
{
    virtual void vf0(int);
};

struct Object26
{
    virtual void vf0(int);
};

struct Object27
{
    virtual void vf0(int);
};

struct Object28
{
    virtual void vf0(int);
};

struct Object29
{
    virtual void vf0(int);
};

struct Object30
{
    virtual void vf0(int);
};

struct Object31
{
    virtual void vf0(int);
};

struct Object32
{
    virtual void vf0(int);
};

struct Object33
{
    virtual void vf0(int);
};

struct Object34
{
    virtual void vf0(int);
};

struct Object35
{
    virtual void vf0(int);
};

struct Object36
{
    virtual void vf0(int);
};

struct Object37
{
    virtual void vf0(int);
};

struct Object38
{
    virtual void vf0(int);
};

struct Object39
{
    virtual void vf0(int);
};

struct Object40
{
    virtual void vf0(int);
};

void BSGFxShaderFXTarget_dtor(void*);

// src: PC_PDB_2019 0x140bfecf0
FXWorkshopMenu::~FXWorkshopMenu()
{
    if (this->IconBackground__Myptr != 0)
    {
        this->IconBackground__Myptr->vf0(1);
    }
    if (this->DescriptionBase__Myptr != 0)
    {
        this->DescriptionBase__Myptr->vf0(1);
    }
    if (this->PerkPanel2__Myptr != 0)
    {
        this->PerkPanel2__Myptr->vf0(1);
    }
    if (this->PerkPanel1__Myptr != 0)
    {
        this->PerkPanel1__Myptr->vf0(1);
    }
    if (this->DisplayPath__Myptr != 0)
    {
        this->DisplayPath__Myptr->vf0(1);
    }
    if (this->RowBrackets__Myptr != 0)
    {
        this->RowBrackets__Myptr->vf0(1);
    }
    if (this->AssignmentIcon__Myptr != 0)
    {
        this->AssignmentIcon__Myptr->vf0(1);
    }
    if (this->RequiresIcon2__Myptr != 0)
    {
        this->RequiresIcon2__Myptr->vf0(1);
    }
    if (this->RequiresIcon1__Myptr != 0)
    {
        this->RequiresIcon1__Myptr->vf0(1);
    }
    if (this->ProducesIcons__Myptr != 0)
    {
        this->ProducesIcons__Myptr->vf0(1);
    }
    if (this->IconCardBracketsAndText__Myptr != 0)
    {
        this->IconCardBracketsAndText__Myptr->vf0(1);
    }
    if (this->NewRecipeIcon__Myptr != 0)
    {
        this->NewRecipeIcon__Myptr->vf0(1);
    }
    if (this->ItemCounts__Myptr != 0)
    {
        this->ItemCounts__Myptr->vf0(1);
    }
    if (this->SelectionBracket__Myptr != 0)
    {
        this->SelectionBracket__Myptr->vf0(1);
    }
    if (this->ItemName__Myptr != 0)
    {
        this->ItemName__Myptr->vf0(1);
    }
    if (this->RequirementsBase__Myptr != 0)
    {
        this->RequirementsBase__Myptr->vf0(1);
    }
    if (this->HappinessBarBrackets__Myptr != 0)
    {
        this->HappinessBarBrackets__Myptr->vf0(1);
    }
    if (this->HappinessSizeBase__Myptr != 0)
    {
        this->HappinessSizeBase__Myptr->vf0(1);
    }
    if (this->HappinessHappyArrow__Myptr != 0)
    {
        this->HappinessHappyArrow__Myptr->vf0(1);
    }
    if (this->HappinessHappyIcon__Myptr != 0)
    {
        this->HappinessHappyIcon__Myptr->vf0(1);
    }
    if (this->HappinessHappyLabel__Myptr != 0)
    {
        this->HappinessHappyLabel__Myptr->vf0(1);
    }
    if (this->HappinessHappyValue__Myptr != 0)
    {
        this->HappinessHappyValue__Myptr->vf0(1);
    }
    if (this->HappinessBedsBase__Myptr != 0)
    {
        this->HappinessBedsBase__Myptr->vf0(1);
    }
    if (this->HappinessSafetyBase__Myptr != 0)
    {
        this->HappinessSafetyBase__Myptr->vf0(1);
    }
    if (this->HappinessPowerBase__Myptr != 0)
    {
        this->HappinessPowerBase__Myptr->vf0(1);
    }
    if (this->HappinessWaterBase__Myptr != 0)
    {
        this->HappinessWaterBase__Myptr->vf0(1);
    }
    if (this->HappinessFoodBase__Myptr != 0)
    {
        this->HappinessFoodBase__Myptr->vf0(1);
    }
    if (this->HappinessPeopleBase__Myptr != 0)
    {
        this->HappinessPeopleBase__Myptr->vf0(1);
    }
    if (this->RequirementsListBackground__Myptr != 0)
    {
        this->RequirementsListBackground__Myptr->vf0(1);
    }
    if (this->IconCardBackground__Myptr != 0)
    {
        this->IconCardBackground__Myptr->vf0(1);
    }
    if (this->ButtonBackground__Myptr != 0)
    {
        this->ButtonBackground__Myptr->vf0(1);
    }
    if (this->HappyBackground8__Myptr != 0)
    {
        this->HappyBackground8__Myptr->vf0(1);
    }
    if (this->HappyBackground7__Myptr != 0)
    {
        this->HappyBackground7__Myptr->vf0(1);
    }
    if (this->HappyBackground6__Myptr != 0)
    {
        this->HappyBackground6__Myptr->vf0(1);
    }
    if (this->HappyBackground5__Myptr != 0)
    {
        this->HappyBackground5__Myptr->vf0(1);
    }
    if (this->HappyBackground4__Myptr != 0)
    {
        this->HappyBackground4__Myptr->vf0(1);
    }
    if (this->HappyBackground3__Myptr != 0)
    {
        this->HappyBackground3__Myptr->vf0(1);
    }
    if (this->HappyBackground2__Myptr != 0)
    {
        this->HappyBackground2__Myptr->vf0(1);
    }
    if (this->HappyBackground1__Myptr != 0)
    {
        this->HappyBackground1__Myptr->vf0(1);
    }
    BSGFxShaderFXTarget_dtor(this);
}
}   // namespace ns_WorkshopMenu_FXWorkshopMenu_dtor

// @f4 0x140bff060
namespace ns_nsInventory3DManager_NewInventoryMenuItemLoadTask_dtor {
struct IOTask {
    virtual void Unk_00(int);
};
struct VObject2 {
    virtual void Unk_00(int);
};

void BSTArray_Clear_BSModelDB_1(__int64, unsigned char);
void BSTArrayBase_dtor(__int64);
void BSResource_IEntryDB_PostFlushNotify_dtor(__int64);
__int64 QueuedFile_dtor(__int64);

__int64 nsInventory3DManager_NewInventoryMenuItemLoadTask_dtor(__int64 obj, unsigned char unused)
{
    int value;
    __int64 ptr = *(__int64*)(obj + 0xc8);
    if (ptr != 0) {
        value = _InterlockedDecrement((long*)(ptr + 0x30));
        if (value == 0) {
            ((IOTask*)ptr)->Unk_00(1);
        }
    }
    __int64 ptr2 = *(__int64*)(obj + 0xc0);
    if (ptr2 != 0) {
        if (_InterlockedDecrement((long*)(ptr2 + 0x30)) == 0) {
            ((VObject2*)ptr2)->Unk_00(1);
        }
    }
    BSTArray_Clear_BSModelDB_1(obj + 136, 1);
    BSTArrayBase_dtor(obj + 168);
    BSResource_IEntryDB_PostFlushNotify_dtor(obj + 96);
    return QueuedFile_dtor(obj);
}
}   // namespace ns_nsInventory3DManager_NewInventoryMenuItemLoadTask_dtor

// @f4 0x140bff0e0
namespace ns_WorkshopMenuGeometry_dtor {
void SimpleAnimationGraphManagerHolder_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void WorkshopMenuGeometry_dtor(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x28));
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (interlockedDecrement == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*)>(value1))[1](value1);
        }
    }
    char* value5 = *reinterpret_cast<char**>((self + 0x20));
    if (value5 != 0) {
        long interlockedDecrement2 = _InterlockedDecrement(reinterpret_cast<long*>((value5 + 0x8)));
        if (interlockedDecrement2 == 0) {
            char* value7 = *reinterpret_cast<char**>(value5);
            (*reinterpret_cast<void (***)(char*)>(value5))[1](value5);
        }
    }
    SimpleAnimationGraphManagerHolder_dtor(self);
}
}   // namespace ns_WorkshopMenuGeometry_dtor

// @f4 0x140bff150  bssystem/BSTSmartPointer.h:175
// A reference-counted object with a virtual destructor; the count lives at +0x18.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    char unknown008[0x10];
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_WorkshopMenuGeometry(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_WorkshopMenuGeometry(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}

// @f4 0x140bff190  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_operator_assign_NewInventoryMenuItemLoadTask {
struct IOTask
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

IOTask** NiPointer_operator_assign_NewInventoryMenuItemLoadTask(IOTask** apThis, IOTask* apObject)
{
	IOTask* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace ns_NiPointer_operator_assign_NewInventoryMenuItemLoadTask

// @f4 0x140bff1d0  VC/Memory:1381
struct Base {
    virtual void* ScalarDtor(uint32_t flags) = 0;
};

struct Ptr {
    Base* p;

    // src: reasoned name
    Ptr* __fastcall MoveAssign(Ptr* rhs);
};

Ptr* __fastcall Ptr::MoveAssign(Ptr* rhs) {
    if (this != rhs) {
        Base* np = rhs->p;
        rhs->p = 0;
        Base* cur = p;
        if (np != cur) {
            if (cur) {
                cur->ScalarDtor(1);
            }
            p = np;
        }
    }
    return this;
}

// @f4 0x140bff450
namespace ns_BSTEventSink_Workshop_BuildableAreaEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace Workshop {
    struct BuildableAreaEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBuildableAreaEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::BuildableAreaEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<Workshop::BuildableAreaEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<Workshop::BuildableAreaEvent>* object, unsigned int flags)
{
    object->BSTEventSink<Workshop::BuildableAreaEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_Workshop_BuildableAreaEvent_scalar_deleting_dtor

// @f4 0x140bff4a0
namespace ns_BSTEventSink_Workshop_PlacementStatusEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace Workshop {
    struct PlacementStatusEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPlacementStatusEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::PlacementStatusEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<Workshop::PlacementStatusEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<Workshop::PlacementStatusEvent>* object, unsigned int flags)
{
    object->BSTEventSink<Workshop::PlacementStatusEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_Workshop_PlacementStatusEvent_scalar_deleting_dtor

// @f4 0x140bff4f0
namespace ns_BSTEventSink_UserEventEnabledEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class UserEventEnabledEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@VUserEventEnabledEvent@@@@)
template <>
class BSTEventSink<UserEventEnabledEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<UserEventEnabledEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<UserEventEnabledEvent>* object, unsigned int flags)
{
    object->BSTEventSink<UserEventEnabledEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_UserEventEnabledEvent_scalar_deleting_dtor

// @f4 0x140bff540
namespace ns_BSTTuple_DisplayItemModel_TESObjectREFR_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BaseLoadedInventoryModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTTuple_DisplayItemModel_TESObjectREFR_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BaseLoadedInventoryModel_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTTuple_DisplayItemModel_TESObjectREFR_scalar_deleting_dtor

// @f4 0x140bff5a0
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTTuple_scalar_deleting_dtor_nsInventory3DManager(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 48)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x140bff610
namespace ns_WorkshopMenu_FXWorkshopMenu_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void WorkshopMenu_FXWorkshopMenu_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* WorkshopMenu_FXWorkshopMenu_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    WorkshopMenu_FXWorkshopMenu_dtor(apArg1, apArg2);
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
}   // namespace ns_WorkshopMenu_FXWorkshopMenu_scalar_deleting_dtor

// @f4 0x140bff670
namespace ns_nsInventory3DManager_NewInventoryMenuItemLoadTask_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace nsInventory3DManager {
    class NewInventoryMenuItemLoadTask;
}

void nsInventory3DManager_NewInventoryMenuItemLoadTask_dtor(nsInventory3DManager::NewInventoryMenuItemLoadTask* object);  // nsInventory3DManager::NewInventoryMenuItemLoadTask's destructor

// src: RTTI (slot 0 of nsInventory3DManager::NewInventoryMenuItemLoadTask's vtable, .?AVNewInventoryMenuItemLoadTask@nsInventory3DManager@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsInventory3DManager::NewInventoryMenuItemLoadTask* object, unsigned int flags)
{
    nsInventory3DManager_NewInventoryMenuItemLoadTask_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_nsInventory3DManager_NewInventoryMenuItemLoadTask_scalar_deleting_dtor

// @f4 0x140bff6d0
extern "C" void WorkshopMenu_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *WorkshopMenu_scalar_deleting_dtor(unsigned int flag);
};

void *ObjectStub::WorkshopMenu_scalar_deleting_dtor(unsigned int flag)
{
    WorkshopMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}

// @f4 0x140bff710
namespace ns_WorkshopMenuGeometry_scalar_deleting_dtor {
struct WorkshopMenuGeometry;
struct NiNode;
struct NiRefObject;

struct WorkshopMenuGeometry
{
    uint8_t pad0[0x20];
    NiRefObject* spdbGlass; // +0x20
    NiNode* spDisplay3DRoot; // +0x28
};

struct NiNode
{
    virtual void vf0();
    virtual void* DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* SimpleAnimationGraphManagerHolder_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* WorkshopMenuGeometry_scalar_deleting_dtor(WorkshopMenuGeometry* apArg1, int apArg2)
{
    if (apArg1->spDisplay3DRoot != 0)
    {
        NiNode* value = apArg1->spDisplay3DRoot;
        long count0 = _InterlockedDecrement((long*)&apArg1->spDisplay3DRoot->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    if (apArg1->spdbGlass != 0)
    {
        NiRefObject* value3 = apArg1->spdbGlass;
        if (_InterlockedDecrement((long*)&apArg1->spdbGlass->m_uiRefCount) == 0)
        {
            value3->DeleteThis();
        }
    }
    SimpleAnimationGraphManagerHolder_dtor(apArg1);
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
}   // namespace ns_WorkshopMenuGeometry_scalar_deleting_dtor

// @f4 0x140bff7a0
namespace ns_nsInventory3DManager_WorkshopMenuItemLoadTask_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace nsInventory3DManager {
    class WorkshopMenuItemLoadTask;
}

void nsInventory3DManager_WorkshopMenuItemLoadTask_dtor(nsInventory3DManager::WorkshopMenuItemLoadTask* object);  // nsInventory3DManager::WorkshopMenuItemLoadTask's destructor

// src: RTTI (slot 0 of nsInventory3DManager::WorkshopMenuItemLoadTask's vtable, .?AVWorkshopMenuItemLoadTask@nsInventory3DManager@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsInventory3DManager::WorkshopMenuItemLoadTask* object, unsigned int flags)
{
    nsInventory3DManager_WorkshopMenuItemLoadTask_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_nsInventory3DManager_WorkshopMenuItemLoadTask_scalar_deleting_dtor

// @f4 0x140bff800
namespace ns_nsWorkshopMenu_WorkshopMenuPromptRequest_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace nsWorkshopMenu {
    class WorkshopMenuPromptRequest;
}

void IPromptMenuRequest_dtor(nsWorkshopMenu::WorkshopMenuPromptRequest* object);  // nsWorkshopMenu::WorkshopMenuPromptRequest's destructor

// src: RTTI (slot 0 of nsWorkshopMenu::WorkshopMenuPromptRequest's vtable, .?AVWorkshopMenuPromptRequest@nsWorkshopMenu@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsWorkshopMenu::WorkshopMenuPromptRequest* object, unsigned int flags)
{
    IPromptMenuRequest_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_nsWorkshopMenu_WorkshopMenuPromptRequest_scalar_deleting_dtor

// @f4 0x140bff860  game/misc/BGSCreatedObjectManager.h:48
namespace ns_BGSCreatedObjectManager_BSTCreatedObjectSmartPointerPolicy_Acquire_TESForm {
extern "C" bool TESForm_IsCreated(void* self);
extern "C" void BGSCreatedObjectManager_IncrementRef(void* self, void* arg);
extern "C" void* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;

extern "C" void* BGSCreatedObjectManager_BSTCreatedObjectSmartPointerPolicy_Acquire_TESForm(void* apPtr)
{
    if (apPtr != nullptr) {
        if (TESForm_IsCreated(apPtr)) {
            if (*(reinterpret_cast<uint8_t*>(apPtr) + 0x1A) == 0x30) {
                BGSCreatedObjectManager_IncrementRef(BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager, apPtr);
            }
        }
    }
    return apPtr;
}
}   // namespace ns_BGSCreatedObjectManager_BSTCreatedObjectSmartPointerPolicy_Acquire_TESForm

// @f4 0x140bff8c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSPerk_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_BGSPerk_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& aValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(aValue));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BGSPerk_BSScrapArrayAllocator_Add

// @f4 0x140bff9f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_nsInventory3DManager_NewInventoryMenuItemLoadTask {
struct Object;
struct Arg1;
struct Elem2_0;
struct NewInventoryMenuItemLoadTask;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	NewInventoryMenuItemLoadTask* p0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
};

struct Elem2_0
{
	NewInventoryMenuItemLoadTask* p0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	char pad14[0x4];
};

struct NewInventoryMenuItemLoadTask
{
	char pad00[0x30];
	volatile long u30;
};

unsigned int BSTArray_Add_nsInventory3DManager_NewInventoryMenuItemLoadTask(Object* apThis, Arg1* aValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x18);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->p0 = aValue->p0;
	NewInventoryMenuItemLoadTask* v3 = aValue->p0;
	if (v3)
	{
	_InterlockedIncrement(&v3->u30);
	}
	v2->p0 = v3;
	v2->u8 = aValue->u8;
	v2->uc = aValue->uc;
	v2->u10 = aValue->u10;
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_Add_nsInventory3DManager_NewInventoryMenuItemLoadTask

// @f4 0x140bffa80  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSPerk_BSScrapArrayAllocator_AddUninitialized {
struct BGSPerk;  // BGSPerk
class ScrapHeap;

// BSTArray<BGSPerk*, BSScrapArrayAllocator>
struct BGSPerkPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSPerkPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSPerk*));
}
}   // namespace ns_BSTArray_BGSPerk_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140bffac0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_DisplayItemModel {
struct BSTTupleDisplayItemModelTESObjectREFR;  // BSTTuple<DisplayItemModel,TESObjectREFR*>

// BSTArray<BSTTuple<DisplayItemModel,TESObjectREFR*>, BSTArrayHeapAllocator>
struct BSTTupleDisplayItemModelTESObjectREFRArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleDisplayItemModelTESObjectREFRArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 96  /* sizeof(BSTTuple<DisplayItemModel,TESObjectREFR*>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_DisplayItemModel

// @f4 0x140bffb00  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_nsInventory3DManager {
struct BSTTupleNiPointerNsInventory3DManager_NewInventoryMenuItemLoadTaskNiPoint3;  // BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>

// BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>, BSTArrayHeapAllocator>
struct BSTTupleNiPointerNsInventory3DManager_NewInventoryMenuItemLoadTaskNiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleNiPointerNsInventory3DManager_NewInventoryMenuItemLoadTaskNiPoint3Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_nsInventory3DManager

// @f4 0x140bffb40  game/interface/menus/WorkshopMenu.h:250
// Reasoned: hands the object at 0x20 to IAnimationGraphManagerHolder_SetAnimationGraphTargets_NiAVObject (with the flag set) when there is one.
struct WorkshopMenuGeometry_BackgroundTaskFinishedLoading_Owner
{
    void IAnimationGraphManagerHolder_SetAnimationGraphTargets_NiAVObject(void* object, bool flag);
    void WorkshopMenuGeometry_BackgroundTaskFinishedLoading();

    uint8_t unk00[0x20];
    void*   object; // 0x20
};

void WorkshopMenuGeometry_BackgroundTaskFinishedLoading_Owner::WorkshopMenuGeometry_BackgroundTaskFinishedLoading()
{
    if (object)
        IAnimationGraphManagerHolder_SetAnimationGraphTargets_NiAVObject(object, true);
}

// @f4 0x140bffb60  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSPerk_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BGSPerk_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BGSPerk_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BGSPerk_BSScrapArrayAllocator_Clear

// @f4 0x140bffb90  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_DisplayItemModel {
extern "C" void BaseLoadedInventoryModel_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t v8;
    uint64_t v9;
    uint64_t v10;
    uint64_t v11;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_DisplayItemModel(Arr* arr, bool abFreeMemory) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BaseLoadedInventoryModel_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_DisplayItemModel

// @f4 0x140bffc00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_nsInventory3DManager {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class IOTask
{
public:
    virtual ~IOTask();

    char pad08[0x30 - 0x8];
    volatile long refCount;           // 0x30
};

struct ItemTuple
{
    IOTask* task;   // 0x00
    NiPoint3 position;                    // 0x08
};

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    void Clear(bool abFreeMemory);

    BSTArrayBase base;                    // 0x10
};

// src: PC_PDB_2019 0x140bffc00 (BSTArray<...>::Clear)
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool abFreeMemory)
{
    T* items = static_cast<T*>(this->data);
    if (items)
    {
        uint32_t size = base.size;
        if (size != 0)
        {
            uint64_t count = size;
            T* it = items;
            do
            {
                IOTask* task = it->task;
                if (task && AtomicDecrement(&task->refCount) == 0)
                    delete task;
                ++it;
            } while (--count != 0);
        }
        if (abFreeMemory)
            this->Deallocate();
        base.size = 0;
    }
}

template class BSTArray<ItemTuple, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_Clear_nsInventory3DManager

// @f4 0x140bffc80  game/interface/menus/WorkshopMenu.cpp:322
namespace ns_nsWorkshopMenu_WorkshopMenuPromptRequest_Continue {
// Interface embedded in the manager at 0x128; slot 36 reports a count of pending items.
class ActorState
{
public:
    virtual void Function00();
    virtual void Function01();
    virtual void Function02();
    virtual void Function03();
    virtual void Function04();
    virtual void Function05();
    virtual void Function06();
    virtual void Function07();
    virtual void Function08();
    virtual void Function09();
    virtual void Function10();
    virtual void Function11();
    virtual void Function12();
    virtual void Function13();
    virtual void Function14();
    virtual void Function15();
    virtual void Function16();
    virtual void Function17();
    virtual void Function18();
    virtual void Function19();
    virtual void Function20();
    virtual void Function21();
    virtual void Function22();
    virtual void Function23();
    virtual void Function24();
    virtual void Function25();
    virtual void Function26();
    virtual void Function27();
    virtual void Function28();
    virtual void Function29();
    virtual void Function30();
    virtual void Function31();
    virtual void Function32();
    virtual void Function33();
    virtual void Function34();
    virtual void Function35();
    virtual int GetPendingCount();
};

struct PromptManager
{
    uint8_t pad000[0x128];
    ActorState pending;  // 0x128
};

extern PromptManager* pPlayer_2;

struct WorkshopMenuPromptRequest;

bool Workshop_GetPlayerInPlayableArea(WorkshopMenuPromptRequest* request);

// The workshop prompt may open when the base check passes and nothing is pending.
bool nsWorkshopMenu_WorkshopMenuPromptRequest_Continue(WorkshopMenuPromptRequest* request)
{
    return Workshop_GetPlayerInPlayableArea(request) && pPlayer_2->pending.GetPendingCount() == 0;
}
}   // namespace ns_nsWorkshopMenu_WorkshopMenuPromptRequest_Continue

// @f4 0x140bffd50  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_DisplayItemModel {
struct Element96 { char bytes[0x60]; };
void BaseLoadedInventoryModel_dtor(Element96* e);
struct Element96Array { Element96* data; void DestroyRange(uint32_t index, uint32_t count); };
void Element96Array::DestroyRange(uint32_t aiStartIndex, uint32_t aiCount) { Element96* p = data + aiStartIndex; for (uint32_t i = 0; i < aiCount; i++) BaseLoadedInventoryModel_dtor(&p[i]); }
}   // namespace ns_BSTArray_DestructItems_DisplayItemModel

// @f4 0x140bffd90  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_nsInventory3DManager {
class IOTask {
public:
    virtual void DeleteThis(int32_t flags);
    uint8_t m_pad08[0x28];
    long iRefCount;
};
struct Element { IOTask* m_pRef; uint8_t m_pad08[0x10]; };
struct ElementArray { Element* m_pData; };

void ReleaseRange(ElementArray* self, uint32_t index, uint32_t aiCount)
{
    Element* element = self->m_pData + index;
    if (aiCount == 0)
        return;
    size_t remaining = aiCount;
    do {
        IOTask* ref = element->m_pRef;
        if (ref != NULL) {
            long left = _InterlockedDecrement(&ref->iRefCount);
            if (left == 0)
                ref->DeleteThis(1);
        }
        element = (Element*)((char*)element + 0x18);
    } while (--remaining);
}
}   // namespace ns_BSTArray_DestructItems_nsInventory3DManager

// @f4 0x140bffde0  bsmenu/bstinterpolator.inl:49
extern "C" float BSTInterpolator_GetInterpolationValue_float(void* self);

extern "C" void BSTInterpolator_GetCurrent(void* self, float* out)
{
    float t = BSTInterpolator_GetInterpolationValue_float(self);
    float lo = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 4);
    float hi = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 8);
    *out = lo + (hi - lo) * t;
}

// @f4 0x140bffe60  bsmenu/bstinterpolator.inl:81
namespace ns_BSTInterpolator_GetInterpolationValue_float {
extern uint64_t appTimer_uiLastTime;

class GetCurrentPositionFunctor {};
class EaseOutInterpolator {
public:
    float operator()(float fraction) const {
        const float pi = 3.14159265358979323846f;
        return cosf((pi - fraction * pi) * 0.5f);
    }
};

template<class T, class Ease, class ReadCurrent>
class BSTInterpolator {
protected:
    float GetInterpolationValue();
    Ease Interpolate;
    ReadCurrent GetCurr;
    T Start, Finish;
    float fDuration, fStartTime;
    bool bFinished;
};

// src: PC_PDB_2019 0x140bffe60
template<>
float BSTInterpolator<float, EaseOutInterpolator, GetCurrentPositionFunctor>::GetInterpolationValue()
{
    if (bFinished)
        return 1.0f;
    float fraction = 1.0f;
    float current = static_cast<float>(appTimer_uiLastTime);
    float end = fStartTime + fDuration;
    if (!(current >= end))
        fraction = (current - fStartTime) / (end - fStartTime);
    bFinished = current >= end;
    float value = Interpolate(fraction);
    if (value > 1.0f)
        value = 1.0f;
    else if (!(value >= 0.0f))
        value = 0.0f;
    return value;
}
}   // namespace ns_BSTInterpolator_GetInterpolationValue_float

// @f4 0x140bfff60  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_DisplayItemModel {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_DisplayItemModel(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_DisplayItemModel(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 96);
}
}   // namespace ns_BSTArray_InitialReserve_DisplayItemModel

// @f4 0x140bfffb0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_DisplayItemModel {
struct BSTTupleDisplayItemModelTESObjectREFR;  // BSTTuple<DisplayItemModel,TESObjectREFR*>

// BSTArray<BSTTuple<DisplayItemModel,TESObjectREFR*>, BSTArrayHeapAllocator>
struct BSTTupleDisplayItemModelTESObjectREFRArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleDisplayItemModelTESObjectREFRArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 96  /* sizeof(BSTTuple<DisplayItemModel,TESObjectREFR*>) */);
}
}   // namespace ns_BSTArray_MoveItems_DisplayItemModel

// @f4 0x140bfffe0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_nsInventory3DManager {
struct BSTTupleNiPointerNsInventory3DManager_NewInventoryMenuItemLoadTaskNiPoint3;  // BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>

// BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>, BSTArrayHeapAllocator>
struct BSTTupleNiPointerNsInventory3DManager_NewInventoryMenuItemLoadTaskNiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleNiPointerNsInventory3DManager_NewInventoryMenuItemLoadTaskNiPoint3Array::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 24  /* sizeof(BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>) */);
}
}   // namespace ns_BSTArray_MoveItems_nsInventory3DManager

// @f4 0x140c00040  bsdevices/UserEventDefines.h:102
namespace ns_UserEvents_QAlternateControlsKey {
extern int UserEvents_QAlternateControlsKey_local_static_guard;
extern unsigned char UserEvents_QAlternateControlsKey_AlternateControlsKeyStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QAlternateControlsKey_AlternateControlsKeyStr();

void* UserEvents_QAlternateControlsKey()
{
    if ((UserEvents_QAlternateControlsKey_local_static_guard & 1) == 0)
    {
        UserEvents_QAlternateControlsKey_local_static_guard = UserEvents_QAlternateControlsKey_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QAlternateControlsKey_AlternateControlsKeyStr, "AlternateControlsKey");
        atexit_atonexit(atexit_UserEvents_QAlternateControlsKey_AlternateControlsKeyStr);
    }
    return UserEvents_QAlternateControlsKey_AlternateControlsKeyStr;
}
}   // namespace ns_UserEvents_QAlternateControlsKey

// @f4 0x140c000a0  bsdevices/UserEventDefines.h:111
namespace ns_UserEvents_QCloseMenu {
extern int UserEvents_QCloseMenu_local_static_guard;
extern unsigned char UserEvents_QCloseMenu_CloseMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QCloseMenu_CloseMenuStr();

void* UserEvents_QCloseMenu()
{
    if ((UserEvents_QCloseMenu_local_static_guard & 1) == 0)
    {
        UserEvents_QCloseMenu_local_static_guard = UserEvents_QCloseMenu_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QCloseMenu_CloseMenuStr, "CloseMenu");
        atexit_atonexit(atexit_UserEvents_QCloseMenu_CloseMenuStr);
    }
    return UserEvents_QCloseMenu_CloseMenuStr;
}
}   // namespace ns_UserEvents_QCloseMenu

// @f4 0x140c001a0  game/misc/BGSCreatedObjectManager.h:60
namespace ns_BGSCreatedObjectManager_BSTCreatedObjectSmartPointerPolicy_Release_TESForm {
uint8_t TESForm_IsCreated();
void BGSCreatedObjectManager_DecrementRef(char*, char*);
extern char* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSCreatedObjectManager_BSTCreatedObjectSmartPointerPolicy_Release_TESForm(char* apPtr)
{
    if (apPtr != 0) {
        uint8_t result1 = TESForm_IsCreated();
        if (result1 != 0) {
            uint8_t value2 = *((apPtr + 0x1A));
            if (value2 == 0x30) {
                char* value3 = BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
                BGSCreatedObjectManager_DecrementRef(value3, apPtr);
            }
        }
    }
}
}   // namespace ns_BGSCreatedObjectManager_BSTCreatedObjectSmartPointerPolicy_Release_TESForm

// @f4 0x140c00260  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_DisplayItemModel {
struct Elem {
    uint8_t unk00[0x60];
};

struct Arr {
    Elem* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

extern void BaseLoadedInventoryModel_dtor(Elem* elem);

void BSTArray_Remove_DisplayItemModel(Arr* arr, uint32_t aiIndex, uint32_t aiHowMany) {
    uint32_t size = arr->base.size;
    if (aiHowMany == size) {
        Elem* p = arr->data;
        if (p) {
            if (size) {
                size_t i = size;
                do {
                    BaseLoadedInventoryModel_dtor(p);
                    ++p;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
    } else {
        Elem* p = arr->data + aiIndex;
        if (aiHowMany) {
            size_t i = aiHowMany;
            do {
                BaseLoadedInventoryModel_dtor(p);
                ++p;
                --i;
            } while (i);
        }
        arr->base.MoveItems(arr->data, aiIndex, aiIndex + aiHowMany, arr->base.size - aiIndex - aiHowMany, sizeof(Elem));
        arr->base.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_DisplayItemModel

// @f4 0x140c00320  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_nsInventory3DManager {
extern "C" long _InterlockedDecrement(long volatile* value);

namespace nsInventory3DManager {
class NewInventoryMenuItemLoadTask {
public:
    virtual ~NewInventoryMenuItemLoadTask();

    long DecRefCount() {
        return _InterlockedDecrement(&refCount);
    }

private:
    unsigned char taskState[0x28];
    long refCount;
};
}

template <class T> class NiPointer {
public:
    ~NiPointer() {
        T* task = ptr;
        if (task) {
            const long newRefCount = task->DecRefCount();
            if (newRefCount == 0)
                delete task;
        }
    }

private:
    T* ptr;
};

template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};
typedef BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> LoadEntry;

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<LoadEntry, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Remove(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x140c00320
void BSTArray<LoadEntry, BSTArrayHeapAllocator>::Remove(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef LoadEntry Item;
    if (aiHowMany == size) {
        Item* item = static_cast<Item*>(data);
        if (item) {
            const unsigned total = size;
            for (unsigned i = 0; i < total; ++i)
                item[i].~Item();
            size = 0;
        }
    } else {
        Item* item = static_cast<Item*>(data) + aiIndex;
        if (aiHowMany) {
            size_t count = aiHowMany;
            do {
                item->~Item();
                ++item;
            } while (--count);
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(Item));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_nsInventory3DManager

// @f4 0x140c00410  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_nsInventory3DManager {
// An element of 24 bytes.
struct Entry18
{
	uint64_t m_value00;
	uint64_t m_value08;
	uint64_t m_value10;
};

// An iterator over the array: a pointer to the element.
struct EntryIterator
{
	EntryIterator(Entry18* a_entry) : m_entry(a_entry) {}

	Entry18* m_entry;
};

// A BSTArray of 24-byte elements.
struct EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase
{

	void BSTArray_Remove_nsInventory3DManager(uint32_t a_index, uint32_t a_count);
	EntryIterator BSTArray_RemoveAt_nsInventory3DManager(const EntryIterator& a_where);
};

// Removes the element the iterator points at and returns an iterator to the element that took its place.
EntryIterator EntryArray::BSTArray_RemoveAt_nsInventory3DManager(const EntryIterator& aWhere)
{
	uint32_t index = (uint32_t)(aWhere.m_entry - (Entry18*)data);
	BSTArray_Remove_nsInventory3DManager(index, 1);
	if (size == 0)
		return EntryIterator(0);
	return EntryIterator((Entry18*)data + index);
}
}   // namespace ns_BSTArray_RemoveAt_nsInventory3DManager

// @f4 0x140c004a0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_BSTTuple_NiPointer_nsInventory3DManager_NewInventoryMenuItemLoadTask_NiPoint3_BSTArrayIterator {
// An element of 24 bytes.
struct Entry18
{
	uint64_t m_value00;
	uint64_t m_value08;
	uint64_t m_value10;
};

// An iterator over the array: a pointer to the element.
struct EntryIterator
{
	EntryIterator(Entry18* a_entry) : m_entry(a_entry) {}

	Entry18* m_entry;
};

// A BSTArray of 24-byte elements.
struct EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase
{

	void BSTArray_RemoveFast_BSTTuple_NiPointer_nsInventory3DManager_NewInventoryMenuItemLoadTask_NiPoint3_uint(uint32_t a_index, uint32_t a_count);
	EntryIterator BSTArray_RemoveFast_BSTTuple_NiPointer_nsInventory3DManager_NewInventoryMenuItemLoadTask_NiPoint3_BSTArrayIterator(const EntryIterator& a_where);
};

// Removes the element the iterator points at and returns an iterator to the element that took its place.
EntryIterator EntryArray::BSTArray_RemoveFast_BSTTuple_NiPointer_nsInventory3DManager_NewInventoryMenuItemLoadTask_NiPoint3_BSTArrayIterator(const EntryIterator& aWhere)
{
	uint32_t index = (uint32_t)(aWhere.m_entry - (Entry18*)data);
	BSTArray_RemoveFast_BSTTuple_NiPointer_nsInventory3DManager_NewInventoryMenuItemLoadTask_NiPoint3_uint(index, 1);
	if (size == 0)
		return EntryIterator(0);
	return EntryIterator((Entry18*)data + index);
}
}   // namespace ns_BSTArray_RemoveFast_BSTTuple_NiPointer_nsInventory3DManager_NewInventoryMenuItemLoadTask_NiPoint3_BSTArrayIterator

// @f4 0x140c00530  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTTuple_NiPointer_nsInventory3DManager_NewInventoryMenuItemLoadTask_NiPoint3_uint {
extern "C" long _InterlockedDecrement(long volatile* value);

namespace nsInventory3DManager {
class NewInventoryMenuItemLoadTask {
public:
    virtual ~NewInventoryMenuItemLoadTask();

    long DecRefCount() {
        return _InterlockedDecrement(&refCount);
    }

private:
    unsigned char taskState[0x28];
    long refCount;
};
}

template <class T> class NiPointer {
public:
    ~NiPointer() {
        T* task = ptr;
        if (task) {
            const long newRefCount = task->DecRefCount();
            if (newRefCount == 0)
                delete task;
        }
    }

private:
    T* ptr;
};

template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};
typedef BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> LoadEntry;

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<LoadEntry, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x140c00530
void BSTArray<LoadEntry, BSTArrayHeapAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef LoadEntry Item;
    const unsigned remaining = size - aiIndex - aiHowMany;
    const unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    Item* item = static_cast<Item*>(data) + aiIndex;
    for (unsigned int i = 0; i < aiHowMany; ++i)
        item[i].~Item();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(Item));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTTuple_NiPointer_nsInventory3DManager_NewInventoryMenuItemLoadTask_NiPoint3_uint

// @f4 0x140c00710  game/interface/menus/WorkshopMenu.h:233
namespace ns_WorkshopMenuGeometry_Update {
extern int64_t appTimer_uiLastTime;
extern const float real_5f800000;
extern const float real_3a83126f;

void* NiAVObject_Update(void*, void*);

struct UpdateData
{
    float m0; // +0x0
    uint64_t m8; // +0x8
    uint64_t m10; // +0x10
    uint32_t m18; // +0x18
};

class NiNode;
class WorkshopMenuGeometry
{
public:
    bool IAnimationGraphManagerHolder_UpdateAnimationGraphManager_float(float a);
    void Update(float afDeltaTime);

    bool pad0[0x20];
    NiNode* spdbGlass;
    NiNode* spDisplay3DRoot;
};

void WorkshopMenuGeometry::Update(float afDeltaTime)
{
    IAnimationGraphManagerHolder_UpdateAnimationGraphManager_float(afDeltaTime);
    UpdateData updateData;
    updateData.m0 = (float)appTimer_uiLastTime;
    if (appTimer_uiLastTime < 0)
        updateData.m0 += real_5f800000;
    updateData.m0 *= real_3a83126f;
    updateData.m10 = 1;
    updateData.m8 = 0;
    updateData.m18 = 0;
    NiAVObject_Update(spdbGlass, &updateData);
}
}   // namespace ns_WorkshopMenuGeometry_Update

// @f4 0x140c008f0  game/interface/menus/WorkshopMenu.cpp:310
namespace ns_nsWorkshopMenu_WorkshopMenuPromptRequest_onPromptPressed {
struct PromptState;
struct WorkshopContext;
struct WorkshopMenuSystem;

extern PromptState* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern WorkshopContext* pPlayer_2;
extern WorkshopMenuSystem* BSTSingletonSDMBase_pinstanceS_PlayerControls;

enum WorkshopPromptEvent : unsigned char {
    kWorkshopPromptRequested = 4
};

extern bool BSInputEnableManager_UserEventEnabled(PromptState*, int);
extern void PlayerCharacter_StopDialogueCamera(WorkshopContext*, int, int);
extern void Workshop_StartNearbyWorkshop(WorkshopPromptEvent*);
extern void PlayerControls_ClearTogglePOV(WorkshopMenuSystem*);

void nsWorkshopMenu_WorkshopMenuPromptRequest_onPromptPressed(void*)
{
    if (BSInputEnableManager_UserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 1)) {
        PlayerCharacter_StopDialogueCamera(pPlayer_2, 0, 0);
        WorkshopPromptEvent status = kWorkshopPromptRequested;
        Workshop_StartNearbyWorkshop(&status);
        PlayerControls_ClearTogglePOV(BSTSingletonSDMBase_pinstanceS_PlayerControls);
    }
}
}   // namespace ns_nsWorkshopMenu_WorkshopMenuPromptRequest_onPromptPressed

// @f4 0x140c00960  VC/Memory:1432
namespace ns_std_unique_ptr_reset_WorkshopMenu {
class FXWorkshopMenu
{
public:
    virtual void* DeletingDtor(uint32_t flags);
};

struct Holder
{
    FXWorkshopMenu* ptr;
};

void std_unique_ptr_reset_WorkshopMenu(Holder* self, FXWorkshopMenu* _Ptr)
{
    if (_Ptr != self->ptr)
    {
        if (self->ptr)
            self->ptr->DeletingDtor(1);
        self->ptr = _Ptr;
    }
}
}   // namespace ns_std_unique_ptr_reset_WorkshopMenu

// @f4 0x142a8db90  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_WorkshopMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_WorkshopMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_WorkshopMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_WorkshopMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_WorkshopMenu

// @f4 0x142a8dbc0  bsmain/bspointerhandlemanager.h:614
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void BSReadWriteLock_ctor(void *object);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_WorkshopMenu() { BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock); }

// @f4 0x142a8dbd0  bsresource/BSResourceEntryDB.h:534
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a8dc20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_WorkshopMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_WorkshopMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_WorkshopMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_WorkshopMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_WorkshopMenu

// @f4 0x142a8dc30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_WorkshopMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_WorkshopMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_WorkshopMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_WorkshopMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_WorkshopMenu

// @f4 0x142a8dc40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_WorkshopMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_WorkshopMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_WorkshopMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_WorkshopMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_WorkshopMenu

// @f4 0x142a8dc50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_WorkshopMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_WorkshopMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_WorkshopMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_WorkshopMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_WorkshopMenu

// @f4 0x142a8dc60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_WorkshopMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_WorkshopMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_WorkshopMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_WorkshopMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_WorkshopMenu

// @f4 0x142a8dc70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_WorkshopMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_WorkshopMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_WorkshopMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_WorkshopMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_WorkshopMenu

// @f4 0x142a8dc80  bscore/bscoremath.h:47
namespace ns_init_DEG_15_WorkshopMenu {
extern float DEG_1_WorkshopMenu;
extern float DEG_15_WorkshopMenu;

// Derives one global setting from another at startup.
void init_DEG_15_WorkshopMenu()
{
    DEG_15_WorkshopMenu = DEG_1_WorkshopMenu * 15.0f;
}
}   // namespace ns_init_DEG_15_WorkshopMenu

// @f4 0x142a8dca0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_WorkshopMenu {
extern float DEG_TO_RAD_WorkshopMenu;
extern float DEG_1_WorkshopMenu;

void init_DEG_1_WorkshopMenu()
{
    DEG_1_WorkshopMenu = DEG_TO_RAD_WorkshopMenu;
}
}   // namespace ns_init_DEG_1_WorkshopMenu

// @f4 0x142a8dcc0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_WorkshopMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_WorkshopMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_WorkshopMenu, 0);
}

// @f4 0x142a8dd30  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_WorkshopMenu {
extern float fHk2BSScaleSC_WorkshopMenu;
extern float fBS2HkScaleSC_WorkshopMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_WorkshopMenu()
{
    fBS2HkScaleSC_WorkshopMenu = 1.0f / fHk2BSScaleSC_WorkshopMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_WorkshopMenu

// @f4 0x142a8dd50  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_WorkshopMenu {
extern float DEG_15_WorkshopMenu;
extern float fMaxAngleToConsiderForwardC_WorkshopMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_WorkshopMenu()
{
    fMaxAngleToConsiderForwardC_WorkshopMenu = DEG_15_WorkshopMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_WorkshopMenu

// @f4 0x142a8dd70  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_WorkshopMenu {
extern float DEG_1_WorkshopMenu;
extern float fSmallAngleS_WorkshopMenu;

void init_Movement_Constants_fSmallAngleS_WorkshopMenu()
{
    fSmallAngleS_WorkshopMenu = DEG_1_WorkshopMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_WorkshopMenu

// @f4 0x142a8dd90  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_WorkshopMenu {
extern float DEG_1_WorkshopMenu;
extern float fSmallAngleSpeedS_WorkshopMenu;

void init_Movement_Constants_fSmallAngleSpeedS_WorkshopMenu()
{
    fSmallAngleSpeedS_WorkshopMenu = DEG_1_WorkshopMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_WorkshopMenu

// @f4 0x142a8e3d0  game/interface/menus/WorkshopMenu.cpp:69
namespace ns_init_g_WorkshopMenuFactory {
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_WorkshopMenu_g_pWorkshopMenuNameA_CreateMenu();

uint64_t init_g_WorkshopMenuFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
    {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }

    return UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "WorkshopMenu", (void*)&TMenuFactory_WorkshopMenu_g_pWorkshopMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_WorkshopMenuFactory

// @f4 0x142a8e470  game/interface/menus/WorkshopMenu.cpp:356
namespace ns_init_nsWorkshopMenu_spInputLayer {
void atexit_atonexit(void (*)());
void atexit_nsWorkshopMenu_spInputLayer();

void init_nsWorkshopMenu_spInputLayer()
{
    atexit_atonexit(atexit_nsWorkshopMenu_spInputLayer);
}
}   // namespace ns_init_nsWorkshopMenu_spInputLayer

// @f4 0x142a8e480  game/interface/menus/WorkshopMenu.cpp:294
namespace ns_init_nsWorkshopMenu_strItemScrapped {
class BSFixedString;

extern BSFixedString strItemScrapped;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_nsWorkshopMenu_strItemScrapped();

// src: The initializer's string literal supplies the name.
void InitializeItemScrappedFixedString()
{
    BSFixedString_ctor_char(&strItemScrapped, "ItemScrapped");
    atexit_atonexit(atexit_nsWorkshopMenu_strItemScrapped);
}
}   // namespace ns_init_nsWorkshopMenu_strItemScrapped

// @f4 0x142a8e4b0  game/interface/menus/WorkshopMenu.cpp:296
class BSFixedString;

extern BSFixedString strPlacementStatusChanged;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_nsWorkshopMenu_strPlacementStatusChanged();

// src: The initializer's string literal supplies the name.
void InitializePlacementStatusChangedFixedString()
{
    BSFixedString_ctor_char(&strPlacementStatusChanged, "PlacementStatusChanged");
    atexit_atonexit(atexit_nsWorkshopMenu_strPlacementStatusChanged);
}

// @f4 0x142a8e4e0  game/interface/menus/WorkshopMenu.cpp:293
namespace ns_init_nsWorkshopMenu_strUpdateButtons {
struct BSFixedString;
extern BSFixedString strUpdateButtons;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_nsWorkshopMenu_strUpdateButtons();
int atexit_atonexit(void (*function)());

// Builds the global "Update Buttons" string and schedules its release.  src: STRING "Update Buttons"
int init_nsWorkshopMenu_strUpdateButtons()
{
    BSFixedString_ctor_char(&strUpdateButtons, "Update Buttons");
    return atexit_atonexit(atexit_nsWorkshopMenu_strUpdateButtons);
}
}   // namespace ns_init_nsWorkshopMenu_strUpdateButtons

// @f4 0x142a8e510  game/interface/menus/WorkshopMenu.cpp:295
namespace ns_init_nsWorkshopMenu_strWorkshopMenu3D {
class BSFixedString;

extern BSFixedString strWorkshopMenu3D;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_nsWorkshopMenu_strWorkshopMenu3D();

// src: The initializer's string literal supplies the name.
void InitializeWorkshopMenu3DFixedString()
{
    BSFixedString_ctor_char(&strWorkshopMenu3D, "WorkshopMenu3D");
    atexit_atonexit(atexit_nsWorkshopMenu_strWorkshopMenu3D);
}
}   // namespace ns_init_nsWorkshopMenu_strWorkshopMenu3D

// @f4 0x142a8e540  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_WorkshopMenu {
extern float fBS2HkScaleSC_WorkshopMenu;
extern float vBS2HkScaleSC_WorkshopMenu;
extern float vBS2HkScaleSC_m128_f32_1_WorkshopMenu;
extern float vBS2HkScaleSC_m128_f32_2_WorkshopMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_WorkshopMenu()
{
    vBS2HkScaleSC_WorkshopMenu = fBS2HkScaleSC_WorkshopMenu;
    vBS2HkScaleSC_m128_f32_1_WorkshopMenu = fBS2HkScaleSC_WorkshopMenu;
    vBS2HkScaleSC_m128_f32_2_WorkshopMenu = fBS2HkScaleSC_WorkshopMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_WorkshopMenu

// @f4 0x142a8e570  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_WorkshopMenu {
extern float fHk2BSScaleSC_WorkshopMenu;
extern float vHk2BSScaleSC_WorkshopMenu;
extern float vHk2BSScaleSC_m128_f32_1_WorkshopMenu;
extern float vHk2BSScaleSC_m128_f32_2_WorkshopMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_WorkshopMenu()
{
    vHk2BSScaleSC_WorkshopMenu = fHk2BSScaleSC_WorkshopMenu;
    vHk2BSScaleSC_m128_f32_1_WorkshopMenu = fHk2BSScaleSC_WorkshopMenu;
    vHk2BSScaleSC_m128_f32_2_WorkshopMenu = fHk2BSScaleSC_WorkshopMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_WorkshopMenu

// @f4 0x142bd1d90
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_WorkshopMenu {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_WorkshopMenu()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_WorkshopMenu

// @f4 0x142bd1df0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_WorkshopMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_WorkshopMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_WorkshopMenu

// @f4 0x142bd1e00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_WorkshopMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_WorkshopMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_WorkshopMenu

// @f4 0x142bd1e10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_WorkshopMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_WorkshopMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_WorkshopMenu

// @f4 0x142bd1e20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_WorkshopMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_WorkshopMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_WorkshopMenu

// @f4 0x142bd1e30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_WorkshopMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_WorkshopMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_WorkshopMenu

// @f4 0x142bd1e40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_WorkshopMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_WorkshopMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_WorkshopMenu

// @f4 0x142bd1e50
namespace ns_atexit_UserEvents_QAlternateControlsKey_AlternateControlsKeyStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QAlternateControlsKey_AlternateControlsKeyStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QAlternateControlsKey_AlternateControlsKeyStr() { BSFixedString_dtor(&UserEvents_QAlternateControlsKey_AlternateControlsKeyStr); }
}   // namespace ns_atexit_UserEvents_QAlternateControlsKey_AlternateControlsKeyStr

// @f4 0x142bd1e60
namespace ns_atexit_UserEvents_QCloseMenu_CloseMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QCloseMenu_CloseMenuStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QCloseMenu_CloseMenuStr() { BSFixedString_dtor(&UserEvents_QCloseMenu_CloseMenuStr); }
}   // namespace ns_atexit_UserEvents_QCloseMenu_CloseMenuStr

// @f4 0x142bd2270
namespace ns_atexit_nsWorkshopMenu_spInputLayer {
struct SharedData;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern SharedData* nsWorkshopMenu_spInputLayer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
int BSInputEnableLayer_DecRef(SharedData* data);

// Static cleanup: drop the global's reference and free its block when it was the last one.
void atexit_nsWorkshopMenu_spInputLayer()
{
    SharedData* data = nsWorkshopMenu_spInputLayer;
    if (data && BSInputEnableLayer_DecRef(data) == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(data, false);
    }
}
}   // namespace ns_atexit_nsWorkshopMenu_spInputLayer

// @f4 0x142bd22d0
namespace ns_atexit_nsWorkshopMenu_strItemScrapped {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strItemScrapped;
void BSFixedString_dtor(void *object);

void atexit_nsWorkshopMenu_strItemScrapped() { BSFixedString_dtor(&strItemScrapped); }
}   // namespace ns_atexit_nsWorkshopMenu_strItemScrapped

// @f4 0x142bd22e0
namespace ns_atexit_nsWorkshopMenu_strPlacementStatusChanged {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strPlacementStatusChanged;
void BSFixedString_dtor(void *object);

void atexit_nsWorkshopMenu_strPlacementStatusChanged() { BSFixedString_dtor(&strPlacementStatusChanged); }
}   // namespace ns_atexit_nsWorkshopMenu_strPlacementStatusChanged

// @f4 0x142bd22f0
namespace ns_atexit_nsWorkshopMenu_strUpdateButtons {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strUpdateButtons;
void BSFixedString_dtor(void *object);

void atexit_nsWorkshopMenu_strUpdateButtons() { BSFixedString_dtor(&strUpdateButtons); }
}   // namespace ns_atexit_nsWorkshopMenu_strUpdateButtons

// @f4 0x142bd2300
namespace ns_atexit_nsWorkshopMenu_strWorkshopMenu3D {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strWorkshopMenu3D;
void BSFixedString_dtor(void *object);

void atexit_nsWorkshopMenu_strWorkshopMenu3D() { BSFixedString_dtor(&strWorkshopMenu3D); }
}   // namespace ns_atexit_nsWorkshopMenu_strWorkshopMenu3D
