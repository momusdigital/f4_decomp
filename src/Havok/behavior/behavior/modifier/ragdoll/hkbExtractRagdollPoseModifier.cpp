// Functions of Havok/behavior/behavior/modifier/ragdoll/hkbExtractRagdollPoseModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkbVariableBindingSet.h"
#include "hkbGeneratorOutput.h"
#include "hkbContext.h"
#include "types/hkbNodeInfo.h"

// @f4 0x141ed4e60  Havok/behavior/behavior/modifier/ragdoll/hkbExtractRagdollPoseModifier.cpp:21
namespace ns_hkbExtractRagdollPoseModifier_ctor {
typedef short hkInt16;

enum hkbNodeType
{
	HKB_NODE_TYPE_EXTRACT_RAGDOLL_POSE_MODIFIER = 0x67
};

class __declspec(novtable) hkbNode
{
public:
	hkbNode(hkbNodeType nodeType);
	virtual ~hkbNode();

	unsigned char pad08[0x50 - 8];
};

class __declspec(novtable) hkbModifier : public hkbNode
{
public:
	hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}

	hkBool m_enable;
	unsigned char pad51[0x58 - 0x51];
};

class hkbExtractRagdollPoseModifier : public hkbModifier
{
public:
	hkbExtractRagdollPoseModifier();

	hkInt16 m_poseMatchingBone0;
	hkInt16 m_poseMatchingBone1;
	hkInt16 m_poseMatchingBone2;
	hkBool m_enableComputeWorldFromModel;
};

// src: PC_PDB_2019 0x141ed4e60
hkbExtractRagdollPoseModifier::hkbExtractRagdollPoseModifier() :
	hkbModifier(HKB_NODE_TYPE_EXTRACT_RAGDOLL_POSE_MODIFIER),
	m_poseMatchingBone0(-1),
	m_poseMatchingBone1(-1),
	m_poseMatchingBone2(-1),
	m_enableComputeWorldFromModel(false)
{
}
}   // namespace ns_hkbExtractRagdollPoseModifier_ctor

// @f4 0x141ed4eb0  Havok/behavior/behavior/modifier/ragdoll/hkbExtractRagdollPoseModifier.cpp:30
namespace ns_hkbExtractRagdollPoseModifier_ctor_2 {
struct hkbExtractRagdollPoseModifier;
struct Object2;

struct hkbExtractRagdollPoseModifier
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned short m58; // +0x58
    unsigned short m5a; // +0x5a
    unsigned short m5c; // +0x5c
    unsigned char m5e; // +0x5e
};

struct Object2
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned short m58; // +0x58
    unsigned short m5a; // +0x5a
    unsigned short m5c; // +0x5c
    unsigned char m5e; // +0x5e
};

extern unsigned char hkbModifier_vftable[];
extern unsigned char hkbExtractRagdollPoseModifier_vftable[];
void hkbNode_ctor(void*, void*);

void* hkbExtractRagdollPoseModifier_ctor(hkbExtractRagdollPoseModifier* apArg1, Object2* mod)
{
    hkbNode_ctor(apArg1, mod);
    apArg1->m0 = hkbModifier_vftable;
    apArg1->m50 = mod->m50;
    apArg1->m0 = hkbExtractRagdollPoseModifier_vftable;
    apArg1->m58 = mod->m58;
    apArg1->m5a = mod->m5a;
    apArg1->m5c = mod->m5c;
    apArg1->m5e = mod->m5e;
    return apArg1;
}
}   // namespace ns_hkbExtractRagdollPoseModifier_ctor_2

// @f4 0x141ed4f20  Havok/behavior/behavior/modifier/ragdoll/hkbExtractRagdollPoseModifier.cpp:43
namespace ns_hkbExtractRagdollPoseModifier_isValid {
class hkbCharacter;


class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    hkUlong m_userData;
    hkStringPtr m_name;
    hkInt16 m_id;
    hkInt8 m_cloneState;
    hkInt8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbModifier : public hkbNode
{
public:
    hkBool m_enable;
    hkUint8 m_padModifier[3];
};

class hkbExtractRagdollPoseModifier : public hkbModifier
{
public:
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    hkInt16 m_poseMatchingBone0;
    hkInt16 m_poseMatchingBone1;
    hkInt16 m_poseMatchingBone2;
    hkBool m_enableComputeWorldFromModel;
};

// src: PC_PDB_2019 0x141ed4f20
bool hkbExtractRagdollPoseModifier::isValid(const hkbCharacter* character, hkStringPtr& errorString) const
{
    const hkbVariableBindingSet* bindingSet = m_variableBindingSet;
    if (m_enableComputeWorldFromModel || (bindingSet && bindingSet->findBindingByMemberPath("enableComputeWorldFromModel")))
    {
        const bool bone0Set = (m_poseMatchingBone0 >= 0) || (bindingSet && bindingSet->findBindingByMemberPath("poseMatchingBone0"));
        const bool bone1Set = (m_poseMatchingBone1 >= 0) || (bindingSet && bindingSet->findBindingByMemberPath("poseMatchingBone1"));
        const bool bone2Set = (m_poseMatchingBone2 >= 0) || (bindingSet && bindingSet->findBindingByMemberPath("poseMatchingBone2"));
        const int numBonesSet = int(bone0Set) + int(bone1Set) + int(bone2Set);
        if (numBonesSet > 0)
        {
            if (numBonesSet < 3)
            {
                errorString = "You must specify all three pose matching bones.";
                return false;
            }
            if ((m_poseMatchingBone0 != -1 && m_poseMatchingBone0 == m_poseMatchingBone1) ||
                (m_poseMatchingBone1 != -1 && m_poseMatchingBone1 == m_poseMatchingBone2) ||
                (m_poseMatchingBone2 != -1 && m_poseMatchingBone2 == m_poseMatchingBone0))
            {
                errorString = "Each pose matching bone must be unique.";
                return false;
            }
        }
    }
    return true;
}
}   // namespace ns_hkbExtractRagdollPoseModifier_isValid

// @f4 0x141ed5090  Havok/behavior/behavior/modifier/ragdoll/hkbExtractRagdollPoseModifier.cpp:89
namespace ns_hkbExtractRagdollPoseModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbExtractRagdollPoseModifier_ctor(uint64_t, uint64_t);

void hkbExtractRagdollPoseModifier_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x60));
  if (value1 == 0) {
    return;
  }
  hkbExtractRagdollPoseModifier_ctor((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbExtractRagdollPoseModifier_cloneNode

// @f4 0x141ed50e0  Havok/behavior/behavior/modifier/ragdoll/hkbExtractRagdollPoseModifier.cpp:94
namespace ns_hkbExtractRagdollPoseModifier_modify {

class hkbRagdollInterface
{
public:
    virtual ~hkbRagdollInterface();
    virtual void V1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual bool isRagdollActive() const; // slot 4 (+0x20)
};

class hkbContext;

class hkbRagdollDriver
{
public:
    char pad[0x70];
    hkbRagdollInterface* m_ragdollInterface; // +0x70
private:
    void extractRagdollPoseInternal(const hkbContext& context, hkbGeneratorOutput& inOut, float a, float b, bool c, bool d, int e, int f, int g);
    friend class hkbExtractRagdollPoseModifier;
};

class hkbCharacter
{
public:
    char pad[0x40];
    hkbRagdollDriver* m_ragdollDriver; // +0x40
};

class hkbContext
{
public:
    hkbCharacter* m_character;
};

class hkbModifier
{
public:
    virtual ~hkbModifier();
};

class hkbExtractRagdollPoseModifier : public hkbModifier
{
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);
    char pad08[0x50];
    short m_poseMatchingBone0;              // +0x58
    short m_poseMatchingBone1;              // +0x5a
    short m_poseMatchingBone2;              // +0x5c
    hkBool m_enableComputeWorldFromModel;   // +0x5e
};

void hkbExtractRagdollPoseModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
    hkbRagdollDriver* driver = context.m_character->m_ragdollDriver;
    if (driver && driver->m_ragdollInterface && driver->m_ragdollInterface->isRagdollActive())
    {
        driver->extractRagdollPoseInternal(context, inOut, 0.0f, 0.0f, false, m_enableComputeWorldFromModel,
                                           m_poseMatchingBone0, m_poseMatchingBone1, m_poseMatchingBone2);
    }
}
}   // namespace ns_hkbExtractRagdollPoseModifier_modify

// @f4 0x141ed5180  Havok/behavior/behavior/modifier/ragdoll/hkbExtractRagdollPoseModifier.cpp:35
class hkbNode {
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();
    uint8_t m_data[0x3b];   // 08
    uint8_t m_type;         // 43
};
class __declspec(novtable) hkbModifier : public hkbNode {
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}
};
class hkbExtractRagdollPoseModifier : public hkbModifier {
public:
    enum { HKB_NODE_TYPE_EXTRACT_RAGDOLL_POSE_MODIFIER = 0x67 };
    hkbExtractRagdollPoseModifier(hkFinishLoadedObjectFlag flag);
    virtual ~hkbExtractRagdollPoseModifier();
};

// src: PC_PDB_2019 0x141ed5180
hkbExtractRagdollPoseModifier::hkbExtractRagdollPoseModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag) {
    if (flag.m_finishing)
        m_type = HKB_NODE_TYPE_EXTRACT_RAGDOLL_POSE_MODIFIER;
}

// @f4 0x141ed51c0  Havok/behavior/behavior/modifier/ragdoll/hkbExtractRagdollPoseModifier.h:22
namespace ns_hkbExtractRagdollPoseModifier_operator_new {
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

void hkbExtractRagdollPoseModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbExtractRagdollPoseModifier_operator_new

// @f4 0x141ed51f0  Havok/behavior/behavior/modifier/ragdoll/hkbExtractRagdollPoseModifier.h:22
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbExtractRagdollPoseModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ed5240
namespace ns_hkbExtractRagdollPoseModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbNode_dtor(void* self);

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
    hkbNode_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbExtractRagdollPoseModifier_scalar_deleting_dtor

// @f4 0x141ed52a0  Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver.inl:55
class hkbRagdollDriver;

class hkbRagdollDriver
{
public:
    // src: PC_PDB_2019 0x141ed52a0
    void extractRagdollPose(const hkbContext&, hkbGeneratorOutput&, bool, int, int, int);
private:
    // src: PC_PDB_2019 0x141700e70
    void extractRagdollPoseInternal(const hkbContext&, hkbGeneratorOutput&, float, float, bool, bool, int, int, int);
};

// src: PC_PDB_2019 0x141ed52a0 (function name)
// src: PDB 1.10.155 (parameter names)
void hkbRagdollDriver::extractRagdollPose(const hkbContext& context, hkbGeneratorOutput& out, bool computeWorldFromModel, int poseMatchingBone0, int poseMatchingBone1, int poseMatchingBone2)
{
    extractRagdollPoseInternal(context, out, 0.0, 0.0, false, computeWorldFromModel, poseMatchingBone0, poseMatchingBone1, poseMatchingBone2);
}
