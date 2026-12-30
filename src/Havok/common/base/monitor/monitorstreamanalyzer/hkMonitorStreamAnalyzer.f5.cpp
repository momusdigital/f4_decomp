// Functions of Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkStringMapOperations.h"
#include "types/hkMonitorStreamColorTable.h"

// @f4 0x141aa0b10  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:539
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkMonitorStreamAnalyzer_Node_createSelfTimer {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkMonitorStreamAnalyzer::Node::createSelfTimer (0x141aa0b10, 351 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?createSelfTimer@Node@hkMonitorStreamAnalyzer@@QEAAXAEBUhkMonitorStreamFrameInfo@@PEAU12@@Z
// signature:  public: void __cdecl hkMonitorStreamAnalyzer::Node::createSelfTimer(struct hkMonitorStreamFrameInfo const &,struct hkMonitorStreamAnalyzer::Node *)
// params:     hkMonitorStreamFrameInfo const & frameInfo, hkMonitorStreamAnalyzer::Node * rootNode
// locals:     selfNode  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x141654840 hkString::strCmp
// callee:     0x141aa3580 createNewNode  (by address: createNewNode)
// callee:     0x141aa78a0 hkArrayBase<hkMonitorStreamAnalyzer::Node * __ptr64>::_insertAt
//   note:     hkArrayBase<hkMonitorStreamAnalyzer::Node * __ptr64>::_insertAt is a member of the shared hkArrayBase<hkMonitorStreamAnalyzer::Node * __ptr64>: public: void __cdecl hkArrayBase<struct hkMonitorStreamAnalyzer::Node *>::_insertAt(class hkMemoryAllocator &,int,struct hkMonitorStreamAnalyzer::Node * const &)
// lines:      21 statement groups from the dev PDB line table (1.10.155 rva 0x1aa0b00, relocations only)
//   +0x00..+0x0a hkmonitorstreamanalyzer.cpp:539  5 ins
//   +0x0b..+0x14 hkmonitorstreamanalyzer.cpp:540  3 ins
//   +0x15..+0x1d hkmonitorstreamanalyzer.cpp:542  2 ins
//   +0x1e..+0x32 hkmonitorstreamanalyzer.cpp:546  6 ins
//   +0x33..+0x34 hkmonitorstreamanalyzer.cpp:547  1 ins
//   +0x35..+0x57 hkmonitorstreamanalyzer.cpp:548  9 ins  calls ?strCmp@hkString@@YAHPEBD0@Z
//   +0x58..+0x5b hkmonitorstreamanalyzer.cpp:550  1 ins
//   +0x5c..+0x63 hkmonitorstreamanalyzer.cpp:551  2 ins
//   +0x64..+0xa1 hkmonitorstreamanalyzer.cpp:553  18 ins
//   +0xa2..+0xce hkmonitorstreamanalyzer.cpp:555  11 ins
//   +0xcf..+0xde hkmonitorstreamanalyzer.cpp:553  5 ins
//   +0xdf..+0xef hkmonitorstreamanalyzer.cpp:555  5 ins
//   +0xf0..+0xfd hkmonitorstreamanalyzer.cpp:557  3 ins
//   +0xfe..+0x102 hkmonitorstreamanalyzer.cpp:558  2 ins
//   +0x103..+0x11b hkmonitorstreamanalyzer.cpp:560  6 ins  calls createNewNode
//   +0x11c..+0x12e hkmonitorstreamanalyzer.cpp:562  4 ins
//   +0x12f..+0x13a hkmonitorstreamanalyzer.cpp:561  3 ins
//   +0x13b..+0x13f hkmonitorstreamanalyzer.cpp:562  1 ins  calls ?_insertAt@?$hkArrayBase@PEAUNode@hkMonitorStreamAnalyzer@@@
//   +0x140..+0x143 hkmonitorstreamanalyzer.cpp:564  1 ins
//   +0x144..+0x155 hkmonitorstreamanalyzer.cpp:565  3 ins
//   +0x156..+0x15e hkmonitorstreamanalyzer.cpp:567  5 ins
//   statement order: 539 540 542 546 547 548 550 551 553 555 553 555 557 558 560 562 561 562 564 565 567
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkMonitorStreamAnalyzer.obj  (module hkMonitorStreamAnalyzer.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuCommon/Base/hkBase.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:373
// types:      3 defined here, 0 forward-declared, 3 enums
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
    struct Node;
    // havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:373  (size 0x98)
    struct Node
    {
        enum NodeFlags {};   // enumerators are not in the PDB facts
        enum NodeType {};   // enumerators are not in the PDB facts
        void createSelfTimer(hkMonitorStreamFrameInfo const & frameInfo, hkMonitorStreamAnalyzer::Node * rootNode);   // the target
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
hkMonitorStreamAnalyzer::Node* createNewNode(hkMonitorStreamAnalyzer::Node* root, hkMonitorStreamAnalyzer::Node* parent, const char* name, hkMonitorStreamAnalyzer::Node::NodeType type, bool wantNodeReuse);   // createNewNode

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkMonitorStreamAnalyzer::Node hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 152 ? 1 : -1];
typedef char hkl_off0_m_value[offsetof(hkl_t0, m_value) == 0 ? 1 : -1];
typedef char hkl_off0_m_count[offsetof(hkl_t0, m_count) == 48 ? 1 : -1];
typedef char hkl_off0_m_children[offsetof(hkl_t0, m_children) == 96 ? 1 : -1];
typedef char hkl_off0_m_absoluteStartTime[offsetof(hkl_t0, m_absoluteStartTime) == 112 ? 1 : -1];
typedef char hkl_off0_m_parent[offsetof(hkl_t0, m_parent) == 120 ? 1 : -1];
typedef char hkl_off0_m_name[offsetof(hkl_t0, m_name) == 128 ? 1 : -1];
typedef char hkl_off0_m_userFlags[offsetof(hkl_t0, m_userFlags) == 136 ? 1 : -1];
typedef char hkl_off0_m_totalCallCountForChildren[offsetof(hkl_t0, m_totalCallCountForChildren) == 140 ? 1 : -1];
typedef char hkl_off0_m_type[offsetof(hkl_t0, m_type) == 144 ? 1 : -1];
typedef char hkl_off0_m_flags[offsetof(hkl_t0, m_flags) == 146 ? 1 : -1];
typedef hkMonitorStreamAnalyzer hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 48 ? 1 : -1];
typedef char hkl_off1_m_frameInfos[offsetof(hkl_t1, m_frameInfos) == 0 ? 1 : -1];
typedef char hkl_off1_m_data[offsetof(hkl_t1, m_data) == 16 ? 1 : -1];
typedef char hkl_off1_m_numThreads[offsetof(hkl_t1, m_numThreads) == 32 ? 1 : -1];
typedef char hkl_off1_m_numSpus[offsetof(hkl_t1, m_numSpus) == 36 ? 1 : -1];
typedef char hkl_off1_m_nodeIdForFrameOverview[offsetof(hkl_t1, m_nodeIdForFrameOverview) == 40 ? 1 : -1];
typedef hkMonitorStreamFrameInfo hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 40 ? 1 : -1];
typedef char hkl_off2_m_heading[offsetof(hkl_t2, m_heading) == 0 ? 1 : -1];
typedef char hkl_off2_m_indexOfTimer0[offsetof(hkl_t2, m_indexOfTimer0) == 8 ? 1 : -1];
typedef char hkl_off2_m_indexOfTimer1[offsetof(hkl_t2, m_indexOfTimer1) == 12 ? 1 : -1];
typedef char hkl_off2_m_absoluteTimeCounter[offsetof(hkl_t2, m_absoluteTimeCounter) == 16 ? 1 : -1];
typedef char hkl_off2_m_timerFactor0[offsetof(hkl_t2, m_timerFactor0) == 20 ? 1 : -1];
typedef char hkl_off2_m_timerFactor1[offsetof(hkl_t2, m_timerFactor1) == 24 ? 1 : -1];
typedef char hkl_off2_m_threadId[offsetof(hkl_t2, m_threadId) == 28 ? 1 : -1];
typedef char hkl_off2_m_frameStreamStart[offsetof(hkl_t2, m_frameStreamStart) == 32 ? 1 : -1];
typedef char hkl_off2_m_frameStreamEnd[offsetof(hkl_t2, m_frameStreamEnd) == 36 ? 1 : -1];

void hkMonitorStreamAnalyzer::Node::createSelfTimer(const hkMonitorStreamFrameInfo& frameInfo, hkMonitorStreamAnalyzer::Node* rootNode)
{
	const int index = frameInfo.m_indexOfTimer0;
	if (index >= 0 && index < 12)
	{
		hkReal childrenSum = 0.0f;
		Node* selfNode = 0;
		int i = 0;
		if (m_children.getSize() && hkString::strCmp(m_children[0]->m_name, "self") == 0)
		{
			selfNode = m_children[0];
			i = 1;
		}
		for (; i < m_children.getSize(); i++)
		{
			childrenSum += m_children[i]->m_value[index];
		}
		hkReal selfTime = m_value[index] - childrenSum;
		if (!selfNode)
		{
			selfNode = createNewNode(rootNode, 0, "self", (Node::NodeType)0, false);
			selfNode->m_parent = this;
			m_children.insertAt(0, selfNode);
		}
		selfNode->m_count[index]++;
		selfNode->m_value[index] = selfTime;
	}
}
}   // namespace ns_hkMonitorStreamAnalyzer_Node_createSelfTimer
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141aa12f0  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:1465
#pragma push_macro("HAVOK_SDK_VERSION_STRING")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkMonitorStreamAnalyzer_writeStatisticsDetails {
// src: Havok 2013.2 SDK Source/Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.cpp:1307-1528 (hkMonitorStreamAnalyzer::writeStatisticsDetails); layouts from PDB facts (Mathisto, PC_PDB_2019 dev build), PC_PDB_2019 0x141aa12f0

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkMonitorStreamAnalyzer;
struct hkMonitorStreamFrameInfo;
// havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:55  (size 0x28)
struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter {};
    hkStringPtr m_heading;   // 0x0
    int m_indexOfTimer0;   // 0x8
    int m_indexOfTimer1;   // 0xc
    hkEnum<hkMonitorStreamFrameInfo::AbsoluteTimeCounter, unsigned int> m_absoluteTimeCounter;   // 0x10
    float m_timerFactor0;   // 0x14
    float m_timerFactor1;   // 0x18
    int m_threadId;   // 0x1c
    int m_frameStreamStart;   // 0x20
    int m_frameStreamEnd;   // 0x24
};
// havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:175  (size 0x30)
class hkMonitorStreamAnalyzer
{
public:
    struct Node;
    struct CombinedThreadSummaryOptions;
    // havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:373  (size 0x98)
    struct Node
    {
        // src: Havok 2014 SDK Common/Base/Memory/Allocator/hkMemoryAllocator.h:18-20 (HK_DECLARE_PLACEMENT_ALLOCATOR, HK_FORCE_INLINE)
        __forceinline void* operator new(hk_size_t n, void* p) { return p; }
        __forceinline void operator delete(void*, void*) { }
        // src: Havok 2014 SDK Common/Base/Memory/Router/hkMemoryRouter.h:195 (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR: heap() router blockAlloc/blockFree, HK_FORCE_INLINE)
        __forceinline void* operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes); }
        __forceinline void operator delete(void* p, hk_size_t nbytes) { if (p) hkMemoryRouter::getInstance().heap().blockFree(p, (int)nbytes); }
        enum NodeFlags {};
        enum NodeType { NODE_TYPE_TIMER, NODE_TYPE_DIRECTORY, NODE_TYPE_SINGLE };   // src: Havok 2014 SDK hkMonitorStreamAnalyzer.h:376-380
        Node(hkMonitorStreamAnalyzer::Node* parent, const char* name, hkMonitorStreamAnalyzer::Node::NodeType type);   // callee 0x141aa0940
        ~Node();   // callee 0x141aa0c80
        float m_value[12];   // 0x0
        unsigned int m_count[12];   // 0x30
        hkArray<hkMonitorStreamAnalyzer::Node*, hkContainerHeapAllocator> m_children;   // 0x60
        double m_absoluteStartTime;   // 0x70
        hkMonitorStreamAnalyzer::Node* m_parent;   // 0x78
        const char* m_name;   // 0x80
        unsigned int m_userFlags;   // 0x88
        unsigned int m_totalCallCountForChildren;   // 0x8c
        hkEnum<hkMonitorStreamAnalyzer::Node::NodeType, unsigned short> m_type;   // 0x90
        hkFlags<hkMonitorStreamAnalyzer::Node::NodeFlags, unsigned short> m_flags;   // 0x92
    };
    // havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:313  (size 0x28)
    struct CombinedThreadSummaryOptions
    {
        // src: Havok 2014 SDK Common/Base/Memory/Allocator/hkMemoryAllocator.h:18-20 (HK_DECLARE_PLACEMENT_ALLOCATOR, HK_FORCE_INLINE)
        __forceinline void* operator new(hk_size_t n, void* p) { return p; }
        __forceinline void operator delete(void*, void*) { }
        CombinedThreadSummaryOptions()
            : m_indentationToFirstTimerValue(0)
            , m_timerColumnWidth(16)
            , m_tabSpacingForTimerNames(4)
            , m_tabSpacingForTimerValues(2)
            , m_displayPartialTree(false)
            , m_activeNode(0)
            , m_rightArrowChar('>')
            , m_downArrowChar('_')
            , m_useTabsNotSpacesForColumns(false)
            , m_showUnaccountedForTimes(false)
        {
        }
        int m_indentationToFirstTimerValue;   // 0x0
        int m_timerColumnWidth;   // 0x4
        int m_tabSpacingForTimerNames;   // 0x8
        int m_tabSpacingForTimerValues;   // 0xc
        hkBool m_displayPartialTree;   // 0x10
        hkMonitorStreamAnalyzer::Node* m_activeNode;   // 0x18
        char m_rightArrowChar;   // 0x20
        char m_downArrowChar;   // 0x21
        hkBool m_useTabsNotSpacesForColumns;   // 0x22
        hkBool m_showUnaccountedForTimes;   // 0x23
    };
    enum ReportType
    {
        REPORT_TOTAL = 0x01,
        REPORT_PERFRAME_TIME = 0x02,
        REPORT_PERFRAME_SUMMARY = 0x04,
        REPORT_PERFRAME_PERTYPE = 0x08,
        REPORT_PERFRAME_DETAIL = 0x10
    };   // src: Havok 2014 SDK hkMonitorStreamAnalyzer.h:215-221
    static void writeStatisticsDetails(hkOstream& outstream, hkArrayBase<hkMonitorStreamAnalyzer::Node*>& nodes, int numThreads, int numSpus, int reportLevel, const char* nodeIdForFrameOverview, hkBool showMultithreadedSummary);   // the target
    static void mergeTreesForCombinedThreadSummary(hkMonitorStreamAnalyzer::Node* combineInto, hkMonitorStreamAnalyzer::Node* combineFrom, int combineFromIndex, int spawnDepth, float addToValues);   // callee 0x141aa0580
    static void showCombinedThreadSummaryForSingleFrame(hkMonitorStreamAnalyzer::Node* node, int numThreads, int numSpus, hkOstream& os, hkMonitorStreamAnalyzer::CombinedThreadSummaryOptions& options);   // callee 0x141aa0730
    hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator> m_frameInfos;   // 0x0
    hkArray<char, hkContainerDebugAllocator> m_data;   // 0x10
    int m_numThreads;   // 0x20
    int m_numSpus;   // 0x24
    const char* m_nodeIdForFrameOverview;   // 0x28
};

// src: Havok 2013.2 SDK hkMonitorStreamAnalyzer.cpp:1115-1118, the file-local helpers this function calls. The shared
// map names hkWriteRec and hkMakeSumRecursive against the nested Node (const); the two find-by-name helpers are not in
// the shared map, so they are reached by address (FUN_<addr>). Declared without static so the names bind to the map.
void hkWriteRec(hkOstream& outstream, const hkMonitorStreamAnalyzer::Node* node, int RecDepth, float factor);   // callee 0x141aa3a10
void hkMakeSumRecursive(hkMonitorStreamAnalyzer::Node* sum, const hkMonitorStreamAnalyzer::Node* tree);   // callee 0x141aa3c40
extern "C" hkMonitorStreamAnalyzer::Node* hkFindChildByName(hkMonitorStreamAnalyzer::Node* parent, const char* childName, hkBool searchAnyChild);   // hkFindChildByName (not in the shared map)
extern "C" hkMonitorStreamAnalyzer::Node* hkFindNextChildByName(hkMonitorStreamAnalyzer::Node* parent, const char* childName, const hkMonitorStreamAnalyzer::Node* oldChild);   // hkFindNextChildByName (not in the shared map)
extern "C" void printStatisticsByType(hkOstream* outstream, const hkMonitorStreamAnalyzer::Node* node, float factor);   // printByType (the shared map names it against a hkMonitorNode spelling)

// src: Havok 2014.1.0 SDK Common/Base/Container/LocalArray/hkLocalArray.h
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline hkBool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
            hkArray<T>::clear();
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

#define HAVOK_SDK_VERSION_STRING "hk_2014.1.0-r1"   // src: Havok 2014 SDK Common/Base/Config/hkConfigVersion.h:65

// src: faithful port of hkMonitorStreamAnalyzer::writeStatisticsDetails (hkMonitorStreamAnalyzer.cpp:1307-1528)
void hkMonitorStreamAnalyzer::writeStatisticsDetails(hkOstream& outstream, hkArrayBase<Node*>& nodes, int numThreads, int numSpus, int reportLevel, const char* nodeIdForFrameOverview, hkBool showMultithreadedSummary)
{
    outstream.printf("Havok version: %s\n", HAVOK_SDK_VERSION_STRING);

    if (1 || nodes.getSize() == 1)
    {
        const hkArrayBase<Node*>& childNodes = nodes[0]->m_children;

        hkReal avgValue = 0.0f;

        {
            Node sum(0, "Sum", hkMonitorStreamAnalyzer::Node::NODE_TYPE_DIRECTORY);
            float f = 1.0f / childNodes.getSize();
            for (int i = 0; i < childNodes.getSize(); i++)
            {
                hkMakeSumRecursive(&sum, childNodes[i]);
            }
            for (Node* node = hkFindChildByName(&sum, nodeIdForFrameOverview, true); node; node = hkFindNextChildByName(&sum, nodeIdForFrameOverview, node))
            {
                avgValue += node->m_value[0] * f;
            }
            if (avgValue <= 0.0f) { avgValue = 1000.0f; }

            if (reportLevel & REPORT_TOTAL)
            {
                outstream.printf("\n\n");
                outstream.printf("*********************************\n");
                outstream.printf("********** Total Times    *******\n");
                outstream.printf("*********************************\n");
                outstream.printf("Timers are added together\n");
                hkWriteRec(outstream, &sum, 0, f);
            }
        }

        if (reportLevel & REPORT_PERFRAME_TIME)
        {
            outstream.printf("\n\n");
            outstream.printf("*********************************\n");
            outstream.printf("********** Per Frame Time *******\n");
            outstream.printf("*********************************\n");
            outstream.printf("Ascii Art all frames overview\n");

            const int GRAPH_SIZE = 40;
            char buffer[GRAPH_SIZE + 10];
            hkString::memSet(buffer, ' ', GRAPH_SIZE);
            buffer[GRAPH_SIZE] = 0;

            for (int i = 0; i < childNodes.getSize(); i++)
            {
                Node* frameRoot = childNodes[i];
                if (frameRoot->m_children.getSize() == 0)
                {
                    continue;
                }

                hkReal val = 0.0f;
                const char* nodeName = "Unknown";
                {
                    for (Node* node = hkFindChildByName(frameRoot, nodeIdForFrameOverview, true); node; node = hkFindNextChildByName(frameRoot, nodeIdForFrameOverview, node))
                    {
                        nodeName = node->m_name;
                        val += node->m_value[0];
                    }
                }

                {
                    hkReal relVal = 0.5f * GRAPH_SIZE * val / avgValue;
                    int index = int(relVal);
                    if (index < 0) index = 0;
                    if (index >= GRAPH_SIZE) index = GRAPH_SIZE - 1;
                    char* p = buffer;
                    int j = 0;
                    for (; j + 4 < index; j += 4) { *(p++) = '\t'; }
                    int j2 = j;
                    for (; j2 < index; j2 += 1) { *(p++) = ' '; }
                    *(p++) = '#';
                    j2++;
                    j += 4;
                    for (; j2 < j; j2 += 1) { *(p++) = ' '; }
                    for (; j < GRAPH_SIZE; j += 4) { *(p++) = '\t'; }
                    *(p) = 0;
                    outstream.printf(buffer);
                }
                outstream.printf("%i %-12s %f\n", i, nodeName, val);
            }
        }
    }

    if (reportLevel & REPORT_PERFRAME_SUMMARY)
    {
        if (nodes.getSize() == 1 || !showMultithreadedSummary)
        {
            for (int i = 0; i < nodes[0]->m_children.getSize(); i++)
            {
                for (int j = 0; j < nodes.getSize(); ++j)
                {
                    Node* node = nodes[j];
                    if (i < node->m_children.getSize())
                    {
                        Node sum(0, "Sum", hkMonitorStreamAnalyzer::Node::NODE_TYPE_DIRECTORY);
                        hkMakeSumRecursive(&sum, node->m_children[i]);
                        outstream.printf("\n");
                        outstream.printf("****************************************\n");
                        outstream.printf("****** Summary Frame:%i Thread:%i ******\n", i, j);
                        outstream.printf("****************************************\n");
                        outstream.printf("%s\n", node->m_children[i]->m_name);
                        hkWriteRec(outstream, &sum, 0, 1.0f);

                        if (reportLevel & REPORT_PERFRAME_PERTYPE)
                        {
                            printStatisticsByType(&outstream, &sum, 0.01f);
                        }
                    }
                }
            }
        }
        else
        {
            for (int i = 0; i < nodes[0]->m_children.getSize(); i++)
            {
                outstream.printf("\n");
                outstream.printf("****************************************\n");
                outstream.printf("****** Summary Frame:%i ******\n", i);
                outstream.printf("****************************************\n");

                hkLocalArray<Node*> singleFrameNodes(nodes.getSize());
                singleFrameNodes.setSize(nodes.getSize());

                {
                    for (int j = 0; j < nodes.getSize(); ++j)
                    {
                        singleFrameNodes[j] = new Node(0, "", hkMonitorStreamAnalyzer::Node::NODE_TYPE_DIRECTORY);

                        if (nodes[j]->m_children.getSize() > i)
                            hkMakeSumRecursive(singleFrameNodes[j], nodes[j]->m_children[i]);
                    }
                }

                CombinedThreadSummaryOptions options;
                options.m_tabSpacingForTimerNames = 4;
                options.m_tabSpacingForTimerValues = 2;
                options.m_timerColumnWidth = 16;
                options.m_displayPartialTree = false;
                options.m_useTabsNotSpacesForColumns = false;
                {
                    for (int j = 1; j < singleFrameNodes.getSize(); ++j)
                    {
                        mergeTreesForCombinedThreadSummary(singleFrameNodes[0], singleFrameNodes[j], j, 0, 0);
                    }
                }

                showCombinedThreadSummaryForSingleFrame(singleFrameNodes[0], numThreads, numSpus, outstream, options);
                if (reportLevel & REPORT_PERFRAME_PERTYPE)
                {
                    printStatisticsByType(&outstream, singleFrameNodes[0], 0.01f);
                }
                for (int j = 0; j < nodes.getSize(); ++j)
                {
                    delete singleFrameNodes[j];
                }
            }
        }
    }

    if (reportLevel & REPORT_PERFRAME_DETAIL)
    {
        for (int i = 0; i < nodes[0]->m_children.getSize(); i++)
        {
            for (int j = 0; j < nodes.getSize(); ++j)
            {
                Node* node = nodes[j];
                if (i < node->m_children.getSize())
                {
                    outstream.printf("\n\n");
                    outstream.printf("***************************************\n");
                    if (j < numThreads)
                    {
                        outstream.printf("***** Details Frame-%i Thread:%i ******\n", i, j);
                    }
                    else
                    {
                        outstream.printf("***** Details Frame-%i Spu:%i ******\n", i, j - numThreads);
                    }

                    outstream.printf("***************************************\n");
                    outstream.printf("%s\n", node->m_children[i]->m_name);
                    hkWriteRec(outstream, node->m_children[i], 0, 1.0f);
                }
            }
        }
    }
}
}   // namespace ns_hkMonitorStreamAnalyzer_writeStatisticsDetails
#pragma pop_macro("HAVOK_SDK_VERSION_STRING")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141aa2110  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:2898
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkMonitorStreamAnalyzer_writeStatisticsDetailsToTexture {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkMonitorStreamAnalyzer::writeStatisticsDetailsToTexture (0x141aa2110, 1253 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?writeStatisticsDetailsToTexture@hkMonitorStreamAnalyzer@@SAXAEBV?$hkArrayBase@PEAUNode@hkMonitorStreamAnalyzer@@@@AEBUThreadDrawInput@1@AEAV?$hkArray@V?$hkArray@UhkMonitorStreamFrameInfo@@UhkContainerHeapAllocator@@@@UhkContainerHeapAllocator@@@@AEAPEAHAEAHPEAUSampleInfo@1@@Z
// signature:  public: static void __cdecl hkMonitorStreamAnalyzer::writeStatisticsDetailsToTexture(class hkArrayBase<struct hkMonitorStreamAnalyzer::Node *> const &,struct hkMonitorStreamAnalyzer::ThreadDrawInput const &,class hkArray<class hkArray<struct hkMonitorStreamFrameInfo,struct hkContainerHeapAllocator>,struct hkContainerHeapAllocator> &,int * &,int &,struct hkMonitorStreamAnalyzer::SampleInfo *)
// params:     hkArrayBase<hkMonitorStreamAnalyzer::Node *> const & nodeList, hkMonitorStreamAnalyzer::ThreadDrawInput const & input, hkArray<hkArray<hkMonitorStreamFrameInfo,hkContainerHeapAllocator>,hkContainerHeapAllocator> & frameInfos, int * & texture, int & height, hkMonitorStreamAnalyzer::SampleInfo * sampleInfo
// locals:     unknownColorMap, maxFrameTime, startTimes  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x141aa2850 hkMonitorStreamAnalyzer::getTimerLimits
// callee:     0x1414ae9f0 hkMemoryRouter::easyAlloc
// callee:     0x1416550c0 hkString::memCmp  (by address: hkString_memSet)
// callee:     0x141aa4cc0 drawNumber  (by address: drawNumber)
// callee:     0x141aa4e90 drawStatistics  (by address: drawStatistics)
// callee:     0x1416dc710 hkMapBase<unsigned __int64,unsigned __int64,hkMapOperations<unsigned __int64> >::clearAndDeallocate
// callee:     0x1416dc570 hkMapBase<unsigned __int64,unsigned __int64,hkMapOperations<unsigned __int64> >::~hkMapBase<unsigned __int64,unsigned __int64,hkMapOperations<unsigned __int64> >
//   note:     hkMemoryRouter::easyAlloc is a member of the shared hkMemoryRouter: public: static void * __cdecl hkMemoryRouter::easyAlloc(class hkMemoryAllocator &,int)
//   note:     hkMapBase<unsigned __int64,unsigned __int64,hkMapOperations<unsigned __int64> >::clearAndDeallocate is a member of the shared hkMapBase<unsigned __int64,unsigned __int64,hkMapOperations<unsigned __int64> >: public: void __cdecl hkMapBase<unsigned __int64,unsigned __int64,struct hkMapOperations<unsigned __int64> >::clearAndDeallocate(class hkMemoryAllocator &)
//   note:     hkMapBase<unsigned __int64,unsigned __int64,hkMapOperations<unsigned __int64> >::~hkMapBase<unsigned __int64,unsigned __int64,hkMapOperations<unsigned __int64> > is a member of the shared hkMapBase<unsigned __int64,unsigned __int64,hkMapOperations<unsigned __int64> >: public: __cdecl hkMapBase<unsigned __int64,unsigned __int64,struct hkMapOperations<unsigned __int64> >::~hkMapBase<unsigned __int64,unsigned __int64,struct hkMapOperations<unsigned __int64> >(void)
// vcalls:     through vtable slots +0x20 (slot 4)
// lines:      53 statement groups from the dev PDB line table (1.10.155 rva 0x1aa2100, relocations only)
//   +0x00..+0x16 hkmonitorstreamanalyzer.cpp:2898  8 ins
//   +0x17..+0x1a hkmonitorstreamanalyzer.cpp:2899  1 ins
//   +0x1b..+0x26 hkmonitorstreamanalyzer.cpp:2898  4 ins
//   +0x27..+0x30 hkmonitorstreamanalyzer.cpp:2900  2 ins
//   +0x31..+0x44 hkmonitorstreamanalyzer.cpp:2903  4 ins
//   +0x45..+0x48 hkmonitorstreamanalyzer.cpp:2905  1 ins
//   +0x49..+0x4b hkmonitorstreamanalyzer.cpp:2904  1 ins
//   +0x4c..+0x51 hkmonitorstreamanalyzer.cpp:2903  1 ins
//   +0x52..+0x67 hkmonitorstreamanalyzer.cpp:2905  5 ins
//   +0x68..+0x77 hkmonitorstreamanalyzer.cpp:2904  3 ins
//   +0x78..+0x7c hkmonitorstreamanalyzer.cpp:2905  1 ins  calls ?getTimerLimits@hkMonitorStreamAnalyzer@@SAXAEBV?$hkArrayBas
//   +0x7d..+0x84 hkmonitorstreamanalyzer.cpp:2909  3 ins
//   +0x85..+0x8a hkmonitorstreamanalyzer.cpp:2910  2 ins
//   +0x8b..+0xcd hkmonitorstreamanalyzer.cpp:2918  16 ins
//   +0xce..+0xd2 hkmonitorstreamanalyzer.cpp:2919  2 ins
//   +0xd3..+0xeb hkmonitorstreamanalyzer.cpp:2921  6 ins
//   +0xec..+0x109 hkmonitorstreamanalyzer.cpp:2922  6 ins  calls qword ptr [rip -> __imp_TlsGetValue], ?easyAlloc@hkMemoryRouter@@SAPEAXAEAVhkMemoryAllocator@@H@Z
//   +0x10a..+0x124 hkmonitorstreamanalyzer.cpp:2924  7 ins  calls hkString_memSet
//   +0x125..+0x137 hkmonitorstreamanalyzer.cpp:2926  4 ins
//   +0x138..+0x13b hkmonitorstreamanalyzer.cpp:2928  1 ins
//   +0x13c..+0x143 hkmonitorstreamanalyzer.cpp:2933  1 ins
//   +0x144..+0x148 hkmonitorstreamanalyzer.cpp:2937  1 ins
//   +0x149..+0x154 hkmonitorstreamanalyzer.cpp:2931  3 ins
//   +0x155..+0x157 hkmonitorstreamanalyzer.cpp:2933  1 ins
//   +0x158..+0x161 hkmonitorstreamanalyzer.cpp:2931  2 ins
//   +0x162..+0x17f hkmonitorstreamanalyzer.cpp:2942  6 ins
//   +0x180..+0x182 hkmonitorstreamanalyzer.cpp:2935  1 ins
//   +0x183..+0x188 hkmonitorstreamanalyzer.cpp:2937  2 ins
//   +0x189..+0x1b5 hkmonitorstreamanalyzer.cpp:2939  11 ins  calls drawNumber
//   +0x1b6..+0x1cf hkmonitorstreamanalyzer.cpp:2942  5 ins
//   +0x1d0..+0x27f hkmonitorstreamanalyzer.cpp:2949  39 ins  calls drawStatistics
//   +0x280..+0x29d hkmonitorstreamanalyzer.cpp:2933  7 ins
//   +0x29e..+0x2ae hkmonitorstreamanalyzer.cpp:2959  3 ins
//   +0x2af..+0x31f hkmonitorstreamanalyzer.cpp:2969  25 ins
//   +0x320..+0x328 hkmonitorstreamanalyzer.cpp:2964  3 ins
//   +0x329..+0x32f hkmonitorstreamanalyzer.cpp:2965  3 ins
//   +0x330..+0x333 hkmonitorstreamanalyzer.cpp:2967  1 ins
//   +0x334..+0x33f hkmonitorstreamanalyzer.cpp:2969  5 ins
//   +0x340..+0x35c hkmonitorstreamanalyzer.cpp:2971  7 ins
//   +0x35d..+0x364 hkmonitorstreamanalyzer.cpp:2974  2 ins
//   +0x365..+0x37a hkmonitorstreamanalyzer.cpp:2975  7 ins
//   +0x37b..+0x384 hkmonitorstreamanalyzer.cpp:2965  2 ins
//   +0x385..+0x39a hkmonitorstreamanalyzer.cpp:2984  5 ins
//   +0x39b..+0x39f hkmonitorstreamanalyzer.cpp:2985  2 ins
//   +0x3a0..+0x3af hkmonitorstreamanalyzer.cpp:2987  6 ins
//   +0x3b0..+0x3b4 hkmonitorstreamanalyzer.cpp:2989  1 ins
//   +0x3b5..+0x3bf hkmonitorstreamanalyzer.cpp:2992  4 ins
//   +0x3c0..+0x3d4 hkmonitorstreamanalyzer.cpp:2994  5 ins
//   +0x3d5..+0x3f2 hkmonitorstreamanalyzer.cpp:2995  8 ins
//   +0x3f3..+0x408 hkmonitorstreamanalyzer.cpp:2987  6 ins
//   +0x409..+0x41e hkmonitorstreamanalyzer.cpp:3001  4 ins
//   +0x41f..+0x480 hkmonitorstreamanalyzer.cpp:3004  34 ins
//   +0x481..+0x4e4 hkmonitorstreamanalyzer.cpp:3011  21 ins  calls ?clearAndDeallocate@?$hkMapBase@_K_KU?$hkMapOperations@_K@@@, ??1?$hkMapBase@_K_KU?$hkMapOperations@_K@@@@QEAA@XZ, qword ptr [rax + 0x20]
//   statement order: 2898 2899 2898 2900 2903 2905 2904 2903 2905 2904 2905 2909 2910 2918 2919 2921 2922 2924 2926 2928 2933 2937 2931 2933 2931 2942 2935 2937 2939 2942 2949 2933 2959 2969 2964 2965 2967 2969 2971 2974 2975 2965 2984 2985 2987 2989 2992 2994 2995 2987 3001 3004 3011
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
// types:      6 defined here, 1 forward-declared, 3 enums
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
    struct Node;
    struct SampleInfo;
    struct ThreadDrawInput;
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
    // havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:235  (size 0x30)
    struct ThreadDrawInput
    {
        int m_frameStart;   // 0x0
        int m_numFrames;   // 0x4
        int m_heightPerThread;   // 0x8
        int m_gapBetweenThreads;   // 0xc
        int m_gapBetweenFrames;   // 0x10
        int m_outputPixelWidth;   // 0x14
        float m_limitFrameTime;   // 0x18
        float m_limitStartTime;   // 0x1c
        hkBool m_warnAboutMissingTimers;   // 0x20
        hkMonitorStreamColorTable* m_colorTable;   // 0x28
    };
    // havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:447  (size 0x4)
    struct SampleInfo
    {
        float m_maxSampleTime;   // 0x0
    };
    static void writeStatisticsDetailsToTexture(hkArrayBase<hkMonitorStreamAnalyzer::Node *> const & nodeList, hkMonitorStreamAnalyzer::ThreadDrawInput const & input, hkArray<hkArray<hkMonitorStreamFrameInfo,hkContainerHeapAllocator>,hkContainerHeapAllocator> & frameInfos, int * & texture, int & height, hkMonitorStreamAnalyzer::SampleInfo * sampleInfo);   // the target
    static void getTimerLimits(hkArrayBase<hkMonitorStreamAnalyzer::Node *> const & nodeList, hkMonitorStreamAnalyzer::ThreadDrawInput const & input, hkArray<hkArray<hkMonitorStreamFrameInfo,hkContainerHeapAllocator>,hkContainerHeapAllocator> & frameInfos, float & maxFrameTime, hkArray<float,hkContainerHeapAllocator> & startTimes);   // callee 0x141aa2850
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
extern "C" int hkString_memSet(void const * buf1, void const * buf2, int n);   // hkString::memCmp (its decorated name ?memCmp@hkString@@YAHPEBX0H@Z is not in the checker's symbol map, so the call binds by address)
extern "C" void drawNumber(int nr, int currentY, int outputPixelWidth, int* texture);   // drawNumber (signature not parsed)
extern "C" void drawStatistics(const hkMonitorStreamFrameInfo& info, int frameIndex, const hkArrayBase<hkMonitorStreamAnalyzer::Node *>& nodes, int* texture, int height, hkMonitorStreamColorTable& colorTable, int pixelWidth, int maxX, float frameTime, float absoluteFrameStartTimes, hkPointerMap<const char*, unsigned int>& unknownColorMap);   // drawStatistics (signature not parsed)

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
typedef hkMonitorStreamAnalyzer::ThreadDrawInput hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 48 ? 1 : -1];
typedef char hkl_off3_m_frameStart[offsetof(hkl_t3, m_frameStart) == 0 ? 1 : -1];
typedef char hkl_off3_m_numFrames[offsetof(hkl_t3, m_numFrames) == 4 ? 1 : -1];
typedef char hkl_off3_m_heightPerThread[offsetof(hkl_t3, m_heightPerThread) == 8 ? 1 : -1];
typedef char hkl_off3_m_gapBetweenThreads[offsetof(hkl_t3, m_gapBetweenThreads) == 12 ? 1 : -1];
typedef char hkl_off3_m_gapBetweenFrames[offsetof(hkl_t3, m_gapBetweenFrames) == 16 ? 1 : -1];
typedef char hkl_off3_m_outputPixelWidth[offsetof(hkl_t3, m_outputPixelWidth) == 20 ? 1 : -1];
typedef char hkl_off3_m_limitFrameTime[offsetof(hkl_t3, m_limitFrameTime) == 24 ? 1 : -1];
typedef char hkl_off3_m_limitStartTime[offsetof(hkl_t3, m_limitStartTime) == 28 ? 1 : -1];
typedef char hkl_off3_m_warnAboutMissingTimers[offsetof(hkl_t3, m_warnAboutMissingTimers) == 32 ? 1 : -1];
typedef char hkl_off3_m_colorTable[offsetof(hkl_t3, m_colorTable) == 40 ? 1 : -1];
typedef hkMonitorStreamColorTable hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 40 ? 1 : -1];
typedef char hkl_off4_m_colorPairs[offsetof(hkl_t4, m_colorPairs) == 16 ? 1 : -1];
typedef char hkl_off4_m_defaultColor[offsetof(hkl_t4, m_defaultColor) == 32 ? 1 : -1];
typedef hkMonitorStreamAnalyzer::SampleInfo hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 4 ? 1 : -1];
typedef char hkl_off5_m_maxSampleTime[offsetof(hkl_t5, m_maxSampleTime) == 0 ? 1 : -1];

// src: PDB 0x141aa2110 hkMonitorStreamAnalyzer::writeStatisticsDetailsToTexture (hkMonitorStreamAnalyzer.cpp line map); 2014 SDK hkMonitorStreamAnalyzer.h (ThreadDrawInput, SampleInfo, writeStatisticsDetailsToTexture declaration)
void hkMonitorStreamAnalyzer_writeStatisticsDetailsToTexture(const hkArrayBase<hkMonitorStreamAnalyzer::Node*>& nodeList, const hkMonitorStreamAnalyzer::ThreadDrawInput& input, hkArray<hkArray<hkMonitorStreamFrameInfo> >& frameInfos, int*& texture, int& height, hkMonitorStreamAnalyzer::SampleInfo* sampleInfo)
{
    int numThreads = nodeList.getSize();
    if (numThreads < 1)
        return;

    hkArray<float> startTimes;
    float frameTime;
    {
        float maxFrameTime = -1.0f;
        hkMonitorStreamAnalyzer::getTimerLimits(nodeList, input, frameInfos, maxFrameTime, startTimes);
        frameTime = maxFrameTime;
    }

    int numCaptured = frameInfos[0].getSize() - input.m_frameStart;
    int numFrames = input.m_numFrames > numCaptured ? numCaptured : input.m_numFrames;
    int frameEnd = input.m_frameStart + numFrames;

    int pixelHeightPerThread = input.m_heightPerThread + input.m_gapBetweenThreads;
    int pixelHeightPerFrame = pixelHeightPerThread * numThreads + input.m_gapBetweenFrames;
    int pixelHeight = pixelHeightPerFrame * numFrames;

    int currentY = pixelHeight;
    int startX = numFrames > 1 ? 32 : 0;
    int maxX = input.m_outputPixelWidth - startX;

    int numTotalPixels = pixelHeight * (input.m_outputPixelWidth + 1);
    texture = hkAllocate<int>(numTotalPixels, HK_MEMORY_CLASS_DEMO);
    height = pixelHeight;
    hkString_memSet(texture, 0, numTotalPixels * 4);

    if (sampleInfo)
    {
        sampleInfo->m_maxSampleTime = frameTime;
    }

    hkPointerMap<const char*, unsigned int> unknownColorMap;
    {
        for (int f = input.m_frameStart; f < frameEnd; f++)
        {
            currentY -= input.m_gapBetweenFrames;

            if (numFrames > 1)
            {
                drawNumber(f, currentY, input.m_outputPixelWidth, &texture[(currentY - pixelHeightPerThread) * input.m_outputPixelWidth]);
            }

            for (int i = 0; i < numThreads; ++i)
            {
                currentY -= pixelHeightPerThread;

                int* output = &texture[currentY * input.m_outputPixelWidth + startX];
                drawStatistics(frameInfos[i][0], f, nodeList[i]->m_children, output,
                    input.m_heightPerThread, *input.m_colorTable, input.m_outputPixelWidth, maxX, frameTime,
                    startTimes[f - input.m_frameStart], unknownColorMap);
            }
        }
    }

    float pixelsPerMs = (1000 * maxX) / frameTime;
    int pixelOffset = int(float(int(input.m_limitStartTime) % 1000) * 0.001f * pixelsPerMs);
    {
        if (pixelsPerMs > 5)
        {
            int x = startX - pixelOffset;
            int numMsBars = 0;
            while (x < input.m_outputPixelWidth)
            {
                if (x >= 0)
                {
                    for (int y = 0; y < pixelHeight; y++)
                    {
                        texture[y * input.m_outputPixelWidth + x] = 0xff0000ff;
                    }
                }
                numMsBars++;
                x = startX - pixelOffset + int(numMsBars * pixelsPerMs);
            }
        }
    }

    {
        int pixelsPerFrame = int(16666 * maxX / frameTime);
        if (pixelsPerFrame > 0)
        {
            for (int x = startX - pixelOffset; x < input.m_outputPixelWidth; x += pixelsPerFrame)
            {
                if (x < 0)
                    continue;

                for (int y = 0; y < pixelHeight; y++)
                {
                    texture[y * input.m_outputPixelWidth + x] = 0xff00ff00;
                    texture[y * input.m_outputPixelWidth + x + 1] = 0xff00ff00;
                }
            }
        }
    }

    if (input.m_warnAboutMissingTimers)
    {
        for (hkPointerMap<const char*, unsigned int>::Iterator itr = unknownColorMap.getIterator(); unknownColorMap.isValid(itr); itr = unknownColorMap.getNext(itr))
        {
        }
    }
}
}   // namespace ns_hkMonitorStreamAnalyzer_writeStatisticsDetailsToTexture
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141aa2850  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:2775
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_REAL_MAX")
namespace ns_hkMonitorStreamAnalyzer_getTimerLimits {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout; layout copy additions cite the Havok 2014 SDK file:line next to each member

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkMonitorStreamAnalyzer;
struct hkMonitorStreamFrameInfo;
// havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:175  (size 0x30)
class hkMonitorStreamAnalyzer
{
public:
    struct Node;
    struct ThreadDrawInput;
    // havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:373  (size 0x98)
    struct Node
    {
        enum NodeFlags {};   // enumerators are not in the PDB facts
        enum NodeType { NODE_TYPE_TIMER, NODE_TYPE_DIRECTORY, NODE_TYPE_SINGLE };   // src: Havok 2014 SDK hkMonitorStreamAnalyzer.h:376-380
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
    // havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:235  (size 0x30)
    struct ThreadDrawInput
    {
        int m_frameStart;   // 0x0
        int m_numFrames;   // 0x4
        int m_heightPerThread;   // 0x8
        int m_gapBetweenThreads;   // 0xc
        int m_gapBetweenFrames;   // 0x10
        int m_outputPixelWidth;   // 0x14
        float m_limitFrameTime;   // 0x18
        float m_limitStartTime;   // 0x1c
        hkBool m_warnAboutMissingTimers;   // 0x20
        hkMonitorStreamColorTable* m_colorTable;   // 0x28
    };
    static void getTimerLimits(hkArrayBase<hkMonitorStreamAnalyzer::Node *> const & nodeList, hkMonitorStreamAnalyzer::ThreadDrawInput const & input, hkArray<hkArray<hkMonitorStreamFrameInfo,hkContainerHeapAllocator>,hkContainerHeapAllocator> & frameInfos, float & maxFrameTime, hkArray<float,hkContainerHeapAllocator> & startTimes);   // the target
    hkArray<hkArray<hkMonitorStreamFrameInfo,hkContainerHeapAllocator>,hkContainerHeapAllocator> m_frameInfos;   // 0x0
    hkArray<char,hkContainerDebugAllocator> m_data;   // 0x10
    int m_numThreads;   // 0x20
    int m_numSpus;   // 0x24
    const char* m_nodeIdForFrameOverview;   // 0x28
};
// havok/source/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h:55  (size 0x28)
struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter { ABSOLUTE_TIME_TIMER_0 = 0, ABSOLUTE_TIME_TIMER_1 = 1, ABSOLUTE_TIME_NOT_TIMED = -1 };   // src: Havok 2014 SDK hkMonitorStreamAnalyzer.h:83-88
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
static void rebase(hkArray<hkMonitorStreamAnalyzer::Node *,hkContainerHeapAllocator>& rootNodes, double hdt, double dt);   // _rebase (PDB 1.10.155, hkMonitorStreamAnalyzer.cpp:2736-2746)
static bool needsRebase(hkArray<hkMonitorStreamAnalyzer::Node *,hkContainerHeapAllocator>& rootNodes, double halfRange, double& maxSoFar);   // _needsRebase (PDB 1.10.155, hkMonitorStreamAnalyzer.cpp:2749-2760)

// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x141aa2850, hkMonitorStreamAnalyzer::getTimerLimits)
extern float hkMonitorStreamAnalyzer_g_lastFrameTime;   // g_lastFrameTime

#define HK_REAL_MAX 3.40282e+38f   // src: Havok 2014 SDK hkMathFuncs.h:21 (HK_FLOAT_MAX)
static inline float __hkMin(float a, float b) { return a < b ? a : b; }
static inline float __hkMax(float a, float b) { return a > b ? a : b; }
static inline double __hkMinD(double a, double b) { return a < b ? a : b; }
static inline double __hkMaxD(double a, double b) { return a > b ? a : b; }
static inline unsigned int hkRoundUpPow2(unsigned int v)
{
    v--;
    v |= v >> 1;
    v |= v >> 2;
    v |= v >> 4;
    v |= v >> 8;
    v |= v >> 16;
    v++;
    return v;
}


// src: faithful port of the file-local _rebase (0x141aa5240) from its listing and PDB line map; bound by address
static void rebase(hkArray<hkMonitorStreamAnalyzer::Node *,hkContainerHeapAllocator>& rootNodes, double hdt, double dt)
{
    for (int n = 0; n < rootNodes.getSize(); ++n)
    {
        if (rootNodes[n]->m_type != hkMonitorStreamAnalyzer::Node::NODE_TYPE_SINGLE)
        {
            if (rootNodes[n]->m_absoluteStartTime < hdt)
                rootNodes[n]->m_absoluteStartTime += dt;
        }
        rebase(rootNodes[n]->m_children, hdt, dt);
    }
}

// src: faithful port of the file-local _needsRebase (0x141aa52e0) from its listing and PDB line map; bound by address
static bool needsRebase(hkArray<hkMonitorStreamAnalyzer::Node *,hkContainerHeapAllocator>& rootNodes, double halfRange, double& maxSoFar)
{
    for (int n = 0; n < rootNodes.getSize(); ++n)
    {
        if (rootNodes[n]->m_type != hkMonitorStreamAnalyzer::Node::NODE_TYPE_SINGLE)
        {
            if (rootNodes[n]->m_absoluteStartTime < halfRange)
            {
                if ((maxSoFar - rootNodes[n]->m_absoluteStartTime) > halfRange)
                {
                    return true;
                }
            }

            maxSoFar = __hkMaxD(maxSoFar, rootNodes[n]->m_absoluteStartTime);
        }
        if (needsRebase(rootNodes[n]->m_children, halfRange, maxSoFar))
            return true;
    }
    return false;
}
void hkMonitorStreamAnalyzer::getTimerLimits(const hkArrayBase<hkMonitorStreamAnalyzer::Node *>& nodeList, const hkMonitorStreamAnalyzer::ThreadDrawInput& input, hkArray<hkArray<hkMonitorStreamFrameInfo,hkContainerHeapAllocator>,hkContainerHeapAllocator>& frameInfos, float& maxFrameTime, hkArray<float,hkContainerHeapAllocator>& startTimes)
{
    int numThreads = nodeList.getSize();
    int frameEnd = input.m_frameStart + input.m_numFrames;
    int numFramesInStream = nodeList[0]->m_children.getSize();
    int numFrames = input.m_numFrames;

    if (frameEnd > numFramesInStream)
    {
        numFrames = numFramesInStream - input.m_frameStart;
        frameEnd = numFramesInStream;
    }
    if (numFrames <= 0)
    {
        return;
    }

    startTimes.setSize(input.m_numFrames, 0.0f);
    maxFrameTime = 0;

    {
        for (int j = input.m_frameStart; j < frameEnd; ++j)
        {
            int fzero = j - input.m_frameStart;
            int absoluteTimeIndex = (frameInfos[0][j].m_absoluteTimeCounter == hkMonitorStreamFrameInfo::ABSOLUTE_TIME_TIMER_0) ? frameInfos[0][j].m_indexOfTimer0 : frameInfos[0][j].m_indexOfTimer1;

            {
                bool needRebase = false;
                double fullRange = double((unsigned int)0xffffffff) * ((frameInfos[0][j].m_absoluteTimeCounter == hkMonitorStreamFrameInfo::ABSOLUTE_TIME_TIMER_0) ? frameInfos[0][j].m_timerFactor0 : frameInfos[0][j].m_timerFactor1);
                double halfRange = fullRange * 0.5;
                double maxSoFar = 0.0;
                for (int i = 0; i < numThreads; ++i)
                {
                    hkArray<hkMonitorStreamAnalyzer::Node *,hkContainerHeapAllocator>& threadIframeJ = nodeList[i]->m_children[j]->m_children;
                    if (needsRebase(threadIframeJ, halfRange, maxSoFar))
                    {
                        needRebase = true;
                        break;
                    }
                }
                if (needRebase)
                {
                    for (int ii = 0; ii < numThreads; ++ii)
                    {
                        hkArray<hkMonitorStreamAnalyzer::Node *,hkContainerHeapAllocator>& threadIframeJ = nodeList[ii]->m_children[j]->m_children;
                        rebase(threadIframeJ, halfRange, fullRange);
                    }
                }
            }

            hkArray<double,hkContainerHeapAllocator> threadStartTimes(numThreads, HK_REAL_MAX);
            for (int i = 0; i < numThreads; ++i)
            {
                hkArray<hkMonitorStreamAnalyzer::Node *,hkContainerHeapAllocator>& threadIframeJ = nodeList[i]->m_children[j]->m_children;
                for (int iv = 0; iv < threadIframeJ.getSize(); ++iv)
                {
                    if (threadIframeJ[iv]->m_type != hkMonitorStreamAnalyzer::Node::NODE_TYPE_SINGLE)
                    {
                        double st = threadIframeJ[iv]->m_absoluteStartTime;
                        threadStartTimes[i] = __hkMinD(st, threadStartTimes[i]);
                    }
                }
            }

            startTimes[fzero] = HK_REAL_MAX;
            for (int si = 0; si < numThreads; ++si)
            {
                startTimes[fzero] = __hkMin((float)threadStartTimes[si], startTimes[fzero]);
            }

            for (int iii = 0; iii < numThreads; ++iii)
            {
                hkArray<hkMonitorStreamAnalyzer::Node *,hkContainerHeapAllocator>& threadIframeJ = nodeList[iii]->m_children[j]->m_children;
                for (int iv = 0; iv < threadIframeJ.getSize(); ++iv)
                {
                    if (threadIframeJ[iv]->m_type != hkMonitorStreamAnalyzer::Node::NODE_TYPE_SINGLE)
                    {
                        double endTime = threadIframeJ[iv]->m_absoluteStartTime + threadIframeJ[iv]->m_value[absoluteTimeIndex] - startTimes[fzero];
                        maxFrameTime = __hkMax(float(endTime), maxFrameTime);
                    }
                }
            }
        }
    }

    if (input.m_limitStartTime > 0.0f)
    {
        for (int j = input.m_frameStart; j < frameEnd; ++j)
        {
            int fzero = j - input.m_frameStart;
            startTimes[fzero] += input.m_limitStartTime;
        }
    }

    if (input.m_limitFrameTime > 0.0f)
    {
        maxFrameTime = input.m_limitFrameTime;
    }
    else if (numFrames == 1)
    {
        float maxFrameTimeRounded = hkRoundUpPow2((int)(maxFrameTime / 1000.0f) + 1) * 1000.0f;

        maxFrameTime = hkMonitorStreamAnalyzer_g_lastFrameTime + __hkMin(hkMonitorStreamAnalyzer_g_lastFrameTime / 4, (maxFrameTimeRounded - hkMonitorStreamAnalyzer_g_lastFrameTime)) * 0.05f;

        maxFrameTime = __hkMax(16666, maxFrameTime);

        hkMonitorStreamAnalyzer_g_lastFrameTime = maxFrameTime;
    }
}

}   // namespace ns_hkMonitorStreamAnalyzer_getTimerLimits
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_REAL_MAX")

// @f4 0x141aa37a0  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:599
namespace ns_mergeSubTree {
// src: Havok 2014.1.0 SDK, Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.h
class hkMonitorStreamAnalyzer
{
public:
    enum { NUM_VALUES = 12 };

    struct Node
    {
        enum NodeType
        {
            NODE_TYPE_TIMER,
            NODE_TYPE_DIRECTORY,
            NODE_TYPE_SINGLE
        };
        enum NodeFlags
        {
            FLAGS_REQUEST_SELF = 1 << 0,
            FLAGS_TIME_IS_NOT_ABSOLUTE = 1 << 1
        };

        Node(Node* parent, const char* name, NodeType type);
        // src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
        __forceinline void* operator new(hk_size_t)
        {
            return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(Node));
        }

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

typedef hkMonitorStreamAnalyzer::Node Node;

// src: Havok 2013.2.0 SDK, Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.cpp
// @f4-second-body 0x141aa3660
bool findChildWithHint(Node* mainNode, const char* childName, int& childId) // findChildWithHint
{
    if ((mainNode->m_children.getSize() > childId) && (hkString::strCmp(mainNode->m_children[childId]->m_name, childName) == 0))
    {
        return true;
    }
    for (int iChild = 0; iChild < mainNode->m_children.getSize(); ++iChild)
    {
        if (hkString::strCmp(mainNode->m_children[iChild]->m_name, childName) == 0)
        {
            childId = iChild;
            return true;
        }
    }
    return false;
}

// src: Havok 2013.2.0 SDK, Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.cpp
// src: PDB 1.10.155 0x141aa37a0
void mergeSubTree(Node* mainTree, Node* subTree, int destTimerId, int sourceTimerId, float smoothingFactor)
{
    if (destTimerId >= hkMonitorStreamAnalyzer::NUM_VALUES)
        destTimerId = hkMonitorStreamAnalyzer::NUM_VALUES - 1;

    int childId = 0;
    for (int iSource = 0; iSource < subTree->m_children.getSize(); ++iSource)
    {
        Node* pDestNode = 0;
        Node* pSourceNode = subTree->m_children[iSource];

        if (!findChildWithHint(mainTree, subTree->m_children[iSource]->m_name, childId))
        {
            pDestNode = new Node(mainTree, pSourceNode->m_name, pSourceNode->m_type);
        }
        else
        {
            pDestNode = mainTree->m_children[childId];
        }

        pDestNode->m_value[destTimerId] += (1.0f - smoothingFactor) * pSourceNode->m_value[sourceTimerId];
        pDestNode->m_count[destTimerId] = pSourceNode->m_count[sourceTimerId];
        mergeSubTree(pDestNode, pSourceNode, destTimerId, sourceTimerId, smoothingFactor);

        if (childId < subTree->m_children.getSize() - 1)
        {
            childId++;
        }
    }
}
}   // namespace ns_mergeSubTree

// @f4 0x141aa4570  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:1409
class Dummy;

template <typename Ops, typename Allocator = hkContainerHeapAllocator>
class hkCachedHashMap {
public:
    typedef Dummy* Iterator;

    void* m_elem;
    int m_numElems;
    int m_hashMod;
    hkUint8 m_pad[0x08];

    hkCachedHashMap(Ops ops = Ops());
    ~hkCachedHashMap();
    Iterator getIterator() const;
    hkBool isValid(Iterator it) const;
    Iterator getNext(Iterator it) const;
    hkUlong getValue(Iterator it) const;
    inline int getSize() const { return m_numElems; }
};

struct hkMonitorNode {
    hkUint32 m_pad0;
    float m_totalTime; // +0x04
    hkUint8 m_pad1[0x90];
}; // size 0x98

struct hkMonitorStreamAnalyzerPrintByTypeInfo : public hkMonitorNode {
    hkArray<hkMonitorNode> m_parents;  // +0x98
    hkArray<hkMonitorNode> m_children; // +0xa8

    ~hkMonitorStreamAnalyzerPrintByTypeInfo();

    void operator delete(void* p) {
        hkMemoryRouter::getInstance().debug().blockFree(p, sizeof(hkMonitorStreamAnalyzerPrintByTypeInfo));
    }
}; // size 0xb8

namespace hkAlgorithm {
    template <typename T, typename Less>
    void quickSortRecursive(T* pArr, int d, int h, Less cmp);
}

extern "C" bool hkCompareInfosBySize(const hkMonitorStreamAnalyzerPrintByTypeInfo* a, const hkMonitorStreamAnalyzerPrintByTypeInfo* b);
extern "C" void hkBuildSizePerName(const hkMonitorNode* root, hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>* map);
extern "C" void printSingleNodeValues(hkOstream* os, float totalTime, const hkMonitorNode* node);

void printByType(hkOstream* os, const hkMonitorNode* root, float minPercent) {
    hkArray<hkMonitorStreamAnalyzerPrintByTypeInfo*, hkContainerTempAllocator> arr;
    {
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> map;
        hkBuildSizePerName(root, &map);
        arr.reserve(map.getSize());
        for (hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::Iterator it = map.getIterator(); ; it = map.getNext(it)) {
            hkBool valid = map.isValid(it);
            if (!valid) break;
            arr.pushBackUnchecked((hkMonitorStreamAnalyzerPrintByTypeInfo*)map.getValue(it));
        }
        if (arr.getSize() > 1) {
            hkAlgorithm::quickSortRecursive<hkMonitorStreamAnalyzerPrintByTypeInfo*, bool (*)(const hkMonitorStreamAnalyzerPrintByTypeInfo*, const hkMonitorStreamAnalyzerPrintByTypeInfo*)>(arr.begin(), 0, arr.getSize() - 1, (bool (*)(const hkMonitorStreamAnalyzerPrintByTypeInfo*, const hkMonitorStreamAnalyzerPrintByTypeInfo*))&hkCompareInfosBySize);
        }
    }

    float totalTime = arr[arr.getSize() - 1]->m_totalTime;
    os->printf("\n\n");
    os->printf("************************************\n");
    os->printf("********** Per Type Times    *******\n");
    os->printf("************************************\n");

    for (int i = arr.getSize() - 1; i >= 0; --i) {
        hkMonitorStreamAnalyzerPrintByTypeInfo* info = arr[i];
        if (info->m_totalTime > totalTime * minPercent) {
            os->printf("\n");
            os->printf("************************************\n\n");
            for (int j = 0; j < info->m_parents.getSize(); ++j) {
                os->printf("\t\t");
                printSingleNodeValues(os, 0.0f, &info->m_parents[j]);
            }
            printSingleNodeValues(os, totalTime, info);
            for (int j = 0; j < info->m_children.getSize(); ++j) {
                os->printf("\t\t");
                printSingleNodeValues(os, 0.0f, &info->m_children[j]);
            }
        }
        delete info;
    }
}

// @f4 0x141aa4cc0  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:2519
extern const int* numbers[10];   // the 7-row bitmaps of the digits 0-9, 4 bits a column

// drawDigit (0x141aa4bc0): plots one 8x7 digit into a 32-bit texture
static void drawDigit(int digit, int currentY, int outputPixelWidth, int* texture)
{
    const int* glyph = numbers[digit];
    __int64 x = 0;
    for (int shift = 0; shift < 32; shift += 4, ++x)
    {
        for (int row = 0; row < 7; ++row)
        {
            if ((glyph[6 - row] << shift) & 0xf0000000)
                texture[x + outputPixelWidth * row] = 0xff000000;
        }
    }
}

// src: PC_PDB_2019 0x141aa4cc0
void drawNumber(int nr, int currentY, int outputPixelWidth, int* texture)
{
    int index = 0;
    for (int divisor = 1000; divisor >= 1; divisor /= 10)
    {
        drawDigit((nr / divisor) % 10, currentY, outputPixelWidth, texture + index);
        index += 7;
    }
}
