// Functions of Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <limits.h>
#include <new>
#include <xmmintrin.h>
#include <cstdint>
#include "BSTArray.h"
#include "shared/HashSlot.h"
#include "shared/SharedObject.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"
#include "shared/hkSignal.h"
#include "shared/hkStringMapOperations.h"
#include "hknpCollisionTypes.h"
#include "shared/hkbVariableValue.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"
#include "types/hkbSymbolLinker.h"
#include "types/hkbSymbolIdMap.h"
#include "types/hkbEventPayload.h"
#include "types/hkbBehaviorGraphData.h"
#include "shared/hkPseudoRandomGenerator.h"

// @f4 0x1418b1cc0  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:49
namespace ns_hkbBehaviorLinkingUtils_linkCharacterAndBehaviors_hkbBehaviorGraph {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, uint32_t size);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
inline hkMemoryAllocator& GetAllocator() { return hkContainerHeapAllocator_s_alloc; }

struct ScrapArray {
    void* data;
    uint32_t size;
    int32_t capacity;
    ScrapArray() : data(0), size(0), capacity(0x80000000) {}
    uint32_t Count() const { return capacity & 0x3fffffff; }
};

struct Entry { uint64_t a; uint64_t b; };
struct hkbBehaviorGraph {
    uint8_t pad[0x1ab];
    uint8_t m_isLinked;
};

class hkbCharacterStringData;
struct hkbCharacterData {
    uint8_t pad[0xb0];
    hkbCharacterStringData* m_stringData;
};

struct hkbCharacterSetup {
    uint8_t pad[0x40];
    hkbCharacterData* m_data;
};

struct hkbCharacter {
    uint8_t pad[0x78];
    hkbCharacterSetup* m_setup;
};

void hkbBehaviorLinkingUtils_linkCharacterProperties(hkbCharacterSetup* m, void* a);
void hkbBehaviorLinkingUtils_linkBehavior(hkbBehaviorGraph* item, void* a, void* b, void* c, void* d);
void hkbBehaviorLinkingUtils_linkClipBindings(void* table, hkbBehaviorGraph* item, ScrapArray* out);

void hkbBehaviorLinkingUtils_linkCharacterAndBehaviors_hkbBehaviorGraph(hkbCharacter& character, hkbBehaviorGraph* templateBehavior, hkbSymbolLinker* attributeLinker, hkbSymbolLinker* variableLinker, hkbSymbolLinker* eventLinker, hkbSymbolLinker* characterPropertyLinker)
{
    if (!templateBehavior) return;
    hkbCharacterSetup* m = character.m_setup;
    if (templateBehavior->m_isLinked) return;
    hkbBehaviorLinkingUtils_linkCharacterProperties(m, characterPropertyLinker);
    hkbBehaviorLinkingUtils_linkBehavior(templateBehavior, attributeLinker, variableLinker, eventLinker, characterPropertyLinker);
    hkbCharacterData* inner = m->m_data;
    ScrapArray clipsFailingToBind;
    hkbBehaviorLinkingUtils_linkClipBindings(inner->m_stringData, templateBehavior, &clipsFailingToBind);
    int32_t cap = clipsFailingToBind.capacity;
    clipsFailingToBind.size = 0;
    if (cap >= 0)
        GetAllocator().Free(clipsFailingToBind.data, ((uint32_t)cap & 0x3fffffff) * sizeof(Entry));
}
}   // namespace ns_hkbBehaviorLinkingUtils_linkCharacterAndBehaviors_hkbBehaviorGraph

// @f4 0x1418b1db0  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:39
namespace ns_hkbBehaviorLinkingUtils_linkCharacterAndBehaviors {
struct hkbCharacter;

struct hkbCharacter
{
	char pad00[0x80];
	unsigned __int64 m_behaviorGraph;
};

void hkbBehaviorLinkingUtils_linkCharacterAndBehaviors_hkbBehaviorGraph(hkbCharacter*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void hkbBehaviorLinkingUtils_linkCharacterAndBehaviors(hkbCharacter& character, unsigned __int64 attributeLinker, unsigned __int64 variableLinker, unsigned __int64 eventLinker, unsigned __int64 characterPropertyLinker)
{
	hkbBehaviorLinkingUtils_linkCharacterAndBehaviors_hkbBehaviorGraph(&character, character.m_behaviorGraph, attributeLinker, variableLinker, eventLinker, characterPropertyLinker);
}
}   // namespace ns_hkbBehaviorLinkingUtils_linkCharacterAndBehaviors

// @f4 0x1418b1de0  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:84
namespace ns_hkbBehaviorLinkingUtils_unlinkCharacterAndBehaviors_hkbBehaviorGraph {
// src: reasoned layout: a flag at +0x1ab
struct hkbBehaviorGraph {
    char unk000[0x1ab];
    bool m_isLinked;  // 1ab
};

void hkbBehaviorLinkingUtils_unlinkBehavior(hkbBehaviorGraph* item);

// src: reasoned; hkbBehaviorLinkingUtils_unlinkBehavior on the item when it is set and active. Name unknown.
void hkbBehaviorLinkingUtils_unlinkCharacterAndBehaviors_hkbBehaviorGraph(void* character, hkbBehaviorGraph* templateBehavior)
{
    if (templateBehavior && templateBehavior->m_isLinked) {
        hkbBehaviorLinkingUtils_unlinkBehavior(templateBehavior);
    }
}
}   // namespace ns_hkbBehaviorLinkingUtils_unlinkCharacterAndBehaviors_hkbBehaviorGraph

// @f4 0x1418b1e00  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:79
namespace ns_hkbBehaviorLinkingUtils_unlinkCharacterAndBehaviors {
// src: reasoned layout: an item pointer at +0x80
class hkbBehaviorGraph;
struct hkbCharacter {
    char unk00[0x80];
    hkbBehaviorGraph* m_behaviorGraph;  // 80
};

void hkbBehaviorLinkingUtils_unlinkCharacterAndBehaviors_hkbBehaviorGraph(void* unused, void* item);

// src: reasoned; hkbBehaviorLinkingUtils_unlinkCharacterAndBehaviors_hkbBehaviorGraph on the owner and its +0x80 item. Name unknown.
void hkbBehaviorLinkingUtils_unlinkCharacterAndBehaviors(hkbCharacter& character)
{
    hkbBehaviorLinkingUtils_unlinkCharacterAndBehaviors_hkbBehaviorGraph(&character, character.m_behaviorGraph);
}
}   // namespace ns_hkbBehaviorLinkingUtils_unlinkCharacterAndBehaviors

// @f4 0x1418b2450  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:498
namespace ns_hkbBehaviorLinkingUtils_linkBehaviorVariables {
// A reference-counted object: the low 16 bits of the counter word count references.
struct hkReferencedObject
{
    virtual void unk00();
    virtual void unk01();
    virtual void getClassType();
    virtual void Destroy(); // slot 3

    void RemoveReference()
    {
        if (memSize != 0)
        {
            uint32_t oldValue;
            uint32_t newValue;
            do
            {
                oldValue = counter;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(&counter, newValue, oldValue)) != oldValue);
            if ((newValue & 0xFFFF) == 0)
            {
                Destroy();
            }
        }
    }

    union
    {
        volatile long counter; // 0x08
        struct
        {
            uint16_t references; // 0x08
            uint16_t memSize;    // 0x0A, zero for objects that are never freed
        };
    };
};

struct Source;

hkReferencedObject* hkbSymbolLinker_link(Source* source, void* items, uint32_t count);

class hkStringPtr;
struct hkbBehaviorGraphStringData
{
    uint8_t  unk00[0x30];
    hkStringPtr*    m_variableNames_m_data; // 0x30
    uint32_t m_variableNames_m_size; // 0x38
};

struct hkbBehaviorGraphData
{
    uint8_t           unk00[0x68];
    hkbBehaviorGraphStringData* layout; // 0x68
};

struct hkbBehaviorGraph
{
    void hkbBehaviorGraph_setVariableIdMap(hkReferencedObject* object);
    void hkbBehaviorLinkingUtils_linkBehaviorVariables(Source* source);

    uint8_t          unk00[0xC8];
    hkbBehaviorGraphData* m_data; // 0xC8
};

// Builds an object from the source for this owner's layout, hands it over and drops the local reference.
void hkbBehaviorGraph::hkbBehaviorLinkingUtils_linkBehaviorVariables(Source* variableLinker)
{
    const hkbBehaviorGraphStringData& layout = *m_data->layout;
    uint32_t count = layout.m_variableNames_m_size;
    void* items = layout.m_variableNames_m_data;
    hkReferencedObject* object = hkbSymbolLinker_link(variableLinker, items, count);
    hkbBehaviorGraph_setVariableIdMap(object);
    if (object)
    {
        object->RemoveReference();
    }
}
}   // namespace ns_hkbBehaviorLinkingUtils_linkBehaviorVariables

// @f4 0x1418b24e0  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:512
namespace ns_hkbBehaviorLinkingUtils_linkBehaviorEvents {
extern "C" void* hkbSymbolLinker_link(void* self, void* a, uint32_t b);
extern "C" void hkbBehaviorGraph_setEventIdMap(void* self, void* p);

struct hkbBehaviorGraph {
    uint8_t unk00[0xc8];
    hkbBehaviorGraphData* m_data;
};

struct Cls_ref {
    void* vtable;
    volatile long refCount;
    uint16_t unk0c;
    uint16_t unk0e;
};

extern "C" void hkbBehaviorLinkingUtils_linkBehaviorEvents(hkbBehaviorGraph& behavior, void* eventLinker)
{
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(behavior.m_data) + 0x68);
    uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x18);
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x10);
    void* result = hkbSymbolLinker_link(eventLinker, data, count);
    hkbBehaviorGraph_setEventIdMap(&behavior, result);
    Cls_ref* obj = static_cast<Cls_ref*>(result);
    if (obj != nullptr && *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(obj) + 0xa) != 0) {
        long old;
        long val;
        do {
            old = obj->refCount;
            val = (old - 1) ^ old;
            val = (val & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&obj->refCount, val, old) != old);
        if ((val & 0xFFFF) == 0) {
            void** vt = *reinterpret_cast<void***>(obj);
            typedef void (*DtorFn)(void*);
            DtorFn dtor = reinterpret_cast<DtorFn>(vt[3]);
            dtor(obj);
        }
    }
}
}   // namespace ns_hkbBehaviorLinkingUtils_linkBehaviorEvents

// @f4 0x1418b2570  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:540
namespace ns_hkbBehaviorLinkingUtils_linkSequenceVariables {
// src: PC_PDB_2019 0x1418b2570
union PackedReferenceCount{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;};
class hkReferencedObject{public:virtual void slot0();virtual void slot1();virtual void getClassType();virtual void DeleteThis();PackedReferenceCount count;void Add(){if(count.words.size){long before,after;do{before=count.bits;PackedReferenceCount next;next.bits=before;++next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);}}void Drop(){if(count.words.size){long before,after;do{before=count.bits;PackedReferenceCount next;next.bits=before;--next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);if((unsigned short)after==0)DeleteThis();}}};
struct MapStorage{void*data;int count,capacity;};void*hkMapBase_findKey_uint64(MapStorage*,uint64_t);void hkMapBase_remove_uint64_Dummy(MapStorage*,void*);
class hkbSymbolIdMap:public hkReferencedObject{public:virtual void getExternal();virtual int GetGlobalId(int);int*ids;void*field18;MapStorage map;};
class hkbSymbolLinker{public:void*names;int size,capacity;hkbSymbolIdMap*hkbSymbolLinker_link(const char**,int);};
class hkbSequenceStringData{public:void*f0;void*f8;void*f10;void*f18;const char**names;int size;};
template<class T>class hkRefPtr{public:T*p;void Assign(const hkRefPtr&other){if(other.p)other.p->Add();if(p)p->Drop();p=other.p;}};
class hkbSequence{public:void*f0;void*f8;void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;void*f98; hkbSequenceStringData*stringData;hkRefPtr<hkbSymbolIdMap>variableIdMap;};
class hkbBehaviorLinkingUtils{public:static void linkSequenceVariables(hkbSequence&,hkbSymbolLinker&);};
void hkbBehaviorLinkingUtils::linkSequenceVariables(hkbSequence&sequence,hkbSymbolLinker&variableLinker){hkbSequenceStringData*strings=sequence.stringData;int originalSize=variableLinker.size;hkRefPtr<hkbSymbolIdMap>result;result.p=variableLinker.hkbSymbolLinker_link(strings->names,strings->size);int newSize=variableLinker.size;if(newSize>originalSize){for(int i=originalSize;i<newSize;++i){result.p->ids[result.p->GetGlobalId(originalSize)]=-1;hkMapBase_remove_uint64_Dummy(&result.p->map,hkMapBase_findKey_uint64(&result.p->map,(uint64_t)originalSize));}}sequence.variableIdMap.Assign(result);result.p->Drop();}
}   // namespace ns_hkbBehaviorLinkingUtils_linkSequenceVariables

// @f4 0x1418b27c0  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:569
namespace ns_hkbBehaviorLinkingUtils_linkCharacterProperties {
class hkStringPtr;
class hkbCharacterStringData { public: char pad[0x50]; const hkStringPtr* names; int numNames; int getSize() const { return numNames; } const hkStringPtr* begin() const { return names; } };
class hkbCharacterData { public: char pad[0xb0]; hkbCharacterStringData* stringData; };

class hkbCharacterSetup;
extern hkbSymbolIdMap* hkbSymbolLinker_link(hkbSymbolLinker* self, const hkStringPtr* symbolNames, int numSymbolNames);
extern void hkbCharacterSetup_setCharacterPropertyIdMap(hkbCharacterSetup* self, hkbSymbolIdMap* map);

class hkbCharacterSetup { public: char pad[0x40]; hkbCharacterData* data; };
struct hkbBehaviorLinkingUtils {
    static void linkCharacterProperties(hkbCharacterSetup& characterSetup, hkbSymbolLinker& characterPropertyLinker);
};

// src: PC_PDB_2019 0x1418b27c0
void hkbBehaviorLinkingUtils::linkCharacterProperties(hkbCharacterSetup& characterSetup, hkbSymbolLinker& characterPropertyLinker)
{
    hkbCharacterStringData* sd = characterSetup.data->stringData;
    hkbSymbolIdMap* map = hkbSymbolLinker_link(&characterPropertyLinker, sd->begin(), sd->getSize());
    hkbCharacterSetup_setCharacterPropertyIdMap(&characterSetup, map);
    if (map) map->removeReference();
}
}   // namespace ns_hkbBehaviorLinkingUtils_linkCharacterProperties

// @f4 0x1418b2850  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:526
namespace ns_hkbBehaviorLinkingUtils_linkBehaviorCharacterProperties {
class hkReferencedObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void getClassType();
    virtual void DeleteThis();
    uint16_t memSizeAndFlags;
    uint16_t referenceCount;
};

class hkStringPtr;
struct hkbBehaviorGraphStringData {
    void* field00;
    void* field08;
    hkStringPtr* m_eventNames_m_data;
    void* field18;
    hkStringPtr* m_attributeNames_m_data;
    void* field28;
    hkStringPtr* m_variableNames_m_data;
    void* field38;
    hkStringPtr* m_characterPropertyNames_m_data;
    uint32_t m_characterPropertyNames_m_size;
};

class hkbVariableInfo;
class hkbEventInfo;
class hkbVariableBounds;
class hkbVariableValueSet;
struct hkbBehaviorGraphData {
    void* field00;
    void* field08;
    void* m_attributeDefaults_m_data;
    void* field18;
    hkbVariableInfo* m_variableInfos_m_data;
    void* field28;
    hkbVariableInfo* m_characterPropertyInfos_m_data;
    void* field38;
    hkbEventInfo* m_eventInfos_m_data;
    void* field48;
    hkbVariableBounds* m_variableBounds_m_data;
    void* field58;
    hkbVariableValueSet* m_variableInitialValues;
    hkbBehaviorGraphStringData* m_stringData;
};

class hkbVariableBindingSet;
class hkbNodeInfo;
class hkbGeneratorSyncInfo;
class hkbGenerator;
struct hkbBehaviorGraph {
    void* field00;
    void* field08;
    hkbVariableBindingSet* m_variableBindingSet;
    void* m_cachedBindables_m_data;
    void* field20;
    void* field28;
    void* m_userData;
    void* m_name;
    void* field40;
    hkbNodeInfo* m_nodeInfo;
    void* field50;
    void* field58;
    void* field60;
    void* field68;
    void* field70;
    hkbGeneratorSyncInfo* m_syncInfo;
    void* field80;
    void* field88;
    void* m_uniqueIdPool_m_data;
    void* field98;
    void* m_idToStateMachineTemplateMap;
    void* m_mirroredExternalIdMap_m_data;
    void* fieldb0;
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;
    hkbGenerator* m_rootGenerator;
    hkbBehaviorGraphData* m_data;
};

hkReferencedObject* hkbSymbolLinker_link(void* arg, void* data, uint32_t count);
void hkbBehaviorGraph_setCharacterPropertyIdMap(hkbBehaviorGraph* self, hkReferencedObject* object);

// hkbBehaviorLinkingUtils_linkBehaviorCharacterProperties: builds the shared object from the source data, hands it over and drops the local reference.
void hkbBehaviorLinkingUtils_linkBehaviorCharacterProperties(hkbBehaviorGraph& behavior, void* characterPropertyLinker)
{
    hkbBehaviorGraphStringData* info = behavior.m_data->m_stringData;
    uint32_t count = info->m_characterPropertyNames_m_size;
    void* data = info->m_characterPropertyNames_m_data;
    hkReferencedObject* object = hkbSymbolLinker_link(characterPropertyLinker, data, count);
    hkbBehaviorGraph_setCharacterPropertyIdMap(&behavior, object);
    if (object && object->referenceCount != 0) {
        long old;
        long updated;
        do {
            old = *(long*)&object->memSizeAndFlags;
            updated = (old & 0xffff0000) | ((old - 1) & 0xffff);
        } while (_InterlockedCompareExchange((long*)&object->memSizeAndFlags, updated, old) != old);
        if ((uint16_t)updated == 0)
            object->DeleteThis();
    }
}
}   // namespace ns_hkbBehaviorLinkingUtils_linkBehaviorCharacterProperties

// @f4 0x1418b2b40  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:654
namespace ns_hkbBehaviorLinkingUtils_SplitAnnotationToEventAndPayload {
class hkbBehaviorLinkingUtils {
public:
    static unsigned int SplitAnnotationToEventAndPayload(const char *apAnnotation, hkStringBuf &arEventName, hkStringBuf &arPayload);
};

// src: PC_PDB_2019 0x1418b2b40
unsigned int hkbBehaviorLinkingUtils::SplitAnnotationToEventAndPayload(const char *apAnnotation, hkStringBuf &arEventName, hkStringBuf &arPayload)
{
    arEventName = apAnnotation;
    unsigned int result = 0;
    int dot = arEventName.indexOf(0x2e);
    if (dot != -1) {
        int start = dot + 1;
        if (start != arEventName.getLength()) {
            arPayload = arEventName.cString();
            arPayload.chompStart(start);
            arEventName.chompEnd(arEventName.getLength() - dot);
            result = 1;
        }
    }
    return result;
}
}   // namespace ns_hkbBehaviorLinkingUtils_SplitAnnotationToEventAndPayload

// @f4 0x1418b33e0  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:828
namespace ns_hkbBehaviorLinkingUtils_convertAnnotationsToTriggers_hkbAnimationBindingSet {

template <class T, class Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
    uint64_t unk00[3];
};


struct Trigger
{
    uint64_t unk00;
    uint64_t unk08;
    hkReferencedObject* payload;

    void Clear()
    {
        if (payload)
        {
            payload->removeReference();
        }
        payload = 0;
    }
};

template <class T>
void destructArray(T* data, int32_t count)
{
    for (int32_t i = count - 1; i >= 0; --i)
    {
        data[i].Clear();
    }
}

class hkaAnimationBinding;
class hkbAnimationBindingWithTriggers
{
public:
    uint64_t unk00;
    uint64_t unk08;
    hkaAnimationBinding* m_binding;
    Trigger* m_triggersData;
    int32_t m_triggersSize;
    int32_t m_triggersCapacityAndFlags;

    void clearTriggers()
    {
        destructArray(m_triggersData, m_triggersSize);
        m_triggersSize = 0;
    }
};

class hkbAnimationBindingSet
{
public:
    uint64_t unk00;
    uint64_t unk08;
    hkbAnimationBindingWithTriggers** m_bindingsData;
    int32_t m_bindingsSize;
    int32_t m_bindingsCapacityAndFlags;
};

class hkbBehaviorLinkingUtils
{
public:
    static void convertAnnotationsToTriggers(
        hkbAnimationBindingWithTriggers* binding,
        hkStringMap<int, hkContainerHeapAllocator> const& annotationToEventIdMap);
    static void convertAnnotationsToTriggers(
        hkbAnimationBindingSet* animationBindingSet,
        hkStringMap<int, hkContainerHeapAllocator> const& annotationToEventIdMap);
};

// src: PC_PDB_2019 0x1418b33e0
void hkbBehaviorLinkingUtils::convertAnnotationsToTriggers(
    hkbAnimationBindingSet* animationBindingSet,
    hkStringMap<int, hkContainerHeapAllocator> const& annotationToEventIdMap)
{
    int32_t numBindings = animationBindingSet->m_bindingsSize;
    for (int32_t i = 0; i < numBindings; ++i)
    {
        hkbAnimationBindingWithTriggers* binding = animationBindingSet->m_bindingsData[i];
        binding->clearTriggers();
        if (binding->m_binding != 0)
        {
            convertAnnotationsToTriggers(binding, annotationToEventIdMap);
        }
    }
}
}   // namespace ns_hkbBehaviorLinkingUtils_convertAnnotationsToTriggers_hkbAnimationBindingSet

// @f4 0x1418b34e0  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:845
namespace ns_hkbBehaviorLinkingUtils_removeAnnotationTriggers {
struct PhysicsWorld;
struct hkbBehaviorGraph
{
    uint8_t bodyState[0xc0];
    PhysicsWorld* m_rootGenerator;
};
struct hkbClipGenerator
{
    uint8_t objectState[0x43];
    uint8_t m_type;
};
struct OverlapEntry
{
    hkbClipGenerator* object;
    uintptr_t contact;
};

struct hkMemoryAllocator
{
    virtual void* Allocate(int32_t bytes);
    virtual void* AllocateBuffer(int32_t& bytes);
    virtual void Free(void* address, int32_t bytes);
    virtual void Reserve(int32_t bytes);
    virtual void FreeBuffer(void* address, int32_t bytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct OverlapArray
{
    OverlapEntry* entries;
    int32_t count;
    int32_t capacityAndFlags;

    OverlapArray() : entries(0), count(0), capacityAndFlags(INT_MIN) {}

    void ClearAndFree()
    {
        const int32_t capacity = capacityAndFlags;
        count = 0;
        if (capacity >= 0)
        {
            hkMemoryAllocator* allocator = &hkContainerTempAllocator_s_alloc;
            allocator->FreeBuffer(entries, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(OverlapEntry)));
        }
    }
};

void hkbUtils_collectNodesLeafFirst(PhysicsWorld* world, hkbBehaviorGraph* body, int32_t queryType, OverlapArray* overlaps);
void hkbClipGenerator_removeAnnotationTriggers(hkbClipGenerator* object);

void hkbBehaviorLinkingUtils_removeAnnotationTriggers(hkbBehaviorGraph& behaviorGraph)
{
    OverlapArray nodeInfo;
    hkbUtils_collectNodesLeafFirst(behaviorGraph.m_rootGenerator, &behaviorGraph, 4, &nodeInfo);
    ptrdiff_t remaining = nodeInfo.count;
    if (remaining > 0)
    {
        size_t index = 0;
        do
        {
            hkbClipGenerator* object = nodeInfo.entries[index].object;
            if (object->m_type == 4)
                hkbClipGenerator_removeAnnotationTriggers(object);
            ++index;
        } while (--remaining != 0);
    }
    nodeInfo.ClearAndFree();
}
}   // namespace ns_hkbBehaviorLinkingUtils_removeAnnotationTriggers

// @f4 0x1418b4180  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:1186
namespace ns_hkbBehaviorLinkingUtils_connectAllReferenceBehaviors {
class hkbBehaviorGraph;
class hkbNode { public:
  char m_pad[0x88];
  hkStringPtr m_name;
};
class hkbGenerator : public hkbNode {};
class hkbBehaviorReferenceGenerator : public hkbGenerator { public:
  void setBehavior(hkbBehaviorGraph *behavior) throw();
};
class hkbBehaviorGraph : public hkbGenerator {};

extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;
struct BehaviorTempAllocator {
  hkMemoryAllocator &get(const void *) const { return hkContainerTempAllocator_s_alloc; }
};
template <class V, class A> class hkStorageStringMap { public: char m_pad[0x20]; };
extern const hkClass hkbBehaviorReferenceGeneratorClass;
extern void hkbUtils_collectNodesByClass(const hkClass &, hkbNode *, const hkbBehaviorGraph *, int, void *) throw();
class NameBuf;
extern void hkStringBuf_ctor_char(NameBuf *self, const char *s) throw();
extern int hkStringBuf_lastIndexOf(const NameBuf *self, char c, int start, int end) throw();
extern void hkStringBuf_slice(NameBuf *self, int startOffset, int length) throw();
inline hkMemoryAllocator &getTempAllocator() { return hkContainerTempAllocator_s_alloc; }
class NameBuf {
public:
  NameBuf(const char *s) throw() { hkStringBuf_ctor_char(this, s); }
  ~NameBuf() throw() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
      getTempAllocator().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
    }
  }
  int lastIndexOf(char c) const throw() { return hkStringBuf_lastIndexOf(this, c, 0, 0x7fffffff); }
  void slice(int start, int length) throw() { hkStringBuf_slice(this, start, length); }
  const char *cString() const throw() { return m_data; }
  char *m_data;
  int m_size;
  int m_capacityAndFlags;
  char m_inplace[128];
};
extern unsigned __int64 hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(void *self, unsigned __int64 key, unsigned __int64 def) throw();

class hkbBehaviorLinkingUtils {
public:
  static void connectAllReferenceBehaviors(hkbGenerator *node, const hkStorageStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator> &referenceBehaviors) throw();
};

// src: PC_PDB_2019 0x1418b4180
void hkbBehaviorLinkingUtils::connectAllReferenceBehaviors(hkbGenerator *node, const hkStorageStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator> &referenceBehaviors) throw()
{
  hkArray<hkbBehaviorReferenceGenerator *, BehaviorTempAllocator> behaviorReferenceInstances;
  hkbUtils_collectNodesByClass(hkbBehaviorReferenceGeneratorClass, node, 0, 12, &behaviorReferenceInstances);
  for (int i = 0; i < behaviorReferenceInstances.getSize(); ++i) {
    hkbBehaviorReferenceGenerator *ref = behaviorReferenceInstances[i];
    const char *s = ref->m_name.cString();
    if (!s) {
      ref->setBehavior(0);
    } else {
      NameBuf name(s);
      int dot = name.lastIndexOf(0x2e);
      if (dot != -1) name.slice(0, dot);
      hkbBehaviorGraph *behavior = (hkbBehaviorGraph *)hkCachedHashMap_getWithDefault_hkContainerHeapAllocator((void *)&referenceBehaviors, (unsigned __int64)name.cString(), 0);
      ref->setBehavior(behavior);
      if (behavior) connectAllReferenceBehaviors(behavior, referenceBehaviors);
    }
  }
}
}   // namespace ns_hkbBehaviorLinkingUtils_connectAllReferenceBehaviors

// @f4 0x1418b4340  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:1227
namespace ns_hkbBehaviorLinkingUtils_copyIdMappersAndAnimationBindings {
class hkbBehaviorGraph;
extern "C" void hkbBehaviorLinkingUtils_copyIdMappersAndAnimationBindingsInternal(void* self, void* a2, void* a3);
extern "C" void hkMapBase_clearAndDeallocate_uint64(void* self, const float* value);
extern "C" void hkMapBase_dtor_uint64(void* self);
extern "C" float hkContainerHeapAllocator_s_alloc;

struct Local {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" void hkbBehaviorLinkingUtils_copyIdMappersAndAnimationBindings(hkbBehaviorGraph* from, hkbBehaviorGraph* to)
{
    Local processedBehaviors;
    processedBehaviors.unk00 = nullptr;
    processedBehaviors.unk08 = 0;
    processedBehaviors.unk0c = 0xFFFFFFFF;
    hkbBehaviorLinkingUtils_copyIdMappersAndAnimationBindingsInternal(from, to, &processedBehaviors);
    hkMapBase_clearAndDeallocate_uint64(&processedBehaviors, &hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(&processedBehaviors);
}
}   // namespace ns_hkbBehaviorLinkingUtils_copyIdMappersAndAnimationBindings

// @f4 0x1418b4390  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:1330
namespace ns_hkbBehaviorLinkingUtils_compileExpressions {
// Layouts this function needs; include/ does not declare these types yet.
// Field names are offsets, not meanings: only what this function reads is known.

class hkbGenerator;
struct hkbBehaviorGraph {
    char unknown_00[0xc0];
    hkbGenerator* m_rootGenerator;
};

// One result of the enumeration: a record, and a value kept beside it.
struct RefEntry {
    void* field_00;
    void* field_08;
};

// The list the enumeration returns. A negative capacity means the block is not ours to free.
struct RefList {
    RefEntry* entries;
    int count;
    int capacity;
};

struct Record;

struct RecordVtbl {
    char unknown_00[0x70];
    void (*field_70)(Record* self, struct hkbContext* out);
};

struct Record {
    RecordVtbl* vftable;
    char unknown_08[0x3b];
    unsigned char field_43;
    char unknown_44[0x8c];
    void** field_d0;
    int field_d8;
    char unknown_dc[4];
    struct RefBlock* field_e0;
};

// A block whose elements start after a 0x10-byte header.
struct RefBlock {
    char header[0x10];
};

struct Item {
    char unknown_00[0x50];
    RefBlock* field_50;
};

struct hkbContext {
    char unknown_00[0x10];
    void* m_behavior;
    char unknown_18[0x48];
};

struct PoolVtbl {
    char unknown_00[0x20];
    void (*field_20)(struct Pool* self, void* block, unsigned int size);
};

struct Pool {
    PoolVtbl* vftable;
};

extern Pool hkContainerTempAllocator_s_alloc;

extern void hkbUtils_collectNodesLeafFirst(void* source, void* owner, unsigned int mode, RefList* out);
extern void hkbContext_ctor_hkbCharacter(hkbContext* self, unsigned int a, unsigned int b, unsigned int c);
extern void hkbContext_dtor(hkbContext* self);
extern void hkbBehaviorLinkingUtils_compileExpressionConditions(hkbContext* self, void* block);

void hkbBehaviorLinkingUtils_compileExpressions(hkbBehaviorGraph* behavior, bool doNestedBehaviors)
{
    RefList nodeInfo;
    nodeInfo.entries = 0;
    nodeInfo.count = 0;
    nodeInfo.capacity = (int)0x80000000;

    hkbUtils_collectNodesLeafFirst(behavior->m_rootGenerator, behavior, doNestedBehaviors ? 0u : 8u, &nodeInfo);

    hkbContext context;
    hkbContext_ctor_hkbCharacter(&context, 0u, 0u, 0u);

    __int64 remaining = nodeInfo.count;
    if (remaining > 0) {
        unsigned __int64 index = 0;
        do {
            context.m_behavior = nodeInfo.entries[index].field_08;
            Record* record = (Record*)nodeInfo.entries[index].field_00;
            unsigned int kind = record->field_43;

            if (kind == 0x49) {
                record->vftable->field_70(record, &context);
            } else if (kind == 8) {
                int total = record->field_d8;
                for (int i = 0; i < total; ++i) {
                    Item* item = (Item*)record->field_d0[i];
                    if (item->field_50 != 0)
                        hkbBehaviorLinkingUtils_compileExpressionConditions(&context, item->field_50 + 1);
                }

                if (record->field_e0 != 0) {
                    RefBlock* tail = record->field_e0 + 1;
                    if (tail != 0)
                        hkbBehaviorLinkingUtils_compileExpressionConditions(&context, tail);
                }
            }

            ++index;
        } while (--remaining != 0);
    }

    hkbContext_dtor(&context);

    nodeInfo.count = 0;
    if (nodeInfo.capacity >= 0) {
        unsigned int blocks = (unsigned int)nodeInfo.capacity & 0x3fffffff;
        hkContainerTempAllocator_s_alloc.vftable->field_20(&hkContainerTempAllocator_s_alloc, nodeInfo.entries, blocks * 0x10);
    }
}
}   // namespace ns_hkbBehaviorLinkingUtils_compileExpressions

// @f4 0x1418b4530  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:1380
namespace ns_hkbBehaviorLinkingUtils_precomputeNodeTemplates {
extern "C" void hkbUtils_collectNodesLeafFirst(void* field, void* arg, uint32_t zero, void* array);
extern "C" uint8_t hkContainerTempAllocator_s_alloc[];

// One entry of the temporary list.  src: reasoned name
struct Entry
{
    void* m_pObject;  // 0x00
    void* m_pValue;   // 0x08
};

// src: reasoned name
struct Array
{
    Entry*   m_pData;      // 0x00
    uint32_t m_uSize;      // 0x08
    uint32_t m_uCapacity;  // 0x0c
};

// src: reasoned name
struct hkbContext
{
    uint8_t m_auGap00[0x10];
    void*   m_behavior;  // 0x10
};

// src: reasoned name
class hkbGenerator;
struct hkbBehaviorGraph
{
    uint8_t m_auGap000[0xc0];
    hkbGenerator*   m_rootGenerator;  // 0xc0
};

// The object's vtable slot 0x70.  src: reasoned name
typedef void (*EntryMethod)(void* object, void* self);

// The global allocator's virtual Deallocate.  src: reasoned name
typedef void (*DeallocateFn)(void* allocator, void* data, uint32_t size);

// src: reasoned name — forwards each entry to its object.
void hkbBehaviorLinkingUtils_precomputeNodeTemplates(hkbContext& context, hkbBehaviorGraph* behaviorTemplate)
{
    Array nodeInfo;
    nodeInfo.m_pData = NULL;
    nodeInfo.m_uSize = 0;
    nodeInfo.m_uCapacity = 0x80000000;

    hkbUtils_collectNodesLeafFirst(behaviorTemplate->m_rootGenerator, behaviorTemplate, 0, &nodeInfo);

    void* saved = context.m_behavior;
    for (int i = 0; i < (int)nodeInfo.m_uSize; ++i)
    {
        context.m_behavior = nodeInfo.m_pData[i].m_pValue;
        void* object = nodeInfo.m_pData[i].m_pObject;
        ((EntryMethod*)*(void***)object)[14](object, &context);
    }
    context.m_behavior = saved;

    nodeInfo.m_uSize = 0;
    if ((int)nodeInfo.m_uCapacity >= 0)
        ((DeallocateFn*)*(void***)hkContainerTempAllocator_s_alloc)[4](hkContainerTempAllocator_s_alloc, nodeInfo.m_pData, (nodeInfo.m_uCapacity & 0x3fffffff) * 16);
}
}   // namespace ns_hkbBehaviorLinkingUtils_precomputeNodeTemplates

// @f4 0x1418b52f0  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:1310
namespace ns_hkbBehaviorLinkingUtils_compileExpressionConditions {
class hkVtableClassRegistry
{
public:
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void registerVtable();
    virtual void getClassFromVtable();
    virtual void* Get(void* arg);
};

class hkBuiltinTypeRegistry
{
public:
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getTypeInfoRegistry();
    virtual void getClassNameRegistry();
    virtual hkVtableClassRegistry* Get();
};

extern hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;
extern char hkbExpressionConditionClass;

char* hkClass_isSuperClass(void* table, void* out, void* key);
void hkbExpressionCondition_compile(void* item, void* ctx);

struct TransitionInfo
{
    char pad[0x28];
    void* m_condition;
    char pad2[0x48 - 0x30];
};

struct List_hkbBehaviorLinkingUtils_compileExpressionConditions
{
    TransitionInfo* data;
    int size;
};

void hkbBehaviorLinkingUtils_compileExpressionConditions(void* context, List_hkbBehaviorLinkingUtils_compileExpressionConditions* list)
{
    int n = list->size;
    for (int i = 0; i < n; ++i)
    {
        TransitionInfo* e = &list->data[i];
        if (e->m_condition)
        {
            char tmp[8];
            hkVtableClassRegistry* a = hkSingleton_hkBuiltinTypeRegistry_s_instance->Get();
            void* b = a->Get(e->m_condition);
            if (*hkClass_isSuperClass(&hkbExpressionConditionClass, tmp, b))
                hkbExpressionCondition_compile(e->m_condition, context);
        }
    }
}
}   // namespace ns_hkbBehaviorLinkingUtils_compileExpressionConditions

// @f4 0x1418b5390  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:891
namespace ns_hkbBehaviorLinkingUtils_buildClipNameDataToBundleNameData {
class Dummy;
extern const char *BSConvertStringData(const char *apAnimationName) throw();

template <class Ops, class A> class hkCachedHashMap {
public:
  hkCachedHashMap(Ops ops) throw();
  hkResult get(hkUlong key, hkUlong *out) const throw();
  void insert(hkUlong key, hkUlong val) throw();
  Dummy *findOrInsertKey(hkUlong key, hkUlong val) throw();
  hkUlong m_pad[3];
};

template <class V, class A> class hkStringMap {
public:
  hkStringMap() : m_map(hkStringMapOperations()) {}
  void insert(const char *key, V val) { m_map.insert((hkUlong)key, (hkUlong)val); }
  void findOrInsertKey(const char *key, V val) { m_map.findOrInsertKey((hkUlong)key, (hkUlong)val); }
  hkResult get(const char *key, V *out) const { hkUlong tmp; if (m_map.get((hkUlong)key, &tmp) == HK_SUCCESS) { *out = (V)tmp; return HK_SUCCESS; } return HK_FAILURE; }
  hkCachedHashMap<hkStringMapOperations, A> m_map;
};

struct hkbBundleStrings {
  hkStringPtr m_bundleName;
  hkArray<hkStringPtr> m_animationNames;
};
class hkbCharacterStringData {
public:
  char m_pad[0x30];
  hkArray<hkbBundleStrings> m_bundleNames;
};

class hkbBehaviorLinkingUtils {
public:
  struct BundleBindingInfo {
    int m_startingIndex;
    hkStringMap<int, hkContainerHeapAllocator> m_animationNameToIndex;
  };
  static void buildClipNameDataToBundleNameData(const hkbCharacterStringData *stringData,
      hkStringMap<BundleBindingInfo *, hkContainerHeapAllocator> &bundleNameToInfoMap,
      hkArray<BundleBindingInfo> &bundleInfoMapStorage,
      hkStringMap<int, hkContainerHeapAllocator> &looseAnimationNameToIdxMap);
};

// src: PC_PDB_2019 0x1418b5390
void hkbBehaviorLinkingUtils::buildClipNameDataToBundleNameData(const hkbCharacterStringData *stringData,
    hkStringMap<BundleBindingInfo *, hkContainerHeapAllocator> &bundleNameToInfoMap,
    hkArray<BundleBindingInfo> &bundleInfoMapStorage,
    hkStringMap<int, hkContainerHeapAllocator> &looseAnimationNameToIdxMap)
{
  int animIndex = 0;
  for (int i = 0; i < stringData->m_bundleNames.getSize(); ++i) {
    const hkbBundleStrings &bundle = stringData->m_bundleNames[i];
    BundleBindingInfo *info = 0;
    if (bundle.m_bundleName.cString()) {
      if (bundleNameToInfoMap.get(bundle.m_bundleName.cString(), &info) != HK_SUCCESS) {
        info = &bundleInfoMapStorage.expandOne();
        bundleNameToInfoMap.insert(BSConvertStringData(bundle.m_bundleName.cString()), info);
      }
      info->m_startingIndex = animIndex;
    }
    for (int j = 0; j < bundle.m_animationNames.getSize(); ++j) {
      const char *animName = BSConvertStringData(bundle.m_animationNames[j].cString());
      if (info) info->m_animationNameToIndex.insert(animName, j);
      looseAnimationNameToIdxMap.findOrInsertKey(animName, animIndex + j);
    }
    animIndex += bundle.m_animationNames.getSize();
  }
}
}   // namespace ns_hkbBehaviorLinkingUtils_buildClipNameDataToBundleNameData

// @f4 0x1418b5550  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:872
char* hkString_strRchr(char* string, int ch);
int hkString_strLen(char* string);
int hkString_toLower(int ch);

char* BSConvertStringData(char* string)
{
    char* found = hkString_strRchr(string, 0x5c);
    if (!found)
        return string;
    int length = hkString_strLen(found);
    for (int i = 0; i < length; ++i)
        found[i] = (char)hkString_toLower((unsigned char)found[i]);
    return found;
}

// @f4 0x1418b55d0  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:1062
extern "C" void hkStringPtr_ctor(void* self);
extern "C" void hkStringPtr_dtor(void* self);

struct Cls {
    uint8_t unk00[0x42];
    uint8_t unk42;
};

struct Arg {
    uint8_t unk00[8];
    void* unk08;
};

struct Obj {
    uint8_t unk00[0x1ae];
    uint8_t unk1ae;
};

extern "C" void reactivateClip(Arg* self, Cls* obj)
{
    if (obj == nullptr) {
        return;
    }
    if (*(void**)((uint8_t*)obj + 0xe8) == nullptr) {
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, Arg*)>(vtbl[0x0a])(obj, self);
    void** vtbl2 = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, Arg*)>(vtbl2[0x07])(obj, self);

    uint8_t local[8];
    hkStringPtr_ctor(local);

    if (obj->unk42 != 1) {
        void* rax = self->unk08;
        if (rax == nullptr) {
            void* p = *reinterpret_cast<void**>(self);
            rax = *reinterpret_cast<void**>((uint8_t*)p + 0x80);
        }
        if (reinterpret_cast<Obj*>(rax)->unk1ae != 0) {
            void** vtbl3 = *reinterpret_cast<void***>(obj);
            void* p2 = *reinterpret_cast<void**>(self);
            bool r = reinterpret_cast<bool(*)(void*, void*, void*)>(vtbl3[0x0d])(obj, p2, local);
            if (!r) {
                hkStringPtr_dtor(local);
                return;
            }
        }
        void* rdx = *reinterpret_cast<void**>((uint8_t*)obj + 0x48);
        void** vtbl4 = *reinterpret_cast<void***>(obj);
        rdx = (uint8_t*)rdx + 0x28;
        reinterpret_cast<void(*)(void*, void*, Arg*)>(vtbl4[0x1d])(obj, rdx, self);
    }

    hkStringPtr_dtor(local);
}

// @f4 0x1418b5760  Havok/behavior/behavior/variables/hkbVariableValueSet.inl:98
namespace ns_hkbVariableValueSet_addWord_int {
struct IntArray {
    int32_t* data;
    uint32_t unk08;
    uint32_t unk0c;
};

struct hkbVariableValueSet {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t m_memSizeAndRefCount;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t m_wordVariableValues_m_size;
    uint32_t addWord(int32_t value);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, IntArray* array, uint32_t allocatorTag);

uint32_t hkbVariableValueSet::addWord(int32_t value)
{
    uint32_t previous = m_wordVariableValues_m_size;
    IntArray* array = (IntArray*)&unk10;

    if (array->unk08 == (array->unk0c & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    array->data[(int64_t)(int32_t)array->unk08] = value;
    array->unk08++;
    return previous;
}
}   // namespace ns_hkbVariableValueSet_addWord_int

// @f4 0x1418b57d0  Havok/common/base/container/array/hkArrayUtil.inl:15

extern void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(uint64_t, hkStringMapOperations);

void hkArrayUtil_construct_hkbBehaviorLinkingUtils_BundleBindingInfo(int64_t t,uint32_t n)
{
  uint64_t value1;

  if (0 < (int)n) {
    value1 = (uint64_t)n;
    do {
      if (t != 0) {
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor((uint64_t)(t + 8), hkStringMapOperations());
      }
      t = t + 0x20;
      value1 = value1 - 1;
    } while (value1 != 0);
  }
  return;
}

// @f4 0x1418b5930  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkbBehaviorLinkingUtils_BundleBindingInfo {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void* entry);

struct Entry {
    char unk00[0x20];
};

struct BundleBindingInfo {
    uint64_t unk00;
    Entry entries[1];
};

void hkArrayUtil_destruct_hkbBehaviorLinkingUtils_BundleBindingInfo(BundleBindingInfo* t, int n)
{
    for (int index = n - 1; index >= 0; --index)
    {
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(&t->entries[index]);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkbBehaviorLinkingUtils_BundleBindingInfo

// @f4 0x1418b5990  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkbBehaviorLinkingUtils_BundleBindingInfo {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct BundleBindingInfo { uint64_t d[4]; };

BundleBindingInfo* hkAllocateStack_hkbBehaviorLinkingUtils_BundleBindingInfo(int n) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((n * (int)sizeof(BundleBindingInfo)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (BundleBindingInfo*)cur;
    }
    return (BundleBindingInfo*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_hkbBehaviorLinkingUtils_BundleBindingInfo

// @f4 0x1418b59e0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkbBehaviorLinkingUtils_BundleBindingInfo {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// The TLS slot holding this thread's scrap heap.  src: reasoned name
extern unsigned long hkMemoryRouter_s_memoryRouter;

// A per-thread bump allocator: blocks grow up from base; top is the next free byte.  src: reasoned name
struct ScrapHeap {
    char pad0[0x10];
    int limit;
    char pad14[0x4];
    char* top;
    char pad20[0x8];
    char* base;
};

void hkLifoAllocator_slowBlockFree(ScrapHeap* heap, void* block, int size);

// An entry of 0x20 bytes.  src: reasoned name
struct BundleBindingInfo {
    char data[0x20];
};

// Frees a block of count entries: pops it off the scrap heap when it is the last block, else hands it back.
void hkDeallocateStack_hkbBehaviorLinkingUtils_BundleBindingInfo(BundleBindingInfo* ptr, int n)
{
    int size = (n * (int)sizeof(BundleBindingInfo) + 0x7f) & ~0x7f;
    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (size + 0xf) & ~0xf;
    if (size <= heap->limit && (char*)ptr + aligned == heap->top && heap->base != (char*)ptr)
        heap->top = (char*)ptr;
    else
        hkLifoAllocator_slowBlockFree(heap, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkbBehaviorLinkingUtils_BundleBindingInfo

// @f4 0x1418b5b10  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkbBehaviorLinkingUtils_BundleBindingInfo_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
class hkbBehaviorLinkingUtils {
public:
    // class key unknown (no RTTI)
    struct BundleBindingInfo {
        uint8_t data[0x20];  // src: reasoned (the size the code uses)
    };
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkbBehaviorLinkingUtils::BundleBindingInfo>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hkbBehaviorLinkingUtils::BundleBindingInfo>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hkbBehaviorLinkingUtils_BundleBindingInfo_ctor

// @f4 0x1418b5bc0  Havok/common/base/container/stringmap/hkstringmap.h:48
namespace ns_hkStringMap_ctor_hkbBehaviorLinkingUtils {
// src: reasoned; a one-byte tag value passed by value (value-initialized, so false)
struct Tag {
    bool value;
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void* object, Tag tag);

// src: reasoned; hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor with a value-initialized tag argument, returning the object. Name unknown.
void* hkStringMap_ctor_hkbBehaviorLinkingUtils(void* object)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(object, Tag());
    return object;
}
}   // namespace ns_hkStringMap_ctor_hkbBehaviorLinkingUtils

// @f4 0x1418b5be0
namespace ns_hkbBehaviorLinkingUtils_BundleBindingInfo_ctor {
// src: reasoned; a one-byte tag value passed by value (value-initialized, so false)
struct Tag {
    bool value;
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void* object, Tag tag);

struct BundleBindingInfo {
    void* unk00;     // 00
    char member[8];  // 08
};

// src: reasoned; hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor on the +8 member with a value-initialized tag, returning the object. Name unknown.
BundleBindingInfo* hkbBehaviorLinkingUtils_BundleBindingInfo_ctor(BundleBindingInfo* object)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(object->member, Tag());
    return object;
}
}   // namespace ns_hkbBehaviorLinkingUtils_BundleBindingInfo_ctor

// @f4 0x1418b5c50  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbBehaviorGraph_hkContainerHeapAllocator_dtor {
struct hkMemoryAllocator
{
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkbBehaviorGraph_hkContainerHeapAllocator_dtor();
};

void BufferStub::hkArray_hkbBehaviorGraph_hkContainerHeapAllocator_dtor()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        hkMemoryAllocator *allocator = (hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkbBehaviorGraph_hkContainerHeapAllocator_dtor

// @f4 0x1418b5cb0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbNode_hkContainerTempAllocator_dtor {
struct hkMemoryAllocator
{
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerTempAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkbNode_hkContainerTempAllocator_dtor();
};

void BufferStub::hkArray_hkbNode_hkContainerTempAllocator_dtor()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        hkMemoryAllocator *allocator = (hkMemoryAllocator *)&hkContainerTempAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkbNode_hkContainerTempAllocator_dtor

// @f4 0x1418b5d10  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkbBehaviorLinkingUtils {
struct HavokAllocator;

struct HavokAllocatorDispatch
{
    void* allocateBlock;
    void* freeBlock;
    void* allocateBuffer;
    void* reallocateBuffer;
    void (*freeBuffer)(HavokAllocator* allocator, void* buffer, int32_t bytes);
};

struct HavokAllocator
{
    const HavokAllocatorDispatch* dispatch;
};

extern HavokAllocator hkContainerHeapAllocator_s_alloc;

struct EntryStorage
{
    void* buffer;
    int32_t count;
    int32_t capacityAndFlags;
};

struct BundleBindingInfo
{
    void* key;
    EntryStorage storage;
    void* metadata;
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(EntryStorage* storage);

struct EntryArray
{
    BundleBindingInfo* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void hkArray_dtor_hkbBehaviorLinkingUtils();
};

void EntryArray::hkArray_dtor_hkbBehaviorLinkingUtils()
{
    BundleBindingInfo* data = entries;
    for (int32_t index = count - 1; index >= 0; --index)
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(&data[index].storage);

    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        HavokAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->dispatch->freeBuffer(allocator, entries,
            (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(BundleBindingInfo)));
    }
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_dtor_hkbBehaviorLinkingUtils

// @f4 0x1418b5da0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbUtils_NodeBehaviorPair_hkContainerHeapAllocator_dtor {
// The Havok container heap allocator; slot 4 frees a buffer.
struct hkMemoryAllocator {
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct NodeBehaviorPair {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    NodeBehaviorPair* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_hkbUtils_NodeBehaviorPair_hkContainerHeapAllocator_dtor();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_hkbUtils_NodeBehaviorPair_hkContainerHeapAllocator_dtor()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(NodeBehaviorPair)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_hkbUtils_NodeBehaviorPair_hkContainerHeapAllocator_dtor

// @f4 0x1418b5f30  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_hkbBehaviorGraph_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x1418b6140  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraphData.h:30
namespace ns_hkbBehaviorGraphData_operator_new_hkbBehaviorLinkingUtils {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkbBehaviorGraphData_operator_new_hkbBehaviorLinkingUtils(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkbBehaviorGraphData_operator_new_hkbBehaviorLinkingUtils

// @f4 0x1418b6170  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraphStringData.h:25
namespace ns_hkbBehaviorGraphStringData_operator_new_hkbBehaviorLinkingUtils {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkbBehaviorGraphStringData_operator_new_hkbBehaviorLinkingUtils(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkbBehaviorGraphStringData_operator_new_hkbBehaviorLinkingUtils

// @f4 0x1418b61a0  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.h:211
namespace ns_hkbBehaviorLinkingUtils_BundleBindingInfo_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkbBehaviorLinkingUtils_BundleBindingInfo_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkbBehaviorLinkingUtils_BundleBindingInfo_operator_delete

// @f4 0x1418b61e0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraphStringData.h:25
namespace ns_hkbBehaviorGraphStringData_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct DispatchVtable {
    void* field_0;
    void* field_8;
    void* (*dispatch)(void* object, void* owner, uint32_t index);
};

struct DispatchObject {
    DispatchVtable* vtable;
};

struct ThreadContext {
    uint64_t m_data;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    DispatchObject* dispatcher;
};

struct RoutedHandle {
    uint64_t field_0;
    uint16_t field_8;
    uint16_t id;
};

void* hkbBehaviorGraphStringData_operator_delete(RoutedHandle* p, uint64_t nbytes)
{
    uint32_t index = static_cast<uint32_t>(nbytes);
    if (p->id != 0xffff) {
        index = p->id;
    }
    ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return context->dispatcher->vtable->dispatch(context->dispatcher, p, index);
}
}   // namespace ns_hkbBehaviorGraphStringData_operator_delete

// @f4 0x1418b6230  Havok/common/base/types/hkrefptr.inl:109
void hkRefPtr_hkbAssetBundle_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}

// @f4 0x1418b6340
namespace ns_hkbBehaviorLinkingUtils_BundleBindingInfo_scalar_deleting_dtor {
// Destroys the member embedded at self+8.  src: reasoned name
extern "C" void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void* member);

// The TLS slot holding this thread's data block.  src: reasoned name
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

// Reads a thread's TLS value.  src: import (__imp_TlsGetValue)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// The per-thread memory manager reached through TLS.  src: reasoned name
struct ThreadData {
    char pad00[0x58];
    void* manager;  // 0x58
};

// The manager's third virtual slot releases a block.  src: reasoned name
class hkMemoryAllocator {
public:
    virtual void unknown00();
    virtual void blockAlloc();
    virtual void Free(void* block, uint32_t size);  // 0x10
};

// The object being deleted: the member at 0x08.  src: reasoned name
struct DeletableObject {
    char pad00[8];
    char member[1];  // 0x08
};

// Destroys the member and returns the object to this thread's heap when the delete flag is set.  src: reasoned name
void* DeletableObject_Delete(DeletableObject* self, uint32_t flags)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(self->member);

    if ((flags & 1) != 0 && self != NULL)
    {
        ThreadData* thread = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ((hkMemoryAllocator*)thread->manager)->Free(self, 0x20);
    }

    return self;
}
}   // namespace ns_hkbBehaviorLinkingUtils_BundleBindingInfo_scalar_deleting_dtor

// @f4 0x1418b6390
namespace ns_hkbBehaviorGraphStringData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbBehaviorGraphStringData_dtor(void* self);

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
    hkbBehaviorGraphStringData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbBehaviorGraphStringData_scalar_deleting_dtor

// @f4 0x1418b63f0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbBehaviorGraph_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkbBehaviorGraph_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkbBehaviorGraph_clearAndDeallocate

// @f4 0x1418b6450  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbBehaviorLinkingUtils_BundleBindingInfo_clearAndDeallocate {
// src: PC_PDB_2019 0x1418b6450
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};


template <typename OPS, typename ALLOC>
class hkCachedHashMap
{
public:
	~hkCachedHashMap();

	char m_pad[24];
};

struct Elem
{
	char m_pad[8];
	hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1418b6450
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkbBehaviorLinkingUtils_BundleBindingInfo_clearAndDeallocate

// @f4 0x1418b64e0  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_hkbAnimationBindingWithTriggers_expandBy {
struct Buffer {
    uint64_t* data;
    int32_t count;
    int32_t capacity;
};

extern "C" void hkArrayUtil_reserve(uint32_t* amount, void* source, Buffer* buffer, int32_t requiredCapacity, int32_t elementSize);

uint64_t* hkArrayBase_hkbAnimationBindingWithTriggers_expandBy(Buffer* object, void* alloc, uint32_t count)
{
    int64_t index = object->count;
    int32_t capacity = object->capacity & 0x3fffffff;
    int32_t required = (int32_t)(index + count);
    if (capacity < required) {
        capacity += capacity;
        if (required < capacity) required = capacity;
        uint32_t newCount;
        hkArrayUtil_reserve(&newCount, alloc, object, required, 8);
    }
    uint64_t* data = object->data;
    object->count += (int32_t)count;
    return data + index;
}
}   // namespace ns_hkArrayBase_hkbAnimationBindingWithTriggers_expandBy

// @f4 0x1418b65b0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_float_pushBack {
struct IntArray;

struct LocalIntArray {
    int32_t* data;
    uint32_t unk08;
    uint32_t unk0c;
};
void hkArrayUtil_reserveMore(void*,IntArray*,uint32_t);

void hkArrayBase_float_pushBack(LocalIntArray* array, void* alloc, const int32_t* t)
{
    uint32_t capacity = array->unk0c & 0x3fffffff;
    if (array->unk08 == capacity)
        hkArrayUtil_reserveMore(alloc, (IntArray*)array, 4);

    int64_t index = (int64_t)(int32_t)array->unk08;
    array->data[index] = *t;
    array->unk08++;
}
}   // namespace ns_hkArrayBase_float_pushBack

// @f4 0x1418b6600  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbBehaviorGraph_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkbBehaviorGraph;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1418b6600
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkbBehaviorGraph*>::_pushBack(hkMemoryAllocator& alloc, hkbBehaviorGraph* const& t);
}   // namespace ns_hkArrayBase_hkbBehaviorGraph_pushBack

// @f4 0x1418b6650  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbVariableBounds_pushBack {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

struct hkbVariableBounds
{
public:
    void* unk00;
};

// src: PC_PDB_2019 0x1418b6650
template <>
void hkArrayBase<hkbVariableBounds>::_pushBack(hkMemoryAllocator& alloc, hkbVariableBounds const& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(hkbVariableBounds)));
    hkArrayUtil::constructWithCopy<hkbVariableBounds>(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace ns_hkArrayBase_hkbVariableBounds_pushBack

// @f4 0x1418b66a0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbEventInfo_pushBack {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl
// src: PC_PDB_2019 0x1414e11e0 (the real name: void hkArrayBase<struct hknpMotionId>::_pushBack(class hkMemoryAllocator &,struct hknpMotionId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)



namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_pushBack (src: PC_PDB_2019 0x1414e11e0); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

template void hkArrayBase<hknpMotionId>::_pushBack(hkMemoryAllocator& alloc, const hknpMotionId& t);
}   // namespace ns_hkArrayBase_hkbEventInfo_pushBack

// @f4 0x1418b6700  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbVariableInfo_pushBack {
struct IntArray;

struct hkbVariableInfo {
    uint32_t m_role;
    uint16_t unk04;
};

struct EntryArray {
    hkbVariableInfo* items;
    int32_t size;
    uint32_t sizeAndFlags;
};
void hkArrayUtil_reserveMore(void*,IntArray*,uint32_t);

void hkArrayBase_hkbVariableInfo_pushBack(EntryArray* array, void* alloc, const hkbVariableInfo* t)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, (IntArray*)array, 6);

    int64_t index = (int64_t)array->size;
    hkbVariableInfo* slot = (hkbVariableInfo*)((char*)array->items + index * 6);
    if (slot != 0)
    {
        slot->m_role = t->m_role;
        slot->unk04 = t->unk04;
    }
    ++array->size;
}
}   // namespace ns_hkArrayBase_hkbVariableInfo_pushBack

// @f4 0x1418b6760  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbVariableValue_pushBack {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}


// src: PC_PDB_2019 0x1418b6760
template <>
void hkArrayBase<hkbVariableValue>::_pushBack(hkMemoryAllocator& alloc, hkbVariableValue const& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(hkbVariableValue)));
    hkArrayUtil::constructWithCopy<hkbVariableValue>(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace ns_hkArrayBase_hkbVariableValue_pushBack

// @f4 0x1418b67b0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkbAnimationBindingWithTriggers_reserve {
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkbAnimationBindingWithTriggers_reserve(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(slot, alloc, table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkbAnimationBindingWithTriggers_reserve

// @f4 0x1418b6800  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkbUtils_NodeBehaviorPair_reserve {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418b6800
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkbUtils_NodeBehaviorPair_reserve

// @f4 0x1418b6850  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkRefPtr_hkbAssetBundle_reserve {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkRefPtr_hkbAssetBundle_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbAssetBundle_reserve

// @f4 0x1418b68a0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkRefPtr_hkbAssetBundle_setSize {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;







class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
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
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x1418b68a0
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};






class hkbAssetBundle : public hkReferencedObject
{
};

template void hkArrayBase<hkRefPtr<hkbAssetBundle> >::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkRefPtr_hkbAssetBundle_setSize

// @f4 0x1418b69a0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkbBehaviorLinkingUtils_BundleBindingInfo_clear {

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;



template <typename OPS, typename ALLOC>
class hkCachedHashMap
{
public:
	~hkCachedHashMap();

	char m_pad[24];
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x0x
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

struct Elem
{
	char m_pad[8];
	hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;

	~Elem() throw() {}
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}
template class hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkbBehaviorLinkingUtils_BundleBindingInfo_clear

// @f4 0x1418b6a00  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkbBehaviorGraph_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1418b6a00)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbBehaviorGraph_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1418b6a60  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkbNode_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1418b6a60)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbNode_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x1418b6ac0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkbBehaviorLinkingUtils {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get();
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
inline hkMemoryAllocator& hkContainerHeapAllocator::get() { return hkContainerHeapAllocator_s_alloc; }


template <class Ops, class Alloc>
class hkCachedHashMap
{
public:
    ~hkCachedHashMap() throw();

    void* m_elem;               // 0x00
    int m_numElems;             // 0x08
    int m_hashMod;              // 0x0c
    char pad10[8];
};

class hkbBehaviorLinkingUtils
{
public:
    struct BundleBindingInfo
    {
        void* m_key;                                                        // 0x00
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;   // 0x08
    };
};

template <class T, class Alloc>
struct hkArray
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clearAndDeallocate();

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

// src: PC_PDB_2019 0x1418b6ac0
template <class T, class Alloc>
void hkArray<T, Alloc>::clearAndDeallocate()
{
    T* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~T();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Alloc::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template struct hkArray<hkbBehaviorLinkingUtils::BundleBindingInfo, hkContainerHeapAllocator>;
}   // namespace ns_hkArray_clearAndDeallocate_hkbBehaviorLinkingUtils

// @f4 0x1418b6b50  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkbUtils_NodeBehaviorPair_hkContainerHeapAllocator {
// src: PC_PDB_2019 0x140060630 (twin 0x1418b6b50)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkbUtils_NodeBehaviorPair_hkContainerHeapAllocator

// @f4 0x1418b6bb0  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_expandBy_hkbAnimationBindingWithTriggers {
// src: placeholder name hkArray_expandBy_hkbAnimationBindingWithTriggers (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkElemStub { char bytes[8]; };
struct hkArrayStub {
    hkElemStub *data; int size; int capacityAndFlags;
    hkElemStub *hkArray_expandBy_hkbAnimationBindingWithTriggers(int n);
};
hkElemStub *hkArrayStub::hkArray_expandBy_hkbAnimationBindingWithTriggers(int n)
{
    int oldSize = size;
    int newSize = oldSize + n;
    int cap = capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int want = cap * 2;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newSize < want ? want : newSize, 8);
    }
    hkElemStub *p = data + oldSize;
    size += n;
    return p;
}
}   // namespace ns_hkArray_expandBy_hkbAnimationBindingWithTriggers

// @f4 0x1418b6c90  Havok/common/base/container/stringmap/hkstringmap.h:93
namespace ns_hkStringMap_get {
typedef unsigned __int64 hkUlong;




template<typename OPS, typename Allocator>
class hkCachedHashMap
{
public:
    hkResult get(hkUlong key, hkUlong* out) const;

    void* m_elem;
    int   m_numElems;
    int   m_hashMod;
    OPS   m_ops;
};

template<typename V, typename Allocator>
class hkStringMap
{
public:
    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x1418b6c90
    hkResult get(const char* key, V* out) const
    {
        hkUlong tmp;
        if (m_map.get(hkUlong(key), &tmp) == HK_SUCCESS)
        {
            *out = V(tmp);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

class hkbBehaviorLinkingUtils
{
public:
    struct BundleBindingInfo;
};

typedef hkbBehaviorLinkingUtils::BundleBindingInfo* BundleBindingInfoPtr;

template hkResult hkStringMap<BundleBindingInfoPtr, hkContainerHeapAllocator>::get(const char* key, BundleBindingInfoPtr* out) const;
}   // namespace ns_hkStringMap_get

// @f4 0x1418b6db0  Havok/common/base/container/pointermap/hkpointermap.h:179
namespace ns_hkPointerMap_hkbBehaviorGraph_int_hkContainerHeapAllocator_hasKey {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};

int hkMapBase_findKey_uint64(void*, void*, void*);

void* hkPointerMap_hkbBehaviorGraph_int_hkContainerHeapAllocator_hasKey(Object* apArg1, Object2* apArg2, void* key)
{
    apArg2->m0 = (hkMapBase_findKey_uint64(apArg1, key, key) <= apArg1->mc);
    return apArg2;
}
}   // namespace ns_hkPointerMap_hkbBehaviorGraph_int_hkContainerHeapAllocator_hasKey

// @f4 0x1418b6e40  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_float_hkContainerHeapAllocator_pushBack {
struct IntArray;

struct LocalIntArray {
    int32_t* data;
    int32_t count;
    uint32_t capacityBits;
};

struct IntSource {
    int32_t value;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,IntArray*,uint32_t);

void hkArray_float_hkContainerHeapAllocator_pushBack(LocalIntArray* array, IntSource* e)
{
    if (array->count == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (IntArray*)array, 4);

    array->data[(int64_t)array->count] = e->value;
    array->count++;
}
}   // namespace ns_hkArray_float_hkContainerHeapAllocator_pushBack

// @f4 0x1418b6e90  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbBehaviorGraph_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkbBehaviorGraph_hkContainerHeapAllocator_pushBack

// @f4 0x1418b6ef0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbUtils_NodeBehaviorPair_hkContainerHeapAllocator_pushBack {
struct IntArray;

struct NodeBehaviorPair
{
    uint64_t m_nodeTemplate;
    uint64_t m_behavior;
};

struct TwoQwordEntryArray
{
    NodeBehaviorPair* data;
    int32_t size;
    uint32_t capacityBits;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,IntArray*,uint32_t);

void hkArray_hkbUtils_NodeBehaviorPair_hkContainerHeapAllocator_pushBack(TwoQwordEntryArray* array, const NodeBehaviorPair* e)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (IntArray*)array, 0x10);

    NodeBehaviorPair* slot = array->data + array->size;
    if (slot != 0)
        *slot = *e;

    array->size++;
}
}   // namespace ns_hkArray_hkbUtils_NodeBehaviorPair_hkContainerHeapAllocator_pushBack

// @f4 0x1418b6f50  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbVariableBounds_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkbVariableBounds_hkContainerHeapAllocator_pushBack

// @f4 0x1418b6fb0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbEventInfo_hkContainerHeapAllocator_pushBack {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1414e2750 (the real name: void hkArray<struct hknpMotionId,struct hkContainerTempAllocator>::pushBack(struct hknpMotionId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)


class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerTempAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    void pushBack(const T& e);
};

// hkArray<T, Allocator>::pushBack (src: PC_PDB_2019 0x1414e2750); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
void hkArray<T, Allocator>::pushBack(const T& e)
{
    hkArrayBase<T>::_pushBack(AllocatorType().get(this), e);
}

template void hkArray<hknpMotionId, hkContainerTempAllocator>::pushBack(const hknpMotionId& e);
}   // namespace ns_hkArray_hkbEventInfo_hkContainerHeapAllocator_pushBack

// @f4 0x1418b7010  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbVariableInfo_hkContainerHeapAllocator_pushBack {
struct IntArray;

struct hkbVariableInfo {
    uint32_t m_role;
    uint16_t value;
};

struct EntryArray {
    hkbVariableInfo* items;
    int32_t size;
    uint32_t sizeAndFlags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,IntArray*,uint32_t);

void hkArray_hkbVariableInfo_hkContainerHeapAllocator_pushBack(EntryArray* array, const hkbVariableInfo* e)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (IntArray*)array, 6);

    int64_t index = (int64_t)array->size;
    hkbVariableInfo* slot = (hkbVariableInfo*)((char*)array->items + index * 6);
    if (slot != 0)
    {
        slot->m_role = e->m_role;
        slot->value = e->value;
    }
    ++array->size;
}
}   // namespace ns_hkArray_hkbVariableInfo_hkContainerHeapAllocator_pushBack

// @f4 0x1418b7070  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbVariableValue_hkContainerHeapAllocator_pushBack {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = bufAlloc(numBytes);
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}


struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}


// src: PC_PDB_2019 0x1418b7070
template <>
void hkArray<hkbVariableValue, hkContainerHeapAllocator>::pushBack(hkbVariableValue const& t)
{
    this->_pushBack(hkContainerHeapAllocator::get(), t);
}
}   // namespace ns_hkArray_hkbVariableValue_hkContainerHeapAllocator_pushBack

// @f4 0x1418b70c0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hkbUtils_NodeBehaviorPair_hkContainerHeapAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1418b70c0
template <>
hkResult hkArray<Elem, LocalAlloc>::reserve(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        return hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_hkbUtils_NodeBehaviorPair_hkContainerHeapAllocator_reserve

// @f4 0x1418b7120  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkRefPtr_hkbAssetBundle_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
    template <typename T>
    static __forceinline void destruct(T* p, int n) {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    template <typename T>
    static __forceinline void construct(T* p, int n) {
        for (int i = 0; i < n; ++i)
            new (p + i) T();
    }
};
template <typename T, typename Allocator>
class hkArray {
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void reserve(int n) {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
    }
    void setSize(int size);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkbAssetBundle : public hkReferencedObject {};

// src: PC_PDB_2019 0x1418b7120
template <>
void hkArray<hkRefPtr<hkbAssetBundle>, hkContainerHeapAllocator>::setSize(int size) {
    reserve(size);
    hkArrayUtil::destruct(m_data + size, m_size - size);
    hkArrayUtil::construct(m_data + m_size, size - m_size);
    m_size = size;
}
}   // namespace ns_hkArray_hkRefPtr_hkbAssetBundle_hkContainerHeapAllocator_setSize
