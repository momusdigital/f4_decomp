// Functions of bsshader/BSLODMultiIndexTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "types/NiCloningProcess.h"
#include "types/BSGeometry.h"
#include "types/NiCullingProcess.h"

// @f4 0x1428dd170  bsshader/BSLODMultiIndexTriShape.cpp:31
namespace ns_BSLODMultiIndexTriShape_CreateClone {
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



class BSMultiIndexTriShape : public BSGeometry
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

    __declspec(nothrow) BSMultiIndexTriShape();
    void CopyMembers(BSMultiIndexTriShape* clone, NiCloningProcess& kCloning);

private:
    unsigned char shapeData[496 - 352];
};

class __declspec(align(16)) BSLODMultiIndexTriShape : public BSMultiIndexTriShape
{
public:
    BSLODMultiIndexTriShape()
    {
        ucType = 6;
        memset(uiNumPrimitivesA, 0, sizeof(uiNumPrimitivesA));
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    unsigned int uiNumPrimitivesA[3][2];
};

static_assert(sizeof(BSLODMultiIndexTriShape) == 528, "layout");

// src: PC_PDB_2019 0x1428dd170
NiObject* BSLODMultiIndexTriShape::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kCamera);
    BSLODMultiIndexTriShape* clone = new BSLODMultiIndexTriShape;
    BSMultiIndexTriShape::CopyMembers(clone, kCloning);
    size_t level = 0;
    do
    {
        clone->uiNumPrimitivesA[0][level] = uiNumPrimitivesA[0][level];
        clone->uiNumPrimitivesA[1][level] = uiNumPrimitivesA[1][level];
        clone->uiNumPrimitivesA[2][level] = uiNumPrimitivesA[2][level];
    } while (++level != 2);
    return clone;
}
}   // namespace ns_BSLODMultiIndexTriShape_CreateClone

// @f4 0x1428dd480  bsshader/BSLODMultiIndexTriShape.cpp:99
namespace ns_BSLODMultiIndexTriShape_OnVisible {
// src: PC_PDB_2019 0x1428dd480

extern __declspec(thread) uint32_t etMemContextS;


struct LodInfo {
    char pad[0x11d];
    unsigned char mode;
    unsigned char lod;
};

struct MeshData {
    char pad[0x48];
    LodInfo* info;
};

class BSGeometry {
public:
    virtual void OnVisible(NiCullingProcess& kCuller);
    char data[0x130];
};

class BSMultiIndexTriShape : public BSGeometry {
public:
    MeshData* mesh;
    char rest[0x3d0];
};

class BSLODMultiIndexTriShape : public BSMultiIndexTriShape {
public:
    virtual void OnVisible(NiCullingProcess& kCuller);
    unsigned int GetNumPrimitivesAtLodMode(unsigned int a, unsigned int b) const;
    char rest2[0xcc];
};

void BSLODMultiIndexTriShape::OnVisible(NiCullingProcess& kCuller)
{
    // Allocate under a short-lived memory context while this shape is tested.
    struct Guard {
        uint32_t saved;
        Guard() : saved(etMemContextS) { etMemContextS = 0x3f; }
        ~Guard() { etMemContextS = saved; }
    } guard;

    LodInfo* info = mesh->info;
    uint32_t lod = info->lod;
    uint32_t lodAlt = lod | 0x80;
    bool custom = info->mode != 2;

    // A primitive is visible if either the current lod or the alternate lod has one,
    // for both the primary and the secondary primitive sets.
    bool b = custom;
    bool a = GetNumPrimitivesAtLodMode(lod, 0) != 0;
    if (custom) b = GetNumPrimitivesAtLodMode(lodAlt, 0) != 0;
    if (a || b)
    {
        bool d = custom;
        bool c = GetNumPrimitivesAtLodMode(lod, 1) != 0;
        if (custom) d = GetNumPrimitivesAtLodMode(lodAlt, 1) != 0;
        if (c || d)
            BSGeometry::OnVisible(kCuller);
    }
}
}   // namespace ns_BSLODMultiIndexTriShape_OnVisible
