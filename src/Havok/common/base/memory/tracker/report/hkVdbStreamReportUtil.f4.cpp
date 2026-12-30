// Functions of Havok/common/base/memory/tracker/report/hkVdbStreamReportUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkMultiMap.h"
#include "types/hkTrackerLayoutCalculator.h"
#include "types/hkFreeList.h"

// @f4 0x141a9cfa0  Havok/common/base/memory/tracker/report/hkVdbStreamReportUtil.cpp:58

// Havok 2014.1: hkTrackerTypeTreeNode.h
class hkTrackerTypeTreeNode
{
	public:
		static void __cdecl dumpType(const hkTrackerTypeTreeNode* node, hkOstream& stream);
};

// Havok 2014.1: hkStackTracer.h
class hkStackTracer
{
	public:
		class CallTree
		{
			public:
				struct Node;
				typedef int TraceId;

				int getCallStack( TraceId id, hkUlong* addrs, int maxAddrs ) const;
				int getCallStackSize(TraceId id) const;
				hkBool isEmpty() const;

			protected:
				hkArrayBase<Node> m_nodes;
				hkMemoryAllocator* m_allocator;
				int m_rootNode;
				int m_firstFreeNode;
		};

		hkStackTracer();
		virtual ~hkStackTracer();

		typedef void (__cdecl *printFunc)(const char*, void* context);

		void dumpStackTrace( const hkUlong* trace, int numtrace, printFunc pfunc, void* context=0 ) const;
		void getModuleInfo( printFunc pfunc, void* context=0 ) const;
};

class hkVdbStreamReportUtil;

// Havok 2014.1: hkMemorySnapshot.h
class hkMemorySnapshot
{
	public:
		typedef hkStackTracer::CallTree::TraceId TraceId;
		typedef int SourceId;
		typedef int ProviderId;

		enum StatusBits
		{
			STATUS_OVERHEAD,
			STATUS_USED,
			STATUS_UNUSED,
		};
		typedef hkEnum<StatusBits,hkInt8> Status;

		const hkStackTracer::CallTree& getCallTree() const { return m_callTree; }

		struct Allocation
		{
			const void* m_start;
			int m_size;
			SourceId m_sourceId;
			TraceId m_traceId;
			Status m_status;
		};

		struct Provider
		{
			char m_name[32];
			hkArrayBase<int> m_parentIndices;
		};

	protected:
		friend class hkVdbStreamReportUtil;
		hkMemoryAllocator* m_mem;
		hkArrayBase<Allocation> m_allocations;
		hkArrayBase<Provider> m_providers;
		ProviderId m_routerWiring[5];
		hkStackTracer::CallTree m_callTree;
};


// Havok 2014.1: hkTrackerScanSnapshot.h
class hkTrackerScanSnapshot : public hkReferencedObject
{
	public:
		typedef hkTrackerTypeTreeNode Node;

		struct Block
		{
			const Node* m_type;
			const hkUint8* m_start;
			hk_size_t m_size;
			int m_arraySize;
			int m_startReferenceIndex;
			int m_numReferences;
		};

		const hkArray<Block*>& getBlocks() const { return m_blocks; }
		const hkMemorySnapshot& getRawSnapshot() const { return m_rawSnapshot; }
		inline Block*const* getBlockReferences(const Block* block) const;

	protected:
		hkArray<Block*> m_blocks;
		hkPointerMap<const void*, Block*> m_blockMap;
		hkMemorySnapshot m_rawSnapshot;
		hkArray<Block*> m_references;
		hkFreeList m_blockFreeList;
		hkRefPtr<hkTrackerLayoutCalculator> m_layoutCalc;
		hkPointerMap<hkUlong, int> m_traceMap;
		hkArray<char> m_traceText;
		hkArray<char> m_typeText;
		hkArray<char> m_memSysStatistics;
};

hkTrackerScanSnapshot::Block*const* hkTrackerScanSnapshot::getBlockReferences(const Block* block) const
{
	return m_references.begin() + block->m_startReferenceIndex;
}

// Havok 2014.1: hkVdbStreamReportUtil.h
class hkVdbStreamReportUtil
{
	public:
		typedef hkPointerMap<const hkTrackerScanSnapshot::Block*, const hkTrackerScanSnapshot::Block*> ParentMap;

		static void __cdecl generateReport( const hkTrackerScanSnapshot* scanSnapshot, hkOstream& stream );
};

void _writeMemorySystemStats( const hkTrackerScanSnapshot* scanSnapshot, hkOstream* stream );
extern "C" hkUint64 hkGetSystemTime();
// hkVdbStreamReportUtil.cpp module and location print callbacks
extern "C" void writeModuleInfo( const char* text, void* context );
extern "C" void writeStackTrace( const char* text, void* context );

struct LocationContext
{
	hkOstream* m_stream;
	const hkArray<hkUlong>* m_locations;
	int m_index;
};

// src: PC_PDB_2019 0x141a9cfa0
void hkVdbStreamReportUtil::generateReport( const hkTrackerScanSnapshot* scanSnapshot, hkOstream& stream )
{
	hkPointerMap<const hkTrackerTypeTreeNode*, int> seenTypes;
	hkPointerMap<hkUlong, int> seenAddresses;
	ParentMap seenLocations;
	hkPointerMap<int, int> seenCallstacks;
	hkStackTracer tracer;

	const hkMemorySnapshot& rawSnapshot = scanSnapshot->getRawSnapshot();
	const hkStackTracer::CallTree& callTree = rawSnapshot.getCallTree();
	const hkArray<hkTrackerScanSnapshot::Block*>& blocks = scanSnapshot->getBlocks();

	if ( blocks.getSize() && callTree.isEmpty() )
	{
		stream << "#NOTE: Could not retrieve stack information. Are you using the hkCheckingMemorySystem?\n#\n";
	}

	stream << "#V <integer> - Version number\n";
	stream << "#Date(ts=<timestamp>) - Date of capture\n";
	stream << "#Module(mod=<platform-dependent module/symbol identifier string>) - Module information\n";
	stream << "#Statistics(str=<string>) - Raw memory system Statistics\n";
	stream << "#Provider(id=<provider id>, name=<name>, parIds=[<parent>*]) - Hierarchy of providers (allocators)\n";
	stream << "#Router(temp=<provider id>, stack=<provider id>, heap=<provider id>, debug=<provider id>, solver=<provider id>) - Memory router wiring\n";
	stream << "#Allocation(addr=<address>, size=<size>, provId=<provider id>, status=<status>, callstackId=<callstack id>) - Allocation report\n";
	stream << "#Type(id=<type id>, name=<type name>) - Block type definition\n";
	stream << "#Block(id=<block id>, typeId=<type id>, addr=<address>, size=<size>) - Tracker block report\n";
	stream << "#References(blockId=<block id>, refIds=[<owned block id>+]) - Blocks referenced by a given block\n";
	stream << "#Callstack(id=<callstack id>, locations=[<location>+]) - Callstack declaration for a specific address\n";
	stream << "#Location(loc=<location>, str=<string name>) - Program location\n";
	stream << "V 1\n";

	stream << "Date( ts=" << hkGetSystemTime() << " )\n";

	tracer.getModuleInfo( writeModuleInfo, &stream );

	_writeMemorySystemStats( scanSnapshot, &stream );

	for ( int i = 0; i < rawSnapshot.m_providers.getSize(); i++ )
	{
		const hkMemorySnapshot::Provider& provider = rawSnapshot.m_providers[i];
		stream.printf( "Provider( id=%i, name='%s', parIds=[", i, provider.m_name );
		for ( int j = 0; j < provider.m_parentIndices.getSize(); j++ )
		{
			stream.printf( "%i", provider.m_parentIndices[j] );
			if ( j != provider.m_parentIndices.getSize() - 1 )
			{
				stream << ',';
			}
		}
		stream.printf( "] )\n" );
	}

	stream.printf( "Router( temp=%i, stack=%i, heap=%i, debug=%i, solver=%i )\n",
		rawSnapshot.m_routerWiring[0], rawSnapshot.m_routerWiring[1], rawSnapshot.m_routerWiring[2],
		rawSnapshot.m_routerWiring[3], rawSnapshot.m_routerWiring[4] );

	for ( int i = 0; i < rawSnapshot.m_allocations.getSize(); i++ )
	{
		const hkMemorySnapshot::Allocation& alloc = rawSnapshot.m_allocations[i];

		if ( alloc.m_traceId != -1 && seenCallstacks.getWithDefault( alloc.m_traceId, 0 ) == 0 )
		{
			hkArray<hkUlong> callStack;
			const int size = callTree.getCallStackSize( alloc.m_traceId );
			callStack.setSize( size );
			callTree.getCallStack( alloc.m_traceId, callStack.begin(), size );

			stream << "Callstack( id=" << alloc.m_traceId << ", locations=[";
			for ( int j = 0; j < callStack.getSize(); j++ )
			{
				stream << callStack[j];
				if ( j != callStack.getSize() - 1 )
				{
					stream << ',';
				}
				seenAddresses.insert( callStack[j], 0 );
			}
			stream << "] )\n";

			seenCallstacks.insert( alloc.m_traceId, 1 );
		}

		stream.printf( "Allocation( addr=0x%p, size=%i, provId=%i, status=%i", alloc.m_start, alloc.m_size, alloc.m_sourceId, int(alloc.m_status) );
		if ( alloc.m_traceId != -1 )
		{
			stream.printf( ", callstackId=%i", alloc.m_traceId );
		}
		stream << " )\n";
	}

	for ( int i = 0; i < blocks.getSize(); i++ )
	{
		const hkTrackerScanSnapshot::Block* block = blocks[i];
		const hkTrackerTypeTreeNode* type = block->m_type;

		int typeId;
		if ( seenTypes.get( type, &typeId ) != HK_SUCCESS )
		{
			typeId = seenTypes.getSize();
			stream << "Type( id=" << typeId << ", name='";
			hkTrackerTypeTreeNode::dumpType( block->m_type, stream );
			stream << "' )\n";
			seenTypes.insert( type, typeId );
		}

		stream << "Block( id=" << i << ", typeId=" << typeId << ", addr=0x" << (const void*)block->m_start << ", size=" << hkUint32( block->m_size ) << " )\n";
	}

	{
		hkArray<hkUlong> locations;
		locations.reserve( seenAddresses.getSize() );
		for ( hkPointerMap<hkUlong, int>::Iterator it = seenAddresses.getIterator(); seenAddresses.isValid( it ); it = seenAddresses.getNext( it ) )
		{
			locations.pushBack( seenAddresses.getKey( it ) );
		}

		if ( locations.getSize() )
		{
			LocationContext context;
			context.m_stream = &stream;
			context.m_locations = &locations;
			context.m_index = 0;
			tracer.dumpStackTrace( locations.begin(), locations.getSize(), writeStackTrace, &context );
		}
	}

	{
		hkPointerMap<const hkTrackerScanSnapshot::Block*, int> blockMap;
		for ( int i = 0; i < blocks.getSize(); i++ )
		{
			blockMap.insert( blocks[i], i );
		}

		for ( int i = 0; i < blocks.getSize(); i++ )
		{
			const hkTrackerScanSnapshot::Block* block = blocks[i];
			hkTrackerScanSnapshot::Block*const* refs = scanSnapshot->getBlockReferences( block );

			hkArray<int> refIds;
			for ( int j = 0; j < block->m_numReferences; j++ )
			{
				const int refId = blockMap.getWithDefault( refs[j], -1 );
				if ( refId != -1 )
				{
					refIds.pushBack( refId );
				}
			}

			if ( refIds.getSize() )
			{
				stream << "References( blockId=" << i << ", refIds=[";
				for ( int j = 0; j < refIds.getSize(); j++ )
				{
					stream << refIds[j];
					if ( j != refIds.getSize() - 1 )
					{
						stream << ',';
					}
				}
				stream << "] )\n";
			}
		}
	}
}
