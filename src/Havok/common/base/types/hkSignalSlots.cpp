// Functions of Havok/common/base/types/hkSignalSlots in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>

// @f4 0x1416a5250  Havok/common/base/types/hkSignalSlots.cpp:81
struct TaggedLink
{
    uintptr_t full;
};

struct Node
{
    virtual void unk00(int flags) = 0;
    TaggedLink link;
    uintptr_t key;
};

struct Container
{
    TaggedLink head;
};

void hkSignal_unsubscribeAll(Container* obj, uintptr_t key)
{
    TaggedLink* incoming = &obj->head;
    Node* node = (Node*)(obj->head.full & ~(uintptr_t)3);
    if (node == 0)
        return;

    while (node != 0)
    {
        uintptr_t link = node->link.full;
        Node* next = (Node*)(link & ~(uintptr_t)3);
        if (node->key == key)
        {
            if ((obj->head.full & 3) != 0)
            {
                node->link.full = (link & ~(uintptr_t)2) | 1;
                incoming = &node->link;
            }
            else
            {
                incoming->full = (uintptr_t)next | ((uint32_t)incoming->full & 3);
                node->unk00(1);
            }
        }
        else
        {
            incoming = &node->link;
        }
        node = next;
    }
}

// @f4 0x1416a52e0  Havok/common/base/types/hkSignalSlots.cpp:110
namespace ns_hkSignal_unsubscribeInternal {
// Havok 2014.1 hkPtrAndInt.h
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
	public:
		__forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(hkClearBits(m_ptrAndInt, MASK)); }
		__forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
		__forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<hkUlong>(e) | getInt(); }
		__forceinline void setInt(ITYPE p) { m_ptrAndInt = reinterpret_cast<hkUlong>(getPtr()) | static_cast<hkUlong>(p); }

	private:
		hkUlong m_ptrAndInt;
};

// Havok 2014.1 hkSignalSlots.h
struct hkSlot
{
	typedef hkPtrAndInt<hkSlot> SlotList;

	__forceinline virtual ~hkSlot() {}
	__forceinline void unsubscribe() { m_next.setInt(1); }
	__forceinline hkSlot* getNext() const { return m_next.getPtr(); }
	virtual hkBool32 matchMethod(const void* methodData, int methodLength) const = 0;

	mutable SlotList m_next;
	void* m_object;
};

struct hkSignal
{
	typedef hkPtrAndInt<hkSlot> SlotList;

	__forceinline hkSlot* getSlots() const { return m_slots.getPtr(); }
	hkBool unsubscribeInternal(void* object, const void* method, int length);

	mutable SlotList m_slots;
};

// src: PC_PDB_2019 0x1416a52e0
hkBool hkSignal::unsubscribeInternal(void* object, const void* method, int length)
{
	SlotList* prev = &m_slots;
	for (hkSlot* slot = getSlots(); slot; slot = slot->getNext())
	{
		if (slot->m_object == object && slot->matchMethod(method, length))
		{
			if (m_slots.getInt())
			{
				slot->unsubscribe();
			}
			else
			{
				prev->setPtr(slot->getNext());
				delete slot;
			}
			return true;
		}
		prev = &slot->m_next;
	}
	return false;
}
}   // namespace ns_hkSignal_unsubscribeInternal

// @f4 0x1416a53b0  Havok/common/base/types/hkSignalSlots.cpp:136
struct TaggedNode;

struct NodeVTable {
    void* unk00;
    int (*unk08)(TaggedNode* node, void* key, uint32_t flags);
};

struct TaggedNode {
    NodeVTable* vtable;
    uintptr_t next;
    void* key;
};

struct TaggedList {
    uintptr_t head;
};

TaggedNode* hkSignal_find(TaggedList* list, void* key, void* context, uint32_t flags)
{
    TaggedNode* node = (TaggedNode*)(list->head & ~(uintptr_t)3);
    while (node != nullptr) {
        if (node->key == key && (node->next & 3) == 0) {
            if (node->vtable->unk08(node, context, flags) != 0) {
                return node;
            }
        }
        node = (TaggedNode*)(node->next & ~(uintptr_t)3);
    }
    return nullptr;
}

// @f4 0x1416a5430  Havok/common/base/types/hkSignalSlots.cpp:181
extern uint8_t str_empty_7[];
extern uint8_t str_empty_9[];
extern uint8_t str_Unnamed[];
extern uint8_t str_empty_50[];
extern uint8_t str_empty_51[];
extern uint8_t str_empty_52[];
void hkErrStream_ctor(uint64_t, uint64_t, uint64_t);
uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
uint64_t hkOstream_operator_shl(uint64_t, uint64_t);
void hkError_messageReport(uint64_t, uint64_t, uint64_t, uint64_t);
void hkErrStream_dtor(uint64_t);

void hkSignal_printReport(uint64_t *self)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t value3 [32];
  uint8_t value4 [512];

  hkErrStream_ctor((uint64_t)(value3),(uint64_t)(value4),(uint64_t)(0x200));
  value2 = hkOstream_operator_shl_char_2((uint64_t)(value3),(uint64_t)(str_empty_9));
  value2 = hkOstream_operator_shl_char_2((uint64_t)(value2),(uint64_t)(str_Unnamed));
  value2 = hkOstream_operator_shl_char_2((uint64_t)(value2),(uint64_t)(str_empty_50));
  value2 = hkOstream_operator_shl((uint64_t)(value2),(uint64_t)(self));
  hkOstream_operator_shl_char_2((uint64_t)(value2),(uint64_t)(str_empty_7));
  hkError_messageReport((uint64_t)(0),(uint64_t)(value4),(uint64_t)(0),(uint64_t)(0));
  hkErrStream_dtor((uint64_t)(value3));
  for (value1 = *self; value1 = value1 & 0xfffffffffffffffc, value1 != 0;
      value1 = *(uint64_t *)(value1 + 8)) {
    if ((*(uint8_t *)(value1 + 8) & 3) == 0) {
      hkErrStream_ctor((uint64_t)(value3),(uint64_t)(value4),(uint64_t)(0x200));
      value2 = hkOstream_operator_shl_char_2((uint64_t)(value3),(uint64_t)(str_empty_51));
      value2 = hkOstream_operator_shl_char_2((uint64_t)(value2),(uint64_t)(str_Unnamed));
      value2 = hkOstream_operator_shl_char_2((uint64_t)(value2),(uint64_t)(str_empty_52));
      value2 = hkOstream_operator_shl((uint64_t)(value2),(uint64_t)(value1));
      hkOstream_operator_shl_char_2((uint64_t)(value2),(uint64_t)(str_empty_7));
      hkError_messageReport((uint64_t)(0),(uint64_t)(value4),(uint64_t)(0),(uint64_t)(0));
      hkErrStream_dtor((uint64_t)(value3));
    }
  }
  return;
}

// @f4 0x1416a5580  Havok/common/base/types/hkSignalSlots.cpp:149
// Reads the current flag.  src: reasoned name
extern "C" void* hkBaseSystem_isInitialized(void* aOut);

// Applies the update.  src: reasoned name
extern "C" void hkSignal_reset(void* aSelf);

// Applies the update when the flag is set.
// src: reasoned name
void hkSignal_destroy(void* self)
{
    {
        unsigned char local;
        unsigned char* flag = (unsigned char*)hkBaseSystem_isInitialized(&local);
        if (*flag == 0)
            return;
    }
    hkSignal_reset(self);
}

// @f4 0x1416a55c0  Havok/common/base/types/hkSignalSlots.cpp:165
namespace ns_hkSignal_reset {
struct hkSlot
{
    virtual ~hkSlot();
    uintptr_t m_next;       // hkPtrAndInt<hkSlot, unsigned int, 3>

    hkSlot* getNext() const { return (hkSlot*)(m_next & ~(uintptr_t)3); }
};

struct hkSignal
{
    uintptr_t m_slots;

    void reset();
};

// src: PC_PDB_2019 0x1416a55c0
void hkSignal::reset()
{
    hkSlot* slot = (hkSlot*)(m_slots & ~(uintptr_t)3);
    if (slot)
    {
        hkSlot* next = slot->getNext();
        while (slot)
        {
            delete slot;
            slot = next;
            next = next ? next->getNext() : 0;
        }
        m_slots = (uintptr_t)slot;
    }
}
}   // namespace ns_hkSignal_reset
