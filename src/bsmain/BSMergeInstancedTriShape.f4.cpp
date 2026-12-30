// Functions of bsmain/BSMergeInstancedTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x141cd7b20  bsmain/BSMergeInstancedTriShape.cpp:62
namespace ns_BSMergeInstancedTriShape_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


enum MEM_CONTEXT : int
{
    kCamera = 0x3b
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiCloningProcess;

namespace BSGraphics
{
class StructuredBuffer;
class ByteBuffer;

class Renderer
{
public:
    void IncRef(StructuredBuffer* buffer);
    void IncRef(ByteBuffer* buffer);
};
}

extern BSGraphics::Renderer BSGraphics_gRenderer;

class BSTriShape : public NiObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 16, true);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, true);
    }

    __declspec(nothrow) BSTriShape();
    void CopyMembers(BSTriShape* clone, NiCloningProcess& kCloning);

private:
    unsigned char shapeData[368 - 16];
};

class __declspec(align(16)) BSMergeInstancedTriShape : public BSTriShape
{
public:
    BSMergeInstancedTriShape()
        : pShapeDataBuffer(nullptr), pLookupTableBuffer(nullptr)
    {
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    BSGraphics::StructuredBuffer* pShapeDataBuffer;
    BSGraphics::ByteBuffer* pLookupTableBuffer;
    unsigned int pVertexShaderConstants[8];
    unsigned int NumberOfPrimitivesInLodLevelA[3];
};

static_assert(sizeof(BSMergeInstancedTriShape) == 432, "layout");

// src: PC_PDB_2019 0x141cd7b20
NiObject* BSMergeInstancedTriShape::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kCamera);
    BSMergeInstancedTriShape* clone = new BSMergeInstancedTriShape;
    BSTriShape::CopyMembers(clone, kCloning);
    if (pShapeDataBuffer)
    {
        BSGraphics_gRenderer.IncRef(pShapeDataBuffer);
        clone->pShapeDataBuffer = pShapeDataBuffer;
    }
    if (pLookupTableBuffer)
    {
        BSGraphics_gRenderer.IncRef(pLookupTableBuffer);
        clone->pLookupTableBuffer = pLookupTableBuffer;
    }
    return clone;
}
}   // namespace ns_BSMergeInstancedTriShape_CreateClone

// @f4 0x141cd7d30  bsmain/BSMergeInstancedTriShape.cpp:83
namespace ns_BSMergeInstancedTriShape_CreateObject {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
// src: RTTI
class BSTriShape : public NiObject {
public:
    // BSTriShape::BSTriShape  // src: PC_PDB_2019 0x141bb6640
    BSTriShape();
    uint8_t pad010[0x160];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class BSMergeInstancedTriShape : public BSTriShape {
public:
    BSMergeInstancedTriShape() : pShapeDataBuffer(0), pLookupTableBuffer(0) {}
    static NiObject* CreateObject();

    void* pShapeDataBuffer;  // src: reasoned (+0x170)
    void* pLookupTableBuffer;  // src: reasoned (+0x178)
    uint64_t unk180;  // src: reasoned (not set by the constructor)
    uint64_t unk188;  // src: reasoned (not set by the constructor)
    uint64_t unk190;  // src: reasoned (not set by the constructor)
    uint64_t unk198;  // src: reasoned (not set by the constructor)
    uint64_t unk1a0;  // src: reasoned (not set by the constructor)
    uint64_t unk1a8;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141cd7d30
NiObject* BSMergeInstancedTriShape::CreateObject()
{
    MemoryContextScope context(0x3B);
    void* memory = GetMemoryManager().Allocate(sizeof(BSMergeInstancedTriShape), 0x10, true);
    if (memory) {
        return new (memory) BSMergeInstancedTriShape;
    }
    return 0;
}
}   // namespace ns_BSMergeInstancedTriShape_CreateObject
