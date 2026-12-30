// Functions of bspathfinding/BSPathingRestrictions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1425622d0  bspathfinding/BSPathingRestrictions.cpp:38
// The engine heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

void BSTArrayHeapAllocator_ctor(void* member);
void BSTArrayBase_ctor(void* member);

// Pathing data source.  src: PC_PDB_2019 (class name)
class BSPathingStreamRead {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04(uint32_t& value);
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(static_cast<Allocator*>(this));
        BSTArrayBase_ctor(static_cast<BSTArrayBase*>(this));
    }
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArrayRefCounted : public BSTArray<T, Allocator> {
public:
    BSTArrayRefCounted() : refCount(0) {}

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount();

    long refCount;
};

// src: PC_PDB_2019 (class name)
class BSPathingAvoidNode {
public:
    // src: PC_PDB_2019 0x1425196a0
    void Read(BSPathingStreamRead& stream);

private:
    // The fields are not identified yet.
    NiPoint3 unk00;
    NiPoint3 unk0C;
    NiPoint3 unk18;
};

// src: PC_PDB_2019 (class name)
class BSPathingAvoidNodeArray : public BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator> {
public:
    // src: PC_PDB_2019 0x140f56600
    bool SetSize(uint32_t count);
};

// src: PC_PDB_2019 (class name from callee symbols)
struct BSTSmartPointerIntrusiveRefCount {
};

// src: PC_PDB_2019 (template from callee symbols)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* object)
    {
        T* old = ptr;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            ptr = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return ptr; }

    T* ptr;
};

// src: PC_PDB_2019 (class name)
class BSPathingSearchAreaRestrictions {
public:
    // src: PC_PDB_2019 0x14256bcc0
    void Read(BSPathingStreamRead& stream);
};

// src: PC_PDB_2019 (class name)
class BSPathingRestrictions {
public:
    void Read(BSPathingStreamRead& stream);

    BSTSmartPointer<BSPathingAvoidNodeArray> avoidNodes;
    BSPathingSearchAreaRestrictions searchArea;
};

// src: PC_PDB_2019 0x1425622d0
void BSPathingRestrictions::Read(BSPathingStreamRead& arStream)
{
    uint32_t icount = 0;
    arStream.Unk04(icount);
    if (icount) {
        avoidNodes = new (MemoryManager::Instance().Allocate(sizeof(BSPathingAvoidNodeArray), 0, false)) BSPathingAvoidNodeArray();
        avoidNodes->SetSize(icount);
        for (uint32_t i = 0; i < icount; ++i) {
            static_cast<BSPathingAvoidNode*>(avoidNodes->data)[i].Read(arStream);
        }
    }
    searchArea.Read(arStream);
}
