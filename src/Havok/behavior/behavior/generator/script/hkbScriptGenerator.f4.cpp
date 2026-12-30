// Functions of Havok/behavior/behavior/generator/script/hkbScriptGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "havok_base.h"

// @f4 0x141ef2b70  Havok/behavior/behavior/generator/script/hkbScriptGenerator.cpp:40
namespace ns_hkbScriptGenerator_ctor_2 {




// src: PC_PDB_2019 (class name)
class hkbNode : public hkReferencedObject {
protected:
    hkbNode(const hkbNode& other);

public:
    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk40;
    uint64_t m_nodeInfo;
};


// src: PC_PDB_2019 (class name)
class hkbGeneratorSyncInfo;

// src: PC_PDB_2019 (class name)
class hkbGenerator : public hkbNode {
public:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}

    hkbGeneratorPartitionInfo m_partitionInfo;  // 50 // src: Havok
    hkbGeneratorSyncInfo* m_syncInfo;           // 78 // src: Havok
    uint64_t unk80;
};

// src: PC_PDB_2019 (class name)
class hkbScriptGenerator : public hkbGenerator {
public:
    hkbScriptGenerator(const hkbScriptGenerator& other);

    hkRefPtr<hkbGenerator> m_child;    // 88 // src: reasoned name
    hkStringPtr m_onActivateScript;    // 90 // src: reasoned name
    hkStringPtr m_onPreUpdateScript;   // 98 // src: reasoned name
    hkStringPtr m_onGenerateScript;    // a0 // src: reasoned name
    hkStringPtr m_onHandleEventScript; // a8 // src: reasoned name
    hkStringPtr m_onDeactivateScript;  // b0 // src: reasoned name
    int64_t m_state1;                  // b8 // src: reasoned name
    int64_t m_state2;                  // c0 // src: reasoned name
    int32_t m_state3;                  // c8 // src: reasoned name
    int32_t m_state4;                  // cc // src: reasoned name
};

// src: PC_PDB_2019 0x141ef2b70
hkbScriptGenerator::hkbScriptGenerator(const hkbScriptGenerator& that)
    : hkbGenerator(that),
      m_child(that.m_child),
      m_onActivateScript(that.m_onActivateScript),
      m_onPreUpdateScript(that.m_onPreUpdateScript),
      m_onGenerateScript(that.m_onGenerateScript),
      m_onHandleEventScript(that.m_onHandleEventScript),
      m_onDeactivateScript(that.m_onDeactivateScript),
      m_state1(-1),
      m_state2(-1),
      m_state3(-1),
      m_state4(0)
{
}
}   // namespace ns_hkbScriptGenerator_ctor_2

// @f4 0x141ef2ca0  Havok/behavior/behavior/generator/script/hkbScriptGenerator.cpp:57
namespace ns_hkbScriptGenerator_ctor_hkFinishLoadedObjectFlag {


class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    unsigned char m_padding08_43[0x43 - 0x08];
    unsigned char m_flagsByte;
    unsigned char m_padding44_50[0x50 - 0x44];
};

class hkbGeneratorPartitionInfo
{
public:
    hkbGeneratorPartitionInfo();
    unsigned char m_storage[0x38];
};

class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(hkFinishLoadedObjectFlag flag);

    hkbGeneratorPartitionInfo m_partitionInfo;
};

inline hkbGenerator::hkbGenerator(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
{
}

class hkbScriptGenerator : public hkbGenerator
{
public:
    hkbScriptGenerator(hkFinishLoadedObjectFlag flag);

    unsigned char m_padding88_90[0x90 - 0x88];
    hkStringPtr m_onActivateScript;
    hkStringPtr m_onPreUpdateScript;
    hkStringPtr m_onGenerateScript;
    hkStringPtr m_onHandleEventScript;
    hkStringPtr m_onDeactivateScript;
    int m_refOnActivate;
    int m_refOnPreUpdate;
    int m_refOnGenerate;
    int m_refOnHandleEvent;
    int m_refOnDeactivate;
    float m_timeStep;
};

// src: PC_PDB_2019 0x141ef2ca0
hkbScriptGenerator::hkbScriptGenerator(hkFinishLoadedObjectFlag flag)
    : hkbGenerator(flag),
      m_onActivateScript(flag),
      m_onPreUpdateScript(flag),
      m_onGenerateScript(flag),
      m_onHandleEventScript(flag),
      m_onDeactivateScript(flag)
{
    m_refOnActivate = -1;
    m_refOnPreUpdate = -1;
    m_refOnGenerate = -1;
    m_refOnHandleEvent = -1;
    m_refOnDeactivate = -1;
    m_timeStep = 0.0f;

    if (flag.m_finishing)
        m_flagsByte = 9;
}
}   // namespace ns_hkbScriptGenerator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ef2f90



class hkbGenerator { public: virtual ~hkbGenerator(); uint8_t m_base[0x80]; };
class __declspec(novtable) hkbScriptGenerator : public hkbGenerator {
public:
    virtual ~hkbScriptGenerator();
    hkRefPtr<hkReferencedObject> m_child;   // 88
    hkStringPtr m_onActivateScript;          // 90
    hkStringPtr m_onPreUpdateScript;         // 98
    hkStringPtr m_onGenerateScript;          // a0
    hkStringPtr m_onHandleEventScript;       // a8
    hkStringPtr m_onDeactivateScript;        // b0
};

// src: PC_PDB_2019 0x141ef2f90
hkbScriptGenerator::~hkbScriptGenerator() {
}
