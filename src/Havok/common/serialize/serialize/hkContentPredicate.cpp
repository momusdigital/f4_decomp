// Functions of Havok/common/serialize/serialize/hkContentPredicate in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <new>
#include <intrin.h>

// @f4 0x1417fac80  Havok/common/serialize/serialize/hkContentPredicate.cpp:16
namespace ns_hkContentPredicate_ctor {
struct hkContentPredicate;

struct hkContentPredicate
{
    unsigned short m_id; // +0x0
    uint8_t pad2[0x6];
    void* m_predicateName; // +0x8
    void* m_predicate; // +0x10
    void* m_next; // +0x18
};

extern void* hkContentPredicate_m_head;

hkContentPredicate* hkContentPredicate_ctor(hkContentPredicate* apArg1, unsigned short id, void* predicateName, void* func)
{
    apArg1->m_id = id;
    apArg1->m_predicateName = predicateName;
    apArg1->m_predicate = func;
    apArg1->m_next = hkContentPredicate_m_head;
    hkContentPredicate_m_head = apArg1;
    return apArg1;
}
}   // namespace ns_hkContentPredicate_ctor

// @f4 0x1417facb0  Havok/common/serialize/serialize/hkContentPredicate.cpp:21
extern uint64_t hkContentPredicate_m_head;

short * hkContentPredicate_findPredicate(short id)
{
  short *value1;

  value1 = (short *)hkContentPredicate_m_head;
  while( true ) {
    if (value1 == (short *)0x0) {
      return (short *)0x0;
    }
    if (*value1 == id) break;
    value1 = *(short **)(value1 + 0xc);
  }
  return value1;
}

// @f4 0x1417face0  Havok/common/serialize/serialize/hkContentPredicate.cpp:34
namespace ns_hkContentPredicate_mergePredicateList {
class hkContentPredicate;
struct Object;

struct Object
{
    uint16_t m0; // +0x0
    char pad2[0x16];
    void* m18; // +0x18
};

extern void* volatile hkContentPredicate_m_head;
void* hkContentPredicate_findPredicate(uint64_t) throw();

void hkContentPredicate_mergePredicateList(hkContentPredicate* otherListHead)
{
    if (0 != otherListHead)
    {
        void* head = hkContentPredicate_m_head;
        Object* cur = (Object*)otherListHead;
        void* next;
        do
        {
            next = cur->m18;
            if (0 == hkContentPredicate_findPredicate((&cur->m0)[0]))
            {
                (&cur->m18)[0] = head;
                head = hkContentPredicate_m_head;
                hkContentPredicate_m_head = head;
            }
            cur = (Object*)next;
        } while (next);
    }
}
}   // namespace ns_hkContentPredicate_mergePredicateList
