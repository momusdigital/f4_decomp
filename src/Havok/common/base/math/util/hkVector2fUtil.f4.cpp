// Functions of Havok/common/base/math/util/hkVector2fUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141a846d0  Havok/common/base/math/util/hkVector2fUtil.cpp:86
namespace ns_hkVector2Util_convexHullSimplePolyline {
template <class T> class hkFixedArray {
  protected:
    hkPadSpu<T *> m_data;
    hkPadSpu<int> m_size;

  public:
    T *begin() { return m_data; }
    const T *begin() const { return m_data; }
    T &operator[](int i) { return m_data.val()[i]; }
    const T &operator[](int i) const { return m_data.val()[i]; }
};
template <class T> class hkLocalBuffer : public hkFixedArray<T> {
  public:
    explicit hkLocalBuffer(int count) {
        this->m_data = hkAllocateStack<T>(count);
        this->m_size = count;
    }
    ~hkLocalBuffer() { hkDeallocateStack(this->m_data.val(), this->m_size.val()); }
};

namespace hkVector2Util {
namespace {
template <class T> struct Deque {
    hkLocalBuffer<T> storage;
    hkPadSpu<int> first, end;
    explicit Deque(int capacity) : storage(capacity) {
        end = capacity / 2 + 1;
        first = end.val();
    }
    void pushFront(const T &value) {
        int head = first - 1;
        first = head;
        storage[head] = value;
    }
    void pushBack(const T &value) { storage[end++] = value; }
    void popFront() { ++first; }
    void popBack() { --end; }
    const T &front(int offset) const { return storage[first + offset]; }
    const T &back(int offset) const { return storage[end - 1 - offset]; }
};
}
}
// @f4-second-body 0x141a86000
void hkVector2Util_Deque_int_get(hkVector2Util::Deque<int> *deque, hkArray<int> &out) {
    int size = deque->end - deque->first;
    hkArray<int> contents(deque->storage.begin() + deque->first, size, size);
    out = contents;
}

namespace hkVector2Util {
// src: PC_PDB_2019 0x141a846d0
void convexHullSimplePolyline(const hkArrayBase<hkVector2f> &line, hkArray<int> &indicesOut) {
    int count = line.getSize();
    Deque<int> deque(count * 2 - 2);
    if (line[2].leftOfLine(line[0], line[1])) {
        deque.pushFront(0);
        deque.pushBack(1);
    } else {
        deque.pushFront(1);
        deque.pushBack(0);
    }
    deque.pushFront(2);
    deque.pushBack(2);
    hkVector2f bot0 = line[deque.front(0)];
    hkVector2f bot1 = line[deque.front(1)];
    hkVector2f top0 = line[deque.back(0)];
    hkVector2f top1 = line[deque.back(1)];
    for (int i = 3; i < count; ++i) {
        if (line[i].leftOfLine(bot0, bot1) && line[i].leftOfLine(top1, top0))
            continue;
        while (!line[i].leftOfLine(bot0, bot1)) {
            deque.popFront();
            bot0 = bot1;
            const int &frontIndex = deque.front(1);
            bot1 = line[frontIndex];
        }
        deque.pushFront(i);
        bot1 = bot0;
        bot0 = line[deque.front(0)];
        while (!line[i].leftOfLine(top1, top0)) {
            deque.popBack();
            top0 = top1;
            const int &backIndex = deque.back(1);
            top1 = line[backIndex];
        }
        deque.pushBack(i);
        top1 = top0;
        top0 = line[deque.back(0)];
    }
    hkVector2Util_Deque_int_get(&deque, indicesOut);
}
}
}   // namespace ns_hkVector2Util_convexHullSimplePolyline

// @f4 0x141a84b70  Havok/common/base/math/util/hkVector2fUtil.cpp:288
namespace ns_hkVector2Util_convexHullVertices {
namespace hkVector2Util {
    hkResult convexHullIndices(const hkArrayBase<hkVector2f>& points, hkArrayBase<int>& indicesOut);
}

void hkVector2Util_convexHullVertices(const hkArrayBase<hkVector2f>& points, hkArray<hkVector2f>& hullOut) {
    hkArray<int, hkContainerTempAllocator> indices;
    indices.setSize(points.getSize());
    hkVector2Util::convexHullIndices(points, indices);
    hullOut.reserveExactly(indices.getSize());
    for (int i = 0; i < indices.getSize(); ++i) {
        hullOut.pushBackUnchecked(points[indices[i]]);
    }
}
}   // namespace ns_hkVector2Util_convexHullVertices
