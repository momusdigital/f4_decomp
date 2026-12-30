// Functions of Havok/behavior/behavior/modifier/attachment/hkbAttachmentModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "havok_base.h"
#include "types/hkbHandle.h"
#include "types/hkbAttachmentInstance.h"
#include "hkbContext.h"
#include "types/hkbSymbolIdMap.h"
#include "shared/hkbEventProperty.h"
#include "types/hkbEventPayload.h"

// @f4 0x141eca9c0  Havok/behavior/behavior/modifier/attachment/hkbAttachmentModifier.cpp:55
namespace ns_hkbAttachmentModifier_ctor {
// src: PC_PDB_2019 0x141eca9c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkbAttachmentInstance;
class hkbHandle;
enum hkbNodeType {};

class hkbNode
{
public:
    hkbNode(hkbNodeType);
    virtual ~hkbNode();
    uint8_t pad08[0x48];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkbNodeType c0) : hkbNode(c0), unk50((uint8_t)0x1) {}

    uint8_t unk50;   // 50
    uint8_t pad51[0x7];
};

struct hkbEventProperty
{
    hkbEventProperty() : unk00((uint32_t)0xffffffff), unk08(0) {}

    uint32_t unk00;   // 00
    uint8_t pad04[0x4];
    uint64_t unk08;   // 08
};

struct hkbEventProperty_68
{
    hkbEventProperty_68() : unk00((uint32_t)0xffffffff), unk08(0) {}

    uint32_t unk00;   // 00
    uint8_t pad04[0x4];
    uint64_t unk08;   // 08
};

struct hkbEventProperty_78
{
    hkbEventProperty_78() : unk00((uint32_t)0xffffffff), unk08(0) {}

    uint32_t unk00;   // 00
    uint8_t pad04[0x4];
    uint64_t unk08;   // 08
};

struct hkbEventProperty_88
{
    hkbEventProperty_88() : unk00((uint32_t)0xffffffff), unk08(0) {}

    uint32_t unk00;   // 00
    uint8_t pad04[0x4];
    uint64_t unk08;   // 08
};

struct hkRefPtr_hkbAttachmentSetup
{
    hkRefPtr_hkbAttachmentSetup() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkRefPtr_hkReferencedObject
{
    hkRefPtr_hkReferencedObject() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkEnum_enum_hkbRigidBodySetup_Type_unsigned_char
{
    hkEnum_enum_hkbRigidBodySetup_Type_unsigned_char() : unk00((uint8_t)0xff) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x3];
};

class hkbAttachmentModifier : public hkbModifier
{
public:
    hkbAttachmentModifier();

    hkbEventProperty m_sendToAttacherOnAttach;   // 58 hkbEventProperty
    hkbEventProperty_68 m_sendToAttacheeOnAttach;   // 68 hkbEventProperty
    hkbEventProperty_78 m_sendToAttacherOnDetach;   // 78 hkbEventProperty
    hkbEventProperty_88 m_sendToAttacheeOnDetach;   // 88 hkbEventProperty
    hkRefPtr_hkbAttachmentSetup m_attachmentSetup;   // 98 hkRefPtr<hkbAttachmentSetup>
    hkbHandle* m_attacherHandle;   // A0
    hkbHandle* m_attacheeHandle;   // A8
    int m_attacheeLayer;   // B0
    hkRefPtr_hkReferencedObject m_attacheeRB;   // B8 hkRefPtr<hkReferencedObject>
    hkEnum_enum_hkbRigidBodySetup_Type_unsigned_char m_oldMotionType;   // C0 hkEnum<enum hkbRigidBodySetup::Type,unsigned char>
    int m_oldFilterInfo;   // C4
    hkbAttachmentInstance* m_attachment;   // C8
};

hkbAttachmentModifier::hkbAttachmentModifier()
    : hkbModifier((hkbNodeType)0x40), m_sendToAttacherOnAttach(), m_sendToAttacheeOnAttach(), m_sendToAttacherOnDetach(), m_sendToAttacheeOnDetach(), m_attachmentSetup(), m_attacherHandle(0), m_attacheeHandle(0), m_attacheeLayer((int)0xffffffff), m_attacheeRB(), m_oldMotionType(), m_oldFilterInfo(0), m_attachment(0)
{
}
}   // namespace ns_hkbAttachmentModifier_ctor

// @f4 0x141ecaff0  Havok/behavior/behavior/modifier/attachment/hkbAttachmentModifier.cpp:107
namespace ns_hkbAttachmentModifier_activate {
struct hkbAttachmentModifier;

struct hkbAttachmentModifier
{
    uint8_t pad0[0xb8];
    hkReferencedObject* m_attacheeRB; // +0xb8
    uint8_t padc0[0x4];
    int m_oldFilterInfo; // +0xc4
    hkbAttachmentInstance* m_attachment; // +0xc8
};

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

int hkbAttachmentModifier_activate(hkbAttachmentModifier* apArg1)
{
    if (apArg1->m_attacheeRB != 0)
    {
        HkRemoveReference(apArg1->m_attacheeRB);
    }
    apArg1->m_attacheeRB = 0;
    apArg1->m_oldFilterInfo = 0;
    apArg1->m_attachment = 0;
    return 0;
}
}   // namespace ns_hkbAttachmentModifier_activate

// @f4 0x141ecb060  Havok/behavior/behavior/modifier/attachment/hkbAttachmentModifier.cpp:117
namespace ns_hkbAttachmentModifier_deactivate {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct hkbAttachmentModifier;

struct hkbAttachmentModifier
{
    void deactivate();
    uint8_t pad0[0xa0];
    hkbHandle* m_attacherHandle; // +0xa0
    hkbHandle* m_attacheeHandle; // +0xa8
};

void* hkbAttachmentModifier_detach(void*);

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

// src: PC_PDB_2019 0x141ecb060
void hkbAttachmentModifier::deactivate()
{
    hkbAttachmentModifier_detach(this);
    if (this->m_attacherHandle != 0)
    {
        HkRemoveReference(this->m_attacherHandle);
        this->m_attacherHandle = 0;
    }
    if (this->m_attacheeHandle != 0)
    {
        HkRemoveReference(this->m_attacheeHandle);
        this->m_attacheeHandle = 0;
    }
}
}   // namespace ns_hkbAttachmentModifier_deactivate

// @f4 0x141ecb120  Havok/behavior/behavior/modifier/attachment/hkbAttachmentModifier.cpp:135
namespace ns_hkbAttachmentModifier_update {
struct hkbAttachmentInstance;

class hkbAttachmentModifier
{
public:
    virtual void update(const hkbContext& context, float timeStep);

private:
    void attach(const hkbContext& context);

    unsigned char m_pad0[200 - sizeof(void*)];
    hkbAttachmentInstance* m_attachment;
};

// src: PC_PDB_2019 0x141ecb120
void hkbAttachmentModifier::update(const hkbContext& context, float timeStep)
{
    (void)timeStep;
    if (!m_attachment)
    {
        attach(context);
    }
}
}   // namespace ns_hkbAttachmentModifier_update

// @f4 0x141ecb1a0  Havok/behavior/behavior/modifier/attachment/hkbAttachmentModifier.cpp:163
namespace ns_hkbAttachmentModifier_setAttachmentSetup {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;



class hkbAttachmentSetup : public hkReferencedObject
{
};

class hkbAttachmentModifier : public hkReferencedObject
{
public:
    void setAttachmentSetup(hkbAttachmentSetup* setup);

    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk040;
    uint64_t m_nodeInfo;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t m_sendToAttacherOnAttach_m_payload;
    uint64_t unk068;
    uint64_t m_sendToAttacheeOnAttach_m_payload;
    uint64_t unk078;
    uint64_t m_sendToAttacherOnDetach_m_payload;
    uint64_t unk088;
    uint64_t m_sendToAttacheeOnDetach_m_payload;
    hkRefPtr<hkbAttachmentSetup> m_attachmentSetup;
};

// src: PC_PDB_2019 0x141ecb1a0
void hkbAttachmentModifier::setAttachmentSetup(hkbAttachmentSetup* setup)
{
    m_attachmentSetup = setup;
}
}   // namespace ns_hkbAttachmentModifier_setAttachmentSetup

// @f4 0x141ecb230  Havok/behavior/behavior/modifier/attachment/hkbAttachmentModifier.cpp:168
namespace ns_hkbAttachmentModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbAttachmentModifier_ctor(uint64_t, uint64_t);

void hkbAttachmentModifier_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xd0));
  if (value1 == 0) {
    return;
  }
  hkbAttachmentModifier_ctor((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbAttachmentModifier_cloneNode

// @f4 0x141ecb740  Havok/behavior/behavior/modifier/attachment/hkbAttachmentModifier.cpp:269
namespace ns_hkbAttachmentModifier_detach {
class hkbCharacter;
class hkbRagdollDriver;
class hkbSymbolIdMap;
class hkbEventPayload;
class hkbNode;

class hkbEventBase {
public:
    hkbEventBase() {}
    hkbEventBase(const hkbEventBase& other) : m_id(other.m_id), m_payload(other.m_payload) {}

    int m_id;
    hkbEventPayload* m_payload;
};

class hkbEventProperty : public hkbEventBase {
};

class hkbEvent : public hkbEventBase {
public:
    // Q14: the payload is stored before the id
    hkbEvent(int id, hkbNode* sender, hkbEventPayload* payload)
    {
        m_payload = payload;
        m_id = id;
        m_sender = sender;
    }

    hkbEvent(const hkbEvent& other) : hkbEventBase(other), m_sender(other.m_sender) {}

    hkbNode* m_sender;
};

class hkbRagdollDriver : public hkReferencedObject {
public:
    void removeAttachedRigidBody(hkReferencedObject* body);
};

class hkbCharacter : public hkReferencedObject {
public:
    uint64_t m_nearbyCharacters_m_data;
    uint64_t unk18;
    uint64_t m_userData;
    uint64_t unk28;
    uint64_t m_generatorOutput;
    uint64_t m_name_m_stringAndFlag;
    hkbRagdollDriver* m_ragdollDriver;
};

class hkbSpatialQueryInterface {
public:
    virtual ~hkbSpatialQueryInterface();
    virtual void unk08();
    virtual void getClassType();
    virtual void getNearbyRigidBodies();
    virtual void markForWrite();
    virtual void unmarkForWrite();
};

class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface {
public:
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual hkBool isRigidBodyInWorld(hkReferencedObject* body);
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual int getMotionType(hkReferencedObject* body);
    virtual void setMotionType(hkReferencedObject* body, int motionType, int activation);
    virtual void unkB8();
    virtual void setCollisionFilterInfo(hkReferencedObject* body, int filterInfo);
};

class hkbBehaviorGraph {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk40;
    uint64_t m_nodeInfo;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t m_syncInfo;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t m_uniqueIdPool_m_data;
    uint64_t unk98;
    uint64_t m_idToStateMachineTemplateMap;
    uint64_t m_mirroredExternalIdMap_m_data;
    uint64_t unkB0;
    uint64_t m_pseudoRandomGenerator;
    uint64_t m_rootGenerator_m_pntr;
    uint64_t m_data_m_pntr;
    uint64_t m_template_m_pntr;
    uint64_t m_rootGeneratorClone;
    uint64_t m_activeNodes;
    uint64_t m_globalTransitionData_m_pntr;
    hkbSymbolIdMap* m_eventIdMap;
};

struct hkbAttachmentInstance {
    uint64_t m_setup;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t m_targets_m_attacherHandle_m_frame;
    uint64_t m_targets_m_attacherHandle_m_rigidBody_m_pntr;
    hkbCharacter* m_attacher;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t m_targets_m_attacheeHandle_m_frame;
    uint64_t m_targets_m_attacheeHandle_m_rigidBody_m_pntr;
    hkbCharacter* m_attachee;
};

class hkbAttachmentManager {
public:
    unsigned int detach(hkbAttachmentInstance* attachment, bool immediate);
};

class hkbAttachmentSetup : public hkReferencedObject {
public:
    uint32_t m_blendInTime;
    uint32_t m_moveAttacherFraction;
    uint32_t m_gain;
    uint32_t m_extrapolationTimeStep;
    uint32_t m_fixUpGain;
    uint32_t m_maxLinearDistance;
    uint32_t m_maxAngularDistance;
    unsigned char m_keepMotionType;
};

class hkbContext {
public:
    hkbPhysicsInterface* getPhysicsInterface() const;
    hkbAttachmentManager* getAttachmentManager() const;
    void sendEventToCharacter(hkbEvent event, hkbCharacter* character, hkbSymbolIdMap* eventIdMap) const;

    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
};

class hkbModifier : public hkReferencedObject {
public:
    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk40;
    uint64_t m_nodeInfo;
    uint64_t unk50;
};

class hkbHandle;
class hkbAttachmentModifier : public hkbModifier {
private:
    void detach(const hkbContext& context);

    hkbEventProperty m_sendToAttacherOnAttach;
    hkbEventProperty m_sendToAttacheeOnAttach;
    hkbEventProperty m_sendToAttacherOnDetach;
    hkbEventProperty m_sendToAttacheeOnDetach;
    hkRefPtr<hkbAttachmentSetup> m_attachmentSetup;
    hkbHandle* m_attacherHandle;
    hkbHandle* m_attacheeHandle;
    int m_attacheeLayer;
    hkRefPtr<hkReferencedObject> m_attacheeRB;
    unsigned char m_oldMotionType;
    int m_oldFilterInfo;
    hkbAttachmentInstance* m_attachment;
};

// src: PC_PDB_2019 0x141ecb740
void hkbAttachmentModifier::detach(const hkbContext& context)
{
    if (!m_attachment)
        return;

    hkbPhysicsInterface* physics = context.getPhysicsInterface();
    if (physics && m_attacheeRB) {
        // Q14: the character is read through a reference to its field
        hkbCharacter*& character = m_attachment->m_attachee;
        if (character) {
            hkbRagdollDriver* driver = character->m_ragdollDriver;
            if (driver)
                driver->removeAttachedRigidBody(m_attacheeRB);
        }

        if (physics->isRigidBodyInWorld(m_attacheeRB)) {
            physics->markForWrite();
            if (!m_attachmentSetup->m_keepMotionType && m_oldMotionType != 0xff
                && physics->getMotionType(m_attacheeRB) == 0)
                physics->setMotionType(m_attacheeRB, m_oldMotionType, 0);
            physics->setCollisionFilterInfo(m_attacheeRB, m_oldFilterInfo);
            physics->unmarkForWrite();
        }
        m_attacheeRB = 0;
    }

    hkbCharacter* attachee = m_attachment->m_attachee;
    hkbCharacter* attacher = m_attachment->m_attacher;
    if (context.getAttachmentManager()->detach(m_attachment, true)) {
        hkbSymbolIdMap* eventIdMap = context.m_behavior->m_eventIdMap;
        if (m_sendToAttacheeOnDetach.m_id != -1 && attachee)
            context.sendEventToCharacter(hkbEvent(m_sendToAttacheeOnDetach.m_id, 0, m_sendToAttacheeOnDetach.m_payload), attachee, eventIdMap);
        if (m_sendToAttacherOnDetach.m_id != -1 && attacher)
            context.sendEventToCharacter(hkbEvent(m_sendToAttacherOnDetach.m_id, 0, m_sendToAttacherOnDetach.m_payload), attacher, eventIdMap);
    }
    m_attachment = 0;
}
}   // namespace ns_hkbAttachmentModifier_detach

// @f4 0x141ecb960  Havok/behavior/behavior/modifier/attachment/hkbAttachmentModifier.cpp:94
namespace ns_hkbAttachmentModifier_ctor_hkFinishLoadedObjectFlag {
class hkbNode {
public:
  virtual ~hkbNode();
  char pad[0x3b];
  char m_flagByte; // 0x43
  char pad2[0xc];
  hkbNode(hkFinishLoadedObjectFlag f);
};
class hkbModifier : public hkbNode {
public:
  virtual ~hkbModifier();
  char m_enable; // 0x50
  hkbModifier(hkFinishLoadedObjectFlag f) : hkbNode(f) { }
};
struct hkHandlePtr { void* p; hkHandlePtr() : p(0) {} };
class hkbAttachmentModifier : public hkbModifier {
public:
  virtual ~hkbAttachmentModifier();
  char pad3[0x60];       // 0x58..0xb8
  hkHandlePtr m_attachment;    // 0xb8
  hkbAttachmentModifier(hkFinishLoadedObjectFlag f);
};
hkbAttachmentModifier::hkbAttachmentModifier(hkFinishLoadedObjectFlag flag)
  : hkbModifier(flag)
{
  if (flag.m_finishing) m_flagByte = 0x40;
}
}   // namespace ns_hkbAttachmentModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ecb9e0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbAttachmentSetup_dtor {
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
}   // namespace ns_hkRefPtr_hkbAttachmentSetup_dtor

// @f4 0x141ecba40  Havok/behavior/behavior/modifier/attachment/hkbAttachmentModifier.h:29
namespace ns_hkbAttachmentModifier_operator_new {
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

void hkbAttachmentModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbAttachmentModifier_operator_new

// @f4 0x141ecba70  Havok/behavior/behavior/attachment/hkbAttachmentSetup.h:22
namespace ns_hkbAttachmentSetup_operator_new_hkbAttachmentModifier {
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

void hkbAttachmentSetup_operator_new_hkbAttachmentModifier(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbAttachmentSetup_operator_new_hkbAttachmentModifier

// @f4 0x141ecbaa0  Havok/behavior/behavior/modifier/attachment/hkbAttachmentModifier.h:29
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbAttachmentModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ecbb00  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkbAttachmentSetup_operator_assign {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141ecbb00
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbAttachmentSetup_operator_assign

// @f4 0x141ecbbe0
namespace ns_hkbAttachmentModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbAttachmentModifier_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbAttachmentModifier_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xd0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbAttachmentModifier_scalar_deleting_dtor

// @f4 0x141ecbc50  Havok/behavior/behavior/modifier/attachment/hkbAttachmentModifier.cpp:30
namespace ns_hkbAttachmentModifier_sendEventToCharacter {
class hkbAttachmentModifier;
class hkbCharacter;


struct StackObj20
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
};

void hkbContext_sendEventToCharacter(void*, void*, void*, void*);

void hkbAttachmentModifier_sendEventToCharacter(hkbAttachmentModifier* apArg1, void* context, const hkbEventProperty& ep, hkbSymbolIdMap* eventIdMap, hkbCharacter* character)
{
    StackObj20 tmp;
    if (ep.m_id != -1 && character != 0)
    {
        void* value = ep.m_payload;
        tmp.m0 = ep.m_id;
        tmp.m10 = 0;
        tmp.m8 = value;
        hkbContext_sendEventToCharacter(context, &tmp, character, eventIdMap);
    }
}
}   // namespace ns_hkbAttachmentModifier_sendEventToCharacter

// @f4 0x141ecbca0  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkbAttachmentSetup_setAndDontIncrementRefCount {

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141ecbca0
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbAttachmentSetup_setAndDontIncrementRefCount
