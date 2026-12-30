// Functions of bnet/ElementNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>
#include <vector>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <type_traits>
#include <utility>
#include <stdexcept>
#include <intrin.h>
#include <cstdint>
#include <atomic>
#include <stdarg.h>
#include <stddef.h>
#include <ctype.h>
#include "shared/StringView.h"

// @f4 0x142624d90
namespace ns_bnet_ElementNode_GetElementNodeArray_64 {
extern void std_vector_Reallocate_ElementNode(void* self, size_t newCap);
extern void std_vector_Reserve_ElementNode(void* self, size_t count);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

    template <class T, class Alloc>
    class vector {
    public:
        T* _Myfirst;
        T* _Mylast;
        T* _Myend;

        void clear() {
            if (_Myfirst != _Mylast) {
                _Mylast = _Myfirst;
            }
        }
        bool empty() const { return _Myfirst == _Mylast; }
        size_t size() const { return static_cast<size_t>(_Mylast - _Myfirst); }
        size_t capacity() const { return static_cast<size_t>(_Myend - _Myfirst); }

        void reserve(size_t count) {
            if (capacity() < count) {
                if (count > static_cast<size_t>(0x1fffffffffffffffULL)) {
                    _Xlength_error("vector<T> too long");
                }
                std_vector_Reallocate_ElementNode(this, count);
            }
        }

        void push_back(const T& val) {
            if (&val < _Mylast && _Myfirst <= &val) {
                size_t idx = static_cast<size_t>(&val - _Myfirst);
                if (_Mylast == _Myend) {
                    std_vector_Reserve_ElementNode(this, 1);
                }
                new (_Mylast) T(_Myfirst[idx]);
                ++_Mylast;
            } else {
                if (_Mylast == _Myend) {
                    std_vector_Reserve_ElementNode(this, 1);
                }
                new (_Mylast) T(val);
                ++_Mylast;
            }
        }
    };
}

namespace bnet {
    class ElementNode;
    template <class T> class CustomArrayAllocator { void* unk00; };
}

extern int bnet_ElementNode_GetNodeReference(const bnet::ElementNode* self, const char* path, const bnet::ElementNode** outNode, int expectedType);
struct Holder {
    void ReserveAndCopy(size_t newCap);
};

namespace bnet {
    namespace _impl {
        template <class T> class StdAllocator {};

        template <class T, class Alloc>
        class Array {
        public:
            Alloc m_alloc;
            size_t m_size;
            T* m_data;

            size_t Size() const { return m_size; }
            const T* Begin() const { return m_data; }
            const T* End() const { return m_data + m_size; }
        };

        template <class T, size_t N, bool B, class Alloc>
        class FixedVector {
        public:
            std::vector<T, Alloc> m_vec;
            size_t m_size;
            T m_inlineBuf[N];

            void Clear() {
                m_vec.clear();
                m_size = 0;
            }

            size_t Capacity() const {
                return !m_vec.empty() ? m_vec.capacity() : N;
            }

            void Reserve(size_t count) {
                if (count > Capacity()) {
                    m_vec.reserve(count);
                }
            }

            void PushBack(const T& val);
        };

        template <>
        inline void FixedVector<const ElementNode*, 64, true, StdAllocator<const ElementNode*> >::PushBack(const ElementNode* const& val) {
            if (!m_vec.empty()) {
                m_vec.push_back(val);
                m_size = m_vec.size();
            } else {
                size_t newSize = m_size + 1;
                if (newSize > 64) {
                    reinterpret_cast<Holder*>(this)->ReserveAndCopy(newSize);
                    m_vec.push_back(val);
                    m_size = m_vec.size();
                } else {
                    new (&m_inlineBuf[newSize - 1]) (const ElementNode*)(val);
                    ++m_size;
                }
            }
        }
    }

    class ElementNode {
    public:
        enum ErrorCode {
            kOk = 0
        };

        uint8_t unk00[0x28];
        _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> > m_children;
        uint8_t unk40[0x08];

        const _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> >& GetChildren() const {
            return m_children;
        }

        template <class VecT>
        ErrorCode GetElementNodeArray(const char* path, VecT& out) const;
    };

    // src: PDB 1.10.155
    template <>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray<_impl::FixedVector<const ElementNode*, 64, true, _impl::StdAllocator<const ElementNode*> > >(
        const char* path,
        _impl::FixedVector<const ElementNode*, 64, true, _impl::StdAllocator<const ElementNode*> >& out) const {
        out.Clear();
        const ElementNode* arrNode;
        ErrorCode err = static_cast<ErrorCode>(bnet_ElementNode_GetNodeReference(this, path, &arrNode, 2));
        if (err == kOk) {
            const ElementNode* it = arrNode->GetChildren().Begin();
            out.Reserve(arrNode->GetChildren().Size());
            for (; it != arrNode->GetChildren().End(); ++it) {
                out.PushBack(it);
            }
        }
        return err;
    }
}
}   // namespace ns_bnet_ElementNode_GetElementNodeArray_64

// @f4 0x1426266b0
namespace ns_bnet_ElementNode_GetChildren {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void* bnet_ElementNode_GetChildren(UnkObject* self) {
    return &self->unk28;
}
}   // namespace ns_bnet_ElementNode_GetChildren

// @f4 0x14262ee50
namespace ns_bnet_ElementNode_GetSubStringArray_40 {
struct ResponseValue {
  unsigned type;
  char metadata[20];
  StringView string;
  char children[32];
};
struct ArrayElements {
  size_t count;
  ResponseValue *items;
  ResponseValue *begin() const { return items; }
  ResponseValue *end() const { return items + count; }
};
struct ResponseNode {
  char header[48];
  ArrayElements elements;
};
int bnet_ElementNode_GetNodeReference(const ResponseNode *, const char *, const ResponseNode **,
                  unsigned);

struct ResponseStrings {
  StringView *first, *last, *limit;
  size_t count;
  StringView fixed[40];
  void std_vector_Reallocate_JsonSubString(size_t capacity);
  void std_vector_Reserve_JsonSubString(size_t additional);
  void bnet_impl_FixedVector_CopyStaticToDynamic_JsonSubString_40(size_t needed);

  void reserve(size_t size) {
    if (size > (first != last ? size_t(limit - first) : 40) &&
        size_t(limit - first) < size) {
      if (size > size_t(-1) / sizeof(StringView))
        std::_Xlength_error("vector<T> too long");
      std_vector_Reallocate_JsonSubString(size);
    }
  }
  void appendDynamic(const StringView &value) {
    if (&value < last && first <= &value) {
      const size_t index = &value - first;
      if (last == limit)
        std_vector_Reserve_JsonSubString(1);
      const StringView &existing = first[index];
      new (last) StringView(existing);
    } else {
      if (last == limit)
        std_vector_Reserve_JsonSubString(1);
      new (last) StringView(value);
    }
    ++last;
    count = last - first;
  }
  void push(const StringView &value) {
    if (first != last) {
      appendDynamic(value);
    } else {
      const size_t next = count + 1;
      if (next > 40) {
        bnet_impl_FixedVector_CopyStaticToDynamic_JsonSubString_40(next);
        appendDynamic(value);
      } else {
        new (fixed + (next - 1)) StringView(value);
        ++count;
      }
    }
  }
};
int bnet_ElementNode_GetSubStringArray_40(const ResponseNode *root, const char *key,
                  ResponseStrings *output) {
  if (output->first != output->last)
    output->last = output->first;
  output->count = 0;
  const ResponseNode *array;
  int result = bnet_ElementNode_GetNodeReference(root, key, &array, 2);
  if (result == 0) {
    ResponseValue *item = array->elements.begin();
    output->reserve(array->elements.count);
    for (; item != array->elements.end(); ++item) {
      if (item->type != 3)
        return 26;
      StringView value = item->string;
      output->push(value);
    }
  }
  return result;
}
}   // namespace ns_bnet_ElementNode_GetSubStringArray_40

// @f4 0x142630350
// Stand-in for the owner class until include/ defines it.
struct Owner {
    int value;
};

// Returns the object's value field.
int bnet_ElementNode_GetType(Owner* self) { return self->value; }

// @f4 0x142630360
namespace ns_bnet_ElementNode_GetValue {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* bnet_ElementNode_GetValue(UnkObject* self) {
    return &self->unk18;
}
}   // namespace ns_bnet_ElementNode_GetValue

// @f4 0x1426310c0
namespace ns_bnet_ElementNode_GetSubStringArray_16 {
struct ResponseValue {
  unsigned type;
  char metadata[20];
  StringView string;
  char children[32];
};
struct ArrayElements {
  size_t count;
  ResponseValue *items;
  ResponseValue *begin() const { return items; }
  ResponseValue *end() const { return items + count; }
};
struct ResponseNode {
  char header[48];
  ArrayElements elements;
};
int bnet_ElementNode_GetNodeReference(const ResponseNode *, const char *, const ResponseNode **,
                  unsigned);

struct ShortResponseStrings {
  StringView *first, *last, *limit;
  size_t count;
  StringView fixed[16];
  void std_vector_Reallocate_JsonSubString(size_t capacity);
  void std_vector_Reserve_JsonSubString(size_t additional);
  void bnet_impl_FixedVector_CopyStaticToDynamic_JsonSubString_16(size_t needed);

  void reserve(size_t size) {
    if (size > (first != last ? size_t(limit - first) : 16) &&
        size_t(limit - first) < size) {
      if (size > size_t(-1) / sizeof(StringView))
        std::_Xlength_error("vector<T> too long");
      std_vector_Reallocate_JsonSubString(size);
    }
  }
  void appendDynamic(const StringView &value) {
    if (&value < last && first <= &value) {
      const size_t index = &value - first;
      if (last == limit)
        std_vector_Reserve_JsonSubString(1);
      const StringView &existing = first[index];
      new (last) StringView(existing);
    } else {
      if (last == limit)
        std_vector_Reserve_JsonSubString(1);
      new (last) StringView(value);
    }
    ++last;
    count = last - first;
  }
  void push(const StringView &value) {
    if (first != last) {
      appendDynamic(value);
    } else {
      const size_t next = count + 1;
      if (next > 16) {
        bnet_impl_FixedVector_CopyStaticToDynamic_JsonSubString_16(next);
        appendDynamic(value);
      } else {
        new (fixed + (next - 1)) StringView(value);
        ++count;
      }
    }
  }
};
int bnet_ElementNode_GetSubStringArray_16(const ResponseNode *root, const char *key,
                  ShortResponseStrings *output) {
  if (output->first != output->last)
    output->last = output->first;
  output->count = 0;
  const ResponseNode *array;
  int result = bnet_ElementNode_GetNodeReference(root, key, &array, 2);
  if (result == 0) {
    ResponseValue *item = array->elements.begin();
    output->reserve(array->elements.count);
    for (; item != array->elements.end(); ++item) {
      if (item->type != 3)
        return 26;
      StringView value = item->string;
      output->push(value);
    }
  }
  return result;
}
}   // namespace ns_bnet_ElementNode_GetSubStringArray_16

// @f4 0x1426333f0
namespace ns_bnet_ElementNode_GetSubStringArray_8 {
struct ResponseValue {
  unsigned type;
  char metadata[20];
  StringView string;
  char children[32];
};
struct ArrayElements {
  size_t count;
  ResponseValue *items;
  ResponseValue *begin() const { return items; }
  ResponseValue *end() const { return items + count; }
};
struct ResponseNode {
  char header[48];
  ArrayElements elements;
};
int bnet_ElementNode_GetNodeReference(const ResponseNode *, const char *, const ResponseNode **,
                  unsigned);

struct SmallResponseStrings {
  StringView *first, *last, *limit;
  size_t count;
  StringView fixed[8];
  void std_vector_Reallocate_JsonSubString(size_t capacity);
  void std_vector_Reserve_JsonSubString(size_t additional);
  void bnet_impl_FixedVector_CopyStaticToDynamic_JsonSubString_8(size_t needed);

  void reserve(size_t size) {
    if (size > (first != last ? size_t(limit - first) : 8) &&
        size_t(limit - first) < size) {
      if (size > size_t(-1) / sizeof(StringView))
        std::_Xlength_error("vector<T> too long");
      std_vector_Reallocate_JsonSubString(size);
    }
  }
  void appendDynamic(const StringView &value) {
    if (&value < last && first <= &value) {
      const size_t index = &value - first;
      if (last == limit)
        std_vector_Reserve_JsonSubString(1);
      const StringView &existing = first[index];
      new (last) StringView(existing);
    } else {
      if (last == limit)
        std_vector_Reserve_JsonSubString(1);
      new (last) StringView(value);
    }
    ++last;
    count = last - first;
  }
  void push(const StringView &value) {
    if (first != last) {
      appendDynamic(value);
    } else {
      const size_t next = count + 1;
      if (next > 8) {
        bnet_impl_FixedVector_CopyStaticToDynamic_JsonSubString_8(next);
        appendDynamic(value);
      } else {
        new (fixed + (next - 1)) StringView(value);
        ++count;
      }
    }
  }
};
int bnet_ElementNode_GetSubStringArray_8(const ResponseNode *root, const char *key,
                  SmallResponseStrings *output) {
  if (output->first != output->last)
    output->last = output->first;
  output->count = 0;
  const ResponseNode *array;
  int result = bnet_ElementNode_GetNodeReference(root, key, &array, 2);
  if (result == 0) {
    ResponseValue *item = array->elements.begin();
    output->reserve(array->elements.count);
    for (; item != array->elements.end(); ++item) {
      if (item->type != 3)
        return 26;
      StringView value = item->string;
      output->push(value);
    }
  }
  return result;
}
}   // namespace ns_bnet_ElementNode_GetSubStringArray_8

// @f4 0x142662bd0
namespace ns_bnet_ElementNode_GetElementNodeArray_32 {
extern void std_vector_Reallocate_ElementNode(void* self, size_t newCap);
extern void std_vector_Reserve_ElementNode(void* self, size_t count);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

    template <class T, class Alloc>
    class vector {
    public:
        T* _Myfirst;
        T* _Mylast;
        T* _Myend;

        void clear() {
            if (_Myfirst != _Mylast) {
                _Mylast = _Myfirst;
            }
        }
        bool empty() const { return _Myfirst == _Mylast; }
        size_t size() const { return static_cast<size_t>(_Mylast - _Myfirst); }
        size_t capacity() const { return static_cast<size_t>(_Myend - _Myfirst); }

        void reserve(size_t count) {
            if (capacity() < count) {
                if (count > static_cast<size_t>(0x1fffffffffffffffULL)) {
                    _Xlength_error("vector<T> too long");
                }
                std_vector_Reallocate_ElementNode(this, count);
            }
        }

        void push_back(const T& val) {
            if (&val < _Mylast && _Myfirst <= &val) {
                size_t idx = static_cast<size_t>(&val - _Myfirst);
                if (_Mylast == _Myend) {
                    std_vector_Reserve_ElementNode(this, 1);
                }
                new (_Mylast) T(_Myfirst[idx]);
                ++_Mylast;
            } else {
                if (_Mylast == _Myend) {
                    std_vector_Reserve_ElementNode(this, 1);
                }
                new (_Mylast) T(val);
                ++_Mylast;
            }
        }
    };
}

namespace bnet {
    class ElementNode;
    template <class T> class CustomArrayAllocator { void* unk00; };
}

extern int bnet_ElementNode_GetNodeReference(const bnet::ElementNode* self, const char* path, const bnet::ElementNode** outNode, int expectedType);
struct Holder {
    void ReserveAndCopy(size_t newCap);
};

namespace bnet {
    namespace _impl {
        template <class T> class StdAllocator {};

        template <class T, class Alloc>
        class Array {
        public:
            Alloc m_alloc;
            size_t m_size;
            T* m_data;

            size_t Size() const { return m_size; }
            const T* Begin() const { return m_data; }
            const T* End() const { return m_data + m_size; }
        };

        template <class T, size_t N, bool B, class Alloc>
        class FixedVector {
        public:
            std::vector<T, Alloc> m_vec;
            size_t m_size;
            T m_inlineBuf[N];

            void Clear() {
                m_vec.clear();
                m_size = 0;
            }

            size_t Capacity() const {
                return !m_vec.empty() ? m_vec.capacity() : N;
            }

            void Reserve(size_t count) {
                if (count > Capacity()) {
                    m_vec.reserve(count);
                }
            }

            void PushBack(const T& val);
        };

        template <>
        inline void FixedVector<const ElementNode*, 32, true, StdAllocator<const ElementNode*> >::PushBack(const ElementNode* const& val) {
            if (!m_vec.empty()) {
                m_vec.push_back(val);
                m_size = m_vec.size();
            } else {
                size_t newSize = m_size + 1;
                if (newSize > 32) {
                    reinterpret_cast<Holder*>(this)->ReserveAndCopy(newSize);
                    m_vec.push_back(val);
                    m_size = m_vec.size();
                } else {
                    new (&m_inlineBuf[newSize - 1]) (const ElementNode*)(val);
                    ++m_size;
                }
            }
        }
    }

    class ElementNode {
    public:
        enum ErrorCode {
            kOk = 0
        };

        uint8_t unk00[0x28];
        _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> > m_children;
        uint8_t unk40[0x08];

        const _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> >& GetChildren() const {
            return m_children;
        }

        template <class VecT>
        ErrorCode GetElementNodeArray(const char* path, VecT& out) const;
    };

    // src: PDB 1.10.155
    template <>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray<_impl::FixedVector<const ElementNode*, 32, true, _impl::StdAllocator<const ElementNode*> > >(
        const char* path,
        _impl::FixedVector<const ElementNode*, 32, true, _impl::StdAllocator<const ElementNode*> >& out) const {
        out.Clear();
        const ElementNode* arrNode;
        ErrorCode err = static_cast<ErrorCode>(bnet_ElementNode_GetNodeReference(this, path, &arrNode, 2));
        if (err == kOk) {
            const ElementNode* it = arrNode->GetChildren().Begin();
            out.Reserve(arrNode->GetChildren().Size());
            for (; it != arrNode->GetChildren().End(); ++it) {
                out.PushBack(it);
            }
        }
        return err;
    }
}
}   // namespace ns_bnet_ElementNode_GetElementNodeArray_32

// @f4 0x142681ee0
namespace ns_bnet_ElementNode_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void bnet_impl_Array_dtor_ElementNode(void*);

void bnet_ElementNode_dtor(Object* apArg1)
{
    bnet_impl_Array_dtor_ElementNode(&apArg1->m28);
}
}   // namespace ns_bnet_ElementNode_dtor

// @f4 0x14268d5e0
namespace ns_bnet_ElementNode_GetElementNodeArray_bnet_impl_Vector_bnet_ElementNode {
namespace std {
// src: MSVC 2012 runtime
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

// A std::vector of pointers as MSVC 2012 writes it; its out-of-line members keep their addresses.
// src: MSVC 2012 <vector> (reserve, push_back, _Inside)
template <class T>
class Unknown_Vector {
public:
    size_t capacity() const { return m_pEnd - m_pFirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }

    void clear() { m_pLast = m_pFirst; }

    void reserve(size_t auiCount)
    {
        if (capacity() < auiCount) {
            if (max_size() < auiCount) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_Reallocate_ElementNode(auiCount);
        }
    }

    bool _Inside(const T* apValue) const { return apValue < m_pLast && m_pFirst <= apValue; }

    void push_back(const T& arValue)
    {
        if (_Inside(&arValue)) {
            size_t uiIndex = &arValue - m_pFirst;
            if (m_pLast == m_pEnd) {
                std_vector_Reserve_ElementNode(1);
            }
            ::new (m_pLast) T(m_pFirst[uiIndex]);
            ++m_pLast;
        } else {
            if (m_pLast == m_pEnd) {
                std_vector_Reserve_ElementNode(1);
            }
            ::new (m_pLast) T(arValue);
            ++m_pLast;
        }
    }

    // vector::_Reallocate.
    void std_vector_Reallocate_ElementNode(size_t auiCount);
    // vector::_Reserve.
    void std_vector_Reserve_ElementNode(size_t auiCount);

    T* m_pFirst;
    T* m_pLast;
    T* m_pEnd;
};

namespace bnet {

// One element of a parsed reply.  src: bnet SDK (mangled names), layout from the code
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Finds the named child element of the given kind.
    ErrorCode GetNodeReference(const char* apName, const ElementNode*& arpChild, int aiKind) const;

    // Collects the children of the named array element (ElementNode::GetElementNodeArray for a std::vector).
    ErrorCode GetElementNodeArray(const char* apName, Unknown_Vector<const ElementNode*>& arNodes) const;

    // The children of an array element.
    struct Children {
        const ElementNode* begin() const { return pData; }
        const ElementNode* end() const { return pData + uiCount; }
        size_t size() const { return uiCount; }

        size_t uiCount;             // 30
        const ElementNode* pData;   // 38
    };

    char acHeader[0x30];
    Children m_kChildren;           // 30
    uint64_t m_uiUnused40;
};

// Collects the children of the named array element.
// src: reasoned from the code (bnet SDK ElementNode::GetElementNodeArray<std::vector>)
ElementNode::ErrorCode ElementNode::GetElementNodeArray(const char* apName, Unknown_Vector<const ElementNode*>& arNodes) const
{
    arNodes.clear();
    const ElementNode* pArray;
    ErrorCode eResult = GetNodeReference(apName, pArray, 2);
    if (eResult == kOK) {
        const ElementNode* pChild = pArray->m_kChildren.begin();
        arNodes.reserve(pArray->m_kChildren.size());
        for (; pChild != pArray->m_kChildren.end(); ++pChild) {
            arNodes.push_back(pChild);
        }
    }
    return eResult;
}

}  // namespace bnet
}   // namespace ns_bnet_ElementNode_GetElementNodeArray_bnet_impl_Vector_bnet_ElementNode

// @f4 0x142692a70
namespace ns_bnet_ElementNode_GetElementNodeArray_5 {
extern void std_vector_Reallocate_ElementNode(void* self, size_t newCap);
extern void std_vector_Reserve_ElementNode(void* self, size_t count);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

    template <class T, class Alloc>
    class vector {
    public:
        T* _Myfirst;
        T* _Mylast;
        T* _Myend;

        void clear() {
            if (_Myfirst != _Mylast) {
                _Mylast = _Myfirst;
            }
        }
        bool empty() const { return _Myfirst == _Mylast; }
        size_t size() const { return static_cast<size_t>(_Mylast - _Myfirst); }
        size_t capacity() const { return static_cast<size_t>(_Myend - _Myfirst); }

        void reserve(size_t count) {
            if (capacity() < count) {
                if (count > static_cast<size_t>(0x1fffffffffffffffULL)) {
                    _Xlength_error("vector<T> too long");
                }
                std_vector_Reallocate_ElementNode(this, count);
            }
        }

        void push_back(const T& val) {
            if (&val < _Mylast && _Myfirst <= &val) {
                size_t idx = static_cast<size_t>(&val - _Myfirst);
                if (_Mylast == _Myend) {
                    std_vector_Reserve_ElementNode(this, 1);
                }
                new (_Mylast) T(_Myfirst[idx]);
                ++_Mylast;
            } else {
                if (_Mylast == _Myend) {
                    std_vector_Reserve_ElementNode(this, 1);
                }
                new (_Mylast) T(val);
                ++_Mylast;
            }
        }
    };
}

namespace bnet {
    class ElementNode;
    template <class T> class CustomArrayAllocator { void* unk00; };
}

extern int bnet_ElementNode_GetNodeReference(const bnet::ElementNode* self, const char* path, const bnet::ElementNode** outNode, int expectedType);
extern void bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_5(void* self, size_t newCap);

namespace bnet {
    namespace _impl {
        template <class T> class StdAllocator {};

        template <class T, class Alloc>
        class Array {
        public:
            Alloc m_alloc;
            size_t m_size;
            T* m_data;

            size_t Size() const { return m_size; }
            const T* Begin() const { return m_data; }
            const T* End() const { return m_data + m_size; }
        };

        template <class T, size_t N, bool B, class Alloc>
        class FixedVector {
        public:
            std::vector<T, Alloc> m_vec;
            size_t m_size;
            T m_inlineBuf[N];

            void Clear() {
                m_vec.clear();
                m_size = 0;
            }

            size_t Capacity() const {
                return !m_vec.empty() ? m_vec.capacity() : N;
            }

            void Reserve(size_t count) {
                if (count > Capacity()) {
                    m_vec.reserve(count);
                }
            }

            void PushBack(const T& val);
        };

        template <>
        inline void FixedVector<const ElementNode*, 5, true, StdAllocator<const ElementNode*> >::PushBack(const ElementNode* const& val) {
            if (!m_vec.empty()) {
                m_vec.push_back(val);
                m_size = m_vec.size();
            } else {
                size_t newSize = m_size + 1;
                if (newSize > 5) {
                    bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_5(this, newSize);
                    m_vec.push_back(val);
                    m_size = m_vec.size();
                } else {
                    new (&m_inlineBuf[newSize - 1]) (const ElementNode*)(val);
                    ++m_size;
                }
            }
        }
    }

    class ElementNode {
    public:
        enum ErrorCode {
            kOk = 0
        };

        uint8_t unk00[0x28];
        _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> > m_children;
        uint8_t unk40[0x08];

        const _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> >& GetChildren() const {
            return m_children;
        }

        template <class VecT>
        ErrorCode GetElementNodeArray(const char* path, VecT& out) const;
    };

    // src: PDB 1.10.155
    template <>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray<_impl::FixedVector<const ElementNode*, 5, true, _impl::StdAllocator<const ElementNode*> > >(
        const char* path,
        _impl::FixedVector<const ElementNode*, 5, true, _impl::StdAllocator<const ElementNode*> >& out) const {
        out.Clear();
        const ElementNode* arrNode;
        ErrorCode err = static_cast<ErrorCode>(bnet_ElementNode_GetNodeReference(this, path, &arrNode, 2));
        if (err == kOk) {
            const ElementNode* it = arrNode->GetChildren().Begin();
            out.Reserve(arrNode->GetChildren().Size());
            for (; it != arrNode->GetChildren().End(); ++it) {
                out.PushBack(it);
            }
        }
        return err;
    }
}
}   // namespace ns_bnet_ElementNode_GetElementNodeArray_5

// @f4 0x142696580
namespace ns_bnet_ElementNode_GetKey {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* bnet_ElementNode_GetKey(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_bnet_ElementNode_GetKey

// @f4 0x142699870
namespace ns_bnet_ElementNode_GetElementNodeArray {
extern void std_vector_Reallocate_ElementNode(void* self, size_t newCap);
extern void std_vector_Reserve_ElementNode(void* self, size_t count);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

    template <class T, class Alloc>
    class vector {
    public:
        T* _Myfirst;
        T* _Mylast;
        T* _Myend;

        void clear() {
            if (_Myfirst != _Mylast) {
                _Mylast = _Myfirst;
            }
        }
        bool empty() const { return _Myfirst == _Mylast; }
        size_t size() const { return static_cast<size_t>(_Mylast - _Myfirst); }
        size_t capacity() const { return static_cast<size_t>(_Myend - _Myfirst); }

        void reserve(size_t count) {
            if (capacity() < count) {
                if (count > static_cast<size_t>(0x1fffffffffffffffULL)) {
                    _Xlength_error("vector<T> too long");
                }
                std_vector_Reallocate_ElementNode(this, count);
            }
        }

        void push_back(const T& val) {
            if (&val < _Mylast && _Myfirst <= &val) {
                size_t idx = static_cast<size_t>(&val - _Myfirst);
                if (_Mylast == _Myend) {
                    std_vector_Reserve_ElementNode(this, 1);
                }
                new (_Mylast) T(_Myfirst[idx]);
                ++_Mylast;
            } else {
                if (_Mylast == _Myend) {
                    std_vector_Reserve_ElementNode(this, 1);
                }
                new (_Mylast) T(val);
                ++_Mylast;
            }
        }
    };
}

namespace bnet {
    class ElementNode;
    template <class T> class CustomArrayAllocator { void* unk00; };
}

extern int bnet_ElementNode_GetNodeReference(const bnet::ElementNode* self, const char* path, const bnet::ElementNode** outNode, int expectedType);
struct Holder {
    void ReserveAndCopy(size_t newCap);
};

namespace bnet {
    namespace _impl {
        template <class T> class StdAllocator {};

        template <class T, class Alloc>
        class Array {
        public:
            Alloc m_alloc;
            size_t m_size;
            T* m_data;

            size_t Size() const { return m_size; }
            const T* Begin() const { return m_data; }
            const T* End() const { return m_data + m_size; }
        };

        template <class T, size_t N, bool B, class Alloc>
        class FixedVector {
        public:
            std::vector<T, Alloc> m_vec;
            size_t m_size;
            T m_inlineBuf[N];

            void Clear() {
                m_vec.clear();
                m_size = 0;
            }

            size_t Capacity() const {
                return !m_vec.empty() ? m_vec.capacity() : N;
            }

            void Reserve(size_t count) {
                if (count > Capacity()) {
                    m_vec.reserve(count);
                }
            }

            void PushBack(const T& val);
        };

        template <>
        inline void FixedVector<const ElementNode*, 1, true, StdAllocator<const ElementNode*> >::PushBack(const ElementNode* const& val) {
            if (!m_vec.empty()) {
                m_vec.push_back(val);
                m_size = m_vec.size();
            } else {
                size_t newSize = m_size + 1;
                if (newSize > 1) {
                    reinterpret_cast<Holder*>(this)->ReserveAndCopy(newSize);
                    m_vec.push_back(val);
                    m_size = m_vec.size();
                } else {
                    new (&m_inlineBuf[newSize - 1]) (const ElementNode*)(val);
                    ++m_size;
                }
            }
        }
    }

    class ElementNode {
    public:
        enum ErrorCode {
            kOk = 0
        };

        uint8_t unk00[0x28];
        _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> > m_children;
        uint8_t unk40[0x08];

        const _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> >& GetChildren() const {
            return m_children;
        }

        template <class VecT>
        ErrorCode GetElementNodeArray(const char* path, VecT& out) const;
    };

    // src: PDB 1.10.155
    template <>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray<_impl::FixedVector<const ElementNode*, 1, true, _impl::StdAllocator<const ElementNode*> > >(
        const char* path,
        _impl::FixedVector<const ElementNode*, 1, true, _impl::StdAllocator<const ElementNode*> >& out) const {
        out.Clear();
        const ElementNode* arrNode;
        ErrorCode err = static_cast<ErrorCode>(bnet_ElementNode_GetNodeReference(this, path, &arrNode, 2));
        if (err == kOk) {
            const ElementNode* it = arrNode->GetChildren().Begin();
            out.Reserve(arrNode->GetChildren().Size());
            for (; it != arrNode->GetChildren().End(); ++it) {
                out.PushBack(it);
            }
        }
        return err;
    }
}
}   // namespace ns_bnet_ElementNode_GetElementNodeArray

// @f4 0x14269f290
// An element of the owner's table; each one points back at the owner's shared value.
struct UnkEntry1426
{
    unsigned char ucPad[0x40];  // 0x00
    void* pShared;              // 0x40
};

// A counted table of entries.
struct UnkTable1426
{
    unsigned __int64 unk00;       // 0x00
    unsigned __int64 uiCount;     // 0x08
    UnkEntry1426* pEntries;       // 0x10

    UnkEntry1426* begin() { return pEntries; }
    UnkEntry1426* end() { return pEntries + uiCount; }

    void bnet_impl_Array_clear_ElementNode_CustomArrayAllocator_2(void* const* appShared, void* apArg);
};

class UnkOwner1426
{
public:
    void bnet_ElementNode_AllocateChildren(void* apArg);

    unsigned char ucPad[0x28];  // 0x00
    UnkTable1426 kTable;        // 0x28
    void* pShared;              // 0x40
};

// src: PC_PDB_2019 0x14269f290
void UnkOwner1426::bnet_ElementNode_AllocateChildren(void* apArg)
{
    kTable.bnet_impl_Array_clear_ElementNode_CustomArrayAllocator_2(&pShared, apArg);
    for (UnkEntry1426* pIter = kTable.begin(), *pEnd = kTable.end(); pIter != pEnd; ++pIter)
        pIter->pShared = pShared;
}

// @f4 0x14269f780
namespace ns_bnet_ElementNode_GetBool {
struct Object
{
    unsigned char m0; // +0x0
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern const char str_true[];

extern "C" void* bnet_impl_StringUtil_CodePointLength_char(const char*);
extern "C" int bnet_impl_StringUtil_Compare_char_uint64(void*, const char*, void*);
extern "C" int bnet_ElementNode_GetNodeValue(void*, void*, void*, int);

int bnet_ElementNode_GetBool(void* apArg1, void* apArg2, Object* apArg3)
{
    StackObj20 tmp;
    tmp.m0 = 0;
    tmp.m8 = 0;
    int result = bnet_ElementNode_GetNodeValue(apArg1, apArg2, &tmp, 5);
    if (result == 0)
    {
        apArg3->m0 = (tmp.m8 == bnet_impl_StringUtil_CodePointLength_char(str_true) && bnet_impl_StringUtil_Compare_char_uint64(tmp.m0, str_true, tmp.m8) == 0) ? 1 : 0;
    }
    return result;
}
}   // namespace ns_bnet_ElementNode_GetBool

// @f4 0x14269fb10
void bnet_ElementNode_GetNodeReference(void*, void*, void*, int);

void bnet_ElementNode_GetNode(void* apArg1, void* apArg2, void* apArg3)
{
    bnet_ElementNode_GetNodeReference(apArg1, apArg2, apArg3, 1);
}

// @f4 0x14269fe80
namespace ns_bnet_ElementNode_GetNumberAsString {
struct Pair {
    void* a;
    void* b;
};
void* bnet_ElementNode_GetNodeValue(void* object, void* key, Pair* out, uint32_t kind);

// Runs bnet_ElementNode_GetNodeValue for kind 4 into a cleared pair, then copies it out, returning its result.
void* bnet_ElementNode_GetNumberAsString(void* object, void* key, Pair* out)
{
    Pair result = {};
    void* found = bnet_ElementNode_GetNodeValue(object, key, &result, 4);
    *out = result;
    return found;
}
}   // namespace ns_bnet_ElementNode_GetNumberAsString

// @f4 0x14269fec0
namespace ns_bnet_ElementNode_GetObjectAsString {
// A range given by its two ends.
struct Range {
    Range() : first(0), last(0) {}

    void* first;
    void* last;
};

// The result a lookup fills in.
struct LookupResult {
    void* begin;
    void* current;
    uint64_t unknown10;
    void* match;
    bool done;
};

int32_t bnet_ElementNode_GetNodeValue(void* source, void* key, Range* range, uint32_t count);
void bnet_impl_detail_FixedString_Append_1000_uint64(LookupResult* result, void* first, void* last);

// Finds the range for key and resets result to walk it; returns the lookup's error code.
int32_t bnet_ElementNode_GetObjectAsString(void* source, void* key, LookupResult* result)
{
    Range range;
    int32_t error = bnet_ElementNode_GetNodeValue(source, key, &range, 1);
    if (error == 0) {
        result->match = 0;
        result->done = false;
        void** start = &result->begin;
        result->current = *start;
        bnet_impl_detail_FixedString_Append_1000_uint64(result, range.first, range.last);
    }
    return error;
}
}   // namespace ns_bnet_ElementNode_GetObjectAsString

// @f4 0x1426a0030
namespace ns_bnet_ElementNode_GetString {
struct Pair {
    void* a;
    void* b;
};
void* bnet_ElementNode_GetNodeValue(void* object, void* key, Pair* out, uint32_t kind);

// Runs bnet_ElementNode_GetNodeValue for kind 3 into a cleared pair, then copies it out, returning its result.
void* bnet_ElementNode_GetString(void* object, void* key, Pair* out)
{
    Pair result = {};
    void* found = bnet_ElementNode_GetNodeValue(object, key, &result, 3);
    *out = result;
    return found;
}
}   // namespace ns_bnet_ElementNode_GetString

// @f4 0x1426a01f0
namespace ns_bnet_ElementNode_TokenizeString {
struct StringSlice {
  const char *begin;
  size_t length;
};
struct TokenList;
extern size_t bnet_impl_StringUtil_CodePointLength_char(const char *);
extern void bnet_impl_FixedVector_CopyStaticToDynamic_BasicSubString(TokenList *, size_t);
extern void std_vector_Reserve_BasicSubString_char(TokenList *, size_t);

struct TokenList {
  StringSlice *first, *last, *limit;
  size_t count;
  StringSlice local[10];

  void appendHeap(const StringSlice &value) {
    if (&value < last && first <= &value) {
      size_t index = &value - first;
      if (last == limit)
        std_vector_Reserve_BasicSubString_char(this, 1);
      const StringSlice &item = first[index];
      ::new (last) StringSlice(item);
    } else {
      if (last == limit)
        std_vector_Reserve_BasicSubString_char(this, 1);
      ::new (last) StringSlice(value);
    }
    ++last;
  }

  void append(const StringSlice &value) {
    if (first != last) {
      appendHeap(value);
      count = last - first;
    } else {
      size_t required = count + 1;
      if (required > 10) {
        bnet_impl_FixedVector_CopyStaticToDynamic_BasicSubString(this, required);
        appendHeap(value);
        count = last - first;
      } else {
        ::new (local + (required - 1)) StringSlice(value);
        ++count;
      }
    }
  }
};

void bnet_ElementNode_TokenizeString(const char *text, char delimiter, TokenList &tokens) {
  size_t start = 0, index = 0;
  if (tokens.first != tokens.last)
    tokens.last = tokens.first;
  tokens.count = 0;
  for (; index < bnet_impl_StringUtil_CodePointLength_char(text); ++index) {
    if (text[index] == delimiter) {
      StringSlice token = {text + start, index - start};
      tokens.append(token);
      start = index + 1;
    }
  }
  if (index != start) {
    StringSlice tail = {text + start, index - start};
    tokens.append(tail);
  }
}
}   // namespace ns_bnet_ElementNode_TokenizeString

// @f4 0x1426a1330
namespace ns_bnet_ElementNode_GetElementNodeArray_10 {
extern void std_vector_Reallocate_ElementNode(void* self, size_t newCap);
extern void std_vector_Reserve_ElementNode(void* self, size_t count);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

    template <class T, class Alloc>
    class vector {
    public:
        T* _Myfirst;
        T* _Mylast;
        T* _Myend;

        void clear() {
            if (_Myfirst != _Mylast) {
                _Mylast = _Myfirst;
            }
        }
        bool empty() const { return _Myfirst == _Mylast; }
        size_t size() const { return static_cast<size_t>(_Mylast - _Myfirst); }
        size_t capacity() const { return static_cast<size_t>(_Myend - _Myfirst); }

        void reserve(size_t count) {
            if (capacity() < count) {
                if (count > static_cast<size_t>(0x1fffffffffffffffULL)) {
                    _Xlength_error("vector<T> too long");
                }
                std_vector_Reallocate_ElementNode(this, count);
            }
        }

        void push_back(const T& val) {
            if (&val < _Mylast && _Myfirst <= &val) {
                size_t idx = static_cast<size_t>(&val - _Myfirst);
                if (_Mylast == _Myend) {
                    std_vector_Reserve_ElementNode(this, 1);
                }
                new (_Mylast) T(_Myfirst[idx]);
                ++_Mylast;
            } else {
                if (_Mylast == _Myend) {
                    std_vector_Reserve_ElementNode(this, 1);
                }
                new (_Mylast) T(val);
                ++_Mylast;
            }
        }
    };
}

namespace bnet {
    class ElementNode;
    template <class T> class CustomArrayAllocator { void* unk00; };
}

extern int bnet_ElementNode_GetNodeReference(const bnet::ElementNode* self, const char* path, const bnet::ElementNode** outNode, int expectedType);
extern void bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_10(void* self, size_t newCap);

namespace bnet {
    namespace _impl {
        template <class T> class StdAllocator {};

        template <class T, class Alloc>
        class Array {
        public:
            Alloc m_alloc;
            size_t m_size;
            T* m_data;

            size_t Size() const { return m_size; }
            const T* Begin() const { return m_data; }
            const T* End() const { return m_data + m_size; }
        };

        template <class T, size_t N, bool B, class Alloc>
        class FixedVector {
        public:
            std::vector<T, Alloc> m_vec;
            size_t m_size;
            T m_inlineBuf[N];

            void Clear() {
                m_vec.clear();
                m_size = 0;
            }

            size_t Capacity() const {
                return !m_vec.empty() ? m_vec.capacity() : N;
            }

            void Reserve(size_t count) {
                if (count > Capacity()) {
                    m_vec.reserve(count);
                }
            }

            void PushBack(const T& val);
        };

        template <>
        inline void FixedVector<const ElementNode*, 10, true, StdAllocator<const ElementNode*> >::PushBack(const ElementNode* const& val) {
            if (!m_vec.empty()) {
                m_vec.push_back(val);
                m_size = m_vec.size();
            } else {
                size_t newSize = m_size + 1;
                if (newSize > 10) {
                    bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_10(this, newSize);
                    m_vec.push_back(val);
                    m_size = m_vec.size();
                } else {
                    new (&m_inlineBuf[newSize - 1]) (const ElementNode*)(val);
                    ++m_size;
                }
            }
        }
    }

    class ElementNode {
    public:
        enum ErrorCode {
            kOk = 0
        };

        uint8_t unk00[0x28];
        _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> > m_children;
        uint8_t unk40[0x08];

        const _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> >& GetChildren() const {
            return m_children;
        }

        template <class VecT>
        ErrorCode GetElementNodeArray(const char* path, VecT& out) const;
    };

    // src: PDB 1.10.155
    template <>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray<_impl::FixedVector<const ElementNode*, 10, true, _impl::StdAllocator<const ElementNode*> > >(
        const char* path,
        _impl::FixedVector<const ElementNode*, 10, true, _impl::StdAllocator<const ElementNode*> >& out) const {
        out.Clear();
        const ElementNode* arrNode;
        ErrorCode err = static_cast<ErrorCode>(bnet_ElementNode_GetNodeReference(this, path, &arrNode, 2));
        if (err == kOk) {
            const ElementNode* it = arrNode->GetChildren().Begin();
            out.Reserve(arrNode->GetChildren().Size());
            for (; it != arrNode->GetChildren().End(); ++it) {
                out.PushBack(it);
            }
        }
        return err;
    }
}
}   // namespace ns_bnet_ElementNode_GetElementNodeArray_10

// @f4 0x1426a1500
namespace ns_bnet_ElementNode_GetElementNodeArray_16 {
extern void std_vector_Reallocate_ElementNode(void* self, size_t newCap);
extern void std_vector_Reserve_ElementNode(void* self, size_t count);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

    template <class T, class Alloc>
    class vector {
    public:
        T* _Myfirst;
        T* _Mylast;
        T* _Myend;

        void clear() {
            if (_Myfirst != _Mylast) {
                _Mylast = _Myfirst;
            }
        }
        bool empty() const { return _Myfirst == _Mylast; }
        size_t size() const { return static_cast<size_t>(_Mylast - _Myfirst); }
        size_t capacity() const { return static_cast<size_t>(_Myend - _Myfirst); }

        void reserve(size_t count) {
            if (capacity() < count) {
                if (count > static_cast<size_t>(0x1fffffffffffffffULL)) {
                    _Xlength_error("vector<T> too long");
                }
                std_vector_Reallocate_ElementNode(this, count);
            }
        }

        void push_back(const T& val) {
            if (&val < _Mylast && _Myfirst <= &val) {
                size_t idx = static_cast<size_t>(&val - _Myfirst);
                if (_Mylast == _Myend) {
                    std_vector_Reserve_ElementNode(this, 1);
                }
                new (_Mylast) T(_Myfirst[idx]);
                ++_Mylast;
            } else {
                if (_Mylast == _Myend) {
                    std_vector_Reserve_ElementNode(this, 1);
                }
                new (_Mylast) T(val);
                ++_Mylast;
            }
        }
    };
}

namespace bnet {
    class ElementNode;
    template <class T> class CustomArrayAllocator { void* unk00; };
}

extern int bnet_ElementNode_GetNodeReference(const bnet::ElementNode* self, const char* path, const bnet::ElementNode** outNode, int expectedType);
struct Holder {
    void ReserveAndCopy(size_t newCap);
};

namespace bnet {
    namespace _impl {
        template <class T> class StdAllocator {};

        template <class T, class Alloc>
        class Array {
        public:
            Alloc m_alloc;
            size_t m_size;
            T* m_data;

            size_t Size() const { return m_size; }
            const T* Begin() const { return m_data; }
            const T* End() const { return m_data + m_size; }
        };

        template <class T, size_t N, bool B, class Alloc>
        class FixedVector {
        public:
            std::vector<T, Alloc> m_vec;
            size_t m_size;
            T m_inlineBuf[N];

            void Clear() {
                m_vec.clear();
                m_size = 0;
            }

            size_t Capacity() const {
                return !m_vec.empty() ? m_vec.capacity() : N;
            }

            void Reserve(size_t count) {
                if (count > Capacity()) {
                    m_vec.reserve(count);
                }
            }

            void PushBack(const T& val);
        };

        template <>
        inline void FixedVector<const ElementNode*, 16, true, StdAllocator<const ElementNode*> >::PushBack(const ElementNode* const& val) {
            if (!m_vec.empty()) {
                m_vec.push_back(val);
                m_size = m_vec.size();
            } else {
                size_t newSize = m_size + 1;
                if (newSize > 16) {
                    reinterpret_cast<Holder*>(this)->ReserveAndCopy(newSize);
                    m_vec.push_back(val);
                    m_size = m_vec.size();
                } else {
                    new (&m_inlineBuf[newSize - 1]) (const ElementNode*)(val);
                    ++m_size;
                }
            }
        }
    }

    class ElementNode {
    public:
        enum ErrorCode {
            kOk = 0
        };

        uint8_t unk00[0x28];
        _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> > m_children;
        uint8_t unk40[0x08];

        const _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> >& GetChildren() const {
            return m_children;
        }

        template <class VecT>
        ErrorCode GetElementNodeArray(const char* path, VecT& out) const;
    };

    // src: PDB 1.10.155
    template <>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray<_impl::FixedVector<const ElementNode*, 16, true, _impl::StdAllocator<const ElementNode*> > >(
        const char* path,
        _impl::FixedVector<const ElementNode*, 16, true, _impl::StdAllocator<const ElementNode*> >& out) const {
        out.Clear();
        const ElementNode* arrNode;
        ErrorCode err = static_cast<ErrorCode>(bnet_ElementNode_GetNodeReference(this, path, &arrNode, 2));
        if (err == kOk) {
            const ElementNode* it = arrNode->GetChildren().Begin();
            out.Reserve(arrNode->GetChildren().Size());
            for (; it != arrNode->GetChildren().End(); ++it) {
                out.PushBack(it);
            }
        }
        return err;
    }
}
}   // namespace ns_bnet_ElementNode_GetElementNodeArray_16

// @f4 0x1426a16d0
namespace ns_bnet_ElementNode_GetElementNodeArray_20 {
extern void std_vector_Reallocate_ElementNode(void* self, size_t newCap);
extern void std_vector_Reserve_ElementNode(void* self, size_t count);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

    template <class T, class Alloc>
    class vector {
    public:
        T* _Myfirst;
        T* _Mylast;
        T* _Myend;

        void clear() {
            if (_Myfirst != _Mylast) {
                _Mylast = _Myfirst;
            }
        }
        bool empty() const { return _Myfirst == _Mylast; }
        size_t size() const { return static_cast<size_t>(_Mylast - _Myfirst); }
        size_t capacity() const { return static_cast<size_t>(_Myend - _Myfirst); }

        void reserve(size_t count) {
            if (capacity() < count) {
                if (count > static_cast<size_t>(0x1fffffffffffffffULL)) {
                    _Xlength_error("vector<T> too long");
                }
                std_vector_Reallocate_ElementNode(this, count);
            }
        }

        void push_back(const T& val) {
            if (&val < _Mylast && _Myfirst <= &val) {
                size_t idx = static_cast<size_t>(&val - _Myfirst);
                if (_Mylast == _Myend) {
                    std_vector_Reserve_ElementNode(this, 1);
                }
                new (_Mylast) T(_Myfirst[idx]);
                ++_Mylast;
            } else {
                if (_Mylast == _Myend) {
                    std_vector_Reserve_ElementNode(this, 1);
                }
                new (_Mylast) T(val);
                ++_Mylast;
            }
        }
    };
}

namespace bnet {
    class ElementNode;
    template <class T> class CustomArrayAllocator { void* unk00; };
}

extern int bnet_ElementNode_GetNodeReference(const bnet::ElementNode* self, const char* path, const bnet::ElementNode** outNode, int expectedType);
struct Holder {
    void ReserveAndCopy(size_t newCap);
};

namespace bnet {
    namespace _impl {
        template <class T> class StdAllocator {};

        template <class T, class Alloc>
        class Array {
        public:
            Alloc m_alloc;
            size_t m_size;
            T* m_data;

            size_t Size() const { return m_size; }
            const T* Begin() const { return m_data; }
            const T* End() const { return m_data + m_size; }
        };

        template <class T, size_t N, bool B, class Alloc>
        class FixedVector {
        public:
            std::vector<T, Alloc> m_vec;
            size_t m_size;
            T m_inlineBuf[N];

            void Clear() {
                m_vec.clear();
                m_size = 0;
            }

            size_t Capacity() const {
                return !m_vec.empty() ? m_vec.capacity() : N;
            }

            void Reserve(size_t count) {
                if (count > Capacity()) {
                    m_vec.reserve(count);
                }
            }

            void PushBack(const T& val);
        };

        template <>
        inline void FixedVector<const ElementNode*, 20, true, StdAllocator<const ElementNode*> >::PushBack(const ElementNode* const& val) {
            if (!m_vec.empty()) {
                m_vec.push_back(val);
                m_size = m_vec.size();
            } else {
                size_t newSize = m_size + 1;
                if (newSize > 20) {
                    reinterpret_cast<Holder*>(this)->ReserveAndCopy(newSize);
                    m_vec.push_back(val);
                    m_size = m_vec.size();
                } else {
                    new (&m_inlineBuf[newSize - 1]) (const ElementNode*)(val);
                    ++m_size;
                }
            }
        }
    }

    class ElementNode {
    public:
        enum ErrorCode {
            kOk = 0
        };

        uint8_t unk00[0x28];
        _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> > m_children;
        uint8_t unk40[0x08];

        const _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> >& GetChildren() const {
            return m_children;
        }

        template <class VecT>
        ErrorCode GetElementNodeArray(const char* path, VecT& out) const;
    };

    // src: PDB 1.10.155
    template <>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray<_impl::FixedVector<const ElementNode*, 20, true, _impl::StdAllocator<const ElementNode*> > >(
        const char* path,
        _impl::FixedVector<const ElementNode*, 20, true, _impl::StdAllocator<const ElementNode*> >& out) const {
        out.Clear();
        const ElementNode* arrNode;
        ErrorCode err = static_cast<ErrorCode>(bnet_ElementNode_GetNodeReference(this, path, &arrNode, 2));
        if (err == kOk) {
            const ElementNode* it = arrNode->GetChildren().Begin();
            out.Reserve(arrNode->GetChildren().Size());
            for (; it != arrNode->GetChildren().End(); ++it) {
                out.PushBack(it);
            }
        }
        return err;
    }
}
}   // namespace ns_bnet_ElementNode_GetElementNodeArray_20

// @f4 0x1426a18a0
namespace ns_bnet_ElementNode_GetElementNodeArray_25 {
extern void std_vector_Reallocate_ElementNode(void* self, size_t newCap);
extern void std_vector_Reserve_ElementNode(void* self, size_t count);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

    template <class T, class Alloc>
    class vector {
    public:
        T* _Myfirst;
        T* _Mylast;
        T* _Myend;

        void clear() {
            if (_Myfirst != _Mylast) {
                _Mylast = _Myfirst;
            }
        }
        bool empty() const { return _Myfirst == _Mylast; }
        size_t size() const { return static_cast<size_t>(_Mylast - _Myfirst); }
        size_t capacity() const { return static_cast<size_t>(_Myend - _Myfirst); }

        void reserve(size_t count) {
            if (capacity() < count) {
                if (count > static_cast<size_t>(0x1fffffffffffffffULL)) {
                    _Xlength_error("vector<T> too long");
                }
                std_vector_Reallocate_ElementNode(this, count);
            }
        }

        void push_back(const T& val) {
            if (&val < _Mylast && _Myfirst <= &val) {
                size_t idx = static_cast<size_t>(&val - _Myfirst);
                if (_Mylast == _Myend) {
                    std_vector_Reserve_ElementNode(this, 1);
                }
                new (_Mylast) T(_Myfirst[idx]);
                ++_Mylast;
            } else {
                if (_Mylast == _Myend) {
                    std_vector_Reserve_ElementNode(this, 1);
                }
                new (_Mylast) T(val);
                ++_Mylast;
            }
        }
    };
}

namespace bnet {
    class ElementNode;
    template <class T> class CustomArrayAllocator { void* unk00; };
}

extern int bnet_ElementNode_GetNodeReference(const bnet::ElementNode* self, const char* path, const bnet::ElementNode** outNode, int expectedType);
struct Holder {
    void ReserveAndCopy(size_t newCap);
};

namespace bnet {
    namespace _impl {
        template <class T> class StdAllocator {};

        template <class T, class Alloc>
        class Array {
        public:
            Alloc m_alloc;
            size_t m_size;
            T* m_data;

            size_t Size() const { return m_size; }
            const T* Begin() const { return m_data; }
            const T* End() const { return m_data + m_size; }
        };

        template <class T, size_t N, bool B, class Alloc>
        class FixedVector {
        public:
            std::vector<T, Alloc> m_vec;
            size_t m_size;
            T m_inlineBuf[N];

            void Clear() {
                m_vec.clear();
                m_size = 0;
            }

            size_t Capacity() const {
                return !m_vec.empty() ? m_vec.capacity() : N;
            }

            void Reserve(size_t count) {
                if (count > Capacity()) {
                    m_vec.reserve(count);
                }
            }

            void PushBack(const T& val);
        };

        template <>
        inline void FixedVector<const ElementNode*, 25, true, StdAllocator<const ElementNode*> >::PushBack(const ElementNode* const& val) {
            if (!m_vec.empty()) {
                m_vec.push_back(val);
                m_size = m_vec.size();
            } else {
                size_t newSize = m_size + 1;
                if (newSize > 25) {
                    reinterpret_cast<Holder*>(this)->ReserveAndCopy(newSize);
                    m_vec.push_back(val);
                    m_size = m_vec.size();
                } else {
                    new (&m_inlineBuf[newSize - 1]) (const ElementNode*)(val);
                    ++m_size;
                }
            }
        }
    }

    class ElementNode {
    public:
        enum ErrorCode {
            kOk = 0
        };

        uint8_t unk00[0x28];
        _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> > m_children;
        uint8_t unk40[0x08];

        const _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> >& GetChildren() const {
            return m_children;
        }

        template <class VecT>
        ErrorCode GetElementNodeArray(const char* path, VecT& out) const;
    };

    // src: PDB 1.10.155
    template <>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray<_impl::FixedVector<const ElementNode*, 25, true, _impl::StdAllocator<const ElementNode*> > >(
        const char* path,
        _impl::FixedVector<const ElementNode*, 25, true, _impl::StdAllocator<const ElementNode*> >& out) const {
        out.Clear();
        const ElementNode* arrNode;
        ErrorCode err = static_cast<ErrorCode>(bnet_ElementNode_GetNodeReference(this, path, &arrNode, 2));
        if (err == kOk) {
            const ElementNode* it = arrNode->GetChildren().Begin();
            out.Reserve(arrNode->GetChildren().Size());
            for (; it != arrNode->GetChildren().End(); ++it) {
                out.PushBack(it);
            }
        }
        return err;
    }
}
}   // namespace ns_bnet_ElementNode_GetElementNodeArray_25

// @f4 0x1426a1a70
namespace ns_bnet_ElementNode_GetSubStringArray_10 {
struct ResponseValue {
  unsigned type;
  char metadata[20];
  StringView string;
  char children[32];
};
struct ArrayElements {
  size_t count;
  ResponseValue *items;
  ResponseValue *begin() const { return items; }
  ResponseValue *end() const { return items + count; }
};
struct ResponseNode {
  char header[48];
  ArrayElements elements;
};
int bnet_ElementNode_GetNodeReference(const ResponseNode *, const char *, const ResponseNode **,
                  unsigned);

struct TenResponseStrings {
  StringView *first, *last, *limit;
  size_t count;
  StringView fixed[10];
  void std_vector_Reallocate_JsonSubString(size_t capacity);
  void std_vector_Reserve_JsonSubString(size_t additional);
  void bnet_impl_FixedVector_CopyStaticToDynamic_JsonSubString_10(size_t needed);

  void reserve(size_t size) {
    if (size > (first != last ? size_t(limit - first) : 10) &&
        size_t(limit - first) < size) {
      if (size > size_t(-1) / sizeof(StringView))
        std::_Xlength_error("vector<T> too long");
      std_vector_Reallocate_JsonSubString(size);
    }
  }
  void appendDynamic(const StringView &value) {
    if (&value < last && first <= &value) {
      const size_t index = &value - first;
      if (last == limit)
        std_vector_Reserve_JsonSubString(1);
      const StringView &existing = first[index];
      new (last) StringView(existing);
    } else {
      if (last == limit)
        std_vector_Reserve_JsonSubString(1);
      new (last) StringView(value);
    }
    ++last;
    count = last - first;
  }
  void push(const StringView &value) {
    if (first != last) {
      appendDynamic(value);
    } else {
      const size_t next = count + 1;
      if (next > 10) {
        bnet_impl_FixedVector_CopyStaticToDynamic_JsonSubString_10(next);
        appendDynamic(value);
      } else {
        new (fixed + (next - 1)) StringView(value);
        ++count;
      }
    }
  }
};
int bnet_ElementNode_GetSubStringArray_10(const ResponseNode *root, const char *key,
                  TenResponseStrings *output) {
  if (output->first != output->last)
    output->last = output->first;
  output->count = 0;
  const ResponseNode *array;
  int result = bnet_ElementNode_GetNodeReference(root, key, &array, 2);
  if (result == 0) {
    ResponseValue *item = array->elements.begin();
    output->reserve(array->elements.count);
    for (; item != array->elements.end(); ++item) {
      if (item->type != 3)
        return 26;
      StringView value = item->string;
      output->push(value);
    }
  }
  return result;
}
}   // namespace ns_bnet_ElementNode_GetSubStringArray_10

// @f4 0x1426c9870
namespace ns_bnet_ElementNode_GetElementNodeArray_8 {
extern void std_vector_Reallocate_ElementNode(void* self, size_t newCap);
extern void std_vector_Reserve_ElementNode(void* self, size_t count);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

    template <class T, class Alloc>
    class vector {
    public:
        T* _Myfirst;
        T* _Mylast;
        T* _Myend;

        void clear() {
            if (_Myfirst != _Mylast) {
                _Mylast = _Myfirst;
            }
        }
        bool empty() const { return _Myfirst == _Mylast; }
        size_t size() const { return static_cast<size_t>(_Mylast - _Myfirst); }
        size_t capacity() const { return static_cast<size_t>(_Myend - _Myfirst); }

        void reserve(size_t count) {
            if (capacity() < count) {
                if (count > static_cast<size_t>(0x1fffffffffffffffULL)) {
                    _Xlength_error("vector<T> too long");
                }
                std_vector_Reallocate_ElementNode(this, count);
            }
        }

        void push_back(const T& val) {
            if (&val < _Mylast && _Myfirst <= &val) {
                size_t idx = static_cast<size_t>(&val - _Myfirst);
                if (_Mylast == _Myend) {
                    std_vector_Reserve_ElementNode(this, 1);
                }
                new (_Mylast) T(_Myfirst[idx]);
                ++_Mylast;
            } else {
                if (_Mylast == _Myend) {
                    std_vector_Reserve_ElementNode(this, 1);
                }
                new (_Mylast) T(val);
                ++_Mylast;
            }
        }
    };
}

namespace bnet {
    class ElementNode;
    template <class T> class CustomArrayAllocator { void* unk00; };
}

extern int bnet_ElementNode_GetNodeReference(const bnet::ElementNode* self, const char* path, const bnet::ElementNode** outNode, int expectedType);
struct Holder {
    void ReserveAndCopy(size_t newCap);
};

namespace bnet {
    namespace _impl {
        template <class T> class StdAllocator {};

        template <class T, class Alloc>
        class Array {
        public:
            Alloc m_alloc;
            size_t m_size;
            T* m_data;

            size_t Size() const { return m_size; }
            const T* Begin() const { return m_data; }
            const T* End() const { return m_data + m_size; }
        };

        template <class T, size_t N, bool B, class Alloc>
        class FixedVector {
        public:
            std::vector<T, Alloc> m_vec;
            size_t m_size;
            T m_inlineBuf[N];

            void Clear() {
                m_vec.clear();
                m_size = 0;
            }

            size_t Capacity() const {
                return !m_vec.empty() ? m_vec.capacity() : N;
            }

            void Reserve(size_t count) {
                if (count > Capacity()) {
                    m_vec.reserve(count);
                }
            }

            void PushBack(const T& val);
        };

        template <>
        inline void FixedVector<const ElementNode*, 8, true, StdAllocator<const ElementNode*> >::PushBack(const ElementNode* const& val) {
            if (!m_vec.empty()) {
                m_vec.push_back(val);
                m_size = m_vec.size();
            } else {
                size_t newSize = m_size + 1;
                if (newSize > 8) {
                    reinterpret_cast<Holder*>(this)->ReserveAndCopy(newSize);
                    m_vec.push_back(val);
                    m_size = m_vec.size();
                } else {
                    new (&m_inlineBuf[newSize - 1]) (const ElementNode*)(val);
                    ++m_size;
                }
            }
        }
    }

    class ElementNode {
    public:
        enum ErrorCode {
            kOk = 0
        };

        uint8_t unk00[0x28];
        _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> > m_children;
        uint8_t unk40[0x08];

        const _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> >& GetChildren() const {
            return m_children;
        }

        template <class VecT>
        ErrorCode GetElementNodeArray(const char* path, VecT& out) const;
    };

    // src: PDB 1.10.155
    template <>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray<_impl::FixedVector<const ElementNode*, 8, true, _impl::StdAllocator<const ElementNode*> > >(
        const char* path,
        _impl::FixedVector<const ElementNode*, 8, true, _impl::StdAllocator<const ElementNode*> >& out) const {
        out.Clear();
        const ElementNode* arrNode;
        ErrorCode err = static_cast<ErrorCode>(bnet_ElementNode_GetNodeReference(this, path, &arrNode, 2));
        if (err == kOk) {
            const ElementNode* it = arrNode->GetChildren().Begin();
            out.Reserve(arrNode->GetChildren().Size());
            for (; it != arrNode->GetChildren().End(); ++it) {
                out.PushBack(it);
            }
        }
        return err;
    }
}
}   // namespace ns_bnet_ElementNode_GetElementNodeArray_8
