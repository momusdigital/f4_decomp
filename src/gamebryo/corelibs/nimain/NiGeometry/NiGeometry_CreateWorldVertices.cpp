#include "f4_common.h"
#include "MemoryManager.h"
#include "shared/Point3.h"
#include "NiTransform.h"
#include "NiBound.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiNode.h"
#include "types/NiCollisionObject.h"

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

struct SceneHeap {};

inline void* operator new[](size_t bytes, SceneHeap)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 0, false);
}




struct NiGeometryData
{
    const void* dispatch;
    uint32_t m_uiRefCount;
    uint32_t objectFlags;
    uint16_t vertexCount;
    uint16_t m_usID;
    NiBound bounds;
    uint64_t vertexFlags;
    const Point3* vertices;
};

struct NiGeometry
{
    const void* dispatch;
    uint32_t m_uiRefCount;
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform world;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    uint64_t m_uFlags;
    void* uiUserData;
    uint64_t vertexDescription;
    void* shaderProperty;
    void* alphaProperty;
    const NiGeometryData* data;

    Point3* NiGeometry_CreateWorldVertices() const;
};

void NiTransform_TransformPoints(const NiTransform& transform, uint16_t count,
                   const Point3* vertices, Point3* transformed);

Point3* NiGeometry::NiGeometry_CreateWorldVertices() const
{
    const uint16_t count = data->vertexCount;
    if (!count)
        return 0;

    const SceneHeap heap;
    Point3* transformed = new (heap) Point3[count];
    NiTransform_TransformPoints(world, data->vertexCount, data->vertices, transformed);
    return transformed;
}
