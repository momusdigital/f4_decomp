// Functions of gamebryo/corelibs/niparticle/NiPSysCollider in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>
#include "NiAVObject.h"
#include "types/bhkNPCollisionObject.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSFadeNode.h"
#include "types/BSGeometry.h"
#include "types/BSLines.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/BSTriShape.h"
#include "types/NiControllerManager.h"
#include "types/NiGeometry.h"
#include "types/NiNode.h"
#include "types/NiObjectGroup.h"
#include "types/NiParticles.h"
#include "types/NiParticleSystem.h"
#include "types/NiStream.h"
#include "types/NiSwitchNode.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiTriStrips.h"
#include "types/NiRTTI.h"
#include "types/NiPSysColliderManager.h"
#include "types/NiPSysSpawnModifier.h"
#include "shared/NiColorA.h"

// @f4 0x141c80c40  gamebryo/corelibs/niparticle/NiPSysCollider.cpp:88
namespace ns_NiPSysCollider_CopyMembers {
uint64_t NiObject_CopyMembers();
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
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void NiPSysCollider_CopyMembers(uint64_t self, uint64_t pkDest, uint64_t kCloning)
{
    NiObject_CopyMembers();
    const uint32_t value291 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    *reinterpret_cast<uint32_t*>(pkDest + 0x10) = value291;
    const uint8_t value351 = *reinterpret_cast<const uint8_t*>(self + 0x14);
    *reinterpret_cast<uint8_t*>(pkDest + 0x14) = static_cast<uint8_t>(static_cast<uint32_t>(value351));
    const uint8_t value421 = *reinterpret_cast<const uint8_t*>(self + 0x15);
    *reinterpret_cast<uint8_t*>(pkDest + 0x15) = static_cast<uint8_t>(static_cast<uint32_t>(value421));
    const uint64_t value491 = *reinterpret_cast<const uint64_t*>(self + 0x38);
    if (!(value491 == 0)) {
        const uint64_t value581 = *reinterpret_cast<const uint64_t*>(value491);
        const uint64_t callResult641 = reinterpret_cast<NiObject*>(value491)->Invoke(kCloning);
        const uint64_t value701 = *reinterpret_cast<const uint64_t*>(pkDest + 0x38);
        if (!(value701 == callResult641)) {
            if (!(callResult641 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult641)->value);
            }
            *reinterpret_cast<uint64_t*>(pkDest + 0x38) = callResult641;
            if (!(value701 == 0)) {
                const uint32_t atomicValue971 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value701)->value));
                if (!(atomicValue971 != 0)) {
                    const uint64_t value1031 = *reinterpret_cast<const uint64_t*>(value701);
                    reinterpret_cast<NiRefObject*>(value701)->Invoke();
                }
            }
        }
    }
}
}   // namespace ns_NiPSysCollider_CopyMembers

// @f4 0x141c80cd0  gamebryo/corelibs/niparticle/NiPSysCollider.cpp:147
namespace ns_NiPSysCollider_LoadBinary {
// NiPSysCollider::LoadBinary (vtable slot 27): loads the base object data,
// the bounce factor, the spawn/die flags and three links.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void NiStream_ReadLinkID(NiStream* stream);
void NiPoint3_LoadBinary(NiPoint3* point, NiStream* stream);
struct NiPSysCollider
{
	char pad00[0x10];
	float bounce;         // +0x10
	bool spawnOnCollide;  // +0x14
	bool dieOnCollide;    // +0x15
};

void NiObject_LoadBinary(NiPSysCollider* self, NiStream* stream);

void NiPSysCollider_LoadBinary(NiPSysCollider* self, NiStream& stream)
{
	NiObject_LoadBinary(self, &stream);
	StreamRead(&stream, &self->bounce, 4);
	char spawn;
	StreamRead(&stream, &spawn, 1);
	self->spawnOnCollide = spawn != 0;
	char die;
	StreamRead(&stream, &die, 1);
	self->dieOnCollide = die != 0;
	NiStream_ReadLinkID(&stream);
	NiStream_ReadLinkID(&stream);
	NiStream_ReadLinkID(&stream);
}
}   // namespace ns_NiPSysCollider_LoadBinary

// @f4 0x141c80d90  gamebryo/corelibs/niparticle/NiPSysCollider.cpp:164
namespace ns_NiPSysCollider_LinkObject {
uint64_t NiObject_LinkObject();
uint64_t NiStream_GetObjectFromLinkID(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t NiPSysCollider_LinkObject(uint64_t self, uint64_t kStream)
{
    NiObject_LinkObject();
    const uint64_t callResult241 = NiStream_GetObjectFromLinkID(kStream);
    *reinterpret_cast<uint64_t*>(self + 0x18) = callResult241;
    const uint64_t callResult361 = NiStream_GetObjectFromLinkID(kStream);
    *reinterpret_cast<uint64_t*>(self + 0x30) = callResult361;
    const uint64_t callResult481 = NiStream_GetObjectFromLinkID(kStream);
    const uint64_t value531 = *reinterpret_cast<const uint64_t*>(self + 0x38);
    if (value531 == callResult481) {
        return callResult481;
    } else {
        if (!(callResult481 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult481)->value);
        }
        *reinterpret_cast<uint64_t*>(self + 0x38) = callResult481;
        if (value531 == 0) {
            return callResult481;
        } else {
            const uint32_t atomicValue801 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value531)->value));
            if (atomicValue801 != 0) {
                return callResult481;
            } else {
                const uint64_t value861 = *reinterpret_cast<const uint64_t*>(value531);
                const uint64_t callResult891 = reinterpret_cast<NiRefObject*>(value531)->Invoke();
                return callResult891;
            }
        }
    }
}
}   // namespace ns_NiPSysCollider_LinkObject

// @f4 0x141c80e00  gamebryo/corelibs/niparticle/NiPSysCollider.cpp:174
extern "C" bool NiObject_RegisterStreamables(void* self, void* arg);

struct NiPSysCollider_RegisterStreamables_Sub {
    void* vtable;
};

struct NiPSysCollider_RegisterStreamables_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    NiPSysCollider_RegisterStreamables_Sub* unk38;
};

extern "C" bool NiPSysCollider_RegisterStreamables(NiPSysCollider_RegisterStreamables_Struct* self, void* arg)
{
    if (!NiObject_RegisterStreamables(self, arg)) {
        return false;
    }
    NiPSysCollider_RegisterStreamables_Sub* sub = self->unk38;
    if (sub != nullptr) {
        typedef void (*VFunc)(NiPSysCollider_RegisterStreamables_Sub*, void*);
        VFunc func = *reinterpret_cast<VFunc*>(reinterpret_cast<uint8_t*>(sub->vtable) + 0xE8);
        func(sub, arg);
    }
    return true;
}

// @f4 0x141c80e50  gamebryo/corelibs/niparticle/NiPSysCollider.cpp:189
// NiPSysCollider_SaveBinary: 189 bytes, NiPSysCollider, virtual function slot 30 (src: RTTI).

// The byte sink reached through the context object. src: virtual call at +0x30 on the
// object stored at context+0x3a0; its second member accumulates the returned byte count.
struct ColSink {
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void unused2() = 0;
    virtual void unused3() = 0;
    virtual void unused4() = 0;
    virtual void unused5() = 0;
    virtual size_t Write(const void* data, size_t size) = 0;

    size_t count; // +0x08
};

// The serialization context object (the second argument). src: virtual call at +0x58.
struct ColContext {
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void unused2() = 0;
    virtual void unused3() = 0;
    virtual void unused4() = 0;
    virtual void unused5() = 0;
    virtual void unused6() = 0;
    virtual void unused7() = 0;
    virtual void unused8() = 0;
    virtual void unused9() = 0;
    virtual void unused10() = 0;
    virtual void WriteObject(void* object) = 0;

    char pad08[0x398];
    ColSink* sink; // +0x3a0
};

// NiPSysCollider stand-in, only the fields this routine touches.
struct Collider {
    char pad00[0x10];
    int f10;
    unsigned char b14;
    unsigned char b15;
    char pad16[2];
    void* p18;
    char pad20[0x10];
    void* p30;
    void* p38;
};

extern "C" void NiObject_SaveBinary(void* a, void* b);

inline void WriteByte(ColSink* sink, unsigned char value)
{
    sink->count += sink->Write(&value, 1);
}

void NiPSysCollider_SaveBinary(Collider* self, ColContext* ctx)
{
    ColSink* sink;

    NiObject_SaveBinary(self, ctx);

    sink = ctx->sink;
    sink->count += sink->Write(&self->f10, 4);

    WriteByte(ctx->sink, self->b14);
    WriteByte(ctx->sink, self->b15);

    ctx->WriteObject(self->p18);
    ctx->WriteObject(self->p30);
    ctx->WriteObject(self->p38);
}

// @f4 0x141c81020  gamebryo/corelibs/niparticle/NiPSysCollider.cpp:46
namespace ns_NiPSysCollider_Resolve {
struct NiPSysCollider
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void* unknown140(double first, double second, double third, uint16_t value, void* pointer);
};

struct Container
{
    uint8_t unknown000[0x38];
    NiPSysCollider* object;
};

void* NiPSysCollider_Resolve(Container* container, double fInitialTime, double fCollisionTime, double pkData, uint16_t usCurParticle, void* arPosition)
{
    NiPSysCollider* object = container->object;
    if (object != nullptr)
    {
        void* result = object->unknown140(fInitialTime, fCollisionTime, pkData, usCurParticle, arPosition);
        if (result != nullptr)
            return result;
    }
    return nullptr;
}
}   // namespace ns_NiPSysCollider_Resolve

// @f4 0x141c81060  gamebryo/corelibs/niparticle/NiPSysCollider.cpp:65
namespace ns_NiPSysCollider_Update {

struct Body { char pad[0x20]; void* shapeKey; };

struct NiPSysSpawnModifier {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual void d43();
    virtual void d44();
    virtual void Notify(Body* body, float f, uint16_t idx, void* shapeKey, NiPoint3* out, void* extra);
};

struct NiPSysData {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void Finish(uint16_t idx);
};

struct NiPSysCollider {
    char pad0[0x14];
    bool notifyListener;
    bool notifyHandler;
    char pad1[2];
    NiPSysSpawnModifier* listener;
    float pos[3];
    float radius;
    Body* body;

    void Update(void* unused, NiPSysData* handler, uint16_t idx, NiPoint3* out, NiPoint3* unused2, NiColorA* extra);
};

void NiPSysCollider::Update(void* fTime, NiPSysData* pkData, uint16_t usCurParticle, NiPoint3* apVerts, NiPoint3* unused2, NiColorA* apColors)
{
    apVerts[usCurParticle].x = pos[0];
    apVerts[usCurParticle].y = pos[1];
    apVerts[usCurParticle].z = pos[2];
    if (notifyListener && listener)
        listener->Notify(body, radius, usCurParticle, body->shapeKey, apVerts, apColors);
    if (notifyHandler)
        pkData->Finish(usCurParticle);
}
}   // namespace ns_NiPSysCollider_Update

// @f4 0x141c81110  gamebryo/corelibs/niparticle/NiPSysCollider.cpp:102
namespace ns_NiPSysCollider_ProcessClone {
class NiCloningProcess;
class NiObject;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNiCollisionObject;
class bhkRigidBody;
class NiLight;

class NiObject {
public:
  virtual ~NiObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  virtual NiTriStrips *IsTriStrips();
  virtual BSTriShape *IsTriShape();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  virtual BSSegmentedTriShape *IsSegmentedTriShape();
  virtual BSSubIndexTriShape *IsSubIndexTriShape();
  virtual NiGeometry *IsNiGeometry();
  virtual NiTriBasedGeom *IsNiTriBasedGeom();
  virtual NiTriShape *IsNiTriShape();
  virtual NiParticles *IsParticlesGeom();
  virtual NiParticleSystem *IsParticleSystem();
  virtual BSLines *IsLinesGeom();
  virtual NiLight *IsLight();
  virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
  virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
  virtual bhkRigidBody *IsBhkRigidBody() const;
  virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual NiObject *CreateClone(NiCloningProcess &a_cloneData);
  virtual void LoadBinary(NiStream &a_stream);
  virtual void LinkObject(NiStream &a_stream);
  virtual bool RegisterStreamables(NiStream &a_stream);
  virtual void SaveBinary(NiStream &a_stream);
  virtual bool IsEqual(NiObject *a_object);
  virtual void ProcessClone(NiCloningProcess &);
  long m_uiRefCount;
};

extern void BSCRC32_GenerateCRC_uint64(unsigned int &aiCRC, unsigned __int64 auiData,
                          unsigned int aInitialValue);
extern void NiObject_ProcessClone(NiObject *self, NiCloningProcess &kCloning);
class NiCloningProcess {
public:
  struct Node {
    NiObject *key;
    NiObject *value;
    Node *next;
  };
  void *allocator;
  unsigned flags, capacity, freeCount, lastFree;
  Node *sentinel;
  void *allocStorage;
  Node *entries;

  Node *Find(NiObject *const &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(key), 0);
    Node *found = 0;
    if (entries) {
      Node *node = entries + (hash & (capacity - 1));
      if (node && node->next) {
        do {
          if (node->key == key) {
            found = node;
            break;
          }
          node = node->next;
        } while (node && node != sentinel);
      }
    }
    return found;
  }
  bool Lookup(NiObject *const &key, NiObject *&value) const {
    Node *found = Find(key);
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};

class NiPSysSpawnModifier : public NiObject {};
class NiPSysColliderManager : public NiObject {};
class NiPSysCollider : public NiObject {
  float m_fBounce;
  bool m_bSpawnOnCollide, m_bDieOnCollide;
  NiPSysSpawnModifier *m_pkSpawnModifier;
  float m_kCollisionPoint[3], m_fCollisionTime;
  NiPSysColliderManager *m_pkManager;
  NiPSysCollider *m_spNext;

public:
  virtual void ProcessClone(NiCloningProcess &kCloning);
};

// src: PC_PDB_2019 0x141c81110
void NiPSysCollider::ProcessClone(NiCloningProcess &kCloning) {
  NiObject_ProcessClone(this, kCloning);
  NiObject *clone = 0;
  kCloning.Lookup(this, clone);
  NiPSysCollider *dest = static_cast<NiPSysCollider *>(clone);
  if (m_pkSpawnModifier) {
    if (kCloning.Lookup(m_pkSpawnModifier, clone))
      dest->m_pkSpawnModifier = static_cast<NiPSysSpawnModifier *>(clone);
    else
      dest->m_pkSpawnModifier = m_pkSpawnModifier;
  }
  if (m_pkManager) {
    if (kCloning.Lookup(m_pkManager, clone))
      dest->m_pkManager = static_cast<NiPSysColliderManager *>(clone);
    else
      dest->m_pkManager = m_pkManager;
  }
  if (m_spNext)
    m_spNext->ProcessClone(kCloning);
}
}   // namespace ns_NiPSysCollider_ProcessClone

// @f4 0x141c812b0  gamebryo/corelibs/niparticle/NiPSysCollider.cpp:34
namespace ns_NiPSysCollider_ctor_float {
// src: PC_PDB_2019 0x141c812b0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class NiObject
{
protected:
    NiObject();
    virtual ~NiObject();
    uint8_t pad08[0x8];
};

struct NiPoint3
{
    NiPoint3(const NiPoint3& a) : unk00(a.unk00), unk04(a.unk04), unk08(a.unk08) {}

    float unk00;
    float unk04;
    float unk08;
};

struct NiPointer_NiPSysCollider
{
    NiPointer_NiPSysCollider() : unk00(0) {}

    uint64_t unk00;   // 00
};

extern NiPoint3 NiPoint3_ZERO;

class NiPSysCollider : public NiObject
{
public:
protected:
    NiPSysCollider(float, bool, bool, NiPSysSpawnModifier*);

public:
    float m_fBounce;   // 10
    bool m_bSpawnOnCollide;   // 14
    bool m_bDieOnCollide;   // 15
    NiPSysSpawnModifier* m_pkSpawnModifier;   // 18
    NiPoint3 m_kCollisionPoint;   // 20 NiPoint3
    float m_fCollisionTime;   // 2C
    NiPSysColliderManager* m_pkManager;   // 30
    NiPointer_NiPSysCollider m_spNext;   // 38 NiPointer<NiPSysCollider>
};

NiPSysCollider::NiPSysCollider(float fBounce, bool bSpawnOnCollide, bool bDieOnCollide, NiPSysSpawnModifier* pkSpawnModifier)
    : NiObject(), m_fBounce(fBounce), m_bSpawnOnCollide(bSpawnOnCollide), m_bDieOnCollide(bDieOnCollide), m_pkSpawnModifier(pkSpawnModifier), m_kCollisionPoint(NiPoint3_ZERO), m_fCollisionTime(0.0f), m_pkManager(0), m_spNext()
{
}
}   // namespace ns_NiPSysCollider_ctor_float

// @f4 0x141c81350  gamebryo/corelibs/niparticle/NiPSysCollider.cpp:41
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

// Stand-in for the NiObject base (src: RTTI); its constructor is NiObject_ctor.
class NiObject_ctor_
{
public:
    NiObject_ctor_() throw();
    virtual ~NiObject_ctor_();

    char pad08[0x10 - 0x8];
};

// src: RTTI (class name)
class NiPSysCollider : public NiObject_ctor_
{
public:
    NiPSysCollider() throw();
    virtual ~NiPSysCollider();

    float bounce;           // 0x10
    bool spawnOnCollide;    // 0x14
    bool dieOnCollide;      // 0x15
    NiPSysSpawnModifier* spawnModifier;    // 0x18
    float normal[3];        // 0x20
    uint32_t pad2c;         // 0x2c
    NiPSysColliderManager* manager;          // 0x30
    NiPSysCollider* next;             // 0x38
};

NiPSysCollider::NiPSysCollider() throw()
    : bounce(1.0f), spawnOnCollide(false), dieOnCollide(false), spawnModifier(0)
{
    normal[0] = NiPoint3_ZERO;
    normal[1] = NiPoint3_ZERO_y;
    normal[2] = NiPoint3_ZERO_z;
    pad2c = 0;
    manager = 0;
    next = 0;
}

// @f4 0x141c813c0
namespace ns_NiPSysCollider_scalar_deleting_dtor {
struct NiPSysCollider;
struct NiRefObject;

struct NiPSysCollider
{
    void* m0; // +0x0
    uint8_t pad8[0x30];
    NiRefObject* m_spNext; // +0x38
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* vf1(int);
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* NiPSysCollider_scalar_deleting_dtor(NiPSysCollider* apArg1, int apArg2)
{
    if (apArg1->m_spNext != 0)
    {
        NiRefObject* value = apArg1->m_spNext;
        if (_InterlockedDecrement((long*)&apArg1->m_spNext->m_uiRefCount) == 0)
        {
            value->vf1(apArg2);
        }
    }
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NiPSysCollider_scalar_deleting_dtor

// @f4 0x141c81440  gamebryo/corelibs/niparticle/NiPSysCollider.h:36
namespace ns_NiPSysCollider_GetRTTI {
extern const NiRTTI NiPSysCollider_ms_RTTI;

class NiPSysCollider {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysCollider::GetRTTI() const
{
    return &NiPSysCollider_ms_RTTI;
}
}   // namespace ns_NiPSysCollider_GetRTTI

// @f4 0x142af41c0  gamebryo/corelibs/niparticle/NiPSysCollider.cpp:25
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysCollider_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysCollider type by name.  src: STRING "NiPSysCollider"
void init_NiPSysCollider_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysCollider_ms_RTTI, "NiPSysCollider", &NiObject_ms_RTTI);
}
