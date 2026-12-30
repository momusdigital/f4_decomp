// Functions of Havok/animation/internal/compression/spline/hkaNURBS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "havok_base.h"

// @f4 0x141fc1300  Havok/animation/internal/compression/spline/hkaNURBS.cpp:1943
namespace ns_hkaNURBS_Point_Min {
class hkaNURBS
{
public:
    class Point
    {
    public:
        // Point::Point(float, float, float, float); the symbol map only has a folded placeholder name for it
        void hkaNURBS_Point_ctor(float x, float y, float z, float w);
        // Point::operator()(int) const and Point::operator()(int), both identical-code-folded with other accessors
        float hkaNURBS_Point_operator_index(int i) const;
        float& hkaNURBS_Point_operator_index_2(int i);

        static Point Min(const Point& P, const Point& Q);

        float point[4];
    };
};

// Component-wise minimum of two points.
// src: PC_PDB_2019 0x141fc1300
hkaNURBS::Point hkaNURBS::Point::Min(const Point& P, const Point& Q)
{
    Point R;
    R.hkaNURBS_Point_ctor(0, 0, 0, 0);
    R.hkaNURBS_Point_operator_index_2(0) = (P.hkaNURBS_Point_operator_index(0) < Q.hkaNURBS_Point_operator_index(0)) ? P.hkaNURBS_Point_operator_index(0) : Q.hkaNURBS_Point_operator_index(0);
    R.hkaNURBS_Point_operator_index_2(1) = (P.hkaNURBS_Point_operator_index(1) < Q.hkaNURBS_Point_operator_index(1)) ? P.hkaNURBS_Point_operator_index(1) : Q.hkaNURBS_Point_operator_index(1);
    R.hkaNURBS_Point_operator_index_2(2) = (P.hkaNURBS_Point_operator_index(2) < Q.hkaNURBS_Point_operator_index(2)) ? P.hkaNURBS_Point_operator_index(2) : Q.hkaNURBS_Point_operator_index(2);
    R.hkaNURBS_Point_operator_index_2(3) = (P.hkaNURBS_Point_operator_index(3) < Q.hkaNURBS_Point_operator_index(3)) ? P.hkaNURBS_Point_operator_index(3) : Q.hkaNURBS_Point_operator_index(3);
    return R;
}
}   // namespace ns_hkaNURBS_Point_Min

// @f4 0x141fc1f50  Havok/animation/internal/compression/spline/hkaNURBS.cpp:96
namespace ns_hkaNURBS_FindSpan {
typedef float hkReal;



class hkaNURBS
{
public:
    static int FindSpan(int n, int p, hkReal u, const hkArray<hkReal, hkContainerHeapAllocator>& U);
    static int Multiplicity(int i, int m, const hkArray<hkReal, hkContainerHeapAllocator>& U);
    static int Find(hkReal val, const hkArray<hkReal, hkContainerHeapAllocator>& arr, int m);
};

// Knot span index of u (binary search over U[p..n+1]).
// src: PC_PDB_2019 0x141fc1f50
int hkaNURBS::FindSpan(int n, int p, hkReal u, const hkArray<hkReal, hkContainerHeapAllocator>& U)
{
    if (u == U[n + 1])
        return n;

    int low = p;
    int high = n + 1;
    int mid = (low + high) / 2;
    while (u < U[mid] || u >= U[mid + 1])
    {
        if (u < U[mid])
            high = mid;
        else
            low = mid;
        mid = (low + high) / 2;
    }
    return mid;
}
}   // namespace ns_hkaNURBS_FindSpan

// @f4 0x141fc32e0  Havok/animation/internal/compression/spline/hkaNURBS.cpp:233
namespace ns_hkaNURBS_OneBasisFun {
class hkaNURBS {
  static float OneBasisFun(int p, int m, const hkArray<float> &U, int i, float u);
};

// src: PC_PDB_2019 0x141fc32e0
float hkaNURBS::OneBasisFun(int p, int m, const hkArray<float> &U, int i, float u) {
  if ((i == 0 && u == U[0]) || (i == m - p - 1 && u == U[m]))
    return 1.0f;
  const hkArray<float> &knots = U;
  if (u < knots[i] || u >= knots[i + p + 1])
    return 0.0f;
  float N[4];
  for (int j = 0; j <= p; ++j) {
    if (u >= knots[i + j] && u < knots[i + j + 1])
      N[j] = 1.0f;
    else
      N[j] = 0.0f;
  }
  for (int k = 1; k <= p; ++k) {
    float saved = N[0] == 0.0f ? 0.0f : (u - knots[i]) * N[0] / (knots[i + k] - knots[i]);
    for (int j = 0; j < p - k + 1; ++j) {
      float left = knots[i + j + 1], right = knots[i + j + k + 1];
      if (N[j + 1] == 0.0f) {
        N[j] = saved;
        saved = 0.0f;
      } else {
        float temp = N[j + 1] / (right - left);
        N[j] = saved + (right - u) * temp;
        saved = (u - left) * temp;
      }
    }
  }
  return N[0];
}
}   // namespace ns_hkaNURBS_OneBasisFun

// @f4 0x141fc36e0  Havok/animation/internal/compression/spline/hkaNURBS.cpp:152
namespace ns_hkaNURBS_DersBasisFuns {
// src: PC_PDB_2019 (class hkaNURBS, 1 byte, static members)
class hkaNURBS
{
    static void DersBasisFuns(int i, float u, int p, int n, const hkArray<float, hkContainerHeapAllocator>& U,
        float (* const ders)[4]);
};

// Basis functions and their derivatives (The NURBS Book, algorithm A2.3).
// src: PC_PDB_2019 0x141fc36e0
void hkaNURBS::DersBasisFuns(int i, float u, int p, int n, const hkArray<float, hkContainerHeapAllocator>& U,
    float (* const ders)[4])
{
    float right[4];
    float left[4];
    float ndu[4][4];
    float a[2][4];
    ndu[0][0] = 1.0f;
    for (int j = 1; j <= p; j++)
    {
        left[j] = u - U[i + 1 - j];
        right[j] = U[i + j] - u;
        float saved = 0.0f;
        for (int r = 0; r < j; r++)
        {
            // lower triangle
            ndu[j][r] = right[r + 1] + left[j - r];
            float temp = ndu[r][j - 1] / ndu[j][r];
            // upper triangle
            ndu[r][j] = saved + right[r + 1] * temp;
            saved = left[j - r] * temp;
        }
        ndu[j][j] = saved;
    }
    for (int j = 0; j <= p; j++)
        ders[0][j] = ndu[j][p];

    // derivatives
    for (int r = 0; r <= p; r++)
    {
        int s1 = 0;
        int s2 = 1;
        a[0][0] = 1.0f;
        for (int k = 1; k <= n; k++)
        {
            float d = 0.0f;
            int rk = r - k;
            int pk = p - k;
            if (r >= k)
            {
                a[s2][0] = a[s1][0] / ndu[pk + 1][rk];
                d = a[s2][0] * ndu[rk][pk];
            }
            int j1;
            if (rk >= -1)
                j1 = 1;
            else
                j1 = -rk;
            int j2;
            if (r - 1 <= pk)
                j2 = k - 1;
            else
                j2 = p - r;
            for (int j = j1; j <= j2; j++)
            {
                a[s2][j] = (a[s1][j] - a[s1][j - 1]) / ndu[pk + 1][rk + j];
                d += a[s2][j] * ndu[rk + j][pk];
            }
            if (r <= pk)
            {
                a[s2][k] = -a[s1][k - 1] / ndu[pk + 1][r];
                d += a[s2][k] * ndu[r][pk];
            }
            ders[k][r] = d;
            int j = s1;
            s1 = s2;
            s2 = j;
        }
    }

    // multiply through by the correct factors
    int r = p;
    for (int k = 1; k <= n; k++)
    {
        for (int j = 0; j <= p; j++)
            ders[k][j] *= r;
        r *= p - k;
    }
}
}   // namespace ns_hkaNURBS_DersBasisFuns

// @f4 0x141fc4380  Havok/animation/internal/compression/spline/hkaNURBS.cpp:1090
namespace ns_hkaNURBS_Multiplicity {
typedef float hkReal;



class hkaNURBS
{
public:
    static int FindSpan(int n, int p, hkReal u, const hkArray<hkReal, hkContainerHeapAllocator>& U);
    static int Multiplicity(int i, int m, const hkArray<hkReal, hkContainerHeapAllocator>& U);
    static int Find(hkReal val, const hkArray<hkReal, hkContainerHeapAllocator>& arr, int m);
};

// Multiplicity of knot U[i] (counting equal knots on both sides, up to index m).
// src: PC_PDB_2019 0x141fc4380
int hkaNURBS::Multiplicity(int i, int m, const hkArray<hkReal, hkContainerHeapAllocator>& U)
{
    int multRight = 0;
    while (i + multRight <= m && U[i + multRight] == U[i])
        multRight++;

    int multLeft = 1;
    while (i - multLeft >= 0 && U[i - multLeft] == U[i])
        multLeft++;

    return multRight + multLeft - 1;
}
}   // namespace ns_hkaNURBS_Multiplicity

// @f4 0x141fc5520  Havok/animation/internal/compression/spline/hkaNURBS.cpp:1135
// Stand-in for the hkArray header: its first field is the pointer to contiguous
// element storage, which is all this routine reads (the length is passed in m).
// Counts runs of distinct knots: each differing neighbour pair adds one, and
// the first knot contributes the final one.
// src: PC_PDB_2019 0x141fc5520
int UniqueKnotCount(const BSTArrayHeapAllocator& U, int m)
{
    int unique = 0;
    for (int i = 0; i < m; ++i) {
        if (static_cast<const float*>(U.data)[i] != static_cast<const float*>(U.data)[i + 1]) {
            ++unique;
        }
    }
    return unique + 1;
}

// @f4 0x141fc5560  Havok/animation/internal/compression/spline/hkaNURBS.cpp:1055
namespace ns_hkaNURBS_Find {
typedef float hkReal;



class hkaNURBS
{
public:
    static int FindSpan(int n, int p, hkReal u, const hkArray<hkReal, hkContainerHeapAllocator>& U);
    static int Multiplicity(int i, int m, const hkArray<hkReal, hkContainerHeapAllocator>& U);
    static int Find(hkReal val, const hkArray<hkReal, hkContainerHeapAllocator>& arr, int m);
};

// Index of the first entry of the sorted arr[0..m] that is not below val (0 or m+1 outside the range).
// src: PC_PDB_2019 0x141fc5560
int hkaNURBS::Find(hkReal val, const hkArray<hkReal, hkContainerHeapAllocator>& arr, int m)
{
    int low = 0;
    int high = m;
    int mid = (low + high) / 2;

    if (val > arr[m])
        return m + 1;
    if (val <= arr[0])
        return 0;

    while (low != mid)
    {
        if (val <= arr[mid])
            high = mid;
        else
            low = mid;
        mid = (low + high) / 2;
    }
    return high;
}
}   // namespace ns_hkaNURBS_Find

// @f4 0x141fc55c0  Havok/animation/internal/compression/spline/hkaNURBS.cpp:1180
namespace ns_hkaNURBS_DegreeElevateKnotVector {
typedef float hkReal;






class hkaNURBS
{
private:
    static int UniqueKnotCount(const hkArray<hkReal, hkContainerHeapAllocator>& U, int m);
    static int DegreeElevateKnotVector(hkArray<hkReal, hkContainerHeapAllocator>& U, int m);
};

// Raises the multiplicity of every distinct knot by one (in place, working down from the end). Returns the number of
// distinct knots minus 2.
// src: PC_PDB_2019 0x141fc55c0
int hkaNURBS::DegreeElevateKnotVector(hkArray<hkReal, hkContainerHeapAllocator>& U, int m)
{
    const int numUnique = UniqueKnotCount(U, m);
    const int newM = m + numUnique;
    U.setSize(newM + 1);

    int j = newM;
    for (int i = m; i > 0; i--)
    {
        if (U[i] != U[i - 1])
        {
            U[j] = U[i];
            j--;
        }
        U[j] = U[i];
        j--;
    }
    return numUnique - 2;
}
}   // namespace ns_hkaNURBS_DegreeElevateKnotVector

// @f4 0x141fc5760  Havok/animation/internal/compression/spline/hkaNURBS.cpp:1212
namespace ns_hkaNURBS_DegreeLowerKnotVector {
// src: PC_PDB_2019 0x141fc5760
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];



struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};


template <typename T, typename Alloc = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void setSize(int n) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int cap2 = cap * 2;
            int newCap = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(*(hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc, this, newCap, sizeof(T));
        }
        m_size = n;
    }
};

namespace hkaNURBS {
    int DegreeLowerKnotVector(hkArray<float>& U, int m) {
        int count = 0;
        for (int i = 0; i < m; ++i) {
            if (U.m_data[i] == U.m_data[i + 1]) {
                U.m_data[count++] = U.m_data[i];
            }
        }
        U.m_data[count] = U.m_data[m];
        U.setSize(count + 1);
        return m - count - 1;
    }
}
}   // namespace ns_hkaNURBS_DegreeLowerKnotVector

// @f4 0x141fc6b90  Havok/animation/internal/compression/spline/hkaNURBS.cpp:1252
struct Knots {
    float* data;
};

bool* hkaNURBS_IsUnique(bool* out, int index, const Knots* knots, int count)
{
    if (index != count && knots->data[index] == knots->data[index + 1]) {
        *out = false;
        return out;
    }
    *out = true;
    return out;
}

// @f4 0x141fc6eb0  Havok/animation/internal/compression/spline/hkaNURBS.cpp:1264
int hkaNURBS_MinIndex(float** arr, int n) {
    if (n <= 0) return -1;
    float* a = *arr;
    float minVal = a[0];
    int minIdx = 0;
    for (int i = 1; i < n; ++i) {
        if (a[i] < minVal) {
            minVal = a[i];
            minIdx = i;
        }
    }
    return minIdx;
}

// @f4 0x141fc7e30  Havok/animation/internal/compression/spline/hkasparselsqmatrix.h:97
namespace ns_hkaSparseLSQMatrix_float_Set {
void hkArrayUtil_reserveMore(void* allocator, void* array, int32_t elementSize);
extern uint8_t hkContainerHeapAllocator_s_alloc[];

// A Havok-style array: data, size, and capacity with two flag bits on top.  src: modding community (hkArray)
template <class T>
struct HkArray {
    T* data;
    int32_t size;
    int32_t capacityAndFlags;

    int32_t GetCapacity() const { return capacityAndFlags & 0x3fffffff; }
    void PushBack(const T& value) {
        if (size == GetCapacity()) {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        }
        data[size++] = value;
    }
};

struct WeightedPairs {
    HkArray<float> weights;
    HkArray<int32_t> first;
    HkArray<int32_t> second;
};

// Appends the pair with its weight; zero weights are skipped.
void hkaSparseLSQMatrix_float_Set(WeightedPairs* pairs, int32_t i, int32_t j, float v) {
    if (v != 0.0f) {
        pairs->first.PushBack(i);
        pairs->second.PushBack(j);
        pairs->weights.PushBack(v);
    }
}
}   // namespace ns_hkaSparseLSQMatrix_float_Set
