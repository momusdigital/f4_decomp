// Functions of Havok/behavior/behavior/utils/hkbMessageLog in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f2b0f0  Havok/behavior/behavior/utils/hkbMessageLog.cpp:36
namespace ns_hkbMessageLog_addMessage {
class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;






class hkbMessageLog
{
public:
    int getNumMessages();
    void addMessage(const char* msg);

    hkArray<hkStringPtr, hkContainerHeapAllocator>* m_messages;
    int m_maxMessages;
};

// src: PC_PDB_2019 0x141f2b0f0
void hkbMessageLog::addMessage(const char* msg)
{
    if (getNumMessages() < m_maxMessages)
    {
        hkStringPtr str(msg);
        m_messages->pushBack(str);
    }
}
}   // namespace ns_hkbMessageLog_addMessage
