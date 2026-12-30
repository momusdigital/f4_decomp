// src/f4staging/f4blk_140430000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "NiRefObject.h"

// @f4 0x140431070
namespace f4m_140431070 {
// Vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>.  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];

struct NiAVObject;      // src: PDB 1.10.155
struct ScrapHeap;       // src: PDB 1.10.155
struct TESObjectREFR;   // src: PDB 1.10.155

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct BSScrapArrayAllocator
{
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArray<NiAVObject *,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct NodeArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// TESObjectREFR::Get3D  // src: PDB 1.10.155
NiAVObject* FUN_140405e50(TESObjectREFR* apReference);

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
uint32_t FUN_141b10d80(BSTArrayBase* apBase, ScrapAllocatorFunctor* arFunctor,
                       uint32_t auiCapacity, uint32_t auiItemSize);

// TESObjectREFR::PopulateGraphNodesToTarget  // src: PDB 1.10.155
bool FUN_140431070(char* thisSubobject, NodeArray* arNodesToAnimate)
{
    NiAVObject* p3D = FUN_140405e50((TESObjectREFR*)(thisSubobject - 0x48));
    if (p3D != nullptr)
    {
        ScrapAllocatorFunctor functor;
        functor.vftable = DAT_142c49db8;
        functor.pAllocator = &arNodesToAnimate->allocator;
        uint32_t index = FUN_141b10d80(&arNodesToAnimate->base, &functor,
                                       arNodesToAnimate->allocator.uiAllocSize, 8u);
        if (index != 0xFFFFFFFFu)
        {
            NiAVObject** dest = (NiAVObject**)arNodesToAnimate->allocator.pBuffer + index;
            if (dest != nullptr)
                *dest = p3D;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140431070

// @f4 0x1404310f0
namespace f4m_1404310f0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct RefObj_1404310f0
{
    virtual ~RefObj_1404310f0() throw();
    long refCount;      // 0x8
};

RefObj_1404310f0* FUN_14161b790(void* memory, void* source, int arg) throw();

bool FUN_1404310f0(char* self, RefObj_1404310f0** out)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x3d0, 0x10, true);
    RefObj_1404310f0* obj = memory ? FUN_14161b790(memory, self - 0x48, 0) : 0;
    RefObj_1404310f0* old = *out;
    if (obj != old)
    {
        if (obj)
            _InterlockedIncrement(&obj->refCount);
        *out = obj;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *out != 0;
}
}   // namespace f4m_1404310f0

// @f4 0x1404311a0
namespace f4m_1404311a0 {
extern uint64_t DAT_1459d7600;
extern uint64_t DAT_1459d7608;
void FUN_1408078c0(uint64_t, uint64_t);
uint64_t FUN_140411410(uint64_t, uint64_t);
void FUN_140811bc0(uint64_t, uint64_t);
void FUN_140432ab0(uint64_t, uint64_t);
void FUN_1408077f0(uint64_t, uint64_t);

void FUN_1404311a0(int64_t argument1,int64_t *argument2,int64_t *argument3)



{

  uint64_t value1;

  uint64_t value2;

  int64_t lStackX_10;

  

  if (*argument2 == 0) {

    FUN_1408078c0((uint64_t)(DAT_1459d7600),(uint64_t)(argument3));

    value1 = DAT_1459d7608;

    value2 = FUN_140411410((uint64_t)(argument1 + -0x48),(uint64_t)(&lStackX_10));

    FUN_140811bc0((uint64_t)(value1),(uint64_t)(value2));

    if (*argument3 != 0) {

      lStackX_10 = argument1 + -0x48;

      FUN_140432ab0((uint64_t)(*argument3),(uint64_t)(&lStackX_10));

      return;

    }

  }

  else {

    FUN_1408077f0((uint64_t)(DAT_1459d7600),(uint64_t)(argument1 + -0x48));

  }

  return;

}
}   // namespace f4m_1404311a0

// @f4 0x140431300
namespace f4m_140431300 {
// Global state whose flag word at 0x360 carries a "suspended" bit (bit 1).
struct GameState
{
    uint8_t pad000[0x360];
    uint32_t flags;  // 0x360

    bool Suspended() const { return (flags >> 1) & 1; }
};

extern GameState* DAT_145a73360;

// The reference's leading bases (0x48 bytes).
class ReferenceBase
{
public:
    virtual ~ReferenceBase();

    uint8_t pad08[0x40];
};

// Secondary base receiving update notifications.
class UpdateListener
{
public:
    virtual ~UpdateListener();
    virtual void Unk01();
    virtual void Unk02();
    virtual void FUN_140431300();
};

class TESObjectREFR;

bool FUN_140153cc0(TESObjectREFR* ref);
bool FUN_1401f2e00(TESObjectREFR* ref);
bool FUN_140201150(TESObjectREFR* ref);
bool FUN_140201210(TESObjectREFR* ref);
bool FUN_1401fb7d0(TESObjectREFR* ref);
bool FUN_1401f2f60(TESObjectREFR* ref);
void FUN_140201090(TESObjectREFR* ref, bool value);
void FUN_1402010c0(TESObjectREFR* ref);

// Reference to a placed object.  src: RTTI
class TESObjectREFR : public ReferenceBase, public UpdateListener
{
public:
    virtual void FUN_140431300();
};

// Update notification: refreshes the reference's state unless the game is suspended or the reference is gone.
void TESObjectREFR::FUN_140431300()
{
    if (DAT_145a73360->Suspended())
        return;
    if (FUN_140153cc0(this) || !FUN_1401f2e00(this))
        return;
    if (FUN_140201150(this) || FUN_140201210(this))
    {
        if (!FUN_140201210(this) && FUN_1401fb7d0(this))
        {
            bool value = FUN_1401f2f60(this);
            if (value)
                FUN_140201090(this, value);
        }
        else
        {
            FUN_1402010c0(this);
        }
    }
}
}   // namespace f4m_140431300

// @f4 0x1404313b0
namespace f4m_1404313b0 {
struct AnimationGraphManager;
struct ExtraAnimGraphManager;
struct ExtraData;

struct GraphManagerPointer
{
    AnimationGraphManager* manager;
};

struct WriteLock
{
    uint32_t owner;
    uint32_t depth;
};

struct ExtraDataList
{
    uint64_t listState;
    struct Records
    {
        ExtraData* head;
        ExtraData** tailLink;
        uint8_t* typePresence;
    } records;
    WriteLock lock;
};

struct AnimationGraphHolder
{
    void* vtable;
    uintptr_t referenceData08;
    uintptr_t referenceData10;
    uintptr_t referenceData18;
    uintptr_t referenceData20;
    uintptr_t referenceData28;
    uintptr_t referenceData30;
    uintptr_t referenceData38;
    uintptr_t referenceData40;
    uintptr_t referenceData48;
    uintptr_t referenceData50;
    uintptr_t referenceData58;
    uintptr_t referenceData60;
    uintptr_t referenceData68;
    uintptr_t referenceData70;
    uintptr_t referenceData78;
    uintptr_t referenceData80;
    uintptr_t referenceData88;
    uintptr_t referenceData90;
    uintptr_t referenceData98;
    uintptr_t referenceDataA0;
    uintptr_t referenceDataA8;
    uintptr_t referenceDataB0;
    ExtraDataList* extraData;
};

void FUN_141b109b0(WriteLock* lock);
void FUN_141b10c00(WriteLock* lock);
bool FUN_1400804c0(ExtraDataList::Records* records, uint8_t type);
ExtraAnimGraphManager* FUN_140085bb0(ExtraDataList* extras, const GraphManagerPointer& manager);

struct ExtraDataWriteAccess
{
    WriteLock* lock;

    void Enter(WriteLock& target)
    {
        lock = &target;
        FUN_141b109b0(lock);
    }

    void Leave()
    {
        if (lock)
            FUN_141b10c00(lock);
    }
};

bool FUN_1404313b0(AnimationGraphHolder* holder, const GraphManagerPointer& manager)
{
    if (!manager.manager)
    {
        ExtraDataList* extras = holder->extraData;
        ExtraDataWriteAccess access;
        access.Enter(extras->lock);
        FUN_1400804c0(&extras->records, 0x10);
        access.Leave();
        return true;
    }

    return FUN_140085bb0(holder->extraData, manager) != 0;
}
}   // namespace f4m_1404313b0

// @f4 0x140431420
namespace f4m_140431420 {
void FUN_14008ad00(void *object);

bool FUN_140431420(void *object, void *const *value) {
  void *nested = *reinterpret_cast<void **>(static_cast<char *>(object) + 0xb8);
  FUN_14008ad00(nested);
  return *value != nullptr;
}
}   // namespace f4m_140431420

// @f4 0x140431450
namespace f4m_140431450 {
struct Graph
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x57];
    unsigned char m68; // +0x68
};

struct SmartPtr
{
    Graph* m0; // +0x0
};

struct Object
{
    bool FUN_140431450(SmartPtr* apArg2);
};

void FUN_140433740(void*, void*);
void FUN_1404338f0(void*, void*);

__forceinline static bool Setup(Object* self, SmartPtr* apArg2)
{
    Graph* graph = apArg2->m0;
    if (graph)
    {
        void* sink1 = (uint8_t*)self - 0x48;
        void* sink2 = 0;
        FUN_140433740(&graph->m10, sink1 ? (uint8_t*)self - 0x18 : sink2);
        FUN_1404338f0(&apArg2->m0->m68, sink1 ? (uint8_t*)self - 0x10 : sink2);
        return true;
    }
    return false;
}

bool Object::FUN_140431450(SmartPtr* apArg2)
{
    return Setup(this, apArg2);
}
}   // namespace f4m_140431450

// @f4 0x1404314e0
namespace f4m_1404314e0 {
// Does nothing (an empty override or callback).
void FUN_1404314e0()
{
}
}   // namespace f4m_1404314e0

// @f4 0x1404314f0
namespace f4m_1404314f0 {
// Does nothing (an empty override or callback).
void FUN_1404314f0()
{
}
}   // namespace f4m_1404314f0

// @f4 0x140431500
namespace f4m_140431500 {
// FUN_140431500: TESObjectREFR, virtual function slot 156. Queries three state flags and
// reports true when the first is set without the second, or when the third is set.

class TESObjectREFR
{
public:
    virtual void Unk_00();

    bool FUN_140431500();
    void FUN_140432270(bool* a_first, bool* a_second, bool* a_third);
};

bool TESObjectREFR::FUN_140431500()
{
    bool first = false;
    bool second = false;
    bool third = false;
    FUN_140432270(&first, &second, &third);
    return (first && !second) || third;
}
}   // namespace f4m_140431500

// @f4 0x140431550
namespace f4m_140431550 {
void FUN_140432270(uint64_t, uint64_t, uint64_t, uint64_t);

uint8_t FUN_140431550(int64_t argument1)



{

  char acStackX_10 [8];

  char acStackX_18 [8];

  char acStackX_20 [8];

  

  acStackX_10[0] = '\0';

  acStackX_18[0] = '\0';

  acStackX_20[0] = '\0';

  FUN_140432270((uint64_t)(argument1),(uint64_t)(acStackX_10),(uint64_t)(acStackX_18),(uint64_t)(acStackX_20));

  if (((acStackX_10[0] == '\0') ||

      ((acStackX_18[0] != '\0' &&

       ((*(int64_t *)(argument1 + 0xb8) == 0 ||

        (*(char *)(*(int64_t *)(argument1 + 0xb8) + 0x44) != '\b')))))) && (acStackX_20[0] == '\0'))

  {

    return static_cast<uint8_t>(0);

  }

  return static_cast<uint8_t>(1);

}
}   // namespace f4m_140431550

// @f4 0x1404315c0
namespace f4m_1404315c0 {
class TESObjectREFR;

bool FUN_1404315c0(const TESObjectREFR*)
{
    return true;
}
}   // namespace f4m_1404315c0

// @f4 0x1404315d0
namespace f4m_1404315d0 {
// Checks whether a reference's base object is one of a few kinds, looks up a string for it and, when the lookup
// succeeds, hands the string to a second call; returns whether the lookup succeeded.

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* data;
};

struct BaseObject
{
    char    unknown_00[0x1a];
    uint8_t type;                   // 0x1a
};

struct Reference
{
    char        unknown_00[0xe0];
    BaseObject* base;               // 0xe0
};

void FUN_141b41ca0(BSFixedString* str) throw();
void* FUN_140408360(Reference* ref) throw();
bool FUN_1408029f0(void* a, void* b, BSFixedString* str) throw();
const char* FUN_141b41fe0(BSFixedString* str) throw();
void FUN_14003b0a0(void* dest, const char* text, uint32_t flags) throw();

bool FUN_1404315d0(Reference* self, void* a, void* b)
{
    bool matches;
    BaseObject* base = self->base;
    uint32_t t;
    if (base && (t = base->type, t == 27 || t == 31 || t == 32 || t == 38 || t == 51 || t == 52))
        matches = true;
    else
        matches = false;
    void* storage[1];
    BSFixedString* str = (BSFixedString*)storage;
    FUN_141b41ca0(str);
    bool result = false;
    void* target = matches ? FUN_140408360(self) : 0;
    if (FUN_1408029f0(a, target, str))
    {
        result = true;
        FUN_14003b0a0(b, FUN_141b41fe0(str), 0);
    }
    str->~BSFixedString();
    return result;
}
}   // namespace f4m_1404315d0

// @f4 0x140431710
namespace f4m_140431710 {
class TESObjectREFR;
class TESObjectCELL {
public:
    static void QueueAnimatedRefOperation(TESObjectREFR* reference, bool add);
};

class NiNode;
class NiSwitchNode;
class BSFadeNode;
struct NiRTTI;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* AsNode();
    virtual const NiNode* AsNode() const;
    virtual NiSwitchNode* AsSwitchNode();
    virtual BSFadeNode* AsFadeNode();
};

class NiAVObject : public NiObject {
public:
    bool IsFadeNode() const { return (flags >> 14) & 1; }
    BSFadeNode* GetFadeNode() { return IsFadeNode() ? AsFadeNode() : nullptr; }
    void RequestTransformUpdate() { flags |= kForceUpdate; }

private:
    enum : uint64_t { kForceUpdate = 0x2000000 };
    uint8_t precedingFlags[0xf8];
    uint64_t flags;
};

class NiNode : public NiAVObject {};
class BSFadeNode : public NiNode {};

class BSAnimationGraphManager;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* ptr;
};

class ExtraAnimGraphManager : public BSExtraData {
public:
    enum { kType = 0x10 };

    BSTSmartPointer<BSAnimationGraphManager> manager;
    float timeUntilInactiveCheck;
    bool removeFromAnimatedRefs;
};

class ExtraDataList {
public:
    BSExtraData* GetByType(unsigned char type);
};

class LoadedRefData {
public:
    bool IsInAnimatedRefs() const { return flags.inAnimatedRefs; }
    bool IsQueuedForRemoval() const { return flags.queuedForRemoval; }
    void MarkQueuedForRemoval() { flags.queuedForRemoval = 1; }

private:
    struct Flags {
        uint16_t precedingFlags : 9;
        uint16_t queuedForRemoval : 1;
        uint16_t inAnimatedRefs : 1;
    };
    uint8_t precedingFlags[0x20];
    Flags flags;
};

class TESForm {
public:
    virtual ~TESForm();
    bool IsDeleted() const { return (formFlags >> 5) & 1; }
    bool IsDisabled() const { return (formFlags >> 11) & 1; }

private:
    uint8_t sourceFiles[8];
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESObjectREFR : public TESForm {
public:
    virtual void UpdateAnimation(float deltaTime);
    virtual NiAVObject* Get3D() const;
    void UpdateAnimation_Controllers(float deltaTime);
    void UpdateAnimation_GraphManager(float deltaTime);
    void UpdateChildMarkerPositions();

private:
    bool IsAnimationGraphInactive();

    struct ReferenceDispatch {
        const void* precedingEntries[140];
        NiAVObject* (*get3D)(const TESObjectREFR*);
    };

    NiAVObject* GetCurrent3D() const {
        return (*reinterpret_cast<const ReferenceDispatch* const*>(this))->get3D(this);
    }

    uint8_t precedingLoadedData[0xd0];
    LoadedRefData* loadedData;
    void* inventoryList;
    ExtraDataList* extraList;
};

// src: PC_PDB_2019 0x140431710
void TESObjectREFR::UpdateAnimation(float deltaTime) {
    if (IsDeleted() || IsDisabled()) {
        return;
    }
    if (TESObjectREFR::Get3D()) {
        UpdateAnimation_Controllers(deltaTime);
    }
    UpdateAnimation_GraphManager(deltaTime);
    UpdateChildMarkerPositions();

    const bool animated = loadedData ? loadedData->IsInAnimatedRefs() : false;
    if (animated && !loadedData->IsQueuedForRemoval()) {
        ExtraAnimGraphManager* extra = static_cast<ExtraAnimGraphManager*>(extraList->GetByType(ExtraAnimGraphManager::kType));
        if (extra) {
            if (extra->removeFromAnimatedRefs) {
                TESObjectCELL::QueueAnimatedRefOperation(this, false);
                if (loadedData) {
                    loadedData->MarkQueuedForRemoval();
                }
                extra->removeFromAnimatedRefs = false;
            } else {
                extra->timeUntilInactiveCheck -= deltaTime;
                if (!(extra->timeUntilInactiveCheck >= 0.0f)) {
                    if (IsAnimationGraphInactive()) {
                        extra->removeFromAnimatedRefs = true;
                        extra->timeUntilInactiveCheck = 0.0f;
                        NiAVObject* object = GetCurrent3D();
                        if (object) {
                            if (BSFadeNode* fadeNode = object->GetFadeNode()) {
                                fadeNode->RequestTransformUpdate();
                            }
                        }
                    } else {
                        extra->timeUntilInactiveCheck = 2.0f;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140431710

// @f4 0x140431890
namespace f4m_140431890 {
struct Actor;
struct ActorValueOwner;
extern ActorValueOwner* DAT_1458e2a30;
extern float DAT_145b5b6d0;
float FUN_140fe3da0(ActorValueOwner* owner, Actor* actor);

struct ActorDispatch {
    typedef void (*ApplyScaledValue)(Actor*, float);

    ApplyScaledValue ScaledValueHandler() const
    {
        return reinterpret_cast<const ApplyScaledValue*>(this)[159];
    }
};

struct Actor {
    const ActorDispatch* dispatch;
    void FUN_140431890();
};

void Actor::FUN_140431890()
{
    float scale = DAT_145b5b6d0;
    float value = FUN_140fe3da0(DAT_1458e2a30, this);
    return dispatch->ScaledValueHandler()(this, value * scale);
}
}   // namespace f4m_140431890

// @f4 0x140431b60
namespace f4m_140431b60 {
// Initialises a fixed string to the empty string.  src: traced callee
extern "C" void FUN_141b41ca0(void* pString);
// Initialises a smart pointer to null.  src: traced callee
extern "C" void FUN_1414a5bd0(void* pPointer);

// The object with two fixed strings, a pointer and a flag.  src: reasoned name
struct Object {
    uint8_t m_kField00[0x08];   // +0x00
    uint8_t m_kField08[0x08];   // +0x08
    uint8_t m_kField10[0x08];   // +0x10
    uint8_t m_ucField18;        // +0x18
};

// Constructs the object's members.  src: reasoned name
Object* FUN_140431b60(Object* self)
{
    FUN_141b41ca0(self->m_kField00);
    FUN_141b41ca0(self->m_kField08);
    FUN_1414a5bd0(self->m_kField10);

    self->m_ucField18 = 0;

    return self;
}
}   // namespace f4m_140431b60

// @f4 0x140431ba0
namespace f4m_140431ba0 {
extern "C" void FUN_141b41d70(void* dst, void* src);

struct Cls_140431ba0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

extern "C" Cls_140431ba0* FUN_140431ba0(Cls_140431ba0* self, Cls_140431ba0* src)
{
    FUN_141b41d70(self, src);
    FUN_141b41d70(&self->unk08, &src->unk08);
    self->unk10 = src->unk10;
    self->unk18 = src->unk18;
    return self;
}
}   // namespace f4m_140431ba0

// @f4 0x140431bf0
namespace f4m_140431bf0 {
extern "C" void FUN_141b41d70(void* self, void* src);

struct Cls_140431bf0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

extern "C" Cls_140431bf0* FUN_140431bf0(Cls_140431bf0* self, void* a2, void* a3, uint64_t* a4, uint8_t a5)
{
    FUN_141b41d70(self, a2);
    FUN_141b41d70(reinterpret_cast<uint8_t*>(self) + 8, a3);
    self->unk10 = *a4;
    self->unk18 = a5;
    return self;
}
}   // namespace f4m_140431bf0

// @f4 0x140431c90
namespace f4m_140431c90 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t, uint64_t);

uint64_t FUN_140431c90(uint64_t *argument1,int64_t *argument2)



{

  if ((*argument2 != 0) && (*argument2 != *(int64_t *)*argument1)) {

    (*reinterpret_cast<const StoredCallback1*>((*(int64_t *)argument1[1] + 0x1f8)))((uint64_t)((int64_t *)argument1[1]), (uint64_t)(*(uint32_t *)argument1[2]))

    ;

    (*reinterpret_cast<const StoredCallback2*>((*(int64_t *)argument1[1] + 0x1d0)))((uint64_t)((int64_t *)argument1[1]), (uint64_t)(*(uint64_t *)*argument1), (uint64_t)(0))

    ;

    *(uint8_t *)argument1[3] = 1;

    return 0;

  }

  return 1;

}
}   // namespace f4m_140431c90
