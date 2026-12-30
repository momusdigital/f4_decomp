// Functions of Havok/common/base/algorithm/unionfind/hkUnionFind in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418e3ae0  Havok/common/base/algorithm/unionfind/hkUnionFind.cpp:312
namespace ns_hkUnionFind_sortByGroupId {
struct BucketSorter {
    const hkArray<int>* m_keys;
    int m_numKeys;

    hkResult sort(const hkArray<int>& counts, hkArray<int>& out);
};

hkResult BucketSorter::sort(const hkArray<int>& elementsPerGroup, hkArray<int>& out) {
    hkResult groupsRes = out.trySetSize(m_numKeys);
    if (groupsRes != HK_SUCCESS) {
        return HK_FAILURE;
    }
    int numBuckets = elementsPerGroup.getSize();
    if (numBuckets <= 0) {
        return HK_SUCCESS;
    }
    hkArray<int, hkContainerTempAllocator> currentGroupIndexArray;
    hkResult r2 = currentGroupIndexArray.trySetSize(numBuckets);
    if (r2 != HK_SUCCESS) {
        return HK_FAILURE;
    }
    int* offsetsPtr = currentGroupIndexArray.begin();
    int sum = 0;
    for (int i = 0; i < numBuckets; ++i) {
        offsetsPtr[i] = sum;
        sum += elementsPerGroup[i];
    }
    const int* keys = m_keys->begin();
    int* dst = out.begin();
    for (int i = 0; i < m_numKeys; ++i) {
        int idx = offsetsPtr[keys[i]]++;
        dst[idx] = i;
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkUnionFind_sortByGroupId

// @f4 0x1418e3c60  Havok/common/base/algorithm/unionfind/hkUnionFind.cpp:286
namespace ns_hkUnionFind_reindex {
struct BucketSorter {
    hkArray<int>* m_keys;
    int m_numKeys;

    void remapBuckets(const hkArray<int>& remap, int newNumBuckets, hkArray<int>& counts);
};

void BucketSorter::remapBuckets(const hkArray<int>& rindex, int numNewGroups, hkArray<int>& elementsPerGroup) {
    for (int i = 0; i < m_numKeys; ++i) {
        (*m_keys)[i] = rindex[(*m_keys)[i]];
    }
    hkArray<int, hkContainerTempAllocator> newCounts(numNewGroups, 0);
    for (int i = 0; i < elementsPerGroup.getSize(); ++i) {
        newCounts[rindex[i]] += elementsPerGroup[i];
    }
    elementsPerGroup.setSize(numNewGroups);
    for (int i = 0; i < numNewGroups; ++i) {
        elementsPerGroup[i] = newCounts[i];
    }
}
}   // namespace ns_hkUnionFind_reindex
