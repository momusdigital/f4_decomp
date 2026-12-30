// Functions of game/misc/Main in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "NiPoint3A.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "types/PositionPlayerEvent.h"
#include "types/NiNode.h"
#include "types/NiCamera.h"
#include "types/BSTriShape.h"
#include "types/BSGeometryListCullingProcess.h"
#include "types/TESObjectCELL.h"
#include "types/BSGeometry.h"
#include "types/TESWaterSystem.h"
#include "types/VATS.h"
#include "types/BSCullingProcess.h"
#include "types/TESObjectLAND.h"
#include "types/VatsEffectControl.h"
#include "types/BSImagespaceShaderLensFlare.h"

// @f4 0x140d3a9c0  game/misc/Main.cpp:6090
namespace ns_Main_OnIdle_UpdateHighActorsArraySorted {
class Actor;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class NiAVObject {
public:
    char pad00[0x108];
    unsigned __int64 uiFlags;
    bool QAppCulled() const { return ((uiFlags >> 0x27) & 1) != 0; }
};

class Actor {
public:
    virtual ~Actor();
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
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk4C();
    virtual void Unk4D();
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
    virtual void Unk70();
    virtual void Unk71();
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
    virtual void Unk8B();
    virtual NiAVObject* Get3D() const; // slot 0x8C (+0x460)

    char pad08[0x18];
    BSHandleRefObject handleRef; // +0x20
    char pad30[0xd0 - 0x30];
    __declspec(align(16)) NiPoint3A location; // +0xd0
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* p = 0) : m_pObject(p) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->handleRef.DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

extern Actor* pPlayer_2;
// Out-parameter declared as raw Actor*& so spactor stays enregistered in rbx without cross-TU escape (same-header GetSmartPointer does not retain &spOut).
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& aHandle, Actor*& apOut);
extern const NiPoint3& TESObjectREFR_GetMultiBoundHalfExtent(Actor* self);

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

namespace TupleUtils {
template <class T1, class T2>
struct FirstObjectSortingFunctor {};
}

namespace BSContainer {
enum ForEachResult {
    Stop = 0,
    Continue = 1
};
}

extern __declspec(thread) unsigned int etMemContextS;

class MemoryContext {
    unsigned int previous;
public:
    MemoryContext(unsigned int id) : previous(etMemContextS) { etMemContextS = id; }
    ~MemoryContext() { etMemContextS = previous; }
};

extern unsigned int ArrayPartitionRecursive_BSPointerHandle_Actor(
    BSTArray<BSTTuple<float, ActorHandle>, BSTArrayHeapAllocator>& arArray,
    const TupleUtils::FirstObjectSortingFunctor<float, ActorHandle>& arFunctor,
    unsigned int aiLowIndex,
    unsigned int aiHighIndex);

extern void ArrayQuickSortRecursive_BSPointerHandle_Actor(
    BSTArray<BSTTuple<float, ActorHandle>, BSTArrayHeapAllocator>& arArray,
    const TupleUtils::FirstObjectSortingFunctor<float, ActorHandle>& arFunctor,
    unsigned int aiLowIndex,
    unsigned int aiHighIndex);

extern unsigned int BSTArray_Add_BSTTuple_float_BSPointerHandle_Actor(
    BSTArray<BSTTuple<float, ActorHandle>, BSTArrayHeapAllocator>* self,
    float afDistSq,
    ActorHandle aHandle);

class Main;
struct HighActorSortLambda;
extern BSContainer::ForEachResult Main_lambda_774c3124_operator_call(const HighActorSortLambda* self, ActorHandle& ahActor);

struct HighActorSortLambda {
    float* pfSqMaxDist;
    Main* pThis;
    HighActorSortLambda(float& afDist, Main* apThis) : pfSqMaxDist(&afDist), pThis(apThis) {}
    // Forced inline: wrapper forwards operator() to the same-TU lambda body at 0x140d41ab0 with no extra call.
    __forceinline BSContainer::ForEachResult operator()(ActorHandle& ahActor) const {
        return Main_lambda_774c3124_operator_call(this, ahActor);
    }
};

struct ActorHandleIterator {
    ActorHandle* pCur;
    ActorHandle& operator*() const { return *pCur; }
    ActorHandleIterator& operator++() {
        ++pCur;
        return *this;
    }
    bool operator!=(ActorHandle* apEnd) const { return pCur != apEnd; }
};

template <class T>
static __forceinline void ClearArray(BSTArray<T, BSTArrayHeapAllocator>& arArray) {
    // Forced inline: BSTArray::Clear is inlined at +0x0046..+0x0054.
    if (arArray.data) {
        arArray.Deallocate();
        arArray.size = 0;
    }
}

class ProcessLists {
public:
    char pad00[0x40];
    BSTArray<ActorHandle, BSTArrayHeapAllocator> HighActorHandleArray;

    // Forced inline: BSTArray::begin/end and ProcessLists::ForEachHighActorHandle are inlined at +0x0080..+0x00c1.
    __forceinline ActorHandleIterator GetBeginA() {
        ActorHandleIterator it = { 0 };
        if (HighActorHandleArray.size)
            it.pCur = static_cast<ActorHandle*>(HighActorHandleArray.data);
        return it;
    }
    __forceinline ActorHandle* GetEndA() {
        ActorHandle* p = 0;
        if (HighActorHandleArray.size)
            p = static_cast<ActorHandle*>(HighActorHandleArray.data) + HighActorHandleArray.size;
        return p;
    }

    template <class F>
    __forceinline void ForEachHighActorHandle(const F& aFunctor) {
        ActorHandleIterator it = GetBeginA();
        ActorHandle* pEnd = GetEndA();
        for (; it != pEnd; ++it) {
            ActorHandle hActor = *it;
            if (aFunctor(hActor) != BSContainer::Continue)
                break;
        }
    }
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

template <class Functor, class Array>
static __forceinline void ArraySort(Array& arArray) {
    // Forced inline: ArraySort and one level of ArrayQuickSortRecursive are inlined at +0x00c3..+0x0117.
    unsigned int uiCount = arArray.size;
    if (uiCount > 1) {
        unsigned int uiHigh = uiCount - 1;
        if (0 < uiHigh) {
            Functor kFunctor;
            unsigned int uiPivot = ArrayPartitionRecursive_BSPointerHandle_Actor(arArray, kFunctor, 0, uiHigh);
            if (uiPivot > 0)
                ArrayQuickSortRecursive_BSPointerHandle_Actor(arArray, kFunctor, 0, uiPivot - 1);
            if (uiPivot < arArray.size - 1)
                ArrayQuickSortRecursive_BSPointerHandle_Actor(arArray, kFunctor, uiPivot + 1, uiHigh);
        }
    }
}

class Main : public BSTEventSink<PositionPlayerEvent> {
public:
    BSTArray<BSTTuple<float, ActorHandle>, BSTArrayHeapAllocator> sortedVisibleHighActorsA;
    char pad20[616 - 32];

    void OnIdle_UpdateHighActorsArraySorted(float fMaxDistance);
};

// Free-function form with explicit closure self pointer required by @f4-second-body for lambda_774c312478e3f5808debc6c3e76528a0::operator(); IPA summary eliminates escape on fSqMaxDist so +0x0069 movss precedes +0x006f mov [rsp+0x28],rbx.
// @f4-second-body 0x140d41ab0
BSContainer::ForEachResult Main_lambda_774c3124_operator_call(const HighActorSortLambda* self, ActorHandle& ahActor) {
    Actor* pRawActor = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ahActor, pRawActor);
    NiPointer<Actor> spactor(pRawActor);
    if (spactor && spactor->Get3D() && !spactor->Get3D()->QAppCulled()) {
        __declspec(align(16)) NiPoint3A distVectorC;
        __m128 vDelta = _mm_sub_ps(_mm_load_ps(&pPlayer_2->location.x), _mm_load_ps(&spactor->location.x));
        _mm_store_ps(&distVectorC.x, vDelta);
        __m128 vSq = _mm_mul_ps(vDelta, vDelta);
        __m128 vTmp = _mm_shuffle_ps(vSq, vSq, 0x99);
        vSq = _mm_add_ss(vSq, vTmp);
        vTmp = _mm_shuffle_ps(vTmp, vTmp, 0x55);
        vSq = _mm_add_ss(vSq, vTmp);
        vSq = _mm_shuffle_ps(vSq, vSq, 0);
        float fDistSq = _mm_cvtss_f32(vSq);

        const NiPoint3& halfExt = TESObjectREFR_GetMultiBoundHalfExtent(spactor);
        float fHalfY = halfExt.y;
        float fHalf = (halfExt.x > fHalfY) ? halfExt.x : fHalfY;
        fDistSq -= fHalf * fHalf;
        float fClamped = (fDistSq < 1.0f) ? 1.0f : fDistSq;
        if (fClamped < *self->pfSqMaxDist)
            BSTArray_Add_BSTTuple_float_BSPointerHandle_Actor(&self->pThis->sortedVisibleHighActorsA, fClamped, ahActor);
    }
    return BSContainer::Continue;
}

// src: PC_PDB_2019 0x140d3a9c0
void Main::OnIdle_UpdateHighActorsArraySorted(float fMaxDistance) {
    MemoryContext kMemContext(0x65);
    ClearArray(sortedVisibleHighActorsA);
    float fSqMaxDist = (fMaxDistance == 3.402823466e+38f) ? fMaxDistance : (fMaxDistance * fMaxDistance);
    BSTSingletonSDMBase_pinstanceS_ProcessLists->ForEachHighActorHandle(HighActorSortLambda(fSqMaxDist, this));
    ArraySort<TupleUtils::FirstObjectSortingFunctor<float, ActorHandle> >(sortedVisibleHighActorsA);
}
}   // namespace ns_Main_OnIdle_UpdateHighActorsArraySorted

// @f4 0x140d3d590  game/misc/Main.cpp:6201
namespace ns_Main_DrawWorld_PreRender {
class BSShaderAccumulator;
class TESWorldSpace;

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    NiPointer(T* apObj, int) : pObject(apObj) {}
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut);
};

// The lookup fills a raw slot; the reference it adds is handed to the returned pointer.
static inline NiPointer<Actor> GetActorFromHandle(ActorHandle& arHandle)
{
    Actor* pActor = 0;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arHandle, reinterpret_cast<NiPointer<Actor>&>(pActor));
    return NiPointer<Actor>(pActor, 0);
}

// src: PC_PDB_2019 (NiAVObject)
class NiAVObject
{
public:
    void* pVtable;
    unsigned char pad_008[0x100];
    unsigned long long uiFlags;   // 0x108
};

// The animation graph holder's variable lookups, read through its vtable.  src: PC_PDB_2019 (IAnimationGraphManagerHolder)
class GraphVariableReader
{
public:
    virtual void unresolved_vfunc_0();   // slot 0 (+0x0)
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();   // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
    virtual void unresolved_vfunc_13();   // slot 13 (+0x68)
    virtual void unresolved_vfunc_14();   // slot 14 (+0x70)
    virtual void unresolved_vfunc_15();   // slot 15 (+0x78)
    virtual void unresolved_vfunc_16();   // slot 16 (+0x80)
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, bool& arOut) const;   // slot 17 (+0x88)
};


// The reference's virtual slots past TESForm's.  src: PC_PDB_2019 (TESObjectREFR vtable)
class PlayerCharacter : public Actor
{
public:
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270)
    virtual void unresolved_vfunc_79();   // slot 79 (+0x278)
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0)
    virtual void unresolved_vfunc_93();   // slot 93 (+0x2e8)
    virtual void unresolved_vfunc_94();   // slot 94 (+0x2f0)
    virtual void unresolved_vfunc_95();   // slot 95 (+0x2f8)
    virtual void unresolved_vfunc_96();   // slot 96 (+0x300)
    virtual void unresolved_vfunc_97();   // slot 97 (+0x308)
    virtual void unresolved_vfunc_98();   // slot 98 (+0x310)
    virtual void unresolved_vfunc_99();   // slot 99 (+0x318)
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320)
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328)
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330)
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340)
    virtual void unresolved_vfunc_105();   // slot 105 (+0x348)
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350)
    virtual void unresolved_vfunc_107();   // slot 107 (+0x358)
    virtual void unresolved_vfunc_108();   // slot 108 (+0x360)
    virtual void unresolved_vfunc_109();   // slot 109 (+0x368)
    virtual void unresolved_vfunc_110();   // slot 110 (+0x370)
    virtual void unresolved_vfunc_111();   // slot 111 (+0x378)
    virtual void unresolved_vfunc_112();   // slot 112 (+0x380)
    virtual void unresolved_vfunc_113();   // slot 113 (+0x388)
    virtual void unresolved_vfunc_114();   // slot 114 (+0x390)
    virtual void unresolved_vfunc_115();   // slot 115 (+0x398)
    virtual void unresolved_vfunc_116();   // slot 116 (+0x3a0)
    virtual void unresolved_vfunc_117();   // slot 117 (+0x3a8)
    virtual void unresolved_vfunc_118();   // slot 118 (+0x3b0)
    virtual void unresolved_vfunc_119();   // slot 119 (+0x3b8)
    virtual void unresolved_vfunc_120();   // slot 120 (+0x3c0)
    virtual void unresolved_vfunc_121();   // slot 121 (+0x3c8)
    virtual void unresolved_vfunc_122();   // slot 122 (+0x3d0)
    virtual void unresolved_vfunc_123();   // slot 123 (+0x3d8)
    virtual void unresolved_vfunc_124();   // slot 124 (+0x3e0)
    virtual void unresolved_vfunc_125();   // slot 125 (+0x3e8)
    virtual void unresolved_vfunc_126();   // slot 126 (+0x3f0)
    virtual void unresolved_vfunc_127();   // slot 127 (+0x3f8)
    virtual void unresolved_vfunc_128();   // slot 128 (+0x400)
    virtual void unresolved_vfunc_129();   // slot 129 (+0x408)
    virtual void unresolved_vfunc_130();   // slot 130 (+0x410)
    virtual void unresolved_vfunc_131();   // slot 131 (+0x418)
    virtual void unresolved_vfunc_132();   // slot 132 (+0x420)
    virtual void unresolved_vfunc_133();   // slot 133 (+0x428)
    virtual void unresolved_vfunc_134();   // slot 134 (+0x430)
    virtual void unresolved_vfunc_135();   // slot 135 (+0x438)
    virtual void unresolved_vfunc_136();   // slot 136 (+0x440)
    virtual void unresolved_vfunc_137();   // slot 137 (+0x448)
    virtual void unresolved_vfunc_138();   // slot 138 (+0x450)
    // overloads share their slots in reverse order of declaration
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // slot 139 (+0x458)

    bool GetGraphVariableBool(unsigned int aGraphVarId, bool& arOut) const
    {
        return reinterpret_cast<const GraphVariableReader*>(reinterpret_cast<const char*>(this) + 0x48)
            ->GetGraphVariableImpl(aGraphVarId, arOut);
    }
};

// Stops at the first high actor whose 3D is shown.
struct AnyActorVisibleFunctor
{
    AnyActorVisibleFunctor(bool& arbVisible) : rbVisible(arbVisible) {}
    BSContainer::ForEachResult operator()(ActorHandle& arHandle)
    {
        ActorHandle handle = arHandle;
        NiPointer<Actor> spActor = GetActorFromHandle(handle);
        rbVisible = spActor && static_cast<PlayerCharacter*>(spActor.pObject)->Get3D() &&
                    !static_cast<bool>((static_cast<PlayerCharacter*>(spActor.pObject)->Get3D()->uiFlags >> 39) & 1);
        return rbVisible ? BSContainer::FER_STOP : BSContainer::FER_CONTINUE;
    }

    bool& rbVisible;
};

class Main;

// src: PC_PDB_2019 (PlayerCamera)
class PlayerCamera
{
public:
    void Get1stPersonCameraPosition(NiPoint3& arPos);
    float GetAdjustedWorldFOV() const;
    float GetAdjusted1stPersonFOV() const;

private:
    bool QCameraEquals(unsigned int auiCameraState) const;
    friend class Main;
};

class UI;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

class UI
{
public:
    static UI* QInstance() { return BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer; }
    bool GetMenuOpen(const BSFixedString& arMenuName);
};

namespace InterfaceStrings
{
const BSFixedString& QMainMenu();
const BSFixedString& QMapMenu();
}


class TESWorldSpace
{
public:
    bool GetNoSky() const;

    unsigned char pad_000[0x88];
    unsigned char cFlags;   // 0x88
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    TESWorldSpace* GetWorldSpace() const;

    unsigned char pad_000[0x58];
    TESObjectCELL* pInteriorCell;   // 0x58
};

class Sun
{
public:
    void SetAccumulator(BSShaderAccumulator* apAccumulator);

    unsigned char pad_000[0x28];
    NiNode* pSunBaseNode;   // 0x28
};

class Precipitation
{
public:
    static void RenderOcclusionMap();

    unsigned char pad_000[0x80];
    BSGeometry* pCurrentPrecip;   // 0x80
    BSGeometry* pLastPrecip;      // 0x88
};

// src: PC_PDB_2019 (Sky)
class Sky
{
public:
    static Sky* GetInstance();

    unsigned char pad_000[0x80];
    Sun* pSun;   // 0x80
    unsigned char pad_088[0x18];
    Precipitation* pPrecip;   // 0xa0
    unsigned char pad_0a8[0x2c4];
    int eMode;   // 0x36c
};


// src: PC_PDB_2019 (ProcessLists)
class ProcessLists
{
public:
    static void Accumulate1stPersonEffects(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>& arObjects);

    unsigned char pad_000[0x40];
    BSTArrayHeapAllocator HighActorHandleArrayAlloc;   // 0x40
    unsigned int uiHighActorHandleCount;               // 0x50

};


// src: PC_PDB_2019 (SceneGraph)
class SceneGraph
{
public:
    virtual void unresolved_vfunc_0();   // slot 0 (+0x0)
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();   // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
    virtual void unresolved_vfunc_13();   // slot 13 (+0x68)
    virtual void unresolved_vfunc_14();   // slot 14 (+0x70)
    virtual void unresolved_vfunc_15();   // slot 15 (+0x78)
    virtual void unresolved_vfunc_16();   // slot 16 (+0x80)
    virtual void unresolved_vfunc_17();   // slot 17 (+0x88)
    virtual void unresolved_vfunc_18();   // slot 18 (+0x90)
    virtual void unresolved_vfunc_19();   // slot 19 (+0x98)
    virtual void unresolved_vfunc_20();   // slot 20 (+0xa0)
    virtual void unresolved_vfunc_21();   // slot 21 (+0xa8)
    virtual void unresolved_vfunc_22();   // slot 22 (+0xb0)
    virtual void unresolved_vfunc_23();   // slot 23 (+0xb8)
    virtual void unresolved_vfunc_24();   // slot 24 (+0xc0)
    virtual void unresolved_vfunc_25();   // slot 25 (+0xc8)
    virtual void unresolved_vfunc_26();   // slot 26 (+0xd0)
    virtual void unresolved_vfunc_27();   // slot 27 (+0xd8)
    virtual void unresolved_vfunc_28();   // slot 28 (+0xe0)
    virtual void unresolved_vfunc_29();   // slot 29 (+0xe8)
    virtual void unresolved_vfunc_30();   // slot 30 (+0xf0)
    virtual void unresolved_vfunc_31();   // slot 31 (+0xf8)
    virtual void unresolved_vfunc_32();   // slot 32 (+0x100)
    virtual void unresolved_vfunc_33();   // slot 33 (+0x108)
    virtual void unresolved_vfunc_34();   // slot 34 (+0x110)
    virtual void unresolved_vfunc_35();   // slot 35 (+0x118)
    virtual void unresolved_vfunc_36();   // slot 36 (+0x120)
    virtual void unresolved_vfunc_37();   // slot 37 (+0x128)
    virtual void unresolved_vfunc_38();   // slot 38 (+0x130)
    virtual void unresolved_vfunc_39();   // slot 39 (+0x138)
    virtual void unresolved_vfunc_40();   // slot 40 (+0x140)
    virtual void unresolved_vfunc_41();   // slot 41 (+0x148)
    virtual void unresolved_vfunc_42();   // slot 42 (+0x150)
    virtual void unresolved_vfunc_43();   // slot 43 (+0x158)
    virtual void unresolved_vfunc_44();   // slot 44 (+0x160)
    virtual void unresolved_vfunc_45();   // slot 45 (+0x168)
    virtual void unresolved_vfunc_46();   // slot 46 (+0x170)
    virtual void unresolved_vfunc_47();   // slot 47 (+0x178)
    virtual void unresolved_vfunc_48();   // slot 48 (+0x180)
    virtual void unresolved_vfunc_49();   // slot 49 (+0x188)
    virtual void unresolved_vfunc_50();   // slot 50 (+0x190)
    virtual void unresolved_vfunc_51();   // slot 51 (+0x198)
    virtual void unresolved_vfunc_52();   // slot 52 (+0x1a0)
    virtual void unresolved_vfunc_53();   // slot 53 (+0x1a8)
    virtual void unresolved_vfunc_54();   // slot 54 (+0x1b0)
    virtual void unresolved_vfunc_55();   // slot 55 (+0x1b8)
    virtual void unresolved_vfunc_56();   // slot 56 (+0x1c0)
    virtual void unresolved_vfunc_57();   // slot 57 (+0x1c8)
    virtual void unresolved_vfunc_58();   // slot 58 (+0x1d0)
    virtual void unresolved_vfunc_59();   // slot 59 (+0x1d8)
    virtual void unresolved_vfunc_60();   // slot 60 (+0x1e0)
    virtual void unresolved_vfunc_61();   // slot 61 (+0x1e8)
    virtual void unresolved_vfunc_62();   // slot 62 (+0x1f0)
    virtual void unresolved_vfunc_63();   // slot 63 (+0x1f8)
    virtual void unresolved_vfunc_64();   // slot 64 (+0x200)
    virtual void unresolved_vfunc_65();   // slot 65 (+0x208)
    virtual void unresolved_vfunc_66();   // slot 66 (+0x210)
    virtual float GetFarDistance() const;   // slot 67 (+0x218)
    virtual float GetNearDistance() const;   // slot 68 (+0x220)

    unsigned char pad_008[0x138];
    NiCamera* pCamera;           // 0x140
    unsigned char pad_148[0x8];
    BSCullingProcess* pCullingProcess;   // 0x150
    unsigned char pad_158[0x4];
    float fCameraFOV;        // 0x15c
};

class NiNodeChildren
{
public:
    unsigned char pad_000[0x134];
    unsigned short usChildCount;   // 0x134
};




namespace nsPipboy_LocalMap
{
void RenderCompanionLocalMap();
}

namespace DrawWorld
{
BSGeometryListCullingProcess* QGeometryListCullingProcess();
void Set1stPersonCameraLocation(const NiPoint3& arLocation);
void SetSunQueryGeom(BSTriShape* apGeom);
void SetWeatherRoot(NiNode* apRoot);
void SetPathingDebugZBiasRoot(NiNode* apRoot);
void Set1stPerson(NiAVObject* apObject);
void SetCombatDebugRoot(NiAVObject* apObject);
void SetWaterRoot(NiAVObject* apObject);
void SetScreenSplatterRoot(NiAVObject* apObject);
void SetScreenSplatterCamera(NiCamera* apCamera);
void SetAdjusted1stPersonFOV(float afFOV);
void SetPathingDebugZBias(float afBias);
void SetFarDistance(float afDistance);
void SetScenegraphThreadStage(unsigned int auiStage);
void Set1stPersonThreadStage(unsigned int auiStage);
void SetCompositeThreadStage(unsigned int auiStage);
void SetUpdateCameraFOV(bool abUpdate);
void Set1stPersonInWorld(bool abInWorld);
void SetWaterEnable(bool abEnable);
void SetRenderingMenuBG(bool abRendering);
void SetShadows(bool abShadows);
void SetFixedWorld(bool abFixed);
void SetVATSEffectRenderFunc(void (*apFunc)(NiCamera*));
void SetLandscapeCullFunc(void (*apFunc)());
void SetInterface3DPostAARenderFunc(void (*apFunc)(unsigned int));
void SetInterface3DRenderFunc(void (*apFunc)(unsigned int));
void SetAdditional1stPersonFunc(void (*apFunc)(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>&));
void SetCompanionLocalMapRenderFunc(void (*apFunc)());
void SetLensFlareRenderFunc(void (*apFunc)(const NiCamera&));
void SetRainOcclusion(bool abOcclusion);
void SetRainDirection(const NiPoint3& arDirection);
void SetRainDistance(const float& arDistance);
void ClearSunShadowFocusTargets();
}

void DrawWorld_SetAnyActorsVisible(bool abAnyActorsVisible);
void DrawWorld_SetCamera(void* apCamera);
void DrawWorld_SetCullingProcess(void* apCullingProcess);
void DrawWorld_SetAdjustedWorldFOV(float afFOV);
void DrawWorld_SetNearDistance(float afDistance);
void DrawWorld_SetScenegraphThreadStage(unsigned int auiStage);
void DrawWorld_SetShadows(bool abSky);
void DrawWorld_SetScreenSplatter(bool abScreenSplatter);
void DrawWorld_SetAdditional1stPersonFunc(void (*apFunc)(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>&));
void DrawWorld_SetOcclusionMapRenderFunc(void (*apFunc)());
void TESWaterSystem_UpdateWaterSystemCallback(NiCamera* apCamera);
void Interface3D_Renderer_RenderPreAA(unsigned int auiDestination);
void Interface3D_Renderer_RenderPostAA(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>& arObjects);

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern TESWaterSystem* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern float fCellAppTime;
extern NiNodeChildren* ScreenSplatter_spRoot;
extern NiCamera* ScreenSplatter_spCamera;
extern unsigned int TESObjectCELL_iNodeCullFlags;
extern bool Precipitation_bRainOcclusion;
extern float Precipitation_fCurrentCubeSize;
extern NiPoint3 Precipitation_kRainDirection;
extern Sky* Main_pSky;
extern TES* tes_2;
extern SceneGraph* Main_spWorldRoot;
extern BSTriShape* Main_spSkyRoot;
extern NiNode* Main_spWeatherRoot;
extern PlayerCharacter* pPlayer_2;
extern float BSDFCompositeShader_DirectionalFogPower;
extern const float fDirectionalFogPower_uValue_str;
extern float BSWaterShader_DirectionalFogPower;
extern int BSShaderManager_St_uiCameraInWaterState;
extern float* BSShaderManager_St;
extern unsigned int BSShaderManager_St_uiFrameCount;
extern unsigned int BSShaderManager_St_uiForceDisableFrame;

struct ShadowFocusFlags
{
    bool bFlag0;
    bool bFlag1;
    bool bFlag2;
};
extern ShadowFocusFlags BSShaderManager_St_ForceDisableSSR;
extern ShadowFocusFlags BSShaderManager_St_PendingForceDisableSSR;

// src: PC_PDB_2019 (Main)
class Main : public BSTEventSink<PositionPlayerEvent>
{
public:
    unsigned char pad_008[0x1ca];
    bool bRenderingMenuBG;   // 0x1d2

    static SceneGraph* WorldRootNode() { return Main_spWorldRoot; }

protected:
    void DrawWorld_PreRender(int auiDestination);
    void SetupShadowFocus();
};

// src: PC_PDB_2019 0x140d3d590
void Main::DrawWorld_PreRender(int auiDestination)
{
    NiPoint3 firstPersonLoc;
    BSTSingletonSDMBase_pinstanceS_PlayerCamera->Get1stPersonCameraPosition(firstPersonLoc);

    bool bfirstPersonInWorld = false;
    pPlayer_2->GetGraphVariableBool(0x11, bfirstPersonInWorld);

    bool bUpdateCameraFOV = !(pPlayer_2->Get3D(true)->uiFlags & 1) &&
                            !UI::QInstance()->GetMenuOpen(InterfaceStrings::QMainMenu()) &&
                            !BSTSingletonSDMBase_pinstanceS_PlayerCamera->QCameraEquals(3);

    bool bShadows;
    if (!static_cast<bool>((TESObjectCELL_iNodeCullFlags >> 11) & 1) &&
        (!tes_2->pInteriorCell || static_cast<bool>((tes_2->pInteriorCell->sCellFlags >> 1) & 1) ||
         UI::QInstance()->GetMenuOpen(InterfaceStrings::QMapMenu()))) {
        bShadows = true;
    } else {
        BSShaderManager_St_uiCameraInWaterState = 0;
        bShadows = false;
        BSTSingletonSDMBase_pinstanceS_TESWaterSystem->iAccumulationCount = 0;
        BSTSingletonSDMBase_pinstanceS_TESWaterSystem->bUnderWater = false;
        BSTSingletonSDMBase_pinstanceS_TESWaterSystem->HideAllDisplacementWater();
    }

    bool bSky = (!tes_2->pInteriorCell &&
                 !(tes_2->GetWorldSpace() && tes_2->GetWorldSpace()->GetNoSky()) &&
                 Sky::GetInstance()->eMode != 0) ||
                (tes_2->pInteriorCell && static_cast<bool>((tes_2->pInteriorCell->sCellFlags >> 8) & 1) &&
                 static_cast<bool>((tes_2->pInteriorCell->sCellFlags >> 11) & 1));

    bool anyActorsVisible;
    NiAVObject* pPlayer3D = pPlayer_2->Get3D(false);
    if (pPlayer3D && !static_cast<bool>(pPlayer3D->uiFlags & 1) && !static_cast<bool>((pPlayer3D->uiFlags >> 39) & 1)) {
        anyActorsVisible = true;
    } else {
        anyActorsVisible = false;
        AnyActorVisibleFunctor findVisible(anyActorsVisible);
        ActorHandle* pIter = 0;
        if (BSTSingletonSDMBase_pinstanceS_ProcessLists->uiHighActorHandleCount)
            pIter = static_cast<ActorHandle*>(BSTSingletonSDMBase_pinstanceS_ProcessLists->HighActorHandleArrayAlloc.data);
        ActorHandle* pEnd = !BSTSingletonSDMBase_pinstanceS_ProcessLists->uiHighActorHandleCount ? 0 : static_cast<ActorHandle*>(BSTSingletonSDMBase_pinstanceS_ProcessLists->HighActorHandleArrayAlloc.data) + BSTSingletonSDMBase_pinstanceS_ProcessLists->uiHighActorHandleCount;
        for (; pIter != pEnd; ++pIter) {
            if (findVisible(*pIter) != BSContainer::FER_CONTINUE)
                break;
        }
    }

    BSWaterShader_DirectionalFogPower = BSDFCompositeShader_DirectionalFogPower = fDirectionalFogPower_uValue_str;
    DrawWorld_SetAnyActorsVisible(anyActorsVisible);
    DrawWorld::Set1stPersonCameraLocation(firstPersonLoc);
    DrawWorld_SetCamera(Main_spWorldRoot->pCamera);
    DrawWorld_SetCullingProcess(Main_spWorldRoot->pCullingProcess);
    DrawWorld::SetSunQueryGeom(Main_spSkyRoot);
    DrawWorld::SetWeatherRoot(Main_spWeatherRoot);
    DrawWorld::SetPathingDebugZBiasRoot(Main_pSky->pSun->pSunBaseNode);
    DrawWorld::Set1stPerson(pPlayer_2->Get3D(true));
    NiNode* pCellRoot = 0;
    if (tes_2->pInteriorCell)
        pCellRoot = tes_2->pInteriorCell->Get3D();
    DrawWorld::SetCombatDebugRoot(reinterpret_cast<NiAVObject*>(pCellRoot));
    DrawWorld::SetWaterRoot(reinterpret_cast<NiAVObject*>(BSTSingletonSDMBase_pinstanceS_TESWaterSystem->GetWaterRoot()));
    DrawWorld::SetScreenSplatterRoot(reinterpret_cast<NiAVObject*>(ScreenSplatter_spRoot));
    DrawWorld::SetScreenSplatterCamera(ScreenSplatter_spCamera);
    WorldRootNode()->fCameraFOV = BSTSingletonSDMBase_pinstanceS_PlayerCamera->GetAdjustedWorldFOV();
    DrawWorld_SetAdjustedWorldFOV(BSTSingletonSDMBase_pinstanceS_PlayerCamera->GetAdjustedWorldFOV());
    DrawWorld::SetAdjusted1stPersonFOV(BSTSingletonSDMBase_pinstanceS_PlayerCamera->GetAdjusted1stPersonFOV());
    DrawWorld::SetPathingDebugZBias(fCellAppTime);
    DrawWorld::SetFarDistance(Main_spWorldRoot->GetFarDistance());
    DrawWorld_SetNearDistance(Main_spWorldRoot->GetNearDistance());
    DrawWorld::SetScenegraphThreadStage(auiDestination);
    DrawWorld::Set1stPersonThreadStage(4);
    DrawWorld_SetScenegraphThreadStage(3);
    DrawWorld::SetCompositeThreadStage(5);
    DrawWorld::SetUpdateCameraFOV(bUpdateCameraFOV);
    DrawWorld::Set1stPersonInWorld(bfirstPersonInWorld);
    DrawWorld::SetWaterEnable(BSTSingletonSDMBase_pinstanceS_VATS->eMode != 1);
    DrawWorld::SetRenderingMenuBG(bRenderingMenuBG);
    DrawWorld::SetShadows(bShadows);
    DrawWorld::SetFixedWorld(tes_2->GetWorldSpace() && (tes_2->GetWorldSpace()->cFlags & 0x40));
    DrawWorld_SetShadows(bSky);
    bool bScreenSplatter;
    if (!ScreenSplatter_spRoot)
        bScreenSplatter = false;
    else
        bScreenSplatter = ScreenSplatter_spRoot->usChildCount > 0;
    DrawWorld_SetScreenSplatter(bScreenSplatter);
    DrawWorld::SetVATSEffectRenderFunc(TESWaterSystem_UpdateWaterSystemCallback);
    DrawWorld::SetLandscapeCullFunc(TESObjectLAND::CullLandShaderBuffers);
    DrawWorld::SetInterface3DPostAARenderFunc(reinterpret_cast<void (*)(unsigned int)>(VatsEffectControl::RenderQueriesAndMask));
    DrawWorld::SetInterface3DRenderFunc(Interface3D_Renderer_RenderPreAA);
    DrawWorld::SetAdditional1stPersonFunc(Interface3D_Renderer_RenderPostAA);
    DrawWorld::SetCompanionLocalMapRenderFunc(nsPipboy_LocalMap::RenderCompanionLocalMap);
    DrawWorld_SetAdditional1stPersonFunc(ProcessLists::Accumulate1stPersonEffects);
    DrawWorld::SetLensFlareRenderFunc(BSImagespaceShaderLensFlare::RenderLensFlare);
    DrawWorld_SetOcclusionMapRenderFunc(Precipitation::RenderOcclusionMap);
    DrawWorld::SetRainOcclusion(Precipitation_bRainOcclusion && 0.0f < BSShaderManager_St[0xbf] &&
                                (Main_pSky->pPrecip->pCurrentPrecip || Main_pSky->pPrecip->pLastPrecip));
    DrawWorld::SetRainDirection(Precipitation_kRainDirection);
    float fRainDistance = Precipitation_fCurrentCubeSize * 0.5f;
    DrawWorld::SetRainDistance(fRainDistance);
    Sun* pSun = Main_pSky->pSun;
    pSun->SetAccumulator(reinterpret_cast<BSShaderAccumulator*>(DrawWorld::QGeometryListCullingProcess()));

    if (BSShaderManager_St_uiFrameCount > BSShaderManager_St_uiForceDisableFrame + 240) {
        BSShaderManager_St_PendingForceDisableSSR.bFlag0 = false;
        BSShaderManager_St_PendingForceDisableSSR.bFlag1 = false;
        BSShaderManager_St_PendingForceDisableSSR.bFlag2 = false;
    }
    BSShaderManager_St_ForceDisableSSR.bFlag0 = BSShaderManager_St_PendingForceDisableSSR.bFlag0;
    BSShaderManager_St_ForceDisableSSR.bFlag1 = BSShaderManager_St_PendingForceDisableSSR.bFlag1;
    BSShaderManager_St_ForceDisableSSR.bFlag2 = BSShaderManager_St_PendingForceDisableSSR.bFlag2;

    if (bSky && !BSShaderManager_St_ForceDisableSSR.bFlag2)
        SetupShadowFocus();
    else
        DrawWorld::ClearSunShadowFocusTargets();
}
}   // namespace ns_Main_DrawWorld_PreRender

// @f4 0x140d41ab0  game/misc/Main.cpp:6100
namespace ns_Main_lambda_774c3124_operator_call {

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
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : m_handle(arOther.m_handle) {}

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

// src: RTTI (NiAVObject; only the flags word at 108 is used here)
// src: modding-community layout (the flags word at 108)
class NiAVObject
{
public:
    virtual ~NiAVObject();

    uint64_t unk08;                         // 08
    uint64_t m_kName_pData;                         // 10
    uint64_t m_spControllers_m_pObject;                         // 18
    uint64_t pExtra;                         // 20
    uint64_t m_pkParent;                         // 28
    uint64_t unk30;                         // 30
    uint64_t unk38;                         // 38
    uint64_t unk40;                         // 40
    uint64_t unk48;                         // 48
    uint64_t unk50;                         // 50
    uint64_t unk58;                         // 58
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    uint64_t unkb8;                         // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    uint64_t m_spCollisionObject_m_pObject;                        // 100
    uint64_t flags;                         // 108
};

class TESObjectCELL;

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (slots 01 to 8b of the primary virtual table are not used here; each carries its
// slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49(); virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c();
    virtual void Virtual4d(); virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50();
    virtual void Virtual51(); virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54();
    virtual void Virtual55(); virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58();
    virtual void Virtual59(); virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c();
    virtual void Virtual5d(); virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60();
    virtual void Virtual61(); virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64();
    virtual void Virtual65(); virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68();
    virtual void Virtual69(); virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c();
    virtual void Virtual6d(); virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70();
    virtual void Virtual71(); virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74();
    virtual void Virtual75(); virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78();
    virtual void Virtual79(); virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c();
    virtual void Virtual7d(); virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80();
    virtual void Virtual81(); virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84();
    virtual void Virtual85(); virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88();
    virtual void Virtual89(); virtual void Virtual8a(); virtual void Virtual8b();
    // src: PC_PDB_2019 0x140405e50 (slot 8c)
    virtual NiAVObject* Get3D() const;

    // src: PC_PDB_2019 0x1404807a0
    const NiPoint3& GetMultiBoundHalfExtent();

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
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    // Only made from a pointer that a lookup found, so the pointer is not tested again.
    ~BSScopedHandleRef()
    {
        this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (BSTTuple<float,BSPointerHandle<Actor> >)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019 0x140d42f40
    template <class A1, class A2>
    uint32_t Add(A1 a1, A2 a2);
};

// src: reasoned layout (the object whose list of nearby actors the lambda fills; the list is at 08)
struct NearbyActorList
{
    uint64_t unk00;                                                                     // 00
    BSTArray<BSTTuple<float, BSPointerHandle<Actor> >, BSTArrayHeapAllocator> actors;   // 08
};

// src: reasoned name (the player character)
extern "C" Actor* pPlayer_2;
// src: reasoned name (the smallest distance kept)
extern "C" float real_3f800000;

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

// src: PC_PDB_2019 (<lambda_774c312478e3f5808debc6c3e76528a0>, a lambda of Game/Misc/Main.cpp)
// src: reasoned layout (the closure: the largest distance kept and the list, both captured by reference)
struct lambda_774c312478e3f5808debc6c3e76528a0
{
    BSContainer::ForEachResult operator()(BSPointerHandle<Actor>& ahActor) const;

    const float& rfMaxDistance;     // 00
    NearbyActorList& rList;         // 08
};

// src: PC_PDB_2019 0x140d41ab0
BSContainer::ForEachResult lambda_774c312478e3f5808debc6c3e76528a0::operator()(BSPointerHandle<Actor>& ahActor) const
{
    // Look the actor up; an actor that no longer resolves is skipped.
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spactor);
    if (spactor)
    {
        // Q14: the reference is handed to a second holder that drops it; one holder with a destructor handed
        // straight to the lookup keeps the pointer in memory and reloads it from there.
        BSScopedHandleRef<Actor> spref(spactor);

        // Only actors with loaded 3D whose flag bit 39 is clear are considered.
        // Q14: the flag word is shifted and narrowed before the test; a mask test with a 64-bit constant
        // compiles to a different test.
        if (spref->Get3D() && !((uint8_t)(spref->Get3D()->flags >> 39) & 1))
        {
            // Squared distance from the player to the actor.
            __m128 distVectorC = _mm_sub_ps(_mm_load_ps(&pPlayer_2->location.x),
                                            _mm_load_ps(&spref->location.x));
            // Q14: the difference is also kept as four floats; without that copy the frame shrinks.
            __declspec(align(16)) float afDelta[4];
            _mm_store_ps(afDelta, distVectorC);
            __m128 vSq = _mm_mul_ps(distVectorC, distVectorC);
            __m128 vYZ = _mm_shuffle_ps(vSq, vSq, 0x99);
            vSq = _mm_add_ss(vSq, vYZ);
            vYZ = _mm_shuffle_ps(vYZ, vYZ, 0x55);
            vSq = _mm_add_ss(vSq, vYZ);
            vSq = _mm_shuffle_ps(vSq, vSq, 0);
            float fDistanceSq = _mm_cvtss_f32(vSq);

            // Take the actor's size off: the larger of its two horizontal half extents, squared.
            const NiPoint3& extent = spref->GetMultiBoundHalfExtent();
            // Q14: both extents are read into locals, y first; comparing the members in place reads x first.
            float fY = extent.y;
            float fX = extent.x;
            float fRadius = fX > fY ? fX : fY;
            float fDistance = fDistanceSq - fRadius * fRadius;

            // Never below the smallest distance kept.
            // Q14: the result starts at the minimum and takes the distance when it is not below it; raising the
            // distance to the minimum in place compiles to a different branch.
            float fClamped = real_3f800000;
            if (fDistance >= real_3f800000)
                fClamped = fDistance;

            // Actors closer than the largest distance are added to the list with their distance.
            if (fClamped < rfMaxDistance)
                rList.actors.Add(fClamped, ahActor);
        }
    }
    // The search goes on with the next actor.
    return BSContainer::FER_CONTINUE;
}
}   // namespace ns_Main_lambda_774c3124_operator_call
