#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#ifndef NDEBUG
#define NDEBUG // a release build: the argument checks of DirectXMath are off
#endif
#include <DirectXMath.h>
#include "BSTEventSink.h"

// Q14: the game moves these point locals with aligned 16-byte moves; the kit NiPoint3A declares no alignment
struct __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
    AlignedPoint3A() {}
    AlignedPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    AlignedPoint3A(const NiPoint3A& pt) : NiPoint3A(static_cast<__m128>(pt)) {}
};

// A row of a matrix.
// src: PDB 1.10.155 (NiPoint4, its members, constructor, Set and operator=)
class __declspec(align(16)) NiPoint4
{
public:
    struct NiPoint4Struct { float x, y, z, w; };

    NiPoint4() {}
    void Set(float afX, float afY, float afZ, float afW) { v.x = afX; v.y = afY; v.z = afZ; v.w = afW; }
    const NiPoint4& operator=(const NiPoint4& arPt) { Set(arPt.v.x, arPt.v.y, arPt.v.z, arPt.v.w); return *this; }

    __m128 QXMVector() const { return DirectX::XMLoadFloat4A(reinterpret_cast<const DirectX::XMFLOAT4A*>(m_pt)); }
    void SetXMVector(const __m128& arVector) { DirectX::XMStoreFloat4A(reinterpret_cast<DirectX::XMFLOAT4A*>(m_pt), arVector); }

    union
    {
        NiPoint4Struct v;
        float m_pt[4];
    };
};

// src: PDB 1.10.155 (NiMatrix3, its members and constructors)
class NiMatrix3
{
public:
    NiMatrix3() {}
    __m128 QXMCol(unsigned int auiIndex) const { return m_pEntry[auiIndex].QXMVector(); }
    void SetXMCol(unsigned int auiIndex, const __m128& arCol) { m_pEntry[auiIndex].SetXMVector(arCol); }
    NiMatrix3(const __m128& col0, const __m128& col1, const __m128& col2)
    {
        SetXMCol(0, col0);
        SetXMCol(1, col1);
        SetXMCol(2, col2);
    }
    NiMatrix3(const NiMatrix3& mat)
    {
        *reinterpret_cast<__m128*>(m_pEntry[0].m_pt) = *reinterpret_cast<const __m128*>(mat.m_pEntry[0].m_pt);
        *reinterpret_cast<__m128*>(m_pEntry[1].m_pt) = *reinterpret_cast<const __m128*>(mat.m_pEntry[1].m_pt);
        *reinterpret_cast<__m128*>(m_pEntry[2].m_pt) = *reinterpret_cast<const __m128*>(mat.m_pEntry[2].m_pt);
    }
    AlignedPoint3A operator*(const NiPoint3A& pt) const
    {
        AlignedPoint3A kResult;
        kResult.x = m_pEntry[0].v.x * pt.x + m_pEntry[1].v.x * pt.y + m_pEntry[2].v.x * pt.z;
        kResult.y = m_pEntry[0].v.y * pt.x + m_pEntry[1].v.y * pt.y + m_pEntry[2].v.y * pt.z;
        kResult.z = m_pEntry[0].v.z * pt.x + m_pEntry[1].v.z * pt.y + m_pEntry[2].v.z * pt.z;
        return kResult;
    }

    // The product, one column of mat at a time: its components scale the three columns of this matrix.
    // Q14: the same product as the game's separate copy of this operator, but this spelling is not byte exact on its own
    NiMatrix3 operator*(const NiMatrix3& mat) const
    {
        __m128 r = mat.QXMCol(0);
        __m128 x = DirectX::XMVectorSplatX(r);
        __m128 y = DirectX::XMVectorSplatY(r);
        __m128 z = DirectX::XMVectorSplatZ(r);
        r = mat.QXMCol(1);
        const __m128 col0 = DirectX::XMVectorAdd(DirectX::XMVectorAdd(DirectX::XMVectorMultiply(x, QXMCol(0)), DirectX::XMVectorMultiply(y, QXMCol(1))), DirectX::XMVectorMultiply(z, QXMCol(2)));
        x = DirectX::XMVectorSplatX(r);
        y = DirectX::XMVectorSplatY(r);
        z = DirectX::XMVectorSplatZ(r);
        r = mat.QXMCol(2);
        const __m128 col1 = DirectX::XMVectorAdd(DirectX::XMVectorAdd(DirectX::XMVectorMultiply(x, QXMCol(0)), DirectX::XMVectorMultiply(y, QXMCol(1))), DirectX::XMVectorMultiply(z, QXMCol(2)));
        x = DirectX::XMVectorSplatX(r);
        y = DirectX::XMVectorSplatY(r);
        z = DirectX::XMVectorSplatZ(r);
        const __m128 col2 = DirectX::XMVectorAdd(DirectX::XMVectorAdd(DirectX::XMVectorMultiply(x, QXMCol(0)), DirectX::XMVectorMultiply(y, QXMCol(1))), DirectX::XMVectorMultiply(z, QXMCol(2)));
        return NiMatrix3(col0, col1, col2);
    }

    NiMatrix3& Transpose(NiMatrix3& kTranspose) const;
    // Q14: the same transpose as the game's separate copy, not byte exact on its own
    NiMatrix3 Transpose() const { NiMatrix3 kTranspose; return Transpose(kTranspose); }

    NiPoint4 m_pEntry[3];
};
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include "BSUntypedPointerHandle_21_5.h"

// the engine's handle: a user copy constructor makes a by-value handle travel through memory
template <class THandleObject, class THandleType = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public THandleType
{
public:
    BSPointerHandle(const BSPointerHandle& aRhs) { this->iBits = aRhs.iBits; }
};
#include "OBJ_REFR.h"
#include "Setting.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include "TESFileContainer.h"

class ActorValueInfo;
class BGSExplosion;
class BGSDebris;
class BGSSaveLoadGame;
class BSCullingProcess;
class BSFadeNode;
class TESObjectREFR;
class TESForm;
struct LOADED_REF_DATA;
class BGSInventoryList;
class TESModel;
class TESObjectCELL;
class NiAVObject;
class NiNode;
class NiObjectNET;
class NiRTTI;
class NiSwitchNode;
class Projectile;
class ShadowSceneNode;
class CombatThreatMap;
class QueuedReference;
class TES;
class bhkWorld;
class hknpBSWorld;
class NiControllerManager;
class NiControllerSequence;
class HandleManager;
struct DestructibleObjectData;
struct DestructibleObjectStage;
struct SpawnExplosionData;

enum EXTRA_FLAGS_ENUM {};
enum MEM_CONTEXT {};

// Thread-local variables touched inline below; no recorded names for these two, so they keep placeholder names.
extern __declspec(thread) unsigned int BGSSaveLoadGame_iThreadSpecificFlags;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

extern float fDangerousObjectExplosionDamage_uValue_str;
extern float fDangerousObjectExplosionRadius_uValue_str;
extern float fCombatThreatTimedExplosionLength_uValue_str;
extern float fCombatThreatDangerousObjectHealth_uValue_str;
extern float fCombatThreatExplosiveObjectThreatTime_uValue_str;
extern ShadowSceneNode* BSShaderManager_St;
extern BGSSaveLoadGame* pSaveLoadGame;
extern TES* tes_2;
extern CombatThreatMap* BSTSingletonSDMBase_pinstanceS_CombatThreatMap;

float FloatCeil(float afValue); // FloatCeil (src: PC_PDB_2019 0x14013e930)
namespace BSRandom { float Float(float afMin, float afMax); }

class BGSObjectInstance
{
public:
    TESForm* pObject;
    BGSObjectInstance& operator=(const BGSObjectInstance& arOther);
};

class HandleManager
{
};

template<class Handle> class BSPointerHandleManager;
template<>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template<class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // The look-up through a const handle.
    // @f4-second-body 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
};

// stand-in for the engine's handle smart pointer: a NiPointer filled by the handle look-up.
template <class Manager> class BSPointerHandleSmartPointer;
template <> class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer() : NiPointer<TESObjectREFR>() {}
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahHandle) : NiPointer<TESObjectREFR>()
    {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, *this);
    }
};
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > RefrSmartPointer;
template<class T, template<class> class TTraits> class BSTSmartPointer
{
public:
    T* pPtr;
    T* operator->() const { return pPtr; }
};
template<class T> struct BSTSmartPointerIntrusiveRefCount;

template<class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    unsigned char pObject[0xd8];
    ActorValueInfo* pHEALTH;
};

// the transpose into a given matrix: DirectXMath's shuffles with the identity fourth row
// @f4-second-body 0x14013f2c0
NiMatrix3& NiMatrix3::Transpose(NiMatrix3& kTranspose) const
{
    __m128 kRow0 = QXMCol(0);
    __m128 kRow1 = QXMCol(1);
    __m128 kRow2 = QXMCol(2);
    __m128 kLow01 = _mm_shuffle_ps(kRow0, kRow1, _MM_SHUFFLE(1, 0, 1, 0));
    __m128 kHigh01 = _mm_shuffle_ps(kRow0, kRow1, _MM_SHUFFLE(3, 2, 3, 2));
    __m128 kLow23 = _mm_shuffle_ps(kRow2, DirectX::g_XMIdentityR3, _MM_SHUFFLE(1, 0, 1, 0));
    __m128 kHigh23 = _mm_shuffle_ps(kRow2, DirectX::g_XMIdentityR3, _MM_SHUFFLE(3, 2, 3, 2));
    kTranspose.SetXMCol(0, _mm_shuffle_ps(kLow01, kLow23, _MM_SHUFFLE(2, 0, 2, 0)));
    kTranspose.SetXMCol(1, _mm_shuffle_ps(kLow01, kLow23, _MM_SHUFFLE(3, 1, 3, 1)));
    kTranspose.SetXMCol(2, _mm_shuffle_ps(kHigh01, kHigh23, _MM_SHUFFLE(2, 0, 2, 0)));
    return kTranspose;
}

// stand-in for the engine's transform: the debug info's members; its constructor sets only the scale
struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
    NiTransform() : m_fScale(1.0f) {}
    // Q14: the game copies this one as four aligned rows, the last holds the translation with the scale
    void SetFrom(const NiTransform& arOther)
    {
        *reinterpret_cast<__m128*>(m_Rotate.m_pEntry[0].m_pt) = *reinterpret_cast<const __m128*>(arOther.m_Rotate.m_pEntry[0].m_pt);
        *reinterpret_cast<__m128*>(m_Rotate.m_pEntry[1].m_pt) = *reinterpret_cast<const __m128*>(arOther.m_Rotate.m_pEntry[1].m_pt);
        *reinterpret_cast<__m128*>(m_Rotate.m_pEntry[2].m_pt) = *reinterpret_cast<const __m128*>(arOther.m_Rotate.m_pEntry[2].m_pt);
        _mm_store_ps(&m_Translate.x, _mm_load_ps(&arOther.m_Translate.x));
    }
};

class NiObjectNET : public NiRefObject
{
public:
    virtual ~NiObjectNET();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
};

class NiAVObject : public NiObjectNET
{
public:
    unsigned char unknown010[0x60];
    NiTransform unknown070;
    NiTransform& GetWorldTransform() { return unknown070; }
    const NiTransform& GetWorldTransform() const { return unknown070; }
};

class NiNode : public NiAVObject
{
public:
    unsigned char InitItemImpl[0x58];
    unsigned __int64 m_uFlags_Flags;
    unsigned __int64& QFlags() { return m_uFlags_Flags; }
    bool GetFlag(unsigned int auiBit) const { return ((m_uFlags_Flags >> auiBit) & 1) != 0; }
};

class BSFadeNode : public NiNode
{
public:
    void ResetFade() { fPreviousMaxA = 1.0f; fCurrentDecalFade = 1.0f; fCurrentFade = 1.0f; QFlags() |= 0x2000000000ui64; }
    unsigned char GetObstacle[0x90];
    float fCurrentFade;
    float fCurrentDecalFade;
    unsigned char GetTextForParsedSubTag[0xc];
    float fPreviousMaxA;
};

class NiControllerSequence
{
public:
    bool Activate(char cPriority, bool bPersistent, float fStartTime, float fEndTime, NiControllerSequence* pNextSequence, bool bResume);
};

class NiControllerManager
{
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);
    NiControllerSequence* GetSequenceByName(const BSFixedString& arName);
    unsigned char pObject[0x10];
    unsigned short m_uFlags_Flags;
};

class ExtraDataList
{
public:
    float GetObjectHealth();
    void SetObjectHealth(float afHealth);
    bool GetExtraFlag(EXTRA_FLAGS_ENUM aeFlag) const;
    void SetExtraFlag(EXTRA_FLAGS_ENUM aeFlag, bool abValue);
    void SetModelSwap(TESModel* apModel, TESForm* apForm);
    void RemoveSavedHavokData();
};


template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray() { if (this->data) { this->Deallocate(); this->size = 0; } }
    T* QItems() { return static_cast<T*>(this->data); }
    bool QEmpty() const { return this->size == 0; }
    T& operator[](unsigned int uiIndex) { return QItems()[uiIndex]; }
};

template<class T> class DFALL {};
template<class K, class V> class NiTMapItem { public: K key; V value; };
template<class Alloc, class K, class V> class NiTMapBase
{
public:
    void SetAt(K aKey, V aValue);
    bool RemoveAt(K aKey);
};
template<class K, class V> class NiTMap : public NiTMapBase<DFALL<NiTMapItem<K, V>>, K, V> {};
namespace Destructible
{
    NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>& QDestructibleObjects();
}
namespace TESObjectREFR_Events
{
    void SendDestructionStageChanged(const NiPointer<TESObjectREFR>& aspRef, unsigned int uiOldStage, unsigned int uiNewStage);
}

struct DestructibleObjectStage
{
    unsigned char ucStageIndex;
    unsigned char ucHealthPercent;
    unsigned char ucFlags;
    unsigned char unknown003;
    unsigned int iSelfDamagePerSecond;
    BGSExplosion* pExplosion;
    BGSDebris* pDebris;
    unsigned int uiDebrisCount;
    unsigned int unknown01c;
    TESModel* pModel;
    BSFixedString kAnimationEvent;
};

class QueuedFile;
struct DestructibleObjectData
{
    unsigned int uiMaxHealth;
    unsigned char ucStageCount;
    unsigned char unknown005[3];
    DestructibleObjectStage** pStages;
    unsigned char unknown010[8];
    unsigned int iReplacementModelRefCount;
    unsigned int unknown01c;
    QueuedFile* spPreloadedReplacementModels_m_pObject;
};

class MagicItem;
class EffectItem;
class MagicCaster;

// The explosion request: members as the debug info names them, 0x90 bytes.
struct SpawnExplosionData
{
    // the constructor leaves the base, the cell, the origin and the rotation to the caller
    SpawnExplosionData() : pOwnerRef(0), pExplodedRef(0), pSpawnRef(0), pSpell(0), pEffect(0), pCaster(0), fScale(1.0f) {}
    BGSExplosion* pExplosionBase;
    TESObjectCELL* pCell;
    TESObjectREFR* pOwnerRef;
    TESObjectREFR* pExplodedRef;
    TESObjectREFR* pSpawnRef;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicCaster* pCaster;
    NiPoint3 Origin;
    NiMatrix3 Rotation;
    float fScale;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void unknownVirtual008(); // +0x8
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual bool AddChange(int aiChangeFlags); // +0x68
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
    virtual void SetDelete(bool abDeleted); // +0x140
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void unknown190();
    virtual void unknown198();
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
    void SetDestroyed(bool abDestroyed);
    bool IsDisabled() const { return (iFormFlags & 0x800) != 0; }
    bool IsDeleted() const { return (iFormFlags & 0x20) != 0; }
    bool GetInGameFormFlag(unsigned int auiBit) const { return ((sInGameFormFlags >> auiBit) & 1) != 0; }
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class TESBoundObject : public TESForm {};


struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
template<class T> class BSTEventSource { public: virtual ~BSTEventSource(); unsigned char unknown008[0x50]; };
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& arEventName);
    bool HasAnimationGraphManager() const;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void Update3DPosition(bool abUpdate); // +0x280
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
    virtual void Set3D(NiAVObject* apObject, bool abUpdate); // +0x440
    virtual void unknown448();
    virtual void unknown450();
    virtual NiAVObject* Get3D() const; // +0x460, declared before its overload for slot order
    virtual NiAVObject* Get3D(bool abSomething) const; // +0x458
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual NiPoint3 GetBoundMin() const; // +0x498
    virtual NiPoint3 GetBoundMax() const; // +0x4a0
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual Projectile* IsProjectile(); // +0x5b0
    virtual void SetDelete(bool abDeleted); // overrides TESForm slot 40
    void UpdateAddonNodeSounds(bool abValue);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetHandle();
    bool QUnderwater();
    void DetachFromParentRef3D();
    void DetachAllChildRef3D();
    void SetUnderwater(bool abValue);
    void AttachToParentRef3D();
    void AttachAllChildRef3D();
    NiMatrix3& GetOrientation(NiMatrix3& arRotation) const;
    void SetOrientation(const NiMatrix3& arRotation);
    void SetLocationOnReference(const NiPoint3& arLocation);
    float GetScale() const;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

class Projectile : public TESObjectREFR
{
public:
    void Kill();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetShooter() const { return hShooter; }
    unsigned char GetObstacle[0x98];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hShooter;
    unsigned char unknown1ac[0x8c];
    BGSObjectInstance unknown238;
};

class Explosion : public TESObjectREFR
{
public:
    static Explosion* SpawnExplosion(SpawnExplosionData& arData);
    unsigned char GetObstacle[0x4a0];
    BGSObjectInstance WeaponSource;
};

class BGSDebris
{
public:
    void SpawnDebris(TESObjectCELL* apCell, const NiPoint3& arLocation, unsigned int uiCount, float afScale, TESObjectREFR* apShooter) const;
};

class TESObjectCELL
{
public:
    bhkWorld* GetbhkWorld() const;
};

class hknpBSWorld
{
public:
    void markForWrite() const; // hknpBSWorld::markForWrite (src: PC_PDB_2019 0x141d6d890)
    void hknpBSWorld_markForRead() const; // hknpBSWorld::markForRead (src: PC_PDB_2019 0x141d6d8d0)
    void unmarkForWrite() const;
    void unmarkForRead() const;
};

struct hknpMotionPropertiesId { enum Preset {}; };
class bhkWorld
{
public:
    static bool Activate(NiAVObject* apObject, bool abValue1, bool abValue2, bool abValue3);
    static bool SetMotion(NiAVObject* apObject, hknpMotionPropertiesId::Preset aePreset, bool abValue1, bool abValue2, bool abValue3);
    unsigned char pObject[0x60];
    hkRefPtr<hknpBSWorld> spWorldNP;
};

// marks the havok world of a cell for read or write while the object is alive
class bhkAutoWorldMark
{
public:
    enum MarkType
    {
        Read = 0,
        Write = 1,
        Empty = 2
    };

    bhkAutoWorldMark(const bhkWorld* apWorld, MarkType aeMark) : eMark(aeMark) { Mark(apWorld); }
    ~bhkAutoWorldMark() { ChangeMark(Empty); }

    void Mark(const bhkWorld* apWorld)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            pWorld = apWorld ? static_cast<const hknpBSWorld*>(apWorld->spWorldNP) : 0;
            if (pWorld)
            {
                if (eMark == Read)
                    pWorld->hknpBSWorld_markForRead();
                else
                    pWorld->markForWrite();
            }
        }
        else
        {
            pWorld = 0;
            eMark = Empty;
        }
    }

    void Unmark()
    {
        if (pWorld)
        {
            if (eMark == Read)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    void ChangeMark(MarkType aeNewMark)
    {
        if (pWorld)
        {
            Unmark();
            switch (aeNewMark)
            {
            case Read:
                pWorld->hknpBSWorld_markForRead();
                eMark = Read;
                break;
            case Write:
                pWorld->markForWrite();
                eMark = Write;
                break;
            case Empty:
            default:
                pWorld = 0;
                eMark = Empty;
                break;
            }
        }
    }

    const hknpBSWorld* pWorld;
    MarkType eMark;
};

class Script
{
public:
    static void AddPendingDisabledReference(TESObjectREFR* apRef, bool abDisabled);
};

class TES
{
public:
    void AttachModel(TESObjectREFR* apRef, TESObjectCELL* apCell, QueuedReference* apQueuedRef, bool abValue, NiAVObject* apObject);
};

class ShadowSceneNode
{
public:
    void ProcessQueuedLights(BSCullingProcess* apProcess);
};

class BGSSaveLoadGame
{
public:
    bool SetThreadAllowChanges(bool abAllow);
};

class CombatThreatMap
{
public:
    void AddThreat(TESObjectREFR* apRef, BGSExplosion* apExplosion, float afThreat);
    void RemoveThreat(TESForm* apForm);
};

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext) : ePreviousContext(static_cast<MEM_CONTEXT>(etMemContextS)) { etMemContextS = static_cast<unsigned int>(aeContext); }
    ~AutoMemContext() { etMemContextS = static_cast<unsigned int>(ePreviousContext); }
private:
    MEM_CONTEXT ePreviousContext;
};

class BGSDestructibleObjectForm
{
public:
    virtual ~BGSDestructibleObjectForm();
    DestructibleObjectData* pData;
    unsigned int GetMaxHealth(TESObjectREFR* apRef);
    void DamageObject(TESObjectREFR* apRef, float afDamage, bool abSelfDamage);
    void FindModelSwapNodes(NiAVObject* apObject, BSTArray<NiNode*, BSTArrayHeapAllocator>& arNodes);
    void UnloadReplacementModels();
    DestructibleObjectStage* GetStage(unsigned int auiStage) const { return (pData && auiStage < pData->ucStageCount) ? pData->pStages[auiStage] : 0; }
    unsigned int SpawnDebrisAtDebrisNodes(NiAVObject* apObject, BGSDebris* apDebris, unsigned int uiStageIndex, TESObjectREFR* apRef, unsigned int uiCount);
    unsigned int SpawnExplosionsAtBlastNodes(NiAVObject* apObject, BGSExplosion* apExplosion, unsigned int uiStageIndex, TESObjectREFR* apRef);
    static void UpdateDamageStageNodes(NiAVObject* apObject, unsigned int uiStageIndex);
    float CalculateDangerousExplosionTerminalTime(unsigned char ucStagePercent, float afMin, float afMax, BGSExplosion** appExplosion, bool* abOut);
    float CalculateDangerousExplosionDamage(unsigned char ucStagePercent, float afMin, float afMax, BGSExplosion** appExplosion);
};


void BGSDestructibleObjectForm::DamageObject(TESObjectREFR* apRef, float afDamage, bool abSelfDamage) // src: PC_PDB_2019 0x14013a5e0
{
    AutoMemContext autoMemContext(static_cast<MEM_CONTEXT>(86));
    if (!pData || !apRef) return;
    if (afDamage <= 0.0f) return;
    if (apRef->IsDisabled() || apRef->IsDeleted()) return;
    if (!apRef->Get3D()) return;

    unsigned int uiMaxHealth = GetMaxHealth(apRef);
    float fHealth = apRef->spExtraList->GetObjectHealth();
    if (fHealth == -1.0f) fHealth = static_cast<float>(uiMaxHealth);
    if (fHealth == 0.0f) return;
    float fPercentFactor = 1.0f / static_cast<float>(uiMaxHealth);
    unsigned char uiOldStagePercent = static_cast<unsigned char>(FloatCeil(fHealth * 100.0f * fPercentFactor));
    TESObjectREFR* pActorRef = (apRef->cFormType == 0x41) ? apRef : 0;
    float fRemainingHealth = fHealth - afDamage;
    if (pActorRef) { ActorValueInfo* pHealthAV = ActorValue::QInstance().pHEALTH; fRemainingHealth = pActorRef->GetActorValue(*pHealthAV); }
    if (!(fRemainingHealth > 0.0f)) fRemainingHealth = 0.0f;
    unsigned char uiNewStagePercent = static_cast<unsigned char>(FloatCeil(fRemainingHealth * 100.0f * fPercentFactor));
    if (uiNewStagePercent == 0 && fRemainingHealth > 0.0f) uiNewStagePercent = 1;

    NiPointer<NiAVObject> spNode(apRef->Get3D());
    TESModel* pModelSwap = 0;
    unsigned int uiModelSwapStage = 0xFFFFFFFF;
    unsigned int uiNewStageData = 0;
    unsigned int uiOldStage = 0;
    unsigned int uiNewStage = 0;
    unsigned int uiOldStageIndex = 0;
    unsigned int uiNewStageIndex = 0;
    unsigned int uiOldStageData = 0;

    for (unsigned int uiStage = 0; uiStage < pData->ucStageCount; ++uiStage)
    {
        DestructibleObjectStage* pStage = GetStage(uiStage);
        if (uiOldStagePercent > pStage->ucHealthPercent && pStage->ucHealthPercent >= uiNewStagePercent)
        {
            if (pStage->ucStageIndex) uiNewStageIndex = pStage->ucStageIndex;
            if (pStage->pModel) { pModelSwap = pStage->pModel; uiModelSwapStage = uiStage; }
            uiNewStageData = pStage->iSelfDamagePerSecond;
            uiNewStage = uiStage + 1;
            DestructibleObjectStage* pNextStage = GetStage(uiStage + 1);
            if ((pStage->ucFlags & 1) != 0 || (!abSelfDamage && pNextStage && (pNextStage->ucFlags & 8) != 0))
            {
                fRemainingHealth = static_cast<float>(pStage->ucHealthPercent * uiMaxHealth) * 0.01f;
                uiNewStagePercent = pStage->ucHealthPercent;
                break;
            }
        }
        else if (uiOldStagePercent <= pStage->ucHealthPercent && uiNewStagePercent < pStage->ucHealthPercent)
        {
            uiOldStage = uiStage + 1;
            if (pStage->ucStageIndex) uiOldStageIndex = pStage->ucStageIndex;
            uiOldStageData = pStage->iSelfDamagePerSecond;
        }
    }
    {
        DestructibleObjectStage* pOldStage = GetStage(uiOldStage);
        if (!abSelfDamage && pOldStage && (pOldStage->ucFlags & 8) != 0)
        {
            uiNewStage = uiOldStage;
            fRemainingHealth = fHealth;
            uiNewStagePercent = uiOldStagePercent;
        }
    }

    if (!(fRemainingHealth > 0.0f)) apRef->SetDestroyed(true);
    apRef->spExtraList->SetObjectHealth(fRemainingHealth);
    apRef->AddChange(0x80000000);
    if (uiNewStage > uiOldStage)
    {
        if (!apRef->IsDisabled() && !pModelSwap && uiNewStageIndex > uiOldStageIndex)
        {
            UpdateDamageStageNodes(apRef->TESObjectREFR::Get3D(), uiNewStageIndex);
            apRef->UpdateAddonNodeSounds(false);
        }
        if (uiNewStageData != 0 && fRemainingHealth > 0.0f)
        {
            Destructible::QDestructibleObjects().SetAt(apRef->GetHandle(), uiNewStageData);
            uiOldStageData = uiNewStageData;
        }
        else
        {
            Destructible::QDestructibleObjects().RemoveAt(apRef->GetHandle());
        }
    }
    BSShaderManager_St->ProcessQueuedLights(0);

    for (unsigned int uiStage = uiOldStage; uiStage < uiNewStage; ++uiStage)
    {
        DestructibleObjectStage* pStage = GetStage(uiStage);
        if (pStage->ucStageIndex) uiOldStageIndex = pStage->ucStageIndex;
        if (pModelSwap && uiStage == uiModelSwapStage)
        {
            bool bOldExtraFlag = apRef->spExtraList->GetExtraFlag(static_cast<EXTRA_FLAGS_ENUM>(4));
            apRef->spExtraList->SetExtraFlag(static_cast<EXTRA_FLAGS_ENUM>(4), true);
            BSTArray<NiNode*, BSTArrayHeapAllocator> oldModelSwapNodes;
            NiTransform oldModelSwapNodeTransform;
            FindModelSwapNodes(apRef->Get3D(), oldModelSwapNodes);
            if (!oldModelSwapNodes.QEmpty()) oldModelSwapNodeTransform = oldModelSwapNodes[0]->GetWorldTransform();
            bool bHasReplacement = false;
            if (pData->spPreloadedReplacementModels_m_pObject)
            {
                _InterlockedIncrement(reinterpret_cast<long*>(&pData->iReplacementModelRefCount));
                bHasReplacement = true;
            }
            bool bUnderwater = apRef->QUnderwater();
            bool bAllowChanges = (BGSSaveLoadGame_iThreadSpecificFlags & 1) == 0;
            BGSSaveLoadGame_iThreadSpecificFlags |= 1;
            if (apRef->GetInGameFormFlag(2))
            {
                apRef->DetachFromParentRef3D();
                apRef->DetachAllChildRef3D();
            }
            apRef->Set3D(0, false);
            BSShaderManager_St->ProcessQueuedLights(0);
            if (bUnderwater) apRef->SetUnderwater(true);
            pSaveLoadGame->SetThreadAllowChanges(bAllowChanges);
            apRef->spExtraList->SetModelSwap(pModelSwap, apRef->data.pObjectReference);
            apRef->AddChange(0x80000000);
            apRef->spExtraList->RemoveSavedHavokData();
            tes_2->AttachModel(apRef, apRef->pParentCell, 0, false, 0);
            if (apRef->Get3D())
            {
                NiAVObject* pNode = apRef->Get3D();
                if (pNode)
                {
                    NiNode* pNiNode = pNode->IsNode();
                    if (pNiNode)
                    {
                        if (pNiNode->GetFlag(14))
                        {
                            BSFadeNode* pFadeNode = pNiNode->IsFadeNode();
                            if (pFadeNode)
                            {
                                pFadeNode->ResetFade();
                            }
                        }
                    }
                }
                if (!oldModelSwapNodes.QEmpty())
                {
                    BSTArray<NiNode*, BSTArrayHeapAllocator> newModelSwapNodes;
                    FindModelSwapNodes(pNode, newModelSwapNodes);
                    if (!newModelSwapNodes.QEmpty())
                    {
                        NiPoint3 translate;
                        NiTransform newModelSwapNodeTransform;
                        newModelSwapNodeTransform.SetFrom(newModelSwapNodes[0]->GetWorldTransform());
                        NiMatrix3 newNodeInverse(newModelSwapNodeTransform.m_Rotate.Transpose());
                        NiMatrix3 oldNodeRotation(oldModelSwapNodeTransform.m_Rotate);
                        NiMatrix3 refRotation;
                        apRef->GetOrientation(refRotation);
                        NiMatrix3 newRefRotation = oldNodeRotation * newNodeInverse * refRotation;
                        apRef->SetOrientation(newRefRotation);
                        apRef->Update3DPosition(true);
                        newModelSwapNodeTransform.m_Translate = newModelSwapNodes[0]->GetWorldTransform().m_Translate;
                        translate = oldModelSwapNodeTransform.m_Translate - newModelSwapNodeTransform.m_Translate + apRef->data.Location;
                        apRef->SetLocationOnReference(translate);
                        apRef->Update3DPosition(true);
                    }
                    else
                    {
                        apRef->SetOrientation(oldModelSwapNodeTransform.m_Rotate);
                        apRef->SetLocationOnReference(oldModelSwapNodeTransform.m_Translate);
                        apRef->Update3DPosition(true);
                    }
                }
                bhkAutoWorldMark worldMark(apRef->pParentCell ? apRef->pParentCell->GetbhkWorld() : 0, bhkAutoWorldMark::Write);
                bhkWorld::Activate(pNode, true, true, false);
            }
            if (apRef->GetInGameFormFlag(2))
            {
                apRef->AttachToParentRef3D();
                apRef->AttachAllChildRef3D();
            }
            if (bHasReplacement) UnloadReplacementModels();
            apRef->spExtraList->SetExtraFlag(static_cast<EXTRA_FLAGS_ENUM>(4), bOldExtraFlag);
        }

        if ((pStage->ucFlags & 2) != 0)
        {
            Projectile* pProjectile = apRef->IsProjectile();
            if (pProjectile) pProjectile->Kill();
            else
            {
                Script::AddPendingDisabledReference(apRef, false);
                apRef->TESObjectREFR::SetDelete(true);
            }
        }
        if ((pStage->ucFlags & 4) != 0) apRef->SetDestroyed(true);

        if (pStage->pDebris && pStage->uiDebrisCount != 0)
        {
            unsigned int uiSpawned = SpawnDebrisAtDebrisNodes(spNode, pStage->pDebris, uiOldStageIndex, apRef, pStage->uiDebrisCount);
            if (uiSpawned == 0)
            {
                NiPoint3 loc(apRef->data.Location.x, apRef->data.Location.y, apRef->data.Location.z);
                // the cell is read before GetScale is called (it is held in a saved register across that call); a named local gives that order
                TESObjectCELL* pCell = apRef->pParentCell;
                pStage->pDebris->SpawnDebris(pCell, loc, pStage->uiDebrisCount, apRef->GetScale(), 0);
            }
        }

        if (pStage->pExplosion)
        {
            unsigned int uiSpawned = SpawnExplosionsAtBlastNodes(spNode, pStage->pExplosion, uiOldStageIndex, apRef);
            if (uiSpawned == 0)
            {
                AlignedPoint3A loc;
                NiMatrix3 rot;
                apRef->GetOrientation(rot);
                NiPoint3 kBoundMin = apRef->GetBoundMin();
                NiPoint3 kBoundMax = apRef->GetBoundMax();
                loc = rot * AlignedPoint3A(NiPoint3(BSRandom::Float(kBoundMin.x, kBoundMax.x), BSRandom::Float(kBoundMin.y, kBoundMax.y), BSRandom::Float(kBoundMin.z, kBoundMax.z)));
                loc += apRef->data.Location;
                Projectile* pProjectile = apRef->IsProjectile();
                if (pProjectile)
                {
                    RefrSmartPointer spshooter(pProjectile->GetShooter());
                    SpawnExplosionData data;
                    data.pExplosionBase = pStage->pExplosion;
                    data.pOwnerRef = spshooter;
                    data.pSpawnRef = pProjectile;
                    data.pCell = apRef->pParentCell;
                    data.Origin.x = loc.x;
                    data.Origin.y = loc.y;
                    data.Origin.z = loc.z;
                    data.Rotation = rot;
                    Explosion* pSpawnedExplosion = Explosion::SpawnExplosion(data);
                    if (pSpawnedExplosion && pProjectile->unknown238.pObject) pSpawnedExplosion->WeaponSource = pProjectile->unknown238;
                }
                else
                {
                    SpawnExplosionData data;
                    data.pExplosionBase = pStage->pExplosion;
                    data.pCell = apRef->pParentCell;
                    data.Origin.x = loc.x;
                    data.Origin.y = loc.y;
                    data.Origin.z = loc.z;
                    data.Rotation = rot;
                    data.pOwnerRef = apRef;
                    data.pExplodedRef = apRef;
                    Explosion::SpawnExplosion(data);
                }
            }
        }

        NiAVObject* pNode = apRef->Get3D();
        if (pNode)
        {
            if (pStage->kAnimationEvent.QLength() != 0)
            {
                if (uiModelSwapStage == 0xFFFFFFFF || uiStage >= uiModelSwapStage)
                {
                    if (!apRef->NotifyAnimationGraphImpl(pStage->kAnimationEvent) && !apRef->HasAnimationGraphManager())
                    {
                        NiControllerManager* pManager = NiControllerManager::GetNiControllerManager(pNode);
                        if (pManager)
                        {
                            NiControllerSequence* pSequence = pManager->GetSequenceByName(pStage->kAnimationEvent);
                            if (pSequence)
                            {
                                pManager->m_uFlags_Flags |= 8;
                                pSequence->Activate(0, true, 1.0f, 0.0f, 0, false);
                            }
                        }
                    }
                }
            }
            if (uiStage == uiNewStage - 1 && (pStage->ucFlags & 0x10) != 0)
            {
                bhkWorld::SetMotion(pNode, static_cast<hknpMotionPropertiesId::Preset>(1), true, true, true);
            }
        }
    }

    if (fRemainingHealth == 0.0f) UnloadReplacementModels();
    BGSExplosion* pexplosion = 0;
    float fDangerous = -1.0f;
    if (uiOldStageData != 0)
    {
        fDangerous = CalculateDangerousExplosionTerminalTime(uiNewStagePercent, fDangerousObjectExplosionRadius_uValue_str, fDangerousObjectExplosionDamage_uValue_str, &pexplosion, 0);
        if (fDangerous > fCombatThreatTimedExplosionLength_uValue_str) fDangerous = -1.0f;
    }
    if (fDangerous == -1.0f)
    {
        float fExplosionDamage = CalculateDangerousExplosionDamage(uiNewStagePercent, fDangerousObjectExplosionRadius_uValue_str, fDangerousObjectExplosionDamage_uValue_str, &pexplosion);
        if (fExplosionDamage < fCombatThreatDangerousObjectHealth_uValue_str) fDangerous = fCombatThreatExplosiveObjectThreatTime_uValue_str;
    }
    if (fDangerous != -1.0f) BSTSingletonSDMBase_pinstanceS_CombatThreatMap->AddThreat(apRef, pexplosion, fDangerous);
    else BSTSingletonSDMBase_pinstanceS_CombatThreatMap->RemoveThreat(apRef);

    if (uiNewStage > uiOldStage)
    {
        TESObjectREFR_Events::SendDestructionStageChanged(RefrSmartPointer(apRef->GetHandle()), uiOldStage, uiNewStage);
    }
}
