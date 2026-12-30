#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
// src: PC_PDB_2019 0x14084c5e0
// CombatBehaviorFlipDynamicObject::Enter
// Unit: Game/AI/Combat/CombatBehaviorChargingMovement.cpp (CombatBehaviorChargingMovement.obj)
//
// Entering the flip behaviour: the dynamic object the context picked is taken, the flip animation is
// asked how long it runs, and the attacker is given a path to a point beside the object from which it
// can flip it.  The object's Havok shape gives its oriented box in game space; the box's most vertical
// axis is its up axis and the two others, grown by the attacker's width, give the four points at the
// middle of its edges.  The first of those that the navmesh keeps close enough to itself, and that the
// attacker does not have to turn away from the target to reach, becomes the path's goal; when none of
// them does, the object is remembered as a problematic one and the behaviour fails.
#include "f4_common.h"
#include "AITimer.h"
#include "hkPlanarPrelude.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include <intrin.h>
#include <math.h>
#include "shared/CombatBehaviorAction.h"

inline void* operator new(size_t, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) { }

// gamebryo/corelibs/nimain/nirefobject.h
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    // src: PC_PDB_2019 0x1400118f0 (the new count is not used by any caller here)
    void DecRefCount()
    {
        if (static_cast<unsigned int>(
                _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount))) == 0)
        {
            DeleteThis();
        }
    }

    unsigned int m_uiRefCount;
};

// The handled objects keep the free-list bits of their handle in the high bits of the count.
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((static_cast<unsigned int>(
                 _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount))) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

#include "NiPointer.h"

// src: PC_PDB_2019 NiPoint3  (gamebryo/corelibs/nimain/nipoint3.h)
#include "NiPoint3.h"

// shared/directxmath, as the unit's BS_USE_DIRECTX_MATH build uses it
namespace DirectX
{
    __declspec(align(16)) struct XMVECTORI32
    {
        union
        {
            unsigned int u[4];
            __m128 v;
        };
    };

    // Keeps the first three components and clears the fourth, and the one that keeps only the fourth.
    extern const XMVECTORI32 g_XMMask3;
    extern const XMVECTORI32 g_XMMaskW;
}

// The vector whose components are all infinite, used to drop a normalized vector whose length
// overflowed; the mask that keeps the magnitude of a float; one in every component; and a half.
extern const __m128 DirectX_g_XMInfinity;
extern const float real_3f800000;
extern const __m128 xmm_3f0000003f0000003f0000003f000000;

// src: PC_PDB_2019 NiPoint3A  (gamebryo/corelibs/nimain/nipoint3.h)
namespace DirectX
{
    typedef __m128 XMVECTOR;
    typedef const XMVECTOR FXMVECTOR;

    inline XMVECTOR XMVectorAdd(FXMVECTOR V1, FXMVECTOR V2)
    {
        return _mm_add_ps(V1, V2);
    }
    inline XMVECTOR XMVectorSubtract(FXMVECTOR V1, FXMVECTOR V2)
    {
        return _mm_sub_ps(V1, V2);
    }
    inline XMVECTOR XMVectorMultiply(FXMVECTOR V1, FXMVECTOR V2)
    {
        return _mm_mul_ps(V1, V2);
    }
    inline XMVECTOR XMVectorDivide(FXMVECTOR V1, FXMVECTOR V2)
    {
        return _mm_div_ps(V1, V2);
    }
    inline XMVECTOR XMVectorSqrt(FXMVECTOR V)
    {
        return _mm_sqrt_ps(V);
    }
    inline XMVECTOR XMVectorNotEqual(FXMVECTOR V1, FXMVECTOR V2)
    {
        return _mm_cmpneq_ps(V1, V2);
    }
    inline XMVECTOR XMVectorReplicate(float Value)
    {
        return _mm_set_ps1(Value);
    }
    inline XMVECTOR XMVectorAndInt(FXMVECTOR V1, FXMVECTOR V2)
    {
        return _mm_and_ps(V1, V2);
    }
    inline XMVECTOR XMVectorSplatX(FXMVECTOR V)
    {
        return _mm_shuffle_ps(V, V, _MM_SHUFFLE(0, 0, 0, 0));
    }
    inline XMVECTOR XMVectorSplatY(FXMVECTOR V)
    {
        return _mm_shuffle_ps(V, V, _MM_SHUFFLE(1, 1, 1, 1));
    }
    inline XMVECTOR XMVectorSplatZ(FXMVECTOR V)
    {
        return _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
    }
    inline XMVECTOR XMVector3Dot(FXMVECTOR V1, FXMVECTOR V2)
    {
        XMVECTOR vDot = XMVectorMultiply(V1, V2);
        XMVECTOR vTemp = _mm_shuffle_ps(vDot, vDot, _MM_SHUFFLE(2, 1, 2, 1));
        vDot = _mm_add_ss(vDot, vTemp);
        vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
        vDot = _mm_add_ss(vDot, vTemp);
        return _mm_shuffle_ps(vDot, vDot, _MM_SHUFFLE(0, 0, 0, 0));
    }
}

namespace DirectX
{
    // An aligned vector as it lies in memory.
    inline __m128 XMLoadFloat4A(const float* pSource)
    {
        return _mm_load_ps(pSource);
    }
}

__declspec(align(16)) class NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() { }
    NiPoint3A(float afX, float afY, float afZ) : NiPoint3(afX, afY, afZ) { }
    NiPoint3A(const NiPoint3& arPoint) : NiPoint3(arPoint) { }
    NiPoint3A(const __m128& arVector) { _mm_store_ps(&x, arVector); }
    NiPoint3A(const __m128i& arVector) { _mm_store_si128(reinterpret_cast<__m128i*>(&x), arVector); }

    const NiPoint3& QPoint3() const { return *this; }
    __m128 QValue() const { return DirectX::XMLoadFloat4A(&x); }

    NiPoint3A& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    NiPoint3A& operator=(const __m128& arVector)
    {
        _mm_store_ps(&x, arVector);
        return *this;
    }

    NiPoint3A& operator=(const __m128i& arVector)
    {
        _mm_store_si128(reinterpret_cast<__m128i*>(&x), arVector);
        return *this;
    }

    NiPoint3A& operator=(const NiPoint3A& arPoint)
    {
        _mm_store_ps(&x, _mm_load_ps(&arPoint.x));
        return *this;
    }

    NiPoint3A operator+(const NiPoint3A& arPoint) const
    {
        return DirectX::XMVectorAdd(QValue(), arPoint.QValue());
    }

    NiPoint3A operator-(const NiPoint3A& arPoint) const
    {
        return DirectX::XMVectorSubtract(QValue(), arPoint.QValue());
    }

    NiPoint3A operator*(float afScale) const
    {
        return DirectX::XMVectorMultiply(QValue(), DirectX::XMVectorReplicate(afScale));
    }

    NiPoint3A operator*(const __m128& arScale) const
    {
        return DirectX::XMVectorMultiply(QValue(), arScale);
    }

    NiPoint3A& operator+=(const NiPoint3A& arPoint)
    {
        _mm_store_ps(&x, DirectX::XMVectorAdd(QValue(), arPoint.QValue()));
        return *this;
    }

    NiPoint3A& operator*=(float afScale)
    {
        _mm_store_ps(&x, DirectX::XMVectorMultiply(QValue(), DirectX::XMVectorReplicate(afScale)));
        return *this;
    }

    // The squared length of the first three components.
    float SqrLength() const
    {
        const __m128 kVector = QValue();
        __m128 kDot = DirectX::XMVectorMultiply(kVector, kVector);
        __m128 kTemp = _mm_shuffle_ps(kDot, kDot, _MM_SHUFFLE(2, 1, 2, 1));
        const __m128 kTemp2 = _mm_shuffle_ps(kTemp, kTemp, _MM_SHUFFLE(1, 1, 1, 1));
        kDot = _mm_add_ss(kDot, kTemp);
        return _mm_cvtss_f32(_mm_add_ss(kDot, kTemp2));
    }

    // This vector scaled to unit length; a vector with no usable length has none.
    NiPoint3A UnitVector() const
    {
        const __m128 kVector = QValue();
        const __m128 kLength = DirectX::XMVectorSqrt(DirectX::XMVector3Dot(kVector, kVector));
        const __m128 kUnit = DirectX::XMVectorDivide(kVector, kLength);
        const __m128 kUsable = DirectX::XMVectorNotEqual(kLength, DirectX_g_XMInfinity);
        return DirectX::XMVectorAndInt(DirectX::XMVectorAndInt(kUnit, DirectX::XMVectorNotEqual(kLength, _mm_setzero_ps())), kUsable);
    }

    // Scales this vector to unit length and returns the length it had.
    float Unitize()
    {
        const __m128 kVector = QValue();
        const __m128 kLength = DirectX::XMVectorSqrt(DirectX::XMVector3Dot(kVector, kVector));
        const __m128 kUnit = DirectX::XMVectorDivide(QValue(), kLength);
        const __m128 kUsable = DirectX::XMVectorNotEqual(_mm_setzero_ps(), kLength);
        _mm_store_ps(&x, DirectX::XMVectorAndInt(DirectX::XMVectorAndInt(kUnit, kUsable),
                                    DirectX::XMVectorNotEqual(kLength, DirectX_g_XMInfinity)));
        return _mm_cvtss_f32(kLength);
    }

    float w;
};

__declspec(align(16)) class NiMatrix3
{
public:
    NiPoint3A m_pEntry[3];
};

__declspec(align(16)) class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>  (bscore/bspointerhandlemanager.h)
template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() { }
    BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) { }
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        H::operator=(arHandle);
        return *this;
    }
};

class Actor;
class TESForm;
class TESObjectREFR;
class HandleManager;
class NiAVObject;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);

    // An object that is not reference counted any more cannot be handled: it gets the null handle.
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > GetHandle(T* apObject);
};

template <>
bool BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
    const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<Actor>& arspOut);
template <>
bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<TESObjectREFR>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

template <class T, class M>
inline BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >
BSPointerHandleManagerInterface<T, M>::GetHandle(T* apObject)
{
    if (apObject != 0 && (apObject->m_uiRefCount & 0x3ff) == 0)
        return BSUntypedPointerHandle_21_5_hNull;

    return CreateHandle(apObject);
}

// src: PC_PDB_2019 BSFixedString  (bscore/bsfixedstring.h)
class BSFixedString
{
public:
    ~BSFixedString();                       // 0x141b41e60

    const char* pData;
};

class BGSKeyword;
class TBO_InstanceData;


// src: PC_PDB_2019 IKeywordFormBase  (shared/formcomponents/ikeywordformbase.h)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword,
                            const TBO_InstanceData* apInstanceData) const;
};

// The event sinks and the animation graph holder the reference carries between its handle base and
// its keyword base.
class BSTEventSinkBase1
{
public:
    virtual void SinkUnk1();
};

class BSTEventSinkBase2
{
public:
    virtual void SinkUnk2();
};

class BSTEventSinkBase3
{
public:
    virtual void SinkUnk3();
};

class IAnimationGraphManagerHolder
{
public:
    virtual void HolderUnk();
};

// src: PC_PDB_2019 TESForm  (shared/tesforms/tesform.h)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk005();
    virtual void Unk006();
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
    virtual void Unk050();
    virtual void Unk051();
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
    virtual void Unk076();
    virtual void Unk077();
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
    virtual void Unk112();
    virtual void Unk113();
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
    virtual void Unk139();
    virtual NiAVObject* Get3D() const;

    TESFileArray* pSourceFiles;                     // +0x08
    unsigned int uiFormFlags;               // +0x10
    unsigned int uiFormID;                  // +0x14
    unsigned short usInGameFormFlags;       // +0x18
    unsigned char cFormType;                // +0x1a
};

// src: PC_PDB_2019 TESObjectREFR  (shared/tesforms/world/tesobjectrefr.h)
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSinkBase1,
                      public BSTEventSinkBase2,
                      public BSTEventSinkBase3,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase
{
public:
    __declspec(noalias) TESForm* GetSpace() const;                          // 0x14040f1d0

    unsigned long long RefrData[15];                    // +0x058
    NiPoint3A Position;                                 // +0x0d0
};

// src: PC_PDB_2019 Actor  (game/actors/actor.h)
class Actor : public TESObjectREFR
{
public:
    float GetRadius() const;                            // 0x140d864d0
    unsigned char GetTraversalFlags() const;            // 0x140d71b70
};

// Actor::GetActorWidthOrRefDiameter: the width the actor needs beside the object it flips.
float Actor_GetWidth(Actor* apActor);

// src: PC_PDB_2019 hknpShape  (havok/source/physics/physics/collide/shape/hknpshape.h)
class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void ShapeUnk001();
    virtual void ShapeUnk002();
    virtual void ShapeUnk003();
    virtual void ShapeUnk004();
    virtual void ShapeUnk005();
    virtual void CalcAabb(const hkTransformf& arTransform, hkAabb& arAabb) const;
};

// src: PC_PDB_2019 bhkNPCollisionObject  (bshavok/bhknpcollisionobject.h)
class bhkNPCollisionObject
{
public:
    const hknpShape* GetShape() const;                              // 0x141d7f810
    bool GetTransform(hkTransformf& arTransform) const;             // 0x141d80260
};

namespace bhkUtilFunctions
{
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);    // 0x141d8ce70
}

// The scale between Havok's units and the game's, in every component.
extern const __m128 vHk2BSScaleSC_CombatBehaviorChargingMovement;

// src: PC_PDB_2019 BSPathingLocation  (bspathfinding/bspathinglocation.h)
class BSNavmeshInfo;
class BSPathingCell;

struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter() { }
    virtual void FilterUnk001();
    virtual void FilterUnk002();
};

// The filter that keeps the triangles an actor with these traversal flags can stand on, within a
// height band of the location.
struct FindTriangleForLocationTraversableFilter : FindTriangleForLocationFilter
{
    FindTriangleForLocationTraversableFilter(unsigned char aucTraversalFlags, float afMinZ,
                                             float afMaxZ);         // 0x14248c5c0
    ~FindTriangleForLocationTraversableFilter() { }

    float fMinZ;                                        // +0x08
    float fMaxZ;                                        // +0x0c
    unsigned char ucTraversalFlags;                     // +0x10
};

class BSPathingLocation
{
public:
    BSPathingLocation();                                // 0x142488da0
    ~BSPathingLocation();                               // 0x1424891c0

    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter& arFilter);   // 0x142489fb0

    NiPoint3 Location;                                  // +0x00
    const BSNavmeshInfo* pNavMesh;                      // +0x10
    const void* pNavMeshes;                             // +0x18
    BSPathingCell* pCell;                               // +0x20
    unsigned short usTriangle;                          // +0x28
    unsigned char uiFlags;                              // +0x2a
    unsigned char uiClientData;                         // +0x2b
};

// src: PC_PDB_2019 Pathing  (bspathfinding/pathing.h)
class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const NiPoint3& arLocation,
                                          TESObjectREFR* apReference);  // 0x140768700
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;

// src: PC_PDB_2019 BSPathingGoal  (bspathfinding/bspathinggoal.h)
class BSPathingGoal
{
public:
    void SetPointToFace(const NiPoint3& arPoint, float afAngle);    // 0x142503940

    unsigned long long GoalData[5];                     // +0x00
};

class BSPathingRequest
{
public:
    unsigned long long RequestData[9];                  // +0x00
    BSPathingGoal kGoal;                                // +0x48
};

// src: PC_PDB_2019 BGSWorldLocation  (shared/misc/bgsworldlocation.h)
class BGSWorldLocation
{
public:
    BGSWorldLocation(TESForm* apSpace, const NiPoint3& arLocation)
        : pSpace(apSpace)
    {
        kLocation.x = arLocation.x;
        kLocation.y = arLocation.y;
        kLocation.z = arLocation.z;
    }

    NiPoint3 kLocation;                                 // +0x00
    unsigned int uiPad0c;                               // +0x0c
    TESForm* pSpace;                                    // +0x10
};

// src: PC_PDB_2019 CombatObject  (game/ai/combat/combatobject.h)
class CombatObject : public NiRefObject
{
};

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public NiRefObject
{
public:
    virtual void PathUnk_002();
    virtual void PathUnk_003();
    virtual void PathUnk_004();
    virtual void Update();
    virtual void PathUnk_006();
    virtual void Search();
    virtual void PathUnk_008();
    virtual void PathUnk_009();
    virtual void PathUnk_010();
    virtual void PathUnk_011();
    virtual void PathUnk_012();
    virtual void PathUnk_013();
    virtual void PathUnk_014();
    virtual void PathUnk_015();
    virtual void PathUnk_016();
    virtual BSPathingRequest* QPathingRequest();

    unsigned int uiRequestID;                           // +0x010
    unsigned int eState;                                // +0x014
};

// src: PC_PDB_2019 CombatAimController  (game/ai/combat/combataimcontroller.h)
class CombatAimController : public CombatObject
{
public:
    enum PRIORITY
    {
        kPriorityFlip = 6
    };
};

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT() { }
    CombatFlagsT(T aFlags) : Flags(aFlags) { }
    static CombatFlagsT MakeZeroed(T aFlags) { CombatFlagsT k; memset(&k, 0, sizeof(k)); k.Flags = aFlags; return k; }

    T Flags;
};
void* AllocateDefaultAlignedBytes(size_t auiSize);

class CombatController;
class CombatDisableAimController : public CombatAimController
{
public:
    void* operator new(size_t auiSize) { return AllocateDefaultAlignedBytes(auiSize); }
    void operator delete(void*) { }
    CombatDisableAimController(CombatController* apController, CombatAimController::PRIORITY aePriority,
                               CombatFlagsT<int> aOptions = CombatFlagsT<int>::MakeZeroed(0));

    unsigned long long ControllerData[6];
};

// NiPointer<CombatAimController>::operator= and NiPointer<CombatTargetLocation>::operator=, the
// out-of-line instantiations the unit shares with its neighbours.
template <>
NiPointer<CombatAimController>&
NiPointer<CombatAimController>::operator=(CombatAimController* apObject);

void NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(NiPointer<CombatPath>* apPointer, CombatPath* apObject);

// src: PC_PDB_2019 ActionInput  (shared/misc/bgsactiondata.h)
class ActionInput
{
public:
    struct Data
    {
        Data(float afData) { memset(this, 0, sizeof(*this)); fData = afData; }
        union { float fData; int iData; unsigned int uiData; };
    };

    virtual ~ActionInput();                             // 0x14016a880

    unsigned long long InputData[4];                    // +0x08
};

// src: PC_PDB_2019 AnimationSystemUtils::UtilsClipData  (shared/animation/animationsystemutils.h)
namespace AnimationSystemUtils
{
    struct UtilsClipData
    {
        ~UtilsClipData();                               // 0x1407ff8b0

        unsigned long long ClipData[4];
    };
}

#include "BSScrapArray.h"

// src: PC_PDB_2019 BSScrapArray<T>  (bscore/bstarray.h)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() { }
    ~BSScrapArray()
    {
        T* pItem = static_cast<T*>(data);
        if (pItem)
        {
            unsigned int uiSize = size;
            if (uiSize)
            {
                for (size_t i = uiSize; i != 0; --i)
                {
                    pItem->~T();
                    ++pItem;
                }
            }

            Deallocate();
            size = 0;
        }
    }

private:
    BSScrapArray(const BSScrapArray&);
};

// src: PC_PDB_2019 BGSActionData  (shared/misc/bgsactiondata.h)
class BGSAction;

class BGSActionData : public ActionInput
{
public:
    ~BGSActionData() { }

    BSFixedString kEventName;                           // +0x28
    BSFixedString kAnimationName;                       // +0x30
    unsigned long long ActionData[5];                   // +0x38
};

// src: PC_PDB_2019 CombatAnimation  (game/ai/combat/combatanimation.h)
class CombatAnimation
{
public:
    enum ANIM
    {
        kFlipDynamicObject = 27
    };

    CombatAnimation(Actor* apActor, ANIM aeAnim, ActionInput::Data aData);  // 0x140ff9600
    ~CombatAnimation() { }

    bool Check();                                                           // 0x140ff98b0
    bool GetEventData(const BSFixedString& arEventName, float& arfValue);    // 0x140ff9b40

    BGSActionData kActionData;                                              // +0x00
    BSScrapArray<AnimationSystemUtils::UtilsClipData> kClips;                // +0x60
    unsigned int uiCombatAnimState;                                         // +0x80

private:
    CombatAnimation(const CombatAnimation&);
};

// The angle between two headings.
float GetAngleDelta(float afAngle1, float afAngle2);                        // 0x1406c7d90

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatactorcontext.h)
class CombatController
{
public:
    unsigned long long ContextData[13];                     // +0x000
    ActorHandle hAttacker;                                  // +0x068
    ActorHandle hTarget;                                    // +0x06c
    unsigned long long ContextData070[33];                  // +0x070
    Actor* pCachedAttacker;                                 // +0x178
    Actor* pCachedTarget;                                   // +0x180
};

class CombatBehaviorController
{
public:
    unsigned long long BehaviorData[13];                    // +0x000
    CombatController* pCombatController;                      // +0x068
};

// The offset of one behaviour context in the thread's context buffer.
class CombatBehaviorContextEntry
{
public:
    unsigned long long uiNodeIndex;                          // +0x00
    unsigned int uiContextOffset;                            // +0x08
};

class CombatBehaviorContextStack
{
public:
    char* pBuffer;                                           // +0x000
    unsigned long long uiBufferSize;                         // +0x008
    unsigned int uiCapacityAndLocal;                         // +0x010 (bit 31: entries are local)
    unsigned int uiEntryCount;                               // +0x014
    CombatBehaviorContextEntry* pEntries;                    // +0x018
};

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    void SetFailed(bool abFailed);                           // 0x1410c7fd0
    void Ascend();                                           // 0x1410c7be0

    unsigned long long ThreadData[37];                       // +0x000
    CombatBehaviorContextStack* pContextStack;               // +0x128
    unsigned long long uiContextIndex;                       // +0x130
    unsigned long long ThreadData138[4];                     // +0x138
    CombatBehaviorController* pContextData;                 // +0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// The current AI time, the time the path is rechecked after, the distance the goal may be from the
// point beside the object, the weight a problematic flip throw target is remembered with, the angle
// the attacker may have to turn by, the degrees to radians scale, one degree in radians and
// the angle the goal is pointed at the target with.
extern const float AITimer_fTimer;
extern const float fCombatChargingFlipThrowRecheckPathTime_uValue_str;
extern const float fCombatChargingFlipThrowRadiusPadding_uValue_str;
extern const float fCombatChargingProblematicTargetIgnoreSeconds_uValue_str;
extern const float fCombatChargingFlipThrowMaxDegrees_uValue_str;
extern const float DEG_TO_RAD_CombatBehaviorChargingMovement;
extern const float DEG_1_CombatBehaviorChargingMovement;
extern const float fCombatAngleTolerance_uValue_str;

// The animation event the flip's duration is read from.
extern const BSFixedString FixedStrings_strHitFrame;

class CombatTargetLocation;
class CombatTrackTargetAimController;
class CombatActorHitEvent;
class CombatMeleeAttackEvent;
class CombatNonSupportContactEvent;

template <class TContext>
class CombatBehaviorContext
{
};

template <class TSink, class TEvent>
class CombatBehaviorEventSink
{
};

class AITimeStamp
{
public:
    float fTime;
};


// src: PC_PDB_2019 CombatBehaviorContextCloseMovement  (game/ai/combat/combatbehaviorclosemovement.h)
class CombatBehaviorContextCloseMovement :
    public CombatBehaviorContext<CombatBehaviorContextCloseMovement>
{
public:
    NiPointer<CombatTrackTargetAimController> spAimController;      // +0x000
    NiPointer<CombatTargetLocation> spTargetLocation;               // +0x008
};

// src: PC_PDB_2019 CombatProblematicTargets  (game/ai/combat/combatproblematictargets.h)
class CombatProblematicTargets
{
public:
    void Add(ObjectRefHandle ahTarget, float afWeight);             // 0x140845fc0

    unsigned long long Targets000;
    unsigned long long Targets008;
    unsigned long long Targets010;
};

// src: PC_PDB_2019 CombatBehaviorContextChargingMovement
// (game/ai/combat/combatbehaviorchargingmovement.h)
class CombatBehaviorContextChargingMovement :
    public CombatBehaviorContextCloseMovement,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatActorHitEvent>,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatMeleeAttackEvent>
{
public:
    // src: PC_PDB_2019 0x1408486c0
    // The object a flip or a throw could not be done on, remembered so another one is picked.
    void AddProblematicFlipThrowTarget(ObjectRefHandle ahTarget)
    {
        ProblematicFlipThrowTargets.Add(ahTarget, fCombatChargingProblematicTargetIgnoreSeconds_uValue_str);
        bKeepTryingToFlipThrow = false;
    }

    // src: PC_PDB_2019 0x1408482d0
    void SetMoveTarget(Actor* apTarget)
    {
        hMoveTarget = BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(apTarget);
    }

    NiPointer<CombatTargetLocation> spChargeTargetLocation;         // +0x018
    ActorHandle hMoveTarget;                                        // +0x020
    NiPointer<Actor> spPriorityTarget;                              // +0x028
    AITimeStamp AllowFlipDynamicObject;                             // +0x030
    AITimeStamp AllowRecheckNearDynamicObject;                      // +0x034
    AITimeStamp AllowAOEAttack;                                     // +0x038
    AITimeStamp AllowSideswipe;                                     // +0x03c
    AITimeStamp AllowChargeRoar;                                    // +0x040
    AITimeStamp AllowDisengage;                                     // +0x044
    ObjectRefHandle hDynamicObjectThatTargetIsNear;                 // +0x048
    float fTimeInCloseProximityToTarget;                            // +0x04c
    float fTimeNearTargetWithoutHitting;                            // +0x050
    bool bKeepTryingToFlipThrow;                                    // +0x054
    CombatProblematicTargets ProblematicFlipThrowTargets;           // +0x058
};

// An actor named by the context: its cached pointer, and the handle to resolve when there is none.
struct CombatActorRef
{
    CombatActorRef(Actor* apActor, const ActorHandle& arhContext)
        : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : arhContext)
    {
    }

    Actor* pActor;
    ActorHandle hActor;
};

// An actor held for the length of a behaviour step: the smart pointer that keeps a resolved actor
// alive, and the pointer to use (the resolved one, or the context's cached one).
struct CombatActorPtr
{
    CombatActorPtr(const CombatActorRef& arRef)
    {
        Actor** ap = &pActor;
        if (arRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                arRef.hActor, spActor);
            *ap = spActor;
        }
        else
        {
            *ap = arRef.pActor;
        }
    }
    operator Actor*() const { return pActor; }
    Actor* operator->() const { return pActor; }
    NiPointer<Actor> spActor;
    Actor* pActor;
};

class CombatBehaviorAccessors
{
public:
    static void Fail();                                             // 0x140870280

    static CombatController* GetActorContext()
    {
        return CombatBehaviorController_pCurrentThread->pContextData->pCombatController;
    }

    static CombatActorRef GetAttackerRef()
    {
        const ActorHandle hContext = GetActorContext()->hAttacker;
        return CombatActorRef(GetActorContext()->pCachedAttacker, hContext);
    }

    static CombatActorRef GetTargetRef()
    {
        const ActorHandle hContext = GetActorContext()->hTarget;
        return CombatActorRef(GetActorContext()->pCachedTarget, hContext);
    }

    // The context of the behaviour node the thread is running, in the thread's context buffer.
    static CombatBehaviorContextChargingMovement* GetCurrentContext()
    {
        CombatBehaviorThread* const pThread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorContextStack* const pStack = pThread->pContextStack;
        const unsigned long long uiContext = pThread->uiContextIndex;
        const CombatBehaviorContextEntry* const pEntries =
            (pStack->uiCapacityAndLocal & 0x80000000) != 0
                ? reinterpret_cast<const CombatBehaviorContextEntry*>(&pStack->pEntries)
                : pStack->pEntries;
        return reinterpret_cast<CombatBehaviorContextChargingMovement*>(
            pStack->pBuffer + pEntries[static_cast<unsigned int>(uiContext)].uiContextOffset);
    }

};

template <class TContext, class TAction>
class CombatBehaviorContextChild
{
public:
    TContext* GetContext() const;                                   // 0x140872590
};

template <class TContext>
class CombatBehaviorContextAction :
    public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

class CombatPathUtilities
{
public:
    static CombatPath* CreatePath(Actor* apActor, const BGSWorldLocation& arGoal, float afRadius,
                                  CombatFlagsT<__int64> aFlags);    // 0x1411f79d0
};

// src: PC_PDB_2019 CombatBehaviorFlipDynamicObject
// (game/ai/combat/combatbehaviorchargingmovement.h)
class CombatBehaviorFlipDynamicObject :
    public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>,
    public CombatBehaviorEventSink<CombatBehaviorFlipDynamicObject, const CombatNonSupportContactEvent>
{
public:
    enum FLIP_STATE
    {
        FLIP_STATE_FLIP = 0,
        FLIP_STATE_THROW = 1
    };

    void Enter();                                                   // 0x14084c5e0
    void FailAndWaitBeforeRetry(bool abKeepTrying);                 // 0x14084df20

    NiPointer<CombatPath> spPath;                                   // +0x008
    NiPointer<CombatAimController> spAimController;                 // +0x010
    AITimer fFlipTimer;                                             // +0x018
    AITimeStamp AllowRecheckPath;                                   // +0x020
    ObjectRefHandle hRefToFlip;                                     // +0x024
    FLIP_STATE ePhase;                                              // +0x028
    NiPoint3A FlipPoint;                                            // +0x030
};

// A point turned by a rotation.
inline __m128 RotatePoint(const NiMatrix3& arRotate, const NiPoint3A& arPoint)
{
    return DirectX::XMVectorAdd(
            DirectX::XMVectorAdd(_mm_mul_ps(DirectX::XMVectorSplatX(arPoint.QValue()), arRotate.m_pEntry[0].QValue()),
                       _mm_mul_ps(DirectX::XMVectorSplatY(arPoint.QValue()), arRotate.m_pEntry[1].QValue())),
            _mm_mul_ps(DirectX::XMVectorSplatZ(arPoint.QValue()), arRotate.m_pEntry[2].QValue()));
}

// A Havok position in game units.
inline NiPoint3A HavokToGameUnits(const hkVector4f& arVector)
{
    return _mm_mul_ps(arVector.m_quad, vHk2BSScaleSC_CombatBehaviorChargingMovement);
}

// src: PC_PDB_2019 0x14084c5e0
inline bool CheckAngle(const NiPoint3& arDir1, const NiPoint3& arDir2)
{
    if (arDir1.x == 0.0f && arDir1.y == 0.0f)
        return false;
    if (arDir2.x == 0.0f && arDir2.y == 0.0f)
        return false;
    const float fAngle2 = arDir2.GetZAngleFromVector();
    const float fDelta = GetAngleDelta(arDir1.GetZAngleFromVector(), fAngle2);
    const float fMaxAngle = DEG_TO_RAD_CombatBehaviorChargingMovement * fCombatChargingFlipThrowMaxDegrees_uValue_str;
    return fabsf(fDelta) <= fMaxAngle;
}

// src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry  (bscore/bspointerhandlemanager.h)
// One slot of the handle table: the age and in-use bits of the handle, and the object it stands for.
struct HandleTableEntry
{
    unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
    unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
    bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }

    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleTableEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023870
template <>
bool BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
    const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& arHandle,
    NiPointer<Actor>& arspOut)
{
    if (arHandle.iBits)
    {
        const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
        const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
        const HandleTableEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
        arspOut = static_cast<Actor*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!rEntry.IsValid(uiEntryAge) || (arspOut->m_uiRefCount >> 11) != uiEntryIndex)
            arspOut = 0;
    }
    else
    {
        arspOut = 0;
    }
    return arspOut != 0;
}

// @f4-second-body 0x14000ab60
template <>
bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle,
    NiPointer<TESObjectREFR>& arspOut)
{
    if (arHandle.iBits)
    {
        const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
        const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
        const HandleTableEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
        arspOut = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!rEntry.IsValid(uiEntryAge) || (arspOut->m_uiRefCount >> 11) != uiEntryIndex)
        {
            arHandle.iBits = 0;
            arspOut = 0;
        }
    }
    else
    {
        arspOut = 0;
    }
    return arspOut != 0;
}

void CombatBehaviorFlipDynamicObject::Enter()
{
    spPath = 0;
    hRefToFlip = CombatBehaviorAccessors::GetCurrentContext()->hDynamicObjectThatTargetIsNear;
    CombatBehaviorAccessors::GetCurrentContext()->bKeepTryingToFlipThrow = true;
    AllowRecheckPath.fTime = AITimer_fTimer + fCombatChargingFlipThrowRecheckPathTime_uValue_str;
    ePhase = FLIP_STATE_FLIP;

    CombatActorPtr spattacker(CombatBehaviorAccessors::GetAttackerRef());
    Actor* const pattacker = spattacker;

    CombatActorPtr sptarget(CombatBehaviorAccessors::GetTargetRef());
    Actor* const ptarget = sptarget;

    NiPointer<TESObjectREFR> sprefToFlip;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRefToFlip,
                                                                                   sprefToFlip);
    TESObjectREFR* const pRefToFlip = sprefToFlip;
    if (pattacker == 0 || ptarget == 0 || pRefToFlip == 0)
    {
        FailAndWaitBeforeRetry(false);
        return;
    }

    GetContext()->SetMoveTarget(ptarget);

    hkTransformf hktransform;
    hkAabb localAabb;

    float ftime = 0.0f;
    CombatAnimation flipAnim(pattacker, CombatAnimation::kFlipDynamicObject,
                             ActionInput::Data(0.0f));
    if (!flipAnim.Check() || !flipAnim.GetEventData(FixedStrings_strHitFrame, ftime))
    {
        FailAndWaitBeforeRetry(false);
        return;
    }

    GetContext()->bKeepTryingToFlipThrow = true;

    const NiPoint3& rTargetLocation = ptarget->Position;
    NiAVObject* const p3D = pRefToFlip->Get3D();
    bhkNPCollisionObject* const pObstacle =
        p3D != 0 ? bhkUtilFunctions::FindFirstCollisionObject(p3D) : 0;
    const hknpShape* const pShape = pObstacle->GetShape();
    if (pShape != 0)
    {
        pObstacle->GetTransform(hktransform);
        pShape->CalcAabb(hkTransformf::getIdentity(), localAabb);

        const __m128& kMask3 = DirectX::g_XMMask3.v;

        NiTransform wTransform;
        wTransform.m_fScale = real_3f800000;
        wTransform.m_Rotate.m_pEntry[0] = DirectX::XMVectorAndInt(hktransform.getRotation().getColumn<0>().m_quad, kMask3);
        wTransform.m_Rotate.m_pEntry[1] = DirectX::XMVectorAndInt(hktransform.getRotation().getColumn<1>().m_quad, kMask3);
        wTransform.m_Rotate.m_pEntry[2] = DirectX::XMVectorAndInt(hktransform.getRotation().getColumn<2>().m_quad, kMask3);

        const __m128 kHk2BSScale = vHk2BSScaleSC_CombatBehaviorChargingMovement;
        const __m128 kTrans = _mm_mul_ps(hktransform.getTranslation().m_quad, kHk2BSScale);
        const NiPoint3A kNewTrans(_mm_or_si128(
            _mm_castps_si128(DirectX::XMVectorAndInt(_mm_load_ps(&wTransform.m_Translate.x), DirectX::g_XMMaskW.v)),
            _mm_castps_si128(kTrans)));
        _mm_store_ps(&wTransform.m_Translate.x, kNewTrans.QValue());
        const NiPoint3A min = HavokToGameUnits(localAabb.m_min);
        const NiPoint3A max = HavokToGameUnits(localAabb.m_max);

        const NiPoint3A localExtents = (max - min) * xmm_3f0000003f0000003f0000003f000000;
        const NiPoint3A localCenterOffset = (min + max) * xmm_3f0000003f0000003f0000003f000000;

        const NiPoint3A kOffset = RotatePoint(wTransform.m_Rotate, localCenterOffset);
        NiPoint3A worldCenter;
        worldCenter.x = wTransform.m_Translate.x + kOffset.x;
        worldCenter.y = kOffset.y + wTransform.m_Translate.y;
        worldCenter.z = kOffset.z + wTransform.m_Translate.z;

        NiPoint3A axes[3];
        for (unsigned int i = 0; i < 3; i++)
            axes[i] = wTransform.m_Rotate.m_pEntry[i];

        axes[0] *= localExtents.x;
        axes[1] *= localExtents.y;
        axes[2] *= localExtents.z;

        NiPoint3 zAxis;
        NiPoint3 xAxis;
        NiPoint3 yAxis;
        if (fabsf(axes[0].z) > fabsf(axes[1].z))
        {
            if (fabsf(axes[0].z) > fabsf(axes[2].z))
            {
                zAxis = axes[0].QPoint3();
                xAxis = axes[1].QPoint3();
                yAxis = axes[2].QPoint3();
            }
            else
            {
                zAxis = axes[2].QPoint3();
                xAxis = axes[0].QPoint3();
                yAxis = axes[1].QPoint3();
            }
        }
        else if (fabsf(axes[1].z) > fabsf(axes[2].z))
        {
            zAxis = axes[1].QPoint3();
            xAxis = axes[2].QPoint3();
            yAxis = axes[0].QPoint3();
        }
        else
        {
            zAxis = axes[2].QPoint3();
            xAxis = axes[0].QPoint3();
            yAxis = axes[1].QPoint3();
        }

        if (zAxis.z < 0.0f)
        {
            zAxis.z = -zAxis.z;
            xAxis.x = -xAxis.x;
            xAxis.y = -xAxis.y;
        }

        NiPoint3A xDir(xAxis.x, xAxis.y, 0.0f);
        NiPoint3A yDir(yAxis.x, yAxis.y, 0.0f);
        const NiPoint3A zOffset(0.0f, 0.0f, zAxis.z);

        const float fActorWidth = Actor_GetWidth(pattacker);
        const float fGoalRangeSq = fCombatChargingFlipThrowRadiusPadding_uValue_str * fCombatChargingFlipThrowRadiusPadding_uValue_str;

        NiPoint3A xOffset;
        NiPoint3A yOffset;
        xOffset = xDir;
        yOffset = yDir;
        xOffset = xOffset.UnitVector();
        yOffset = yOffset.UnitVector();
        xOffset *= fActorWidth;
        xDir += xOffset;
        yOffset *= fActorWidth;
        yDir += yOffset;
        const NiPoint3A centerBottom = worldCenter - zOffset;
        NiPoint3A worldspaceEdgeCenters[4];
        worldspaceEdgeCenters[0] = centerBottom + xDir;
        worldspaceEdgeCenters[1] = centerBottom - xDir;
        worldspaceEdgeCenters[2] = centerBottom + yDir;
        worldspaceEdgeCenters[3] = centerBottom - yDir;

        const NiPoint3A targetLocation(rTargetLocation);
        NiPoint3A FromTargetToCenter = centerBottom - targetLocation;
        // The navmesh is searched this far above the point.
        const float fMaxZ = 64.0f;
        FromTargetToCenter.z = 0.0f;
        FromTargetToCenter.Unitize();

        bool bNotPlaced = true;
        for (unsigned int i = 0; i < 4 && bNotPlaced; i++)
        {
            const NiPoint3& rEdge = worldspaceEdgeCenters[i];
            NiPoint3A fromCenterToPoint(rEdge.x - centerBottom.x, rEdge.y - centerBottom.y, rEdge.z - centerBottom.z);
            fromCenterToPoint.Unitize();

            const NiPoint3A kScaled = fromCenterToPoint * pattacker->GetRadius();
            NiPoint3A candidatePoint;
            candidatePoint.x = rEdge.x + kScaled.x;
            candidatePoint.y = rEdge.y + kScaled.y;
            candidatePoint.z = rEdge.z + kScaled.z;

            bool bAngleOk = CheckAngle(fromCenterToPoint.QPoint3(), FromTargetToCenter.QPoint3());
            if (!bAngleOk)
                continue;

            BSPathingLocation location = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(candidatePoint, pRefToFlip);
            FindTriangleForLocationTraversableFilter filter(pattacker->GetTraversalFlags(),
                                                           0.0f, fMaxZ);
            if (location.ResolveToClosestNavmeshAndTriangle(filter))
            {
                if (NiPoint3A(location.Location.x - candidatePoint.x, location.Location.y - candidatePoint.y, location.Location.z - candidatePoint.z).SqrLength() < fGoalRangeSq)
                {
                    FlipPoint = location.Location;

                    const float fDist = fCombatChargingFlipThrowRadiusPadding_uValue_str;
                    const float fGoalRadius = Actor_GetWidth(pattacker) + fDist;
                    const CombatFlagsT<__int64> kFlags = CombatFlagsT<__int64>::MakeZeroed(5);
                    CombatPath* const pPath = CombatPathUtilities::CreatePath(
                                      pattacker,
                                      BGSWorldLocation(pRefToFlip->GetSpace(), location.Location),
                                      fGoalRadius,
                                      kFlags);
                    NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(&spPath, pPath);
                    spPath->QPathingRequest()->kGoal.SetPointToFace(rTargetLocation,
                                                                    DEG_1_CombatBehaviorChargingMovement * fCombatAngleTolerance_uValue_str);
                    spPath->Search();
                    spAimController = new CombatDisableAimController(
                        CombatBehaviorAccessors::GetActorContext(), CombatAimController::kPriorityFlip);

                    bNotPlaced = false;
                }
            }
        }

        if (bNotPlaced)
        {
            CombatBehaviorAccessors::GetCurrentContext()->AddProblematicFlipThrowTarget(hRefToFlip);

            CombatBehaviorThread* const pThread = CombatBehaviorController_pCurrentThread;
            pThread->SetFailed(true);
            pThread->Ascend();
        }
    }
    else
    {
        GetContext()->AddProblematicFlipThrowTarget(hRefToFlip);
        CombatBehaviorAccessors::Fail();
    }
}
