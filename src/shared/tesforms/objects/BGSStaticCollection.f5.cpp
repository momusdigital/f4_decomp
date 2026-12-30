// Functions of shared/tesforms/objects/BGSStaticCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <math.h>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <DirectXMath.h>
#include "NiPointer.h"
#include "hknpCollisionTypes.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/NiExtraDataContainer.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/NiTimeController.h"
#include "enums/BSContainer.h"

// @f4 0x1402fdd10  shared/tesforms/objects/BGSStaticCollection.cpp:367
namespace ns_BGSStaticCollection_CreateClone {
class NiRTTI;
class NiCloningProcess;

// src: PC_PDB_2019 (NiObject: GetRTTI is the third virtual; Clone is a public non-virtual member, 0x141b94be0)
class NiObject : public NiRefObject
{
public:
	virtual const NiRTTI* GetRTTI() const;   // +0x10

	NiObject* Clone(NiCloningProcess& arCloning);
};

class NiObjectNET : public NiObject
{
public:
	uint8_t pad10[0x30 - 0x10];
};

// Only the local transform's scale (+0x6c) is used here.
class NiAVObject : public NiObjectNET
{
public:
	uint8_t pad30[0x6c - 0x30];
	float fLocalScale;   // 6c: m_kLocal.m_fScale
};

class NiNode : public NiAVObject
{
};


// Only the scale (+0x68) is used here.
class NiCloningProcess
{
public:
	uint8_t pad00[0x68];
	float fScale;   // 68
	uint8_t pad6c[0x70 - 0x6c];
};

class BSCloningProcess : public NiCloningProcess
{
public:
	uint8_t pad70[0x78 - 0x70];
};

namespace BSModelDB
{
	struct DBTraits;
}

namespace BSResource
{
	struct EntryBase
	{
		void* pVTable;
		uint32_t uiCtrl;
		volatile long iRefCount;
	};

	// src: RTTI (a base of EntryDBBase)
	struct EntryDBBaseUtil
	{
		static bool ReleaseEntryAction(EntryBase* apEntry);
	};

	template <class T_DBTraits, class T_EntryDB>
	struct EntryDBTraits
	{
		struct CArgs
		{
		};
	};

	template <class T, class T_CArgs>
	class Entry : public EntryBase
	{
	public:
		uint8_t pad10[0x20 - 0x10];
		T data;   // 20
	};

	template <class T_Entry>
	class EntryQueue
	{
	public:
		void Push(T_Entry* apEntry);

		uint32_t uiLock;
		T_Entry* pHead;
		T_Entry** ppTail;
	};

	// N rotating queues; an entry pushed with offset k lands k buckets after the current one.
	template <class T_Entry, uint32_t N>
	class EntryBucketQueue
	{
	public:
		void Push(T_Entry* apEntry, uint32_t auiOffset)
		{
			unsigned __int64 uiBucket = auiOffset + uiCurrentBucket;
			Buckets[uiBucket % N].Push(apEntry);
		}

		EntryQueue<T_Entry> Buckets[N];
		volatile uint32_t uiCurrentBucket;
	};

	template <class T_DBTraits>
	class EntryDB;

	template <class T_Entry, class T_EntryDB>
	class RHandleType;

	typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;

	template <class T_Traits>
	struct EntryDBBase : public EntryDBBaseUtil
	{
		// An entry whose last handle went away waits a full turn of the release queue.
		void Release(ModelEntry* apEntry)
		{
			if (ReleaseEntryAction(apEntry))
			{
				ReleaseQueue.Push(apEntry, 511);
			}
		}

		uint8_t pad0[0x88600];
		EntryBucketQueue<ModelEntry, 512> ReleaseQueue;
	};

	// src: RTTI (the first base of EntryDB)
	class IEntryDB
	{
	public:
		uint8_t pad0[0x100];
	};

	template <class T_DBTraits>
	class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<T_DBTraits, EntryDB<T_DBTraits> > >
	{
	public:
		static EntryDB* QInstance();
	};
}

// BSResource::EntryDB<BSModelDB::DBTraits>::pinstanceS
extern BSResource::EntryDB<BSModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSModelDB;

namespace BSResource
{
	template <class T_DBTraits>
	EntryDB<T_DBTraits>* EntryDB<T_DBTraits>::QInstance()
	{
		return BSTSingletonSDMBase_pinstanceS_BSModelDB;
	}

	template <class T_Entry, class T_EntryDB>
	class RHandleType
	{
	public:
		RHandleType() : pEntry(0) {}
		RHandleType(const RHandleType& arOther)
		{
			if (arOther.pEntry)
			{
				_InterlockedIncrement(&arOther.pEntry->iRefCount);
			}
			pEntry = arOther.pEntry;
		}
		explicit RHandleType(T_Entry* apEntry)
		{
			if (apEntry)
			{
				_InterlockedIncrement(&apEntry->iRefCount);
			}
			pEntry = apEntry;
		}
		~RHandleType()
		{
			Release(pEntry);
		}

		// Takes a reference to arOther's entry; whichever reference is no longer held is released.
		// __forceinline (project rules allow it): the game inlines it; plain inline is not taken here.
		__forceinline RHandleType& operator=(const RHandleType& arOther)
		{
			T_Entry* pNew = arOther.pEntry;
			if (pNew)
			{
				_InterlockedIncrement(&pNew->iRefCount);
			}
			T_Entry* pOld = pEntry;
			if (arOther.pEntry != pOld)
			{
				pEntry = arOther.pEntry;
				Release(pOld);
			}
			else
			{
				Release(arOther.pEntry);
			}
			return *this;
		}

		T_Entry* pEntry;

	private:
		static void Release(T_Entry* apEntry)
		{
			if (apEntry)
			{
				T_EntryDB::QInstance()->Release(apEntry);
			}
		}
	};
}

namespace BSModelDB
{
	typedef BSResource::RHandleType<BSResource::ModelEntry, BSResource::EntryDB<DBTraits> > HandleType;
}

extern const NiRTTI BGSStaticCollection_RootFacade_ms_RTTI;   // RTTI of the node type that keeps its model handle at +0x1c8

// The cloned root's type when it keeps a reference to its model (layout reasoned: handle at +0x1c8).
class ModelNode : public NiNode
{
public:
	uint8_t pad70[0x1c8 - 0x70];
	BSModelDB::HandleType hModel;   // 1c8
};

class TESBoundObject
{
public:
	uint8_t pad00[0x68];
};


class BGSStaticCollection : public TESBoundObject, public BGSModelMaterialSwap
{
public:
	void CreateClone(NiPointer<NiAVObject>& arOutObject, BSCloningProcess& aProcess, bool abMergeShapes, bool abLOD);

protected:
	// __declspec(noalias) (project rules allow it): the game reloads hmodel from its stack slot after calls
	// instead of keeping a callee-saved copy.
	__declspec(noalias) bool GetOrCreateBaseModel(BSModelDB::HandleType& aHandle, bool abMergeShapes, bool abLOD) const;

public:
	void* pDataMap;   // a8
};

// src: PC_PDB_2019 0x1402fdd10
void BGSStaticCollection::CreateClone(NiPointer<NiAVObject>& arOutObject, BSCloningProcess& aProcess, bool abMergeShapes, bool abLOD)
{
	BSModelDB::HandleType hmodel;
	GetOrCreateBaseModel(hmodel, abMergeShapes, abLOD);

	NiAVObject* pClone = 0;
	NiNode* pBase = hmodel.pEntry->data;
	if (pBase)
	{
		pClone = static_cast<NiAVObject*>(pBase->Clone(aProcess));
		if (pClone)
		{
			pClone->fLocalScale = fabsf(aProcess.fScale);
			if (pClone->GetRTTI() == &BGSStaticCollection_RootFacade_ms_RTTI)
			{
				ModelNode* pNode = static_cast<ModelNode*>(pClone);
				pNode->hModel = hmodel;
			}
		}
	}
	arOutObject = pClone;
}
}   // namespace ns_BGSStaticCollection_CreateClone

// @f4 0x1402ff8e0  shared/tesforms/objects/BGSStaticCollection.cpp:635
namespace ns_BGSStaticCollection_lambda_0b16fda2_operator_call {
extern bool bMergeSCOLHavokShapes_uValue_str;

enum COL_LAYER
{
};

namespace BSContainer
{
    enum ForEachResult
    {
        FOR_EACH_STOP,
        FOR_EACH_CONTINUE
    };
}

namespace BSVisit
{
    enum BSVisitControl
    {
        BS_VISIT_CONTINUE,
        BS_VISIT_STOP
    };
}

// hkString::memCmp; the game has it as a static class member, the shared Havok header as a namespace function.
int hkString_memCmp(const void* apBuf1, const void* apBuf2, int aiSize);

// Havok 2014.1 physics material.

class hknpSurfaceVelocity;
class hknpMaterial
{
public:
    hknpMaterial();

    bool operator==(const hknpMaterial& other) const
    {
        return (m_name == other.m_name) &&
            (hkString_memCmp(&m_isExclusive, &other.m_isExclusive, sizeof(hknpMaterial) - sizeof(hkStringPtr)) == 0);
    }

    hkStringPtr m_name;                                  // 0x00
    hkUint32 m_isExclusive;                              // 0x08
    hkInt32 m_flags;                                     // 0x0C
    hkUint8 m_triggerType;                               // 0x10
    hkUint8 m_triggerManifoldTolerance;                  // 0x11
    hkHalf m_dynamicFriction;                            // 0x12
    hkHalf m_staticFriction;                             // 0x14
    hkHalf m_restitution;                                // 0x16
    hkUint8 m_frictionCombinePolicy;                     // 0x18
    hkUint8 m_restitutionCombinePolicy;                  // 0x19
    hkHalf m_weldingTolerance;                           // 0x1A
    hkReal m_maxContactImpulse;                          // 0x1C
    hkReal m_fractionOfClippedImpulseToApply;            // 0x20
    hkUint8 m_massChangerCategory;                       // 0x24
    hkHalf m_massChangerHeavyObjectFactor;               // 0x26
    hkHalf m_softContactForceFactor;                     // 0x28
    hkHalf m_softContactDampFactor;                      // 0x2A
    hkUint8 m_softContactSeperationVelocity;             // 0x2C
    hknpSurfaceVelocity* m_surfaceVelocity;                             // 0x30
    hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;   // 0x38
    hkUint64 m_userData;                                 // 0x40
};

class hknpShape;
struct hknpBodyCinfo
{
    hknpShape* m_shape;               // 0x00
    hkUint32 m_reservedBodyId;   // 0x08
    hkUint32 m_motionId;         // 0x0C
    hkUint8 m_qualityId;         // 0x10
    hkUint16 m_materialId;       // 0x12
};

class bhkPhysicsSystem
{
public:
    unsigned int GetNumMotionCinfo() const;
};

const hknpBodyCinfo* bhkPhysicsSystem_GetBodyCinfo(bhkPhysicsSystem* apSystem, unsigned int auiIndex);         // body info by index
const hknpMaterial* bhkPhysicsSystem_GetMaterialCinfo(bhkPhysicsSystem* apSystem, unsigned short ausMaterialId);   // material by id

class CFilter
{
public:
    unsigned int filter;   // the low 7 bits hold the collision layer
};


class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& arPoint)
    {
        Set(arPoint.x, arPoint.y, arPoint.z, arPoint.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
    union
    {
        struct
        {
            float x, y, z, w;
        };
        __m128 m128;
    };
};

class NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& arMat)
    {
        for (int i = 0; i < 3; ++i)
            m_pEntry[i] = arMat.m_pEntry[i];
        return *this;
    }
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;      // 0x00
    NiPoint3 m_Translate;    // 0x30
    float m_fScale;          // 0x3C
};

class NiAVObject;

class NiCollisionObject : public NiRefObject
{
public:
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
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
    virtual void SetSceneObject(NiAVObject* apSceneObject);   // slot 40 (+0x140)

    NiAVObject* GetSceneObject() const { return m_pkSceneObject; }

    NiAVObject* m_pkSceneObject;   // 0x10
};

class NiTimeController;
class NiAVObject : public NiRefObject
{
public:
    void SetCollisionObject(NiCollisionObject* apCollisionObject)
    {
        m_spCollisionObject = apCollisionObject;
        if (m_spCollisionObject && m_spCollisionObject->GetSceneObject() != this)
            m_spCollisionObject->SetSceneObject(this);
    }

    void* m_kName;                                   // 0x10
    NiTimeController* m_spControllers;                           // 0x18
    NiExtraDataContainer* m_pExtra;                                  // 0x20
    NiAVObject* m_pkParent;                          // 0x28
    NiTransform m_kLocal;                            // 0x30
    NiTransform m_kWorld;                            // 0x70
    float m_kWorldBound[4];                          // 0xB0
    NiTransform m_kPreviousWorld;                    // 0xC0
    NiPointer<NiCollisionObject> m_spCollisionObject;   // 0x100
    hkUint64 m_uFlags;                               // 0x108
    hkUint64 m_uiUserData;                           // 0x110
    float m_fFadeAmount;                             // 0x118
};

class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int auiChildArraySize);
    void* m_kChildrenVtbl;        // 0x120
    void* m_kChildrenBase;        // 0x128
    hkUint16 m_usMaxSize;         // 0x130
    hkUint16 m_usSize;            // 0x132
    hkUint16 m_usESize;           // 0x134
    hkUint16 m_usGrowBy;          // 0x136
    hkUint32 m_uiDirtyState;      // 0x138
    float m_fMeshLODFadeAmount;   // 0x13C
};

class bhkNPCollisionObject : public NiCollisionObject
{
public:
    bool IsBodyStatic() const;
    bool IsTrigger() const;
    CFilter GetCollisionFilterInfo() const;

    unsigned int m_uiFlags;                    // 0x18
    NiPointer<bhkPhysicsSystem> spSystem;      // 0x20
    unsigned int uiSystemBodyIdx;              // 0x28
};

class ScrapHeap;

template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T Items[N];
        Page* pNext;
    };

    unsigned int Add(const T& arItem)
    {
        new (Reserve()) T(arItem);
        return uiSize - 1;
    }

    Page* pHead;          // 0x08
    Page** ppTail;        // 0x10
    Page* pCurr;          // 0x18
    Page* pAvail;         // 0x20
    T* pCurrAddPos;       // 0x28
    T* pBegin;            // 0x30
    unsigned int uiSize;  // 0x38

private:
    void* Reserve();
};

class lambda_0b16fda26ca05d3ba1c840cc36a7c1e8
{
public:
    BSVisit::BSVisitControl operator()(bhkNPCollisionObject* apColObj) const;

    bool& bMergeStatics;
    BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>& NodeA;
    BSTObjectArena<bhkNPCollisionObject*, BSTObjectArenaScrapAlloc, 32>& StaticColObjA;
    BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>& LayerA;
};

// src: PC_PDB_2019 0x1402ff8e0
BSVisit::BSVisitControl lambda_0b16fda26ca05d3ba1c840cc36a7c1e8::operator()(bhkNPCollisionObject* apColObj) const
{
    if (apColObj)
    {
        const hknpBodyCinfo* pBodyInfo = bhkPhysicsSystem_GetBodyCinfo(apColObj->spSystem, apColObj->uiSystemBodyIdx);
        hknpMaterial defaultPhysicsStaticMaterial;
        defaultPhysicsStaticMaterial.m_restitution.setReal<true>(0.4f);
        if (bMergeSCOLHavokShapes_uValue_str && bMergeStatics && apColObj->IsBodyStatic() && !apColObj->IsTrigger() &&
            !apColObj->spSystem->GetNumMotionCinfo() &&
            defaultPhysicsStaticMaterial == *bhkPhysicsSystem_GetMaterialCinfo(apColObj->spSystem, pBodyInfo->m_materialId))
        {
            StaticColObjA.Add(apColObj);
            CFilter colInfo = apColObj->GetCollisionFilterInfo();
            bool bFound = false;
            BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::Page* pPage = LayerA.pHead;
            COL_LAYER* pPos = LayerA.pBegin;
            COL_LAYER* pPageEnd = pPage->Items + 32;
            BSContainer::ForEachResult eResult = BSContainer::FOR_EACH_CONTINUE;
            for (unsigned int uiCount = LayerA.uiSize; uiCount; )
            {
                --uiCount;
                if (eResult != BSContainer::FOR_EACH_CONTINUE)
                    break;
                if (*pPos == static_cast<COL_LAYER>(colInfo.filter & 0x7F))
                {
                    bFound = true;
                    eResult = BSContainer::FOR_EACH_STOP;
                }
                else
                {
                    eResult = BSContainer::FOR_EACH_CONTINUE;
                }
                if (++pPos >= pPageEnd)
                {
                    pPage = pPage->pNext;
                    if (pPage)
                    {
                        pPos = pPage->Items;
                        pPageEnd = pPage->Items + 32;
                    }
                }
            }
            if (!bFound)
                LayerA.Add(static_cast<COL_LAYER>(colInfo.filter & 0x7F));
        }
        else
        {
            NiPointer<bhkNPCollisionObject> spColObj(apColObj);
            NiAVObject* pSceneObject = apColObj->GetSceneObject();
            pSceneObject->SetCollisionObject(0);
            NiPointer<NiNode> spNode(new (MemoryManager::Instance().Allocate(sizeof(NiNode), 16, true)) NiNode(0));
            spNode->SetCollisionObject(apColObj);
            spNode->m_kLocal.m_Translate = pSceneObject->m_kWorld.m_Translate;
            spNode->m_kLocal.m_Rotate = pSceneObject->m_kWorld.m_Rotate;
            spNode->m_kLocal.m_fScale = fabsf(pSceneObject->m_kWorld.m_fScale);
            NodeA.Add(spNode);
        }
    }
    return BSVisit::BS_VISIT_CONTINUE;
}
}   // namespace ns_BGSStaticCollection_lambda_0b16fda2_operator_call

// @f4 0x1402ffd80  shared/tesforms/objects/BGSStaticCollection.cpp:717
namespace ns_BGSStaticCollection_lambda_2e21cd35_operator_call {
// src: PC_PDB_2019 0x1402ffd80

extern const DirectX::XMVECTORF32 vBS2HkScaleSC_BGSStaticCollection;


class hkLocalFrame;
struct hknpBodyCinfo {
    hknpBodyCinfo();
    hknpBodyCinfo& operator=(const hknpBodyCinfo& arOther);

    const hknpShape* m_shape;
    unsigned int m_reservedBodyId;
    unsigned int m_motionId;
    unsigned char m_qualityId;
    unsigned short m_materialId;
    unsigned int m_collisionFilterInfo;
    int m_flags;
    float m_collisionLookAheadDistance;
    const char* m_name;
    unsigned __int64 m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    unsigned char m_spuFlags;
    hkLocalFrame* m_localFrame;
};


class NiAVObject;

class NiCollisionObject : public NiRefObject {
public:
    virtual void GetRTTI(); virtual void vf03(); virtual void vf04(); virtual void IsSwitchNode(); virtual void IsFadeNode();
    virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape();
    virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight(); virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone();
    virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize();
    virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void SetSceneObject(NiAVObject* apSceneObject);   // +0x140

    NiAVObject* m_pSceneObject;   // 10
};

class bhkPhysicsSystem {
public:
    const hknpBodyCinfo* bhkPhysicsSystem_GetBodyCinfo(unsigned int auiIndex);
};

class bhkNPCollisionObject : public NiCollisionObject {
public:
    const hknpShape* GetShape() const;

    unsigned short usFlags;              // 18
    bhkPhysicsSystem* spSystem;         // 20
    unsigned int uiSystemBodyIdx;       // 28
};

namespace bhkUtilFunctions {
bool CanAddToCombinedShape(const hknpShape* apShape);
}

struct NiPoint4 {
    void Set(float ax, float ay, float az, float aw) { x = ax; y = ay; z = az; w = aw; }
    NiPoint4& operator=(const NiPoint4& o) { Set(o.x, o.y, o.z, o.w); return *this; }
    float x;
    float y;
    float z;
    float w;
};

struct NiMatrix3 {
    NiPoint4 entry[3];
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiAVObject : public NiRefObject {
public:
    __forceinline void SetCollisionObject(NiCollisionObject* apObject)
    {
        m_spCollisionObject = apObject;
        if (m_spCollisionObject && m_spCollisionObject->m_pSceneObject != this)
            m_spCollisionObject->SetSceneObject(this);
    }

    NiAVObject* m_pParent;              // 10
    NiTimeController* m_spControllers_m_pObject;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
    NiTransform m_kLocal;               // 30
    NiTransform m_kWorld;               // 70
    NiTransform m_kPreviousWorld;       // b0
    void* unkf0;
    void* unkf8;
    NiPointer<NiCollisionObject> m_spCollisionObject;   // 100
    void* m_uFlags_Flags;
    void* uiUserData;
    void* unk118;
};

class NiNode : public NiAVObject {
public:
    NiNode(unsigned int auiChildArraySize);
    void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0x10, true); }
    void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, true); }

    void* unk120;
    void* m_kChildren_m_pBase;
    void* unk130;
    void* unk138;
};

template <class T>
class BSTObjectArenaStub {
public:
    void* BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Reserve();
};

struct CombineLambda {
    hkArray<hknpBodyCinfo>* pBodies;
    BSTObjectArenaStub<NiPointer<NiNode> >* pNodes;
    int BGSStaticCollection_lambda_2e21cd35_operator_call(bhkNPCollisionObject* apColObj);
};

int CombineLambda::BGSStaticCollection_lambda_2e21cd35_operator_call(bhkNPCollisionObject* apColObj)
{
    NiPointer<bhkNPCollisionObject> spColObj(apColObj);
    if (bhkUtilFunctions::CanAddToCombinedShape(apColObj->GetShape())) {
        hknpBodyCinfo& kCinfo = pBodies->expandOne();
        kCinfo = *apColObj->spSystem->bhkPhysicsSystem_GetBodyCinfo(apColObj->uiSystemBodyIdx);
        const NiTransform& kWorld = apColObj->m_pSceneObject->m_kWorld;
        hkTransformf bodyTransfWS;
        bodyTransfWS.getRotation().getColumn<0>().m_quad = _mm_and_ps(*reinterpret_cast<const __m128*>(&kWorld.m_Rotate.entry[0]), DirectX::g_XMMask3);
        bodyTransfWS.getRotation().getColumn<1>().m_quad = _mm_and_ps(*reinterpret_cast<const __m128*>(&kWorld.m_Rotate.entry[1]), DirectX::g_XMMask3);
        bodyTransfWS.getRotation().getColumn<2>().m_quad = _mm_and_ps(*reinterpret_cast<const __m128*>(&kWorld.m_Rotate.entry[2]), DirectX::g_XMMask3);
        bodyTransfWS.getTranslation().m_quad = DirectX::XMVectorOrInt(_mm_mul_ps(*reinterpret_cast<const __m128*>(&kWorld.m_Translate), vBS2HkScaleSC_BGSStaticCollection), DirectX::g_XMIdentityR3);
        kCinfo.m_position = bodyTransfWS.getTranslation();
        kCinfo.m_orientation.set(bodyTransfWS.getRotation());
        kCinfo.m_shape->addReference();
    } else {
        NiAVObject* pSceneObject = apColObj->m_pSceneObject;
        const NiTransform& kWorld = pSceneObject->m_kWorld;
        pSceneObject->SetCollisionObject(0);
        NiPointer<NiNode> spNode = new NiNode(0);
        spNode->SetCollisionObject(apColObj);
        spNode->m_kLocal.m_Translate = kWorld.m_Translate;
        spNode->m_kLocal.m_Rotate = kWorld.m_Rotate;
        spNode->m_kLocal.m_fScale = fabsf(kWorld.m_fScale);
        new (pNodes->BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Reserve()) NiPointer<NiNode>(spNode);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSStaticCollection_lambda_2e21cd35_operator_call
