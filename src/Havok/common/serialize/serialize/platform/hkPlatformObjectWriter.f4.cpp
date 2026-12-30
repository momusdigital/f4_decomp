// Functions of Havok/common/serialize/serialize/platform/hkPlatformObjectWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkObjectWriter.h"
#include "types/hkClass.h"
#include "types/hkStructureLayout.h"

// @f4 0x141934e50  Havok/common/serialize/serialize/platform/hkPlatformObjectWriter.cpp:20
namespace ns_hkPlatformObjectWriter_Cache_dtor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get();
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
inline hkMemoryAllocator& hkContainerHeapAllocator::get() { return hkContainerHeapAllocator_s_alloc; }

template <class T, class A>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            A::get().bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


template <class K, class V, class Ops>
class hkMapBase
{
public:
    ~hkMapBase();
    void clearAndDeallocate(hkMemoryAllocator& alloc);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template <class K, class V, class A>
class hkPointerMap : public hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >
{
public:
    ~hkPointerMap() { clearAndDeallocate(hkContainerHeapAllocator_s_alloc); }
};

struct hkResult { hkResult(int e) : m_enum(e) {} int m_enum; };
namespace hkDeepCopier
{
    hkResult freeDeepCopy(void* p);
}


class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

class hkClass;

class hkPlatformObjectWriter
{
public:
    class Cache : public hkReferencedObject
    {
    public:
        virtual ~Cache();

        hkPointerMap<const void*, void*, hkContainerHeapAllocator> m_platformClassFromHostClass;
        hkPointerMap<const hkClass*, int, hkContainerHeapAllocator> m_platformClassComputed;
        hkArray<void*, hkContainerHeapAllocator> m_allocations;
    };
};

// src: PC_PDB_2019 0x141934e50
hkPlatformObjectWriter::Cache::~Cache()
{
    for (int i = 0; i < m_allocations.m_size; ++i)
        hkDeepCopier::freeDeepCopy(m_allocations.m_data[i]);
}
}   // namespace ns_hkPlatformObjectWriter_Cache_dtor

// @f4 0x141935000  Havok/common/serialize/serialize/platform/hkPlatformObjectWriter.cpp:42
namespace ns_hkPlatformObjectWriter_ctor {
// src: PC_PDB_2019 0x141935000

class hkClass;

class hkStructureLayout
{
public:
    // The four rules a structure layout is built from.
    struct LayoutRules
    {
        unsigned char m_bytesInPointer;
        unsigned char m_littleEndian;
        unsigned char m_reusePaddingOptimization;
        unsigned char m_emptyBaseClassOptimization;
    };

    hkStructureLayout(LayoutRules const& rules);

    LayoutRules const& getRules() const { return m_rules; }

    bool operator==(hkStructureLayout const& other) const
    {
        return m_rules.m_bytesInPointer == other.m_rules.m_bytesInPointer
            && m_rules.m_littleEndian == other.m_rules.m_littleEndian
            && m_rules.m_reusePaddingOptimization == other.m_rules.m_reusePaddingOptimization
            && m_rules.m_emptyBaseClassOptimization == other.m_rules.m_emptyBaseClassOptimization;
    }
    bool operator!=(hkStructureLayout const& other) const { return !(*this == other); }

private:
    LayoutRules m_rules;
};

// The default platform layout the writer compares a requested host layout against.
extern hkStructureLayout const hkStructureLayout_HostLayoutRules;


class hkObjectCopier : public hkReferencedObject
{
public:
    enum ObjectCopierFlagBits
    {
        OBJECT_COPIER_NONE = 0
    };

    hkObjectCopier(hkStructureLayout const& platformLayout, hkStructureLayout const& hostLayout,
                   hkFlags<ObjectCopierFlagBits, unsigned int> flags);

private:
    hkStructureLayout m_platformLayout;   // 0x10
    hkStructureLayout m_hostLayout;       // 0x14
    unsigned int m_flags;                 // 0x18
};

class hkPlatformObjectWriter : public hkObjectWriter
{
public:
    class Cache;

    hkPlatformObjectWriter(hkStructureLayout const& layout, Cache* cache,
                           hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int> flags);
    virtual ~hkPlatformObjectWriter();

    hkStructureLayout const& getLayout() const;

private:
    hkObjectCopier* m_copier;   // 0x10
    Cache* m_cache;             // 0x18
};

class hkPlatformObjectWriter::Cache : public hkReferencedObject
{
public:
    Cache();

private:
    hkPointerMap<void const*, void*, hkContainerHeapAllocator> m_platformClassFromHostClass;   // 0x10
    hkPointerMap<hkClass const*, int, hkContainerHeapAllocator> m_platformClassComputed;       // 0x20
    hkArray<void*, hkContainerHeapAllocator> m_allocations;                                   // 0x30
};

hkPlatformObjectWriter::hkPlatformObjectWriter(hkStructureLayout const& layout, Cache* cache,
                                               hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int> flags)
{
    m_copier = new hkObjectCopier(hkStructureLayout_HostLayoutRules.getRules(), layout, flags);

    if (getLayout() == hkStructureLayout_HostLayoutRules)
    {
        m_cache = 0;
    }
    else if (cache != 0)
    {
        cache->addReference();
        m_cache = cache;
    }
    else
    {
        m_cache = new Cache;
    }
}
}   // namespace ns_hkPlatformObjectWriter_ctor

// @f4 0x1419351f0  Havok/common/serialize/serialize/platform/hkPlatformObjectWriter.cpp:77
namespace ns_hkPlatformObjectWriter_writeObject {
namespace hkString { int strCmp(const char*,const char*); }
extern hkClass hkClassClass;
class hkRelocationInfo {
    struct Local { int from, to; };
    struct Global { int from; const void* to; const hkClass* type; };
    struct Finish { int from; const char* className; };
    struct Import { int from; const char* identifier; };
    hkArray<Local> m_local; hkArray<Global> m_global;
    hkArray<Finish> m_finish; hkArray<Import> m_imports;
    void* m_pool;
public: hkRelocationInfo():m_pool(0) {} ~hkRelocationInfo();
};
class hkOffsetOnlyStreamWriter:public hkStreamWriter {
    int position, end;
public: hkOffsetOnlyStreamWriter(); virtual hkBool isOk() const; virtual int write(const void*,int);
    virtual hkResult seek(int,SeekWhence);
};
class hkObjectCopier: public hkReferencedObject { public: virtual hkResult copyObject(const void*,const hkClass&,hkStreamWriter*,const hkClass&,hkRelocationInfo&); };
class hkPlatformObjectWriter: public hkReferencedObject {
    class Cache { public: hkClass* get(const hkClass*, const hkStructureLayout&); };
    hkObjectCopier* m_copier; Cache* m_cache;
public: const hkStructureLayout& getLayout() const;
    virtual hkResult writeObject(hkStreamWriter*, const void*, const hkClass&, hkRelocationInfo&);
};
// src: PC_PDB_2019 0x1419351f0
hkResult hkPlatformObjectWriter::writeObject(hkStreamWriter* writer, const void* dataIn, const hkClass& klass, hkRelocationInfo& reloc) {
    Cache* cache=m_cache;
    const hkClass* target=cache?cache->get(&klass,getLayout()):&klass;
    hkOffsetOnlyStreamWriter dummyWriter;
    if (m_cache && !hkString::strCmp(target->getName(),"hkClass")) {
        target=m_cache->get(&hkClassClass,getLayout());
        const hkClass* converted=m_cache->get(static_cast<const hkClass*>(dataIn),getLayout());
        dummyWriter.seek(writer->tell(), hkStreamWriter::STREAM_SET);
        hkRelocationInfo dummyReloc;
        m_copier->copyObject(converted,klass,writer,*target,dummyReloc);
        writer=&dummyWriter;
    }
    m_copier->copyObject(dataIn,klass,writer,*target,reloc);
    return writer->isOk()?HK_SUCCESS:HK_FAILURE;
}
}   // namespace ns_hkPlatformObjectWriter_writeObject
