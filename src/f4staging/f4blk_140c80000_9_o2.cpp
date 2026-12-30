// src/f4staging/f4blk_140c80000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include <type_traits>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include "MemoryManager.h"

// @f4 0x140c89010
namespace f4m_140c89010 {
struct ResourceEntry;

struct ResourceQueue
{
    std::aligned_storage<8, 8>::type queueState;
};

struct ResourceCache
{
    std::aligned_storage<0x200, 8>::type cacheState;
    ResourceQueue queue;
};

extern ResourceCache* DAT_1458cd0a0;
void FUN_14000eea0(ResourceQueue* queue, ResourceEntry* entry, uint32_t priority);

struct ResourceVisitor
{
    uint32_t priority;

    bool FUN_140c89010(ResourceEntry* const& entry) const;
};

bool ResourceVisitor::FUN_140c89010(ResourceEntry* const& entry) const
{
    if (entry)
        FUN_14000eea0(&DAT_1458cd0a0->queue, entry, priority);
    return false;
}
}   // namespace f4m_140c89010

// @f4 0x140c89060
namespace f4m_140c89060 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c89060(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c89060

// @f4 0x140c89170
namespace f4m_140c89170 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c89170(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c89170

// @f4 0x140c891f0
namespace f4m_140c891f0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c891f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c891f0

// @f4 0x140c89270
namespace f4m_140c89270 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c89270(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c89270

// @f4 0x140c89300
namespace f4m_140c89300 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c89300(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c89300

// @f4 0x140c89320
namespace f4m_140c89320 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140c89320(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c89320

// @f4 0x140c89370
namespace f4m_140c89370 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c89370(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c89370

// @f4 0x140c893c0
namespace f4m_140c893c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c893c0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c893c0

// @f4 0x140c89420
namespace f4m_140c89420 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c89420 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c89420 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c89420* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c89420* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c89420(void* context, Entry140c89420** item)
{
    EntryManager140c89420* manager = DAT_1458cd0a0;
    Entry140c89420* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c89420

// @f4 0x140c89470
namespace f4m_140c89470 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c89470(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c89470

// @f4 0x140c89510
namespace f4m_140c89510 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140c890c0(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_140c89510(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140c890c0(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c89510

// @f4 0x140c895e0
namespace f4m_140c895e0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140c897b0(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_140c895e0(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140c897b0(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c895e0

// @f4 0x140c896f0
namespace f4m_140c896f0 {
extern "C" void FUN_140c4e360(void* self);
extern "C" void* DAT_142d339a8;

struct TelekinesisEffect_140c896f0 {
    void* vtable;
    uint8_t unk08[0x90];
    uint64_t unk98;
    uint64_t unka0;
    uint16_t unka8;
};

extern "C" TelekinesisEffect_140c896f0* FUN_140c896f0(TelekinesisEffect_140c896f0* self)
{
    FUN_140c4e360(self);
    self->vtable = &DAT_142d339a8;
    self->unk98 = 0;
    self->unka0 = 0;
    self->unka8 = 0;
    return self;
}
}   // namespace f4m_140c896f0

// @f4 0x140c897b0
namespace f4m_140c897b0 {
// src: PC_PDB_2019 0x140c897b0

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class bhkWorld;
class BGSSoundDescriptorForm;

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpBody
{
public:
    char pad00[0x90];
};

class hknpWorld
{
public:
    const hknpBody& getBody(int aiBodyId)
    {
        m_threadSafetyCheck.acquireReadAccess();
        const hknpBody& rBody = m_bodies[aiBodyId];
        m_threadSafetyCheck.releaseReadAccess();
        return rBody;
    }

    char pad00[0x20];
    hknpBody* m_bodies;                          // +0x20
    char pad28[0x690 - 0x28];
    hknpThreadSafetyCheck m_threadSafetyCheck;   // +0x690
};

class bhkWorld
{
public:
    char pad00[0x60];
    hknpWorld* pWorld;   // +0x60
};

class TESObjectCELL
{
public:
    bhkWorld* GetbhkWorld() const;
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& arBody);
    float GetMass() const;
    bool SetLinearVelocity(const hkVector4f& arVelocity);
    bool SetAngularVelocity(const hkVector4f& arVelocity);
    bool ApplyLinearImpulse(const hkVector4f& arImpulse);
};

class NiMatrix3
{
public:
    void FromEulerAnglesZXY(float afZ, float afX, float afY);
    float entry[3][4];
};

class Actor
{
public:
    BSSoundHandle PlayASound(const BGSSoundDescriptorForm& arSound, bool abFlag);
};

class PlayerCharacter : public Actor
{
public:
    char pad00[0xb8];
    TESObjectCELL* GetParentCell() const { return pParentCell; }
    TESObjectCELL* pParentCell;   // +0xb8
    NiPoint3 kAngle;              // +0xc0
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT { };
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

namespace TESHavokUtilities
{
    void SetTelekinesisObject(bhkNPCollisionObject* apObject, float afValue);
    void PushTemporaryMass(bhkNPCollisionObject* apObject, float afMass);
}

class BGSDefaultObjectManager
{
public:
    char pad00[0x730];
    BGSSoundDescriptorForm* pTelekinesisReleaseSound;   // +0x730
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class hknpBSMouseSpringAction
{
public:
    char pad00[0x18];
    int iBodyId;   // +0x18
};

extern "C" PlayerCharacter* DAT_145aa4388;
extern "C" const float DAT_14372da48;
extern "C" const float DAT_14372da30;
extern "C" float DAT_146543df0;
extern "C" const float DAT_14372d8c8;
extern "C" const float DAT_14372da00;
extern "C" const float DAT_145a6afdc;

__forceinline void SetHkVector(const NiPoint3& arPoint, hkVector4f& arVector)
{
    arVector(0) = arPoint.x * DAT_145a6afdc;
    arVector(1) = arPoint.y * DAT_145a6afdc;
    arVector(2) = arPoint.z * DAT_145a6afdc;
    arVector(3) = 0.0f;
}

class TelekinesisEffect
{
public:
    class RemoveSpringFunctor
    {
    public:
        BSContainer::ForEachResult operator()(const hkRefPtr<hknpBSMouseSpringAction>& arSpringAction) const;
        TelekinesisEffect& rEffect;
    };

    char pad00[0x84];
    unsigned int uiFlags;    // +0x84
    char pad88[0x9c - 0x88];
    float fForce;            // +0x9c
    char padA0[0xa8 - 0xa0];
    bool bThrow;             // +0xa8
};

BSContainer::ForEachResult TelekinesisEffect::RemoveSpringFunctor::operator()(const hkRefPtr<hknpBSMouseSpringAction>& arSpringAction) const
{
    if (arSpringAction->iBodyId != 0x7fffffff) {
        hknpWorld* pWorld = DAT_145aa4388->GetParentCell()->GetbhkWorld()->pWorld;
        bhkNPCollisionObject* pObject = bhkNPCollisionObject::Getbhk(pWorld->getBody(arSpringAction->iBodyId));
        if (pObject) {
            float fValue = static_cast<bool>((rEffect.uiFlags >> 12) & 1) ? DAT_14372da48 : DAT_14372da30;
            BGSEntryPoint::HandleEntryPoint((BGSEntryPoint::ENTRY_POINT)0x18, DAT_145aa4388, &fValue);
            TESHavokUtilities::SetTelekinesisObject(pObject, fValue);
            if (rEffect.bThrow) {
                const float fMinMass = DAT_146543df0;
                if (!(pObject->GetMass() >= fMinMass))
                    TESHavokUtilities::PushTemporaryMass(pObject, DAT_146543df0);
                NiMatrix3 kRotation;
                kRotation.FromEulerAnglesZXY(DAT_145aa4388->kAngle.z, DAT_145aa4388->kAngle.x, DAT_145aa4388->kAngle.y);
                const float fScale = DAT_14372d8c8 + rEffect.fForce;
                float afDir[3];
                for (int i = 0; i < 3; ++i)
                    afDir[i] = kRotation.entry[1][i] * fScale;
                if (static_cast<bool>((rEffect.uiFlags >> 12) & 1)) {
                    for (int i = 0; i < 3; ++i)
                        afDir[i] *= DAT_14372da00;
                }
                hkVector4f kImpulse;
                for (int i = 0; i < 3; ++i)
                    kImpulse(i) = afDir[i] * DAT_145a6afdc;
                kImpulse(3) = 0.0f;
                kImpulse.mul(hkSimdFloat32(pObject->GetMass()));
                pObject->SetLinearVelocity(hkVector4f::getZero());
                pObject->SetAngularVelocity(hkVector4f::getZero());
                pObject->ApplyLinearImpulse(kImpulse);
                BGSSoundDescriptorForm* pSound = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pTelekinesisReleaseSound;
                if (pSound)
                    DAT_145aa4388->PlayASound(*pSound, true);
            }
            else
                pObject->SetLinearVelocity(hkVector4f::getZero());
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140c897b0

// @f4 0x140c89a20
namespace f4m_140c89a20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class TelekinesisEffect;

void FUN_140c4e550(TelekinesisEffect* object);  // TelekinesisEffect's destructor

// src: RTTI (slot 0 of TelekinesisEffect's vtable, .?AVTelekinesisEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TelekinesisEffect* object, unsigned int flags)
{
    FUN_140c4e550(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c89a20
