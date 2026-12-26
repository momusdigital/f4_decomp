// src/f4staging/f4blk_140680000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSFaceGenAnimationData.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSimpleList.h"

// @f4 0x14068b3b0
namespace f4m_14068b3b0 {
class NiCloningProcess;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& aspObject)
    {
        if (m_pObject != aspObject.m_pObject)
        {
            T* pOld = m_pObject;
            T* pNew = aspObject.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiObject : public NiRefObject
{
public:
    NiObject* Clone(NiCloningProcess& arCloning);
};

class NiObjectNET : public NiObject
{
public:
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
};

struct NiPoint4 { float x, y, z, w; };   // field names are guesses
struct NiMatrix3 { NiPoint4 m_pEntry[3]; };
struct NiTransform { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };
class NiNode;
class NiCollisionObject;

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    uint64_t uiUnknownB0;   // m_kWorldBound (NiBound), layout unknown
    uint64_t uiUnknownB8;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

void* AllocateDefaultAlignedBytes(size_t uiSize);

class BSFaceGenNiNode : public NiNode
{
public:
    void SetAnimationData(BSFaceGenAnimationData* apAnimData);

    uint64_t uiUnknown138;   // meaning unknown
    uint64_t uiUnknown140;   // meaning unknown
    uint64_t uiUnknown148;   // meaning unknown
    uint64_t uiUnknown150;   // meaning unknown
    uint64_t uiUnknown158;   // meaning unknown
    uint64_t uiUnknown160;   // meaning unknown
    uint64_t uiUnknown168;   // meaning unknown
    uint64_t uiUnknown170;   // meaning unknown
    unsigned int uiUnknown178;   // meaning unknown
    unsigned short usFlags;   // src: reasoned
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};

template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K, V>
{
    BSTScatterTableEntry* pNext;
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};

template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
protected:
    ~BSTScatterTableBase();

public:
    typename Traits::entry_type* pTable;
};

template <class K, class V>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> entry_type;
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<entry_type>, 256> > type;
};

template <class K, class V> struct BSTHashMapTraits {};

template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTHashMapTraits<K, V>, public Table<K, V>::type
{
};

extern const char DAT_1436d8ca8;   // the clone map's end-of-chain marker
extern const char DAT_1436d8cac;   // the processed map's end-of-chain marker
extern unsigned int DAT_145c08ea0;   // default copy type
extern char DAT_1438488fc;   // default append character

// src: PC_PDB_2019 (class name); the field names are reasoned.
class NiCloningProcess
{
public:
    BSTHashMap<NiObject*, NiObject*, BSTDefaultScatterTable> kCloneMap;
    BSTHashMap<NiObject*, bool, BSTDefaultScatterTable> kProcessMap;
    unsigned int eCopyType;
    char cAppendChar;
    NiPoint3 kScale;
};

// src: reasoned; the actor base flags follow the base data component's vtable.
struct ACTOR_BASE_DATA
{
    unsigned int iActorBaseFlags;
};

class TESActorBaseData : public BaseFormComponent
{
public:
    ACTOR_BASE_DATA actorData;
};

class TESBoundObject : public TESForm
{
public:
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
};

class TESNPC : public TESBoundObject, public TESActorBaseData
{
public:
    bool GetFaceGenGeomFileName(char* apBuffer) const;
};

namespace TESModelDB
{
    bool ExistsIn(const char* apName);
}

int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);

namespace BSResource
{
    enum ErrorCode
    {
        RC_OK = 0   // src: reasoned
    };

    struct ID
    {
        ID(const char* apName);

        unsigned int uiFile;   // src: reasoned
        unsigned int uiExt;   // src: reasoned
        unsigned int uiDir;   // src: reasoned
    };

    struct DAP;

    struct EntryBase
    {
    };

    class EntryDBBaseUtil
    {
    public:
        static ErrorCode RequestUserCreateAction(EntryBase* apEntry);
    };

    template <class T> class EntryDB;
    template <class T, class D> struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class U>
    class Entry : public EntryBase
    {
    public:
        uint64_t uiUnknown00;   // meaning unknown
        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        T data;   // src: reasoned
    };

    template <class T, class A, class P, unsigned int N> struct EntryCacheTraits {};
}

namespace BSModelDB
{
    struct DBTraits;

    // src: reasoned; the processed name follows a 260-character buffer.
    class NameContext
    {
    public:
        NameContext(const char* apName);
        ~NameContext();

        char acBuffer[260];
        const char* pName;
    };
}

namespace BSResource
{
    typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;
    typedef EntryCacheTraits<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs, DAP, 64> ModelCacheTraits;

    template <class T, class DB>
    class RHandleType
    {
    public:
        RHandleType& operator=(T* apEntry);

        T* pEntry;
    };
}

typedef BSResource::RHandleType<BSResource::ModelEntry, BSResource::EntryDB<BSModelDB::DBTraits> > ModelHandle;

namespace BSFaceGenUtils
{
    bool BuildHeadNodeForNPC(const TESNPC* apNPC, NiPointer<BSFaceGenNiNode>& aspOutNodeSkinned, ModelHandle& arhFaceGenGeomHandle);
}

namespace BSResource
{
    template <class Traits>
    class REntryCache
    {
        // the decorated name marks NoOpFunctor private static (CA), so this caller needs access
        friend bool BSFaceGenUtils::BuildHeadNodeForNPC(const TESNPC*, NiPointer<BSFaceGenNiNode>&, ModelHandle&);

    public:
        template <class F> ModelEntry* Acquire(const ID& arID, F& arFunctor);

    private:
        static void NoOpFunctor(const ModelEntry& arEntry);
    };

    template <>
    class EntryDB<BSModelDB::DBTraits>
    {
    public:
        uint64_t uiUnknown000[48];   // meaning unknown
        REntryCache<ModelCacheTraits> kCache;   // src: reasoned
    };
}

extern BSResource::EntryDB<BSModelDB::DBTraits>* DAT_1458cd0a0;   // pinstance

// src: PC_PDB_2019 (lambda type name); captures by reference.
struct lambda_8fbaf7f885c1949773373430ed7e9b2c
{
    char (&filename)[260];
    NiPointer<NiNode>& pn;
    NiPointer<BSFaceGenNiNode>& aspOutNodeSkinned;
    const TESNPC*& apNPC;
    bool& bfoundHead;
    bool& berror;
};

// src: PC_PDB_2019 (lambda type name)
struct lambda_2cbd58e2a8259cea535aa595cd425dc2
{
    // the closure constructor the compiler gives a lambda (it is passed as a temporary)
    lambda_2cbd58e2a8259cea535aa595cd425dc2(const TESNPC* apNPCValue, NiPointer<BSFaceGenNiNode>& aspOut, NiPointer<NiNode>& apn, lambda_8fbaf7f885c1949773373430ed7e9b2c& abuildNode)
        : apNPC(apNPCValue), aspOutNodeSkinned(aspOut), pn(apn), buildNode(abuildNode) {}

    const TESNPC* apNPC;
    NiPointer<BSFaceGenNiNode>& aspOutNodeSkinned;
    NiPointer<NiNode>& pn;
    lambda_8fbaf7f885c1949773373430ed7e9b2c& buildNode;
};

void FUN_14068e6f0(lambda_8fbaf7f885c1949773373430ed7e9b2c* apLambda);
bool FUN_1406913d0(BSResource::EntryDB<BSModelDB::DBTraits>* apDB, ModelHandle& arHandle, const lambda_2cbd58e2a8259cea535aa595cd425dc2& arCreate);
void FUN_14067d3d0(NiPointer<BSFaceGenNiNode>* apPointer, NiObject* apObject);

// src: PC_PDB_2019 0x14068b3b0
bool BSFaceGenUtils::BuildHeadNodeForNPC(const TESNPC* apNPC, NiPointer<BSFaceGenNiNode>& aspOutNodeSkinned, ModelHandle& arhFaceGenGeomHandle)
{
    char filename[260];
    bool bfoundHead = false;
    if (apNPC->GetFaceGenGeomFileName(filename) && TESModelDB::ExistsIn(filename))
    {
        bool berror = false;
        NiPointer<NiNode> pn;
        lambda_8fbaf7f885c1949773373430ed7e9b2c buildNode = { filename, pn, aspOutNodeSkinned, apNPC, bfoundHead, berror };
        bool bbuildNow = (apNPC->actorData.iActorBaseFlags >> 5) & 1;   // src: reasoned
        if (!bbuildNow)
        {
            char processedfilename[260];
            FormatTextBuffer(processedfilename, 260, "%s.p", filename);
            BSModelDB::NameContext ctx(processedfilename);
            BSResource::ID id(ctx.pName);
            BSResource::ErrorCode eResult = static_cast<BSResource::ErrorCode>(8);
            BSResource::ModelEntry* pEntry = DAT_1458cd0a0->kCache.Acquire(id, BSResource::REntryCache<BSResource::ModelCacheTraits>::NoOpFunctor);
            if (pEntry)
            {
                if (arhFaceGenGeomHandle.pEntry == pEntry)
                    arhFaceGenGeomHandle = 0;
                eResult = BSResource::EntryDBBaseUtil::RequestUserCreateAction(pEntry);
            }
            arhFaceGenGeomHandle = pEntry;
            if (eResult == BSResource::RC_OK
                || !FUN_1406913d0(DAT_1458cd0a0, arhFaceGenGeomHandle, lambda_2cbd58e2a8259cea535aa595cd425dc2(apNPC, aspOutNodeSkinned, pn, buildNode)))
            {
                pn = arhFaceGenGeomHandle.pEntry->data;
                if (pn->m_kChildren.m_usESize > 0)
                {
                    NiCloningProcess cloneData;
                    cloneData.kCloneMap.uiSize = 0;
                    cloneData.kCloneMap.uiFree = 0;
                    cloneData.kCloneMap.uiLastFree = 0;
                    cloneData.kCloneMap.pTerminator = (BSTScatterTableEntry<NiObject*, NiObject*, BSTScatterTableDefaultKVStorage>*)&DAT_1436d8ca8;
                    cloneData.kCloneMap.pTable = 0;
                    cloneData.kProcessMap.uiSize = 0;
                    cloneData.kProcessMap.uiFree = 0;
                    cloneData.kProcessMap.uiLastFree = 0;
                    cloneData.kProcessMap.pTerminator = (BSTScatterTableEntry<NiObject*, bool, BSTScatterTableDefaultKVStorage>*)&DAT_1436d8cac;
                    cloneData.kProcessMap.pTable = 0;
                    cloneData.eCopyType = DAT_145c08ea0;
                    cloneData.cAppendChar = DAT_1438488fc;
                    cloneData.kScale.x = cloneData.kScale.y = cloneData.kScale.z = 1.0f;
                    FUN_14067d3d0(&aspOutNodeSkinned, pn->Clone(cloneData));
                    bool bnoAnimation = (apNPC->actorData.iActorBaseFlags >> 20) & 1;   // src: reasoned
                    if (aspOutNodeSkinned && !bnoAnimation)
                    {
                        aspOutNodeSkinned->SetAnimationData(new BSFaceGenAnimationData);
                        aspOutNodeSkinned->usFlags |= 4;
                    }
                }
                bfoundHead = true;
            }
        }
        else
        {
            FUN_14068e6f0(&buildNode);
        }
    }
    return bfoundHead;
}
}   // namespace f4m_14068b3b0

// @f4 0x14068bc70
namespace f4m_14068bc70 {
// src: PC_PDB_2019 0x14068bc70

class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class NiRTTI;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRefCount() {
        uint32_t uiCount = _InterlockedDecrement(&uiRefCount);
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }

    long uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* apObject) {
        T* pOld = pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(T* apObject);

    T* pPtr;
};

class NiExtraData;
class BSGeometry;
class BSShaderMaterial;

class NiObjectNET : public NiRefObject {
public:
    bool AddExtraData(NiExtraData* apExtraData);
};

class BSShaderProperty : public NiRefObject {
public:
    void SetMaterial(BSShaderMaterial* apMaterial, bool abUnique);

    char pad10[0x48];
    BSShaderMaterial* pMaterial;
};

extern const NiRTTI DAT_146721908;

class NiAVObject : public NiObjectNET {
public:
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual BSGeometry* IsGeometry();
};

class BSGeometry : public NiAVObject {
public:
    char pad10[0x128];
    BSShaderProperty* pShaderProperty;
};

struct FffTriFileDataS;

struct BSFaceGenTriData {
    char pad00[0x10];
    char kData[0x48];
    void* pMorphs;
};

struct BSFaceGenMorphData {
    char pad00[0x20];
    BSFaceGenTriData* pTriData;
};

class BSFaceGenModelMeshData {
public:
    BSFaceGenModelMeshData();
    __forceinline void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }

    void* pVTable;
    uint64_t uiRefCount;
    NiPointer<BSGeometry> spGeometry;
    BSFaceGenMorphData* pMorphData;
    uint64_t unk20;
};

class BSFaceGenModel {
public:
    BSFaceGenModel();
    __forceinline void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }

    uint64_t unk00;
    uint64_t unk08;
    BSTSmartPointer<BSFaceGenModelMeshData> spMeshData;
    uint64_t unk18;
};

class BSFaceGenModelExtraData {
public:
    BSFaceGenModelExtraData(BSFaceGenModel* apModel);
    __forceinline void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
    operator NiExtraData*() { return (NiExtraData*)this; }

    char pad00[0x420];
};

class BSFaceGenBaseMorphExtraData {
public:
    BSFaceGenBaseMorphExtraData(BSGeometry* apGeometry, const FffTriFileDataS& arData);
    __forceinline void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
    operator NiExtraData*() { return (NiExtraData*)this; }

    char pad00[0x28];
};

class TESModel {
public:
    virtual ~TESModel();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual const char* GetModel() const;

    char pad08[0x28];
};

class TESModelTri : public TESModel {
};

class BGSHeadPart {
public:
    char pad00[0xc8];
    TESModelTri MorphsA[3];
};

class TESNPC {
public:
    bool GetFlag20() const { return (uiFlags70 >> 20) & 1; }

    char pad00[0x70];
    uint32_t uiFlags70;
};

namespace BSFaceGenUtils {
    void LoadFaceGenMorphData(BSFaceGenModelMeshData* apMeshData, const char* apFileName, bool abFlag);
    void PrepareHeadGeometry(const TESNPC* apNPC, NiAVObject* apHeadGeometry, const BGSHeadPart* apHeadPart);
}

void BSFaceGenUtils::PrepareHeadGeometry(const TESNPC* apNPC, NiAVObject* apHeadGeometry, const BGSHeadPart* apHeadPart)
{
    BSGeometry* pGeometry = apHeadGeometry->IsGeometry();
    if (pGeometry) {
        BSFaceGenModel* pModel = new BSFaceGenModel();
        BSFaceGenModelMeshData* pMeshData = new BSFaceGenModelMeshData();
        pMeshData->spGeometry = pGeometry;
        if (!apNPC->GetFlag20()) {
            const TESModelTri* pMorph = &apHeadPart->MorphsA[1];
            if (pMorph)
                LoadFaceGenMorphData(pMeshData, pMorph->GetModel(), false);
            if (pMeshData->pMorphData && pMeshData->pMorphData->pTriData && pMeshData->pMorphData->pTriData->pMorphs) {
                BSFaceGenBaseMorphExtraData* pExtra = new BSFaceGenBaseMorphExtraData(pMeshData->spGeometry, *(const FffTriFileDataS*)pMeshData->pMorphData->pTriData->kData);
                if (pExtra)
                    apHeadGeometry->AddExtraData(*pExtra);
            }
        }
        pModel->spMeshData = pMeshData;
        apHeadGeometry->AddExtraData(*new BSFaceGenModelExtraData(pModel));
        BSShaderProperty* pProperty = pGeometry->pShaderProperty;
        if (pProperty && pProperty->GetRTTI() == &DAT_146721908)
            pProperty->SetMaterial(pProperty->pMaterial, true);
    }
}
}   // namespace f4m_14068bc70

// @f4 0x14068bfc0
namespace f4m_14068bfc0 {
// src: PDB 1.10.155 (class layouts and virtual methods)
struct NiRTTI;
class NiNode;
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
class NiObjectGroup;
class NiControllerManager;
class NiTimeController;
class NiExtraDataContainer;
class NiUpdateData;
class PerformOpFunc;
class NiCollisionObject;
class NiAlphaProperty;
class NiProperty;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object) {
            const unsigned int count = _InterlockedDecrement(reinterpret_cast<long*>(&object->m_uiRefCount));
            if (count == 0)
                object->DeleteThis();
        }
    }

    T* m_pObject;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual const NiNode* IsNode() const;
    virtual NiNode* IsNode();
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
};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

struct NiPoint2 {
    float x, y;
};

struct NiPoint4 {
    float x, y, z, w;
};

class NiColorA {
public:
    float r, g, b, a;
};

class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound {
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject : public NiObjectNET {
public:
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class BSGeometry : public NiAVObject {
public:
    unsigned int UpdateShaderProperty();
    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
};

class BSTriShape : public BSGeometry {};
class NiNode : public NiAVObject {};
class BSFaceGenNiNode : public NiNode {};

class NiProperty : public NiObjectNET {
public:
    virtual int Type();
    virtual void Update(NiUpdateData&);
};

class NiShadeProperty : public NiProperty {
public:
    virtual bool SetupGeometry(BSGeometry*);
};

extern void* AllocateDefaultAlignedBytes(size_t size);
extern void FreeDefaultAlignedAllocation(void* memory);

template <class T, class Base>
class NiTFlags {
public:
    T Flags;
};

class NiAlphaProperty : public NiProperty {
public:
    enum {
        SRC_BLEND_MASK = 0x1e,
        SRC_BLEND_POS = 1,
        DEST_BLEND_MASK = 0x1e0,
        DEST_BLEND_POS = 5,
        TEST_ENABLE_MASK = 0x200
    };
    enum AlphaFunction {
        ALPHA_SRCALPHA = 6,
        ALPHA_INVSRCALPHA = 7
    };

    void SetSrcBlendMode(AlphaFunction mode)
    {
        SetField(mode, SRC_BLEND_MASK, SRC_BLEND_POS);
    }

    void SetDestBlendMode(AlphaFunction mode)
    {
        SetField(mode, DEST_BLEND_MASK, DEST_BLEND_POS);
    }

    void SetAlphaTesting(bool enabled)
    {
        if (enabled)
            m_uFlags.Flags |= TEST_ENABLE_MASK;
        else
            m_uFlags.Flags &= ~TEST_ENABLE_MASK;
    }

    void SetField(unsigned short value, unsigned short mask, unsigned short position)
    {
        m_uFlags.Flags = (m_uFlags.Flags & ~mask) | (value << position);
    }

    NiAlphaProperty();
    static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
    static void operator delete(void* memory) { FreeDefaultAlignedAllocation(memory); }
    NiTFlags<unsigned short, NiProperty> m_uFlags;
    unsigned char m_ucAlphaTestRef;
};

class BSEffectShaderData;
class BSShaderAccumulator;
class BSRenderPass;
class BSShaderMaterial;
class NiTexture;
class BSTextureSet;
class BSShaderProperty;

class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

class BSShaderMaterial : public BSIntrusiveRefCounted {
public:
    virtual ~BSShaderMaterial();
    virtual BSShaderMaterial* Create();
    virtual void CopyMembers(const BSShaderMaterial*);
    virtual unsigned int ComputeCRC32(unsigned int, bool);
    virtual BSShaderMaterial* GetDefault();
    virtual unsigned int GetFeature() const;

    NiPoint2 kTexCoordOffset[2];
    NiPoint2 kTexCoordScale[2];
    unsigned int uiHashKey;
    unsigned int uiUniqueCode;
};

class NiColor {
public:
    float r, g, b;
};

class BSLightingShaderMaterialBase : public BSShaderMaterial {
public:
    NiColor kSpecularColor;
    NiPointer<NiTexture> spDiffuseTexture;
    NiPointer<NiTexture> spNormalTexture;
    NiPointer<NiTexture> spRimSoftLightingTexture;
    NiPointer<NiTexture> spSmoothnessSpecMaskTexture;
    NiPointer<NiTexture> spLookupTexture;
    unsigned int eTextureClampMode;
    NiPointer<BSTextureSet> spTextureSet;
    float fMaterialAlpha;
    float fRefractionPower;
    float fSmoothness;
    float fSpecularColorScale;
    float fFresnelPower;
    float fWetnessControl_SpecScale;
    float fWetnessControl_SpecPowerScale;
    float fWetnessControl_SpecMin;
    float fWetnessControl_EnvMapScale;
    float fWetnessControl_FresnelPower;
    float fWetnessControl_Metalness;
    float fSubSurfaceLightRolloff;
    float fRimLightPower;
    float fBackLightPower;
    float fLookupScale;
    unsigned int LoadTextureSetLock;
};

class BSLightingShaderMaterialSkinTint : public BSLightingShaderMaterialBase {
public:
    NiColorA kTintColor;
};

class BSShaderProperty : public NiShadeProperty {
public:
    struct RenderPassArray {
        BSRenderPass* pPassList;
    };
    class ForEachVisitor;
    enum EShaderPropertyFlag {
        BSSP_FLAG_FACE = 10,
        BSSP_FLAG_ALPHA_TEST = 57
    };
    enum TextureTypeEnum {
        TEXTYPE_NORMAL = 1,
        TEXTYPE_SMOOTHSPEC = 7
    };

    virtual RenderPassArray* GetRenderPasses(BSGeometry*, unsigned int, BSShaderAccumulator*);
    virtual RenderPassArray* GetRenderPasses_ShadowMapOrMask(BSGeometry*, unsigned int, BSShaderAccumulator*);
    virtual RenderPassArray* GetRenderPasses_LocalMap(BSGeometry*, unsigned int, BSShaderAccumulator*);
    virtual BSRenderPass* CreateVatsMaskRenderPass(BSGeometry*);
    virtual unsigned short GetNumberofPasses(BSGeometry*);
    virtual BSRenderPass* GetRenderDepthPass(BSGeometry*);
    virtual bool CanMerge(const BSShaderProperty*);
    virtual void SetMaterialAlpha(float);
    virtual float QMaterialAlpha();
    virtual const BSFixedString& GetRootName();
    virtual int ForEachTexture(ForEachVisitor&);
    virtual int QShader();
    virtual void ClearUnusedMaterialValues();
    virtual BSShaderProperty* ClarifyShader(BSGeometry*, bool, bool);
    virtual NiTexture* GetBaseTexture();
    virtual RenderPassArray* GetWaterFogPassList(BSGeometry*);
    virtual bool AcceptsEffectData();
    virtual void PrecacheTextures();

    void SetFlag(unsigned int flag, bool enabled);
    float fAlpha;
    int iLastRenderPassState;
    uint64_t ulFlags;
    RenderPassArray kRenderPassList;
    RenderPassArray kDebugRenderPassList;
    BSFadeNode* pFadeNode;
    BSEffectShaderData* pEffectData;
    BSShaderMaterial* pMaterial;
};

class BSLightingShaderProperty : public BSShaderProperty {};
extern const NiRTTI DAT_146721908;

class TESForm;
class TESFileArray;
class TESConditionItem;
class BGSMaterialSwap;
class BGSTextureSet;
class BGSListForm;

namespace BSResource {
struct ID;
}

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm*);
    virtual void CopyComponent(BaseFormComponent*, TESForm*);
    virtual void CopyComponent(BaseFormComponent*);
};

class TESForm : public BaseFormComponent {
public:
    struct TESFileContainer {
        const TESFileArray* pArray;
    } SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESFullName : public BaseFormComponent {
public:
    const void* strFullName;
};

class TESModel : public BaseFormComponent {
public:
    virtual const char* GetModel() const;
    BSFixedString cModel;
    BSResource::ID* pTexturesA;
    BSResource::ID* pMaterialsA;
    unsigned int* pAddonsA;
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;
};

class BGSModelMaterialSwap : public TESModel {
public:
    BGSMaterialSwap* pSwapForm;
    float fColorRemappingIndex;
};

class TESModelTri : public TESModel {};

class TESCondition {
public:
    TESConditionItem* pHead;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BGSColorForm : public TESForm, public TESFullName {
public:
    enum { UseRemappingIndex = 1 << 1 };
    float fRemappingIndex;
    TESCondition Conditions;
    unsigned int uiFlags;
};

class BGSHeadPart : public TESForm, public TESFullName, public BGSModelMaterialSwap {
public:
    enum HeadPartType { HeadPartFace = 1 };
    enum {
        ClearFaceShaderFlag = 1 << 4,
        UseBodyTextureSet = 1 << 5
    };
    char cFlags;
    HeadPartType eType;
    BSTArray<BGSHeadPart*, BSTArrayHeapAllocator> ExtraParts;
    BGSTextureSet* pTextureSet;
    TESModel ChargenModel;
    TESModelTri MorphsA[3];
    BGSColorForm* pColorForm;
    BGSListForm* pValidRaces;
    TESCondition ChargenConditions;
    BSFixedString cFormEditorID;
};

class TESNPC;
class TESRace;
class TESObjectARMO;
class TESLevItem;
class BGSVoiceType;
class TESGlobal;
class TESPackage;
class BGSLocationRefType;
class BGSTerminal;
class TESClass;
class ContainerObject;
class DestructibleObjectData;
class BGSAttackDataMap;
class BGSKeyword;
class BGSTransform;
class BGSBodyPartData;
class BGSMaterialType;
class BGSArtObject;
class BGSSoundDescriptorForm;
class ActorValueInfo;
class TESObjectWEAP;
class TESQuest;
class BGSMovementType;
class BGSExplosion;
class BGSDebris;
class BGSImpactDataSet;
class BGSEquipSlot;
namespace BGSCharacterTint {
class Entry;
}

enum SEX { SEX_NONE = -1, SEX_MALE, SEX_FEMALE, SEX_COUNT };

struct NiNPShortPoint3 {
    short x, y, z;
};

namespace BGSMod {
namespace Template {
class Item;

class Items : public BaseFormComponent {
public:
    BSTArray<Item*, BSTArrayHeapAllocator> ItemA;
};
}
}

class BGSPreviewTransform : public BaseFormComponent {
public:
    BGSTransform* pTransform;
};

class BGSSoundTagComponent : public BaseFormComponent {};

class TESBoundObject : public TESForm {
public:
    struct BOUND_DATA {
        NiNPShortPoint3 BoundMin, BoundMax;
    } BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};

struct ACTOR_BASE_DATA {
    int iActorBaseFlags;
    short sXPValueOffset;
    unsigned short sLevel;
    unsigned short usCalcLevelMin;
    unsigned short usCalcLevelMax;
    unsigned short usBaseDisposition;
    unsigned short sTemplateUseFlags;
    short sBleedoutOverride;
};

struct FACTION_RANK;

class TESActorBaseData : public BaseFormComponent {
public:
    ACTOR_BASE_DATA actorData;
    int iChangeFlags;
    TESLevItem* pDeathItem;
    BGSVoiceType* pVoiceType;
    TESForm* pBaseTemplateForm;
    TESForm** ppTemplateFormA;
    TESGlobal* pLegendChance;
    TESForm* pLegendTemplate;
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionsA;
};

class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

class TESSpellList : public BaseFormComponent {
public:
    class SpellData;
    SpellData* pSpellData;
};

struct AIDATA_GAME {
    unsigned int cAggression : 2;
    unsigned int cConfidence : 3;
    unsigned int cEnergy : 8;
    unsigned int cMorality : 2;
    unsigned int cUnused : 3;
    unsigned int cAssistance : 2;
    unsigned int bAggroRadius : 1;
    unsigned short uiAggroRadius[3];
    unsigned int bNoSlowApproach : 1;
};

class TESAIForm : public BaseFormComponent {
public:
    AIDATA_GAME AIData;
    BSSimpleList<TESPackage*> AIPackList;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    DestructibleObjectData* pData;
};

class BGSSkinForm : public BaseFormComponent {
public:
    TESObjectARMO* pFormSkin;
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    BGSKeyword** pKeywordsA;
    unsigned int uiNumKeywords;
};

class BGSAttackDataForm : public BaseFormComponent {
public:
    NiPointer<BGSAttackDataMap> spAttackDataMap;
};

struct PerkRankData;

class BGSPerkRankArray : public BaseFormComponent {
public:
    PerkRankData* pPerksA;
    unsigned int uiPerkCount;
};

class BGSPropertySheet : public BaseFormComponent {
public:
    struct Property;
    BSTArray<Property, BSTArrayHeapAllocator>* pProperties;
};

class TESActorBase : public TESBoundObject, public TESActorBaseData, public TESContainer,
                     public TESSpellList, public TESAIForm, public TESFullName,
                     public ActorValueOwner, public BGSDestructibleObjectForm,
                     public BGSSkinForm, public BGSKeywordForm, public BGSAttackDataForm,
                     public BGSPerkRankArray, public BGSPropertySheet {};

class TESRaceForm : public BaseFormComponent {
public:
    TESRace* pFormRace;
};

class BGSOverridePackCollection : public BaseFormComponent {
public:
    BGSListForm* pSpectatorOverRidePackList;
    BGSListForm* pObserveCorpseOverRidePackList;
    BGSListForm* pGuardWarnOverRidePackList;
    BGSListForm* pEnterCombatOverRidePackList;
    BGSListForm* pFollowerCommandPackList;
    BGSListForm* pElevatorOverRidePackList;
};

class BGSForcedLocRefType : public BaseFormComponent {
public:
    BGSLocationRefType* pForcedType;
};

class BGSNativeTerminalForm : public BaseFormComponent {
public:
    BGSTerminal* pTerminal;
};

struct MenuOpenCloseEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <int Type>
struct BGSTypedKeywordValue;

template <int Type>
class BGSTypedKeywordValueArray {
public:
    BGSTypedKeywordValue<Type>* pArray;
    unsigned int uiSize;
};

class BGSAttachParentArray : public BaseFormComponent, public BGSTypedKeywordValueArray<2> {};

struct NPC_DATA {
    short sAutoCalcHealth;
    short sAutoCalcActionPoints;
    unsigned short usFarDistance;
    unsigned char cGearedUpWeapons;
};

class TESNPC : public TESActorBase, public TESRaceForm, public BGSOverridePackCollection,
               public BGSForcedLocRefType, public BGSNativeTerminalForm,
               public BSTEventSink<MenuOpenCloseEvent> {
public:
    struct HeadRelatedData {
        BGSColorForm* pHairColor;
        BGSColorForm* pFacialHairColor;
        BGSTextureSet* pFaceDetails;
    };

    SEX GetSex();
    const BGSColorForm* GetHairColor() const;
    BGSTextureSet* GetBodyTextureSet() const;
    void CalculateBodyTintColor(NiColorA&, BGSCharacterTint::Entry*, bool, bool);

    BGSAttachParentArray AttachParents;
    NPC_DATA data;
    TESClass* pCl;
    HeadRelatedData* pHeadRelatedData;
};

class TESDescription : public BaseFormComponent {
public:
    unsigned int uiFileOffset;
    unsigned int uiChunkOffset;
    unsigned int DescriptionText;
};

class BGSBipedObjectForm : public BaseFormComponent {
public:
    unsigned int iBipedObjectSlots;
};

class BGSPreloadable : public BaseFormComponent {};
class BGSTextureModel : public TESModel {};
class BGSBehaviorGraphModel : public TESModel {};

struct RACE_DATA {
    float fHeight[SEX_COUNT];
    NiPoint3 kWeight[SEX_COUNT];
    int iFlags;
    float fAccelerate;
    float fDecelerate;
    int eRaceSize;
    int eHeadObject;
    int eHairObject;
    int eBeardObject;
    float fInjuredHealthPercent;
    int eShieldObject;
    int eBodyObject;
    float fAimAngleTolerance;
    float fFlightRadius;
    float fAngleAccelerate;
    float fAngleTolerance;
    unsigned int uiFlags2;
    NiPoint3 MountOffset;
    NiPoint3 DismountOffset;
    NiPoint3 MountCameraOffset;
    int ePipboyObject;
    short sXPValue;
    BGSExplosion* pOnCrippleExplosion;
    BGSDebris* pOnCrippleGenericDebris;
    BGSImpactDataSet* pOnCrippleImpactDataSet;
    float fOnCrippleGenericDebrisScale;
    unsigned char cOnCrippleGenericDebrisCount;
    unsigned char cOnCrippleDecalCount;
    BGSExplosion* pDismemberExplosion;
    BGSDebris* pDismemberGenericDebris;
    BGSImpactDataSet* pDismemberImpactDataSet;
    float fDismemberGenericDebrisScale;
    unsigned char cDismemberGenericDebrisCount;
    unsigned char cDismemberDecalCount;
    BGSExplosion* pExplosion;
    BGSDebris* pExplosionGenericDebris;
    BGSImpactDataSet* pExplosionImpactDataSet;
    float fExplosionGenericDebrisScale;
    unsigned char cExplosionGenericDebrisCount;
    unsigned char cExplosionDecalCount;
    BGSExplosion* pSubsegmentExplosion;
    float fMaxPitch;
    float fMaxRoll;
    float fDefaultHeadHeight;
};

struct EquipSlotData;
struct BSFaceGenRaceSliderEntry;

class FaceGenRaceSliders {
    struct Table {
        struct Kernel {
            struct Traits {};
            struct HashPolicy {};
            Traits traits;
            HashPolicy hashPolicy;
            unsigned int uiSize;
            unsigned int uiFree;
            unsigned int uiLastFree;
            BSFaceGenRaceSliderEntry* pTerminator;
        } kernel;
        struct ScatterHeapAllocator {} allocator;
        BSFaceGenRaceSliderEntry* pTable;
    };
    struct Traits {};
    Traits traits;
    Table table;
};

class TESRace : public TESForm, public TESFullName, public TESDescription, public TESSpellList,
                public BGSSkinForm, public BGSBipedObjectForm, public BGSKeywordForm,
                public BGSAttackDataForm, public BGSPropertySheet, public BGSPreloadable {
public:
    struct FaceRelatedData {
        struct TintGroups;
        TintGroups* pTintingTemplate;
        BSTArray<BGSTextureSet*, BSTArrayHeapAllocator>* pFaceDetailsTextureSetsA;
        BGSTextureSet* pDefaultFaceDetailsTextureSet;
    };
    struct MOVEMENT_SPEED_OVERRIDE;

    TESModel pSkeletonModel[SEX_COUNT];
    TESModel pSkeletonChargenModel[SEX_COUNT];
    RACE_DATA Data;
    float fClampFaceGeoValue;
    float fClampFaceGeoValue2;
    BGSTextureModel pBodyTextureModels[SEX_COUNT];
    BGSBehaviorGraphModel pBehaviorGraph[SEX_COUNT];
    BSFixedString pRootBehaviorGraphName[SEX_COUNT];
    BSFixedString pBehaviorGraphProjectName[SEX_COUNT];
    BGSVoiceType* pDefaultVoiceType[SEX_COUNT];
    BGSBodyPartData* pBodyPartData;
    BGSSoundTagComponent SoundTagComponent;
    BGSAttachParentArray AttachParents;
    BSFixedString cFormEditorID;
    BGSMaterialType* pBloodImpactMaterial;
    BGSArtObject* pDismemberBlood;
    BGSTextureSet* pMeatCapTextureSet;
    BGSTextureSet* pMeatCollarTextureSet;
    BGSSoundDescriptorForm* pCorpseOpenSound;
    BGSSoundDescriptorForm* pCorpseCloseSound;
    BSFixedString cBipedObjectNameA[32];
    ActorValueInfo* pBipedObjectConditionA[32];
    BSTArray<EquipSlotData, BSTArrayHeapAllocator> EquipSlotArray;
    unsigned int uiValidEquipTypes;
    TESObjectWEAP* pUnarmedWeapon;
    TESRace* pMorphRace;
    TESRace* pArmorParentRace;
    TESQuest* pDialogueQuest;
    BSTArray<MOVEMENT_SPEED_OVERRIDE, BSTArrayHeapAllocator> SpeedOverrideA;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> pPhonemeTargetsA;
    FaceGenRaceSliders MorphSliders;
    BGSMovementType* pBaseMoveTypesA[4];
    FaceRelatedData* pFaceRelatedData[SEX_COUNT];
};

class BSFaceGenModel : public NiRefObject {};
class BSFaceGenPendingHeadData;

extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    void Deallocate(void*, bool);

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char*, unsigned int*);
};

namespace BSFaceGenUtils {
class FaceGenData : public BSIntrusiveRefCounted {
public:
    ~FaceGenData();
};
}

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* ptr)
    {
        if (ptr && _InterlockedDecrement(reinterpret_cast<long*>(&ptr->uiRefCount)) == 0) {
            ptr->~T();
            MemoryManager::GetSingleton()->Deallocate(ptr, false);
        }
    }
};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCountPolicy::Release(pPtr); }

    T* pPtr;
};

class BSFaceGenManager;
extern BSFaceGenManager* DAT_1458d0880;

template <class T>
class BSTSingletonSDMOpStaticBuffer {};

template <class T, class Operation>
class BSTSDMTraits {};

template <class Traits, class Operation>
class BSTSingletonSDMBase : public Traits, public Operation {};

template <class T, template <class> class Operation>
class BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Operation<T>>, Operation<T>> {};

class BSFaceGenManager : public BSTSingletonSDM<BSFaceGenManager, BSTSingletonSDMOpStaticBuffer> {
public:
    void GetFaceGenModel(const char*, const char*, NiPointer<BSFaceGenModel>&, bool, bool, bool, const char*);
    void OverrideHeadPartTextures(BGSTextureSet*, BSLightingShaderProperty*, unsigned int, bool);
    void QueueCustomizationTexturesForNPC(TESNPC*, NiAVObject*, bool, bool, BSFaceGenPendingHeadData*,
                                          const BSTSmartPointer<BSFaceGenUtils::FaceGenData,
                                                                BSTSmartPointerIntrusiveRefCount>&);
    bool bCustomFaceGenerationDisabled;
};

static_assert(sizeof(NiAlphaProperty) == 0x30, "NiAlphaProperty size");
static_assert(offsetof(BSGeometry, spProperties) == 0x130, "BSGeometry properties");
static_assert(offsetof(BSLightingShaderProperty, pMaterial) == 0x58, "BSLightingShaderProperty material");
static_assert(offsetof(BSLightingShaderMaterialBase, fLookupScale) == 0xb8, "Lookup scale");
static_assert(offsetof(BSLightingShaderMaterialSkinTint, kTintColor) == 0xc0, "Skin tint");
static_assert(sizeof(TESForm) == 0x20, "TESForm size");
static_assert(offsetof(TESModel, cModel) == 0x8, "TESModel string");
static_assert(offsetof(BGSHeadPart, cFlags) == 0x70, "Head part flags");
static_assert(offsetof(BGSHeadPart, MorphsA) == 0xc8, "Head part morphs");
static_assert(offsetof(BGSHeadPart, cFormEditorID) == 0x170, "Head part editor ID");
static_assert(offsetof(BGSColorForm, uiFlags) == 0x40, "Color flags");
static_assert(offsetof(TESNPC, actorData) == 0x70, "NPC actor data");
static_assert(offsetof(TESNPC, pFormRace) == 0x1b8, "NPC race");
static_assert(offsetof(TESNPC, pHeadRelatedData) == 0x248, "NPC face data");
static_assert(offsetof(TESRace, pFaceRelatedData) == 0x698, "Race face data");
static_assert(offsetof(BSFaceGenManager, bCustomFaceGenerationDisabled) == 1, "Custom face generation flag");

namespace BSFaceGenUtils {

// src: PC_PDB_2019 0x14068bfc0
void PrepareHeadPartForShaders(BSFaceGenNiNode* apNode, BGSHeadPart* apHeadPart,
                               TESNPC* apNPC, BSFaceGenPendingHeadData* apPendingHeadData)
{
    NiPointer<BSFaceGenModel> spmodelFG;
    if (!apHeadPart || !apHeadPart->cModel.QLength() || !apHeadPart->GetModel())
        return;

    BSFaceGenManager* manager = DAT_1458d0880;
    const char* morphModel = apHeadPart->MorphsA[1].GetModel();
    const char* model = apHeadPart->GetModel();
    manager->GetFaceGenModel(model, morphModel, spmodelFG, true, false, false, 0);
    if (!spmodelFG.m_pObject)
        return;

    NiAVObject* object = apNode->GetObjectByName(apHeadPart->cFormEditorID);
    if (!object)
        return;
    BSTriShape* geometry = object->IsTriShape();
    if (!geometry)
        return;
    NiProperty* property = geometry->spProperties[1].m_pObject;
    if (!property || property->GetRTTI() != &DAT_146721908)
        return;
    BSLightingShaderProperty* lighting = static_cast<BSLightingShaderProperty*>(property);

    BGSTextureSet* texture = 0;
    const bool isFace = apHeadPart->eType == BGSHeadPart::HeadPartFace;
    if (isFace && apNPC) {
        if (apNPC->pHeadRelatedData)
            texture = apNPC->pHeadRelatedData->pFaceDetails;
        if (!texture) {
            TESRace* race = apNPC->pFormRace;
            if (race) {
                TESRace::FaceRelatedData* faceData = race->pFaceRelatedData[apNPC->GetSex()];
                if (faceData)
                    texture = faceData->pDefaultFaceDetailsTextureSet;
                else
                    texture = 0;
            } else {
                texture = 0;
            }
        }
        if ((static_cast<unsigned int>(apNPC->actorData.iActorBaseFlags) >> 24) & 1u) {
            lighting->SetFlag(BSShaderProperty::BSSP_FLAG_ALPHA_TEST, true);
            NiAlphaProperty* alpha = new NiAlphaProperty;
            alpha->SetAlphaTesting(true);
            alpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
            alpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
            geometry->AttachProperty(alpha);
            geometry->UpdateShaderProperty();
        }
    }
    if ((static_cast<uint8_t>(static_cast<uint32_t>(apHeadPart->cFlags) >> 5) & 1) && apNPC)
        texture = apNPC->GetBodyTextureSet();
    if (!texture)
        texture = apHeadPart->pTextureSet;

    BSLightingShaderMaterialBase* material = static_cast<BSLightingShaderMaterialBase*>(lighting->pMaterial);
    unsigned int feature = 0;
    if (material)
        feature = material->GetFeature();
    const BGSColorForm* hairColor = apHeadPart->pColorForm;
    if (!hairColor && apNPC)
        hairColor = apNPC->GetHairColor();
    if (hairColor && (hairColor->uiFlags & BGSColorForm::UseRemappingIndex) > 0) {
        if (material)
            material->fLookupScale = hairColor->fRemappingIndex;
        geometry->UpdateShaderProperty();
    }

    enum { FaceMaterial = 4, SkinTintMaterial = 5 };
    switch (feature) {
    case FaceMaterial:
        if (isFace) {
            if (!DAT_1458d0880->bCustomFaceGenerationDisabled) {
                DAT_1458d0880->QueueCustomizationTexturesForNPC(
                    apNPC, geometry, false, true, apPendingHeadData,
                    BSTSmartPointer<FaceGenData, BSTSmartPointerIntrusiveRefCount>());
            } else {
                const unsigned int allTextureSlots = 0xffffffffu;
                DAT_1458d0880->OverrideHeadPartTextures(texture, lighting, allTextureSlots, false);
            }
        } else if (static_cast<uint8_t>(static_cast<uint32_t>(apHeadPart->cFlags) >> 4) & 1) {
            lighting->SetFlag(BSShaderProperty::BSSP_FLAG_FACE, false);
        }
        break;
    case SkinTintMaterial:
        if (apNPC) {
            NiColorA& tint = static_cast<BSLightingShaderMaterialSkinTint*>(lighting->pMaterial)->kTintColor;
            apNPC->CalculateBodyTintColor(tint, 0, false, false);
        }
        if (texture) {
            DAT_1458d0880->OverrideHeadPartTextures(texture, lighting, BSShaderProperty::TEXTYPE_NORMAL, false);
            DAT_1458d0880->OverrideHeadPartTextures(texture, lighting, BSShaderProperty::TEXTYPE_SMOOTHSPEC, false);
        }
        geometry->UpdateShaderProperty();
        break;
    }
    lighting->PrecacheTextures();
}

}
}   // namespace f4m_14068bfc0
