// Functions of bsmain/BSFurnitureMarker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdlib>
#include <new>
#include "BSTArray.h"
#include "NiObject.h"
#include <stdlib.h>
#include "NiExtraData.h"
#include "types/BSFurnitureMarker.h"

// @f4 0x141cc6bf0  bsmain/BSFurnitureMarker.cpp:207
namespace ns_BSFurnitureMarkerNode_CreateObject {
class BSFixedString {
public:
    BSFixedString(const char*);
    const char* data;
};
extern unsigned int MemoryManager_Instance_uiinitFence, BSFixedString_QEmptyString_local_static_guard;
extern char MemoryManager_Instance_cbuffer[];
extern BSFixedString BSFurnitureMarkerNode_TagS, BSFixedString_QEmptyString_empty;
extern const char str_empty[];
extern void atexit_BSFixedString_QEmptyString_empty_address();
class MemoryManager {
public:
protected:
    static void UpdateInitState(char*, unsigned int*);
public:
    static MemoryManager* GetInstance() {
        if (MemoryManager_Instance_uiinitFence != 2) UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(uint64_t, unsigned int, bool);
};
class NiExtraData : public NiObject {
public:
    NiExtraData();
    const char* name;
};
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
class BSFurnitureMarkerNode;
void NiExtraData_SetName(BSFurnitureMarkerNode*, const BSFixedString&);
struct MarkerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    __forceinline MarkerArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
};
class BSFurnitureMarkerNode : public NiExtraData {
public:
    MarkerArray markers;
    __forceinline BSFurnitureMarkerNode() { NiExtraData_SetName(this, BSFurnitureMarkerNode_TagS); }
    static NiObject* CreateObject();
};
// src: PC_PDB_2019 0x141cc6bf0
NiObject* BSFurnitureMarkerNode::CreateObject() {
    void* storage = MemoryManager::GetInstance()->Allocate(sizeof(BSFurnitureMarkerNode), 0, false);
    BSFurnitureMarkerNode* node = storage ? new(storage) BSFurnitureMarkerNode : 0;
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new(&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    NiExtraData_SetName(node, BSFixedString_QEmptyString_empty);
    return node;
}

}   // namespace ns_BSFurnitureMarkerNode_CreateObject

// @f4 0x141cc6f50  bsmain/BSFurnitureMarker.cpp:78
namespace ns_BSFurnitureMarkerNode_ctor {
// src: PC_PDB_2019 0x141cc6f50

void BSTArrayBase_ctor(void* arrayBase);
void BSTArrayHeapAllocator_ctor(void* allocator);
void NiExtraData_SetName(void* extraData, const void* name);

extern const char BSFurnitureMarkerNode_TagS;

class NiExtraData : public NiObject
{
public:
    NiExtraData();
    virtual ~NiExtraData();

private:
    void* m_name;  // 0x10
};


// The dynamic array a furniture marker node keeps its markers in.
struct BSFurnitureMarkerArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10

    BSFurnitureMarkerArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

class BSFurnitureMarkerNode : public NiExtraData
{
public:
    BSFurnitureMarkerNode();
    virtual ~BSFurnitureMarkerNode();

    BSFurnitureMarkerArray MarkersA;  // 0x18
};

BSFurnitureMarkerNode::BSFurnitureMarkerNode()
    : MarkersA()
{
    NiExtraData_SetName(this, &BSFurnitureMarkerNode_TagS);
}
}   // namespace ns_BSFurnitureMarkerNode_ctor

// @f4 0x141cc6fa0  bsmain/BSFurnitureMarker.cpp:85
namespace ns_BSFurnitureMarkerNode_dtor {
// BSTArrayBase::~BSTArrayBase  // src: PC_PDB_2019 0x141b10fc0
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: PC_PDB_2019 0x141b11250
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray of plain items on the game heap: the destructor frees the block, then runs the base destructors.
// src: PC_PDB_2019 (class name BSTArray)
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~HeapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};


// src: PC_PDB_2019 (class name); layout src: reasoned (the destructor's code)
class BSFurnitureMarkerNode : public NiExtraData {
public:
    ~BSFurnitureMarkerNode();
    HeapArray unk18;  // BSTArray  src: reasoned (offset)
};

// Destroys the members in reverse order.  src: PC_PDB_2019 0x141cc6fa0
BSFurnitureMarkerNode::~BSFurnitureMarkerNode()
{
}
}   // namespace ns_BSFurnitureMarkerNode_dtor
