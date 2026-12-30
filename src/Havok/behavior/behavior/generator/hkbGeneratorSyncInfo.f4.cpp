// Functions of Havok/behavior/behavior/generator/hkbGeneratorSyncInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418bc250  Havok/behavior/behavior/generator/hkbGeneratorSyncInfo.cpp:271
namespace ns_hkbGeneratorSyncInfo_findNextSyncPoint {
class hkbGeneratorSyncInfo {
public:
  struct SyncPoint {
    SyncPoint() {}
    enum { INVALID_ID = -1, START_OF_GENERATOR_ID = -2 };
    int m_id;
    hkReal m_time;
  };
  static const int MAX_SYNC_POINTS = 16;
  SyncPoint m_syncPoints[MAX_SYNC_POINTS];
  hkReal m_duration;
  hkReal m_localTime;
  hkReal m_playbackSpeed;
  hkInt8 m_numSyncPoints;
  hkBool m_isCyclic;

protected:
  void findNextSyncPoint(hkReal startTime, const int *syncPointIds, int numSyncPointIds,
                         SyncPoint &syncPointOut) const;
};

// src: PC_PDB_2019 0x1418bc250
void hkbGeneratorSyncInfo::findNextSyncPoint(hkReal startTime, const int *syncPointIds, int numSyncPointIds,
                                             SyncPoint &syncPointOut) const {
  hkArray<int> ids(const_cast<int *>(syncPointIds), numSyncPointIds, numSyncPointIds);
  syncPointOut.m_time = m_duration;
  syncPointOut.m_id = SyncPoint::START_OF_GENERATOR_ID;
  const long long n = m_numSyncPoints;
  int index = 0;
  for (long long i = 0; i < n; ++i, ++index) {
    if (startTime >= m_syncPoints[i].m_time) {
      continue;
    }
    if (ids.indexOf(m_syncPoints[i].m_id) != -1) {
      syncPointOut = m_syncPoints[index];
      return;
    }
  }
  if (m_isCyclic) {
    index = 0;
    for (long long i = 0; i < n; ++i, ++index) {
      if (!(startTime >= m_syncPoints[i].m_time)) {
        break;
      }
      if (ids.indexOf(m_syncPoints[i].m_id) != -1) {
        syncPointOut = m_syncPoints[index];
        hkReal &outTime = syncPointOut.m_time;
        outTime = outTime + m_duration;
        return;
      }
    }
  }
}
}   // namespace ns_hkbGeneratorSyncInfo_findNextSyncPoint

// @f4 0x1418bc3a0  Havok/behavior/behavior/generator/hkbGeneratorSyncInfo.cpp:312
namespace ns_hkbGeneratorSyncInfo_findPreviousSyncPoint {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct SyncIdAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

struct hkbGeneratorSyncInfo
{
    struct SyncPoint
    {
        int m_id;
        float m_time;
    };

    SyncPoint m_syncPoints[16];
    float m_duration;
    float m_localTime;
    float m_playbackSpeed;
    char m_numSyncPoints;
    hkBool m_isCyclic;
    hkBool m_isMirrored;
    hkBool m_isAdditive;

    void findPreviousSyncPoint(float startTime, const int* syncPointIds, int numSyncPointIds, SyncPoint& syncPointOut) const;
};

// src: PC_PDB_2019 0x1418bc3a0
void hkbGeneratorSyncInfo::findPreviousSyncPoint(float startTime, const int* syncPointIds, int numSyncPointIds, SyncPoint& syncPointOut) const
{
    syncPointOut.m_time = 0.0f;
    syncPointOut.m_id = -2;

    hkArray<int, SyncIdAllocator> ids(const_cast<int*>(syncPointIds), numSyncPointIds, numSyncPointIds);

    for (int j = m_numSyncPoints - 1; j >= 0; j--) {
        if (startTime > m_syncPoints[j].m_time) {
            if (ids.indexOf(m_syncPoints[j].m_id) != -1) {
                syncPointOut = m_syncPoints[j];
                return;
            }
        }
    }

    if (m_isCyclic) {
        for (int i = m_numSyncPoints - 1; i >= 0; i--) {
            if (startTime > m_syncPoints[i].m_time)
                break;
            if (ids.indexOf(m_syncPoints[i].m_id) != -1) {
                syncPointOut = m_syncPoints[i];
                syncPointOut.m_time -= m_duration;
                break;
            }
        }
    }
}
}   // namespace ns_hkbGeneratorSyncInfo_findPreviousSyncPoint

// @f4 0x1418bc4e0  Havok/behavior/behavior/generator/hkbGeneratorSyncInfo.cpp:359
namespace ns_hkbReferencedGeneratorSyncInfo_ctor_hkbGeneratorSyncInfo {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ??0hkbReferencedGeneratorSyncInfo@@QEAA@AEBVhkbGeneratorSyncInfo@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/Generator/hkbGeneratorSyncInfo.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
class hkbGeneratorSyncInfo;
class hkbReferencedGeneratorSyncInfo;
class hkbGeneratorSyncInfo
{
public:
	struct ActiveInterval;
	struct SyncPoint;
	struct SyncPoint
	{
		int m_id;
		float m_time;
	};
	struct ActiveInterval
	{
		hkbGeneratorSyncInfo::SyncPoint m_syncPoints[2];
		ActiveInterval();
		float m_fraction;
	};
	hkbGeneratorSyncInfo::SyncPoint m_syncPoints[16];
	float m_duration;
	float m_localTime;
	float m_playbackSpeed;
	int8_t m_numSyncPoints;
	hkBool m_isCyclic;
	hkBool m_isMirrored;
	hkBool m_isAdditive;
	hkbGeneratorSyncInfo::ActiveInterval m_activeInterval;
	float m_nativePlaybackSpeed;
};
class hkbReferencedGeneratorSyncInfo : public hkReferencedObject
{
public:
	hkbReferencedGeneratorSyncInfo(hkbGeneratorSyncInfo const & syncInfo);
	hkbGeneratorSyncInfo m_syncInfo;
};
namespace hkString {
	void memCpy(void* dst, const void* c, int n);
}
hkbReferencedGeneratorSyncInfo::hkbReferencedGeneratorSyncInfo(hkbGeneratorSyncInfo const & syncInfo)
{
    typedef hkbGeneratorSyncInfo::ActiveInterval AI;
    hkbReferencedGeneratorSyncInfo * savedThis = this;
    ((void (*)(void *, void const *, unsigned int))hkString::memCpy)(&m_syncInfo, &syncInfo, sizeof(hkbGeneratorSyncInfo));
    hkbGeneratorSyncInfo * __restrict p = &m_syncInfo;
    p->m_isMirrored = 0;
}
}   // namespace ns_hkbReferencedGeneratorSyncInfo_ctor_hkbGeneratorSyncInfo
