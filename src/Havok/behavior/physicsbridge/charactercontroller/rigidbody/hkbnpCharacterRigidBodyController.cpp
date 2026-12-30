// Functions of Havok/behavior/physicsbridge/charactercontroller/rigidbody/hkbnpCharacterRigidBodyController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "types/hkBinaryReal.h"

// @f4 0x1419c0410  Havok/behavior/physicsbridge/charactercontroller/rigidbody/hkbnpCharacterRigidBodyController.cpp:16
namespace ns_hkbnpCharacterRigidBodyController_ctor {
struct hkbnpCharacterRigidBodyController;
struct hknpCharacterRigidBodyCinfo;
struct Object3;
struct hkMemoryAllocator;

class hknpCharacterRigidBody;
struct hkbnpCharacterRigidBodyController
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    void* m_characterRigidBody; // +0x50
};

struct hknpCharacterRigidBodyCinfo
{
    uint8_t pad0[0x64];
    unsigned char m_additionMode; // +0x64
};

struct Object3
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void* vf1(int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkbnpCharacterRigidBodyController_vftable[];
void hkbnpCharacterController_ctor(void*, void*, void*);
void* hknpCharacterRigidBody_ctor(void*, void*);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkbnpCharacterRigidBodyController_ctor(hkbnpCharacterRigidBodyController* apArg1, void* physicsInterface, hknpCharacterRigidBodyCinfo& characterRigidBodyCinfo)
{
    hkbnpCharacterController_ctor(apArg1, physicsInterface, &characterRigidBodyCinfo);
    apArg1->m0 = hkbnpCharacterRigidBodyController_vftable;
    apArg1->m_characterRigidBody = 0;
    characterRigidBodyCinfo.m_additionMode = 1;
    Object3* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* result3 = result2->m58->vf1(0x80);
    void* value5 = 0;
    if (result3 != 0)
    {
        void* result4 = hknpCharacterRigidBody_ctor(result3, &characterRigidBodyCinfo);
        value5 = result4;
    }
    if (apArg1->m_characterRigidBody != 0 && apArg1->m_characterRigidBody != value5)
    {
        HkRemoveReference(apArg1->m_characterRigidBody);
    }
    apArg1->m_characterRigidBody = value5;
    return apArg1;
}
}   // namespace ns_hkbnpCharacterRigidBodyController_ctor

// @f4 0x1419c04d0  Havok/behavior/physicsbridge/charactercontroller/rigidbody/hkbnpCharacterRigidBodyController.cpp:29
void hkbnpCharacterController_applyVelocityModifiers(void*, hkbContext const&, hkbGeneratorOutput const&,
    hkVector4f const&, hkBinaryReal, float, hkVector4f&);

void hkbnpCharacterRigidBodyController_applyVelocityModifiers(void* self, hkbContext const& ctx,
    hkbGeneratorOutput const& out, hkVector4f const& vec,
    hkBinaryReal br, float n, hkVector4f& result)
{
    hkbnpCharacterController_applyVelocityModifiers(self, ctx, out, vec, br, n, result);
}

// @f4 0x1419c0510  Havok/behavior/physicsbridge/charactercontroller/rigidbody/hkbnpCharacterRigidBodyController.cpp:45
namespace ns_hkbnpCharacterRigidBodyController_integrate {
// src: PC_PDB_2019 0x1419c0510


// Havok's scalar float broadcast over four lanes.
class hkSimdFloat32
{
public:
    __m128 m_real;

    hkSimdFloat32() : m_real(_mm_setzero_ps()) {}
    explicit hkSimdFloat32(float const& x) : m_real(_mm_shuffle_ps(_mm_load_ss(&x), _mm_load_ss(&x), 0)) {}
};


class hknpCharacterRigidBody
{
public:
    void setLinearVelocity(hkVector4f const& newVelocity, hkSimdFloat32 const& timestep, hkBool active);
};


class hkbnpCharacterRigidBodyController
{
public:
    virtual void integrate(hkVector4f const& newVelocity, float timestep);

private:
    char m_base[0x48];
    hkRefPtr<hknpCharacterRigidBody> m_characterRigidBody;
};

void hkbnpCharacterRigidBodyController::integrate(hkVector4f const& newVelocity, float timestep)
{
    hkSimdFloat32 simdTimeStep(timestep);
    m_characterRigidBody->setLinearVelocity(newVelocity, simdTimeStep, hkBool(true));
}
}   // namespace ns_hkbnpCharacterRigidBodyController_integrate

// @f4 0x1419c0550  Havok/behavior/physicsbridge/charactercontroller/rigidbody/hkbnpCharacterRigidBodyController.cpp:56
namespace ns_hkbnpCharacterRigidBodyController_isIntegratedWithPhysics {
// Stand-in declaration of the owning class; only the target function is needed.
class hkbnpCharacterRigidBodyController
{
public:
    virtual bool isIntegratedWithPhysics() const;
};

// src: PC_PDB_2019 0x1419c0550
bool hkbnpCharacterRigidBodyController::isIntegratedWithPhysics() const
{
    return true;
}
}   // namespace ns_hkbnpCharacterRigidBodyController_isIntegratedWithPhysics

// @f4 0x1419c0560  Havok/behavior/physicsbridge/charactercontroller/rigidbody/hkbnpCharacterRigidBodyController.cpp:61
namespace ns_hkbnpCharacterRigidBodyController_getPosition {


struct hknpBodyId { int m_serialAndIndex; };

struct ReadAccessGuard
{
    ReadAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard() throw() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

struct hknpBody
{
    char pad00[0x30];
    hkVector4f m_position;      // 0x30
    char pad40[0x50];
};

class hknpWorld
{
public:
    char pad00[0x20];
    hknpBody* m_bodies;         // 0x20
    char pad28[0x668];
    hknpThreadSafetyCheck m_check;  // 0x690

    const hknpBody& getBody(hknpBodyId id) const
    {
        ReadAccessGuard guard(const_cast<hknpThreadSafetyCheck&>(m_check));
        return m_bodies[id.m_serialAndIndex];
    }
};

class hknpCharacterRigidBody
{
public:
    char pad00[0x10];
    int m_bodyId;               // 0x10
    int pad14;
    hknpWorld* m_world;         // 0x18? see below
};

struct RigidBodyRef
{
    char pad00[0x10];
    hknpBodyId m_bodyId;        // 0x10
    char pad14[0xc];
    hknpWorld* m_world;         // 0x20
};

class hkbnpCharacterController
{
public:
    virtual ~hkbnpCharacterController();
    virtual void v1(); virtual void getClassType(); virtual void deleteThisReferencedObject(); virtual void applyVelocityModifiers(); virtual void integrate(); virtual void isIntegratedWithPhysics();
    char pad08[0x48];
};

class hkbnpCharacterRigidBodyController : public hkbnpCharacterController
{
public:
    virtual void getPosition(hkVector4f& positionOut) const;
    RigidBodyRef* m_characterRigidBody;     // 0x50
    char pad58[8];
};

// src: PC_PDB_2019 0x1419c0560
void hkbnpCharacterRigidBodyController::getPosition(hkVector4f& positionOut) const
{
    const hknpBody& body = m_characterRigidBody->m_world->getBody(m_characterRigidBody->m_bodyId);
    positionOut = body.m_position;
}
}   // namespace ns_hkbnpCharacterRigidBodyController_getPosition

// @f4 0x1419c05d0  Havok/behavior/physicsbridge/charactercontroller/rigidbody/hkbnpCharacterRigidBodyController.cpp:66
namespace ns_hkbnpCharacterRigidBodyController_setPosition {
struct hkbnpCharacterRigidBodyController;

class hknpCharacterRigidBody;
struct hkbnpCharacterRigidBodyController
{
    uint8_t pad0[0x50];
    hknpCharacterRigidBody* m_characterRigidBody; // +0x50
};

void hknpCharacterRigidBody_setPosition(void*);

void hkbnpCharacterRigidBodyController_setPosition(hkbnpCharacterRigidBodyController* apArg1)
{
    hknpCharacterRigidBody_setPosition(apArg1->m_characterRigidBody);
}
}   // namespace ns_hkbnpCharacterRigidBodyController_setPosition

// @f4 0x1419c05e0  Havok/behavior/physicsbridge/charactercontroller/rigidbody/hkbnpCharacterRigidBodyController.cpp:72
namespace ns_hkbnpCharacterRigidBodyController_getLinearVelocity {
struct hkbnpCharacterRigidBodyController;
struct hknpCharacterRigidBody;
struct hknpWorld;
struct Object4;
struct Object5;
struct hkVector4f;

struct hkbnpCharacterRigidBodyController
{
    int8_t pad0[0x50];
    hknpCharacterRigidBody* m50; // +0x50
};

struct hknpCharacterRigidBody
{
    uint8_t pad0[0x10];
    int m_bodyId; // +0x10
    uint8_t pad14[0xc];
    hknpWorld* m20; // +0x20
};

class hknpMotion;
struct hknpWorld
{
    char pad0[0x20];
    void* __restrict m20; // +0x20
    bool pad28[0xb8];
    hknpMotion* m_motionManager_m_motions_m_data; // +0xe0
    uint8_t pade8[0x5a8];
    unsigned char m690; // +0x690
};

struct Object4
{
    uint8_t pad0[0x68];
    int m68; // +0x68
};

struct Object5
{
    uint8_t pad0[0x40];
    __m128 m40; // +0x40
};

struct hkVector4f
{
    __m128 m0; // +0x0
};


void hknpThreadSafetyCheck_acquireReadAccess(void*) throw();
void hknpThreadSafetyCheck_releaseReadAccess(void*);

__m128 hkbnpCharacterRigidBodyController_getLinearVelocity(const hkbnpCharacterRigidBodyController* apArg1, hkVector4f& linearVelocityOut)
{
    hknpWorld* value2;
    value2 = apArg1->m50->m20;
    hknpCharacterRigidBody* value;
    value = (&apArg1->m50)[0];
    auto t2 = apArg1->m50->m_bodyId;
    hknpThreadSafetyCheck_acquireReadAccess(&apArg1->m50->m20->m690);
    __int64 value3;
    value3 = (__int64)t2;
    Object4* value4;
    auto t3 = (uint8_t*)value2->m20;
    value4 = (Object4*)(t3 + (144 * value3));
    hknpThreadSafetyCheck_releaseReadAccess(&value2->m690);
    hknpWorld* value5 = (&value->m20)[0];
    auto t1 = value4->m68;
    hknpThreadSafetyCheck_acquireReadAccess(&value->m20->m690);
    Object5* value7 = (Object5*)(((uint8_t*)value5->m_motionManager_m_motions_m_data) + (((__int64)t1) << 7));
    hknpThreadSafetyCheck_releaseReadAccess(&value5->m690);
    __m128 hoist0 = value7->m40;
    (&linearVelocityOut.m0)[0] = hoist0;
    return hoist0;
}
}   // namespace ns_hkbnpCharacterRigidBodyController_getLinearVelocity

// @f4 0x1419c0690  Havok/behavior/physicsbridge/charactercontroller/rigidbody/hkbnpCharacterRigidBodyController.cpp:78
extern float real_3f800000;

struct SubObject0600
{
    uint8_t unk00;
    uint8_t enabled;
    uint16_t unk02;
    uint32_t unk04;
    uint64_t unk08;
};

struct Params0600
{
    uint32_t unk00;
    uint32_t unk04;
    float scale;
    float invScale;
};

struct VirtualTarget0600
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28(Params0600* params, SubObject0600* sub) = 0;
};

struct Context0600
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    SubObject0600 sub20;
    __m128 vector30;
    uint64_t unk40;
    uint64_t unk48;
    VirtualTarget0600* target50;
};

bool hkbnpCharacterRigidBodyController_checkSupport(Context0600* context, uint32_t unused, float scale, __m128* output)
{
    VirtualTarget0600* target = context->target50;
    Params0600 params;
    params.scale = scale;
    params.invScale = real_3f800000 / scale;
    target->unk28(&params, &context->sub20);

    bool enabled = context->sub20.enabled != 0;
    if (enabled)
        *output = context->vector30;
    return enabled;
}

// @f4 0x1419c06f0  Havok/behavior/physicsbridge/charactercontroller/rigidbody/hkbnpCharacterRigidBodyController.cpp:102
namespace ns_hkbnpCharacterRigidBodyController_getWorld {
struct hkbnpCharacterRigidBodyController;
struct hknpCharacterRigidBody;

struct hkbnpCharacterRigidBodyController
{
    uint8_t pad0[0x50];
    hknpCharacterRigidBody* m_characterRigidBody; // +0x50
};

class hknpWorld;
struct hknpCharacterRigidBody
{
    uint8_t pad0[0x20];
    hknpWorld* m_world; // +0x20
};


hknpWorld* hkbnpCharacterRigidBodyController_getWorld(const hkbnpCharacterRigidBodyController* apArg1)
{
    return apArg1->m_characterRigidBody->m_world;
}
}   // namespace ns_hkbnpCharacterRigidBodyController_getWorld

// @f4 0x1419c0700  Havok/behavior/physicsbridge/charactercontroller/rigidbody/hkbnpCharacterRigidBodyController.cpp:97
namespace ns_hkbnpCharacterRigidBodyController_getBodyId {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x50];
    Object2* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

struct Object3
{
    int m0; // +0x0
};


void* hkbnpCharacterRigidBodyController_getBodyId(Object* apArg1, Object3* apArg2)
{
    apArg2->m0 = apArg1->m50->m10;
    return apArg2;
}
}   // namespace ns_hkbnpCharacterRigidBodyController_getBodyId

// @f4 0x1419c0710  Havok/common/base/types/hkrefptr.inl:11
namespace ns_hkRefPtr_hknpCharacterRigidBody_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* hkRefPtr_hknpCharacterRigidBody_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_hkRefPtr_hknpCharacterRigidBody_ctor

// @f4 0x1419c0720  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpCharacterRigidBody_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hknpCharacterRigidBody_dtor

// @f4 0x1419c0780
namespace ns_hkbnpCharacterRigidBodyController_dtor {
struct hkbnpCharacterRigidBodyController;

class hknpCharacterRigidBody;
struct hkbnpCharacterRigidBodyController
{
    uint8_t pad0[0x50];
    hknpCharacterRigidBody* m_characterRigidBody; // +0x50
};

void hkbnpCharacterController_dtor(void*);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkbnpCharacterRigidBodyController_dtor(hkbnpCharacterRigidBodyController* apArg1)
{
    if (apArg1->m_characterRigidBody != 0)
    {
        HkRemoveReference(apArg1->m_characterRigidBody);
    }
    apArg1->m_characterRigidBody = 0;
    hkbnpCharacterController_dtor(apArg1);
}
}   // namespace ns_hkbnpCharacterRigidBodyController_dtor

// @f4 0x1419c07e0  Havok/physics/physics/extensions/charactercontrol/rigidbody/hknpCharacterRigidBody.h:90
namespace ns_hknpCharacterRigidBody_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hknpCharacterRigidBody_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hknpCharacterRigidBody_operator_new

// @f4 0x1419c0810  Havok/behavior/physicsbridge/charactercontroller/rigidbody/hkbnpCharacterRigidBodyController.h:20
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbnpCharacterRigidBodyController_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1419c0880
namespace ns_hkbnpCharacterRigidBodyController_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1419c0880
// hkbnpCharacterRigidBodyController::`scalar deleting destructor'(unsigned int)
//
// Deletes the controller: releases the character rigid body it holds, runs the base destructor and,
// when the low bit of the flags asks for it, gives the object's memory back to the heap allocator of
// the threading memory router.

// Havok's memory router keeps its heap allocator in a thread-local router.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot index



// A Havok object that carries a 16-bit reference count under its memory size.
// The dword at +8 packs both halves: the count is the low half.
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual const void* getClassType() const;   // +0x08
    virtual int getReferenceCount() const;      // +0x10
    virtual void deleteThis();                  // +0x18

    union
    {
        uint32_t m_referenceCountWord;          // +0x08
        struct
        {
            uint16_t m_referenceCount;          // low half: the count
            uint16_t m_memSizeAndFlags;         // high half: zero for objects that are not counted
        };
    };

    char m_routerPad[0x44];
};

// The rigid body the controller drives; releasing the reference asks the object to delete itself.
class hknpCharacterRigidBody
{
public:
    virtual ~hknpCharacterRigidBody();
    virtual const void* getClassType() const;   // +0x08
    virtual int getReferenceCount() const;      // +0x10
    virtual void deleteThis();                  // +0x18

    union
    {
        uint32_t m_referenceCountWord;          // +0x08
        struct
        {
            uint16_t m_referenceCount;          // low half: the count
            uint16_t m_memSizeAndFlags;         // high half: zero for objects that are not counted
        };
    };
};

template <class T>
class hkRefPtr
{
public:
    T* m_pntr;
};

class hkbnpCharacterController : public hkReferencedObject
{
public:
    virtual ~hkbnpCharacterController();
};

// src: PC_PDB_2019 (hkbnpCharacterController plus the character rigid body reference; 96 bytes)
class hkbnpCharacterRigidBodyController : public hkbnpCharacterController
{
    friend void* hkbnpCharacterRigidBodyController_scalar_deleting_dtor(hkbnpCharacterRigidBodyController* self, unsigned int flags);

public:
    hkRefPtr<hknpCharacterRigidBody> m_characterRigidBody;   // +0x50
    char m_tailPad[8];
};

void* hkbnpCharacterRigidBodyController_scalar_deleting_dtor(hkbnpCharacterRigidBodyController* self, unsigned int flags)
{
    hknpCharacterRigidBody* body = self->m_characterRigidBody.m_pntr;
    if (body != 0 && body->m_memSizeAndFlags != 0)
    {
        uint32_t oldValue;
        uint32_t newValue;
        do
        {
            oldValue = body->m_referenceCountWord;
            newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
        }
        while (_InterlockedCompareExchange((long*)&body->m_referenceCountWord,
                                           (long)newValue, (long)oldValue) != (long)oldValue);
        if ((newValue & 0xFFFF) == 0)
            body->deleteThis();
    }
    self->m_characterRigidBody.m_pntr = 0;
    self->hkbnpCharacterController::~hkbnpCharacterController();
    if (flags & 1)
    {
        unsigned int numBytes = sizeof(hkbnpCharacterRigidBodyController);
        unsigned short recorded = self->m_memSizeAndFlags;
        if (recorded != 0xFFFF)
            numBytes = recorded;
        hkMemoryRouter::getInstance().heap().blockFree(self, numBytes);
    }
    return self;
}
}   // namespace ns_hkbnpCharacterRigidBodyController_scalar_deleting_dtor

// @f4 0x1419c0940  Havok/physics/physics/extensions/charactercontrol/rigidbody/hknpCharacterRigidBody.inl:20
namespace ns_hknpCharacterRigidBody_getLinearVelocity {

struct hknpBodyId
{
	int m_serialAndIndex;   // 00
	int value() const { return m_serialAndIndex; }
};

struct hknpMotionId
{
	int m_value;   // 00
	int value() const { return m_value; }
};

class hknpReadAccessScope
{
	public:
		hknpReadAccessScope( hknpThreadSafetyCheck& arCheck ) : m_check( arCheck ) { m_check.acquireReadAccess(); }
		~hknpReadAccessScope() { m_check.releaseReadAccess(); }

		hknpThreadSafetyCheck& m_check;
};

class hknpBody
{
	public:
		uint8_t unk00[0x68];         // 00
		hknpMotionId m_motionId;     // 68
		uint8_t unk6c[0x24];         // 6c
};


class hknpWorld
{
	public:
		const hknpBody& getBody( hknpBodyId aId ) const
		{
			hknpReadAccessScope scope( m_threadSafetyCheck );
			return m_bodies[aId.value()];
		}
		const hknpMotion& getMotion( hknpMotionId aId ) const
		{
			hknpReadAccessScope scope( m_threadSafetyCheck );
			return m_motions[aId.value()];
		}

		uint8_t unk000[0x20];                            // 000
		hknpBody* m_bodies;                              // 020
		uint8_t unk028[0xb8];                            // 028
		hknpMotion* m_motions;                           // 0e0
		uint8_t unk0e8[0x5a8];                           // 0e8
		mutable hknpThreadSafetyCheck m_threadSafetyCheck; // 690
};

class hknpShape;
class hknpCharacterRigidBody
{
	public:
		const hkVector4f& getLinearVelocity() const;

		void* vtable;               // 00
		uint8_t unk08[0x8];         // 08
		hknpBodyId m_bodyId;        // 10
		uint8_t unk14[0x4];         // 14
		const hknpShape* m_shape;        // 18
		hknpWorld* m_world;         // 20
};

// src: PC_PDB_2019 0x1419c0940
// Q14: hknpReadAccessScope is a guard shaped to reproduce the read-access acquire/release pair around each body/motion lookup.
const hkVector4f& hknpCharacterRigidBody::getLinearVelocity() const
{
	return m_world->getMotion( m_world->getBody( m_bodyId ).m_motionId ).m_linearVelocity;
}
}   // namespace ns_hknpCharacterRigidBody_getLinearVelocity

// @f4 0x1419c09d0  Havok/physics/physics/extensions/charactercontrol/rigidbody/hknpCharacterRigidBody.inl:31
namespace ns_hknpCharacterRigidBody_getPosition {
struct hknpCharacterRigidBody;
struct hknpWorld;
struct Object3;

struct hknpCharacterRigidBody
{
    uint8_t pad0[0x10];
    int m_bodyId; // +0x10
    uint8_t pad14[0xc];
    hknpWorld* m20; // +0x20
    void* getPosition();
};

class hknpBody;
struct hknpWorld
{
    uint8_t pad0[0x20];
    hknpBody* m20; // +0x20
    uint8_t pad28[0x668];
    unsigned char m690; // +0x690
};

struct Object3
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void hknpThreadSafetyCheck_acquireReadAccess(void*);
void hknpThreadSafetyCheck_releaseReadAccess(void*);

void* hknpCharacterRigidBody::getPosition()
{
    hknpWorld* value = m20;
    __int64 value2 = (__int64)m_bodyId;
    hknpThreadSafetyCheck_acquireReadAccess(&m20->m690);
    Object3* value3 = (Object3*)((uint8_t*)value->m20 + (value2 * 144));
    hknpThreadSafetyCheck_releaseReadAccess(&value->m690);
    return &value3->m30;
}
}   // namespace ns_hknpCharacterRigidBody_getPosition

// @f4 0x1419c0a20  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hknpCharacterRigidBody_setAndDontIncrementRefCount {

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x1419c0a20
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hknpCharacterRigidBody_setAndDontIncrementRefCount
