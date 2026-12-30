// TESObjectCELL_lambda_2c43fc5d_operator_call
// Cell multibound / room attachment visitor lambda.

#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

enum ForEachResult {
    kStop = 0,
    kContinue = 1
};

struct SmartPtr {
    TESObjectREFR* m_pObject;
};

bool ResolveHandle(const unsigned int* apHandle, SmartPtr& arOut);

template<class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* apObject) : m_pObject(apObject) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

static inline TESObjectREFR* ResolveHandleRef(const ObjectRefHandle& arHandle)
{
    SmartPtr spTmp;
    spTmp.m_pObject = 0;
    ResolveHandle(&arHandle.iBits, spTmp);
    return spTmp.m_pObject;
}

struct BSTObjectArenaScrapAlloc;

template<class T>
class BSTScrapSet {
public:
    struct Entry;
};

template<class K, class V, class E, class A, int N, int M>
class BSTBTreePolicy {
public:
    bool QContainsKeyImpl(const K& arKey) const;
};

typedef BSTBTreePolicy<
    ObjectRefHandle,
    ObjectRefHandle,
    BSTScrapSet<ObjectRefHandle>::Entry,
    BSTObjectArenaScrapAlloc,
    128,
    0
> ObjectRefHandleBTreePolicy;

class BSMultiBound;
class BSMultiBoundRoom;
class BSPortalGraph;
class NiAVObject;
class NiNode;

class BSMultiBoundNode {
public:
    virtual ~BSMultiBoundNode();
    virtual void DeleteThis(); virtual void GetRTTI(); virtual void v03(); virtual void v04();
    virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry();
    virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape();
    virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight();
    virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject();
    virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual(); virtual void ProcessClone();
    virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize();
    virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void UpdateControllers();
    virtual void PerformOp(); virtual void AttachProperty(); virtual void SetMaterialNeedsUpdate(); virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled(); virtual void GetObjectByName(); virtual void SetSelectiveUpdateFlags(); virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass(); virtual void UpdateRigidDownwardPass(); virtual void UpdateWorldBound(); virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds(); virtual void UpdateTransforms(); virtual void PreAttachUpdate(); virtual void PostAttachUpdate();
    virtual void OnVisible(); virtual void AttachChild(); virtual void InsertChildAt(); virtual void v60();
    virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void UpdateUpwardPass();
    virtual BSMultiBoundRoom* IsMultiBoundRoom(); // +0x218 (slot 67)

    unsigned char pad_0008[0x138];
    BSMultiBound* pMultiBound; // +0x140
};

class TESObjectCELL {
public:
    BSPortalGraph* GetPortalGraph() const;
    bool AttachObjectToRoom(TESObjectREFR* apRef, NiAVObject* apObj, TESObjectREFR* apRoomRef, bool& arOut, bool abFlag);
};

extern "C" {
bool TESObjectREFR_QBoundInsideMultibound(const TESObjectREFR* apRef, const BSMultiBound* apMultiBound);
BSMultiBoundNode* TESObjectCELL_GetMultiBoundNode(TESObjectCELL* apCell, const ObjectRefHandle* apHandle);
void AttachTo(TESObjectCELL* const apCell, TESObjectREFR* const apRef, NiNode* const apNode, NiAVObject* const apObj, BSPortalGraph* const apGraph);
void TESObjectREFR_SetMultiBoundRef(TESObjectREFR* apRef, TESObjectREFR* apMultiBoundRef);
}

struct AttachVisitorClosure {
    const ObjectRefHandleBTreePolicy* pVisited;   // +0x00
    const bool* pbRoomsOnly;                      // +0x08
    const bool* pbAllowNonRoom;                   // +0x10
    TESObjectREFR* const* ppRef;                  // +0x18
    NiAVObject* const* ppObj;                     // +0x20
    TESObjectCELL* pCell;                         // +0x28
    bool* pbAttached;                             // +0x30
    bool* pbOutFlag;                              // +0x38
    const bool* pbFlag;                           // +0x40
};

ForEachResult TESObjectCELL_lambda_2c43fc5d_operator_call(AttachVisitorClosure* apClosure, const ObjectRefHandle& ahBoundRef, BSMultiBoundNode* const* aspBoundNode)
{
    NiPointer<TESObjectREFR> spRef(ResolveHandleRef(ahBoundRef));
    if (spRef) {
        BSMultiBoundNode* pNode = *aspBoundNode;
        if (pNode && !apClosure->pVisited->QContainsKeyImpl(ahBoundRef)) {
            if (!*apClosure->pbRoomsOnly || *apClosure->pbAllowNonRoom || pNode->IsMultiBoundRoom()) {
                if (!*apClosure->pbRoomsOnly) {
                    TESObjectREFR* pRef = *apClosure->ppRef;
                    BSMultiBound* pMB = (*aspBoundNode)->pMultiBound;
                    if (pMB && TESObjectREFR_QBoundInsideMultibound(pRef, pMB)) {
                        ObjectRefHandle tmpHandle = ahBoundRef;
                        BSMultiBoundNode* pMBNode = TESObjectCELL_GetMultiBoundNode((*apClosure->ppRef)->pParentCell, &tmpHandle);
                        if (pMBNode) {
                            TESObjectCELL* pParentCell = (*apClosure->ppRef)->pParentCell;
                            BSPortalGraph* pGraph = apClosure->pCell->GetPortalGraph();
                            AttachTo(pParentCell, *apClosure->ppRef, reinterpret_cast<NiNode*>(pMBNode), *apClosure->ppObj, pGraph);
                            *apClosure->pbAttached = true;
                            TESObjectREFR_SetMultiBoundRef(*apClosure->ppRef, spRef);
                        }
                        goto done;
                    }
                }
                if ((*aspBoundNode)->IsMultiBoundRoom()) {
                    *apClosure->pbAttached = apClosure->pCell->AttachObjectToRoom(
                        *apClosure->ppRef, *apClosure->ppObj, spRef, *apClosure->pbOutFlag, *apClosure->pbFlag);
                }
            }
        }
    }
done:
    return *apClosure->pbAttached ? kStop : kContinue;
}
