// src/f4staging/f4blk_140d90000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140d97020
namespace f4m_140d97020 {
class Child;

float FUN_140e450f0(Child* child);

class Child {
public:
    uint8_t pad0[0xdf];
    uint8_t flag;
};

class Holder {
public:
    float GetFactor();

    uint8_t pad0[0x300];
    Child* child;
};

float Holder::GetFactor()
{
    Child* c = child;
    uint32_t flag = 1;
    if (c) {
        flag = c->flag;
    }
    if (flag == 0) {
        return FUN_140e450f0(c);
    }
    return 1.0f;
}
}   // namespace f4m_140d97020

// @f4 0x140d97160
namespace f4m_140d97160 {
extern "C" void FUN_140ca70c0(void* self, void* src, uint8_t flag);
extern "C" void FUN_140ca7130(void* self, void* src, uint32_t value);

extern "C" float FUN_140d97160(void* src, void* arg2, uint32_t value)
{
    uint8_t buffer[0x20];
    FUN_140ca70c0(buffer, src, 1);
    FUN_140ca7130(buffer, arg2, value);
    return *reinterpret_cast<float*>(buffer + 0x10);
}
}   // namespace f4m_140d97160

// @f4 0x140d971b0
namespace f4m_140d971b0 {
extern "C" void* FUN_14006b1f0();
extern "C" void FUN_140e25d20(void* self, void* arg);
extern "C" void FUN_140d97050(void* self);

struct Cls_140d971b0 {
    uint8_t unk00[0x338];
    uint8_t unk338[0x144];
    float unk47c;
    float unk480;
};

extern "C" float FUN_140d971b0(Cls_140d971b0* self)
{
    if (0.0f > self->unk480) {
        self->unk47c = -1.0f;
        self->unk480 = -1.0f;
        void* rax = FUN_14006b1f0();
        FUN_140e25d20(&self->unk338, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0xa8));
        FUN_140d97050(self);
    }
    return self->unk480;
}
}   // namespace f4m_140d971b0

// @f4 0x140d97220
namespace f4m_140d97220 {
class AIProcess;
class Actor;
class CombatController;
class AIProcess {
public:
    bool GetFleeing() const;
};
class Actor {
public:
    bool IsFleeing();
};
class CombatController {
public:
    bool IsFleeing() const;
};

int64_t FUN_140e2a710(int64_t);

// src: PC_PDB_2019 0x140d97220
bool Actor::IsFleeing()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *this_00;
    bool v1;
    struct { int64_t v; } w_v2;

    this_00 = *(uint8_t **)(self + 0x328);
    if (((this_00 != (uint8_t *)0x0) && (this_00[0x18c] == (uint8_t)0x0)) && (this_00[0x18b] == (uint8_t)0x0)) {
        v1 = ((CombatController *)(this_00))->IsFleeing();
        return v1;
    }
    if ((*(uint8_t ***)(self + 0x300) != (uint8_t **)0x0) && (v1 = ((AIProcess *)(*(uint8_t ***)(self + 0x300)))->GetFleeing(), v1)) {
        return true;
    }
    if (((*(int64_t *)(self + 0x300) != 0) && (w_v2.v = FUN_140e2a710(*(int64_t *)(self + 0x300)), w_v2.v != 0)) && ((*(char *)(w_v2.v + 0x24) == '\x16' || (*(char *)(w_v2.v + 0x24) == '\n')))) {
        return true;
    }
    return false;
}
}   // namespace f4m_140d97220

// @f4 0x140d97480
namespace f4m_140d97480 {
enum PACKAGE_TYPE : uint8_t { kFollow = 1 };

class TESPackage {
public:
    PACKAGE_TYPE GetType() const { return static_cast<PACKAGE_TYPE>(packageType); }
    bool GetIsCreated();

private:
    char precedingPackageData[0x24];
    uint8_t packageType;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile uint32_t refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    uint32_t HandleIndex() const { return refCount >> 11; }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t value;
    uint32_t Index() const { return value & ((1u << IndexBits) - 1); }
    bool SameAge(const BSUntypedPointerHandle& other) const
    {
        return ((value ^ other.value) & (((1u << AgeBits) - 1) << IndexBits)) == 0;
    }
};

typedef BSUntypedPointerHandle<21, 5> UntypedHandle;

template <class T, class Handle = UntypedHandle> class BSPointerHandle : public Handle {};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

struct HandleEntry {
    enum { kInUse = 1u << 26 };
    UntypedHandle handle;
    BSHandleRefObject* object;
};

extern "C" HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool IsValid(const BSPointerHandle<T>& handle)
    {
        const uint32_t index = handle.Index();
        const HandleEntry& entry = DAT_1438cd030[index];
        if (!(entry.handle.value & HandleEntry::kInUse) || !entry.handle.SameAge(handle))
            return false;
        return entry.object->HandleIndex() == index;
    }
};

class AIProcess {
public:
    ObjectRefHandle GetFollowTarget();
};

extern "C" TESPackage* FUN_140e2a710(const AIProcess* process); // Effective package.

class Actor {
public:
    bool IsFollowing();

private:
    char beforeCurrentProcess[0x300];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140d97480
bool Actor::IsFollowing()
{
    if (pCurrentProcess) {
        TESPackage* package = FUN_140e2a710(pCurrentProcess);
        if (package && package->GetType() == kFollow && !package->GetIsCreated())
            return true;

        return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::IsValid(pCurrentProcess->GetFollowTarget());
    }
    return false;
}
}   // namespace f4m_140d97480

// @f4 0x140d97900
namespace f4m_140d97900 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct SharedData;
void FUN_1401bdc10(SharedData* data);

struct SharedData {
    volatile long refCount;
};

struct SharedPtr {
    __forceinline ~SharedPtr() {
        SharedData* data = object;
        if (data && _InterlockedDecrement(&data->refCount) == 0) {
            FUN_1401bdc10(data);
            GetMemoryManager()->Deallocate(data, false);
        }
    }

    SharedData* object;
};

struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

class Controller {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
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
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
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
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void SetEnabled(bool enabled);
};

struct DataEntry {
    uint8_t unk00[0x10];
    TESForm* form;
    uint8_t unk18[0x28];
    Controller* controller;
    uint8_t unk48[0x10];
};

struct EntryIndex {
    uint8_t unk00[0x1c0];
    int32_t index;
};

struct DataUser {
    void FUN_140d97900(SharedPtr& data, bool enabled);

    uint8_t unk00[0x418];
    EntryIndex* entry;
};

// Toggles the controller of this user's entry in the shared data.
void DataUser::FUN_140d97900(SharedPtr& data, bool enabled) {
    EntryIndex* current = entry;
    DataEntry* entries = reinterpret_cast<DataEntry*>(data.object);
    if (entries && current) {
        int32_t index = current->index;
        if (index != -1 && entries[index].form && entries[index].form->formType == 0x1d && entries[index].controller) {
            entries[index].controller->SetEnabled(enabled);
        }
    }
    data.~SharedPtr();
}
}   // namespace f4m_140d97900

// @f4 0x140d979b0
namespace f4m_140d979b0 {
// Q14: statement order, temporaries and loop/condition forms in this function were chosen to reproduce the original code.
// src: PC_PDB_2019 0x140d979b0
// Actor::GetFireNode(BGSEquipIndex) const

class NiAVObject {};
class NiNode : public NiAVObject {};
class TESForm {};
class TBO_InstanceData {};
class BipedAnim {};
struct BSTSmartPointerIntrusiveRefCount {};

class BGSEquipIndex {
public:
    unsigned int uiIndex;
    BGSEquipIndex() : uiIndex(0) {}
    BGSEquipIndex(unsigned int v) : uiIndex(v) {}
};

struct RefCountedBase {
    void** vtbl;                       // +0x00
    volatile long refCount;            // +0x08  (engine atomic refcount)
};

template<class T, class U>
class BSTSmartPointer {
public:
    T* ptr;                            // +0x00
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(T* p) : ptr(p) {}
    ~BSTSmartPointer() throw() {
    T * p = ptr;
    RefCountedBase * r =(RefCountedBase *) p;
    if (p)
    {
        const auto t991 = _InterlockedDecrement(& r->refCount);
        if (0 == t991)
        {
            ((void(*)(RefCountedBase *, int)) r->vtbl[0])(r, 1);
        }
    }
}
};

typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedRef;

class BGSObjectInstance {
public:
    void* pObject;                                             // +0x00
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData; // +0x08
    BGSObjectInstance(TESForm*, TBO_InstanceData*) throw();
};

class TESObjectWEAP {
public:
    void** vtbl;                       // +0x00
    volatile long refCount;            // +0x08
    char pad0c[0x24];                  // +0x0c
    NiAVObject* cachedFireNode;        // +0x30
    NiAVObject* GetFireNode(NiAVObject*, NiAVObject*, bool) const throw();
};

template<class T>
class NiPointer {
public:
    T* ptr;                            // +0x00
    NiPointer() : ptr(0) {}
    ~NiPointer() throw() {
        T* p = ptr;
        RefCountedBase* r = (RefCountedBase*)p;
        if (p && _InterlockedDecrement(&r->refCount) == 0)
            ((void (*)(T*))r->vtbl[1])(p);
    }
};

class EquippedWeapon {
public:
    BGSObjectInstance instance;        // +0x00
    void* field10;                     // +0x10
    BGSEquipIndex equipIndex;          // +0x18
    char pad1c[4];                     // +0x1c
    NiPointer<TESObjectWEAP> weapon;   // +0x20
    EquippedWeapon() : instance(0,0), field10(0), equipIndex(0xffffffffu), weapon() {}
};

class Actor;

struct AIProcess {
    bool GetEquippedWeapon(BGSEquipIndex, EquippedWeapon&) const throw();
    NiNode* GetWeaponBone(Actor const&, BipedRef const&, BGSEquipIndex) throw();
};

class Actor {
public:
    virtual void vi0() const = 0;
    virtual void vi1() const = 0;
    virtual void vi2() const = 0;
    virtual void vi3() const = 0;
    virtual void vi4() const = 0;
    virtual void vi5() const = 0;
    virtual void vi6() const = 0;
    virtual void vi7() const = 0;
    virtual void vi8() const = 0;
    virtual void vi9() const = 0;
    virtual void vi10() const = 0;
    virtual void vi11() const = 0;
    virtual void vi12() const = 0;
    virtual void vi13() const = 0;
    virtual void vi14() const = 0;
    virtual void vi15() const = 0;
    virtual void vi16() const = 0;
    virtual void vi17() const = 0;
    virtual void vi18() const = 0;
    virtual void vi19() const = 0;
    virtual void vi20() const = 0;
    virtual void vi21() const = 0;
    virtual void vi22() const = 0;
    virtual void vi23() const = 0;
    virtual void vi24() const = 0;
    virtual void vi25() const = 0;
    virtual void vi26() const = 0;
    virtual void vi27() const = 0;
    virtual void vi28() const = 0;
    virtual void vi29() const = 0;
    virtual void vi30() const = 0;
    virtual void vi31() const = 0;
    virtual void vi32() const = 0;
    virtual void vi33() const = 0;
    virtual void vi34() const = 0;
    virtual void vi35() const = 0;
    virtual void vi36() const = 0;
    virtual void vi37() const = 0;
    virtual void vi38() const = 0;
    virtual void vi39() const = 0;
    virtual void vi40() const = 0;
    virtual void vi41() const = 0;
    virtual void vi42() const = 0;
    virtual void vi43() const = 0;
    virtual void vi44() const = 0;
    virtual void vi45() const = 0;
    virtual void vi46() const = 0;
    virtual void vi47() const = 0;
    virtual void vi48() const = 0;
    virtual void vi49() const = 0;
    virtual void vi50() const = 0;
    virtual void vi51() const = 0;
    virtual void vi52() const = 0;
    virtual void vi53() const = 0;
    virtual void vi54() const = 0;
    virtual void vi55() const = 0;
    virtual void vi56() const = 0;
    virtual void vi57() const = 0;
    virtual void vi58() const = 0;
    virtual void vi59() const = 0;
    virtual void vi60() const = 0;
    virtual void vi61() const = 0;
    virtual void vi62() const = 0;
    virtual void vi63() const = 0;
    virtual void vi64() const = 0;
    virtual void vi65() const = 0;
    virtual void vi66() const = 0;
    virtual void vi67() const = 0;
    virtual void vi68() const = 0;
    virtual void vi69() const = 0;
    virtual void vi70() const = 0;
    virtual void vi71() const = 0;
    virtual void vi72() const = 0;
    virtual void vi73() const = 0;
    virtual void vi74() const = 0;
    virtual void vi75() const = 0;
    virtual void vi76() const = 0;
    virtual void vi77() const = 0;
    virtual void vi78() const = 0;
    virtual void vi79() const = 0;
    virtual void vi80() const = 0;
    virtual void vi81() const = 0;
    virtual void vi82() const = 0;
    virtual void vi83() const = 0;
    virtual void vi84() const = 0;
    virtual void vi85() const = 0;
    virtual void vi86() const = 0;
    virtual void vi87() const = 0;
    virtual void vi88() const = 0;
    virtual void vi89() const = 0;
    virtual void vi90() const = 0;
    virtual void vi91() const = 0;
    virtual void vi92() const = 0;
    virtual void vi93() const = 0;
    virtual void vi94() const = 0;
    virtual void vi95() const = 0;
    virtual void vi96() const = 0;
    virtual void vi97() const = 0;
    virtual void vi98() const = 0;
    virtual void vi99() const = 0;
    virtual void vi100() const = 0;
    virtual void vi101() const = 0;
    virtual void vi102() const = 0;
    virtual void vi103() const = 0;
    virtual void vi104() const = 0;
    virtual void vi105() const = 0;
    virtual void vi106() const = 0;
    virtual void vi107() const = 0;
    virtual void vi108() const = 0;
    virtual void vi109() const = 0;
    virtual void vi110() const = 0;
    virtual void vi111() const = 0;
    virtual void vi112() const = 0;
    virtual void vi113() const = 0;
    virtual void vi114() const = 0;
    virtual void vi115() const = 0;
    virtual void vi116() const = 0;
    virtual void vi117() const = 0;
    virtual void vi118() const = 0;
    virtual void vi119() const = 0;
    virtual void vi120() const = 0;
    virtual void vi121() const = 0;
    virtual void vi122() const = 0;
    virtual void vi123() const = 0;
    virtual void vi124() const = 0;
    virtual void vi125() const = 0;
    virtual void vi126() const = 0;
    virtual void vi127() const = 0;
    virtual void vi128() const = 0;
    virtual void vi129() const = 0;
    virtual void vi130() const = 0;
    virtual void vi131() const = 0;
    virtual void vi132() const = 0;
    virtual void vi133() const = 0;
    virtual void vi134() const = 0;
    virtual void vi135() const = 0;
    virtual void vi136() const = 0;
    virtual void vi137() const = 0;
    virtual void vi138() const = 0;
    virtual void vi139() const = 0;
    virtual NiAVObject* getDefaultFireNode() const = 0;  // vtable +0x460
    virtual void vi141() const = 0;
    virtual void vi142() const = 0;
    virtual void vi143() const = 0;
    virtual void vi144() const = 0;
    virtual void vi145() const = 0;
    virtual void vi146() const = 0;
    virtual void vi147() const = 0;
    virtual void vi148() const = 0;
    virtual void vi149() const = 0;
    virtual void vi150() const = 0;
    virtual void vi151() const = 0;
    virtual void vi152() const = 0;
    virtual void vi153() const = 0;
    virtual void vi154() const = 0;
    virtual void vi155() const = 0;
    virtual void vi156() const = 0;
    virtual void vi157() const = 0;
    virtual void vi158() const = 0;
    virtual void vi159() const = 0;
    virtual void vi160() const = 0;
    virtual void vi161() const = 0;
    virtual BipedRef const& getBiped() const = 0;         // vtable +0x510
    char pad[0x2f8];                   // up to +0x300
    AIProcess* pCurrentProcess;        // +0x300
    NiAVObject* GetFireNode(BGSEquipIndex aEquipIndex) const throw();
};

NiAVObject* Actor::GetFireNode(BGSEquipIndex aEquipIndex) const throw()
{
    NiAVObject* result = 0;
    EquippedWeapon weapon;
    if (pCurrentProcess && pCurrentProcess->GetEquippedWeapon(aEquipIndex, weapon)) {
        result = weapon.weapon.ptr->cachedFireNode;
        if (!result) {
            BipedRef const& biped = getBiped();
            NiNode* bone = pCurrentProcess->GetWeaponBone(*this, biped, aEquipIndex);
            if (bone) {
                TESObjectWEAP* fireWeapon = (TESObjectWEAP*)weapon.instance.pObject;
                result = fireWeapon->GetFireNode(getDefaultFireNode(), bone, true);
            } else result = 0;
            weapon.weapon.ptr->cachedFireNode = result;
        }
    }
    return result;
}
}   // namespace f4m_140d979b0

// @f4 0x140d97ad0
namespace f4m_140d97ad0 {
struct ProbeResult_140d97ad0 {
    uint32_t unk00[0x1c];
};

struct ProbeSource_140d97ad0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual bool unk50(ProbeResult_140d97ad0* result);
};

struct ProbeOwner_140d97ad0 {
    char unk000[0x128];
    ProbeSource_140d97ad0 source;
};

float FUN_140d97ad0(ProbeOwner_140d97ad0* owner)
{
    ProbeResult_140d97ad0 result;
    for (uint32_t i = 0; i < 0x1c; ++i)
        result.unk00[i] = 0;

    if (owner->source.unk50(&result))
        return *(float*)&result.unk00[0x0a];
    return 0.0f;
}
}   // namespace f4m_140d97ad0

// @f4 0x140d97b30
namespace f4m_140d97b30 {
struct Cls_140d97b30 {
    uint8_t unk00[0x128];
    void* unk128;
};

extern "C" float FUN_140d97b30(Cls_140d97b30* self)
{
    uint32_t buf[0x1c];
    for (int i = 0; i < 0x1c; ++i) {
        buf[i] = 0;
    }
    void* obj = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(self) + 0x128);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef bool (__fastcall *Fn)(void*, void*);
    Fn* slot = reinterpret_cast<Fn*>(vtable + (0x50 / 8));
    if ((*slot)(obj, buf)) {
        return *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(buf) + 0x24);
    }
    return 0.0f;
}
}   // namespace f4m_140d97b30

// @f4 0x140d97c90
namespace f4m_140d97c90 {
struct ActorCell {
  char formData[0x40];
  unsigned char flags;
  bool interior() const { return (flags & 1) != 0; }
};
struct MovementState;
struct MovementMethods {
  void *baseMethods[5];
  float (*speed)(MovementState *);
  void *movementMethods[22];
  void (*adjustDistance)(MovementState *, float, float &);
};
struct MovementState { const MovementMethods *methods; };
struct FollowingActor {
  char referenceData[0xb8];
  ActorCell *cell;
  char actorData[0x68];
  MovementState movement;
};
extern void *FUN_14040f290(FollowingActor *);
extern float FUN_1403f8540(FollowingActor *);
extern unsigned short FUN_140e23040(MovementState *);
extern float DAT_14371c128, DAT_14371c0f8, DAT_14371c110, DAT_14371c1b8;
extern float DAT_14371c140;
void FUN_140d97c90(FollowingActor *actor, FollowingActor *leader,
                   float &speed, float nearDistance, float farDistance,
                   float separation) {
  if (leader == actor) return;
  ActorCell *leaderCell = leader->cell;
  ActorCell *actorCell = actor->cell;
  void *world = FUN_14040f290(leader);
  bool sameSpace = (leaderCell && leaderCell->interior()) ||
                   (actorCell && actorCell->interior())
                 ? leaderCell == actorCell : world == FUN_14040f290(actor);
  if (!sameSpace) return;
  float adjusted = nearDistance;
  float actorSpeed = actor->movement.methods->speed(&actor->movement);
  actor->movement.methods->adjustDistance(&actor->movement, actorSpeed, adjusted);
  if (adjusted > nearDistance) nearDistance = adjusted;
  farDistance = farDistance > nearDistance ? farDistance : nearDistance;
  float middle = (nearDistance + farDistance) * 0.5f;
  float leaderSpeed = leader->movement.methods->speed(&leader->movement);
  float leaderScale = FUN_1403f8540(leader);
  leaderSpeed *= leaderScale / FUN_1403f8540(actor);
  if (speed > leaderSpeed) leaderSpeed = speed;
  bool special = (FUN_140e23040(&actor->movement) & 0x80) != 0;
  float high = (special ? DAT_14371c128 : DAT_14371c0f8) * leaderSpeed;
  float low = (special ? DAT_14371c140 : DAT_14371c110) * leaderSpeed;
  if (!(separation >= middle)) {
    float delta = separation - nearDistance;
    if (!(delta >= 0.0f)) delta = 0.0f;
    float width = middle - nearDistance;
    if (width > 0.0f) {
      float base = speed;
      if (base >= leaderSpeed) base = leaderSpeed;
      speed = (delta / width) * base;
    }
    else speed = low;
  } else if (separation >= farDistance && special) {
    speed = leaderSpeed * 1.25f;
  } else {
    float width = farDistance - middle;
    if (width > 0.0f)
      speed = ((separation - middle) / width * DAT_14371c1b8 + 1.0f) * leaderSpeed;
    else speed = leaderSpeed;
  }
  if (speed > high) speed = high;
  else if (!(speed >= low)) speed = low;
}
}   // namespace f4m_140d97c90

// @f4 0x140d97fe0
namespace f4m_140d97fe0 {
// src: PC_PDB_2019 0x140d97fe0
// virtual NiPoint3 Actor::GetLookingAtLocation() const (Game/AI/Actor.cpp): the world position of the actor's eye,
// head or torso node (whichever its body part data names and its 3D has), else a point at 90% of its height above
// its location.

class NiAVObject;
class AIProcess;
class TESObjectREFR;
class PlayerCharacter;

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3& operator+=(const NiPoint3& arPoint) { x += arPoint.x; y += arPoint.y; z += arPoint.z; return *this; }
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float x;   // 00
    float y;   // 04
    float z;   // 08
};

namespace BGSBodyPartDefs {
    // src: PC_PDB_2019 (BGSBodyPartDefs::LIMB_ENUM)
    enum LIMB_ENUM {
        LIMB_TORSO = 1,
        LIMB_HEAD1 = 2,
        LIMB_EYE1 = 3
    };
}

// src: PC_PDB_2019 (BGSBodyPart, reduced)
class BGSBodyPart {
public:
    BSFixedString PartNode;      // 00
    BSFixedString VATSTarget;    // 08
};

// src: PC_PDB_2019 (BGSBodyPartData)
class BGSBodyPartData {
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
};

// src: PC_PDB_2019 (TESRace)
class TESRace {
public:
    BGSBodyPartData* GetBodyPartData() const;
};

// src: PC_PDB_2019 (BSUtilities)
class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTryGetNodeAsSkinned, bool abDFS);
};

// src: PC_PDB_2019 (NiAVObject, reduced)
class NiAVObject {
public:
    char pad00[0xa0];
    NiPoint3 WorldTranslate;     // a0
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess {
public:
    NiAVObject* FUN_140e78520() const;   // AIProcess::GetTorsoNode (PC_PDB_2019; not in the shared symbol map yet)
};

extern NiPoint3 DAT_145c08da0;              // NiPoint3::ZERO
extern TESObjectREFR* DAT_1459d6fd0;        // the player
extern BGSBodyPartData* DAT_1459da308;      // the player's body part data
extern BGSBodyPartData* DAT_1459da300;      // the default body part data

// src: PC_PDB_2019 (TESObjectREFR, reduced; slots 0-139 unnamed here)
class TESObjectREFR {
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual NiAVObject* Get3D() const;          // 140
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual TESRace* GetVisualsRace() const;    // 145  src: modding community

    char pad08[0xd0 - 0x08];
    NiPoint3 Location;           // d0
};

// src: PC_PDB_2019 (Actor, reduced)
class Actor : public TESObjectREFR {
public:
    virtual NiPoint3 GetLookingAtLocation() const;
    float GetHeight() const;

    char padE0[0x300 - 0xe0];
    AIProcess* pCurrentProcess;  // 300
};

NiPoint3 Actor::GetLookingAtLocation() const
{
    NiPoint3 kLookAt = DAT_145c08da0;

    BGSBodyPartData* pBodyPartData = 0;
    if (DAT_1459da308 && this == DAT_1459d6fd0)
        pBodyPartData = DAT_1459da308;
    TESRace* pRace = GetVisualsRace();
    if (!pBodyPartData) {
        if (pRace)
            pBodyPartData = pRace->GetBodyPartData();
        if (!pBodyPartData)
            pBodyPartData = DAT_1459da300;
    }

    NiAVObject* p3D = Get3D();
    if (pBodyPartData && p3D) {
        NiAVObject* pNode = 0;
        BGSBodyPart* pPart = pBodyPartData->GetBodyPart(BGSBodyPartDefs::LIMB_EYE1);
        if (pPart && pPart->PartNode.QString())
            pNode = BSUtilities::GetObjectByName(p3D, pPart->PartNode, true, true);
        if (!pNode) {
            pPart = pBodyPartData->GetBodyPart(BGSBodyPartDefs::LIMB_HEAD1);
            if (pPart && pPart->PartNode.QString())
                pNode = BSUtilities::GetObjectByName(p3D, pPart->PartNode, true, true);
        }
        if (!pNode && pCurrentProcess)
            pNode = pCurrentProcess->FUN_140e78520();
        if (!pNode) {
            pPart = pBodyPartData->GetBodyPart(BGSBodyPartDefs::LIMB_TORSO);
            if (pPart && pPart->PartNode.QString())
                pNode = BSUtilities::GetObjectByName(p3D, pPart->VATSTarget, true, true);
        }
        if (pNode) {
            kLookAt = pNode->WorldTranslate;
            return kLookAt;
        }
    }

    kLookAt.z += GetHeight() * 0.9f;
    kLookAt += Location;
    return kLookAt;
}
}   // namespace f4m_140d97fe0
