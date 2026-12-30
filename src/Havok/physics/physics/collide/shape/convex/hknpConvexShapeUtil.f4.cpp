// Functions of Havok/physics/physics/collide/shape/convex/hknpConvexShapeUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"

// @f4 0x14186fe90  Havok/physics/physics/collide/shape/convex/hknpConvexShapeUtil.cpp:19
namespace ns_hknpConvexShapeUtil_getNumberOfUniqueVertices {
// Havok 2014.1 types, as far as this function needs them. Their inline members are HK_FORCE_INLINE in the Havok
// headers, which expands to __forceinline (as in the shared hkPlanarPrelude.h).

// src: Havok (hkLocalArray: an array whose buffer comes from the thread's stack allocator)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    T* m_localMemory;
    int m_initialCapacity;
};

// src: Havok (hkBitFieldStorage<Storage>: the words and the number of bits)
template <typename Storage>
class hkBitFieldStorage
{
public:
    __forceinline hkBitFieldStorage(int numWords, int numBits) : m_words(numWords), m_numBits(numBits)
    {
        m_words.setSize(numWords);
    }
    ~hkBitFieldStorage();   // out of line (0x1416e7c10)

    Storage m_words;
    int m_numBits;
};

// src: Havok (hkBitFieldBase<Storage>)
template <typename Storage>
class hkBitFieldBase
{
public:
    __forceinline hkBitFieldBase(int numBits) : m_storage((numBits + 31) >> 5, numBits) {}

    __forceinline int getNumWords() const { return m_storage.m_words.getSize(); }
    __forceinline int get(int index) const { return (m_storage.m_words[index >> 5] >> (index & 0x1f)) & 1; }
    __forceinline void set(int index) { m_storage.m_words[index >> 5] |= (1 << (index & 0x1f)); }
    __forceinline void assignAll(int value)
    {
        const int fill = value ? -1 : 0;
        hkString::memSet4(m_storage.m_words.begin(), fill, getNumWords());
    }

    Storage m_storage;
};

// src: Havok (hkLocalBitField)
class hkLocalBitField : public hkBitFieldBase<hkBitFieldStorage<hkLocalArray<hkUint32> > >
{
public:
    __forceinline hkLocalBitField(int numBits, int initialValue)
        : hkBitFieldBase<hkBitFieldStorage<hkLocalArray<hkUint32> > >(numBits)
    {
        assignAll(initialValue);
    }
};


// src: Havok (hkRelArray: size and offset of an array stored after its owner)
template <typename T>
class hkRelArray
{
public:
    __forceinline int getSize() const { return m_size; }
    __forceinline const T* begin() const { return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); }

    hkUint16 m_size;
    hkUint16 m_offset;
};


// src: PC_PDB_2019 (hknpConvexShape, 0x40)
class hknpConvexShape : public hknpShape
{
public:
    __forceinline int getNumberOfVertices() const { return m_vertices.getSize(); }
    __forceinline const hkcdVertex* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkcdVertex> m_vertices;   // 0x30
    char m_pad34[0xc];
};

class hknpConvexShapeUtil
{
public:
    static int getNumberOfUniqueVertices(const hknpConvexShape* shape);
};

// src: PC_PDB_2019 0x14186fe90
int hknpConvexShapeUtil::getNumberOfUniqueVertices(const hknpConvexShape* shape)
{
    const int numVertices = shape->getNumberOfVertices();
    const hkcdVertex* vertices = shape->getVertices();
    int numUnique = 0;
    hkLocalBitField found(numVertices, 0);
    for (int i = 0; i < numVertices; i++)
    {
        const int index = vertices[i].getInt16W();
        if (!found.get(index))
        {
            found.set(index);
            numUnique++;
        }
    }
    return numUnique;
}
}   // namespace ns_hknpConvexShapeUtil_getNumberOfUniqueVertices
