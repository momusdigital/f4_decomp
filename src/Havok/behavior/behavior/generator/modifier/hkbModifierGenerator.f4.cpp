// Functions of Havok/behavior/behavior/generator/modifier/hkbModifierGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/hkbGeneratorPartitionInfo.h"

// @f4 0x141eef660  Havok/behavior/behavior/generator/modifier/hkbModifierGenerator.cpp:21
enum hkbNodeType { HKB_NODE_TYPE_MODIFIER_GENERATOR = 6 };
class hkbNode {
public:
    hkbNode(hkbNodeType nodeType);
    virtual ~hkbNode();
    uint64_t unk08;
    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;   // 30
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk40;
    uint64_t m_nodeInfo;
};
class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode {
public:
    hkbGenerator(hkbNodeType nodeType) : hkbNode(nodeType), m_syncInfo(0) {}
    virtual ~hkbGenerator();
    hkbGeneratorPartitionInfo m_partitionInfo;   // 50
    hkbGeneratorSyncInfo* m_syncInfo;                            // 78
    uint64_t m_pad80;
};
class hkbModifier;
template <class T> struct hkRefPtrLite { hkRefPtrLite() : m_pntr(0) {} T* m_pntr; };
class hkbModifierGenerator : public hkbGenerator {
public:
    hkbModifierGenerator();
    virtual ~hkbModifierGenerator();
    hkRefPtrLite<hkbModifier> m_modifier;    // 88
    hkRefPtrLite<hkbGenerator> m_generator;  // 90
};

// src: PC_PDB_2019 0x141eef660
hkbModifierGenerator::hkbModifierGenerator() : hkbGenerator(HKB_NODE_TYPE_MODIFIER_GENERATOR) {
    m_userData |= 1;
}
