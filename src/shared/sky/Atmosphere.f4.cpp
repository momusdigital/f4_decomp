// Functions of shared/sky/Atmosphere in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "types/BSFogProperty.h"

// @f4 0x140644a50  shared/sky/Atmosphere.cpp:86
namespace ns_Atmosphere_Init {
// src: PC_PDB_2019 0x140644a50
// Atmosphere::Init (Shared/Sky/Atmosphere.cpp)
//
// Sets up the sky object, loads the atmosphere model and attaches its first
// geometry under the sky root, then takes the fog property and hands it to the
// shader manager.

class NiNode;
class NiAVObject;

struct NiRTTI
{
    const char*  pName;       // 0x00
    const NiRTTI* pBaseRTTI;  // 0x08
};

extern const NiRTTI BSTriShape_ms_RTTI;   // run-time type the model itself must have when it is not a node

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;   // slot 2
    virtual void Unk03();
    virtual NiNode* IsNode();                // slot 4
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
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // slot 58

    // The object itself when it is of, or derives from, the given type; else null.
    static NiObject* DynamicCast(const NiRTTI* apRTTI, NiObject* apObject)
    {
        for (const NiRTTI* pRTTI = apObject->GetRTTI(); pRTTI; pRTTI = pRTTI->pBaseRTTI)
        {
            if (pRTTI == apRTTI)
                return apObject;
        }
        return 0;
    }
};

class NiAVObject : public NiObject
{
public:
    unsigned char    pad_010[0xf8];
    unsigned __int64 uiFlags;       // 0x108
    unsigned char    pad_110[0x10];
};

class NiNode : public NiAVObject
{
public:
    unsigned int GetChildCount() const { return usChildCount; }
    NiAVObject* GetAt(unsigned int auiIndex) const { return ppChildren[auiIndex]; }

    // m_kChildren (NiTObjectArray<NiPointer<NiAVObject>>), 0x120
    void*          pChildrenVtbl;   // 0x120
    NiAVObject**   ppChildren;      // 0x128
    unsigned short usChildMax;      // 0x130
    unsigned short usChildCount;    // 0x132
};


template <class T>
class NiPointer
{
public:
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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;   // 0x0
};

namespace BSResource
{
    struct EntryBase
    {
        unsigned char pad_00[0x20];
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };
}

// One of the queues the model database parks released entries in.
struct ModelEntryQueue
{
    void* pHead;   // 0x00
    void* pTail;   // 0x08
    void* pLock;   // 0x10
};

void BSResource_EntryQueue_Push_NiNode(ModelEntryQueue* apQueue, BSResource::EntryBase* apEntry);   // BSResource::EntryQueue<...>::Push

// The database's ring of release queues and the index of the one in use.
struct ModelEntryQueueRing
{
    enum { QUEUE_COUNT = 512 };

    // A released entry goes on the queue before the current one.
    void PushReleased(BSResource::EntryBase* apEntry)
    {
        // Q14: the un-wrapped index is given a second use (the range hint), which
        // keeps the add and the wrap as two separate steps.
        unsigned __int64 uiIndex = uiCurrentQueue + (QUEUE_COUNT - 1);   // a 64-bit index
        __assume(uiIndex < 2 * QUEUE_COUNT);
        BSResource_EntryQueue_Push_NiNode(&aQueues[uiIndex % QUEUE_COUNT], apEntry);
    }

    ModelEntryQueue aQueues[QUEUE_COUNT];   // 0x0000
    unsigned int    uiCurrentQueue;         // 0x3000
};

// BSResource::EntryDB<BSModelDB::DBTraits>, as far as this function uses it.
struct ModelEntryDB
{
    unsigned char       pad_00000[0x88700];
    ModelEntryQueueRing kReleaseQueues;     // 0x88700
};

extern ModelEntryDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;   // BSResource::EntryDB<BSModelDB::DBTraits> instance pointer

// BSResource::RHandleType<Entry<NiPointer<NiNode>>, EntryDB<BSModelDB::DBTraits>>:
// a counted reference to a model database entry.
class ModelHandle
{
public:
    ModelHandle() : pEntry(0) {}

    ~ModelHandle()
    {
        BSResource::EntryBase* pOld = pEntry;
        if (pOld)
            Release(pOld);
    }

    static void Release(BSResource::EntryBase* apEntry)
    {
        ModelEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(apEntry))
            pDB->kReleaseQueues.PushReleased(apEntry);
    }

    BSResource::EntryBase* pEntry;   // 0x0
};

struct ModelEntry : BSResource::EntryBase
{
    NiNode* pData;   // 0x20
};

namespace BSModelDB
{
    struct ArgsType
    {
        ArgsType() : pUnknown00(0), b0(true), b1(false), b2(true), b3(true), b4(false), b5(true) {}

        void*         pUnknown00;   // 0x00
        unsigned char b0 : 1;       // 0x08
        unsigned char b1 : 1;
        unsigned char b2 : 1;
        unsigned char b3 : 1;
        unsigned char b4 : 1;
        unsigned char b5 : 1;
    };
}

int BSModelDB_Demand_BSResource(const char* apPath, ModelHandle& arHandle, const BSModelDB::ArgsType& arArgs);   // BSModelDB::Demand

class BSShaderManager
{
public:
    static void SetFogProperty(int aiIndex, BSFogProperty* apFogProperty);
};

class SkyObject
{
public:
    virtual ~SkyObject();
    void InitSkyObj(NiNode* apRoot);

    NiPointer<NiNode> spRoot;   // 0x08
};

class Atmosphere : public SkyObject
{
public:
    void Init(NiNode* apSkyRoot, BSFogProperty* apFog);

    NiPointer<NiAVObject>    spAtmosphere;         // 0x10 NiPointer<BSTriShape>
    NiPointer<BSFogProperty> spFog;                // 0x18
    NiPointer<NiNode>        spSkyQuadNode;        // 0x20
    NiPointer<NiAVObject>    spSkyQuad;            // 0x28 NiPointer<BSTriShape>
    bool                     bUpdateFogDistance;   // 0x30
};

void Atmosphere::Init(NiNode* apSkyRoot, BSFogProperty* apFog)
{
    InitSkyObj(apSkyRoot);

    ModelHandle handle;
    BSModelDB::ArgsType kArgs;
    if (BSModelDB_Demand_BSResource("Meshes\\Sky\\Atmosphere.nif", handle, kArgs) == 0)
    {
        NiAVObject* pObject = static_cast<ModelEntry*>(handle.pEntry)->pData;
        if (pObject)
        {
            // A node stands for its first child; anything else must be the geometry itself.
            if (pObject->IsNode())
            {
                NiNode* pNode = static_cast<NiNode*>(pObject);
                if (pNode->GetChildCount() > 0)
                    pObject = pNode->GetAt(0);
                else
                    pObject = 0;
            }
            else
            {
                pObject = static_cast<NiAVObject*>(NiObject::DynamicCast(&BSTriShape_ms_RTTI, pObject));
            }
            if (pObject)
            {
                spAtmosphere = pObject;
                spAtmosphere.m_pObject->uiFlags |= 2;
                spRoot.m_pObject->AttachChild(spAtmosphere.m_pObject, true);
            }
        }
    }

    spFog = apFog;
    BSShaderManager::SetFogProperty(0, apFog);
}
}   // namespace ns_Atmosphere_Init
