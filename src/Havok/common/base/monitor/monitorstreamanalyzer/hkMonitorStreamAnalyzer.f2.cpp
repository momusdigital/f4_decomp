// Functions of Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141aa3a10  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:1688
namespace ns_hkWriteRec {
class hkMonitorStreamAnalyzer {
public:
  struct Node {
    float m_value[12];
    unsigned m_count[12];
    hkArrayBase<Node *> m_children;
    double m_absoluteStartTime;
    Node *m_parent;
    const char *m_name;
  };
};

// src: PC_PDB_2019 0x141aa3a10
void hkWriteRec(hkOstream &outstream, const hkMonitorStreamAnalyzer::Node *node,
                int RecDepth, float factor) {
  int index;
  if (RecDepth) {
    for (index = 1; index < RecDepth; ++index)
      outstream.printf("\t");
    unsigned maxCount = 0;
    int active = 0;
    for (int i = 0; i < 12; ++i) {
      unsigned count = node->m_count[i];
      if (count) {
        ++active;
        if (count > maxCount)
          maxCount = count;
      }
    }
    char buffer[256];
    hkString::snprintf(buffer, 200, "%s(%i)", node->m_name, maxCount);
    if (maxCount <= 1)
      hkString::snprintf(buffer, 200, "%s", node->m_name);
    else if (factor == 1.0f)
      hkString::snprintf(buffer, 200, "%s (%i)", node->m_name, maxCount);
    else
      hkString::snprintf(buffer, 200, "%s (%4.1f)", node->m_name,
                         maxCount * factor);
    outstream.printf("%-32s", buffer);
    for (index = 0; index < 3; ++index)
      outstream.printf("\t");
    if (active > 0) {
      for (int i = 0; i < 12; ++i) {
        unsigned count = node->m_count[i];
        if (count) {
          float value = node->m_value[i] * factor;
          if (count < maxCount)
            value *= float(maxCount) / float(count);
          if (--active)
            outstream.printf("% 12.3f: ", value);
          else
            outstream.printf("% 12.3f\n", value);
        }
      }
    } else
      outstream.printf("% 12.3f\n", 0.0);
  }
  for (index = 0; index < node->m_children.getSize(); ++index) {
    hkWriteRec(outstream, node->m_children[index], RecDepth + 1, factor);
  }
}
}   // namespace ns_hkWriteRec

// @f4 0x141aa87d0  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.cpp:2054
namespace ns_findChildNode {
typedef uint32_t hkUint32;
typedef uint16_t hkUint16;


template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};




struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter {};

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

namespace hkMonitorStream
{
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    struct MultiTimerCommand
    {
        TimerCommand m_timerCommand;
        hkUint32 m_callCount;
    };
}

class hkMonitorStreamAnalyzer
{
public:
    enum { NUM_VALUES = 12 };

    struct Node;

    struct Node
    {
        enum NodeType {};
        enum NodeFlags {};


        float m_value[NUM_VALUES];
        hkUint32 m_count[NUM_VALUES];
        hkArray<Node*, hkContainerHeapAllocator> m_children;
        double m_absoluteStartTime;
        Node* m_parent;
        const char* m_name;
        hkUint32 m_userFlags;
        hkUint32 m_totalCallCountForChildren;
        hkEnum<NodeType, hkUint16> m_type;
        hkFlags<NodeFlags, hkUint16> m_flags;
    };
};

// The child of currentNode whose time range [start, start + duration] contains sampleTime (binary search, then a scan).
// src: PC_PDB_2019 0x141aa87d0
hkMonitorStreamAnalyzer::Node* findChildNode(hkMonitorStreamAnalyzer::Node* currentNode, double sampleTime, int absoluteTimeIndex)
{
    int lo = 0;
    int hi = currentNode->m_children.getSize();
    while (hi - lo > 2)
    {
        const int mid = (hi + lo) >> 1;
        const hkMonitorStreamAnalyzer::Node* child = currentNode->m_children[mid];
        if (child->m_type.m_storage == 2)
            break;
        if (sampleTime < child->m_absoluteStartTime)
            hi = mid;
        else
            lo = mid;
    }

    for (int i = lo; i < hi; i++)
    {
        hkMonitorStreamAnalyzer::Node* child = currentNode->m_children[i];
        if (child->m_type.m_storage == 2)
            continue;
        if (sampleTime <= child->m_absoluteStartTime + child->m_value[absoluteTimeIndex])
            return (sampleTime >= child->m_absoluteStartTime) ? child : 0;
    }
    return 0;
}
}   // namespace ns_findChildNode
