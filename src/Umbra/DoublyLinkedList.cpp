// Functions of Umbra/DoublyLinkedList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x142911c60
// Pair of 16-bit counters.
struct CounterPair
{
    uint16_t first;
    uint16_t second;  // 0x02
};

struct CounterOwner
{
    void* unk00;
    CounterPair* counters;  // 0x08

    void Umbra_DoublyLinkedList_Umbra_PortalCuller_CellData_unsigned_short_clear();
};

// Resets both counters.
void CounterOwner::Umbra_DoublyLinkedList_Umbra_PortalCuller_CellData_unsigned_short_clear()
{
    counters->second = 0;
    counters->first = 0;
}

// @f4 0x142915f70
namespace Umbra
{
class PortalCuller
{
 public:
    class CellData
    {
     public:
        unsigned short m_next;
        unsigned short m_prev;
        unsigned short m_tile;
        unsigned short m_pad;
        unsigned char m_buffer[16];
    };
};

template <class T, class I> class DoublyLinkedList
{
 public:
    void insertBefore(I node, I before);

 private:
    T* m_nodes;
};

template <class T, class I> void DoublyLinkedList<T, I>::insertBefore(I node, I before)
{
    T& n = m_nodes[node];
    T& b = m_nodes[before];
    n.m_prev = b.m_prev;
    n.m_next = before;
    m_nodes[b.m_prev].m_next = node;
    b.m_prev = node;
}

// src: PDB 1.10.155 0x142915f70 (Umbra::DoublyLinkedList<Umbra::PortalCuller::CellData, unsigned short>::insertBefore)
template void DoublyLinkedList<PortalCuller::CellData, unsigned short>::insertBefore(unsigned short node, unsigned short before);
}
