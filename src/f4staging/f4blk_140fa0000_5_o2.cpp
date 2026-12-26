// src/f4staging/f4blk_140fa0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140fa5210
namespace f4m_140fa5210 {
extern "C" void FUN_140fa61e0(void* self, void* arg);
extern "C" void FUN_140fcc010(void* self, void* arg, uint8_t flag);

extern "C" void FUN_140fa5210(void* self, void* arg, uint8_t flag)
{
    void* result = reinterpret_cast<void*(*)(void*)>((*reinterpret_cast<void***>(self))[0x460 / 8])(self);
    if (result != nullptr && result != arg) {
        void* local = self;
        FUN_140fa61e0(result, &local);
    }
    FUN_140fcc010(self, arg, flag);
}
}   // namespace f4m_140fa5210

// @f4 0x140fa55a0
namespace f4m_140fa55a0 {
class BeamProjectile;

bool FUN_140fa55a0(const BeamProjectile*)
{
    return false;
}
}   // namespace f4m_140fa55a0

// @f4 0x140fa55b0
namespace f4m_140fa55b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    float m0;
    float m4;
    float m8;
    uint8_t padc[0x14];
    void* m20;
    int m28;
    int m2c;
    uint8_t pad30[0x5];
    unsigned char m35;
};

struct Object2
{
    uint8_t pad0[0xc0];
    unsigned int mc0;
};

struct Object3
{
    uint8_t pad0[0x110];
    void* m110;
    uint8_t pad118[0x8];
    int m120;
    uint8_t pad124[0x154];
    unsigned char m278;
    uint8_t pad279[0x105];
    unsigned char m37e;
};

struct StackObj20
{
    void* m0;
    float m8;
    float mc;
    float m10;
};

extern "C" int DAT_1438cce04;
extern "C" void FUN_140fa6e30(void*, void*);
extern "C" void FUN_140fc8320(void*);
extern "C" Object2* FUN_140fce280(void*);
extern "C" unsigned char FUN_140fd3be0(void*, int, void*, int);
extern "C" int FUN_140fd3e90(void*, Object*);
extern "C" void FUN_140fd64d0(void*, float);

unsigned int FUN_140fa55b0(Object3* apArg1, Object* apArg2)
{
    StackObj20 tmp;
    auto t1 = apArg2->m28;
    unsigned char result = FUN_140fd3be0(apArg2->m20, t1, apArg1, apArg2->m2c);
    if (result != 0)
    {
        Object2* result2 = (Object2*)FUN_140fce280(apArg1);
        unsigned char flag = (unsigned char)(result2->mc0 >> 0xc);
        void* value10 = apArg1->m110;
        if ((1 & flag) != 0 && apArg1->m110 != 0)
        {
            void* value9 = apArg1->m110;
            if (apArg1->m120 != 0)
            {
                int value3 = apArg1->m120;
                void* value5 = apArg1->m110;
                void* cur = value5;
                unsigned __int64 cur2 = (unsigned int)value3;
                do
                {
                    FUN_140fc8320(cur);
                    cur = (uint8_t*)cur + 0x60;
                    cur2 = cur2 - 1;
                } while ((cur2) != 0);
                value9 = cur;
            }
            apArg1->m120 = 0;
            value10 = value9;
        }
        float value11 = apArg2->m0;
        float value12 = apArg2->m4;
        tmp.m0 = apArg1;
        tmp.m8 = value11;
        float value13 = apArg2->m8;
        tmp.mc = value12;
        tmp.m10 = value13;
        FUN_140fa6e30(&apArg1->m278, &tmp);
        int rv = FUN_140fd3e90(apArg1, apArg2);
        unsigned int result5 = (unsigned int)rv;
        if (rv != -1 && apArg2->m35 == 0)
        {
            FUN_140fd64d0(apArg1, 0.0f);
        }
        Object2* result7 = (Object2*)FUN_140fce280(apArg1);
        unsigned char flag2 = (unsigned char)(result7->mc0 >> 0xc);
        if ((flag2 & 1) != 0 && result5 != (unsigned int)-1)
        {
            if (apArg1->m37e != 0)
            {
                (*(int*)((uint8_t*)apArg1->m110 + ((uint64_t)result5 * 3) * 32 + 0x20)) = DAT_1438cce04;
            }
            (&apArg1->m37e)[0] = 1;
        }
        return result5;
    }
    return (unsigned int)-1;
}
}   // namespace f4m_140fa55b0

// @f4 0x140fa5700
namespace f4m_140fa5700 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class BeamHandleRefObject {
public:
    virtual ~BeamHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct BeamShooterReference {
    uint8_t unk00[0x20];
    BeamHandleRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference: releasing it drops the handle reference count)
struct BeamShooterPointer {
    BeamShooterReference* object;

    BeamShooterPointer() : object(0) {}
    ~BeamShooterPointer()
    {
        if (object) {
            BeamHandleRefObject* ref = &object->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

// src: modding community (ObjectRefHandle: a 32-bit handle to a reference)
struct BeamRefHandle {
    uint32_t value;

    BeamRefHandle(const BeamRefHandle& other) : value(other.value) {}
};

extern BeamShooterReference* DAT_1459d6fd0;  // the player's reference

bool FUN_14000ac90(const BeamRefHandle& handle, BeamShooterPointer& reference) throw();  // LookupREFRByHandle

// src: reasoned layout from this function: a global holding two projectiles while its mode (+0x40) is 1
struct BeamProjectileTracker {
    uint8_t unk00[0x40];
    int mode;           // 40
    uint8_t unk44[0x14];
    void* projectileA;  // 58
    void* projectileB;  // 60
};

extern BeamProjectileTracker* DAT_1458e2a30;

extern uint32_t DAT_1438cce04;  // the null reference handle

// src: RTTI (.?AVBeamProjectile@@, a Projectile); fields from this function
struct BeamProjectileView {
    uint8_t unk000[0x1a8];
    BeamRefHandle shooter;    // 1A8
    uint32_t unk1AC;          // 1AC (a second handle)
    uint8_t unk1B0[0x260 - 0x1b0];
    uint64_t flags260;        // 260

    bool IsFlag29() const
    {
        return (flags260 >> 29) & 1;
    }
};

// src: RTTI (slot 233 of BeamProjectile's vtable); the function's name is not known. True when the projectile is
// flagged (bit 29 of +0x260); otherwise when it has a second handle, the tracker holds it (in mode 1) and its shooter
// is the player.
bool FUN_140fa5700(BeamProjectileView* projectile)
{
    bool result = projectile->IsFlag29();
    if (!result && projectile->unk1AC != DAT_1438cce04) {
        BeamProjectileTracker* tracker = DAT_1458e2a30;
        if (tracker->mode == 1 && (projectile == tracker->projectileA || projectile == tracker->projectileB)) {
            BeamShooterPointer shooter;
            FUN_14000ac90(BeamRefHandle(projectile->shooter), shooter);
            result = shooter.object && shooter.object == DAT_1459d6fd0;
        }
    }
    return result;
}
}   // namespace f4m_140fa5700

// @f4 0x140fa57c0
namespace f4m_140fa57c0 {
void FUN_140fcd580();

void FUN_140fa57c0(void)
{
    FUN_140fcd580();
    return;
}
}   // namespace f4m_140fa57c0

// @f4 0x140fa57d0
namespace f4m_140fa57d0 {
void FUN_140fcdaa0();

void FUN_140fa57d0(void)
{
    FUN_140fcdaa0();
    return;
}
}   // namespace f4m_140fa57d0

// @f4 0x140fa57e0
namespace f4m_140fa57e0 {
void FUN_140fcdf10();

void FUN_140fa57e0(void)
{
    FUN_140fcdf10();
    return;
}
}   // namespace f4m_140fa57e0

// @f4 0x140fa57f0
namespace f4m_140fa57f0 {
void FUN_140fcdf70();

void FUN_140fa57f0(void)
{
    FUN_140fcdf70();
    return;
}
}   // namespace f4m_140fa57f0

// @f4 0x140fa5800
namespace f4m_140fa5800 {
void FUN_140fce030();

void FUN_140fa5800(void)
{
    FUN_140fce030();
    return;
}
}   // namespace f4m_140fa5800

// @f4 0x140fa5810
namespace f4m_140fa5810 {
extern "C" float FUN_140fa5860(void* self);
extern "C" void FUN_140fa5a80(void* self, float value);

extern "C" void FUN_140fa5810(void* self, void* param)
{
    float result = FUN_140fa5860(self);
    if (result > 0.0f && param != nullptr) {
        float value = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 0x220);
        value /= result;
        FUN_140fa5a80(param, value);
    }
}
}   // namespace f4m_140fa5810

// @f4 0x140fa5860
namespace f4m_140fa5860 {
extern uint32_t DAT_145ad6c48;
extern void DAT_142be84a0();

void FUN_141b41d40(void*, const char*);
int FUN_142936bcc(void (*func)());

class NiAVObject;
extern BSFixedString DAT_145ad6c40;

class BeamProjectileBase
{
public:
    virtual NiAVObject* GetModel();
};

class BeamProjectile : public BeamProjectileBase
{
protected:
    float FindBeamLength(NiAVObject* obj);
private:
    uint8_t pad08[0x370];
public:
    float fBaseModelLength;
};

struct GetModelVTable {
    char pad[0x460];
    NiAVObject* (*pfnGetModel)(BeamProjectile*);
};

struct BSUtilities {
    static NiAVObject* GetObjectByName(NiAVObject* root, const BSFixedString& name, bool arg3, bool arg4);
};

// src: PC_PDB_2019 0x140fa5860
float BeamProjectile::FindBeamLength(NiAVObject* __formal)
{
    float length = fBaseModelLength;
    if (!(length > 0.0f)) {
        if (!(DAT_145ad6c48 & 1)) {
            DAT_145ad6c48 |= 1;
            FUN_141b41d40(&DAT_145ad6c40, "BeamEnd");
            FUN_142936bcc(DAT_142be84a0);
        }
        GetModelVTable* vt = *(GetModelVTable**)this;
        NiAVObject* model = vt->pfnGetModel(this);
        NiAVObject* beamEnd = BSUtilities::GetObjectByName(model, DAT_145ad6c40, true, true);
        if (beamEnd) {
            length = *(float*)((uint8_t*)beamEnd + 0x64);
            fBaseModelLength = length;
        }
    }
    return length;
}
}   // namespace f4m_140fa5860

// @f4 0x140fa5920
namespace f4m_140fa5920 {
struct NiRTTI {
    const char* name;
    const NiRTTI* baseRTTI;
};

class NiTimeController;

class NiObjectNET : public NiRefObject {
public:
    const char* name;
    NiTimeController* controllers;
};

class NiAVObject : public NiObjectNET {
};

class NiTimeController : public NiRefObject {
public:
    uint16_t flags;
    float frequency;
    float phase;
    float loKeyTime;
    float hiKeyTime;
    float startTime;
    float lastTime;
    float weightedTime;
    float scaledTime;
    NiObjectNET* target;
    NiTimeController* next;
};

struct BSProceduralGeomEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArrayHeapAllocator sinksAlloc;
    BSTArrayBase sinksBase;
    BSTArrayHeapAllocator pendingRegAlloc;
    BSTArrayBase pendingRegBase;
    BSTArrayHeapAllocator pendingUnregAlloc;
    BSTArrayBase pendingUnregBase;
    bool notifying;
};

class BSProceduralLightningController : public NiTimeController {
public:
    BSTEventSource<BSProceduralGeomEvent> eventSource;
};

struct Pad64 {
    uint64_t u0;
    uint64_t u1;
    uint64_t u2;
    uint64_t u3;
    uint64_t u4;
    uint64_t u5;
    uint64_t u6;
    uint64_t u7;
};

class Projectile {
public:
    virtual ~Projectile();

    Pad64 unk08;
    Pad64 unk48;
    Pad64 unk88;
    Pad64 unkc8;
    Pad64 unk108;
    Pad64 unk148;
    Pad64 unk188;
    Pad64 unk1c8;
    Pad64 unk208;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
};

class BeamProjectile : public Projectile, public BSTEventSink<BSProceduralGeomEvent> {
};

extern const NiRTTI DAT_14609bd48;  // BSProceduralLightningController::Ni_RTTI
BSProceduralLightningController* FUN_141b97e00(NiObjectNET* obj, const NiRTTI* rtti);
void FUN_140fa73e0(BSTEventSource<BSProceduralGeomEvent>* source, BSTEventSink<BSProceduralGeomEvent>* sink);

enum BSVisitControl {
    kContinue = 0,
    kStop = 1
};

// Scenegraph visitor that detaches a BeamProjectile event sink from procedural lightning controllers.
struct UnregisterLightningSinkFunctor {
    BeamProjectile* beam;

    BSVisitControl operator()(NiAVObject* obj);
};

// src: reasoned
BSVisitControl UnregisterLightningSinkFunctor::operator()(NiAVObject* obj) {
    BSProceduralLightningController* controller = FUN_141b97e00(obj, &DAT_14609bd48);
    if (controller) {
        FUN_140fa73e0(&controller->eventSource, beam);
    }
    return kContinue;
}
}   // namespace f4m_140fa5920

// @f4 0x140fa5980
namespace f4m_140fa5980 {
// Gamebryo's run-time type information: a class name and the base class's RTTI.  src: modding community
class NiRTTI {
public:
    const NiRTTI* GetBaseRTTI() const { return pBaseRTTI; }

    const char* pcName;           // 0x00
    const NiRTTI* pBaseRTTI;      // 0x08
};

// src: RTTI; only what this function needs
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;                                                // slot 2

    bool IsKindOf(const NiRTTI* apRTTI) const
    {
        const NiRTTI* pRTTI = GetRTTI();
        while (pRTTI) {
            if (pRTTI == apRTTI)
                return true;
            pRTTI = pRTTI->GetBaseRTTI();
        }
        return false;
    }

    static NiObject* DynamicCast(const NiRTTI* apRTTI, NiObject* apObject)
    {
        return apObject && apObject->IsKindOf(apRTTI) ? apObject : 0;
    }
};

extern NiRTTI DAT_145c0bd50;      // NiParticleSystem::ms_RTTI (reasoned)
extern NiRTTI DAT_145c0be30;      // the RTTI of the modifiers whose size is scaled (reasoned)

// A particle modifier with a size factor at 0x7c (reasoned).
class NiPSysModifier : public NiObject {
public:
    char acUnknown10[0x7c - 0x10];
    float fScale;                 // 0x7c
};

// A Gamebryo pointer list node and list.  src: modding community
struct NiTListItem {
    NiTListItem* pNext;           // 0x00
    NiTListItem* pPrev;           // 0x08
    NiPSysModifier* pElement;     // 0x10
};

class BSGeometry : public NiObject {
public:
    char acUnknown10[0x160 - 0x10];
};

class NiParticleSystem : public BSGeometry {
public:
    unsigned int GetModifierCount() const { return uiModifierCount; }

    // Gamebryo's list walk: the element at the position, and the position moves on.
    typedef void* NiTListIterator;

    NiTListIterator GetHeadPos() const { return pModifierHead; }

    static NiPSysModifier* const& GetNext(NiTListIterator& arPos)
    {
        NiPSysModifier* const& rElement = static_cast<NiTListItem*>(arPos)->pElement;
        arPos = static_cast<NiTListItem*>(arPos)->pNext;
        return rElement;
    }

    NiPSysModifier* GetModifierAt(unsigned int auiIndex) const
    {
        if (auiIndex >= uiModifierCount)
            return 0;
        unsigned int i = 0;
        NiTListIterator kPos = GetHeadPos();
        while (kPos) {
            NiPSysModifier* pModifier = GetNext(kPos);
            if (i++ == auiIndex)
                return pModifier;
        }
        return 0;
    }

    char acUnknown160[0x170 - 0x160];
    NiTListItem* pModifierHead;   // 0x170
    NiTListItem* pModifierTail;   // 0x178
    unsigned int uiModifierCount; // 0x180
};

namespace ScaleBeamUtil {
    void ScaleParticleSystem(BSGeometry& arGeometry, float afScale);
}

// Scales the size of a beam's particles.  src: PC_PDB_2019 0x140fa5980
void ScaleBeamUtil::ScaleParticleSystem(BSGeometry& arGeometry, float afScale)
{
    NiParticleSystem* pSystem = static_cast<NiParticleSystem*>(NiObject::DynamicCast(&DAT_145c0bd50, &arGeometry));
    if (pSystem) {
        for (unsigned int i = 0; i < pSystem->GetModifierCount(); ++i) {
            NiPSysModifier* pModifier = static_cast<NiPSysModifier*>(NiObject::DynamicCast(&DAT_145c0be30, pSystem->GetModifierAt(i)));
            if (pModifier)
                pModifier->fScale *= afScale;
        }
    }
}
}   // namespace f4m_140fa5980

// @f4 0x140fa5d10
namespace f4m_140fa5d10 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fa5d10(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa5d10

// @f4 0x140fa5d90
namespace f4m_140fa5d90 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fa5d90(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa5d90

// @f4 0x140fa5e20
namespace f4m_140fa5e20 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140fa5e20(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140fa5e20

// @f4 0x140fa5e40
namespace f4m_140fa5e40 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140fa5e40(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140fa5e40

// @f4 0x140fa5e90
namespace f4m_140fa5e90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fa5e90(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fa5e90

// @f4 0x140fa5ee0
namespace f4m_140fa5ee0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fa5ee0(ManagedObject* const& object)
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
}   // namespace f4m_140fa5ee0

// @f4 0x140fa5fb0
namespace f4m_140fa5fb0 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int FUN_140fa5fb0(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140fa5fb0
