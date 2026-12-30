// Functions of bspathfinding/BSPathingRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x1424c2730  bspathfinding/BSPathingRequest.cpp:428
namespace ns_BSPathingRequest_RemoveAvoidNodes {
class BSPathingAvoidNode {
public:
    enum AVOID_NODE_TYPE : int;

    unsigned char geometry[0x20];
    AVOID_NODE_TYPE type;
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator() : item(nullptr) {}
    explicit BSTArrayIterator(T* item) : item(item) {}
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }
    T* operator->() const { return item; }
    BSTArrayIterator& operator++() {
        ++item;
        return *this;
    }

    T* item;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    inline iterator begin() {
        if (!size)
            return iterator();
        return iterator(static_cast<T*>(this->data));
    }

    inline iterator end() {
        if (!size)
            return iterator();
        return iterator(static_cast<T*>(this->data) + size);
    }

    inline iterator RemoveAt(iterator position) {
        T* items = static_cast<T*>(this->data);
        const uint32_t index = static_cast<uint32_t>(position.item - items);
        if (size == 1) {
            if (items)
                size = 0;
        } else {
            MoveItems(items, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
        if (!size)
            return iterator();
        return iterator(static_cast<T*>(this->data) + index);
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArrayRefCounted : public BSTArray<T, Allocator> {
public:
    void DecRefCount();

private:
    long refCount;
};

class BSPathingAvoidNodeArray : public BSTArrayRefCounted<BSPathingAvoidNode> {};

class BSPathingRestrictions {
public:
    BSPathingAvoidNodeArray* avoidNodes;
};

class BSPathingRequest {
public:
    void RemoveAvoidNodes(BSPathingAvoidNode::AVOID_NODE_TYPE type);

private:
    unsigned char requestData[0x98];
    BSPathingRestrictions restrictions;
};

// src: reasoned name; removes all avoid nodes of the requested type.
void BSPathingRequest::RemoveAvoidNodes(BSPathingAvoidNode::AVOID_NODE_TYPE aeType) {
    BSPathingAvoidNodeArray* nodes = restrictions.avoidNodes;
    if (nodes) {
        for (BSPathingAvoidNodeArray::iterator position = nodes->begin(); nodes && position != nodes->end();) {
            if (position->type == aeType)
                position = nodes->RemoveAt(position);
            else
                ++position;
        }
        if (!restrictions.avoidNodes->size && restrictions.avoidNodes) {
            BSPathingAvoidNodeArray* emptyNodes = restrictions.avoidNodes;
            restrictions.avoidNodes = nullptr;
            emptyNodes->DecRefCount();
        }
    }
}
}   // namespace ns_BSPathingRequest_RemoveAvoidNodes

// @f4 0x1424c2c20  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_BSPathingAvoidNode {
struct BSPathingAvoidNode
{
    NiPoint3 kPosition;
    NiPoint3 kDirection;
    float fRadius;
    float fWeight;
    uint32_t uiID;
};

// Selects the avoid nodes registered under one identifier.
struct MatchAvoidNodeID
{
    const uint32_t* puiID;

    bool operator()(const BSPathingAvoidNode& arNode) const
    {
        return arNode.uiID == *puiID;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        const_iterator() : pPtr(0) {}
        const_iterator(T* apPtr) : pPtr(apPtr) {}
        const_iterator(const const_iterator& aRhs) : pPtr(aRhs.pPtr) {}
        ~const_iterator() {}

        const_iterator& operator=(const const_iterator& aRhs) { pPtr = aRhs.pPtr; return *this; }
        const T& operator*() const { return *pPtr; }
        const_iterator& operator++() { ++pPtr; return *this; }
        bool operator!=(const const_iterator& aRhs) const { return pPtr != aRhs.pPtr; }

        T* pPtr;
    };

    class iterator : public const_iterator {
    public:
        iterator() : const_iterator(0) {}
        iterator(T* apPtr) : const_iterator(apPtr) {}
        ~iterator() {}

        T& operator*() const { return *this->pPtr; }
        iterator& operator++() { ++this->pPtr; return *this; }
    };

    iterator begin() {
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data));
    }

    iterator end() {
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data) + this->size);
    }

    void Clear() {
        if (this->data) {
            this->size = 0;
        }
    }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount) {
        uint32_t moveCount = auiCount;
        uint32_t tail = this->size - auiIndex - auiCount;
        if (tail < moveCount)
            moveCount = tail;
        this->MoveItems(this->data, auiIndex, this->size - moveCount, moveCount, sizeof(T));
        this->size -= auiCount;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount) {
        if (auiCount == this->size) {
            Clear();
        } else {
            this->MoveItems(this->data, auiIndex, auiIndex + auiCount, this->size - auiIndex - auiCount, sizeof(T));
            this->size -= auiCount;
        }
    }

    iterator EraseFast(const_iterator aIter) {
        uint32_t index = static_cast<uint32_t>(aIter.pPtr - static_cast<T*>(this->data));
        RemoveFast(index, 1);
        if (this->size == 0)
            return iterator(0);
        return iterator(static_cast<T*>(this->data) + index);
    }

    iterator Erase(const_iterator aIter) {
        uint32_t index = static_cast<uint32_t>(aIter.pPtr - static_cast<T*>(this->data));
        Remove(index, 1);
        if (this->size == 0)
            return iterator(0);
        return iterator(static_cast<T*>(this->data) + index);
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 0x1424c2c20
template <class T, class Allocator>
template <class Functor>
void BSTArray<T, Allocator>::ConditionalRemove(const Functor& aFunctor, bool abRemoveFast) {
    iterator curr = begin();
    while (this != 0 && curr != end()) {
        if (aFunctor(*curr)) {
            if (abRemoveFast)
                curr = EraseFast(curr);
            else
                curr = Erase(curr);
        } else {
            ++curr;
        }
    }
}

template void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::ConditionalRemove(const MatchAvoidNodeID& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_BSPathingAvoidNode
