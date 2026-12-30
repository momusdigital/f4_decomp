// src: PC_PDB_2019 0x1417e0b10
// src: Havok 2013.2 hkBinaryPackfileWriter.cpp:419
#include "hkPlanarPrelude.h"
#include "shared/hkStringMapOperations.h"
#include "types/hkObjectWriter.h"
#include "types/hkPackfileSectionHeader.h"
#include "types/hkClass.h"

class hkRelocationInfo;
class hkObjectCopier;
template<class V, class A> class hkStorageStringMap;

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
    virtual hkResult writeObject(hkStreamWriter* stream, const void* data,
                                 const hkClass& klass, hkRelocationInfo& relocations);
    virtual hkResult writeRaw(hkStreamWriter* stream, const void* data, int size);
    const hkStructureLayout& getLayout() const;

private:
    class Cache;
    hkObjectCopier* m_copier;
    Cache* m_cache;
};

template<class Operations, class Allocator>
class hkCachedHashMap
{
public:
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
    V getWithDefault(const char* key, V fallback) const
    {
        return static_cast<V>(m_map.getWithDefault(reinterpret_cast<hkUlong>(key), hkUlong(fallback)));
    }

private:
    hkCachedHashMap<hkStringMapOperations, A> m_map;
};


class hkRelocationInfo
{
public:
    struct Local
    {
        int m_fromOffset;
        int m_toOffset;
    };
    struct Global
    {
        int m_fromOffset;
        void* m_toAddress;
        const hkClass* m_toClass;
        hkBool32 m_related;
    };
    struct Finish
    {
        int m_fromOffset;
        const char* m_className;
    };
    struct Import
    {
        int m_fromOffset;
        const char* m_identifier;
    };

    hkRelocationInfo() : m_pool(0) {}
    ~hkRelocationInfo();

    hkArray<Local> m_local;
    hkArray<Global> m_global;
    hkArray<Finish> m_finish;
    hkArray<Import> m_imports;
    hkStorageStringMap<int, hkContainerHeapAllocator>* m_pool;
};


class hkOArchive : public hkReferencedObject
{
public:
    hkOArchive(hkStreamWriter* stream, hkBool byteSwap);
    virtual ~hkOArchive();

private:
    hkRefPtr<hkStreamWriter> m_writer;
    hkBool m_byteSwap;
};

extern "C" void hkOArchive_writeArray32u(hkOArchive* archive, const hkUint32* values, int count); // hkOArchive::writeArray32u
extern "C" void hkOArchive_write32(hkOArchive* archive, int value); // hkOArchive::write32
extern "C" const hkClass hkPackfileSectionHeaderClass; // hkPackfileSectionHeaderClass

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

namespace
{
struct WriteLocation
{
    int m_sectionIndex;
    int m_offset;
};

const int INDEX_CLASSNAMES = 0;
const int INDEX_ERROR = -3;
const int CONTENTS_SECTION_INDEX_OFFSET = 24;
}

class hkBinaryPackfileWriter : public hkPackfileWriter
{
    struct SaveContext
    {
        const Options& m_options;
        hkArray<hkPackfileSectionHeader> m_sectionHeaders;
        hkArray<WriteLocation> m_locations;
        hkStreamWriter* m_stream;
        hkPlatformObjectWriter m_writer;
        hkStringMap<int> m_usedClassNames;
        hkArray<hkRelocationInfo> m_relocsBySect;
        hkBool m_endianSwapRequired;
    };

    void doDeferredWrites(SaveContext& context, int sectionHeadersStart);
    hkBool m_writeSerializeIgnore;
};

void hkBinaryPackfileWriter::doDeferredWrites(SaveContext& context, int sectionHeadersStart)
{
    hkOArchive endianStream(context.m_stream, context.m_endianSwapRequired);

    for (int sectionIndex = 0; sectionIndex < context.m_sectionHeaders.getSize(); ++sectionIndex)
    {
        {
            hkPackfileSectionHeader& section = context.m_sectionHeaders[sectionIndex];
            const hkArray<hkRelocationInfo::Global>& globals = context.m_relocsBySect[sectionIndex].m_global;
            hkArray<hkUint32> fixups;
            fixups.setSize(3 * globals.getSize(), hkUint32(-1));
            for (int gi = 0, fi = 0; gi < globals.getSize(); gi += 1)
            {
                int idx = m_knownObjects.getWithDefault(globals[gi].m_toAddress, INDEX_ERROR);
                if (idx >= 0 && context.m_locations[idx].m_sectionIndex >= 0)
                {
                    fixups[fi] = globals[gi].m_fromOffset - section.m_absoluteDataStart;
                    fixups[fi + 1] = context.m_locations[idx].m_sectionIndex;
                    fixups[fi + 2] = context.m_locations[idx].m_offset;
                    fi += 3;
                }
            }
            context.m_stream->seek(section.m_absoluteDataStart + section.m_globalFixupsOffset, hkStreamWriter::STREAM_SET);
            hkOArchive_writeArray32u(&endianStream, fixups.begin(), fixups.getSize());
        }

        {
            hkPackfileSectionHeader& section = context.m_sectionHeaders[sectionIndex];
            const hkArray<hkRelocationInfo::Finish>& finish = context.m_relocsBySect[sectionIndex].m_finish;
            hkArray<hkUint32> fixups;
            fixups.setSize(3 * finish.getSize());
            for (int gi = 0, fi = 0; gi < finish.getSize(); gi += 1, fi += 3)
            {
                fixups[fi] = finish[gi].m_fromOffset - section.m_absoluteDataStart;
                fixups[fi + 1] = 0;
                fixups[fi + 2] = context.m_usedClassNames.getWithDefault(finish[gi].m_className, -1);
            }
            context.m_stream->seek(section.m_absoluteDataStart + section.m_virtualFixupsOffset, hkStreamWriter::STREAM_SET);
            hkOArchive_writeArray32u(&endianStream, fixups.begin(), fixups.getSize());
        }
    }

    context.m_stream->seek(sectionHeadersStart, hkStreamWriter::STREAM_SET);
    for (int shi = 0; shi < context.m_sectionHeaders.getSize(); ++shi)
    {
        hkRelocationInfo dummyReloc;
        context.m_writer.writeObject(context.m_stream, &context.m_sectionHeaders[shi], hkPackfileSectionHeaderClass, dummyReloc);
    }

    context.m_stream->seek(CONTENTS_SECTION_INDEX_OFFSET, hkStreamWriter::STREAM_SET);
    const hkStructureLayout layout = context.m_writer.getLayout();
    hkBool endianSwap = layout.getRules().m_littleEndian != hkStructureLayout_HostLayoutRules.m_littleEndian;
    hkOArchive outHeader(context.m_stream, endianSwap);
    hkOArchive_write32(&outHeader, context.m_locations[m_contentsPtrPWIndex].m_sectionIndex);
    hkOArchive_write32(&outHeader, context.m_locations[m_contentsPtrPWIndex].m_offset);
    const hkClass* topClass = static_cast<const hkClass*>(m_pendingWrites[m_contentsClassPWIndex].m_pointer);
    hkOArchive_write32(&outHeader, INDEX_CLASSNAMES);
    hkOArchive_write32(&outHeader, context.m_usedClassNames.getWithDefault(topClass->getName(), -1));
}
