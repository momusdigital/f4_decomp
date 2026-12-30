#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "Actor.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiMatrix3.h"
#include "Scaleform_GFx_Value.h"
#include <new>
#include <xmmintrin.h>
#include "shared/BGSEquipIndex.h"
#include "types/ApplyColorUpdateEvent.h"
#include "enums/BackgroundColorTypes.h"

template<class T> class NiPointer {
    T *m_pObject;
public:
    NiPointer() : m_pObject(0) {}
};
class BSFixedStringCS {
    BSStringPool::Entry *pData;
public:
    BSFixedStringCS(const char *);
    ~BSFixedStringCS();
};
class BSInputEnableManager;
class PlayerControls;
class VATS;
class TESObjectWEAP;
template<class T> class BGSObjectInstanceT;
class PlayerCharacter : public Actor {};
class BSInputEnableLayer {
public:
    unsigned uiLayerID, uiRefCount;
};
class BSTSmallArrayHeapAllocatorCore {
public:
    unsigned capacity;
    bool Allocate(unsigned, unsigned, unsigned);
    bool Reallocate(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
};
template<int Bytes> class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union {
        void *data;
        unsigned char ExtendedBuffer[Bytes];
    };
    BSTSmallArrayHeapAllocator() { capacity = 0x80000000u; }
};
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_26_vftable[], *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128_vftable[], *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_896_vftable[], *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_2944_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
struct SmallReserveFunctor {
    const void **vtable;
    BSTSmallArrayHeapAllocatorCore *allocator;
};
template<class T, int N> class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T)*N> > {
    static const void **reserveTable() {
        // Each inline buffer size has its own allocator table.
        static_assert(N * sizeof(T) == 26 || N * sizeof(T) == 128 ||
                      N * sizeof(T) == 896 || N * sizeof(T) == 2944, "Unknown inline storage");
        switch (N * sizeof(T)) {
        case 26: return BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_26_vftable;
        case 128: return BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128_vftable;
        case 896: return BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_896_vftable;
        default: return BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_2944_vftable;
        }
    }
public:
    __forceinline BSTSmallArray() {
        SmallReserveFunctor allocator = { reserveTable(), this };
        InitialReserve(reinterpret_cast<const BSTArrayBase::IAllocatorFunctor &>(allocator), N, sizeof(T));
        allocator.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    }
    void resize(unsigned count) {
        if (size != count) {
            unsigned available = capacity & 0x7fffffff;
            if (available < count) {
                if (!available) {
                    if (!Allocate(count, sizeof(T), N * sizeof(T))) return;
                } else if (!Reallocate(count, size, 0, 0, sizeof(T), N * sizeof(T))) return;
            }
        }
        size = count;
    }
    T &operator[](unsigned i) {
        return static_cast<T *>((capacity & 0x80000000u) ? ExtendedBuffer : data)[i];
    }
};

namespace Scaleform {
class RefCountImplCore {
public:
    virtual ~RefCountImplCore();
    volatile int RefCount;  // The reference count is shared across threads.
    RefCountImplCore() : RefCount(1) {}
};
class RefCountVImpl : public RefCountImplCore {
public:
    void AddRef();
};
namespace GFx {
class Movie : public RefCountVImpl {};
class FunctionHandler {
public:
    struct Params;
};
class Value::ObjectInterface {
public:
    void ObjectRelease(Value *, void *);
};
}
template<class T> class Ptr {
public:
    T *pObject;
    Ptr(T *p) { if (p) p->AddRef(); pObject = p; }
};
}
using Scaleform::GFx::Movie;
using Scaleform::GFx::Value;
class ManagedValue : public Value {
public:
    enum InitType { Uninitialized };
    ManagedValue(InitType) {}
    ManagedValue() { pObjectInterface = 0; Type = VT_Undefined; }
    ManagedValue(float number) {
        pObjectInterface = 0;
        Type = VT_Number;
        mValue.NValue = number;
    }
    bool IsManagedValue() const { return ((unsigned(Type) >> 6) & 1) != 0; }
    __forceinline ~ManagedValue() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = VT_Undefined;
    }
};

class UsesBSGFXFunctionHandler {
    void *functions[3];
public:
    template<class Owner>
    void AddFunction(Owner &, void (Owner::*)(const Scaleform::GFx::FunctionHandler::Params &),
                     const BSFixedStringCS &, const Value &);
};
class BSGFxObject : public Value, public UsesBSGFXFunctionHandler {
public:
};
// GetMember receives a hidden result pointer after the object and returns it to the child constructor.
extern ManagedValue *BSGFxObject_GetMember(const BSGFxObject *self, ManagedValue *result, const char *name);
struct ChildValue : ManagedValue {
    ChildValue() : ManagedValue(Uninitialized) {}
    const Value &get(const BSGFxObject *self, const char *name) {
        return *BSGFxObject_GetMember(self, this, name);
    }
};
class BSGFxDisplayObject : public BSGFxObject {
public:
    virtual ~BSGFxDisplayObject();
    BSGFxDisplayObject *pParentDisplayObject;
    unsigned __int64 InitialState;
};
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    BSGFxObject ShaderFX;
    BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator> ShaderFXObjectsA;
    int eHUDColorType, eBackgroundColorType;
    BSGFxShaderFXTarget(const Movie &, const char *);
    BSGFxShaderFXTarget(const Value &);
    static __forceinline void AddShaderObject(BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator> &objects,
                                               BSGFxShaderFXTarget *object) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&objects);
        unsigned index = objects.AddUninitialized(allocator, objects.capacity, sizeof(object));
        new (static_cast<BSGFxShaderFXTarget **>(objects.data) + index) BSGFxShaderFXTarget *(object);
    }
};
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    bool InputEventHandlingEnabled;
    BSInputEventUser() : InputEventHandlingEnabled(true) {}
};
class WeaponFiredEvent;
struct TESContainerChangedEvent;
class SWFToCodeFunctionHandler : public Scaleform::RefCountImplCore {
public:
    void RegisterCodeObject(Movie &, Value &);
};
extern const NiMatrix3 NiMatrix3_IDENTITY;
namespace VATSCamera {
class Camera {
    __declspec(align(16)) unsigned char cameraState[192];
public:
    Camera();
};
struct StateOutput {
    NiMatrix3 Rotation;
    NiPoint3 Translation;
    float fFOV;
    StateOutput() {
        _mm_store_ps(Rotation.m_pEntry[0].m_pt, _mm_load_ps(NiMatrix3_IDENTITY.m_pEntry[0].m_pt));
        _mm_store_ps(Rotation.m_pEntry[1].m_pt, _mm_load_ps(NiMatrix3_IDENTITY.m_pEntry[1].m_pt));
        _mm_store_ps(Rotation.m_pEntry[2].m_pt, _mm_load_ps(NiMatrix3_IDENTITY.m_pEntry[2].m_pt));
        Translation = NiPoint3::ZERO;
        fFOV = 0.0f;
    }
};
}
class VATSCommand {
public:
    long uiRefCount;
    unsigned char commandState[300];
    void *operator new(size_t bytes) { return MemoryManager::Instance().Allocate(bytes, 0, false); }
    VATSCommand();
};
struct CommandPtr {
    VATSCommand *pCommand;
    CommandPtr(VATSCommand *p = 0) : pCommand(p) {
        if (p) _InterlockedIncrement(&p->uiRefCount);
    }
};
class BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent {
    unsigned __int64 state[7];
public:
    BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent();
};
class ShowingVATSCritAnim {};
template<class T> class BSTValueRequestEvent;
class BSTGlobalEvent {
public:
    template<class T> class EventSource {
    public:
        void *eventState[2];
        BSTEventSource<T> source;
        EventSource(void *);
    };
    void *globalState[2];
    void *EventSourceSDMKiller;
};
typedef BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim> > CritEventSource;
extern CritEventSource *BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim;
extern CritEventSource BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingVATSCritAnim;
extern BSTGlobalEvent *BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
// Registration takes the event source subobject and its sink.
extern void BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_RegisterSink(void *self, void *pSink);
extern void BSTValueEventSource_ShowingVATSCritAnim_BroadcastEvent(void *self);

template<class T> class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> > {
    struct OptionalFlag {
        bool value, present;
        OptionalFlag() : value(false), present(true) {}
    } OptionalValue;
    struct EventLock : BSSpinLock {
        EventLock() {
            owningThread = 0;
            lockCount = 0;
        }
    } DataLock;
public:
    __forceinline BSTValueEventSource() : DataLock() {

        if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim)
            BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingVATSCritAnim) CritEventSource(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->EventSourceSDMKiller);
        BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_RegisterSink(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim->source, this);
        BSTValueEventSource_ShowingVATSCritAnim_BroadcastEvent(this);
    }
};

class TESObjectWEAP {
public:
    unsigned char formData[408];
    struct Data {
        unsigned char instanceProperties[311];
        signed char eType;
    } WeaponData;
};
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long uiRefCount;
};
template<class T> class BGSObjectInstanceT {
public:
    T *pObject;
    TBO_InstanceData *spInstanceData;
    ~BGSObjectInstanceT() {
        TBO_InstanceData *data = spInstanceData;
        if (data && !_InterlockedDecrement(&data->uiRefCount))
            delete data;
    }
};
// GetCurrentWeapon takes the actor first and writes the returned instance through the second argument.
extern BGSObjectInstanceT<TESObjectWEAP> *Actor_GetCurrentWeapon(const Actor *self,
    BGSObjectInstanceT<TESObjectWEAP> *result, BGSEquipIndex index);
struct CommandActor {
    Actor *actor;
    CommandActor(Actor *p) : actor(p) { if (p) p->BSHandleRefObject::IncRefCount(); }
    ~CommandActor() { if (actor) actor->BSHandleRefObject::DecRefCount(); }
};

extern BSInputEnableManager *BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern PlayerControls *BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern VATS *BSTSingletonSDMBase_pinstanceS_VATS;
extern PlayerCharacter *pPlayer_2;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern const unsigned VATSMenuPrivate_TargetableParts[16];
extern float fVATSPartChanceUpdateSec_uValue_str, fVATSOcclusionQueryIssueSec_uValue_str, fVATSPartSelectDistanceWeight_uValue_str, fVATSMeleeMaxDistance_uValue_str, fVATSMeleeValidDistExtension_uValue_str;
extern bool bVATSMovementEvents_uValue_str;
extern unsigned __int64 NiPoint2_ZERO;
// The layer output is passed by address, followed by the name.
extern bool BSInputEnableManager_AllocateNewLayer(BSInputEnableManager *self, void * arpNewLayer, char const * asDebugName);
extern void BSInputEnableManager_EnableUserEvent(BSInputEnableManager *self, unsigned int auiLayer, unsigned int auiUserEventFlags, bool abEnable, int aeSenderID);
extern void BSInputEnableManager_EnableOtherEvent(BSInputEnableManager *self, unsigned int auiLayer, unsigned int auiOtherEventFlags, bool abEnable, int aeSenderID);
extern void PlayerControls_SetupHeldStatesForForceRelease(PlayerControls *self);
extern void BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes(BSGFxShaderFXTarget *self, int aeColorType, float aBackgroundRectScale);
extern void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(BSGFxShaderFXTarget *self, int aeColorType, float aBrightness);
// SetMember takes the address of the numeric movie value.
extern bool BSGFxObject_SetMember_Scaleform(BSGFxObject *self, char const * name, void * val);
extern class Actor * PlayerCharacter_GetActorDoingPlayerCommand(PlayerCharacter *self);
extern void Actor_SetCommandState(Actor *self, bool abFlag, bool abWorkShopCommandMode);
extern void VATS_ClearCommandList(VATS *self);
extern void VATS_CreateVATSLight(VATS *self);
extern int ActionPoints_GetAttackAction(int aeWeaponType);
extern bool ActionPoints_IsMeleeAttackAction(int aeAction);
extern bool BGSEntryPoint_HandleEntryPoint(int entryPoint, Actor *actor, ...);
class ImageSpaceModifierInstance;

namespace VATSMenuPrivate {
class VatsMenuObj;
class ASFunctionHandler : public SWFToCodeFunctionHandler {
    VatsMenuObj &refVatsMenuObj;
public:
    ASFunctionHandler(VatsMenuObj &menu) : refVatsMenuObj(menu) {}
    virtual ~ASFunctionHandler();
};
struct GameState {
    float fWorldFOV, fActionPointRestoreMult;
    bool bCullFirstPerson, bCullBloodSplatter;
    GameState() : fWorldFOV(0), fActionPointRestoreMult(100), bCullFirstPerson(false), bCullBloodSplatter(false) {}
};
struct ThumbstickInputHandler {
    unsigned __int64 Input;
    float fHeldTimeSec;
    bool bInputAllowed;
    ThumbstickInputHandler() : Input(NiPoint2_ZERO), fHeldTimeSec(0), bInputAllowed(true) {}
};
struct TargetHeading;
struct PartInfo { unsigned __int64 partState[7]; };
struct ActionInfo { unsigned __int64 actionState[7]; };
class VatsMenuObj : public BSGFxShaderFXTarget, public BSInputEventUser,
                    public BSTEventSink<WeaponFiredEvent>, public BSTEventSink<TESContainerChangedEvent> {
    Scaleform::Ptr<Movie> spMovie;
    ManagedValue ASCodeObj;
    GameState GState;
    ASFunctionHandler ASHandler;
    VATSCamera::Camera Camera;
    VATSCamera::StateOutput SavedCameraState;
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> TargetsA;
    BSTArray<TargetHeading, BSTArrayHeapAllocator> TargetsByHeadingA;
    BSTSmallArray<bool, 26> BodyPartTargetableA;
    class FXPartInfo;
    BSTSmallArray<FXPartInfo *, 16> FXPartsA;
    BSTSmallArray<PartInfo, 16> TargetBodyPartsA;
    BSTSmallArray<BSTSmallArray<ActionInfo, 3>, 16> QueuedActions;
    unsigned uiHeadingTargetIndex, uiSelectedPartIndex;
    int eStateIndex;
    NiPointer<ImageSpaceModifierInstance> spMenuImagespace;
    BSGFxShaderFXTarget ResistancesInstance, ResistanceBracketsInstance, ApplyCriticalInstance, FourLeafInstance;
    BSInputEnableLayer *spInputLayer;
    CommandPtr spPredictionCommand, spPrevPlaybackCommand;
    ThumbstickInputHandler PartSelectionInput, TargetSelectionInput;
    BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent CurrentPerkVB;
    BSTValueEventSource<ShowingVATSCritAnim> ShowingCritAnimation;
    float fTransitionDurationSec, fTransitionElapsedSec, fTransitionBeginTimeMult, fTransitionEndTimeMult;
    float fPrevActionPoints, fPrevCriticalCharge;
    unsigned uiPrevCriticalCount;
    float fPartChanceUpdateTimer, fOccQueryIssueTimer, fTargetSelectTimer, fUpdateTargetsTimer;
    float MeleeMaxStraightLineDist, MeleeMaxValidDistance, MeleeMinDistToApplyDmgBonus, MeleeDmgMultAtMaxDist;
    bool bWantFreeLook, bExitInputPressed, bCameraFocusedOnPart, bMeleeAttacking, bPlayerCoverPeeking;
    void OnCritAnimationComplete(const Scaleform::GFx::FunctionHandler::Params &);
public:
    virtual ~VatsMenuObj();
    VatsMenuObj(Movie &arMovie);
};
static_assert(sizeof(VatsMenuObj) == 5600, "Menu layout");

// src: PC_PDB_2019 0x140bd5f20
VatsMenuObj::VatsMenuObj(Movie &arMovie)
    : BSGFxShaderFXTarget(arMovie, "root1.MenuInstance"), spMovie(&arMovie), ASHandler(*this),
      uiHeadingTargetIndex(~0u), uiSelectedPartIndex(~0u), eStateIndex(8),
      ResistancesInstance(ChildValue().get(this, "ResistancesInstance")),
      ResistanceBracketsInstance(ChildValue().get(this, "ResistanceBracketsInstance")),
      ApplyCriticalInstance(ChildValue().get(this, "ApplyCriticalInstance")),
      FourLeafInstance(ChildValue().get(this, "FourLeafInstance")),
      spInputLayer(0), spPredictionCommand(new VATSCommand),
      fTransitionDurationSec(0), fTransitionElapsedSec(0), fTransitionBeginTimeMult(0), fTransitionEndTimeMult(0),
      fPrevActionPoints(0), fPrevCriticalCharge(0), uiPrevCriticalCount(0),
      fPartChanceUpdateTimer(fVATSPartChanceUpdateSec_uValue_str), fOccQueryIssueTimer(fVATSOcclusionQueryIssueSec_uValue_str),
      fTargetSelectTimer(0), fUpdateTargetsTimer(0), MeleeMaxStraightLineDist(0), MeleeMaxValidDistance(0),
      MeleeMinDistToApplyDmgBonus(0), MeleeDmgMultAtMaxDist(0), bWantFreeLook(false), bExitInputPressed(false),
      bCameraFocusedOnPart(false), bMeleeAttacking(false), bPlayerCoverPeeking(false) {
    BSInputEnableManager_AllocateNewLayer(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, &spInputLayer, "VATS Menu Input Layer");
    BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, spInputLayer->uiLayerID, ~0u, false, 2);
    BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, spInputLayer->uiLayerID, 0x80a, true, 2);
    if (bVATSMovementEvents_uValue_str)
        BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, spInputLayer->uiLayerID, 1, true, 2);
    BSInputEnableManager_EnableOtherEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, spInputLayer->uiLayerID, 0x20, false, 2);
    PlayerControls_SetupHeldStatesForForceRelease(BSTSingletonSDMBase_pinstanceS_PlayerControls);

    BodyPartTargetableA.resize(26);
    for (unsigned i = 0; i < BodyPartTargetableA.size; ++i)
        BodyPartTargetableA[i] = false;
    for (unsigned i = 0; i < 16; ++i)
        BodyPartTargetableA[VATSMenuPrivate_TargetableParts[i]] = true;

    ASHandler.RegisterCodeObject(*spMovie.pObject, *this);
    AddShaderObject(ShaderFXObjectsA, &ResistancesInstance);
    AddShaderObject(ShaderFXObjectsA, &ResistanceBracketsInstance);
    AddShaderObject(ShaderFXObjectsA, &ApplyCriticalInstance);
    AddShaderObject(ShaderFXObjectsA, &FourLeafInstance);
    AddFunction(*this, &VatsMenuObj::OnCritAnimationComplete, BSFixedStringCS("OnCritAnimationComplete"), ApplyCriticalInstance);
    AddFunction(*this, &VatsMenuObj::OnCritAnimationComplete, BSFixedStringCS("OnCritAnimationComplete"), FourLeafInstance);
    BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes(&ResistancesInstance, GAMEPLAY_HUD_COLOR, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(&ApplyCriticalInstance, 2, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(&FourLeafInstance, 2, 1.0f);
    ManagedValue partDistMult(fVATSPartSelectDistanceWeight_uValue_str);
    BSGFxObject_SetMember_Scaleform(this, "PartSelectDistanceWeight", &partDistMult);
    CommandActor commandActor(PlayerCharacter_GetActorDoingPlayerCommand(pPlayer_2));
    if (commandActor.actor)
        Actor_SetCommandState(commandActor.actor, false, false);
    VATS_ClearCommandList(BSTSingletonSDMBase_pinstanceS_VATS);
    VATS_CreateVATSLight(BSTSingletonSDMBase_pinstanceS_VATS);
    BGSObjectInstanceT<TESObjectWEAP> playerWeapon;
    Actor_GetCurrentWeapon(pPlayer_2, &playerWeapon, BGSEquipIndex_DEFAULT);
    bMeleeAttacking = ActionPoints_IsMeleeAttackAction(ActionPoints_GetAttackAction(playerWeapon.pObject ? playerWeapon.pObject->WeaponData.eType : 0));
    if (bMeleeAttacking) {
        MeleeMaxStraightLineDist = fVATSMeleeMaxDistance_uValue_str;
        BGSEntryPoint_HandleEntryPoint(0x97, pPlayer_2, &playerWeapon, &MeleeMaxStraightLineDist);
        if (fVATSMeleeMaxDistance_uValue_str > MeleeMaxStraightLineDist)
            MeleeMaxStraightLineDist = fVATSMeleeMaxDistance_uValue_str;
        MeleeMaxValidDistance = MeleeMaxStraightLineDist + fVATSMeleeValidDistExtension_uValue_str;
        MeleeMinDistToApplyDmgBonus = MeleeMaxStraightLineDist;
        BGSEntryPoint_HandleEntryPoint(0x99, pPlayer_2, &playerWeapon, &MeleeMinDistToApplyDmgBonus);
        MeleeDmgMultAtMaxDist = 1.0f;
        BGSEntryPoint_HandleEntryPoint(0x98, pPlayer_2, &playerWeapon, &MeleeDmgMultAtMaxDist);
    }
}
}
