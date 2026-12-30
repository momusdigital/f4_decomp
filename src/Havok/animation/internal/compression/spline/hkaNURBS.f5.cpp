// Functions of Havok/animation/internal/compression/spline/hkaNURBS in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fc0460  Havok/animation/internal/compression/spline/hkaNURBS.cpp:38
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaNURBS_ApproximateCurve {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Each coordinate access passes a point and a signed index and returns the coordinate address.
// @f4-second-body 0x141fc0b40
float& hkaNURBS_Point_operator_index_2(float* coordinates, int index)
{
    return coordinates[index];
}

class hkaNURBS
{
  public:
    class Point
    {
      public:
        float coordinates[4];
        Point(float x = 0, float y = 0, float z = 0, float w = 0);
        float& operator[](int index) { return hkaNURBS_Point_operator_index_2(coordinates, index); }
    };
    static void ApproximateCurve(int, const float*, const hkVector4f*, int, float, int*, float*, int*,
                                 hkVector4f*);
};
// The input descriptors use their common base. The caller retains the storage and capacity across the call.
extern void hkaNURBS_GlobalCurveApproxErrBnd(int m, const hkArrayBase<hkaNURBS::Point>& Q, const hkArrayBase<float>& ub, int p,
                          float E, int& n, hkArray<float>& U, hkArray<hkaNURBS::Point>& P);

// Both arrays use the same allocator request. The heap updates the byte count on each call.
class CurveBufferRequest
{
    int bytes;

  public:
    __forceinline CurveBufferRequest() {}

    template <class T> __forceinline T* Allocate(int& capacity)
    {
        hkMemoryAllocator& heap = hkContainerHeapAllocator::s_alloc;
        bytes = capacity * int(sizeof(T));
        T* buffer = static_cast<T*>(heap.bufAlloc(bytes));
        capacity = bytes / int(sizeof(T));
        return buffer;
    }
};

template <class T> struct CurveInput
{
    T* data;
    int length;
    int flags;
    __forceinline CurveInput(hkArrayBase<T>& view, int count, CurveBufferRequest& request)
        : length(count)
    {
        int capacity = count;
        T* buffer = capacity ? request.Allocate<T>(capacity) : 0;
        data = buffer;
        flags = capacity ? capacity : hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        view._setDataUnchecked(data, length, flags);
        hkArrayUtil::construct(data, length, typename hkTrait::IsPodType<T>::type());
    }

    __forceinline ~CurveInput()
    {
        hkArrayUtil::destruct(data, length, typename hkTrait::IsPodType<T>::type());
        if (!(flags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG))
            hkContainerHeapAllocator::s_alloc._bufFree<T>(data, flags & hkArrayBase<T>::CAPACITY_MASK);
    }
};

// src: PC_PDB_2019 0x141fc0460
void hkaNURBS::ApproximateCurve(int numSamples, const float* sampleTimes, const hkVector4f* sampleData,
                                int degree, float tolerance, int* numKnotsOut, float* knotsOut,
                                int* numPointsOut, hkVector4f* pointsOut)
{
    hkArrayBase<Point> inPoints((hkFinishLoadedObjectFlag()));
    hkArrayBase<float> inTimes((hkFinishLoadedObjectFlag()));

    struct Inputs
    {
        CurveInput<Point> samples;
        CurveInput<float> times;
        __forceinline Inputs(hkArrayBase<Point>& inPoints, hkArrayBase<float>& inTimes, int n, CurveBufferRequest&& request)
            : samples(inPoints, n, request), times(inTimes, n, request) {}
    };

    Inputs inputs(inPoints, inTimes, numSamples, CurveBufferRequest());
    for (int i = 0; i < numSamples; ++i)
    {
        inputs.times.data[i] = sampleTimes[i];
        inputs.samples.data[i][0] = sampleData[i].m_quad.m128_f32[0];
        inputs.samples.data[i][1] = sampleData[i].m_quad.m128_f32[1];
        inputs.samples.data[i][2] = sampleData[i].m_quad.m128_f32[2];
        inputs.samples.data[i][3] = sampleData[i].m_quad.m128_f32[3];
    }

    hkArray<Point> pointsArr;
    hkArray<float> knotsArr;
    {
        int n;
        hkaNURBS_GlobalCurveApproxErrBnd(numSamples - 1, inPoints, inTimes, degree, tolerance, n, knotsArr, pointsArr);
        *numPointsOut = n + 1;
        *numKnotsOut = n + degree + 2;
    }
    int pointIndex = 0;
    if (pointIndex < *numPointsOut)
    {
        Point* controls = pointsArr.begin();
        do
        {
            pointsOut[pointIndex].m_quad.m128_f32[0] = controls[pointIndex][0];
            pointsOut[pointIndex].m_quad.m128_f32[1] = controls[pointIndex][1];
            pointsOut[pointIndex].m_quad.m128_f32[2] = controls[pointIndex][2];
            pointsOut[pointIndex].m_quad.m128_f32[3] = controls[pointIndex][3];
        } while (++pointIndex < *numPointsOut);
    }
    for (int i = 0; i < *numKnotsOut; ++i)
        knotsOut[i] = knotsArr[i];
}
}   // namespace ns_hkaNURBS_ApproximateCurve
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141fc2130  Havok/animation/internal/compression/spline/hkaNURBS.cpp:483
namespace ns_hkaNURBS_DegreeElevateCurve {
class hkaNURBS {
  public:
    class Point {
      public:
        float point[4];
        Point(float x = 0, float y = 0, float z = 0, float w = 0);
        Point& operator=(const Point&);
        Point operator+(const Point&) const;
    };

  private:
    static int UniqueKnotCount(const hkArray<float>& U, int m);
    static int Bin(int i, int j);
    static void DegreeElevateCurve(int& n, int p, hkArray<float>& U, hkArray<Point>& Pw, int t);
};

// The assignment returns the destination after copying four components.
// @f4-second-body 0x141fc0860
hkaNURBS::Point& hkaNURBS_Point_operator_assign(hkaNURBS::Point* self, const hkaNURBS::Point& a) {
    for (int k = 0; k < 4; ++k)
        self->point[k] = a.point[k];
    return *self;
}

// Access the protected storage on the original arrays without downcasting them.
template <class T> struct ArrayExchange : hkArray<T> {
    static __forceinline void swapBuffers(hkArray<T>& lhs, hkArray<T>& rhs) {
        T* ptr = lhs.*&ArrayExchange::m_data;
        lhs.*& ArrayExchange::m_data = rhs.*&ArrayExchange::m_data;
        rhs.*& ArrayExchange::m_data = ptr;
        int count = lhs.*&ArrayExchange::m_size;
        lhs.*& ArrayExchange::m_size = rhs.*&ArrayExchange::m_size;
        rhs.*& ArrayExchange::m_size = count;
        int capacity = lhs.*&ArrayExchange::m_capacityAndFlags;
        lhs.*& ArrayExchange::m_capacityAndFlags = rhs.*&ArrayExchange::m_capacityAndFlags;
        rhs.*& ArrayExchange::m_capacityAndFlags = capacity;
    }
};

// This swap exchanges the temporary knot vector with U, both arrays of floats.
// @f4-second-body 0x141fc86d0
void hkArray_float_hkContainerHeapAllocator_swap(hkArray<float>* self, hkArray<float>& a) {
    ArrayExchange<float>::swapBuffers(*self, a);
}

// The point swap receives Pw first and Qw by reference.
// @f4-second-body 0x141fc8700
void hkArray_hkaNURBS_Point_hkContainerHeapAllocator_swap(hkArray<hkaNURBS::Point>* self, hkArray<hkaNURBS::Point>& a) {
    ArrayExchange<hkaNURBS::Point>::swapBuffers(*self, a);
}

// The scalar operator takes a weight followed by a point and returns a point.
extern hkaNURBS::Point operator_mul_hkaNURBS(float d, const hkaNURBS::Point& p);

// src: PC_PDB_2019 0x141fc2130
void hkaNURBS::DegreeElevateCurve(int& n, int p, hkArray<float>& U, hkArray<Point>& Pw, int t) {
    int originalCount = n;
    int m = originalCount + p + 1;
    if (t == 0)
        return;

    float bezalfs[4][4], alfs[4];
    Point bpts[4], ebpts[4], Nextbpts[4];
    int nh = originalCount + (UniqueKnotCount(U, m) - 1) * t;
    hkArray<float> Uh(nh + p + t + 2);
    hkArray<Point> Qw(nh + 1);
    int ph = p + t;
    int ph2 = ph / 2;

    // Elevation coefficients for a Bezier span are symmetric.
    bezalfs[0][0] = bezalfs[ph][p] = 1.0f;
    for (int i = 1; i <= ph2; ++i) {
        float inv = 1.0f / Bin(ph, i);
        int lo = hkMath::max2(0, i - t), hi = hkMath::min2(p, i);
        for (int j = lo; j <= hi; ++j) {
            // Normalize the first binomial before multiplying by the second.
            float factors[2];
            factors[1] = (float)Bin(p, j);
            factors[0] = inv * factors[1];
            factors[1] = (float)Bin(t, i - j);
            bezalfs[i][j] = factors[0] * factors[1];
        }
    }
    for (int i = ph2 + 1; i <= ph - 1; ++i) {
        int lo = hkMath::max2(0, i - t), hi = hkMath::min2(p, i);
        for (int j = lo; j <= hi; ++j)
            bezalfs[i][j] = bezalfs[ph - i][p - j];
    }
    int kind = ph + 1;
    int r = -1;
    int a = p;
    int b = p + 1;
    int cind = 1;
    float ua = U[0];
    Qw[0] = Pw[0];
    for (int i = 0; i <= ph; ++i)
        Uh[i] = ua;
    for (int i = 0; i <= p; ++i)
        hkaNURBS_Point_operator_assign(&bpts[i], Pw[i]);

    while (b < m) {
        int i = b;
        while (b < m && U[b] == U[b + 1])
            ++b;
        int mul = b - i + 1;
        float ub = U[b];
        int oldr = r;
        r = p - mul;
        int lbz = oldr > 0 ? (oldr + 2) / 2 : 1;
        int rbz = r > 0 ? ph - (r + 1) / 2 : ph;

        // Insert the missing knots and retain the leading points of the next span.
        if (r > 0) {
            float numer = ub - ua;
            for (int k = p; k > mul; --k)
                alfs[k - mul - 1] = numer / (U[a + k] - ua);
            for (int j = 1; j <= r; ++j) {
                int save = r - j;
                int s = mul + j;
                for (int k = p; k >= s; --k) {
                    float alf = alfs[k - s];
                    bpts[k] = operator_mul_hkaNURBS(alf, bpts[k]) + operator_mul_hkaNURBS(1.0f - alf, bpts[k - 1]);
                }
                Nextbpts[save] = bpts[p];
            }
        }
        for (int j = lbz; j <= ph; ++j) {
            ebpts[j] = Point();
            int lo = hkMath::max2(0, j - t), hi = hkMath::min2(p, j);
            for (int k = lo; k <= hi; ++k)
                ebpts[j] = ebpts[j] + operator_mul_hkaNURBS(bezalfs[j][k], bpts[k]);
        }

        // Remove the extra copies of the previous knot from both sides.
        if (oldr > 1) {
            int first = kind - 2;
            int last = kind;
            float den = ub - ua;
            float bet = (ub - Uh[kind - 1]) / den;
            for (int tr = 1; tr < oldr; ++tr) {
                i = first;
                int j = last;
                int kj = j - kind + 1;
                while (j - i > tr) {
                    if (i < cind) {
                        float alf = (ub - Uh[i]) / (ua - Uh[i]);
                        Qw[i] = operator_mul_hkaNURBS(alf, Qw[i]) + operator_mul_hkaNURBS(1.0f - alf, Qw[i - 1]);
                    }
                    if (j >= lbz) {
                        if (j - tr <= kind - ph + oldr) {
                            float gam = (ub - Uh[j - tr]) / den;
                            ebpts[kj] =
                                operator_mul_hkaNURBS(gam, ebpts[kj]) + operator_mul_hkaNURBS(1.0f - gam, ebpts[kj + 1]);
                        } else {
                            ebpts[kj] =
                                operator_mul_hkaNURBS(bet, ebpts[kj]) + operator_mul_hkaNURBS(1.0f - bet, ebpts[kj + 1]);
                        }
                    }
                    ++i;
                    --j;
                    --kj;
                }
                --first;
                ++last;
            }
        }
        if (a != p)
            for (int j = 0; j < ph - oldr; ++j)
                Uh[kind++] = ua;
        for (int j = lbz; j <= rbz; ++j)
            hkaNURBS_Point_operator_assign(&Qw[cind++], ebpts[j]);
        if (b < m) {
            for (int j = 0; j < r; ++j)
                bpts[j] = Nextbpts[j];
            for (int j = r; j <= p; ++j)
                hkaNURBS_Point_operator_assign(&bpts[j], Pw[b - p + j]);
            a = b;
            ++b;
            ua = ub;
        } else {
            for (int j = 0; j <= ph; ++j)
                Uh[kind + j] = ub;
        }
    }
    hkArray_hkaNURBS_Point_hkContainerHeapAllocator_swap(&Pw, Qw);
    hkArray_float_hkContainerHeapAllocator_swap(&Uh, U);
    n = nh;
}
}   // namespace ns_hkaNURBS_DegreeElevateCurve

// @f4 0x141fc4020  Havok/animation/internal/compression/spline/hkaNURBS.cpp:685
namespace ns_hkaNURBS_GetRemovalBoundCurve {
class hkaNURBS
{
public:
    class Point
    {
    public:
        Point(float x = 0.0f, float y = 0.0f, float z = 0.0f, float w = 0.0f);
        Point& operator=(const Point& other);
        Point& operator+=(const Point& other);
        Point& operator-=(const Point& other);
        Point& operator*=(float s);
        Point& hkaNURBS_Point_operator_div_assign(float s);   // operator/= (kept copy, no map name)
        Point operator+(const Point& other) const;
        Point operator-(const Point& other) const;
        Point operator*(float s) const;
        Point operator/(float s) const;

        float point[4];
    };

private:
    static float Distance3D(const Point& a, const Point& b);
    static float GetRemovalBoundCurve(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
                                      const hkArray<Point, hkContainerHeapAllocator>& P, float u, int r, int s);
};

// The point operators of this unit, defined out of line as in the game; each body compiles to its kept copy
// (0x141fc0830-0x141fc0ad0, 0x141fc7090). They are defined here, not only declared, because the compiler then
// knows they leave the knot array alone and keeps its data pointer in a register across the loop, as the game does.
// src: PC_PDB_2019 0x141fc0830
// @f4-second-body 0x141fc0830
hkaNURBS::Point::Point(float x, float y, float z, float w)
{
    point[0] = x;
    point[1] = y;
    point[2] = z;
    point[3] = w;
}

// src: PC_PDB_2019 0x141fc0860
// @f4-second-body 0x141fc0860
hkaNURBS::Point& hkaNURBS::Point::operator=(const Point& other)
{
    point[0] = other.point[0];
    point[1] = other.point[1];
    point[2] = other.point[2];
    point[3] = other.point[3];
    return *this;
}

// src: PC_PDB_2019 0x141fc0880
// @f4-second-body 0x141fc0880
hkaNURBS::Point& hkaNURBS::Point::operator+=(const Point& other)
{
    for (int i = 0; i < 4; i++)
        point[i] += other.point[i];
    return *this;
}

// src: PC_PDB_2019 0x141fc08d0
// @f4-second-body 0x141fc08d0
hkaNURBS::Point& hkaNURBS::Point::operator-=(const Point& other)
{
    for (int i = 0; i < 4; i++)
        point[i] -= other.point[i];
    return *this;
}

// src: PC_PDB_2019 0x141fc0920
// @f4-second-body 0x141fc0920
hkaNURBS::Point& hkaNURBS::Point::operator*=(float s)
{
    for (int i = 0; i < 4; i++)
        point[i] *= s;
    return *this;
}

// operator/=  src: reasoned name (kept copy 0x141fc0960, no map name)
// @f4-second-body 0x141fc0960
hkaNURBS::Point& hkaNURBS::Point::hkaNURBS_Point_operator_div_assign(float s)
{
    const float inv = 1.0f / s;
    for (int i = 0; i < 4; i++)
        point[i] *= inv;
    return *this;
}

// src: PC_PDB_2019 0x141fc09b0
// @f4-second-body 0x141fc09b0
hkaNURBS::Point hkaNURBS::Point::operator+(const Point& other) const
{
    Point result(*this);
    return result += other;
}

// src: PC_PDB_2019 0x141fc0a10
// @f4-second-body 0x141fc0a10
hkaNURBS::Point hkaNURBS::Point::operator-(const Point& other) const
{
    Point result(*this);
    return result -= other;
}

// src: PC_PDB_2019 0x141fc0a70
// @f4-second-body 0x141fc0a70
hkaNURBS::Point hkaNURBS::Point::operator*(float s) const
{
    Point result(*this);
    return result *= s;
}

// src: PC_PDB_2019 0x141fc0ad0
// @f4-second-body 0x141fc0ad0
hkaNURBS::Point hkaNURBS::Point::operator/(float s) const
{
    Point result(*this);
    return result.hkaNURBS_Point_operator_div_assign(s);
}

// Returns the scaled control point (scalar on the left).  src: reasoned name (kept copy 0x141fc7090, no map name;
// the PDB callee name is operator/, the code calls Point::operator*)
// @f4-second-body 0x141fc7090
hkaNURBS::Point operator_mul_hkaNURBS(float s, const hkaNURBS::Point& pt)
{
    return pt * s;
}

// src: PC_PDB_2019 0x141fc4020
float hkaNURBS::GetRemovalBoundCurve(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
                                     const hkArray<Point, hkContainerHeapAllocator>& P, float u, int r, int s)
{
    Point temp[7];  // Reconstructed control points from both ends of the span.
    const Point* Pw = P.begin();

    int last = r - s;
    int first = r - p;
    int ord = p + 1;
    int off = first - 1;
    temp[0] = Pw[off];
    temp[last + 1 - off] = Pw[last + 1];

    int i = first;
    int j = last;
    int ii = 1;
    int jj = last - off;
    while (j - i > 0)
    {
        float alfi = (u - U[i]) / (U[i + ord] - U[i]);
        float alfj = (u - U[j]) / (U[j + ord] - U[j]);
        temp[ii] = (Pw[i] - operator_mul_hkaNURBS(1.0f - alfi, temp[ii - 1])) / alfi;
        temp[jj] = (Pw[j] - operator_mul_hkaNURBS(alfj, temp[jj + 1])) / (1.0f - alfj);
        i++;
        ii++;
        j--;
        jj--;
    }

    if (j - i < 0)
    {
        return Distance3D(temp[ii - 1], temp[jj + 1]);
    }

    float alfi = (u - U[i]) / (U[i + ord] - U[i]);
    return Distance3D(Pw[i], operator_mul_hkaNURBS(alfi, temp[ii + 1]) + operator_mul_hkaNURBS(1.0f - alfi, temp[ii - 1]));
}
}   // namespace ns_hkaNURBS_GetRemovalBoundCurve

// @f4 0x141fc4400  Havok/animation/internal/compression/spline/hkaNURBS.cpp:733
namespace ns_hkaNURBS_RemoveKnotsBoundCurve {
extern const float real_7f7fffee;

class hkaNURBS {
public:
    class Point;
    typedef hkArray<float> Knots;
    typedef hkArray<Point> Points;
private:
    friend void hkaNURBS_ComputeBounds(int, int, const Knots &, const Points &, Knots &, int, int);
    static hkBool IsUnique(int i, const Knots &U, int m);
    static int UniqueKnot(int i, const Knots &U, int m);
    static float GetRemovalBoundCurve(int n, int p, const Knots &U, const Points &P, float u, int r, int s);
    static int Multiplicity(int i, int m, const Knots &U);
    static int RemoveCurveKnot(int n, int p, Knots &U, Points &Pw, float u, int r, int s, int num, float TOL);
    static int RemoveKnotsBoundCurve(int &n, int p, Knots &U, Points &P, int mb,
                                     const Knots &ub, Knots &e, float E, const Points &Q_JUNK);
};

typedef hkArray<float> Knots;
typedef hkArray<hkaNURBS::Point> Points;

// ComputeBounds updates the bounds array. The call passes no object pointer.
// @f4-second-body 0x141fc5410
void hkaNURBS_ComputeBounds(int n, int p, const Knots &U, const Points &P, Knots &B, int lo, int hi) {
    int m = n + p + 1;
    for (int i = lo; i <= hi; ++i)
        B[i] = 3.40282e+38f;
    for (int i = lo; i <= hi; ++i)
        if (hkaNURBS::IsUnique(i, U, m))
            B[i] = hkaNURBS::GetRemovalBoundCurve(n, p, U, P, U[i], i, hkaNURBS::Multiplicity(i, m, U));
}

// MinIndex reads the bounds array. The call passes no object pointer.
// @f4-second-body 0x141fc6eb0
int hkaNURBS_MinIndex(const Knots &arr, int len) {
    if (len <= 0)
        return -1;
    int index = 0;
    float value = arr[0];
    for (int i = 1; i < len; ++i) {
        if (arr[i] < value) {
            value = arr[i];
            index = i;
        }
    }
    return index;
}

// Remove shifts the following bounds down. The call passes no object pointer.
// @f4-second-body 0x141fc6760
void hkaNURBS_Remove(int i, Knots &U, int m) {
    U.removeAtAndCopy(i);
}

// Find searches the parameter array. The call passes no object pointer.
// @f4-second-body 0x141fc5560
int hkaNURBS_Find(float val, const Knots &arr, int m) {
    int lo = 0, hi = m;
    int mid = (lo + hi) / 2;
    if (val > arr[m])
        return m + 1;
    if (val <= arr[0])
        return 0;
    while (lo != mid) {
        if (val <= arr[mid])
            hi = mid;
        else
            lo = mid;
        mid = (lo + hi) / 2;
    }
    return hi;
}

// OneBasisFun is static. The call passes no object pointer.
// @f4-second-body 0x141fc32e0
float hkaNURBS_OneBasisFun(int p, int m, const Knots &U, int i, float u) {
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

// src: PC_PDB_2019 0x141fc4400
int hkaNURBS::RemoveKnotsBoundCurve(int &n, int p, Knots &U, Points &P, int mb,
                                    const Knots &ub, Knots &e, float E, const Points &Q_JUNK) {
    const int originalCount = n;
    int m = n + p + 1;
    hkArray<float> B(m + 1, 3.40282e+38f);
    hkArray<float> increment(mb + 1, 0.0f);
    hkArray<float> newError(mb + 1, 0.0f);
    // Two additional scratch arrays are allocated and released without any element access.
    hkArray<float> left(mb + 1);
    hkArray<float> right(mb + 1);

    hkaNURBS_ComputeBounds(n, p, U, P, B, p + 1, m - p - 1);
    int r = hkaNURBS_MinIndex(B, m + 1);
    int s = Multiplicity(r, m, U);
    while (B[r] != real_7f7fffee) {
        int i;
        float alpha;
        if ((p + s) % 2 == 0) {
            i = r - (p + s) / 2;
            alpha = 0.0f;
        } else {
            int half = (p + s + 1) / 2;
            ptrdiff_t leftIndex = ptrdiff_t(r) - half;
            alpha = (U[r] - U.begin()[leftIndex + 1]) /
                    (U.begin()[leftIndex + p + 2] - U.begin()[leftIndex + 1]);
            i = r - half + 1;
        }
        const Knots &params = ub;
        int first = hkaNURBS_Find(U[i], params, mb);
        int last = hkaNURBS_Find(U[i + p + 1], params, mb) - 1;
        const Knots &oldError = e;
        float maxError = 0.0f;
        for (int j = first; j <= last; ++j) {
            increment[j] = (1.0f - alpha) * B[r] * hkaNURBS_OneBasisFun(p, m, U, i, params[j]);
            newError[j] = oldError[j] + increment[j];
            maxError = hkMath::max2(maxError, newError[j]);
        }
        if (maxError <= E) {
            hkArray<float> previousError;
            previousError = oldError;
            for (int j = first; j <= last; ++j)
                e[j] = newError[j];
            RemoveCurveKnot(n, p, U, P, U[r], r, s, 1, real_7f7fffee);
            --n;
            --m;
            if (m + 1 <= 2 * (p + 1))
                break;
            hkaNURBS_Remove(r, B, m + 1);
            const int order = p + 1;
            int lo = hkMath::max2(r - p, order);
            const int count = n;
            int hi = hkMath::min2(r - s + p, count);
            hkaNURBS_ComputeBounds(count, p, U, P, B, UniqueKnot(lo, U, m), UniqueKnot(hi, U, m));
        } else {
            B[r] = 3.40282e+38f;
        }
        r = hkaNURBS_MinIndex(B, m + 1);
        s = Multiplicity(r, m, U);
    }
    return originalCount - n;
}
}   // namespace ns_hkaNURBS_RemoveKnotsBoundCurve

// @f4 0x141fc4ca0  Havok/animation/internal/compression/spline/hkaNURBS.cpp:369
namespace ns_hkaNURBS_RemoveCurveKnot {
class hkaNURBS
{
public:
    class Point
    {
    public:
        Point(float x = 0.0f, float y = 0.0f, float z = 0.0f, float w = 0.0f);
        Point& operator=(const Point& other);
        Point& operator+=(const Point& other);
        Point& operator-=(const Point& other);
        Point& operator*=(float s);
        Point& hkaNURBS_Point_operator_div_assign(float s);   // operator/= (kept copy, no map name)
        Point operator+(const Point& other) const;
        Point operator-(const Point& other) const;
        Point operator*(float s) const;
        Point operator/(float s) const;
        float operator[](int i) const;
        float hkaNURBS_Point_mag2() const;  // mag2 (kept copy, no map name)
        float mag() const;
        static float Dot(const Point& a, const Point& b);

        float point[4];
    };

private:
    static float Distance3D(const Point& a, const Point& b);
    static int RemoveCurveKnot(int n, int p, hkArray<float, hkContainerHeapAllocator>& U,
                               hkArray<Point, hkContainerHeapAllocator>& Pw, float u, int r, int s, int num, float TOL);
};

// The point operators of this unit and the Distance3D call tree (operator[] const, Dot, mag2, mag), defined out of
// line as in the game; each body compiles to its kept copy (0x141fc0830-0x141fc0b60, 0x141fc1080, 0x141fc4350,
// 0x141fc7090). They are defined here, not only declared, because the compiler then knows they leave the arrays
// alone and allocates the knot-removal loops as the game does.
// src: PC_PDB_2019 0x141fc0830
// @f4-second-body 0x141fc0830
hkaNURBS::Point::Point(float x, float y, float z, float w)
{
    point[0] = x;
    point[1] = y;
    point[2] = z;
    point[3] = w;
}

// src: PC_PDB_2019 0x141fc0860
// @f4-second-body 0x141fc0860
hkaNURBS::Point& hkaNURBS::Point::operator=(const Point& other)
{
    point[0] = other.point[0];
    point[1] = other.point[1];
    point[2] = other.point[2];
    point[3] = other.point[3];
    return *this;
}

// src: PC_PDB_2019 0x141fc0880
// @f4-second-body 0x141fc0880
hkaNURBS::Point& hkaNURBS::Point::operator+=(const Point& other)
{
    for (int i = 0; i < 4; i++)
        point[i] += other.point[i];
    return *this;
}

// src: PC_PDB_2019 0x141fc08d0
// @f4-second-body 0x141fc08d0
hkaNURBS::Point& hkaNURBS::Point::operator-=(const Point& other)
{
    for (int i = 0; i < 4; i++)
        point[i] -= other.point[i];
    return *this;
}

// src: PC_PDB_2019 0x141fc0920
// @f4-second-body 0x141fc0920
hkaNURBS::Point& hkaNURBS::Point::operator*=(float s)
{
    for (int i = 0; i < 4; i++)
        point[i] *= s;
    return *this;
}

// operator/=  src: reasoned name (kept copy 0x141fc0960, no map name)
// @f4-second-body 0x141fc0960
hkaNURBS::Point& hkaNURBS::Point::hkaNURBS_Point_operator_div_assign(float s)
{
    const float inv = 1.0f / s;
    for (int i = 0; i < 4; i++)
        point[i] *= inv;
    return *this;
}

// src: PC_PDB_2019 0x141fc09b0
// @f4-second-body 0x141fc09b0
hkaNURBS::Point hkaNURBS::Point::operator+(const Point& other) const
{
    Point result(*this);
    return result += other;
}

// src: PC_PDB_2019 0x141fc0a10
// @f4-second-body 0x141fc0a10
hkaNURBS::Point hkaNURBS::Point::operator-(const Point& other) const
{
    Point result(*this);
    return result -= other;
}

// src: PC_PDB_2019 0x141fc0a70
// @f4-second-body 0x141fc0a70
hkaNURBS::Point hkaNURBS::Point::operator*(float s) const
{
    Point result(*this);
    return result *= s;
}

// src: PC_PDB_2019 0x141fc0ad0
// @f4-second-body 0x141fc0ad0
hkaNURBS::Point hkaNURBS::Point::operator/(float s) const
{
    Point result(*this);
    return result.hkaNURBS_Point_operator_div_assign(s);
}

// Returns the scaled control point (scalar on the left).  src: reasoned name (kept copy 0x141fc7090, no map name;
// the PDB callee name is operator/, the code calls Point::operator*)
// @f4-second-body 0x141fc7090
hkaNURBS::Point operator_mul_hkaNURBS(float s, const hkaNURBS::Point& pt)
{
    return pt * s;
}

// src: PC_PDB_2019 0x141fc0b30
// @f4-second-body 0x141fc0b30
float hkaNURBS::Point::operator[](int i) const
{
    return point[i];
}

// src: PC_PDB_2019 0x141fc1080
// @f4-second-body 0x141fc1080
float hkaNURBS::Point::Dot(const Point& a, const Point& b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3];
}

// mag2  src: reasoned name (kept copy 0x141fc0b50, no map name)
// @f4-second-body 0x141fc0b50
float hkaNURBS::Point::hkaNURBS_Point_mag2() const
{
    return Dot(*this, *this);
}

// src: PC_PDB_2019 0x141fc0b60
// @f4-second-body 0x141fc0b60
float hkaNURBS::Point::mag() const
{
    return hkMath::sqrt(hkaNURBS_Point_mag2());
}

// src: PC_PDB_2019 0x141fc4350
// @f4-second-body 0x141fc4350
float hkaNURBS::Distance3D(const Point& a, const Point& b)
{
    return (b - a).mag();
}

// Removes the knot u (index r, multiplicity s) up to num times within the tolerance TOL (The NURBS Book,
// algorithm A5.8). Returns the number of removals.
// src: PC_PDB_2019 0x141fc4ca0
int hkaNURBS::RemoveCurveKnot(int n, int p, hkArray<float, hkContainerHeapAllocator>& U,
                              hkArray<Point, hkContainerHeapAllocator>& Pw, float u, int r, int s, int num, float TOL)
{
    int m = n + p + 1;
    int ord = p + 1;
    int fout = (2 * r - s - p) / 2;  // first control point out
    int last = r - s;
    int first = r - p;
    Point temp[7];
    int i;
    int j;

    int t;
    for (t = 0; t < num; t++)
    {
        // Eq. (5.28)
        int off = first - 1;  // difference in index between temp and Pw
        temp[0] = Pw[off];
        temp[last + 1 - off] = Pw[last + 1];
        i = first;
        j = last;
        int ii = 1;
        int jj = last - off;
        int remflag = 0;
        while (j - i > t)
        {
            // new control points for one removal step
            float alfi = (u - U[i]) / (U[i + ord + t] - U[i]);
            float alfj = (u - U[j - t]) / (U[j + ord] - U[j - t]);
            temp[ii] = (Pw[i] - operator_mul_hkaNURBS(1.0f - alfi, temp[ii - 1])) / alfi;
            temp[jj] = (Pw[j] - operator_mul_hkaNURBS(alfj, temp[jj + 1])) / (1.0f - alfj);
            i++;
            ii++;
            j--;
            jj--;
        }
        if (j - i < t)  // check whether the knot is removable
        {
            if (Distance3D(temp[ii - 1], temp[jj + 1]) <= TOL)
                remflag = 1;
        }
        else
        {
            float alfi = (u - U[i]) / (U[i + ord + t] - U[i]);
            if (Distance3D(Pw[i], operator_mul_hkaNURBS(alfi, temp[ii + t + 1]) + operator_mul_hkaNURBS(1.0f - alfi, temp[ii - 1])) <= TOL)
                remflag = 1;
        }
        if (remflag == 0)  // cannot remove any more knots
            break;

        // successful removal: save the new control points
        i = first;
        j = last;
        while (j - i > t)
        {
            Pw[i] = temp[i - off];
            Pw[j] = temp[j - off];
            i++;
            j--;
        }
        first--;
        last++;
    }
    if (t == 0)
        return 0;

    for (int k = r + 1; k <= m; k++)  // shift knots
        U[k - t] = U[k];
    j = fout;  // Pj through Pi will be overwritten
    i = j;
    for (int k = 1; k < t; k++)
    {
        if (k % 2 == 1)
            i++;
        else
            j--;
    }
    for (int k = i + 1; k <= n; k++)  // shift
    {
        Pw[j] = Pw[k];
        j++;
    }
    Pw.setSize(Pw.getSize() - num);
    U.setSize(U.getSize() - num);
    return t;
}
}   // namespace ns_hkaNURBS_RemoveCurveKnot

// @f4 0x141fc5c40  Havok/animation/internal/compression/spline/hkaNURBS.cpp:1369
namespace ns_hkaNURBS_LeastSquaresFit {
// Dense matrix stored row by row.  src: PC_PDB_2019 class name; members reasoned from the kept copies
template <typename T>
class hkaMatrix
{
public:
    hkaMatrix(int m, int n);
    hkaMatrix(int m, int n, T val);
    hkaMatrix(const hkaMatrix& other);
    ~hkaMatrix();
    int Height() const;  // number of rows (kept copy, no map name)
    int Width() const;
    int Size() const;
    T& operator()(int i);
    T& operator()(int i, int j);
    T operator()(int i) const;
    T operator()(int i, int j) const;
    hkaMatrix& hkaMatrix_float_operator_sub_assign(const hkaMatrix& other);  // operator-= (kept copy, no map name)
    hkaMatrix operator-(const hkaMatrix& other) const;
    void SetAll(const T& val);

    hkArray<T, hkContainerHeapAllocator> m_data;
    int m_rows;
    int m_cols;
};

// Sparse matrix of the least-squares system (coordinate list).  src: PC_PDB_2019 class name; members reasoned
template <typename T>
class hkaSparseLSQMatrix
{
public:
    hkaSparseLSQMatrix(int m, int n);
    ~hkaSparseLSQMatrix();
    int hkaSparseLSQMatrix_float_Height() const;  // number of rows (kept copy, no map name)
    void Set(int i, int j, T v);
    hkaMatrix<T> operator*(const hkaMatrix<T>& x) const;
    void Multiply(hkaMatrix<T>& y, const hkaMatrix<T>& x, hkaMatrix<T>& s) const;
    void MultiplyAdd(hkaMatrix<T>& y, const hkaMatrix<T>& x, hkaMatrix<T>& s) const;

    hkArray<T, hkContainerHeapAllocator> m_values;
    hkArray<int, hkContainerHeapAllocator> m_rowIndices;
    hkArray<int, hkContainerHeapAllocator> m_colIndices;
    int m_rows;
    int m_cols;
};

// Conjugate gradient solver of the normal equations.  src: PC_PDB_2019 class name
template <typename T>
class hkaCGSolver
{
public:
    static hkBool Solve(const hkaSparseLSQMatrix<T>& A, hkaMatrix<T>& X, const hkaMatrix<T>& B, int maxIter, T tol);
private:
    static hkBool SolveOneColumn(const hkaSparseLSQMatrix<T>& A, hkaMatrix<T>& x, const hkaMatrix<T>& b, int maxIter,
                                 T tol);
    static T InnerProduct(const hkaMatrix<T>& a, const hkaMatrix<T>& b);
    static void ScaleAdd(hkaMatrix<T>& x, const T& alpha, const hkaMatrix<T>& d);
    static void ScaleAdd(hkaMatrix<T>& x, const hkaMatrix<T>& a, const T& beta, const hkaMatrix<T>& b);
    static void CopyNegative(hkaMatrix<T>& x, const hkaMatrix<T>& b);
    static void Negate(hkaMatrix<T>& x);
};

class hkaNURBS
{
public:
    class Point
    {
    public:
        Point(float x = 0.0f, float y = 0.0f, float z = 0.0f, float w = 0.0f);
        Point& operator=(const Point& other);
        Point& operator+=(const Point& other);
        Point& operator-=(const Point& other);
        Point& operator*=(float s);
        Point& hkaNURBS_Point_operator_div_assign(float s);   // operator/= (kept copy, no map name)
        Point operator+(const Point& other) const;
        Point operator-(const Point& other) const;
        Point operator*(float s) const;
        Point operator/(float s) const;
        float operator[](int i) const;
        float& hkaNURBS_Point_operator_index_2(int i);  // operator[] (kept copy, no map name)
        float hkaNURBS_Point_mag2() const;  // mag2 (kept copy, no map name)
        float mag() const;
        static float Dist(const Point& a, const Point& b);
        static float Dot(const Point& a, const Point& b);

        float point[4];
    };

private:
    static int FindSpan(int n, int p, float u, const hkArray<float, hkContainerHeapAllocator>& U);
    static void BasisFuns(int i, float u, int p, const hkArray<float, hkContainerHeapAllocator>& U, float* const N);
    static Point CurvePoint(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
                            const hkArray<Point, hkContainerHeapAllocator>& P, float u);
    static float OneBasisFun(int p, int m, const hkArray<float, hkContainerHeapAllocator>& U, int i, float u);
    static hkBool IsUnique(int r, const hkArray<float, hkContainerHeapAllocator>& U, int m);
    static hkBool IsWellPosed(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U, int mb,
                              const hkArray<float, hkContainerHeapAllocator>& ub, float tol);
    static hkBool WithinTolerance(int n, int p, const hkArray<Point, hkContainerHeapAllocator>& P,
                                  const hkArray<float, hkContainerHeapAllocator>& U, int m,
                                  const hkArray<Point, hkContainerHeapAllocator>& Q,
                                  const hkArray<float, hkContainerHeapAllocator>& ub, float E);
    static hkBool LeastSquaresFit(int n, int p, hkArray<Point, hkContainerHeapAllocator>& P,
                                  const hkArray<float, hkContainerHeapAllocator>& U, int m,
                                  const hkArray<Point, hkContainerHeapAllocator>& Q,
                                  const hkArray<float, hkContainerHeapAllocator>& ub, float numericalTolerance,
                                  float errorBound);
};

// The whole call tree of LeastSquaresFit in this unit (point operators, curve evaluation, the matrix classes and the
// conjugate gradient solver) is defined here, each body compiling to its kept copy, because the compiler uses the
// bodies to know what each call writes; with declarations only the fit's code differs.
// src: PC_PDB_2019 0x141fc0830
// @f4-second-body 0x141fc0830
hkaNURBS::Point::Point(float x, float y, float z, float w)
{
    point[0] = x;
    point[1] = y;
    point[2] = z;
    point[3] = w;
}

// src: PC_PDB_2019 0x141fc0860
// @f4-second-body 0x141fc0860
hkaNURBS::Point& hkaNURBS::Point::operator=(const Point& other)
{
    point[0] = other.point[0];
    point[1] = other.point[1];
    point[2] = other.point[2];
    point[3] = other.point[3];
    return *this;
}

// src: PC_PDB_2019 0x141fc0880
// @f4-second-body 0x141fc0880
hkaNURBS::Point& hkaNURBS::Point::operator+=(const Point& other)
{
    for (int i = 0; i < 4; i++)
        point[i] += other.point[i];
    return *this;
}

// src: PC_PDB_2019 0x141fc08d0
// @f4-second-body 0x141fc08d0
hkaNURBS::Point& hkaNURBS::Point::operator-=(const Point& other)
{
    for (int i = 0; i < 4; i++)
        point[i] -= other.point[i];
    return *this;
}

// src: PC_PDB_2019 0x141fc0920
// @f4-second-body 0x141fc0920
hkaNURBS::Point& hkaNURBS::Point::operator*=(float s)
{
    for (int i = 0; i < 4; i++)
        point[i] *= s;
    return *this;
}

// operator/=  src: reasoned name (kept copy 0x141fc0960, no map name)
// @f4-second-body 0x141fc0960
hkaNURBS::Point& hkaNURBS::Point::hkaNURBS_Point_operator_div_assign(float s)
{
    const float inv = 1.0f / s;
    for (int i = 0; i < 4; i++)
        point[i] *= inv;
    return *this;
}

// src: PC_PDB_2019 0x141fc09b0
// @f4-second-body 0x141fc09b0
hkaNURBS::Point hkaNURBS::Point::operator+(const Point& other) const
{
    Point result(*this);
    return result += other;
}

// src: PC_PDB_2019 0x141fc0a10
// @f4-second-body 0x141fc0a10
hkaNURBS::Point hkaNURBS::Point::operator-(const Point& other) const
{
    Point result(*this);
    return result -= other;
}

// src: PC_PDB_2019 0x141fc0a70
// @f4-second-body 0x141fc0a70
hkaNURBS::Point hkaNURBS::Point::operator*(float s) const
{
    Point result(*this);
    return result *= s;
}

// src: PC_PDB_2019 0x141fc0ad0
// @f4-second-body 0x141fc0ad0
hkaNURBS::Point hkaNURBS::Point::operator/(float s) const
{
    Point result(*this);
    return result.hkaNURBS_Point_operator_div_assign(s);
}

// Returns the scaled control point (scalar on the left).  src: reasoned name (kept copy 0x141fc7090, no map name;
// the PDB callee name is operator/, the code calls Point::operator*)
// @f4-second-body 0x141fc7090
hkaNURBS::Point operator_mul_hkaNURBS(float s, const hkaNURBS::Point& pt)
{
    return pt * s;
}

// src: PC_PDB_2019 0x141fc0b30
// @f4-second-body 0x141fc0b30
float hkaNURBS::Point::operator[](int i) const
{
    return point[i];
}

// src: PC_PDB_2019 0x141fc1080
// @f4-second-body 0x141fc1080
float hkaNURBS::Point::Dot(const Point& a, const Point& b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3];
}

// mag2  src: reasoned name (kept copy 0x141fc0b50, no map name)
// @f4-second-body 0x141fc0b50
float hkaNURBS::Point::hkaNURBS_Point_mag2() const
{
    return Dot(*this, *this);
}

// src: PC_PDB_2019 0x141fc0b60
// @f4-second-body 0x141fc0b60
float hkaNURBS::Point::mag() const
{
    return hkMath::sqrt(hkaNURBS_Point_mag2());
}

// operator[]  src: reasoned name (kept copy 0x141fc0b40, no map name)
// @f4-second-body 0x141fc0b40
float& hkaNURBS::Point::hkaNURBS_Point_operator_index_2(int i)
{
    return point[i];
}

// src: PC_PDB_2019 0x141fc1050
// @f4-second-body 0x141fc1050
float hkaNURBS::Point::Dist(const Point& a, const Point& b)
{
    return (a - b).mag();
}

// Knot span index (The NURBS Book, algorithm A2.1).
// src: PC_PDB_2019 0x141fc1f50
// @f4-second-body 0x141fc1f50
int hkaNURBS::FindSpan(int n, int p, float u, const hkArray<float, hkContainerHeapAllocator>& U)
{
    if (u == U[n + 1])  // special case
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

// Nonvanishing basis functions (The NURBS Book, algorithm A2.2).
// src: PC_PDB_2019 0x141fc3090
// @f4-second-body 0x141fc3090
void hkaNURBS::BasisFuns(int i, float u, int p, const hkArray<float, hkContainerHeapAllocator>& U, float* const N)
{
    float right[4];
    float left[4];
    N[0] = 1.0f;
    for (int j = 1; j <= p; j++)
    {
        left[j] = u - U[i + 1 - j];
        right[j] = U[i + j] - u;
        float saved = 0.0f;
        for (int r = 0; r < j; r++)
        {
            float temp = N[r] / (right[r + 1] + left[j - r]);
            N[r] = saved + right[r + 1] * temp;
            saved = left[j - r] * temp;
        }
        N[j] = saved;
    }
}

// Point on a B-spline curve (The NURBS Book, algorithm A3.1).
// src: PC_PDB_2019 0x141fc1d90
// @f4-second-body 0x141fc1d90
hkaNURBS::Point hkaNURBS::CurvePoint(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
                                    const hkArray<Point, hkContainerHeapAllocator>& P, float u)
{
    int span = FindSpan(n, p, u, U);
    float N[4];
    BasisFuns(span, u, p, U, N);
    Point C = operator_mul_hkaNURBS(N[0], P[span - p]);
    for (int i = 1; i <= p; i++)
        C += operator_mul_hkaNURBS(N[i], P[span - p + i]);
    return C;
}

// src: PC_PDB_2019 0x141fc32e0
// @f4-second-body 0x141fc32e0
float hkaNURBS::OneBasisFun(int p, int m, const hkArray<float, hkContainerHeapAllocator>& U, int i, float u)
{
    float N[4];
    if ((i == 0 && u == U[0]) || (i == m - p - 1 && u == U[m]))  // special cases
        return 1.0f;
    if (u < U[i] || u >= U[i + p + 1])  // local property
        return 0.0f;
    for (int j = 0; j <= p; j++)  // initialize zeroth-degree functions
    {
        if (u >= U[i + j] && u < U[i + j + 1])
            N[j] = 1.0f;
        else
            N[j] = 0.0f;
    }
    for (int k = 1; k <= p; k++)  // compute the triangular table
    {
        float saved;
        if (N[0] == 0.0f)
            saved = 0.0f;
        else
            saved = ((u - U[i]) * N[0]) / (U[i + k] - U[i]);
        for (int j = 0; j < p - k + 1; j++)
        {
            float Uleft = U[i + j + 1];
            float Uright = U[i + j + k + 1];
            if (N[j + 1] == 0.0f)
            {
                N[j] = saved;
                saved = 0.0f;
            }
            else
            {
                float temp = N[j + 1] / (Uright - Uleft);
                N[j] = saved + (Uright - u) * temp;
                saved = (u - Uleft) * temp;
            }
        }
    }
    return N[0];
}

// src: PC_PDB_2019 0x141fc74b0
// @f4-second-body 0x141fc74b0
template <typename T>
hkaMatrix<T>::hkaMatrix(int m, int n)
    : m_rows(m), m_cols(n)
{
    m_data.setSize(m * n);
}

// src: PC_PDB_2019 0x141fc7530
// @f4-second-body 0x141fc7530
template <typename T>
hkaMatrix<T>::hkaMatrix(int m, int n, T val)
    : m_rows(m), m_cols(n)
{
    m_data.setSize(m * n);
    for (int i = 0; i < m * n; i++)
        m_data[i] = val;
}

// src: PC_PDB_2019 0x141fc73f0
// @f4-second-body 0x141fc73f0
template <typename T>
hkaMatrix<T>::hkaMatrix(const hkaMatrix& other)
    : m_rows(other.m_rows), m_cols(other.m_cols)
{
    m_data.setSize(Size());
    for (int i = 0; i < m_rows * m_cols; i++)
        m_data[i] = other.m_data[i];
}

// src: PC_PDB_2019 0x141fc76c0
// @f4-second-body 0x141fc76c0
template <typename T>
hkaMatrix<T>::~hkaMatrix()
{
}

// Number of rows.  src: reasoned name (kept copy 0x141fc7a40, no map name)
// @f4-second-body 0x141fc7a40
template <typename T>
int hkaMatrix<T>::Height() const
{
    return m_rows;
}

// src: PC_PDB_2019 0x141fc83a0
// @f4-second-body 0x141fc83a0
template <typename T>
int hkaMatrix<T>::Width() const
{
    return m_cols;
}

// src: PC_PDB_2019 0x141fc7fa0
// @f4-second-body 0x141fc7fa0
template <typename T>
int hkaMatrix<T>::Size() const
{
    return m_rows * m_cols;
}

// src: PC_PDB_2019 0x141fc78e0
// @f4-second-body 0x141fc78e0
template <typename T>
T& hkaMatrix<T>::operator()(int i)
{
    return m_data[i];
}

// src: PC_PDB_2019 0x141fc78f0
// @f4-second-body 0x141fc78f0
template <typename T>
T& hkaMatrix<T>::operator()(int i, int j)
{
    return m_data[i * m_cols + j];
}

// src: PC_PDB_2019 0x141fc7910
// @f4-second-body 0x141fc7910
template <typename T>
T hkaMatrix<T>::operator()(int i) const
{
    return m_data[i];
}

// src: PC_PDB_2019 0x141fc7920
// @f4-second-body 0x141fc7920
template <typename T>
T hkaMatrix<T>::operator()(int i, int j) const
{
    return m_data[i * m_cols + j];
}

// operator-=  src: reasoned name (kept copy 0x141fc7940, no map name)
// @f4-second-body 0x141fc7940
template <typename T>
hkaMatrix<T>& hkaMatrix<T>::hkaMatrix_float_operator_sub_assign(const hkaMatrix& other)
{
    for (int i = 0; i < m_rows * m_cols; i++)
        m_data[i] -= other.m_data[i];
    return *this;
}

// src: PC_PDB_2019 0x141fc78a0
// @f4-second-body 0x141fc78a0
template <typename T>
hkaMatrix<T> hkaMatrix<T>::operator-(const hkaMatrix& other) const
{
    hkaMatrix result(*this);
    result.hkaMatrix_float_operator_sub_assign(other);
    return result;
}

// src: PC_PDB_2019 0x141fc7f10
// @f4-second-body 0x141fc7f10
template <typename T>
void hkaMatrix<T>::SetAll(const T& val)
{
    const int size = m_rows * m_cols;
    for (int i = 0; i < size; i++)
        m_data[i] = val;
}

// src: PC_PDB_2019 0x141fc7610
// @f4-second-body 0x141fc7610
template <typename T>
hkaSparseLSQMatrix<T>::hkaSparseLSQMatrix(int m, int n)
    : m_rows(m), m_cols(n)
{
}

// src: PC_PDB_2019 0x141fc7720
// @f4-second-body 0x141fc7720
template <typename T>
hkaSparseLSQMatrix<T>::~hkaSparseLSQMatrix()
{
}

// Number of rows.  src: reasoned name (kept copy 0x141fc7a50, no map name)
// @f4-second-body 0x141fc7a50
template <typename T>
int hkaSparseLSQMatrix<T>::hkaSparseLSQMatrix_float_Height() const
{
    return m_rows;
}

// src: PC_PDB_2019 0x141fc7e30
// @f4-second-body 0x141fc7e30
template <typename T>
void hkaSparseLSQMatrix<T>::Set(int i, int j, T v)
{
    if (v != 0.0f)
    {
        m_rowIndices.pushBack(i);
        m_colIndices.pushBack(j);
        m_values.pushBack(v);
    }
}

// src: PC_PDB_2019 0x141fc7800
// @f4-second-body 0x141fc7800
template <typename T>
hkaMatrix<T> hkaSparseLSQMatrix<T>::operator*(const hkaMatrix<T>& x) const
{
    hkaMatrix<T> y(x.Height(), x.Width(), 0.0f);
    hkaMatrix<T> s(hkaSparseLSQMatrix_float_Height(), x.Width(), 0.0f);
    MultiplyAdd(y, x, s);
    return y;
}

// src: PC_PDB_2019 0x141fc7ae0
// @f4-second-body 0x141fc7ae0
template <typename T>
void hkaSparseLSQMatrix<T>::Multiply(hkaMatrix<T>& y, const hkaMatrix<T>& x, hkaMatrix<T>& s) const
{
    y.SetAll(0.0f);
    MultiplyAdd(y, x, s);
}

// y += A^T A x, with s = A x as scratch.  src: PC_PDB_2019 0x141fc7b40
// @f4-second-body 0x141fc7b40
template <typename T>
void hkaSparseLSQMatrix<T>::MultiplyAdd(hkaMatrix<T>& y, const hkaMatrix<T>& x, hkaMatrix<T>& s) const
{
    s.SetAll(0.0f);
    for (int j = 0; j < y.Width(); j++)
    {
        for (int k = 0; k < m_values.getSize(); k++)
            s(m_rowIndices[k], j) += x(m_colIndices[k], j) * m_values[k];
    }
    for (int j = 0; j < y.Width(); j++)
    {
        for (int k = 0; k < m_values.getSize(); k++)
            y(m_colIndices[k], j) += m_values[k] * s(m_rowIndices[k], j);
    }
}

// src: PC_PDB_2019 0x141fc7fb0
// @f4-second-body 0x141fc7fb0
template <typename T>
hkBool hkaCGSolver<T>::Solve(const hkaSparseLSQMatrix<T>& A, hkaMatrix<T>& X, const hkaMatrix<T>& B, int maxIter, T tol)
{
    hkaMatrix<T> x(X.Height(), 1);
    hkaMatrix<T> b(B.Height(), 1);
    for (int j = 0; j < X.Width(); j++)
    {
        for (int i = 0; i < X.Height(); i++)
        {
            x(i) = X(i, j);
            b(i) = B(i, j);
        }
        if (!SolveOneColumn(A, x, b, maxIter, tol))
            return false;
        for (int i = 0; i < X.Height(); i++)
            X(i, j) = x(i);
    }
    return true;
}

// src: PC_PDB_2019 0x141fc8170
// @f4-second-body 0x141fc8170
template <typename T>
hkBool hkaCGSolver<T>::SolveOneColumn(const hkaSparseLSQMatrix<T>& A, hkaMatrix<T>& x, const hkaMatrix<T>& b, int maxIter,
                                      T tol)
{
    const int n = x.Height();
    hkaMatrix<T> r = b - A * x;
    hkaMatrix<T> d(r);
    hkaMatrix<T> q(n, 1);
    hkaMatrix<T> s(A.hkaSparseLSQMatrix_float_Height(), 1);
    T deltaNew = InnerProduct(r, r);
    const T tol2 = tol * tol;
    int i = 0;
    while (i < maxIter)
    {
        if (deltaNew < tol2)
            return true;
        A.Multiply(q, d, s);
        T alpha = deltaNew / InnerProduct(d, q);
        ScaleAdd(x, alpha, d);
        i++;
        if (i % 50 == 0)
        {
            CopyNegative(r, b);
            A.MultiplyAdd(r, x, s);
            Negate(r);
        }
        else
        {
            alpha = -alpha;
            ScaleAdd(r, alpha, q);
        }
        const T deltaOld = deltaNew;
        deltaNew = InnerProduct(r, r);
        T beta = deltaNew / deltaOld;
        ScaleAdd(d, r, beta, d);
    }
    return false;
}

// src: PC_PDB_2019 0x141fc7a60
// @f4-second-body 0x141fc7a60
template <typename T>
T hkaCGSolver<T>::InnerProduct(const hkaMatrix<T>& a, const hkaMatrix<T>& b)
{
    const int n = a.Size();
    T sum = 0.0f;
    for (int i = 0; i < n; i++)
        sum += a(i) * b(i);
    return sum;
}

// x += alpha d.  src: PC_PDB_2019 0x141fc7d10
// @f4-second-body 0x141fc7d10
template <typename T>
void hkaCGSolver<T>::ScaleAdd(hkaMatrix<T>& x, const T& alpha, const hkaMatrix<T>& d)
{
    const int n = x.Size();
    for (int i = 0; i < n; i++)
        x(i) += d(i) * alpha;
}

// x = a + beta b.  src: PC_PDB_2019 0x141fc7d90
// @f4-second-body 0x141fc7d90
template <typename T>
void hkaCGSolver<T>::ScaleAdd(hkaMatrix<T>& x, const hkaMatrix<T>& a, const T& beta, const hkaMatrix<T>& b)
{
    const int n = a.Size();
    for (int i = 0; i < n; i++)
        x(i) = b(i) * beta + a(i);
}

// src: PC_PDB_2019 0x141fc79b0
// @f4-second-body 0x141fc79b0
template <typename T>
void hkaCGSolver<T>::CopyNegative(hkaMatrix<T>& x, const hkaMatrix<T>& b)
{
    const int n = x.Size();
    for (int i = 0; i < n; i++)
        x(i) = -b(i);
}

// src: PC_PDB_2019 0x141fc7c90
// @f4-second-body 0x141fc7c90
template <typename T>
void hkaCGSolver<T>::Negate(hkaMatrix<T>& x)
{
    const int n = x.Size();
    for (int i = 0; i < n; i++)
        x(i) = -x(i);
}

// hkArray<hkaNURBS::Point, hkContainerHeapAllocator>::swap  src: reasoned name (kept copy 0x141fc8700, no map name)
void hkArray_hkaNURBS_Point_hkContainerHeapAllocator_swap(hkArray<hkaNURBS::Point, hkContainerHeapAllocator>& a, hkArray<hkaNURBS::Point, hkContainerHeapAllocator>& b);

// src: PC_PDB_2019 0x141fc6b90
// @f4-second-body 0x141fc6b90
hkBool hkaNURBS::IsUnique(int r, const hkArray<float, hkContainerHeapAllocator>& U, int m)
{
    return r == m || U[r] != U[r + 1];
}

// Schoenberg-Whitney check: every non-empty knot span holds a parameter.  src: PC_PDB_2019 0x141fc6440
// @f4-second-body 0x141fc6440
hkBool hkaNURBS::IsWellPosed(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U, int mb,
                             const hkArray<float, hkContainerHeapAllocator>& ub, float tol)
{
    const int m = n + p + 1;
    hkArray<hkBool, hkContainerHeapAllocator> spanUsed(n + 1, false);
    for (int k = 0; k <= mb; k++)
    {
        const float u = ub[k];
        const int span = FindSpan(n, p, u, U);
        const float lo = U[span] + tol;
        const int next = (span == m) ? m : span + 1;
        if (u >= lo && u <= U[next] - tol)
            spanUsed[span - p] = true;
    }
    for (int i = 0; i <= n; i++)
    {
        if (IsUnique(i + p, U, m) && !spanUsed[i])
            return false;
    }
    return true;
}

// src: PC_PDB_2019 0x141fc58c0
// @f4-second-body 0x141fc58c0
hkBool hkaNURBS::WithinTolerance(int n, int p, const hkArray<Point, hkContainerHeapAllocator>& P,
                                 const hkArray<float, hkContainerHeapAllocator>& U, int m,
                                 const hkArray<Point, hkContainerHeapAllocator>& Q,
                                 const hkArray<float, hkContainerHeapAllocator>& ub, float E)
{
    hkBool within = true;
    for (int i = 0; i <= m; i++)
    {
        Point q = Q[i];
        Point c = CurvePoint(n, p, U, P, ub[i]);
        if (Point::Dist(q, c) > E * 1.1f)
            within = false;
    }
    return within;
}

// Least squares fit of the n + 1 control points to the m + 1 data points Q with the end points interpolated
// (The NURBS Book, section 9.4.1); the normal equations are solved by conjugate gradients.
// src: PC_PDB_2019 0x141fc5c40
hkBool hkaNURBS::LeastSquaresFit(int n, int p, hkArray<Point, hkContainerHeapAllocator>& P,
                                 const hkArray<float, hkContainerHeapAllocator>& U, int m,
                                 const hkArray<Point, hkContainerHeapAllocator>& Q,
                                 const hkArray<float, hkContainerHeapAllocator>& ub, float numericalTolerance,
                                 float errorBound)
{
    if (n > m)
        return false;

    hkaSparseLSQMatrix<float> AA(m - 1, n - 1);
    for (int i = 1; i < m; i++)
    {
        for (int j = 1; j < n; j++)
            AA.Set(i - 1, j - 1, OneBasisFun(p, n + p + 1, U, j, ub[i]));
    }

    hkaMatrix<float> b(n - 1, 4, 0.0f);
    hkArray<Point, hkContainerHeapAllocator> S(m + 1);
    S[0] = S[m] = Point();
    for (int k = 1; k < m; k++)
        S[k] = Q[k] - operator_mul_hkaNURBS(OneBasisFun(p, n + p + 1, U, 0, ub[k]), Q[0])
                    - operator_mul_hkaNURBS(OneBasisFun(p, n + p + 1, U, n, ub[k]), Q[m]);

    for (int i = 1; i < n; i++)
    {
        Point sum;
        for (int k = 1; k < m; k++)
            sum += operator_mul_hkaNURBS(OneBasisFun(p, n + p + 1, U, i, ub[k]), S[k]);
        for (int j = 0; j < 4; j++)
            b(i - 1, j) = sum.hkaNURBS_Point_operator_index_2(j);
    }

    if (!IsWellPosed(n, p, U, ub.getSize() - 1, ub, numericalTolerance))
        return false;

    hkaMatrix<float> xx(b.Height(), b.Width());
    for (int i = 0; i < xx.Height(); i++)
    {
        for (int j = 0; j < xx.Width(); j++)
            xx(i, j) = Q[i + 1][j];
    }

    hkBool status = hkaCGSolver<float>::Solve(AA, xx, b, 50, numericalTolerance);
    if (!status)
        return false;

    hkArray<Point, hkContainerHeapAllocator> PP;
    PP.setSize(n + 1);
    PP[0] = Q[0];
    PP[n] = Q[m];
    for (int i = 1; i < n; i++)
    {
        for (int j = 0; j < 4; j++)
            PP[i].hkaNURBS_Point_operator_index_2(j) = xx(i - 1, j);
    }

    if (WithinTolerance(n, p, PP, U, m, Q, ub, errorBound))
    {
        hkArray_hkaNURBS_Point_hkContainerHeapAllocator_swap(P, PP);
        return true;
    }
    return false;
}
}   // namespace ns_hkaNURBS_LeastSquaresFit

// @f4 0x141fc6440  Havok/animation/internal/compression/spline/hkaNURBS.cpp:1317
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaNURBS_IsWellPosed {
// src: layouts from PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout; function body rebuilt from the listing and PDB line map (hkanurbs.cpp lines 1317-1349); not ported from SDK source
// Layout header for hkaNURBS::IsWellPosed (0x141fc6440, 439 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?IsWellPosed@hkaNURBS@@CA?AVhkBool@@HHAEBV?$hkArray@MUhkContainerHeapAllocator@@@@H0M@Z
// signature:  private: static class hkBool __cdecl hkaNURBS::IsWellPosed(int,int,class hkArray<float,struct hkContainerHeapAllocator> const &,int,class hkArray<float,struct hkContainerHeapAllocator> const &,float)
// params:     int n, int p, hkArray<float,hkContainerHeapAllocator> const & U, int mb, hkArray<float,hkContainerHeapAllocator> const & ub, float tol
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x141fc1f50 hkaNURBS::FindSpan
// callee:     0x141fc6b90 hkaNURBS::IsUnique
// vcalls:     through vtable slots +0x18 (slot 3), +0x20 (slot 4)
// lines:      20 statement groups from the dev PDB line table (1.10.155 rva 0x1fc6430, relocations only)
//   +0x00..+0x18 hkanurbs.cpp:1317  11 ins
//   +0x19..+0x21 hkanurbs.cpp:1318  3 ins
//   +0x22..+0x23 hkanurbs.cpp:1323  1 ins
//   +0x24..+0x26 hkanurbs.cpp:1318  1 ins
//   +0x27..+0x7b hkanurbs.cpp:1323  24 ins  calls qword ptr [rax + 0x18]
//   +0x7c..+0xbf hkanurbs.cpp:1326  10 ins
//   +0xc0..+0xd7 hkanurbs.cpp:1328  7 ins  calls ?FindSpan@hkaNURBS@@CAHHHMAEBV?$hkArray@MUhkContainerHeapAll
//   +0xd8..+0xe6 hkanurbs.cpp:1330  4 ins
//   +0xe7..+0xf2 hkanurbs.cpp:1331  5 ins
//   +0xf3..+0xf7 hkanurbs.cpp:1333  2 ins
//   +0xf8..+0x102 hkanurbs.cpp:1331  2 ins
//   +0x103..+0x107 hkanurbs.cpp:1333  2 ins
//   +0x108..+0x10e hkanurbs.cpp:1335  2 ins
//   +0x10f..+0x127 hkanurbs.cpp:1326  7 ins
//   +0x128..+0x13f hkanurbs.cpp:1340  5 ins
//   +0x140..+0x15f hkanurbs.cpp:1342  9 ins  calls ?IsUnique@hkaNURBS@@CA?AVhkBool@@HAEBV?$hkArray@MUhkContaine
//   +0x160..+0x169 hkanurbs.cpp:1340  4 ins
//   +0x16a..+0x19a hkanurbs.cpp:1348  11 ins  calls qword ptr [rax + 0x20]
//   +0x19b..+0x1a9 hkanurbs.cpp:1349  9 ins
//   +0x1aa..+0x1b6 hkanurbs.cpp:1344  2 ins
//   statement order: 1317 1318 1323 1318 1323 1326 1328 1330 1331 1333 1331 1333 1335 1326 1340 1342 1340 1348 1349 1344
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkaNURBS.obj  (module hkaNURBS.obj, compiler 17.0.60610.1, build_diff relocations only, tier high)
// source:     Havok/Animation/Internal/Compression/Spline/hkaNURBS.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS HK_ANIMATION_BUILD _UNICODE UNICODE
// class hdr:  Havok/animation/internal/compression/spline/hkanurbs.h:13
// types:      1 defined here, 0 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkaNURBS;
// Havok/animation/internal/compression/spline/hkanurbs.h:13  (size 0x1)
class hkaNURBS
{
public:
private:
    static hkBool IsWellPosed(int n, int p, hkArray<float,hkContainerHeapAllocator> const & U, int mb, hkArray<float,hkContainerHeapAllocator> const & ub, float tol);   // the target
    static int FindSpan(int n, int p, float u, hkArray<float,hkContainerHeapAllocator> const & U);   // callee 0x141fc1f50
    static hkBool IsUnique(int i, hkArray<float,hkContainerHeapAllocator> const & U, int m);   // callee 0x141fc6b90
public:
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkaNURBS hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];

hkBool hkaNURBS::IsWellPosed(int n, int p, hkArray<float,hkContainerHeapAllocator> const & U, int mb, hkArray<float,hkContainerHeapAllocator> const & ub, float tol)
{
    int m = n + p + 1;
    hkArray<hkBool> found(n + 1, false);
    for (int j = 0; j <= mb; j++)
    {
        float u = ub[j];
        int span = FindSpan(n, p, u, U);
        float lo = U[span] + tol;
        int next = (span == m) ? m : span + 1;
        if (u >= lo && u <= U[next] - tol)
        {
            found[span - p] = true;
        }
    }
    for (int i = 0; i <= n; i++)
    {
        if (IsUnique(p + i, U, m) && !found[i])
        {
            return false;
        }
    }
    return true;
}
}   // namespace ns_hkaNURBS_IsWellPosed
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141fc6bc0  Havok/animation/internal/compression/spline/hkaNURBS.cpp:1521
namespace ns_hkaNURBS_ClosestPoint {
class hkaNURBS
{
public:
    class Point
    {
    public:
        Point(float x = 0.0f, float y = 0.0f, float z = 0.0f, float w = 0.0f);
        Point& operator=(const Point& other);
        Point& operator+=(const Point& other);
        Point& operator-=(const Point& other);
        Point& operator*=(float s);
        Point& hkaNURBS_Point_operator_div_assign(float s);   // operator/= (kept copy, no map name)
        Point operator+(const Point& other) const;
        Point operator-(const Point& other) const;
        Point operator*(float s) const;
        Point operator/(float s) const;
        float operator[](int i) const;
        float mag2() const;  // mag2 (kept copy, no map name)
        float mag() const;
        static float Dist(const Point& a, const Point& b);
        static float Dot(const Point& a, const Point& b);
        static float Cos(const Point& a, const Point& b);

        float point[4];
    };

private:
    static int FindSpan(int n, int p, float u, const hkArray<float, hkContainerHeapAllocator>& U);
    static void BasisFuns(int i, float u, int p, const hkArray<float, hkContainerHeapAllocator>& U, float* const N);
    static void DersBasisFuns(int i, float u, int p, int n, const hkArray<float, hkContainerHeapAllocator>& U,
                              float (* const ders)[4]);
    static Point CurvePoint(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
                            const hkArray<Point, hkContainerHeapAllocator>& P, float u);
    static void CurveDerivs(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
                            const hkArray<Point, hkContainerHeapAllocator>& P, float u, int d, Point* const CK);
    static float ClosestPoint(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
                              const hkArray<Point, hkContainerHeapAllocator>& P, const Point& Q, int d, int maxiter,
                              float e1, float e2);
};

// src: PC_PDB_2019 0x141fc0830
// @f4-second-body 0x141fc0830
hkaNURBS::Point::Point(float x, float y, float z, float w)
{
    point[0] = x;
    point[1] = y;
    point[2] = z;
    point[3] = w;
}

// src: PC_PDB_2019 0x141fc0860
// @f4-second-body 0x141fc0860
hkaNURBS::Point& hkaNURBS::Point::operator=(const Point& other)
{
    point[0] = other.point[0];
    point[1] = other.point[1];
    point[2] = other.point[2];
    point[3] = other.point[3];
    return *this;
}

// src: PC_PDB_2019 0x141fc0880
// @f4-second-body 0x141fc0880
hkaNURBS::Point& hkaNURBS::Point::operator+=(const Point& other)
{
    for (int i = 0; i < 4; i++)
        point[i] += other.point[i];
    return *this;
}

// src: PC_PDB_2019 0x141fc08d0
// @f4-second-body 0x141fc08d0
hkaNURBS::Point& hkaNURBS::Point::operator-=(const Point& other)
{
    for (int i = 0; i < 4; i++)
        point[i] -= other.point[i];
    return *this;
}

// src: PC_PDB_2019 0x141fc0920
// @f4-second-body 0x141fc0920
hkaNURBS::Point& hkaNURBS::Point::operator*=(float s)
{
    for (int i = 0; i < 4; i++)
        point[i] *= s;
    return *this;
}

// operator/=  src: reasoned name (kept copy 0x141fc0960, no map name)
// @f4-second-body 0x141fc0960
hkaNURBS::Point& hkaNURBS::Point::hkaNURBS_Point_operator_div_assign(float s)
{
    const float inv = 1.0f / s;
    for (int i = 0; i < 4; i++)
        point[i] *= inv;
    return *this;
}

// src: PC_PDB_2019 0x141fc09b0
// @f4-second-body 0x141fc09b0
hkaNURBS::Point hkaNURBS::Point::operator+(const Point& other) const
{
    Point result(*this);
    return result += other;
}

// src: PC_PDB_2019 0x141fc0a10
// @f4-second-body 0x141fc0a10
hkaNURBS::Point hkaNURBS::Point::operator-(const Point& other) const
{
    Point result(*this);
    return result -= other;
}

// src: PC_PDB_2019 0x141fc0a70
// @f4-second-body 0x141fc0a70
hkaNURBS::Point hkaNURBS::Point::operator*(float s) const
{
    Point result(*this);
    return result *= s;
}

// src: PC_PDB_2019 0x141fc0ad0
// @f4-second-body 0x141fc0ad0
hkaNURBS::Point hkaNURBS::Point::operator/(float s) const
{
    Point result(*this);
    return result.hkaNURBS_Point_operator_div_assign(s);
}

// Returns the scaled control point (scalar on the left).  src: reasoned name (kept copy 0x141fc7090, no map name;
// the PDB callee name is operator/, the code calls Point::operator*)
// @f4-second-body 0x141fc7090
hkaNURBS::Point operator_mul_hkaNURBS(float s, const hkaNURBS::Point& pt)
{
    return pt * s;
}

// src: PC_PDB_2019 0x141fc0b30
// @f4-second-body 0x141fc0b30
float hkaNURBS::Point::operator[](int i) const
{
    return point[i];
}

// src: PC_PDB_2019 0x141fc1080
// @f4-second-body 0x141fc1080
float hkaNURBS::Point::Dot(const Point& a, const Point& b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3];
}

// mag2  src: reasoned name (kept copy 0x141fc0b50, no map name)
// @f4-second-body 0x141fc0b50
float hkaNURBS::Point::mag2() const
{
    return Dot(*this, *this);
}

// src: PC_PDB_2019 0x141fc0b60
// @f4-second-body 0x141fc0b60
float hkaNURBS::Point::mag() const
{
    return hkMath::sqrt(mag2());
}

// src: PC_PDB_2019 0x141fc1050
// @f4-second-body 0x141fc1050
float hkaNURBS::Point::Dist(const Point& a, const Point& b)
{
    return (a - b).mag();
}

// src: PC_PDB_2019 0x141fc1140
// @f4-second-body 0x141fc1140
float hkaNURBS::Point::Cos(const Point& a, const Point& b)
{
    return Dot(a, b) / (a.mag() * b.mag());
}

// Basis functions and their derivatives (The NURBS Book, algorithm A2.3).
// src: PC_PDB_2019 0x141fc36e0
// @f4-second-body 0x141fc36e0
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

// Knot span index (The NURBS Book, algorithm A2.1).
// src: PC_PDB_2019 0x141fc1f50
// @f4-second-body 0x141fc1f50
int hkaNURBS::FindSpan(int n, int p, float u, const hkArray<float, hkContainerHeapAllocator>& U)
{
    if (u == U[n + 1])  // special case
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

// Nonvanishing basis functions (The NURBS Book, algorithm A2.2).
// src: PC_PDB_2019 0x141fc3090
// @f4-second-body 0x141fc3090
void hkaNURBS::BasisFuns(int i, float u, int p, const hkArray<float, hkContainerHeapAllocator>& U, float* const N)
{
    float right[4];
    float left[4];
    N[0] = 1.0f;
    for (int j = 1; j <= p; j++)
    {
        left[j] = u - U[i + 1 - j];
        right[j] = U[i + j] - u;
        float saved = 0.0f;
        for (int r = 0; r < j; r++)
        {
            float temp = N[r] / (right[r + 1] + left[j - r]);
            N[r] = saved + right[r + 1] * temp;
            saved = left[j - r] * temp;
        }
        N[j] = saved;
    }
}

// Point on a B-spline curve (The NURBS Book, algorithm A3.1).
// src: PC_PDB_2019 0x141fc1d90
// @f4-second-body 0x141fc1d90
hkaNURBS::Point hkaNURBS::CurvePoint(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
                                    const hkArray<Point, hkContainerHeapAllocator>& P, float u)
{
    int span = FindSpan(n, p, u, U);
    float N[4];
    BasisFuns(span, u, p, U, N);
    Point C = operator_mul_hkaNURBS(N[0], P[span - p]);
    for (int i = 1; i <= p; i++)
        C += operator_mul_hkaNURBS(N[i], P[span - p + i]);
    return C;
}

// Curve derivatives (The NURBS Book, algorithm A3.2).
// src: PC_PDB_2019 0x141fc6820
// @f4-second-body 0x141fc6820
void hkaNURBS::CurveDerivs(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
                           const hkArray<Point, hkContainerHeapAllocator>& P, float u, int d, Point* const CK)
{
    int du = hkMath::min2(d, p);
    for (int k = p + 1; k <= d; k++)
        CK[k] = Point();
    int span = FindSpan(n, p, u, U);
    float nders[4][4];
    DersBasisFuns(span, u, p, du, U, nders);
    for (int k = 0; k <= du; k++)
    {
        CK[k] = Point();
        for (int j = 0; j <= p; j++)
            CK[k] += operator_mul_hkaNURBS(nders[k][j], P[span - p + j]);
    }
}

// Point inversion by Newton iteration (The NURBS Book, section 6.1): the start value is the closest of d + 1
// equally spaced curve points; the iteration stops on point coincidence (e1), zero cosine (e2) or no progress.
// src: PC_PDB_2019 0x141fc6bc0
float hkaNURBS::ClosestPoint(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
                             const hkArray<Point, hkContainerHeapAllocator>& P, const Point& Q, int d, int maxiter,
                             float e1, float e2)
{
    float minDist = 3.40282e+38f;  // HK_REAL_MAX
    const int m = n + p + 1;
    float u = U[0];
    for (int i = 0; i <= d; i++)
    {
        const float ui = U[0] + (float)i / (float)d * (U[m] - U[0]);
        Point R = CurvePoint(n, p, U, P, ui);
        const float dist = Point::Dist(R, Q);
        if (dist < minDist)
        {
            minDist = dist;
            u = ui;
        }
    }

    for (int iter = 0; iter < maxiter; iter++)
    {
        Point CK[3];
        CurveDerivs(n, p, U, P, u, 2, CK);
        CK[0] -= Q;  // C(u) - Q
        const bool pointCoincidence = CK[0].mag() <= e1;
        const bool zeroCosine = Point::Cos(CK[1], CK[0]) <= e2;
        if (pointCoincidence && zeroCosine)
            break;
        const float uPrev = u;
        u = u - Point::Dot(CK[1], CK[0]) / (Point::Dot(CK[2], CK[0]) + CK[1].mag2());
        u = hkMath::max2(u, U[0]);
        u = hkMath::min2(u, U[m]);
        const float delta = hkMath::fabs(u - uPrev);
        if (pointCoincidence || zeroCosine || CK[1].mag() * delta <= e1)
            break;
    }
    return u;
}
}   // namespace ns_hkaNURBS_ClosestPoint
