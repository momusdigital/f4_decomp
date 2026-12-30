// Functions of Havok/common/visualize/serialize/hkObjectSerialize in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkMultiMap.h"
#include "shared/hkStringMapOperations.h"
#include "shared/hkTypeInfo.h"
#include "shared/hkCachedHashMap.h"

// @f4 0x141a9b6a0  Havok/common/visualize/serialize/hkObjectSerialize.cpp:157
namespace ns_hkObjectSerialize_writeObject_hkStreamWriter {
class hkStructureLayout {
public:
  struct LayoutRules {
    hkUint8 m_bytesInPointer, m_littleEndian, m_reusePaddingOptimization, m_emptyBaseClassOptimization;
  } m_rules;
};
class hkObjectCopier {
public:
  enum ObjectCopierFlagBits { FLAG_NONE = 0 };
};
typedef hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned> CopierFlags;
class hkRelocationInfo {
public:
  struct Local {
    int fromOffset, toOffset;
  };
  struct Global {
    int m_fromOffset;
    void *m_toAddress;
    const hkClass *m_toClass;
    unsigned m_related;
  };
  struct Finish {
    int fromOffset;
    const char *name;
  };
  struct Import {
    int fromOffset;
    const char *name;
  };
  hkArray<Local> m_local;
  hkArray<Global> m_global;
  hkArray<Finish> m_finish;
  hkArray<Import> m_imports;
  void *m_pool;
  hkRelocationInfo() : m_pool(0) {}
  ~hkRelocationInfo();
};
class hkPlatformObjectWriter : public hkReferencedObject {
public:
  class Cache;
  hkObjectCopier *m_copier;
  Cache *m_cache;
  hkPlatformObjectWriter(const hkStructureLayout &, Cache *, CopierFlags);
  virtual ~hkPlatformObjectWriter();
  virtual hkResult writeObject(hkStreamWriter *, const void *, const hkClass &, hkRelocationInfo &);
};
class hkArrayStreamWriter : public hkStreamWriter {
public:
  hkArrayBase<char> *m_arr;
  hkMemoryAllocator &m_allocator;
  int m_offset, m_ownerShip;
  hkArrayStreamWriter(hkArray<char> &arr)
      : m_arr(&arr), m_allocator(hkContainerHeapAllocator::s_alloc), m_offset(0), m_ownerShip(1) {
    m_arr->_reserve(m_allocator, m_arr->getSize() + 1);
    m_arr->begin()[m_arr->getSize()] = 0;
  }
  ~hkArrayStreamWriter() {
    if (!m_ownerShip) {
      hkArrayBase<char> *owned = m_arr;
      if (owned) hkMemoryRouter::getInstance().heap().blockFree(owned, sizeof(*owned));
    }
  }
  virtual hkBool isOk() const;
  virtual int write(const void *, int);
};
extern unsigned char hkStructureLayout_HostLayoutRules_m_littleEndian;
extern int writeData(hkStreamWriter *, hkUint64, const hkClass *, const char *, int,
                         const hkRelocationInfo &, int);
class hkObjectSerialize {
public:
  struct GlobalFixup {
    int fromOffset;
    hkUint64 toID, toClassID;
  };
  static int writeObject(hkStreamWriter *, const hkStructureLayout &, hkUint64, const void *, const hkClass &,
                         hkArray<GlobalFixup> &, hkPlatformObjectWriter::Cache *, CopierFlags);
};
// src: PC_PDB_2019 0x141a9b6a0
int hkObjectSerialize::writeObject(hkStreamWriter *s, const hkStructureLayout &destLayout, hkUint64 dataID,
                                   const void *data, const hkClass &klass, hkArray<GlobalFixup> &globalFixups,
                                   hkPlatformObjectWriter::Cache *cache, CopierFlags flags) {
  hkPlatformObjectWriter pw(destLayout, cache, flags);
  hkArray<char> buffer;
  hkArrayStreamWriter asw(buffer);
  hkRelocationInfo reloc;
  pw.writeObject(&asw, data, klass, reloc);
  globalFixups.reserve(globalFixups.getSize() + reloc.m_global.getSize());
  for (int i = 0; i < reloc.m_global.getSize(); ++i) {
    GlobalFixup &fix = globalFixups.expandOne();
    fix.fromOffset = reloc.m_global[i].m_fromOffset;
    fix.toID = reinterpret_cast<hkUint64>(reloc.m_global[i].m_toAddress);
    fix.toClassID = reinterpret_cast<hkUint64>(reloc.m_global[i].m_toClass);
  }
  return writeData(s, dataID, &klass, buffer.begin(), buffer.getSize(), reloc,
                       destLayout.m_rules.m_littleEndian != hkStructureLayout_HostLayoutRules_m_littleEndian);
}
}   // namespace ns_hkObjectSerialize_writeObject_hkStreamWriter

// @f4 0x141a9b960  Havok/common/visualize/serialize/hkObjectSerialize.cpp:23
namespace ns_hkObjectSerialize_readObject_hkStreamReader {
class hkStreamReader : public hkReferencedObject {
public:
    virtual hkBool isOk() const = 0;
    virtual int read(void *buf, int nbytes) = 0;
};

class hkObjectSerialize {
public:
    struct LocalFixup { int fromOffset, toOffset; };
    struct GlobalFixup { int fromOffset; hkUint64 toID, toClassID; };
    static hkUint64 readObject(hkStreamReader *, void *&, unsigned &, hkArray<GlobalFixup> &, hkUint64 &);
};

// src: PC_PDB_2019 0x141a9b960
hkUint64 hkObjectSerialize::readObject(hkStreamReader *s, void *&data, unsigned &dataSize,
                                       hkArray<GlobalFixup> &globalFixups, hkUint64 &klassID) {
    hkUint64 id;
    s->read(&id, sizeof(id));
    if (!s->isOk()) return 0;
    s->read(&klassID, sizeof(klassID));
    if (!s->isOk()) return 0;
    hkArray<LocalFixup> localFixups;
    unsigned numLocal, numGlobal;
    s->read(&numLocal, sizeof(numLocal));
    if (!s->isOk()) return 0;
    localFixups.setSize(numLocal);
    for (unsigned i = 0; i < numLocal; ++i) {
        LocalFixup &f = localFixups[i];
        s->read(&f.fromOffset, 4);
        s->read(&f.toOffset, 4);
        if (!s->isOk()) return 0;
    }
    s->read(&numGlobal, 4);
    if (!s->isOk()) return 0;
    globalFixups.setSize(numGlobal);
    for (unsigned i = 0; i < numGlobal; ++i) {
        GlobalFixup &f = globalFixups[i];
        s->read(&f.fromOffset, 4);
        s->read(&f.toID, 8);
        s->read(&f.toClassID, 8);
        if (!s->isOk()) return 0;
    }
    s->read(&dataSize, 4);
    if (!s->isOk()) return 0;
    char *bytes = hkAllocate<char>(dataSize, HK_MEMORY_CLASS_BASE);
    s->read(bytes, dataSize);
    if (!s->isOk()) {
        hkDeallocate(bytes);
        return 0;
    }
    for (unsigned i = 0; i < numLocal; ++i) {
        const LocalFixup &f = localFixups[i];
        if (f.fromOffset >= 0)
            *reinterpret_cast<void **>(bytes + f.fromOffset) = bytes + f.toOffset;
    }
    data = bytes;
    return id;
}
}   // namespace ns_hkObjectSerialize_readObject_hkStreamReader

// @f4 0x141a9bcb0  Havok/common/visualize/serialize/hkObjectSerialize.cpp:194
namespace ns_hkObjectSerialize_writeObject_uchar_hkVtableClassRegistry {
class hkDisplaySerializeOStream;

// Havok 2014.1 hkObjectCopier.h
class hkObjectCopier : public hkReferencedObject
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

// Havok 2014.1 hkPlatformObjectWriter.h
class hkPlatformObjectWriter
{
public:
	class Cache;
};

// Havok 2014.1 hkObjectSerialize.h
class hkObjectSerialize
{
public:
	static int writeObject(hkDisplaySerializeOStream* s,
		hkUchar preObjectToken,
		const void* data,
		const hkClass& klass,
		bool writePacketSize,
		bool recur,
		bool writeClass,
		const hkVtableClassRegistry* classRegistry, hkPlatformObjectWriter::Cache* cache,
		hkObjectCopier::ObjectCopierFlags flags);

	static int writeObject(hkDisplaySerializeOStream* s,
		hkUchar preObjectToken,
		const void* data,
		const hkClass& klass,
		hkPointerMap<const void*, const hkClass*>& writtenObjects,
		bool writePacketSize,
		bool recur,
		bool writeClass,
		const hkVtableClassRegistry* classRegistry, hkPlatformObjectWriter::Cache* cache,
		hkObjectCopier::ObjectCopierFlags flags);
};

// src: PC_PDB_2019 0x141a9bcb0
int hkObjectSerialize::writeObject(hkDisplaySerializeOStream* s,
	hkUchar preObjectToken,
	const void* data,
	const hkClass& klass,
	bool writePacketSize,
	bool recur,
	bool writeClass,
	const hkVtableClassRegistry* classRegistry, hkPlatformObjectWriter::Cache* cache,
	hkObjectCopier::ObjectCopierFlags flags)
{
	hkPointerMap<const void*, const hkClass*> writtenObjects;
	return writeObject(s, preObjectToken, data, klass, writtenObjects, writePacketSize, recur, writeClass, classRegistry, cache, flags);
}
}   // namespace ns_hkObjectSerialize_writeObject_uchar_hkVtableClassRegistry

// @f4 0x141a9bd50  Havok/common/visualize/serialize/hkObjectSerialize.cpp:211
namespace ns_hkObjectSerialize_writeObject_hkPointerMap {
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
  virtual void clear();
};
class hkOArchive {
public:
  hkOArchive(hkStreamWriter *, hkBool);
  virtual ~hkOArchive();
  hkBool isOk() const;
  hkStreamWriter *m_writer;
  char archiveState[32 - 16];
};
class hkStructureLayout {
public:
  struct LayoutRules {
    unsigned char pointerSize, littleEndian, reusePadding,
        emptyBaseOptimization;
  };
  hkStructureLayout(const LayoutRules &);
  LayoutRules m_rules;
};
class hkClass {
public:
  hkBool hasVtable() const;
};
class hkVtableClassRegistry {
public:
  struct Dispatch {
    void *other[6];
    const hkClass *(*getClass)(hkVtableClassRegistry const *, const void *);
  } *vtable;
};
struct GlobalFixup {
  int fromOffset;
  const void *data;
  const hkClass *klass;
};
class hkPlatformObjectWriter {
public:
  class Cache;
};
class hkObjectCopier {
public:
  enum ObjectCopierFlagBits { NoFlags = 0 };
};
typedef hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned> CopierFlags;
class hkDisplaySerializeOStream : public hkOArchive {};
class hkObjectSerialize {
public:
  static int writeObject(hkDisplaySerializeOStream *, unsigned char,
                         const void *, const hkClass &,
                         hkPointerMap<const void *, const hkClass *> &, bool,
                         bool, bool, hkVtableClassRegistry const *,
                         hkPlatformObjectWriter::Cache *, CopierFlags);
};
extern const hkStructureLayout::LayoutRules hkStructureLayout_MsvcWin32LayoutRules;
extern hkVtableClassRegistry const *hkSingleton_hkVtableClassRegistry_s_instance;
extern hkClass hkClassClass;
extern int hkObjectSerialize_writeObject(hkStreamWriter *, const hkStructureLayout &, hkUlong,
                         const void *, const hkClass &, hkArray<GlobalFixup> &,
                         hkPlatformObjectWriter::Cache *, unsigned);
extern void hkOArchive_write32u(hkOArchive *, unsigned);
extern void hkOArchive_write8u(hkOArchive *, unsigned char);
extern int hkOArchive_writeRaw(hkOArchive *, const void *, int);

// src: PC_PDB_2019 0x141a9bd50
int hkObjectSerialize::writeObject(
    hkDisplaySerializeOStream *outStream, unsigned char preObjectToken,
    const void *data, const hkClass &klass,
    hkPointerMap<const void *, const hkClass *> &writtenObjects,
    bool writePacketSize, bool recur, bool writeClass,
    hkVtableClassRegistry const *classRegistry,
    hkPlatformObjectWriter::Cache *cache, CopierFlags flags) {
  hkStructureLayout pcLayout(hkStructureLayout_MsvcWin32LayoutRules);
  hkArray<GlobalFixup> refs;
  if (!classRegistry)
    classRegistry = hkSingleton_hkVtableClassRegistry_s_instance;
  const hkClass *actual = &klass;
  if (classRegistry && klass.hasVtable()) {
    const hkClass *derived =
        classRegistry->vtable->getClass(classRegistry, data);
    actual = derived;
    if (!actual)
      actual = &klass;
  }
  if (writeClass && !writtenObjects.hasKey(actual) && data != actual)
    writeObject(outStream, preObjectToken, actual, hkClassClass,
                writtenObjects, writePacketSize, true, true, classRegistry,
                cache, flags);
  if (writtenObjects.hasKey(data))
    return 0;
  writtenObjects.insert(data, actual);
  hkArray<char> buffer;
  hkArrayStreamWriter asw(buffer);
  int bytes = hkObjectSerialize_writeObject(&asw, pcLayout, reinterpret_cast<hkUlong>(data),
                            data, *actual, refs, cache, flags.get());
  if (bytes != buffer.getSize() || bytes < 1)
    return -1;
  int total = bytes + 1;
  if (writePacketSize)
    hkOArchive_write32u(outStream, total);
  hkOArchive_write8u(outStream, preObjectToken);
  hkOArchive_writeRaw(outStream, buffer.begin(), buffer.getSize());
  if (recur) {
    for (int i = 0; i < refs.getSize(); ++i) {
      const hkClass *childClass = refs[i].klass;
      const void *childObject = refs[i].data;
      if (childClass)
        total += writeObject(outStream, preObjectToken, childObject,
                             *childClass, writtenObjects, writePacketSize, true,
                             writeClass, classRegistry, cache, flags);
    }
  }
  return total;
}
}   // namespace ns_hkObjectSerialize_writeObject_hkPointerMap

// @f4 0x141a9c0a0  Havok/common/visualize/serialize/hkObjectSerialize.cpp:286
#pragma push_macro("HK_MONITOR_ADD_VALUE")
#pragma push_macro("HK_MONITOR_ADD_VALUE_INTERN")
#pragma push_macro("HK_MONITOR_COMMAND_ADD_VALUE")
#pragma push_macro("HK_MONITOR_COMMAND_BEGIN_TIMER")
#pragma push_macro("HK_MONITOR_COMMAND_END_TIMER")
#pragma push_macro("HK_MONITOR_TYPE_INT")
#pragma push_macro("HK_MONITOR_TYPE_TIMER")
#pragma push_macro("HK_TIMER_BEGIN")
#pragma push_macro("HK_TIMER_END")
#pragma push_macro("HK_TIMER_INTERN")
namespace ns_hkObjectSerialize_writeObject_hkReferencedObject {
class hkMonitorStream;

// hkMonitorStream__m_instance, the thread-local slot of the monitor stream (not named in the shared map).
extern "C" hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

// Havok 2014.1 hkMonitorStream.h, hkMonitorStream.inl, only what this function uses.
class hkMonitorStream
{
	public:

		typedef hkUint32 TimerValue;

		static hkMonitorStream& getInstance()
		{
			return *hkMonitorStream_m_instance.getData();
		}

		__forceinline char* __cdecl getEnd() { return m_end.val(); }
		__forceinline char* __cdecl getCapacityMinus16() { return m_capacityMinus16.val(); }
		__forceinline hkBool __cdecl memoryAvailable( ) { return getEnd() < getCapacityMinus16(); }
		__forceinline void __cdecl setEnd(char* ptr) {  m_end = ptr; }

		struct Command
		{
			const char* m_commandAndMonitor;
		};

		struct AddValueCommand : public hkMonitorStream::Command
		{
			float m_value;
		};

		struct TimerCommand : public hkMonitorStream::Command
		{
			TimerValue m_time0;
			TimerValue m_time1;

			__forceinline void setTime() { m_time0 = static_cast<hkUint32>( __rdtsc() ); }
		};

	protected:

		hkPadSpu<char*> m_start;
		hkPadSpu<char*> m_end;
		hkPadSpu<char*> m_capacity;
		hkPadSpu<char*> m_capacityMinus16;
		hkBool m_isBufferAllocatedOnTheHeap;
};

#define HK_MONITOR_TYPE_TIMER "t"
#define HK_MONITOR_TYPE_INT "i"
#define HK_MONITOR_COMMAND_BEGIN_TIMER "T"
#define HK_MONITOR_COMMAND_END_TIMER "E"
#define HK_MONITOR_COMMAND_ADD_VALUE "M"
#define HK_MONITOR_ADD_VALUE_INTERN( STREAM, NAME, VALUE, MONITOR_TYPE ) { if ( STREAM.memoryAvailable() ) { hkMonitorStream::AddValueCommand* __restrict h = reinterpret_cast<hkMonitorStream::AddValueCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = HK_MONITOR_COMMAND_ADD_VALUE MONITOR_TYPE NAME; h->m_value = VALUE; (STREAM).setEnd( (char*)(h+1) ); } }
#define HK_TIMER_INTERN( STREAM, NAME, COMMAND, OBJECT ) { if ( (STREAM).memoryAvailable() ) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = COMMAND HK_MONITOR_TYPE_TIMER NAME; h->setTime(); (STREAM).setEnd( (char*)(h+1) ); } }
#define HK_TIMER_BEGIN( NAME, OBJECT ) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN( mStream, NAME, HK_MONITOR_COMMAND_BEGIN_TIMER, OBJECT ); }
#define HK_TIMER_END() { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN( mStream, "", HK_MONITOR_COMMAND_END_TIMER, 0 ); }
#define HK_MONITOR_ADD_VALUE( NAME, VALUE, MONITOR_TYPE ) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_MONITOR_ADD_VALUE_INTERN( mStream, NAME, VALUE, MONITOR_TYPE ); }

// hkError::messageWarning (name missing from the shared map)
int hkError_messageWarning(int id, const char* description, const char* file, int line);

// Havok 2014.1 hkVtableClassRegistry.h, only what this function uses.
class hkVtableClassRegistry : public hkReferencedObject, public hkSingleton<hkVtableClassRegistry>
{
	public:
		virtual void registerVtable( const void* vtable, const hkClass* klass );
		virtual const hkClass* getClassFromVtable( const void* vtable );
		virtual const hkClass* getClassFromVirtualInstance( const void* obj ) const;
};

class hkTypeInfoRegistry;
class hkClassNameRegistry;

// Havok 2014.1 hkBuiltinTypeRegistry.h
class hkBuiltinTypeRegistry : public hkReferencedObject, public hkSingleton<hkBuiltinTypeRegistry>
{
	public:
		virtual hkTypeInfoRegistry* getTypeInfoRegistry() = 0;
		virtual hkClassNameRegistry* getClassNameRegistry() = 0;
		virtual hkVtableClassRegistry* getVtableClassRegistry() = 0;
		virtual void addType( const hkTypeInfo* info, const hkClass* klass );
		virtual void reinitialize() = 0;
};

// hkSingleton<hkBuiltinTypeRegistry>::s_instance (not named in the shared map)
extern hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;

// Havok 2014.1 hkOArchive.h, only what this function uses.
class hkOArchive : public hkReferencedObject
{
	public:
		virtual ~hkOArchive();
		int writeRaw( const void* buf, int nbytes );

	protected:
		hkRefPtr<hkStreamWriter> m_writer;
		hkBool m_byteSwap;
};

// hkOArchive::write8u, write32, write32u (names missing from the shared map)
void hkOArchive_write8u(hkOArchive* archive, hkUchar u);
void hkOArchive_write32(hkOArchive* archive, hkInt32 i);
void hkOArchive_write32u(hkOArchive* archive, hkInt32 i);

// Havok 2014.1 hkDisplaySerializeOStream.h
class hkDisplaySerializeOStream : public hkOArchive
{
};

// Havok 2014.1 hkVisualDebuggerProtocol.h
namespace hkVisualDebuggerProtocol
{
	enum BidirectionalCommands
	{
		HK_LIVE_OBJECT = 0x40
	};
}

// Havok 2014.1 hkStructureLayout.h
class hkStructureLayout
{
	public:
		struct LayoutRules
		{
			hkUint8 m_bytesInPointer;
			hkUint8 m_littleEndian;
			hkUint8 m_reusePaddingOptimization;
			hkUint8 m_emptyBaseClassOptimization;
		};

		hkStructureLayout();
		hkStructureLayout( const LayoutRules& rules );

		static const LayoutRules MsvcWin32LayoutRules;

	protected:
		LayoutRules m_rules;
};

// Havok 2014.1 hkObjectCopier.h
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

// Havok 2014.1 hkPlatformObjectWriter.h
class hkPlatformObjectWriter
{
	public:
		class Cache;
};

// Havok 2014.1 hkPackfileWriter.h, only what this function uses.
class hkPackfileWriter : public hkReferencedObject
{
	public:
		class AddObjectListener;

		struct Options
		{
			Options()
				:	m_userTag(0),
				m_writeMetaInfo(false),
				m_writeSerializedFalse(false),
				m_contentsVersion(0)
			{
			}

			hkUint32 m_userTag;
			hkStructureLayout m_layout;
			hkBool m_writeMetaInfo;
			hkBool m_writeSerializedFalse;
			const char* m_contentsVersion;
			hkArray<hkUint16> m_truePredicates;
		};
};

// Havok 2014.1 hkSerializeUtil.h, only what this function uses.
namespace hkSerializeUtil
{
	enum SaveOptionBits
	{
		SAVE_DEFAULT = 0x00
	};

	struct SaveOptions : public hkFlags<SaveOptionBits, int>
	{
		SaveOptions(SaveOptionBits b=SAVE_DEFAULT) : hkFlags<SaveOptionBits,int>(b) {}
	};

	hkResult __cdecl savePackfile( const void* object, const hkClass& klass, hkStreamWriter* writer, const hkPackfileWriter::Options& packFileOptions, hkPackfileWriter::AddObjectListener* userListener=0, SaveOptions options=SAVE_DEFAULT );
}

// Havok 2014.1 hkDataObjectImpl.h, only what this function uses.
class hkDataRefCounted
{
	public:
		virtual ~hkDataRefCounted() {}

		void removeReference() const
		{
			if(--m_count == 0 )
			{
				delete this;
			}
		}

		void removeExternalReference() const
		{
			m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xFFFF0000) | (((m_memSizeAndExternalCount & 0xFFFF) - 1) & 0xFFFF);
			removeReference();
		}

		mutable hkUint32 m_memSizeAndExternalCount;
		mutable hkInt32 m_count;
};

class hkDataObjectImpl : public hkDataRefCounted
{
};

// Havok 2014.1 hkDataObject.h, hkDataObject.inl, only what this function uses.
class hkDataObject
{
	public:
		__forceinline ~hkDataObject()
		{
			if( m_impl )
			{
				m_impl->removeExternalReference();
			}
		}

	protected:
		hkDataObjectImpl* m_impl;
};

// Havok 2014.1 hkDataObject.h, only what this function uses.
class hkDataWorld : public hkReferencedObject
{
};

class hkDataClassNative;
class hkClassNameRegistry;
class hkTypeInfoRegistry;


template <typename V, typename Allocator=hkContainerHeapAllocator>
class hkStringMap
{
	protected:
		hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

template <typename V, typename Allocator=hkContainerHeapAllocator>
class hkStorageStringMap : public hkStringMap<V, Allocator>
{
};

// Havok 2014.1 hkFreeList.h, only the layout.
class hkFreeList
{
	public:
		struct Element
		{
			Element* m_next;
		};

		struct Block
		{
			Block* m_next;
			hk_size_t m_numElements;
		};

	protected:
		Element* m_free;
		hk_size_t m_elementSize;
		Block* m_lastIncrementalBlock;
		Block* m_activeBlocks;
		Block* m_freeBlocks;
		hk_size_t m_blockSize;
		hk_size_t m_align;
		hk_size_t m_numBlockElements;
		hkUint8* m_top;
		hkUint8* m_blockEnd;
		hkMemoryAllocator* m_elementAllocator;
		hkMemoryAllocator* m_blockAllocator;
		hk_size_t m_totalNumElements;

	public:
		hk_size_t m_numFreeElements;
};

// Havok 2014.1 hkTypeManager.h, only the layout.
class hkTypeManager : public hkReferencedObject
{
	public:
		enum SubType
		{
			SUB_TYPE_INVALID,
			SUB_TYPE_VOID,
			SUB_TYPE_BYTE,
			SUB_TYPE_REAL,
			SUB_TYPE_INT,
			SUB_TYPE_CSTRING,
			SUB_TYPE_CLASS,
			SUB_TYPE_POINTER,
			SUB_TYPE_ARRAY,
			SUB_TYPE_TUPLE,
			SUB_TYPE_COUNT_OF
		};

		struct Type;

		hkTypeManager();
		~hkTypeManager();

		Type* m_homogenousClass;
		Type* m_builtInTypes[SUB_TYPE_COUNT_OF];
		hkStorageStringMap<Type*> m_classMap;
		hkPointerMultiMap<hkUint32, Type*> m_typeMultiMap;
		hkFreeList m_typeFreeList;
};

// Havok 2014.1 hkDataObjectNative.h, only what this function uses.
class hkDataWorldNative : public hkDataWorld
{
	public:
		hkDataWorldNative( hkBool accessSerializeIgnored = false );
		~hkDataWorldNative();
		virtual hkDataObject getContents() const;
		void setContents( void* object, const hkClass& klass );

		hkRefPtr<const hkClassNameRegistry> m_reg;
		hkRefPtr<const hkVtableClassRegistry> m_vtable;
		hkRefPtr<const hkTypeInfoRegistry> m_infoReg;
		mutable hkStringMap<hkDataClassNative*> m_classes;
		hkVariant m_contents;
		hkBool m_accessSerializeIgnored;
		hkTypeManager m_typeManager;
		hkArray<hkUint8> m_buffer;
};

// Havok 2014.1 hkTagfileWriter.h
class hkTagfileWriter : public hkReferencedObject
{
	public:
		class AddDataObjectListener : public hkReferencedObject
		{
			public:
				virtual hkDataObject addDataObjectCallback( const hkDataObject& object ) = 0;
		};

		struct Options
		{
			Options():
				m_verbose(false),
				m_exact(true),
				m_writeSerializeIgnored(false)
			{
			}

			hkBool m_verbose;
			hkBool m_exact;
			hkBool m_writeSerializeIgnored;
			hkArray<hkUint16> m_truePredicates;
		};

		virtual hkResult save( const hkDataObject& obj, hkStreamWriter* stream, AddDataObjectListener* userListener, const Options& options = Options()) = 0;
};

// Havok 2014.1 hkBinaryTagfileWriter.h
class hkBinaryTagfileWriter : public hkTagfileWriter
{
	public:
		virtual hkResult save( const hkDataObject& obj, hkStreamWriter* stream, AddDataObjectListener* userListener, const Options& options = Options() );
};

// Havok 2014.1 hkObjectSerialize.h
class hkObjectSerialize
{
	public:
		static void __cdecl writeObject( hkDisplaySerializeOStream* stream,
						hkReferencedObject* object,
						bool writePacketSize,
						bool writePackfile,
						hkStructureLayout layout = hkStructureLayout::MsvcWin32LayoutRules,
						hkPlatformObjectWriter::Cache* cache = 0,
						hkObjectCopier::ObjectCopierFlags flags = hkObjectCopier::FLAG_RESPECT_SERIALIZE_IGNORED);
	protected:
		hkObjectSerialize() {}
};

// src: PC_PDB_2019 0x141a9c0a0
void hkObjectSerialize::writeObject( hkDisplaySerializeOStream* stream, hkReferencedObject* objectParam, bool writePacketSize, bool writePackfile, hkStructureLayout layout, hkPlatformObjectWriter::Cache* cache, hkObjectCopier::ObjectCopierFlags flags )
{
	// Q14: a working copy of the object parameter, written only for the bytes. With it the compiler leaves the
	// parameter's home slot free and keeps the unused hkResult of save / savePackfile there, as the game's frame
	// does (rbx/rsi saved in home slots, rdi/r12 pushed); without it that hkResult gets a frame slot and every
	// frame local sits 8 bytes off. It changes nothing else.
	hkReferencedObject* object = objectParam;   // src: reasoned (same value as the parameter)

	HK_TIMER_BEGIN("write obj", 0);

	hkArray<char> objectAsTagfile;
	hkOstream buffer(objectAsTagfile);

	const hkClass* klass = hkSingleton_hkBuiltinTypeRegistry_s_instance->getVtableClassRegistry()->getClassFromVirtualInstance(object);
	if (klass)
	{
		if (!writePackfile)
		{
			hkDataWorldNative world;
			world.setContents(object, *klass);
			hkBinaryTagfileWriter().save(world.getContents(), buffer.getStreamWriter(), 0);
		}
		else
		{
			hkPackfileWriter::Options options;
			options.m_layout = layout;
			hkSerializeUtil::savePackfile(object, *klass, buffer.getStreamWriter(), options);
		}

		int packetSize = objectAsTagfile.getSize() + 5;
		if (writePacketSize)
		{
			hkOArchive_write32u(stream, packetSize);
		}
		HK_MONITOR_ADD_VALUE("bytes", float(packetSize), HK_MONITOR_TYPE_INT);

		hkOArchive_write8u(stream, hkVisualDebuggerProtocol::HK_LIVE_OBJECT);
		hkOArchive_write32(stream, objectAsTagfile.getSize());
		stream->writeRaw(objectAsTagfile.begin(), objectAsTagfile.getSize());

		HK_TIMER_END();
	}
	else
	{
		char assertBuf[512];
		hkErrStream ostr(assertBuf, sizeof(assertBuf));
		ostr << "Class not found";
		hkError_messageWarning(0x472133e, assertBuf, "Serialize\\hkObjectSerialize.cpp", 318);
	}
}
}   // namespace ns_hkObjectSerialize_writeObject_hkReferencedObject
#pragma pop_macro("HK_MONITOR_ADD_VALUE")
#pragma pop_macro("HK_MONITOR_ADD_VALUE_INTERN")
#pragma pop_macro("HK_MONITOR_COMMAND_ADD_VALUE")
#pragma pop_macro("HK_MONITOR_COMMAND_BEGIN_TIMER")
#pragma pop_macro("HK_MONITOR_COMMAND_END_TIMER")
#pragma pop_macro("HK_MONITOR_TYPE_INT")
#pragma pop_macro("HK_MONITOR_TYPE_TIMER")
#pragma pop_macro("HK_TIMER_BEGIN")
#pragma pop_macro("HK_TIMER_END")
#pragma pop_macro("HK_TIMER_INTERN")

// @f4 0x141a9c420  Havok/common/visualize/serialize/hkObjectSerialize.cpp:340
#pragma push_macro("HK_MONITOR_ADD_VALUE")
#pragma push_macro("HK_MONITOR_ADD_VALUE_INTERN")
#pragma push_macro("HK_MONITOR_COMMAND_ADD_VALUE")
#pragma push_macro("HK_MONITOR_COMMAND_BEGIN_TIMER")
#pragma push_macro("HK_MONITOR_COMMAND_END_TIMER")
#pragma push_macro("HK_MONITOR_TYPE_INT")
#pragma push_macro("HK_MONITOR_TYPE_TIMER")
#pragma push_macro("HK_TIMER_BEGIN")
#pragma push_macro("HK_TIMER_END")
#pragma push_macro("HK_TIMER_INTERN")
namespace ns_hkObjectSerialize_readObject_hkDisplaySerializeIStream {
class hkMonitorStream;

// hkMonitorStream::m_instance, the thread-local slot of the monitor stream (not named in the shared map)
extern "C" hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

// Havok 2014.1 hkMonitorStream.h, hkMonitorStream.inl, only what this function uses
class hkMonitorStream
{
	public:

		typedef hkUint32 TimerValue;

		static hkMonitorStream& getInstance()
		{
			return *hkMonitorStream_m_instance.getData();
		}

		__forceinline char* __cdecl getEnd() { return m_end.val(); }
		__forceinline char* __cdecl getCapacityMinus16() { return m_capacityMinus16.val(); }
		__forceinline hkBool __cdecl memoryAvailable( ) { return getEnd() < getCapacityMinus16(); }
		__forceinline void __cdecl setEnd(char* ptr) {  m_end = ptr; }

		struct Command
		{
			const char* m_commandAndMonitor;
		};

		struct AddValueCommand : public hkMonitorStream::Command
		{
			float m_value;
		};

		struct TimerCommand : public hkMonitorStream::Command
		{
			TimerValue m_time0;
			TimerValue m_time1;

			__forceinline void setTime() { m_time0 = static_cast<hkUint32>( __rdtsc() ); }
		};

	protected:

		hkPadSpu<char*> m_start;
		hkPadSpu<char*> m_end;
		hkPadSpu<char*> m_capacity;
		hkPadSpu<char*> m_capacityMinus16;
		hkBool m_isBufferAllocatedOnTheHeap;
};

#define HK_MONITOR_TYPE_TIMER "t"
#define HK_MONITOR_TYPE_INT "i"
#define HK_MONITOR_COMMAND_BEGIN_TIMER "T"
#define HK_MONITOR_COMMAND_END_TIMER "E"
#define HK_MONITOR_COMMAND_ADD_VALUE "M"
#define HK_TIMER_INTERN( STREAM, NAME, COMMAND, OBJECT ) { if ( (STREAM).memoryAvailable() ) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = COMMAND HK_MONITOR_TYPE_TIMER NAME; h->setTime(); (STREAM).setEnd( (char*)(h+1) ); } }
#define HK_MONITOR_ADD_VALUE_INTERN( STREAM, NAME, VALUE, MONITOR_TYPE ) { if ( STREAM.memoryAvailable() ) { hkMonitorStream::AddValueCommand* __restrict h = reinterpret_cast<hkMonitorStream::AddValueCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = HK_MONITOR_COMMAND_ADD_VALUE MONITOR_TYPE NAME; h->m_value = VALUE; (STREAM).setEnd( (char*)(h+1) ); } }
#define HK_TIMER_BEGIN( NAME, OBJECT ) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN( mStream, NAME, HK_MONITOR_COMMAND_BEGIN_TIMER, OBJECT ); }
#define HK_TIMER_END() { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN( mStream, "", HK_MONITOR_COMMAND_END_TIMER, 0 ); }
#define HK_MONITOR_ADD_VALUE( NAME, VALUE, MONITOR_TYPE ) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_MONITOR_ADD_VALUE_INTERN( mStream, NAME, VALUE, MONITOR_TYPE ); }

// hkError::messageWarning (not in the shared map)
int hkError_messageWarning(int id, const char* description, const char* file, int line);

// Havok 2014.1 hkClass.h
class hkClass
{
	public:
		hkBool isSuperClass(const hkClass& k) const;
};

// hkReferencedObjectClass (not in the shared map)
extern "C" const hkClass hkReferencedObjectClass_2;

// Havok 2014.1 hkClassNameRegistry.h
class hkClassNameRegistry : public hkReferencedObject
{
	public:
		virtual const char* getName() const = 0;
		virtual const hkClass* getClassByName(const char* className) const = 0;
};

class hkTypeInfoRegistry;
class hkVtableClassRegistry;

// Havok 2014.1 hkBuiltinTypeRegistry.h
class hkBuiltinTypeRegistry : public hkReferencedObject
{
	public:
		virtual hkTypeInfoRegistry* getTypeInfoRegistry() = 0;
		virtual hkClassNameRegistry* getClassNameRegistry() = 0;
};

// hkSingleton<hkBuiltinTypeRegistry>::s_instance (not in the shared map)
extern hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;

// Havok 2014.1 hkResource.h
class hkResource : public hkReferencedObject
{
	public:
		struct Export
		{
			const char* name;
			void* data;
		};

		struct Import
		{
			const char* name;
			void** location;
		};

		virtual const char* getName() const = 0;
		virtual ~hkResource() { }
		virtual void callDestructors() { }
		virtual void getImportsExports( hkArray<Import>& impOut, hkArray<Export>& expOut ) const = 0;
		virtual void* getContentsPointer(const char* typeName, const hkTypeInfoRegistry* typeRegistry) const = 0;

		template<typename T>
		T* getContents() const;

		virtual const char* getContentsTypeName() const = 0;
};

// Havok 2014.1 hkObjectResource.h
class hkObjectResource : public hkResource
{
};

// Havok 2014.1 hkSerializeUtil.h
namespace hkSerializeUtil
{
	struct ErrorDetails;

	enum LoadOptionBits
	{
		LOAD_DEFAULT			= 0x00,
		LOAD_FAIL_IF_VERSIONING	= 0x01,
		LOAD_FORCED = 0x02,
	};

	struct LoadOptions : public hkFlags<LoadOptionBits, int>
	{
		LoadOptions(LoadOptionBits b=LOAD_DEFAULT) : hkFlags<LoadOptionBits,int>(b), m_classNameReg(0), m_typeInfoReg(0) {}

		const hkClassNameRegistry* m_classNameReg;
		const hkTypeInfoRegistry* m_typeInfoReg;
	};

	hkObjectResource* __cdecl loadOnHeap( const void* buf, int buflen, ErrorDetails* errorOut=0, LoadOptions options=LOAD_DEFAULT );
}

// Havok 2014.1 hkIArchive.h, hkIArchive.inl
class hkIArchive : public hkReferencedObject
{
	public:
		__forceinline hkInt32 read32()		{	hkInt32 t; readArrayGeneric(&t, sizeof(hkInt32), 1); return t;	}

		void readArrayGeneric(void* buf, int sizeelem, int nelem);
		int readRaw(void* buf, int nbytes);
};

// Havok 2014.1 hkDisplaySerializeIStream.h
class hkDisplaySerializeIStream : public hkIArchive
{
};

// Havok 2014.1 hkObjectSerialize.h
class hkObjectSerialize
{
	public:
		static hkReferencedObject* __cdecl readObject( hkDisplaySerializeIStream* stream, hkSerializeUtil::ErrorDetails& errorDetails );
};

// src: PC_PDB_2019 0x141a9c420
hkReferencedObject* hkObjectSerialize::readObject( hkDisplaySerializeIStream* stream, hkSerializeUtil::ErrorDetails& errorDetails )
{
	HK_TIMER_BEGIN("read obj", 0);

	hkArray<char> objectAsTagfile;
	int bufSize = stream->read32();
	objectAsTagfile.setSize(bufSize);
	stream->readRaw(objectAsTagfile.begin(), bufSize);

	HK_MONITOR_ADD_VALUE("bytes", float(bufSize), HK_MONITOR_TYPE_INT);

	hkObjectResource* res = hkSerializeUtil::loadOnHeap(objectAsTagfile.begin(), objectAsTagfile.getSize(), &errorDetails, hkSerializeUtil::LOAD_FAIL_IF_VERSIONING);
	hkReferencedObject* obj = 0;
	if (res)
	{
		const hkClassNameRegistry* classReg = hkSingleton_hkBuiltinTypeRegistry_s_instance->getClassNameRegistry();
		const hkClass* klass = classReg->getClassByName( res->getContentsTypeName() );
		if (klass)
		{
			if ( hkReferencedObjectClass_2.isSuperClass(*klass) )
			{
				obj = res->getContents<hkReferencedObject>();
				obj->addReference();
			}
			else
			{
				char assertBuf[512];
				hkErrStream ostr(assertBuf, sizeof(assertBuf));
				ostr << "Object is not a referenced object.  Ignoring";
				hkError_messageWarning(0x4fda0111, assertBuf, "Serialize\\hkObjectSerialize.cpp", 370);
			}
		}
		else
		{
			char assertBuf[512];
			hkErrStream ostr(assertBuf, sizeof(assertBuf));
			ostr << "Object hkClass not found.  Ignoring.";
			hkError_messageWarning(0x4fda0112, assertBuf, "Serialize\\hkObjectSerialize.cpp", 375);
		}
		res->removeReference();
	}
	else
	{
		char assertBuf[512];
		hkErrStream ostr(assertBuf, sizeof(assertBuf));
		ostr << "Object could not be read from tagfile.";
		hkError_messageWarning(0x4fda0113, assertBuf, "Serialize\\hkObjectSerialize.cpp", 382);
	}

	HK_TIMER_END();
	return obj;
}
}   // namespace ns_hkObjectSerialize_readObject_hkDisplaySerializeIStream
#pragma pop_macro("HK_MONITOR_ADD_VALUE")
#pragma pop_macro("HK_MONITOR_ADD_VALUE_INTERN")
#pragma pop_macro("HK_MONITOR_COMMAND_ADD_VALUE")
#pragma pop_macro("HK_MONITOR_COMMAND_BEGIN_TIMER")
#pragma pop_macro("HK_MONITOR_COMMAND_END_TIMER")
#pragma pop_macro("HK_MONITOR_TYPE_INT")
#pragma pop_macro("HK_MONITOR_TYPE_TIMER")
#pragma pop_macro("HK_TIMER_BEGIN")
#pragma pop_macro("HK_TIMER_END")
#pragma pop_macro("HK_TIMER_INTERN")

// @f4 0x141a9c7a0  Havok/common/visualize/serialize/hkObjectSerialize.cpp:100
namespace ns_writeData {
class hkOArchive {
public:
    hkUint8 m_pad[0x18];
    hkOArchive(hkStreamWriter* sw, hkBool byteSwap);
    virtual ~hkOArchive();
};

extern "C" {
    void hkOArchive_write64u(hkOArchive* oa, hkUint64 v);
    void hkOArchive_write32u(hkOArchive* oa, hkUint32 v);
    void hkOArchive_write32(hkOArchive* oa, hkInt32 v);
}

struct LocalFixup {
    hkInt32 m_from;
    hkInt32 m_to;
};

struct GlobalFixup {
    hkInt32 m_from;
    hkInt32 m_pad0;
    hkUint64 m_to;
    hkUint64 m_class;
    hkUint64 m_pad1;
};

struct FixupData {
    hkArray<LocalFixup> m_localFixups;
    hkArray<GlobalFixup> m_globalFixups;
};

int writePacket(
    hkStreamWriter* s,
    hkUint64 dataID,
    hkUint64 classID,
    const void* data,
    hkUint32 dataSize,
    const FixupData* reloc,
    int endianSwap)
{
    hkOArchive a(s, endianSwap != 0);
    hkOArchive_write64u(&a, dataID);
    if (!s->isOk()) {
        return -1;
    }
    hkOArchive_write64u(&a, classID);
    if (!s->isOk()) {
        return -1;
    }
    hkUint32 numLocal = (hkUint32)reloc->m_localFixups.getSize();
    hkOArchive_write32u(&a, numLocal);
    int written = 0x14;
    for (hkUint32 i = 0; i < numLocal; ++i) {
        hkOArchive_write32(&a, reloc->m_localFixups[i].m_from);
        hkOArchive_write32(&a, reloc->m_localFixups[i].m_to);
        if (!s->isOk()) {
            return -1;
        }
        written += 8;
    }
    hkUint32 numGlobal = (hkUint32)reloc->m_globalFixups.getSize();
    hkOArchive_write32u(&a, numGlobal);
    written += 4;
    for (hkUint32 i = 0; i < numGlobal; ++i) {
        hkOArchive_write32(&a, reloc->m_globalFixups[i].m_from);
        hkOArchive_write64u(&a, reloc->m_globalFixups[i].m_to);
        hkOArchive_write64u(&a, reloc->m_globalFixups[i].m_class);
        if (!s->isOk()) {
            return -1;
        }
        written += 0x14;
    }
    hkOArchive_write32u(&a, dataSize);
    if (!s->isOk()) {
        return -1;
    }
    written += 4;
    s->write(data, (int)dataSize);
    if (!s->isOk()) {
        return -1;
    }
    written += (int)dataSize;
    return written;
}
}   // namespace ns_writeData
