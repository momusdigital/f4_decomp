// Functions of Havok/common/visualize/process/hkStatisticsProcess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "hknpCollisionTypes.h"
#include "types/hkProcessContext.h"

// @f4 0x141a90010  Havok/common/visualize/process/hkStatisticsProcess.cpp:36
namespace ns_hkStatisticsProcess_ctor {
class hkStructureLayout {
public:
  struct LayoutRules {
    hkUint8 m_bytesInPointer, m_littleEndian, m_reusePaddingOptimization,
        m_emptyBaseClassOptimization;
  } m_rules;
  hkStructureLayout(const LayoutRules &);
};
class hkObjectCopier {
public:
  enum ObjectCopierFlagBits { FLAG_NONE = 0 };
};
typedef hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned> CopierFlags;
class hkPlatformObjectWriter {
public:
  class Cache;
};
class hkArrayStreamWriter : public hkStreamWriter {
public:
  hkArrayBase<char> *m_arr;
  hkMemoryAllocator &m_allocator;
  int m_offset, m_ownerShip;
  hkArrayStreamWriter(hkArray<char> &arr)
      : m_arr(&arr), m_allocator(hkContainerHeapAllocator::s_alloc),
        m_offset(arr.getSize()), m_ownerShip(1) {
    m_arr->_reserve(m_allocator, m_arr->getSize() + 1);
    m_arr->begin()[m_arr->getSize()] = 0;
  }
  ~hkArrayStreamWriter() {
    if (!m_ownerShip) {
      hkArrayBase<char> *owned = m_arr;
      if (owned)
        hkMemoryRouter::getInstance().heap().blockFree(owned, sizeof(*owned));
    }
  }
  virtual hkBool isOk() const;
  virtual int write(const void *, int);
};
class hkObjectSerialize {
public:
  struct GlobalFixup {
    int fromOffset;
    hkUint64 toID, toClassID;
  };
  static int writeObject(hkStreamWriter *, const hkStructureLayout &, hkUint64,
                         const void *, const hkClass &, hkArray<GlobalFixup> &,
                         hkPlatformObjectWriter::Cache *, CopierFlags);
};

struct hkMonitorStreamFrameInfo {
  hkStringPtr m_heading;
  int m_indexOfTimer0, m_indexOfTimer1, m_absoluteTimeCounter;
  float m_timerFactor0, m_timerFactor1;
  int m_threadId, m_frameStreamStart, m_frameStreamEnd;
  hkMonitorStreamFrameInfo();
};
class hkProcess {
public:
  virtual ~hkProcess();
  bool m_selectable;
  void *m_inStream, *m_outStream, *m_displayHandler, *m_processHandler;
  hkProcess(bool selectable) : m_selectable(selectable) {}
};
class hkStatisticsProcess : public hkReferencedObject, public hkProcess {
public:
  hkArray<hkProcessContext *> m_contexts;
  hkArray<char> m_frameInfoBuffer, m_streamBuffer;
  hkStatisticsProcess(const hkArray<hkProcessContext *> &);
  virtual ~hkStatisticsProcess();
};
extern unsigned __int64 hkStopwatch_getTicksPerSecond();
extern hkStructureLayout::LayoutRules hkStructureLayout_MsvcWin32LayoutRules;
extern hkClass hkMonitorStreamFrameInfoClass;
// src: PC_PDB_2019 0x141a90010
hkStatisticsProcess::hkStatisticsProcess(
    const hkArray<hkProcessContext *> &contexts)
    : hkProcess(true) {
  hkMonitorStreamFrameInfo frameInfo;
  frameInfo.m_heading = 0;
  frameInfo.m_indexOfTimer1 = 1;
  frameInfo.m_absoluteTimeCounter = 0;
  frameInfo.m_indexOfTimer0 = 0;
  frameInfo.m_timerFactor0 = 1000.0f / float(hkStopwatch_getTicksPerSecond());
  frameInfo.m_timerFactor1 = 1.0f;
  {
    hkArray<hkObjectSerialize::GlobalFixup> globalFixups;
    hkArrayStreamWriter infoWriter(m_frameInfoBuffer);
    {
      hkStructureLayout layout(hkStructureLayout_MsvcWin32LayoutRules);
      hkObjectSerialize::writeObject(&infoWriter, layout, 1, &frameInfo, hkMonitorStreamFrameInfoClass,
                                     globalFixups, 0, CopierFlags(2));
    }
  }
  m_contexts = contexts;
}
}   // namespace ns_hkStatisticsProcess_ctor

// @f4 0x141a902c0  Havok/common/visualize/process/hkStatisticsProcess.cpp:62
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkStatisticsProcess_dtor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return (hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}




template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;






// A visual debugger process.  src: modding community (Buffout 4 PDB); fields not needed here
class hkProcess {
public:
    virtual ~hkProcess() {}
    unsigned char pad08[0x28];
};
// The visual debugger process that sends memory and timer statistics.  src: PC_PDB_2019 0x141a902c0 (class,
// bases, field names and types)
class hkStatisticsProcess : public hkReferencedObject, public hkProcess {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hkStatisticsProcess();

    hkArray<hkProcessContext*> m_contexts;    // +40
    hkArray<char> m_infoBuffer;               // +50
    hkArray<char> m_strBuffer;                // +60
};

// The members free their memory.  src: PC_PDB_2019 0x141a902c0
hkStatisticsProcess::~hkStatisticsProcess()
{
}
}   // namespace ns_hkStatisticsProcess_dtor
#pragma pop_macro("HK_FORCE_INLINE")
