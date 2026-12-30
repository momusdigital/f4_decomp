// Functions of bshavok/bhkNPCollisionObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "hknpCollisionTypes.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "shared/NiTFlags.h"
#include "types/hknpPhysicsSystem.h"
#include "types/bhkNPCollisionObjectBase.h"
#include "types/NiCollisionObject.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/bhkPhysicsSystem.h"

// @f4 0x141d7f260  bshavok/bhkNPCollisionObject.cpp:1078
class bhkNPCollisionObject;

bhkNPCollisionObject* bhkNPCollisionObject_IsbhkNPCollisionObject(bhkNPCollisionObject* self)
{
    return self;
}

// @f4 0x141d7f270  bshavok/bhkNPCollisionObject.cpp:632
struct Obj {
    char m_pad_0x0[0x88];
    void* m_value;
};

void* bhkNPCollisionObject_Getbhk_hknpBody(Obj* self) { return self->m_value; }

// @f4 0x141d7f280  bshavok/bhkNPCollisionObject.cpp:648
namespace ns_bhkNPCollisionObject_Getbhk_hknpBSWorld {
class bhkNPCollisionObject;
struct hknpBodyId { unsigned int value; };
struct ReadAccess { hknpThreadSafetyCheck& check; ReadAccess(hknpThreadSafetyCheck& c):check(c){check.acquireReadAccess();} ~ReadAccess(){check.releaseReadAccess();} };
struct hknpBody {  unsigned __int64 field00; unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; bhkNPCollisionObject* userData; };
class hknpWorld { public:  unsigned __int64 field00; unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; hknpBody* bodies;  unsigned __int64 field028; unsigned __int64 field030; unsigned __int64 field038; unsigned __int64 field040; unsigned __int64 field048; unsigned __int64 field050; unsigned __int64 field058; unsigned __int64 field060; unsigned __int64 field068; unsigned __int64 field070; unsigned __int64 field078; unsigned __int64 field080; unsigned __int64 field088; unsigned __int64 field090; unsigned __int64 field098; unsigned __int64 field0a0; unsigned __int64 field0a8; unsigned __int64 field0b0; unsigned __int64 field0b8; unsigned __int64 field0c0; unsigned __int64 field0c8; unsigned __int64 field0d0; unsigned __int64 field0d8; unsigned __int64 field0e0; unsigned __int64 field0e8; unsigned __int64 field0f0; unsigned __int64 field0f8; unsigned __int64 field100; unsigned __int64 field108; unsigned __int64 field110; unsigned __int64 field118; unsigned __int64 field120; unsigned __int64 field128; unsigned __int64 field130; unsigned __int64 field138; unsigned __int64 field140; unsigned __int64 field148; unsigned __int64 field150; unsigned __int64 field158; unsigned __int64 field160; unsigned __int64 field168; unsigned __int64 field170; unsigned __int64 field178; unsigned __int64 field180; unsigned __int64 field188; unsigned __int64 field190; unsigned __int64 field198; unsigned __int64 field1a0; unsigned __int64 field1a8; unsigned __int64 field1b0; unsigned __int64 field1b8; unsigned __int64 field1c0; unsigned __int64 field1c8; unsigned __int64 field1d0; unsigned __int64 field1d8; unsigned __int64 field1e0; unsigned __int64 field1e8; unsigned __int64 field1f0; unsigned __int64 field1f8; unsigned __int64 field200; unsigned __int64 field208; unsigned __int64 field210; unsigned __int64 field218; unsigned __int64 field220; unsigned __int64 field228; unsigned __int64 field230; unsigned __int64 field238; unsigned __int64 field240; unsigned __int64 field248; unsigned __int64 field250; unsigned __int64 field258; unsigned __int64 field260; unsigned __int64 field268; unsigned __int64 field270; unsigned __int64 field278; unsigned __int64 field280; unsigned __int64 field288; unsigned __int64 field290; unsigned __int64 field298; unsigned __int64 field2a0; unsigned __int64 field2a8; unsigned __int64 field2b0; unsigned __int64 field2b8; unsigned __int64 field2c0; unsigned __int64 field2c8; unsigned __int64 field2d0; unsigned __int64 field2d8; unsigned __int64 field2e0; unsigned __int64 field2e8; unsigned __int64 field2f0; unsigned __int64 field2f8; unsigned __int64 field300; unsigned __int64 field308; unsigned __int64 field310; unsigned __int64 field318; unsigned __int64 field320; unsigned __int64 field328; unsigned __int64 field330; unsigned __int64 field338; unsigned __int64 field340; unsigned __int64 field348; unsigned __int64 field350; unsigned __int64 field358; unsigned __int64 field360; unsigned __int64 field368; unsigned __int64 field370; unsigned __int64 field378; unsigned __int64 field380; unsigned __int64 field388; unsigned __int64 field390; unsigned __int64 field398; unsigned __int64 field3a0; unsigned __int64 field3a8; unsigned __int64 field3b0; unsigned __int64 field3b8; unsigned __int64 field3c0; unsigned __int64 field3c8; unsigned __int64 field3d0; unsigned __int64 field3d8; unsigned __int64 field3e0; unsigned __int64 field3e8; unsigned __int64 field3f0; unsigned __int64 field3f8; unsigned __int64 field400; unsigned __int64 field408; unsigned __int64 field410; unsigned __int64 field418; unsigned __int64 field420; unsigned __int64 field428; unsigned __int64 field430; unsigned __int64 field438; unsigned __int64 field440; unsigned __int64 field448; unsigned __int64 field450; unsigned __int64 field458; unsigned __int64 field460; unsigned __int64 field468; unsigned __int64 field470; unsigned __int64 field478; unsigned __int64 field480; unsigned __int64 field488; unsigned __int64 field490; unsigned __int64 field498; unsigned __int64 field4a0; unsigned __int64 field4a8; unsigned __int64 field4b0; unsigned __int64 field4b8; unsigned __int64 field4c0; unsigned __int64 field4c8; unsigned __int64 field4d0; unsigned __int64 field4d8; unsigned __int64 field4e0; unsigned __int64 field4e8; unsigned __int64 field4f0; unsigned __int64 field4f8; unsigned __int64 field500; unsigned __int64 field508; unsigned __int64 field510; unsigned __int64 field518; unsigned __int64 field520; unsigned __int64 field528; unsigned __int64 field530; unsigned __int64 field538; unsigned __int64 field540; unsigned __int64 field548; unsigned __int64 field550; unsigned __int64 field558; unsigned __int64 field560; unsigned __int64 field568; unsigned __int64 field570; unsigned __int64 field578; unsigned __int64 field580; unsigned __int64 field588; unsigned __int64 field590; unsigned __int64 field598; unsigned __int64 field5a0; unsigned __int64 field5a8; unsigned __int64 field5b0; unsigned __int64 field5b8; unsigned __int64 field5c0; unsigned __int64 field5c8; unsigned __int64 field5d0; unsigned __int64 field5d8; unsigned __int64 field5e0; unsigned __int64 field5e8; unsigned __int64 field5f0; unsigned __int64 field5f8; unsigned __int64 field600; unsigned __int64 field608; unsigned __int64 field610; unsigned __int64 field618; unsigned __int64 field620; unsigned __int64 field628; unsigned __int64 field630; unsigned __int64 field638; unsigned __int64 field640; unsigned __int64 field648; unsigned __int64 field650; unsigned __int64 field658; unsigned __int64 field660; unsigned __int64 field668; unsigned __int64 field670; unsigned __int64 field678; unsigned __int64 field680; unsigned __int64 field688; mutable hknpThreadSafetyCheck threadSafety; const hknpBody& getBody(hknpBodyId id) const { ReadAccess access(threadSafety); return bodies[static_cast<int>(id.value)]; } };
class hknpBSWorld:public hknpWorld {};
class bhkNPCollisionObject { public: static bhkNPCollisionObject* Getbhk(const hknpBSWorld* apWorld,const hknpBodyId& aBodyId); };
// src: PC_PDB_2019 0x141d7f280
bhkNPCollisionObject* bhkNPCollisionObject::Getbhk(const hknpBSWorld* apWorld,const hknpBodyId& aBodyId) {
 if(!apWorld || aBodyId.value==0x7fffffff) return 0; return apWorld->getBody(aBodyId).userData;
}
}   // namespace ns_bhkNPCollisionObject_Getbhk_hknpBSWorld

// @f4 0x141d7f2f0  bshavok/bhkNPCollisionObject.cpp:640
namespace ns_bhkNPCollisionObject_Getbhk_bhkWorld {
struct hknpThreadSafetyCheck;

void hknpThreadSafetyCheck_acquireReadAccess(hknpThreadSafetyCheck* lock) throw();
void hknpThreadSafetyCheck_releaseReadAccess(hknpThreadSafetyCheck* lock) throw();

// Holds the lock for the lifetime of the object.
struct EntryLocker
{
    hknpThreadSafetyCheck* lock;

    explicit EntryLocker(hknpThreadSafetyCheck* held) : lock(held) { hknpThreadSafetyCheck_acquireReadAccess(lock); }
    ~EntryLocker() { hknpThreadSafetyCheck_releaseReadAccess(lock); }
};

// One 0x90-byte entry; only its value at 0x88 is read here.
struct hknpBody
{
    uint8_t pad00[0x88];
    void* m_userData;  // 0x88
};

struct hknpThreadSafetyCheck
{
    uint8_t lockData[0x8];
};

// Entry table guarded by its lock at 0x690.
struct hknpBSWorld
{
    uint8_t pad000[0x20];
    hknpBody* m_bodyManager_m_bodies_m_data;  // 0x20
    uint8_t pad028[0x668];
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

struct bhkWorld
{
    uint8_t pad00[0x60];
    hknpBSWorld* spWorldNP;  // 0x60
};

// Returns the value of the entry the handle names, or null for a missing owner, table or invalid handle.
void* bhkNPCollisionObject_Getbhk_bhkWorld(const bhkWorld* apWorld, const int* aBodyId)
{
    if (apWorld)
    {
        hknpBSWorld* table = apWorld->spWorldNP;
        if (table)
        {
            int index = *aBodyId;
            if (index != 0x7fffffff)
            {
                hknpBody* entry;
                {
                    EntryLocker locker(&table->m_threadSafetyCheck);
                    entry = &table->m_bodyManager_m_bodies_m_data[index];
                }
                return entry->m_userData;
            }
        }
    }
    return 0;
}
}   // namespace ns_bhkNPCollisionObject_Getbhk_bhkWorld

// @f4 0x141d7f370  bshavok/bhkNPCollisionObject.cpp:655
struct bhkNPCollisionObject_GetbhkNPCollisionObject_Object
{
    uint8_t unk00[0x100];
    void* unk_100;
};

struct bhkNPCollisionObject_GetbhkNPCollisionObject_Target
{
    void* vtable;
    uint8_t unk08[0xc8];
    void* func;
};

extern "C" void* bhkNPCollisionObject_GetbhkNPCollisionObject(bhkNPCollisionObject_GetbhkNPCollisionObject_Object* self)
{
    if (self != nullptr)
    {
        void* target = self->unk_100;
        if (target != nullptr)
        {
            bhkNPCollisionObject_GetbhkNPCollisionObject_Target* targetObj = (bhkNPCollisionObject_GetbhkNPCollisionObject_Target*)target;
            void** vtable = (void**)targetObj->vtable;
            typedef void* (*VFn)(void*);
            return ((VFn*)vtable)[0xc8 / 8](targetObj);
        }
    }

    return 0;
}

// @f4 0x141d7f3a0  bshavok/bhkNPCollisionObject.cpp:600
namespace ns_bhkNPCollisionObject_CreateInstance {
struct __declspec(align(16)) Transform { __m128 r0; __m128 r1; __m128 r2; union { __m128 r3; __m128i r3i; }; };

struct NiAVObject { char pad[0x70]; __m128 r0; __m128 r1; __m128 r2; __m128 r3; };
struct hknpBody { char pad[0x88]; void* owner; };

extern __declspec(align(16)) const __m128 DirectX_g_XMMask3;
extern __declspec(align(16)) const __m128 vBS2HkScaleSC_bhkNPCollisionObject;
extern __declspec(align(16)) const __m128i DirectX_g_XMIdentityR3;
extern __declspec(align(16)) const __m128 g_vectorfConstants_29_m128_f32_0;
extern __declspec(align(16)) const __m128 g_vectorfConstants_30_m128_f32_0;
extern __declspec(align(16)) const __m128 g_vectorfConstants_31_m128_f32_0;

void hkRotationf_renormalize(Transform* t);
bool bhkPhysicsSystem_HasInstanceInWorld(void* p);
void bhkPhysicsSystem_CreateInstance(void* p, void* arg, const Transform* t);
hknpBody* bhkNPCollisionObject_AccessBody(void* self);

class bhkNPCollisionObject
{
public:
    char pad00[0x10];
    NiAVObject* m_pkSceneObject;   // 0x10
    void* handle;           // 0x18 (unused)
    bhkPhysicsSystem* spSystem;            // 0x20
    void bhkNPCollisionObject_CreateInstance(void* arg);
};

void bhkNPCollisionObject::bhkNPCollisionObject_CreateInstance(void* arWorld)
{
    if (spSystem) {
        if (!bhkPhysicsSystem_HasInstanceInWorld(spSystem)) {
            Transform initTransf;
            NiAVObject* b = m_pkSceneObject;
            if (b) {
                initTransf.r0 = _mm_and_ps(b->r0, DirectX_g_XMMask3);
                initTransf.r1 = _mm_and_ps(b->r1, DirectX_g_XMMask3);
                initTransf.r2 = _mm_and_ps(b->r2, DirectX_g_XMMask3);
                initTransf.r3i = _mm_or_si128(_mm_castps_si128(_mm_mul_ps(b->r3, vBS2HkScaleSC_bhkNPCollisionObject)), DirectX_g_XMIdentityR3);
                hkRotationf_renormalize(&initTransf);
            } else {
                initTransf.r0 = g_vectorfConstants_29_m128_f32_0;
                initTransf.r1 = g_vectorfConstants_30_m128_f32_0;
                initTransf.r2 = g_vectorfConstants_31_m128_f32_0;
                initTransf.r3 = _mm_setzero_ps();
            }
            bhkPhysicsSystem_CreateInstance(spSystem, arWorld, &initTransf);
        }
        bhkNPCollisionObject_AccessBody(this)->owner = this;
    }
}
}   // namespace ns_bhkNPCollisionObject_CreateInstance

// @f4 0x141d7f490  bshavok/bhkNPCollisionObject.cpp:49
// Does nothing (an empty override or callback).
void bhkNPCollisionObject_hktoNiTransform()
{
}

// @f4 0x141d7f4a0  bshavok/bhkNPCollisionObject.cpp:50
// Does nothing (an empty override or callback).
void bhkNPCollisionObject_NitohkTransform()
{
}

// @f4 0x141d7f4b0  bshavok/bhkNPCollisionObject.cpp:51
// Does nothing (an empty override or callback).
void bhkNPCollisionObject_ClearVelocities()
{
}

// @f4 0x141d7f4c0  bshavok/bhkNPCollisionObject.cpp:492
namespace ns_bhkNPCollisionObject_AddToWorld {
// src: PDB 1.10.155 bhkNPCollisionObject::AddToWorld

struct bhkPhysicsSystem {
    char pad[0x18];
    hknpPhysicsSystem* spSystemInstance;
};

struct hknpBSWorld;

struct bhkWorld {
    char pad[0x60];
    hknpBSWorld* spWorldNP;
};


struct hkRotationf {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct __declspec(align(16)) hkTransformf {
    hkRotationf m_rotation;
    hkVector4f m_translation;
};



struct hknpBSWorld {
    char pad0[0x20];
    hknpBody* m_bodies;
    char pad1[0x690 - 0x28];
    char m_threadSafetyCheck;
};

struct bhkNPCollisionObject {
    void** __vftable;
    char pad_08[8];
    __m128* m_pkSceneObject;
    char pad_18[8];
    bhkPhysicsSystem* spSystem;
    uint32_t uiSystemBodyIdx;

    void AddToWorld(bhkWorld& arWorld);
};

extern const __m128i DirectX_g_XMIdentityR3;
extern const __m128 DirectX_g_XMMask3;
extern const __m128 g_vectorfConstants_29_m128_f32_0;
extern const __m128 g_vectorfConstants_30_m128_f32_0;
extern const __m128 g_vectorfConstants_31_m128_f32_0;
extern const __m128 vBS2HkScaleSC_bhkNPCollisionObject;

bool bhkWorld_IsBodyAdded(bhkWorld* world, uint32_t bodyId);
void hknpThreadSafetyCheck_acquireWriteAccess(void* threadSafetyCheck);
void hknpThreadSafetyCheck_releaseWriteAccess(void* threadSafetyCheck);
void bhkPhysicsSystem_GetBodyId(bhkPhysicsSystem* system, hknpBodyId* bodyId, uint32_t bodyIdx);
void* bhkPhysicsSystem_getWorld(bhkPhysicsSystem* system);
void bhkPhysicsSystem_AddToWorld(bhkPhysicsSystem* system);
void bhkPhysicsSystem_ChangeWorld(bhkPhysicsSystem* system, bhkWorld* world, hkTransformf* transform);

void bhkNPCollisionObject::AddToWorld(bhkWorld& arWorld) {
    bhkPhysicsSystem* system = this->spSystem;
    hknpBSWorld* worldNP = arWorld.spWorldNP;

    if (system != nullptr && this->uiSystemBodyIdx != 0xFFFFFFFF) {
        if (system->spSystemInstance == nullptr) {
            ((void (__fastcall *)(bhkNPCollisionObject*))this->__vftable[45])(this);
        }
        if (bhkPhysicsSystem_getWorld(this->spSystem) != nullptr &&
            bhkPhysicsSystem_getWorld(this->spSystem) != worldNP) {
            hkTransformf initTransf;
            __m128* sceneObj = this->m_pkSceneObject;
            if (sceneObj != nullptr) {
                initTransf.m_rotation.m_col0.m_quad = _mm_and_ps(sceneObj[7], DirectX_g_XMMask3);
                initTransf.m_rotation.m_col1.m_quad = _mm_and_ps(sceneObj[8], DirectX_g_XMMask3);
                initTransf.m_rotation.m_col2.m_quad = _mm_and_ps(sceneObj[9], DirectX_g_XMMask3);
                _mm_store_si128((__m128i*)&initTransf.m_translation, _mm_or_si128(
                    _mm_castps_si128(_mm_mul_ps(sceneObj[10], vBS2HkScaleSC_bhkNPCollisionObject)),
                    DirectX_g_XMIdentityR3));
            } else {
                initTransf.m_rotation.m_col0.m_quad = g_vectorfConstants_29_m128_f32_0;
                initTransf.m_rotation.m_col1.m_quad = g_vectorfConstants_30_m128_f32_0;
                initTransf.m_rotation.m_col2.m_quad = g_vectorfConstants_31_m128_f32_0;
                initTransf.m_translation.m_quad = _mm_setzero_ps();
            }
            bhkPhysicsSystem_ChangeWorld(this->spSystem, &arWorld, &initTransf);
        }
        if (worldNP != nullptr) {
            hknpBodyId bodyId;
            bhkPhysicsSystem_GetBodyId(this->spSystem, &bodyId, this->uiSystemBodyIdx);
            if (!bhkWorld_IsBodyAdded(&arWorld, bodyId.m_value)) {
                bhkPhysicsSystem_AddToWorld(this->spSystem);
            }
            int64_t bodyIdx = (int32_t)bodyId.m_value;
            hknpThreadSafetyCheck_acquireWriteAccess(&worldNP->m_threadSafetyCheck);
            hknpBody* body = &worldNP->m_bodies[bodyIdx];
            hknpThreadSafetyCheck_releaseWriteAccess(&worldNP->m_threadSafetyCheck);
            body->m_userData = (uint64_t)this;
        }
    }
}
}   // namespace ns_bhkNPCollisionObject_AddToWorld

// @f4 0x141d7f640  bshavok/bhkNPCollisionObject.cpp:524
namespace ns_bhkNPCollisionObject_RemoveFromWorld {
struct Part;
void bhkPhysicsSystem_RemoveFromWorld(Part* part);

// An object with an optional part at +0x20.  src: reasoned name
struct bhkNPCollisionObject {
    char unknown000[0x20];
    Part* spSystem;

    void bhkNPCollisionObject_RemoveFromWorld();
};

// Hands the part on when there is one.
void bhkNPCollisionObject::bhkNPCollisionObject_RemoveFromWorld()
{
    if (spSystem)
        bhkPhysicsSystem_RemoveFromWorld(spSystem);
}
}   // namespace ns_bhkNPCollisionObject_RemoveFromWorld

// @f4 0x141d7f660  bshavok/bhkNPCollisionObject.cpp:532
namespace ns_bhkNPCollisionObject_GetBody {
// src: PC_PDB_2019 0x141d7f660 (bhkNPCollisionObject::GetBody, BSHavok/bhkNPCollisionObject.cpp)
// The physics body of a collision object: its system's body id, looked up in the world's body array under the
// world's read access check; null without a world or with an invalid id.

// src: PC_PDB_2019 (hknpBodyId)
struct hknpBodyId
{
    enum { INVALID_VALUE = 0x7fffffff };

    hknpBodyId() {}
    explicit hknpBodyId(uint32_t aValue) : m_serialAndIndex(aValue) {}
    bool isValid() const { return m_serialAndIndex != INVALID_VALUE; }

    uint32_t m_serialAndIndex;
};



// src: Havok (scoped read access on a thread safety check)
class hknpReadAccessScope
{
public:
    hknpReadAccessScope(hknpThreadSafetyCheck& arCheck) : m_check(arCheck) { m_check.acquireReadAccess(); }
    ~hknpReadAccessScope() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

// src: PC_PDB_2019 (hknpBSWorld, reduced)
class hknpBSWorld
{
public:
    const hknpBody& getBody(hknpBodyId aBodyId) const
    {
        hknpReadAccessScope scope(m_threadSafetyCheck);
        return m_bodies[(int)aBodyId.m_serialAndIndex];
    }

    char m_pad[0x20];
    const hknpBody* m_bodies;                           // 0x020, hkArray<hknpBody> data
    char m_pad2[0x668];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019
class bhkPhysicsSystem
{
public:
    hknpBodyId GetBodyId(unsigned int auiIndex) const;
    const hknpBSWorld* getWorld() const;
};

// src: PC_PDB_2019 (bhkNPCollisionObject, reduced)
class bhkNPCollisionObject
{
public:
    const hknpBody* GetBody() const;

    char m_pad[0x20];
    bhkPhysicsSystem* spSystem;         // 0x20, NiPointer<bhkPhysicsSystem>
    unsigned int uiSystemBodyIdx;       // 0x28
};

const hknpBody* bhkNPCollisionObject::GetBody() const
{
    hknpBodyId bodyId = spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(hknpBodyId::INVALID_VALUE);
    if (spSystem->getWorld() && bodyId.isValid())
        return &spSystem->getWorld()->getBody(bodyId);
    return 0;
}
}   // namespace ns_bhkNPCollisionObject_GetBody

// @f4 0x141d7f710  bshavok/bhkNPCollisionObject.cpp:550
namespace ns_bhkNPCollisionObject_AccessBody {
// src: PC_PDB_2019 0x141d7f660 (bhkNPCollisionObject::AccessBody, BSHavok/bhkNPCollisionObject.cpp)
// The physics body of a collision object: its system's body id, looked up in the world's body array under the
// world's read access check; null without a world or with an invalid id.

// src: PC_PDB_2019 (hknpBodyId)
struct hknpBodyId
{
    enum { INVALID_VALUE = 0x7fffffff };

    hknpBodyId() {}
    explicit hknpBodyId(uint32_t aValue) : m_serialAndIndex(aValue) {}
    bool isValid() const { return m_serialAndIndex != INVALID_VALUE; }

    uint32_t m_serialAndIndex;
};

// src: Havok (thread safety check of a world, read access bracket)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};


// src: Havok (scoped read access on a thread safety check)
class hknpWriteAccessScope
{
public:
    hknpWriteAccessScope(hknpThreadSafetyCheck& arCheck) : m_check(arCheck) { m_check.acquireWriteAccess(); }
    ~hknpWriteAccessScope() { m_check.releaseWriteAccess(); }

    hknpThreadSafetyCheck& m_check;
};

// src: PC_PDB_2019 (hknpBSWorld, reduced)
class hknpBSWorld
{
public:
    hknpBody& getBody(hknpBodyId aBodyId)
    {
        hknpWriteAccessScope scope(m_threadSafetyCheck);
        return const_cast<hknpBody&>(m_bodies[(int)aBodyId.m_serialAndIndex]);
    }

    char m_pad[0x20];
    const hknpBody* m_bodies;                           // 0x020, hkArray<hknpBody> data
    char m_pad2[0x668];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019
class bhkPhysicsSystem
{
public:
    hknpBodyId GetBodyId(unsigned int auiIndex) const;
    const hknpBSWorld* getWorld() const;
    hknpBSWorld* accessWorld();
};

// src: PC_PDB_2019 (bhkNPCollisionObject, reduced)
class bhkNPCollisionObject
{
public:
    hknpBody* AccessBody() const;

    char m_pad[0x20];
    bhkPhysicsSystem* spSystem;         // 0x20, NiPointer<bhkPhysicsSystem>
    unsigned int uiSystemBodyIdx;       // 0x28
};

hknpBody* bhkNPCollisionObject::AccessBody() const
{
    hknpBodyId bodyId = spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(hknpBodyId::INVALID_VALUE);
    if (spSystem->getWorld() && bodyId.isValid())
        return &spSystem->accessWorld()->getBody(bodyId);
    return 0;
}
}   // namespace ns_bhkNPCollisionObject_AccessBody

// @f4 0x141d7f7c0  bshavok/bhkNPCollisionObject.cpp:544
namespace ns_bhkNPCollisionObject_GetBodyId {
struct IndexedSource
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* source;
    uint32_t sourceKey;
};

uint32_t* bhkPhysicsSystem_GetBodyId(void* source, uint32_t* outValue, uint32_t key);

uint32_t* bhkNPCollisionObject_GetBodyId(IndexedSource* self, uint32_t* result)
{
    uint32_t localValue;
    uint32_t* found;

    if (self->source != 0)
    {
        found = bhkPhysicsSystem_GetBodyId(self->source, &localValue, self->sourceKey);
    }
    else
    {
        localValue = 0x7fffffff;
        found = &localValue;
    }

    *result = *found;
    return result;
}
}   // namespace ns_bhkNPCollisionObject_GetBodyId

// @f4 0x141d7f810  bshavok/bhkNPCollisionObject.cpp:978
namespace ns_bhkNPCollisionObject_GetShape {
extern "C" void* bhkPhysicsSystem_getWorld(void* self);
extern "C" void* bhkNPCollisionObject_GetBody(void* self);
extern "C" void* bhkPhysicsSystem_GetBodyCinfo(void* self, uint32_t index);

class bhkPhysicsSystem;
struct bhkNPCollisionObject {
    uint8_t unk00[0x20];
    bhkPhysicsSystem* spSystem;
    uint32_t uiSystemBodyIdx;
};

extern "C" void* bhkNPCollisionObject_GetShape(bhkNPCollisionObject* self)
{
    void* result = bhkPhysicsSystem_getWorld(self->spSystem);
    if (result != nullptr) {
        void* p = bhkNPCollisionObject_GetBody(self);
        return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x48);
    }
    void* p = bhkPhysicsSystem_GetBodyCinfo(self->spSystem, self->uiSystemBodyIdx);
    return *reinterpret_cast<void**>(p);
}
}   // namespace ns_bhkNPCollisionObject_GetShape

// @f4 0x141d7f860  bshavok/bhkNPCollisionObject.cpp:1003
namespace ns_bhkNPCollisionObject_GetWorld {
struct Part;
#ifdef __clang__
void* bhkPhysicsSystem_getWorld(Part* part)
    __asm__("?bhkPhysicsSystem_getWorld@ns_bhkNPCollisionObject_GetWorld@@YAHPEAUPart@1@@Z");
#else
int bhkPhysicsSystem_getWorld(Part* part);
#endif

// An object with an optional part at +0x20.  src: reasoned name
struct bhkNPCollisionObject {
    char unknown000[0x20];
    Part* spSystem;

#ifdef __clang__
    void* bhkNPCollisionObject_GetWorld()
        __asm__("?bhkNPCollisionObject_GetWorld@bhkNPCollisionObject@ns_bhkNPCollisionObject_GetWorld@@QEAAHXZ");
#else
    int bhkNPCollisionObject_GetWorld();
#endif
};

// Hands the part on when there is one.
#ifdef __clang__
void* bhkNPCollisionObject::bhkNPCollisionObject_GetWorld()
{
    return spSystem ? bhkPhysicsSystem_getWorld(spSystem) : nullptr;
}
#else
int bhkNPCollisionObject::bhkNPCollisionObject_GetWorld()
{
    if (spSystem)
        return bhkPhysicsSystem_getWorld(spSystem);
    return 0;
}
#endif
}   // namespace ns_bhkNPCollisionObject_GetWorld

// @f4 0x141d7f880  bshavok/bhkNPCollisionObject.cpp:1010
namespace ns_bhkNPCollisionObject_AccessWorld {
struct Part;
#ifdef __clang__
void* bhkPhysicsSystem_accessWorld(Part* part)
    __asm__("?bhkPhysicsSystem_accessWorld@ns_bhkNPCollisionObject_AccessWorld@@YAHPEAUPart@1@@Z");
#else
int bhkPhysicsSystem_accessWorld(Part* part);
#endif

// An object with an optional part at +0x20.  src: reasoned name
struct bhkNPCollisionObject {
    char unknown000[0x20];
    Part* spSystem;

#ifdef __clang__
    void* bhkNPCollisionObject_AccessWorld()
        __asm__("?bhkNPCollisionObject_AccessWorld@bhkNPCollisionObject@ns_bhkNPCollisionObject_AccessWorld@@QEAAHXZ");
#else
    int bhkNPCollisionObject_AccessWorld();
#endif
};

// Hands the part on when there is one.
#ifdef __clang__
void* bhkNPCollisionObject::bhkNPCollisionObject_AccessWorld()
{
    return spSystem ? bhkPhysicsSystem_accessWorld(spSystem) : nullptr;
}
#else
int bhkNPCollisionObject::bhkNPCollisionObject_AccessWorld()
{
    if (spSystem)
        return bhkPhysicsSystem_accessWorld(spSystem);
    return 0;
}
#endif
}   // namespace ns_bhkNPCollisionObject_AccessWorld

// @f4 0x141d7f8a0  bshavok/bhkNPCollisionObject.cpp:662
namespace ns_bhkNPCollisionObject_GetLinearVelocity {
struct bhkNPCollisionObject;
struct Object2;
struct Object3;
struct hkVector4f;

struct bhkNPCollisionObject
{
    uint8_t pad0[0x20];
    bhkPhysicsSystem* spSystem;
    int uiSystemBodyIdx;
    bool GetLinearVelocity(hkVector4f& apArg2);
};

struct Object2
{
    int m0;
};

struct Object3
{
    __m128 m0;
};

struct hkVector4f
{
    __m128 m0;
};

Object3* hknpWorld_getBodyLinearVelocity(void*, int);
Object2* bhkPhysicsSystem_GetBodyId(void*, void*, int);
void* bhkPhysicsSystem_getWorld(void*);

bool bhkNPCollisionObject::GetLinearVelocity(hkVector4f& arLinVel)
{
    int tmp;
    void* result = bhkPhysicsSystem_getWorld(spSystem);
    if (result != 0)
    {
        Object2* value4;
        if (spSystem != 0)
        {
            Object2* result2 = (Object2*)(bhkPhysicsSystem_GetBodyId(spSystem, &tmp, uiSystemBodyIdx));
            value4 = result2;
        }
        else
        {
            tmp = 0x7fffffff;
            value4 = (Object2*)&tmp;
        }
        int value5 = value4->m0;
        void* result3 = bhkPhysicsSystem_getWorld(spSystem);
        Object3* result4 = (Object3*)(hknpWorld_getBodyLinearVelocity(result3, value5));
        arLinVel.m0 = result4->m0;
        return true;
    }
    return false;
}
}   // namespace ns_bhkNPCollisionObject_GetLinearVelocity

// @f4 0x141d7f930  bshavok/bhkNPCollisionObject.cpp:674
namespace ns_bhkNPCollisionObject_SetLinearVelocity {
// Returns the current object, or NULL when the context has none.  src: reasoned name
extern "C" void* bhkPhysicsSystem_getWorld(void* context);

// Writes the context's current limit into the supplied slot and returns that slot.  src: reasoned name
extern "C" int* bhkPhysicsSystem_GetBodyId(void* context, int* value, uint32_t flags);

// Returns the object associated with the context.  src: reasoned name
extern "C" void* bhkPhysicsSystem_accessWorld(void* context);

// Applies the limit and callback to the object.  src: reasoned name
extern "C" void hknpBSWorld_setBodyLinearVelocity(void* object, int value, void* callback);

// The context: the object at 0x20 and a flag at 0x28.  src: reasoned name
struct LookupContext {
    char pad00[0x20];
    void* object;     // 0x20
    uint32_t flags;   // 0x28
};

// Applies the context's limit to its object when the context is available.  src: reasoned name
bool ApplyContextLimit(LookupContext* self, void* arLinVel)
{
    if (bhkPhysicsSystem_getWorld(self->object) != NULL)
    {
        int value;
        int* valuePtr;
        if (self->object != NULL)
        {
            valuePtr = bhkPhysicsSystem_GetBodyId(self->object, &value, self->flags);
        }
        else
        {
            value = 0x7fffffff;
            valuePtr = &value;
        }

        int limit = *valuePtr;
        void* object = bhkPhysicsSystem_accessWorld(self->object);
        hknpBSWorld_setBodyLinearVelocity(object, limit, arLinVel);
        return true;
    }

    return false;
}
}   // namespace ns_bhkNPCollisionObject_SetLinearVelocity

// @f4 0x141d7f9c0  bshavok/bhkNPCollisionObject.cpp:686
// The number of a body in a physics world; 0x7FFFFFFF means no body.
struct BodyId {
    BodyId() {}
    explicit BodyId(uint32_t number) : value(number) {}

    uint32_t value;
};

struct PhysicsWorld {
    void hknpWorld_getBodyAngularVelocity(BodyId body, void* argument);
};

struct PhysicsSystem {
    PhysicsWorld* bhkPhysicsSystem_getWorld();
    BodyId bhkPhysicsSystem_GetBodyId(uint32_t index);
};

struct BodyHolder {
    bool bhkNPCollisionObject_GetAngularVelocity(void* argument);

    // The id of the held body, or the invalid id when there is no system.
    BodyId GetBodyId() const { return system ? system->bhkPhysicsSystem_GetBodyId(bodyIndex) : BodyId(0x7FFFFFFF); }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    PhysicsSystem* system;
    uint32_t bodyIndex;
};

// Applies the argument to the held body in its world. Returns false when the system is not in a world.
bool BodyHolder::bhkNPCollisionObject_GetAngularVelocity(void* argument)
{
    if (system->bhkPhysicsSystem_getWorld()) {
        BodyId body = GetBodyId();
        system->bhkPhysicsSystem_getWorld()->hknpWorld_getBodyAngularVelocity(body, argument);
        return true;
    }
    return false;
}

// @f4 0x141d7fa50  bshavok/bhkNPCollisionObject.cpp:698
namespace ns_bhkNPCollisionObject_SetAngularVelocity {
extern void* bhkPhysicsSystem_getWorld(void* object);
extern int* bhkPhysicsSystem_GetBodyId(void* object, int* result, int index);
extern void* bhkPhysicsSystem_accessWorld(void* object);
extern void hknpBSWorld_setBodyAngularVelocity(void* world, int bodyId, const void* velocity);

class bhkPhysicsSystem;
struct bhkNPCollisionObject {
    uint8_t pad00[0x20];
    bhkPhysicsSystem* spSystem;     // +0x20
    int uiSystemBodyIdx;  // +0x28
    bool SetAngularVelocity(const void* velocity);
};

bool bhkNPCollisionObject::SetAngularVelocity(const void* arAngVel)
{
    if (bhkPhysicsSystem_getWorld(spSystem))
    {
        int fallback;
        int* id;
        if (spSystem)
            id = bhkPhysicsSystem_GetBodyId(spSystem, &fallback, uiSystemBodyIdx);
        else {
            fallback = 0x7fffffff;
            id = &fallback;
        }
        int bodyId = *id;

        hknpBSWorld_setBodyAngularVelocity(bhkPhysicsSystem_accessWorld(spSystem), bodyId, arAngVel);
        return true;
    }
    return false;
}
}   // namespace ns_bhkNPCollisionObject_SetAngularVelocity

// @f4 0x141d7fae0  bshavok/bhkNPCollisionObject.cpp:711
namespace ns_bhkNPCollisionObject_GetVelocity {
// bhkNPCollisionObject_GetVelocity: when the node resolves to a target, dispatches to it with the node's id (or
// the invalid id 0x7FFFFFFF without a node) and the two arguments.

struct DispatchID
{
    DispatchID() {}
    explicit DispatchID(unsigned int a_value) : value(a_value) {}

    unsigned int value;
};

struct DispatchTarget
{
    void hknpWorld_getBodyVelocity(unsigned int a_id, void* a_arg1, void* a_arg2);
};

struct bhkPhysicsSystem
{
    DispatchTarget* bhkPhysicsSystem_getWorld();
    DispatchID bhkPhysicsSystem_GetBodyId(unsigned int a_index);
};

DispatchTarget* bhkPhysicsSystem_getWorld(bhkPhysicsSystem* a_node);

struct bhkNPCollisionObject
{
    bool bhkNPCollisionObject_GetVelocity(void* a_arg1, void* a_arg2);

    unsigned char pad00[0x20];
    bhkPhysicsSystem* node;
    unsigned int index;
};

bool bhkNPCollisionObject::bhkNPCollisionObject_GetVelocity(void* arLinVel, void* arAngVel)
{
    if (bhkPhysicsSystem_getWorld(node)) {
        DispatchID id = node ? node->bhkPhysicsSystem_GetBodyId(index) : DispatchID(0x7fffffff);
        bhkPhysicsSystem_getWorld(node)->hknpWorld_getBodyVelocity(id.value, arLinVel, arAngVel);
        return true;
    }
    return false;
}
}   // namespace ns_bhkNPCollisionObject_GetVelocity

// @f4 0x141d7fb80  bshavok/bhkNPCollisionObject.cpp:724
namespace ns_bhkNPCollisionObject_SetVelocity {
struct ObjectID
{
    uint32_t value;

    ObjectID() : value(0x7FFFFFFF) {}
    ObjectID(const ObjectID& other) : value(other.value) {}
};

struct bhkPhysicsSystem
{
    ObjectID bhkPhysicsSystem_GetBodyId(uint32_t key);
};

struct Target;

void* bhkPhysicsSystem_getWorld(bhkPhysicsSystem* inner);
Target* bhkPhysicsSystem_accessWorld(bhkPhysicsSystem* inner);
void hknpBSWorld_setBodyVelocity(Target* target, uint32_t id, void* arg1, void* arg2);

struct bhkNPCollisionObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_pkSceneObject;
    uint64_t unk18;
    bhkPhysicsSystem* spSystem;  // 20
    uint32_t uiSystemBodyIdx;  // 28
    bool SetVelocity(void* arLinVel, void* arAngVel);
};

bool bhkNPCollisionObject::SetVelocity(void* arLinVel, void* arAngVel)
{
    if (bhkPhysicsSystem_getWorld(spSystem))
    {
        uint32_t id = (spSystem ? spSystem->bhkPhysicsSystem_GetBodyId(uiSystemBodyIdx) : ObjectID()).value;
        hknpBSWorld_setBodyVelocity(bhkPhysicsSystem_accessWorld(spSystem), id, arLinVel, arAngVel);
        return true;
    }
    return false;
}
}   // namespace ns_bhkNPCollisionObject_SetVelocity

// @f4 0x141d7fc20  bshavok/bhkNPCollisionObject.cpp:736
namespace ns_bhkNPCollisionObject_GetPreviousLinearVelocity {
struct hknpBodyId
{
    int m_serialAndIndex;

    hknpBodyId()
        : m_serialAndIndex(0x7fffffff)
    {
    }
};

struct hknpMotionId
{
    int m_value;
};

struct hknpThreadSafetyCheck
{
    void hknpThreadSafetyCheck_acquireReadAccess() const throw();
    void hknpThreadSafetyCheck_releaseReadAccess() const throw();

    uint64_t unk00;
    uint64_t m_criticalSection_m_section_DebugInfo;
};

struct hknpReadLock
{
    hknpThreadSafetyCheck* m_check;
    hknpReadLock(const hknpThreadSafetyCheck* check) : m_check(const_cast<hknpThreadSafetyCheck*>(check))
    {
        m_check->hknpThreadSafetyCheck_acquireReadAccess();
    }
    ~hknpReadLock()
    {
        m_check->hknpThreadSafetyCheck_releaseReadAccess();
    }
};

struct hknpBody
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t m_shape;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    hknpMotionId m_motionId;
    uint32_t m_broadPhaseId;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t m_motionToBodyRotation_m_vec;
    uint64_t m_userData;
};

struct hknpMotion
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t m_inverseInertia;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    hkVector4f m_previousLinearVelocity;
    uint64_t unk70;
    uint64_t unk78;
};

class hknpBSWorld
{
public:
    const hknpBody& getBody(hknpBodyId aId) const
    {
        hknpReadLock lock(&m_threadSafetyCheck);
        return m_bodies[aId.m_serialAndIndex];
    }

    const hknpMotion& getMotion(hknpMotionId aMotionId) const
    {
        hknpReadLock lock(&m_threadSafetyCheck);
        return m_motions[aMotionId.m_value];
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_bodyManager_m_world;
    uint64_t m_bodyManager_m_motionManager;
    hknpBody* m_bodies;
    uint64_t unk28[23];
    hknpMotion* m_motions;
    uint64_t unke8[181];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* bhkPhysicsSystem_getWorld() const;
    hknpBodyId bhkPhysicsSystem_GetBodyId(unsigned int auiIndex) const;
};

class bhkNPCollisionObject
{
public:
    bool GetPreviousLinearVelocity(hkVector4f& arLinVel) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_pkSceneObject;
    uint64_t unk18;
    bhkPhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;
};

bool bhkNPCollisionObject::GetPreviousLinearVelocity(hkVector4f& arLinVel) const
{
    if (spSystem->bhkPhysicsSystem_getWorld())
    {
        hknpBodyId bodyId = spSystem ? spSystem->bhkPhysicsSystem_GetBodyId(uiSystemBodyIdx) : hknpBodyId();
        const hknpBody& body = spSystem->bhkPhysicsSystem_getWorld()->getBody(bodyId);
        const hknpMotion& motion = spSystem->bhkPhysicsSystem_getWorld()->getMotion(body.m_motionId);
        arLinVel = motion.m_previousLinearVelocity;
        return true;
    }
    return false;
}
}   // namespace ns_bhkNPCollisionObject_GetPreviousLinearVelocity

// @f4 0x141d7fd10  bshavok/bhkNPCollisionObject.cpp:749
namespace ns_bhkNPCollisionObject_GetPreviousAngularVelocity {

struct hknpBodyId
{
    hknpBodyId() {}
    hknpBodyId(int value) : m_value(value) {}

    int m_value;
};

struct hknpMotionId
{
    int m_value;
};

struct hknpBody
{
    uint8_t unk00[0x68];
    hknpMotionId m_motionId;
    uint8_t unk6C[0x24];
};


class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpReadAccessScope
{
public:
    hknpReadAccessScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~hknpReadAccessScope() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

class hknpBSWorld
{
public:
    const hknpBody& GetBody(hknpBodyId id) const
    {
        hknpReadAccessScope scope(m_threadSafetyCheck);
        return m_bodies[id.m_value];
    }

    const hknpMotion& GetMotion(hknpMotionId id) const
    {
        hknpReadAccessScope scope(m_threadSafetyCheck);
        return m_motions[id.m_value];
    }

    uint8_t unk00[0x20];
    hknpBody* m_bodies;
    uint8_t unk28[0xb8];
    hknpMotion* m_motions;
    uint8_t unkE8[0x5a8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;
    hknpBodyId GetBodyId(unsigned int index) const;
};



class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    hknpBodyId GetBodyId() const { return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(0x7fffffff); }

    bool GetPreviousAngularVelocity(hkVector4f& arAngVel) const;

    NiPointer<bhkPhysicsSystem> spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x141d7fd10
bool bhkNPCollisionObject::GetPreviousAngularVelocity(hkVector4f& arAngVel) const
{
    if (spSystem->getWorld())
    {
        const hknpBody& body = spSystem->getWorld()->GetBody(GetBodyId());
        const hknpMotion& motion = spSystem->getWorld()->GetMotion(body.m_motionId);
        arAngVel = motion.m_previousStepAngularVelocity;
        return true;
    }
    return false;
}
}   // namespace ns_bhkNPCollisionObject_GetPreviousAngularVelocity

// @f4 0x141d7fe00  bshavok/bhkNPCollisionObject.cpp:786
namespace ns_bhkNPCollisionObject_ApplyLinearImpulse {
struct bhkNPCollisionObject;
struct Object2;

class bhkPhysicsSystem;
struct bhkNPCollisionObject
{
    uint8_t pad0[0x20];
    bhkPhysicsSystem* spSystem;
    int uiSystemBodyIdx;
    bool ApplyLinearImpulse(void* apArg2);
};

struct Object2
{
    int m0;
};

void hknpBSWorld_applyBodyLinearImpulse(void*, int, void*);
Object2* bhkPhysicsSystem_GetBodyId(void*, void*, int);
void* bhkPhysicsSystem_accessWorld(void*);
void* bhkPhysicsSystem_getWorld(void*);

bool bhkNPCollisionObject::ApplyLinearImpulse(void* arLinImpl)
{
    int tmp;
    void* result = bhkPhysicsSystem_getWorld(spSystem);
    if (result != 0)
    {
        Object2* value4;
        if (spSystem != 0)
        {
            Object2* result2 = (Object2*)(bhkPhysicsSystem_GetBodyId(spSystem, &tmp, uiSystemBodyIdx));
            value4 = result2;
        }
        else
        {
            tmp = 0x7fffffff;
            value4 = (Object2*)&tmp;
        }
        int value5 = value4->m0;
        void* result3 = bhkPhysicsSystem_accessWorld(spSystem);
        hknpBSWorld_applyBodyLinearImpulse(result3, value5, arLinImpl);
        return true;
    }
    return false;
}
}   // namespace ns_bhkNPCollisionObject_ApplyLinearImpulse

// @f4 0x141d7fe90  bshavok/bhkNPCollisionObject.cpp:798
namespace ns_bhkNPCollisionObject_ApplyAngularImpulse {

struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> {
    hknpBodyId() : hkHandle(InvalidValue) {}
};

class hknpWorld {};
class hknpBSWorld : public hknpWorld {
public:
    // Applies the world's angular impulse, then defers activation for a pending body.
    void applyBodyAngularImpulse(hknpBodyId bodyId, const hkVector4f& impulse);
};
class bhkPhysicsSystem {
public:
    hknpBodyId GetBodyId(unsigned int bodyIndex) const;
    const hknpBSWorld* getWorld() const;
    hknpBSWorld* accessWorld();
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase {
public:
    bool ApplyAngularImpulse(const hkVector4f& impulse);
    hknpBodyId GetBodyId() const
    {
        return system ? system->GetBodyId(bodyIndex) : hknpBodyId();
    }
private:
    NiPointer<bhkPhysicsSystem> system;
    unsigned int bodyIndex;
};

// src: PC_PDB_2019 0x141d7fe90
bool bhkNPCollisionObject::ApplyAngularImpulse(const hkVector4f& arAngImpl)
{
    if (system->getWorld()) {
        system->accessWorld()->applyBodyAngularImpulse(GetBodyId(), arAngImpl);
        return true;
    }
    return false;
}
}   // namespace ns_bhkNPCollisionObject_ApplyAngularImpulse

// @f4 0x141d7ff20  bshavok/bhkNPCollisionObject.cpp:811
namespace ns_bhkNPCollisionObject_ApplyPointImpulseAt {
struct ObjectID
{
    uint32_t value;

    ObjectID() : value(0x7FFFFFFF) {}
    ObjectID(const ObjectID& other) : value(other.value) {}
};

struct bhkPhysicsSystem
{
    ObjectID bhkPhysicsSystem_GetBodyId(uint32_t key);
};

struct Target;

void* bhkPhysicsSystem_getWorld(bhkPhysicsSystem* inner);
Target* bhkPhysicsSystem_accessWorld(bhkPhysicsSystem* inner);
void hknpBSWorld_applyBodyImpulseAt(Target* target, uint32_t id, void* arg1, void* arg2);

struct bhkNPCollisionObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_pkSceneObject;
    uint64_t unk18;
    bhkPhysicsSystem* spSystem;  // 20
    uint32_t uiSystemBodyIdx;  // 28
    bool ApplyPointImpulseAt(void* arImpulse, void* arPoint);
};

bool bhkNPCollisionObject::ApplyPointImpulseAt(void* arImpulse, void* arPoint)
{
    if (bhkPhysicsSystem_getWorld(spSystem))
    {
        uint32_t id = (spSystem ? spSystem->bhkPhysicsSystem_GetBodyId(uiSystemBodyIdx) : ObjectID()).value;
        hknpBSWorld_applyBodyImpulseAt(bhkPhysicsSystem_accessWorld(spSystem), id, arImpulse, arPoint);
        return true;
    }
    return false;
}
}   // namespace ns_bhkNPCollisionObject_ApplyPointImpulseAt
