#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkcdPlanarEntityDebugger.h"
#include "types/hkcdPlanarEntity.h"

namespace hkAlgorithm {
template <typename T>
class less {
public:
    bool operator()(const T& a, const T& b) const { return a < b; }
};

template <typename T, typename Compare>
void quickSortRecursive(T* values, int first, int last, Compare compare);

template <typename T, typename Compare>
inline void quickSort(T* values, int count, Compare compare)
{
    if (count > 1) {
        quickSortRecursive(values, 0, count - 1, compare);
    }
}
}  // namespace hkAlgorithm

namespace hkcdPlanarGeometryPrimitives {
template <int NumValueBits>
class Collection : public hkReferencedObject {
protected:
    hkArray<hkUint32> m_storage;
};
}  // namespace hkcdPlanarGeometryPrimitives

class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28> {
public:
    struct PolygonIdDiscriminant {};
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;

    enum {
        SUPPORT_PLANE = 3,
        FIRST_BOUNDARY_PLANE = 4,
        WORDS_PER_BOUNDARY = 2,
        LAST_BOUNDARY_FLAG = 0x20000000,
    };

    const hkUint32* getPolygon(PolygonId id) const { return &m_storage[static_cast<int>(id.value())]; }

    int getNumBoundaryPlanes(PolygonId id) const
    {
        const hkUint32* support = &m_storage[static_cast<int>(id.value()) + SUPPORT_PLANE];
        int boundaryWords = 0;
        while (!(support[boundaryWords] & LAST_BOUNDARY_FLAG)) {
            boundaryWords += WORDS_PER_BOUNDARY;
        }
        return boundaryWords >> 1;
    }
};

class hkcdPlanarGeometryPlanesCollection;


class hkcdPlanarGeometry : public hkcdPlanarEntity {
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polygons;

public:
    typedef hkcdPlanarGeometryPolygonCollection PolygonCollection;
    typedef PolygonCollection::PolygonId PolygonId;
    typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

    void getAllPolygonsPlanes(const hkArray<PolygonId>& polygonIds, hkArray<PlaneId>& planesOut,
                             bool includeBoundaryPlanes) const;
};

// src: known decorated symbol at 0x141f06ac0
void hkcdPlanarGeometry::getAllPolygonsPlanes(const hkArray<PolygonId>& polygonsIn, hkArray<PlaneId>& planesOut,
                                           bool collectBoundaryPlanes) const
{
    const hkUint32 planeMask = (1u << hkcdPlanarGeometryPrimitives::NUM_BITS_PLANE_ID) - 1;
    planesOut.setSize(0);
    for (int i = polygonsIn.getSize() - 1; i >= 0; --i) {
        const PolygonId id = polygonsIn[i];
        const hkUint32* polygon = m_polygons->getPolygon(id);
        const int numBounds = collectBoundaryPlanes ? m_polygons->getNumBoundaryPlanes(id) : 0;
        PlaneId* planes = planesOut.expandBy(numBounds + 1);
        for (int j = numBounds - 1; j >= 0; --j) {
            planes[j] = PlaneId(polygon[PolygonCollection::FIRST_BOUNDARY_PLANE +
                                        j * PolygonCollection::WORDS_PER_BOUNDARY] & planeMask);
        }
        planes[numBounds] = PlaneId(polygon[PolygonCollection::SUPPORT_PLANE] & planeMask);
    }

    const int numPlanes = planesOut.getSize();
    hkAlgorithm::quickSort(planesOut.begin(), numPlanes, hkAlgorithm::less<hkUint32>());

    PlaneId* planes = planesOut.begin();
    int numUnique = 0;
    if (numPlanes != 0) {
        for (int i = 1; i < numPlanes; ++i) {
            if (planes[numUnique] != planes[i]) {
                planes[++numUnique] = planes[i];
            }
        }
        ++numUnique;
    }
    planesOut.setSize(numUnique);
}
