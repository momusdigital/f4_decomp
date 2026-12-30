// Functions of bsshader/BSMeshLODTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "Setting.h"
#include "NiObjectNET.h"
#include "types/NiCloningProcess.h"

// @f4 0x1428bcdf0  bsshader/BSMeshLODTriShape.cpp:34
namespace ns_BSMeshLODTriShape_CreateClone {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};


extern __declspec(thread) unsigned int etMemContextS;
class MemoryContext {
public:
    explicit MemoryContext(unsigned int current) : previous(etMemContextS) { etMemContextS = current; }
    ~MemoryContext() { etMemContextS = previous; }
private:
    unsigned int previous;
};

template<class Storage> struct NiTFlags {
    Storage bits;
    void Set(Storage mask) { bits |= mask; }
};
class NiAVObject : public NiObjectNET {
public:
    class NiNode* parent;
    NiTransform local, world;
    NiBound worldBound;
    NiTransform previousWorld;
    class NiCollisionObject* collisionObject;
    NiTFlags<uint64_t> flags;
    uintptr_t userData;
    float fadeAmount;
    int8_t multType, meshLODFadingLevel, currentMeshLODLevel, previousMeshLODLevel;
};

class BSGeometry : public NiAVObject {
public:
    NiBound modelBound;
    class NiProperty* properties[2];
    void* skinInstance;
    void* rendererData;
    uint64_t vertexDesc;
    unsigned char type;
    bool registered;
};

class BSTriShape : public BSGeometry {
public:
    BSTriShape();
    void CopyMembers(BSTriShape* clone, NiCloningProcess& process);
    unsigned int TriangleCount;
    unsigned short VertexCount;

};

static_assert(sizeof(BSTriShape) == 0x170, "BSTriShape layout");
class BSMeshLODTriShape : public BSTriShape {
public:
    BSMeshLODTriShape() {
        type = 5;
        flags.Set(0x1000);
        for (unsigned int i = 0; i < 3; ++i)
            uiNumPrimitivesA[i] = 0;
    }
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    virtual ~BSMeshLODTriShape();
    static void* operator new(size_t size) { return MemoryManager::GetSingleton()->Allocate(size, 16, true); }
    unsigned int uiNumPrimitivesA[3];
};

// src: PC_PDB_2019 0x1428bcdf0
NiObject* BSMeshLODTriShape::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContext context(0x3B);
    BSMeshLODTriShape* clone = new BSMeshLODTriShape();
    CopyMembers(clone, kCloning);
    for (unsigned int i = 0; i < 3; ++i)
        clone->uiNumPrimitivesA[i] = uiNumPrimitivesA[i];
    return clone;
}
}   // namespace ns_BSMeshLODTriShape_CreateClone

// @f4 0x1428bd300  bsshader/BSMeshLODTriShape.cpp:212
namespace ns_BSMeshLODTriShape_OnVisible {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

class NiCullingProcess;

struct ShaderPropertyData
{
    char pad000[0x11d];
    uint8_t mode;       // 0x11d
    uint8_t lodFlags;   // 0x11e
};

struct ShaderProperty
{
    char pad000[0x48];
    ShaderPropertyData* data;     // 0x48
};

class BSGeometry
{
public:
    virtual void Slot0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot3();
    virtual void Slot4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess& kCuller);
    char pad008[0x138 - 8];
    ShaderProperty* shaderProperty;   // 0x138 placeholder
};

struct ScopedContext
{
    uint32_t saved;
    ScopedContext(uint32_t v) throw() { saved = etMemContextS; etMemContextS = v; }
    ~ScopedContext() throw() { etMemContextS = saved; }
};

class BSMeshLODTriShape : public BSGeometry
{
public:
    virtual void OnVisible(NiCullingProcess& kCuller);
    unsigned int GetNumPrimitivesAtLodMode(unsigned int auiLodMode) const;
    char pad140[0x170 - 0x140];
    unsigned int uiNumPrimitivesA[3];
};

// src: PC_PDB_2019 0x1428bd300
void BSMeshLODTriShape::OnVisible(NiCullingProcess& kCuller)
{
    ScopedContext scope(0x3f);
    ShaderPropertyData* data = shaderProperty->data;
    unsigned int lod = data->lodFlags;
    bool b = data->mode != 2;
    bool a = GetNumPrimitivesAtLodMode(lod) != 0;
    if (b)
        b = GetNumPrimitivesAtLodMode(lod | 0x80) != 0;
    if (a || b)
        BSGeometry::OnVisible(kCuller);
}
}   // namespace ns_BSMeshLODTriShape_OnVisible
