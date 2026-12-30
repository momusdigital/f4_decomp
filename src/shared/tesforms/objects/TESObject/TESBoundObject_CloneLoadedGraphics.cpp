#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS

#include "f4_common.h"
#include "NiBound.h"
#include <math.h>
#include <intrin.h>

#include "ActorValueOwner.h"
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "BSNonReentrantSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "MemoryManager.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "OBJ_REFR.h"
#include "Setting.h"
#include "TESForm.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"

namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
class BGSInventoryList;
class TESObjectCELL;
class BGSMaterialObject;
class BGSMaterialSwap;
class BGSBlockBashData;
class BGSKeywordForm;
class EnchantmentItem;
class NiNode;
class NiAVObject;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiRTTI;
class NiObjectGroup;
class NiControllerManager;
class NiControllerSequence;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiAlphaProperty;
class NiProperty;
class NiUpdateData;
class NiCullingProcess;
class PerformOpFunc;
class TESWaterForm;

enum ENUM_LOD_MULT
{
    LOD_MULT_NONE = 0,
    LOD_MULT_OBJECTS = 1,
    LOD_MULT_ITEMS = 2,
    LOD_MULT_ACTORS = 3,
    LOD_MULT_TREES = 4,
    LOD_MULT_LANDSCAPE = 5,
    LOD_MULT_DISTANTLOD = 6,
    LOD_MULT_ACTOR_BODY_PART = 7,
    LOD_MULT_RENDEREDMENU = 8,
    LOD_MULT_INVISIBLE = 9,
    LOD_MULT_SKY_CELL = 10,
    LOD_MULT_TOTAL = 11
};

namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        LIMB_NONE = -1,
        LIMB_ROOT = 18
    };
}

static const unsigned char FORM_ACTI = 0x1b;
static const unsigned char FORM_CONT = 0x1f;
static const unsigned char FORM_DOOR = 0x20;
static const unsigned char FORM_LIGH = 0x22;
static const unsigned char FORM_STAT = 0x24;
static const unsigned char FORM_MSTT = 0x26;
static const unsigned char FORM_TREE = 0x28;
static const unsigned char FORM_FURN = 0x2a;
static const unsigned char FORM_WEAP = 0x2b;
static const unsigned char FORM_AMMO = 0x2c;
static const unsigned char FORM_NPC_ = 0x2d;
static const unsigned char FORM_PROJ = 0x33;
static const unsigned char FORM_HAZD = 0x34;
static const unsigned char FORM_ARTO = 0x81;

static const unsigned char EXTRA_MATERIAL_SWAP_ID = 0xb9;

extern SettingT<INISettingCollection> bLoadMarkers;
extern BSFixedString FixedStrings_strUnequip;
extern float DEG_TO_RAD_TESObject;
extern "C" unsigned char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256[4];
extern "C" unsigned char BSTScatterTableKernel_deadbeef_NiObject_bool_256[4];
extern "C" int NiObjectNET_ms_eCopyType;
extern "C" char NiObjectNET_ms_cAppendCharacter;
static int iNumScaledModelsAdded;
extern "C" const NiMatrix3 NiMatrix3_IDENTITY;

int BSsprintf(char* apDest, size_t aSize, const char* apFmt, ...);

class NiColor
{
public:
    NiColor() {}
    NiColor(float afR, float afG, float afB) : r(afR), g(afG), b(afB) {}
    float r;
    float g;
    float b;
};

class NiColorA
{
public:
    NiColorA() {}
    NiColorA(float afR, float afG, float afB, float afA) : r(afR), g(afG), b(afB), a(afA) {}
    float r;
    float g;
    float b;
    float a;
};


class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess&);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup*);
    virtual NiControllerManager* IsNiControllerManager();

    NiObject* Clone(NiCloningProcess& kCloning);
};

class NiObjectNET : public NiObject
{
public:
    enum CopyType
    {
        COPY_NONE = 0,
        COPY_EXACT = 1,
        COPY_UNIQUE = 2
    };

    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiExtraData : public NiObject
{
public:
    virtual bool KeepForExport() const;
    virtual bool KeepForExporterOnly() const;
    virtual bool IsStreamable() const;
    virtual bool IsCloneable() const;

    BSFixedString m_kName;
};

class NiIntegerExtraData : public NiExtraData
{
public:
    int m_iValue;
};

class BSXFlags : public NiIntegerExtraData
{
public:
    enum FLAGS
    {
        ADDON = 0x10,
        BREAKABLE = 0x1000,
        SEARCHED_BREAKABLE = 0x2000,
        CONVEYOR = 0x4000,
        SEARCHED_CONVEYOR = 0x8000
    };

    bool QSearchedBreakable() const { return ((static_cast<unsigned int>(m_iValue) >> 13) & 1) != 0; }
    bool QSearchedConveyor() const { return ((static_cast<unsigned int>(m_iValue) >> 15) & 1) != 0; }
    bool QFlags(unsigned int aFlags) const { return (m_iValue & aFlags) != 0; }

    static BSXFlags* Find(NiObjectNET* apObject);
};

class NiAVObject : public NiObjectNET
{
public:
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData&);
    virtual void UpdateTransforms(NiUpdateData&);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData&);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    void DetachFromScenegraph();

    float GetScale() const { return m_kLocal.m_fScale; }
    void SetScale(float afScale)
    {
        m_kLocal.m_fScale = fabsf(afScale);
    }

    NiNode* m_pkParent;                               // +0x28
    NiTransform m_kLocal;                             // +0x30
    NiTransform m_kWorld;                             // +0x70
    NiBound m_kWorldBound;                            // +0xb0
    NiTransform m_kPreviousWorld;                     // +0xc0
    NiPointer<NiCollisionObject> m_spCollisionObject; // +0x100
    unsigned __int64 m_uFlags;                        // +0x108
    unsigned __int64 uiUserData;                      // +0x110
    float fFadeAmount;                                // +0x118
    unsigned char eMultType;                          // +0x11c
    unsigned char cMeshLODFadingLevel;                // +0x11d
    unsigned char ucCurrentMeshLODLevel;              // +0x11e
    unsigned char ucPreviousMeshLODLevel;             // +0x11f
};

template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    T* m_pBase;                  // +0x08
    unsigned short m_usMaxSize;  // +0x10
    unsigned short m_usSize;     // +0x12
    unsigned short m_usESize;    // +0x14
    unsigned short m_usGrowBy;   // +0x16
};

class NiNode : public NiAVObject
{
public:
    NiTArray<NiPointer<NiAVObject> > m_kChildren; // +0x120
    unsigned int DirtyState;                      // +0x138
    float fMeshLODFadeAmount;                     // +0x13c
};

class BSFadeNode : public NiNode
{
public:
    static void* operator new(size_t aSize)
    {
        return MemoryManager::Instance().Allocate(aSize, 16, true);
    }
    static void operator delete(void* apMem)
    {
        MemoryManager::Instance().Deallocate(apMem, true);
    }

    BSFadeNode(NiNode* apNode);
    void SetLODMultType(ENUM_LOD_MULT aeType);

    unsigned char pad_0140[0x80];                 // +0x140 .. +0x1c0
};


template <class K>
struct BSTScatterTableDefaultHashPolicy {};



template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
    typedef BSTScatterTableEntry<K, V, Storage> EntryType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::HashPolicyType
{
public:
    typedef typename Traits::EntryType EntryType;

    BSTScatterTableKernel(EntryType* apTerminator)
        : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(apTerminator)
    {
    }

    unsigned int uiSize;      // +0x04
    unsigned int uiFree;      // +0x08
    unsigned int uiLastFree;  // +0x0c
    EntryType* pTerminator;   // +0x10
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType
{
protected:
    ~BSTScatterTableBase();

public:
    typedef typename Traits::EntryType EntryType;

    BSTScatterTableBase(EntryType* apTerminator)
        : BSTScatterTableKernel<Traits>(apTerminator), pTable(0)
    {
    }

    EntryType* pTable;        // +0x20
};

struct BSTHashMapTraitsEmpty {};

template <class K, class V>
class NiCloningTableMap : public BSTHashMapTraitsEmpty,
    public BSTScatterTableBase<
        BSTScatterTableTraits<
            K,
            V,
            BSTScatterTableDefaultKVStorage,
            BSTScatterTableDefaultHashPolicy<K>,
            BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >,
            256> >
{
public:
    typedef BSTScatterTableBase<
        BSTScatterTableTraits<
            K,
            V,
            BSTScatterTableDefaultKVStorage,
            BSTScatterTableDefaultHashPolicy<K>,
            BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >,
            256> > BaseTable;

    NiCloningTableMap(typename BaseTable::EntryType* apTerminator)
        : BaseTable(apTerminator)
    {
    }
};

class NiCloningProcess
{
public:
    NiCloningProcess()
        : m_kCloneMap(reinterpret_cast<BSTScatterTableEntry<NiObject*, NiObject*, BSTScatterTableDefaultKVStorage>*>(BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256)),
          m_kProcessMap(reinterpret_cast<BSTScatterTableEntry<NiObject*, bool, BSTScatterTableDefaultKVStorage>*>(BSTScatterTableKernel_deadbeef_NiObject_bool_256)),
          m_eCopyType(static_cast<NiObjectNET::CopyType>(NiObjectNET_ms_eCopyType)),
          m_cAppendChar(NiObjectNET_ms_cAppendCharacter)
    {
    }

    NiCloningTableMap<NiObject*, NiObject*> m_kCloneMap; // +0x00 (48 B)
    NiCloningTableMap<NiObject*, bool> m_kProcessMap;    // +0x30 (48 B)
    NiObjectNET::CopyType m_eCopyType;                   // +0x60
    char m_cAppendChar;                                  // +0x64
    NiPoint3 Scale;                                      // +0x68 (12 B)
};

class BSCloningProcess : public NiCloningProcess
{
public:
    BSCloningProcess(float afScale = 1.0f)
    {
        Scale.x = Scale.y = Scale.z = afScale;
    }
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
    virtual BGSKeywordForm* GetKeywordData();
    virtual void DeleteKeywordData();
    virtual void CreateKeywordData();
    virtual BGSBlockBashData* GetBlockBashData();
    virtual void DeleteBlockBashData();
    virtual void CreateBlockBashData();
    virtual BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>* GetEnchantmentArray();
    virtual void DeleteEnchantmentArray();
    virtual void CreateEnchantmentArray();
    virtual BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>* GetMaterialSwapArray();
};

template <>
class BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    TBO_InstanceData* pPtr;

    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(TBO_InstanceData* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }
    BSTSmartPointer& operator=(TBO_InstanceData* apPtr)
    {
        if (pPtr != apPtr)
        {
            if (pPtr && pPtr->DecRef() == 0)
                delete pPtr;
            pPtr = apPtr;
            if (pPtr)
                _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        if (pPtr && pPtr->DecRef() == 0)
            delete pPtr;
    }
    TBO_InstanceData* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
};

class ExtraDataList
{
public:
    bool HasExtra(unsigned char aType) const;
    TBO_InstanceData* GetInstanceData() const;
};

namespace BSModelDB
{
    struct DBTraits {};
}

namespace BSResource
{
    struct ID
    {
        unsigned int iFile;
        char cExt[4];
        unsigned int iDir;
    };

    struct EntryBase
    {
        ID NameID;                       // 0x00
        unsigned int Ctrl;               // 0x0c
        void* pStream;                   // 0x10
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs {};
    };

    template <class DataT, class ArgsT>
    class Entry : public EntryBase
    {
    public:
        Entry* Replicate()
        {
            _InterlockedIncrement(reinterpret_cast<long*>(&Ctrl));
            return this;
        }

        Entry* pNext;           // 0x18
        DataT Data;             // 0x20
        unsigned int UserFlags; // 0x28
    };

    template <class EntryT>
    struct EntryQueue
    {
        void Push(EntryT* apEntry);

        BSNonReentrantSpinLock Lock; // 0x00
        EntryT* pHead;               // 0x08
        EntryT** ppTail;             // 0x10
    };

    template <class EntryT, unsigned int uiBuckets>
    struct EntryBucketQueue
    {
        void PushAbsolute(EntryT* apEntry, unsigned int auiStep)
        {
            Buckets[auiStep & (uiBuckets - 1)].Push(apEntry);
        }

        void Push(EntryT* apEntry, unsigned int auiOffset)
        {
            PushAbsolute(apEntry, auiOffset + uiStep);
        }

        EntryQueue<EntryT> Buckets[uiBuckets]; // 0x0000
        volatile unsigned int uiStep;          // 0x3000
    };

    struct IEntryDB
    {
        unsigned char pad_0000[0x100];
    };

    template <class Traits>
    struct EntryDBBase : public EntryDBBaseUtil
    {
        typedef Entry<NiPointer<NiNode>, typename Traits::CArgs> EntryType;

        void Release(EntryType* apEntry)
        {
            if (ReleaseEntryAction(apEntry))
            {
                ReleaseQueue.Push(apEntry, 511);
            }
        }

        void* pRootLocation;                           // 0x00
        unsigned int ResourcePriorityBase;             // 0x08
        bool bAllowDeadLoadSkipping;                   // 0x0c
        unsigned char pad_0010[0x885f0];               // 0x10
        EntryBucketQueue<EntryType, 512> ReleaseQueue; // 0x88600 (+0x100 = 0x88700)
    };

    template <class Traits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<Traits, EntryDB<Traits> > >
    {
    public:
        typedef Entry<NiPointer<NiNode>, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    };
}

extern "C" BSResource::EntryDB<BSModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSModelDB;

namespace BSResource
{
    template <class EntryT, class DBT>
    class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}
        explicit RHandleType(EntryT* apEntry) : pEntry(apEntry) {}
        RHandleType(const RHandleType& arOther) : pEntry(Acquire(arOther.pEntry)) {}
        ~RHandleType()
        {
            Release(pEntry);
        }

        EntryT* operator->() const { return pEntry; }

        static EntryT* Acquire(EntryT* const& arpEntry)
        {
            EntryT* p = arpEntry;
            const_cast<EntryT*&>(arpEntry) = 0;
            return p;
        }

        static void Release(EntryT* apEntry)
        {
            if (apEntry)
            {
                BSTSingletonSDMBase_pinstanceS_BSModelDB->Release(apEntry);
            }
        }

        mutable EntryT* pEntry;
    };
}

typedef BSResource::Entry<
    NiPointer<NiNode>,
    BSResource::EntryDBTraits<
        BSModelDB::DBTraits,
        BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;

typedef BSResource::RHandleType<
    ModelEntry,
    BSResource::EntryDB<BSModelDB::DBTraits> > ModelRHandle;

namespace BSModelDB
{
    bool GetCached(const char* apName, ModelRHandle& arHandle);
    void AddModel(const char* apName, const NiPointer<NiNode>& arspNode, ModelRHandle& arHandle);

    class HandleListHead
    {
    public:
        class HandleList
        {
        public:
            HandleList(const ModelRHandle& arhHandle)
                : hHandle(arhHandle), pNext(0)
            {
            }

            void* operator new(size_t aSize)
            {
                return MemoryManager::Instance().Allocate(aSize, 0, false);
            }

            void operator delete(void* apMem)
            {
                MemoryManager::Instance().Deallocate(apMem, false);
            }

            static HandleList* AddTo(HandleList* apHead, const ModelRHandle& arhHandle)
            {
                HandleList* pNode = new HandleList(arhHandle);
                if (apHead)
                {
                    HandleList* pOldNext = apHead->pNext;
                    apHead->pNext = pNode;
                    pNode->pNext = pOldNext;
                    return apHead;
                }
                return pNode;
            }

            ModelRHandle hHandle; // 0x00
            HandleList* pNext;    // 0x08
        };

        void Add(const ModelRHandle& arhHandle)
        {
            pHead = HandleList::AddTo(pHead, arhHandle);
        }

        HandleList* pHead;
    };
}

struct LOADED_REF_DATA
{
    BSModelDB::HandleListHead HandleList;
    NiPointer<NiAVObject> m_spData3D;
    TESWaterForm* pCurrentWaterType;
    float fRelevantWaterHeight;
    float fCachedRadius;
    unsigned short iFlags;
    short iUnderwaterCount;
};

class TESObjectREFR : public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    bool IsMarker() const;
    float GetScale() const;
    const char* GetModel() const;
    void GetTransform(NiTransform& arOut) const;
    bool QInGameFormFlag2() const { return ((sInGameFormFlags >> 2) & 1) != 0; }
    TESBoundObject* GetObjectReference() const { return data.pObjectReference; }

    TESObjectCELL* pParentCell;       // 0xb8
    OBJ_REFR data;                    // 0xc0
    LOADED_REF_DATA* pLoadedData;     // 0xf0
    BGSInventoryList* pInventoryList; // 0xf8
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList; // 0x100
    unsigned short usRefScale;        // 0x108
    unsigned char eModelState;        // 0x10a
    bool bPredestroyed;               // 0x10b
    unsigned char pad_010c[0x4];
};

class TESObject : public TESForm
{
public:
    virtual bool IsBoundAnimObject() const;
    virtual TESWaterForm* GetWaterType() const;
    virtual bool IsAutoCalc() const;
    virtual void SetAutoCalc(bool);
    virtual void Clone3D(TESObjectREFR*, NiPointer<NiAVObject>&, bool);
    virtual void UnClone3D(TESObjectREFR*);
    virtual bool IsMarker() const;
    virtual bool IsOcclusionMarker() const;
    virtual bool ReplaceModel();
    virtual unsigned int IncRef();
    virtual unsigned int DecRef();
    virtual NiAVObject* LoadGraphics(TESObjectREFR*);

    const char* GetModelFileName(TESObjectREFR* apRequester);
    void GetDirectionalMaterialFilename(TESObjectREFR* apRequester, char* apDest, bool abSinglePass);
    void GetScaledDirectionalMaterialFilename(TESObjectREFR* apRequester, char* apDest, bool abSinglePass);
};

class TESBoundObject : public TESObject
{
public:
    unsigned char pad_0020[0x48];

protected:
    void CloneLoadedGraphics(TESObjectREFR* apRequester, NiAVObject* apData3D, NiPointer<NiAVObject>& arsp3d, bool aDeepCopy);
};

class BSMaterialObject
{
public:
    struct DIRECTIONAL_DATA
    {
        float fFalloffScale;       // +0x00 (+0x08)
        float fFalloffBias;        // +0x04 (+0x0c)
        float fNoiseUVScale;       // +0x08 (+0x10)
        float fMaterialUVScale;    // +0x0c (+0x14)
        NiPoint3 ProjectionDir;    // +0x10 (+0x18)
        float fNormalDampener;     // +0x1c (+0x24)
        float fRed;                // +0x20 (+0x28)
        float fGreen;              // +0x24 (+0x2c)
        float fBlue;               // +0x28 (+0x30)
        int biSinglePass;          // +0x2c (+0x34)
    };

    virtual ~BSMaterialObject();
    virtual void EnsureLoaded();

    DIRECTIONAL_DATA DirectionalData; // +0x08
    unsigned char pad_0038[0x18];     // +0x38
};

class TESModel : public BaseFormComponent
{
public:
    static const char* GetModel(TESForm* apForm);

    unsigned char pad_08[0x28];
};

class BGSMaterialObject : public TESForm, public TESModel, public BSMaterialObject
{
public:
    unsigned char pad_00a0[0x18];
};

struct TESObjectSTATData
{
    BGSMaterialObject* pMaterialObj;
    float fMaterialThresholdAngle;
    float fLeafAmplitude;
    float fLeafFrequency;
};

class TESObjectSTAT : public TESBoundObject
{
public:
    unsigned char pad_0068[0x68];
    TESObjectSTATData data;           // +0xd0
};

class BSUtilities
{
public:
    static bool HasMorpherController(NiObjectNET* apObj);
};

class NiControllerManager
{
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObj);
    NiControllerSequence* GetSequenceByName(const BSFixedString& arName);
};

namespace TESHavokUtilities
{
    bool Should3DRagDoll(const TESObjectREFR* apRef, NiAVObject* apData3D);
}

class ExtraObjectBreakable
{
public:
    static bool ContainsBreakableData(NiAVObject& arObj);
};

namespace BGSConveyorBelt
{
    bool ContainsConveyorBelt(NiAVObject& arObj);
}

class BGSModelMaterialSwap
{
public:
    static bool HasMaterialSwap(TESForm* apForm, TESObjectREFR* apRef);
};

bool FindEmittanceProperty(NiAVObject* apObj);

class TESFullName
{
public:
    static unsigned int GetFullNameLength(TESForm* apForm);
    static const char* GetFullName(const TESForm* apForm);
};

class TES
{
public:
    static ENUM_LOD_MULT GetLODMult(TESObject* apObj);
};

class BSShaderUtil
{
public:
    static void RecursiveSetProjectedData(NiAVObject* apObj, const NiColorA& arParams, const NiColorA& arColor);
};

namespace BSMultiIndexTriShapeUtils
{
    bool ProcessMultiIndexGeometry(NiNode* apNode, const NiTransform& arTrans, BSMaterialObject* apMat, float afAngle);
    void ProcessMultiIndexShaderProperty(NiNode* apNode, BSMaterialObject* apMat);
    void ProcessMultiIndexProjection(NiNode* apNode, const NiPoint3& arDir, const NiTransform& arTrans);
}

namespace ActorUtils
{
    NiAVObject* GetBodyPart3D(const TESObject& arObj, NiAVObject& arRoot, const BGSBodyPartDefs::LIMB_ENUM& aeLimb, bool abFlag);
}

class BSFlattenedBoneTree
{
public:
    static NiAVObject* ConvertNodeTree(NiAVObject* apObj);
};

// src: PC_PDB_2019 0x140325920
void TESBoundObject::CloneLoadedGraphics(TESObjectREFR* apRequester, NiAVObject* apData3D, NiPointer<NiAVObject>& arsp3d, bool aDeepCopy)
{
    arsp3d = 0;

    if (!bLoadMarkers.uValue.b)
    {
        if (apRequester && apRequester->IsMarker() && apRequester->data.pObjectReference->cFormType != FORM_LIGH)
        {
            arsp3d = apData3D;
            return;
        }
    }

    if (!apData3D)
        return;

    bool bIsFadeNode = apData3D->IsFadeNode() != 0;

    if (!aDeepCopy && apData3D->GetRefCount() == 1)
    {
        bool bCanReuse = false;
        switch (cFormType)
        {
        case FORM_ACTI:
            if (BSUtilities::HasMorpherController(apData3D))
                aDeepCopy = true;
            break;
        case FORM_DOOR:
            {
                NiNode* pNode = apData3D->IsNode();
                NiAVObject* pChild = (pNode && pNode->m_kChildren.m_usSize > 0) ? static_cast<NiAVObject*>(pNode->m_kChildren.m_pBase[0]) : 0;
                NiControllerManager* pMgr = NiControllerManager::GetNiControllerManager(pChild);
                if (pMgr && pMgr->GetSequenceByName(FixedStrings_strUnequip))
                    bCanReuse = false;
                else
                    bCanReuse = true;
            }
            break;
        case FORM_STAT:
            if (static_cast<TESObjectSTAT*>(this)->data.pMaterialObj)
                bCanReuse = false;
            break;
        case FORM_TREE:
        case FORM_FURN:
        case FORM_WEAP:
        case FORM_AMMO:
        case FORM_NPC_:
        case FORM_PROJ:
        case FORM_HAZD:
        case FORM_ARTO:
            break;
        default:
            bCanReuse = !TESHavokUtilities::Should3DRagDoll(apRequester, apData3D);
            break;
        }

        if (bCanReuse)
        {
            bCanReuse = bIsFadeNode;
            if (bCanReuse)
            {
                BSXFlags* pFlags = BSXFlags::Find(apData3D);
                if (pFlags && (cFormType == FORM_MSTT || cFormType == FORM_CONT))
                {
                    if (!pFlags->QSearchedBreakable())
                    {
                        unsigned int uiFlags = BSXFlags::SEARCHED_BREAKABLE;
                        if (ExtraObjectBreakable::ContainsBreakableData(*apData3D))
                            uiFlags |= BSXFlags::BREAKABLE;
                        pFlags->m_iValue |= uiFlags;
                    }
                }
                bCanReuse = !pFlags || !pFlags->QFlags(BSXFlags::ADDON | BSXFlags::BREAKABLE);
            }
        }

        BSXFlags* pConveyorFlags = BSXFlags::Find(apData3D);
        if (pConveyorFlags && !pConveyorFlags->QSearchedConveyor())
        {
            unsigned int uiFlags = BSXFlags::SEARCHED_CONVEYOR;
            if (BGSConveyorBelt::ContainsConveyorBelt(*apData3D))
                uiFlags |= BSXFlags::CONVEYOR;
            pConveyorFlags->m_iValue |= uiFlags;
        }

        if (bCanReuse)
        {
            if (BGSModelMaterialSwap::HasMaterialSwap(this, apRequester))
            {
                bCanReuse = false;
            }
            else if (apRequester)
            {
                if (apRequester->spExtraList.pPtr->HasExtra(EXTRA_MATERIAL_SWAP_ID))
                {
                    bCanReuse = false;
                }
                else
                {
                    BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount> spInstanceData;
                    spInstanceData = apRequester->spExtraList.pPtr->GetInstanceData();
                    if (spInstanceData && spInstanceData->GetMaterialSwapArray() && spInstanceData->GetMaterialSwapArray()->size != 0)
                        bCanReuse = false;
                }
            }

            if (bCanReuse)
            {
                if (FindEmittanceProperty(apData3D))
                    bCanReuse = false;
                else if (!apRequester || (!apRequester->QInGameFormFlag2() && apRequester->GetScale() == apData3D->GetScale()))
                    arsp3d = apData3D;
            }
        }
    }

    if (!arsp3d)
    {
        float fScale = 1.0f;
        if (apRequester)
            fScale = apRequester->GetScale();

        if (fabsf(apData3D->m_kLocal.m_fScale - fScale) > 0.0001f)
        {
            if (fScale == 0.0f)
                fScale = 1.0f;
        }
        else
        {
            fScale = 1.0f;
        }

        BSCloningProcess cloneData(fScale);
        if (aDeepCopy)
        {
            arsp3d = 0;
        }
        else
        {
            arsp3d = static_cast<NiAVObject*>(apData3D->Clone(cloneData));
            if (GetFormEditorIDLength())
                GetFormEditorID();
            else if (TESFullName::GetFullNameLength(this))
                TESFullName::GetFullName(this);
            else if (apRequester)
                apRequester->GetModel();
            else
                TESModel::GetModel(this);
        }

        if (!bIsFadeNode)
        {
            NiPointer<NiAVObject> spTemp(arsp3d);
            BSFadeNode* pFadeNode = new BSFadeNode(arsp3d->IsNode());
            arsp3d = pFadeNode;
            pFadeNode->SetLODMultType(TES::GetLODMult(this));
        }

        bool bHasMaterialObj = false;
        bool bSinglePass = false;
        bool bProcessedMultiIndex = false;
        BSMaterialObject* pMatObj = 0;
        float fThresholdAngle = 0.0f;

        TESBoundObject* pBaseObj = apRequester ? apRequester->GetObjectReference() : 0;
        if (pBaseObj && pBaseObj->cFormType == FORM_STAT)
        {
            TESObjectSTAT* pStat = static_cast<TESObjectSTAT*>(pBaseObj);
            bHasMaterialObj = pStat->data.pMaterialObj != 0;
            pMatObj = pStat->data.pMaterialObj;
            fThresholdAngle = pStat->data.fMaterialThresholdAngle;
            if (bHasMaterialObj && pMatObj && pMatObj->DirectionalData.biSinglePass)
            {
                bSinglePass = true;
                NiColorA params(
                    pMatObj->DirectionalData.fFalloffScale,
                    pMatObj->DirectionalData.fFalloffBias,
                    1.0f / pMatObj->DirectionalData.fNoiseUVScale,
                    cosf(fThresholdAngle * DEG_TO_RAD_TESObject));
                NiColor kcolor(pMatObj->DirectionalData.fRed, pMatObj->DirectionalData.fGreen, pMatObj->DirectionalData.fBlue);
                NiColorA kcolorA(kcolor.r, kcolor.g, kcolor.b, 1.0f);
                BSShaderUtil::RecursiveSetProjectedData(arsp3d, params, kcolorA);
            }
        }

        if (fScale != 1.0f && apData3D->m_kLocal.m_fScale == 1.0f)
        {
            arsp3d->SetScale(fScale);

            if (bHasMaterialObj && pMatObj)
            {
                char pscaledFileName[260];
                const char* pModelFileName = GetModelFileName(apRequester);
                BSsprintf(pscaledFileName, 260, "%s.%.2f", pModelFileName, apRequester->GetScale());

                char pscaledDirMaterialFilename[260];
                GetScaledDirectionalMaterialFilename(apRequester, pscaledDirMaterialFilename, bSinglePass);

                ModelRHandle scaleDirMaterialHandle;
                NiPointer<NiNode> pnode;

                if (!BSModelDB::GetCached(pscaledDirMaterialFilename, scaleDirMaterialHandle))
                {
                    char pdirMaterialFilename[260];
                    GetDirectionalMaterialFilename(apRequester, pdirMaterialFilename, bSinglePass);

                    if (BSModelDB::GetCached(pdirMaterialFilename, scaleDirMaterialHandle))
                    {
                        BSCloningProcess scaleDirMaterialCloneData(fScale);
                        arsp3d = static_cast<NiAVObject*>(scaleDirMaterialHandle->Data->Clone(scaleDirMaterialCloneData));
                        arsp3d->SetScale(fScale);
                        if (bSinglePass)
                        {
                            NiColorA params(
                                pMatObj->DirectionalData.fFalloffScale,
                                pMatObj->DirectionalData.fFalloffBias,
                                1.0f / pMatObj->DirectionalData.fNoiseUVScale,
                                cosf(fThresholdAngle * DEG_TO_RAD_TESObject));
                            NiColor kcolor(pMatObj->DirectionalData.fRed, pMatObj->DirectionalData.fGreen, pMatObj->DirectionalData.fBlue);
                            NiColorA kcolorA(kcolor.r, kcolor.g, kcolor.b, 1.0f);
                            BSShaderUtil::RecursiveSetProjectedData(arsp3d, params, kcolorA);
                        }
                    }

                    ++iNumScaledModelsAdded;
                    pnode = arsp3d->IsNode();

                    if (!bSinglePass)
                    {
                        NiTransform objtrans;
                        objtrans.m_fScale = 1.0f;
                        apRequester->GetTransform(objtrans);
                        bProcessedMultiIndex = BSMultiIndexTriShapeUtils::ProcessMultiIndexGeometry(pnode, objtrans, pMatObj, fThresholdAngle);
                    }

                    BSModelDB::AddModel(pscaledDirMaterialFilename, pnode, scaleDirMaterialHandle);
                    {
                        BSCloningProcess scaleDirMaterialCloneData(1.0f);
                        arsp3d = static_cast<NiAVObject*>(arsp3d->Clone(scaleDirMaterialCloneData));
                        if (apRequester)
                        {
                            ModelRHandle hrep(scaleDirMaterialHandle->Replicate());
                            if (apRequester->pLoadedData)
                                apRequester->pLoadedData->HandleList.Add(hrep);
                        }
                    }
                }
                else
                {
                    pnode = scaleDirMaterialHandle->Data;
                    if (fScale == pnode->m_kLocal.m_fScale)
                    {
                        CloneLoadedGraphics(apRequester, pnode, arsp3d, aDeepCopy);
                        return;
                    }
                }
            }
            else
            {
                char pscaledFileName[260];
                const char* pModelFileName = GetModelFileName(apRequester);
                BSsprintf(pscaledFileName, 260, "%s.%.2f", pModelFileName, apRequester->GetScale());
                ModelRHandle scaledHandle;
                NiPointer<NiNode> spnode;

                if (!BSModelDB::GetCached(pscaledFileName, scaledHandle))
                {
                    spnode = arsp3d->IsNode();
                    BSModelDB::AddModel(pscaledFileName, spnode, scaledHandle);
                    ++iNumScaledModelsAdded;
                    {
                        BSCloningProcess scaleCloneData(1.0f);
                        arsp3d = static_cast<NiAVObject*>(arsp3d->Clone(scaleCloneData));
                        if (apRequester)
                        {
                            if (apRequester->pLoadedData)
                                apRequester->pLoadedData->HandleList.Add(scaledHandle);
                        }
                    }
                }
                else
                {
                    spnode = scaledHandle->Data;
                    if (fScale == spnode->m_kLocal.m_fScale)
                    {
                        CloneLoadedGraphics(apRequester, spnode, arsp3d, aDeepCopy);
                        return;
                    }
                }
            }
        }
        else if (bHasMaterialObj)
        {
            if (pMatObj)
            {
                char pdirMaterialFilename[260];
                GetDirectionalMaterialFilename(apRequester, pdirMaterialFilename, bSinglePass);
                ModelRHandle dirMaterialHandle;
                if (!BSModelDB::GetCached(pdirMaterialFilename, dirMaterialHandle))
                {
                    NiNode* pNode = arsp3d->IsNode();
                    if (!bSinglePass)
                    {
                        NiTransform objtrans;
                        objtrans.m_fScale = 1.0f;
                        apRequester->GetTransform(objtrans);
                        bProcessedMultiIndex = BSMultiIndexTriShapeUtils::ProcessMultiIndexGeometry(pNode, objtrans, pMatObj, fThresholdAngle);
                    }
                    if (apRequester)
                    {
                        if (apRequester->pLoadedData)
                            apRequester->pLoadedData->HandleList.Add(dirMaterialHandle);
                    }
                }
                else
                {
                    bProcessedMultiIndex = true;
                }
            }
        }

        if (bHasMaterialObj && !bSinglePass && bProcessedMultiIndex)
        {
            NiNode* pNode = arsp3d->IsNode();
            BSMultiIndexTriShapeUtils::ProcessMultiIndexShaderProperty(pNode, pMatObj);
            NiTransform objtrans;
            objtrans.m_fScale = 1.0f;
            apRequester->GetTransform(objtrans);
            NiPoint3 worlddir = pMatObj->DirectionalData.ProjectionDir;
            BSMultiIndexTriShapeUtils::ProcessMultiIndexProjection(pNode, worlddir, objtrans);
        }
    }

    if (arsp3d)
    {
        if (cFormType == FORM_NPC_)
        {
            BGSBodyPartDefs::LIMB_ENUM eLimb = BGSBodyPartDefs::LIMB_ROOT;
            NiAVObject* pBodyPart = ActorUtils::GetBodyPart3D(*this, *arsp3d, eLimb, false);
            if (pBodyPart && pBodyPart != arsp3d)
            {
                BSFlattenedBoneTree::ConvertNodeTree(pBodyPart);
            }
        }

        arsp3d->SetScale(1.0f);
        arsp3d->SetAppCulled(false);
        arsp3d->m_kLocal.m_Rotate = NiMatrix3_IDENTITY;
        arsp3d->m_kLocal.m_Translate = NiPoint3::ZERO;
        arsp3d->DetachFromScenegraph();
    }
}
