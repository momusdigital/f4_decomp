// Functions of Havok/behavior/behavior/generator/hkbGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418a4df0  Havok/behavior/behavior/generator/hkbGenerator.cpp:14
extern void* hkbGenerator_vftable[];
void hkbGenerator_discardSyncInfo(void* apThis);
void hkbNode_dtor(void* apThis);

void hkbGenerator_dtor(void** apThis)
{
	*apThis = hkbGenerator_vftable;
	hkbGenerator_discardSyncInfo(apThis);
	hkbNode_dtor(apThis);
}

// @f4 0x1418a4e20  Havok/behavior/behavior/generator/hkbGenerator.cpp:19
// src: PC_PDB_2019 (hkbGenerator), 136 bytes
class hkbGenerator {
public:
    virtual bool canRecycleOutput() const;
};

// The base generator does not recycle its output.
// src: PC_PDB_2019 0x1418a4e20
bool hkbGenerator::canRecycleOutput() const
{
    return false;
}

// @f4 0x1418a4e30  Havok/behavior/behavior/generator/hkbGenerator.cpp:24
namespace ns_hkbGenerator_updateSync {
struct hkbGenerator;
struct Object2;
struct hkMemoryAllocator;
struct hkbGeneratorSyncInfo;

struct hkbGenerator
{
    uint8_t pad0[0x78];
    hkbGeneratorSyncInfo* m_syncInfo; // +0x78
};

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void* blockAlloc(int);
};

struct hkbGeneratorSyncInfo
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
    int m_playbackSpeed; // +0x88
    unsigned char m_numSyncPoints; // +0x8c
    uint8_t pad8d[0x13];
    unsigned int m_activeInterval_m_fraction; // +0xa0
    int m_nativePlaybackSpeed; // +0xa4
};

extern int hkMemoryRouter_s_memoryRouter;
void* hkbGeneratorSyncInfo_ctor(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkbGenerator_updateSync(hkbGenerator* apArg1)
{
    if (apArg1->m_syncInfo == 0)
    {
        Object2* result = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* result2 = result->m58->blockAlloc(0xa8);
        void* value4 = result2;
        if (result2 != 0)
        {
            void* result3 = hkbGeneratorSyncInfo_ctor(result2);
            value4 = result3;
        }
        apArg1->m_syncInfo = (hkbGeneratorSyncInfo*)value4;
    }
    hkbGeneratorSyncInfo* value5 = apArg1->m_syncInfo;
    apArg1->m_syncInfo->m_numSyncPoints = 0;
    value5->m80 = 0;
    value5->m_playbackSpeed = 0x3f800000;
    value5->m_nativePlaybackSpeed = 0x3f800000;
    value5->m_activeInterval_m_fraction = 0xbf800000;
    return value5;
}
}   // namespace ns_hkbGenerator_updateSync

// @f4 0x1418a4eb0  Havok/behavior/behavior/generator/hkbGenerator.cpp:51
struct Obj
{
    void hkbGenerator_setLocalTime();
};

void Obj::hkbGenerator_setLocalTime()
{
}

// @f4 0x1418a4ec0  Havok/behavior/behavior/generator/hkbGenerator.cpp:29
namespace ns_hkbGenerator_computePartitionInfo {
class hkaSkeleton;
class hkbGeneratorPartitionInfo {
public:
    hkbGeneratorPartitionInfo();
    void mergePartitionInfos(const hkaSkeleton &skeleton, const hkbGeneratorPartitionInfo &info);
    unsigned m_boneMask[8], m_partitionMask[1];
    short m_numBones, m_numMaxPartitions;
};
class hkbCharacterSetup {
public:
    char m_pad[0x20];
    hkaSkeleton *m_animationSkeleton;
};
class hkbCharacter {
public:
    char m_pad[0x78];
    hkbCharacterSetup *m_setup;
};
class hkbContext {
public:
    hkbCharacter *m_character;
};
class hkbGenerator;
struct hkbNodeChildInfo {
    hkbGenerator *m_node;
    hkbGenerator *m_nodeClone;
    hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
};
class hkbGenerator : public hkReferencedObject {
public:
    char m_pad[0x40];
    hkbGeneratorPartitionInfo m_partitionInfo;
    virtual void computePartitionInfo(const hkArray<hkbNodeChildInfo> &activeChildren, const hkbContext &context);
};

// src: PC_PDB_2019 0x1418a4ec0
void hkbGenerator::computePartitionInfo(const hkArray<hkbNodeChildInfo> &activeChildren, const hkbContext &context) {
    int numChildren = activeChildren.getSize();
    if (numChildren == 0) {
        hkbGeneratorPartitionInfo partitionInfo;
        m_partitionInfo = partitionInfo;
    } else {
        m_partitionInfo = activeChildren[0].m_nodeClone->m_partitionInfo;
    }
    const hkaSkeleton *skeleton = context.m_character->m_setup->m_animationSkeleton;
    for (int i = 1; i < numChildren; ++i) {
        m_partitionInfo.mergePartitionInfos(*skeleton, activeChildren[i].m_nodeClone->m_partitionInfo);
    }
}
}   // namespace ns_hkbGenerator_computePartitionInfo

// @f4 0x1418a4ff0  Havok/behavior/behavior/generator/hkbGenerator.cpp:55
namespace ns_hkbGenerator_discardSyncInfo {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* ptr, uint32_t size);
};

struct TlsBlock {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* allocator;
};

class hkbGeneratorSyncInfo;
struct hkbGenerator {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_variableBindingSet;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name;
    uint64_t unk40;
    uint64_t m_nodeInfo;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    hkbGeneratorSyncInfo* m_syncInfo;
    void discardSyncInfo();
};

void hkbGenerator::discardSyncInfo()
{
    void* buffer = m_syncInfo;
    if (buffer) {
        TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->allocator->blockFree(buffer, 0xa8);
    }
    m_syncInfo = 0;
}
}   // namespace ns_hkbGenerator_discardSyncInfo

// @f4 0x1418a5050  Havok/behavior/behavior/generator/hkbGeneratorSyncInfo.h:27
namespace ns_hkbGeneratorSyncInfo_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct TlsSlot
{
    void* unk00[0xb];
    void* unk58;
};

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* pointer, uint32_t size);
};

void hkbGeneratorSyncInfo_operator_delete(void* p)
{
    if (p == 0)
        return;

    TlsSlot* tls = (TlsSlot*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* allocator = (hkMemoryAllocator*)tls->unk58;
    allocator->blockFree(p, 0xa8);
}
}   // namespace ns_hkbGeneratorSyncInfo_operator_delete
