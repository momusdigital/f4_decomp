// Functions of Havok/physics/physics/collide/shape/convex/polytope/hknpConvexPolytopeShape in the original source (src: PDB 1.10.155).
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkStridedVertices.h"

// @f4 0x141655e70  Havok/physics/physics/collide/shape/convex/polytope/hknpConvexPolytopeShape.cpp:316
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE

struct hkDiagonalizedMassProperties
{
	hkReal m_volume;
	hkReal m_mass;
	hkVector4f m_centerOfMass;
	hkVector4f m_inertiaTensor;
	hkQuaternionf m_majorAxisSpace;
};

struct hkCompressedMassProperties
{
	void pack(const hkDiagonalizedMassProperties& properties);

	hkInt16 m_centerOfMass[4];
	hkInt16 m_inertia[4];
	hkInt16 m_majorAxisSpace[4];
	hkReal m_mass;
	hkReal m_volume;
};

class hkRefCountedProperties
{
public:
	enum ReferenceCountHandling
	{
		REFERENCE_COUNT_INCREMENT,
		REFERENCE_COUNT_IGNORE
	};

	void* operator new(hk_size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(numBytes)); }
	void operator delete(void* p, hk_size_t numBytes) { hkMemoryRouter::getInstance().heap().blockFree(p, static_cast<int>(numBytes)); }

	hkRefCountedProperties();

	// New properties retain their object.
	void addProperty(hkUint16 key, hkReferencedObject* object)
	{
		addPropertyInternal(key, object, REFERENCE_COUNT_INCREMENT);
	}

protected:
	void addPropertyInternal(hkUint16 key, hkReferencedObject* object, ReferenceCountHandling handling);

	hkArray<void*> m_entries;
};

class hknpShapeMassProperties : public hkReferencedObject
{
public:
	hknpShapeMassProperties() {}

	hkCompressedMassProperties m_compressedMassProperties;
};

class hkgpConvexHull : public hkReferencedObject
{
public:
	enum Inputs
	{
		SOURCE_VERTICES,
		INTERNAL_VERTICES
	};

	struct BuildConfig
	{
		BuildConfig();

		hkBool m_allowLowerDimensions;
		hkReal m_minCosAngle;
		hkBool m_setSourceIndices;
		hkBool m_buildIndices;
		hkBool m_buildMassProperties;
		hkBool m_sortInputs;
		hkBool m_internalInputs;
		hkBool m_ensurePlaneEnclosing;
	};

	struct AbsoluteScaleConfig
	{
		enum SkinMethod
		{
			SKM_VERTICES,
			SKM_FEATURES,
			SKM_PLANES
		};

		AbsoluteScaleConfig();

		hkEnum<SkinMethod, hkInt32> m_method;
		hkReal m_minComDistance;
		hkReal m_featurePreservationFactor;
	};

	hkgpConvexHull();
	virtual ~hkgpConvexHull();

	int build(const hkStridedVertices& vertices, const BuildConfig& config);
	hkReal collapseEdges(hkReal minEdgeLength, int maxVertices);
	int getDimensions() const;
	hkReal mergePlanes(hkReal minDistance);
	int getNumVertices() const;
	hkgpConvexHull* clone() const;
	hkReal absoluteScale(hkReal offset, const AbsoluteScaleConfig& config);
	hkBool hasValidMassProperties() const;
	void getLocalInertia(hkTransformf& inertiaSpace, hkVector4f& inertiaDiagonal) const;
	hkSimdFloat32 getVolume() const;
	void fetchPositions(Inputs inputs, hkArray<hkVector4f>& positionsOut) const;
	void fetchPlanes(hkArray<hkVector4f>& planes) const;
	// src: PC_PDB_2019 0x14181b2f0 hkgpConvexHull::generateIndexedFaces
	int generateIndexedFaces(Inputs inputs, hkArray<int>& verticesPerFace, hkArray<int>& indices, hkBool maximizeIndices) const;

	class hkgpConvexHullImpl* m_data;
	void* m_userData;
	hkUint64 m_unk20;
};

template <typename T>
struct hkRelArray
{
	// The displacement to the data is relative to this array header.
	T* begin() { return hkAddByteOffset(reinterpret_cast<T*>(this), m_offset); }

	hkUint16 m_size;
	hkUint16 m_offset;
};

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum
	{
		IS_CONVEX_SHAPE = 1 << 0,
		IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
		SUPPORTS_BPLANE_COLLISIONS = 1 << 6,
		USE_SMALL_FACE_INDICES = 1 << 8
	};

	struct MassConfig
	{
		hkUint8 m_quality;
		hkReal m_inertiaFactor;
		hkReal m_massOrNegativeDensity;

		// Negative values encode a density. Positive values specify the mass directly.
		hkReal calcMassFromVolume(hkReal volume) const
		{
			if (m_massOrNegativeDensity < 0.0f)
			{
				return -(m_massOrNegativeDensity * volume);
			}
			return m_massOrNegativeDensity;
		}
	};

	// Q14: Initialize the common shape fields before attaching any properties.
	hknpShape(hkUint8 dispatchType, hkReal convexRadius)
	{
		m_properties = nullptr;
		m_convexRadius = convexRadius;
		m_flags = IS_CONVEX_SHAPE | IS_CONVEX_POLYTOPE_SHAPE;
		m_numShapeKeyBits = 0;
		m_dispatchType = dispatchType;
		m_userData = 0;
	}

	virtual void buildMassProperties(const MassConfig& massConfig, hkDiagonalizedMassProperties& massPropertiesOut) const;

	// Allocate the property set on first use.
	void setProperty(hkUint16 key, hkReferencedObject* object)
	{
		if (!m_properties)
		{
			m_properties = new hkRefCountedProperties();
		}
		m_properties->addProperty(key, object);
	}

	hkUint16 m_flags;
	hkUint8 m_numShapeKeyBits;
	hkUint8 m_dispatchType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	hkRefCountedProperties* m_properties;
};

class hknpConvexShape : public hknpShape
{
public:
	struct BuildConfig
	{
		hkReal m_simplificationTolerance;
		hkBool m_shrinkByRadius;
		hkReal m_featurePreservationFactor;
		hkBool m_buildFaces;
		hkBool m_buildMassProperties;
		hknpShape::MassConfig m_massConfig;
		hkTransformf* m_extraTransform;
		unsigned int m_sizeOfBaseClass;
		unsigned int m_maxNumVertices;
		hkBool m_checkForDegenerateFaces;
		hkBool m_verbose;
	};

	// The first vertex follows the full object header, aligned for SIMD access.
	hknpConvexShape(int numVertices, hkReal radius, int sizeOfBaseClass)
		: hknpShape(1, radius)
	{
		m_vertices.m_size = static_cast<hkUint16>(numVertices);
		const hkUint16 verticesStart = static_cast<hkUint16>(HK_NEXT_MULTIPLE_OF(16, sizeOfBaseClass));
		m_vertices.m_offset = static_cast<hkUint16>(verticesStart - offsetof(hknpConvexShape, m_vertices));
	}

	__declspec(align(16)) hkRelArray<hkVector4f> m_vertices;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
	struct Face
	{
		hkUint16 m_firstIndex;
		hkUint8 m_numIndices;
		hkUint8 m_minHalfAngle;
	};

	// Q14: Keep the inline constructor chain and use 16-bit byte offsets.
	__forceinline hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, hkReal radius, int sizeOfBaseClass)
		: hknpConvexShape(numVertices, radius, sizeOfBaseClass)
	{
		if (numFaces < 256)
		{
			m_flags |= USE_SMALL_FACE_INDICES;
		}

		// Each packed array begins on a 16-byte boundary. Plane storage is rounded to four vectors.
		const hkUint16 verticesStart = (hkUint16)HK_NEXT_MULTIPLE_OF(16, sizeOfBaseClass);
		const hkUint16 planesStart = (hkUint16)HK_NEXT_MULTIPLE_OF(16, verticesStart + m_vertices.m_size * int(sizeof(hkVector4f)));
		const int numPlanes = (numFaces + 3) & ~3;
		const hkUint16 facesStart = (hkUint16)HK_NEXT_MULTIPLE_OF(16, planesStart + numPlanes * int(sizeof(hkVector4f)));
		const hkUint16 indicesStart = (hkUint16)HK_NEXT_MULTIPLE_OF(16, facesStart + numFaces * int(sizeof(Face)));

		// Q14: Set the face count before assigning the three offsets and remaining counts.
		m_faces.m_size = static_cast<hkUint16>(numFaces);
		m_planes.m_offset = static_cast<hkUint16>(planesStart - offsetof(hknpConvexPolytopeShape, m_planes));
		m_faces.m_offset = static_cast<hkUint16>(facesStart - offsetof(hknpConvexPolytopeShape, m_faces));
		m_indices.m_offset = static_cast<hkUint16>(indicesStart - offsetof(hknpConvexPolytopeShape, m_indices));
		m_planes.m_size = static_cast<hkUint16>(numPlanes);
		m_indices.m_size = static_cast<hkUint16>(numIndices);
	}

	static int __cdecl calcConvexPolytopeShapeSize(int numVertices, int numFaces, int numIndices, int sizeOfBaseClass);

private:
	static hknpConvexPolytopeShape* __cdecl createFromVerticesInternal(const hkStridedVertices& verticesIn, hkReal radius, const hknpConvexShape::BuildConfig& config);

public:
	__declspec(align(16)) hkRelArray<hkVector4f> m_planes;
	hkRelArray<Face> m_faces;
	hkRelArray<hkUint8> m_indices;
};

// src: PC_PDB_2019 0x1416ddfb0 hkError::messageAssert
int __cdecl hkError_messageWarning(int id, const char* description, const char* file, int line);

namespace
{
	bool checkForDegenerateTriangles(const hkgpConvexHull* hull);
	int reduceEdgesInFace(int numIndices, const hkVector4f* vertices, hkArray<hkUint8>& indices);
}

namespace hknpConvexPolytopeShapeUtils
{
	hkReal __cdecl findFaceSupportAngle(hknpConvexPolytopeShape::Face* faces, int numFaces, int* indices, hkVector4f* vertices, int faceIndex, const hkVector4f& plane);
}

// src: PC_PDB_2019 0x141655e70
hknpConvexPolytopeShape* __cdecl hknpConvexPolytopeShape::createFromVerticesInternal(
	const hkStridedVertices& verticesIn, hkReal radius, const hknpConvexShape::BuildConfig& config)
{
	if (verticesIn.m_numVertices <= 0 || radius < 0.0f)
	{
		return nullptr;
	}

	hkgpConvexHull hull;
	hkgpConvexHull::BuildConfig hullBuildConfig;
	hullBuildConfig.m_buildMassProperties = config.m_buildMassProperties;
	if (hull.build(verticesIn, hullBuildConfig) < 2)
	{
		return nullptr;
	}

	bool hasDegenerateFaces = false;
	if (checkForDegenerateTriangles(&hull))
	{
		hasDegenerateFaces = config.m_checkForDegenerateFaces;
		if (config.m_verbose)
		{
			if (hasDegenerateFaces)
			{
				char assertBuf[512];
				hkErrStream ostr(assertBuf, sizeof(assertBuf));
				ostr << "Convex hull contains degenerate triangles. Skipping simplification and shrinking.";
				hkError_messageWarning(0x127ac57, assertBuf, "Collide\\Shape\\Convex\\Polytope\\hknpConvexPolytopeShape.cpp", 351);
			}
			else
			{
				char assertBuf[512];
				hkErrStream ostr(assertBuf, sizeof(assertBuf));
				ostr << "Convex hull contains degenerate triangles. This may cause inaccuracies during simplification or shrinking.";
				hkError_messageWarning(0x127ac58, assertBuf, "Collide\\Shape\\Convex\\Polytope\\hknpConvexPolytopeShape.cpp", 356);
			}
		}
	}

	if (!hasDegenerateFaces)
	{
		hull.collapseEdges(config.m_simplificationTolerance, 0xffff);
		if (hull.getDimensions() < 2)
		{
			hull.build(verticesIn, hullBuildConfig);
		}
		if (hull.getDimensions() == 3)
		{
			hull.mergePlanes(config.m_simplificationTolerance);
		}
	}

	// An explicit vertex limit still applies when degeneracy prevents normal simplification.
	const int maxNumVertices = hkMath::clamp(int(config.m_maxNumVertices), 1, 252);
	if (!hasDegenerateFaces || hull.getNumVertices() > maxNumVertices)
	{
		hull.collapseEdges(hkMath::min2(config.m_simplificationTolerance, 1.192092896e-07f), maxNumVertices);
	}
	if (hull.getDimensions() < 2)
	{
		hull.build(verticesIn, hullBuildConfig);
	}

	hkRefPtr<hknpShapeMassProperties> shapeMassProperties;
	if (config.m_buildMassProperties && hull.hasValidMassProperties())
	{
		// Compute inertia before shrinking. If the input omits the radius, expand a copy first.
		hkRefPtr<hkgpConvexHull> massHull;
		if (!config.m_shrinkByRadius && radius != 0.0f)
		{
			massHull.setAndDontIncrementRefCount(hull.clone());
			massHull->absoluteScale(radius, hkgpConvexHull::AbsoluteScaleConfig());
		}
		else
		{
			massHull = &hull;
		}

		hkDiagonalizedMassProperties massProperties;
		hkTransformf xform;
		massHull->getLocalInertia(xform, massProperties.m_inertiaTensor);
		massProperties.m_centerOfMass = xform.getTranslation();
		massProperties.m_majorAxisSpace.set(xform.getRotation());
		massProperties.m_volume = massHull->getVolume().getReal();
		massProperties.m_mass = config.m_massConfig.calcMassFromVolume(massProperties.m_volume);
		massProperties.m_inertiaTensor.mul(hkSimdFloat32::fromFloat(massProperties.m_mass * config.m_massConfig.m_inertiaFactor));

		shapeMassProperties.setAndDontIncrementRefCount(new hknpShapeMassProperties());
		shapeMassProperties->m_compressedMassProperties.pack(massProperties);
	}

	if (config.m_shrinkByRadius && radius > 0.0f)
	{
		if (!hasDegenerateFaces)
		{
			const int numVerticesBefore = hull.getNumVertices();
			hkgpConvexHull::AbsoluteScaleConfig scaleConfig;
			scaleConfig.m_method = hkgpConvexHull::AbsoluteScaleConfig::SKM_PLANES;
			scaleConfig.m_featurePreservationFactor = config.m_featurePreservationFactor;
			radius = -hull.absoluteScale(-radius, scaleConfig);
			if (radius < 0.0f || hull.getNumVertices() > numVerticesBefore)
			{
				return nullptr;
			}
		}
		else
		{
			radius = hkMath::min2(radius, 0.01f);
		}
	}

	hknpConvexPolytopeShape* shape;
	{
		hkArray<hkVector4f> vertices;
		hkArray<int> verticesPerFace;
		hkArray<int> indices;
		hkArray<hkVector4f> planes;
		hull.fetchPositions(hkgpConvexHull::INTERNAL_VERTICES, vertices);
		hull.generateIndexedFaces(hkgpConvexHull::INTERNAL_VERTICES, verticesPerFace, indices, true);
		hull.fetchPlanes(planes);

		const int numPlanes = planes.getSize();
		const int numFaces = hkMath::max2(numPlanes, 4);
		if (numPlanes != verticesPerFace.getSize())
		{
			return nullptr;
		}

		for (int i = 0; i < vertices.getSize(); i++)
		{
			vertices[i].setInt24W(i);
		}
		// Preserve the vertex ID in W when repeating the final vertex for a four-wide batch.
		while (vertices.getSize() & 3)
		{
			const hkVector4f last = vertices.back();
			vertices.pushBack(last);
		}
		while (verticesPerFace.getSize() < 4)
		{
			hkVector4f paddingPlane;
			paddingPlane.set(0.0f, 0.0f, 0.0f, -1.8446726481523507e19f);
			planes.expandOne() = paddingPlane;
			verticesPerFace.pushBack(0);
		}

		const int numVertices = vertices.getSize();
		const int numPlanesPadded = planes.getSize();
		const int numIndices = indices.getSize();
		const int shapeSize = calcConvexPolytopeShapeSize(numVertices, numFaces, numIndices, config.m_sizeOfBaseClass);
		void* buffer = hkMemoryRouter::getInstance().heap().blockAlloc(shapeSize);
		shape = new (buffer) hknpConvexPolytopeShape(numVertices, numFaces, numIndices, radius, config.m_sizeOfBaseClass);
		shape->setMemorySizeAndFlags(shapeSize);

		hkVector4f* shapeVertices = shape->m_vertices.begin();
		hkVector4f* shapePlanes = shape->m_planes.begin();
		// Q14: Only this pointer accesses the face records. Their packed range is separate
		// from the vertices, planes and index bytes, even though all four share one allocation.
		Face* __restrict faces = shape->m_faces.begin();
		hkUint8* dstIndex = shape->m_indices.begin();

		for (int i = 0; i < numVertices; i++)
		{
			shapeVertices[i] = vertices[i];
		}
		for (int i = 0; i < numPlanesPadded; i++)
		{
			shapePlanes[i] = planes[i];
		}

		const int* srcIndex = indices.begin();
		for (int i = 0; i < numPlanes; i++)
		{
			Face& face = faces[i];
			int numFaceIndices = verticesPerFace[i];
			face.m_firstIndex = static_cast<hkUint16>(dstIndex - shape->m_indices.begin());

			if (numFaceIndices > 16)
			{
				hkInplaceArray<hkUint8, 64> reducedIndices;
				reducedIndices.setSize(numFaceIndices);
				for (int k = 0; k < numFaceIndices; k++)
				{
					reducedIndices[k] = static_cast<hkUint8>(srcIndex[k]);
				}

				// Q14: Advance by the original face size, then copy only the surviving indices.
				srcIndex += numFaceIndices;
				const int reducedCount = reduceEdgesInFace(numFaceIndices, shapeVertices, reducedIndices);
				const hkUint8* src = reducedIndices.begin();
				numFaceIndices = reducedCount;
				for (int k = 0; k < numFaceIndices; ++k)
				{
					*dstIndex++ = src[k];
				}
			}
			else if (numFaceIndices <= 0)
			{
				// Keep the signed source stride without reading indices for an empty face.
				srcIndex += numFaceIndices;
			}
			else
			{
				// Q14: Complete direct copies here. Only positive counts enter this loop.
				for (int k = 0; k != numFaceIndices; k++)
				{
					*dstIndex++ = static_cast<hkUint8>(srcIndex[k]);
				}
				srcIndex += numFaceIndices;
				face.m_numIndices = static_cast<hkUint8>(numFaceIndices);
				continue;
			}
			face.m_numIndices = static_cast<hkUint8>(numFaceIndices);
		}
		for (int i = numPlanes; i < numFaces; i++)
		{
			faces[i] = faces[0];
		}
		shape->m_indices.m_size = static_cast<hkUint16>(dstIndex - shape->m_indices.begin());

		int maxNumVerticesPerFace = 0;
		for (int i = 0; i < numPlanes; i++)
		{
			maxNumVerticesPerFace = hkMath::max2(maxNumVerticesPerFace, verticesPerFace[i]);
			const hkReal angle = hknpConvexPolytopeShapeUtils::findFaceSupportAngle(faces, numPlanes, indices.begin(), vertices.begin(), i, planes[i]);
			// Encode the half-angle in units of pi / 510, rounded to the nearest byte.
			const int quantizedAngle = int(angle * 0.5f * 510.0f * 0.318309873f + 0.5f);
			faces[i].m_minHalfAngle = static_cast<hkUint8>(hkMath::clamp(quantizedAngle, 0, 255));
		}
		if (maxNumVerticesPerFace <= 16)
		{
			shape->m_flags |= SUPPORTS_BPLANE_COLLISIONS;
		}
	}

	if (config.m_buildMassProperties)
	{
		if (!shapeMassProperties)
		{
			hkDiagonalizedMassProperties massProperties;
			// Use the base shape calculation if the hull supplied no usable inertia.
			shape->hknpShape::buildMassProperties(config.m_massConfig, massProperties);
			shapeMassProperties.setAndDontIncrementRefCount(new hknpShapeMassProperties());
			shapeMassProperties->m_compressedMassProperties.pack(massProperties);
		}
		shape->setProperty(0xf100, shapeMassProperties);
	}
	return shape;
}

static_assert(sizeof(hkStridedVertices) == 16, "strided vertex input");
static_assert(sizeof(hknpConvexShape::BuildConfig) == 56, "shape build configuration");
static_assert(offsetof(hknpConvexShape::BuildConfig, m_massConfig) == 16, "mass config");
static_assert(offsetof(hknpConvexShape::BuildConfig, m_extraTransform) == 32, "extra transform");
static_assert(offsetof(hknpConvexShape::BuildConfig, m_checkForDegenerateFaces) == 48, "degenerate face check");
static_assert(offsetof(hknpShape::MassConfig, m_inertiaFactor) == 4, "inertia factor");
static_assert(offsetof(hknpShape::MassConfig, m_massOrNegativeDensity) == 8, "density");
static_assert(sizeof(hknpShape) == 48, "shape");
static_assert(sizeof(hknpConvexShape) == 64, "convex shape");
static_assert(sizeof(hknpConvexPolytopeShape) == 80, "polytope shape");
static_assert(offsetof(hknpConvexPolytopeShape, m_planes) == 64, "plane array");
static_assert(offsetof(hknpConvexPolytopeShape, m_faces) == 68, "face array");
static_assert(offsetof(hknpConvexPolytopeShape, m_indices) == 72, "index array");
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
