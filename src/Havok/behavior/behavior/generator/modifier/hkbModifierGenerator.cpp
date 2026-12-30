// Functions of Havok/behavior/behavior/generator/modifier/hkbModifierGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkbContext.h"
#include <cstdint>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "hkbGeneratorOutput.h"
#include "fields/hkbModifierGenerator.h"
#include "enums/hkbNodeType.h"

// @f4 0x141eef6c0  Havok/behavior/behavior/generator/modifier/hkbModifierGenerator.cpp:31
namespace ns_hkbModifierGenerator_ctor_hkbModifier {
class hkbGenerator;
class hkbModifier;
struct hkbModifierGenerator;

struct hkbModifierGenerator
{
    void* m0;
    uint8_t pad8[0x28];
    __int64 m30;
    uint8_t pad38[0x18];
    unsigned char m50;
    uint8_t pad51[0x27];
    void* m78;
    uint8_t pad80[0x8];
    void* m88;
    void* m90;
};

extern unsigned char hkbGenerator_vftable[];
extern unsigned char hkbModifierGenerator_vftable[];
void hkbGeneratorPartitionInfo_ctor(void*);
void hkbNode_ctor_hkbNodeType(void*, int);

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

void* hkbModifierGenerator_ctor_hkbModifier(hkbModifierGenerator* apArg1, hkbModifier* modifier, hkbGenerator* generator)
{
    hkbNode_ctor_hkbNodeType(apArg1, HKB_NODE_TYPE_MODIFIER_GENERATOR);
    apArg1->m0 = hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor(&apArg1->m50);
    apArg1->m78 = 0;
    apArg1->m0 = hkbModifierGenerator_vftable;
    if (modifier != 0)
    {
        HkAddReference(modifier);
    }
    apArg1->m88 = modifier;
    if (generator != 0)
    {
        HkAddReference(generator);
    }
    (&apArg1->m90)[0] = generator;
    apArg1->m30 |= 1;
    return apArg1;
}
}   // namespace ns_hkbModifierGenerator_ctor_hkbModifier

// @f4 0x141eef790  Havok/behavior/behavior/generator/modifier/hkbModifierGenerator.cpp:41
namespace ns_hkbModifierGenerator_ctor_2 {

class hkbNode_ctor_
{
public:
    hkbNode_ctor_(const hkbNode_ctor_& other) throw();
    virtual void Update();

    uint8_t pad08[0x30 - 0x08];
    uint64_t m_flags;               // 0x30
    uint8_t pad38[0x50 - 0x38];
};

class hkbGeneratorPartitionInfo_ctor_
{
public:
    hkbGeneratorPartitionInfo_ctor_() throw();
    unsigned char info[0x28];
    void* m_partition78;    // 0x78
    unsigned char tail[0x8];
};

// src: RTTI.
class hkbGenerator : public hkbNode_ctor_
{
public:
    hkbGenerator(const hkbGenerator& other) throw() : hkbNode_ctor_(other) { m_partitionInfo.m_partition78 = 0; }
    virtual void Update();
public:
    hkbGeneratorPartitionInfo_ctor_ m_partitionInfo;    // 0x50
};


// src: RTTI.
class hkbModifierGenerator : public hkbGenerator
{
public:
    hkbModifierGenerator(const hkbModifierGenerator& modGen) throw();
    virtual void Update();

    hkRefPtr<hkReferencedObject> m_modifier;   // 0x88
    hkRefPtr<hkReferencedObject> m_generator;  // 0x90
};

// src: PC_PDB_2019 0x141eef790
hkbModifierGenerator::hkbModifierGenerator(const hkbModifierGenerator& modGen) throw()
    : hkbGenerator(modGen), m_modifier(modGen.m_modifier), m_generator(modGen.m_generator)
{
    m_flags |= 1;
}
}   // namespace ns_hkbModifierGenerator_ctor_2

// @f4 0x141eef870  Havok/behavior/behavior/generator/modifier/hkbModifierGenerator.cpp:64
namespace ns_hkbModifierGenerator_dtor {
struct hkbModifierGenerator;

struct hkbModifierGenerator
{
    void* m0;
    uint8_t pad8[0x80];
    void* m88;
    void* m90;
};

extern unsigned char hkbModifierGenerator_vftable[];
void hkbGenerator_dtor(void*);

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

void hkbModifierGenerator_dtor(hkbModifierGenerator* apArg1)
{
    apArg1->m0 = hkbModifierGenerator_vftable;
    if ((&apArg1->m90)[0] != 0)
    {
        HkRemoveReference((&apArg1->m90)[0]);
    }
    apArg1->m90 = 0;
    if ((&apArg1->m88)[0] != 0)
    {
        HkRemoveReference((&apArg1->m88)[0]);
    }
    apArg1->m88 = 0;
    hkbGenerator_dtor(apArg1);
}
}   // namespace ns_hkbModifierGenerator_dtor

// @f4 0x141eef940  Havok/behavior/behavior/generator/modifier/hkbModifierGenerator.cpp:68
namespace ns_hkbModifierGenerator_getChildren {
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
class hkbModifier : public hkbNode {
  char m_modifierState[0x38];
};
class hkbModifierGenerator : public hkbGenerator {
public:
  hkbGenerator *m_generator;
  hkbModifier *m_modifier;
  virtual void getChildren(int flags, ChildrenInfo &childrenInfo);
};

// src: PC_PDB_2019 0x141eef940
void hkbModifierGenerator::getChildren(int flags, ChildrenInfo &childrenInfo) {
  if (m_modifier) {
    childrenInfo.m_childInfos.setSize(1);
    childrenInfo.m_childInfos[0].m_node = m_modifier;
    if (flags & 1)
      childrenInfo.m_childInfos[0].m_syncToParent = true;
  }
  if (!(flags & 4) && m_generator) {
    int index = childrenInfo.m_childInfos.getSize();
    childrenInfo.m_childInfos.setSize(index + 1);
    childrenInfo.m_childInfos[index].m_node = m_generator;
    if (flags & 1)
      childrenInfo.m_childInfos[index].m_syncToParent = false;
  }
}
}   // namespace ns_hkbModifierGenerator_getChildren

// @f4 0x141eefb00  Havok/behavior/behavior/generator/modifier/hkbModifierGenerator.cpp:99
extern void hkStringPtr_operator_assign_char(uint64_t, uint64_t);

uint8_t hkbModifierGenerator_isValid(int64_t self,uint64_t character,uint64_t errorString)
{
  if (*(int64_t *)&((fields::hkbModifierGenerator *)self)->m_generator_m_pntr == 0) {
    hkStringPtr_operator_assign_char((uint64_t)(errorString), (uint64_t)("You must specify a child generator."));
    return 0;
  }
  if (*(int64_t *)&((fields::hkbModifierGenerator *)self)->m_modifier_m_pntr == 0) {
    hkStringPtr_operator_assign_char((uint64_t)(errorString), (uint64_t)("You must specify a child modifier."));
    return 0;
  }
  return 1;
}

// @f4 0x141eefb60  Havok/behavior/behavior/generator/modifier/hkbModifierGenerator.cpp:116
namespace ns_hkbModifierGenerator_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbModifierGenerator_ctor(uint64_t, uint64_t);

void hkbModifierGenerator_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x98));
  if (value1 == 0) {
    return;
  }
  hkbModifierGenerator_ctor((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbModifierGenerator_cloneNode

// @f4 0x141eefbb0  Havok/behavior/behavior/generator/modifier/hkbModifierGenerator.cpp:129
namespace ns_hkbModifierGenerator_generate {
extern "C" unsigned int hkMonitorStream_m_instance;
extern "C" char str_Et[];

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" void hkbGeneratorOutputUtils_copyGeneratorOutput(const void* source, void* destination);
extern "C" void hkbModifierUtils_modify(const void* context, void* modifier, void* output, float delta);

struct TraceEntry
{
    const char* name;
    int cycles;
    uint8_t padc[0x4];
    uint8_t next;
};

struct TraceOwner
{
    uint8_t pad0[0x8];
    TraceEntry* current;
    uint8_t pad10[0x8];
    TraceEntry* end;
};


class hkbModifier
{
};

class hkbModifierGenerator
{
public:
    virtual void generate(const hkbContext& context, const hkbGeneratorOutput** outputs,
        hkbGeneratorOutput& output, float delta) const;

private:
    uint8_t pad8[0x80];
    hkbModifier* modifier;
};

void hkbModifierGenerator::generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput,
    hkbGeneratorOutput& output, float timeOffset) const
{
    TraceOwner* owner1 = (TraceOwner*)TlsGetValue(static_cast<unsigned long>(hkMonitorStream_m_instance));
    TraceEntry* entry1 = owner1->current;
    if (entry1 < owner1->end)
    {
        entry1->name = "TthkbModifierGenerator::generate";
        entry1->cycles = (int)__rdtsc();
        owner1->current = (TraceEntry*)&entry1->next;
    }

    if (&output != *activeChildrenOutput)
    {
        TraceOwner* owner2 = (TraceOwner*)TlsGetValue(static_cast<unsigned long>(hkMonitorStream_m_instance));
        TraceEntry* entry2 = owner2->current;
        if (entry2 < owner2->end)
        {
            entry2->name = "Ttcopy output";
            entry2->cycles = (int)__rdtsc();
            owner2->current = (TraceEntry*)&entry2->next;
        }

        hkbGeneratorOutputUtils_copyGeneratorOutput(*activeChildrenOutput, &output);

        TraceOwner* owner3 = (TraceOwner*)TlsGetValue(static_cast<unsigned long>(hkMonitorStream_m_instance));
        TraceEntry* entry3 = owner3->current;
        if (entry3 < owner3->end)
        {
            entry3->name = str_Et;
            entry3->cycles = (int)__rdtsc();
            owner3->current = (TraceEntry*)&entry3->next;
        }
    }

    if (modifier != nullptr)
    {
        TraceOwner* owner4 = (TraceOwner*)TlsGetValue(static_cast<unsigned long>(hkMonitorStream_m_instance));
        TraceEntry* entry4 = owner4->current;
        if (entry4 < owner4->end)
        {
            entry4->name = "Ttcall modify";
            entry4->cycles = (int)__rdtsc();
            owner4->current = (TraceEntry*)&entry4->next;
        }

        hkbModifierUtils_modify(&context, modifier, &output, timeOffset);

        TraceOwner* owner5 = (TraceOwner*)TlsGetValue(static_cast<unsigned long>(hkMonitorStream_m_instance));
        TraceEntry* entry5 = owner5->current;
        if (entry5 < owner5->end)
        {
            entry5->name = str_Et;
            entry5->cycles = (int)__rdtsc();
            owner5->current = (TraceEntry*)&entry5->next;
        }
    }

    TraceOwner* owner6 = (TraceOwner*)TlsGetValue(static_cast<unsigned long>(hkMonitorStream_m_instance));
    TraceEntry* entry6 = owner6->current;
    if (entry6 < owner6->end)
    {
        entry6->name = str_Et;
        entry6->cycles = (int)__rdtsc();
        owner6->current = (TraceEntry*)&entry6->next;
    }
}
}   // namespace ns_hkbModifierGenerator_generate

// @f4 0x141eefd70  Havok/behavior/behavior/generator/modifier/hkbModifierGenerator.cpp:158
namespace ns_hkbModifierGenerator_updateSync {
struct hkbContext;
struct hkbCharacter;
struct hkbModifierGenerator;
struct Object4;
struct hkMemoryAllocator;
struct Object6;
struct hkbGeneratorSyncInfo;
struct hkbBehaviorGraph;

struct hkbContext
{
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
};

struct hkbCharacter
{
    uint8_t pad0[0x80];
    hkbBehaviorGraph* m_behaviorGraph;
};

struct hkbModifierGenerator
{
    uint8_t pad0[0x78];
    hkbGeneratorSyncInfo* m78;
    uint8_t pad80[0x8];
    void* m_modifier;
    void* m90;
};

struct Object4
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58;
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void* blockAlloc(int);
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables();
    virtual void copyVariablesToMembers();
    virtual void copyVariableToEnable();
    virtual void activate();
    virtual void update();
    virtual void handleEvent();
    virtual void deactivate();
    virtual void getMaxNumChildren();
    virtual void getChildren();
    virtual unsigned char isValid(void*, void*);
    virtual void precompute();
    virtual void cloneNode();
    virtual void createInternalState();
    virtual void getInternalState();
    virtual void getInternalStateUser();
    virtual void setInternalState();
    virtual void setInternalStateUser();
    virtual void getActiveEvents();
    virtual void getActiveVariablesSpecial();
    virtual void modify();
    virtual void predictiveModify();
    virtual void* modifySyncInfo(hkbContext*, void*);
    uint8_t pad8[0x48];
    unsigned char m_enable_m_bool;
    uint8_t pad51[0x27];
    void* m78;
};

struct hkbGeneratorSyncInfo
{
    uint8_t pad0[0x8e];
    unsigned char m_isMirrored;
};

struct hkbBehaviorGraph
{
    uint8_t pad0[0x1ae];
    unsigned char m_checkNodeValidity;
};

extern int hkMemoryRouter_s_memoryRouter;
extern void* (*imp_TlsGetValue)(int);
void* hkStringPtr_ctor(void*);
void* hkStringPtr_dtor(void*);
void* hkString_memCpy(void*, void*, int);
Object6* hkbBehaviorGraph_getNodeClone(void*, void*);
void* hkbGeneratorSyncInfo_ctor(void*);

void hkbModifierGenerator_updateSync(hkbModifierGenerator* apArg1, hkbContext* context)
{
    __int64 tmp;
    void* value;
    Object4* result;
    void* result2;
    void* value5;
    void* result3;
    hkbGeneratorSyncInfo* value6;
    Object6* result4;
    void* result5;
    void* value16;
    void* value9;
    Object6* result6;
    void* result7;
    hkbBehaviorGraph* value12;
    unsigned char result8;
    void* result9;
    void* result10;

    value = context->m_rootBehavior;
    if (context->m_rootBehavior == 0)
    {
        value = context->m_character->m_behaviorGraph;
    }
    if (apArg1->m78 == 0)
    {
        result = (Object4*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2 = result->m58->blockAlloc(0xa8);
        value5 = result2;
        if (result2 != 0)
        {
            result3 = hkbGeneratorSyncInfo_ctor(result2);
            value5 = result3;
        }
        apArg1->m78 = (hkbGeneratorSyncInfo*)value5;
    }
    value6 = apArg1->m78;
    result4 = (Object6*)(hkbBehaviorGraph_getNodeClone(value, apArg1->m90));
    result5 = hkString_memCpy(value6, result4->m78, 0xa8);
    value6->m_isMirrored = 0;
    value16 = apArg1;
    if (apArg1->m_modifier != 0)
    {
        value9 = context->m_rootBehavior;
        if (context->m_rootBehavior == 0)
        {
            value9 = context->m_character->m_behaviorGraph;
        }
        result6 = (Object6*)(hkbBehaviorGraph_getNodeClone(value9, apArg1->m_modifier));
        if (result6->m_enable_m_bool != 0)
        {
            result7 = hkStringPtr_ctor(&tmp);
            value12 = context->m_rootBehavior ? context->m_rootBehavior : context->m_character->m_behaviorGraph;
            if (value12->m_checkNodeValidity != 0)
            {
                result8 = result6->isValid(context->m_character, &tmp);
                if (result8 == 0)
                {
                    goto L_106;
                }
            }
            result9 = result6->modifySyncInfo(context, value6);
            L_106: ;
            result10 = hkStringPtr_dtor(&tmp);
        }
        value16 = result6;
    }
}
}   // namespace ns_hkbModifierGenerator_updateSync

// @f4 0x141eefea0  Havok/behavior/behavior/generator/modifier/hkbModifierGenerator.cpp:183
namespace ns_hkbModifierGenerator_computePartitionInfo {
struct Object;
struct hkbModifierGenerator;
struct Object3;
struct Object4;
struct Object5;
struct hkbModifier;
struct hkbContext;
struct hkbCharacter;
struct hkbBehaviorGraph;

struct Object
{
    Object3* m0; // +0x0
};

struct hkbModifierGenerator
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0x37];
    void* m88; // +0x88
};

struct Object3
{
    uint8_t pad0[0x8];
    Object4* m8; // +0x8
    uint8_t pad10[0x10];
    hkbModifier* m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x50];
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
    int m5c; // +0x5c
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
    int m70; // +0x70
    int m74; // +0x74
};

struct Object5
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
};

struct hkbModifier
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables();
    virtual void copyVariablesToMembers();
    virtual void copyVariableToEnable();
    virtual void activate();
    virtual void update();
    virtual void handleEvent();
    virtual void deactivate();
    virtual void getMaxNumChildren();
    virtual void getChildren();
    virtual unsigned char isValid(void*, void*);
    virtual void precompute();
    virtual void cloneNode();
    virtual void createInternalState();
    virtual void getInternalState();
    virtual void getInternalStateUser();
    virtual void setInternalState();
    virtual void setInternalStateUser();
    virtual void getActiveEvents();
    virtual void getActiveVariablesSpecial();
    virtual void modify();
    virtual void predictiveModify();
    virtual void modifySyncInfo();
    virtual void* modifyPartitionInfo(void*, Object5*);
    uint8_t pad8[0x48];
    unsigned char m_enable; // +0x50
};

struct hkbContext
{
    hkbCharacter* m_character; // +0x0
    hkbBehaviorGraph* m_rootBehavior; // +0x8
};

struct hkbCharacter
{
    uint8_t pad0[0x80];
    hkbBehaviorGraph* m_behaviorGraph_m_pntr; // +0x80
};

struct hkbBehaviorGraph
{
    uint8_t pad0[0x1ae];
    unsigned char m_checkNodeValidity; // +0x1ae
};

void* hkStringPtr_ctor(void*, Object*, void*, void*);
void* hkStringPtr_dtor(void*);

void hkbModifierGenerator_computePartitionInfo(hkbModifierGenerator* apArg1, Object* activeChildren, hkbContext* context)
{
    __int64 tmp;
    Object5* sub;
    Object4* value2;
    void* value9;
    hkbModifier* value3;
    void* result;
    hkbBehaviorGraph* value5;
    unsigned char result2;
    void* result3;
    void* result4;
    sub = (Object5*)&apArg1->m50;
    value2 = activeChildren->m0->m8;
    sub->m0 = activeChildren->m0->m8->m50;
    sub->m4 = value2->m54;
    sub->m8 = value2->m58;
    sub->mc = value2->m5c;
    sub->m10 = value2->m60;
    sub->m14 = value2->m64;
    sub->m18 = value2->m68;
    sub->m1c = value2->m6c;
    sub->m20 = value2->m70;
    sub->m24 = value2->m74;
    if (apArg1->m88 != 0)
    {
        value9 = activeChildren->m0->m20;
        if (activeChildren->m0->m20->m_enable != 0)
        {
            value3 = activeChildren->m0->m20;
            result = hkStringPtr_ctor(&tmp, activeChildren, context, value2);
            value5 = context->m_rootBehavior;
            if (context->m_rootBehavior == 0)
            {
                value5 = context->m_character->m_behaviorGraph_m_pntr;
            }
            if (value5->m_checkNodeValidity != 0)
            {
                result2 = value3->isValid(context->m_character, &tmp);
                if (result2 == 0)
                {
                    goto L_c6;
                }
            }
            result3 = value3->modifyPartitionInfo(context, sub);
            L_c6: ;
            result4 = hkStringPtr_dtor(&tmp);
            value9 = value3;
        }
    }
}
}   // namespace ns_hkbModifierGenerator_computePartitionInfo

// @f4 0x141eeff90  Havok/behavior/behavior/generator/modifier/hkbModifierGenerator.cpp:121
// Constant affirmative answer for the interior-cell world location query.
bool hkbModifierGenerator_canRecycleOutput()
{
    return true;
}

// @f4 0x141eeffa0  Havok/behavior/behavior/generator/modifier/hkbModifierGenerator.cpp:206
namespace ns_hkbModifierGenerator_setModifier {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;



class hkbModifier : public hkReferencedObject
{
};

class hkbModifierGenerator : public hkReferencedObject
{
public:
    void setModifier(hkbModifier* mod);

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
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t m_syncInfo;
    uint64_t unk080;
    hkRefPtr<hkbModifier> m_modifier;
};

// src: PC_PDB_2019 0x141eeffa0
void hkbModifierGenerator::setModifier(hkbModifier* mod)
{
    m_modifier = mod;
}
}   // namespace ns_hkbModifierGenerator_setModifier

// @f4 0x141ef0030  Havok/behavior/behavior/generator/modifier/hkbModifierGenerator.cpp:211
namespace ns_hkbModifierGenerator_setGenerator {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;



class hkbGenerator : public hkReferencedObject
{
};

class hkbModifierGenerator : public hkReferencedObject
{
public:
    void setGenerator(hkbGenerator* gen);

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
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t m_syncInfo;
    uint64_t unk080;
    uint64_t m_modifier_m_pntr;
    hkRefPtr<hkbGenerator> m_generator;
};

// src: PC_PDB_2019 0x141ef0030
void hkbModifierGenerator::setGenerator(hkbGenerator* gen)
{
    m_generator = gen;
}
}   // namespace ns_hkbModifierGenerator_setGenerator

// @f4 0x141ef00c0  Havok/behavior/behavior/generator/modifier/hkbModifierGenerator.cpp:51

extern "C" void hkbNode_ctor_hkFinishLoadedObjectFlag(void* object);
extern "C" void hkbGeneratorPartitionInfo_ctor(void* object);
extern "C" void* hkbGenerator_vftable;   // hkbGenerator vtable
extern "C" void* hkbModifierGenerator_vftable;   // hkbModifierGenerator vtable

class hkbModifierGenerator {
public:
    hkbModifierGenerator(hkFinishLoadedObjectFlag flag);

    void* m_vtable;         // +0x00
    char m_pad1[0x30 - 8];  // +0x08 .. +0x2f
    unsigned __int64 m_flags; // +0x30
    char m_pad2[0x43 - 0x38]; // +0x38 .. +0x42
    unsigned char m_type;   // +0x43
    char m_pad3[0x50 - 0x44]; // +0x44 .. +0x4f
    char m_partitionInfo[8]; // +0x50
};

// src: PC_PDB_2019 0x141ef00c0
hkbModifierGenerator::hkbModifierGenerator(hkFinishLoadedObjectFlag flag)
{
    hkbNode_ctor_hkFinishLoadedObjectFlag(this);
    m_vtable = &hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor(m_partitionInfo);
    m_vtable = &hkbModifierGenerator_vftable;
    if (flag.m_finishing)
        m_type = 6;
    m_flags |= 1;
}

// @f4 0x141ef01b0  Havok/behavior/behavior/generator/modifier/hkbModifierGenerator.h:25
namespace ns_hkbModifierGenerator_operator_new {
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

void hkbModifierGenerator_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbModifierGenerator_operator_new

// @f4 0x141ef01e0  Havok/behavior/behavior/generator/modifier/hkbModifierGenerator.h:25
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbModifierGenerator_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ef0230  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkbModifier_operator_assign_hkbModifierGenerator {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141ef0230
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
}   // namespace ns_hkRefPtr_hkbModifier_operator_assign_hkbModifierGenerator

// @f4 0x141ef02c0
namespace ns_hkbModifierGenerator_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbModifierGenerator_dtor(void* self);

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
    hkbModifierGenerator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x98 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbModifierGenerator_scalar_deleting_dtor
