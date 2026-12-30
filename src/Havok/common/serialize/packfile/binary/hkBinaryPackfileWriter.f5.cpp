// Functions of Havok/common/serialize/packfile/binary/hkBinaryPackfileWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkStringMapOperations.h"
#include "types/hkRelocationInfo.h"
#include "types/hkObjectWriter.h"
#include "types/hkPackfileSectionHeader.h"
#include "types/hkClass.h"

// @f4 0x1417dfe70  Havok/common/serialize/packfile/binary/hkBinaryPackfileWriter.cpp:506
// src: PC_PDB_2019 0x1417dfe70
// src: Havok 2013.2 hkBinaryPackfileWriter.cpp:494

template<class V, class A> class hkStorageStringMap;

class hkObjectCopier
{
public:
    enum ObjectCopierFlagBits
    {
        FLAG_NONE = 0x0,
        FLAG_APPLY_DEFAULT_IF_SERIALIZE_IGNORED = 0x1,
        FLAG_RESPECT_SERIALIZE_IGNORED = 0x2
    };
    typedef hkFlags<ObjectCopierFlagBits, hkUint32> ObjectCopierFlags;
};

class hkStructureLayout
{
public:
    struct LayoutRules
    {
        unsigned char m_bytesInPointer;
        unsigned char m_littleEndian;
        unsigned char m_reusePaddingOptimization;
        unsigned char m_emptyBaseClassOptimization;
    };

    const LayoutRules& getRules() const { return m_rules; }

private:
    LayoutRules m_rules;
};

extern const hkStructureLayout::LayoutRules hkStructureLayout_HostLayoutRules; // hkStructureLayout::HostLayoutRules


class hkPlatformObjectWriter : public hkObjectWriter
{
public:
    class Cache;
    hkPlatformObjectWriter(const hkStructureLayout& layout, Cache* cache = 0,
                           hkObjectCopier::ObjectCopierFlags flags = hkObjectCopier::FLAG_RESPECT_SERIALIZE_IGNORED);
    virtual hkResult writeObject(hkStreamWriter* stream, const void* data,
                                 const hkClass& klass, hkRelocationInfo& relocations);
    virtual hkResult writeRaw(hkStreamWriter* stream, const void* data, int size);
    const hkStructureLayout& getLayout() const;

private:
    hkObjectCopier* m_copier;
    Cache* m_cache;
};

template<class Operations, class Allocator>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Operations ops = Operations());
    ~hkCachedHashMap();
    hkUlong getWithDefault(hkUlong key, hkUlong fallback) const;

private:
    struct Elem;
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

template<class V, class A = hkContainerHeapAllocator>
class hkStringMap
{
public:
    hkStringMap() {}
    V getWithDefault(const char* key, V fallback) const
    {
        return static_cast<V>(m_map.getWithDefault(reinterpret_cast<hkUlong>(key), hkUlong(fallback)));
    }

private:
    hkCachedHashMap<hkStringMapOperations, A> m_map;
};




template<class K, class V, class M>
class hkSerializeMultiMap
{
    struct Value;
    hkArray<Value> m_valueChain;
    M m_indexMap;
    int m_freeChainStart;
};

class hkPackfileWriter : public hkReferencedObject
{
public:
    struct PendingWrite
    {
        const void* m_pointer;
        const hkClass* m_klass;
        const void* m_origPointer;
        const hkClass* m_origClass;
        int m_sectionIndex;
        int m_dataSize;
    };
    struct Options
    {
        unsigned int m_userTag;
        hkStructureLayout m_layout;
        hkBool m_writeMetaInfo;
        hkBool m_writeSerializedFalse;
        const char* m_contentsVersion;
        hkArray<unsigned short> m_truePredicates;
    };

    virtual hkResult save(hkStreamWriter* stream, const Options& options) = 0;

protected:
    hkArray<PendingWrite> m_pendingWrites;
    hkPointerMap<const void*, int> m_knownObjects;
    hkPointerMap<const void*, const char*> m_imports;
    hkPointerMap<const void*, const char*> m_exports;
    hkStringMap<const hkClass*> m_knownClasses;
    hkPointerMap<const void*, const void*> m_replacements;
    hkArray<char*> m_knownSections;
    hkStringMap<int> m_sectionTagToIndex;
    hkArray<hkVariant> m_objectsWithUnregisteredClass;
    int m_contentsPtrPWIndex;
    int m_contentsClassPWIndex;
    int m_numDataInstances;
    int m_numClassInstances;
    hkPointerMap<const void*, unsigned int> m_sectionOverrideByPointer;
    hkStringMap<unsigned int> m_sectionOverrideByType;
    hkSerializeMultiMap<const void*, int, hkPointerMap<const void*, int>> m_pwIndexesFromReferencedPointer;
    Options m_startOptions;
};

// src: Havok 2013.2 hkSubStreamWriter.h:18
class hkSubStreamWriter : public hkStreamWriter
{
public:
    hkSubStreamWriter(hkStreamWriter* child)
        : m_childStream(child)
    {
        m_startOffset = m_childStream->tell();
    }
    virtual hkBool isOk() const;
    virtual int write(const void* buf, int nbytes);
    virtual void flush();
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int offset, SeekWhence whence);
    virtual int tell() const;

protected:
    hkStreamWriter* m_childStream;
    int m_startOffset;
};

namespace
{
struct WriteLocation
{
    int m_sectionIndex;
    int m_offset;
};

template<typename T>
int getArraySizeInBytes(const hkArray<T>& a)
{
    return a.getSize() * sizeof(T);
}
}

class hkBinaryPackfileWriter : public hkPackfileWriter
{
    struct SaveContext
    {
        SaveContext(const Options& options)
            : m_options(options)
            , m_writer(options.m_layout)
            , m_endianSwapRequired(hkStructureLayout_HostLayoutRules.m_littleEndian != options.m_layout.getRules().m_littleEndian)
        {
        }
        ~SaveContext();

        const Options& m_options;
        hkArray<hkPackfileSectionHeader> m_sectionHeaders;
        hkArray<WriteLocation> m_locations;
        hkStreamWriter* m_stream;
        hkPlatformObjectWriter m_writer;
        hkStringMap<int> m_usedClassNames;
        hkArray<hkRelocationInfo> m_relocsBySect;
        hkBool m_endianSwapRequired;
    };

public:
    virtual hkResult save(hkStreamWriter* stream, const Options& options);

private:
    void fillSectionTags(SaveContext& context);
    void writeAllObjects(SaveContext& context);
    void doDeferredWrites(SaveContext& context, int sectionHeadersStart);
    hkBool m_writeSerializeIgnore;
};

extern "C" void saveFileHeader(hkPlatformObjectWriter* writer, hkStreamWriter* stream, const hkPackfileWriter::Options& options, int numSections); // saveFileHeader

hkResult hkBinaryPackfileWriter::save(hkStreamWriter* origStream, const Options& options)
{
    if (origStream->seekTellSupported() == false)
    {
        return HK_FAILURE;
    }
    SaveContext context(options);
    hkSubStreamWriter subStream(origStream);
    hkStreamWriter* stream = &subStream;

    context.m_stream = stream;

    fillSectionTags(context);

    saveFileHeader(&context.m_writer, context.m_stream, options, context.m_sectionHeaders.getSize());

    int sectionListStart = stream->tell();

    stream->seek(getArraySizeInBytes(context.m_sectionHeaders), hkStreamWriter::STREAM_CUR);

    writeAllObjects(context);

    int endOfFile = stream->tell();

    doDeferredWrites(context, sectionListStart);

    stream->seek(endOfFile, hkStreamWriter::STREAM_SET);
    stream->flush();

    return stream->isOk() ? HK_SUCCESS : HK_FAILURE;
}
