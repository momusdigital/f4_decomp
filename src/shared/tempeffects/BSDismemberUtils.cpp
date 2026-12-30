// Functions of shared/tempeffects/BSDismemberUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include <emmintrin.h>
#include "NiRefObject.h"
#include <xmmintrin.h>
#include <new>
#include <stdint.h>
#include "BSScrapArray.h"
#include <functional>
#include "BSSpinLock.h"
#include <string.h>
#include <type_traits>
#include <float.h>
#include <utility>
#include <stdarg.h>
#include <stdio.h>
#include "MemoryManager.h"
#include <vector>
#include "shared/ArrayCount.h"
#include "shared/DispatchObject.h"
#include "shared/ManagedObject.h"
#include "shared/PolymorphicObject.h"
#include "shared/RefStub.h"
#include "shared/SortList.h"
#include "shared/Sorter.h"
#include "Actor.h"
#include "NiTransform.h"
#include "NiAVObject.h"
#include "SEX.h"
#include "NiPointer.h"
#include "shared/RefCounted.h"
#include "types/ScrapHeap.h"
#include "types/NiCamera.h"
#include "types/BSFlattenedBoneTree.h"
#include "types/NiNode.h"
#include "types/BGSBodyPart.h"
#include "types/BSGeometrySegmentSharedData.h"
#include "types/BSGeometrySegmentData.h"
#include "types/PART_DATA.h"
#include "shared/NiColorA.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"

// @f4 0x1402991b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSDismemberUtils_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BSDismemberUtils_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BSDismemberUtils_lambda_3917b636_operator_call

// @f4 0x140299200  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDismemberUtils_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSDismemberUtils_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSDismemberUtils_lambda_4b841932_operator_call

// @f4 0x140299250  shared/tempeffects/BSDismemberUtils.cpp:893
namespace ns_BSDismember_GetReferencePoseForBone_Actor {
struct NiNode;
struct NiAVObject;
struct __declspec(align(16)) NiPoint4 {
    NiPoint4& operator=(const NiPoint4& src) { Set(src.x, src.y, src.z, src.w); return *this; }
    void Set(float fX, float fY, float fZ, float fW) { x = fX; y = fY; z = fZ; w = fW; }
    float x, y, z, w;
};
struct NiMatrix3 {
    NiPoint4 m_pEntry[3];
};
struct NiTransform { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct NiAVObject : NiRefObject {
    char pad[0x60];
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

struct NiUpdateData {
    float fTime;
    NiCamera* pCamera;
    void* pReserved;
    int uiFlags;
    NiUpdateData() throw() : fTime(0.0f), pCamera(0), pReserved(0), uiFlags(0) {}
};

struct ArgsType {
    void* pExtra;
    unsigned char uiLow : 5;
    unsigned char bFlag : 1;
    unsigned char uiHigh : 2;
    ArgsType() throw() : pExtra(0) { uiLow = 0; bFlag = 1; }
};

struct NiNodePtr {
    NiNode* p;
    NiNodePtr() : p(0) {}
    ~NiNodePtr() throw() {
        if (p) {
            NiRefObject* o = (NiRefObject*)p;
            unsigned int newRefCount = _InterlockedDecrement(&o->m_uiRefCount);
            if (newRefCount == 0) o->DeleteThis();
        }
    }
};

const char* TESObjectREFR_GetModel(void* actor);

void BSModelDB_Demand(const char* path, NiNode*& out, ArgsType& args);
void NiAVObject_Update(NiNode* node, NiUpdateData& data);
NiAVObject* BSUtilities_GetObjectByName(NiNode* root, const BSFixedString& name, bool a, bool b);

// src: PC_PDB_2019 0x140299250
bool BSDismember_GetReferencePoseForBone_Actor(Actor* apActor, const BSFixedString& arBoneName, NiTransform& arReferencePose) throw()
{
    bool result = false;
    if (apActor) {
        NiNodePtr spskeleton;
        const char* model = TESObjectREFR_GetModel(apActor);
        ArgsType argstype;
        BSModelDB_Demand(model, spskeleton.p, argstype);
        NiUpdateData update;
        NiAVObject_Update(spskeleton.p, update);
        NiAVObject* bone = BSUtilities_GetObjectByName(spskeleton.p, arBoneName, true, true);
        if (bone) {
            arReferencePose = bone->m_kLocal;
            result = true;
        }
    }
    return result;
}
}   // namespace ns_BSDismember_GetReferencePoseForBone_Actor

// @f4 0x1402993d0  shared/tempeffects/BSDismemberUtils.cpp:955
namespace ns_BSDismember_CalculateBoneOriginOffset_Actor {
class NiAVObject;
class NiNode;
class BSGeometry;

class TESObjectREFR {
public:
    virtual void UnidentifiedVirtual00();
    virtual void UnidentifiedVirtual01();
    virtual void UnidentifiedVirtual02();
    virtual void UnidentifiedVirtual03();
    virtual void UnidentifiedVirtual04();
    virtual void UnidentifiedVirtual05();
    virtual void UnidentifiedVirtual06();
    virtual void UnidentifiedVirtual07();
    virtual void UnidentifiedVirtual08();
    virtual void UnidentifiedVirtual09();
    virtual void UnidentifiedVirtual0A();
    virtual void UnidentifiedVirtual0B();
    virtual void UnidentifiedVirtual0C();
    virtual void UnidentifiedVirtual0D();
    virtual void UnidentifiedVirtual0E();
    virtual void UnidentifiedVirtual0F();
    virtual void UnidentifiedVirtual10();
    virtual void UnidentifiedVirtual11();
    virtual void UnidentifiedVirtual12();
    virtual void UnidentifiedVirtual13();
    virtual void UnidentifiedVirtual14();
    virtual void UnidentifiedVirtual15();
    virtual void UnidentifiedVirtual16();
    virtual void UnidentifiedVirtual17();
    virtual void UnidentifiedVirtual18();
    virtual void UnidentifiedVirtual19();
    virtual void UnidentifiedVirtual1A();
    virtual void UnidentifiedVirtual1B();
    virtual void UnidentifiedVirtual1C();
    virtual void UnidentifiedVirtual1D();
    virtual void UnidentifiedVirtual1E();
    virtual void UnidentifiedVirtual1F();
    virtual void UnidentifiedVirtual20();
    virtual void UnidentifiedVirtual21();
    virtual void UnidentifiedVirtual22();
    virtual void UnidentifiedVirtual23();
    virtual void UnidentifiedVirtual24();
    virtual void UnidentifiedVirtual25();
    virtual void UnidentifiedVirtual26();
    virtual void UnidentifiedVirtual27();
    virtual void UnidentifiedVirtual28();
    virtual void UnidentifiedVirtual29();
    virtual void UnidentifiedVirtual2A();
    virtual void UnidentifiedVirtual2B();
    virtual void UnidentifiedVirtual2C();
    virtual void UnidentifiedVirtual2D();
    virtual void UnidentifiedVirtual2E();
    virtual void UnidentifiedVirtual2F();
    virtual void UnidentifiedVirtual30();
    virtual void UnidentifiedVirtual31();
    virtual void UnidentifiedVirtual32();
    virtual void UnidentifiedVirtual33();
    virtual void UnidentifiedVirtual34();
    virtual void UnidentifiedVirtual35();
    virtual void UnidentifiedVirtual36();
    virtual void UnidentifiedVirtual37();
    virtual void UnidentifiedVirtual38();
    virtual void UnidentifiedVirtual39();
    virtual void UnidentifiedVirtual3A();
    virtual void UnidentifiedVirtual3B();
    virtual void UnidentifiedVirtual3C();
    virtual void UnidentifiedVirtual3D();
    virtual void UnidentifiedVirtual3E();
    virtual void UnidentifiedVirtual3F();
    virtual void UnidentifiedVirtual40();
    virtual void UnidentifiedVirtual41();
    virtual void UnidentifiedVirtual42();
    virtual void UnidentifiedVirtual43();
    virtual void UnidentifiedVirtual44();
    virtual void UnidentifiedVirtual45();
    virtual void UnidentifiedVirtual46();
    virtual void UnidentifiedVirtual47();
    virtual void UnidentifiedVirtual48();
    virtual void UnidentifiedVirtual49();
    virtual void UnidentifiedVirtual4A();
    virtual void UnidentifiedVirtual4B();
    virtual void UnidentifiedVirtual4C();
    virtual void UnidentifiedVirtual4D();
    virtual void UnidentifiedVirtual4E();
    virtual void UnidentifiedVirtual4F();
    virtual void UnidentifiedVirtual50();
    virtual void UnidentifiedVirtual51();
    virtual void UnidentifiedVirtual52();
    virtual void UnidentifiedVirtual53();
    virtual void UnidentifiedVirtual54();
    virtual void UnidentifiedVirtual55();
    virtual void UnidentifiedVirtual56();
    virtual void UnidentifiedVirtual57();
    virtual void UnidentifiedVirtual58();
    virtual void UnidentifiedVirtual59();
    virtual void UnidentifiedVirtual5A();
    virtual void UnidentifiedVirtual5B();
    virtual void UnidentifiedVirtual5C();
    virtual void UnidentifiedVirtual5D();
    virtual void UnidentifiedVirtual5E();
    virtual void UnidentifiedVirtual5F();
    virtual void UnidentifiedVirtual60();
    virtual void UnidentifiedVirtual61();
    virtual void UnidentifiedVirtual62();
    virtual void UnidentifiedVirtual63();
    virtual void UnidentifiedVirtual64();
    virtual void UnidentifiedVirtual65();
    virtual void UnidentifiedVirtual66();
    virtual void UnidentifiedVirtual67();
    virtual void UnidentifiedVirtual68();
    virtual void UnidentifiedVirtual69();
    virtual void UnidentifiedVirtual6A();
    virtual void UnidentifiedVirtual6B();
    virtual void UnidentifiedVirtual6C();
    virtual void UnidentifiedVirtual6D();
    virtual void UnidentifiedVirtual6E();
    virtual void UnidentifiedVirtual6F();
    virtual void UnidentifiedVirtual70();
    virtual void UnidentifiedVirtual71();
    virtual void UnidentifiedVirtual72();
    virtual void UnidentifiedVirtual73();
    virtual void UnidentifiedVirtual74();
    virtual void UnidentifiedVirtual75();
    virtual void UnidentifiedVirtual76();
    virtual void UnidentifiedVirtual77();
    virtual void UnidentifiedVirtual78();
    virtual void UnidentifiedVirtual79();
    virtual void UnidentifiedVirtual7A();
    virtual void UnidentifiedVirtual7B();
    virtual void UnidentifiedVirtual7C();
    virtual void UnidentifiedVirtual7D();
    virtual void UnidentifiedVirtual7E();
    virtual void UnidentifiedVirtual7F();
    virtual void UnidentifiedVirtual80();
    virtual void UnidentifiedVirtual81();
    virtual void UnidentifiedVirtual82();
    virtual void UnidentifiedVirtual83();
    virtual void UnidentifiedVirtual84();
    virtual void UnidentifiedVirtual85();
    virtual void UnidentifiedVirtual86();
    virtual void UnidentifiedVirtual87();
    virtual void UnidentifiedVirtual88();
    virtual void UnidentifiedVirtual89();
    virtual void UnidentifiedVirtual8A();
    virtual NiAVObject* Get3D(bool firstPerson);
};


class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiAVObject {
public:
    virtual void UnidentifiedVirtual00();
    virtual void UnidentifiedVirtual01();
    virtual void UnidentifiedVirtual02();
    virtual void UnidentifiedVirtual03();
    virtual NiNode* IsNode();
    virtual void UnidentifiedVirtual05();
    virtual void UnidentifiedVirtual06();
    virtual void UnidentifiedVirtual07();
    virtual BSGeometry* IsGeometry();

    uint32_t refCount;
    const char* name;
    NiTimeController* controller;
    NiExtraDataContainer* extraData;
    NiNode* parent;
    NiTransform local;
    NiTransform world;
    NiTransform previousWorld;
    NiBound worldBound;
    NiCollisionObject* collisionObject;
    uint64_t flags;
    void* userData;
    float fadeAmount;
    float lastUpdated;
};

class NiChildArray {
public:
    virtual ~NiChildArray();

    NiAVObject** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
    uint16_t growBy;
};

class NiNode : public NiAVObject {
public:
    NiChildArray children;
};

enum VisitResult {
    kContinue,
    kStop,
};

struct ReferenceGeometryVisitor {
    TESObjectREFR*& reference;
};

void BSDismember_CalculateBoneOriginOffset_BSGeometry(TESObjectREFR* reference, BSGeometry* geometry);
VisitResult BSVisit_TraverseScenegraphGeometries_lambda_96ea360c(NiAVObject* object, ReferenceGeometryVisitor& visitor);

// src: reasoned name from the reference's scene geometry traversal.
void VisitReferenceGeometry(TESObjectREFR* apActor)
{
    NiAVObject* root = apActor->Get3D(false);
    VisitResult result = kContinue;
    ReferenceGeometryVisitor visitor = {apActor};

    if (!root)
        return;

    if (BSGeometry* geometry = root->IsGeometry()) {
        BSDismember_CalculateBoneOriginOffset_BSGeometry(visitor.reference, geometry);
        return;
    }

    if (NiNode* node = root->IsNode()) {
        unsigned int size = node->children.size;
        for (unsigned int index = 0; index < size; ++index) {
            if (result == kStop)
                break;

            NiAVObject* child = node->children.data[index];
            result = BSVisit_TraverseScenegraphGeometries_lambda_96ea360c(child, visitor);
        }
    }
}
}   // namespace ns_BSDismember_CalculateBoneOriginOffset_Actor

// @f4 0x1402994a0  shared/tempeffects/BSDismemberUtils.cpp:920
namespace ns_BSDismember_CalculateBoneOriginOffset_Actor_BSGeometry {
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T *begin() { return !size ? 0 : static_cast<T *>(this->data); }
  T *end() { return !size ? 0 : static_cast<T *>(this->data) + size; }
  template <class F> void ForEach(F &f) {
    for (T *it = begin(), *last = end(); it != last; ++it)
      if (f(*it) != 1)
        break;

  }
};

class __declspec(align(16)) NiPoint4 {
public:
  NiPoint4 &operator=(const NiPoint4 &src) {
    Set(src.x, src.y, src.z, src.w);
    return *this;
  }
  void Set(float fX, float fY, float fZ, float fW) {
    x = fX;
    y = fY;
    z = fZ;
    w = fW;
  }
  float x, y, z, w;
};
class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
};
class NiTransform {
public:
  NiTransform() : m_fScale(1.0f) {}
  bool IsIdentity() const;
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};


class Instance {
public:
  void *vtable;
  unsigned int m_uiRefCount;
  BSTArray<NiAVObject *> kBones;
  char pad28[0x60 - 0x28];
  NiTransform kPivotOriginOffset;
};
class BSGeometry {
public:
  char pad0[0x140];
  Instance *spSkinInstance;
};

struct BoneOriginVisitor {
  Actor *const &apActor;
  Instance *const &pskin;
  unsigned int &currboneindex;
  int operator()(NiAVObject *const &apBone) const;
};
extern int BSDismemberUtils_lambda_db6fec29_operator_call(const BoneOriginVisitor &aVisitor, NiAVObject *const &apBone);
inline int BoneOriginVisitor::operator()(NiAVObject *const &apBone) const { return BSDismemberUtils_lambda_db6fec29_operator_call(*this, apBone); }

namespace BSDismember {
void CalculateBoneOriginOffset(Actor *apActor, BSGeometry *apGeometry);
}

// src: PC_PDB_2019 0x1402994a0
void BSDismember::CalculateBoneOriginOffset(Actor *apActor, BSGeometry *apGeometry) {
  Instance *pskin = apGeometry->spSkinInstance;
  if (apActor) {
    if (pskin) {
      NiTransform pivotoffset;
      pivotoffset = pskin->kPivotOriginOffset;
      if (pivotoffset.IsIdentity()) {
        unsigned int currboneindex = 0;
        BoneOriginVisitor visitor = {apActor, pskin, currboneindex};
        pskin->kBones.ForEach(visitor);
      }
    }
  }
}
}   // namespace ns_BSDismember_CalculateBoneOriginOffset_Actor_BSGeometry

// @f4 0x140299630  shared/tempeffects/BSDismemberUtils.cpp:1270
namespace ns_BSDismember_CalculateValidDismembermentLocations_bool {
class Actor
{
public:
    virtual void V0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void V5();
    virtual void V6();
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
    virtual void V50();
    virtual void V51();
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
    virtual void V76();
    virtual void V77();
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
    virtual void V112();
    virtual void V113();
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
    virtual void V139();
    virtual void V140();
    virtual void* GetTarget() throw();     // 0x468
};

void BSTObjectArenaScrapAllocBase_ctor(void* self) throw();

class ChunkQueue
{
public:
    ~ChunkQueue() throw();

    char head[8];
    void* first;
    void** cursor;
    void* second;
    __m128i zero;
    void* tail;
    uint32_t count;
};

struct Capture
{
    Capture(bool* f, Actor** c) throw() : flag(f), context(c) {}
    bool* flag;
    Actor** context;
};

void BSVisit_TraverseScenegraphGeometries_lambda_7f50d6b8(void* target, ChunkQueue** queue) throw();
void BSTObjectArena_ForEach_lambda_c15769e4(ChunkQueue* queue, const Capture& capture) throw();

void BSDismember_CalculateValidDismembermentLocations_bool(Actor* apActor, bool abRecalculate)
{
    uint64_t shapeA[8];
    ChunkQueue* queue = (ChunkQueue*)shapeA;
    BSTObjectArenaScrapAllocBase_ctor(queue->head);
    queue->first = 0;
    queue->cursor = &queue->first;
    queue->second = 0;
    queue->zero = _mm_setzero_si128();
    queue->tail = 0;
    queue->count = 0;
    ChunkQueue* pointer = queue;
    BSVisit_TraverseScenegraphGeometries_lambda_7f50d6b8(apActor->GetTarget(), &pointer);
    BSTObjectArena_ForEach_lambda_c15769e4(queue, Capture(&abRecalculate, &apActor));
    queue->ChunkQueue::~ChunkQueue();
}
}   // namespace ns_BSDismember_CalculateValidDismembermentLocations_bool

// @f4 0x1402996e0  shared/tempeffects/BSDismemberUtils.cpp:1304
namespace ns_BSDismember_CalculateValidDismembermentLocations_NiAVObject {
class Actor;
class NiAVObject;
struct ItemBlock
{
    void* items[0x20];
    ItemBlock* next;
};

struct Collection
{
    void* unk00;
    ItemBlock* head;
    ItemBlock** headRef;
    void* unk18;
    void* unk20;
    void* unk28;
    void** current;
    uint32_t count;
};

extern "C" void BSTObjectArenaScrapAllocBase_ctor(Collection* collection);
extern "C" void BSVisit_TraverseScenegraphGeometries_lambda_40041bb6(void* source, Collection** result);
extern "C" void BSDismember_CalculateValidDismembermentLocations_BSGeometry(void* context, void* item);
extern "C" void BSTObjectArena_dtor_BSSubIndexTriShape(Collection* collection);

// src: PC_PDB_2019 0x1402996e0
void BSDismember_CalculateValidDismembermentLocations_NiAVObject(Actor* apActor, NiAVObject* apScene)
{
    Collection shapeA;
    BSTObjectArenaScrapAllocBase_ctor(&shapeA);
    shapeA.head = nullptr;
    shapeA.headRef = &shapeA.head;
    shapeA.unk18 = nullptr;
    shapeA.unk20 = nullptr;
    shapeA.unk28 = nullptr;
    shapeA.current = nullptr;
    shapeA.count = 0;

    Collection* result = &shapeA;
    BSVisit_TraverseScenegraphGeometries_lambda_40041bb6(apScene, &result);

    ItemBlock* block = shapeA.head;
    uint32_t remaining = shapeA.count;
    void** it = shapeA.current;
    void** end = (void**)((char*)block + 0x100);

    while (remaining != 0)
    {
        void* item = *it;
        --remaining;
        BSDismember_CalculateValidDismembermentLocations_BSGeometry(apActor, item);
        ++it;
        if (it >= end)
        {
            block = block->next;
            if (block)
            {
                it = (void**)block;
                end = (void**)((char*)block + 0x100);
            }
        }
    }

    BSTObjectArena_dtor_BSSubIndexTriShape(&shapeA);
}
}   // namespace ns_BSDismember_CalculateValidDismembermentLocations_NiAVObject

// @f4 0x1402997c0  shared/tempeffects/BSDismemberUtils.cpp:976
namespace ns_BSDismember_CalculateValidDismembermentLocations_BSGeometry {
class BSGeometry;
struct Local18;
struct Localm38;
struct Type3_0;
struct Result0;
struct Type5_10;
struct Type6_10;

class BSGeometry
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void V3();
	virtual void V4();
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
	virtual void UpdatePropertyControllers();
	virtual Result0* GetSegmentData();
};

struct Local18
{
	Type3_0* p0;
};

struct Localm38
{
	void* p0;
	void* p8;
	void* p10;
	void* p18;
	void* p20;
	void* p28;
};

struct Type3_0
{
	char pad00[0x10];
	Type6_10* p10;
};

struct Result0
{
	char pad00[0x10];
	Type5_10* p10;
};

struct Type5_10
{
	char pad00[0x60];
	unsigned char u60;
};

struct Type6_10
{
	char pad00[0x60];
	unsigned char u60;
};

unsigned __int64 Actor_GetBodyPartData(unsigned __int64);
void BGSBodyPartData_ForEachPart_lambda_fd9da5dd(unsigned __int64, void*);

Type3_0* BSDismember_CalculateValidDismembermentLocations_BSGeometry(unsigned __int64 apActor, BSGeometry* apGeometry)
{
	Localm38 processBone;
	Local18 psegdata;
	Result0* r0 = apGeometry->GetSegmentData();
	processBone.p0 = &psegdata;
	psegdata.p0 = (Type3_0*)r0;
	processBone.p8 = &apActor;
	processBone.p10 = &apGeometry;
	processBone.p18 = &apActor;
	processBone.p20 = &psegdata;
	processBone.p28 = &processBone;
	Type3_0* v4;
	v4 = (Type3_0*)r0;
	if (r0)
	{
	Type5_10* p102 = r0->p10;
	Type3_0* v3;
	v3 = (Type3_0*)p102;
	if (!p102 || !p102->u60)
	{
	unsigned __int64 bodyPartData = Actor_GetBodyPartData(apActor);
	BGSBodyPartData_ForEachPart_lambda_fd9da5dd(bodyPartData, &processBone.p18);
	Type3_0* v1 = psegdata.p0;
	Type6_10* p103 = v1->p10;
	if (p103)
	{
	p103->u60 = 1;
	}
	v3 = v1;
	}
	v4 = v3;
	}
	return v4;
}
}   // namespace ns_BSDismember_CalculateValidDismembermentLocations_BSGeometry

// @f4 0x140299870  shared/tempeffects/BSDismemberUtils.cpp:858
namespace ns_BSDismember_CalculateBoneOriginOffset_TESRace {
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T *begin() { return !size ? 0 : static_cast<T *>(this->data); }
  T *end() { return !size ? 0 : static_cast<T *>(this->data) + size; }
  template <class F> void ForEach(F &f) {
    for (T *it = begin(), *last = end(); it != last; ++it)
      if (f(*it) != 1)
        break;

  }
};

class __declspec(align(16)) NiPoint4 {
public:
  NiPoint4 &operator=(const NiPoint4 &src) {
    Set(src.x, src.y, src.z, src.w);
    return *this;
  }
  void Set(float fX, float fY, float fZ, float fW) {
    x = fX;
    y = fY;
    z = fZ;
    w = fW;
  }
  float x, y, z, w;
};
class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
};
class NiTransform {
public:
  NiTransform() : m_fScale(1.0f) {}
  bool IsIdentity() const;
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};

class TESRace;

class Instance {
public:
  void *vtable;
  unsigned int m_uiRefCount;
  BSTArray<NiAVObject *> kBones;
  char pad28[0x60 - 0x28];
  NiTransform kPivotOriginOffset;
};
class BSGeometry {
public:
  char pad0[0x140];
  Instance *spSkinInstance;
};

struct BoneOriginVisitor {
  TESRace *const &apRace;
  const SEX &aeGender;
  Instance *const &pskin;
  unsigned int &currboneindex;
  int operator()(NiAVObject *const &apBone) const;
};
extern int BSDismemberUtils_lambda_aae1f05c_operator_call(const BoneOriginVisitor &aVisitor, NiAVObject *const &apBone);
inline int BoneOriginVisitor::operator()(NiAVObject *const &apBone) const { return BSDismemberUtils_lambda_aae1f05c_operator_call(*this, apBone); }

namespace BSDismember {
void CalculateBoneOriginOffset(TESRace *apRace, BSGeometry *apGeometry, SEX aeGender);
}

// src: PC_PDB_2019 0x140299870
void BSDismember::CalculateBoneOriginOffset(TESRace *apRace, BSGeometry *apGeometry, SEX aeGender) {
  Instance *pskin = apGeometry->spSkinInstance;
  if (apRace) {
    if (pskin) {
      NiTransform pivotoffset;
      pivotoffset = pskin->kPivotOriginOffset;
      if (pivotoffset.IsIdentity()) {
        unsigned int currboneindex = 0;
        BoneOriginVisitor visitor = {apRace, aeGender, pskin, currboneindex};
        pskin->kBones.ForEach(visitor);
      }
    }
  }
}
}   // namespace ns_BSDismember_CalculateBoneOriginOffset_TESRace

// @f4 0x14029a330  shared/tempeffects/BSDismemberUtils.cpp:1334
namespace ns_BSDismember_FindSkinnedBoneIndex {
struct Instance {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t BoneA_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t BoneTransA_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t spBoneData;
    void* pRootParent;
};

struct Context {
    void** result;
    Instance** object;
};

struct NameInfo {
    const char* name;
    uint32_t unk08;
};

struct Scratch {
    char buffer[0x1000];
    NameInfo info;
};

struct String {
    const char* text;
};

extern "C" const char str_empty;
extern "C" void* BSFlattenedBoneTree_Find(void* allocator, int count);
extern "C" int BSDismemberUtils_lambda_8f881acc_operator_call(Context* context, const void* value);
extern "C" const char* BSFixedString_QString(const char* name);
extern "C" void BSStringT_char_4096_FixedLengthMemoryManagementPol_SPrintF(char* buffer, const char* format, const char* value);
extern "C" void* BSFixedString_ctor_char(String* self, const char* text);
extern "C" void BSFixedString_dtor(String* self);

int BSDismember_FindSkinnedBoneIndex(Instance* apSkinInstance, const char* arDismemberBoneName)
{
    String value;
    void* pbonetree = BSFlattenedBoneTree_Find(apSkinInstance->pRootParent, 1);
    Context findboneid;
    findboneid.result = &pbonetree;
    findboneid.object = &apSkinInstance;
    int status = BSDismemberUtils_lambda_8f881acc_operator_call(&findboneid, arDismemberBoneName);
    if (status != -1)
        return status;

    Scratch strSkinBone;
    strSkinBone.info.name = 0;
    strSkinBone.info.unk08 = 0;
    const char* source = BSFixedString_QString(arDismemberBoneName);
    BSStringT_char_4096_FixedLengthMemoryManagementPol_SPrintF(strSkinBone.buffer, "%s_skin", source);
    const char* chosen = strSkinBone.info.name != 0 ? strSkinBone.info.name : &str_empty;
    void* built = BSFixedString_ctor_char(&value, chosen);
    int outcome = BSDismemberUtils_lambda_8f881acc_operator_call(&findboneid, built);
    BSFixedString_dtor(&value);
    return outcome;
}
}   // namespace ns_BSDismember_FindSkinnedBoneIndex

// @f4 0x14029a720  shared/tempeffects/BSDismemberUtils.cpp:65
namespace ns_BSDismember_ExtractVertexData {
struct Object;

struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010[0x10];
    uint8_t unknown020[0x10];
    uint8_t unknown030[0x10];
    uint8_t unknown040[0x10];
    uint8_t unknown050[0x10];
    uint8_t unknown060[0x10];
    uint8_t unknown070[0x10];
    uint8_t unknown080[0x1];
    uint8_t unknown081[0x1];
    uint8_t unknown082[0x1];
    uint8_t unknown083[0xd];
    uint16_t unknown090;
};

void BSGraphics_Utility_UnpackVertexData(void*, uint16_t, uint64_t, uint8_t*, uint8_t*, uint8_t*, uint8_t*, uint8_t*, uint8_t*, Object*, uint8_t*, uint8_t*, uint8_t*, uint8_t*, uint8_t*);  // BSGraphics::Utility::UnpackVertexData (src: PDB 1.10.155)

namespace BSDismember {
    void ExtractVertexData(void*, uint16_t, uint64_t, Object*);
}

// src: PDB 1.10.155 (function name, parameter names)
void BSDismember::ExtractVertexData(void* apVertices, uint16_t auiIndex, uint64_t auiVertexDesc, Object* arVD)
{
    arVD->unknown090 = auiIndex;
    BSGraphics_Utility_UnpackVertexData(apVertices, auiIndex, auiVertexDesc, arVD->unknown020, arVD->unknown060, arVD->unknown070, arVD->unknown030, arVD->unknown040, arVD->unknown050, arVD, arVD->unknown010, arVD->unknown080, arVD->unknown081, arVD->unknown082, arVD->unknown083);
}
}   // namespace ns_BSDismember_ExtractVertexData

// @f4 0x14029b0b0  shared/tempeffects/BSDismemberUtils.cpp:249
namespace ns_BSDismember_StoreTriData {
struct Vec3
{
    float x;
    float y;
    float z;

    Vec3& operator=(const Vec3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};


// One input vertex of a triangle.
struct VertexData
{
    NiColorA vectorA;             // 0x00
    NiColorA vectorB;             // 0x10
    Vec3 point0;              // 0x20
    char pad2C[0x30 - 0x2C];
    Vec3 point1;              // 0x30
    char pad3C[0x40 - 0x3C];
    Vec3 point2;              // 0x40
    char pad4C[0x50 - 0x4C];
    Vec3 point3;              // 0x50
    char pad5C[0x60 - 0x5C];
    unsigned __int64 value60;           // 0x60
    char pad68[0x80 - 0x68];
    unsigned char color[4];             // 0x80
    char pad84[0x90 - 0x84];
    unsigned short key;                 // 0x90
    char pad92[0xA0 - 0x92];
    unsigned short slot;                // 0xA0
    char padA2[0xB0 - 0xA2];
    unsigned int valueB0;               // 0xB0
};

// Vertex and index storage for up to 0x800 vertices, one array per attribute.
struct MeatCapData
{
    Vec3 points[4][0x800];    // 0x000000
    unsigned __int64 values[0x800];     // 0x018000
    char pad1C000[0x20000 - 0x1C000];
    NiColorA vectors[2][0x800];   // 0x020000
    unsigned char colors[0x800][4];     // 0x030000
    unsigned int extras[0x800];         // 0x032000
    unsigned short indices[0x1800];     // 0x034000
    unsigned short keys[0x800];         // 0x037000
    char pad38000[0x346000 - 0x38000];
    unsigned short triangleTags[0x800]; // 0x346000
    unsigned short indexCount;          // 0x347000
    unsigned short vertexCount;         // 0x347002
};

void BSDismember_StoreTriData(VertexData* arV0, VertexData* arV1, VertexData* arV2,
                   MeatCapData* apMeatCap, unsigned char acFlags)
{
    unsigned short foundThird = 0xFFFF;
    unsigned short foundSecond = 0xFFFF;
    unsigned short foundFirst = 0xFFFF;
    for (unsigned short i = 0; i < apMeatCap->vertexCount; ++i)
    {
        if (arV0->key != 0xFFFF && apMeatCap->keys[i] == arV0->key)
            foundFirst = i;
        else if (arV0->slot != 0xFFFF)
            foundFirst = arV0->slot;

        if (arV1->key != 0xFFFF && apMeatCap->keys[i] == arV1->key)
            foundSecond = i;
        else if (arV1->slot != 0xFFFF)
            foundSecond = arV1->slot;

        if (arV2->key != 0xFFFF && apMeatCap->keys[i] == arV2->key)
            foundThird = i;
        else if (arV2->slot != 0xFFFF)
            foundThird = arV2->slot;
    }

    if (foundFirst != 0xFFFF)
    {
        apMeatCap->indices[apMeatCap->indexCount] = foundFirst;
    }
    else if (apMeatCap->vertexCount < 0x800)
    {
        apMeatCap->points[0][apMeatCap->vertexCount] = arV0->point0;
        apMeatCap->points[1][apMeatCap->vertexCount] = arV0->point1;
        apMeatCap->points[2][apMeatCap->vertexCount] = arV0->point2;
        apMeatCap->points[3][apMeatCap->vertexCount] = arV0->point3;
        apMeatCap->vectors[0][apMeatCap->vertexCount] = arV0->vectorA;
        apMeatCap->values[apMeatCap->vertexCount] = arV0->value60;
        apMeatCap->vectors[1][apMeatCap->vertexCount] = arV0->vectorB;
        apMeatCap->colors[apMeatCap->vertexCount][0] = arV0->color[0];
        apMeatCap->colors[apMeatCap->vertexCount][1] = arV0->color[1];
        apMeatCap->colors[apMeatCap->vertexCount][2] = arV0->color[2];
        apMeatCap->colors[apMeatCap->vertexCount][3] = arV0->color[3];
        apMeatCap->extras[apMeatCap->vertexCount] = arV0->valueB0;
        apMeatCap->keys[apMeatCap->vertexCount] = arV0->key;
        arV0->slot = apMeatCap->vertexCount;
        apMeatCap->indices[apMeatCap->indexCount] = arV0->slot;
        ++apMeatCap->vertexCount;
    }
    ++apMeatCap->indexCount;

    if (foundSecond != 0xFFFF)
    {
        apMeatCap->indices[apMeatCap->indexCount] = foundSecond;
    }
    else if (apMeatCap->vertexCount < 0x800)
    {
        apMeatCap->points[0][apMeatCap->vertexCount] = arV1->point0;
        apMeatCap->points[1][apMeatCap->vertexCount] = arV1->point1;
        apMeatCap->points[2][apMeatCap->vertexCount] = arV1->point2;
        apMeatCap->points[3][apMeatCap->vertexCount] = arV1->point3;
        apMeatCap->vectors[0][apMeatCap->vertexCount] = arV1->vectorA;
        apMeatCap->values[apMeatCap->vertexCount] = arV1->value60;
        apMeatCap->vectors[1][apMeatCap->vertexCount] = arV1->vectorB;
        apMeatCap->colors[apMeatCap->vertexCount][0] = arV1->color[0];
        apMeatCap->colors[apMeatCap->vertexCount][1] = arV1->color[1];
        apMeatCap->colors[apMeatCap->vertexCount][2] = arV1->color[2];
        apMeatCap->colors[apMeatCap->vertexCount][3] = arV1->color[3];
        apMeatCap->extras[apMeatCap->vertexCount] = arV1->valueB0;
        apMeatCap->keys[apMeatCap->vertexCount] = arV1->key;
        arV1->slot = apMeatCap->vertexCount;
        apMeatCap->indices[apMeatCap->indexCount] = arV1->slot;
        ++apMeatCap->vertexCount;
    }
    ++apMeatCap->indexCount;

    if (foundThird != 0xFFFF)
    {
        apMeatCap->indices[apMeatCap->indexCount] = foundThird;
    }
    else if (apMeatCap->vertexCount < 0x800)
    {
        apMeatCap->points[0][apMeatCap->vertexCount] = arV2->point0;
        apMeatCap->points[1][apMeatCap->vertexCount] = arV2->point1;
        apMeatCap->points[2][apMeatCap->vertexCount] = arV2->point2;
        apMeatCap->points[3][apMeatCap->vertexCount] = arV2->point3;
        apMeatCap->vectors[0][apMeatCap->vertexCount] = arV2->vectorA;
        apMeatCap->values[apMeatCap->vertexCount] = arV2->value60;
        apMeatCap->vectors[1][apMeatCap->vertexCount] = arV2->vectorB;
        apMeatCap->colors[apMeatCap->vertexCount][0] = arV2->color[0];
        apMeatCap->colors[apMeatCap->vertexCount][1] = arV2->color[1];
        apMeatCap->colors[apMeatCap->vertexCount][2] = arV2->color[2];
        apMeatCap->colors[apMeatCap->vertexCount][3] = arV2->color[3];
        apMeatCap->extras[apMeatCap->vertexCount] = arV2->valueB0;
        apMeatCap->keys[apMeatCap->vertexCount] = arV2->key;
        arV2->slot = apMeatCap->vertexCount;
        apMeatCap->indices[apMeatCap->indexCount] = arV2->slot;
        ++apMeatCap->vertexCount;
    }
    ++apMeatCap->indexCount;

    apMeatCap->triangleTags[apMeatCap->indexCount / 3 - 1] = acFlags;
}
}   // namespace ns_BSDismember_StoreTriData

// @f4 0x14029c1f0  shared/tempeffects/BSDismemberUtils.cpp:831
namespace ns_BSDismember_GetReferencePoseForBone_TESRace {
class NiPoint4
{
public:
    struct NiPoint4Struct
    {
        float x;
        float y;
        float z;
        float w;
    };

    void Set(float fX, float fY, float fZ, float fW) throw() { v.x = fX; v.y = fY; v.z = fZ; v.w = fW; }
    NiPoint4& operator=(const NiPoint4& pt) throw() { Set(pt.v.x, pt.v.y, pt.v.z, pt.v.w); return *this; }

    union
    {
        NiPoint4Struct v;
        float m_pt[4];
    };
};

class NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& mat) throw()
    {
        for (int i = 0; i < 3; i++)
            m_pEntry[i] = mat.m_pEntry[i];
        return *this;
    }

    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiAVObject : public NiRefObject
{
public:
    unsigned char pad10[0x70 - 0x10];
    NiTransform m_kWorld;
};

class NiNode : public NiAVObject
{
};


class TESModel
{
public:
    void* pVTable;
    BSFixedString cModel;
    unsigned char pad10[0x20];
};

class TESRace
{
public:
    unsigned char pad00[0xc0];
    TESModel pSkeletonModel[2];
};

enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

namespace BSResource
{
    enum ErrorCode
    {
        EC_NONE = 0
    };
}

namespace BSModelDB
{
namespace DBTraits
{
    struct ArgsType
    {
        ArgsType() throw() : pData(0), bFlag0(false), bFlag1(false), bFlag2(false), bFlag3(false), bFlag4(false), bFlag5(true) {}

        void* pData;
        unsigned char bFlag0 : 1;
        unsigned char bFlag1 : 1;
        unsigned char bFlag2 : 1;
        unsigned char bFlag3 : 1;
        unsigned char bFlag4 : 1;
        unsigned char bFlag5 : 1;
    };
}
}

namespace BSModelDB
{
    BSResource::ErrorCode Demand(const char* apPath, NiPointer<NiNode>& arspNode, const DBTraits::ArgsType& arArgs) throw();
}

struct UpdateRequest
{
    UpdateRequest() throw() : fTime(0.0f), pData0(0), pData1(0), uiFlags(0) {}

    float fTime;
    void* pData0;
    void* pData1;
    unsigned int uiFlags;
};

void ProcessForwardableRequest(void* apObject, void* apRequest) throw();

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTryCore, bool abDFS) throw();
};

namespace BSDismember
{
    // src: PC_PDB_2019 0x14029c1f0
    bool GetReferencePoseForBone(TESRace* apRace, BSFixedString const& arBoneName, NiTransform& arReferencePose, SEX aeGender) throw()
    {
        bool bFound = false;
        if (apRace)
        {
            TESModel* pModel = &apRace->pSkeletonModel[aeGender];
            if (!pModel->cModel.QLength())
                pModel = &apRace->pSkeletonModel[SEX_MALE];

            NiPointer<NiNode> spNode;
            BSModelDB::DBTraits::ArgsType argstype;
            BSModelDB::Demand(pModel->cModel.QString(), spNode, argstype);

            UpdateRequest request;
            ProcessForwardableRequest(spNode, &request);

            bool update = true;
            NiAVObject* spskeleton = BSUtilities::GetObjectByName(spNode, arBoneName, update, update);
            if (spskeleton)
            {
                bFound = true;
                arReferencePose = spskeleton->m_kWorld;
            }
        }
        return bFound;
    }
}
}   // namespace ns_BSDismember_GetReferencePoseForBone_TESRace

// @f4 0x14029c3d0  shared/tempeffects/BSDismemberUtils.cpp:868
namespace ns_BSDismemberUtils_lambda_aae1f05c_operator_call {
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMMaskW;

struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};

struct PackedRotation {
  __m128 row[3];
  __m128 rotate(__m128 v) const {
    PackedRotation weighted;
    weighted.row[0] = _mm_mul_ps(row[0], _mm_shuffle_ps(v, v, 0));
    weighted.row[1] = _mm_mul_ps(row[1], _mm_shuffle_ps(v, v, 0x55));
    weighted.row[2] = _mm_mul_ps(row[2], _mm_shuffle_ps(v, v, 0xaa));
    __m128 sum = _mm_add_ps(weighted.row[1], weighted.row[0]);
    return _mm_add_ps(sum, weighted.row[2]);
  }
};

struct AffineMatrix {
  PackedRotation rotation;
  __m128 origin;
  __m128 vector() const { return origin; }
  void setVector(__m128 v) { origin = v; }
};

struct NiMatrix3 {
  struct Row {
    float cells[4];
    Row &operator=(const Row &rhs) {
      cells[0] = rhs.cells[0];
      cells[1] = rhs.cells[1];
      cells[2] = rhs.cells[2];
      cells[3] = rhs.cells[3];
      return *this;
    }
    operator __m128() const { return _mm_load_ps(cells); }
    Row &operator=(__m128 v) {
      _mm_store_ps(cells, v);
      return *this;
    }
  };
  __declspec(align(16)) Row row[3];
};
// The translation and uniform scale occupy one aligned four-float row.
struct NiTransform {
  NiMatrix3 rotation;
  union {
    float packed[4];
    struct {
      NiPoint3 translation;
      float scale;
    };
  };

  __m128 vector() const { return _mm_load_ps(packed); }
  void setVector(__m128 v) { _mm_store_ps(packed, v); }

  NiTransform() : scale(1.0f) {}

  explicit NiTransform(const AffineMatrix &m) : scale(1.0f) { store(m); }

  NiTransform &operator=(const NiTransform &src) {
    store(src.load());
    return *this;
  }
  AffineMatrix load() const {
    AffineMatrix value;
    value.setVector(vector());
    value.rotation.row[2] = static_cast<__m128>(rotation.row[2]);
    value.rotation.row[0] = static_cast<__m128>(rotation.row[0]);
    value.rotation.row[1] = static_cast<__m128>(rotation.row[1]);
    return value;
  }
  void store(const AffineMatrix &value) {
    rotation.row[0] = value.rotation.row[0];
    rotation.row[1] = value.rotation.row[1];
    rotation.row[2] = value.rotation.row[2];
    setVector(value.vector());
  }
};

struct TransformKey {
  const char *text;
};
struct SourceRecord {
  void *recordHeader[2];
  TransformKey name;
};
struct TransformEntry {
  void *entryData[2];
  NiTransform transform;
};
struct TransformList {
  void *listHeader[2];
  TransformEntry *entries;
};
struct TransformTarget {
  unsigned char state[0x40];
  TransformList *list;
  unsigned char geometry[0x18];
  NiTransform transform;
};
struct TransformLookup;
extern bool BSDismember_GetReferencePoseForBone_TESRace(TransformLookup *, const TransformKey &,
                          NiTransform &, unsigned int);
struct TransformSearch {
  TransformLookup *const &lookup;
  const unsigned int &key;
  TransformTarget *const &target;
  unsigned int &index;
};
int BSDismemberUtils_lambda_aae1f05c_operator_call(const TransformSearch &search, SourceRecord *const &apBone) {
  NiTransform referencePoseTransform;
  if (apBone && BSDismember_GetReferencePoseForBone_TESRace(search.lookup, apBone->name, referencePoseTransform, search.key)) {
    TransformTarget *target = search.target;
    const NiTransform &rhs = target->list->entries[search.index].transform;
    AffineMatrix product;
    const AffineMatrix right = rhs.load();
    const AffineMatrix left = referencePoseTransform.load();
    const PackedRotation &basis = left.rotation;
    product.rotation.row[0] = basis.rotate(right.rotation.row[0]);
    product.rotation.row[1] = basis.rotate(right.rotation.row[1]);
    product.rotation.row[2] = basis.rotate(right.rotation.row[2]);
    const __m128 offset = right.vector();
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0), basis.row[0]);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0xaa), basis.row[2]);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0x55), basis.row[1]);
    __m128 rotated = _mm_add_ps(_mm_add_ps(y, x), z);
    __m128 factor = _mm_shuffle_ps(left.vector(), left.vector(), 0xff);
    __m128 translation = _mm_and_ps(left.vector(), DirectX_g_XMMask3);
    __m128 w = _mm_and_ps(right.vector(), DirectX_g_XMMaskW);
    __m128 xyz = _mm_and_ps(rotated, DirectX_g_XMMask3);
    __m128 composed = _mm_or_ps(w, xyz);
    product.setVector(_mm_add_ps(_mm_mul_ps(composed, factor), translation));
    NiTransform kbonedataxform;
    kbonedataxform = NiTransform(product);
    target->transform.rotation = kbonedataxform.rotation;
    target->transform.translation = kbonedataxform.translation;
    target->transform.scale = kbonedataxform.scale;
    return BSContainer::Stop;
  }
  ++search.index;
  return BSContainer::Continue;
}
}   // namespace ns_BSDismemberUtils_lambda_aae1f05c_operator_call

// @f4 0x14029c6b0  shared/tempeffects/BSDismemberUtils.cpp:930
namespace ns_BSDismemberUtils_lambda_db6fec29_operator_call {
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMMaskW;

struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};

struct PackedRotation {
  __m128 row[3];
  __m128 rotate(__m128 v) const {
    PackedRotation weighted;
    weighted.row[0] = _mm_mul_ps(row[0], _mm_shuffle_ps(v, v, 0));
    weighted.row[1] = _mm_mul_ps(row[1], _mm_shuffle_ps(v, v, 0x55));
    weighted.row[2] = _mm_mul_ps(row[2], _mm_shuffle_ps(v, v, 0xaa));
    __m128 sum = _mm_add_ps(weighted.row[1], weighted.row[0]);
    return _mm_add_ps(sum, weighted.row[2]);
  }
};

struct AffineMatrix {
  PackedRotation rotation;
  __m128 origin;
  __m128 vector() const { return origin; }
  void setVector(__m128 v) { origin = v; }
};

struct NiMatrix3 {
  struct Row {
    float cells[4];
    Row &operator=(const Row &rhs) {
      cells[0] = rhs.cells[0];
      cells[1] = rhs.cells[1];
      cells[2] = rhs.cells[2];
      cells[3] = rhs.cells[3];
      return *this;
    }
    operator __m128() const { return _mm_load_ps(cells); }
    Row &operator=(__m128 v) {
      _mm_store_ps(cells, v);
      return *this;
    }
  };
  __declspec(align(16)) Row row[3];
};
// The translation and uniform scale occupy one aligned four-float row.
struct NiTransform {
  NiMatrix3 rotation;
  union {
    float packed[4];
    struct {
      NiPoint3 translation;
      float scale;
    };
  };

  __m128 vector() const { return _mm_load_ps(packed); }
  void setVector(__m128 v) { _mm_store_ps(packed, v); }

  NiTransform() : scale(1.0f) {}

  explicit NiTransform(const AffineMatrix &m) : scale(1.0f) { store(m); }

  NiTransform &operator=(const NiTransform &src) {
    store(src.load());
    return *this;
  }
  AffineMatrix load() const {
    AffineMatrix value;
    value.setVector(vector());
    value.rotation.row[2] = static_cast<__m128>(rotation.row[2]);
    value.rotation.row[0] = static_cast<__m128>(rotation.row[0]);
    value.rotation.row[1] = static_cast<__m128>(rotation.row[1]);
    return value;
  }
  void store(const AffineMatrix &value) {
    rotation.row[0] = value.rotation.row[0];
    rotation.row[1] = value.rotation.row[1];
    rotation.row[2] = value.rotation.row[2];
    setVector(value.vector());
  }
};

struct TransformKey {
  const char *text;
};
struct SourceRecord {
  void *recordHeader[2];
  TransformKey name;
};
struct TransformEntry {
  void *entryData[2];
  NiTransform transform;
};
struct TransformList {
  void *listHeader[2];
  TransformEntry *entries;
};
struct TransformTarget {
  unsigned char state[0x40];
  TransformList *list;
  unsigned char geometry[0x18];
  NiTransform transform;
};
struct TransformLookup;
extern bool BSDismember_GetReferencePoseForBone_Actor(TransformLookup *, const TransformKey &,
                          NiTransform &);
struct TransformSearch {
  TransformLookup *const &lookup;
  TransformTarget *const &target;
  unsigned int &index;
};
int BSDismemberUtils_lambda_db6fec29_operator_call(const TransformSearch &search, SourceRecord *const &apBone) {
  NiTransform referencePoseTransform;
  if (apBone && BSDismember_GetReferencePoseForBone_Actor(search.lookup, apBone->name, referencePoseTransform)) {
    TransformTarget *target = search.target;
    const NiTransform &rhs = target->list->entries[search.index].transform;
    AffineMatrix product;
    const AffineMatrix right = rhs.load();
    const AffineMatrix left = referencePoseTransform.load();
    const PackedRotation &basis = left.rotation;
    product.rotation.row[0] = basis.rotate(right.rotation.row[0]);
    product.rotation.row[1] = basis.rotate(right.rotation.row[1]);
    product.rotation.row[2] = basis.rotate(right.rotation.row[2]);
    const __m128 offset = right.vector();
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0), basis.row[0]);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0xaa), basis.row[2]);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0x55), basis.row[1]);
    __m128 rotated = _mm_add_ps(_mm_add_ps(y, x), z);
    __m128 factor = _mm_shuffle_ps(left.vector(), left.vector(), 0xff);
    __m128 translation = _mm_and_ps(left.vector(), DirectX_g_XMMask3);
    __m128 w = _mm_and_ps(right.vector(), DirectX_g_XMMaskW);
    __m128 xyz = _mm_and_ps(rotated, DirectX_g_XMMask3);
    __m128 composed = _mm_or_ps(w, xyz);
    product.setVector(_mm_add_ps(_mm_mul_ps(composed, factor), translation));
    NiTransform kbonedataxform;
    kbonedataxform = NiTransform(product);
    target->transform.rotation = kbonedataxform.rotation;
    target->transform.translation = kbonedataxform.translation;
    target->transform.scale = kbonedataxform.scale;
    return BSContainer::Stop;
  }
  ++search.index;
  return BSContainer::Continue;
}
}   // namespace ns_BSDismemberUtils_lambda_db6fec29_operator_call

// @f4 0x14029c980  shared/tempeffects/BSDismemberUtils.cpp:959
struct Target
{
	void BSDismember_CalculateBoneOriginOffset_BSGeometry();
};

// src: reasoned - functor: runs BSDismember_CalculateBoneOriginOffset_BSGeometry on the captured object; always returns 0.
struct DeferredCall
{
	uint32_t BSDismemberUtils_lambda_96ea360c_operator_call();

	Target** target;  // 00
};

uint32_t DeferredCall::BSDismemberUtils_lambda_96ea360c_operator_call()
{
	(*target)->BSDismember_CalculateBoneOriginOffset_BSGeometry();
	return 0;
}

// @f4 0x14029d840  shared/tempeffects/BSDismemberUtils.cpp:1200
namespace ns_BSDismemberUtils_lambda_fd9da5dd_operator_call {
// The target vtable a heap-stored callable starts with, the memory manager's
// instance buffer and its init fence.
extern const unsigned char std_Func_impl_vftable_BSFlattenedBoneTree[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

class ProcessBone;
struct BonePartVisitor;
struct BoneSegmentVisitor;
struct BoneVisitorFunction;
struct FuncTarget;

void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* initFence);                               // MemoryManager::UpdateInitState   // src: PDB 1.10.155
void* MemoryManager_Allocate(void* cbuffer, size_t size, unsigned int alignment, bool aligned);    // MemoryManager::Allocate         // src: PDB 1.10.155
NiNode* Actor_GetNodeFromBodyPart(Actor* apActor, unsigned char cLimb);                               // Actor::GetNodeFromBodyPart      // src: PDB 1.10.155
BSFlattenedBoneTree* BSFlattenedBoneTree_Find(NiNode* apRoot, int iFirstPerson);                   // BSFlattenedBoneTree::Find       // src: PDB 1.10.155
int BSFlattenedBoneTree_GetBoneIndex(BSFlattenedBoneTree* apTree, const BSFixedString* apBoneName);          // BSFlattenedBoneTree::GetBoneIndex  // src: PDB 1.10.155
void BSFlattenedBoneTree_ForEachChild(BSFlattenedBoneTree* apTree, int iBoneIndex, BoneVisitorFunction* pfn); // BSFlattenedBoneTree::ForEachChild<std::function<...> >  // src: PDB 1.10.155
void BSDismemberUtils_lambda_2a0e6c0b_operator_call(ProcessBone* apProcessBone, NiNode* apNode, unsigned int uiSegmentId); // <lambda_2a0e6c0b...>::operator()  // src: PDB 1.10.155
void BSVisit_TraverseScenegraphNodes_lambda_b23c6cc7(NiNode* apRoot, const BoneSegmentVisitor* pVisitor);                   // BSVisit::TraverseScenegraphNodes<...>  // src: PDB 1.10.155


// A skinned mesh's segment table: how many segments it has and whether the
// dismemberment code treats it as a single one.  // src: PDB 1.10.155


// The bone stand-in the visitors of the dismemberment code capture.  // src: PC_PDB_2019
class ProcessBone
{
public:
    BSGeometrySegmentData** psegdata;  // 0x00
    Actor** apActor;                   // 0x08
    void** apGeometry;                 // 0x10
};

// What the body part visitor captures.  // src: PC_PDB_2019
struct BonePartVisitor
{
    Actor** apActor;                 // 0x00
    BSGeometrySegmentData** psegdata; // 0x08
    ProcessBone* pProcessBone;       // 0x10
};

// What the scene graph walk captures.  // src: PC_PDB_2019
struct BoneSegmentVisitor
{
    ProcessBone* pProcessBone;  // 0x00
    unsigned int* pSegmentId;   // 0x08
};

// Actor's vtable as far as this visitor needs it: the 3D getter.  // src: CommonLibF4
struct ActorVtbl
{
    void* apSlots[0x8B];                                               // 0x000
    NiNode* (*pGet3D)(Actor* apActor, bool abFirstPerson);             // 0x458
};

// The 0x20-byte function wrapper the bone walk fills: small-object storage and
// the heap target it points at.  // src: PDB 1.10.155
struct BoneVisitorFunction
{
    void* apStorage[3];  // 0x00
    FuncTarget* pTarget; // 0x18
};

// What the bone visitor the walk stores captures: the bone stand-in, the segment
// the part's geometry uses and the wrapper itself.  // src: PC_PDB_2019
struct BoneVisitorLambda
{
    ProcessBone* pProcessBone;    // 0x00
    unsigned int* pSegmentId;     // 0x08
    BoneVisitorFunction* pfn;     // 0x10
};

// The wrapper's target vtable: copy, move, call, type and the self-deleter.
// src: PDB 1.10.155
struct FuncTargetVtbl
{
    void* apCopy;                                                         // 0x00
    void* apMove;                                                         // 0x08
    void* apCall;                                                         // 0x10
    void* apType;                                                         // 0x18
    void (*pDeleteThis)(FuncTarget* pTarget, bool abDeallocate);          // 0x20
};

// The vtable of the callable base class (std::_Func_base), which its constructor sets first.
extern "C" const unsigned char std_Func_base_vftable_BSFlattenedBoneTree[];

// std::_Func_base: the heap block a function wrapper points at starts with its vtable.  // src: PDB 1.10.155
struct FuncTarget
{
    FuncTarget() : apVtbl((const FuncTargetVtbl*)std_Func_base_vftable_BSFlattenedBoneTree) {}

    const FuncTargetVtbl* apVtbl;    // 0x00
};

// std::_Func_impl up to its own vtable.
struct BoneVisitorTargetHeader : FuncTarget
{
    BoneVisitorTargetHeader() { apVtbl = (const FuncTargetVtbl*)std_Func_impl_vftable_BSFlattenedBoneTree; }
};

// std::_Callable_obj: the stored lambda.
struct BoneVisitorCallee
{
    BoneVisitorCallee(const BoneVisitorLambda& arLambda) : kObject(arLambda) {}

    BoneVisitorLambda kObject;       // 0x00
};

// std::allocator: empty.
struct BoneVisitorAllocator
{
    BoneVisitorAllocator() {}
    BoneVisitorAllocator(const BoneVisitorAllocator&) {}
};

// The callable the walk stores: the lambda and the allocator it came from.  // src: PDB 1.10.155
struct BoneVisitorTarget : BoneVisitorTargetHeader
{
    BoneVisitorTarget(const BoneVisitorLambda& arLambda, const BoneVisitorAllocator& arAllocator)
        : kCallee(arLambda), kAllocator(arAllocator)
    {
    }

    BoneVisitorCallee kCallee;       // 0x08: the callable the walk stores
    BoneVisitorAllocator kAllocator; // 0x20: to 0x28, the size the wrapper asks for
};

// Checks one body part for dismemberment: finds the bone it hangs from and walks
// that bone's children with the segment the part's geometry uses.
// src: PC_PDB_2019 0x14029d840 (<lambda_fd9da5dd8443d2262bef46937ec3954a>::operator())
char BSDismemberUtils_lambda_fd9da5dd_operator_call(BonePartVisitor* this_, const BGSBodyPart* arBodyPart)
{
    unsigned char cFlags = arBodyPart->Data.cFlags;
    if ((cFlags & 1) != 0 && (cFlags & 0x10) == 0)
    {
        unsigned int segmentid = arBodyPart->Data.cGeometrySegmentIndex;
        NiNode* pNode = Actor_GetNodeFromBodyPart(*this_->apActor, arBodyPart->Data.cType);
        if (pNode != nullptr)
        {
            BSGeometrySegmentData* psegdata = *this_->psegdata;
            unsigned int uiNumSegments = psegdata->bIgnoreSegments ? 1 : psegdata->uiNumSegments;
            if (uiNumSegments > segmentid)
            {
                NiNode* pGeometry = (*(ActorVtbl**)*this_->apActor)->pGet3D(*this_->apActor, false);
                BSFlattenedBoneTree* pBoneTree = BSFlattenedBoneTree_Find(pGeometry, 1);
                BoneVisitorFunction fn;
                if (pBoneTree != nullptr)
                {
                    BoneVisitorLambda kLambda;
                    kLambda.pProcessBone = this_->pProcessBone;
                    kLambda.pSegmentId = &segmentid;
                    kLambda.pfn = &fn;
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    BoneVisitorAllocator kAllocator;
                    void* pMemory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(BoneVisitorTarget), 0, false);
                    if (pMemory == nullptr)
                    {
                        std::_Xbad_alloc();
                        __debugbreak();
                    }
                    FuncTarget* pTarget = ::new (pMemory) BoneVisitorTarget(kLambda, kAllocator);
                    fn.pTarget = pTarget;
                    BSDismemberUtils_lambda_2a0e6c0b_operator_call(this_->pProcessBone, pNode, segmentid);
                    int iBoneIndex = BSFlattenedBoneTree_GetBoneIndex(pBoneTree, &pNode->m_kName);
                    BSFlattenedBoneTree_ForEachChild(pBoneTree, iBoneIndex, &fn);
                    if (fn.pTarget != nullptr)
                        fn.pTarget->apVtbl->pDeleteThis(fn.pTarget, fn.pTarget != (FuncTarget*)&fn);
                }
                else
                {
                    BoneSegmentVisitor* pVisitor = (BoneSegmentVisitor*)&fn;   // the walk reuses the wrapper's storage
                    pVisitor->pProcessBone = this_->pProcessBone;
                    pVisitor->pSegmentId = &segmentid;
                    BSVisit_TraverseScenegraphNodes_lambda_b23c6cc7(pNode, pVisitor);
                }
            }
        }
    }
    return 1;
}
}   // namespace ns_BSDismemberUtils_lambda_fd9da5dd_operator_call

// @f4 0x14029da10  shared/tempeffects/BSDismemberUtils.cpp:1117
namespace ns_BSDismemberUtils_lambda_58e31d7c_operator_call {
struct Context
{
    char pad[0x347158];
    uint32_t current;               // 0x347158
};

struct Table;

bool BSGeometrySegmentData_IsSubSegmentCuttable(Table* table, uint32_t id, uint32_t current);
int BSGeometrySegmentData_FindFirstEmptyCutOffsetEntry(Table* table, uint32_t id, uint32_t value);
void BSGeometrySegmentData_SetValidCutOffset(Table* table, uint32_t id, uint32_t current, int index, float amount);
void BSDismember_ProcessSegmentFaceCut(Context* ctx, uint32_t a, uint32_t b, uint32_t c, uint32_t* out);
bool BSDismember_ValidateMeatCapData(Context* ctx);

struct Lambda
{
    Context** ctx;        // 0x00
    Table** table;        // 0x08
    uint32_t* id;                  // 0x10
    Table** table2;       // 0x18
    float* amount;                 // 0x20
    bool* found;                   // 0x28

    int BSDismemberUtils_lambda_58e31d7c_operator_call(uint32_t value);
};

int Lambda::BSDismemberUtils_lambda_58e31d7c_operator_call(uint32_t value)
{
    int result = 1;
    (*ctx)->current = value;
    if (BSGeometrySegmentData_IsSubSegmentCuttable(*table, *id, (*ctx)->current))
    {
        uint32_t unused;
        BSDismember_ProcessSegmentFaceCut(*ctx, 0, 0, 0, &unused);
        Context* c = *ctx;
        if (BSDismember_ValidateMeatCapData(c))
        {
            int index = BSGeometrySegmentData_FindFirstEmptyCutOffsetEntry(*table, *id, value);
            if (index != -1)
                BSGeometrySegmentData_SetValidCutOffset(*table2, *id, (*ctx)->current, index, *amount);
            else
                *found = true;
            result = 0;
        }
    }
    return result;
}
}   // namespace ns_BSDismemberUtils_lambda_58e31d7c_operator_call

// @f4 0x14029db30  shared/tempeffects/BSDismemberUtils.cpp:1217
namespace ns_BSDismemberUtils_lambda_df3f751e_operator_call {
extern "C" void* BSFlattenedBoneTree_GetBoneNode_int(void* self, uint32_t id);
extern "C" void BSDismemberUtils_lambda_2a0e6c0b_operator_call(void* a, void* b, uint32_t c);
extern "C" void BSFlattenedBoneTree_ForEachChild(void* self, uint32_t id, void* arg);

struct Cls {
    void* unk00;
    uint32_t* unk08;
    void* unk10;
};

extern "C" void BSDismemberUtils_lambda_df3f751e_operator_call(Cls* self, void* arTree, uint32_t aBone)
{
    void* p = BSFlattenedBoneTree_GetBoneNode_int(arTree, aBone);
    if (p != nullptr && *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x100) != nullptr) {
        BSDismemberUtils_lambda_2a0e6c0b_operator_call(self->unk00, p, *self->unk08);
    }
    BSFlattenedBoneTree_ForEachChild(arTree, aBone, self->unk10);
}
}   // namespace ns_BSDismemberUtils_lambda_df3f751e_operator_call

// @f4 0x14029dbc0  shared/tempeffects/BSDismemberUtils.cpp:1238
namespace ns_BSDismemberUtils_lambda_b23c6cc7_operator_call {
uint64_t BSDismemberUtils_lambda_2a0e6c0b_operator_call(uint64_t, uint64_t, uint32_t);

uint32_t BSDismemberUtils_lambda_b23c6cc7_operator_call(uint64_t self, uint64_t apNode)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(apNode + 0x100);
    if (value1 == 0) {
        return BSVisit::Continue;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value2);
    BSDismemberUtils_lambda_2a0e6c0b_operator_call(value3, apNode, value4);
    return BSVisit::Continue;
}
}   // namespace ns_BSDismemberUtils_lambda_b23c6cc7_operator_call

// @f4 0x14029dc00  shared/tempeffects/BSDismemberUtils.cpp:1274
namespace ns_BSDismemberUtils_lambda_7f50d6b8_operator_call {
class NiObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t IsSubIndexTriShape() = 0;
};
uint64_t BSTObjectArena_Reserve_BSSubIndexTriShape(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern uint64_t FixedStrings_strSkinnedDecalNode;

uint32_t BSDismemberUtils_lambda_7f50d6b8_operator_call(uint64_t self, uint64_t apGeometry)
{
    const uint64_t callResult191 = reinterpret_cast<NiObject*>(apGeometry)->IsSubIndexTriShape();
    if (!(callResult191 == 0)) {
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(callResult191 + 0x28);
        const uint64_t value341 = FixedStrings_strSkinnedDecalNode;
        const uint64_t value411 = *reinterpret_cast<const uint64_t*>(value301 + 0x10);
        if (!(value411 == value341)) {
            const uint64_t value471 = *reinterpret_cast<const uint64_t*>(self);
            const uint64_t callResult501 = BSTObjectArena_Reserve_BSSubIndexTriShape(value471, value341, value301);
            if (!(callResult501 == 0)) {
                *reinterpret_cast<uint64_t*>(callResult501) = callResult191;
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult191)->value);
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSDismemberUtils_lambda_7f50d6b8_operator_call

// @f4 0x14029dc80  shared/tempeffects/BSDismemberUtils.cpp:1282
namespace ns_BSDismemberUtils_lambda_c15769e4_operator_call {
uint64_t BSDismember_CalculateBoneOriginOffset_BSDismemberUtils(uint64_t);
uint64_t BSDismember_CalculateValidDismembermentLocations_BSGeometry(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback_1e)(uint64_t);
typedef uint64_t (*MemberCallback_2f)(uint64_t);
typedef uint64_t (*MemberCallback_49)(uint64_t);
uint64_t BSGeometrySegmentSharedData_ClearValidCutOffsets(uint64_t);

uint32_t BSDismemberUtils_lambda_c15769e4_operator_call(uint64_t self, uint64_t arShape)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(self);
    const uint8_t value191 = *reinterpret_cast<const uint8_t*>(value101);
    if (!(value191 == 0)) {
        const uint64_t value241 = *reinterpret_cast<const uint64_t*>(arShape);
        const uint64_t value271 = *reinterpret_cast<const uint64_t*>(value241);
        const uint64_t callResult301 = (*reinterpret_cast<const MemberCallback_1e*>(value271 + 0x1d8))(value241);
        if (!(callResult301 == 0)) {
            const uint64_t value411 = *reinterpret_cast<const uint64_t*>(arShape);
            const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value411);
            const uint64_t callResult471 = (*reinterpret_cast<const MemberCallback_2f*>(value441 + 0x1d8))(value411);
            const uint64_t value531 = *reinterpret_cast<const uint64_t*>(callResult471 + 0x10);
            if (!(value531 == 0)) {
                BSGeometrySegmentSharedData_ClearValidCutOffsets(value531);
            }
            const uint64_t value671 = *reinterpret_cast<const uint64_t*>(arShape);
            const uint64_t value701 = *reinterpret_cast<const uint64_t*>(value671);
            const uint64_t callResult731 = (*reinterpret_cast<const MemberCallback_49*>(value701 + 0x1d8))(value671);
            const uint64_t value791 = *reinterpret_cast<const uint64_t*>(callResult731 + 0x10);
            if (!(value791 == 0)) {
                *reinterpret_cast<uint8_t*>(value791 + 0x60) = 0;
            }
        }
    }
    const uint64_t value921 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint64_t value961 = *reinterpret_cast<const uint64_t*>(value921);
    BSDismember_CalculateBoneOriginOffset_BSDismemberUtils(value961);
    const uint64_t value1041 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint64_t value1081 = *reinterpret_cast<const uint64_t*>(arShape);
    const uint64_t value1111 = *reinterpret_cast<const uint64_t*>(value1041);
    BSDismember_CalculateValidDismembermentLocations_BSGeometry(value1111, value1081);
    return BSContainer::Continue;
}
}   // namespace ns_BSDismemberUtils_lambda_c15769e4_operator_call

// @f4 0x14029dd20  shared/tempeffects/BSDismemberUtils.cpp:1308
namespace ns_BSDismemberUtils_lambda_40041bb6_operator_call {
class NiObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t IsSubIndexTriShape() = 0;
};
uint64_t BSTObjectArena_Reserve_BSSubIndexTriShape(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint32_t BSDismemberUtils_lambda_40041bb6_operator_call(uint64_t self, uint64_t apGeometry)
{
    const uint64_t callResult191 = reinterpret_cast<NiObject*>(apGeometry)->IsSubIndexTriShape();
    if (!(callResult191 == 0)) {
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(self);
        const uint64_t callResult331 = BSTObjectArena_Reserve_BSSubIndexTriShape(value301);
        if (!(callResult331 == 0)) {
            *reinterpret_cast<uint64_t*>(callResult331) = callResult191;
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult191)->value);
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSDismemberUtils_lambda_40041bb6_operator_call

// @f4 0x14029dd80  shared/tempeffects/BSDismemberUtils.cpp:1316
namespace ns_BSDismemberUtils_lambda_97616fed_operator_call {
extern "C" {
    void BSDismember_CalculateValidDismembermentLocations_BSGeometry(void* param_rcx, void* param_rdx);
}

int32_t BSDismemberUtils_lambda_97616fed_operator_call(void* self, void* arShape)
{
    void* param_rcx_deref_1 = *(void**)self;
    void* param_rdx_deref = *(void**)arShape;
    void* param_rcx_deref_2 = *(void**)param_rcx_deref_1;

    BSDismember_CalculateValidDismembermentLocations_BSGeometry(param_rcx_deref_2, param_rdx_deref);

    return BSContainer::Continue;
}
}   // namespace ns_BSDismemberUtils_lambda_97616fed_operator_call

// @f4 0x14029e070  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSDismemberUtils_lambda_ddd42e68_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BSDismemberUtils_lambda_ddd42e68_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BSDismemberUtils_lambda_ddd42e68_operator_call

// @f4 0x14029e0f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSDismemberUtils_lambda_36ad7138_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BSDismemberUtils_lambda_36ad7138_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BSDismemberUtils_lambda_36ad7138_operator_call

// @f4 0x14029e180  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDismemberUtils_lambda_a509bc0d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BSDismemberUtils_lambda_a509bc0d_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSDismemberUtils_lambda_a509bc0d_operator_call

// @f4 0x14029e1a0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BSDismemberUtils_lambda_a509bc0d_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x14029e1f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDismemberUtils_lambda_388f7aff_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSDismemberUtils_lambda_388f7aff_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BSDismemberUtils_lambda_388f7aff_operator_call

// @f4 0x14029e240  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDismemberUtils_lambda_388f7aff_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSDismemberUtils_lambda_388f7aff_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BSDismemberUtils_lambda_388f7aff_helper_func_cdecl

// @f4 0x14029e400  bscore/BSTObjectArena.h:195
namespace ns_BSTObjectArena_Add_BSSubIndexTriShape {
extern "C" void* BSTObjectArena_Reserve_BSSubIndexTriShape(void* self);

struct BSTObjectArena_Add_BSSubIndexTriShape_Struct {
    uint8_t unk00[0x38];
    uint32_t unk38;
};

struct BSTObjectArena_Add_BSSubIndexTriShape_Ref {
    void* unk00;
    volatile long refCount;
};

extern "C" uint32_t BSTObjectArena_Add_BSSubIndexTriShape(BSTObjectArena_Add_BSSubIndexTriShape_Struct* self, void* aP0)
{
    void** slot = reinterpret_cast<void**>(BSTObjectArena_Reserve_BSSubIndexTriShape(self));
    if (slot != nullptr) {
        *slot = aP0;
        if (aP0 != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<BSTObjectArena_Add_BSSubIndexTriShape_Ref*>(aP0)->refCount);
        }
    }
    return self->unk38 - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSSubIndexTriShape

// @f4 0x14029e440  bscore/BSTObjectArena.h:169
namespace ns_BSTObjectArena_Allocate_BSDismember {
void* BSTObjectArena_Reserve_BSDismember();
void BSDismember_DismembermentData_ctor(void*, void*);

void BSTObjectArena_Allocate_BSDismember(void*, void* arU0)
{
    void* result = BSTObjectArena_Reserve_BSDismember();
    if (result != 0) {
        BSDismember_DismembermentData_ctor(result, arU0);
    }
}
}   // namespace ns_BSTObjectArena_Allocate_BSDismember

// @f4 0x14029e470  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_BSDismember {
// src: PC_PDB_2019 0x14029e470

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { return static_cast<T*>(Allocator::data)[aiIndex]; }
};

namespace BSDismember {
	struct SortedBoneData {
		unsigned char ucIndex;
		float fAveragedWeight;
	};
}

struct BoneWeightFunctor {
	bool operator()(const BSDismember::SortedBoneData& arLeft, const BSDismember::SortedBoneData& arRight) const
	{
		return arLeft.fAveragedWeight < arRight.fAveragedWeight;
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot))
			--uiHigh;
		while (uiLow < uiHigh && !arFunctor(arArray[uiLow], kPivot))
			++uiLow;
		if (uiLow < uiHigh) {
			unsigned __int64* pFirst = (unsigned __int64*)&arArray[uiLow];
			unsigned __int64* pSecond = (unsigned __int64*)&arArray[uiHigh];
			unsigned __int64 kTemp = *pFirst;
			*pFirst = *pSecond;
			*pSecond = kTemp;
		}
	}
	unsigned __int64* pFirst = (unsigned __int64*)&arArray[aiLowIndex];
	unsigned __int64* pSecond = (unsigned __int64*)&arArray[uiHigh];
	unsigned __int64 kTemp = *pFirst;
	*pFirst = *pSecond;
	*pSecond = kTemp;
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BSDismember::SortedBoneData, BoneWeightFunctor, BSScrapArrayAllocator>(BSTArray<BSDismember::SortedBoneData, BSScrapArrayAllocator>&, const BoneWeightFunctor&, unsigned int, unsigned int);
}   // namespace ns_ArrayPartitionRecursive_BSDismember

// @f4 0x14029e590  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_BSDismember {
uint32_t ArrayPartitionRecursive_BSDismember(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_BSDismember(Sorter* arArray, void* arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    if (aiLowIndex < aiHighIndex) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_BSDismember(arArray, arFunctor, aiLowIndex, aiHighIndex);
            if (pivot != 0)
                ArrayQuickSortRecursive_BSDismember(arArray, arFunctor, aiLowIndex, pivot - 1);
            if (pivot >= arArray->count - 1)
                break;
            aiLowIndex = pivot + 1;
        } while (aiLowIndex < aiHighIndex);
    }
}
}   // namespace ns_ArrayQuickSortRecursive_BSDismember

// @f4 0x14029e620  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_ConnectedTRI {
// addr: 0x14029e620
// src: reasoned

void __fastcall BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BSDismemberUtils(void* dst, const void* src);

struct ConnectedTRI {
    uint64_t uiMyTriID;
    char data8[32];
    uint8_t bVisited;
};

struct ConnectedTRIArray {
    void* pad0;
    ConnectedTRI* pBuffer;
};

void __fastcall BSTArray_ConstructItems_ConnectedTRI(ConnectedTRIArray* pArray, uint32_t aiStartIndex, uint32_t aiCount, const ConnectedTRI* aP0)
{
    ConnectedTRI* pCurrent = &pArray->pBuffer[aiStartIndex];
    if (aiCount != 0) {
        uint64_t count = aiCount;
        do {
            if (pCurrent != nullptr) {
                pCurrent->uiMyTriID = aP0->uiMyTriID;
                BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BSDismemberUtils(pCurrent->data8, aP0->data8);
                pCurrent->bVisited = aP0->bVisited;
            }
            ++pCurrent;
            --count;
        } while (count != 0);
    }
}
}   // namespace ns_BSTArray_ConstructItems_ConnectedTRI

// @f4 0x14029e760  bscore/BSTArray.h:712
namespace ns_BSTArray_NiTransform_BSTArrayHeapAllocator_ForEach_lambda_2964c14f {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BSDismemberUtils_lambda_2964c14f_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_NiTransform_BSTArrayHeapAllocator_ForEach_lambda_2964c14f(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = BSDismemberUtils_lambda_2964c14f_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_NiTransform_BSTArrayHeapAllocator_ForEach_lambda_2964c14f

// @f4 0x14029e7d0  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_lambda_58e31d7c {
namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

class BSGeometrySegmentData
{
public:
    bool IsSubSegmentCuttable(unsigned int auiSegment, unsigned int auiSubSegment) const;
    unsigned int FindFirstEmptyCutOffsetEntry(unsigned int auiSegment, unsigned int auiSubSegment);
    void SetValidCutOffset(unsigned int auiSegment, unsigned int auiSubSegment,
                           unsigned int auiEntry, float afOffset) const;
};

namespace BSDismember
{
    struct MeatCapData
    {
        unsigned char data[0x347158];
    };

    class DismembermentData
    {
    public:
        MeatCapData kMeatCapData;
        unsigned int uiSubSegment;
    };

    bool ProcessSegmentFaceCut(DismembermentData*, bool, bool, bool, bool&);
    bool ValidateMeatCapData(MeatCapData*);
}

struct lambda_58e31d7c1dd6056d2cf2741969a949de
{
    BSDismember::DismembermentData*& rpDismembermentData;
    BSGeometrySegmentData*& rpSegmentData;
    unsigned int& ruiSegment;
    BSGeometrySegmentData*& rpValidCutData;
    float& rfCutOffset;
    bool& rbNoFreeCutOffset;

    __forceinline BSContainer::ForEachResult operator()(unsigned int auiSubSegment) const
    {
        rpDismembermentData->uiSubSegment = auiSubSegment;
        if (rpSegmentData->IsSubSegmentCuttable(ruiSegment, rpDismembermentData->uiSubSegment)) {
            bool bFaceCut;
            BSDismember::ProcessSegmentFaceCut(rpDismembermentData, false, false, false, bFaceCut);
            // Q14: Name the meat cap before validation.
            BSDismember::MeatCapData& rMeatCapData = rpDismembermentData->kMeatCapData;
            if (BSDismember::ValidateMeatCapData(&rMeatCapData)) {
                const unsigned int uiEntry =
                    rpSegmentData->FindFirstEmptyCutOffsetEntry(ruiSegment, auiSubSegment);
                if (uiEntry != static_cast<unsigned int>(-1))
                    rpValidCutData->SetValidCutOffset(
                        ruiSegment, rpDismembermentData->uiSubSegment, uiEntry, rfCutOffset);
                else
                    rbNoFreeCutOffset = true;
                return BSContainer::kStop;
            }
        }
        return BSContainer::kContinue;
    }
};

template <unsigned int Alignment>
class BSTObjectArenaScrapAlignAlloc
{
    void* pAllocator;
};

template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : public Allocator
{
    struct Page
    {
        T aItems[PageSize];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

public:
    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& aFunctor) const;
};

// src: PC_PDB_2019 0x14029e7d0
template <>
template <>
BSContainer::ForEachResult BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::
    ForEach(const lambda_58e31d7c1dd6056d2cf2741969a949de& aFunctor) const
{
    const Page* pPage = pHead;
    unsigned int uiRemaining = Size;
    const unsigned int* pItem = reinterpret_cast<const unsigned int*>(pCurrHeadPos);
    const unsigned int* pEnd = pPage->aItems + 32;
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    while (uiRemaining--) {
        if (eResult != BSContainer::kContinue)
            break;
        eResult = aFunctor(*pItem);
        ++pItem;
        if (pItem >= pEnd) {
            pPage = pPage->pNext;
            if (pPage) {
                pItem = pPage->aItems;
                pEnd = pPage->aItems + 32;
            }
        }
    }
    return eResult;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_58e31d7c

// @f4 0x14029e970  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_lambda_97616fed {
struct ChunkPage {
    uint64_t items[32];
    ChunkPage* next;
};

extern "C" void BSDismember_CalculateValidDismembermentLocations_BSGeometry(void* obj, uint64_t item);

struct ChunkQueue {
    uint64_t u00;
    ChunkPage* headPage;
    uint64_t u10;
    uint64_t u18;
    uint64_t u20;
    uint64_t u28;
    uint64_t* headPtr;
    uint32_t count;

    uint32_t BSTObjectArena_ForEach_lambda_97616fed(void*** visitor);
};

// Iterates over queued items across 256-byte pages and invokes BSDismember_CalculateValidDismembermentLocations_BSGeometry for each.
// src: reasoned name
uint32_t ChunkQueue::BSTObjectArena_ForEach_lambda_97616fed(void*** aFunctor) {
    ChunkPage* page = headPage;
    uint32_t rem = count;
    uint64_t* cur = headPtr;
    uint64_t* pageEnd = page->items + 32;
    while (rem) {
        --rem;
        BSDismember_CalculateValidDismembermentLocations_BSGeometry(**aFunctor, *cur);
        ++cur;
        if (cur >= pageEnd) {
            page = page->next;
            if (page) {
                cur = page->items;
                pageEnd = page->items + 32;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_97616fed

// @f4 0x14029ea10  bscore/BSTArray.h:712
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_aae1f05c {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BSDismemberUtils_lambda_aae1f05c_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_aae1f05c(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = BSDismemberUtils_lambda_aae1f05c_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_aae1f05c

// @f4 0x14029ea80  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_lambda_c15769e4 {
// addr: 0x14029ea80
// src: PC_PDB_2019 0x14029ea80
// src: public symbol name, PC_PDB_2019 0x14029ea80

struct Shared
{
    uint8_t pad00[0x60];
    uint8_t bFlag;
    void BSGeometrySegmentSharedData_ClearValidCutOffsets() throw();
};

struct SegData
{
    uint8_t pad00[0x10];
    Shared* pShared;
};

struct BSSubIndexTriShape
{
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
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual SegData* GetSegments();
};

struct Block
{
    BSSubIndexTriShape* items[32];
    Block* pNext;
};

struct Ref;
void BSDismember_CalculateBoneOriginOffset_BSDismemberUtils(Ref* a) throw();
void BSDismember_CalculateValidDismembermentLocations_BSGeometry(Actor* a, BSSubIndexTriShape* g) throw();

struct Lambda
{
    bool* pFlag;
    Ref** ppActor;
};

struct Arena
{
    uint64_t pad00;
    Block* pHead;
    uint8_t pad10[0x20];
    BSSubIndexTriShape** pCurr;
    uint32_t uiSize;
};

int BSTObjectArena_ForEach_lambda_c15769e4(Arena* self, const Lambda* aFunctor) throw()
{
    Block* pBlock = self->pHead;
    uint32_t n = self->uiSize;
    BSSubIndexTriShape** p = self->pCurr;
    BSSubIndexTriShape** pEnd = pBlock->items + 32;
    while (n != 0)
    {
        n--;
        if (*aFunctor->pFlag)
        {
            if ((*p)->GetSegments())
            {
                SegData* s = (*p)->GetSegments();
                if (s->pShared)
                    s->pShared->BSGeometrySegmentSharedData_ClearValidCutOffsets();
                s = (*p)->GetSegments();
                if (s->pShared)
                    s->pShared->bFlag = 0;
            }
        }
        BSDismember_CalculateBoneOriginOffset_BSDismemberUtils(*aFunctor->ppActor);
        BSDismember_CalculateValidDismembermentLocations_BSGeometry((Actor*)*aFunctor->ppActor, *p);
        p++;
        if (p >= pEnd)
        {
            pBlock = pBlock->pNext;
            if (pBlock)
            {
                p = pBlock->items;
                pEnd = pBlock->items + 32;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_c15769e4

// @f4 0x14029eb70  bscore/BSTArray.h:712
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_db6fec29 {
struct Entry;
struct Visitor;

struct EntryArray {
    Entry** entries;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;

    Entry** At(uint32_t index) const
    {
        Entry** entry = 0;
        if (size)
            entry = entries + index;
        return entry;
    }
};

int32_t BSDismemberUtils_lambda_db6fec29_operator_call(Visitor* visitor, Entry** entry);

// Visits every entry; stops and returns the result as soon as one is not 1 (continue).
int32_t BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_db6fec29(EntryArray* array, Visitor* functor)
{
    int32_t result = 1;
    Entry** it = array->At(0);
    Entry** end = array->At(array->size);
    for (; it != end; ++it) {
        result = BSDismemberUtils_lambda_db6fec29_operator_call(functor, it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_db6fec29

// @f4 0x14029ec60  gamebryo/corelibs/nimain/BSFlattenedBoneTree.h:353
namespace ns_BSFlattenedBoneTree_ForEachChild {
namespace BSContainer
{
    enum ForEachResult { kAbort = 0, kContinue = 1 };
}

class BSFlattenedBoneTree
{
public:
    struct FlattenedBone
    {
        char pad00[0x82];
        uint16_t firstChild;     // 0x82
        uint16_t childCount;    // 0x84
        uint16_t nextSibling;    // 0x86
        char pad88[0xa0 - 0x88];
    };

    template <class F>
    BSContainer::ForEachResult ForEachChild(int aBoneIndex, const F& arFunctor) const;

    char pad00[0x148];
    FlattenedBone* pBoneA;      // 0x148
};

// src: PC_PDB_2019 0x14029ec60
template <class F>
BSContainer::ForEachResult BSFlattenedBoneTree::ForEachChild(int aBoneIndex, const F& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    const FlattenedBone& bone = pBoneA[aBoneIndex];
    int count = bone.childCount;
    if (count)
    {
        uint16_t child = bone.firstChild;
        for (int i = 0; i < count; ++i)
        {
            const FlattenedBone& current = pBoneA[(int16_t)child];
            result = arFunctor(*this, (int16_t)child);
            if (result == BSContainer::kAbort)
                break;
            child = current.nextSibling;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSFlattenedBoneTree::ForEachChild<std::function<BSContainer::ForEachResult (const BSFlattenedBoneTree&, int)> >(int, const std::function<BSContainer::ForEachResult (const BSFlattenedBoneTree&, int)>&) const;
}   // namespace ns_BSFlattenedBoneTree_ForEachChild

// @f4 0x14029ed20  shared/tesforms/character/BGSBodyPartData.h:75
namespace ns_BGSBodyPartData_ForEachPart_lambda_fd9da5dd {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

extern const unsigned char std_Func_impl_vftable_BSFlattenedBoneTree[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

struct NiNode
{
    uint8_t reserved00[0x10];
    uint8_t kName[8];
};

struct Actor;
struct ActorVtable
{
    void* reservedSlots[139];
    NiNode* (*GetRootNode)(Actor* actor, int mode);
};

struct Actor
{
    ActorVtable* vtable;
};


struct ProcessBoneCallable;
struct BGSBodyPart;

struct DismembermentFunctor
{
    Actor** apActor;
    BSGeometrySegmentData** psegdata;
    ProcessBoneCallable* processBone;
    inline void operator()(BGSBodyPart* part) const;
};

struct BGSBodyPart
{
    uint8_t reserved00[0x114];
    uint8_t cFlags;
    uint8_t cType;
    uint8_t reserved116[0xa];
    uint8_t cGeometrySegmentIndex;
};

struct DismembermentFunctor;

struct BGSBodyPartData
{
    uint8_t reserved00[0x58];
    BGSBodyPart* pPartArray[26];

    void ForEachPart(DismembermentFunctor* arFunctor);
};

struct BoneTree;

struct BoneFunctionImpl;
struct BoneTreeFunction;

struct BoneFunctionVtable
{
    void* reservedSlots[4];
    void (*_Delete_this)(BoneFunctionImpl* impl, bool deallocate);
};

struct BoneFunctionBase
{
    const BoneFunctionVtable* vtable;

    BoneFunctionBase(const BoneFunctionVtable* vtable_) : vtable(vtable_) {}
    BoneFunctionBase() : vtable(nullptr) {}
};

struct BoneTreeFunction;

struct BoneCallable
{
    ProcessBoneCallable* processBone;
    const unsigned int* segmentIndex;
    BoneTreeFunction* function;

    BoneCallable(ProcessBoneCallable* processBone_, const unsigned int* segmentIndex_, BoneTreeFunction* function_)
        : processBone(processBone_), segmentIndex(segmentIndex_), function(function_)
    {
    }
};

struct BoneFunctionImpl : BoneFunctionBase
{
    ProcessBoneCallable* processBone;
    const unsigned int* segmentIndex;
    BoneTreeFunction* function;

    BoneFunctionImpl() {}
    BoneFunctionImpl(BoneCallable callable)
        : BoneFunctionBase((const BoneFunctionVtable*)std_Func_impl_vftable_BSFlattenedBoneTree), processBone(callable.processBone), segmentIndex(callable.segmentIndex), function(callable.function)
    {
    }
};

struct BoneTreeFunction
{
    uint8_t space[0x18];
    BoneFunctionImpl* impl;
};

struct FallbackVisitor
{
    ProcessBoneCallable* processBone;
    const unsigned int* segmentIndex;
};

NiNode* Actor_GetNodeFromBodyPart(Actor* actor, unsigned int limb) throw(); // Q14:
BoneTree* BSFlattenedBoneTree_Find(NiNode* rootNode, int mode) throw(); // Q14:
void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* initFence) throw(); // Q14:
void* MemoryManager_Allocate(void* cbuffer, size_t size, unsigned int alignment, bool aligned) throw(); // Q14:
void BSDismemberUtils_lambda_2a0e6c0b_operator_call(ProcessBoneCallable* processBone, NiNode* node, unsigned int segmentIndex) throw(); // Q14:
int BSFlattenedBoneTree_GetBoneIndex(BoneTree* boneTree, const uint8_t* name) throw(); // Q14:
int BSFlattenedBoneTree_ForEachChild(BoneTree* boneTree, int boneIndex, BoneTreeFunction* function) throw(); // Q14:
void BSVisit_TraverseScenegraphNodes_lambda_b23c6cc7(NiNode* node, FallbackVisitor* visitor) throw(); // Q14:

inline void DismembermentFunctor::operator()(BGSBodyPart* part) const
{
    uint8_t cFlags = part->cFlags;
    if ((cFlags & 1) != 0 && (cFlags & 0x10) == 0)
    {
        unsigned int cType = part->cType;
        unsigned int cGeometrySegmentIndex = part->cGeometrySegmentIndex;
        NiNode* nodeFromBodyPart = Actor_GetNodeFromBodyPart(*this->apActor, cType);
        if (nodeFromBodyPart != nullptr)
        {
            BSGeometrySegmentData* segmentData = *this->psegdata;
            unsigned int uiNumSegments = 1;
            if (segmentData->bIgnoreSegments == 0)
                uiNumSegments = segmentData->uiNumSegments;
            if (uiNumSegments > cGeometrySegmentIndex)
            {
                NiNode* rootNode = (*this->apActor)->vtable->GetRootNode(*this->apActor, 0);
                BoneTree* boneTree = BSFlattenedBoneTree_Find(rootNode, 1);
                if (boneTree != nullptr)
                {
                    ProcessBoneCallable* processBone = this->processBone;
                    BoneTreeFunction function;
                    BoneFunctionImpl stackImpl;
                    stackImpl.vtable = (const BoneFunctionVtable*)std_Func_impl_vftable_BSFlattenedBoneTree;
                    stackImpl.processBone = processBone;
                    stackImpl.segmentIndex = &cGeometrySegmentIndex;
                    stackImpl.function = &function;
                    BoneTreeFunction* functionPtr = &function;
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    BoneFunctionImpl* impl = (BoneFunctionImpl*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x28, 0, false);
                    if (impl == nullptr)
                    {
                        std::_Xbad_alloc();
                        __debugbreak();
                    }
                    impl = new (impl) BoneFunctionImpl(stackImpl);
                    function.impl = impl;
                    BSDismemberUtils_lambda_2a0e6c0b_operator_call(this->processBone, nodeFromBodyPart, cGeometrySegmentIndex);
                    int boneIndex = BSFlattenedBoneTree_GetBoneIndex(boneTree, nodeFromBodyPart->kName);
                    BSFlattenedBoneTree_ForEachChild(boneTree, boneIndex, functionPtr);
                    if (function.impl != nullptr)
                        function.impl->vtable->_Delete_this(function.impl, function.impl != (BoneFunctionImpl*)function.space);
                }
                else
                {
                    FallbackVisitor visitor;
                    visitor.processBone = this->processBone;
                    visitor.segmentIndex = &cGeometrySegmentIndex;
                    BSVisit_TraverseScenegraphNodes_lambda_b23c6cc7(nodeFromBodyPart, &visitor);
                }
            }
        }
    }
}

// src: PC_PDB_2019 0x14029ed20
void BGSBodyPartData::ForEachPart(DismembermentFunctor* arFunctor)
{
    for (unsigned int i = 0; i < 26; ++i)
    {
        if (pPartArray[i])
        {
            (*arFunctor)(pPartArray[i]);
        }
    }
}
}   // namespace ns_BGSBodyPartData_ForEachPart_lambda_fd9da5dd

// @f4 0x14029ef10  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_BSDismember {
uint32_t ArrayPartitionRecursive_BSDismember(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_BSDismember(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_BSDismember(SortList* arArray, void* arFunctor)
{
    uint32_t count = arArray->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_BSDismember(arArray, arFunctor, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_BSDismember(arArray, arFunctor, 0, pivot - 1);
            if (pivot < arArray->count - 1)
                ArrayQuickSortRecursive_BSDismember(arArray, arFunctor, pivot + 1, last);
        }
    }
}
}   // namespace ns_QuickSort_BSDismember

// @f4 0x14029ef90  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_40041bb6 {
class NiNode;
class BSGeometry;
class BSSubIndexTriShape;

// src: RTTI / vtable layout (slot 4 IsNode, slot 8 IsGeometry, slot 13 IsSubIndexTriShape return this in the
// matching classes)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual BSGeometry* IsGeometry();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();

    long m_uiRefCount;  // 08 (NiRefObject)
};

class BSGeometry : public NiAVObject
{
};

class BSSubIndexTriShape : public BSGeometry
{
};

class NiNode : public NiAVObject
{
public:
    char pad10[0x110];          // NiAVObject data, not used here
    void* childrenVtable;       // 120 NiTObjectArray<NiPointer<NiAVObject>>
    NiAVObject** children;      // 128
    uint16_t childrenCapacity;  // 130
    uint16_t childrenSize;      // 132
};

// src: Gamebryo NiPointer (smart pointer that holds a reference)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }

    T* m_pObject;
};

template <unsigned int ALIGN>
struct BSTObjectArenaScrapAlignAlloc
{
};

// src: PC_PDB_2019 (BSTObjectArena<T, Allocator, PAGE>; only what this function uses)
template <class T, class Allocator, unsigned int PAGE>
class BSTObjectArena
{
public:
    template <class Arg>
    void Add(Arg arg)
    {
        void* pSlot = Reserve();
        if (pSlot)
            new (pSlot) T(arg);
    }

private:
    void* Reserve();
};

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1
    };

    typedef BSTObjectArena<NiPointer<BSSubIndexTriShape>, BSTObjectArenaScrapAlignAlloc<16>, 32> SubIndexArena;

    // The geometry visitor of this instantiation (BSDismemberUtils): collects every sub-index tri shape.
    struct CollectSubIndexTriShapes
    {
        BSVisitControl operator()(BSGeometry* apGeometry) const
        {
            BSSubIndexTriShape* pShape = apGeometry->IsSubIndexTriShape();
            if (pShape)
                rArena.Add(pShape);
            return kContinue;
        }

        SubIndexArena& rArena;
    };

    // src: PC_PDB_2019 (BSVisit::TraverseScenegraphGeometries, depth-first walk calling the visitor on each geometry)
    template <class Visitor>
    BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, const Visitor& visitor)
    {
        BSVisitControl result = kContinue;
        if (apAVObject) {
            BSGeometry* pGeometry = apAVObject->IsGeometry();
            if (pGeometry) {
                result = visitor(pGeometry);
            } else {
                NiNode* pNode = apAVObject->IsNode();
                if (pNode) {
                    uint32_t count = pNode->childrenSize;
                    for (uint32_t i = 0; i < count; ++i) {
                        if (result == kStop)
                            break;
                        NiAVObject* pChild = pNode->children[i];
                        result = TraverseScenegraphGeometries(pChild, visitor);
                    }
                }
            }
        }
        return result;
    }

    template BSVisitControl TraverseScenegraphGeometries<CollectSubIndexTriShapes>(NiAVObject* apAVObject,
        const CollectSubIndexTriShapes& visitor);
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_40041bb6

// @f4 0x14029f060  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_7f50d6b8 {
extern "C" extern void* FixedStrings_strSkinnedDecalNode;
extern "C" void** BSTObjectArena_Reserve_BSSubIndexTriShape(void* arr);

struct Inner { uint8_t pad00[0x10]; void* key; };
struct Sub { uint64_t vt; volatile long refCount; uint32_t pad0c; uint8_t pad10[0x18]; Inner* inner; };

struct NiNode;
struct NiObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void v4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual Sub* GetSub();
};
struct NiAVObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual NiNode* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual NiObject* IsGeometry();
};
struct NiNode : public NiAVObject {
    uint8_t pad08[0x120];
    NiAVObject** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor {
    void* arr;
    uint32_t operator()(NiObject* g) const {
        Sub* s = g->GetSub();
        if (s && s->inner->key != FixedStrings_strSkinnedDecalNode) {
            void** slot = BSTObjectArena_Reserve_BSSubIndexTriShape(arr);
            if (slot) {
                *slot = s;
                _InterlockedIncrement(&s->refCount);
            }
        }
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x14029f060
uint32_t Traverse(NiAVObject* apAVObject, Functor& visitor) {
    uint32_t res = 0;
    if (apAVObject) {
        NiObject* geom = apAVObject->IsGeometry();
        if (geom) {
            res = visitor(geom);
        } else {
            NiNode* node = apAVObject->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject* child = node->children[i];
                    res = Traverse(child, visitor);
                }
            }
        }
    }
    return res;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_7f50d6b8

// @f4 0x14029f140  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_96ea360c {
extern "C" void BSDismember_CalculateBoneOriginOffset_BSGeometry(void* a, void* g);

struct NiNode;
struct BSGeom {

};
struct NiAVObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual NiNode* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeom* IsGeometry();
};
struct NiNode : public NiAVObject {
    uint8_t pad08[0x120];
    NiAVObject** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor {
    void** pTarget;
    uint32_t operator()(BSGeom* g) const {
        BSDismember_CalculateBoneOriginOffset_BSGeometry(*pTarget, g);
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x14029f140
uint32_t Traverse(NiAVObject* apAVObject, Functor& visitor) {
    uint32_t res = 0;
    if (apAVObject) {
        BSGeom* geom = apAVObject->IsGeometry();
        if (geom) {
            res = visitor(geom);
        } else {
            NiNode* node = apAVObject->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject* child = node->children[i];
                    res = Traverse(child, visitor);
                }
            }
        }
    }
    return res;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_96ea360c

// @f4 0x14029f1f0  bsmain/bsnodevisitation.h:92
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_b23c6cc7 {
void BSDismemberUtils_lambda_2a0e6c0b_operator_call(void* arg1, void* arg2, uint32_t arg3);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_b23c6cc7(void* ap3D, void* visitor)
{
    uint32_t result = 0;

    if (ap3D != 0) {
        void* node = ((void* (__fastcall**)(void*))*(void**)ap3D)[4](ap3D);
        if (node != 0) {
            if (*(void**)((char*)node + 0x100) != 0) {
                BSDismemberUtils_lambda_2a0e6c0b_operator_call(*(void**)visitor, node, **(uint32_t**)((char*)visitor + 8));
            }

            uint32_t count = *(uint16_t*)((char*)node + 0x132);
            uint32_t index = 0;
            if (count != 0) {
                uintptr_t offset = 0;
                do {
                    if (result == 1) {
                        break;
                    }
                    void* child = *(void**)(*(char**)((char*)node + 0x128) + offset);
                    if (child != 0) {
                        result = BSVisit_TraverseScenegraphNodes_lambda_b23c6cc7(child, visitor);
                    }
                    ++index;
                    offset += 8;
                } while (index < count);
            }
        }
    }

    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_b23c6cc7

// @f4 0x14029f2f0  VC/xmemory0:22
namespace ns_std_Allocate_BSFlattenedBoneTree {
// The scrap-heap manager and the word holding its one-time setup state.
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

namespace std {
    __declspec(dllimport, noreturn) void _Xbad_alloc(void);
}

// Take a block from the shared scrap heap, setting the manager up on first use.
inline void* ScrapAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
}

void* std_Allocate_BSFlattenedBoneTree(size_t _Count)
{
    void* ptr = 0;
    if (_Count == 0)
        ;
    else if (((size_t)(-1) / 40 < _Count) || (ptr = ScrapAllocate(_Count * 40)) == 0)
        std::_Xbad_alloc();
    return ptr;
}
}   // namespace ns_std_Allocate_BSFlattenedBoneTree

// @f4 0x14029f360  VC/xrefwrap:431
namespace ns_std_Callable_obj_ApplyX_BSFlattenedBoneTree {
struct Arg2;
struct Result0;
struct Object;
struct Type3_8;

struct Arg2
{
	unsigned int u0;
};

struct Result0
{
	char pad00[0x100];
	unsigned __int64 u100;
};

struct Object
{
	unsigned __int64 u0;
	Type3_8* p8;
	unsigned __int64 u10;
};

struct Type3_8
{
	unsigned int u0;
};

Result0* BSFlattenedBoneTree_GetBoneNode_int(unsigned __int64, unsigned int);
void BSDismemberUtils_lambda_2a0e6c0b_operator_call(unsigned __int64, Result0*, unsigned int);
void BSFlattenedBoneTree_ForEachChild(unsigned __int64, unsigned int, unsigned __int64);

void std_Callable_obj_ApplyX_BSFlattenedBoneTree(Object* apThis, unsigned __int64 _V0, Arg2* _V1)
{
	unsigned int v0 = _V1->u0;
	Result0* r0 = BSFlattenedBoneTree_GetBoneNode_int(_V0, v0);
	Result0* v1 = r0;
	if (v1)
	{
	if (v1->u100)
	{
	BSDismemberUtils_lambda_2a0e6c0b_operator_call(apThis->u0, v1, apThis->p8->u0);
	}
	}
	BSFlattenedBoneTree_ForEachChild(_V0, v0, apThis->u10);
}
}   // namespace ns_std_Callable_obj_ApplyX_BSFlattenedBoneTree

// @f4 0x14029f5f0  bscore/BSScrapArray.inl:72
namespace ns_BSScrapArray_unsigned_int_ctor_BSDismemberUtils {
void BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BSDismemberUtils(void* apThis);

void* BSScrapArray_unsigned_int_ctor_BSDismemberUtils(void* apThis)
{
	BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BSDismemberUtils(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_unsigned_int_ctor_BSDismemberUtils

// @f4 0x14029f610  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSDismember_ConnectedTRI_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BSDismember_ConnectedTRI_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BSDismember_ConnectedTRI_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BSDismember_ConnectedTRI_ctor

// @f4 0x14029f640  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSDismember_SortedBoneData_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BSDismember_SortedBoneData_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BSDismember_SortedBoneData_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BSDismember_SortedBoneData_ctor

// @f4 0x14029f670  bscore/bsstring.h:953
struct S {
    char pad00[0x1000];
    uint64_t a1000;
    uint32_t a1008;
};

S* BSStaticStringT_4096_ctor(S* self)
{
    self->a1000 = 0;
    self->a1008 = 0;
    return self;
}

// @f4 0x14029f690  bscore/bsstring.h:480
namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_ctor {
struct S {
    char pad00[0x1000];
    uint64_t a1000;
    uint32_t a1008;
};

S* BSStringT_char_4096_FixedLengthMemoryManagementPol_ctor(S* self)
{
    self->a1000 = 0;
    self->a1008 = 0;
    return self;
}
}   // namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_ctor

// @f4 0x14029f6b0  bscore/BSTArray.inl:102
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BSDismemberUtils {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTArray<unsigned int, BSScrapArrayAllocator>.  src: PC_PDB_2019 0x14029f6b0
class Unknown {
public:
    // The copy constructor.  src: PC_PDB_2019 0x14029f6b0
    Unknown* BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BSDismemberUtils(const Unknown& aCopy);

    const uint32_t* begin() const
    {
        const uint32_t* first = nullptr;
        if (base.size) {
            first = static_cast<const uint32_t*>(allocator.data);
        }
        return first;
    }
    const uint32_t* end() const
    {
        const uint32_t* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const uint32_t*>(allocator.data) + base.size;
        }
        return last;
    }

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(uint32_t));
    }

    void Add(const uint32_t& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint32_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<uint32_t*>(allocator.data) + index) uint32_t(item);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

Unknown* Unknown::BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BSDismemberUtils(const Unknown& aCopy)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    const uint32_t* item = aCopy.begin();
    const uint32_t* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BSDismemberUtils

// @f4 0x14029f7a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_ctor

// @f4 0x14029f7d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_ctor

// @f4 0x14029f830  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_ctor

// @f4 0x14029f870  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_BSSubIndexTriShape {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BSSubIndexTriShape(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BSSubIndexTriShape

// @f4 0x14029f8b0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_BSDismember {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BSDismember(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BSDismember

// @f4 0x14029f8f0  bscore/BSTObjectArena.h:632
void BSTObjectArenaScrapAllocBase_ctor(void* apThis);

void* BSTObjectArenaScrapAlignAlloc_16_ctor(void* apThis)
{
	BSTObjectArenaScrapAllocBase_ctor(apThis);
	return apThis;
}

// @f4 0x14029f920  gamebryo/corelibs/nimain/nismartpointer.h:106
namespace ns_NiPointer_BSSubIndexTriShape_ctor {

// A counted reference to a RefCounted.
struct RefPointer {
    RefPointer(RefCounted* object);

    RefCounted* object;
};

// Takes a new reference to the object.
RefPointer::RefPointer(RefCounted* object) : object(object)
{
    if (object)
        _InterlockedIncrement(&object->refCount);
}
}   // namespace ns_NiPointer_BSSubIndexTriShape_ctor

// @f4 0x14029f940  VC/xrefwrap:409
namespace ns_std_Callable_obj_lambda_df3f751e_0_ctor_BSDismemberUtils {
struct Copy3 { uint64_t a; uint64_t b; uint64_t c; };
Copy3* std_Callable_obj_lambda_df3f751e_0_ctor_BSDismemberUtils(Copy3* self, Copy3* _Right)
{
    self->a = _Right->a;
    self->b = _Right->b;
    self->c = _Right->c;
    return self;
}
}   // namespace ns_std_Callable_obj_lambda_df3f751e_0_ctor_BSDismemberUtils

// @f4 0x14029f960  VC/xrefwrap:404
namespace ns_std_Callable_obj_lambda_df3f751e_0_ctor_BSDismemberUtils_2 {
struct Copy3 { uint64_t a; uint64_t b; uint64_t c; };
Copy3* std_Callable_obj_lambda_df3f751e_0_ctor_BSDismemberUtils_2(Copy3* self, Copy3* _Right)
{
    self->a = _Right->a;
    self->b = _Right->b;
    self->c = _Right->c;
    return self;
}
}   // namespace ns_std_Callable_obj_lambda_df3f751e_0_ctor_BSDismemberUtils_2

// @f4 0x14029f980
namespace ns_std_Func_base_ctor {
extern const char std_Func_base_vftable_BSFlattenedBoneTree[];

DispatchObject* std_Func_base_ctor(DispatchObject* self)
{
    self->dispatch = std_Func_base_vftable_BSFlattenedBoneTree;
    return self;
}
}   // namespace ns_std_Func_base_ctor

// @f4 0x14029f990  VC/functional:239
namespace ns_std_Func_impl_ctor_BSFlattenedBoneTree {
extern char std_Func_impl_vftable_BSFlattenedBoneTree;
struct Src { uint64_t a, b, c; };
struct Dst { void* vtbl; uint64_t a, b, c; };
Dst* std_Func_impl_ctor_BSFlattenedBoneTree(Dst* self, Src* _Val)
{
    self->vtbl = &std_Func_impl_vftable_BSFlattenedBoneTree;
    self->a = _Val->a;
    self->b = _Val->b;
    self->c = _Val->c;
    return self;
}
}   // namespace ns_std_Func_impl_ctor_BSFlattenedBoneTree

// @f4 0x14029f9c0  VC/xmemory0:569
// Returns the object itself.
void* std_allocator_ctor_BSContainer_ForEachResult_BSFlattenedBoneTree_BSDismemberUtils(void* self) { return self; }

// @f4 0x14029f9d0  VC/xmemory0:565
namespace ns_std_allocator_ctor_BSContainer_ForEachResult_BSFlattenedBoneTree_BSDismemberUtils_2 {
// Returns the object itself.
void* std_allocator_ctor_BSContainer_ForEachResult_BSFlattenedBoneTree_BSDismemberUtils_2(void* self) { return self; }
}   // namespace ns_std_allocator_ctor_BSContainer_ForEachResult_BSFlattenedBoneTree_BSDismemberUtils_2

// @f4 0x14029f9e0  VC/xmemory0:569
// Returns the object itself.
void* std_allocator_ctor_Func_impl_Callable_obj_0_BSDismemberUtils(void* self) { return self; }

// @f4 0x14029f9f0  VC/xmemory0:565
namespace ns_std_allocator_ctor_Func_impl_Callable_obj_0_BSDismemberUtils_2 {
// Returns the object itself.
void* std_allocator_ctor_Func_impl_Callable_obj_0_BSDismemberUtils_2(void* self) { return self; }
}   // namespace ns_std_allocator_ctor_Func_impl_Callable_obj_0_BSDismemberUtils_2

// @f4 0x14029fa00
namespace ns_BSDismember_ConnectedTRI_ctor_BSDismemberUtils {
extern "C" void BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BSDismemberUtils(void* self, void* src);

extern "C" void* BSDismember_ConnectedTRI_ctor(void* self, void* src)
{
    uint8_t* dst = reinterpret_cast<uint8_t*>(self);
    uint8_t* s = reinterpret_cast<uint8_t*>(src);
    *reinterpret_cast<uint64_t*>(dst) = *reinterpret_cast<uint64_t*>(s);
    BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BSDismemberUtils(dst + 8, s + 8);
    dst[0x28] = s[0x28];
    return self;
}
}   // namespace ns_BSDismember_ConnectedTRI_ctor_BSDismemberUtils

// @f4 0x14029fa40  shared/tempeffects/BSDismemberUtils.cpp:674
namespace ns_BSDismember_ConnectedTRI_ctor_uint64 {

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.  src: modding community (Buffout 4 PDB)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

namespace BSDismember {
// A TRI file joined to a dismembered part.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct ConnectedTRI {
    ConnectedTRI(uint64_t id);

    // BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
    static void BSTArrayBase_ctor(void* array);

    uint64_t id;
    BSScrapArrayAllocator allocator;
    uint8_t items[8];
    bool loaded;
};

// src: modding community (Buffout 4 PDB)
ConnectedTRI::ConnectedTRI(uint64_t id) : id(id)
{
    BSTArrayBase_ctor(items);
    loaded = false;
}
}
}   // namespace ns_BSDismember_ConnectedTRI_ctor_uint64

// @f4 0x14029fa70  shared/tempeffects/BSDismember.h:328
namespace ns_BSDismember_DismembermentData_ctor {
// src: PC_PDB_2019 0x14029fa70
// BSDismember::DismembermentData::DismembermentData(const InitParams& arInitParams): copies the cut transforms and
// plane, resolves the triangle shape's vertex/index streams and allocates one flag byte per triangle.

struct NiMatrix3 {
    __m128 entry[3];

    NiMatrix3() {}
    NiMatrix3(const NiMatrix3& other) {
        _mm_store_ps(reinterpret_cast<float*>(&entry[0]), _mm_load_ps(reinterpret_cast<const float*>(&other.entry[0])));
        _mm_store_ps(reinterpret_cast<float*>(&entry[1]), _mm_load_ps(reinterpret_cast<const float*>(&other.entry[1])));
        _mm_store_ps(reinterpret_cast<float*>(&entry[2]), _mm_load_ps(reinterpret_cast<const float*>(&other.entry[2])));
    }
};

struct NiTransform {
    NiMatrix3 m_Rotate;    // 00
    union {
        struct {
            NiPoint3 m_Translate;  // 30
            float m_fScale;        // 3c
        };
        __m128 m_TranslateScale;
    };

    NiTransform() : m_fScale(1.0f) {}
    NiTransform(const NiTransform& other) : m_Rotate(other.m_Rotate) {
        m_fScale = 1.0f;
        _mm_store_ps(reinterpret_cast<float*>(&m_TranslateScale), _mm_load_ps(reinterpret_cast<const float*>(&other.m_TranslateScale)));
    }
};

namespace BSGraphics {
struct TriShapeDataAccess {
    void* pDirect;              // 00
    uint8_t unknown08[0x18];    // 08
    uint32_t uiDataOffset;      // 20
    uint32_t unknown24;         // 24
    uint8_t* pData;             // 28
    uint8_t* pFallback;         // 30
};
}

struct IndexBuffer;

struct TriShapeVtbl {
    void* unknownSlots[61];
    IndexBuffer* (*GetCustomIndexBuffer)(void* shape);  // 1e8
};

struct TriShape {
    TriShapeVtbl* vtable;           // 000
    uint8_t unknown008[0x148];      // 008
    uint64_t uiVertexDesc;          // 150
    uint8_t unknown158[0x8];        // 158
    uint32_t uiNumTris;             // 160
    uint8_t unknown164[0x1c];       // 164
    uint32_t uiNumCustomIndices;    // 180
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSGraphics_gRenderer;
extern const __m128 xmm_7f7fffff7f7fffff7f7fffff7f7fffff;
extern const __m128 xmm_ff7fffffff7fffffff7fffffff7fffff;

BSGraphics::TriShapeDataAccess* BSGraphics_Utility_GetTriShapeDataAccess(TriShape* shape, bool create);                                   // Utility::GetTriShapeDataAccess
BSGraphics::TriShapeDataAccess* BSGraphics_Renderer_GetTriShapeDataAccess_IndexBuffer(void* renderer, IndexBuffer* buffer, bool create);  // Renderer::GetTriShapeDataAccess
uint64_t BSGeometry_GetVertexDesc(TriShape* shape);                                                                        // BSGeometry::GetVertexDesc
void MemoryManager_UpdateInitState(void* manager, uint32_t* state);                                                             // MemoryManager::UpdateInitState
void* MemoryManager_GetThreadScrapHeap(void* manager);                                                                             // MemoryManager::GetThreadScrapHeap
void* ScrapHeap_Allocate(void* scrapHeap, uint64_t size, uint64_t alignment);                                        // ScrapHeap::Allocate

namespace BSDismember {
struct MeatCapData;
void BSDismember_MeatCapData_ctor(MeatCapData* data);  // MeatCapData::MeatCapData

struct MeatCapData {
    MeatCapData() { BSDismember_MeatCapData_ctor(this); }

    uint8_t data[0x347010];
};

struct DismembermentData {
    struct InitParams {
        NiTransform kSharedXForm;   // 00
        NiTransform kOriginOffset;  // 40
        __m128 vCutPos;             // 80
        __m128 vCutNormal;          // 90
        TriShape* pOriginalTri;     // a0
    };

    DismembermentData(const InitParams& arInitParams);

    MeatCapData MCData;                          // 000000
    NiTransform kRefPose;                        // 347010
    NiTransform kSharedXForm;                    // 347050
    NiTransform kOriginOffset;                   // 347090
    __m128 vCutPos;                              // 3470d0
    __m128 vCutNormal;                           // 3470e0
    __m128 vMinExtents;                          // 3470f0
    __m128 vMaxExtents;                          // 347100
    TriShape* pOriginalTri;                      // 347110
    BSGraphics::TriShapeDataAccess* pTriData;    // 347118
    BSGraphics::TriShapeDataAccess* pCustomData; // 347120
    const uint8_t* pVerts;                       // 347128
    const uint8_t* pIndices;                     // 347130
    const uint8_t* pBones;                       // 347138
    uint8_t* pFlags;                             // 347140
    uint64_t uiVertDesc;                         // 347148
    uint32_t uiStride;                           // 347150
    uint32_t uiSegment;                          // 347154
    uint32_t uiSubSegment;                       // 347158
    uint32_t uiNumTris;                          // 34715c
    bool bNoBodyStump;                           // 347160
    bool bForceBody;                             // 347161
    bool bForceLimb;                             // 347162
    bool bValid;                                 // 347163
};

DismembermentData::DismembermentData(const InitParams& arInitParams)
    : kSharedXForm(arInitParams.kSharedXForm),
      kOriginOffset(arInitParams.kOriginOffset),
      vCutPos(arInitParams.vCutPos),
      vCutNormal(arInitParams.vCutNormal),
      pOriginalTri(arInitParams.pOriginalTri),
      pTriData(0),
      pCustomData(0) {
    if (pOriginalTri) {
        pTriData = BSGraphics_Utility_GetTriShapeDataAccess(pOriginalTri, true);
        pVerts = pTriData->pData;
        pBones = pVerts + ((pOriginalTri->uiVertexDesc >> 26) & 0x3c);
        IndexBuffer* customIndices = pOriginalTri->vtable->GetCustomIndexBuffer(pOriginalTri);
        if (customIndices) {
            uiNumTris = pOriginalTri->uiNumCustomIndices / 3;
            pCustomData = BSGraphics_Renderer_GetTriShapeDataAccess_IndexBuffer(&BSGraphics_gRenderer, customIndices, true);
            pIndices = pCustomData->pDirect ? pCustomData->pData + pCustomData->uiDataOffset : pCustomData->pFallback;
        } else {
            uiNumTris = pOriginalTri->uiNumTris;
            pIndices = pTriData->pDirect ? pTriData->pData + pTriData->uiDataOffset : pTriData->pFallback;
        }
        uiVertDesc = BSGeometry_GetVertexDesc(pOriginalTri);
        uiStride = static_cast<uint32_t>((uiVertDesc << 2) & 0x3c);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        pFlags = static_cast<uint8_t*>(ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), uiNumTris, 16));
        memset(pFlags, 0, uiNumTris);
        const __m128 minExtents = _mm_load_ps(reinterpret_cast<const float*>(&xmm_7f7fffff7f7fffff7f7fffff7f7fffff));
        const __m128 maxExtents = _mm_load_ps(reinterpret_cast<const float*>(&xmm_ff7fffffff7fffffff7fffffff7fffff));
        _mm_store_ps(reinterpret_cast<float*>(&vMinExtents), minExtents);
        _mm_store_ps(reinterpret_cast<float*>(&vMaxExtents), maxExtents);
    }
}
}
}   // namespace ns_BSDismember_DismembermentData_ctor

// @f4 0x14029fd70  shared/tempeffects/BSDismember.h:95
namespace ns_BSDismember_MeatCapData_ctor {
struct NiColorA
{
    uint64_t first;
    uint64_t second;
};

struct Cell
{
    uint16_t unk00;
    uint16_t unk02;
    uint16_t unk04;
    uint16_t unk06;
    uint8_t unk08[0x200];
};

struct MeatCapData
{
    uint8_t unk00[0x20000];
    NiColorA array1[2048];
    NiColorA array2[2048];
    uint8_t unk30000[0xa200];
    Cell array3[6144];
    uint8_t unk346200[0xe00];
    uint32_t field347000;
    uint16_t OldToNewIndexCount;
    uint16_t unk347006;
    uint32_t EdgeIntersectCount;
};

void BSDismember_MeatCapData_Init(MeatCapData* object);

MeatCapData* BSDismember_MeatCapData_ctor(MeatCapData* object)
{
    uint64_t* first = &object->array1[0].second;
    for (int i = 0x7ff; i >= 0; --i)
    {
        first[-1] = 0;
        first[0] = 0;
        first += 2;
    }

    uint64_t* second = &object->array2[0].second;
    for (int i = 0x7ff; i >= 0; --i)
    {
        second[-1] = 0;
        second[0] = 0;
        second += 2;
    }

    Cell* cell = object->array3;
    for (int i = 0x17ff; i >= 0; --i)
    {
        cell->unk04 = 0;
        cell->unk06 = 0;
        ++cell;
    }

    object->field347000 = 0;
    object->OldToNewIndexCount = 0;
    object->EdgeIntersectCount = 0;
    BSDismember_MeatCapData_Init(object);
    return object;
}
}   // namespace ns_BSDismember_MeatCapData_ctor

// @f4 0x14029fe50  shared/tempeffects/BSDismember.h:175
namespace ns_BSDismember_VertexData_ctor {
union __declspec(align(16)) NiColorA
{
public:
    struct
    {
        float r, g, b, a;
    };
    struct
    {
        uint32_t rBits, gBits, bBits, aBits;
    };
    struct
    {
        uint64_t rg;
        uint64_t ba;
    };

    NiColorA()
    {
        rg = 0;
        ba = 0;
    }
};

struct __declspec(align(16)) NiPoint3A
{
    float x, y, z, w;

    NiPoint3A& operator=(const NiPoint3A& value)
    {
        _mm_store_ps(&x, _mm_load_ps(&value.x));
        return *this;
    }
};

union __declspec(align(16)) NiPoint2
{
public:
    struct
    {
        float x, y;
    };
    uint64_t bits;

    NiPoint2& operator=(const NiPoint2& value)
    {
        bits = value.bits;
        return *this;
    }
};

struct __declspec(align(16)) BoneIndex
{
    unsigned char value[4];
};

struct __declspec(align(16)) Index
{
    uint16_t value;
};

union __declspec(align(16)) EyeData
{
    float value;
    uint32_t bits;
};

extern uint32_t NiColorA_WHITE;
extern uint32_t NiColorA_WHITE_g;
extern uint32_t NiColorA_WHITE_b;
extern uint32_t NiColorA_WHITE_a;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern NiPoint2 NiPoint2_ZERO;

namespace BSDismember
{
struct VertexData
{
    NiColorA Color;
    NiColorA BoneWeights;
    NiPoint3A Position;
    NiPoint3A Normal;
    NiPoint3A Binormal;
    NiPoint3A Tangent;
    NiPoint2 TexCoord0;
    NiPoint2 TexCoord1;
    BoneIndex uiBoneIndex;
    Index uiOriginalIndex;
    Index uiMyIndex;
    EyeData fEyeData;

    VertexData();
};

// src: PC_PDB_2019 0x14029fe50
VertexData::VertexData()
{
    __m128 zero = _mm_setzero_ps();
    Color.rBits = NiColorA_WHITE;
    Color.gBits = NiColorA_WHITE_g;
    Color.bBits = NiColorA_WHITE_b;
    const uint32_t alpha = NiColorA_WHITE_a;

    _mm_store_ss(&BoneWeights.r, zero);
    Color.aBits = alpha;
    _mm_store_ss(&BoneWeights.g, zero);
    _mm_store_ss(&BoneWeights.b, zero);
    _mm_store_ss(&BoneWeights.a, zero);

    Tangent.x = NiPoint3_ZERO;
    Tangent.y = NiPoint3_ZERO_y;
    Tangent.z = NiPoint3_ZERO_z;
    Position = Normal = Binormal = Tangent;

    TexCoord0 = TexCoord1 = NiPoint2_ZERO;
    memset(uiBoneIndex.value, 0, sizeof(uiBoneIndex.value));
    fEyeData.bits = 0;
    uiMyIndex.value = 0xffff;
}
}
}   // namespace ns_BSDismember_VertexData_ctor

// @f4 0x14029ff10
namespace ns_BSScrapArray_BSDismember_ConnectedTRI_dtor {
void BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_dtor();

void BSScrapArray_BSDismember_ConnectedTRI_dtor(void)
{
    BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_dtor();
    return;
}
}   // namespace ns_BSScrapArray_BSDismember_ConnectedTRI_dtor

// @f4 0x14029ff20
namespace ns_BSScrapArray_BSDismember_SortedBoneData_dtor {
struct BSDismember_SortedBoneData;  // BSDismember::SortedBoneData
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSDismember::SortedBoneData, BSScrapArrayAllocator>
struct BSDismember_SortedBoneDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSDismember_SortedBoneData_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSDismember_SortedBoneDataArrayScrap::BSScrapArray_BSDismember_SortedBoneData_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSDismember_SortedBoneData_dtor

// @f4 0x14029ff50
namespace ns_BSStaticStringT_4096_dtor {
struct LocalS { char pad0[0x1000]; void* p; };
void BSStaticStringT_4096_dtor(LocalS* self)
{
    if (self->p)
        self->p = 0;
}
}   // namespace ns_BSStaticStringT_4096_dtor

// @f4 0x14029ff70  bscore/bsstring.h:670
namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_dtor {
struct LocalS { char pad0[0x1000]; void* p; };
void BSStringT_char_4096_FixedLengthMemoryManagementPol_dtor(LocalS* self)
{
    if (self->p)
        self->p = 0;
}
}   // namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_dtor

// @f4 0x14029ff90  bscore/BSTArray.inl:155
extern void BSTArrayBase_dtor(uint64_t);
extern void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_dtor(int64_t self)
{
  uint32_t *value1;
  uint64_t value2;

  if (*(int64_t *)(self + 8) != 0) {
    if (*(uint32_t *)(self + 0x18) != 0) {
      value1 = (uint32_t *)(*(int64_t *)(self + 8) + 0x20);
      value2 = (uint64_t)*(uint32_t *)(self + 0x18);
      do {
        if (*(int64_t *)(value1 + -4) != 0) {
          BSScrapArrayAllocator_Deallocate((uint64_t)(value1 + -6));
          *value1 = 0;
        }
        BSTArrayBase_dtor((uint64_t)(value1));
        value1 = value1 + 0xc;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSScrapArrayAllocator_Deallocate((uint64_t)(self));
    *(uint32_t *)(self + 0x18) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 0x18));
  return;
}

// @f4 0x1402a0010  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_dtor

// @f4 0x1402a0070  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_dtor {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Page {
    uint32_t items[32];
    Page* next;
};

struct ChunkQueue {
    void* alloc;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        ScrapHeap_Deallocate(alloc, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Drains remaining uint32 items and returns pages via the queue allocator.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        ScrapHeap_Deallocate(alloc, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_dtor

// @f4 0x1402a0190  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSSubIndexTriShape {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct NiRefObject {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long m_uiRefCount;

    uint32_t DecRef() {
        uint32_t r = _InterlockedDecrement(&m_uiRefCount);
        if (r == 0) {
            ReleaseThis();
        }
        return r;
    }
};

struct Item {
    NiRefObject* ptr;

    ~Item() {
        if (ptr) {
            ptr->DecRef();
        }
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    void* alloc;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        ScrapHeap_Deallocate(alloc, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Releases remaining smart-pointer items and returns pages via the queue allocator.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        ScrapHeap_Deallocate(alloc, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BSSubIndexTriShape

// @f4 0x1402a02c0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSDismember {
void BSTObjectArena_Clear_BSDismember(void*, unsigned char);
void BSTObjectArenaScrapAllocBase_dtor(void*);

void BSTObjectArena_dtor_BSDismember(void* apArg1)
{
    BSTObjectArena_Clear_BSDismember(apArg1, 1);
    BSTObjectArenaScrapAllocBase_dtor(apArg1);
}
}   // namespace ns_BSTObjectArena_dtor_BSDismember

// @f4 0x1402a0300  gamebryo/corelibs/nimain/nismartpointer.h:119
namespace ns_NiPointer_BSSubIndexTriShape_dtor {
struct BSSubIndexTriShape { void (**vt)(BSSubIndexTriShape*); long ref; };
struct RHold { BSSubIndexTriShape* p; };
void NiPointer_BSSubIndexTriShape_dtor(RHold* self)
{
    BSSubIndexTriShape* o = self->p;
    if (o && _InterlockedDecrement(&o->ref) == 0)
        o->vt[1](o);
}
}   // namespace ns_NiPointer_BSSubIndexTriShape_dtor

// @f4 0x1402a0320  VC/functional:148
namespace ns_std_Func_base_dtor_BSContainer {
extern void* std_Func_base_vftable_BSFlattenedBoneTree[];

void std_Func_base_dtor_BSContainer(void** apObject)
{
	*apObject = std_Func_base_vftable_BSFlattenedBoneTree;
}
}   // namespace ns_std_Func_base_dtor_BSContainer

// @f4 0x1402a0330  VC/functional:516
namespace ns_std_Func_class_dtor_BSFlattenedBoneTree {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSFlattenedBoneTree(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSFlattenedBoneTree

// @f4 0x1402a0370  VC/functional:637
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_BSFlattenedBoneTree();
};

void ObjectStub::std_function_dtor_BSFlattenedBoneTree()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}

// @f4 0x1402a03c0  shared/tempeffects/BSDismemberUtils.cpp:675
namespace ns_BSDismember_ConnectedTRI_dtor {
extern "C" {
    void BSScrapArrayAllocator_Deallocate(void* param);
    void BSTArrayBase_dtor(void* param);
}

struct ConnectedTRI {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint32_t field_18;
};

void BSDismember_ConnectedTRI_dtor(ConnectedTRI* self) {
    ConnectedTRI* sub_obj = reinterpret_cast<ConnectedTRI*>(reinterpret_cast<uint8_t*>(self) + 8);

    if (self->field_10 != 0) {
        BSScrapArrayAllocator_Deallocate(sub_obj);
        sub_obj->field_18 = 0;
    }

    BSTArrayBase_dtor((reinterpret_cast<uint8_t*>(sub_obj) + 0x18));
}
}   // namespace ns_BSDismember_ConnectedTRI_dtor

// @f4 0x1402a03f0  shared/tempeffects/BSDismember.h:368
namespace ns_BSDismember_DismembermentData_dtor {
class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char BSGraphics_gRenderer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);
void BSGraphics_Renderer_ReleaseTriShapeDataAccess(void* pool, void* block);

class DismembermentData
{
public:
    void BSDismember_DismembermentData_dtor();

    char pad[0x347118];
    void* pTriData;       // 0x347118
    void* pCustomData;       // 0x347120
    char pad2[0x347140 - 0x347128];
    void* pFlags;   // 0x347140
};

void DismembermentData::BSDismember_DismembermentData_dtor()
{
    if (pFlags)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_Instance_cbuffer.GetThreadScrapHeap(), pFlags);
    }
    if (pTriData)
        BSGraphics_Renderer_ReleaseTriShapeDataAccess(&BSGraphics_gRenderer, pTriData);
    if (pCustomData)
        BSGraphics_Renderer_ReleaseTriShapeDataAccess(&BSGraphics_gRenderer, pCustomData);
}
}   // namespace ns_BSDismember_DismembermentData_dtor

// @f4 0x1402a0520  bscore/bsstring.h:587
namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_operator_cast_char {
extern char str_empty;
struct LocalS { char pad0[0x1000]; void* p; };
void* BSStringT_char_4096_FixedLengthMemoryManagementPol_operator_cast_char(LocalS* self)
{
    return self->p ? self->p : (void*)&str_empty;
}
}   // namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_operator_cast_char

// @f4 0x1402a0540  bssystem/BSTSmartPointer.h:264
namespace ns_BSTSmartPointer_operator_cast_void_cdecl_void_BSGeometrySegmentSharedData {
extern void BSTSmartPointerPrivate_IfHelperDummy();
struct LocalS { void* p; };
void (*BSTSmartPointer_operator_cast_void_cdecl_void_BSGeometrySegmentSharedData(LocalS* self))()
{
    void (*r)() = &BSTSmartPointerPrivate_IfHelperDummy;
    if (!self->p) r = 0;
    return r;
}
}   // namespace ns_BSTSmartPointer_operator_cast_void_cdecl_void_BSGeometrySegmentSharedData

// @f4 0x1402a0560  gamebryo/corelibs/nimain/nismartpointer.h:125
namespace ns_NiPointer_BSSubIndexTriShape_operator_cast_BSSubIndexTriShape {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_BSSubIndexTriShape_operator_cast_BSSubIndexTriShape(Owner* p) { return p->value; }
}   // namespace ns_NiPointer_BSSubIndexTriShape_operator_cast_BSSubIndexTriShape

// @f4 0x1402a0570  WindowsKits/8.0/include/um/directxmath.h:301
// Four floats held as one 16-byte vector.
struct Quad
{
	__m128 m_value;  // 00

	Quad DirectX_XMVECTORU32_operator_cast_m128() const;
};

// Returns a copy of the vector (through the hidden result pointer).
Quad Quad::DirectX_XMVECTORU32_operator_cast_m128() const
{
	Quad result;
	result.m_value = m_value;
	return result;
}

// @f4 0x1402a0580  bssystem/BSTSmartPointer.h:255
namespace ns_BSTSmartPointer_operator_arrow_BSGeometrySegmentSharedData {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTSmartPointer_operator_arrow_BSGeometrySegmentSharedData(Owner* p) { return p->value; }
}   // namespace ns_BSTSmartPointer_operator_arrow_BSGeometrySegmentSharedData

// @f4 0x1402a0590  gamebryo/corelibs/nimain/nismartpointer.h:137
namespace ns_NiPointer_BSSubIndexTriShape_operator_arrow {
uint64_t NiPointer_BSSubIndexTriShape_operator_arrow(const unsigned char* object)
{
    return *reinterpret_cast<const uint64_t*>(object);
}
}   // namespace ns_NiPointer_BSSubIndexTriShape_operator_arrow

// @f4 0x1402a05a0  bscore/BSTArray.inl:1602
namespace ns_BSTArrayConstIterator_NiTransform_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayConstIterator_NiTransform_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayConstIterator_NiTransform_operator_mul

// @f4 0x1402a05b0  bscore/BSTArray.inl:1707
namespace ns_BSTArrayIterator_BSDismember_ConnectedTRI_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_BSDismember_ConnectedTRI_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayIterator_BSDismember_ConnectedTRI_operator_mul

// @f4 0x1402a05c0  gamebryo/corelibs/nimain/nismartpointer.h:131
namespace ns_NiPointer_BSSkin_BoneData_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_BSSkin_BoneData_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_NiPointer_BSSkin_BoneData_operator_mul

// @f4 0x1402a05d0  gamebryo/corelibs/nimain/NiColor.inl:248
namespace ns_operator_mul_NiColorA {
struct LocalV4 { float x, y, z, w; };
LocalV4* operator_mul_NiColorA(LocalV4* self, float fScalar, LocalV4* c)
{
    *self = *c;
    self->x *= fScalar;
    self->y *= fScalar;
    self->z *= fScalar;
    self->w *= fScalar;
    return self;
}
}   // namespace ns_operator_mul_NiColorA

// @f4 0x1402a0620  gamebryo/corelibs/nimain/NiPoint2.inl:97
struct LocalV2 { float x, y; };
LocalV2* operator_mul_NiPoint2(LocalV2* self, float s, LocalV2* src)
{
    *self = *src;
    self->x *= s;
    self->y *= s;
    return self;
}

// @f4 0x1402a0640  gamebryo/corelibs/nimain/NiPoint3.h:335
namespace ns_operator_mul_NiPoint3A {
struct __declspec(align(16)) V4a { float x, y, z, w; };
V4a* operator_mul_NiPoint3A(V4a* self, float fScalar, V4a* pt)
{
    __m128 sc = _mm_set1_ps(fScalar);
    __m128 v = _mm_load_ps(&pt->x);
    __m128 r = _mm_mul_ps(v, sc);
    _mm_store_ps(&self->x, r);
    return self;
}
}   // namespace ns_operator_mul_NiPoint3A

// @f4 0x1402a0660  gamebryo/corelibs/nimain/NiColor.inl:203
namespace ns_NiColorA_operator_mul {
struct LocalV4 { float x, y, z, w; };
LocalV4* NiColorA_operator_mul(LocalV4* src, LocalV4* out, float fScalar)
{
    *out = *src;
    out->x *= fScalar;
    out->y *= fScalar;
    out->z *= fScalar;
    out->w *= fScalar;
    return out;
}
}   // namespace ns_NiColorA_operator_mul

// @f4 0x1402a06b0  gamebryo/corelibs/nimain/NiMatrix3.inl:283
namespace ns_NiMatrix3_operator_mul_NiPoint3A {
struct __declspec(align(16)) V4a { float x, y, z, w; };
struct __declspec(align(16)) LocalM3 { V4a c0, c1, c2; };
V4a* NiMatrix3_operator_mul(LocalM3* m, V4a* out, V4a* pt)
{
    __m128 vv = _mm_load_ps(&pt->x);
    __m128 vy = _mm_shuffle_ps(vv, vv, 0x55);
    __m128 vx = _mm_shuffle_ps(vv, vv, 0x00);
    __m128 vz = _mm_shuffle_ps(vv, vv, 0xaa);
    __m128 p1 = _mm_mul_ps(vy, _mm_load_ps(&m->c1.x));
    __m128 p0 = _mm_mul_ps(vx, _mm_load_ps(&m->c0.x));
    __m128 p2 = _mm_mul_ps(vz, _mm_load_ps(&m->c2.x));
    __m128 r = _mm_add_ps(p1, p0);
    r = _mm_add_ps(r, p2);
    _mm_store_ps(&out->x, r);
    return out;
}
}   // namespace ns_NiMatrix3_operator_mul_NiPoint3A

// @f4 0x1402a06e0  gamebryo/corelibs/nimain/NiTransform.h:198
namespace ns_NiTransform_operator_mul_NiPoint3A {
struct __declspec(align(16)) V4a { float x, y, z, w; };
struct __declspec(align(16)) LocalM4 { V4a c0, c1, c2, c3; };
V4a* NiTransform_operator_mul_NiPoint3A(LocalM4* m, V4a* out, V4a* arPoint)
{
    __m128 vv = _mm_load_ps(&arPoint->x);
    __m128 c3 = _mm_load_ps(&m->c3.x);
    __m128 vy = _mm_shuffle_ps(vv, vv, 0x55);
    __m128 vx = _mm_shuffle_ps(vv, vv, 0x00);
    __m128 vz = _mm_shuffle_ps(vv, vv, 0xaa);
    __m128 p1 = _mm_mul_ps(vy, _mm_load_ps(&m->c1.x));
    __m128 p0 = _mm_mul_ps(vx, _mm_load_ps(&m->c0.x));
    __m128 p2 = _mm_mul_ps(vz, _mm_load_ps(&m->c2.x));
    __m128 r = _mm_add_ps(p1, p0);
    r = _mm_add_ps(r, p2);
    __m128 vw = _mm_shuffle_ps(c3, c3, 0xff);
    r = _mm_mul_ps(r, vw);
    r = _mm_add_ps(r, c3);
    _mm_store_ps(&out->x, r);
    return out;
}
}   // namespace ns_NiTransform_operator_mul_NiPoint3A

// @f4 0x1402a0720  bscore/BSTArray.inl:1627
namespace ns_BSTArrayConstIterator_NiTransform_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayConstIterator_NiTransform_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayConstIterator_NiTransform_operator_inc

// @f4 0x1402a0730  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_BSDismember_ConnectedTRI_operator_inc {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayIterator_BSDismember_ConnectedTRI_operator_inc(Obj* self) { self->m_value += 0x30; return self; }
}   // namespace ns_BSTArrayIterator_BSDismember_ConnectedTRI_operator_inc

// @f4 0x1402a0740  gamebryo/corelibs/nimain/NiColor.inl:193
namespace ns_NiColorA_operator_sub {
// NiColorA_operator_sub: four-component float subtraction, returning this minus a_rhs by value.

struct Float4
{
    Float4& operator-=(const Float4& a_rhs)
    {
        x -= a_rhs.x;
        y -= a_rhs.y;
        z -= a_rhs.z;
        w -= a_rhs.w;
        return *this;
    }

    Float4 NiColorA_operator_sub(const Float4& a_rhs) const;

    float x;
    float y;
    float z;
    float w;
};

Float4 Float4::NiColorA_operator_sub(const Float4& c) const
{
    Float4 result(*this);
    result -= c;
    return result;
}
}   // namespace ns_NiColorA_operator_sub

// @f4 0x1402a07a0  gamebryo/corelibs/nimain/NiPoint2.inl:60
namespace ns_NiPoint2_operator_sub {
struct Point2 {
    float x;
    float y;

    Point2() {}
    Point2 NiPoint2_operator_sub(const Point2& other) const;
};

// NiPoint2_operator_sub: the difference of two points (this minus other).  src: reasoned name (placeholder kept)
Point2 Point2::NiPoint2_operator_sub(const Point2& pt) const
{
    Point2 result = *this;
    result.x -= pt.x;
    result.y -= pt.y;
    return result;
}
}   // namespace ns_NiPoint2_operator_sub

// @f4 0x1402a07d0  gamebryo/corelibs/nimain/NiColor.inl:183
namespace ns_NiColorA_operator_add {
// Four-float addition from the reviewed New Vegas reference.
struct Float4 {
 float r,g,b,a;
 Float4 NiColorA_operator_add(const Float4& d) const;
};
Float4 Float4::NiColorA_operator_add(const Float4& d) const {
 Float4 c=*this;
 c.r+=d.r; c.g+=d.g; c.b+=d.b; c.a+=d.a;
 return c;
}
}   // namespace ns_NiColorA_operator_add

// @f4 0x1402a0830  VC/functional:516
namespace ns_std_Func_class_operator_call_BSFlattenedBoneTree {
// The callable's vtable: slot 2 takes the value and the referenced argument.  src: reasoned name
struct CallableVtbl
{
    void* m_pad00[2];
    void (*slot2)(void* self, int a2, int& a3);   // +0x10
};

// The callable stored by the functor.  src: reasoned name
struct Callable
{
    CallableVtbl* m_pVtable;   // +0x00
};

// The functor that owns the callable.  src: reasoned name
struct Functor
{
    uint8_t   m_pad00[0x18];
    Callable* m_pCallable;     // +0x18
};

// Reports a call on an empty functor.  src: symbol (std::_Xbad_function_call)
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_function_call();
}

// Invokes the stored callable.  src: reasoned name
void std_Func_class_operator_call_BSFlattenedBoneTree(Functor* self, int _Vx0, int _Vx1)
{
    Callable* pCallable = self->m_pCallable;
    if (pCallable == NULL)
        std::_Xbad_function_call();

    pCallable->m_pVtable->slot2(pCallable, _Vx0, _Vx1);
}
}   // namespace ns_std_Func_class_operator_call_BSFlattenedBoneTree

// @f4 0x1402a0870
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_NiPointer_BSSubIndexTriShape_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** NiPointer_BSSubIndexTriShape_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiPointer_BSSubIndexTriShape_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1402a08e0
namespace ns_std_Func_base_scalar_deleting_dtor_BSFlattenedBoneTree {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_BSFlattenedBoneTree;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_base_scalar_deleting_dtor_BSFlattenedBoneTree(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_BSFlattenedBoneTree;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSFlattenedBoneTree

// @f4 0x1402a0930
namespace ns_std_Func_impl_scalar_deleting_dtor_BSFlattenedBoneTree {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_BSFlattenedBoneTree;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_BSFlattenedBoneTree(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_BSFlattenedBoneTree;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BSFlattenedBoneTree

// @f4 0x1402a0980
namespace ns_BSDismember_ConnectedTRI_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 (class name).  Reasoned layout.
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;         // 00
    void* pBuffer;            // 08
    unsigned int uiCapacity;  // 10
};

// BSTArrayBase::~BSTArrayBase (protected; called by placeholder until BSTArray.h declares it)
void BSTArrayBase_dtor(BSTArrayBase* apBase);

// src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

namespace BSDismember {
    // src: PC_PDB_2019 (struct and member names, layout)
    struct ConnectedTRI {
        static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
        static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

        uint64_t uiMyTriID;                    // 00
        BSScrapArray<unsigned int> EdgeIndex;  // 08
        bool bVisited;                         // 28
    };

    // src: PC_PDB_2019 0x1402a0980 (the compiler-generated scalar deleting destructor, emitted by these deletes)
    inline void DeleteConnectedTRIs(ConnectedTRI** appTris)
    {
        for (int i = 0; i < 3; ++i)
            delete appTris[i];
    }

    extern void (*const spfnDeleteConnectedTRIs)(ConnectedTRI**) = &DeleteConnectedTRIs;
}
}   // namespace ns_BSDismember_ConnectedTRI_scalar_deleting_dtor

// @f4 0x1402a0a00
namespace ns_BSDismember_DismembermentData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSDismember_DismembermentData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSDismember_DismembermentData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSDismember_DismembermentData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSDismember_DismembermentData_scalar_deleting_dtor

// @f4 0x1402a0b20  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& aValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(aValue));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_Add

// @f4 0x1402a0b80  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_AddUninitialized {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 48);
}
}   // namespace ns_BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1402a0bc0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_SortedBoneData {
struct BSDismember_SortedBoneData;  // BSDismember::SortedBoneData
class ScrapHeap;

// BSTArray<BSDismember::SortedBoneData, BSScrapArrayAllocator>
struct BSDismember_SortedBoneDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSDismember_SortedBoneDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSDismember::SortedBoneData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_SortedBoneData

// @f4 0x1402a0c30  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_Clear {
struct ScrapHeap;

template <class Entry>
struct ScrapArray
{
    ScrapHeap* heap;
    Entry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct EntryData;
struct ArrayEntry
{
    uint64_t key;
    ScrapArray<EntryData> values;
    uint64_t entryState;
};

void BSScrapArrayAllocator_Deallocate(void* storage);
void BSTArrayBase_dtor(uint32_t* count);

inline void ClearValues(ScrapArray<EntryData>& values)
{
    if (values.entries)
    {
        BSScrapArrayAllocator_Deallocate(&values);
        values.count = 0;
    }
    BSTArrayBase_dtor(&values.count);
}

void BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_Clear(ScrapArray<ArrayEntry>* array, bool abFreeMemory)
{
    ArrayEntry* entry = array->entries;
    if (entry)
    {
        const uint32_t count = array->count;
        if (count)
        {
            size_t remaining = count;
            do
            {
                ClearValues(entry->values);
                ++entry;
            } while (--remaining);
        }
        if (abFreeMemory)
            BSScrapArrayAllocator_Deallocate(array);
        array->count = 0;
    }
}
}   // namespace ns_BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_Clear

// @f4 0x1402a0cc0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_Clear

// @f4 0x1402a0cf0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Clear {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* page);

struct Page {
    uint32_t items[32];
    Page* next;
};

struct ChunkQueue {
    void* alloc;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            ScrapHeap_Deallocate(alloc, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Clears queued 32-bit items and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            ScrapHeap_Deallocate(alloc, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Clear

// @f4 0x1402a0e40  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSSubIndexTriShape {
// Hands a page back to the allocator the queue was built with.
extern "C" void ScrapHeap_Deallocate(void* alloc, void* page);

struct NiRefObject {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long m_uiRefCount;
};

struct Item {
    NiRefObject* obj;
};

struct Page {
    enum { ITEMS_PER_PAGE = 32 };

    Item items[ITEMS_PER_PAGE];
    Page* next;
};

struct ChunkQueue {
    void* alloc;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    // Drops the front page: the queue either recycles it into the free list or hands it back.
    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            ScrapHeap_Deallocate(alloc, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Empties the queue: releases every held object, then drains the remaining pages and the free list.
// src: reasoned name
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) {
        NiRefObject* obj = curItem->obj;
        if (obj != NULL) {
            long left = _InterlockedDecrement(&obj->m_uiRefCount);
            if (left == 0) {
                obj->ReleaseThis();
            }
        }
        Page* cur = head;
        ++curItem;
        if (curItem >= cur->items + Page::ITEMS_PER_PAGE) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            ScrapHeap_Deallocate(alloc, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSSubIndexTriShape

// @f4 0x1402a0fa0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSDismember {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSGraphics_gRenderer[];
void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_GetThreadScrapHeap(void* mgr);
void __fastcall ScrapHeap_Deallocate(void* heap, void* ptr);
void __fastcall BSGraphics_Renderer_ReleaseTriShapeDataAccess(void* pool, void* ptr);
}

struct Item {
    uint8_t pad0[0x347118];
    void* pA;
    void* pB;
    uint8_t pad1[0x18];
    void* pBuf;
    uint8_t pad2[0x28];

    ~Item() {
        if (pBuf) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            void* heap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
            ScrapHeap_Deallocate(heap, pBuf);
        }
        if (pA) {
            BSGraphics_Renderer_ReleaseTriShapeDataAccess(BSGraphics_gRenderer, pA);
        }
        if (pB) {
            BSGraphics_Renderer_ReleaseTriShapeDataAccess(BSGraphics_gRenderer, pB);
        }
    }
};

struct Page {
    Item items[1];
    Page* next;
};

struct Arena {
    void* pHeap;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = 0;
            curItem = 0;
            tailNext = &head;
            tail = 0;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            ScrapHeap_Deallocate(pHeap, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys all arena objects and optionally frees active and free-list pages.
// src: PC_PDB_2019 0x1402a0fa0
void Arena::Clear(bool abFreeMemory) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[1]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != 0) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = 0;
    headPtr = 0;
    curItem = 0;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != 0) {
            Page* next = freeList->next;
            ScrapHeap_Deallocate(pHeap, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSDismember

// @f4 0x1402a1170  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_uint_BSTObjectArenaScrapAlignAlloc {
// src: reasoned
struct ScrapHeap;

void ScrapHeap_Deallocate(ScrapHeap* heap, void* memory);  // frees a scrap-heap block  src: reasoned

// src: PC_PDB_2019 0x1402a1170 (BSTObjectArenaScrapAlignAlloc<16>)
struct LocalBSTObjectArenaScrapAlignAlloc {
    ScrapHeap* pHeap;  // src: reasoned

    void Free(void* memory) { ScrapHeap_Deallocate(pHeap, memory); }
};

// src: PC_PDB_2019 0x1402a1170 (BSTObjectArena<unsigned int,BSTObjectArenaScrapAlignAlloc<16>,32>)
struct LocalBSTObjectArena : LocalBSTObjectArenaScrapAlignAlloc {
    // src: PC_PDB_2019 0x1402a1170 (BSTObjectArena::Page)
    struct Page {
        unsigned int Data[32];  // src: reasoned
        Page* pNext;            // src: reasoned
    };

    Page* pHead;          // src: PC_PDB_2019 0x1402a1170
    Page** ppTail;        // src: PC_PDB_2019 0x1402a1170
    Page* pCurr;          // src: PC_PDB_2019 0x1402a1170
    Page* pAvail;         // src: PC_PDB_2019 0x1402a1170
    char* pCurrAddPos;    // src: PC_PDB_2019 0x1402a1170
    char* pCurrHeadPos;   // src: PC_PDB_2019 0x1402a1170
    unsigned int Size;    // src: PC_PDB_2019 0x1402a1170

    void BSTObjectArena_ClearFront_uint_BSTObjectArenaScrapAlignAlloc(bool abFreeMemory);
};

// src: PC_PDB_2019 0x1402a1170 (BSTObjectArena<...>::ClearFront(abFreeMemory))
void LocalBSTObjectArena::BSTObjectArena_ClearFront_uint_BSTObjectArenaScrapAlignAlloc(bool abFreeMemory) {
    pCurrHeadPos += sizeof(unsigned int);
    Page* page = pHead;
    if (pCurrHeadPos >= (char*)&page->pNext) {
        Page* next = page->pNext;
        if (page == pCurr) {
            ppTail = &pHead;
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            pCurr = 0;
        } else {
            pCurrHeadPos = (char*)next;
        }
        if (abFreeMemory) {
            Free(page);
        } else {
            page->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }
    --Size;
}
}   // namespace ns_BSTObjectArena_ClearFront_uint_BSTObjectArenaScrapAlignAlloc

// @f4 0x1402a1200  bscore/BSTObjectArena.h:346

struct SmartPointerQueue;
void BSTObjectArena_RemoveHeadPage_BSSubIndexTriShape(SmartPointerQueue* a_queue, bool a_flag);

// A queue of smart pointers kept in blocks of 32 entries; the read cursor at +0x30, the count at +0x38.
struct SmartPointerQueue
{
	void* m_unk00;
	NiRefObject** m_block;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	NiRefObject** m_cursor;
	int m_count;

	void BSTObjectArena_ClearFront_BSSubIndexTriShape(bool a_flag);
};

// Pops the front entry: releases the object it holds, advances the cursor (moving to the next block when this one is
// used up) and lowers the count.
void SmartPointerQueue::BSTObjectArena_ClearFront_BSSubIndexTriShape(bool a_flag)
{
	NiRefObject* object = *m_cursor;
	if (object)
		object->DecRefCount();

	++m_cursor;
	if (m_cursor >= m_block + 32)
		BSTObjectArena_RemoveHeadPage_BSSubIndexTriShape(this, a_flag);
	--m_count;
}

// @f4 0x1402a1260  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSDismember {
struct ScrapHeap;
struct WorkBlock;

struct WorkRecord
{
    std::aligned_storage<0x347170, 8>::type recordState;
};

struct WorkRecordPool
{
    ScrapHeap* heap;
    WorkBlock* firstBlock;
    WorkBlock** tailLink;
    WorkBlock* currentBlock;
    WorkBlock* freeBlocks;
    WorkRecord* nextRecord;
    WorkRecord* firstRecord;
    uint32_t recordCount;

    void BSTObjectArena_ClearFront_BSDismember(bool releaseBlock);
};

void BSDismember_DismembermentData_dtor(WorkRecord* record);
void BSTObjectArena_RemoveHeadPage_BSDismember(WorkRecordPool* pool, bool releaseBlock);

void WorkRecordPool::BSTObjectArena_ClearFront_BSDismember(bool abFreeMemory)
{
    BSDismember_DismembermentData_dtor(firstRecord);
    WorkRecord* firstBlockRecord = reinterpret_cast<WorkRecord*>(firstBlock);
    ++firstRecord;
    if (firstRecord >= firstBlockRecord + 1)
        BSTObjectArena_RemoveHeadPage_BSDismember(this, abFreeMemory);
    --recordCount;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSDismember

// @f4 0x1402a12b0  gamebryo/corelibs/nimain/BSGeometrySegmentData.h:142
namespace ns_BSGeometrySegmentSharedData_ClearValidCutOffsets {
struct BSGeometrySegmentSharedData
{
    void* allocator;
    void* SSFFileName;
    uint32_t uiNumSegments;
    uint32_t uiTotalNumSegments;
    size_t pSegmentStarts;
    float* pPerSegmentSharedData;

    void BSGeometrySegmentSharedData_ClearValidCutOffsets();
};

void BSGeometrySegmentSharedData::BSGeometrySegmentSharedData_ClearValidCutOffsets()
{
    // Reset the cached values while retaining the first two fields of each record.
    for (uint32_t index = 0; index < uiTotalNumSegments; ++index)
    {
        const size_t valuesPerRecord = 10;
        const size_t start = static_cast<size_t>(index) * valuesPerRecord;
        pPerSegmentSharedData[start + 2] = FLT_MAX;
        pPerSegmentSharedData[start + 3] = FLT_MAX;
        pPerSegmentSharedData[start + 4] = FLT_MAX;
        pPerSegmentSharedData[start + 5] = FLT_MAX;
        pPerSegmentSharedData[start + 6] = FLT_MAX;
        pPerSegmentSharedData[start + 7] = FLT_MAX;
        pPerSegmentSharedData[start + 8] = FLT_MAX;
        pPerSegmentSharedData[start + 9] = FLT_MAX;
    }
}
}   // namespace ns_BSGeometrySegmentSharedData_ClearValidCutOffsets

// @f4 0x1402a1340  gamebryo/corelibs/nimain/NiPoint3.h:304
namespace ns_NiPoint3A_CloseEnough {
class NiPoint3A;
    struct __declspec(align(16)) NiPoint3A { float x, y, z, w;
    bool CloseEnough(const NiPoint3A& b, float eps);
};
bool NiPoint3A::CloseEnough(const NiPoint3A& aptOther, float afDelta)
{
    __m128 av = _mm_load_ps(&x);
    __m128 z = _mm_setzero_ps();
    __m128 d = _mm_sub_ps(av, _mm_load_ps(&aptOther.x));
    __m128 ad = _mm_max_ps(_mm_sub_ps(z, d), d);
    __m128 e = _mm_set1_ps(afDelta);
    __m128 c = _mm_cmple_ps(ad, e);
    return (_mm_movemask_ps(c) & 7) == 7;
}
}   // namespace ns_NiPoint3A_CloseEnough

// @f4 0x1402a1370  bscore/bsstring.h:607
namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_CopyFrom {
struct LocalS { char pad0[0x1000]; char* buf; char pad1008[2]; uint16_t size; };
void BSStringT_char_4096_FixedLengthMemoryManagementPol_CopyFrom(LocalS* self, size_t auiDestOffset, char* apSrcStart, size_t auiElemCount)
{
    uint64_t avail = (uint64_t)self->size - auiDestOffset;
    uint64_t n = avail < auiElemCount ? avail : auiElemCount;
    char* src = self->buf + auiDestOffset;
    if (apSrcStart + auiElemCount > src && self->buf + n > apSrcStart)
        memmove_s(src, n, apSrcStart, auiElemCount);
    else
        memcpy_s(src, n, apSrcStart, auiElemCount);
}
}   // namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_CopyFrom

// @f4 0x1402a13c0  bscore/BSTObjectArena.h:641
namespace ns_BSTObjectArenaScrapAlignAlloc_16_Deallocate {
void ScrapHeap_Deallocate(void*);

void BSTObjectArenaScrapAlignAlloc_16_Deallocate(void* apArg1)
{
    ScrapHeap_Deallocate(*(void**)apArg1);
}
}   // namespace ns_BSTObjectArenaScrapAlignAlloc_16_Deallocate

// @f4 0x1402a13d0  bscore/bsstring.h:939
namespace ns_FixedLengthMemoryManagementPol_char_4096_Deallocate {
// An object whose method hands back an empty pointer through an out parameter.
struct Object {
    void FixedLengthMemoryManagementPol_char_4096_Deallocate(void** out);
};

// Clears the caller's pointer: this object has nothing to return.
void Object::FixedLengthMemoryManagementPol_char_4096_Deallocate(void** arpArray)
{
    *arpArray = nullptr;
}
}   // namespace ns_FixedLengthMemoryManagementPol_char_4096_Deallocate

// @f4 0x1402a13e0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_DestructItems {
class ScrapHeap;

extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator*);
extern void BSTArrayBase_dtor(BSTArrayBase*);

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
private:
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

namespace BSDismember {
    struct ConnectedTRI {
        const void* triangle;
        BSTArray<unsigned, BSScrapArrayAllocator> connections;
        bool visited;
    };
}

template<>
// src: PC_PDB_2019 0x1402a13e0
void BSTArray<BSDismember::ConnectedTRI, BSScrapArrayAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    BSDismember::ConnectedTRI* next = static_cast<BSDismember::ConnectedTRI*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~ConnectedTRI();
}
}   // namespace ns_BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_DestructItems

// @f4 0x1402a1640  gamebryo/corelibs/nimain/BSFlattenedBoneTree.h:449
namespace ns_BSFlattenedBoneRef_GetName {
struct BSFlattenedBoneRef;
struct Object2;
struct Object3;

struct BSFlattenedBoneRef
{
    Object2* spBaseObj; // +0x0
    int iBone; // +0x8
    void* GetName();
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x137];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void* BSFixedString_ctor_char(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void* BSFlattenedBoneRef::GetName()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (spBaseObj != 0)
    {
        if (iBone >= 0)
        {
            return (uint8_t*)&spBaseObj->m148->m90 + ((__int64)iBone * 160);
        }
        return &spBaseObj->m10;
    }
    return BSFixedString_QEmptyString_empty;
}
}   // namespace ns_BSFlattenedBoneRef_GetName

// @f4 0x1402a1780  shared/tempeffects/BSDismember.h:101
namespace ns_BSDismember_MeatCapData_Init {
struct RecS { uint16_t first; char rest[0x206]; };
struct MeatCapData {
    char pad0[0x32000];
    uint64_t q[0x400];
    char pad34000[0x3000];
    uint16_t a[0x1800];
    char pad3a000[0x206];
    RecS b[0x1800];
    void Init();
};
void MeatCapData::Init()
{
    for (int i = 0; i < 0x1800; ++i) {
        a[i] = 0xffff;
        b[i].first = 0;
    }
    uint64_t* p = q;
    for (int i = 0; i < 0x80; ++i) {
        p[0] = 0; p[1] = 0; p[2] = 0;
        p += 8;
        p[-5] = 0; p[-4] = 0; p[-3] = 0; p[-2] = 0; p[-1] = 0;
    }
}
}   // namespace ns_BSDismember_MeatCapData_Init

// @f4 0x1402a1800  shared/tesforms/character/BGSBodyPart.h:155
namespace ns_BGSBodyPart_IsMeatCapSeverPart {
struct BGSBodyPart
{
	char pad00[0x114];
	unsigned char ucLow : 4;
	unsigned char ucField : 1;
    bool IsMeatCapSeverPart() const;
};

bool BGSBodyPart::IsMeatCapSeverPart() const
{
	return ucField;
}
}   // namespace ns_BGSBodyPart_IsMeatCapSeverPart

// @f4 0x1402a1810  shared/tesforms/character/BGSBodyPart.h:148
namespace ns_BGSBodyPart_IsSeverablePart {
struct BGSBodyPart
{
    bool BGSBodyPart_IsSeverablePart() const;

    uint8_t unk00[0x114];
    bool flag : 1; // 0x114, bit 0
};

// Whether flag bit 0 is set.
bool BGSBodyPart::BGSBodyPart_IsSeverablePart() const
{
    return flag;
}
}   // namespace ns_BGSBodyPart_IsSeverablePart

// @f4 0x1402a1820  gamebryo/corelibs/nimain/NiMatrix3.inl:70
namespace ns_NiMatrix3ApplyToV4 {
struct __declspec(align(16)) V4a { float x, y, z, w; };
struct __declspec(align(16)) LocalM3 { V4a c0, c1, c2; };
__m128 NiMatrix3ApplyToV4(LocalM3* arM, V4a* aV)
{
    __m128 vv = _mm_load_ps(&aV->x);
    __m128 vy = _mm_shuffle_ps(vv, vv, 0x55);
    __m128 vx = _mm_shuffle_ps(vv, vv, 0x00);
    __m128 vz = _mm_shuffle_ps(vv, vv, 0xaa);
    __m128 p1 = _mm_mul_ps(vy, _mm_load_ps(&arM->c1.x));
    __m128 p0 = _mm_mul_ps(vx, _mm_load_ps(&arM->c0.x));
    __m128 p2 = _mm_mul_ps(vz, _mm_load_ps(&arM->c2.x));
    __m128 r = _mm_add_ps(p1, p0);
    r = _mm_add_ps(r, p2);
    return r;
}
}   // namespace ns_NiMatrix3ApplyToV4

// @f4 0x1402a1850  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_PageEnd {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_PageEnd(Obj* apPage) { return (Obj*)(apPage + 0x80); }
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_PageEnd

// @f4 0x1402a1860  bscore/BSTObjectArena.h:66
void* BSTObjectArena_PageEnd_BSSubIndexTriShape(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}

// @f4 0x1402a1870  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_PageEnd_BSDismember {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd_BSDismember(Obj* apPage) { return (Obj*)(apPage + 0x347170); }
}   // namespace ns_BSTObjectArena_PageEnd_BSDismember

// @f4 0x1402a1880  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_PageEndT {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_PageEndT(Obj* apPage) { return (Obj*)(apPage + 0x80); }
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_PageEndT

// @f4 0x1402a1890  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_PageEndT_BSSubIndexTriShape {
void* BSTObjectArena_PageEndT_BSSubIndexTriShape(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x100);
}
}   // namespace ns_BSTObjectArena_PageEndT_BSSubIndexTriShape

// @f4 0x1402a18a0  WindowsKits/8.0/include/um/directxmath.h:1414
__m128 DirectX_Internal_PermuteHelper_68_0_0_1_1_Permute(const __m128* left, const __m128* right)
{
    __m128 first = *left;
    return _mm_shuffle_ps(first, *right, _MM_SHUFFLE(1, 0, 1, 0));
}

// @f4 0x1402a18b0  WindowsKits/8.0/include/um/directxmath.h:1380
namespace ns_DirectX_Internal_PermuteHelper_224_0_1_0_0_Permute {
extern __m128 DirectX_Internal_PermuteHelper_224_0_1_0_0_Permute_selectMask;
struct __declspec(align(16)) V4a { float x, y, z, w; };
__m128 DirectX_Internal_PermuteHelper_224_0_1_0_0_Permute(V4a* v1, V4a* v2)
{
    __m128 vb0 = _mm_load_ps(&v2->x);
    __m128 va0 = _mm_load_ps(&v1->x);
    __m128 vb = _mm_shuffle_ps(vb0, vb0, 0xe0);
    __m128 va = _mm_shuffle_ps(va0, va0, 0xe0);
    __m128 m = DirectX_Internal_PermuteHelper_224_0_1_0_0_Permute_selectMask;
    __m128 r = _mm_or_ps(_mm_and_ps(vb, m), _mm_andnot_ps(m, va));
    return r;
}
}   // namespace ns_DirectX_Internal_PermuteHelper_224_0_1_0_0_Permute

// @f4 0x1402a18e0  gamebryo/corelibs/nimain/BSSkinInstance.h:147
namespace ns_BSSkin_Instance_QBoneData {
struct Instance
{
    uint8_t unk00[0x40];
    uint64_t spBoneData; // 0x40
    uint64_t QBoneData() const;
};

// Returns the 64-bit field at offset 0x40.
uint64_t Instance::QBoneData() const
{
    return spBoneData;
}
}   // namespace ns_BSSkin_Instance_QBoneData

// @f4 0x1402a18f0  bscore/bstalignedheaparrayallocator.h:45
namespace ns_BSTAlignedHeapArrayAllocatorBase_QBuffer_BSDismemberUtils {
// Stand-in for the pointed-to type until include/ defines it.
struct BSTAlignedHeapArrayAllocatorBase {
    uint64_t pBuffer;
    uint64_t QBuffer();
};

// Reads the value through argument 1.
uint64_t BSTAlignedHeapArrayAllocatorBase::QBuffer() { return pBuffer; }
}   // namespace ns_BSTAlignedHeapArrayAllocatorBase_QBuffer_BSDismemberUtils

// @f4 0x1402a1900  shared/tempeffects/BSDismemberUtils.cpp:757
namespace ns_BSDismember_FindLoopFunctor_QConnected {
// Stand-in for the pointed-to type until include/ defines it.
struct FindLoopFunctor {
    uint8_t unknown0[24];
    int Connected;
    int QConnected();
};

// Reads the value through argument 1.
int FindLoopFunctor::QConnected() { return Connected; }
}   // namespace ns_BSDismember_FindLoopFunctor_QConnected

// @f4 0x1402a1910  bscore/BSTObjectArena.h:157
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_QEmpty {
class NiAVObject {
public:
    bool BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_QEmpty();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_QEmpty()
{
    return flags == 0;
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_QEmpty

// @f4 0x1402a1920  bscore/BSTObjectArena.h:157
namespace ns_BSTObjectArena_QEmpty_BSSubIndexTriShape {
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty_BSSubIndexTriShape();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_QEmpty_BSSubIndexTriShape()
{
    return flags == 0;
}
}   // namespace ns_BSTObjectArena_QEmpty_BSSubIndexTriShape

// @f4 0x1402a1930  bscore/BSTObjectArena.h:157
namespace ns_BSTObjectArena_QEmpty_BSDismember {
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty_BSDismember();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_QEmpty_BSDismember()
{
    return flags == 0;
}
}   // namespace ns_BSTObjectArena_QEmpty_BSDismember

// @f4 0x1402a1940  shared/tempeffects/BSDismember.h:386
namespace ns_BSDismember_DismembermentData_QIndex {
// Reasoned: entry i of the 16-bit table at 0x347130.
struct DismembermentData
{
    uint16_t BSDismember_DismembermentData_QIndex(uint32_t index) const;

    uint8_t   unk000000[0x347130];
    uint16_t* pIndices; // 0x347130
};

uint16_t DismembermentData::BSDismember_DismembermentData_QIndex(uint32_t auiIndex) const
{
    return pIndices[auiIndex];
}
}   // namespace ns_BSDismember_DismembermentData_QIndex

// @f4 0x1402a1950  bscore/bsstring.h:516
// src: REASONED reads an unsigned field at a fixed offset.
uint16_t ReadWordAt100A(const uint16_t* fields) {
    return fields[2053];
}

// @f4 0x1402a1960  shared/tempeffects/BSDismember.h:383
namespace ns_BSDismember_DismembermentData_QMeatCapData {
// Returns the object itself.
void* BSDismember_DismembermentData_QMeatCapData(void* self) { return self; }
}   // namespace ns_BSDismember_DismembermentData_QMeatCapData

// @f4 0x1402a1970  shared/formcomponents/TESModel.h:93
namespace ns_TESModel_QModelAsFixedString {
struct TESModel {
    uint64_t unk00;
    uint8_t unk08;
    void* QModelAsFixedString();
};

void* TESModel::QModelAsFixedString() {
    return &unk08;
}
}   // namespace ns_TESModel_QModelAsFixedString

// @f4 0x1402a1980  gamebryo/corelibs/nimain/NiAVObject.h:257
namespace ns_NiAVObject_QNoDismemberValidity {
// An object with packed flags at +0x108.  src: reasoned name
struct NiAVObject {
    char unknown000[0x108];
    uint64_t m_uFlags;

    uint32_t NiAVObject_QNoDismemberValidity() const;
};

// The 1-bit field at bit 21.
uint32_t NiAVObject::NiAVObject_QNoDismemberValidity() const
{
    return (m_uFlags >> 21) & 1;
}
}   // namespace ns_NiAVObject_QNoDismemberValidity

// @f4 0x1402a1990  gamebryo/corelibs/nimain/BSSkinInstance.h:145
namespace ns_BSSkin_Instance_QNumBones {
// Stand-in for the pointed-to type until include/ defines it.
struct Instance {
    uint8_t unknown0[56];
    int BoneTransA_iSize;
    int QNumBones();
};

// Reads the value through argument 1.
int Instance::QNumBones() { return BoneTransA_iSize; }
}   // namespace ns_BSSkin_Instance_QNumBones

// @f4 0x1402a19a0  bsmain/BSSubIndexTriShape.h:58
struct BSSubIndexTriShape {
    char m_pad[0x180];
    int uiNumCustomIndices;
    int QNumCustomIndices();
};

int BSSubIndexTriShape::QNumCustomIndices() { return uiNumCustomIndices; }

// @f4 0x1402a19b0  shared/tempeffects/BSDismember.h:380
namespace ns_BSDismember_DismembermentData_QOriginalTri {
class BSSubIndexTriShape;
struct DismembermentData {
    char m_pad_0x0[0x347110];
    void* pOriginalTri;
    void* QOriginalTri();
};

void* DismembermentData::QOriginalTri() { return pOriginalTri; }
}   // namespace ns_BSDismember_DismembermentData_QOriginalTri

// @f4 0x1402a19c0  gamebryo/corelibs/nimain/BSGeometrySegmentData.h:278
namespace ns_BSGeometrySegmentData_QProcessedCutOffsets {
struct LocalO { char pad0[0x60]; uint8_t flag; };
    struct BSGeometrySegmentData { char pad0[0x10]; LocalO* o;
    uint32_t QProcessedCutOffsets();
};
uint32_t BSGeometrySegmentData::QProcessedCutOffsets()
{
    return o ? o->flag : 0;
}
}   // namespace ns_BSGeometrySegmentData_QProcessedCutOffsets

// @f4 0x1402a19d0  gamebryo/corelibs/nimain/BSSkinInstance.h:143
namespace ns_BSSkin_Instance_QRootParent {
class NiAVObject;
struct Instance {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t BoneA_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t BoneTransA_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t spBoneData;
    void* pRootParent;
    void* QRootParent();
};

void* Instance::QRootParent() {
    return pRootParent;
}
}   // namespace ns_BSSkin_Instance_QRootParent

// @f4 0x1402a19e0  bscore/BSTObjectArena.h:154
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_QSize {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_QSize(Owner* p) { return p->value; }
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_QSize

// @f4 0x1402a19f0  bscore/BSTObjectArena.h:154
namespace ns_BSTObjectArena_QSize_BSSubIndexTriShape {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int BSTObjectArena_QSize_BSSubIndexTriShape(Owner* p) { return p->value; }
}   // namespace ns_BSTObjectArena_QSize_BSSubIndexTriShape

// @f4 0x1402a1a00  shared/tempeffects/BSDismember.h:393
unsigned int BSDismember_DismembermentData_QStride(void* self)
{
    return *(unsigned int*)((char*)self + 0x347150);
}

// @f4 0x1402a1a10  bscore/bsstring.h:698
namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_QString {
extern char str_empty;
struct LocalS { char pad0[0x1000]; void* p; };
void* BSStringT_char_4096_FixedLengthMemoryManagementPol_QString(LocalS* self)
{
    return self->p ? self->p : (void*)&str_empty;
}
}   // namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_QString

// @f4 0x1402a1a30  gamebryo/corelibs/nimain/BSFlattenedBoneTree.h:76
namespace ns_BSFlattenedBoneRef_QValid {
// src: reasoned - true when the pointer the argument points at is not null.
bool BSFlattenedBoneRef_QValid(void* const* block)
{
    return block[0] != NULL;
}
}   // namespace ns_BSFlattenedBoneRef_QValid

// @f4 0x1402a1a40  shared/tempeffects/BSDismember.h:392
namespace ns_BSDismember_DismembermentData_QVertexDesc {
struct DismembermentData {
    char m_pad_0x0[0x347148];
    void* uiVertDesc;
    void* QVertexDesc();
};

void* DismembermentData::QVertexDesc() { return uiVertDesc; }
}   // namespace ns_BSDismember_DismembermentData_QVertexDesc

// @f4 0x1402a1a50  shared/tempeffects/BSDismember.h:385
namespace ns_BSDismember_DismembermentData_QVertices {
struct DismembermentData {
    char m_pad_0x0[0x347128];
    void* pVerts;
    void* QVertices();
};

void* DismembermentData::QVertices() { return pVerts; }
}   // namespace ns_BSDismember_DismembermentData_QVertices

// @f4 0x1402a1a60  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_BSSubIndexTriShape_Release {
struct BSSubIndexTriShape { void (**vt)(BSSubIndexTriShape*); long ref; };
void NiPointer_BSSubIndexTriShape_Release(void* self, BSSubIndexTriShape* apObject)
{
    if (apObject && _InterlockedDecrement(&apObject->ref) == 0)
        apObject->vt[1](apObject);
}
}   // namespace ns_NiPointer_BSSubIndexTriShape_Release

// @f4 0x1402a1a80  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_uint_BSTObjectArenaScrapAlignAlloc {
struct Pool;
struct Block
{
    Block*& Next()
    {
        const size_t nextOffset = 0x80;
        return *reinterpret_cast<Block**>(reinterpret_cast<unsigned char*>(this) + nextOffset);
    }
};

struct BlockQueue
{
    Pool* pool;
    Block* head;
    Block** insertionLink;
    Block* last;
    Block* recycled;
    Block* readBlock;
    Block* nextReadBlock;
};

void ScrapHeap_Deallocate(Pool* pool, Block* block);

void BSTObjectArena_RemoveHeadPage_uint_BSTObjectArenaScrapAlignAlloc(BlockQueue* queue, bool abFreeMemory)
{
    Block*& head = queue->head;
    Block* removed = head;
    Block* next = removed->Next();
    if (removed == queue->last)
    {
        queue->insertionLink = &head;
        queue->readBlock = 0;
        queue->nextReadBlock = 0;
        queue->last = 0;
    }
    else
        queue->nextReadBlock = next;

    if (abFreeMemory)
    {
        ScrapHeap_Deallocate(queue->pool, removed);
        head = next;
    }
    else
    {
        removed->Next() = queue->recycled;
        std::swap(head, next);
        queue->recycled = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_uint_BSTObjectArenaScrapAlignAlloc

// @f4 0x1402a1b00  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSSubIndexTriShape {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: modding community (Buffout 4 PDB)
    void ScrapHeap_Deallocate(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->ScrapHeap_Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// A stand-in for NiPointer<BSSubIndexTriShape> (8 bytes, read from the page size).  src: reasoned
struct NiPointerBSSubIndexTriShapeItem {
    uint8_t bytes[0x8];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<NiPointerBSSubIndexTriShapeItem, BSTObjectArenaScrapAlignAlloc<16>, 32>::RemoveHeadPage(bool abFreeMemory)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (abFreeMemory) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSSubIndexTriShape

// @f4 0x1402a1b80  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSDismember {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: modding community (Buffout 4 PDB)
    void ScrapHeap_Deallocate(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->ScrapHeap_Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// A stand-in for BSDismember::DismembermentData (3436912 bytes, read from the page size).  src: reasoned
struct BSDismember_DismembermentDataItem {
    uint8_t bytes[0x347170];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSDismember_DismembermentDataItem, BSTObjectArenaScrapAlignAlloc<16>, 1>::RemoveHeadPage(bool abFreeMemory)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (abFreeMemory) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSDismember

// @f4 0x1402a1c00  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSSubIndexTriShape {
extern "C" void* ScrapHeap_Allocate(void* allocator, uint32_t size, uint32_t alignment);

struct BSTObjectArena_Reserve_BSSubIndexTriShape_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint32_t unk3c;
};

extern "C" void* BSTObjectArena_Reserve_BSSubIndexTriShape(BSTObjectArena_Reserve_BSSubIndexTriShape_Struct* self)
{
    uint64_t* node = reinterpret_cast<uint64_t*>(self->unk18);
    if (node == nullptr || self->unk28 == reinterpret_cast<uint64_t>(node) + 0x100)
    {
        uint64_t* next = reinterpret_cast<uint64_t*>(self->unk20);
        if (next != nullptr)
        {
            self->unk20 = next[0x100 / 8];
        }
        else
        {
            next = reinterpret_cast<uint64_t*>(ScrapHeap_Allocate(reinterpret_cast<void*>(self->unk00), 0x108, 0x10));
        }
        if (next != nullptr)
        {
            uint64_t* link = next + 0x100 / 8;
            *link = 0;
            *reinterpret_cast<uint64_t**>(self->unk10) = next;
            self->unk10 = reinterpret_cast<uint64_t>(link);
        }
        self->unk18 = reinterpret_cast<uint64_t>(next);
        self->unk28 = reinterpret_cast<uint64_t>(next);
        if (self->unk30 == 0)
        {
            self->unk30 = reinterpret_cast<uint64_t>(next);
        }
    }
    uint64_t* result = reinterpret_cast<uint64_t*>(self->unk28);
    ++self->unk38;
    self->unk28 = reinterpret_cast<uint64_t>(result + 1);
    return result;
}
}   // namespace ns_BSTObjectArena_Reserve_BSSubIndexTriShape

// @f4 0x1402a1c90  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSDismember {
struct ScrapHeap;
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, size_t alignment);

struct WorkRecord
{
    uint8_t storage[0x347170];
};

struct WorkBlock
{
    WorkRecord record;
    WorkBlock* next;
};

struct WorkRecordPool
{
    ScrapHeap* heap;
    WorkBlock* firstBlock;
    WorkBlock** tailLink;
    WorkBlock* currentBlock;
    WorkBlock* freeBlocks;
    WorkRecord* nextRecord;
    WorkRecord* firstRecord;
    uint32_t recordCount;

    WorkRecord* BSTObjectArena_Reserve_BSDismember();
};

WorkRecord* WorkRecordPool::BSTObjectArena_Reserve_BSDismember()
{
    if (!currentBlock || nextRecord == &currentBlock->record + 1)
    {
        WorkBlock* block = freeBlocks;
        if (block)
            freeBlocks = block->next;
        else
            block = static_cast<WorkBlock*>(ScrapHeap_Allocate(heap, sizeof(WorkBlock), 16));

        if (block)
        {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }

        currentBlock = block;
        nextRecord = reinterpret_cast<WorkRecord*>(block);
        if (!firstRecord)
            firstRecord = nextRecord;
    }

    WorkRecord* result = nextRecord;
    ++recordCount;
    nextRecord = reinterpret_cast<WorkRecord*>(reinterpret_cast<uintptr_t>(result) + sizeof(WorkRecord));
    return result;
}
}   // namespace ns_BSTObjectArena_Reserve_BSDismember

// @f4 0x1402a1d30  bscore/bsstring.h:813
namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_SPrintF {
class BSString
{
public:
	int Format(char* apFormat, char* apArgs);
};

int BSStringT_char_4096_FixedLengthMemoryManagementPol_SPrintF(BSString* apThis, char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	return apThis->Format(apFormat, kArgs);
}
}   // namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_SPrintF

// @f4 0x1402a1d60  bscore/bsstring.h:717
namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_Set {
struct StaticString {
    char buf[0x1000];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set(const char* src, size_t maxLen);
};


bool StaticString::Set(const char* apString, size_t auiMaxLen) {
    size_t slen = apString ? strlen(apString) : 0;
    if (!auiMaxLen) {
        auiMaxLen = slen + 1;
    } else {
        ++auiMaxLen;
    }
    if (auiMaxLen > cap) {
        data = buf;
        cap = 0x1000;
        if (auiMaxLen > 0x1000) {
            auiMaxLen = 0x1000;
        }
    }
    if (auiMaxLen <= slen) {
        slen = auiMaxLen - 1;
    }
    if (data) {
        if (apString) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (apString + slen > data && data + copyCap > apString) {
                    memmove_s(data, copyCap, apString, slen);
                } else {
                    memcpy_s(data, copyCap, apString, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (auiMaxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_Set

// @f4 0x1402a1fc0  bscore/bsstring.h:779
namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_VSPrintF {
// A string with 0x1000 bytes of inline storage followed by the active data pointer, its length and its
// capacity.  src: reasoned name
class BSString {
public:
    char inlineBuffer[0x1000];
    char* data;
    uint16_t length;
    uint16_t capacity;

    BSString()
        : data(NULL)
        , length(0)
        , capacity(0)
    {
    }

    __forceinline bool Set(const char* src, size_t count = 0)
    {
        size_t len = src ? strlen(src) : 0;
        size_t needed = (count ? count : len) + 1;
        if (needed > capacity) {
            data = inlineBuffer;
            capacity = 0x1000;
            if (needed > 0x1000)
                needed = 0x1000;
        }
        if (needed <= len)
            len = needed - 1;
        if (!data)
            return len != 0;
        if (!src) {
            if (needed)
                *data = 0;
            length = 0;
        } else {
            uint16_t newLength;
            if (capacity >= 1) {
                size_t n = capacity < len ? capacity : len;
                if (src + len > data && data + n > src)
                    memmove_s(data, n, src, len);
                else
                    memcpy_s(data, n, src, len);
                data[len] = 0;
                newLength = (uint16_t)(len <= 0xFFFF ? len : 0xFFFF);
            } else {
                newLength = 0;
            }
            length = newLength;
        }
        return len != 0;
    }

    int Format(char* format, va_list args);
};

// Formats into a scratch buffer, then hands the text to the inline string.
int BSString::Format(char* apFormat, va_list aList)
{
    char pstring[0x1000];
    if (strlen(apFormat) > 0x1000)
        apFormat[0xFFF] = 0;
    int result = vsprintf_s(pstring, 0x1000, apFormat, aList);
    Set(pstring);
    return result;
}
}   // namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_VSPrintF

// @f4 0x1402a2210  VC/functional:239
namespace ns_std_Func_impl_Copy_BSFlattenedBoneTree {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
};
extern void* std_Func_impl_vftable_BSFlattenedBoneTree[];

Object* std_Func_impl_Copy_BSFlattenedBoneTree(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x28, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_BSFlattenedBoneTree;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace ns_std_Func_impl_Copy_BSFlattenedBoneTree

// @f4 0x1402a2290  VC/functional:239
namespace ns_std_Func_impl_Delete_this_BSFlattenedBoneTree {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_df3f751e...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambdadf3f751eFuncImpl
{
    virtual Lambdadf3f751eFuncImpl* _Copy(void* where) = 0;
    virtual Lambdadf3f751eFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdadf3f751eFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdadf3f751eFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BSFlattenedBoneTree

// @f4 0x1402a22f0  VC/functional:239
namespace ns_std_Func_impl_Do_call_BSFlattenedBoneTree {
struct Arg2;
struct Result0;
struct Object;
struct Type3_10;

struct Arg2
{
	unsigned int u0;
};

struct Result0
{
	char pad00[0x100];
	unsigned __int64 u100;
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	Type3_10* p10;
	unsigned __int64 u18;
};

struct Type3_10
{
	unsigned int u0;
};

Result0* BSFlattenedBoneTree_GetBoneNode_int(unsigned __int64, unsigned int);
void BSDismemberUtils_lambda_2a0e6c0b_operator_call(unsigned __int64, Result0*, unsigned int);
void BSFlattenedBoneTree_ForEachChild(unsigned __int64, unsigned int, unsigned __int64);

void std_Func_impl_Do_call_BSFlattenedBoneTree(Object* apThis, unsigned __int64 _V0, Arg2* _V1)
{
	unsigned int v0 = _V1->u0;
	Result0* r0 = BSFlattenedBoneTree_GetBoneNode_int(_V0, v0);
	Result0* v1 = r0;
	if (v1)
	{
	if (v1->u100)
	{
	BSDismemberUtils_lambda_2a0e6c0b_operator_call(apThis->u8, v1, apThis->p10->u0);
	}
	}
	BSFlattenedBoneTree_ForEachChild(_V0, v0, apThis->u18);
}
}   // namespace ns_std_Func_impl_Do_call_BSFlattenedBoneTree

// @f4 0x1402a2380  VC/functional:239
namespace ns_std_Func_impl_Get_BSFlattenedBoneTree {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSFlattenedBoneTree(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSFlattenedBoneTree

// @f4 0x1402a2390  VC/functional:516
namespace ns_std_Func_class_Local_BSFlattenedBoneTree {
class NiPointer {
public:
    bool std_Func_class_Local_BSFlattenedBoneTree();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_BSFlattenedBoneTree()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_BSFlattenedBoneTree

// @f4 0x1402a23a0  VC/functional:239
namespace ns_std_Func_impl_Move_BSFlattenedBoneTree {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
};
extern void* std_Func_impl_vftable_BSFlattenedBoneTree[];

Object* std_Func_impl_Move_BSFlattenedBoneTree(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x28, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_BSFlattenedBoneTree;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_BSFlattenedBoneTree

// @f4 0x1402a2430  VC/functional:239
// src: reasoned name

extern unsigned char lambda_df3f751e_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSFlattenedBoneTree()
{
    return lambda_df3f751e_RTTI_Type_Descriptor;
}

// @f4 0x1402a2440  VC/functional:516
namespace ns_std_Func_class_Tidy_BSFlattenedBoneTree {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSFlattenedBoneTree(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSFlattenedBoneTree

// @f4 0x1402a2470  VC/xmemory0:590
namespace ns_std_allocator_allocate_BSFlattenedBoneTree {
// std_allocator_allocate_BSFlattenedBoneTree: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_BSFlattenedBoneTree(size_t a_count);
};

Item* Allocator::std_allocator_allocate_BSFlattenedBoneTree(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_BSFlattenedBoneTree

// @f4 0x1402a24e0  bscore/BSTArray.inl:276
namespace ns_BSTArray_NiTransform_BSTArrayHeapAllocator_begin {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_NiTransform_BSTArrayHeapAllocator_begin(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_NiTransform_BSTArrayHeapAllocator_begin

// @f4 0x1402a2500  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_begin {
struct LocalS { char pad0[8]; void* p; char pad10[8]; uint32_t flag; };
void** BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_begin(LocalS* self, void** out)
{
    if (!self->flag) { *out = 0; return out; }
    *out = self->p;
    return out;
}
}   // namespace ns_BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_begin

// @f4 0x1402a2520  VC/xmemory0:585
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSFlattenedBoneTree(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x1402a2560  bscore/BSTArray.inl:297
namespace ns_BSTArray_NiTransform_BSTArrayHeapAllocator_end {
struct Iterator {
    Iterator(void** item) : item(item) {}

    void** item;
};

struct PointerArray {
    void** items;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;

    Iterator BSTArray_NiTransform_BSTArrayHeapAllocator_end();
};

// The position past the last item, or an empty iterator for an empty array.
Iterator PointerArray::BSTArray_NiTransform_BSTArrayHeapAllocator_end()
{
    if (size == 0)
        return Iterator(nullptr);
    return Iterator(items + size);
}
}   // namespace ns_BSTArray_NiTransform_BSTArrayHeapAllocator_end

// @f4 0x1402a2590  bscore/BSTArray.inl:308
namespace ns_BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_end {
struct LocalS { char pad0[8]; char* base; char pad10[8]; uint32_t count; };
char** BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_end(LocalS* self, char** out)
{
    uint32_t n = self->count;
    if (!n) { *out = 0; return out; }
    uint64_t k = (uint64_t)n * 48;
    *out = self->base + k;
    return out;
}
}   // namespace ns_BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_end

// @f4 0x1429bf7a0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDismemberUtils {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDismemberUtils();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDismemberUtils() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDismemberUtils);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDismemberUtils

// @f4 0x1429bf7d0  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSDismemberUtils(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429bf7e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDismemberUtils {
extern void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDismemberUtils();
extern void atexit_atonexit(void (*cleanup)());

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDismemberUtils() {
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDismemberUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDismemberUtils

// @f4 0x1429bf7f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSDismemberUtils {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSDismemberUtils;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSDismemberUtils(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSDismemberUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSDismemberUtils

// @f4 0x1429bf800  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDismemberUtils {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDismemberUtils;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDismemberUtils(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDismemberUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDismemberUtils

// @f4 0x1429bf810  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BSDismemberUtils {
extern float DEG_1_BSDismemberUtils;
extern float real_41700000;
extern float DEG_15_BSDismemberUtils;

void init_DEG_15_BSDismemberUtils()
{
	DEG_15_BSDismemberUtils = real_41700000 * DEG_1_BSDismemberUtils;
}
}   // namespace ns_init_DEG_15_BSDismemberUtils

// @f4 0x1429bf830  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BSDismemberUtils {
extern float DEG_TO_RAD_BSDismemberUtils;
extern float DEG_1_BSDismemberUtils;

void init_DEG_1_BSDismemberUtils()
{
    DEG_1_BSDismemberUtils = DEG_TO_RAD_BSDismemberUtils;
}
}   // namespace ns_init_DEG_1_BSDismemberUtils

// @f4 0x1429bf850  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BSDismemberUtils[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSDismemberUtils()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSDismemberUtils, 0);
}

// @f4 0x1429bf860  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSDismemberUtils {
extern float fHk2BSScaleSC_BSDismemberUtils;
extern float fBS2HkScaleSC_BSDismemberUtils;

float init_bhkConvert_fBS2HkScaleSC_BSDismemberUtils()
{
    fBS2HkScaleSC_BSDismemberUtils = 1.0f / fHk2BSScaleSC_BSDismemberUtils;
    return 1.0f / fHk2BSScaleSC_BSDismemberUtils;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSDismemberUtils

// @f4 0x1429bf880  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSDismemberUtils {
extern float DEG_15_BSDismemberUtils;
extern float fMaxAngleToConsiderForwardC_BSDismemberUtils;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSDismemberUtils()
{
    fMaxAngleToConsiderForwardC_BSDismemberUtils = DEG_15_BSDismemberUtils;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSDismemberUtils

// @f4 0x1429bf8a0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BSDismemberUtils {
extern float DEG_1_BSDismemberUtils;
extern float fSmallAngleS_BSDismemberUtils;

void init_Movement_Constants_fSmallAngleS_BSDismemberUtils()
{
    fSmallAngleS_BSDismemberUtils = DEG_1_BSDismemberUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BSDismemberUtils

// @f4 0x1429bf8c0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSDismemberUtils {
extern float DEG_1_BSDismemberUtils;
extern float fSmallAngleSpeedS_BSDismemberUtils;

void init_Movement_Constants_fSmallAngleSpeedS_BSDismemberUtils()
{
    fSmallAngleSpeedS_BSDismemberUtils = DEG_1_BSDismemberUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSDismemberUtils

// @f4 0x1429bf8e0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BSDismemberUtils {
extern "C" float fBS2HkScaleSC_BSDismemberUtils;
extern "C" float vBS2HkScaleSC_BSDismemberUtils;
extern "C" float vBS2HkScaleSC_m128_f32_1_BSDismemberUtils;
extern "C" float vBS2HkScaleSC_m128_f32_2_BSDismemberUtils;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BSDismemberUtils()
{
    float v = fBS2HkScaleSC_BSDismemberUtils;
    vBS2HkScaleSC_BSDismemberUtils = v;
    vBS2HkScaleSC_m128_f32_1_BSDismemberUtils = v;
    vBS2HkScaleSC_m128_f32_2_BSDismemberUtils = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BSDismemberUtils

// @f4 0x1429bf910  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BSDismemberUtils {
extern "C" float fHk2BSScaleSC_BSDismemberUtils;
extern "C" float vHk2BSScaleSC_BSDismemberUtils;
extern "C" float vHk2BSScaleSC_m128_f32_1_BSDismemberUtils;
extern "C" float vHk2BSScaleSC_m128_f32_2_BSDismemberUtils;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BSDismemberUtils()
{
    float v = fHk2BSScaleSC_BSDismemberUtils;
    vHk2BSScaleSC_BSDismemberUtils = v;
    vHk2BSScaleSC_m128_f32_1_BSDismemberUtils = v;
    vHk2BSScaleSC_m128_f32_2_BSDismemberUtils = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BSDismemberUtils

// @f4 0x142b61dd0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDismemberUtils {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDismemberUtils

// @f4 0x142b61e30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDismemberUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDismemberUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDismemberUtils

// @f4 0x142b61e40
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSDismemberUtils()
{
}

// @f4 0x142b61e50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDismemberUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDismemberUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDismemberUtils
