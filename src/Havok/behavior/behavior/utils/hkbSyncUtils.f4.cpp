// Functions of Havok/behavior/behavior/utils/hkbSyncUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkbSyncUtils.h"

// @f4 0x1419ba6a0  Havok/behavior/behavior/utils/hkbSyncUtils.cpp:22
namespace ns_hkbSyncUtils_computeCommonSyncPoints {
struct SyncPoint {
  int m_id;
  hkReal m_time;
};
class hkbGeneratorSyncInfo {
public:
  SyncPoint m_syncPoints[16];
  hkReal m_duration, m_localTime, m_playbackSpeed;
  hkInt8 m_numSyncPoints;
};

template <class K, class V>
class hkLocalPointerMap : public hkPointerMap<K, V> {
  char *m_data;
  int m_numData;

public:
  __forceinline hkLocalPointerMap(int count)
      : hkPointerMap<K, V>(hkPointerMap<K, V>::UNINITIALIZED) {
    m_numData = this->m_map.getSizeInBytesFor(count);
    m_data = hkAllocateStack<char>(m_numData);
    this->m_map.init(m_data, m_numData);
  }
  __forceinline ~hkLocalPointerMap() {
    this->m_map.clearAndDeallocate(hkContainerHeapAllocator().get(this));
    hkDeallocateStack(m_data, m_numData);
  }
};

class hkbSyncUtils {
public:
  static int computeCommonSyncPoints(hkbGeneratorSyncInfo **syncInfos, int numSyncInfos, int commonSyncPointIdsOut[]);
};

// src: PC_PDB_2019 0x1419ba6a0
int hkbSyncUtils::computeCommonSyncPoints(hkbGeneratorSyncInfo **syncInfos, int numSyncInfos,
                                          int commonSyncPointIdsOut[]) {
  hkLocalPointerMap<int, int> idToCount(32);
  hkLocalPointerMap<int, int> idToSyncInfoIndex(32);
  for (int i = 0; i < numSyncInfos; i++) {
    const hkbGeneratorSyncInfo &info = *syncInfos[i];
    idToSyncInfoIndex.clear();
    for (int j = 0; j < info.m_numSyncPoints; j++) {
      const int id = info.m_syncPoints[j].m_id;
      if (idToSyncInfoIndex.getWithDefault(id, -1) == -1) {
        hkPointerMap<int, int>::Iterator it = idToCount.findKey(id);
        if (idToCount.isValid(it))
          idToCount.setValue(it, idToCount.getValue(it) + 1);
        else
          idToCount.insert(id, 1);
        idToSyncInfoIndex.insert(id, i);
      }
    }
  }
  int numCommon = 0;
  const hkbGeneratorSyncInfo &first = *syncInfos[0];
  for (int j = 0; j < first.m_numSyncPoints; j++) {
    const int id = first.m_syncPoints[j].m_id;
    if (idToCount.getWithDefault(id, -1) == numSyncInfos) {
      commonSyncPointIdsOut[numCommon++] = id;
      idToCount.remove(id);
    }
  }
  return numCommon;
}
}   // namespace ns_hkbSyncUtils_computeCommonSyncPoints

// @f4 0x1419ba9e0  Havok/behavior/behavior/utils/hkbSyncUtils.cpp:272
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
    this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->clear();
    }
    hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

template <class T> class hkLocalBuffer {
public:
  __forceinline hkLocalBuffer(int n) : m_data(hkAllocateStack<T>(n)), m_size(n) {}
  __forceinline ~hkLocalBuffer() { hkDeallocateStack<T>(m_data, m_size); }
  T *m_data;
  int m_size;
  __forceinline T &operator[](int i) { return m_data[i]; }
};

class hkbGeneratorSyncInfo {
public:
  struct SyncPoint {
    int m_id;
    float m_time;
  };
  struct ActiveInterval {
    SyncPoint m_syncPoints[2];
    float m_fraction;
  };
  SyncPoint m_syncPoints[16];
  float m_duration, m_localTime, m_playbackSpeed;
  char m_numSyncPoints;
  hkBool m_isCyclic, m_isMirrored, m_isAdditive;
  ActiveInterval m_activeInterval;
  float m_nativePlaybackSpeed;
  bool computeActiveIntervalFromCommonPoints(int *, int);
  bool computeActiveIntervalFromOther(const hkbGeneratorSyncInfo &, bool);
};

// Both append calls pass the array as the receiver before the allocator.
extern void hkArrayBase_hkbGeneratorSyncInfo_append(hkArrayBase<hkbGeneratorSyncInfo *> *self, hkMemoryAllocator &alloc,
                          hkbGeneratorSyncInfo *const *items, int count);


// The static sync helper takes the parent first, with no object argument.
// @f4-second-body 0x1419bb570
hkbGeneratorSyncInfo *hkbSyncUtils_findAndInitializeSyncData(hkbGeneratorSyncInfo *parentSyncInfo, int numActiveSyncInfos,
                                    hkLocalArray<float> &allBlendWeights,
                                    hkLocalArray<hkbGeneratorSyncInfo *> &allSyncInfos,
                                    hkLocalBuffer<float> &durationsToNextSyncPoint,
                                    hkLocalArray<int> &commonSyncPointIds, float &outSumOfWeights) {
  outSumOfWeights = 0;
  for (int i = 0; i < allSyncInfos.getSize(); ++i)
    outSumOfWeights += allBlendWeights[i];
  if (outSumOfWeights <= 0) {
    parentSyncInfo->m_numSyncPoints = 0;
    parentSyncInfo->m_duration = parentSyncInfo->m_localTime = 0;
    parentSyncInfo->m_playbackSpeed = 1;
    parentSyncInfo->m_nativePlaybackSpeed = 1;
    parentSyncInfo->m_activeInterval.m_fraction = -1;
    return 0;
  }
  commonSyncPointIds.setSizeUnchecked(hkbSyncUtils::computeCommonSyncPoints(
      allSyncInfos.begin(), allSyncInfos.getSize(), commonSyncPointIds.begin()));
  hkbGeneratorSyncInfo *master;
  if (!numActiveSyncInfos && parentSyncInfo->m_activeInterval.m_fraction != -1)
    master = parentSyncInfo;
  else {
    master = 0;
    hkbGeneratorSyncInfo *active = 0;
    float maxWeight = -1;

    for (int i = 0; i < allSyncInfos.getSize(); ++i) {
      if (allBlendWeights[i] > maxWeight) {
        master = allSyncInfos[i];
        maxWeight = allBlendWeights[i];
        if (master->m_activeInterval.m_fraction != -1)
          active = master;
      }
    }
    master = active ? active : master;
  }
  if (!master->computeActiveIntervalFromCommonPoints(commonSyncPointIds.begin(),
                                                     commonSyncPointIds.getSize())) {
    master->m_duration = 0;
    parentSyncInfo->m_duration = parentSyncInfo->m_localTime = 0;
    parentSyncInfo->m_activeInterval.m_fraction = -1;
    parentSyncInfo->m_playbackSpeed = 1;
    return 0;
  }
  for (int i = allSyncInfos.getSize() - 1; i >= 0; --i) {
    if (allSyncInfos[i] && allSyncInfos[i] != master) {
      bool recompute = i > numActiveSyncInfos - 1;
      if (!allSyncInfos[i]->computeActiveIntervalFromOther(*master, recompute)) {
        if (!recompute)
          --numActiveSyncInfos;
        allSyncInfos[i]->m_duration = 0;
        outSumOfWeights -= allBlendWeights[i];
        allSyncInfos.removeAtAndCopy(i);
        allBlendWeights.removeAtAndCopy(i);
      }
    }
  }
  for (int i = 0; i < allSyncInfos.getSize(); ++i)
    if (allSyncInfos[i])
      durationsToNextSyncPoint[i] =
          allSyncInfos[i]->m_activeInterval.m_syncPoints[1].m_time - allSyncInfos[i]->m_localTime;
  return master;
}

// The static playback helper takes the sync array first, with no object argument.
// @f4-second-body 0x1419bb850
void hkbSyncUtils_updatePlaybackSpeeds(hkLocalArray<hkbGeneratorSyncInfo *> &allSyncInfos,
                   hkbGeneratorSyncInfo *masterSyncInfo, hkbGeneratorSyncInfo *parentSyncInfo,
                   hkLocalBuffer<float> &durationsToNextSyncPoint,
                   float desiredDurationToNextSyncPoint,
                   const hkLocalArray<int> &commonSyncPointIds) {
  if (desiredDurationToNextSyncPoint > 0.0001f &&
      masterSyncInfo->m_activeInterval.m_syncPoints[1].m_id != -2) {
    for (int i = 0; i < allSyncInfos.getSize(); ++i) {
      if (allSyncInfos[i]) {
        allSyncInfos[i]->m_playbackSpeed =
            durationsToNextSyncPoint[i] / desiredDurationToNextSyncPoint;
        if (durationsToNextSyncPoint[i] == 0.0f || desiredDurationToNextSyncPoint <= 0.000001f)
          allSyncInfos[i]->m_playbackSpeed = 1.0f;
      }
    }
  }
  if (masterSyncInfo && masterSyncInfo->m_playbackSpeed != 0.0f) {
    parentSyncInfo->m_numSyncPoints = 0;
    parentSyncInfo->m_nativePlaybackSpeed = masterSyncInfo->m_nativePlaybackSpeed;
    for (int i = 0; i < masterSyncInfo->m_numSyncPoints; ++i) {
      const hkbGeneratorSyncInfo::SyncPoint &point = masterSyncInfo->m_syncPoints[i];
      if (commonSyncPointIds.indexOf(point.m_id) != -1) {
        parentSyncInfo->m_syncPoints[parentSyncInfo->m_numSyncPoints].m_id = point.m_id;
        parentSyncInfo->m_syncPoints[parentSyncInfo->m_numSyncPoints].m_time =
            point.m_time / masterSyncInfo->m_playbackSpeed;
        ++parentSyncInfo->m_numSyncPoints;
      }
    }
    parentSyncInfo->m_duration = masterSyncInfo->m_duration / masterSyncInfo->m_playbackSpeed;
    parentSyncInfo->m_localTime = masterSyncInfo->m_localTime / masterSyncInfo->m_playbackSpeed;
    parentSyncInfo->m_activeInterval.m_fraction = -1.0f;
    parentSyncInfo->m_activeInterval = masterSyncInfo->m_activeInterval;
    parentSyncInfo->m_activeInterval.m_syncPoints[0].m_time =
        masterSyncInfo->m_activeInterval.m_syncPoints[0].m_time / masterSyncInfo->m_playbackSpeed;
    parentSyncInfo->m_activeInterval.m_syncPoints[1].m_time =
        masterSyncInfo->m_activeInterval.m_syncPoints[1].m_time / masterSyncInfo->m_playbackSpeed;
  }
  parentSyncInfo->m_playbackSpeed = 1.0f;
}

// src: PC_PDB_2019 0x1419ba9e0
void hkbSyncUtils::computePlaybackSpeeds(hkbGeneratorSyncInfo **activeSyncInfos,
                                         hkReal *activeBlendWeights, int numActiveSyncInfos,
                                         hkbGeneratorSyncInfo **newSyncInfos, hkReal *newBlendWeights,
                                         int numNewSyncInfos, hkbGeneratorSyncInfo *parentSyncInfo) {
  const int numAll = numActiveSyncInfos + numNewSyncInfos;
  hkLocalArray<hkbGeneratorSyncInfo *> allSyncInfos(numAll);
  hkArrayBase_hkbGeneratorSyncInfo_append(&allSyncInfos, hkContainerHeapAllocator().get(&allSyncInfos),
                activeSyncInfos, numActiveSyncInfos);
  hkArrayBase_hkbGeneratorSyncInfo_append(&allSyncInfos, hkContainerHeapAllocator().get(&allSyncInfos),
                newSyncInfos, numNewSyncInfos);

  hkLocalArray<hkReal> allBlendWeights(numAll);
  allBlendWeights.append(activeBlendWeights, numActiveSyncInfos);
  allBlendWeights.append(newBlendWeights, numNewSyncInfos);

  hkLocalArray<int> commonSyncPointIds(16);
  hkLocalBuffer<hkReal> durationsToNextSyncPoint(allSyncInfos.getSize());

  hkReal sumOfWeights;
  hkbGeneratorSyncInfo *masterSyncInfo =
      hkbSyncUtils_findAndInitializeSyncData(parentSyncInfo, numActiveSyncInfos, allBlendWeights, allSyncInfos,
                    durationsToNextSyncPoint, commonSyncPointIds, sumOfWeights);
  if (masterSyncInfo && sumOfWeights > 0.0f) {
    hkReal desiredDurationToNextSyncPoint = 0.0f;
    for (int i = 0; i < allSyncInfos.getSize(); ++i)
      desiredDurationToNextSyncPoint += allBlendWeights[i] * durationsToNextSyncPoint[i];
    desiredDurationToNextSyncPoint /= sumOfWeights;
    hkbSyncUtils_updatePlaybackSpeeds(allSyncInfos, masterSyncInfo, parentSyncInfo, durationsToNextSyncPoint,
                  desiredDurationToNextSyncPoint, commonSyncPointIds);
  }
}

// @f4 0x1419bbc50  Havok/common/base/container/pointermap/hklocalpointermap.h:28
namespace ns_hkLocalPointerMap_int_int_hkContainerHeapAllocator_dtor {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x1419bbc50
extern unsigned int hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkLifoAllocator
{
public:
	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char* m_pBlockEnd;
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};


template <typename K, typename V, typename OPS>
class hkMapBase
{
public:
	void clearAndDeallocate(hkMemoryAllocator& alloc);
	~hkMapBase();

	char m_pad[0x10];
};

template <typename K, typename V, typename OPS>
class hkLocalPointerMap : public hkMapBase<K, V, OPS>
{
public:
	void* m_pStorage;
	int m_iNumBytes;

	~hkLocalPointerMap()
	{
		this->clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
		hkLifoAllocator::free(m_pStorage, m_iNumBytes);
		this->clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
	}
};

template class hkLocalPointerMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >;
}   // namespace ns_hkLocalPointerMap_int_int_hkContainerHeapAllocator_dtor
