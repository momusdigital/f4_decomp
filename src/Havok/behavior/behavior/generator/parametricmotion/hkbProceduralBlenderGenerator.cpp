// Functions of Havok/behavior/behavior/generator/parametricmotion/hkbProceduralBlenderGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstdint>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "types/hkbNodeInfo.h"

// @f4 0x141a661a0  Havok/behavior/behavior/generator/parametricmotion/hkbProceduralBlenderGenerator.cpp:19
namespace ns_hkbProceduralBlenderGenerator_ctor_hkbNodeType {
struct hkbProceduralBlenderGenerator;

struct hkbProceduralBlenderGenerator
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    int8_t pad51[0x27];
    void* m78; // +0x78
    uint8_t pad80[8];
    void* m_blender; // +0x88
};

extern unsigned char hkbGenerator_vftable[];
extern unsigned char hkbProceduralBlenderGenerator_vftable[];
void hkbGeneratorPartitionInfo_ctor(void*);
void hkbNode_ctor_hkbNodeType(void*);

void* hkbProceduralBlenderGenerator_ctor_hkbNodeType(hkbProceduralBlenderGenerator* apArg1)
{
    hkbNode_ctor_hkbNodeType(apArg1);
    apArg1->m0 = hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor(&apArg1->m50);
    apArg1->m78 = 0;
    apArg1->m0 = hkbProceduralBlenderGenerator_vftable;
    (&apArg1->m_blender)[0] = 0;
    return apArg1;
}
}   // namespace ns_hkbProceduralBlenderGenerator_ctor_hkbNodeType

// @f4 0x141a661f0  Havok/behavior/behavior/generator/parametricmotion/hkbProceduralBlenderGenerator.cpp:22
namespace ns_hkbProceduralBlenderGenerator_dtor {
struct hkbProceduralBlenderGenerator;

struct hkbProceduralBlenderGenerator
{
    void* m0; // +0x0
    uint8_t pad8[0x80];
    void* m88; // +0x88
};

extern unsigned char hkbProceduralBlenderGenerator_vftable[];
void hkbGenerator_dtor(void*);
void* hkbProceduralBlenderGenerator_cleanup(hkbProceduralBlenderGenerator*);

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

void hkbProceduralBlenderGenerator_dtor(hkbProceduralBlenderGenerator* apArg1)
{
    apArg1->m0 = hkbProceduralBlenderGenerator_vftable;
    hkbProceduralBlenderGenerator_cleanup(apArg1);
    if (apArg1->m88 != 0)
    {
        HkRemoveReference(apArg1->m88);
    }
    apArg1->m88 = 0;
    hkbGenerator_dtor(apArg1);
}
}   // namespace ns_hkbProceduralBlenderGenerator_dtor

// @f4 0x141a66270  Havok/behavior/behavior/generator/parametricmotion/hkbProceduralBlenderGenerator.cpp:29
namespace ns_hkbProceduralBlenderGenerator_ctor_hkFinishLoadedObjectFlag {
struct hkbProceduralBlenderGenerator;

struct hkbProceduralBlenderGenerator
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
};

extern unsigned char hkbGenerator_vftable[];
extern unsigned char hkbProceduralBlenderGenerator_vftable[];
void hkbGeneratorPartitionInfo_ctor(void*);
void hkbNode_ctor_hkFinishLoadedObjectFlag(void*);

void* hkbProceduralBlenderGenerator_ctor_hkFinishLoadedObjectFlag(hkbProceduralBlenderGenerator* apArg1)
{
    hkbNode_ctor_hkFinishLoadedObjectFlag(apArg1);
    apArg1->m0 = hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor(&apArg1->m50);
    apArg1->m0 = hkbProceduralBlenderGenerator_vftable;
    return apArg1;
}
}   // namespace ns_hkbProceduralBlenderGenerator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141a662b0  Havok/behavior/behavior/generator/parametricmotion/hkbProceduralBlenderGenerator.cpp:34
namespace ns_hkbProceduralBlenderGenerator_ctor {
struct hkbProceduralBlenderGenerator;
struct Object2;

struct hkbProceduralBlenderGenerator
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x27];
    void* m78; // +0x78
    uint8_t pad80[0x8];
    void* m88; // +0x88
};

struct Object2
{
    uint8_t pad0[0x88];
    void* m88; // +0x88
};

extern unsigned char hkbGenerator_vftable[];
extern unsigned char hkbProceduralBlenderGenerator_vftable[];
void hkbGeneratorPartitionInfo_ctor(void*);
void hkbNode_ctor(void*, void*);

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void* hkbProceduralBlenderGenerator_ctor(hkbProceduralBlenderGenerator* apArg1, Object2* other)
{
    hkbNode_ctor(apArg1, other);
    apArg1->m0 = hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor(&apArg1->m50);
    apArg1->m0 = hkbProceduralBlenderGenerator_vftable;
    apArg1->m78 = 0;
    if (other->m88 != 0)
    {
        HkAddReference(other->m88);
    }
    apArg1->m88 = other->m88;
    return apArg1;
}
}   // namespace ns_hkbProceduralBlenderGenerator_ctor

// @f4 0x141a66350  Havok/behavior/behavior/generator/parametricmotion/hkbProceduralBlenderGenerator.cpp:37
namespace ns_hkbProceduralBlenderGenerator_activate {
struct hkbProceduralBlenderGenerator;

struct hkbProceduralBlenderGenerator
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(void*);
};

void hkbProceduralBlenderGenerator_updateWeights(hkbProceduralBlenderGenerator*, void*);

void hkbProceduralBlenderGenerator_activate(hkbProceduralBlenderGenerator* apArg1, void* context)
{
    apArg1->vf14(context);
    hkbProceduralBlenderGenerator_updateWeights(apArg1, context);
}
}   // namespace ns_hkbProceduralBlenderGenerator_activate

// @f4 0x141a66390  Havok/behavior/behavior/generator/parametricmotion/hkbProceduralBlenderGenerator.cpp:45
namespace ns_hkbProceduralBlenderGenerator_getMaxNumChildren {
struct Vtable {
    void* pad0[30];
    void (*unkf0)(void* self);
};

struct hkbProceduralBlenderGenerator {
    Vtable* vtable;
};

int hkbProceduralBlenderGenerator_getMaxNumChildren(hkbProceduralBlenderGenerator* self, uint8_t flags) {
    if (flags & 1)
        return 1;
    return ((int (*)(void*))self->vtable->unkf0)(self);
}
}   // namespace ns_hkbProceduralBlenderGenerator_getMaxNumChildren

// @f4 0x141a663b0  Havok/behavior/behavior/generator/parametricmotion/hkbProceduralBlenderGenerator.cpp:57
#pragma push_macro("s_alloc")
namespace ns_hkbProceduralBlenderGenerator_getChildren {
#define s_alloc hkContainerHeapAllocator_s_alloc
class hkbNode;
struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
  hkbNodeChildInfo()
      : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false),
        m_stopped(false) {}
};
class hkbNode : public hkReferencedObject {
public:
  struct ChildrenInfo {
    hkArray<hkbNodeChildInfo> &m_childInfos;
  };
};
class hkbGenerator : public hkbNode {
  char m_generatorState[120];
};
class hkbBlenderGenerator;
class hkbProceduralBlenderGenerator : public hkbGenerator {
public:
  hkbBlenderGenerator *m_blender;
  virtual void getChildren(int flags, ChildrenInfo &childrenInfo);
  virtual void vpadx();
  virtual void vpady();
  virtual void vpad0();
  virtual void vpad1();
  virtual void vpad2();
  virtual void vpad3();
  virtual void vpad4();
  virtual void vpad5();
  virtual void vpad6();
  virtual void vpad7();
  virtual void vpad8();
  virtual void vpad9();
  virtual void vpad10();
  virtual void vpad11();
  virtual void vpad12();
  virtual void vpad13();
  virtual void vpad14();
  virtual void vpad15();
  virtual void vpad16();
  virtual void vpad17();
  virtual void vpad18();
  virtual void vpad19();
  virtual void vpad20();
  virtual void vpad21();
  virtual void vpad22();
  virtual int getNumGenerators() const;
  virtual hkbGenerator *getGenerator(int generatorIdx) const;
};

// src: PC_PDB_2019 0x141a663b0
void hkbProceduralBlenderGenerator::getChildren(int flags, ChildrenInfo &childrenInfo) {
  if (flags & 1) {
    if (m_blender) {
      hkbNodeChildInfo &info = childrenInfo.m_childInfos.expandOne();
      info.m_node = (hkbNode *)m_blender;
      info.m_syncToParent = true;
    }
  } else if (m_blender) {
    hkbNodeChildInfo &info = childrenInfo.m_childInfos.expandOne();
    info.m_node = (hkbNode *)m_blender;
  } else {
    for (int i = 0; i < getNumGenerators(); i++) {
      hkbNodeChildInfo &info = childrenInfo.m_childInfos.expandOne();
      info.m_node = getGenerator(i);
    }
  }
}
}   // namespace ns_hkbProceduralBlenderGenerator_getChildren
#pragma pop_macro("s_alloc")

// @f4 0x141a66590  Havok/behavior/behavior/generator/parametricmotion/hkbProceduralBlenderGenerator.cpp:86
// src: PC_PDB_2019 0x141a66590

class hkbCharacter;
class hkStringPtr;

// hkbProceduralBlenderGenerator, virtual function slot 13.
// Only the members this stub needs are declared here.
class hkbProceduralBlenderGenerator
{
public:
    virtual bool isValid(hkbCharacter const* character, hkStringPtr& errorString) const;
};

bool hkbProceduralBlenderGenerator::isValid(hkbCharacter const* character, hkStringPtr& errorString) const
{
    return true;
}

// @f4 0x141a665a0  Havok/behavior/behavior/generator/parametricmotion/hkbProceduralBlenderGenerator.cpp:92
namespace ns_hkbProceduralBlenderGenerator_precompute {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);
extern void hkStringPtr_ctor(uint64_t);
extern void hkStringPtr_dtor(uint64_t);
extern void hkbProceduralBlenderGenerator_createBlender(uint64_t, uint64_t);

void hkbProceduralBlenderGenerator_precompute(int64_t *self,uint64_t context)
{
  char value1;
  uint8_t buffer8 [8];

  hkStringPtr_ctor((uint64_t)(buffer8));
  value1 = (char)(((Callback3R)(*(uint64_t *)(*self + 0x68)))((uint64_t)(self), (uint64_t)(0), (uint64_t)(buffer8)));
  if (value1 != '\0') {
    hkbProceduralBlenderGenerator_createBlender((uint64_t)(self), (uint64_t)(context));
  }
  hkStringPtr_dtor((uint64_t)(buffer8));
  return;
}
}   // namespace ns_hkbProceduralBlenderGenerator_precompute

// @f4 0x141a66600  Havok/behavior/behavior/generator/parametricmotion/hkbProceduralBlenderGenerator.cpp:101
namespace ns_hkbProceduralBlenderGenerator_generate {
class hkbBlenderGenerator;
struct hkbProceduralBlenderGenerator {
    uint8_t unk00[0x88];
    hkbBlenderGenerator* m_blender;
};

struct Inner {
    uint8_t unk00[0x30];
    void** field30;
    uint8_t unk38[0x78 - 0x38];
    void* field78;
};

struct Inner78 {
    uint8_t unk00[0x20];
    void* field20;
};

struct Inner20 {
    uint8_t unk00[0x30];
    uint32_t field30;
    uint8_t unk34[0x38 - 0x34];
    void* field38;
};

struct Inner30 {
    void* field00;
};

struct Inner00 {
    uint8_t unk00[0x14];
    int16_t field14;
};

extern void hkbGeneratorOutputUtils_copyGeneratorOutput(void* dst, void* src);
extern void hkbReferencePoseGeneratorUtils_generateInternal(void* a, void* b, uint32_t c);

void hkbProceduralBlenderGenerator_generate(hkbProceduralBlenderGenerator* self, void** context, void** activeChildrenOutput, void* output)
{
    if (self->m_blender != 0)
    {
        void* src = *activeChildrenOutput;
        if (output == src)
            return;
        hkbGeneratorOutputUtils_copyGeneratorOutput(src, output);
        return;
    }

    Inner* inner = (Inner*)*context;
    Inner78* i78 = (Inner78*)inner->field78;
    Inner20* i20 = (Inner20*)i78->field20;
    Inner30* i30 = (Inner30*)inner->field30;
    Inner00* i00 = (Inner00*)i30->field00;
    void* p = (uint8_t*)i00 + i00->field14;
    hkbReferencePoseGeneratorUtils_generateInternal(p, i20->field38, i20->field30);
}
}   // namespace ns_hkbProceduralBlenderGenerator_generate

// @f4 0x141a66650  Havok/behavior/behavior/generator/parametricmotion/hkbProceduralBlenderGenerator.cpp:118
namespace ns_hkbProceduralBlenderGenerator_canRecycleOutput {
// hkbProceduralBlenderGenerator, virtual function slot 24: this generator's
// output is always safe to recycle.
struct hkbProceduralBlenderGenerator {
    virtual bool canRecycleOutput() const;
};

// src: PC_PDB_2019 0x141a66650
bool hkbProceduralBlenderGenerator::canRecycleOutput() const {
    return true;
}
}   // namespace ns_hkbProceduralBlenderGenerator_canRecycleOutput

// @f4 0x141a66660  Havok/behavior/behavior/generator/parametricmotion/hkbProceduralBlenderGenerator.cpp:123
namespace ns_hkbProceduralBlenderGenerator_updateSync {
// src: PC_PDB_2019 0x141a66660

namespace hkString {
void memCpy(void* destination, const void* value, int count);
}

struct hkbGeneratorSyncInfo {
    char m_pad00[0x80];
    void* m_data80;
    unsigned int m_value88;
    char m_value8c;
    char m_value8d;
    char m_value8e;
    char m_value8f;
    char m_pad90[0x10];
    int m_valuea0;
    unsigned int m_valuea4;
    hkbGeneratorSyncInfo() throw();
};

class hkbNode {
public:
    char m_pad00[0x78];
    hkbGeneratorSyncInfo* m_syncInfo;
};

class hkbBlenderGenerator : public hkbNode {
};

class hkbBehaviorGraph {
public:
    hkbNode* getNodeClone(hkbNode* node) const;
};

class hkbCharacter {
public:
    char m_pad00[0x80];
    hkbBehaviorGraph* m_rootBehavior;
};

class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    char m_pad10[0x50];
};

class hkbProceduralBlenderGenerator {
public:
    virtual void updateSync(hkbContext const& context);
    char m_pad08[0x70];
    hkbGeneratorSyncInfo* m_syncInfo;
    char m_pad80[8];
    hkbBlenderGenerator* m_blender;
};

typedef void (*MemSetFn)(void*, const void*, int);

void hkbProceduralBlenderGenerator::updateSync(hkbContext const& context)
{
    if (m_blender != 0) {
        hkbBehaviorGraph* behaviorGraph = context.m_rootBehavior;
        if (behaviorGraph == 0)
            behaviorGraph = context.m_character->m_rootBehavior;
        hkbNode* node = behaviorGraph->getNodeClone(m_blender);
        hkbGeneratorSyncInfo* source = node->m_syncInfo;
        struct Sync { hkbGeneratorSyncInfo* p; } sync = { m_syncInfo };
        if (sync.p == 0) {
            void* memory = hkMemoryRouter::getInstance().heap().blockAlloc(0xa8);
            sync.p = memory ? new (memory) hkbGeneratorSyncInfo() : 0;
            m_syncInfo = sync.p;
        }
        hkbGeneratorSyncInfo* info = m_syncInfo;
        ((MemSetFn)&hkString::memCpy)(info, source, sizeof(hkbGeneratorSyncInfo));
        info->m_value8e = 0;
    } else {
        if (m_syncInfo == 0) {
            void* memory = hkMemoryRouter::getInstance().heap().blockAlloc(0xa8);
            m_syncInfo = memory ? new (memory) hkbGeneratorSyncInfo() : 0;
        }
        hkbGeneratorSyncInfo* info = m_syncInfo;
        info->m_value8c = 0;
        info->m_data80 = 0;
        info->m_value88 = 0x3f800000;
        info->m_valuea4 = 0x3f800000;
        info->m_valuea0 = 0xbf800000;
    }
}
}   // namespace ns_hkbProceduralBlenderGenerator_updateSync

// @f4 0x141a66780  Havok/behavior/behavior/generator/parametricmotion/hkbProceduralBlenderGenerator.cpp:138
void hkbProceduralBlenderGenerator_updateWeights();

void hkbProceduralBlenderGenerator_preUpdate(void)
{
    hkbProceduralBlenderGenerator_updateWeights();
    return;
}

// @f4 0x141a66790  Havok/behavior/behavior/generator/parametricmotion/hkbProceduralBlenderGenerator.cpp:143
void hkbProceduralBlenderGenerator_destroyBlender();

void hkbProceduralBlenderGenerator_cleanup(void)
{
    hkbProceduralBlenderGenerator_destroyBlender();
    return;
}

// @f4 0x141a667a0  Havok/behavior/behavior/generator/parametricmotion/hkbProceduralBlenderGenerator.cpp:148
namespace ns_hkbProceduralBlenderGenerator_getBlender {
struct hkbProceduralBlenderGenerator;

class hkbBlenderGenerator;
struct hkbProceduralBlenderGenerator
{
    uint8_t pad0[0x88];
    hkbBlenderGenerator* m_blender; // +0x88
    hkbBlenderGenerator* getBlender();
};


hkbBlenderGenerator* hkbProceduralBlenderGenerator::getBlender()
{
    return m_blender;
}
}   // namespace ns_hkbProceduralBlenderGenerator_getBlender

// @f4 0x141a667b0  Havok/behavior/behavior/generator/parametricmotion/hkbProceduralBlenderGenerator.cpp:153
namespace ns_hkbProceduralBlenderGenerator_setBlender {
struct hkbProceduralBlenderGenerator;

class hkbBlenderGenerator;
struct hkbProceduralBlenderGenerator
{
    uint8_t pad0[136];
    void* m_blender; // +0x88
    void setBlender(hkbBlenderGenerator* apArg2);
};

struct hkReferencedObject
{
    virtual void vf0() throw();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    int m_memSizeAndRefCount; // +0x8
};

static inline void HkAddReference(void* p)
{
    hkReferencedObject* o = (hkReferencedObject*)p;
    if (((o->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
    {
        long* __restrict word = (long*)&o->m_memSizeAndRefCount;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    hkReferencedObject* o = (hkReferencedObject*)p;
    if (((o->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m_memSizeAndRefCount;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((0xffff & newVal) == 0)
        {
            o->deleteThisReferencedObject();
        }
    }
}

void hkbProceduralBlenderGenerator::setBlender(hkbBlenderGenerator* blender)
{
    if (0 != blender)
    {
        HkAddReference(blender);
    }
    if (m_blender != 0)
    {
        HkRemoveReference(m_blender);
    }
    m_blender = blender;
}
}   // namespace ns_hkbProceduralBlenderGenerator_setBlender

// @f4 0x141a66b30  Havok/behavior/behavior/generator/parametricmotion/hkbProceduralBlenderGenerator.cpp:194
namespace ns_hkbProceduralBlenderGenerator_destroyBlender {
class hkbBlenderGenerator : public hkReferencedObject {};
class hkbProceduralBlenderGenerator {
private:
    void destroyBlender();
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
    hkbBlenderGenerator* m_blender;   // 88
};

// src: PC_PDB_2019 0x141a66b30
void hkbProceduralBlenderGenerator::destroyBlender() {
    if (m_blender)
        m_blender->removeReference();
    m_blender = 0;
}
}   // namespace ns_hkbProceduralBlenderGenerator_destroyBlender

// @f4 0x141a66d90  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbBlenderGenerator_dtor {

class hkbBlenderGenerator : public hkReferencedObject
{
};

template <class T> class hkRefPtr
{
public:
	~hkRefPtr();
	T* m_pntr;
};

// src: PC_PDB_2019 0x141a66d90
template <>
hkRefPtr<hkbBlenderGenerator>::~hkRefPtr()
{
	if (m_pntr)
		m_pntr->removeReference();
	m_pntr = 0;
}
}   // namespace ns_hkRefPtr_hkbBlenderGenerator_dtor

// @f4 0x141a66df0  Havok/behavior/behavior/generator/parametricmotion/hkbProceduralBlenderGenerator.h:20
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbProceduralBlenderGenerator_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141a66e40  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkbBlenderGenerator_operator_assign {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141a66e40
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
}   // namespace ns_hkRefPtr_hkbBlenderGenerator_operator_assign

// @f4 0x141a66ef0
namespace ns_hkbProceduralBlenderGenerator_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbProceduralBlenderGenerator_dtor(void* self);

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
    hkbProceduralBlenderGenerator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbProceduralBlenderGenerator_scalar_deleting_dtor

// @f4 0x141a66f50  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkbNodeChildInfo_expandOne {
typedef unsigned short hkUint16;


class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // src: PC_PDB_2019 0x141a66f50
    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbNode;

struct hkbNodeChildInfo
{
    hkbNodeChildInfo() : m_node(0), m_nodeInfo(0), m_weight(0) {}

    hkbNode*     m_node;
    hkbNodeInfo* m_nodeInfo;
    int          m_weight;
};

template hkbNodeChildInfo& hkArrayBase<hkbNodeChildInfo>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkbNodeChildInfo_expandOne

// @f4 0x141a66fc0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkbNodeChildInfo_hkContainerHeapAllocator_expandOne {
class hkBool
{
public:
    hkBool() : m_bool(0) {}

private:
    char m_bool;
};

class hkbNode;

struct hkbNodeChildInfo
{
    hkbNodeChildInfo() : m_node(0), m_nodeClone(0) {}

    hkbNode* m_node;
    hkbNode* m_nodeClone;
    hkBool m_ignoreEvents;
    hkBool m_reset;
    hkBool m_syncToParent;
    hkBool m_stopped;
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};


template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x141a66fc0
template <>
hkbNodeChildInfo& hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkbNodeChildInfo));
    new (m_data + m_size) hkbNodeChildInfo;
    return m_data[m_size++];
}
}   // namespace ns_hkArray_hkbNodeChildInfo_hkContainerHeapAllocator_expandOne

// @f4 0x141a67030  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkbBlenderGenerator_setAndDontIncrementRefCount {

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141a67030
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbBlenderGenerator_setAndDontIncrementRefCount
