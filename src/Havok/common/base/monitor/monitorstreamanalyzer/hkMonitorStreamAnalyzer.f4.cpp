// Functions of Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "shared/hkStringMapOperations.h"
#include "havok_base.h"

// @f4 0x141a9e570  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:2338
namespace ns_hkMonitorStreamColorTable_addColor {
class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;







struct hkMonitorStreamColorTable : public hkReferencedObject
{
    struct ColorPair
    {
        ColorPair(const char* name, uint32_t c) : colorName(name), color(c) {}
        ColorPair(const ColorPair& o) : colorName(o.colorName), color(o.color) {}
        hkStringPtr colorName;
        uint32_t color;
    };

    void addColor(const char* name, unsigned int color);

    hkArray<ColorPair, hkContainerHeapAllocator> m_colorPairs;      // 0x10
    unsigned int m_defaultColor;                                    // 0x20
};

// src: PC_PDB_2019 0x141a9e570
void hkMonitorStreamColorTable::addColor(const char* name, unsigned int color)
{
    ColorPair pair(name, color);
    m_colorPairs.pushBack(pair);
}
}   // namespace ns_hkMonitorStreamColorTable_addColor

// @f4 0x141a9f210  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:1846
namespace ns_hkMonitorStreamAnalyzer_writeStatistics {
struct hkMonitorStreamFrameInfo;

class hkMonitorStreamAnalyzer {
public:
    struct Node {
        uint8_t b[0x98];
        ~Node();
    };

    Node* makeStatisticsTreeForMultipleFrames(int numThreads, hkBool reportPerFrame);
    static void writeStatisticsDetails(hkOstream& outStream, hkArrayBase<Node*>& nodes, int a, int b, int c,
        const char* nodeId, bool d);
    void writeStatistics(hkOstream& outStream, int reportLevel);

    hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator> m_frameInfos;
    hkArray<char, hkContainerDebugAllocator> m_data;
    int m_numThreads;
    int m_numSpus;
    const char* m_nodeIdForFrameOverview;
};

// src: PC_PDB_2019 0x141a9f210
void hkMonitorStreamAnalyzer::writeStatistics(hkOstream& outStream, int reportLevel)
{
    hkArray<Node*, hkContainerHeapAllocator> nodes;
    for (int i = 0; i < m_frameInfos.getSize(); i++) {
        nodes.pushBack(makeStatisticsTreeForMultipleFrames(i, false));
    }
    writeStatisticsDetails(outStream, nodes, m_numThreads, m_numSpus, reportLevel, m_nodeIdForFrameOverview, true);
    for (int i = 0; i < nodes.getSize(); i++) {
        Node* node = nodes[i];
        if (node) {
            node->~Node();
            hkMemoryRouter::getInstance().heap().blockFree(node, sizeof(Node));
        }
    }
}
}   // namespace ns_hkMonitorStreamAnalyzer_writeStatistics

// @f4 0x141a9f380  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:1903
// Havok 2014.1 hkMonitorStream.h
class hkMonitorStream
{
	public:
		typedef hkUint32 TimerValue;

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
		};

		struct MultiTimerCommand
		{
			hkMonitorStream::TimerCommand m_timerCommand;
			hkUint32 m_callCount;
		};

		struct TimerBeginListCommand : public hkMonitorStream::TimerCommand
		{
			const char* m_nameOfFirstSplit;
		};

		struct MemoryCommand : public hkMonitorStream::Command
		{
			void* m_ptr;
			int m_sizeAndFlags;
		};
};

// Havok 2014.1 hkMonitorStreamAnalyzer.h
struct hkMonitorStreamFrameInfo
{
	hkStringPtr m_heading;
	hkInt32 m_indexOfTimer0;
	hkInt32 m_indexOfTimer1;

	enum AbsoluteTimeCounter
	{
		ABSOLUTE_TIME_TIMER_0 = 0,
		ABSOLUTE_TIME_TIMER_1 = 1,
		ABSOLUTE_TIME_NOT_TIMED = -1
	};

	hkEnum<AbsoluteTimeCounter,hkUint32> m_absoluteTimeCounter;
	hkReal m_timerFactor0;
	hkReal m_timerFactor1;
	int m_threadId;
	int m_frameStreamStart;
	int m_frameStreamEnd;
};

class hkMonitorStreamAnalyzer
{
	public:
		void writeRawStatistics(hkOstream& os);

	protected:
		hkArray< hkArray< hkMonitorStreamFrameInfo > > m_frameInfos;
		hkArray<char>::Debug m_data;
		int m_numThreads;
		int m_numSpus;
		const char* m_nodeIdForFrameOverview;
};

// src: PC_PDB_2019 0x141a9f380
void hkMonitorStreamAnalyzer::writeRawStatistics(hkOstream& os)
{
	hkArray<char>::Debug indenter;
	indenter.reserve(64);
	indenter.pushBack(0);

	os.printf("StatisticsDumpInfo(num_threads=%i, num_spus=%i, num_frames=%i)\n", m_numThreads, m_numSpus, m_frameInfos[0].getSize());

	for (int t = 0; t < m_frameInfos.getSize(); t++)
	{
		const hkArray<hkMonitorStreamFrameInfo>& frames = m_frameInfos[t];
		for (int f = 0; f < frames.getSize(); f++)
		{
			const hkMonitorStreamFrameInfo& info = frames[f];
			os.printf("FrameInfo(heading='%s', frame=%i, thread_id=%i, time_counter=%i)\n", info.m_heading.cString(), f, info.m_threadId, (int)info.m_absoluteTimeCounter);

			const char* current = m_data.begin() + info.m_frameStreamStart;
			const char* end = m_data.begin() + info.m_frameStreamEnd;

			indenter.setSize(1);
			indenter[0] = 0;

			while (current < end)
			{
				const hkMonitorStream::Command* command = reinterpret_cast<const hkMonitorStream::Command*>(current);
				switch (command->m_commandAndMonitor[0])
				{
					case 'T':
					case 'R':
					{
						const hkMonitorStream::TimerCommand* com = reinterpret_cast<const hkMonitorStream::TimerCommand*>(current);
						os.printf("%sTimerBegin('%s',%u,%u)\n", indenter.begin(), command->m_commandAndMonitor + 2, com->m_time0, com->m_time1);
						indenter[indenter.getSize() - 1] = ' ';
						indenter.pushBack(' ');
						indenter.pushBack(0);
						current += sizeof(hkMonitorStream::TimerCommand);
						break;
					}
					case 'E':
					{
						const hkMonitorStream::TimerCommand* com = reinterpret_cast<const hkMonitorStream::TimerCommand*>(current);
						indenter.popBack(2);
						indenter[indenter.getSize() - 1] = 0;
						os.printf("%sTimerEnd('%s',%u,%u)\n", indenter.begin(), command->m_commandAndMonitor + 2, com->m_time0, com->m_time1);
						current += sizeof(hkMonitorStream::TimerCommand);
						break;
					}
					case 'Y':
					{
						indenter[indenter.getSize() - 1] = ' ';
						indenter.pushBack(' ');
						indenter.pushBack(0);
						os.printf("%sMultiTimerBegin('%s')\n", indenter.begin(), command->m_commandAndMonitor + 2);
						current += sizeof(hkMonitorStream::Command);
						break;
					}
					case 'W':
					{
						const hkMonitorStream::MultiTimerCommand* com = reinterpret_cast<const hkMonitorStream::MultiTimerCommand*>(current);
						indenter.popBack(2);
						indenter[indenter.getSize() - 1] = 0;
						os.printf("%sMultiTimerEnd('%s',%u,%u,%u)\n", indenter.begin(), command->m_commandAndMonitor + 2, com->m_timerCommand.m_time0, com->m_timerCommand.m_time1, com->m_callCount);
						current += sizeof(hkMonitorStream::MultiTimerCommand);
						break;
					}
					case 'L':
					{
						const hkMonitorStream::TimerBeginListCommand* com = reinterpret_cast<const hkMonitorStream::TimerBeginListCommand*>(current);
						os.printf("%sTimerBegin('%s', %u, %u)\n", indenter.begin(), command->m_commandAndMonitor + 2, com->m_time0, com->m_time1);
						os.printf("%sTimerSplit('%s', %u, %u)\n", indenter.begin(), com->m_nameOfFirstSplit + 2, com->m_time0, com->m_time1);
						indenter[indenter.getSize() - 1] = ' ';
						indenter.pushBack(' ');
						indenter.pushBack(0);
						current += sizeof(hkMonitorStream::TimerBeginListCommand);
						break;
					}
					case 'S':
					{
						const hkMonitorStream::TimerCommand* com = reinterpret_cast<const hkMonitorStream::TimerCommand*>(current);
						indenter.popBack(2);
						indenter[indenter.getSize() - 1] = 0;
						os.printf("%sTimerSplit('%s', %u, %u)\n", indenter.begin(), command->m_commandAndMonitor + 2, com->m_time0, com->m_time1);
						indenter[indenter.getSize() - 1] = ' ';
						indenter.pushBack(' ');
						indenter.pushBack(0);
						current += sizeof(hkMonitorStream::TimerCommand);
						break;
					}
					case 'l':
					{
						const hkMonitorStream::TimerCommand* com = reinterpret_cast<const hkMonitorStream::TimerCommand*>(current);
						indenter.popBack(2);
						indenter[indenter.getSize() - 1] = 0;
						os.printf("%sTimerEnd('%s', %u, %u)\n", indenter.begin(), command->m_commandAndMonitor + 2, com->m_time0, com->m_time1);
						current += sizeof(hkMonitorStream::TimerCommand);
						break;
					}
					case 'M':
					{
						const hkMonitorStream::AddValueCommand* com = reinterpret_cast<const hkMonitorStream::AddValueCommand*>(current);
						os.printf("%sAddValue(%s,%f)\n", indenter.begin(), command->m_commandAndMonitor + 1, com->m_value);
						current += sizeof(hkMonitorStream::AddValueCommand);
						break;
					}
					case 'N':
					{
						current += sizeof(hkMonitorStream::Command);
						break;
					}
					case 'm':
					{
						const hkMonitorStream::MemoryCommand* com = reinterpret_cast<const hkMonitorStream::MemoryCommand*>(current);
						const char* what = (com->m_sizeAndFlags & 0x80000000) ? "Free" : "Alloc";
						os.printf("%s%s%s(ptr=0x%p, nbytes=%i)\n", indenter.begin(), what, command->m_commandAndMonitor + 1, com->m_ptr, com->m_sizeAndFlags & 0x7fffffff);
						current += sizeof(hkMonitorStream::MemoryCommand);
						break;
					}
					case 'F':
					case 'O':
					case 'P':
					case 'p':
					{
						break;
					}
					default:
					{
						return;
					}
				}
			}
		}
	}
}

// @f4 0x141a9f9f0  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:3027
namespace ns_hkMonitorStreamAnalyzer_drawThreadsToTga {

struct hkMonitorStreamFrameInfo;
struct hkMonitorStreamColorTable;

class hkMonitorStreamAnalyzer {
public:
    struct Node {
        uint8_t b[0x98];
        ~Node();
    };
    struct SampleInfo;
    struct ThreadDrawInput {
        int m_frameStart;
        int m_numFrames;
        int m_heightPerThread;
        int m_gapBetweenThreads;
        int m_gapBetweenFrames;
        int m_outputPixelWidth;
        float m_limitFrameTime;
        float m_limitStartTime;
        hkBool m_warnAboutMissingTimers;
        hkMonitorStreamColorTable* m_colorTable;
    };

    Node* makeStatisticsTreeForMultipleFrames(int numThreads, hkBool reportPerFrame);
    static void writeStatisticsDetailsToTga(const hkArrayBase<Node*>& nodes, const ThreadDrawInput& input,
        hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator>& frameInfos,
        hkOstream& outStream, SampleInfo* sampleInfo);
    void drawThreadsToTga(const ThreadDrawInput& input, hkOstream& outStream);

    hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator> m_frameInfos;
};

// src: PC_PDB_2019 0x141a9f9f0
void hkMonitorStreamAnalyzer::drawThreadsToTga(const ThreadDrawInput& input, hkOstream& outStream)
{
    hkInplaceArray<Node*, 6> nodeList;
    int numFrames = m_frameInfos.getSize();
    nodeList.setSize(numFrames);
    for (int i = 0; i < numFrames; i++) {
        nodeList[i] = makeStatisticsTreeForMultipleFrames(i, false);
    }
    writeStatisticsDetailsToTga(nodeList, input, m_frameInfos, outStream, 0);
    for (int i = 0; i < numFrames; i++) {
        Node* node = nodeList[i];
        if (node) {
            node->~Node();
            hkMemoryRouter::getInstance().heap().blockFree(node, sizeof(Node));
        }
    }
}
}   // namespace ns_hkMonitorStreamAnalyzer_drawThreadsToTga

// @f4 0x141a9fb50  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:898
namespace ns_hkMonitorStreamAnalyzer_makeStatisticsTreeForSingleFrame {
// Havok 2014.1 hkMonitorStream.h
class hkMonitorStream
{
	public:
		typedef hkUint32 TimerValue;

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
			__forceinline void* __cdecl operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkMonitorStream::TimerCommand)); }
			__forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkMonitorStream::TimerCommand)); } }
			__forceinline void* __cdecl operator new(hk_size_t n, void* p) { return p; }
			__forceinline void* __cdecl operator new[](hk_size_t, void* p) { return p; }
			__forceinline void __cdecl operator delete(void*, void*) { }
			__forceinline void __cdecl operator delete[](void*, void*) { }
			TimerValue m_time0;
			TimerValue m_time1;
		};

		struct MultiTimerCommand
		{
			hkMonitorStream::TimerCommand m_timerCommand;
			hkUint32 m_callCount;
		};

		struct TimerBeginListCommand : public hkMonitorStream::TimerCommand
		{
			const char* m_nameOfFirstSplit;
		};

		struct TimerBeginObjectNameCommand : public hkMonitorStream::TimerCommand
		{
			const char* m_objectName;
		};

		struct MemoryCommand : public hkMonitorStream::Command
		{
			void* m_ptr;
			int m_sizeAndFlags;
		};
};

// Havok 2014.1 hkMonitorStreamAnalyzer.h
struct hkMonitorStreamFrameInfo
{
	hkStringPtr m_heading;
	hkInt32 m_indexOfTimer0;
	hkInt32 m_indexOfTimer1;

	enum AbsoluteTimeCounter
	{
		ABSOLUTE_TIME_TIMER_0 = 0,
		ABSOLUTE_TIME_TIMER_1 = 1,
		ABSOLUTE_TIME_NOT_TIMED = -1
	};

	hkEnum<AbsoluteTimeCounter,hkUint32> m_absoluteTimeCounter;
	hkReal m_timerFactor0;
	hkReal m_timerFactor1;
	int m_threadId;
	int m_frameStreamStart;
	int m_frameStreamEnd;
};

class hkMonitorStreamAnalyzer
{
	public:
		enum { NUM_VALUES = 12 };

		struct Node
		{
			__forceinline void* __cdecl operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(Node)); }
			__forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Node)); } }
			__forceinline void* __cdecl operator new(hk_size_t n, void* p) { return p; }
			__forceinline void* __cdecl operator new[](hk_size_t, void* p) { return p; }
			__forceinline void __cdecl operator delete(void*, void*) { }
			__forceinline void __cdecl operator delete[](void*, void*) { }
			enum NodeType
			{
				NODE_TYPE_TIMER,
				NODE_TYPE_DIRECTORY,
				NODE_TYPE_SINGLE,
			};

			enum NodeFlags
			{
				FLAGS_REQUEST_SELF = 1<<0,
				FLAGS_TIME_IS_NOT_ABSOLUTE = 1<<1
			};

			Node(Node* parent, const char* name, NodeType type );

			void setTimers( const hkMonitorStreamFrameInfo& frameInfo, const hkMonitorStream::TimerCommand& start, const hkMonitorStream::TimerCommand& end);
			void setTimers( const hkMonitorStreamFrameInfo& frameInfo, const hkMonitorStream::MultiTimerCommand& multiTimer);
			void createSelfTimer( const hkMonitorStreamFrameInfo& frameInfo, Node* rootNode);

			hkReal m_value[NUM_VALUES];
			hkUint32 m_count[NUM_VALUES];
			hkArray<struct Node*> m_children;
			double m_absoluteStartTime;
			Node* m_parent;
			const char* m_name;
			hkUint32 m_userFlags;
			hkUint32 m_totalCallCountForChildren;
			hkEnum<NodeType,hkUint16> m_type;
			hkFlags<NodeFlags,hkUint16> m_flags;
		};

		static Node* __cdecl makeStatisticsTreeForSingleFrame( const char* frameStart, const char* frameEnd, const hkMonitorStreamFrameInfo& info, const char* rootNodeName, bool reuseNodesIfPossible );
};

// static helper in hkMonitorStreamAnalyzer.cpp: finds or creates the child node (name missing from the shared map)
hkMonitorStreamAnalyzer::Node* createNewNode( hkMonitorStreamAnalyzer::Node* rootNode, hkMonitorStreamAnalyzer::Node* parent, const char* name, hkMonitorStreamAnalyzer::Node::NodeType type, bool reuseNodesIfPossible );

// src: PC_PDB_2019 0x141a9fb50
hkMonitorStreamAnalyzer::Node* hkMonitorStreamAnalyzer::makeStatisticsTreeForSingleFrame( const char* frameStart, const char* frameEnd, const hkMonitorStreamFrameInfo& frameInfo, const char* rootNodeName, bool reuseNodesIfPossible )
{
	Node* currentNode = new Node( 0, rootNodeName, Node::NODE_TYPE_DIRECTORY );
	Node* rootNode = currentNode;

	hkInplaceArray<hkMonitorStream::TimerCommand, 16> timerStack;
	hkInplaceArray<Node*, 16> nodeStack;
	hkInplaceArray<hkMonitorStream::TimerCommand, 16> debugMismatchCheckerTimerStack;

	const char* current = frameStart;
	while ( current < frameEnd )
	{
		const hkMonitorStream::Command* command = reinterpret_cast<const hkMonitorStream::Command*>( current );
		if ( hkUlong( command->m_commandAndMonitor ) <= 0xff )
		{
			current += sizeof(hkUint32);
			continue;
		}

		const char* string = command->m_commandAndMonitor;
		switch ( string[0] )
		{
			case 'T':
			case 'R':
			{
				const hkMonitorStream::TimerCommand* com = reinterpret_cast<const hkMonitorStream::TimerCommand*>( current );
				nodeStack.pushBack( currentNode );
				currentNode = createNewNode( rootNode, currentNode, string + 2, Node::NODE_TYPE_TIMER, reuseNodesIfPossible );
				timerStack.pushBack( *com );
				debugMismatchCheckerTimerStack.pushBack( *com );
				current += sizeof(hkMonitorStream::TimerCommand);
				if ( string[0] == 'R' )
				{
					currentNode->m_flags.orWith( Node::FLAGS_REQUEST_SELF );
				}
				break;
			}
			case 'E':
			{
				if ( timerStack.getSize() == 0 )
				{
					return rootNode;
				}
				const hkMonitorStream::TimerCommand* com = reinterpret_cast<const hkMonitorStream::TimerCommand*>( current );
				const hkMonitorStream::TimerCommand& start = timerStack.back();
				if ( string[2] && hkString::strCmp( start.m_commandAndMonitor + 2, string + 2 ) != 0 )
				{
					return rootNode;
				}
				currentNode->setTimers( frameInfo, start, *com );
				if ( currentNode->m_flags.anyIsSet( Node::FLAGS_REQUEST_SELF ) )
				{
					currentNode->createSelfTimer( frameInfo, rootNode );
				}
				currentNode = nodeStack.back();
				nodeStack.popBack();
				timerStack.popBack();
				debugMismatchCheckerTimerStack.popBack();
				current += sizeof(hkMonitorStream::TimerCommand);
				break;
			}
			case 'Y':
			{
				nodeStack.pushBack( currentNode );
				currentNode = createNewNode( rootNode, currentNode, string + 2, Node::NODE_TYPE_TIMER, reuseNodesIfPossible );
				currentNode->m_flags.orWith( Node::FLAGS_TIME_IS_NOT_ABSOLUTE );
				current += sizeof(hkMonitorStream::Command);
				break;
			}
			case 'W':
			{
				const hkMonitorStream::MultiTimerCommand* com = reinterpret_cast<const hkMonitorStream::MultiTimerCommand*>( current );
				currentNode->setTimers( frameInfo, *com );
				currentNode = nodeStack.back();
				nodeStack.popBack();
				current += sizeof(hkMonitorStream::MultiTimerCommand);
				break;
			}
			case 'O':
			{
				const hkMonitorStream::TimerBeginObjectNameCommand* com = reinterpret_cast<const hkMonitorStream::TimerBeginObjectNameCommand*>( current );
				timerStack.pushBack( *com );
				nodeStack.pushBack( currentNode );
				currentNode = createNewNode( rootNode, currentNode, com->m_objectName, Node::NODE_TYPE_TIMER, reuseNodesIfPossible );
				debugMismatchCheckerTimerStack.pushBack( *com );
				current += sizeof(hkMonitorStream::TimerBeginObjectNameCommand);
				break;
			}
			case 'L':
			{
				const hkMonitorStream::TimerBeginListCommand* com = reinterpret_cast<const hkMonitorStream::TimerBeginListCommand*>( current );
				timerStack.pushBack( *com );
				debugMismatchCheckerTimerStack.pushBack( *com );
				nodeStack.pushBack( currentNode );
				currentNode = createNewNode( rootNode, currentNode, string + 2, Node::NODE_TYPE_TIMER, reuseNodesIfPossible );

				hkMonitorStream::TimerCommand com2 = *com;
				com2.m_commandAndMonitor = com->m_nameOfFirstSplit;
				timerStack.pushBack( com2 );
				debugMismatchCheckerTimerStack.pushBack( com2 );
				nodeStack.pushBack( currentNode );
				currentNode = createNewNode( rootNode, currentNode, com2.m_commandAndMonitor + 2, Node::NODE_TYPE_TIMER, reuseNodesIfPossible );
				current += sizeof(hkMonitorStream::TimerBeginListCommand);
				break;
			}
			case 'S':
			{
				if ( timerStack.getSize() == 0 )
				{
					return rootNode;
				}
				const hkMonitorStream::TimerCommand* com = reinterpret_cast<const hkMonitorStream::TimerCommand*>( current );
				hkMonitorStream::TimerCommand& start = timerStack.back();
				currentNode->setTimers( frameInfo, start, *com );
				currentNode = createNewNode( rootNode, currentNode->m_parent, string + 2, Node::NODE_TYPE_TIMER, reuseNodesIfPossible );
				start = *com;
				current += sizeof(hkMonitorStream::TimerCommand);
				break;
			}
			case 'l':
			{
				if ( timerStack.getSize() <= 1 )
				{
					return rootNode;
				}
				const hkMonitorStream::TimerCommand& com2 = timerStack.back();
				if ( com2.m_commandAndMonitor[0] != 'S' )
				{
					return rootNode;
				}
				const hkMonitorStream::TimerCommand* com = reinterpret_cast<const hkMonitorStream::TimerCommand*>( current );

				currentNode->setTimers( frameInfo, com2, *com );
				currentNode = nodeStack.back();
				nodeStack.popBack();
				timerStack.popBack();
				debugMismatchCheckerTimerStack.setSize( debugMismatchCheckerTimerStack.getSize() - 1 );

				currentNode->setTimers( frameInfo, timerStack.back(), *com );
				currentNode = nodeStack.back();
				nodeStack.popBack();
				timerStack.popBack();
				debugMismatchCheckerTimerStack.setSize( debugMismatchCheckerTimerStack.getSize() - 1 );

				current += sizeof(hkMonitorStream::TimerCommand);
				break;
			}
			case 'M':
			{
				const hkMonitorStream::AddValueCommand* com = reinterpret_cast<const hkMonitorStream::AddValueCommand*>( current );
				Node* node = createNewNode( rootNode, currentNode, string + 2, Node::NODE_TYPE_SINGLE, reuseNodesIfPossible );
				node->m_value[0] += com->m_value;
				node->m_count[0] += 1;
				current += sizeof(hkMonitorStream::AddValueCommand);
				break;
			}
			case 'P':
			{
				nodeStack.pushBack( currentNode );
				currentNode = createNewNode( rootNode, currentNode, string + 2, Node::NODE_TYPE_DIRECTORY, reuseNodesIfPossible );
				current += sizeof(hkMonitorStream::Command);
				break;
			}
			case 'p':
			{
				if ( nodeStack.getSize() == 0 )
				{
					return rootNode;
				}
				currentNode = nodeStack.back();
				nodeStack.popBack();
				current += sizeof(hkMonitorStream::Command);
				break;
			}
			case 'N':
			{
				current += sizeof(hkMonitorStream::Command);
				break;
			}
			case 'm':
			{
				current += sizeof(hkMonitorStream::MemoryCommand);
				break;
			}
			case 'F':
			{
				break;
			}
			default:
			{
				return rootNode;
			}
		}
	}
	return rootNode;
}
}   // namespace ns_hkMonitorStreamAnalyzer_makeStatisticsTreeForSingleFrame

// @f4 0x141aa0730  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:1201
namespace ns_hkMonitorStreamAnalyzer_showCombinedThreadSummaryForSingleFrame {
// src: PC_PDB_2019 0x141aa0730


struct hkMemoryAllocatorVTable
{
    void* m_slots[8];
};

struct hkMemoryAllocatorObject
{
    hkMemoryAllocatorVTable* m_vtable;
};

extern hkMemoryAllocatorObject hkContainerHeapAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacity;

    hkArray() : m_data(0), m_size(0), m_capacity(0x80000000) {}
    ~hkArray()
    {
        m_size = 0;
        if (m_capacity >= 0)
        {
            typedef void (__fastcall* FreeBlock)(void*, void*, int);
            FreeBlock freeBlock = (FreeBlock)((void**)hkContainerHeapAllocator_s_alloc.m_vtable)[4];
            freeBlock(&hkContainerHeapAllocator_s_alloc, m_data, m_capacity & 0x3fffffff);
        }
    }
};

class hkStreamWriter;
class hkOstream
{
public:
    virtual ~hkOstream();
    hkOstream(hkArray<char, hkContainerHeapAllocator>& buffer);
    hkOstream& operator<<(char c);
    hkOstream& operator<<(const char* s);
    void printf(const char* fmt, ...);

    unsigned __int64 m_refCount;
    hkStreamWriter* m_writer;
};

class hkMonitorStreamAnalyzer
{
public:
    struct Node
    {
        float m_value[12];
        unsigned int m_count[12];
        hkArray<Node*, hkContainerHeapAllocator> m_children;
        double m_absoluteStartTime;
        Node* m_parent;
        const char* m_name;
        unsigned int m_userFlags;
        unsigned int m_totalCallCountForChildren;
        unsigned short m_type;
        unsigned short m_flags;
    };

    struct CombinedThreadSummaryOptions
    {
        int m_indentationToFirstTimerValue;
        int m_timerColumnWidth;
        int m_tabSpacingForTimerNames;
        int m_tabSpacingForTimerValues;
        bool m_displayPartialTree;
        unsigned char m_pad[7];
        Node* m_activeNode;
        char m_rightArrowChar;
        char m_downArrowChar;
        bool m_useTabsNotSpacesForColumns;
        bool m_showUnaccountedForTimes;
    };

    static int findMaxTimerNameIndent(Node* node, int start, int tabSpacing, bool displayPartialTree);
    static void showCombinedThreadSummaryRec(hkOstream& os, Node* node, int first, int numThreads, int numSpus, const CombinedThreadSummaryOptions& options);

    static void showCombinedThreadSummaryForSingleFrame(Node* node, int numThreads, int numSpus, hkOstream& os, CombinedThreadSummaryOptions& options);
};

// src: PC_PDB_2019 0x141aa0730
void hkMonitorStreamAnalyzer::showCombinedThreadSummaryForSingleFrame(Node* node, int numThreads, int numSpus, hkOstream& os, CombinedThreadSummaryOptions& options)
{
    options.m_indentationToFirstTimerValue = findMaxTimerNameIndent(node, 0, options.m_tabSpacingForTimerNames, options.m_displayPartialTree);

    hkArray<char, hkContainerHeapAllocator> textLine;
    hkOstream lineOs(textLine);
    lineOs.printf("Timer Name");

    if (numThreads > 1 || numSpus > 0)
    {
        for (int i = 0; i < numThreads; ++i)
        {
            if (options.m_useTabsNotSpacesForColumns)
            {
                lineOs << '\t';
            }
            else
            {
                int spaces = options.m_timerColumnWidth * i - textLine.m_size + options.m_indentationToFirstTimerValue;
                if (spaces > 0)
                {
                    unsigned __int64 k = (unsigned int)spaces;
                    do
                    {
                        lineOs << ' ';
                    } while (--k != 0);
                }
            }
            lineOs.printf("Thread %d", i);
        }

        for (int i = 0; i < numSpus; ++i)
        {
            if (options.m_useTabsNotSpacesForColumns)
            {
                lineOs << '\t';
            }
            else
            {
                int spaces = (i + numThreads) * options.m_timerColumnWidth - textLine.m_size + options.m_indentationToFirstTimerValue;
                if (spaces > 0)
                {
                    unsigned __int64 k = (unsigned int)spaces;
                    do
                    {
                        lineOs << ' ';
                    } while (--k != 0);
                }
            }
            lineOs.printf("Spu %d", i);
        }
    }

    os << textLine.m_data;
    os.printf("\n\n");

    showCombinedThreadSummaryRec(os, node, 0, numThreads, numSpus, options);
}
}   // namespace ns_hkMonitorStreamAnalyzer_showCombinedThreadSummaryForSingleFrame

// @f4 0x141aa0940  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:44
namespace ns_hkMonitorStreamAnalyzer_Node_ctor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
class hkMonitorStreamAnalyzer {
public:
    struct Node {
        enum NodeType { NODE_TYPE_TIMER, NODE_TYPE_DIRECTORY, NODE_TYPE_SINGLE };
        enum { NUM_VALUES = 12 };
        Node(Node* parent, const char* name, NodeType type);
        float m_value[NUM_VALUES];                                // 00
        unsigned m_count[NUM_VALUES];                             // 30
        hkArray<Node*, hkContainerHeapAllocator> m_children;      // 60
        uint64_t m_absoluteStartTime;                             // 70
        Node* m_parent;                                           // 78
        const char* m_name;                                       // 80
        unsigned m_userFlags;                                     // 88
        unsigned m_threadData;                                    // 8c (not set by this ctor)
        uint16_t m_type;                                          // 90
        uint16_t m_threadId;                                      // 92
    };
};

// src: PC_PDB_2019 0x141aa0940
hkMonitorStreamAnalyzer::Node::Node(Node* parent, const char* name, NodeType type)
    : m_parent(parent), m_name(name), m_userFlags(0), m_type(static_cast<uint16_t>(type)) {
    if (parent)
        parent->m_children.pushBack(this);
    for (int i = 0; i < NUM_VALUES; i++) {
        m_value[i] = 0;
        m_count[i] = 0;
    }
    m_absoluteStartTime = 0;
    m_threadId = 0;
}
}   // namespace ns_hkMonitorStreamAnalyzer_Node_ctor

// @f4 0x141aa0c80  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:58
namespace ns_hkMonitorStreamAnalyzer_Node_dtor {
struct Node {
    char pad[0x60];
    hkArray<Node*> m_children;
    char pad2[0x98 - 0x70];

    static void operator delete(void* p) {
        if (p) {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Node));
        }
    }

    ~Node();
};

Node::~Node() {
    for (int i = 0; i < m_children.getSize(); ++i) {
        delete m_children[i];
    }
}
}   // namespace ns_hkMonitorStreamAnalyzer_Node_dtor

// @f4 0x141aa0ea0  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:773
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkMonitorStreamAnalyzer_showCombinedThreadSummaryRec {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkMonitorStreamAnalyzer::showCombinedThreadSummaryRec (0x141aa0ea0, 751 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?showCombinedThreadSummaryRec@hkMonitorStreamAnalyzer@@SAXAEAVhkOstream@@PEAUNode@1@HHHAEBUCombinedThreadSummaryOptions@1@@Z
// signature:  public: static void __cdecl hkMonitorStreamAnalyzer::showCombinedThreadSummaryRec(class hkOstream &,struct hkMonitorStreamAnalyzer::Node *,int,int,int,struct hkMonitorStreamAnalyzer::CombinedThreadSummaryOptions const &)
// params:     hkOstream & os, hkMonitorStreamAnalyzer::Node * node, int recursionDepth, int numThreads, int numSpus, hkMonitorStreamAnalyzer::CombinedThreadSummaryOptions const & options
// locals:     textLine, lineOs  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x14174cd20 hkOstream::hkOstream
// callee:     0x14174d000 hkOstream::operator<<
// callee:     0x14174d710 hkOstream::printf
// callee:     0x14174d030 hkOstream::operator<<
// callee:     0x14174ceb0 hkOstream::~hkOstream
//   note:     hkOstream::hkOstream is a member of the shared hkOstream: public: __cdecl hkOstream::hkOstream(class hkArray<char,struct hkContainerHeapAllocator> &)
//   note:     hkOstream::operator<< (??6hkOstream@@QEAAAEAV0@D@Z): compiler-generated or unparsed; call it by that name
//   note:     hkOstream::printf is a member of the shared hkOstream: public: void __cdecl hkOstream::printf(char const *,...)
//   note:     hkOstream::operator<< (??6hkOstream@@QEAAAEAV0@PEBD@Z): compiler-generated or unparsed; call it by that name
//   note:     hkOstream::~hkOstream is a member of the shared hkOstream: public: virtual __cdecl hkOstream::~hkOstream(void)
// vcalls:     through vtable slots +0x20 (slot 4)
// lines:      46 statement groups from the dev PDB line table (1.10.155 rva 0x1aa0e90, relocations only)
//   +0x00..+0x19 hkmonitorstreamanalyzer.cpp:773  9 ins
//   +0x1a..+0x1b hkmonitorstreamanalyzer.cpp:774  1 ins
//   +0x1c..+0x1e hkmonitorstreamanalyzer.cpp:773  1 ins
//   +0x1f..+0x22 hkmonitorstreamanalyzer.cpp:775  1 ins
//   +0x23..+0x26 hkmonitorstreamanalyzer.cpp:774  1 ins
//   +0x27..+0x2d hkmonitorstreamanalyzer.cpp:775  2 ins
//   +0x2e..+0x39 hkmonitorstreamanalyzer.cpp:774  2 ins
//   +0x3a..+0x3e hkmonitorstreamanalyzer.cpp:775  1 ins  calls ??0hkOstream@@QEAA@AEAV?$hkArray@DUhkContainerHeapAllocator@
//   +0x3f..+0x4d hkmonitorstreamanalyzer.cpp:777  2 ins
//   +0x4e..+0x61 hkmonitorstreamanalyzer.cpp:779  4 ins
//   +0x62..+0x67 hkmonitorstreamanalyzer.cpp:784  2 ins
//   +0x68..+0x7f hkmonitorstreamanalyzer.cpp:786  7 ins  calls ??6hkOstream@@QEAAAEAV0@D@Z
//   +0x80..+0x88 hkmonitorstreamanalyzer.cpp:789  3 ins
//   +0x89..+0x8c hkmonitorstreamanalyzer.cpp:790  2 ins
//   +0x8d..+0x8f hkmonitorstreamanalyzer.cpp:789  2 ins
//   +0x90..+0xa0 hkmonitorstreamanalyzer.cpp:790  4 ins  calls ??6hkOstream@@QEAAAEAV0@D@Z
//   +0xa1..+0xa6 hkmonitorstreamanalyzer.cpp:794  2 ins
//   +0xa7..+0xac hkmonitorstreamanalyzer.cpp:796  2 ins
//   +0xad..+0xbf hkmonitorstreamanalyzer.cpp:798  5 ins
//   +0xc0..+0xc1 hkmonitorstreamanalyzer.cpp:800  1 ins
//   +0xc2..+0xcd hkmonitorstreamanalyzer.cpp:802  3 ins  calls ??6hkOstream@@QEAAAEAV0@D@Z
//   +0xce..+0xd0 hkmonitorstreamanalyzer.cpp:809  1 ins
//   +0xd1..+0xff hkmonitorstreamanalyzer.cpp:884  13 ins
//   +0x100..+0x109 hkmonitorstreamanalyzer.cpp:811  3 ins
//   +0x10a..+0x10e hkmonitorstreamanalyzer.cpp:884  2 ins
//   +0x10f..+0x113 hkmonitorstreamanalyzer.cpp:809  2 ins
//   +0x114..+0x118 hkmonitorstreamanalyzer.cpp:811  1 ins
//   +0x119..+0x125 hkmonitorstreamanalyzer.cpp:884  4 ins
//   +0x126..+0x12f hkmonitorstreamanalyzer.cpp:815  2 ins
//   +0x130..+0x144 hkmonitorstreamanalyzer.cpp:819  6 ins
//   +0x145..+0x15c hkmonitorstreamanalyzer.cpp:856  4 ins  calls ?printf@hkOstream@@QEAAXPEBDZZ
//   +0x15d..+0x170 hkmonitorstreamanalyzer.cpp:861  5 ins
//   +0x171..+0x176 hkmonitorstreamanalyzer.cpp:864  2 ins
//   +0x177..+0x182 hkmonitorstreamanalyzer.cpp:866  3 ins  calls ??6hkOstream@@QEAAAEAV0@D@Z
//   +0x183..+0x184 hkmonitorstreamanalyzer.cpp:868  1 ins
//   +0x185..+0x1a1 hkmonitorstreamanalyzer.cpp:870  9 ins
//   +0x1a2..+0x1a5 hkmonitorstreamanalyzer.cpp:871  2 ins
//   +0x1a6..+0x1af hkmonitorstreamanalyzer.cpp:870  2 ins
//   +0x1b0..+0x1cb hkmonitorstreamanalyzer.cpp:871  7 ins  calls ??6hkOstream@@QEAAAEAV0@D@Z
//   +0x1cc..+0x205 hkmonitorstreamanalyzer.cpp:874  12 ins  calls ?printf@hkOstream@@QEAAXPEBDZZ
//   +0x206..+0x217 hkmonitorstreamanalyzer.cpp:878  3 ins  calls ??6hkOstream@@QEAAAEAV0@PEBD@Z
//   +0x218..+0x235 hkmonitorstreamanalyzer.cpp:879  5 ins  calls ??6hkOstream@@QEAAAEAV0@D@Z
//   +0x236..+0x244 hkmonitorstreamanalyzer.cpp:882  4 ins
//   +0x245..+0x25f hkmonitorstreamanalyzer.cpp:884  8 ins
//   +0x260..+0x2a5 hkmonitorstreamanalyzer.cpp:886  14 ins
//   +0x2a6..+0x2ee hkmonitorstreamanalyzer.cpp:889  17 ins  calls ??1hkOstream@@UEAA@XZ, qword ptr [rax + 0x20]
//   statement order: 773 774 773 775 774 775 774 775 777 779 784 786 789 790 789 790 794 796 798 800 802 809 884 811 884 809 811 884 815 819 856 861 864 866 868 870 871 870 871 874 878 879 882 884 886 889
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkMonitorStreamAnalyzer.obj  (module hkMonitorStreamAnalyzer.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuCommon/Base/hkBase.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:175
// types:      4 defined here, 0 forward-declared, 3 enums
// enums:      hkMonitorStreamAnalyzer::Node::NodeFlags, hkMonitorStreamAnalyzer::Node::NodeType, hkMonitorStreamFrameInfo::AbsoluteTimeCounter (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkMonitorStreamAnalyzer;
struct hkMonitorStreamFrameInfo;
// havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:175  (size 0x30)
class hkMonitorStreamAnalyzer
{
public:
    struct CombinedThreadSummaryOptions;
    struct Node;
    // havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:373  (size 0x98)
    struct Node
    {
        enum NodeFlags {};   // enumerators are not in the PDB facts
        enum NodeType { NODE_TYPE_TIMER, NODE_TYPE_DIRECTORY, NODE_TYPE_SINGLE };   // src: Havok 2014 SDK hkMonitorStreamAnalyzer.h:375-380
        float valuesSum() const { float s = 0; for (int i = 0; i < 12; ++i) s += m_value[i]; return s; }   // src: Havok 2014 SDK hkMonitorStreamAnalyzer.h:412
        float m_value[12];   // 0x0
        unsigned int m_count[12];   // 0x30
        hkArray<hkMonitorStreamAnalyzer::Node *,hkContainerHeapAllocator> m_children;   // 0x60
        double m_absoluteStartTime;   // 0x70
        hkMonitorStreamAnalyzer::Node* m_parent;   // 0x78
        const char* m_name;   // 0x80
        unsigned int m_userFlags;   // 0x88
        unsigned int m_totalCallCountForChildren;   // 0x8c
        hkEnum<hkMonitorStreamAnalyzer::Node::NodeType,unsigned short> m_type;   // 0x90
        hkFlags<hkMonitorStreamAnalyzer::Node::NodeFlags,unsigned short> m_flags;   // 0x92
    };
    // havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:314  (size 0x28)
    struct CombinedThreadSummaryOptions
    {
        int m_indentationToFirstTimerValue;   // 0x0
        int m_timerColumnWidth;   // 0x4
        int m_tabSpacingForTimerNames;   // 0x8
        int m_tabSpacingForTimerValues;   // 0xc
        bool m_displayPartialTree;   // 0x10
        hkMonitorStreamAnalyzer::Node* m_activeNode;   // 0x18
        char m_rightArrowChar;   // 0x20
        char m_downArrowChar;   // 0x21
        bool m_useTabsNotSpacesForColumns;   // 0x22
        bool m_showUnaccountedForTimes;   // 0x23
    };
    static void showCombinedThreadSummaryRec(hkOstream & os, hkMonitorStreamAnalyzer::Node * node, int recursionDepth, int numThreads, int numSpus, hkMonitorStreamAnalyzer::CombinedThreadSummaryOptions const & options);   // the target
    hkArray<hkArray<hkMonitorStreamFrameInfo,hkContainerHeapAllocator>,hkContainerHeapAllocator> m_frameInfos;   // 0x0
    hkArray<char,hkContainerDebugAllocator> m_data;   // 0x10
    int m_numThreads;   // 0x20
    int m_numSpus;   // 0x24
    const char* m_nodeIdForFrameOverview;   // 0x28
};
// havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:55  (size 0x28)
struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter {};   // enumerators are not in the PDB facts
    hkStringPtr m_heading;   // 0x0
    int m_indexOfTimer0;   // 0x8
    int m_indexOfTimer1;   // 0xc
    hkEnum<hkMonitorStreamFrameInfo::AbsoluteTimeCounter,unsigned int> m_absoluteTimeCounter;   // 0x10
    float m_timerFactor0;   // 0x14
    float m_timerFactor1;   // 0x18
    int m_threadId;   // 0x1c
    int m_frameStreamStart;   // 0x20
    int m_frameStreamEnd;   // 0x24
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkMonitorStreamAnalyzer hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 48 ? 1 : -1];
typedef char hkl_off0_m_frameInfos[offsetof(hkl_t0, m_frameInfos) == 0 ? 1 : -1];
typedef char hkl_off0_m_data[offsetof(hkl_t0, m_data) == 16 ? 1 : -1];
typedef char hkl_off0_m_numThreads[offsetof(hkl_t0, m_numThreads) == 32 ? 1 : -1];
typedef char hkl_off0_m_numSpus[offsetof(hkl_t0, m_numSpus) == 36 ? 1 : -1];
typedef char hkl_off0_m_nodeIdForFrameOverview[offsetof(hkl_t0, m_nodeIdForFrameOverview) == 40 ? 1 : -1];
typedef hkMonitorStreamFrameInfo hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 40 ? 1 : -1];
typedef char hkl_off1_m_heading[offsetof(hkl_t1, m_heading) == 0 ? 1 : -1];
typedef char hkl_off1_m_indexOfTimer0[offsetof(hkl_t1, m_indexOfTimer0) == 8 ? 1 : -1];
typedef char hkl_off1_m_indexOfTimer1[offsetof(hkl_t1, m_indexOfTimer1) == 12 ? 1 : -1];
typedef char hkl_off1_m_absoluteTimeCounter[offsetof(hkl_t1, m_absoluteTimeCounter) == 16 ? 1 : -1];
typedef char hkl_off1_m_timerFactor0[offsetof(hkl_t1, m_timerFactor0) == 20 ? 1 : -1];
typedef char hkl_off1_m_timerFactor1[offsetof(hkl_t1, m_timerFactor1) == 24 ? 1 : -1];
typedef char hkl_off1_m_threadId[offsetof(hkl_t1, m_threadId) == 28 ? 1 : -1];
typedef char hkl_off1_m_frameStreamStart[offsetof(hkl_t1, m_frameStreamStart) == 32 ? 1 : -1];
typedef char hkl_off1_m_frameStreamEnd[offsetof(hkl_t1, m_frameStreamEnd) == 36 ? 1 : -1];
typedef hkMonitorStreamAnalyzer::Node hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 152 ? 1 : -1];
typedef char hkl_off2_m_value[offsetof(hkl_t2, m_value) == 0 ? 1 : -1];
typedef char hkl_off2_m_count[offsetof(hkl_t2, m_count) == 48 ? 1 : -1];
typedef char hkl_off2_m_children[offsetof(hkl_t2, m_children) == 96 ? 1 : -1];
typedef char hkl_off2_m_absoluteStartTime[offsetof(hkl_t2, m_absoluteStartTime) == 112 ? 1 : -1];
typedef char hkl_off2_m_parent[offsetof(hkl_t2, m_parent) == 120 ? 1 : -1];
typedef char hkl_off2_m_name[offsetof(hkl_t2, m_name) == 128 ? 1 : -1];
typedef char hkl_off2_m_userFlags[offsetof(hkl_t2, m_userFlags) == 136 ? 1 : -1];
typedef char hkl_off2_m_totalCallCountForChildren[offsetof(hkl_t2, m_totalCallCountForChildren) == 140 ? 1 : -1];
typedef char hkl_off2_m_type[offsetof(hkl_t2, m_type) == 144 ? 1 : -1];
typedef char hkl_off2_m_flags[offsetof(hkl_t2, m_flags) == 146 ? 1 : -1];
typedef hkMonitorStreamAnalyzer::CombinedThreadSummaryOptions hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 40 ? 1 : -1];
typedef char hkl_off3_m_indentationToFirstTimerValue[offsetof(hkl_t3, m_indentationToFirstTimerValue) == 0 ? 1 : -1];
typedef char hkl_off3_m_timerColumnWidth[offsetof(hkl_t3, m_timerColumnWidth) == 4 ? 1 : -1];
typedef char hkl_off3_m_tabSpacingForTimerNames[offsetof(hkl_t3, m_tabSpacingForTimerNames) == 8 ? 1 : -1];
typedef char hkl_off3_m_tabSpacingForTimerValues[offsetof(hkl_t3, m_tabSpacingForTimerValues) == 12 ? 1 : -1];
typedef char hkl_off3_m_displayPartialTree[offsetof(hkl_t3, m_displayPartialTree) == 16 ? 1 : -1];
typedef char hkl_off3_m_activeNode[offsetof(hkl_t3, m_activeNode) == 24 ? 1 : -1];
typedef char hkl_off3_m_rightArrowChar[offsetof(hkl_t3, m_rightArrowChar) == 32 ? 1 : -1];
typedef char hkl_off3_m_downArrowChar[offsetof(hkl_t3, m_downArrowChar) == 33 ? 1 : -1];
typedef char hkl_off3_m_useTabsNotSpacesForColumns[offsetof(hkl_t3, m_useTabsNotSpacesForColumns) == 34 ? 1 : -1];
typedef char hkl_off3_m_showUnaccountedForTimes[offsetof(hkl_t3, m_showUnaccountedForTimes) == 35 ? 1 : -1];

// src: PDB 0x141aa0ea0 hkMonitorStreamAnalyzer::showCombinedThreadSummaryRec (hkMonitorStreamAnalyzer.cpp line map); 2014 SDK hkMonitorStreamAnalyzer.h:314-346 (CombinedThreadSummaryOptions)
void hkMonitorStreamAnalyzer_showCombinedThreadSummaryRec(hkOstream& os, hkMonitorStreamAnalyzer::Node* node, int recursionDepth, int numThreads, int numSpus, const hkMonitorStreamAnalyzer::CombinedThreadSummaryOptions& options)
{
    hkArray<char, hkContainerHeapAllocator> textLine;
    hkOstream lineOs(textLine);

    int numFields = numThreads + numSpus;

    if (recursionDepth != 0)
    {
        {
            if (options.m_displayPartialTree)
            {
                lineOs << char((options.m_activeNode == node) ? options.m_rightArrowChar : ' ');
            }

            int extraSpacing = options.m_tabSpacingForTimerNames * (recursionDepth - 1);
            for (int i = 0; i < extraSpacing; ++i) lineOs << ' ';
        }

        if (options.m_displayPartialTree)
        {
            if (node->m_children.getSize() > 0)
            {
                lineOs << ((node->m_userFlags & 1) ? options.m_downArrowChar : options.m_rightArrowChar);
            }
            else
            {
                lineOs << ' ';
            }
        }

        int count = 0;
        {
            for (int i = 0; i < numFields; ++i)
            {
                count += node->m_count[i];
            }
        }

        if (options.m_showUnaccountedForTimes && node->m_type == hkMonitorStreamAnalyzer::Node::NODE_TYPE_TIMER)
        {
            float nodeSum = node->valuesSum();
            float childrenSum = 0;
            for (int i = 0; i < node->m_children.getSize(); ++i)
            {
                if (node->m_children[i]->m_type == hkMonitorStreamAnalyzer::Node::NODE_TYPE_TIMER)
                {
                    childrenSum += node->m_children[i]->valuesSum();
                }
            }
            int unaccountedFor = 0;
            if (count && childrenSum > 0.0f)
            {
                float leftOver = nodeSum - childrenSum;
                unaccountedFor = (int)((leftOver / nodeSum) * 100.0f + 0.5f);
            }

            if (0 && (unaccountedFor >= 1))
            {
                lineOs.printf("%s (%i,~%d%%) ", node->m_name, count, unaccountedFor);
            }
            else
            {
                lineOs.printf("%s (%i) ", node->m_name, count);
            }
        }
        else
        {
            lineOs.printf("%s (%i) ", node->m_name, count);
        }

        for (int i = 0; i < numFields; ++i)
        {
            if (options.m_useTabsNotSpacesForColumns)
            {
                lineOs << '\t';
            }
            else
            {
                int extraSpacing = options.m_indentationToFirstTimerValue + options.m_timerColumnWidth * i + options.m_tabSpacingForTimerValues * (recursionDepth - 1) - textLine.getSize();
                for (int j = 0; j < extraSpacing; ++j) lineOs << ' ';
            }

            lineOs.printf("%-6.3f (%i)", node->m_value[i], node->m_count[i]);
        }

        os << textLine.begin();
        os << '\n';
    }

    if (!options.m_displayPartialTree || (node->m_userFlags & 1))
    {
        for (int i = 0; i < node->m_children.getSize(); ++i)
        {
            hkMonitorStreamAnalyzer_showCombinedThreadSummaryRec(os, node->m_children[i], recursionDepth + 1, numThreads, numSpus, options);
        }
    }
}

}   // namespace ns_hkMonitorStreamAnalyzer_showCombinedThreadSummaryRec
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141aa11a0  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:1142
namespace ns_hkMonitorStreamAnalyzer_makeStatisticsTreeForMultipleFrames {
// Building the statistics tree over every captured frame of one thread: a root directory node gets one child tree
// per frame, each built from that frame's slice of the monitor stream.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

struct hkMonitorStreamFrameInfo
{
    hkStringPtr m_heading;
    int m_indexOfTimer0;
    int m_indexOfTimer1;
    int m_absoluteTimeCounter;
    float m_timerFactor0;
    float m_timerFactor1;
    int m_threadId;
    int m_frameStreamStart;
    int m_frameStreamEnd;
};

// The memory router's thread-local slot (hkMemoryRouter::s_memoryRouter) is not in the symbol map; read the router
// through its TLS index placeholder, as the shared havok_base.h does.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMonitorStreamAnalyzer
{
public:
    struct Node
    {
        enum NodeType
        {
            NODE_TYPE_TIMER,
            NODE_TYPE_DIRECTORY,
            NODE_TYPE_SINGLE
        };

        // The class allocator (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), reading the router through the TLS placeholder.
        void* operator new(hk_size_t)
        {
            return static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap().blockAlloc(sizeof(Node));
        }
        void operator delete(void* p)
        {
            static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap().blockFree(p, sizeof(Node));
        }

        Node(Node* parent, const char* name, NodeType type);

        hkReal m_value[12];
        hkUint32 m_count[12];
        hkArray<Node*, ContainerHeap> m_children;
        double m_absoluteStartTime;
        Node* m_parent;
        const char* m_name;
        hkUint32 m_userFlags;
        hkUint32 m_totalCallCountForChildren;
        hkUint16 m_type;
        hkUint16 m_flags;
    };

    static Node* makeStatisticsTreeForSingleFrame(const char* frameStart, const char* frameEnd,
                                                  const hkMonitorStreamFrameInfo& frameInfo, const char* rootNodeName,
                                                  bool reuseNodesIfPossible);
    Node* makeStatisticsTreeForMultipleFrames(int threadId, hkBool reuseNodesIfPossible);

    hkArray<hkArray<hkMonitorStreamFrameInfo, ContainerHeap>, ContainerHeap> m_frameInfos;
    hkArray<char, ContainerHeap> m_data;
    int m_numThreads;
    int m_numSpus;
    const char* m_nodeIdForFrameOverview;
};

// src: PC_PDB_2019 0x141aa11a0
hkMonitorStreamAnalyzer::Node* hkMonitorStreamAnalyzer::makeStatisticsTreeForMultipleFrames(int threadId, hkBool reuseNodesIfPossible)
{
    Node* rootNode = new Node(0, "/", Node::NODE_TYPE_DIRECTORY);
    rootNode->m_children.setSize(m_frameInfos[threadId].getSize());
    for (int i = 0; i < m_frameInfos[threadId].getSize(); i++)
    {
        const hkMonitorStreamFrameInfo& info = m_frameInfos[threadId][i];
        const char* frameStart = m_data.begin() + info.m_frameStreamStart;
        const char* frameEnd = m_data.begin() + info.m_frameStreamEnd;
        rootNode->m_children[i] = makeStatisticsTreeForSingleFrame(frameStart, frameEnd, info, info.m_heading.cString(), reuseNodesIfPossible);
    }
    return rootNode;
}
}   // namespace ns_hkMonitorStreamAnalyzer_makeStatisticsTreeForMultipleFrames

// @f4 0x141aa2690  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:3049
namespace ns_hkMonitorStreamAnalyzer_reverseLookupNodeAtTgaSample {
// src: PC_PDB_2019 0x141aa2690
// static hkMonitorStreamAnalyzer::Node* hkMonitorStreamAnalyzer::reverseLookupNodeAtTgaSample(int x, int y, ...)
// (Havok/Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.cpp): finds the timer node drawn at a
// pixel of the timer graph image.

struct hkMonitorStreamFrameInfo;
struct hkMonitorStreamColorTable;
struct hkContainerDebugAllocator;

// src: PC_PDB_2019 (hkMonitorStreamAnalyzer, 0x30 bytes)
class hkMonitorStreamAnalyzer
{
public:
    // src: PC_PDB_2019 (hkMonitorStreamAnalyzer::Node, 0x98 bytes)
    struct Node
    {
        float m_value[12];                                          // 00
        unsigned int m_count[12];                                   // 30
        hkArray<Node*, hkContainerHeapAllocator> m_children;        // 60
        double m_absoluteStartTime;                                 // 70
        Node* m_parent;                                             // 78
        const char* m_name;                                         // 80
        unsigned int m_userFlags;                                   // 88
        unsigned int m_totalCallCountForChildren;                   // 8c
        unsigned short m_type;                                      // 90
        unsigned short m_flags;                                     // 92
    };

    // src: PC_PDB_2019 (hkMonitorStreamAnalyzer::ThreadDrawInput, 0x30 bytes)
    struct ThreadDrawInput
    {
        int m_frameStart;                               // 00
        int m_numFrames;                                // 04
        int m_heightPerThread;                          // 08
        int m_gapBetweenThreads;                        // 0c
        int m_gapBetweenFrames;                         // 10
        int m_outputPixelWidth;                         // 14
        float m_limitFrameTime;                         // 18
        float m_limitStartTime;                         // 1c
        hkBool m_warnAboutMissingTimers;                // 20
        hkMonitorStreamColorTable* m_colorTable;        // 28
    };

    static void getTimerLimits(const hkArrayBase<Node*>& nodeList, const ThreadDrawInput& input,
                               hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>,
                                       hkContainerHeapAllocator>& frameInfos,
                               float& maxFrameTime, hkArray<float, hkContainerHeapAllocator>& frameTimes);

    static Node* reverseLookupNodeAtTgaSample(int x, int y, const hkArrayBase<Node*>& nodeList,
                                              const ThreadDrawInput& input,
                                              hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>,
                                                      hkContainerHeapAllocator>& frameInfos);

    hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator> m_frameInfos;
    hkArray<char, hkContainerDebugAllocator> m_data;
    int m_numThreads;
    int m_numSpus;
    const char* m_nodeIdForFrameOverview;
};

// getNodeSampledAtTick (file-local in hkMonitorStreamAnalyzer.cpp)
hkMonitorStreamAnalyzer::Node* getNodeSampledAtTick(hkMonitorStreamFrameInfo* frameInfos, int frameIndex, int pixelX,
                                             hkArray<hkMonitorStreamAnalyzer::Node*, hkContainerHeapAllocator>& nodes,
                                             int pixelWidth, float maxFrameTime, float frameTime);

hkMonitorStreamAnalyzer::Node* hkMonitorStreamAnalyzer::reverseLookupNodeAtTgaSample(
    int x, int y, const hkArrayBase<Node*>& nodeList, const ThreadDrawInput& input,
    hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator>& frameInfos)
{
    int numThreads = nodeList.getSize();
    int numFrames = input.m_numFrames;
    if (numThreads < 1)
        return 0;

    int frameGap = numFrames > 1 ? 32 : 0;
    if (x < frameGap || x >= input.m_outputPixelWidth)
        return 0;
    int pixelWidth = input.m_outputPixelWidth - frameGap;

    int threadHeight = input.m_heightPerThread + input.m_gapBetweenThreads;
    int frameHeight = threadHeight * numThreads + input.m_gapBetweenFrames;
    int totalHeight = frameHeight * numFrames;
    if (y < 0 || y >= totalHeight)
        return 0;

    int flippedY = totalHeight - y - 1;
    int frameIndex = flippedY / frameHeight;
    int threadIndex = (flippedY % frameHeight) / threadHeight;

    float maxFrameTime = -1.0f;
    hkArray<float, hkContainerHeapAllocator> startTimes;
    getTimerLimits(nodeList, input, frameInfos, maxFrameTime, startTimes);

    return getNodeSampledAtTick(frameInfos[threadIndex].begin(), frameIndex, x - frameGap, nodeList[threadIndex]->m_children, pixelWidth,
                         maxFrameTime, startTimes[frameIndex]);
}
}   // namespace ns_hkMonitorStreamAnalyzer_reverseLookupNodeAtTgaSample

// @f4 0x141aa2f10  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:3108
#pragma push_macro("HK_MAX_ELF_ID")
namespace ns_hkMonitorStreamAnalyzer_gatherRawStreamTimerValues {
// hkMonitorStream.h
#define HK_MAX_ELF_ID		255

class hkMonitorStream
{
	public:
		typedef hkUint32 TimerValue;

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
			TimerValue	m_time0;
			TimerValue	m_time1;
		};

		struct MultiTimerCommand
		{
			hkMonitorStream::TimerCommand	m_timerCommand;
			hkUint32						m_callCount;
		};

		struct TimerBeginListCommand : public hkMonitorStream::TimerCommand
		{
			const char* m_nameOfFirstSplit;
		};
};

// hkMonitorStreamAnalyzer.h
struct hkMonitorStreamFrameInfo
{
	hkStringPtr m_heading;
	hkInt32 m_indexOfTimer0;
	hkInt32 m_indexOfTimer1;
	hkUint32 m_absoluteTimeCounter;
	hkReal m_timerFactor0;
	hkReal m_timerFactor1;
	int m_threadId;
	int m_frameStreamStart;
	int m_frameStreamEnd;
};

class hkMonitorStreamAnalyzer
{
	public:
		enum { NUM_VALUES = 12 };	// HK_MAX_NUM_THREADS

		struct Node
		{
			enum NodeType
			{
				NODE_TYPE_TIMER,
				NODE_TYPE_DIRECTORY,
				NODE_TYPE_SINGLE,
			};

			Node(Node* parent, const char* name, NodeType type );
			Node() {}
			Node& operator=(const Node& rhs);

			void setTimers( const hkMonitorStreamFrameInfo& frameInfo, const hkMonitorStream::TimerCommand& start, const hkMonitorStream::TimerCommand& end);
			void setTimers( const hkMonitorStreamFrameInfo& frameInfo, const hkMonitorStream::MultiTimerCommand& multiTimer);

			~Node();

			hkReal						m_value[NUM_VALUES];
			hkUint32					m_count[NUM_VALUES];
			hkArray<struct Node*>		m_children;
			double						m_absoluteStartTime;
			Node*						m_parent;
			const char*					m_name;
			hkUint32					m_userFlags;
			hkUint32					m_totalCallCountForChildren;
			hkEnum<NodeType,hkUint16>	m_type;
			hkUint16					m_flags;
		};

		static void __cdecl gatherRawStreamTimerValues( const char* frameStart, const char* frameEnd, const hkMonitorStreamFrameInfo& info,
														const char** timerNames, int numTimers, hkReal* valuesOut );
};

// hkString::memCmp (the shared map spells it as a class static; the SDK declares it in namespace hkString)
int __cdecl hkString_memCmp(const void* buf1, const void* buf2, int n);

// One requested timer: its node, the length of its name, the command that opened it and how deep inside it we are.
struct RawTimerInfo
{
	hkMonitorStreamAnalyzer::Node m_node;
	int m_nameLength;
	const hkMonitorStream::Command* m_start;
	int m_depth;
};

// Q14: the loop bounds (numTimers or timers.getSize()) and where a reference to the element is taken follow the game's code.
// src: PC_PDB_2019 0x141aa2f10
void __cdecl hkMonitorStreamAnalyzer::gatherRawStreamTimerValues( const char* frameStart, const char* frameEnd, const hkMonitorStreamFrameInfo& frameInfo,
																  const char** timerNames, int numTimers, hkReal* valuesOut )
{
	if ( numTimers <= 0 )
	{
		return;
	}

	hkArray<RawTimerInfo, hkContainerTempAllocator> timers( numTimers );
	for ( int i = 0; i < numTimers; i++ )
	{
		RawTimerInfo& t = timers[i];
		const char* name = timerNames[i];
		t.m_node = Node( 0, name, Node::NODE_TYPE_TIMER );
		t.m_nameLength = hkString::strLen( name ) + 1;
		t.m_start = 0;
		t.m_depth = 0;
	}

	const char* current = frameStart;
	while ( current < frameEnd )
	{
		const hkMonitorStream::Command* command = reinterpret_cast<const hkMonitorStream::Command*>( current );
		const char* string = command->m_commandAndMonitor;
		if ( hkUlong(string) <= HK_MAX_ELF_ID )
		{
			current += sizeof(hkUint32);
			continue;
		}

		switch ( string[0] )
		{
			case 'T':
			case 'R':
			{
				for ( int i = 0; i < numTimers; i++ )
				{
					if ( timers[i].m_start )
					{
						timers[i].m_depth++;
					}
					else if ( hkString_memCmp( string + 2, timers[i].m_node.m_name, timers[i].m_nameLength ) == 0 )
					{
						timers[i].m_start = command;
						timers[i].m_depth = 0;
					}
				}
				current += sizeof(hkMonitorStream::TimerCommand);
				break;
			}
			case 'E':
			{
				for ( int i = 0; i < timers.getSize(); i++ )
				{
					if ( timers[i].m_start )
					{
						if ( timers[i].m_depth == 0 )
						{
							timers[i].m_node.setTimers( frameInfo, *static_cast<const hkMonitorStream::TimerCommand*>( timers[i].m_start ), *static_cast<const hkMonitorStream::TimerCommand*>( command ) );
							timers[i].m_start = 0;
						}
						else
						{
							timers[i].m_depth--;
						}
					}
				}
				current += sizeof(hkMonitorStream::TimerCommand);
				break;
			}
			case 'Y':
			{
				for ( int i = 0; i < numTimers; i++ )
				{
					if ( timers[i].m_start )
					{
						timers[i].m_depth++;
					}
					else if ( hkString_memCmp( string + 2, timers[i].m_node.m_name, timers[i].m_nameLength ) == 0 )
					{
						timers[i].m_start = command;
						timers[i].m_depth = 0;
					}
				}
				current += sizeof(hkMonitorStream::Command);
				break;
			}
			case 'W':
			{
				for ( int i = 0; i < timers.getSize(); i++ )
				{
					if ( timers[i].m_start )
					{
						if ( timers[i].m_depth == 0 )
						{
							timers[i].m_node.setTimers( frameInfo, *reinterpret_cast<const hkMonitorStream::MultiTimerCommand*>( command ) );
							timers[i].m_start = 0;
						}
						else
						{
							timers[i].m_depth--;
						}
					}
				}
				current += sizeof(hkMonitorStream::MultiTimerCommand);
				break;
			}
			case 'L':
			{
				for ( int i = 0; i < numTimers; i++ )
				{
					if ( timers[i].m_start )
					{
						timers[i].m_depth += 2;
					}
					else if ( hkString_memCmp( string + 2, timers[i].m_node.m_name, timers[i].m_nameLength ) == 0 )
					{
						timers[i].m_start = command;
						timers[i].m_depth = 1;
					}
					else if ( hkString_memCmp( static_cast<const hkMonitorStream::TimerBeginListCommand*>( command )->m_nameOfFirstSplit + 2, timers[i].m_node.m_name, timers[i].m_nameLength ) == 0 )
					{
						timers[i].m_start = command;
						timers[i].m_depth = 0;
					}
				}
				current += sizeof(hkMonitorStream::TimerBeginListCommand);
				break;
			}
			case 'S':
			{
				for ( int i = 0; i < timers.getSize(); i++ )
				{
					if ( timers[i].m_start )
					{
						if ( timers[i].m_depth == 0 )
						{
							timers[i].m_node.setTimers( frameInfo, *static_cast<const hkMonitorStream::TimerCommand*>( timers[i].m_start ), *static_cast<const hkMonitorStream::TimerCommand*>( command ) );
							timers[i].m_start = 0;
						}
					}
					else if ( hkString_memCmp( string + 2, timers[i].m_node.m_name, timers[i].m_nameLength ) == 0 )
					{
						timers[i].m_start = command;
						timers[i].m_depth = 0;
					}
				}
				current += sizeof(hkMonitorStream::TimerCommand);
				break;
			}
			case 'l':
			{
				for ( int i = 0; i < timers.getSize(); i++ )
				{
					if ( timers[i].m_start )
					{
						if ( timers[i].m_depth <= 1 )
						{
							timers[i].m_node.setTimers( frameInfo, *static_cast<const hkMonitorStream::TimerCommand*>( timers[i].m_start ), *static_cast<const hkMonitorStream::TimerCommand*>( command ) );
							timers[i].m_start = 0;
						}
						timers[i].m_depth -= 2;
					}
				}
				current += sizeof(hkMonitorStream::TimerCommand);
				break;
			}
			case 'M':
			{
				const hkMonitorStream::AddValueCommand* addValue = static_cast<const hkMonitorStream::AddValueCommand*>( command );
				for ( int i = 0; i < numTimers; i++ )
				{
					if ( hkString_memCmp( string + 2, timers[i].m_node.m_name, timers[i].m_nameLength ) == 0 )
					{
						timers[i].m_node.m_type = Node::NODE_TYPE_SINGLE;
						timers[i].m_node.m_value[frameInfo.m_indexOfTimer0] = addValue->m_value;
						timers[i].m_node.m_count[frameInfo.m_indexOfTimer0]++;
					}
				}
				current += sizeof(hkMonitorStream::AddValueCommand);
				break;
			}
			case 'N':
			case 'P':
			case 'p':
			{
				current += sizeof(hkMonitorStream::Command);
				break;
			}
			case 'O':
			case 'm':
			{
				current += sizeof(hkMonitorStream::TimerBeginListCommand);
				break;
			}
		}
	}

	for ( int i = 0; i < numTimers; i++ )
	{
		valuesOut[i] = timers[i].m_node.m_value[0];
	}
}
}   // namespace ns_hkMonitorStreamAnalyzer_gatherRawStreamTimerValues
#pragma pop_macro("HK_MAX_ELF_ID")

// @f4 0x141aa3580  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:459
namespace ns_createNewNode {
class hkMonitorStreamAnalyzer
{
public:
    struct Node
    {
        enum NodeType
        {
            NODE_TYPE_TIMER,
            NODE_TYPE_TIMER_DRILL_DOWN,
            NODE_TYPE_SINGLE,
            NODE_TYPE_DIRECTORY
        };

        __forceinline void* __cdecl operator new(hk_size_t nbytes)
        {
            void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(Node));
            return obj;
        }
        __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes)
        {
            if (p) {
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Node));
            }
        }

        Node(Node* parent, const char* name, NodeType type);

        char m_pad00[0x60];
        hkArray<Node*> m_children;   // 60
        char m_pad70[0x10];
        const char* m_name;          // 80
        char m_pad88[0x10];
    };
};

// src: PC_PDB_2019 0x141aa3580
hkMonitorStreamAnalyzer::Node* createNewNode(hkMonitorStreamAnalyzer::Node* root, hkMonitorStreamAnalyzer::Node* parent,
                                             const char* name, hkMonitorStreamAnalyzer::Node::NodeType type, bool wantNodeReuse)
{
    if (name[0] == '/') {
        name++;
        parent = root;
    }

    if (wantNodeReuse) {
        for (int i = 0; parent && name && i < parent->m_children.getSize(); i++) {
            if (parent->m_children[i]->m_name && hkString::strCmp(parent->m_children[i]->m_name, name) == 0) {
                return parent->m_children[i];
            }
        }
    }

    return new hkMonitorStreamAnalyzer::Node(parent, name, type);
}
}   // namespace ns_createNewNode

// @f4 0x141aa3c40  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:1830
namespace ns_hkMakeSumRecursive {
class hkMonitorStreamAnalyzer
{
public:
    struct Node
    {
        enum NodeType;
        Node(Node* parent, const char* name, NodeType type);

        void* operator new(hk_size_t size)
        {
            return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
        }

        // Field names inferred from construction and use. Each node tracks 12 timer totals and counts.
        float values[12];
        int counts[12];
        hkArray<Node*> children;
        hkUint64 uiUnknown70; // meaning unknown
        Node* parent;
        const char* name;
        hkUint32 uiUnknown88; // meaning unknown
        hkUint32 uiUnknown8C; // meaning unknown
        hkEnum<NodeType, hkUint16> type;
    };
};

typedef hkMonitorStreamAnalyzer::Node Node;

// hkFindChildByName
extern "C" Node* hkFindChildByName(Node* parent, const char* name, bool useFirstChild);

// src: PC_PDB_2019 0x141aa3c40
void hkMakeSumRecursive(Node* sum, const Node* tree)
{
    for (int i = 0; i < tree->children.getSize(); ++i)
    {
        const Node* child = tree->children[i];
        Node* total = hkFindChildByName(sum, child->name, false);
        if (!total)
            total = new Node(sum, child->name, child->type);

        for (int j = 0; j < 12; ++j)
        {
            total->values[j] += child->values[j];
            total->counts[j] += child->counts[j];
        }
        hkMakeSumRecursive(total, child);
    }
}
}   // namespace ns_hkMakeSumRecursive

// @f4 0x141aa3f20  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:1304
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkBuildSizePerName {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x141aa3f20, hkBuildSizePerName in hkMonitorStreamAnalyzer.cpp); layout via Geiger-1 hklayout. Layout copy additions: Node() {} default ctor, Node placement new/delete, PrintByTypeInfo operator new (router debug() allocator, as the SDK class-allocator macro; __forceinline is the macro's own).
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkBuildSizePerName (0x141aa3f20, 1330 bytes). Inline this text into the source; keep the shared include.
//
// source:     Havok/Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.cpp

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0, class T1> class hkCachedHashMap;
class hkMonitorStreamAnalyzer;
struct hkMonitorStreamAnalyzerPrintByTypeInfo;
struct hkMonitorStreamFrameInfo;
// Havok/common/base/container/stringmap/hkcachedhashmap.h:14  (size 0x18)
template<> class hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
{
public:
    struct Elem;
    unsigned __int64 getWithDefault(unsigned __int64 key, unsigned __int64 def) const;   // callee 0x1417c8e30
    void insert(unsigned __int64 key, unsigned __int64 val);   // callee 0x1417c8ee0
    hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>::Elem* m_elem;   // 0x0
    int m_numElems;   // 0x8
    int m_hashMod;   // 0xc
    hkStringMapOperations m_ops;   // 0x10
};
// havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:175  (size 0x30)
class hkMonitorStreamAnalyzer
{
public:
    struct Node;
    // havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:373  (size 0x98)
    struct Node
    {
        // src: Havok 2014 SDK Common/Base/Memory/Allocator/hkMemoryAllocator.h:18-20 (HK_DECLARE_PLACEMENT_ALLOCATOR, HK_FORCE_INLINE)
        __forceinline void* operator new(hk_size_t n, void* p) { return p; }
        __forceinline void operator delete(void*, void*) { }
        enum NodeFlags {};   // enumerators are not in the PDB facts
        enum NodeType {};   // enumerators are not in the PDB facts
        Node() {}
        Node(hkMonitorStreamAnalyzer::Node * parent, char const * name, hkMonitorStreamAnalyzer::Node::NodeType type);   // callee 0x141aa0940
        float m_value[12];   // 0x0
        unsigned int m_count[12];   // 0x30
        hkArray<hkMonitorStreamAnalyzer::Node *,hkContainerHeapAllocator> m_children;   // 0x60
        double m_absoluteStartTime;   // 0x70
        hkMonitorStreamAnalyzer::Node* m_parent;   // 0x78
        const char* m_name;   // 0x80
        unsigned int m_userFlags;   // 0x88
        unsigned int m_totalCallCountForChildren;   // 0x8c
        hkEnum<hkMonitorStreamAnalyzer::Node::NodeType,unsigned short> m_type;   // 0x90
        hkFlags<hkMonitorStreamAnalyzer::Node::NodeFlags,unsigned short> m_flags;   // 0x92
    };
    hkArray<hkArray<hkMonitorStreamFrameInfo,hkContainerHeapAllocator>,hkContainerHeapAllocator> m_frameInfos;   // 0x0
    hkArray<char,hkContainerDebugAllocator> m_data;   // 0x10
    int m_numThreads;   // 0x20
    int m_numSpus;   // 0x24
    const char* m_nodeIdForFrameOverview;   // 0x28
};
// Havok/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.cpp:1287  (size 0xb8)
struct hkMonitorStreamAnalyzerPrintByTypeInfo
{
    // src: Havok 2014 SDK Common/Base/Memory/Router/hkMemoryRouter.h:195 (class allocator operator new, HK_FORCE_INLINE; debug() router as in the listing)
    __forceinline void* operator new(hk_size_t nbytes) { void* obj = hkMemoryRouter::getInstance().debug().blockAlloc(sizeof(hkMonitorStreamAnalyzerPrintByTypeInfo)); return obj; }
    hkMonitorStreamAnalyzerPrintByTypeInfo() throw();   // callee 0x141aa62f0
    hkMonitorStreamAnalyzer::Node m_this;   // 0x0
    hkArray<hkMonitorStreamAnalyzer::Node,hkContainerDebugAllocator> m_parents;   // 0x98
    hkArray<hkMonitorStreamAnalyzer::Node,hkContainerDebugAllocator> m_children;   // 0xa8
};
// havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:55  (size 0x28)
struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter {};   // enumerators are not in the PDB facts
    hkStringPtr m_heading;   // 0x0
    int m_indexOfTimer0;   // 0x8
    int m_indexOfTimer1;   // 0xc
    hkEnum<hkMonitorStreamFrameInfo::AbsoluteTimeCounter,unsigned int> m_absoluteTimeCounter;   // 0x10
    float m_timerFactor0;   // 0x14
    float m_timerFactor1;   // 0x18
    int m_threadId;   // 0x1c
    int m_frameStreamStart;   // 0x20
    int m_frameStreamEnd;   // 0x24
};
namespace hkString {
    int strCmp(char const * a, char const * b);   // callee 0x141654840
}

// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x141aa3f20)
void hkBuildSizePerName(const hkMonitorStreamAnalyzer::Node* node, hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>* mapOutP)
{
    hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>& mapOut = *mapOutP;
    const char* name = node->m_name;
    hkMonitorStreamAnalyzerPrintByTypeInfo* info = (hkMonitorStreamAnalyzerPrintByTypeInfo*)mapOut.getWithDefault((unsigned __int64)name, 0);
    if (!info) {
        info = new hkMonitorStreamAnalyzerPrintByTypeInfo();
        info->m_this.m_name = name;
        mapOut.insert((unsigned __int64)name, (unsigned __int64)info);
    }
    hkMonitorStreamAnalyzer::Node& self = info->m_this;
    for (int i = 0; i < 12; i++) {
        self.m_value[i] += node->m_value[i];
        self.m_count[i] += node->m_count[i];
    }
    for (int c = 0; c < node->m_children.getSize(); c++) {
        const hkMonitorStreamAnalyzer::Node* child = node->m_children[c];
        hkBuildSizePerName(child, &mapOut);
        const char* childName = child->m_name;
        hkMonitorStreamAnalyzer::Node* n = 0;
        int j = info->m_children.getSize() - 1;
        for (; j >= 0; j--) {
            n = &info->m_children[j];
            if (hkString::strCmp(childName, n->m_name) == 0)
                break;
        }
        if (j < 0)
            n = new (info->m_children.expandBy(1)) hkMonitorStreamAnalyzer::Node(0, childName, (hkMonitorStreamAnalyzer::Node::NodeType)0);
        for (int i = 0; i < 12; i++) {
            n->m_value[i] += child->m_value[i];
            n->m_count[i] += child->m_count[i];
        }
    }
    if (node->m_parent) {
        const char* parentName = node->m_parent->m_name;
        hkMonitorStreamAnalyzer::Node* n = 0;
        int j = info->m_parents.getSize() - 1;
        for (; j >= 0; j--) {
            n = &info->m_parents[j];
            if (hkString::strCmp(parentName, n->m_name) == 0)
                break;
        }
        if (j < 0)
            n = new (info->m_parents.expandBy(1)) hkMonitorStreamAnalyzer::Node(0, parentName, (hkMonitorStreamAnalyzer::Node::NodeType)0);
        const hkMonitorStreamAnalyzer::Node* parent = node->m_parent;
        for (int i = 0; i < 12; i++) {
            n->m_value[i] += parent->m_value[i];
            n->m_count[i] += parent->m_count[i];
        }
    }
}
}   // namespace ns_hkBuildSizePerName
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141aa4e90  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:2575
namespace ns_drawStatistics {
// src: Havok 2014.1.0 SDK, Common/Base/Types/Color/hkColor.h
struct hkColor
{
	typedef hkUint32 Argb;

	static Argb darken(Argb col, int n = 1)
	{
		Argb masklo = (((1 << n) - 1) * 0x00010101);
		Argb maskLoAndAlpha = masklo | 0xff000000;
		Argb colShifted = (col & ~maskLoAndAlpha) >> n;
		return (col & 0xff000000) | colShifted;
	}
};

extern unsigned int hkColor_WHITE; // hkColor::WHITE, src: Havok 2014.1.0 SDK, hkColor.h

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.h
struct hkMonitorStreamFrameInfo
{
	enum AbsoluteTimeCounter
	{
		ABSOLUTE_TIME_TIMER_0 = 0,
		ABSOLUTE_TIME_TIMER_1 = 1,
		ABSOLUTE_TIME_NOT_TIMED = -1
	};

	hkStringPtr m_heading;
	int m_indexOfTimer0;
	int m_indexOfTimer1;
	hkEnum<AbsoluteTimeCounter, hkUint32> m_absoluteTimeCounter;
	float m_timerFactor0;
	float m_timerFactor1;
	int m_threadId;
	int m_frameStreamStart;
	int m_frameStreamEnd;
};

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.h
struct hkMonitorStreamColorTable : public hkReferencedObject
{
	struct ColorPair
	{
		hkStringPtr m_colorName;
		hkColor::Argb m_color;
	};

	hkArray<ColorPair> m_colorPairs;
	hkUint32 m_defaultColor;
};

class hkMonitorStreamAnalyzer
{
public:
	// src: Havok 2014.1.0 SDK, Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.h
	struct Node
	{
		enum NodeType
		{
			NODE_TYPE_TIMER,
			NODE_TYPE_DIRECTORY,
			NODE_TYPE_SINGLE,
		};

		enum NodeFlags
		{
			FLAGS_REQUEST_SELF = 1 << 0,
			FLAGS_TIME_IS_NOT_ABSOLUTE = 1 << 1
		};

		float m_value[12];
		hkUint32 m_count[12];
		hkArray<Node*> m_children;
		double m_absoluteStartTime;
		Node* m_parent;
		const char* m_name;
		hkUint32 m_userFlags;
		hkUint32 m_totalCallCountForChildren;
		hkEnum<NodeType, hkUint16> m_type;
		hkFlags<NodeFlags, hkUint16> m_flags;
	};
};

typedef float hkReal;

void outputStatsForFrame(hkMonitorStreamAnalyzer::Node* root, float startTime, float timeInc, int maxFrames, hkArray<hkMonitorStreamAnalyzer::Node*, hkContainerHeapAllocator>& timerNodesAtTicks, int absoluteTimeIndex); // outputStatsForFrame

// src: PDB 1.10.155 0x141aa4e90
void drawStatistics(const hkMonitorStreamFrameInfo& info, int frameIndex, const hkArrayBase<hkMonitorStreamAnalyzer::Node*>& nodes, int* texture, int height, hkMonitorStreamColorTable& colorTable, int pixelWidth, int maxX, float frameTime, float absoluteFrameStartTimes, hkPointerMap<const char*, unsigned int, hkContainerHeapAllocator>& unknownColorMap)
{
	hkMonitorStreamAnalyzer::Node* rootNode = nodes[frameIndex];
	if (rootNode->m_children.getSize() == 0)
	{
		return;
	}

	hkPointerMap<const char*, hkColor::Argb, hkContainerHeapAllocator> colorMap;
	hkReal timeIncrement = frameTime / (hkReal)maxX;
	hkArray<hkMonitorStreamAnalyzer::Node*, hkContainerHeapAllocator> timerNodesAtTicks;
	timerNodesAtTicks.reserveExactly(maxX);

	{
		int absoluteTimeIndex = (info.m_absoluteTimeCounter == hkMonitorStreamFrameInfo::ABSOLUTE_TIME_TIMER_0) ? info.m_indexOfTimer0 : info.m_indexOfTimer1;
		outputStatsForFrame(rootNode, absoluteFrameStartTimes, timeIncrement, maxX, timerNodesAtTicks, absoluteTimeIndex);
	}

	int numSamplesThisFrame = timerNodesAtTicks.getSize();

	hkMonitorStreamAnalyzer::Node* prevNode = 0;
	hkColor::Argb prevColor = hkColor_WHITE;
	for (int j = 0; (j < numSamplesThisFrame) && (j < maxX); j++)
	{
		hkMonitorStreamAnalyzer::Node* node = timerNodesAtTicks[j];

		if (node == 0 || node->m_type != hkMonitorStreamAnalyzer::Node::NODE_TYPE_TIMER)
		{
			continue;
		}

		hkColor::Argb color;
		if (node == prevNode)
		{
			color = prevColor;
		}
		else
		{
			prevNode = node;
			color = hkColor_WHITE;

			while (node != 0)
			{
				if (node->m_flags.anyIsSet(hkMonitorStreamAnalyzer::Node::FLAGS_TIME_IS_NOT_ABSOLUTE))
				{
					node = node->m_parent;
					continue;
				}

				const char* name = node->m_name;
				if (colorMap.get(name, &color) == HK_FAILURE)
				{
					if (unknownColorMap.get(name, &color) != HK_FAILURE)
					{
						node = node->m_parent;
						continue;
					}

					bool colorFound = false;
					for (int i = 0; i < colorTable.m_colorPairs.getSize(); ++i)
					{
						if (hkString::strCasecmp(colorTable.m_colorPairs[i].m_colorName, name) == 0)
						{
							color = colorTable.m_colorPairs[i].m_color;
							colorFound = true;
							break;
						}
					}
					if (colorFound)
					{
						colorMap.insert(name, color);
						break;
					}
					else
					{
						unknownColorMap.insert(name, color);
						node = node->m_parent;
					}
				}
				else
				{
					break;
				}
			}

			prevColor = color;
			color = hkColor::darken(color, 1);
		}

		for (int k = 0; k < height; k++)
		{
			texture[k * pixelWidth + j] = color;
		}
	}
}
}   // namespace ns_drawStatistics

// @f4 0x141aa56f0  Havok/common/base/container/array/hkArrayUtil.inl:33
namespace ns_hkArrayUtil_constructWithCopy_hkMonitorStreamColorTable_ColorPair {

class hkMonitorStreamColorTable
{
public:
    struct ColorPair
    {
        hkStringPtr m_colorName;
        unsigned int m_color;
    };
};
namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class Type>
    static void destruct(Type* elements, int count, hkTrait::TraitBool<0>);

    template <class Type>
    static void constructWithCopy(Type* elements, int count, const Type& value, hkTrait::TraitBool<0>);
};


// src: PC_PDB_2019 0x141aa56f0
template <>
void hkArrayUtil::constructWithCopy<hkMonitorStreamColorTable::ColorPair>(
    hkMonitorStreamColorTable::ColorPair* elements, int count, const hkMonitorStreamColorTable::ColorPair& value, hkTrait::TraitBool<0>)
{
    for (int index = 0; index < count; ++index)
        new (elements + index) hkMonitorStreamColorTable::ColorPair(value);
}
}   // namespace ns_hkArrayUtil_constructWithCopy_hkMonitorStreamColorTable_ColorPair

// @f4 0x141aa6100  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkMonitorStreamAnalyzer_Node_ctor {
// Havok array with an initial buffer taken from the thread's stack allocator: construction takes room for
// the requested capacity from the stack allocator (none for a capacity of zero).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Takes room for n elements from the thread's stack allocator.
template <class T>
inline T* hkAllocateStack(int n)
{
    hkLifoAllocator& stack = hkMemoryRouter::getInstance().stack();
    return static_cast<T*>(stack.fastBlockAlloc((sizeof(T) * n + 127) & ~127));
}

// Returns a buffer of n elements to the thread's stack allocator.
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (sizeof(T) * n + 127) & ~127);
}


template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    hkLocalArray(int capacity);
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

class hkMonitorStreamAnalyzer
{
public:
    struct Node;
};

// src: PC_PDB_2019 0x141aa6100
template <>
hkLocalArray<hkMonitorStreamAnalyzer::Node*>::hkLocalArray(int capacity) : m_initialCapacity(capacity)
{
    m_data = capacity ? hkAllocateStack<hkMonitorStreamAnalyzer::Node*>(capacity) : 0;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
    m_localMemory = m_data;
}
}   // namespace ns_hkLocalArray_hkMonitorStreamAnalyzer_Node_ctor

// @f4 0x141aa6920  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hkMonitorStreamAnalyzer_Node_dtor {
// Havok array with an initial buffer taken from the thread's stack allocator: on destruction the local
// buffer goes back to the stack allocator, then the heap buffer (if the array grew) is freed.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Returns a buffer of n elements to the thread's stack allocator.
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (sizeof(T) * n + 127) & ~127);
}


template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

class hkMonitorStreamAnalyzer
{
public:
    struct Node;
};

// src: PC_PDB_2019 0x141aa6920
template <>
hkLocalArray<hkMonitorStreamAnalyzer::Node*>::~hkLocalArray()
{
    if (m_localMemory == m_data)
        m_size = 0;
    hkDeallocateStack(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hkMonitorStreamAnalyzer_Node_dtor

// @f4 0x141aa6a90
namespace ns_hkMonitorStreamAnalyzerPrintByTypeInfo_dtor {
// src: PC_PDB_2019 0x141aa6a90


extern "C" char hkContainerDebugAllocator_s_alloc[];

struct hkContainerDebugAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerDebugAllocator_s_alloc);
    }
};

template <class T>
struct hkObjArrayDebug {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArrayDebug() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerDebugAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

namespace hkMonitorStreamAnalyzer {
    struct Node {
        uint8_t b[0x98];
        ~Node();
    };
}

class hkMonitorStreamAnalyzerPrintByTypeInfo : public hkMonitorStreamAnalyzer::Node {
public:
    ~hkMonitorStreamAnalyzerPrintByTypeInfo();
    hkObjArrayDebug<hkMonitorStreamAnalyzer::Node> m_unk98; // +0x98
    hkObjArrayDebug<hkMonitorStreamAnalyzer::Node> m_unkA8; // +0xa8
};

hkMonitorStreamAnalyzerPrintByTypeInfo::~hkMonitorStreamAnalyzerPrintByTypeInfo() {
}
}   // namespace ns_hkMonitorStreamAnalyzerPrintByTypeInfo_dtor

// @f4 0x141aa7840  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkMonitorStreamFrameInfo_expandOne {
typedef unsigned short hkUint16;


class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // src: PC_PDB_2019 0x141aa7840
    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter
    {
        ABSOLUTE_TIME_TIMER_0 = 0,
        ABSOLUTE_TIME_TIMER_1 = 1,
        ABSOLUTE_TIME_NOT_TIMED = -1
    };

    hkMonitorStreamFrameInfo();

    hkStringPtr         m_heading;
    int                 m_indexOfTimer0;
    int                 m_indexOfTimer1;
    AbsoluteTimeCounter m_absoluteTimeCounter;
    float               m_timerFactor0;
    float               m_timerFactor1;
    int                 m_threadId;
    int                 m_frameStreamStart;
    int                 m_frameStreamEnd;
};

template hkMonitorStreamFrameInfo& hkArrayBase<hkMonitorStreamFrameInfo>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkMonitorStreamFrameInfo_expandOne
