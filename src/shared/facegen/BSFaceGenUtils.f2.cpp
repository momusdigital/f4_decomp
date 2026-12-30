// Functions of shared/facegen/BSFaceGenUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <string.h>
#include <math.h>
#include <new>
#include "BSTArray.h"

// @f4 0x1406882d0  shared/facegen/BSFaceGenUtils.cpp:285
namespace ns_BSFaceGenUtils_MergeFaceGenCoord {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
__declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char *);
}

// std::vector<float> stand-in: _Vector_val holds the pointers, the vector adds the growth members.
struct FloatVectorVal : std::_Container_base0 {
    float *_Myfirst, *_Mylast, *_Myend;
};

struct FloatVector : FloatVectorVal {
    void std_vector_float_std_allocator_float_resize(size_t newSize);  // resize
    void std_vector_float_std_allocator_float_Reallocate(size_t count);    // _Reallocate

    size_t size() const { return _Mylast - _Myfirst; }
    size_t capacity() const { return _Myend - _Myfirst; }
    size_t max_size() const { return size_t(-1) / sizeof(float); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }

    void clear() {
        _Orphan_all();
        _Mylast = _Myfirst;
    }
    size_t _Grow_to(size_t count) const {
        size_t newCapacity = capacity();
        newCapacity = max_size() - newCapacity / 2 < newCapacity ? 0 : newCapacity + newCapacity / 2;
        if (newCapacity < count)
            newCapacity = count;
        return newCapacity;
    }
    void _Reserve(size_t count) {
        if (_Unused_capacity() < count) {
            if (max_size() - size() < count)
                std::_Xlength_error("vector<T> too long");
            std_vector_float_std_allocator_float_Reallocate(_Grow_to(size() + count));
        }
    }
    void push_back(float &&value) {
        if (&value < _Mylast && _Myfirst <= &value) {
            size_t index = &value - _Myfirst;
            if (_Mylast == _Myend)
                _Reserve(1);
            new (_Mylast) float(_Myfirst[index]);
            ++_Mylast;
        } else {
            if (_Mylast == _Myend)
                _Reserve(1);
            new (_Mylast) float(value);
            ++_Mylast;
        }
    }
};

template <class T>
class FR2MatrixVTC {
public:
    float lengthSqr() const;
    void resize(int r, int c) {
        rows = r;
        cols = c;
        data.std_vector_float_std_allocator_float_resize(r * c);
    }
    FR2MatrixVTC &operator=(const FR2MatrixVTC &source) {
        if (this != &source) {
            unsigned newRows = source.rows;
            rows = newRows;
            unsigned newCols = source.cols;
            cols = newCols;
            data.std_vector_float_std_allocator_float_resize(newCols * newRows);
            memcpy(data._Myfirst, source.data._Myfirst, sizeof(T) * (cols * rows));
        }
        return *this;
    }
    FloatVector data;
    unsigned rows;
    unsigned cols;
};

namespace BSFaceGenUtils {
// src: PC_PDB_2019 0x1406882d0
void MergeFaceGenCoord(const FR2MatrixVTC<float> (&arCopyFromCoord1)[2][2], const FR2MatrixVTC<float> (&arCopyFromCoord2)[2][2], FR2MatrixVTC<float> (&arCopyToCoord)[2][2], bool abNoTextureMerge, float afClampVal)
{
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            const FR2MatrixVTC<float>& a = arCopyFromCoord1[i][j];
            unsigned rows = a.rows;
            unsigned cols = a.cols;
            if (rows == 0)
                cols = 0;
            else if (cols == 0)
                rows = 0;
            FR2MatrixVTC<float>& to = arCopyToCoord[i][j];
            to.resize(rows, cols);
            if (rows == 0 || cols == 0)
                continue;
            if (i == 1 && abNoTextureMerge) {
                to = a;
                if (afClampVal > 0.0f) {
                    float length = sqrtf(arCopyToCoord[i][j].lengthSqr() / (float)rows);
                    if (length > afClampVal) {
                        for (float *p = to.data._Myfirst, *last = to.data._Mylast; p != last; ++p)
                            *p = (afClampVal / length) * *p;
                    }
                }
            } else {
                to.data.clear();
                for (unsigned k = 0; k < rows * cols; ++k)
                    to.data.push_back(a.data._Myfirst[k] + arCopyFromCoord2[i][j].data._Myfirst[k]);
                if (afClampVal > 0.0f) {
                    float length = sqrtf(arCopyToCoord[i][j].lengthSqr() / (float)rows);
                    if (length > afClampVal) {
                        for (float *p = arCopyToCoord[i][j].data._Myfirst, *last = arCopyToCoord[i][j].data._Mylast; p != last; ++p)
                            *p = (afClampVal / length) * *p;
                    }
                }
            }
        }
    }
}
}
}   // namespace ns_BSFaceGenUtils_MergeFaceGenCoord

// @f4 0x140689040  shared/facegen/BSFaceGenUtils.cpp:215
namespace ns_BSFaceGenUtils_ClampCoord {
// addr: 0x140689040
// src: reasoned; PC_PDB_2019 0x140689040 (BSFaceGenUtils::ClampCoord)

struct FloatVector
{
    float* first;
    float* last;
    float* end;
};

struct FR2MatrixVTC
{
    float FR2MatrixVTC_float_lengthSqr() const;

    FloatVector data;
    uint32_t nrows;
    uint32_t ncols;
};

void BSFaceGenUtils_ClampCoord(FR2MatrixVTC (&arCoord)[2][2], float clampVal)
{
    for (uint32_t i = 0; i < 2; ++i)
    {
        for (uint32_t j = 0; j < 2; ++j)
        {
            uint32_t count = arCoord[i][j].nrows;
            if (count != 0)
            {
                float len = sqrtf(arCoord[i][j].FR2MatrixVTC_float_lengthSqr() / static_cast<float>(count));
                if (len > clampVal)
                {
                    float* it = arCoord[i][j].data.first;
                    float* end = arCoord[i][j].data.last;
                    if (it != end)
                    {
                        float scale = clampVal / len;
                        do
                        {
                            *it *= scale;
                            ++it;
                        } while (it != end);
                    }
                }
            }
        }
    }
}
}   // namespace ns_BSFaceGenUtils_ClampCoord

// @f4 0x1406911d0  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_BSFaceGenUtils {
namespace BSFaceGenUtils {
    struct BoneData {
        unsigned boneIndex;
        float weight;
        void* bone;
    };

    struct SortFunctor {
        int operator()(const BoneData& value, const BoneData& pivot) const {
            if (value.weight > pivot.weight)
                return -1;
            if (value.weight < pivot.weight)
                return 1;
            return 0;
        }
    };
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(data)[index]; }
};

extern void BSTArrayInternal_SwapElements(void * apBuffer1, void * apBuffer2, void * apBufferTemp, unsigned int aiElemSize);
template<class Item, class Order, class Allocator>
unsigned ArrayPartitionRecursive(BSTArray<Item, Allocator>&, const Order&, unsigned, unsigned);

template<>
// src: PC_PDB_2019 0x1406911d0
unsigned ArrayPartitionRecursive(BSTArray<BSFaceGenUtils::BoneData, BSTArrayHeapAllocator>& arArray,
                                 const BSFaceGenUtils::SortFunctor& arFunctor,
                                 unsigned aiLowIndex, unsigned aiHighIndex) {
  typedef BSFaceGenUtils::BoneData Item;
  unsigned left = aiLowIndex;
  const Item &pivot = arArray[aiLowIndex];
  unsigned char temporary[sizeof(Item)];
  unsigned last = aiHighIndex;
  while (left < last) {
    while (left < last && arFunctor(arArray[last], pivot) > 0)
      --last;
    while (left < last && arFunctor(arArray[left], pivot) <= 0)
      ++left;
    if (left < last)
      BSTArrayInternal_SwapElements(&arArray[left], &arArray[last], temporary,
                    sizeof(temporary));
  }
  BSTArrayInternal_SwapElements(&arArray[aiLowIndex], &arArray[last], temporary,
                sizeof(temporary));
  return last;
}
}   // namespace ns_ArrayPartitionRecursive_BSFaceGenUtils
