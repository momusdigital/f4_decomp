#include "f4_common.h"
#include "hkPlanarPrelude.h"

template <> void hkArrayBase<hkVector4f>::_append(hkMemoryAllocator& alloc, const hkVector4f* a, int numElems);

int hkError_messageWarning(int id, const char* description, const char* file, int line);

class hkgpConvexHull {
public:
    struct BuildConfig {
        hkBool m_allowLowerDimensions;
        hkBool m_alwaysComputeProjectionPlane;
        hkFloat32 m_minCosAngle;
        hkBool m_setSourceIndices;
        hkBool m_buildIndices;
        hkBool m_buildMassProperties;
        hkBool m_sortInputs;
        hkBool m_internalInputs;
        hkBool m_checkForDegeneratedMassProperties;
        hkBool m_ensurePlaneEnclosing;
    };

    int buildFromPlanes(const hkVector4f* planes, int numPlanes, const BuildConfig& config);
};

class hkgpConvexHullImpl {
public:
    struct PositionAsTransform {
    };

    struct Vertex {
        Vertex* m_next;
        Vertex* m_previous;
        hkVector4f m_source;
    };

    struct VertexIterator {
        Vertex* m_item;

        VertexIterator(Vertex* item) : m_item(item) {}
        operator const VertexIterator*() const { return m_item ? this : 0; }
        void next() { m_item = m_item->m_next; }
    };

    hkBool ensureContainment(const hkArray<hkVector4f, hkContainerHeapAllocator>& points);
    hkSimdFloat32 maxDistance(const hkArray<hkVector4f, hkContainerHeapAllocator>& points, hkVector4f& plane) const;
    void refitDomainFromSources();
    template <class P> void buildIndices();
    template <class P> hkResult buildMassProperties();

    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull* m_hull;
    unsigned char m_meshHeader[0x18];
    Vertex* m_firstVertex;
    unsigned char m_meshRest[0x30];
    hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
    unsigned char m_pad78[0x168];
    int m_dimensions;
    int m_pid;
    unsigned int m_uid;
    bool m_hasMassProperties;
    bool m_degeneratedMassProperties;
    bool m_hasIndexing;
};

static_assert(sizeof(hkgpConvexHullImpl) == 496, "hkgpConvexHullImpl layout");

// src: PC_PDB_2019 0x141829740
hkBool hkgpConvexHullImpl::ensureContainment(const hkArray<hkVector4f, hkContainerHeapAllocator>& points)
{
    if (m_dimensions > 2 && m_dimensions < 4)
    {
        hkArray<hkVector4f, hkContainerHeapAllocator> planes;
        planes.append(m_planes.begin(), m_planes.getSize());

        if (planes.getSize() < 4)
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "hkgpConvexHull::ensureContainment requires at least 4 planes to work, make sure to call buildIndices.";
            hkError_messageWarning(0x2d09166c, assertBuf, "Y:\\NightlyJobs\\06-23-Mon-05\\Source\\Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHullInternals.h", 0x5d8);
        }

        for (int i = 0; i < planes.getSize(); ++i)
        {
            const hkVector4f plane = planes[i];
            hkSimdFloat32 mxd;
            mxd.setZero();
            for (int j = 0; j < points.getSize(); ++j)
            {
                mxd.setMax(mxd, plane.dot4xyz1(points[j]));
            }
            planes[i].setXYZ_W(planes[i], planes[i].getW() - mxd);
        }

        const bool hasMassProperties = m_hasMassProperties;
        const bool hasIndexing = m_hasIndexing;
        m_hull->buildFromPlanes(planes.begin(), planes.getSize(), m_config);
        if (hasIndexing)
        {
            buildIndices<PositionAsTransform>();
        }
        if (hasMassProperties)
        {
            buildMassProperties<PositionAsTransform>();
        }
        return true;
    }
    else
    {
        const bool hasIndexing = m_hasIndexing;
        const bool hasMassProperties = m_hasMassProperties;
        hkSimdFloat32 eps = hkSimdFloat32::fromFloat(1e-5f);
        const hkSimdFloat32 minDenom = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
        bool changed = false;
        for (int i = 0; i < points.getSize() * 2; ++i)
        {
            hkVector4f plane;
            plane.setZero4();
            hkSimdFloat32 mxd = maxDistance(points, plane);
            hkSimdFloat32 absMxd;
            absMxd.setAbs(mxd);
            if (!absMxd.isGreater(eps))
            {
                break;
            }

            hkVector4f direction;
            direction.setNeg<4>(plane);

            Vertex* best = m_firstVertex;
            hkSimdFloat32 bestDot = best->m_source.dot<3>(direction);
            for (Vertex* v = best->m_next; v; v = v->m_next)
            {
                const hkSimdFloat32 d = v->m_source.dot<3>(direction);
                if (d.isGreater(bestDot))
                {
                    best = v;
                    bestDot = d;
                }
            }

            const hkVector4f point = best->m_source;
            hkVector4f cut = plane;
            const hkSimdFloat32 distance = cut.dot4xyz1(point);
            hkVector4f onPlane;
            onPlane.setSubMul(point, cut, distance);
            hkVector4f target;
            target.setSubMul(point, cut, distance - mxd);
            cut.setXYZ_W(cut, cut.getW() - distance);

            const hkSimdFloat32 denom = cut.dot4xyz1(onPlane);
            const hkSimdFloat32 numer = cut.dot4xyz1(target);
            if (!denom.isGreater(minDenom))
            {
                break;
            }
            hkSimdFloat32 scale;
            scale.setDiv(numer, denom);

            for (VertexIterator it(m_firstVertex); it; it.next())
            {
                hkVector4f& vertex = it.m_item->m_source;
                hkVector4f p;
                const hkSimdFloat32 move = cut.dot4xyz1(vertex) * scale;
                p.setSubMul(vertex, cut, cut.dot4xyz1(vertex));
                p.addMul(cut, move);
                p.setXYZ_W(p, it.m_item->m_source.getW());
                vertex = p;
            }
            changed = true;
        }

        if (changed)
        {
            refitDomainFromSources();
            if (hasIndexing)
            {
                buildIndices<PositionAsTransform>();
            }
            if (hasMassProperties)
            {
                buildMassProperties<PositionAsTransform>();
            }
        }
    }
    return true;
}
