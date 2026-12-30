// Functions of game/interface/menus/LooksMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BaseFormComponent.h"
#include "IMovementState.h"
#include "MagicTarget.h"
#include "Setting.h"
#include "TESFileContainer.h"
#include "shared/IMenu.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "shared/BSInputEventUser.h"
#include "BSTEventSink.h"
#include "NiPointer.h"
#include "BSTSingletonSDM.h"
#include "types/TaskQueueInterface.h"

// @f4 0x140b42670  game/interface/menus/LooksMenu.cpp:2474
namespace ns_LooksMenu_ComputeWeightPoint {
namespace Scaleform {
namespace GFx {
class Value {
public:
    Value(double number) : objectInterface(nullptr), type(Number) { data.number = number; }
    ~Value()
    {
        if (IsManaged()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = nullptr;
        }
        type = Undefined;
    }

    bool Invoke(const char* name, Value* result, const Value* args, size_t argCount)
    {
        return objectInterface->Invoke(data.object, result, name, args, argCount, (type & TypeMask) == DisplayObject);
    }

private:
    bool IsManaged() const { return (static_cast<unsigned char>(type >> 6) & 1) != 0; }
    enum { Undefined = 0, Number = 5, DisplayObject = 10, Managed = 0x40, TypeMask = 0x8F };
    class ObjectInterface {
    public:
        bool Invoke(void*, Value*, const char*, const Value*, size_t, bool);
        void ObjectRelease(Value*, void*);
    };
    ObjectInterface* objectInterface;
    unsigned type;
    union {
        double number;
        void* object;
    } data;
    void* auxiliaryData;
};
}
}

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
    float w;

public:
    void operator*=(float scale) { _mm_store_ps(&x, _mm_mul_ps(_mm_set1_ps(scale), _mm_load_ps(&x))); }
};
struct TrianglePoint : NiPoint2 {};
struct BarycentricWeights : NiPoint3A {};
bool ComputeEquilateralTriangleWeights(BarycentricWeights&, const TrianglePoint&);

class BGSChargenUtils {
public:
    static bool ConvertWeightToTriangleCoord(NiPoint2&, const NiPoint3&);
    void SetWeight(const NiPoint3&);
};
extern "C" BGSChargenUtils* LooksMenuUtils_pChargenUtils[];
extern "C" unsigned LooksMenu_uiSelectedCharacter;

class IMenu {
protected:
    unsigned char menuState[0x20];
    Scaleform::GFx::Value menuObject;
};
class LooksMenu : public IMenu {
protected:
    void ComputeWeightPoint(const NiPoint2&);
};

inline float ClampWeight(float weight)
{
    return weight > 1.0f ? 1.0f : (weight >= 0.0f ? weight : 0.0f);
}

// src: PC_PDB_2019 0x140b42670
void LooksMenu::ComputeWeightPoint(const NiPoint2& arCurrLoc)
{
    BarycentricWeights weight;
    ComputeEquilateralTriangleWeights(weight, reinterpret_cast<const TrianglePoint&>(arCurrLoc));
    weight.x = ClampWeight(weight.x);
    weight.y = ClampWeight(weight.y);
    weight.z = ClampWeight(weight.z);
    const float sum = weight.x + weight.y + weight.z;
    if (sum > 1.0f)
        weight *= 1.0f / sum;

    NiPoint2 currLoc;
    BGSChargenUtils::ConvertWeightToTriangleCoord(currLoc, weight);
    Scaleform::GFx::Value args[] = { currLoc.x, currLoc.y };
    menuObject.Invoke("SetWeightPoint", nullptr, args, 2);
    LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->SetWeight(weight);
}
}   // namespace ns_LooksMenu_ComputeWeightPoint

// @f4 0x140b42910  game/interface/menus/LooksMenu.cpp:2529
namespace ns_LooksMenu_MoveSculptCursor {
namespace Scaleform {
namespace GFx {
class Value {
public:
    Value(double number) : objectInterface(nullptr), type(kNumber) { data.number = number; }
    ~Value()
    {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = nullptr;
        }
        type = kUndefined;
    }

    bool Invoke(const char* method, Value* result, const Value* args, size_t count)
    {
        return objectInterface->Invoke(data.object, result, method, args, count, IsDisplayObject());
    }

private:
    enum ValueType : unsigned {
        kUndefined = 0,
        kNumber = 5,
        kDisplayObject = 10,
        kTypeMask = 0x8f,
    };
    class ObjectInterface {
    public:
        bool Invoke(void* object, Value* result, const char* method, const Value* args, size_t count,
                    bool displayObject);
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManagedValue() const { return (static_cast<unsigned char>(type >> 6) & 1) != 0; }
    bool IsDisplayObject() const { return (type & kTypeMask) == kDisplayObject; }

    ObjectInterface* objectInterface;
    ValueType type;
    union {
        void* object;
        double number;
    } data;
    uintptr_t auxiliaryData;
};
}
}



class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
protected:
    Scaleform::GFx::Value menuObj;

private:
    unsigned char menuState[0x70];
};

class GameMenuBase : public IMenu {
    unsigned char gameMenuState[0x30];
};

struct ChargenCharacterUpdateEvent;

class LooksMenu : public GameMenuBase, public BSTEventSink<ChargenCharacterUpdateEvent> {
protected:
    void MoveSculptCursor(float x, float y);
};


extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern unsigned int BSGraphics_gState_uiBackBufferWidth;
extern unsigned int BSGraphics_gState_uiBackBufferHeight;
extern float LooksMenu_CursorLocation;
extern float LooksMenu_CursorLocation_y;
extern const float LooksMenuUtils_CursorRadius;

// src: PC_PDB_2019 0x140b42910
void LooksMenu::MoveSculptCursor(float aX, float aY)
{
    LooksMenu_CursorLocation = aX;
    LooksMenu_CursorLocation_y = aY;

    const float margin = LooksMenuUtils_CursorRadius;
    const float width = static_cast<float>(BSGraphics_gState_uiBackBufferWidth);
    const float maxX = width - margin - 1.0f;
    if (LooksMenu_CursorLocation > maxX)
        LooksMenu_CursorLocation = maxX;
    else if (!(LooksMenu_CursorLocation >= margin))
        LooksMenu_CursorLocation = margin;

    const float height = static_cast<float>(BSGraphics_gState_uiBackBufferHeight);
    const float maxY = height - margin - 1.0f;
    if (LooksMenu_CursorLocation_y > maxY)
        LooksMenu_CursorLocation_y = maxY;
    else if (!(LooksMenu_CursorLocation_y >= margin))
        LooksMenu_CursorLocation_y = margin;

    Scaleform::GFx::Value args[] = {LooksMenu_CursorLocation / width, LooksMenu_CursorLocation_y / height};
    menuObj.Invoke("SetCursorPosition", nullptr, args, 2);
    TaskQueueInterface_pInstance->QueueLooksMenuPick();
}
}   // namespace ns_LooksMenu_MoveSculptCursor

// @f4 0x140b42c40  game/interface/menus/LooksMenu.cpp:186
namespace ns_LooksMenuUtils_ShowLooksMenu {
// src: PC_PDB_2019 0x140b42c40 (function name, the parameters apTarget, aMode, apFemaleSpouse, apMaleSpouse and apVendor)
// src: PDB 1.10.155 (class, struct, enumeration, enumerator, member, method and parameter names, the layouts of the
// stand-in types and the names of the globals; untouched ranges are gaps named by their offset)

class Actor;
class PlayerCharacter;
class UIMessageQueue;

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_UI_SYSTEM = 0x42
};

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

// src: PC_PDB_2019 0x141b41d40, 0x141b41e60 (the constructor from a C string and the destructor); src: PDB 1.10.155 (its
// member)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

private:
    BSStringPool::Entry* pData;
};


// src: PDB 1.10.155 (class, base, the destructor, IsActor, the members): the shared header's TESForm declares no
// IsActor; the form type 0x41 is the PDB's ACHR_ID. Actor is only declared here, so the pointer is converted as it is.
class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();

    Actor* IsActor() { return (cFormType == 0x41) ? reinterpret_cast<Actor*>(this) : 0; }

private:
    TESFileContainer SourceFiles;      // 08
    unsigned int iFormFlags;           // 10
    unsigned int iFormID;              // 14
    unsigned short sInGameFormFlags;   // 18
    unsigned char cFormType;           // 1a
};

// src: PDB 1.10.155 (class, the first base, the destructor)
class TESObjectREFR : public TESForm
{
protected:
    virtual ~TESObjectREFR();

    unsigned char unknown020[0xf0];
};

// src: PDB 1.10.155 (enumeration INTERACTING_STATE, its enumerators)
enum INTERACTING_STATE
{
    IS_NOT_INTERACTING = 0,
    IS_WAITING_TO_INTERACT = 1,
    IS_INTERACTING = 2,
    IS_WAITING_TO_STOP_INTERACTING = 3,
    IS_COUNT = 4
};

// src: PDB 1.10.155 (class, base, the destructor, QInteractingState, the members): the shared header's ActorState
// declares no QInteractingState
class ActorState : public IMovementState
{
public:
    virtual ~ActorState();

    INTERACTING_STATE QInteractingState() const { return static_cast<INTERACTING_STATE>(nInteractingState); }

protected:
    unsigned int nMoveMode : 14;            // 08
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;          // 0c
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};

// src: PDB 1.10.155 (class, the first three bases, the destructor)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    virtual ~Actor();

protected:
    unsigned char unknown138[0x358];
};

// src: PDB 1.10.155 (class, the first base, the destructor, SetInLooksMenu with its parameter abMenu, the members)
class PlayerCharacter : public Actor
{
public:
    virtual ~PlayerCharacter();

    void SetInLooksMenu(bool abMenu) { bInLooksMenu = abMenu; }

protected:
    unsigned char unknown490[0x972];
    bool bIdleChatter : 1;                  // e02
    bool bSwitchingPerspectives : 1;
    bool bOnElevator : 1;
    bool bSayCommandResponse : 1;
    bool bInLooksMenu : 1;
};

// src: PDB 1.10.155 (class, the nested enumeration EditMode and its enumerators)
class BGSChargenUtils
{
public:
    enum EditMode
    {
        Mode_Chargen = 0,
        Mode_Remake = 1,
        Mode_Haircut = 2,
        Mode_BodyMod = 3
    };
};

// src: PDB 1.10.155 (enumeration UI_MESSAGE_TYPE, the enumerator the code sends)
enum UI_MESSAGE_TYPE
{
    UIMT_SHOW = 1
};

// The function-local static the shared map does not name (src: PDB 1.10.155 for its name)
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;   // QInstancePtr's pinstanceS, UIMessageQueue's singleton


// src: PDB 1.10.155 (struct template BSTSDMTraits: the singleton's type and its storage operations; both typedef names
// are ours)
template <class T, class TOperations>
struct BSTSDMTraits
{
    typedef T ObjectType;
    typedef TOperations OperationsType;
};

// src: PDB 1.10.155 (struct template BSTSingletonSDMBase: its traits base, its private storage-operations base,
// QInitialized, QInstance and QInstancePtr). QInstancePtr's function-local static pinstanceS has no map name: the one
// instance this text uses (UIMessageQueue's) is read through its address (the human form's failed test is kept).
template <class TTraits>
struct BSTSingletonSDMBase : public TTraits, private TTraits::OperationsType
{
    typedef typename TTraits::ObjectType ObjectType;

    static bool QInitialized() { return QInstancePtr() != 0; }
    static ObjectType& QInstance() { return *QInstancePtr(); }

private:
    static ObjectType*& QInstancePtr() { return BSTSingletonSDMBase_pinstanceS_UIMessageQueue; }
};

// src: PDB 1.10.155 (struct template BSTSingletonSDM: the singleton base)
template <class T, template <class> class TOperations>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, TOperations<T> > >
{
};

// src: PC_PDB_2019 0x14204cb90 (AddMessage); src: PDB 1.10.155 (class, base, AddMessage's parameters arMenu and aeType)
class UIMessageQueue : public BSTSingletonSDM<UIMessageQueue, BSTSingletonSDMOpStaticBuffer>
{
public:
    void AddMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aeType);
};

// Globals the shared map does not name (src: PDB 1.10.155 for their names)
extern NiPointer<PlayerCharacter> pPlayer_2;   // pPlayer
extern bool EyeTrackingService_bLookAtCamera;                         // EyeTrackingService::bLookAtCamera
extern TESObjectREFR* LooksMenuUtils_pTarget1;               // LooksMenuUtils::pTarget1
extern TESObjectREFR* LooksMenuUtils_pTarget2;               // LooksMenuUtils::pTarget2
extern TESObjectREFR* LooksMenuUtils_pSwapTarget;               // LooksMenuUtils::pSwapTarget
extern TESObjectREFR* LooksMenuUtils_pVendor;               // LooksMenuUtils::pVendor
extern BGSChargenUtils::EditMode LooksMenuUtils_EditMode;    // LooksMenuUtils::EditMode

namespace LooksMenuUtils
{
    void ShowLooksMenu(TESObjectREFR* apTarget, unsigned int aMode, TESObjectREFR* apFemaleSpouse,
                       TESObjectREFR* apMaleSpouse, TESObjectREFR* apVendor);
}

// src: PC_PDB_2019 0x140b42c40
void LooksMenuUtils::ShowLooksMenu(TESObjectREFR* apTarget, unsigned int aMode, TESObjectREFR* apFemaleSpouse,
                                   TESObjectREFR* apMaleSpouse, TESObjectREFR* apVendor)
{
    AutoMemContext memContext(MC_UI_SYSTEM, false, __FILE__, __LINE__);

    EyeTrackingService_bLookAtCamera = true;
    LooksMenuUtils_pTarget1 = (apTarget && apTarget->IsActor()) ? apTarget : pPlayer_2;

    if (aMode >= BGSChargenUtils::Mode_Haircut && LooksMenuUtils_pTarget1->IsActor()->QInteractingState() != IS_INTERACTING)
        return;

    LooksMenuUtils_pTarget2 = (apFemaleSpouse && apFemaleSpouse->IsActor()) ? apFemaleSpouse : 0;
    LooksMenuUtils_pSwapTarget = (apMaleSpouse && apMaleSpouse->IsActor()) ? apMaleSpouse : 0;
    LooksMenuUtils_pVendor = apVendor;
    LooksMenuUtils_EditMode = static_cast<BGSChargenUtils::EditMode>(aMode);

    pPlayer_2->SetInLooksMenu(true);

    if (UIMessageQueue::QInitialized())
        UIMessageQueue::QInstance().AddMessage(BSFixedString("LooksMenu"), UIMT_SHOW);
}
}   // namespace ns_LooksMenuUtils_ShowLooksMenu

// @f4 0x140b44460  game/interface/menus/LooksMenu.cpp:1370
namespace ns_LooksMenuUtils_ExitConfirmCallback_operator_call {
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    const char* data;
};

enum UI_MESSAGE_TYPE { UI_MESSAGE_1 = 1, UI_MESSAGE_3 = 3 };

class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

struct MemoryContextGuard {
    uint32_t previous;
    MemoryContextGuard(uint32_t c) : previous(etMemContextS) { etMemContextS = c; }
    ~MemoryContextGuard() { etMemContextS = previous; }
};

class IMessageBoxCallback {
public:
    virtual ~IMessageBoxCallback();
    virtual void operator()(char acButtonPressed) = 0;
    uint32_t refCount;
};

namespace LooksMenuUtils {
class ExitConfirmCallback : public IMessageBoxCallback {
public:
    virtual void operator()(char acButtonPressed);
    bool* pChangesCanceled;
};

// src: PC_PDB_2019 0x140b44460
void ExitConfirmCallback::operator()(char acButtonPressed)
{
    MemoryContextGuard guard(0x42);
    if (pChangesCanceled)
        *pChangesCanceled = acButtonPressed != 0;
    if ((acButtonPressed == 1 && !pChangesCanceled) || acButtonPressed == 2) {
        UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        queue->AddMessage(BSFixedString("LooksMenu"), UI_MESSAGE_1);
    } else {
        UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        queue->AddMessage(BSFixedString("LooksMenu"), UI_MESSAGE_3);
    }
}
}
}   // namespace ns_LooksMenuUtils_ExitConfirmCallback_operator_call

// @f4 0x140b44bd0  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_LooksMenu_g_pLooksMenuNameA_CreateMenu {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// src: RTTI (class key)
class LooksMenu : public IMenu {
public:
    // LooksMenu::LooksMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    LooksMenu* LooksMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pLooksMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a LooksMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<LooksMenu, &g_pLooksMenuName>::CreateMenu(UIMessage& arMessage)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x218);  // sizeof(LooksMenu)
    if (memory) {
        return static_cast<LooksMenu*>(memory)->LooksMenu_ctor(arMessage);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_LooksMenu_g_pLooksMenuNameA_CreateMenu

// @f4 0x142a84df0  game/interface/menus/LooksMenu.cpp:88
namespace ns_init_fLooksMenuBodyMouseScale {
// src: PC_PDB_2019 0x142a84df0: fLooksMenuBodyMouseScale. One definition, two functions: its dynamic initializer 0x142a84df0 and its atexit
// destructor 0x142bccb70.
SettingT<INISettingCollection> fLooksMenuBodyMouseScale("fLooksMenuBodyMouseScale:Interface", 0.001f);
}   // namespace ns_init_fLooksMenuBodyMouseScale

// @f4 0x142a853a0  game/interface/menus/LooksMenu.cpp:86
namespace ns_init_fLooksMenuHeadTrackYawMax {
// src: PC_PDB_2019 0x142a853a0: fLooksMenuHeadTrackYawMax. One definition, two functions: its dynamic initializer 0x142a853a0 and its atexit
// destructor 0x142bcceb0.
SettingT<INISettingCollection> fLooksMenuHeadTrackYawMax("fLooksMenuHeadTrackYawMax:Interface", 60.0f);
}   // namespace ns_init_fLooksMenuHeadTrackYawMax

// @f4 0x142a85410  game/interface/menus/LooksMenu.cpp:84
namespace ns_init_fLooksMenuHeadTrackYawMin {
// src: PC_PDB_2019 0x142a85410: fLooksMenuHeadTrackYawMin. One definition, two functions: its dynamic initializer 0x142a85410 and its atexit
// destructor 0x142bccef0.
SettingT<INISettingCollection> fLooksMenuHeadTrackYawMin("fLooksMenuHeadTrackYawMin:Interface", -60.0f);
}   // namespace ns_init_fLooksMenuHeadTrackYawMin

// @f4 0x142a85480  game/interface/menus/LooksMenu.cpp:82
namespace ns_init_fLooksMenuHeadTrackYawScale {
// src: PC_PDB_2019 0x142a85480: fLooksMenuHeadTrackYawScale. One definition, two functions: its dynamic initializer 0x142a85480 and its atexit
// destructor 0x142bccf30.
SettingT<INISettingCollection> fLooksMenuHeadTrackYawScale("fLooksMenuHeadTrackYawScale:Interface", 70.0f);
}   // namespace ns_init_fLooksMenuHeadTrackYawScale

// @f4 0x142a85680  game/interface/menus/LooksMenu.cpp:96
namespace ns_init_sFaceRegionMaskFemale {
// src: PC_PDB_2019 0x142a85680: sFaceRegionMaskFemale. One definition, two functions: its dynamic initializer 0x142a85680 and its atexit
// destructor 0x142bccfd0.
SettingT<GameSettingCollection> sFaceRegionMaskFemale("sFaceRegionMaskFemale", "Interface\\CharacterGen\\FemaleHeadMask.dds");
}   // namespace ns_init_sFaceRegionMaskFemale

// @f4 0x142a856e0  game/interface/menus/LooksMenu.cpp:95
namespace ns_init_sFaceRegionMaskMale {
// src: PC_PDB_2019 0x142a856e0: sFaceRegionMaskMale. One definition, two functions: its dynamic initializer 0x142a856e0 and its atexit
// destructor 0x142bcd010.
SettingT<GameSettingCollection> sFaceRegionMaskMale("sFaceRegionMaskMale", "Interface\\CharacterGen\\MaleHeadMask.dds");
}   // namespace ns_init_sFaceRegionMaskMale

// @f4 0x142a85800  game/interface/menus/LooksMenu.cpp:93
namespace ns_init_uMaxLooksMenuFaceUpdateRate {
// src: PC_PDB_2019 0x142a85800: uMaxLooksMenuFaceUpdateRate. One definition, two functions: its dynamic initializer 0x142a85800 and its atexit
// destructor 0x142bcd090.
SettingT<INISettingCollection> uMaxLooksMenuFaceUpdateRate("uMaxLooksMenuFaceUpdateRate:Interface", 100u);
}   // namespace ns_init_uMaxLooksMenuFaceUpdateRate

// @f4 0x142bccb30
// src: PC_PDB_2019 0x142a84d80: fGamepadCursorSpeedLooksMenu_G. One definition, two functions: its dynamic initializer 0x142a84d80 and its atexit
// destructor 0x142bccb30.
SettingT<INISettingCollection> fGamepadCursorSpeedLooksMenu_G("fGamepadCursorSpeedLooksMenu_G:Interface", 650.0f);

// @f4 0x142bccb70
namespace ns_atexit_fLooksMenuBodyMouseScale {
// src: PC_PDB_2019 0x142a84df0: fLooksMenuBodyMouseScale. One definition, two functions: its dynamic initializer 0x142a84df0 and its atexit
// destructor 0x142bccb70.
SettingT<INISettingCollection> fLooksMenuBodyMouseScale("fLooksMenuBodyMouseScale:Interface", 0.001f);
}   // namespace ns_atexit_fLooksMenuBodyMouseScale

// @f4 0x142bccbb0
// src: PC_PDB_2019 0x142a84e60: fLooksMenuBoneTintColorB. One definition, two functions: its dynamic initializer 0x142a84e60 and its atexit
// destructor 0x142bccbb0.
SettingT<INISettingCollection> fLooksMenuBoneTintColorB("fLooksMenuBoneTintColorB:Interface", 0.0f);

// @f4 0x142bccbf0
// src: PC_PDB_2019 0x142a84ed0: fLooksMenuBoneTintColorG. One definition, two functions: its dynamic initializer 0x142a84ed0 and its atexit
// destructor 0x142bccbf0.
SettingT<INISettingCollection> fLooksMenuBoneTintColorG("fLooksMenuBoneTintColorG:Interface", 1.0f);

// @f4 0x142bccc30
// src: PC_PDB_2019 0x142a84f40: fLooksMenuBoneTintColorR. One definition, two functions: its dynamic initializer 0x142a84f40 and its atexit
// destructor 0x142bccc30.
SettingT<INISettingCollection> fLooksMenuBoneTintColorR("fLooksMenuBoneTintColorR:Interface", 0.0f);

// @f4 0x142bccc70
// src: PC_PDB_2019 0x142a84fb0: fLooksMenuBoneTintPulseRate. One definition, two functions: its dynamic initializer 0x142a84fb0 and its atexit
// destructor 0x142bccc70.
SettingT<INISettingCollection> fLooksMenuBoneTintPulseRate("fLooksMenuBoneTintPulseRate:Interface", 0.005f);

// @f4 0x142bcccb0
// src: PC_PDB_2019 0x142a85020: fLooksMenuDirectionRepeatRateLong. One definition, two functions: its dynamic initializer 0x142a85020 and its atexit
// destructor 0x142bcccb0.
SettingT<INISettingCollection> fLooksMenuDirectionRepeatRateLong("fLooksMenuDirectionRepeatRateLong:Interface", 0.2f);

// @f4 0x142bcccf0
// src: PC_PDB_2019 0x142a85090: fLooksMenuDirectionRepeatRateShort. One definition, two functions: its dynamic initializer 0x142a85090 and its atexit
// destructor 0x142bcccf0.
SettingT<INISettingCollection> fLooksMenuDirectionRepeatRateShort("fLooksMenuDirectionRepeatRateShort:Interface", 0.05f);

// @f4 0x142bccd30
// src: PC_PDB_2019 0x142a85100: fLooksMenuHeadMousePitchScale. One definition, two functions: its dynamic initializer 0x142a85100 and its atexit
// destructor 0x142bccd30.
SettingT<INISettingCollection> fLooksMenuHeadMousePitchScale("fLooksMenuHeadMousePitchScale:Interface", 0.11f);

// @f4 0x142bccd70
// src: PC_PDB_2019 0x142a85170: fLooksMenuHeadMouseSculptScale. One definition, two functions: its dynamic initializer 0x142a85170 and its atexit
// destructor 0x142bccd70.
SettingT<INISettingCollection> fLooksMenuHeadMouseSculptScale("fLooksMenuHeadMouseSculptScale:Interface", 0.1f);

// @f4 0x142bccdb0
// src: PC_PDB_2019 0x142a851e0: fLooksMenuHeadMouseYawScale. One definition, two functions: its dynamic initializer 0x142a851e0 and its atexit
// destructor 0x142bccdb0.
SettingT<INISettingCollection> fLooksMenuHeadMouseYawScale("fLooksMenuHeadMouseYawScale:Interface", 0.11f);

// @f4 0x142bccdf0
// src: PC_PDB_2019 0x142a85250: fLooksMenuHeadTrackPitchMax. One definition, two functions: its dynamic initializer 0x142a85250 and its atexit
// destructor 0x142bccdf0.
SettingT<INISettingCollection> fLooksMenuHeadTrackPitchMax("fLooksMenuHeadTrackPitchMax:Interface", 30.0f);

// @f4 0x142bcce30
// src: PC_PDB_2019 0x142a852c0: fLooksMenuHeadTrackPitchMin. One definition, two functions: its dynamic initializer 0x142a852c0 and its atexit
// destructor 0x142bcce30.
SettingT<INISettingCollection> fLooksMenuHeadTrackPitchMin("fLooksMenuHeadTrackPitchMin:Interface", -30.0f);

// @f4 0x142bcce70
// src: PC_PDB_2019 0x142a85330: fLooksMenuHeadTrackPitchScale. One definition, two functions: its dynamic initializer 0x142a85330 and its atexit
// destructor 0x142bcce70.
SettingT<INISettingCollection> fLooksMenuHeadTrackPitchScale("fLooksMenuHeadTrackPitchScale:Interface", 70.0f);

// @f4 0x142bcceb0
namespace ns_atexit_fLooksMenuHeadTrackYawMax {
// src: PC_PDB_2019 0x142a853a0: fLooksMenuHeadTrackYawMax. One definition, two functions: its dynamic initializer 0x142a853a0 and its atexit
// destructor 0x142bcceb0.
SettingT<INISettingCollection> fLooksMenuHeadTrackYawMax("fLooksMenuHeadTrackYawMax:Interface", 60.0f);
}   // namespace ns_atexit_fLooksMenuHeadTrackYawMax

// @f4 0x142bccef0
namespace ns_atexit_fLooksMenuHeadTrackYawMin {
// src: PC_PDB_2019 0x142a85410: fLooksMenuHeadTrackYawMin. One definition, two functions: its dynamic initializer 0x142a85410 and its atexit
// destructor 0x142bccef0.
SettingT<INISettingCollection> fLooksMenuHeadTrackYawMin("fLooksMenuHeadTrackYawMin:Interface", -60.0f);
}   // namespace ns_atexit_fLooksMenuHeadTrackYawMin

// @f4 0x142bccf30
// src: PC_PDB_2019 0x142a85480: fLooksMenuHeadTrackYawScale. One definition, two functions: its dynamic initializer 0x142a85480 and its atexit
// destructor 0x142bccf30.
SettingT<INISettingCollection> fLooksMenuHeadTrackYawScale("fLooksMenuHeadTrackYawScale:Interface", 70.0f);

// @f4 0x142bccf70
// src: PC_PDB_2019 0x142a854f0: fLooksMenuLookAtHeadOnGain. One definition, two functions: its dynamic initializer 0x142a854f0 and its atexit
// destructor 0x142bccf70.
SettingT<INISettingCollection> fLooksMenuLookAtHeadOnGain("fLooksMenuLookAtHeadOnGain:Interface", 0.1f);

// @f4 0x142bccfd0
namespace ns_atexit_sFaceRegionMaskFemale {
// src: PC_PDB_2019 0x142a85680: sFaceRegionMaskFemale. One definition, two functions: its dynamic initializer 0x142a85680 and its atexit
// destructor 0x142bccfd0.
SettingT<GameSettingCollection> sFaceRegionMaskFemale("sFaceRegionMaskFemale", "Interface\\CharacterGen\\FemaleHeadMask.dds");
}   // namespace ns_atexit_sFaceRegionMaskFemale

// @f4 0x142bcd010
namespace ns_atexit_sFaceRegionMaskMale {
// src: PC_PDB_2019 0x142a856e0: sFaceRegionMaskMale. One definition, two functions: its dynamic initializer 0x142a856e0 and its atexit
// destructor 0x142bcd010.
SettingT<GameSettingCollection> sFaceRegionMaskMale("sFaceRegionMaskMale", "Interface\\CharacterGen\\MaleHeadMask.dds");
}   // namespace ns_atexit_sFaceRegionMaskMale

// @f4 0x142bcd090
namespace ns_atexit_uMaxLooksMenuFaceUpdateRate {
// src: PC_PDB_2019 0x142a85800: uMaxLooksMenuFaceUpdateRate. One definition, two functions: its dynamic initializer 0x142a85800 and its atexit
// destructor 0x142bcd090.
SettingT<INISettingCollection> uMaxLooksMenuFaceUpdateRate("uMaxLooksMenuFaceUpdateRate:Interface", 100u);
}   // namespace ns_atexit_uMaxLooksMenuFaceUpdateRate
