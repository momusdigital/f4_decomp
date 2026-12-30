// Functions of Havok/behavior/custom/generator/gamebryosequence/BGSGamebryoSequenceGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <float.h>
#include "shared/hkbGeneratorPartitionInfo.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"

// @f4 0x14171d710  Havok/behavior/custom/generator/gamebryosequence/BGSGamebryoSequenceGenerator.cpp:52
namespace ns_BGSGamebryoSequenceTrigger_ctor_char {
// src: PC_PDB_2019 0x14171d710
union PackedReferenceCount{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;};
class hkReferencedObject{public:virtual void slot0();virtual void slot1();virtual void getClassType();virtual void DeleteThis();PackedReferenceCount count;hkReferencedObject(){count.bits=(long)0xffff0001;}void Add(){if(count.words.size){long before,after;do{before=count.bits;PackedReferenceCount next;next.bits=before;++next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);}}void Drop(){if(count.words.size){long before,after;do{before=count.bits;PackedReferenceCount next;next.bits=before;--next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);if((unsigned short)after==0)DeleteThis();}}};
extern "C" __declspec(dllimport) void*__stdcall TlsGetValue(unsigned);extern unsigned hkMemoryRouter_s_memoryRouter;struct hkMemoryAllocator{virtual void slot0();virtual void*Allocate(size_t);};struct TLS{void*f0;void*f8;void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50; hkMemoryAllocator*pool;};
class hkbStringEventPayload:public hkReferencedObject{public:hkStringPtr m_data;static void*operator new(size_t n){return((TLS*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->pool->Allocate(n);}hkbStringEventPayload():hkReferencedObject(){}};
class hkbEventProperty{public:int m_id;hkReferencedObject*m_payload;hkbEventProperty(int id):m_id(id),m_payload(0){}void SetPayload(hkReferencedObject*value){if(value)value->Add();if(m_payload)m_payload->Drop();m_payload=value;}};
class BGSGamebryoSequenceTrigger{public:float m_fTime;hkbEventProperty m_Event;BGSGamebryoSequenceTrigger(float,int,const char*);};
BGSGamebryoSequenceTrigger::BGSGamebryoSequenceTrigger(float afTime,int aiEventID,const char*apPayload):m_fTime(afTime),m_Event(aiEventID){hkbStringEventPayload*payload=new hkbStringEventPayload;payload->m_data=apPayload;if(payload)payload->Add();if(m_Event.m_payload)m_Event.m_payload->Drop();m_Event.m_payload=payload;payload->Drop();}
}   // namespace ns_BGSGamebryoSequenceTrigger_ctor_char

// @f4 0x14171d980  Havok/behavior/custom/generator/gamebryosequence/BGSGamebryoSequenceGenerator.cpp:87
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_BGSGamebryoSequenceGenerator_ctor_hkFinishLoadedObjectFlag {
#define HK_DISABLE_MATH_CONSTRUCTORS
class hkbBindable:public hkReferencedObject {public:hkRefPtr<class hkbVariableBindingSet> m_variableBindingSet;hkArray<hkbBindable*> m_cachedBindables;hkBool m_areBindablesCached,m_hasEnableChanged;};
class hkbNode:public hkbBindable {public:hkUint64 m_userData;hkStringPtr m_name;hkUint16 m_id;hkInt8 m_cloneState;hkUint8 m_type;class hkbNodeInfo* m_nodeInfo;hkbNode(hkFinishLoadedObjectFlag);virtual ~hkbNode();};
class hkbGenerator:public hkbNode {public:hkbGeneratorPartitionInfo m_partitionInfo;class hkbGeneratorSyncInfo* m_syncInfo;char m_pad[4];hkbGenerator(hkFinishLoadedObjectFlag flag):hkbNode(flag){}virtual ~hkbGenerator();};
class BGSGamebryoSequenceTrigger {public:float m_fTime;hkbEventProperty m_Event;};
class BGSGamebryoSequenceGenerator:public hkbGenerator {public:char* m_pSequence;hkInt8 m_eBlendModeFunction;float m_fPercent;hkInt8 m_eUseTimePercentage;float m_fTimePercent;hkArray<BGSGamebryoSequenceTrigger> m_events;float m_fTime;hkBool m_bDelayedActivate,m_bLooping;BGSGamebryoSequenceGenerator(hkFinishLoadedObjectFlag);virtual ~BGSGamebryoSequenceGenerator();};
// src: PC_PDB_2019 0x14171d980
BGSGamebryoSequenceGenerator::BGSGamebryoSequenceGenerator(hkFinishLoadedObjectFlag flag):hkbGenerator(flag),m_fTime(-FLT_MAX),m_bDelayedActivate(false),m_bLooping(true){m_userData=0;if(flag.m_finishing)m_type=15;}
}   // namespace ns_BGSGamebryoSequenceGenerator_ctor_hkFinishLoadedObjectFlag
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14171da00  Havok/behavior/custom/generator/gamebryosequence/BGSGamebryoSequenceGenerator.cpp:114
struct BGSGamebryoSequenceTrigger {
    uint64_t m_unk00;
    uint64_t m_unk08;
    hkRefPtr<hkReferencedObject> m_payload;
};

class hkbGenerator {
public:
    virtual ~hkbGenerator();

    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    uint64_t m_unk50;
    uint64_t m_unk58;
    uint64_t m_unk60;
    uint64_t m_unk68;
    uint64_t m_unk70;
    uint64_t m_unk78;
    uint64_t m_unk80;
};

class BGSGamebryoSequenceGenerator : public hkbGenerator {
public:
    virtual ~BGSGamebryoSequenceGenerator();

    char* m_pSequence;
    signed char m_eBlendModeFunction;
    float m_fPercent;
    signed char m_eUseTimePercentage;
    float m_fTimePercent;
    hkArray<BGSGamebryoSequenceTrigger, hkContainerHeapAllocator> m_events;
    float m_fTime;
    bool m_bDelayedActivate;
    bool m_bLooping;
};

// src: PC_PDB_2019 0x14171da00
BGSGamebryoSequenceGenerator::~BGSGamebryoSequenceGenerator()
{
}
