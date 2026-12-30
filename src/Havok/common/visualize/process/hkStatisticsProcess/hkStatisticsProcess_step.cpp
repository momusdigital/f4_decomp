// src: Havok 2013.2 Source/Common/Visualize/Process/hkStatisticsProcess.cpp:149-248 (PC_PDB_2019 0x141a8f930)
// Layout from PDB facts via hklayout; additions cite Havok 2013.2 / 2014 SDK headers.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "types/hkClass.h"

class hkDebugDisplayHandler;
class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkProcessContext;
class hkProcessHandler;
class hkVisualDebugger;

// src: Havok 2013.2 Common/Visualize/hkProcess.h:20 (size 0x30)
class hkProcess
{
public:
    virtual ~hkProcess();   // the vptr at 0 (declared only)
    virtual void step(float frameTimeInMs) { }   // src: Havok 2013.2 Common/Visualize/hkProcess.h:85
    hkBool m_selectable;   // 0x8
    hkDisplaySerializeIStream* m_inStream;   // 0x10
    hkDisplaySerializeOStream* m_outStream;   // 0x18
    hkDebugDisplayHandler* m_displayHandler;   // 0x20
    hkProcessHandler* m_processHandler;   // 0x28
};

// src: Havok 2013.2 Common/Visualize/Process/hkStatisticsProcess.h:19 (size 0x70)
class hkStatisticsProcess : public hkReferencedObject, public hkProcess
{
public:
    virtual void step(float frameTimeInMs);   // the target
    hkArray<hkProcessContext*, hkContainerHeapAllocator> m_contexts;   // 0x40
    hkArray<char, hkContainerHeapAllocator> m_infoBuffer;   // 0x50
    hkArray<char, hkContainerHeapAllocator> m_strBuffer;   // 0x60
};

// Havok/common/base/system/io/oarchive/hkoarchive.h:19  (size 0x20)
class hkOArchive : public hkReferencedObject
{
public:
    virtual ~hkOArchive();   // slot 0 (+0x0)
    int writeRaw(void const* buf, int nbytes);   // callee 0x1417c5ea0
    hkRefPtr<hkStreamWriter> m_writer;   // 0x10
    hkBool m_byteSwap;   // 0x18
};

// Havok/common/visualize/serialize/hkdisplayserializeostream.h:23  (size 0x20)
class hkDisplaySerializeOStream : public hkOArchive
{
public:
    virtual ~hkDisplaySerializeOStream();   // slot 0 (+0x0)
};

// Havok/common/visualize/hkprocesscontext.h:20  (size 0x90)
class hkProcessContext
{
public:
    virtual ~hkProcessContext();   // the vptr at 0 (declared only)
    hkVisualDebugger* m_owner;   // 0x8
    hkInplaceArray<char const*, 6, hkContainerHeapAllocator> m_monitorStreamBegins;   // 0x10
    hkInplaceArray<char const*, 6, hkContainerHeapAllocator> m_monitorStreamEnds;   // 0x50
};

// havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:23  (size 0x10)
struct hkMonitorStreamStringMap
{
    struct StringMap
    {
        StringMap();   // src: Havok 2013.2 hkMonitorStreamAnalyzer.h:35 (folded at 0x141a9e430)
        StringMap(hkFinishLoadedObjectFlag f);   // callee 0x141a9e430
        unsigned __int64 m_id;   // 0x0
        hkStringPtr m_string;   // 0x8
    };
    hkMonitorStreamStringMap();   // callee 0x141a9e400
    hkArray<hkMonitorStreamStringMap::StringMap, hkContainerHeapAllocator> m_map;   // 0x0
};

// Symbol map lacks ??0StringMap@hkMonitorStreamStringMap@@QEAA@XZ (ICF-folded with FinishLoaded ctor at 0x141a9e430).
extern "C" void hkMonitorStreamStringMap_StringMap_ctor_hkMonitorStreamAnalyzer(hkMonitorStreamStringMap::StringMap* self);
template<> __forceinline void hkArrayUtil::construct<hkMonitorStreamStringMap::StringMap>(hkMonitorStreamStringMap::StringMap* t, int n, hkTrait::TypeIsClass)
{
    for (int i = 0; i < n; ++i)
    {
        if (t + i)
            hkMonitorStreamStringMap_StringMap_ctor_hkMonitorStreamAnalyzer(t + i);
    }
}

// havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:175  (size 0x30)
class hkMonitorStreamAnalyzer
{
public:
    static void extractStringMap(char const* frameStart, char const* frameEnd, hkPointerMap<void const*, char const*, hkContainerHeapAllocator>& map);   // callee 0x141aa1ca0
};

// Havok/common/serialize/util/hkstructurelayout.h:16  (size 0x4)
class hkStructureLayout
{
public:
    struct LayoutRules
    {
        unsigned char m_bytesInPointer;   // 0x0
        unsigned char m_littleEndian;   // 0x1
        unsigned char m_reusePaddingOptimization;   // 0x2
        unsigned char m_emptyBaseClassOptimization;   // 0x3
    };
    hkStructureLayout(hkStructureLayout::LayoutRules const& rules);   // callee 0x1417fa0c0
    hkStructureLayout::LayoutRules m_rules;   // 0x0
};

// Havok/common/serialize/copier/hkobjectcopier.h:22  (size 0x20)
class hkObjectCopier : public hkReferencedObject
{
public:
    enum ObjectCopierFlagBits {};
    hkStructureLayout m_layoutIn;   // 0x10
    hkStructureLayout m_layoutOut;   // 0x14
    hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int> m_flags;   // 0x18
    hkBool m_byteSwap;   // 0x1c
};

// Havok/common/serialize/serialize/hkobjectwriter.h:14  (size 0x10)
class hkObjectWriter : public hkReferencedObject
{
public:
};

// Havok/common/serialize/serialize/platform/hkplatformobjectwriter.h:19  (size 0x20)
class hkPlatformObjectWriter : public hkObjectWriter
{
public:
    class Cache;
    hkObjectCopier* m_copier;   // 0x10
    hkPlatformObjectWriter::Cache* m_cache;   // 0x18
};

// Havok/common/visualize/serialize/hkobjectserialize.h:24  (size 0x1)
class hkObjectSerialize
{
public:
    struct GlobalFixup { int fromOffset; unsigned __int64 toID; unsigned __int64 toClassID; };   // src: Havok 2013.2 hkObjectSerialize.h:35-42
    static int writeObject(hkStreamWriter* s, hkStructureLayout const& destLayout, unsigned __int64 dataID, void const* data, hkClass const& klass, hkArray<hkObjectSerialize::GlobalFixup, hkContainerHeapAllocator>& globalFixups, hkPlatformObjectWriter::Cache* cache, hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int> flags);   // callee 0x141a9b6a0
};

extern "C" void hkOArchive_write32u(hkOArchive* self, unsigned int u);   // hkOArchive::write32u (PDB 1.10.155)
extern "C" void hkOArchive_write8u(hkOArchive* self, unsigned char u);   // hkOArchive::write8u (PDB 1.10.155)
extern "C" void hkOArchive_write32(hkOArchive* self, int i);   // hkOArchive::write32 (PDB 1.10.155)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream::ThreadLocalIndex
extern unsigned int hkStatisticsProcess_protocolVersion;   // hkStatisticsProcess::protocolVersion (Havok 2014 SDK hkStatisticsProcess.h:37)
extern const hkStructureLayout::LayoutRules hkStructureLayout_MsvcWin32LayoutRules;   // hkStructureLayout::MsvcWin32LayoutRules
extern const hkClass hkMonitorStreamStringMapClass;   // hkMonitorStreamStringMapClass


// src: Havok 2013.2 Common/Base/System/Io/Writer/Array/hkArrayStreamWriter.h:180-256
class hkArrayStreamWriter : public hkStreamWriter
{
public:
    enum ArrayOwnership { ARRAY_TAKE, ARRAY_BORROW };

    void nullTerminate()
    {
        m_arr->_reserve(m_allocator, m_arr->getSize() + 1);
        m_arr->begin()[m_arr->getSize()] = 0;
    }

    hkArrayStreamWriter(hkArray<char, hkContainerHeapAllocator>* arr, ArrayOwnership o)
        : m_arr(arr), m_allocator(hkArray<char, hkContainerHeapAllocator>::AllocatorType().get(arr)), m_offset(arr->getSize()), m_ownerShip(o)
    {
        nullTerminate();
    }

    ~hkArrayStreamWriter()
    {
        if (m_ownerShip == ARRAY_TAKE)
        {
            delete m_arr;
        }
    }

    virtual void clear();
    virtual int write(const void* mem, int size);
    virtual hkBool isOk() const { return true; }
    virtual hkBool seekTellSupported() const { return true; }
    virtual hkResult seek(int offset, SeekWhence whence);
    virtual int tell() const { return m_offset; }

protected:
    hkArrayBase<char>* m_arr;
    hkMemoryAllocator& m_allocator;
    int m_offset;
    ArrayOwnership m_ownerShip;
};

void hkStatisticsProcess::step(float frameTimeInMs)
{
    if (!m_outStream)
        return;

    hkArray<hkObjectSerialize::GlobalFixup, hkContainerHeapAllocator> globalFixups;

    hkArray<const char*, hkContainerHeapAllocator> starts;
    hkArray<const char*, hkContainerHeapAllocator> ends;
    for (int ci = 0; ci < m_contexts.getSize(); ++ci)
    {
        if (m_contexts[ci]->m_monitorStreamBegins.getSize() > 0)
        {
            starts = m_contexts[ci]->m_monitorStreamBegins;
            ends = m_contexts[ci]->m_monitorStreamEnds;
            break;
        }
    }

    if (starts.getSize() == 0)
    {
        hkMonitorStream& stream = *(hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
        char* monStreamBegin = stream.m_start;
        char* monStreamEnd = stream.m_end;
        starts.pushBack(monStreamBegin);
        ends.pushBack(monStreamEnd);
    }

    m_strBuffer.setSize(0);
    int totalMonLen = 0;
    {
        hkPointerMap<const void*, const char*, hkContainerHeapAllocator> strPtrMap;
        hkMonitorStreamStringMap strMap;

        for (int ms = 0; ms < starts.getSize(); ++ms)
        {
            hkMonitorStreamAnalyzer::extractStringMap(starts[ms], ends[ms], strPtrMap);
            totalMonLen += static_cast<int>(ends[ms] - starts[ms]);
        }

        for (hkPointerMap<const void*, const char*, hkContainerHeapAllocator>::Iterator itr = strPtrMap.getIterator(); strPtrMap.isValid(itr); itr = strPtrMap.getNext(itr))
        {
            hkMonitorStreamStringMap::StringMap& newEntry = strMap.m_map.expandOne();
            newEntry.m_id = hkUlong(strPtrMap.getKey(itr));
            newEntry.m_string = strPtrMap.getValue(itr);
        }

        hkArrayStreamWriter strWriter(&m_strBuffer, hkArrayStreamWriter::ARRAY_BORROW);
        hkObjectSerialize::writeObject(&strWriter, hkStructureLayout_MsvcWin32LayoutRules, 0x1, &strMap, hkMonitorStreamStringMapClass, globalFixups, 0, hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int>(2));
    }

    if (totalMonLen < 1)
        return;

    int numStreams = starts.getSize();
    int infoBufSize = m_infoBuffer.getSize();
    int strBufSize = m_strBuffer.getSize();
    const int packetSize = 1 + 4 + (totalMonLen + (4 * numStreams) + 4) + (strBufSize + 4) + (infoBufSize + 4);

    hkOArchive_write32u(m_outStream, packetSize);
    hkOArchive_write8u(m_outStream, 0xd4);

    hkOArchive_write32(m_outStream, hkStatisticsProcess_protocolVersion);
    hkOArchive_write32(m_outStream, infoBufSize);
    if (infoBufSize > 0)
        m_outStream->writeRaw(m_infoBuffer.begin(), infoBufSize);

    hkOArchive_write32(m_outStream, strBufSize);
    if (strBufSize > 0)
        m_outStream->writeRaw(m_strBuffer.begin(), strBufSize);

    hkOArchive_write32(m_outStream, numStreams);
    for (int si = 0; si < numStreams; ++si)
    {
        int monLen = static_cast<int>(ends[si] - starts[si]);
        hkOArchive_write32(m_outStream, monLen);
        if (monLen > 0)
            m_outStream->writeRaw(starts[si], monLen);
    }
}
