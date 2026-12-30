// Functions of Umbra/Hash in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stddef.h>
#include <string.h>
namespace Umbra { class OutOfMemoryException {}; }

// @f4 0x1428f28c0
namespace ns_Umbra_Hash_unsigned_int_int_rehash {
namespace Umbra {
class Allocator;
}
class Umbra::Allocator {
public:
  virtual ~Allocator();
  virtual void *allocate(size_t, const char *) = 0;
  virtual void deallocate(void *) = 0;
};
namespace Umbra {
using ::Umbra::OutOfMemoryException;
template <class T> static T *allocateArray(Allocator *allocator, size_t count) {
  char *storage =
      static_cast<char *>(allocator->allocate(sizeof(T) * count + 16, 0));
  if (!storage)
    throw OutOfMemoryException();
  *reinterpret_cast<int *>(storage) = static_cast<int>(count);
  return reinterpret_cast<T *>(storage + 16);
}
template <class Key, class Value> class Hash {
  struct Entry {
    int next;
    Key key;
    Value value;
  };
  Allocator *m_allocator;
  int *m_hash;
  Entry *m_table;
  int m_firstFree;
  int m_size;
  template <class T> static void freeArray(Allocator *allocator, T *array) {
    char *base = reinterpret_cast<char *>(array) - 16;
    int count = *reinterpret_cast<int *>(base);
    for (int i = count; i > 0; --i)
      array[i - 1].~T();
    allocator->deallocate(base);
  }
  bool rehash(size_t);
};

// src: PC_PDB_2019 0x1428f28c0
template <> bool Hash<unsigned, int>::rehash(size_t newSize) {
  if (!newSize) {
    newSize = 2 * m_size;
    if (newSize < 4)
      newSize = 4;
  }
  Entry *table = 0;
  int *hash = 0;
  try {
    table = allocateArray<Entry>(m_allocator, newSize);
    hash = allocateArray<int>(m_allocator, newSize);
  } catch (OutOfMemoryException) {
    if (hash)
      freeArray(m_allocator, hash);
    if (table)
      freeArray(m_allocator, table);
    throw;
  }
  memset(table, 0, sizeof(Entry) * newSize);
  memset(hash, 0, sizeof(int) * newSize);
  for (int i = 0; i < static_cast<int>(newSize); ++i) {
    table[i].next = -1;
    hash[i] = -1;
  }
  int count = 0;
  if (m_size) {
    for (int i = 0; i < m_size; ++i) {
      for (int old = m_hash[i]; old != -1; old = m_table[old].next) {
        unsigned key = m_table[old].key;
        unsigned bucket = (key + (key >> 10) + (key >> 20) + (key >> 5)) &
                          (static_cast<unsigned>(newSize) - 1);
        table[count].key = m_table[old].key;
        table[count].value = m_table[old].value;
        table[count].next = hash[bucket];
        hash[bucket] = count++;
      }
    }
    if (m_hash)
      freeArray(m_allocator, m_hash);
    if (m_table)
      freeArray(m_allocator, m_table);
  }
  for (int i = count; i < static_cast<int>(newSize); ++i)
    table[i].next = i + 1;
  table[newSize - 1].next = -1;
  m_firstFree = count;
  m_hash = hash;
  m_table = table;
  m_size = static_cast<int>(newSize);
  return true;
}
} // namespace Umbra
}   // namespace ns_Umbra_Hash_unsigned_int_int_rehash
