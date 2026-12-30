#pragma once
// The members of hkgpCgoInternal by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkgpCgoInternal
{
    int m_config_m_semantic;   // 0x00
    int m_config_m_combinator;   // 0x04
    float m_config_m_maxDistance;   // 0x08
    float m_config_m_maxShrink;   // 0x0c
    float m_config_m_maxAngle;   // 0x10
    float m_config_m_minEdgeRatio;   // 0x14
    float m_config_m_maxAngleDrift;   // 0x18
    float m_config_m_weldDistance;   // 0x1c
    float m_config_m_updateThreshold;   // 0x20
    float m_config_m_degenerateTolerance;   // 0x24
    int m_config_m_maxVertices;   // 0x28
    char m_config_m_inverseOrientation_m_bool;   // 0x2c
    char m_config_m_proportionalShrinking_m_bool;   // 0x2d
    char m_config_m_multiPass_m_bool;   // 0x2e
    char m_config_m_multiThreaded_m_bool;   // 0x2f
    char m_config_m_protectNakedBoundaries_m_bool;   // 0x30
    char m_config_m_protectMaterialBoundaries_m_bool;   // 0x31
    char m_config_m_decimateComponents_m_bool;   // 0x32
    char pad33[0x5];
    void *m_config_m_tracker;   // 0x38
    int m_config_m_solverAccuracy;   // 0x40
    float m_config_m_minDistance;   // 0x44
    float m_config_m_minConvergence;   // 0x48
    char m_config_m_project_m_bool;   // 0x4c
    char m_config_m_buildClusters_m_bool;   // 0x4d
    char m_config_m_useAccumulatedError_m_bool;   // 0x4e
    char m_config_m_useLegacySolver_m_bool;   // 0x4f
    void *m_cstMetric;   // 0x50
    void *m_geometry;   // 0x58
    char pad60[0x8];
    unsigned int m_topology_m_memSizeAndRefCount;   // 0x68
    char pad6c[0x4];
    void *m_topology_m_vertices_m_allocator_m_firstPool;   // 0x70
    void *m_topology_m_vertices_m_used;   // 0x78
    int m_topology_m_vertices_m_numUsed;   // 0x80
    unsigned int m_topology_m_vertices_m_uid;   // 0x84
    void *m_topology_m_triangles_m_allocator_m_firstPool;   // 0x88
    void *m_topology_m_triangles_m_used;   // 0x90
    int m_topology_m_triangles_m_numUsed;   // 0x98
    unsigned int m_topology_m_triangles_m_uid;   // 0x9c
    void *m_topology_m_vMap_m_map_m_elem;   // 0xa0
    int m_topology_m_vMap_m_map_m_numElems;   // 0xa8
    int m_topology_m_vMap_m_map_m_hashMod;   // 0xac
    void *m_topology_m_eMap_m_buckets_m_data;   // 0xb0
    int m_topology_m_eMap_m_buckets_m_size;   // 0xb8
    int m_topology_m_eMap_m_buckets_m_capacityAndFlags;   // 0xbc
    int m_topology_m_eMap_m_numItems;   // 0xc0
    char padc4[0x4];
    void *m_topology_m_invalidTriangles_m_data;   // 0xc8
    int m_topology_m_invalidTriangles_m_size;   // 0xd0
    int m_topology_m_invalidTriangles_m_capacityAndFlags;   // 0xd4
    int m_topology_m_nakedEdges;   // 0xd8
    char paddc[0x4];
    void *m_topology_m_sets_m_data;   // 0xe0
    int m_topology_m_sets_m_size;   // 0xe8
    int m_topology_m_sets_m_capacityAndFlags;   // 0xec
    void *m_vertices_m_data;   // 0xf0
    int m_vertices_m_size;   // 0xf8
    int m_vertices_m_capacityAndFlags;   // 0xfc
    void *m_triangles_m_data;   // 0x100
    int m_triangles_m_size;   // 0x108
    int m_triangles_m_capacityAndFlags;   // 0x10c
    void *m_edgesStorage_m_data;   // 0x110
    int m_edgesStorage_m_size;   // 0x118
    int m_edgesStorage_m_capacityAndFlags;   // 0x11c
    void *m_edgesTree_m_nodes_m_data;   // 0x120
    int m_edgesTree_m_nodes_m_size;   // 0x128
    int m_edgesTree_m_nodes_m_capacityAndFlags;   // 0x12c
    int m_edgesTree_m_size;   // 0x130
    int m_edgesTree_m_root;   // 0x134
    int m_edgesTree_m_free;   // 0x138
    unsigned int m_edgesTree_m_prng_m_x;   // 0x13c
    unsigned int m_edgesTree_m_prng_m_y;   // 0x140
    unsigned int m_edgesTree_m_prng_m_z;   // 0x144
    unsigned int m_edgesTree_m_prng_m_w;   // 0x148
    unsigned int m_edgesTree_m_prng_m_c;   // 0x14c
    void *m_invalidEdges_m_data;   // 0x150
    int m_invalidEdges_m_size;   // 0x158
    int m_invalidEdges_m_capacityAndFlags;   // 0x15c
    void *m_sets_m_data;   // 0x160
    int m_sets_m_size;   // 0x168
    int m_sets_m_capacityAndFlags;   // 0x16c
    void *m_jobQueue_m_threads_m_data;   // 0x170
    int m_jobQueue_m_threads_m_size;   // 0x178
    int m_jobQueue_m_threads_m_capacityAndFlags;   // 0x17c
    char pad180[0x40];
    void *m_jobQueue_m_jobsLock;   // 0x1c0
    void *m_jobQueue_m_newJobEvent;   // 0x1c8
    void *m_jobQueue_m_endJobEvent;   // 0x1d0
    void *m_jobQueue_m_endThreadEvent;   // 0x1d8
    void *m_jobQueue_m_jobs_m_data;   // 0x1e0
    int m_jobQueue_m_jobs_m_size;   // 0x1e8
    int m_jobQueue_m_jobs_m_capacityAndFlags;   // 0x1ec
    void *m_jobQueue_m_jobsToDelete_m_data;   // 0x1f0
    int m_jobQueue_m_jobsToDelete_m_size;   // 0x1f8
    int m_jobQueue_m_jobsToDelete_m_capacityAndFlags;   // 0x1fc
    void *m_jobQueue_m_pendingJobIds_m_data;   // 0x200
    int m_jobQueue_m_pendingJobIds_m_size;   // 0x208
    int m_jobQueue_m_pendingJobIds_m_capacityAndFlags;   // 0x20c
    int m_jobQueue_m_numPendings;   // 0x210
    char pad214[0x4];
    void *m_lock_m_section_DebugInfo;   // 0x218
    long m_lock_m_section_LockCount;   // 0x220
    long m_lock_m_section_RecursionCount;   // 0x224
    void *m_lock_m_section_OwningThread;   // 0x228
    void *m_lock_m_section_LockSemaphore;   // 0x230
    unsigned __int64 m_lock_m_section_SpinCount;   // 0x238
};
}
