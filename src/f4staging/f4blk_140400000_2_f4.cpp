// src/f4staging/f4blk_140400000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>
#include "BSTArray.h"

// @f4 0x1404023f0
namespace f4m_1404023f0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    NiPointer(T* object) : m_pObject(object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

class NiTimeController;
class NiExtraDataContainer;
class NiNode;
class NiCollisionObject;
class NiObjectNET : public NiObject {
    BSFixedString name;
    NiTimeController* controllers;
    NiExtraDataContainer* extraData;
};

struct NiTransform { float rotation[3][4]; NiPoint3 translate; float scale; };
struct NiBound { NiPoint3 center; float radius; };

class NiAVObject : public NiObjectNET {
    NiNode* parent;
    NiTransform local, world;
    NiBound worldBound;
    NiTransform previousWorld;
    NiCollisionObject* collisionObject;

public:
    enum { SELECTIVE_UPDATE = 2, SELECTIVE_UPDATE_TRANSFORMS = 4, SELECTIVE_UPDATE_RIGID = 16 };
    uint64_t flags;
};

class NiCollisionObject : public NiObject {
public:
    NiAVObject* GetSceneObject() const { return m_pkSceneObject; }

protected:
    NiAVObject* m_pkSceneObject;
};

class bhkNPCollisionObjectBase : public NiCollisionObject {};
class bhkNPCollisionObject : public bhkNPCollisionObjectBase {};
class bhkWorld;
namespace bhkWorldNS {
    enum OBJECTACTION : int;
    struct ObjectRecData {
        bhkWorld* pWorld;
        OBJECTACTION eAction;
        union UDATA { uintptr_t words[5]; } uDataA;
        bool bRecurse;
    };
}

class bhkWorld {
public:
    static void AddObject(bhkNPCollisionObject* object, bhkWorldNS::ObjectRecData& data);
};

class BaseFormComponent { public: virtual ~BaseFormComponent(); };
class TESFileArray;
enum ENUM_FORM_ID { kLIGH = 0x22 };

class TESForm : public BaseFormComponent {
public:
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }

private:
    const TESFileArray* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESObject : public TESForm {};
class TESBoundObject : public TESObject {
    unsigned char boundObjectFields[0x68 - sizeof(TESObject)];
};
class TESBoundAnimObject : public TESBoundObject {};

struct OBJ_LIGH {
    enum { kCanCarryBit = 1 };
    int32_t time;
    uint32_t radius, color, flags;
};

class TESObjectLIGH : public TESBoundAnimObject {
    unsigned char formComponents[0x148 - sizeof(TESBoundAnimObject)];
    OBJ_LIGH data;

public:
    bool CanCarry() const { return (data.flags >> OBJ_LIGH::kCanCarryBit) & 1; }
};

class TESContainer {
public:
    static bool ContainerCanHoldType(ENUM_FORM_ID type);
};

class TESObjectCELL;
struct NiPoint3A { __m128 value; };
struct OBJ_REFR { NiPoint3A angle, location; TESBoundObject* objectReference; };

class TESObjectREFR : public TESForm, public BSHandleRefObject {
    unsigned char interfacesAndEvents[0xb8 - sizeof(TESForm) - sizeof(BSHandleRefObject)];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;

public:
    TESBoundObject* GetObjectReference() const { return data.objectReference; }
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* object);
    static void FilteredAddObject(bhkNPCollisionObject* object, bhkWorldNS::ObjectRecData& data);
};

extern SettingT<INISettingCollection> bPreventHavokAddAll;
extern SettingT<INISettingCollection> bPreventHavokAddClutter;

// src: PC_PDB_2019 0x1404023f0
void TESObjectREFR::FilteredAddObject(bhkNPCollisionObject* object, bhkWorldNS::ObjectRecData& data)
{
    if (!bPreventHavokAddAll.uValue.b) {
        bool add = true;
        if (bPreventHavokAddClutter.uValue.b && object) {
            NiAVObject* sceneObject = object->GetSceneObject();
            NiPointer<TESObjectREFR> reference = FindReferenceFor3D(sceneObject);
            if (reference && reference->GetObjectReference() &&
                TESContainer::ContainerCanHoldType(reference->GetObjectReference()->GetFormType())) {
                add = false;
                TESObjectLIGH* light = 0;
                if (reference->GetObjectReference()->GetFormType() == kLIGH)
                    light = static_cast<TESObjectLIGH*>(reference->GetObjectReference());
                if (light && !light->CanCarry())
                    add = true;
                if (!add) {
                    sceneObject->flags &= ~(NiAVObject::SELECTIVE_UPDATE | NiAVObject::SELECTIVE_UPDATE_TRANSFORMS);
                    sceneObject->flags |= NiAVObject::SELECTIVE_UPDATE_RIGID;
                    data.bRecurse = false;
                }
            }
        }
        if (add)
            bhkWorld::AddObject(object, data);
    } else {
        NiAVObject* sceneObject = object->GetSceneObject();
        sceneObject->flags &= ~(NiAVObject::SELECTIVE_UPDATE | NiAVObject::SELECTIVE_UPDATE_TRANSFORMS);
        sceneObject->flags |= NiAVObject::SELECTIVE_UPDATE_RIGID;
        data.bRecurse = false;
    }
}
}   // namespace f4m_1404023f0

// @f4 0x140402680
#pragma push_macro("SLOTS_16")
#pragma push_macro("SLOTS_2")
#pragma push_macro("SLOTS_32")
#pragma push_macro("SLOTS_4")
#pragma push_macro("SLOTS_64")
#pragma push_macro("SLOTS_8")
#pragma push_macro("VIRTUAL_SLOT")
namespace f4m_140402680 {
class TESObjectREFR;
class NiObjectNET {};
class NiAVObject : public NiObjectNET {};
class NiNode;
class BGSPrimitive;
class hclBSWorld;
class BSExtraData;

enum FormType : uint32_t {
    kAcousticSpace = 0x13,
    kActivator = 0x1b,
    kDoor = 0x20,
    kLight = 0x22,
    kStatic = 0x24,
    kStaticCollection = 0x25,
    kMovableStatic = 0x26
};

enum ExtraDataType : uint8_t {
    kPhysicsAttachCallbacks = 0x16,
    kSavedPhysicsState = 0x3c,
    kDeferredCollision = 0x90
};

// The unused slots preserve the layout of the virtual interface.
#define VIRTUAL_SLOT(n) virtual void UnusedSlot##n();
#define SLOTS_2(n) VIRTUAL_SLOT(n##0) VIRTUAL_SLOT(n##1)
#define SLOTS_4(n) SLOTS_2(n##0) SLOTS_2(n##1)
#define SLOTS_8(n) SLOTS_4(n##0) SLOTS_4(n##1)
#define SLOTS_16(n) SLOTS_8(n##0) SLOTS_8(n##1)
#define SLOTS_32(n) SLOTS_16(n##0) SLOTS_16(n##1)
#define SLOTS_64(n) SLOTS_32(n##0) SLOTS_32(n##1)

class TESForm {
public:
    SLOTS_32(formA)
    VIRTUAL_SLOT(formSlot32)
    virtual bool HasWaterfall() const;
    SLOTS_8(formB)
    SLOTS_4(formC)
    SLOTS_2(formD)
    VIRTUAL_SLOT(formSlot48)
    virtual bool IsWater() const;

    FormType GetFormType() const { return static_cast<FormType>(formType); }

    enum RecordFlags {
        kStartDynamic = 1 << 8,
        kInitiallyDisabledPhysicsBit = 21
    };

    uint8_t formSource[8];
    uint32_t formFlags;
    uint32_t formID;
    uint16_t formData;
    uint8_t formType;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    ~NiPointer() {
        if (object)
            object->DecRef();
    }

    operator T*() const { return object; }
    T* operator->() const { return object; }

private:
    T* object;
};

class TESModel {
public:
    SLOTS_4(modelA)
    SLOTS_2(modelB)
    VIRTUAL_SLOT(modelSlot6)
    virtual const char* GetModel() const;
    BSFixedString model;
};

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class NiMatrix3 {
    float entry[3][4];
};

class NiTransform {
public:
    NiTransform() : scale(1.0f) {}

    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

struct hknpMotionPropertiesId {
    enum Preset { kStatic = 0, kDynamic = 1 };
};

struct hknpBodyId {
    bool IsValid() const { return value != 0x7fffffff; }
    int value;
};

class hknpBody {
public:
    bool IsDynamic() const { return (flags & (kStatic | kKeyframed)) == 0; }

private:
    enum { kStatic = 1, kKeyframed = 4 };
    uint8_t bodyTransform[0x40];
    uint32_t flags;
};

class bhkNPCollisionObject {
public:
    bool GetLinearVelocity(hkVector4f&) const;
    hknpBodyId GetBodyId() const;
    const hknpBody* GetBody() const;
};

class hknpBSWorld {
public:
    void FUN_141d6d890(); // Lock for writes.
    void FUN_141d6d8b0(); // Release the write lock.
    void FUN_141d6d8f0(); // Release the read lock.
};

class bhkWorld {
public:
    bool AddObjectsAndMoveController(NiAVObject*, NiAVObject*);
    static bool SetMotion(NiAVObject*, hknpMotionPropertiesId::Preset, bool, bool, bool);

    uint8_t worldData[0x60];
    hknpBSWorld* physicsWorld;
    uint8_t worldSettings[0xe0];
    hclBSWorld* clothWorld;
};

class TESObjectCELL {
public:
    enum State : uint8_t { kAttaching = 7, kAttached = 8 };

    bhkWorld* GetHavokWorld();
    NiNode* DynamicNode() const;
    static void QueueAttachChild(TESObjectREFR*, NiNode*, bool);

    uint8_t cellData[0x44];
    State state;
};

class ExtraDataList {
public:
    BGSPrimitive* GetPrimitive() const;
    bool HasExtra(uint8_t) const;
    void GetAttachRef(NiPointer<TESObjectREFR>&) const;
};

struct LoadedRefData {
    uint8_t sceneData[0x20];
    uint16_t flags;

    bool IsHavokInitialized() const { return (static_cast<uint8_t>(flags) & 1) == 1; }
    void MarkHavokInitialized() { flags |= 1; }
};

class BGSLargeRefData {
public:
    static bool IsLargeRef(TESObjectREFR*);
    static bool ShouldAttachLargeRef(TESObjectREFR*);
};

struct BGSChangeFlags {
    enum Change { kHavokMoved = 1 << 2 };

    explicit BGSChangeFlags(Change change) : flags(change) {}
    uint32_t flags;
};

class BGSSaveLoadGame {
public:
    bool GetChange(TESForm*, BGSChangeFlags);
    bool HasChange(TESForm* form, BGSChangeFlags::Change change) {
        const BGSChangeFlags& flags = BGSChangeFlags(change);
        return GetChange(form, flags);
    }
    bool IsLoading() const { return static_cast<uint8_t>(flags >> 1) & 1; }

    uint8_t saveLoadData[0x360];
    uint32_t flags;
};

class ExtraObjectBreakable {
public:
    static void InitializeBreakableData(TESObjectREFR&);
};

class BSXFlags {
public:
    static BSXFlags* Find(NiObjectNET*);
    bool HasConveyorBelt() const { return static_cast<uint8_t>(flags >> 14) & 1; }

    uint8_t extraData[0x18];
    uint32_t flags;
};

class BSClothExtraData {
public:
    void SetWorld(hclBSWorld*);
};

namespace BSClothUtils {
BSClothExtraData* CreateClothFor3d(NiAVObject&, const char*, const NiTransform&, NiAVObject*);
}

namespace BGSConveyorBelt {
enum Errors { kSuccess };
Errors Add(TESObjectREFR&, NiAVObject&);
}

namespace bhkUtilFunctions {
bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject*);
void AddVelocity(NiAVObject*, const NiPoint3&, bool);
}

namespace TESHavokUtilities {
bool NotifyReferenceOfDynamicMovement(const TESObjectREFR&, bool);
}

namespace TESObjectREFR_ExtraDataNS {
void AttachToParentPhysics(NiAVObject*, NiAVObject*);
}

extern TESForm* DAT_1459d6f10; // Collision object base form.
extern BGSSaveLoadGame* DAT_145a73360;
extern const hkVector4f DAT_143828470; // Zero velocity.
extern const NiPoint3 DAT_1438487c0; // Positive world Z direction.
extern __declspec(thread) bool DAT_146a8d539; // This thread already controls physics access.
struct DeferredCollisionVisitor {};
int FUN_140423cf0(NiAVObject*, const DeferredCollisionVisitor&);
void FUN_14042cc00(BSExtraData*, TESObjectREFR*);

class ScopedPhysicsWorldLock {
public:
    explicit ScopedPhysicsWorldLock(bhkWorld* world) : mode(kWrite) {
        if (!DAT_146a8d539) {
            physicsWorld = world->physicsWorld;
            if (physicsWorld)
                physicsWorld->FUN_141d6d890();
        } else {
            physicsWorld = nullptr;
            mode = kNone;
        }
    }

    ~ScopedPhysicsWorldLock() {
        if (physicsWorld) {
            if (mode == kRead)
                physicsWorld->FUN_141d6d8f0();
            else
                physicsWorld->FUN_141d6d8b0();
        }
    }

private:
    enum Mode { kRead, kWrite, kNone };
    hknpBSWorld* physicsWorld;
    Mode mode;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    SLOTS_64(refA)
    SLOTS_16(refB)
    SLOTS_2(refC)
    VIRTUAL_SLOT(refSlot132)
    virtual void InitHavok();
    SLOTS_4(refPre3D)
    VIRTUAL_SLOT(refSlot138)
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool) const;
    SLOTS_2(refE)
    VIRTUAL_SLOT(refSlot143)
    virtual TESModel* GetTESModel() const;

    void InitHavokForPlaceableWater();
    void InitHavokForCollisionObject();
    void InitHavokForAcousticSpace();
    void InitHavokForPrimitiveTrigger();
    void InitHavokForWaterfall();
    bool IsFurniture() const;
    void InitModHavok(NiAVObject*);
    BSExtraData* GetExtraData(uint8_t) const;
    void UpdateReference3DStencilRef();
    NiMatrix3& GetOrientation(NiMatrix3&) const;
    float GetScale() const;
    static bool IsAshPile(const TESForm&);

    bool IsHavokInitialized() const {
        return loadedData ? loadedData->IsHavokInitialized() : false;
    }

    bool IsDoorOrLight() const {
        return baseObject->formType == kDoor || baseObject->formType == kLight;
    }

    uint8_t referenceComponents[0x88];
    TESObjectCELL* parentCell;
    uint8_t rotationData[0x10];
    NiPoint3 position;
    TESForm* baseObject;
    uint8_t referenceData[8];
    LoadedRefData* loadedData;
    uint8_t loadedDataState[8];
    ExtraDataList* extraList;
};

#undef SLOTS_64
#undef SLOTS_32
#undef SLOTS_16
#undef SLOTS_8
#undef SLOTS_4
#undef SLOTS_2
#undef VIRTUAL_SLOT

// src: shared symbol registry (TESObjectREFR::InitHavok, 0x140402680)
void TESObjectREFR::InitHavok() {
    if (BGSLargeRefData::IsLargeRef(this) && !BGSLargeRefData::ShouldAttachLargeRef(this))
        return;
    if (parentCell && parentCell->state != TESObjectCELL::kAttaching && parentCell->state != TESObjectCELL::kAttached)
        return;

    NiAVObject* object = Get3D();
    if (!object)
        return;

    if (!IsHavokInitialized()) {
        if (IsWater()) {
            InitHavokForPlaceableWater();
        } else if (baseObject == DAT_1459d6f10) {
            InitHavokForCollisionObject();
        } else if (baseObject->formType == kAcousticSpace) {
            InitHavokForAcousticSpace();
        } else if (extraList->GetPrimitive() && baseObject->formType == kActivator) {
            InitHavokForPrimitiveTrigger();
        } else if (baseObject->formType == kStatic || baseObject->formType == kMovableStatic) {
            if (IsWater()) {
                InitHavokForWaterfall();
            } else if (TESForm* form = baseObject) {
                switch (form->GetFormType()) {
                case kStatic:
                case kMovableStatic:
                    if (form->HasWaterfall())
                        InitHavokForWaterfall();
                    break;
                default:
                    break;
                }
            }
        }
    }

    if (!IsFurniture() && !IsHavokInitialized())
        InitModHavok(object);

    if (parentCell) {
        bhkWorld* world = parentCell->GetHavokWorld();
        bhkNPCollisionObject* collision = bhkUtilFunctions::FindFirstCollisionObject(object);
        if (world && collision) {
            ScopedPhysicsWorldLock lock(world);
            if (extraList->HasExtra(kDeferredCollision) && !extraList->HasExtra(kSavedPhysicsState) &&
                !DAT_145a73360->HasChange(this, BGSChangeFlags::kHavokMoved)) {
                FUN_140423cf0(object, DeferredCollisionVisitor());
            }
            world->AddObjectsAndMoveController(object, object);

            if (IsAshPile(*this)) {
                hkVector4f velocity;
                collision->GetLinearVelocity(velocity);
                if (((DAT_145a73360->IsLoading() || (static_cast<uint8_t>(formFlags >> kInitiallyDisabledPhysicsBit) & 1)) &&
                     velocity.equals3(DAT_143828470, 0.001f)) || IsDoorOrLight() || !(formFlags & kStartDynamic)) {
                    bhkWorld::SetMotion(object, hknpMotionPropertiesId::kStatic, true, false, true);
                }
            }

            ExtraObjectBreakable::InitializeBreakableData(*this);
            if (BSXFlags* flags = BSXFlags::Find(object)) {
                if (flags->HasConveyorBelt())
                    BGSConveyorBelt::Add(*this, *object);
            }

            NiPointer<TESObjectREFR> attachRef;
            extraList->GetAttachRef(attachRef);
            if (attachRef) {
                TESObjectREFR_ExtraDataNS::AttachToParentPhysics(attachRef->Get3D(), object);
            } else {
                if (BSExtraData* callbacks = GetExtraData(kPhysicsAttachCallbacks))
                    FUN_14042cc00(callbacks, this);

                switch (baseObject->GetFormType()) {
                case kStatic:
                case kStaticCollection:
                    bhkWorld::SetMotion(object, hknpMotionPropertiesId::kStatic, true, false, true);
                    break;
                default:
                    if (!IsDoorOrLight() && (formFlags & kStartDynamic)) {
                        bhkWorld::SetMotion(object, hknpMotionPropertiesId::kDynamic, true, true, true);
                        if (collision->GetBodyId().IsValid()) {
                            const hknpBody* body = collision->GetBody();
                            if (body && body->IsDynamic())
                                bhkUtilFunctions::AddVelocity(object, DAT_1438487c0 * -1.0f, false);
                        }
                        TESHavokUtilities::NotifyReferenceOfDynamicMovement(*this, true);
                        if (!IsDoorOrLight())
                            formFlags &= ~kStartDynamic;
                    }
                    break;
                }
            }
        }
    }

    if (!IsHavokInitialized())
        UpdateReference3DStencilRef();

    const char* modelPath = nullptr;
    TESModel* model = GetTESModel();
    if (model && model->GetModel() && model->model.QLength())
        modelPath = model->GetModel();

    NiTransform transform;
    GetOrientation(transform.rotate);
    transform.translate = position;
    transform.scale = GetScale();
    if (BSClothExtraData* cloth = BSClothUtils::CreateClothFor3d(*object, modelPath, transform, nullptr)) {
        if (TESObjectCELL* cell = parentCell) {
            if (NiNode* node = cell->DynamicNode())
                TESObjectCELL::QueueAttachChild(this, node, true);
            if (bhkWorld* world = cell->GetHavokWorld())
                cloth->SetWorld(world->clothWorld);
        }
    }

    if (loadedData)
        loadedData->MarkHavokInitialized();
}
}   // namespace f4m_140402680
#pragma pop_macro("SLOTS_16")
#pragma pop_macro("SLOTS_2")
#pragma pop_macro("SLOTS_32")
#pragma pop_macro("SLOTS_4")
#pragma pop_macro("SLOTS_64")
#pragma pop_macro("SLOTS_8")
#pragma pop_macro("VIRTUAL_SLOT")

// @f4 0x140402cb0
namespace f4m_140402cb0 {
struct BSReadWriteLock {
    uint32_t data[2];
};

extern void FUN_141b10930(BSReadWriteLock* lock);
extern void FUN_141b10bf0(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    explicit ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        FUN_141b10930(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            FUN_141b10bf0(m_lock);
        }
    }
};

struct Inner100 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Obj0402cb0 {
    uint8_t unk00[0x1a];
    uint8_t type1a;
    uint8_t unk1b[0xb8 - 0x1b];
    void* subB8;
    uint8_t unkC0[0x40];
    Inner100* inner100;
};

extern void* FUN_1403b49a0(void* subB8);
extern void* FUN_140080680(void* sub, uint8_t key);
extern void FUN_140402d50(void* p, void* a2, void* e, bool flag);

// src: PC_PDB_2019 0x140402cb0
void fn_140402cb0(Obj0402cb0* self, void* a2) {
    void* p = self->subB8 ? FUN_1403b49a0(self->subB8) : nullptr;
    Inner100* inner = self->inner100;
    void* e;
    {
        ScopedReadLock guard(&inner->lock20);
        e = FUN_140080680(inner->sub8, 0x35);
    }
    FUN_140402d50(p, a2, e, self->type1a == 0x41);
}
}   // namespace f4m_140402cb0

// @f4 0x140402d50
namespace f4m_140402d50 {
class BGSObjectInstanceExtra {
public:
    unsigned int GetNumMods(bool includeDisabled) const;
};

class bhkNPWorld;
class hknpBSWorld;
class ScrapHeap;
class NiAVObject;
class NiCamera;
class NiCullingProcess;

class bhkWorld {
public:
    char worldBase[0x60];
    bhkNPWorld* world;
};

class NiUpdateData {
public:
    NiUpdateData() : time(0.0f), camera(0), cullingProcess(0), flags(0) {}

    float time;
    NiCamera* camera;
    NiCullingProcess* cullingProcess;
    unsigned int flags;
};

struct NiAVObjectVTable {
    void* inheritedMethods[0x1b0 / sizeof(void*)];
    void (*UpdateTransforms)(NiAVObject*, NiUpdateData&);
};

class NiAVObject {
public:
    void UpdateTransforms(NiUpdateData& update) { methods->UpdateTransforms(this, update); }

private:
    const NiAVObjectVTable* methods;
};

struct hknpBodyId {
    explicit hknpBodyId(unsigned int id) : value(id) {}
    bool operator==(const hknpBodyId& other) const { return value == other.value; }
    bool isValid() const { return value != 0x7fffffff; }

    unsigned int value;
};

class bhkNPCollisionObject {
public:
    hknpBodyId GetBodyId() const;
    bool IsBodyStatic() const;
};

template <class T>
class hkLocalArray : public hkArray<T> {
public:
    explicit __forceinline hkLocalArray(int capacity) : localCapacity(capacity)
    {
        if (capacity) {
            this->m_data = static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc(bufferSize(capacity)));
        } else {
            this->m_data = 0;
        }
        localData = this->m_data;
        this->m_capacityAndFlags = capacity | this->DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray()
    {
        if (localData == this->m_data) {
            this->m_size = 0;
        }
        void* buffer = localData;
        const int bytes = bufferSize(localCapacity);
        hkMemoryRouter::getInstance().stack().fastBlockFree(buffer, bytes);
    }

private:
    static __forceinline int bufferSize(int capacity) { return (capacity * static_cast<int>(sizeof(T)) + 127) & -128; }
    T* localData;
    int localCapacity;
};

namespace bhkUtilFunctions {
void AttachBodies(hknpBSWorld& world, hknpBodyId body, const hkLocalArray<hknpBodyId>& attachments);
}

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

extern BSTArrayBase* FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b10fc0(BSTArrayBase*);
extern bool FUN_141b10d50(BSTArrayBase*, const BSTArrayBase::IAllocatorFunctor&, unsigned int, unsigned int);

struct CollisionPair {
    bhkNPCollisionObject* parent;
    bhkNPCollisionObject* child;
};

class CollisionPairArray : private BSScrapArrayAllocator, private BSTArrayBase {
public:
    explicit CollisionPairArray(unsigned int count)
    {
        FUN_141b10d00(this);
        FUN_141b10d50(this, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), count, sizeof(CollisionPair));
    }
    ~CollisionPairArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    CollisionPair* begin() { return static_cast<CollisionPair*>(data); }
    CollisionPair& operator[](unsigned int index) { return begin()[index]; }
    unsigned int GetSize() const { return size; }
};

struct CollisionCountVisitor {
    CollisionCountVisitor(bhkNPCollisionObject*& firstCollision, unsigned int& count, bhkWorld*& world)
        : firstCollision(firstCollision), count(count), world(world)
    {}

    bhkNPCollisionObject*& firstCollision;
    unsigned int& count;
    bhkWorld*& world;
};

struct CollisionPairVisitor {
    CollisionPairVisitor(bhkWorld*& world, bhkNPCollisionObject*& firstCollision, NiAVObject*& scene,
                         CollisionPairArray& pairs)
        : world(world), firstCollision(firstCollision), scene(scene), pairs(pairs)
    {}

    bhkWorld*& world;
    bhkNPCollisionObject*& firstCollision;
    NiAVObject*& scene;
    CollisionPairArray& pairs;
};

extern bool FUN_1404163c0(NiAVObject* scene, bool inheritedMarker);
extern int FUN_140423e80(NiAVObject* scene, const CollisionCountVisitor& visitor);
extern int FUN_140423c10(NiAVObject* scene, const CollisionPairVisitor& visitor);
extern hknpBSWorld* FUN_141d7f880(bhkNPCollisionObject* collision);
extern void FUN_141d6d890(bhkNPWorld* world);
extern void FUN_141d6d8f0(bhkNPWorld* world);
extern void FUN_141d6d8b0(bhkNPWorld* world);
extern __declspec(thread) bool DAT_146a8d539;

enum WorldLockMode { ReadLock, WriteLock, NoLock };

static inline bhkNPWorld* LockWorld(bhkWorld* world, WorldLockMode& mode)
{
    if (!DAT_146a8d539) {
        if (world) {
            bhkNPWorld* lockedWorld = world->world;
            if (lockedWorld) {
                FUN_141d6d890(lockedWorld);
            }
            return lockedWorld;
        }
    } else {
        mode = NoLock;
    }
    return 0;
}

static inline void UnlockWorld(bhkNPWorld* world, WorldLockMode mode)
{
    if (world) {
        if (mode == ReadLock) {
            FUN_141d6d8f0(world);
        } else {
            FUN_141d6d8b0(world);
        }
    }
}

class TESObjectREFR {
public:
    static void InitModHavok(bhkWorld* world, NiAVObject* scene, const BGSObjectInstanceExtra* mods, bool isActor);
};

// src: PC_PDB_2019 0x140402d50
void TESObjectREFR::InitModHavok(bhkWorld* world, NiAVObject* scene, const BGSObjectInstanceExtra* mods, bool)
{
    if (!scene) {
        return;
    }
    if (!mods || !mods->GetNumMods(false) || !world || !FUN_1404163c0(scene, false)) {
        return;
    }

    WorldLockMode mode = WriteLock;
    bhkNPWorld* lockedWorld = LockWorld(world, mode);
    NiUpdateData update;
    scene->UpdateTransforms(update);

    unsigned int count = 0;
    bhkNPCollisionObject* firstCollision = 0;
    FUN_140423e80(scene, CollisionCountVisitor(firstCollision, count, world));
    if (firstCollision) {
        hknpBSWorld* physicsWorld = FUN_141d7f880(firstCollision);
        if (physicsWorld) {
            CollisionPairArray pairs(count);
            FUN_140423c10(scene, CollisionPairVisitor(world, firstCollision, scene, pairs));

            hkLocalArray<hknpBodyId> attachments(pairs.GetSize());
            for (unsigned int i = 0; i < pairs.GetSize(); ++i) {
                attachments.clear();
                bhkNPCollisionObject* root = pairs[i].parent;
                if (!root) {
                    continue;
                }

                // Follow parent links to the root of this collision group.
                bool foundParent;
                do {
                    foundParent = false;
                    unsigned int j = 0;
                    if (j < pairs.GetSize()) {
                        const CollisionPair* entry = pairs.begin();
                        do {
                            if (foundParent) {
                                break;
                            }
                            if (root == entry->child) {
                                root = entry->parent;
                                foundParent = true;
                            }
                            ++j;
                            ++entry;
                        } while (j < pairs.GetSize());
                    }
                } while (foundParent);

                if (!root) {
                    continue;
                }
                const hknpBodyId rootId = root->GetBodyId();
                if (root->IsBodyStatic() || !rootId.isValid()) {
                    continue;
                }

                // Rescan to pick up descendants whose parents were found on a later pass.
                bool addedBody;
                do {
                    addedBody = false;
                    for (unsigned int j = 0; j < pairs.GetSize(); ++j) {
                        bhkNPCollisionObject* parent = pairs[j].parent;
                        if (parent && (parent == root || attachments.indexOf(parent->GetBodyId()) != -1)) {
                            if (!pairs[j].child->IsBodyStatic()) {
                                attachments.pushBack(pairs[j].child->GetBodyId());
                                addedBody = true;
                            }
                            pairs[j].parent = 0;
                        }
                    }
                } while (addedBody);
                bhkUtilFunctions::AttachBodies(*physicsWorld, rootId, attachments);
            }
        }
    }
    UnlockWorld(lockedWorld, mode);
}
}   // namespace f4m_140402d50
