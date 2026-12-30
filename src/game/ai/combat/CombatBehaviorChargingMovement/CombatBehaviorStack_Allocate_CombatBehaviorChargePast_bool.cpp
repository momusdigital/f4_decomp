#include "f4_common.h"

struct NodeName;
void CombatBehaviorEventSink_ctor_CombatBehaviorChargePast(NodeName* name);
struct NodeName {
    __forceinline NodeName() { CombatBehaviorEventSink_ctor_CombatBehaviorChargePast(this); }
    uint8_t unk00;
};

struct CombatBehaviorStack;

struct NodePair {
    __forceinline NodePair() : first(0), second(0) {}
    uint64_t first;
    uint64_t second;
};

struct BufferHandle {
    CombatBehaviorStack* buffer;
    uint32_t offset;
};

struct TreeNode {
    __forceinline TreeNode(uint8_t kind) {
        this->kind = kind;
        valid = true;
    }

    uint8_t unk00;
    NodeName name;
    uint8_t unk02[0x1e];
    NodePair pair;
    uint8_t unk30;
    uint8_t kind;
    bool valid;
    uint8_t unk33;
    uint32_t unk34;
    uint64_t unk38;
};

inline void* operator new(size_t, void* where) { return where; }

struct CombatBehaviorStack {
    void CombatBehaviorStack_CheckBuffer(uint32_t size);
    BufferHandle CombatBehaviorStack_Allocate_CombatBehaviorChargePast_bool(const uint8_t& kind);

    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

// Appends a node and returns its handle.
BufferHandle CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorChargePast_bool(const uint8_t& arData1) {
    uint32_t newSize = uiSize + sizeof(TreeNode);
    CombatBehaviorStack_CheckBuffer(newSize);
    BufferHandle handle;
    handle.buffer = this;
    uint32_t offset = uiSize;
    handle.offset = offset;
    uiSize = newSize;
    void* where = pBuffer + offset;
    if (where) {
        new (where) TreeNode(arData1);
    }
    return handle;
}
