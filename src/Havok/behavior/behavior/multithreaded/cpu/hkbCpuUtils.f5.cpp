// Functions of Havok/behavior/behavior/multithreaded/cpu/hkbCpuUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbGeneratorPartitionInfo.h"

// @f4 0x142020300  Havok/behavior/behavior/multithreaded/cpu/hkbCpuUtils.cpp:571
class hkbNodeInfo;
class hkbGeneratorSyncInfo;
class hkbModifier;
class hkbBehaviorGraph;

class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};
class hkbNode : public hkbBindable {
public:
    hkUint64 m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};
class hkbModifier : public hkbNode {};
class hkbGenerator : public hkbNode {
public:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    char m_pad[4];
};
class hkbBehaviorReferenceGenerator : public hkbGenerator {
public:
    hkStringPtr m_behaviorName;
    hkbBehaviorGraph* m_behavior;
};
class hkbModifierGenerator : public hkbGenerator {
public:
    hkRefPtr<hkbModifier> m_modifier;
    hkRefPtr<hkbGenerator> m_generator;
};
class hkbScriptGenerator : public hkbGenerator {
public:
    hkRefPtr<hkbGenerator> m_child;
    hkStringPtr m_onActivateScript;
    hkStringPtr m_onPreUpdateScript;
    hkStringPtr m_onGenerateScript;
};
class hkbBehaviorGraph : public hkbGenerator {
public:
    hkbNode* getNodeClone(hkbNode* node) const throw();
};

template <class T> class hkLocalArray : public hkArray<T> {
public:
    __forceinline explicit hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        this->m_data = hkAllocateStack<T>(capacity, "hkLocalArray");
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    }
    __forceinline ~hkLocalArray() {
        if (m_localMemory == this->m_data) this->m_size = 0;
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }
    T* m_localMemory;
    int m_initialCapacity;
};
class hkMonitorStream {
public:
    struct TimerCommand {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
enum hkbNodeType { NODE_MODIFIER = 6, NODE_SCRIPT = 9 };
class hkbCpuUtils {
public:
    static bool canGenerateOnSpu(hkbGenerator* gen, hkbNodeType gt, hkbBehaviorGraph& rootBehavior);
    static void flattenModifiers(hkbModifier* modifier, hkbBehaviorGraph& graph, hkArray<hkbModifier*>& modifiers) throw();
};

// hkbCpuUtils::canModifyOnSpu, defined in this source file before its caller
bool hkbCpuUtils_canModifyOnSpu(hkbModifier* modifier, hkbBehaviorGraph& graph)
{
    return modifier->m_type < 0x5c;
}

// src: PC_PDB_2019 0x142020300
bool hkbCpuUtils::canGenerateOnSpu(hkbGenerator* gen, hkbNodeType gt, hkbBehaviorGraph& rootBehavior)
{
    if (static_cast<unsigned int>(gt - 0x30) <= 1)
        return static_cast<hkbBehaviorReferenceGenerator*>(gen)->m_behavior == 0 ? true : false;
    if (gt >= 0xb) return false;
    if (gt == NODE_MODIFIER) {
        {
            hkMonitorStream& stream = *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
            if (stream.m_end < stream.m_capacityMinus16)
            {
                hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
                h->m_commandAndMonitor = "TtflattenModifiers";
                h->m_time0 = hkUint32(__rdtsc());
                stream.m_end = reinterpret_cast<char*>(h + 1);
            }
        }
        hkLocalArray<hkbModifier*> modifiers(32);
        hkbModifierGenerator* modifierGenerator = static_cast<hkbModifierGenerator*>(gen);
        flattenModifiers(static_cast<hkbModifier*>(rootBehavior.getNodeClone(modifierGenerator->m_modifier)), rootBehavior, modifiers);
        {
            hkMonitorStream& stream = *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
            if (stream.m_end < stream.m_capacityMinus16)
            {
                hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
                h->m_commandAndMonitor = str_Et;
                h->m_time0 = hkUint32(__rdtsc());
                stream.m_end = reinterpret_cast<char*>(h + 1);
            }
        }
        bool canGenerate = true;
        for (int i = 0; i < modifiers.getSize(); i++)
        {
            if (!hkbCpuUtils_canModifyOnSpu(modifiers[i], rootBehavior))
                canGenerate = false;
        }
        return canGenerate;
    }
    if (gt != NODE_SCRIPT)
        return true;
    hkbScriptGenerator* script = static_cast<hkbScriptGenerator*>(gen);
    float hasScript = script->m_onGenerateScript.getLength() != 0;
    if (hasScript == 0.0f)
        return true;
    return false;
}
