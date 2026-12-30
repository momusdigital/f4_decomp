#include "f4_common.h"
#include "BSTArray.h"
#include "types/ScrapHeap.h"
#include "types/IPathBuilderTracker.h"
// src: symbol map

extern const uint8_t BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const char str_Using_navmeshes_to_build_detailed_path_b[];
extern const char str_Using_dummy_nodes_to_build_detailed_path[];

struct BSScrapArrayAllocator {
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unk14;
};

struct SegmentArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct Functor {
    const void* unk00;
    BSScrapArrayAllocator* allocator;
};


struct BSPathingRequest {
    uint8_t unk00[0xba];
    uint8_t flagBA;
    uint8_t unkBB[0x45];
};

struct BSPathingSolution {
    uint8_t unk00[0xa0];
    uint32_t CurrentPathingNodes_iSize;
    uint8_t unkA4[8];
    uint8_t bIncompletePath;
};

struct BSPathBuilder {
    uint8_t unk00[0x38];
    BSPathingRequest* spRequest;
    BSPathingSolution* spSolution;
    bool BuildDetailedPathForLoadedVirtualNodes();
};

struct VirtualNodeSegment {
    uint32_t start;
    uint32_t end;
    uint8_t flag;
    uint8_t unk09[3];
};
void* BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Functor& functor, uint32_t count, uint32_t itemSize);
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);

bool BSPathBuilder_FindVirtualNodeSegments(BSPathBuilder* builder, SegmentArray* segments);
IPathBuilderTracker* BSPathingRequest_GetPathBuilderTracker(BSPathingRequest* request);
IPathBuilderTracker* BSTSingletonImplicit_NullPathBuilderTracker_QInstance();
void IPathBuilderTracker_Message(IPathBuilderTracker* tracker, const char* message, uint32_t first, uint32_t second);
void IPathBuilderTracker_Warning(IPathBuilderTracker* tracker, const char* message, uint32_t first, uint32_t second);
bool BSPathBuilder_BuildNavMeshPathForVirtualNodes(BSPathBuilder* builder, uint32_t first, uint32_t second);
bool BSPathBuilder_BuildStraightPathForVirtualNodes(BSPathBuilder* builder, uint32_t first, uint32_t second);

static inline IPathBuilderTracker* GetTracker(BSPathBuilder* builder)
{
    return builder->spRequest ? BSPathingRequest_GetPathBuilderTracker(builder->spRequest) : BSTSingletonImplicit_NullPathBuilderTracker_QInstance();
}

bool BSPathBuilder::BuildDetailedPathForLoadedVirtualNodes()
{
    Functor functor;
    SegmentArray segments;

    segments.allocator.pScrapHeap = 0;
    segments.allocator.pBuffer = 0;
    segments.allocator.uiAllocSize = 0;
    BSTArrayBase_ctor(&segments.base);
    functor.unk00 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    BSScrapArrayAllocator* allocatorSlot = &segments.allocator;
    segments.base.size = 0;
    functor.allocator = allocatorSlot;
    BSTArrayBase_InitialReserve(&segments.base, functor, 0, 12);

    bool result;
    if (!BSPathBuilder_FindVirtualNodeSegments(this, &segments))
        goto failure;

    {
        bool detailed = (spRequest->flagBA >> 1) & 1;
        for (uint32_t index = 0; index < segments.base.size; ++index)
        {
            VirtualNodeSegment* data = static_cast<VirtualNodeSegment*>(segments.allocator.pBuffer);
            VirtualNodeSegment* segment = &data[index];
            if (segment->flag == 0)
                goto straightPath;
            if (index == 0)
                goto navMeshPath;
            if (data[index - 1].flag == 0)
                goto navMeshPath;
            if (!detailed)
                goto setWaypointFlag;
        navMeshPath:
            {
                IPathBuilderTracker* tracker = GetTracker(this);
                IPathBuilderTracker_Message(tracker, str_Using_navmeshes_to_build_detailed_path_b, segment->start, segment->end);
                if (BSPathBuilder_BuildNavMeshPathForVirtualNodes(this, segment->start, segment->end))
                    continue;
                if (!detailed)
                    goto failure;
            }
        straightPath:
            {
                IPathBuilderTracker* tracker = GetTracker(this);
                IPathBuilderTracker_Warning(tracker, str_Using_dummy_nodes_to_build_detailed_path, segment->start, segment->end);
                if (!BSPathBuilder_BuildStraightPathForVirtualNodes(this, segment->start, segment->end))
                    goto failure;
            }
        }
        result = true;
        goto cleanup;
    }

setWaypointFlag:
    {
        BSPathingSolution* waypoint = spSolution;
        waypoint->bIncompletePath = waypoint->CurrentPathingNodes_iSize > 1;
    }

failure:
    result = false;

cleanup:
    if (segments.allocator.pBuffer)
    {
        BSScrapArrayAllocator_Deallocate(&segments.allocator);
        segments.base.size = 0;
    }
    BSTArrayBase_dtor(&segments.base);
    return result;
}
