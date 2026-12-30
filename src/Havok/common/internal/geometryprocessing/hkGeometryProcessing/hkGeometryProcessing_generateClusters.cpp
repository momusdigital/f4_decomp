#include "f4_common.h"
#define g_vectorfConstants g_vectorfConstants_2
#define g_intVectorConstants g_intVectorConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#include "hkPlanarPrelude.h"
#undef hkSse_floatTwo
#undef g_intVectorConstants
#undef g_vectorfConstants

// src: PC_PDB_2019 hkGeometryProcessing
struct hkGeometryProcessing
{
    static void generateClusters(const hkArray<hkVector4f, hkContainerHeapAllocator>& data,
        const hkArray<hkSimdFloat32, hkContainerHeapAllocator>* weights, int numClusters,
        hkArray<int, hkContainerHeapAllocator>& clusterIds, int maxIterations);
};

static_assert(sizeof(hkArray<hkVector4f>) == 16, "point array");
static_assert(sizeof(hkArray<hkSimdFloat32>) == 16, "weight array");
static_assert(sizeof(hkArray<int>) == 16, "cluster array");
static_assert(sizeof(hkVector4f) == 16, "point");
static_assert(sizeof(hkSimdFloat32) == 16, "weight");

// src: PC_PDB_2019 0x1418066b0
void hkGeometryProcessing::generateClusters(const hkArray<hkVector4f, hkContainerHeapAllocator>& data,
    const hkArray<hkSimdFloat32, hkContainerHeapAllocator>* weights, int numClusters,
    hkArray<int, hkContainerHeapAllocator>& clusterIds, int maxIterations)
{
    const int numData = data.getSize();
    clusterIds.setSize(numData);
    for (int i = 0; i < numData; ++i)
        clusterIds[i] = i % numClusters;

    hkArray<hkVector4f> sites;
    sites.setSize(numClusters);
    hkArray<hkSimdFloat32> sums;
    sums.setSize(numClusters);
    hkString::memClear16(sites.begin(), numClusters);
    hkString::memClear16(sums.begin(), numClusters);

    for (int iteration = 0; iteration < maxIterations; ++iteration)
    {
        if (weights)
        {
            for (int i = 0; i < numData; ++i)
            {
                int cluster = clusterIds[i];
                const hkSimdFloat32 weight = (*weights)[i];
                sums[cluster].add(weight);
                sites[cluster].addMul(weight, data[i]);
            }
        }
        else
        {
            for (int i = 0; i < numData; ++i)
            {
                int cluster = clusterIds[i];
                sums[cluster].add(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
                sites[cluster].add(data[i]);
            }
        }
        for (int cluster = 0; cluster < numClusters; ++cluster)
        {
            hkSimdFloat32 inverse;
            inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(sums[cluster]);
            sites[cluster].mul(inverse);
            sums[cluster].setZero();
        }
        const hkIntVector one = hkIntVector::getConstant<HK_QUADINT_1>();
        int changes = 0;
        for (int i = 0; i < numData; ++i)
        {
            hkSimdFloat32 minDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
            hkIntVector bestCluster;
            bestCluster.splatImmediate32<-1>();
            hkIntVector currentCluster;
            currentCluster.setZero();
            for (int cluster = 0; cluster < numClusters; ++cluster)
            {
                hkVector4f delta;
                delta.setSub(data[i], sites[cluster]);
                hkSimdFloat32 distance = delta.lengthSquared<4>();
                hkVector4fComparison closer = distance.less(minDistance);
                bestCluster.setSelect(closer, currentCluster, bestCluster);
                minDistance.setSelect(closer, distance, minDistance);
                hkIntVector nextCluster;
                nextCluster.setAddS32(one, currentCluster);
                currentCluster = nextCluster;
            }
            if (bestCluster.greaterEqualS32(hkIntVector::getConstant<HK_QUADINT_0>()).anyIsSet())
            {
                hkIntVector oldCluster;
                oldCluster.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(&clusterIds[i]));
                if (!oldCluster.equalS32(bestCluster).allAreSet<hkVector4ComparisonMask::MASK_X>())
                    ++changes;
                bestCluster.store<1>(&clusterIds[i]);
            }
        }
        if (changes == 0)
            break;
    }
}
