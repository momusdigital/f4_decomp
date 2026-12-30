// Functions of shared/facegen/BSFaceGenUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFaceGenAnimationData.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "types/BGSHeadPart.h"
#include "types/BSFadeNode.h"
#include "types/BSGeometry.h"
#include "types/BSDynamicTriShape.h"

// @f4 0x14068e210  shared/facegen/BSFaceGenUtils.cpp:3489
namespace ns_BSFaceGenUtils_AttachHeadHelper {
class AIProcess;
class Actor;
class BSFaceGenNiNode;
class NiAVObject;
class NiNode;
class ScrapHeap;
class TESObjectREFR;

class NiPoint3 {
public:
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};

class __declspec(align(16)) NiTransform {
public:
    NiTransform() : scale(1.0f) {}

    float rotation[3][4];
    NiPoint3 translation;
    float scale;
};

class NiCamera;
class NiUpdateData {
public:
    NiUpdateData() : time(0.0f), updateTask(nullptr), traversalFlags(0), updatePass(0) {}

    float time;
    NiCamera* updateTask;
    uint64_t traversalFlags;
    uint32_t updatePass;
};

// Scene-object virtual layout: src: modding community (CommonLibF4).
class NiRTTI;
class NiSwitchNode;
class BSMultiBoundNode;
class NiTriStrips;
class BSTriShape;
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
class PerformOpFunc;
class NiAlphaProperty;
class NiCullingProcess;
template <class T> class NiPointer;

class NiObject : public NiRefObject {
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
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* other);
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual uint32_t GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup* group);
    virtual NiControllerManager* IsNiControllerManager();
};

class NiObjectNET : public NiObject {
    unsigned char metadata[0x18];
};

class NiAVObject : public NiObjectNET {
public:
    virtual void UpdateControllers(NiUpdateData& update);
    virtual void PerformOp(PerformOpFunc& operation);
    virtual void AttachProperty(NiAlphaProperty* property);
    virtual void SetMaterialNeedsUpdate(bool needsUpdate);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool needsUpdate);
    virtual void SetAppCulled(bool culled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    virtual void SetSelectiveUpdateFlags(bool& update, bool transforms, bool& rigid);
    virtual void UpdateDownwardPass(NiUpdateData& update, uint32_t flags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& update, uint32_t flags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& update, uint32_t flags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* update);
    virtual void UpdateTransformAndBounds(NiUpdateData& update);
    virtual void UpdateTransforms(NiUpdateData& update);
    virtual void PreAttachUpdate(NiNode* parent, NiUpdateData& update);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess& culler);

    NiNode* parent;
    NiTransform local;

private:
    unsigned char worldAndCullData[0xb0];
};

class NiNode : public NiAVObject {
public:
    virtual void AttachChild(NiAVObject* child, bool firstAvailable);
    virtual void InsertChildAt(uint32_t index, NiAVObject* child);
    virtual void DetachChild(NiAVObject* child);
    virtual void DetachChild(NiAVObject* child, NiPointer<NiAVObject>& detached);
    virtual void DetachChildAt(uint32_t index);
    virtual void DetachChildAt(uint32_t index, NiPointer<NiAVObject>& detached);
    virtual void SetAt(uint32_t index, NiAVObject* child);
    virtual void SetAt(uint32_t index, NiAVObject* child, NiPointer<NiAVObject>& replaced);
    virtual void UpdateUpwardPass(NiUpdateData& update);

private:
    unsigned char childrenAndState[0x20];
};

static_assert(sizeof(NiAVObject) == 0x120, "Scene object layout");
static_assert(sizeof(NiNode) == 0x140, "Scene node layout");

class BSFaceGenNiNode : public NiNode {
public:
    enum FaceFlags {
        kUpdateMorphs = 0x04,
        kHeadAttached = 0x10
    };

    virtual void FixSkinInstances(NiNode* root, bool updateBounds);

    float baseRotation[3][4];
    BSFaceGenAnimationData* animationData;
    float lastMorphUpdate;
    uint16_t faceFlags;
};

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// BSTArrayBase construction, initial reserve and destruction.
void BSTArrayBase_ctor(BSTArrayBase*);
bool BSTArrayBase_InitialReserve(BSTArrayBase*, const BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t);
void BSTArrayBase_dtor(BSTArrayBase*);

template <class T>
class BSScrapArray {
public:
    explicit BSScrapArray(uint32_t reserve)
    {
        BSTArrayBase_ctor(&count);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&count, functor, reserve, sizeof(T));
    }

    ~BSScrapArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            count.size = 0;
        }
        BSTArrayBase_dtor(&count);
    }

    T* data() const { return static_cast<T*>(allocator.data); }
    uint32_t size() const { return count.size; }

private:
    BSScrapArrayAllocator allocator;
    BSTArrayBase count;
};

class TESObject {};

class TESNPC : public TESObject {
public:
    void GenerateFlattenedHeadPartArray(BSScrapArray<BGSHeadPart*>& parts) const;
};

class TESObjectREFR {
public:
    virtual NiAVObject* Get3D() const;
    void GetTransform(NiTransform& transform) const;
    void FixDisplayedHeadParts(BSFaceGenNiNode* head, bool removeHidden, bool updateHair);
};

class AIProcess {
public:
    void RefreshClothExtraDataCache(const Actor& actor);
};

class Actor : public TESObjectREFR {
public:
    void StoreHeadNodes(NiAVObject* root, BSFaceGenNiNode* head);

    unsigned char actorData[0x2f8];
    AIProcess* currentProcess;
};

namespace BGSBodyPartDefs {
enum LIMB_ENUM { kHead = 1 };
}

namespace ActorUtils {
NiAVObject* GetBodyPart3D(const TESObject& base, NiAVObject& root, const BGSBodyPartDefs::LIMB_ENUM& limb, bool useFirstPerson);

inline NiNode* GetHeadNode(const TESObject& base, NiAVObject* root)
{
    if (root) {
        const BGSBodyPartDefs::LIMB_ENUM limb = BGSBodyPartDefs::kHead;
        if (NiAVObject* part = GetBodyPart3D(base, *root, limb, false)) {
            return part->IsNode();
        }
    }
    return nullptr;
}
}

struct HeadPartClothVisitor {
    BSFaceGenNiNode*& head;
    const NiTransform& transform;
    NiAVObject*& model;
    TESObjectREFR*& reference;
};

enum HeadPartVisitResult { kStop = 0, kContinue = 1 };
HeadPartVisitResult BSFaceGenUtils_lambda_70f6e012_operator_call(const HeadPartClothVisitor* visitor, BGSHeadPart* part);

inline void VisitHeadParts(BSScrapArray<BGSHeadPart*>& parts, const HeadPartClothVisitor& visitor)
{
    BGSHeadPart** data = parts.data();
    const uint32_t count = parts.size();
    BGSHeadPart** part = data;
    if (!count) {
        part = nullptr;
    }
    BGSHeadPart** end = nullptr;
    if (count) {
        end = data + count;
    }
    while (part != end && BSFaceGenUtils_lambda_70f6e012_operator_call(&visitor, *part) == kContinue) {
        ++part;
    }
}

extern const NiPoint3 NiPoint3_ZERO;
void ProcessForwardableRequest(void* object, void* updateData);

namespace BSFaceGenUtils {
// src: PC_PDB_2019 0x14068e210
void AttachHeadHelper(const TESNPC* apNPC, BSFaceGenNiNode* apFaceNode, TESObjectREFR* apRef, Actor* apActor)
{
    NiAVObject* pobjTemp = apRef->TESObjectREFR::Get3D();
    NiNode* root;
    NiNode* headBone;
    if (pobjTemp) {
        root = pobjTemp->IsNode();
        headBone = ActorUtils::GetHeadNode(*apNPC, pobjTemp);
    } else {
        root = nullptr;
        headBone = nullptr;
    }

    NiTransform refrTransf;
    apRef->GetTransform(refrTransf);
    const HeadPartClothVisitor fn = {apFaceNode, refrTransf, pobjTemp, apRef};
    BSScrapArray<BGSHeadPart*> flattenedHeadPartsA(32);
    apNPC->GenerateFlattenedHeadPartArray(flattenedHeadPartsA);
    VisitHeadParts(flattenedHeadPartsA, fn);

    if (headBone && root) {
        apFaceNode->faceFlags |= BSFaceGenNiNode::kUpdateMorphs;
        apFaceNode->faceFlags |= BSFaceGenNiNode::kHeadAttached;
        apFaceNode->local.translation = NiPoint3_ZERO;
        root->AttachChild(apFaceNode, true);
        apFaceNode->FixSkinInstances(root, true);
        if (BSFaceGenAnimationData* animation = apFaceNode->animationData) {
            animation->ResetCurrentMorphs(0.0f);
        }
        NiUpdateData UpdateData;
        ProcessForwardableRequest(root, &UpdateData);
        if (apActor) {
            if (AIProcess* process = apActor->currentProcess) {
                process->RefreshClothExtraDataCache(*apActor);
            }
            apActor->StoreHeadNodes(pobjTemp, apFaceNode);
        }
    }
    apRef->FixDisplayedHeadParts(apFaceNode, false, true);
}
}
}   // namespace ns_BSFaceGenUtils_AttachHeadHelper
