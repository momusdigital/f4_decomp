// Functions of shared/havok/TEShavokUtilities in the original source (src: PDB 1.10.155).
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <string.h>
#include "NiExtraData.h"
#include "NiObject.h"
#include "Setting.h"
#include "havok_base.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <utility>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/ChildBounds.h"
#include "shared/ChildCollection.h"
#include "shared/ChildData.h"
#include "shared/ChildListener.h"
#include "shared/ChildShape.h"
#include "shared/CollisionDetector.h"
#include "shared/CollisionQuery.h"
#include "shared/DispatchField.h"
#include "shared/DispatchSink.h"
#include "shared/DispatchSource.h"
#include "shared/Dispatcher.h"
#include "shared/Filter.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/QueryFilterData.h"
#include "shared/Shape.h"
#include "shared/Walker.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeKeyPath.h"
#include "enums/BSVisit.h"

// @f4 0x14063b7c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TEShavokUtilities_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TEShavokUtilities_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TEShavokUtilities_lambda_3917b636_operator_call

// @f4 0x14063b810  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TEShavokUtilities_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TEShavokUtilities_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TEShavokUtilities_lambda_4b841932_operator_call

// @f4 0x14063b860  shared/havok/TEShavokUtilities.cpp:395
// Reads the value into the record.  src: reasoned name
extern "C" void BSVisit_TraverseScenegraphNPCollision_lambda_499c6ed8(void* a1, void* aRecord);

// Reads the value and returns it.
// src: reasoned name
float TESHavokUtilities_GetSceneGraphMass(void* apObject)
{
    float value = 0.0f;
    void* record = &value;
    BSVisit_TraverseScenegraphNPCollision_lambda_499c6ed8(apObject, &record);
    return value;
}

// @f4 0x14063b8a0  shared/havok/TEShavokUtilities.cpp:111
namespace ns_TESHavokUtilities_GetTotalBuoyancy {
class hkAabb;
class hkcdVertex;
class hkVector4f;
class hkTransformf;
class hknpShapeSignals;
struct hknpShapeKeyMask;

struct hknpShapeType {
    enum Enum : unsigned char;
};

class hknpShape : public hkReferencedObject {
public:
    enum { IS_COMPOSITE = 4 };

    struct GetShapeKeysConfig {
        unsigned int m_key;
        int m_numKeyBits;
        const hknpShapeKeyMask* m_mask;
        unsigned int m_flags;

        GetShapeKeysConfig() : m_key(~0u), m_numKeyBits(0), m_mask(0), m_flags(0) {}
    };

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(const hkVector4f&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(const unsigned char*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual void getFaceVertices();
    virtual void getSupportingFace();
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances();
    virtual void getSignedDistanceContacts();
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, const GetShapeKeysConfig&) const;

    unsigned short m_flags;
};

template <int BatchSize>
class hknpShapeKeyIterator {
public:
    hknpShapeKeyIterator(const hknpShape& shape, const hknpShape::GetShapeKeysConfig& config)
        : m_shape(&shape), m_config(config)
    {
        fetch(~0u);
    }

    bool isValid() const { return m_index < m_count; }
    unsigned int getKey() const { return m_keys[m_index]; }

    void next()
    {
        ++m_index;
        if (m_count == BatchSize && m_index >= BatchSize)
            fetch(m_keys[BatchSize - 1]);
    }

private:
    void fetch(unsigned int previous)
    {
        m_keys[0] = ~0u;
        m_count = m_shape->getShapeKeys(m_keys, BatchSize, previous, m_config);
        m_index = 0;
    }

    const hknpShape* m_shape;
    hknpShape::GetShapeKeysConfig m_config;
    unsigned int m_keys[BatchSize];
    int m_count;
    int m_index;
};

class CFilter {
public:
    explicit CFilter(unsigned int filter) : m_filter(filter) {}

    int GetLayer() const { return m_filter & 0x7f; }
    int GetBipedPart() const { return (m_filter >> 8) & 0x1f; }

private:
    unsigned int m_filter;
};

class hknpBody {
public:
    unsigned char m_transformAndFlags[0x44];
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
};

class BGSMaterialType {
public:
    static BGSMaterialType* GetMaterialFromID(unsigned int id);

    unsigned char m_formAndMaterial[0x78];
    float fBuoyancy;
};

namespace bhkUtilFunctions {
    unsigned int GetMaterialForShape(const hknpShape* shape, unsigned int key);
}

extern SettingT<GameSettingCollection> fBuoyancyMultBody;
extern SettingT<GameSettingCollection> fBuoyancyMultExtremity;
extern "C" const float real_3f800000;

namespace TESHavokUtilities {

// src: PC_PDB_2019 0x14063b8a0
float GetTotalBuoyancy(const hknpBody& arBody)
{
    float buoyancy = 0.0f;
    if (arBody.m_shape->m_flags & hknpShape::IS_COMPOSITE) {
        int count = 0;
        for (hknpShapeKeyIterator<64> it(*arBody.m_shape, hknpShape::GetShapeKeysConfig());
             it.isValid(); it.next()) {
            const unsigned int materialId = bhkUtilFunctions::GetMaterialForShape(arBody.m_shape, it.getKey());
            float shapeBuoyancy = 0.0f;
            const BGSMaterialType* material = BGSMaterialType::GetMaterialFromID(materialId);
            if (material)
                shapeBuoyancy = material->fBuoyancy;
            buoyancy += shapeBuoyancy;
            ++count;
        }
        if (count > 0)
            buoyancy /= static_cast<float>(count);
    } else {
        const unsigned int materialId = bhkUtilFunctions::GetMaterialForShape(arBody.m_shape, ~0u);
        buoyancy = 0.0f;
        const BGSMaterialType* material = BGSMaterialType::GetMaterialFromID(materialId);
        if (material)
            buoyancy = material->fBuoyancy;
    }

    const CFilter filter(arBody.m_collisionFilterInfo);
    const int layer = filter.GetLayer();
    float multiplier = real_3f800000;
    if (layer == 8 || layer == 32 || layer == 33) {
        if (buoyancy > 0.0f) {
            switch (filter.GetBipedPart()) {
            case 6: case 7: case 9: case 10: case 12:
            case 13: case 15: case 16: case 22:
                multiplier = fBuoyancyMultExtremity.uValue.f;
                break;
            case 17: case 18: case 19: case 20: case 21:
                multiplier = 0.0f;
                break;
            case 1: case 2: case 3: case 4: case 5:
            case 8: case 11: case 14:
                multiplier = fBuoyancyMultBody.uValue.f;
                break;
            }
        } else {
            multiplier = fBuoyancyMultBody.uValue.f;
        }
    }
    return multiplier * buoyancy;
}

}
}   // namespace ns_TESHavokUtilities_GetTotalBuoyancy

// @f4 0x14063bac0  shared/havok/TEShavokUtilities.cpp:100
struct Result0;

struct Result0
{
	char pad00[0x78];
	float f78;
};

Result0* BGSMaterialType_GetMaterialFromID();

float TESHavokUtilities_GetMaterialBuoyancy()
{
	Result0* materialFromID = BGSMaterialType_GetMaterialFromID();
	Result0* v0 = materialFromID;
	if (v0)
	{
	return v0->f78;
	}
	return 0.0f;
}

// @f4 0x14063baf0  shared/havok/TEShavokUtilities.cpp:180
namespace ns_TESHavokUtilities_FindBodyIdRef {
// src: PC_PDB_2019 0x14063baf0
void* bhkNPCollisionObject_Getbhk_hknpBSWorld(void* world, const void* bodyId);
void* TESObjectREFR_FindReferenceFor3D(void* obj);

struct hknpBodyId { uint32_t value; };
struct BhkBody { uint8_t pad[0x10]; void* node; };
struct TESObjectREFR { uint32_t pad; };

TESObjectREFR* TESHavokUtilities_FindBodyIdRef(void* arWorld, hknpBodyId aBodyId)
{
    TESObjectREFR* result = nullptr;
    BhkBody* body = (BhkBody*)bhkNPCollisionObject_Getbhk_hknpBSWorld(arWorld, &aBodyId);
    if (body)
        result = (TESObjectREFR*)TESObjectREFR_FindReferenceFor3D(body->node);
    return result;
}
}   // namespace ns_TESHavokUtilities_FindBodyIdRef

// @f4 0x14063bbe0  shared/havok/TEShavokUtilities.cpp:689
namespace ns_TESHavokUtilities_NotifyReferenceOfDynamicMovement {
class NiAVObject;
class Actor;

class TESObjectREFR {
public:
    NiAVObject* Get3D() const { return virtuals->Get3D(this); }

    const Actor* AsActor() const {
        const uint8_t kActorReference = 0x41;
        return formType == kActorReference ? reinterpret_cast<const Actor*>(this) : nullptr;
    }

private:
    struct Virtuals {
        void (*precedingSlots[140])();
        NiAVObject* (*Get3D)(const TESObjectREFR*);
    };
    const Virtuals* virtuals;
    unsigned char formState[0x12];
    uint8_t formType;
};

class NiRTTI {
public:
    const char* name;
    const NiRTTI* parent;

    bool DerivesFrom(const NiRTTI& base) const {
        for (const NiRTTI* type = this; type; type = type->parent) {
            if (type == &base) {
                return true;
            }
        }
        return false;
    }
};

extern "C" const NiRTTI bhkNPCollisionProxyObject_ms_RTTI;

class NiCollisionObject {
public:
    virtual ~NiCollisionObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
};

class NiAVObject {
public:
    unsigned char sceneObjectState[0x100];
    NiCollisionObject* collisionObject;
};

class bhkNPCollisionObjectBase : public NiCollisionObject {
public:
    bool IsDynamicMoving() const { return state.dynamicMoving != 0; }

    void SetDynamicMoving(bool moving) {
        if (moving) {
            state.dynamicMoving = 1;
        } else {
            state.dynamicMoving = 0;
        }
    }
    void MarkMovementChanged() { state.movementChanged = 1; }

private:
    unsigned char collisionState[0x10];
    struct {
        uint16_t : 2;
        uint16_t dynamicMoving : 1;
        uint16_t movementChanged : 1;
    } state;
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase {
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* object);
};

class bhkNPCollisionProxyObject : public bhkNPCollisionObjectBase {};

namespace bhkUtilFunctions {
bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* object);
}

namespace TESHavokUtilities {
// src: PC_PDB_2019 0x14063bbe0
bool NotifyReferenceOfDynamicMovement(const TESObjectREFR& arRefr, bool aEnable) {
    bool updated = false;
    NiAVObject* object = arRefr.Get3D();
    bhkNPCollisionObjectBase* collision = nullptr;
    if (arRefr.AsActor()) {
        collision = bhkUtilFunctions::FindFirstCollisionObject(object);
    } else if (object && object->collisionObject) {
        collision = bhkNPCollisionObject::GetbhkNPCollisionObject(object);
        if (!collision) {
            NiCollisionObject* attached = object->collisionObject;
            if (attached) {
                const NiRTTI* type = attached->GetRTTI();
                if (type && type->DerivesFrom(bhkNPCollisionProxyObject_ms_RTTI)) {
                    collision = static_cast<bhkNPCollisionProxyObject*>(object->collisionObject);
                }
            }
        }
    }
    if (collision && collision->IsDynamicMoving() != aEnable) {
        updated = true;
        collision->SetDynamicMoving(aEnable);
        if (aEnable) {
            collision->MarkMovementChanged();
        }
    }
    return updated;
}
}
}   // namespace ns_TESHavokUtilities_NotifyReferenceOfDynamicMovement

// @f4 0x14063bcd0  shared/havok/TEShavokUtilities.cpp:363
namespace ns_TESHavokUtilities_CheckTransChangeCallback {
class NiCollisionObject;
struct NiAVObject
{
    uint8_t unknown000[0x100];
    NiCollisionObject* m_spCollisionObject;
};

struct Info
{
    uint32_t state;
    uint32_t flags;
    uint32_t counter;
};

struct Wrapper
{
    Info* info;
};

bool BSVisit_TraverseScenegraphNPCollision_lambda_622235e1(NiAVObject* task, Wrapper* wrapper);

bool TESHavokUtilities_CheckTransChangeCallback(NiAVObject* task)
{
    if (task == NULL || task->m_spCollisionObject != NULL)
        return true;
    Info counts = {};
    Wrapper wrapper = { &counts };
    BSVisit_TraverseScenegraphNPCollision_lambda_622235e1(task, &wrapper);
    if (counts.state == 0 || counts.counter != 0 || counts.flags != 0)
        return true;
    return false;
}
}   // namespace ns_TESHavokUtilities_CheckTransChangeCallback

// @f4 0x14063bd30  shared/havok/TEShavokUtilities.cpp:302
// Second argument points at an 8-byte value the callee reads.
void BSVisit_TraverseScenegraphNPCollision_lambda_b390bd1b(void* owner, void* value);

void TESHavokUtilities_InspectHavokObjects(void* owner, void* value)
{
    void* saved = value;
    BSVisit_TraverseScenegraphNPCollision_lambda_b390bd1b(owner, &saved);
}

// @f4 0x14063bdc0  shared/havok/TEShavokUtilities.cpp:416
namespace ns_TESHavokUtilities_Should3DRagDoll {
struct FORM;
struct BSTDefaultScatterTable;
struct BSTSmartPointerIntrusiveRefCount;
struct BGSBehaviorRootData;
class BaseFormComponent;
class TESFile;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class BSFixedString;
class BGSLocation;
class NiPoint3;
class NiPoint3A;
class NiTransform;
class NiNode;
class DialogueResponse;
class ActorCause;
class BGSObjectInstance;
class BGSEquipSlot;
class BGSEquipIndex;
class TESBoundObject;
class ExtraDataList;
class MagicCaster;
class MagicTarget;
class TESModel;
class BipedAnim;
class TESObjectWEAP;
class TESContainer;
class TESObjectCELL;
class NiAVObject;
template <class Key, class Value, class Table> class BSTHashMap;
template <class T, class RefManager> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BGSObjectInstanceT;
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle;
template <class T, class Handle> class BSPointerHandle;
enum ITEM_REMOVE_REASON;
namespace MagicSystem { enum CastingSource; }

// Virtual slot names come from the symbol map (TESForm and TESObjectREFR vtables);
// slots it does not name are UnknownVirtual<offset>. Parameter names are guesses.
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void CopyComponent(BaseFormComponent* component);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* file);
    virtual void UnknownVirtual050();
    virtual bool LoadEdit(TESFile* file);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* map);
    virtual bool AddChange(int flags);
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual bool CheckSaveGame(BGSSaveFormBuffer* buf) const;
    virtual void SaveGame(BGSSaveFormBuffer* buf);
    virtual void LoadGame(BGSLoadFormBuffer* buf);
    virtual void InitLoadGame(BGSLoadFormBuffer* buf);
    virtual void FinishLoadGame(BGSLoadFormBuffer* buf);
    virtual void Revert(BGSLoadFormBuffer* buf);
    virtual void InitItemImpl();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void GetFormDetailedString(char* buffer, unsigned int size) const;
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual bool GetObstacle() const;
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual const char* GetTextForParsedSubTag(const BSFixedString& tag) const;
    virtual void Copy(TESForm* src);
    virtual bool BelongsInGroup(FORM* group, bool a, bool b);
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void SetFormID(unsigned int formID, bool updateFile);
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileArray* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t usInGameFormFlags;
    uint8_t cFormType;
};

class TESObjectREFR : public TESForm
{
public:
    struct RemoveItemData;

    virtual void Predestroy();
    virtual void UnknownVirtual258();
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool GetEditorLocation(NiPoint3& position, NiPoint3& rotation, TESForm*& location, TESForm* defaultLocation);
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void Update3DPosition(bool warp);
    virtual void UpdateSoundCallBack(bool endSound);
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual bool UpdateInDialogue(DialogueResponse* response, bool unused);
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void StopCurrentDialogue(bool force);
    virtual void FadeCurrentDialogue();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void SetActorCause(ActorCause* cause);
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual float GetActorHeightOrRefBound() const;
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void SetStartingPosition(const NiPoint3& position);
    virtual void UpdateRefLight(float delta);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData& data);
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance& object, const BGSEquipSlot* slot);
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void AddObjecttoContainer(TESBoundObject* object, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> extra, int count, TESObjectREFR* oldContainer, ITEM_REMOVE_REASON reason);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource source);
    virtual MagicTarget* GetMagicTarget();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual bool DetachHavok(NiAVObject* object3D);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool backgroundLoading);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject* object3D, bool queue3DTasks);
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual NiAVObject* Get3D(bool firstPerson) const;
    virtual NiAVObject* Get3D() const;
    virtual void UnknownVirtual468();
    virtual void UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual TESModel* GetTESModel() const;
    virtual void UnknownVirtual488();
    virtual void GetPhysicsTransform(NiTransform& transform) const;
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;
    virtual void UnknownVirtual4A8();
    virtual void UnknownVirtual4B0();
    virtual bool GetBehaviorRootData(bool firstPerson, BSScrapArray<BGSBehaviorRootData>& data) const;
    virtual void UnknownVirtual4C0();
protected:
    virtual bool InitNonNPCAnimation(NiNode& node);
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode& node);
public:
    virtual void UnknownVirtual4D8();
    virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8();
    virtual void UnknownVirtual4F0();
    virtual void UpdateAnimation(float delta);
    virtual void UnknownVirtual500();
    virtual void UnknownVirtual508();
    virtual void UnknownVirtual510();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetCurrentBiped() const;
    virtual void UnknownVirtual520();
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& weapon, BGSEquipIndex index);
    virtual void UnknownVirtual530();
    virtual void CreateInventoryList(const TESContainer* container);
    virtual void UnknownVirtual540();
    virtual void UnknownVirtual548();
    virtual void SetObjectReference(TESBoundObject* object);
    virtual void UnknownVirtual558();
    virtual void GetLinearVelocity(NiPoint3& velocity) const;
    virtual void ApplyMovementDelta(float delta, const NiPoint3A& translation, const NiPoint3& rotation);
    virtual void UnknownVirtual570();
    virtual void UnknownVirtual578();
    virtual void Disable();
    virtual void ResetInventory(bool leveledOnly);
    virtual NiAVObject* GetCurrent3D() const;
    virtual void UnknownVirtual598();
    virtual void UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual void UnknownVirtual5B0();
    virtual void UnknownVirtual5B8();
    virtual void UnknownVirtual5C0();
    virtual void UnknownVirtual5C8();
    virtual void UnknownVirtual5D0();
    virtual void UnknownVirtual5D8();
    virtual void UnknownVirtual5E0();
    virtual void SaveGameTest();
    virtual void UnknownVirtual5F0();
    virtual void SetParentCell(TESObjectCELL* cell);
    virtual bool IsDead(bool notEssential) const;
};

class Actor : public TESObjectREFR
{
public:
    bool IsKnockedOut() const;
};

class NiObjectNET {};
class NiAVObject : public NiObjectNET {};

class NiIntegerExtraData : public NiExtraData
{
public:
    int m_iValue;
};

class BSXFlags : public NiIntegerExtraData
{
public:
    static BSXFlags* Find(NiObjectNET*);
};

namespace TESHavokUtilities
{
// src: PC_PDB_2019 0x14063bdc0
bool Should3DRagDoll(const TESObjectREFR* apRef, NiAVObject* ap3D)
{
    enum { FORM_TYPE_ACTOR = 0x41 };
    bool bRagDoll = false;
    const Actor* pActor = 0;
    if (apRef)
        pActor = apRef->cFormType == FORM_TYPE_ACTOR ? static_cast<const Actor*>(apRef) : 0;
    if (pActor)
    {
        if (apRef->IsDead(false) || pActor->IsKnockedOut())
            bRagDoll = true;
    }
    else
    {
        const BSXFlags* pFlags = BSXFlags::Find(ap3D);
        const int ragDollMask = 0x48;
        const int ragDollFlags = pFlags ? (pFlags->m_iValue & ragDollMask) : 0;
        if (ragDollFlags == ragDollMask)
            bRagDoll = true;
    }
    return bRagDoll;
}
}
}   // namespace ns_TESHavokUtilities_Should3DRagDoll

// @f4 0x14063be50  shared/havok/TEShavokUtilities.cpp:610
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
namespace ns_TESHavokUtilities_GetClosestBipedAVObject {
#define HKVOLATILE_SPECIAL_MEMBERS

class NiAVObject;

class hkSphere
{
public:
    float getRadius() const { return m_pos(3); }
    const hkVector4f& getPosition() const { return m_pos; }
private:
    hkVector4f m_pos;
};

class hkRefCountedProperties;
class hknpShape : public hkReferencedObject
{
public:
    virtual ~hknpShape();
    hknpShape(hkUint8 dispatchType, float convexRadius)
        : m_flags(0), m_numShapeKeyBits(0), m_dispatchType(dispatchType), m_convexRadius(convexRadius), m_properties(0)
    {
        m_userData = 0;
    }
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    hkUint64 m_pad28;
};

class hknpConvexShape : public hknpShape
{
public:
    virtual ~hknpConvexShape();
    hknpConvexShape(const hkVector4f& center, float radius) : hknpShape(1, radius)
    {
        m_flags |= 0x111;
        m_vertices[0] = center;
        m_vertices[1] = center;
        m_vertices[2] = center;
        m_vertices[3] = center;
        m_vertices[0].setInt24W(0);
        m_vertices[1].setInt24W(0);
        m_vertices[2].setInt24W(0);
        m_vertices[3].setInt24W(0);
        m_numVertices = 4;
        m_vertexOffset = 16;
    }
    hkUint16 m_numVertices;
    hkUint16 m_vertexOffset;
    hkUint8 m_vertexStoragePadding[12];
    hkVector4f m_vertices[4];
};

class hknpSphereShape : public hknpConvexShape
{
public:
    virtual ~hknpSphereShape();
    hknpSphereShape(const hkVector4f& center, float radius) : hknpConvexShape(center, radius) {}
    static inline hknpSphereShape* createInPlace(void* buf, const hkVector4f& center, float radius)
    {
        hknpSphereShape* s = new (buf) hknpSphereShape(center, radius);
        s->setMemorySizeAndFlags(0);
        return s;
    }
};

extern "C" void BSVisit_TraverseScenegraphNPCollision_lambda_f5df66df(NiAVObject*, const void*);
template<typename F> inline void Traverse(NiAVObject* root, const F& f) { BSVisit_TraverseScenegraphNPCollision_lambda_f5df66df(root, &f); }

namespace TESHavokUtilities
{
    // src: PC_PDB_2019 0x14063be50
    NiAVObject* GetClosestBipedAVObject(NiAVObject* apRoot, const hkSphere& arSphere, bool abIgnoreHead)
    {
        __declspec(align(16)) hkUint8 shapeBuffer[256];
        NiAVObject* pclosestBipedAV = 0;
        float fclosestDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>().getReal();
        hknpSphereShape* psphere = hknpSphereShape::createInPlace(shapeBuffer, arSphere.getPosition(), arSphere.getRadius());
        Traverse(apRoot, [&](NiAVObject*) { (void)abIgnoreHead; (void)psphere; (void)fclosestDistance; (void)pclosestBipedAV; });
        return pclosestBipedAV;
    }
}
}   // namespace ns_TESHavokUtilities_GetClosestBipedAVObject
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")

// @f4 0x14063bf40  shared/havok/TEShavokUtilities.cpp:252
namespace ns_TESHavokUtilities_AddExplosionImpulse {
class HitData;
class NiAVObject;
struct Output
{
    void* result;
    uint32_t state;
};

struct CallArgs
{
    void** value4Addr;
    float* value3Addr;
    void* value2;
    Output* output;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_4e443c26(void* context, CallArgs* args);
void hknpBSWorld_unmarkForRead(void* result);
void hknpBSWorld_unmarkForWrite(void* result);

void TESHavokUtilities_AddExplosionImpulse(NiAVObject* apObject, void* aLocation, float afMagnitude, void* apHitData)
{
    CallArgs args;
    Output writeMark;

    args.value2 = aLocation;
    writeMark.result = 0;
    args.value4Addr = &apHitData;
    args.value3Addr = &afMagnitude;
    writeMark.state = 2;
    args.output = &writeMark;

    BSVisit_TraverseScenegraphNPCollision_lambda_4e443c26(apObject, &args);

    if (writeMark.result != 0)
    {
        if (writeMark.state == 0)
            hknpBSWorld_unmarkForRead(writeMark.result);
        else
            hknpBSWorld_unmarkForWrite(writeMark.result);
    }
}
}   // namespace ns_TESHavokUtilities_AddExplosionImpulse

// @f4 0x14063c070  shared/havok/TEShavokUtilities.cpp:490
uint8_t bhkNPCollisionObject_HasProperty_float(void*, uint32_t);
void bhkTelekinesisListener_UnsubscribeForContacts(void*);
void bhkNPCollisionObject_RemoveProperty(void*, uint32_t);

void TESHavokUtilities_ClearTelekinesisObject(void* object)
{
    if (object != 0) {
        if (bhkNPCollisionObject_HasProperty_float(object, 0xcb2f) != 0) {
            bhkNPCollisionObject_RemoveProperty(object, 0xcb2f);
            bhkTelekinesisListener_UnsubscribeForContacts(object);
        }
    }
}

// @f4 0x14063c0b0  shared/havok/TEShavokUtilities.cpp:470
namespace ns_TESHavokUtilities_IsTelekinesisObject {
class bhkNPCollisionObject;
uint8_t bhkNPCollisionObject_HasProperty_float(void*, uint32_t);

bool TESHavokUtilities_IsTelekinesisObject(bhkNPCollisionObject* apBody)
{
    if (apBody != 0) {
        if (bhkNPCollisionObject_HasProperty_float(apBody, 0xcb2f) != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_TESHavokUtilities_IsTelekinesisObject

// @f4 0x14063c0e0  shared/havok/TEShavokUtilities.cpp:478
void bhkNPCollisionObject_GetProperty_float(void*, int, void*);
unsigned char bhkNPCollisionObject_HasProperty_float(void*, int);

float TESHavokUtilities_GetTelekinesisValue(void* apArg1)
{
    float tmp;
    __m128 zero = _mm_setzero_ps();
    tmp = _mm_cvtss_f32(zero);
    if (apArg1 != 0 && (bhkNPCollisionObject_HasProperty_float(apArg1, 0xcb2f)) != 0)
    {
        bhkNPCollisionObject_GetProperty_float(apArg1, 0xcb2f, &tmp);
        return tmp;
    }
    return _mm_cvtss_f32(zero);
}

// @f4 0x14063c220  shared/havok/TEShavokUtilities.cpp:556
namespace ns_TESHavokUtilities_PopTemporaryMass {
class Actor;

bool bhkNPCollisionObject_HasProperty_float(Actor* actor, uint32_t avId);
void bhkNPCollisionObject_GetProperty_float(Actor* actor, uint32_t avId, float* out);
void bhkNPCollisionObject_SetMass(Actor* actor, float value);
void bhkNPCollisionObject_RemoveProperty(Actor* actor, uint32_t avId);

void TESHavokUtilities_PopTemporaryMass(Actor* actor)
{
    if (actor && bhkNPCollisionObject_HasProperty_float(actor, 0xcb30))
    {
        float value = 0.0f;
        bhkNPCollisionObject_GetProperty_float(actor, 0xcb30, &value);
        bhkNPCollisionObject_SetMass(actor, value);
        bhkNPCollisionObject_RemoveProperty(actor, 0xcb30);
    }
}
}   // namespace ns_TESHavokUtilities_PopTemporaryMass

// @f4 0x14063c320  shared/havok/TEShavokUtilities.cpp:532
uint8_t bhkNPCollisionObject_HasProperty_unsigned_int(void*, uint32_t);
void bhkNPCollisionObject_RemoveProperty(void*, uint32_t);

void TESHavokUtilities_ClearNonSelfDamagingThrownObject(void* object)
{
    if (object != 0) {
        if (bhkNPCollisionObject_HasProperty_unsigned_int(object, 0xcb31) != 0) {
            bhkNPCollisionObject_RemoveProperty(object, 0xcb31);
        }
    }
}

// @f4 0x14063c360  shared/havok/TEShavokUtilities.cpp:512
namespace ns_TESHavokUtilities_IsNonSelfDamagingThrownObject {
class bhkNPCollisionObject;
uint8_t bhkNPCollisionObject_HasProperty_unsigned_int(void*, uint32_t);

bool TESHavokUtilities_IsNonSelfDamagingThrownObject(bhkNPCollisionObject* apBody)
{
    if (apBody != 0) {
        if (bhkNPCollisionObject_HasProperty_unsigned_int(apBody, 0xcb31) != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_TESHavokUtilities_IsNonSelfDamagingThrownObject

// @f4 0x14063c390  shared/havok/TEShavokUtilities.cpp:520
struct TESHavokUtilities_GetNonSelfDamagingThrownObjectSource_Object;

bool bhkNPCollisionObject_HasProperty_unsigned_int(TESHavokUtilities_GetNonSelfDamagingThrownObjectSource_Object* object, uint32_t actorValue);
void bhkNPCollisionObject_GetProperty_unsigned_int(TESHavokUtilities_GetNonSelfDamagingThrownObjectSource_Object* object, uint32_t actorValue, uint32_t* result);

// Reads actor value 0xcb31 from the object when it has one, otherwise 0.
uint32_t TESHavokUtilities_GetNonSelfDamagingThrownObjectSource(TESHavokUtilities_GetNonSelfDamagingThrownObjectSource_Object* object)
{
    uint32_t value = 0;
    if (object && bhkNPCollisionObject_HasProperty_unsigned_int(object, 0xcb31)) {
        bhkNPCollisionObject_GetProperty_unsigned_int(object, 0xcb31, &value);
        return value;
    }
    return 0;
}

// @f4 0x14063c480  shared/havok/TEShavokUtilities.cpp:594
namespace ns_TESHavokUtilities_ClearPlayerGrabThrownObject {
class bhkNPCollisionObject;
uint8_t bhkNPCollisionObject_HasProperty_bool(void*, uint32_t);
void bhkNPCollisionObject_RemoveProperty(void*, uint32_t);

void TESHavokUtilities_ClearPlayerGrabThrownObject(bhkNPCollisionObject* apBody)
{
    if (apBody != 0) {
        if (bhkNPCollisionObject_HasProperty_bool(apBody, 0xcb32) != 0) {
            bhkNPCollisionObject_RemoveProperty(apBody, 0xcb32);
        }
    }
}
}   // namespace ns_TESHavokUtilities_ClearPlayerGrabThrownObject

// @f4 0x14063c4c0  shared/havok/TEShavokUtilities.cpp:585
uint8_t bhkNPCollisionObject_HasProperty_bool(void*, uint32_t);

bool TESHavokUtilities_IsPlayerGrabThrownObject(void* object)
{
    if (object != 0) {
        if (bhkNPCollisionObject_HasProperty_bool(object, 0xcb32) != 0) {
            return true;
        }
    }
    return false;
}

// @f4 0x14063c530  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:450
namespace ns_hknpClosestPointFuncs_convexVsConvex_TEShavokUtilities {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class hkRefCountedProperties;
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    hkRefCountedProperties* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f g_vectorfConstants_2_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_38_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_3_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_33_m128_f32_0;
extern "C" const float real_3fb33333;

extern "C" const __m128 hkMath_hkSse_floatThree;
extern "C" const __m128 hkMath_hkSse_floatHalf;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}

struct hknpCollisionQueryContext;

namespace anon {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x14063c530
void convexVsConvex(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_38_m128_f32_0);
        hkVector4f hi; hi.setXYZ_W(g_vectorfConstants_3_m128_f32_0, g_vectorfConstants_33_m128_f32_0);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f ty; ty.setBroadcast<1>(t);
            hkVector4f q1; q1.setSubMul(d1, ty, e1);
            hkVector4f tz; tz.setBroadcast<2>(t);
            hkVector4f tx; tx.setBroadcast<0>(t);
            hkVector4f q2; q2.setSubMul(d2, tz, e2);
            hkVector4f q0; q0.setSubMul(d0, tx, e0);

            q0.setSelect(q1.dot<3>(q1).greater(q0.dot<3>(q0)), q0, q1);
            q0.setSelect(q0.dot<3>(q0).less(q2.dot<3>(q2)), q0, q2);
            closest.setSub(p, q0);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(hkMath_hkSse_floatThree, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = real_3fb33333;
        input.m_coreCollisionTolerance.m_real = g_vectorfConstants_33_m128_f32_0.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon
}   // namespace ns_hknpClosestPointFuncs_convexVsConvex_TEShavokUtilities

// @f4 0x14063cf90  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:588
namespace ns_hknpClosestPointFuncs_externMeshVsShape_TEShavokUtilities {
class hknpCollisionQueryCollector;
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct hknpShapeKeyPath
{
    // Appends a child index in the next numBits bits; the unused low bits stay set.
    void Append(int index, int numBits)
    {
        int newSize = size + numBits;
        key = (key & hknpShapeKeyPath_usedBitsMaskTable[size]) | (((index + 1) << (sizeof(key) * 8 - newSize)) - 1);
        size += numBits;
    }

    unsigned int key;           // 0x00
    int size;                   // 0x04
};

// The query being run (0x38 bytes).
class hknpCollisionFilter;
class hknpShape;
class hknpBody;
struct hknpClosestPointsQuery
{
    hknpCollisionFilter* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    void* unk18;                // 0x18
    void* shape;                // 0x20
    void* unk28;                // 0x28
    hknpBody* unk30;                // 0x30
};

// The per-shape context of the query (0x60 bytes).
class hkTransformf;
class hknpShapeKeyMask;
struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    hknpBody* unk00;                // 0x00
    hknpShape* unk08;                // 0x08
    hknpShape* unk10;                // 0x10
    hknpShapeKeyPath path;     // 0x18
    hkTransformf* unk20;                // 0x20
    hknpShapeKeyMask* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

void hknpTriangleShape_setVertices(ChildShape* child, ChildData* data, ChildData* out0,
                   ChildData* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker* walker, hknpClosestPointsQuery* query, hknpShapeQueryInfo* context,
                   const Filter* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape_TEShavokUtilities(Walker* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
                   const Filter* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    Shape* shape = (Shape*)query.shape;
    ChildCollection* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData triangleVertices;
        children->GetChild(i, &triangleVertices);
        ChildShape* child = queryContext->childShape;
        ChildBounds bounds;
        hknpTriangleShape_setVertices(child, &triangleVertices, &bounds.lower, &bounds.upper);
        child->filterInfo = targetShape->filterInfo;

        hknpShapeQueryInfo triangleShapeInfo(queryShapeInfo);
        triangleShapeInfo.path.Append(i, shape->keyBits);

        hknpClosestPointsQuery childQuery = query;
        childQuery.shape = child;

        if (queryContext->listener)
        {
            unsigned short childKey = children->GetChildKey(i);
            queryContext->listener->OnChild(childKey, 4, queryShapeInfo.unk00, queryShapeInfo.unk08, shape, triangleShapeInfo.path.key, child,
                                      &childQuery.unk08);
        }
        hknpCollisionQueryDispatcherBase_getClosestPoints(queryContext->dispatcher, queryContext, &childQuery, &triangleShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    }
}
}   // namespace ns_hknpClosestPointFuncs_externMeshVsShape_TEShavokUtilities

// @f4 0x14063d1d0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:635
namespace ns_hknpClosestPointFuncs_compoundVsShape_TEShavokUtilities {
class hknpCollisionQueryCollector;
// stand-in: hkVector4 (Havok SIMD vector)
struct hkVector4 {
    hkVector4() {}
    hkVector4(const hkVector4& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// stand-in: hkTransform (rotation columns, then the translation)
struct hkTransformf {
    // sets this to the transform from the query space into the instance space (not bound yet)
    void hkTransformf_setMul(const hkTransformf& a, const hkTransformf& b);

    hkVector4 m_col[4];
};

// aTc = aTb * bTc
inline void SetMul(hkTransformf& out, const hkTransformf& aTb, const hkTransformf& bTc)
{
    const __m128 c0 = aTb.m_col[0].m_quad;
    const __m128 c1 = aTb.m_col[1].m_quad;
    const __m128 c2 = aTb.m_col[2].m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4& b = bTc.m_col[i];
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_col[i].m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.m_col[3].m_quad = _mm_add_ps(out.m_col[3].m_quad, aTb.m_col[3].m_quad);
}

extern const hkVector4 g_vectorfConstants_3_m128_f32_0;   // (1, 1, 1, 1)
extern const hkVector4 g_vectorfConstants_35_m128_f32_0;   // the scale tolerance
extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];  // key masks by the number of bits used

// stand-in: hknpShape
struct hknpShape {
    uint8_t pad00[0x12];
    uint8_t m_numShapeKeyBits;          // 12
    uint8_t pad13;
    float m_convexRadius;               // 14
};

// stand-in: hknpShapeInstance (0x80 bytes)
struct hknpShapeInstance {
    hkTransformf m_transform;            // 00 (w of the first column holds flags)
    hkVector4 m_scale;                  // 40
    const hknpShape* m_shape;           // 50
    uint16_t m_shapeTag;                // 58
    uint8_t pad5a[0x60 - 0x5a];
    uint8_t m_isFree;                   // 60
    uint8_t pad61[0x80 - 0x61];
};

// stand-in: hknpStaticCompoundShape
struct hknpStaticCompoundShape : hknpShape {
    uint8_t pad18[0x60 - 0x18];
    // walks the instances in use (free slots are skipped)
    struct Iterator {
        Iterator(const hknpStaticCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
        void next()
        {
            while (++m_index < m_shape.m_instanceCount) {
                if (!m_shape.m_instances[(int16_t)m_index].m_isFree)
                    return;
            }
            m_index = -1;
        }
        bool isValid() const { return m_index != -1; }
        int16_t getIndex() const { return (int16_t)m_index; }

        const hknpStaticCompoundShape& m_shape;
        int m_index;
    };

    hknpShapeInstance* m_instances;     // 60
    int m_instanceCount;                // 68
};

// stand-in: the shape key path of a query
struct hknpShapeKeyPath {
    // appends the key of a child to the path
    void appendSubKey(uint32_t subKey, uint8_t numBits)
    {
        const int newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }

    uint32_t m_key;
    int m_size;
};

// stand-in: hkPadSpu<T> (a plain wrapper on PC)
template <class T>
class hkPadSpu {
public:
    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    operator T() const { return m_storage; }
    T operator->() const { return m_storage; }

private:
    T m_storage;
};

// stand-in: hknpShapeQueryInfo
struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeAabb = other.m_shapeAabb;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeHasFlippedFaces = other.m_shapeHasFlippedFaces;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const void*> m_body;                 // 00
    hkPadSpu<const hknpShape*> m_rootShape;       // 08
    hkPadSpu<const hknpShape*> m_parentShape;     // 10
    hknpShapeKeyPath m_shapeKeyPath;    // 18
    hkPadSpu<const hkTransformf*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4 m_shapeScale;             // 40
    hkVector4 m_shapeScaleOffset;       // 50
};

// stand-in: the target of the query and its filter data
struct hknpQueryFilterData {
    uint64_t q0;
    uint64_t q1;
};

struct hknpClosestPointsQuery {
    uint64_t m_filter;                       // 00
    hknpQueryFilterData m_filterData;   // 08
    uint64_t q18;                       // 18
    const hknpShape* m_shape;           // 20
    uint64_t q28;                       // 28
    uint64_t m_body;                       // 30
};

// stand-in: hknpShapeTagCodec
struct hknpShapeTagCodec {
    virtual void vf00();
    virtual void vf08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void overrideInitialFilterData();
    virtual void decode(uint16_t shapeTag, int context, const void* body, const hknpShape* rootShape,
        const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData);
};

struct hknpCollisionQueryContext;

// stand-in: the dispatcher of shape queries
struct hknpCollisionQueryDispatcher {
    // runs the query against a shape (not bound yet)
    void hknpCollisionQueryDispatcherBase_getClosestPoints(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& target, const hknpShapeQueryInfo& targetInfo,
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransformf& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape_TEShavokUtilities(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape, const void* targetShapeFilterData, const void* targetShapeInfo, const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)query.m_shape;
    for (hknpStaticCompoundShape::Iterator iter(*shape); iter.isValid(); iter.next()) {
        const hknpShapeInstance& instance = shape->m_instances[iter.getIndex()];

        hkTransformf queryChildToTarget;
        queryChildToTarget.hkTransformf_setMul(queryToTarget, instance.m_transform);

        hkTransformf queryChildToWorld;
        SetMul(queryChildToWorld, *queryShapeInfo.m_shapeToWorld, instance.m_transform);

        const hknpShape* childShape = instance.m_shape;
        hknpShapeQueryInfo instanceShapeInfo = queryShapeInfo;
        instanceShapeInfo.m_shapeKeyPath.appendSubKey(iter.getIndex(), shape->m_numShapeKeyBits);
        instanceShapeInfo.m_shapeToWorld = &queryChildToWorld;
        instanceShapeInfo.m_shapeAabb = 0;
        instanceShapeInfo.m_shapeConvexRadius = childShape->m_convexRadius;

        __m128 scale = instance.m_scale.m_quad;
        __m128 diff = _mm_sub_ps(scale, g_vectorfConstants_3_m128_f32_0.m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        if ((_mm_movemask_ps(_mm_cmple_ps(diff, g_vectorfConstants_35_m128_f32_0.m_quad)) & 7) != 7) {
            instanceShapeInfo.m_shapeIsScaled = 1;
            instanceShapeInfo.m_shapeHasFlippedFaces = ~(instance.m_transform.m_col[0].m_quad.m128_u32[3] >> 5) & 1;
            instanceShapeInfo.m_shapeScale.m_quad = scale;
            instanceShapeInfo.m_shapeScaleOffset.m_quad = _mm_setzero_ps();
        }

        hknpClosestPointsQuery childQuery = query;
        childQuery.m_shape = childShape;
        if (queryContext->m_shapeTagCodec)
            queryContext->m_shapeTagCodec->decode(instance.m_shapeTag, 4, queryShapeInfo.m_body, queryShapeInfo.m_rootShape, shape,
                instanceShapeInfo.m_shapeKeyPath.m_key, childShape, &childQuery.m_filterData);

        queryContext->m_dispatcher->hknpCollisionQueryDispatcherBase_getClosestPoints(queryContext, childQuery, instanceShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
            queryChildToTarget, queryAndTargetSwapped, collector);
    }
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsShape_TEShavokUtilities

// @f4 0x14063d510  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:694
namespace ns_hknpClosestPointFuncs_compoundVsCompound_TEShavokUtilities {
struct hknpCollisionQueryContext;
void hknpClosestPointFuncs_getClosestPointsFlipped_TEShavokUtilities(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape_TEShavokUtilities(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound_TEShavokUtilities(hknpCollisionQueryContext* queryContext, DispatchSource* query, void* queryShapeInfo, DispatchField* targetShape, uint64_t targetShapeFilterData, uint64_t targetShapeInfo, uint64_t queryToTarget, bool queryAndTargetSwapped, uint64_t collector)
{
    if (query->unknown020->unknown012 > targetShape->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped_TEShavokUtilities(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    else
        hknpClosestPointFuncs_compoundVsShape_TEShavokUtilities(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsCompound_TEShavokUtilities

// @f4 0x14063d580  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:785
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCastShapeFuncs_castShapeConvex_TEShavokUtilities {
#define HK_DISABLE_MATH_CONSTRUCTORS

typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpQueryFilterData {
    hknpMaterialId m_materialId;             // 0x00
    hkUint16 m_pad02;                        // 0x02
    hkUint32 m_collisionFilterInfo;          // 0x04
    hkUint64 m_userData;                     // 0x08
};

struct hknpCollisionQuery {
    const class hknpCollisionFilter* m_filter; // 0x00
    hknpQueryFilterData m_filterData;          // 0x08
    hkUint8 m_levelOfDetail;                   // 0x18
    hkUint8 m_pad19[7];                        // 0x19
};

struct hknpShapeKeyPath {
    hkUint32 m_key;  // 0x00
    hkInt32 m_size;  // 0x04
};

class hknpBody {
public:
    hkTransformf m_transform;                 // 0x00
    hkUint32 m_flags;                         // 0x40
    hkUint32 m_collisionFilterInfo;           // 0x44
    const class hknpShape* m_shape;           // 0x48
    hkUint8 m_aabb[16];                       // 0x50
    hknpBodyId m_id;                          // 0x60
    __forceinline hknpBodyId getId() const { return m_id; }
    hkUint8 m_pad64[0x2c];                    // 0x64
};

class hkcdVertex : public hkVector4f {
};

struct hkRelArrayHeader {
    hkUint16 m_size;
    hkUint16 m_offset;
    __forceinline const hkcdVertex* begin() const {
        return reinterpret_cast<const hkcdVertex*>(
            reinterpret_cast<const char*>(this) + m_offset);
    }
};

class hknpConvexShape {
public:
    hkUint8 m_pad00[0x14];                    // 0x00
    hkFloat32 m_convexRadius;                 // 0x14
    hkUint8 m_pad18[0x18];                    // 0x18
    union {
        struct {
            hkUint16 m_numVertices;                   // 0x30
            hkUint16 m_verticesOffset;                // 0x32
        };
        hkRelArrayHeader m_vertices;
    };

    __forceinline const hkcdVertex* getVertices() const {
        return m_vertices.begin();
    }
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    const hknpConvexShape* m_shape;           // 0x20
    hkUint8 m_pad28[0x18];                    // 0x28
    hkVector4f m_ray;                         // 0x40
    hkUint8 m_pad50[0x10];                    // 0x50
    hkFloat32 m_maxExtraPenetration;          // 0x60
    hkFloat32 m_startFraction;                // 0x64
    hkFloat32 m_accuracy;                     // 0x68
};

class hknpShapeKeyMask;
struct hknpShapeQueryInfo {
    const hknpBody* m_body;                   // 0x00
    const class hknpShape* m_rootShape;       // 0x08
    const class hknpShape* m_parentShape;     // 0x10
    hknpShapeKeyPath m_shapeKeyPath;          // 0x18
    const hkTransformf* m_shapeToWorld;       // 0x20
    const hknpShapeKeyMask* m_scalingInternals;           // 0x28
    hkFloat32 m_scaledRadius;                 // 0x30
    hkBool32 m_isScaled;                      // 0x34
    hkUint64 m_pad38;                         // 0x38
    hkVector4f m_scale;                       // 0x40
    hkVector4f m_offset;                      // 0x50
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;                  // 0x00
        hknpMaterialId m_shapeMaterialId;     // 0x04
        hkUint16 m_pad06;                     // 0x06
        hkUint32 m_shapeKey;                  // 0x08
        hkUint32 m_shapeCollisionFilterInfo;  // 0x0c
        hkUint64 m_shapeUserData;             // 0x10

        __forceinline BodyInfo()
            : m_bodyId(0x7fffffff)
            , m_shapeKey(0xffffffffU)
        {
            m_shapeMaterialId = hknpMaterialId(0xffff);
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;                    // 0x00
    hkVector4f m_normal;                      // 0x10
    hkFloat32 m_fraction;                     // 0x20
    hkUint32 m_pad24;                         // 0x24
    BodyInfo m_queryBodyInfo;                 // 0x28
    BodyInfo m_hitBodyInfo;                   // 0x40
    hkUint64 m_queryType;                     // 0x58

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.402820018375656e38f;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset() = 0;                                  // 0x10
    virtual void addHit(const hknpCollisionResult& hit) = 0;   // 0x18
    virtual bool hasHit() const = 0;                           // 0x20
    virtual int getNumHits() const = 0;                        // 0x28
    virtual const hknpCollisionResult* getHits() const = 0;    // 0x30

    hkInt32 m_numHits;                        // 0x08
    hkSimdFloat32 m_earlyOutThreshold;        // 0x10
};

namespace hkcdGsk {
    enum GetClosestPointStatus {
        GET_CLOSEST_POINT_STATUS_OK = 0
    };

    struct GetClosestPointInput {
        hkTransformf m_aTb;                   // 0x00
        hkUint32 m_enableGjk;                 // 0x40
        hkUint32 m_pad44[3];                  // 0x44
        hkSimdFloat32 m_maxDistance;          // 0x50
        hkFloat32 m_tolerance;                // 0x60
        hkUint32 m_pad64[3];                  // 0x64
    };

    struct Cache {
        hkUint8 m_data[4];                    // 0x00
        hkUint8 m_gskFlags;                   // 0x04
    };

    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;             // 0x00
        hkVector4f m_normalInA;               // 0x10
        hkVector4f m_closestPointOnA;         // 0x20
    };

    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA,
        int numVertsA,
        const hkcdVertex* vertsB,
        int numVertsB,
        const GetClosestPointInput& input,
        Cache* __restrict cache,
        GetClosestPointOutput& output);
}

class hknpCollisionQueryContext;

extern "C" {
    extern const __m128 hkMath_hkSse_floatThree;
    extern const __m128 hkMath_hkSse_floatHalf;
}
static __forceinline __m128 quadRsqrt23(const __m128& r)
{
    const __m128 e = _mm_rsqrt_ps(r);
    const __m128 he = _mm_mul_ps(e, *&hkMath_hkSse_floatHalf);
    const __m128 ree = _mm_mul_ps(_mm_mul_ps(r, e), e);
    return _mm_mul_ps(he, _mm_sub_ps(*&hkMath_hkSse_floatThree, ree));
}

static __forceinline hkSimdFloat32 rsqrt23SetZero(const hkSimdFloat32& r)
{
    const __m128 equalsZero = _mm_cmple_ps(r.m_real, _mm_setzero_ps());
    hkSimdFloat32 rNonZero = r;
    const __m128 e = quadRsqrt23(rNonZero.m_real);
    hkSimdFloat32 out; out.m_real = _mm_andnot_ps(equalsZero, e);
    return out;
}

static __forceinline void setDiv12ZeroP_B(hkSimdFloat32& self, hkSimdFloat32Parameter a, hkSimdFloat32Parameter b, hkSimdFloat32Parameter z) {
    hkSimdFloat32 bNonZero = b;
    const hkSingleFloat32 equalsZero = _mm_cmpeq_ps(bNonZero.m_real, z.m_real);
    hkSingleFloat32 e;
    hkSimdReal_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_real = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP_B(hkVector4f& self, hkVector4fParameter a, hkVector4fParameter b, hkSimdFloat32Parameter z) {
    hkVector4f bNonZero = b;
    const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(bNonZero.m_quad, z.m_real);
    hkQuadFloat32 e;
    hkVector4_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_quad = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP(hkSimdFloat32& self, hkSimdFloat32Parameter a, hkSimdFloat32Parameter b, hkSimdFloat32Parameter z) {
    const hkSingleFloat32 equalsZero = _mm_cmpeq_ps(b.m_real, z.m_real);
    hkSimdFloat32 bNonZero = b;
    hkSingleFloat32 e;
    hkSimdReal_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_real = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP(hkVector4f& self, hkVector4fParameter a, hkVector4fParameter b, hkSimdFloat32Parameter z) {
    const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(b.m_quad, z.m_real);
    hkVector4f bNonZero = b;
    hkQuadFloat32 e;
    hkVector4_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_quad = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void closestPointOnTriangleRef(
    const hkVector4f& p,
    const hkcdVertex* targetVerts,
    hkVector4f& closestPoint,
    hkSimdFloat32Parameter zeroParam)
{
    hkVector4f zeroVec;
    zeroVec.setXYZ_W(
        hkVector4f::getConstant<HK_QUADREAL_0>(),
        hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>());
    hkVector4f oneVec;
    oneVec.setXYZ_W(
        hkVector4f::getConstant<HK_QUADREAL_1>(),
        hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());

    const hkVector4f v0 = targetVerts[0];
    const hkVector4f v1 = targetVerts[1];
    const hkVector4f v2 = targetVerts[2];

    hkVector4f e01; e01.setSub(v1, v0);
    hkVector4f e12; e12.setSub(v2, v1);
    hkVector4f e20; e20.setSub(v0, v2);
    hkVector4f p0; p0.setSub(p, v0);
    hkVector4f p2; p2.setSub(p, v2);
    hkVector4f p1; p1.setSub(p, v1);

    hkVector4f n; n.setCross(e01, e12);
    hkVector4f c0; c0.setCross(e01, p0);
    hkVector4f c1; c1.setCross(e12, p1);
    hkVector4f c2; c2.setCross(e20, p2);

    hkVector4f dots;
    hkVector4fUtil::dot3_3vs3(c0, n, c1, n, c2, n, dots);

    if (dots.greater(zeroVec).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        const hkSimdFloat32 nLenSq = n.lengthSquared<3>();
        const hkSimdFloat32 nDotP0 = n.dot<3>(p0);
        hkSimdFloat32 d;
        setDiv12ZeroP_B(d, nDotP0, nLenSq, zeroParam);
        closestPoint.setSubMul(p, n, d);
    } else {
        hkVector4f edgeLenSq;
        hkVector4fUtil::dot3_3vs3(e01, e01, e12, e12, e20, e20, edgeLenSq);
        hkVector4f edgeDots;
        hkVector4fUtil::dot3_3vs3(p0, e01, p1, e12, p2, e20, edgeDots);

        hkVector4f t;
        setDiv12ZeroP_B(t, edgeDots, edgeLenSq, zeroParam);
        hkVector4fComparison cmp = t.less(oneVec);
        t.setSelect(cmp, t, oneVec);
        t.setMax(zeroVec, t);

        hkVector4f d1; d1.setSubMul(p1, e12, t.getComponent<1>());
        hkVector4f d2; d2.setSubMul(p2, e20, t.getComponent<2>());
        hkVector4f d0; d0.setSubMul(p0, e01, t.getComponent<0>());

        const hkSimdFloat32 len0 = d0.lengthSquared<3>();
        const hkSimdFloat32 len1 = d1.lengthSquared<3>();
        hkVector4fComparison cmp01 = len0.less(len1);
        hkVector4f bestD;
        bestD.setSelect(cmp01, d0, d1);
        const hkSimdFloat32 len2 = d2.lengthSquared<3>();
        const hkSimdFloat32 lenBest = bestD.lengthSquared<3>();
        hkVector4fComparison cmp2 = lenBest.less(len2);
        bestD.setSelect(cmp2, bestD, d2);
        closestPoint.setSub(p, bestD);
    }
}

static __forceinline bool sphereVsTriangleStep(
    const hkTransformf& curBToA,
    const hkcdVertex* queryVerts,
    const hkcdVertex* targetVerts,
    const hkSimdFloat32& zero,
    const hkSimdFloat32& combinedRadius,
    const hkSimdFloat32& radB,
    hkSimdFloat32& bestFrac,
    hkVector4f& hitPos,
    hkVector4f& hitNormal)
{
    hkVector4f b0; b0.setMul(curBToA.getColumn<0>(), queryVerts[0].getComponent<0>());
    hkVector4f b1; b1.setMul(curBToA.getColumn<1>(), queryVerts[0].getComponent<1>());
    hkVector4f b2; b2.setMul(curBToA.getColumn<2>(), queryVerts[0].getComponent<2>());
    hkVector4f p;
    p.setAdd(b0, b1);
    p.add(b2);
    p.add(curBToA.getTranslation());
    hkVector4f closestPoint;
    closestPointOnTriangleRef(p, targetVerts, closestPoint, zero);
    hkVector4f normalInA;
    normalInA.setSub(p, closestPoint);
    const hkSimdFloat32 len2 = normalInA.lengthSquared<3>();
    const hkSimdFloat32 lenInv = rsqrt23SetZero(len2);
    normalInA.mul(lenInv);
    const hkSimdFloat32 rawDist = len2 * lenInv;
    hkSimdFloat32 dist;
    dist.setSub(rawDist, combinedRadius);
    if (dist >= bestFrac) {
        return false;
    }
    hitPos.setAddMul(closestPoint, normalInA, radB);
    hitNormal = normalInA;
    bestFrac = dist;
    return true;
}

static __forceinline void loadBothRadiiSwapOrder(
    hkFloat32 t, hkFloat32 q,
    hkSimdFloat32& combined, hkSimdFloat32& radB)
{
    __m128 tb = _mm_load_ss(&t);
    __m128 qa = _mm_load_ss(&q);
    qa = _mm_shuffle_ps(qa, qa, 0);
    tb = _mm_shuffle_ps(tb, tb, 0);
    radB.m_real = tb;
    combined.m_real = _mm_add_ps(qa, tb);
}

static __forceinline hkSimdFloat32 byvalFromFloat(hkFloat32 val)
{
    return hkSimdFloat32::fromFloat(val);
}

static __forceinline hkSimdFloat32 simdFromFloatVal(hkFloat32 val)
{
    hkSimdFloat32 r;
    r.m_real = _mm_set1_ps(val);
    return r;
}

static __forceinline const hkcdVertex* scaleVerticesPtr(
    const hkcdVertex* srcVerts,
    int numVerts,
    const hknpShapeQueryInfo& info)
{
    hkcdVertex* dst = hkAllocateStack<hkcdVertex>(numVerts);
    const hkcdVertex* src = srcVerts;
    hkInt64 n = numVerts;
    if (numVerts > 0) {
        hkInt64 diff = reinterpret_cast<const char*>(dst) - reinterpret_cast<const char*>(src);
        do {
            const __m128 sc = _mm_load_ps(reinterpret_cast<const float*>(&info.m_scale));
            const hkcdVertex cur = *src;
            hkVector4f v;
            v.m_quad = _mm_mul_ps(sc, cur.m_quad);
            v.add(info.m_offset);
            reinterpret_cast<hkcdVertex*>(const_cast<char*>(reinterpret_cast<const char*>(src) + diff))->setXYZ_W(v, cur);
            ++src;
            --n;
        } while (n != 0);
    }
    return dst;
}

static __forceinline void freeScaledVertices(
    const hkcdVertex* verts,
    int numVerts,
    const hknpShapeQueryInfo& info)
{
    if (info.m_isScaled) {
        hkDeallocateStack<hkcdVertex>(const_cast<hkcdVertex*>(verts), numVerts);
    }
}

static __forceinline void fillCollisionResult(
    hknpCollisionResult& hit,
    const hkVector4f& posLocal,
    const hkVector4f& normalLocal,
    hkSimdFloat32Parameter fraction,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpConvexShape* targetShape,
    const hknpQueryFilterData& targetFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    hkUint64 queryType)
{
    (void)targetShape;
    hit.m_queryType = queryType;
    hit.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld, posLocal);
    hit.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), normalLocal);
    hit.m_fraction = fraction.getReal();
    {
        const hknpBodyId& qBodyId = queryShapeInfo.m_body ? queryShapeInfo.m_body->getId() : hknpBodyId(0x7fffffff);
        hit.m_queryBodyInfo.m_bodyId = qBodyId;
    }
    hit.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
    hit.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
    hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
    hit.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;
    {
        const hknpBodyId& tBodyId = targetShapeInfo.m_body ? targetShapeInfo.m_body->getId() : hknpBodyId(0x7fffffff);
        hit.m_hitBodyInfo.m_bodyId = tBodyId;
    }
    hit.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
    hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
    hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
    hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
}

// src: PC_PDB_2019 0x14063d580
void hknpCastShapeFuncs_castShapeConvex_TEShavokUtilities(
    hknpCollisionQueryContext* /*queryContext*/,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpConvexShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool /*queryAndTargetSwapped*/,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    bool hitFound = false;
    const hknpConvexShape* queryShape = query.m_shape;
    hkTransformf curBToA = queryToTarget;
    hkSimdFloat32 bestFrac = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    const hkcdVertex* queryVerts = queryShape->getVertices();
    int numTargetVerts = targetShape->m_numVertices;
    hkSimdFloat32 frac; frac.setZero();
    hkSimdFloat32 maxPen = byvalFromFloat(query.m_maxExtraPenetration);
    hkFloat32 targetRadius = targetShape->m_convexRadius;
    int numQueryVerts = queryShape->m_numVertices;
    hkVector4f hitNormal; hitNormal.setZero();
    hkSimdFloat32 zero; zero.setZero();
    hkFloat32 queryRadius = queryShape->m_convexRadius;
    hkVector4f hitPos; hitPos.setZero();
    const hkcdVertex* targetVerts = targetShape->getVertices();
    hkSimdFloat32 startThresh = byvalFromFloat(query.m_startFraction);
    if (queryShapeInfo.m_isScaled) {
        queryVerts = scaleVerticesPtr(queryVerts, numQueryVerts, queryShapeInfo);
        queryRadius = queryShapeInfo.m_scaledRadius;
    }
    if (targetShapeInfo.m_isScaled) {
        targetVerts = scaleVerticesPtr(targetVerts, numTargetVerts, targetShapeInfo);
        targetRadius = targetShapeInfo.m_scaledRadius;
    }

    int iter = 0;
    hkSimdFloat32 radB, combinedRadius;
    loadBothRadiiSwapOrder(targetRadius, queryRadius, combinedRadius, radB);

    do {
        if (numQueryVerts == 1 && numTargetVerts == 3) {
            if (!sphereVsTriangleStep(curBToA, queryVerts, targetVerts, zero, combinedRadius, radB, bestFrac, hitPos, hitNormal)) {
                break;
            }
        } else {
            hkcdGsk::GetClosestPointInput input;
            input.m_maxDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
            input.m_aTb = curBToA;
            input.m_enableGjk = 1;
            input.m_tolerance = 1.4f;

            hkcdGsk::Cache cache;
            *reinterpret_cast<hkUint32*>(cache.m_data) = 0;
            cache.m_gskFlags = 0x41;

            hkcdGsk::GetClosestPointOutput result;
            hkcdGsk::GetClosestPointStatus st = hkcdGsk::getClosestPoint(
                targetVerts, numTargetVerts,
                queryVerts, numQueryVerts,
                input, &cache, result);
            hkSimdFloat32 dist;
            dist.setSub(result.m_distance, combinedRadius);
            if (st > 4 || dist >= bestFrac) {
                break;
            }
            hitPos.setSubMul(result.m_closestPointOnA, result.m_normalInA, radB);
            hitNormal.setNeg<4>(result.m_normalInA);
            bestFrac = dist;
        }

        hkSimdFloat32 accuracy = byvalFromFloat(query.m_accuracy);
        hkSimdFloat32 distWithAcc;
        distWithAcc.setAdd(bestFrac, accuracy);

        if (iter == 0 && startCollector != 0 && bestFrac <= startThresh) {
            hknpCollisionResult hit;
            fillCollisionResult(
                hit, hitPos, hitNormal, bestFrac,
                query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, 4);
            startCollector->addHit(hit);
        }

        if (distWithAcc <= maxPen) {
            hitFound = true;
            break;
        }
        curBToA.getTranslation() = query.m_ray;
        hkSimdFloat32 proj = curBToA.getTranslation().dot3(hitNormal);
        if (proj >= zero) {
            break;
        }
        hkSimdFloat32 step;
        step.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(distWithAcc, proj);
        hkSimdFloat32 nextFrac;
        nextFrac.setSub(frac, step);
        if (nextFrac > collector->m_earlyOutThreshold) {
            break;
        }
        curBToA.getTranslation().mul(nextFrac);
        curBToA.getTranslation().add(queryToTarget.getTranslation());
        frac = nextFrac;
        ++iter;
    } while (iter < 0x100);

    freeScaledVertices(targetVerts, numTargetVerts, targetShapeInfo);
    freeScaledVertices(queryVerts, numQueryVerts, queryShapeInfo);

    if (hitFound) {
        hknpCollisionResult hit;
        fillCollisionResult(
            hit, hitPos, hitNormal, frac,
            query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, 2);
        collector->addHit(hit);
    }
}
}   // namespace ns_hknpCastShapeFuncs_castShapeConvex_TEShavokUtilities
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14063e400  shared/havok/TEShavokUtilities.cpp:304
uint64_t bhkNPCollisionObject_GetShape(uint64_t);
uint64_t bhkUtilFunctions_GetTriangleCountOfShape(uint64_t);

uint32_t TEShavokUtilities_lambda_b390bd1b_operator_call(uint64_t self, uint64_t apColObj)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t callResult1 = bhkNPCollisionObject_GetShape(apColObj);
    const uint64_t callResult2 = bhkUtilFunctions_GetTriangleCountOfShape(callResult1);
    *reinterpret_cast<uint32_t*>(value1) = (*reinterpret_cast<const uint32_t*>(value1) + static_cast<uint32_t>(callResult2));
    return 0;
}

// @f4 0x14063e440  shared/havok/TEShavokUtilities.cpp:369
namespace ns_TEShavokUtilities_lambda_622235e1_operator_call {
struct hknpBody
{
	char pad00[0x40];
	uint32_t m_flags;             // 0x40
};

struct Counts
{
	uint32_t a;     // 0x0
	uint32_t b;     // 0x4
	uint32_t c;     // 0x8
};

struct Obj;
hknpBody* bhkNPCollisionObject_GetBody(Obj* obj);
int* bhkNPCollisionObject_GetBodyId(Obj* obj, int* out);

struct Holder
{
	Counts* counts;
	int TEShavokUtilities_lambda_622235e1_operator_call(Obj* obj);
};

int Holder::TEShavokUtilities_lambda_622235e1_operator_call(Obj* apColObj)
{
	int value;
	if (*bhkNPCollisionObject_GetBodyId(apColObj, &value) != 0x7fffffff) {
		hknpBody* info = bhkNPCollisionObject_GetBody(apColObj);
		if (info) {
			uint32_t flags = info->m_flags;
			if (flags & 1)
				++counts->c;
			else if (flags & 4)
				++counts->b;
			else
				++counts->a;
		}
	}
	return BSVisit::Continue;
}
}   // namespace ns_TEShavokUtilities_lambda_622235e1_operator_call

// @f4 0x14063e4d0  shared/havok/TEShavokUtilities.cpp:399
namespace ns_TEShavokUtilities_lambda_499c6ed8_operator_call {
float bhkNPCollisionObject_GetMass(uint64_t);

uint32_t TEShavokUtilities_lambda_499c6ed8_operator_call(uint64_t self, uint64_t apColObj)
{
    if (!(apColObj == 0)) {
        const uint64_t value91 = *reinterpret_cast<const uint64_t*>(apColObj + 0x10);
        if (!(value91 == 0)) {
            const uint8_t value181 = *reinterpret_cast<const uint8_t*>(value91 + 0x108);
            if (!((value181 & 1) != 0)) {
                const uint64_t value321 = *reinterpret_cast<const uint64_t*>(self);
                const float callResult381 = bhkNPCollisionObject_GetMass(apColObj);
                const float value431 = *reinterpret_cast<const float*>(value321);
                *reinterpret_cast<float*>(value321) = (callResult381 + value431);
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_TEShavokUtilities_lambda_499c6ed8_operator_call

// @f4 0x14063eb00  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TEShavokUtilities_lambda_dcd4d85f_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x14063eb80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TEShavokUtilities_lambda_16ae1485_operator_call {
extern char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* registry, void* item, uint32_t value);

struct ItemRegisterVisitor {
    uint32_t value;

    bool operator()(void* const& item) const;
};

// src: reasoned name (visitor: registers each non-null item with the global registry; never stops the walk)
bool ItemRegisterVisitor::operator()(void* const& item) const
{
    if (item)
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, item, value);
    return false;
}
}   // namespace ns_TEShavokUtilities_lambda_16ae1485_operator_call

// @f4 0x14063ec10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TEShavokUtilities_lambda_88ea4e13_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool TEShavokUtilities_lambda_88ea4e13_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TEShavokUtilities_lambda_88ea4e13_operator_call

// @f4 0x14063ec60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TEShavokUtilities_lambda_88ea4e13_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TEShavokUtilities_lambda_88ea4e13_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TEShavokUtilities_lambda_88ea4e13_helper_func_cdecl

// @f4 0x14063ece0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TEShavokUtilities_lambda_3a4f4276_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x14063ed00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TEShavokUtilities_lambda_3a4f4276_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TEShavokUtilities_lambda_3a4f4276_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TEShavokUtilities_lambda_3a4f4276_helper_func_cdecl

// @f4 0x14063ed30  bshavok/bhkNPCollisionObject.h:292
namespace ns_bhkNPCollisionObject_GetProperty_unsigned_int {
struct hknpBodyId
{
    enum { INVALID = 0x7fffffff };
    bool isValid() const { return m_value != INVALID; }
    uint32_t m_value;
};

class hknpThreadSafetyCheck
{
public:
    // acquireReadAccess
    void hknpThreadSafetyCheck_acquireReadAccess() throw();
    // releaseReadAccess
    void hknpThreadSafetyCheck_releaseReadAccess() throw();
};

namespace hknpBodyManager
{
struct PropertyBuffer
{
    char pad00[8];
    uint32_t* m_occupancy;          // 0x08
    char pad10[8];
    uint32_t m_numEntries;          // 0x18
    char pad1c[4];
    char* m_data;                   // 0x20

    bool isOccupied(uint32_t id) const { return (m_occupancy[(int)id >> 5] >> (id & 0x1f)) & 1; }
};
}

template <class K> struct hkMapOperations {};

template <class K, class V, class Ops>
class hkMapBase
{
public:
    // getWithDefault
    V hkMapBase_getWithDefault_ushort(K key, V def) const throw();
    void* m_elem;
    uint32_t m_numElems;
    uint32_t m_hashMod;
};

class hknpBSWorld
{
public:
    char pad000[0x58];
    hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer*, hkMapOperations<unsigned short> > m_propertyMap;   // 0x58
    char pad068[0x690 - 0x68];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690

    struct ReadLock
    {
        ReadLock(hknpThreadSafetyCheck& c) : m_check(c) { m_check.hknpThreadSafetyCheck_acquireReadAccess(); }
        ~ReadLock() { m_check.hknpThreadSafetyCheck_releaseReadAccess(); }
        hknpThreadSafetyCheck& m_check;
    };
    template <class T>
    __forceinline T* getProp(hknpBodyId id, unsigned short key) const
    {
        hknpBodyManager::PropertyBuffer* buffer = m_propertyMap.hkMapBase_getWithDefault_ushort(key, 0);
        if (buffer && buffer->m_numEntries > id.m_value && buffer->isOccupied(id.m_value))
            return (T*)buffer->m_data + id.m_value;
        return 0;
    }
    template <class T>
    __forceinline T* getBodyProperty(hknpBodyId id, unsigned short key) const
    {
        ReadLock lock(m_threadSafetyCheck);
        return getProp<T>(id, key);
    }
};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* bhkPhysicsSystem_getWorld() const throw();   // getWorld
};

template <class T>
class NiPointer { public: T* m_pObject; };

class bhkNPCollisionObject
{
public:
    bool bhkNPCollisionObject_GetProperty_unsigned_int(unsigned short key, unsigned int& arPropOut) const;
    hknpBodyId bhkNPCollisionObject_GetBodyId() const throw();   // GetBodyId

    char pad00[0x20];
    NiPointer<bhkPhysicsSystem> spSystem;       // 0x20
    uint32_t uiSystemBodyIdx;                   // 0x28
};

// addr: 0x14063ed30
// src: public symbol name, PC_PDB_2019 0x14063ed30
// bhkNPCollisionObject::GetProperty<unsigned int>(key, arPropOut)
bool bhkNPCollisionObject::bhkNPCollisionObject_GetProperty_unsigned_int(unsigned short key, unsigned int& arPropOut) const
{
    uint32_t* prop = 0;
    hknpBodyId bodyId = bhkNPCollisionObject_GetBodyId();
    if (bodyId.isValid())
    {
        prop = spSystem.m_pObject->bhkPhysicsSystem_getWorld()->getBodyProperty<uint32_t>(bodyId, key);
        if (prop)
            arPropOut = *prop;
    }
    return prop != 0;
}
}   // namespace ns_bhkNPCollisionObject_GetProperty_unsigned_int

// @f4 0x14063ee00  bshavok/bhkNPCollisionObject.h:292
namespace ns_bhkNPCollisionObject_GetProperty_float {
struct hknpBodyId
{
    enum { INVALID = 0x7fffffff };
    bool isValid() const { return m_value != INVALID; }
    uint32_t m_value;
};

class hknpThreadSafetyCheck
{
public:
    // acquireReadAccess
    void hknpThreadSafetyCheck_acquireReadAccess() throw();
    // releaseReadAccess
    void hknpThreadSafetyCheck_releaseReadAccess() throw();
};

namespace hknpBodyManager
{
struct PropertyBuffer
{
    char pad00[8];
    uint32_t* m_occupancy;          // 0x08
    char pad10[8];
    uint32_t m_numEntries;          // 0x18
    char pad1c[4];
    char* m_data;                   // 0x20

    bool isOccupied(uint32_t id) const { return (m_occupancy[(int)id >> 5] >> (id & 0x1f)) & 1; }
};
}

template <class K> struct hkMapOperations {};

template <class K, class V, class Ops>
class hkMapBase
{
public:
    // getWithDefault
    V hkMapBase_getWithDefault_ushort(K key, V def) const throw();
    void* m_elem;
    uint32_t m_numElems;
    uint32_t m_hashMod;
};

class hknpBSWorld
{
public:
    char pad000[0x58];
    hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer*, hkMapOperations<unsigned short> > m_propertyMap;   // 0x58
    char pad068[0x690 - 0x68];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690

    struct ReadLock
    {
        ReadLock(hknpThreadSafetyCheck& c) : m_check(c) { m_check.hknpThreadSafetyCheck_acquireReadAccess(); }
        ~ReadLock() { m_check.hknpThreadSafetyCheck_releaseReadAccess(); }
        hknpThreadSafetyCheck& m_check;
    };
    template <class T>
    __forceinline T* getProp(hknpBodyId id, unsigned short key) const
    {
        hknpBodyManager::PropertyBuffer* buffer = m_propertyMap.hkMapBase_getWithDefault_ushort(key, 0);
        if (buffer && buffer->m_numEntries > id.m_value && buffer->isOccupied(id.m_value))
            return (T*)buffer->m_data + id.m_value;
        return 0;
    }
    template <class T>
    __forceinline T* getBodyProperty(hknpBodyId id, unsigned short key) const
    {
        ReadLock lock(m_threadSafetyCheck);
        return getProp<T>(id, key);
    }
};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* bhkPhysicsSystem_getWorld() const throw();   // getWorld
};

template <class T>
class NiPointer { public: T* m_pObject; };

class bhkNPCollisionObject
{
public:
    bool bhkNPCollisionObject_GetProperty_float(unsigned short key, unsigned int& arPropOut) const;
    hknpBodyId bhkNPCollisionObject_GetBodyId() const throw();   // GetBodyId

    char pad00[0x20];
    NiPointer<bhkPhysicsSystem> spSystem;       // 0x20
    uint32_t uiSystemBodyIdx;                   // 0x28
};

// addr: 0x14063ed30
// src: public symbol name, PC_PDB_2019 0x14063ed30
// bhkNPCollisionObject::GetProperty<unsigned int>(key, arPropOut)
bool bhkNPCollisionObject::bhkNPCollisionObject_GetProperty_float(unsigned short key, unsigned int& arPropOut) const
{
    uint32_t* prop = 0;
    hknpBodyId bodyId = bhkNPCollisionObject_GetBodyId();
    if (bodyId.isValid())
    {
        prop = spSystem.m_pObject->bhkPhysicsSystem_getWorld()->getBodyProperty<uint32_t>(bodyId, key);
        if (prop)
            arPropOut = *prop;
    }
    return prop != 0;
}
}   // namespace ns_bhkNPCollisionObject_GetProperty_float

// @f4 0x14063f110  bshavok/bhkNPCollisionObject.h:316
namespace ns_bhkNPCollisionObject_SetProperty_unsigned_int {
// addr: 0x14063f190
// src: public symbol names, PC_PDB_2019 0x14063f190

struct BodyId {
    unsigned int value;
    BodyId() {}
};

struct ThreadSafetyCheck {
    uint8_t unk00[8];
};

struct BodyManager {
    uint8_t unk00[0x680];
};

struct World {
    uint8_t unk00[0x10];
    BodyManager bodyManager;
    ThreadSafetyCheck threadSafety;
};

struct PhysicsSystem;

struct bhkNPCollisionObject {
    uint8_t unk00[0x20];
    PhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;
    BodyId bhkNPCollisionObject_GetBodyId() const throw();
    bool bhkNPCollisionObject_SetProperty_unsigned_int(unsigned short key, const float& arProp);
};

World* bhkPhysicsSystem_accessWorld(PhysicsSystem* system) throw();
void hknpThreadSafetyCheck_acquireWriteAccess(ThreadSafetyCheck* check) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(ThreadSafetyCheck* check) throw();
void hknpBodyManager_setProperty_unsigned_int(BodyManager* manager, BodyId id, unsigned short key, const float& value) throw();

struct WriteGuard {
    ThreadSafetyCheck& check;
    WriteGuard(ThreadSafetyCheck& c) : check(c) { hknpThreadSafetyCheck_acquireWriteAccess(&check); }
    ~WriteGuard() { hknpThreadSafetyCheck_releaseWriteAccess(&check); }
};

bool bhkNPCollisionObject::bhkNPCollisionObject_SetProperty_unsigned_int(unsigned short key, const float& arProp)
{
    BodyId tmp = bhkNPCollisionObject_GetBodyId();
    BodyId bodyId = tmp;
    if (bodyId.value != 0x7fffffff) {
        World* world = bhkPhysicsSystem_accessWorld(spSystem);
        WriteGuard guard(world->threadSafety);
        hknpBodyManager_setProperty_unsigned_int(&world->bodyManager, bodyId, key, arProp);
    }
    return false;
}
}   // namespace ns_bhkNPCollisionObject_SetProperty_unsigned_int

// @f4 0x14063f190  bshavok/bhkNPCollisionObject.h:316
namespace ns_bhkNPCollisionObject_SetProperty_float {
// addr: 0x14063f190
// src: public symbol names, PC_PDB_2019 0x14063f190

struct BodyId {
    unsigned int value;
    BodyId() {}
};

struct ThreadSafetyCheck {
    uint8_t unk00[8];
};

struct BodyManager {
    uint8_t unk00[0x680];
};

struct World {
    uint8_t unk00[0x10];
    BodyManager bodyManager;
    ThreadSafetyCheck threadSafety;
};

struct PhysicsSystem;

struct bhkNPCollisionObject {
    uint8_t unk00[0x20];
    PhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;
    BodyId bhkNPCollisionObject_GetBodyId() const throw();
    bool bhkNPCollisionObject_SetProperty_float(unsigned short key, const float& arProp);
};

World* bhkPhysicsSystem_accessWorld(PhysicsSystem* system) throw();
void hknpThreadSafetyCheck_acquireWriteAccess(ThreadSafetyCheck* check) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(ThreadSafetyCheck* check) throw();
void hknpBodyManager_setProperty_float(BodyManager* manager, BodyId id, unsigned short key, const float& value) throw();

struct WriteGuard {
    ThreadSafetyCheck& check;
    WriteGuard(ThreadSafetyCheck& c) : check(c) { hknpThreadSafetyCheck_acquireWriteAccess(&check); }
    ~WriteGuard() { hknpThreadSafetyCheck_releaseWriteAccess(&check); }
};

bool bhkNPCollisionObject::bhkNPCollisionObject_SetProperty_float(unsigned short key, const float& arProp)
{
    BodyId tmp = bhkNPCollisionObject_GetBodyId();
    BodyId bodyId = tmp;
    if (bodyId.value != 0x7fffffff) {
        World* world = bhkPhysicsSystem_accessWorld(spSystem);
        WriteGuard guard(world->threadSafety);
        hknpBodyManager_setProperty_float(&world->bodyManager, bodyId, key, arProp);
    }
    return false;
}
}   // namespace ns_bhkNPCollisionObject_SetProperty_float

// @f4 0x14063f210  bshavok/bhkNPCollisionObject.h:316
namespace ns_bhkNPCollisionObject_SetProperty_bool {
// addr: 0x14063f190
// src: public symbol names, PC_PDB_2019 0x14063f190

struct BodyId {
    unsigned int value;
    BodyId() {}
};

struct ThreadSafetyCheck {
    uint8_t unk00[8];
};

struct BodyManager {
    uint8_t unk00[0x680];
};

struct World {
    uint8_t unk00[0x10];
    BodyManager bodyManager;
    ThreadSafetyCheck threadSafety;
};

struct PhysicsSystem;

struct bhkNPCollisionObject {
    uint8_t unk00[0x20];
    PhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;
    BodyId bhkNPCollisionObject_GetBodyId() const throw();
    bool bhkNPCollisionObject_SetProperty_bool(unsigned short key, const float& arProp);
};

World* bhkPhysicsSystem_accessWorld(PhysicsSystem* system) throw();
void hknpThreadSafetyCheck_acquireWriteAccess(ThreadSafetyCheck* check) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(ThreadSafetyCheck* check) throw();
void hknpBodyManager_setProperty_bool(BodyManager* manager, BodyId id, unsigned short key, const float& value) throw();

struct WriteGuard {
    ThreadSafetyCheck& check;
    WriteGuard(ThreadSafetyCheck& c) : check(c) { hknpThreadSafetyCheck_acquireWriteAccess(&check); }
    ~WriteGuard() { hknpThreadSafetyCheck_releaseWriteAccess(&check); }
};

bool bhkNPCollisionObject::bhkNPCollisionObject_SetProperty_bool(unsigned short key, const float& arProp)
{
    BodyId tmp = bhkNPCollisionObject_GetBodyId();
    BodyId bodyId = tmp;
    if (bodyId.value != 0x7fffffff) {
        World* world = bhkPhysicsSystem_accessWorld(spSystem);
        WriteGuard guard(world->threadSafety);
        hknpBodyManager_setProperty_bool(&world->bodyManager, bodyId, key, arProp);
    }
    return false;
}
}   // namespace ns_bhkNPCollisionObject_SetProperty_bool

// @f4 0x14063f290  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_499c6ed8 {
struct Node;
struct Leaf;

class NiAVObject {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node* AsNode();
};

class NiObject {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void* UnkC8();
};

struct Node {
    uint8_t unk00[0x100];
    NiObject* sub;
    uint8_t unk108[0x20];
    NiAVObject** children;
    uint16_t capacity;
    uint16_t count;
};

struct SubInner {
    uint8_t unk00[0x10];
    void* unk10;
};

struct SubInner2 {
    uint8_t unk00[0x108];
    uint8_t flags;
};

float bhkNPCollisionObject_GetMass(NiObject* sub);

int BSVisit_TraverseScenegraphNPCollision_lambda_499c6ed8(NiAVObject* apAVObject, float** visitor)
{
    int result = 0;
    if (apAVObject) {
        NiObject* sub = ((Node*)apAVObject)->sub;
        if (sub) {
            if (sub->UnkC8()) {
                SubInner* inner = (SubInner*)sub;
                if (inner->unk10) {
                    SubInner2* inner2 = (SubInner2*)inner->unk10;
                    if (!(inner2->flags & 1)) {
                        float* target = *visitor;
                        float value = bhkNPCollisionObject_GetMass(sub);
                        *target = *target + value;
                    }
                }
                result = 0;
            }
        }

        Node* node = apAVObject->AsNode();
        if (node) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphNPCollision_lambda_499c6ed8(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_499c6ed8

// @f4 0x14063f370  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4e443c26 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int TEShavokUtilities_lambda_4e443c26_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_4e443c26(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = TEShavokUtilities_lambda_4e443c26_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_4e443c26(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4e443c26

// @f4 0x14063f450  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_622235e1 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int TEShavokUtilities_lambda_622235e1_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_622235e1(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = TEShavokUtilities_lambda_622235e1_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_622235e1(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_622235e1

// @f4 0x14063f530  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_b390bd1b {
extern "C" void* bhkNPCollisionObject_GetShape(void* c);
extern "C" uint32_t bhkUtilFunctions_GetTriangleCountOfShape(void* p);

struct NiNode;
struct NiCollisionObject {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void* Check();

};
struct NiAVObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual NiNode* IsNode();
    uint8_t pad08[0xf8];
    NiCollisionObject* colObj;
};
struct NiNode : public NiAVObject {
    uint8_t pad108[0x20];
    NiAVObject** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor {
    uint32_t* pTotal;
    uint32_t operator()(NiCollisionObject* c) const {
        *pTotal += bhkUtilFunctions_GetTriangleCountOfShape(bhkNPCollisionObject_GetShape(c));
        return 0;
    }
};

// Recursively traverses scenegraph collision objects and applies the visitor.
// src: PC_PDB_2019 0x14063f530
uint32_t Traverse(NiAVObject* apAVObject, Functor& visitor) {
    uint32_t res = 0;
    if (apAVObject) {
        NiCollisionObject* col = apAVObject->colObj;
        if (col && col->Check()) {
            res = visitor(col);
        }
        NiNode* node = apAVObject->IsNode();
        if (node) {
            uint32_t count = node->childrenCount;
            for (uint32_t i = 0; i < count && res != 1; ++i) {
                NiAVObject* child = node->children[i];
                res = Traverse(child, visitor);
            }
        }
    }
    return res;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_b390bd1b

// @f4 0x14063f600  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_f5df66df {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int TEShavokUtilities_lambda_f5df66df_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_f5df66df(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = TEShavokUtilities_lambda_f5df66df_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_f5df66df(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_f5df66df

// @f4 0x14063f8c0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_TEShavokUtilities {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransformf
{
    hkVector4 m_rotation;
    hkVector4 m_rotation_m_col1;
    hkVector4 m_rotation_m_col2;
    hkVector4 m_translation;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

void hknpClosestPointFuncs_compoundVsShape_TEShavokUtilities(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransformf* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_TEShavokUtilities(CollisionDetector* queryContext, const CollisionQuery* query, void* queryShapeInfo, void* targetShape,
                   const QueryFilterData* targetShapeFilterData, void* targetShapeInfo, const hkTransformf* queryToTarget,
                   bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hkTransformf targetToQuery;
    __m128 c0 = queryToTarget->m_rotation.m_quad;
    __m128 c1 = queryToTarget->m_rotation_m_col1.m_quad;
    __m128 c2 = queryToTarget->m_rotation_m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_rotation.m_quad = c0;
    targetToQuery.m_rotation_m_col1.m_quad = c1;
    targetToQuery.m_rotation_m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShape;
    flippedQuery.filterData.materialId = targetShapeFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetShapeFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetShapeFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(queryContext->shapeA, queryContext->shapeB);

    hknpClosestPointFuncs_compoundVsShape_TEShavokUtilities(queryContext, &flippedQuery, targetShapeInfo, query->shapeInfo, &query->filterData,
                  queryShapeInfo, &targetToQuery, !queryAndTargetSwapped, &flippedCollector);

    std::swap(queryContext->shapeA, queryContext->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_TEShavokUtilities

// @f4 0x14063fa40  Havok/physics/physics/dynamics/body/hknpBodyManager.inl:276
namespace ns_hknpBodyManager_getProperty_unsigned_int {
// The lookup table that owns the bit set and its entries.  src: reasoned name
struct BitTable
{
    char pad0[8];
    unsigned int* m_pBits;      // +0x08
    char pad10[8];
    unsigned int m_uiCount;     // +0x18
    char pad1C[4];
    unsigned int* m_pEntries;   // +0x20
};

// Resolves the table for the id.  src: reasoned name
void* hkMapBase_getWithDefault_ushort(void* aOwner, unsigned int aId, unsigned int aFlags);

// The index the lookup uses.  src: reasoned name
struct hknpBodyId
{
    int m_value;  // +0x00
};

// Returns the entry for the index when the table has it and its bit is set.
// src: reasoned name
unsigned int* hknpBodyManager_getProperty_unsigned_int(void* aOwner, hknpBodyId bodyId, unsigned short key)
{
    BitTable* table = (BitTable*)hkMapBase_getWithDefault_ushort((char*)aOwner + 0x48, key, 0);
    unsigned int* result = NULL;
    unsigned int index = bodyId.m_value;
    if (table && table->m_uiCount > index
        && ((table->m_pBits[(int)index >> 5] >> (index & 0x1F)) & 1) != 0)
        result = &table->m_pEntries[index];
    return result;
}
}   // namespace ns_hknpBodyManager_getProperty_unsigned_int

// @f4 0x14063faa0  Havok/physics/physics/dynamics/body/hknpBodyManager.inl:276
namespace ns_hknpBodyManager_getProperty_float {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;
typedef unsigned int hkBool32;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

class hkBitField
{
public:
    int get(int index) const { return (m_words.m_data[index >> 5] >> (index & 31)) & 1; }
    void set(int index) { m_words.m_data[index >> 5] |= 1 << (index & 31); }

    hkArray<hkUint32, hkContainerHeapAllocator> m_words;
    int m_numBits;
};

template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;
    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY>, typename Allocator = hkContainerHeapAllocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkUint32 m_memSizeAndRefCount;
};

class hkLocalFrame : public hkReferencedObject
{
};

class hknpCharacterProxy;

struct hknpCharacterProxyProperty
{
    hknpCharacterProxy* m_proxyController;
};

struct hkSimplePropertyValue
{
    hkUint64 m_data;
};

class hknpBody;
class hknpWorld;
class hknpMotionManager;

class hknpBodyManager
{
public:
    // Per-body property storage of one property key: occupancy bits + one value slot per body.
    struct PropertyBuffer
    {
        static PropertyBuffer* construct(int propertySize, int capacity, const PropertyBuffer* oldBuffer);
        static void destruct(PropertyBuffer* buffer);

        int m_bufferSize;
        hkBitField m_occupancy;
        void* m_properties;
    };

    // Returns body `id`'s value of property `key`, or null if it has none.
    // src: PC_PDB_2019 0x14063faa0
    template<typename T>
    T* getProperty(hknpBodyId bodyId, hkUint16 key) const
    {
        const PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (buffer && static_cast<unsigned int>(buffer->m_occupancy.m_numBits) > bodyId.value() && buffer->m_occupancy.get(bodyId.value()))
        {
            return &static_cast<T*>(buffer->m_properties)[bodyId.value()];
        }
        return 0;
    }

    // Sets property `key` of body `id`, growing (or creating) the key's buffer as needed.
        template<typename T>
    void setProperty(hknpBodyId id, hkUint16 key, const T& value)
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (!buffer)
        {
            buffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), 0);
            m_propertyMap.insert(key, buffer);
        }
        else if (id.value() >= static_cast<unsigned int>(buffer->m_occupancy.m_numBits))
        {
            PropertyBuffer* newBuffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), buffer);
            PropertyBuffer::destruct(buffer);
            buffer = newBuffer;
            m_propertyMap.insert(key, buffer);
        }
        buffer->m_occupancy.set(id.value());
        buffer->m_properties[id.value()] = value;
    }

    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    char m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<int, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<void*, hkContainerHeapAllocator> m_bodyNames;
    hkMap<hkUint16, PropertyBuffer*> m_propertyMap;
};

template float* hknpBodyManager::getProperty<float>(hknpBodyId id, hkUint16 key) const;
}   // namespace ns_hknpBodyManager_getProperty_float

// @f4 0x14063fb00  Havok/physics/physics/dynamics/body/hknpBodyManager.inl:276
namespace ns_hknpBodyManager_getProperty_bool {
struct hknpBodyId { unsigned m_value; };
template<class Key> struct hkMapOperations {};
template<class Key, class Value, class Ops> class hkMapBase {
public:
    Value getWithDefault(Key key, Value fallback) const;
};
struct BodyArray { void* data; int size; unsigned capacityAndFlags; };
// src: PC_PDB_2019 0x14063fb00
class hknpWorld;
class hknpMotionManager;
class hknpBodyManager {
public:
    struct PropertyBuffer {
        unsigned long long elementSize;
        unsigned* words;
        int wordCount;
        int capacity;
        unsigned bitCount;
        void* values;
        bool contains(int bit) const {
            return ((words[static_cast<intptr_t>(bit) >> 5] >> (bit & 31)) & 1) != 0;
        }
    };
    hknpWorld* world;
    hknpMotionManager* motionManager;
    BodyArray bodies;
    bool userOwned;
    hknpBodyId firstFree;
    BodyArray previousAabbs;
    BodyArray names;
    hkMapBase<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short> > propertyMap;

    template<class T> T* getProperty(hknpBodyId bodyId, unsigned short key) const {
        PropertyBuffer* buffer = propertyMap.getWithDefault(key, 0);
        if (buffer && buffer->bitCount > bodyId.m_value && buffer->contains(bodyId.m_value))
            return static_cast<T*>(buffer->values) + bodyId.m_value;
        return 0;
    }
};
template bool* hknpBodyManager::getProperty<bool>(hknpBodyId, unsigned short) const;
}   // namespace ns_hknpBodyManager_getProperty_bool

// @f4 0x14063fb60  Havok/physics/physics/dynamics/world/hknpWorld.inl:431
namespace ns_hknpWorld_setBodyProperty_unsigned_int {
// addr: 0x14063fbd0
// src: public symbol names, PC_PDB_2019 0x14063fbd0

struct hknpBodyId {
    unsigned int m_value;
    hknpBodyId() {}
};

struct hknpThreadSafetyCheck {
    uint8_t unk00[8];
};

struct hknpBodyManager {
    uint8_t unk00[0x680];
};

void hknpThreadSafetyCheck_acquireWriteAccess(hknpThreadSafetyCheck* check) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(hknpThreadSafetyCheck* check) throw();
void hknpBodyManager_setProperty_unsigned_int(hknpBodyManager* manager, hknpBodyId id, unsigned short key, const float& value) throw();

struct hknpWorld {
    uint8_t unk00[0x10];
    hknpBodyManager m_bodyManager;
    hknpThreadSafetyCheck m_threadSafetyCheck;
    void hknpWorld_setBodyProperty_unsigned_int(hknpBodyId bodyId, unsigned short key, const float& value);
};

struct WriteGuard {
    hknpThreadSafetyCheck& check;
    WriteGuard(hknpThreadSafetyCheck& c) : check(c) { hknpThreadSafetyCheck_acquireWriteAccess(&check); }
    ~WriteGuard() { hknpThreadSafetyCheck_releaseWriteAccess(&check); }
};

void hknpWorld::hknpWorld_setBodyProperty_unsigned_int(hknpBodyId bodyId, unsigned short key, const float& value)
{
    WriteGuard guard(m_threadSafetyCheck);
    hknpBodyManager_setProperty_unsigned_int(&m_bodyManager, bodyId, key, value);
}
}   // namespace ns_hknpWorld_setBodyProperty_unsigned_int

// @f4 0x14063fbd0  Havok/physics/physics/dynamics/world/hknpWorld.inl:431
namespace ns_hknpWorld_setBodyProperty_float {
// addr: 0x14063fbd0
// src: public symbol names, PC_PDB_2019 0x14063fbd0

struct hknpBodyId {
    unsigned int m_value;
    hknpBodyId() {}
};

struct hknpThreadSafetyCheck {
    uint8_t unk00[8];
};

struct hknpBodyManager {
    uint8_t unk00[0x680];
};

void hknpThreadSafetyCheck_acquireWriteAccess(hknpThreadSafetyCheck* check) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(hknpThreadSafetyCheck* check) throw();
void hknpBodyManager_setProperty_float(hknpBodyManager* manager, hknpBodyId id, unsigned short key, const float& value) throw();

struct hknpWorld {
    uint8_t unk00[0x10];
    hknpBodyManager m_bodyManager;
    hknpThreadSafetyCheck m_threadSafetyCheck;
    void hknpWorld_setBodyProperty_float(hknpBodyId bodyId, unsigned short key, const float& value);
};

struct WriteGuard {
    hknpThreadSafetyCheck& check;
    WriteGuard(hknpThreadSafetyCheck& c) : check(c) { hknpThreadSafetyCheck_acquireWriteAccess(&check); }
    ~WriteGuard() { hknpThreadSafetyCheck_releaseWriteAccess(&check); }
};

void hknpWorld::hknpWorld_setBodyProperty_float(hknpBodyId bodyId, unsigned short key, const float& value)
{
    WriteGuard guard(m_threadSafetyCheck);
    hknpBodyManager_setProperty_float(&m_bodyManager, bodyId, key, value);
}
}   // namespace ns_hknpWorld_setBodyProperty_float

// @f4 0x14063fc40  Havok/physics/physics/dynamics/world/hknpWorld.inl:431
namespace ns_hknpWorld_setBodyProperty_bool {
// addr: 0x14063fbd0
// src: public symbol names, PC_PDB_2019 0x14063fbd0

struct hknpBodyId {
    unsigned int m_value;
    hknpBodyId() {}
};

struct hknpThreadSafetyCheck {
    uint8_t unk00[8];
};

struct hknpBodyManager {
    uint8_t unk00[0x680];
};

void hknpThreadSafetyCheck_acquireWriteAccess(hknpThreadSafetyCheck* check) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(hknpThreadSafetyCheck* check) throw();
void hknpBodyManager_setProperty_bool(hknpBodyManager* manager, hknpBodyId id, unsigned short key, const float& value) throw();

struct hknpWorld {
    uint8_t unk00[0x10];
    hknpBodyManager m_bodyManager;
    hknpThreadSafetyCheck m_threadSafetyCheck;
    void hknpWorld_setBodyProperty_bool(hknpBodyId bodyId, unsigned short key, const float& value);
};

struct WriteGuard {
    hknpThreadSafetyCheck& check;
    WriteGuard(hknpThreadSafetyCheck& c) : check(c) { hknpThreadSafetyCheck_acquireWriteAccess(&check); }
    ~WriteGuard() { hknpThreadSafetyCheck_releaseWriteAccess(&check); }
};

void hknpWorld::hknpWorld_setBodyProperty_bool(hknpBodyId bodyId, unsigned short key, const float& value)
{
    WriteGuard guard(m_threadSafetyCheck);
    hknpBodyManager_setProperty_bool(&m_bodyManager, bodyId, key, value);
}
}   // namespace ns_hknpWorld_setBodyProperty_bool

// @f4 0x14063fcb0  Havok/physics/physics/dynamics/body/hknpBodyManager.inl:244
namespace ns_hknpBodyManager_setProperty_unsigned_int {
struct Chunk
{
    char pad00[8];
    uint32_t* bits;             // 0x08
    char pad10[8];
    uint32_t size;              // 0x18
    uint32_t* values;           // 0x20
};

struct hknpBodyId { int value; };

struct hknpBodyManager
{
    char pad00[0x1c];
    uint32_t m_bodies_m_capacityAndFlags;  // 0x1c
    char pad20[0x28];
    char entries[0x14];         // 0x48

    void hknpBodyManager_setProperty_unsigned_int(hknpBodyId index, uint16_t key, const uint32_t* value);
};

Chunk* hkMapBase_getWithDefault_ushort(void* map, uint16_t key, void* extra) throw();
Chunk* hknpBodyManager_PropertyBuffer_construct(int count, uint32_t capacity, Chunk* old) throw();
void hknpBodyManager_PropertyBuffer_destruct(Chunk* old) throw();
void hkMapBase_insert_ushort(void* map, void* table, uint16_t key, Chunk* chunk) throw();
extern char hkContainerHeapAllocator_s_alloc;

void hknpBodyManager::hknpBodyManager_setProperty_unsigned_int(hknpBodyId bodyId, uint16_t key, const uint32_t* value)
{
    Chunk* chunk = hkMapBase_getWithDefault_ushort(&entries, key, 0);
    if (!chunk) {
        chunk = hknpBodyManager_PropertyBuffer_construct(4, m_bodies_m_capacityAndFlags & 0x3fffffff, 0);
        hkMapBase_insert_ushort(&entries, &hkContainerHeapAllocator_s_alloc, key, chunk);
    } else if ((uint32_t)bodyId.value >= chunk->size) {
        Chunk* bigger = hknpBodyManager_PropertyBuffer_construct(4, m_bodies_m_capacityAndFlags & 0x3fffffff, chunk);
        hknpBodyManager_PropertyBuffer_destruct(chunk);
        chunk = bigger;
        hkMapBase_insert_ushort(&entries, &hkContainerHeapAllocator_s_alloc, key, chunk);
    }
    int64_t word = (int64_t)bodyId.value >> 5;
    uint32_t* bits = chunk->bits;
    uint32_t mask = 1 << (bodyId.value & 0x1f);
    bits[word] |= mask;
    chunk->values[(uint32_t)bodyId.value] = *value;
}
}   // namespace ns_hknpBodyManager_setProperty_unsigned_int

// @f4 0x14063fd90  Havok/physics/physics/dynamics/body/hknpBodyManager.inl:244
namespace ns_hknpBodyManager_setProperty_float {
class hkMemoryAllocator;

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hknpBodyId {
    unsigned int m_serialAndIndex;
};

template <typename KEY>
struct hkMapOperations {};

template <typename KEY, typename VAL, typename OPS>
class hkMapBase {
public:
    void* m_elem;
    int m_numElems;
    int m_hashMod;

    VAL getWithDefault(KEY key, VAL def) const;
    unsigned int insert(hkMemoryAllocator& alloc, KEY key, VAL val);
};

class hknpBodyManager {
public:
    struct PropertyBuffer {
        unsigned char pad00[0x08];
        unsigned int* m_validBits;
        unsigned char pad10[0x08];
        unsigned int m_capacity;
        unsigned char pad1C[0x04];
        void* m_data;

        static PropertyBuffer* construct(int elementSize, int capacity, const PropertyBuffer* oldBuffer);
        static void destruct(PropertyBuffer* buffer);
    };

    unsigned char pad00[0x1C];
    int m_bodiesCapacityAndFlags;
    unsigned char pad20[0x28];
    hkMapBase<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short>> m_propertyMap;

    template <typename T>
    void setProperty(hknpBodyId bodyId, unsigned short key, const T& value);
};

// src: PC_PDB_2019 0x14063fd90
template <>
void hknpBodyManager::setProperty<float>(hknpBodyId bodyId, unsigned short key, const float& value) {
    PropertyBuffer* buf = m_propertyMap.getWithDefault(key, nullptr);
    if (!buf) {
        buf = PropertyBuffer::construct(sizeof(float), m_bodiesCapacityAndFlags & 0x3fffffff, nullptr);
        m_propertyMap.insert(hkContainerHeapAllocator_s_alloc, key, buf);
    } else if (bodyId.m_serialAndIndex >= buf->m_capacity) {
        PropertyBuffer* newBuf = PropertyBuffer::construct(sizeof(float), m_bodiesCapacityAndFlags & 0x3fffffff, buf);
        PropertyBuffer::destruct(buf);
        buf = newBuf;
        m_propertyMap.insert(hkContainerHeapAllocator_s_alloc, key, buf);
    }

    int idx = static_cast<int>(bodyId.m_serialAndIndex);
    buf->m_validBits[idx >> 5] |= (1u << (idx & 31));
    static_cast<float*>(buf->m_data)[bodyId.m_serialAndIndex] = value;
}
}   // namespace ns_hknpBodyManager_setProperty_float

// @f4 0x14063fe70  Havok/physics/physics/dynamics/body/hknpBodyManager.inl:244
namespace ns_hknpBodyManager_setProperty_bool {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;
typedef unsigned int hkBool32;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

class hkBitField
{
public:
    int get(int index) const { return (m_words.m_data[index >> 5] >> (index & 31)) & 1; }
    void set(int index) { m_words.m_data[index >> 5] |= 1 << (index & 31); }

    hkArray<hkUint32, hkContainerHeapAllocator> m_words;
    int m_numBits;
};

template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;
    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY>, typename Allocator = hkContainerHeapAllocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkUint32 m_memSizeAndRefCount;
};

class hkLocalFrame : public hkReferencedObject
{
};

class hknpCharacterProxy;

struct hknpCharacterProxyProperty
{
    hknpCharacterProxy* m_proxyController;
};

struct hkSimplePropertyValue
{
    hkUint64 m_data;
};

class hknpBody;
class hknpWorld;
class hknpMotionManager;

class hknpBodyManager
{
public:
    // Per-body property storage of one property key: occupancy bits + one value slot per body.
    struct PropertyBuffer
    {
        static PropertyBuffer* construct(int propertySize, int capacity, const PropertyBuffer* oldBuffer);
        static void destruct(PropertyBuffer* buffer);

        int m_bufferSize;
        hkBitField m_occupancy;
        void* m_properties;
    };

        // Sets property `key` of body `id`, growing (or creating) the key's buffer as needed.
    // src: PC_PDB_2019 0x14063fe70
    template<typename T>
    void setProperty(hknpBodyId bodyId, hkUint16 key, const T& value)
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (!buffer)
        {
            buffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), 0);
            m_propertyMap.insert(key, buffer);
        }
        else if (bodyId.value() >= static_cast<unsigned int>(buffer->m_occupancy.m_numBits))
        {
            PropertyBuffer* newBuffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), buffer);
            PropertyBuffer::destruct(buffer);
            buffer = newBuffer;
            m_propertyMap.insert(key, buffer);
        }
        buffer->m_occupancy.set(bodyId.value());
        static_cast<T*>(buffer->m_properties)[bodyId.value()] = value;
    }

    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    char m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<int, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<void*, hkContainerHeapAllocator> m_bodyNames;
    hkMap<hkUint16, PropertyBuffer*> m_propertyMap;
};

template void hknpBodyManager::setProperty<bool>(hknpBodyId id, hkUint16 key, const bool& value);
}   // namespace ns_hknpBodyManager_setProperty_bool

// @f4 0x14063ff60  Havok/physics/physics/collide/shape/hknpshapekeyiterator.inl:13
namespace ns_hknpShapeKeyIterator_64_ctor {
struct hknpShape
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual uint32_t Slot20(uint32_t* a, uint32_t b, uint32_t c, void* d);
};

struct GetShapeKeysConfig
{
    uint64_t m_parentShapeKeyPath;
    uint64_t m_mask;
    uint64_t c;
};

struct Holder
{
    hknpShape* source;   // 0x00
    GetShapeKeysConfig params;    // 0x08
    uint32_t id;                // 0x20
    char pad[0xfc];
    uint32_t result;            // 0x120
    uint32_t result2;           // 0x124
};

Holder* hknpShapeKeyIterator_64_ctor(Holder* self, hknpShape* shape, const GetShapeKeysConfig* config)
{
    self->source = shape;
    GetShapeKeysConfig* p = &self->params;
    p->m_parentShapeKeyPath = config->m_parentShapeKeyPath;
    p->m_mask = config->m_mask;
    p->c = config->c;
    uint32_t* pid = &self->id;
    *pid = 0xffffffff;
    self->result = self->source->Slot20(pid, 0x40, 0xffffffff, p);
    self->result2 = 0;
    return self;
}
}   // namespace ns_hknpShapeKeyIterator_64_ctor

// @f4 0x1429d9be0  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TEShavokUtilities();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TEShavokUtilities() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TEShavokUtilities);
}

// @f4 0x1429d9c10  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TEShavokUtilities(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429d9c20  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TEShavokUtilities;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TEShavokUtilities(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TEShavokUtilities);
}

// @f4 0x1429d9c30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TEShavokUtilities {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TEShavokUtilities;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TEShavokUtilities(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TEShavokUtilities);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TEShavokUtilities

// @f4 0x1429d9c40  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TEShavokUtilities;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TEShavokUtilities(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TEShavokUtilities);
}

// @f4 0x1429d9c50  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TEShavokUtilities {
extern float DEG_1_TEShavokUtilities;
extern float real_41700000;
extern float DEG_15_TEShavokUtilities;

void init_DEG_15_TEShavokUtilities()
{
	DEG_15_TEShavokUtilities = real_41700000 * DEG_1_TEShavokUtilities;
}
}   // namespace ns_init_DEG_15_TEShavokUtilities

// @f4 0x1429d9c70  bscore/bscoremath.h:44
extern float DEG_TO_RAD_TEShavokUtilities;
extern float DEG_1_TEShavokUtilities;

void init_DEG_1_TEShavokUtilities()
{
    DEG_1_TEShavokUtilities = DEG_TO_RAD_TEShavokUtilities;
}

// @f4 0x1429d9c90  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TEShavokUtilities[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TEShavokUtilities()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TEShavokUtilities, 0);
}

// @f4 0x1429d9ca0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_TEShavokUtilities;
extern float fBS2HkScaleSC_TEShavokUtilities;

float init_bhkConvert_fBS2HkScaleSC_TEShavokUtilities()
{
    fBS2HkScaleSC_TEShavokUtilities = 1.0f / fHk2BSScaleSC_TEShavokUtilities;
    return 1.0f / fHk2BSScaleSC_TEShavokUtilities;
}

// @f4 0x1429d9cc0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TEShavokUtilities {
extern float DEG_15_TEShavokUtilities;
extern float fMaxAngleToConsiderForwardC_TEShavokUtilities;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TEShavokUtilities()
{
    fMaxAngleToConsiderForwardC_TEShavokUtilities = DEG_15_TEShavokUtilities;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TEShavokUtilities

// @f4 0x1429d9ce0  bspathfinding/MovementDefines.h:205
extern float DEG_1_TEShavokUtilities;
extern float fSmallAngleS_TEShavokUtilities;

void init_Movement_Constants_fSmallAngleS_TEShavokUtilities()
{
    fSmallAngleS_TEShavokUtilities = DEG_1_TEShavokUtilities;
}

// @f4 0x1429d9d00  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TEShavokUtilities {
extern float DEG_1_TEShavokUtilities;
extern float fSmallAngleSpeedS_TEShavokUtilities;

void init_Movement_Constants_fSmallAngleSpeedS_TEShavokUtilities()
{
    fSmallAngleSpeedS_TEShavokUtilities = DEG_1_TEShavokUtilities;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TEShavokUtilities

// @f4 0x1429d9d20  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_TEShavokUtilities;
extern float vBS2HkScaleSC_TEShavokUtilities;
extern float vBS2HkScaleSC_m128_f32_1_TEShavokUtilities;
extern float vBS2HkScaleSC_m128_f32_2_TEShavokUtilities;

void init_bhkConvert_vBS2HkScaleSC_TEShavokUtilities()
{
	vBS2HkScaleSC_TEShavokUtilities = fBS2HkScaleSC_TEShavokUtilities;
	vBS2HkScaleSC_m128_f32_1_TEShavokUtilities = fBS2HkScaleSC_TEShavokUtilities;
	vBS2HkScaleSC_m128_f32_2_TEShavokUtilities = fBS2HkScaleSC_TEShavokUtilities;
}

// @f4 0x1429d9d50  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TEShavokUtilities {
extern float fHk2BSScaleSC_TEShavokUtilities;
extern float vHk2BSScaleSC_TEShavokUtilities;
extern float vHk2BSScaleSC_m128_f32_1_TEShavokUtilities;
extern float vHk2BSScaleSC_m128_f32_2_TEShavokUtilities;

void init_bhkConvert_vHk2BSScaleSC_TEShavokUtilities()
{
	vHk2BSScaleSC_TEShavokUtilities = fHk2BSScaleSC_TEShavokUtilities;
	vHk2BSScaleSC_m128_f32_1_TEShavokUtilities = fHk2BSScaleSC_TEShavokUtilities;
	vHk2BSScaleSC_m128_f32_2_TEShavokUtilities = fHk2BSScaleSC_TEShavokUtilities;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TEShavokUtilities

// @f4 0x142b70600
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142b70660
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TEShavokUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TEShavokUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TEShavokUtilities

// @f4 0x142b70670
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TEShavokUtilities()
{
}

// @f4 0x142b70680
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TEShavokUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TEShavokUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TEShavokUtilities
