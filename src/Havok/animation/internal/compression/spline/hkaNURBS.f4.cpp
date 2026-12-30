// Functions of Havok/animation/internal/compression/spline/hkaNURBS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141fc1460  Havok/animation/internal/compression/spline/hkaNURBS.cpp:907
namespace ns_hkaNURBS_GlobalCurveApproxErrBnd {
class hkaNURBS
{
public:
    class Point;
private:
    static void GlobalCurveApproxErrBnd(int m, const hkArray<Point, hkContainerHeapAllocator>& Q, int p, float E, int& n, hkArray<float, hkContainerHeapAllocator>& U, hkArray<Point, hkContainerHeapAllocator>& P);
    static void GlobalCurveApproxErrBnd(int m, const hkArray<Point, hkContainerHeapAllocator>& Q, hkArray<float, hkContainerHeapAllocator>& ub, hkBool computeU, int p, float E, int& n, hkArray<float, hkContainerHeapAllocator>& U, hkArray<Point, hkContainerHeapAllocator>& P);
    static void ChordLengthParameterization(int m, const hkArray<Point, hkContainerHeapAllocator>& Q, hkArray<float, hkContainerHeapAllocator>& ub);
};

// src: PC_PDB_2019 0x141fc1460
void hkaNURBS::GlobalCurveApproxErrBnd(int m, const hkArray<hkaNURBS::Point, hkContainerHeapAllocator>& Q, int p, float E, int& n, hkArray<float, hkContainerHeapAllocator>& U, hkArray<hkaNURBS::Point, hkContainerHeapAllocator>& P)
{
    hkArray<float, hkContainerHeapAllocator> ub(m + 1);
    ChordLengthParameterization(m, Q, ub);
    GlobalCurveApproxErrBnd(m, Q, ub, true, p, E, n, U, P);
}
}   // namespace ns_hkaNURBS_GlobalCurveApproxErrBnd

// @f4 0x141fc1740  Havok/animation/internal/compression/spline/hkaNURBS.cpp:950
namespace ns_hkaNURBS_GlobalCurveApproxErrBnd_hkBool {
class hkaNURBS
{
public:
    class Point
    {
    public:
        Point(hkFloat32 x = 0.0f, hkFloat32 y = 0.0f, hkFloat32 z = 0.0f, hkFloat32 w = 0.0f);
        Point& operator=(const Point& other);
        Point operator-(const Point& other) const;
        hkFloat32 mag() const;

        hkFloat32 m_data[4];
    };

private:
    static void __cdecl GlobalCurveApproxErrBnd(
        int m,
        const hkArray<Point>& Q,
        hkArray<hkFloat32>& ub,
        hkBool project,
        int p,
        hkFloat32 E,
        int& n,
        hkArray<hkFloat32>& U,
        hkArray<Point>& P);

    static Point __cdecl CurvePoint(
        int n,
        int p,
        const hkArray<hkFloat32>& U,
        const hkArray<Point>& P,
        hkFloat32 u);

    static hkFloat32 __cdecl ClosestPoint(
        int n,
        int p,
        const hkArray<hkFloat32>& U,
        const hkArray<Point>& P,
        const Point& Q,
        int maxIter1,
        int maxIter2,
        hkFloat32 eps1,
        hkFloat32 eps2);

    static hkFloat32 __cdecl OneBasisFun(
        int p,
        int m,
        const hkArray<hkFloat32>& U,
        int i,
        hkFloat32 u);

    static int __cdecl Multiplicity(int r, int m, const hkArray<hkFloat32>& U);

    static int __cdecl RemoveKnotsBoundCurve(
        int& n,
        int p,
        hkArray<hkFloat32>& U,
        hkArray<Point>& P,
        int m,
        const hkArray<hkFloat32>& ub,
        hkArray<hkFloat32>& e,
        hkFloat32 E,
        const hkArray<Point>& Q);

    static int __cdecl RemoveCurveKnot(
        int n,
        int p,
        hkArray<hkFloat32>& U,
        hkArray<Point>& P,
        hkFloat32 u,
        int r,
        int s,
        int num,
        hkFloat32 tol);

    static void __cdecl ComputeBounds(
        int n,
        int p,
        const hkArray<hkFloat32>& U,
        const hkArray<Point>& P,
        hkArray<hkFloat32>& Br,
        int lo,
        int hi);

    static int __cdecl Find(hkFloat32 u, const hkArray<hkFloat32>& U, int m);
    static int __cdecl DegreeElevateKnotVector(hkArray<hkFloat32>& U, int m);
    static int __cdecl DegreeLowerKnotVector(hkArray<hkFloat32>& U, int m);

    static hkBool __cdecl LeastSquaresFit(
        int n,
        int p,
        hkArray<Point>& P,
        const hkArray<hkFloat32>& U,
        int m,
        const hkArray<Point>& Q,
        const hkArray<hkFloat32>& ub,
        hkFloat32 eps,
        hkFloat32 E);

    static void __cdecl DegreeElevateCurve(
        int& n,
        int p,
        hkArray<hkFloat32>& U,
        hkArray<Point>& P,
        int t);

    static int __cdecl UniqueKnot(int idx, const hkArray<hkFloat32>& U, int m);
    static void __cdecl Remove(int idx, hkArray<hkFloat32>& arr, int size);
    static int __cdecl MinIndex(const hkArray<hkFloat32>& arr, int size);

    static void __cdecl UpdateFit(
        int m,
        const hkArray<Point>& Q,
        int n,
        int p,
        const hkArray<hkFloat32>& U,
        const hkArray<Point>& P,
        hkArray<hkFloat32>& e,
        hkArray<hkFloat32>& ub,
        int maxIter1,
        int maxIter2,
        hkFloat32 eps1,
        hkFloat32 eps2,
        hkBool project);
};

void __cdecl hkaNURBS::GlobalCurveApproxErrBnd(
    int m,
    const hkArray<Point>& Q,
    hkArray<hkFloat32>& ub,
    hkBool project,
    int p,
    hkFloat32 E,
    int& n,
    hkArray<hkFloat32>& U,
    hkArray<Point>& P)
{
    n = m;
    U.setSize(m + 3);
    P.setSize(n + 1);

    U[0] = ub[0];
    U[m + 2] = ub[m];
    for (int i = 0; i <= m; i++)
    {
        U[i + 1] = ub[i];
        P[i] = Q[i];
    }

    hkArray<hkFloat32> e(m + 1, 0.0f);

    int knotsRemoved = 0;
    for (int deg = 1; deg <= p; deg++)
    {
        knotsRemoved = RemoveKnotsBoundCurve(n, deg, U, P, m, ub, e, E, Q);
        if (deg == p)
        {
            break;
        }

        int numUnique = DegreeElevateKnotVector(U, n + deg + 1);
        n += numUnique + 1;
        P.setSize(n + 1);

        hkBool fitStatus = LeastSquaresFit(n, deg + 1, P, U, m, Q, ub, 1e-5f, E);
        if (!fitStatus)
        {
            int numLowered = DegreeLowerKnotVector(U, n + deg + 1);
            n -= numLowered + 1;
            P.setSize(n + 1);
            DegreeElevateCurve(n, deg, U, P, 1);
        }

        UpdateFit(m, Q, n, deg + 1, U, P, e, ub, 100, 10, 1e-6f, 1e-6f, project);
    }

    if (knotsRemoved != 0)
    {
        LeastSquaresFit(n, p, P, U, m, Q, ub, 1e-5f, E);
        UpdateFit(m, Q, n, p, U, P, e, ub, 100, 10, 1e-6f, 1e-6f, project);
        RemoveKnotsBoundCurve(n, p, U, P, m, ub, e, E, Q);
    }
}

int __cdecl hkaNURBS::RemoveKnotsBoundCurve(
    int& n,
    int p,
    hkArray<hkFloat32>& U,
    hkArray<Point>& P,
    int m,
    const hkArray<hkFloat32>& ub,
    hkArray<hkFloat32>& e,
    hkFloat32 E,
    const hkArray<Point>& Q)
{
    (void)Q;
    int origN = n;
    int knotIdxMax = n + p + 1;
    int numKnots = knotIdxMax + 1;

    hkArray<hkFloat32> Br(numKnots, 3.40282e38f);
    hkArray<hkFloat32> temp(m + 1, 0.0f);
    hkArray<hkFloat32> newError(m + 1, 0.0f);
    hkArray<hkFloat32> scratchA(m + 1);
    hkArray<hkFloat32> scratchB(m + 1);

    ComputeBounds(n, p, U, P, Br, p + 1, knotIdxMax - p - 1);
    int r = MinIndex(Br, numKnots);
    int s = Multiplicity(r, knotIdxMax, U);

    while (Br[r] != 3.40282e38f)
    {
        int off;
        hkFloat32 alpha;
        if (((p + s) % 2) == 0)
        {
            off = r - (p + s) / 2;
            alpha = 0.0f;
        }
        else
        {
            off = r - (p + 1 + s) / 2 + 1;
            alpha = (U[r] - U[off]) / (U[off + p + 1] - U[off]);
        }

        int k1 = Find(U[off], ub, m);
        int k2 = Find(U[off + p + 1], ub, m) - 1;
        hkFloat32 maxErr = 0.0f;
        for (int k = k1; k <= k2; k++)
        {
            hkFloat32 nVal = OneBasisFun(p, knotIdxMax, U, off, ub[k]);
            hkFloat32 err = nVal * ((1.0f - alpha) * Br[r]);
            temp[k] = err;
            hkFloat32 total = err + e[k];
            maxErr = hkMath::max2(maxErr, total);
            newError[k] = total;
        }

        if (maxErr <= E)
        {
            hkArray<hkFloat32> savedE;
            savedE = e;
            for (int k = k1; k <= k2; k++)
            {
                e[k] = newError[k];
            }
            RemoveCurveKnot(n, p, U, P, U[r], r, s, 1, 3.40282e38f);
            n--;
            knotIdxMax--;
            numKnots = knotIdxMax + 1;
            if (numKnots <= 2 * p + 2)
            {
                break;
            }
            Remove(r, Br, numKnots);
            int hi = UniqueKnot(hkMath::min2(r - s + p, n), U, knotIdxMax);
            int lo = UniqueKnot(hkMath::max2(r - p, p + 1), U, knotIdxMax);
            ComputeBounds(n, p, U, P, Br, lo, hi);
        }
        else
        {
            Br[r] = 3.40282e38f;
        }

        r = MinIndex(Br, numKnots);
        s = Multiplicity(r, knotIdxMax, U);
    }

    return origN - n;
}

void __cdecl hkaNURBS::UpdateFit(
    int m,
    const hkArray<Point>& Q,
    int n,
    int p,
    const hkArray<hkFloat32>& U,
    const hkArray<Point>& P,
    hkArray<hkFloat32>& e,
    hkArray<hkFloat32>& ub,
    int maxIter1,
    int maxIter2,
    hkFloat32 eps1,
    hkFloat32 eps2,
    hkBool project)
{
    for (int i = 0; i <= m; i++)
    {
        hkFloat32 u = project ? ClosestPoint(n, p, U, P, Q[i], maxIter1, maxIter2, eps1, eps2) : ub[i];
        Point pt = CurvePoint(n, p, U, P, u);
        ub[i] = u;
        e[i] = (Q[i] - pt).mag();
    }
}
}   // namespace ns_hkaNURBS_GlobalCurveApproxErrBnd_hkBool

// @f4 0x141fc7150  Havok/common/base/container/array/hkArrayUtil.inl:15
struct Type
{
    Type(float x, float y, float z, float w);

    float v[4];
};

void hkArrayUtil_construct_hkaNURBS_Point(Type* items, int count)
{
    for (int i = 0; i < count; ++i)
        new (&items[i]) Type(0.0f, 0.0f, 0.0f, 0.0f);
}

// @f4 0x141fc8170  Havok/animation/internal/compression/spline/hkacgsolver.h:90

template <typename FT>
class hkaMatrix
{
public:
	hkaMatrix(int numRows, int numColumns);
	hkaMatrix(const hkaMatrix& other);
	~hkaMatrix();
	hkaMatrix operator-(const hkaMatrix& other) const;

	FT* m_data;
	int m_size;
	int m_capacityAndFlags;
	int m_numRows;
	int m_numColumns;
};

template <typename FT>
class hkaSparseLSQMatrix
{
public:
	hkaMatrix<FT> operator*(const hkaMatrix<FT>& x) const;
	void Multiply(hkaMatrix<FT>& result, const hkaMatrix<FT>& x, hkaMatrix<FT>& temp) const;
	void MultiplyAdd(hkaMatrix<FT>& result, const hkaMatrix<FT>& x, hkaMatrix<FT>& temp) const;
};

int hkaMatrix_float_Height(const hkaMatrix<float>& matrix);
int hkaSparseLSQMatrix_float_Height(const hkaSparseLSQMatrix<float>& matrix);

template <typename FT>
class hkaCGSolver
{
public:
	static hkBool SolveOneColumn(const hkaSparseLSQMatrix<FT>& A, hkaMatrix<FT>& x, const hkaMatrix<FT>& b, int maxIterations, FT tolerance);

private:
	static FT InnerProduct(const hkaMatrix<FT>& a, const hkaMatrix<FT>& b);
	static void ScaleAdd(hkaMatrix<FT>& x, const FT& a, const hkaMatrix<FT>& y);
	static void ScaleAdd(hkaMatrix<FT>& result, const hkaMatrix<FT>& x, const FT& a, const hkaMatrix<FT>& y);
	static void CopyNegative(hkaMatrix<FT>& result, const hkaMatrix<FT>& x);
	static void Negate(hkaMatrix<FT>& x);
};

// src: PC_PDB_2019 0x141fc8170
template <>
hkBool hkaCGSolver<float>::SolveOneColumn(const hkaSparseLSQMatrix<float>& A, hkaMatrix<float>& x, const hkaMatrix<float>& b, int maxIterations, float tolerance)
{
	const int n = hkaMatrix_float_Height(x);
	hkaMatrix<float> r = b - A * x;
	hkaMatrix<float> d(r);
	hkaMatrix<float> q(n, 1);
	hkaMatrix<float> temp(hkaSparseLSQMatrix_float_Height(A), 1);

	float deltaNew = InnerProduct(r, r);
	const float epsilon = tolerance * tolerance;

	for (int i = 0; i < maxIterations;)
	{
		if (!(deltaNew >= epsilon))
		{
			return true;
		}
		A.Multiply(q, d, temp);
		const float dq = InnerProduct(d, q);
		ScaleAdd(x, deltaNew / dq, d);
		i++;
		if ((i % 50) == 0)
		{
			CopyNegative(r, b);
			A.MultiplyAdd(r, x, temp);
			Negate(r);
		}
		else
		{
			ScaleAdd(r, -(deltaNew / dq), q);
		}
		float deltaOld = deltaNew;
		deltaNew = InnerProduct(r, r);
		ScaleAdd(d, r, deltaNew / deltaOld, d);
	}
	return false;
}
