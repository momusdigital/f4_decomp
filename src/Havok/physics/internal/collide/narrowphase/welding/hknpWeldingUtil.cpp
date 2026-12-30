// Functions of Havok/physics/internal/collide/narrowphase/welding/hknpWeldingUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include "hknpCollisionTypes.h"
#include "types/hkRefCountedProperties.h"

// @f4 0x141900110  Havok/physics/internal/collide/narrowphase/welding/hknpWeldingUtil.cpp:33
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpWeldingUtil_neighborWeldConvex {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 layouts. The local Havok helpers are inlined as in the SDK.
typedef hkUint32 hknpShapeKey;
typedef hkUint16 hknpShapeTag;


template <typename T>
struct hkRelArray
{
	hkUint16 m_size;    // 0x00
	hkUint16 m_offset;  // 0x02

	T* begin() { return reinterpret_cast<T*>( reinterpret_cast<char*>( this ) + m_offset ); }
	const T* begin() const { return reinterpret_cast<const T*>( reinterpret_cast<const char*>( this ) + m_offset ); }
	int getSize() const { return m_size; }
};

struct hknpShapeCollector;
class hknpConvexShape;

class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum
	{
		IS_CONVEX_SHAPE = 1 << 0,
		IS_QUAD = 1 << 12
	};

	// Slots between hkReferencedObject and getLeafShapes are unused here.
	virtual void getType();
	virtual void calcSize();
	virtual void calcAabb();
	virtual void getMutationSignals();
	virtual void getNumberOfSupportVertices();
	virtual void getSupportVertices();
	virtual void getSupportingVertex();
	virtual void convertVertexIdsToVertices();
	virtual void getNumberOfFaces();
	virtual void getFaceInfo();
	virtual void getFaceVertices();
	virtual void getSupportingFace();
	virtual void calcMinAngleBetweenFaces();
	virtual void getSignedDistances();
	virtual void getSignedDistanceContacts();
	virtual void createShapeKeyMask();
	virtual void getShapeKeys();
	virtual void getLeafShapes( hknpShapeKey* keys, int numKeys, hknpShapeCollector* collector ) const;

	const hknpConvexShape* asConvexShape() const { return ( m_flags & IS_CONVEX_SHAPE ) ? reinterpret_cast<const hknpConvexShape*>( this ) : nullptr; }

	hkUint16 m_flags;               // 0x10
	hkUint8 m_numShapeKeyBits;      // 0x12
	hkUint8 m_dispatchType;         // 0x13
	hkReal m_convexRadius;          // 0x14
	hkUint64 m_userData;            // 0x18
	hkUint64 m_properties;          // 0x20
	hkUint64 m_unk28;               // 0x28
};

class hknpConvexShape : public hknpShape
{
public:
	hkRelArray<hkcdVertex> m_vertices;  // 0x30
	hkUint32 m_unk34;                   // 0x34
	hkUint64 m_unk38;                   // 0x38

	const hkcdVertex* getVertices() const { return m_vertices.begin(); }
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
	hkRelArray<hkVector4f> m_planes;  // 0x40
	hkUint32 m_unk44;                 // 0x44
	hkUint64 m_unk48;                 // 0x48
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
	__forceinline void setVertices( hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c, hkVector4fParameter d )
	{
		hkVector4f* vertices = m_vertices.begin();
		hkVector4f* planes = m_planes.begin();

		hkVector4f ab; ab.setSub( b, a );
		hkVector4f ac; ac.setSub( c, a );
		hkVector4f plane; plane.setCross( ab, ac );
		const hkSimdFloat32 distance = a.dot<3>( plane );
		const hkSimdFloat32 invLength = plane.lengthInverse<3>();
		plane.setW( -distance );
		plane.mul( invLength );

		vertices[0] = a;
		vertices[1] = b;
		vertices[2] = c;
		vertices[3] = d;
		vertices[0].setInt24W( 0 );
		vertices[1].setInt24W( 1 );
		vertices[2].setInt24W( 2 );
		vertices[3].setInt24W( 3 );

		planes[0] = plane;
		planes[1].setNeg<4>( plane );
		planes[2] = plane;
		planes[3] = plane;
	}
};

struct hknpShapeKeyPath
{
	hknpShapeKey m_key;  // 0x00
	int m_size;          // 0x04

	void reset()
	{
		m_key = hknpShapeKey( -1 );
		m_size = 0;
	}
};

struct hknpShapeTagPathEntry
{
	const hknpShape* m_parentShape;  // 0x00
	hknpShapeKey m_shapeKey;         // 0x08
	hknpShapeTag m_shapeTag;         // 0x0c
	hkUint16 m_unk0E;                // 0x0e
	hkUint64 m_unk10;                // 0x10
	hkUint64 m_unk18;                // 0x18
};

template <typename T, unsigned int N>
struct hkFixedInplaceArray
{
	T m_data[N];
	int m_size;

	void clear() { m_size = 0; }
};

struct hknpShapeCollector
{
	enum Flags
	{
		IS_TRANSLATION_ZERO = 1 << 0,
		IS_ROTATION_IDENTITY = 1 << 2,
		IS_LEAF = 1 << 3,
		IS_TRIANGLE = 1 << 4
	};

	__forceinline void reset( const hkTransformf& bodyToWorld )
	{
		m_shapeOut = nullptr;
		m_parentShape = nullptr;
		m_parentShapeKeyPath.reset();
		m_transformOut = bodyToWorld;
		m_shapeTagPath.clear();
		m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
		m_flags = IS_LEAF;
		if ( bodyToWorld.getRotation().isApproximatelyEqualSimd( hkMatrix3f::getIdentity(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() ) )
		{
			m_flags |= IS_ROTATION_IDENTITY;
			if ( bodyToWorld.getTranslation().allEqual<3>( hkVector4f::getZero(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() ) )
			{
				m_flags |= IS_TRANSLATION_ZERO;
			}
		}
		for ( unsigned int i = 0; i < 10; i++ )
		{
			m_shapeTags[i] = hknpShapeTag( -1 );
		}
	}

	__forceinline void prepareShape()
	{
		if ( m_flags & IS_TRIANGLE )
		{
			hknpTriangleShape* triangle = m_triangleShapePrototype;
			const hkUint16 flags = m_trianglesFlags[0];
			triangle->setVertices( m_vertices[0], m_vertices[1], m_vertices[2], m_vertices[3] );
			triangle->m_convexRadius = m_convexRadius;
			triangle->m_flags = flags;
			triangle->m_userData = m_parentShape->m_userData;
			if ( !( flags & hknpShape::IS_QUAD ) )
			{
				hkVector4f* vertices = triangle->m_vertices.begin();
				vertices[3] = vertices[0];
			}
			m_shapeOut = triangle;
		}
		m_shapeTagOut = m_shapeTags[0];
	}

	hkTransformf m_transformOut;                                    // 0x000
	hkVector4f m_scaleOut;                                          // 0x040
	hkUint32 m_flags;                                               // 0x050
	const hknpShape* m_shapeOut;                                    // 0x058
	hknpShapeTag m_shapeTagOut;                                     // 0x060
	hknpTriangleShape* m_triangleShapePrototype;                    // 0x068
	const hknpShape* m_parentShape;                                 // 0x070
	hknpShapeKeyPath m_parentShapeKeyPath;                          // 0x078
	hkFixedInplaceArray<hknpShapeTagPathEntry, 8> m_shapeTagPath;   // 0x080
	hkVector4f m_vertices[40];                                      // 0x190
	hknpShapeTag m_shapeTags[10];                                   // 0x410
	hkUint16 m_trianglesFlags[10];                                  // 0x424
	hkReal m_convexRadius;                                          // 0x438
	hkUint8 m_shapeBuffer[2048];                                    // 0x440
	int m_debugNumShapesStored;                                     // 0xc40
};

struct hknpManifoldCollisionCache
{
	hknpShapeKey m_shapeKey;  // 0x00
	hkUint32 m_unk04;         // 0x04

	hknpShapeKey getShapeKey() const { return m_shapeKey; }
};

struct hknpManifold
{
	int m_numPoints;                                  // 0x00
	hkReal m_minimumDistance;                         // 0x04
	hkUint64 m_unk08;                                 // 0x08
	hkVector4f m_normal;                              // 0x10
	hkVector4f m_weldNormal;                          // 0x20
	hkReal m_distances[4];                            // 0x30
	hkVector4f m_positions[4];                        // 0x40
	hkVector4f m_gskPosition;                         // 0x80
	hkUint8 m_manifoldType;                           // 0x90
	hkUint8 m_useIncreasedIterations;                 // 0x91
	hkUint8 m_isNewSurface;                           // 0x92
	hkUint8 m_isNewManifold;                          // 0x93
	int m_numVerticesOfQuad;                          // 0x94
	const hknpMaterial* m_materialB;                          // 0x98
	hkUint32 m_shapeKeyA;                             // 0xa0
	hkUint32 m_shapeKeyB;                             // 0xa4
	hknpManifoldCollisionCache* m_collisionCache;     // 0xa8
	hknpManifoldCollisionCache* m_collisionCacheInMainMemory;  // 0xb0
	hkUint64 m_unkB8;                                 // 0xb8
	hkVector4f m_comAOffset;                          // 0xc0
	hkVector4f m_comBOffset;                          // 0xd0
	hkVector4f m_invInertiaAndMassFactorA;            // 0xe0
	hkVector4f m_invInertiaAndMassFactorB;            // 0xf0
};

class hknpBody
{
public:
	const hkTransformf& getTransform() const { return m_transform; }

	hkTransformf m_transform;          // 0x00
	hkUint32 m_flags;                  // 0x40
	hkUint32 m_collisionFilterInfo;    // 0x44
	const hknpShape* m_shape;          // 0x48
};


struct hknpCdBodyBase
{
	const hknpBody* m_body;        // 0x00
	const hknpBodyQuality* m_quality;         // 0x08
	const hknpMotion* m_motion;          // 0x10
	const hknpShape* m_rootShape;  // 0x18
	const hknpMaterial* m_material;        // 0x20
	hkUint32 m_shapeKey;           // 0x28
};

struct hkcdWeldingUtil
{
	struct Config
	{
		hkReal m_radiusA;    // 0x00
		hkReal m_tolerance;  // 0x04
	};
};

inline hkUint32 hkRealToOrderedUint( const hkReal& in )
{
	hkInt32 i = *reinterpret_cast<const hkInt32*>( &in );
	return ( hkUint32( i >> 31 ) | hkUint32( 0x80000000 ) ) ^ hkUint32( i );
}

struct hknpWeldingUtil : public hkcdWeldingUtil
{
	struct ManifoldData
	{
		hkVector4f m_triangleNormal;  // 0x00
		hkVector4f m_normal;          // 0x10
		hkVector4f m_gskPosition;     // 0x20
		union
		{
			hkReal m_real;
			hkUint32 m_ordered;
		} m_distance;                 // 0x30
		hkUint8 m_dimB;               // 0x34
		hkBool m_isTriangleOrQuad;    // 0x35
		hknpManifold* m_manifold;     // 0x38
		hkUint16 m_weldedBy;          // 0x40
	};

	static void neighborWeldConvex( const hkcdWeldingUtil::Config& config, const hknpCdBodyBase& cdBodyB, hknpManifold* manifolds,
		ManifoldData* extraDatas, int manifoldStriding, int numManifolds, hknpShapeCollector* leafShapeCollector );
};

namespace hkAlgorithm
{
	template <typename T>
	class less
	{
	public:
		bool operator() ( const T& a, const T& b ) const { return a.m_distance.m_ordered < b.m_distance.m_ordered; }
	};

	template <typename T, typename L>
	void quickSortRecursive( T* pArr, int d, int h, L cmpLess );

	template <typename T, typename L>
	__forceinline void quickSort( T* pArr, int numElements, L cmpLess )
	{
		if ( numElements > 1 )
		{
			quickSortRecursive( pArr, 0, numElements - 1, cmpLess );
		}
	}

	template <typename T>
	inline void quickSort( T* pArr, int numElements )
	{
		quickSort( pArr, numElements, less<T>() );
	}
}

// src: PC_PDB_2019 0x141900110
void hknpWeldingUtil::neighborWeldConvex( const hkcdWeldingUtil::Config& config, const hknpCdBodyBase& cdBodyB, hknpManifold* manifolds,
	ManifoldData* __restrict extraDatas, int manifoldStriding, int numManifolds, hknpShapeCollector* __restrict leafShapeCollector )
{
	const hknpShape* compositeShape = cdBodyB.m_body->m_shape;
	{
		hknpManifold* manifold = manifolds;
		for ( int i = 0; i < numManifolds; i++ )
		{
			ManifoldData& md = extraDatas[i];
			md.m_distance.m_ordered = hkRealToOrderedUint( md.m_distance.m_real );
			md.m_manifold = manifold;
			md.m_weldedBy = hkUint16( 0x8000 | i );
			manifold = hkAddByteOffset( manifold, manifoldStriding );
		}
	}

	hkAlgorithm::quickSort( extraDatas, numManifolds );

	hkSimdReal tolerance; tolerance.setFromFloat( config.m_tolerance );

	for ( int i = 0; i < numManifolds - 1; i++ )
	{
		ManifoldData& manifoldA = extraDatas[i];
		hkVector4 planeA = manifoldA.m_normal;
		hkVector4 positionA = manifoldA.m_gskPosition;
		hkSimdReal planeOffset = positionA.dot<3>( planeA ) + tolerance;
		for ( int j = i + 1; j < numManifolds; j++ )
		{
			ManifoldData& manifold = extraDatas[j];
			if ( manifold.m_weldedBy < i )
			{
				continue;
			}
			hkVector4 positionB = manifold.m_gskPosition;
			if ( positionB.dot<3>( planeA ) > planeOffset )
			{
				continue;
			}
			hknpShapeKey leafKey = manifold.m_manifold->m_collisionCache->getShapeKey();
			manifold.m_weldedBy = hkUint16( i );
			leafShapeCollector->reset( cdBodyB.m_body->getTransform() );
			compositeShape->getLeafShapes( &leafKey, 1, leafShapeCollector );
			leafShapeCollector->prepareShape();
			const hknpConvexShape* __restrict cvx = leafShapeCollector->m_shapeOut->asConvexShape();

			// Q14: Bind the neighbor normal by reference before comparing A to B.
			const hkVector4& normalB = manifold.m_normal;
			if ( manifoldA.m_normal.distanceToSquared( normalB ) < hkSimdReal::fromFloat( 0.02f ) )
			{
				continue;
			}

			const hkTransformf& transform = leafShapeCollector->m_transformOut;
			// Q14: Share the rotation and subtract the translation from each point
			// before rotating the two normals in A, B order.
			const hkMatrix3f& rotation = transform.getRotation();
			hkVector4 offsetA = positionA; offsetA.sub( transform.getTranslation() );
			hkVector4 pointAinB; pointAinB._setRotatedInverseDir( rotation, offsetA );
			hkVector4 offsetB = positionB; offsetB.sub( transform.getTranslation() );
			hkVector4 pointBinB; pointBinB._setRotatedInverseDir( rotation, offsetB );
			hkVector4 normalAInB; normalAInB._setRotatedInverseDir( rotation, manifoldA.m_normal );
			hkVector4 normalBinB; normalBinB._setRotatedInverseDir( rotation, normalB );

			const hkcdVertex* vertices = cvx->getVertices();
			const int numVertices = cvx->m_vertices.getSize();
			hkVector4 orth;
			hkVector4 bestPoint;
			// Q14: Initialize the current normal together with its declaration.
			hkVector4 bestNormal = normalBinB;
			orth.setNeg<4>( normalBinB );
			orth.subMul( normalAInB, orth.dot<3>( normalAInB ) );
			orth.normalize<3>();
			// Q14: Compute the fixed search offset before initializing bestPoint.
			hkVector4 offset; offset.setMul( normalAInB, hkVector4::getConstant<HK_QUADREAL_INV_15>() );
			bestPoint = pointBinB;

			do
			{
				// Q14: the best value and the test point set up before the candidate copy
				hkSimdReal bestv = hkSimdReal::getConstant<HK_QUADREAL_0>();
				hkVector4 testPoint = bestPoint; testPoint.add( offset );
				hkVector4 newBest = bestPoint;
				for ( int k = 0; k < numVertices; k++ )
				{
					const hkcdVertex& v = vertices[k];
					hkVector4 dir; dir.setSub( v, pointBinB );
					if ( dir.dot<3>( normalBinB ) > -hkSimdReal::getConstant<HK_QUADREAL_INV_15>() )
					{
						continue;
					}
					dir.setSub( v, testPoint );
					hkSimdReal upCoord = dir.dot<3>( normalAInB );
					if ( !upCoord.isGreaterZero() )
					{
						continue;
					}
					hkSimdReal ortCoord = dir.dot<3>( orth );
					if ( !ortCoord.isGreaterZero() )
					{
						continue;
					}
					hkSimdReal len2 = ortCoord * ortCoord + upCoord * upCoord;
					hkSimdReal sinAngle = len2.sqrtInverse() * upCoord;
					if ( sinAngle > bestv )
					{
						newBest = v;
						bestv = sinAngle;
					}
				}

				// Q14: the height of A above the new best point computed before the unchanged-point test
				hkVector4 toA; toA.setSub( pointAinB, newBest );
				const hkSimdReal height = toA.dot<3>( normalAInB );
				if ( newBest.equal( bestPoint ).allAreSet() )
				{
					bestNormal = normalAInB;
					break;
				}
				if ( height.isLessZero() )
				{
					hkVector4 dir2; dir2.setSub( newBest, bestPoint );
					hkSimdReal a = dir2.dot<3>( normalAInB );
					hkSimdReal b = dir2.dot<3>( orth );
					bestNormal.setMul( orth, -a );
					bestNormal.addMul( normalAInB, b );
					bestNormal.normalize<3>();
					break;
				}
				bestPoint = newBest;
			} while (true);

			hkVector4 weldedNormal; weldedNormal.setRotatedDir( transform.getRotation(), bestNormal );
			manifold.m_normal = weldedNormal;
		}
	}

	for ( int i = 0; i < numManifolds; ++i )
	{
		ManifoldData& md = extraDatas[i];
		// Q14: Refer to the corrected normal in place during the contact updates.
		const hkVector4& newNormal = md.m_normal;
		if ( md.m_manifold->m_normal.equal( newNormal ).allAreSet<hkVector4ComparisonMask::MASK_XYZ>() )
		{
			continue;
		}
		hknpManifold* manifold = md.m_manifold;
		const int numPoints = manifold->m_numPoints;
		hkVector4 radiusA; radiusA.setAll( config.m_radiusA );
		hkVector4 minDistance = hkVector4::getConstant<HK_QUADREAL_MAX>();
		hkSimdReal cosAngle = newNormal.dot<3>( manifold->m_normal );
		hkVector4 delta; delta.setAddMul( manifold->m_normal, newNormal, -cosAngle );
		hkSimdReal absCosAngle; absCosAngle.setAbs( cosAngle );
		for ( int p = 0; p < numPoints; p += 4 )
		{
			hkVector4 d; d.load<4>( &manifold->m_distances[p] );
			d.add( radiusA );
			// Q14: Use the current position as the base of each position update.
			manifold->m_positions[0].setAddMul( manifold->m_positions[0], delta, d.getComponent<0>() );
			manifold->m_positions[1].setAddMul( manifold->m_positions[1], delta, d.getComponent<1>() );
			manifold->m_positions[2].setAddMul( manifold->m_positions[2], delta, d.getComponent<2>() );
			manifold->m_positions[3].setAddMul( manifold->m_positions[3], delta, d.getComponent<3>() );
			d.mul( absCosAngle );
			d.sub( radiusA );
			minDistance.setMin( minDistance, d );
			d.store<4>( &manifold->m_distances[p] );
		}
		minDistance.horizontalMin<4>().store<1>( &manifold->m_minimumDistance );
		manifold->m_normal = newNormal;
	}
}
}   // namespace ns_hknpWeldingUtil_neighborWeldConvex
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141901310  Havok/physics/internal/collide/narrowphase/welding/hknpWeldingUtil.cpp:229
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpWeldingUtil_setupMotionWeldConfigBodyB {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2
struct hknpShapeCollector;
namespace hknpShapeType { enum Enum : int; }
class hknpShapeSignals;
struct hkcdGsk { struct Cache; };
template<class T> class hkBlockStream { public: class Writer; };
struct hknpShape : hkReferencedObject {
    enum ScaleMode { Surface, Vertices };
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    struct SdfQuery; struct SdfContactPoint; struct GetShapeKeysConfig;
    virtual hknpShapeType::Enum getType(void) const;
    virtual int calcSize(void) const;
    virtual void calcAabb(hkTransformf const &,hkAabb &) const;
    virtual hknpShapeSignals * getMutationSignals(void);
    virtual int getNumberOfSupportVertices(void) const;
    virtual hkcdVertex const * getSupportVertices(hkcdVertex *,int) const;
    virtual void getSupportingVertex(hkVector4f const &,hkcdVertex *) const;
    virtual void convertVertexIdsToVertices(unsigned char const *,int,hkcdVertex *) const;
    virtual int getNumberOfFaces(void) const;
    virtual void getFaceInfo(int,hkVector4f &,int &) const;
    virtual int getFaceVertices(int,hkVector4f &,hkcdVertex * const) const;
    virtual int getSupportingFace(hkVector4f const &,hkVector4f const &,hkcdGsk::Cache const *,bool,unsigned int,hkVector4f &,int &) const;
    virtual float calcMinAngleBetweenFaces(void) const;
    virtual void getSignedDistances(SdfQuery const &,SdfContactPoint *) const;
    virtual int getSignedDistanceContacts(struct hknpCdBody const &,float,int,hkBlockStream<SdfContactPoint>::Writer &) const;
    virtual struct hknpShapeKeyMask * createShapeKeyMask(void) const;
    virtual int getShapeKeys(unsigned int *,int,unsigned int,GetShapeKeysConfig const &) const;
    virtual int getLeafShapes(unsigned int const *,int,struct hknpShapeCollector *) const;
};
template <class T> class hkRelArray {
public:
  T *begin() {
    return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset);
  }
  hkUint16 m_size;
  hkUint16 m_offset;
};

class __declspec(align(16)) hknpConvexShape : public hknpShape {};
class hknpTriangleShape : public hknpConvexShape {
public:
  hkVector4f *getVertices() { return m_vertices.begin(); }
  hkVector4f *getPlanes() { return m_planes.begin(); }

  __forceinline void _setVertices(const hkVector4f &a, const hkVector4f &b,
                                  const hkVector4f &c, const hkVector4f &d) {
    hkVector4f *vertices = getVertices();
    hkVector4f *planes = getPlanes();

    hkVector4f normal;
    hkVector4Util::setNormalOfTriangle(normal, a, b, c);
    const hkSimdFloat32 invLength = normal.lengthInverse<3>();
    hkVector4f plane;
    plane.setXYZ_W(normal, -a.dot<3>(normal));
    plane.mul(invLength);
    vertices[0] = a;
    vertices[1] = b;
    vertices[2] = c;
    vertices[3] = d;
    vertices[0].setInt24W(0);
    vertices[1].setInt24W(1);
    vertices[2].setInt24W(2);
    vertices[3].setInt24W(3);
    planes[0] = plane;
    planes[1].setNeg<4>(plane);
    planes[2] = plane;
    planes[3] = plane;
  }


  char m_convexData[8];
  hkRelArray<hkVector4f> m_vertices;
  char m_polytopeData[0xc];
  hkRelArray<hkVector4f> m_planes;
};

struct hknpCdBodyBase {
    const hknpBody *m_body;
    const hknpBodyQuality *m_quality;
    const hknpMotion *m_motion;
    const hknpShape *m_rootShape;
    const hknpMaterial *m_material;
    unsigned m_shapeKey;
};
struct hknpShapeKeyPath {
    unsigned m_key;
    int m_size;
    __forceinline void reset() { m_key = ~0u; m_size = 0; }
    hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};
struct hknpShapeCollector {
    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    unsigned m_flags;
    const hknpShape *m_shapeOut;
    unsigned short m_shapeTagOut;
    hknpTriangleShape *m_triangleShapePrototype;
    const hknpShape *m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    char m_shapeTagPath[256];
    int m_numShapeTags;
    hkVector4f m_vertices[40];
    unsigned short m_shapeTags[10], m_trianglesFlags[10];
    float m_convexRadius;
    __declspec(align(16)) unsigned char m_shapeBuffer[2048];
    int m_debugNumShapesStored;
    hknpShapeCollector(hknpTriangleShape *prototype)
        : m_triangleShapePrototype(prototype), m_numShapeTags(0) {}
};
struct hknpManifoldCollisionCache { union { unsigned m_bodyIdA; unsigned m_shapeKey; }; };
struct hknpManifold : hkcdManifold4 {
    hkVector4f m_gskPosition;
    unsigned char m_manifoldType, m_useIncreasedIterations, m_isNewSurface, m_isNewManifold;
    int m_numVerticesOfQuad;
    const hknpMaterial *m_materialB;
    unsigned m_shapeKeyA, m_shapeKeyB;
    const struct hknpManifoldCollisionCache *m_collisionCache, *m_collisionCacheInMainMemory;
    hkVector4f m_comAOffset, m_comBOffset, m_invInertiaAndMassFactorA, m_invInertiaAndMassFactorB;
};
class hkcdWeldingUtil {
public:
    struct MotionWeldConfig {
        hkTransformf m_transformA;
        const hkcdVertex* m_verticesA;
        int m_numVerticesA;
        const void* m_shapeA;
        hkVector4f m_velocityDirection, m_velocityDirectionA;
        hkSimdFloat32 m_relLinearVelocity, m_maxAllowedTotalCastDistance, m_gskDistance, m_extraConvexRadius,
            m_allowedApproachingVelocity;
        hkTransformf m_aTb;
        const hkcdVertex* m_verticesB;
        int m_numVerticesB;
        const void* m_shapeB;
        hkSimdFloat32 m_allowedPenetration;
    };
};

class hknpWeldingUtil {
public:
    enum motionWeldSetupResult { READY, PENETRATING, SEPARATING, BEYOND_CAST };
    static motionWeldSetupResult setupMotionWeldConfigBodyB(const hknpCdBody&, const hknpCdBodyBase&,
        const hknpManifold&, const hkSimdFloat32&, hkcdWeldingUtil::MotionWeldConfig*, hkcdVertex*, hknpShapeCollector*);
};

// src: PC_PDB_2019 0x141901310
hknpWeldingUtil::motionWeldSetupResult hknpWeldingUtil::setupMotionWeldConfigBodyB(const hknpCdBody& cdBodyA,
    const hknpCdBodyBase& cdBodyB, const hknpManifold& manifold, const hkSimdFloat32& accuracy,
    hkcdWeldingUtil::MotionWeldConfig* config, hkcdVertex* vertexBufferB, hknpShapeCollector* leafShapeCollector)
{
    const hkSimdFloat32 tolerance = accuracy;
    const hkSimdFloat32 gskDistance = manifold.m_gskPosition.getComponent<3>();
    if (gskDistance.isLess(-tolerance))
        return PENETRATING;
    const hkSimdFloat32 projection = -config->m_velocityDirection.dot<3>(manifold.m_normal);
    if ((config->m_relLinearVelocity * projection).isLess(config->m_allowedApproachingVelocity))
        return SEPARATING;
    hkSimdFloat32 inverse;
    inverse.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(projection);
    if ((gskDistance * inverse + tolerance).isGreater(config->m_maxAllowedTotalCastDistance))
        return BEYOND_CAST;
    const hknpShape* shapeB = cdBodyB.m_rootShape;
    const hkTransformf* trB;
    if (shapeB->m_dispatchType == 2) {
        const hkTransformf& bodyTransform = cdBodyB.m_body->m_transform;
        unsigned leafShapeKey = manifold.m_collisionCache->m_shapeKey;
        hknpShapeCollector& collector = *leafShapeCollector;
        collector.m_shapeOut = 0;
        collector.m_parentShape = 0;
        collector.m_parentShapeKeyPath.reset();
        collector.m_transformOut = bodyTransform;
        collector.m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
        collector.m_numShapeTags = 0;
        collector.m_flags = 8;
        const hkSimdFloat32 epsilon = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
        if (bodyTransform.getRotation().isApproximatelyEqualSimd(hkMatrix3f::getIdentity(), epsilon)) {
            collector.m_flags |= 4;
            if (bodyTransform.getTranslation().allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
                collector.m_flags |= 1;
        }
        for (int i=0; i<10; ++i)
            collector.m_shapeTags[i] = 0xffff;
        cdBodyB.m_rootShape->getLeafShapes(&leafShapeKey, 1, &collector);
        if (collector.m_flags & 16) {
            hknpTriangleShape* triangle = collector.m_triangleShapePrototype;
            unsigned short flags = collector.m_trianglesFlags[0];
            triangle->_setVertices(collector.m_vertices[0], collector.m_vertices[1], collector.m_vertices[2], collector.m_vertices[3]);
            triangle->m_flags = flags;
            triangle->m_convexRadius = collector.m_convexRadius;
            triangle->m_userData = collector.m_parentShape->m_userData;
            if (!(flags & 0x1000)) {
                hkVector4f* vertices = triangle->getVertices();
                vertices[3] = vertices[0];
            }
            collector.m_shapeOut = triangle;
        }
        collector.m_shapeTagOut = collector.m_shapeTags[0];
        shapeB = collector.m_shapeOut;
        trB = &collector.m_transformOut;
    } else {
        trB = &cdBodyB.m_body->m_transform;
    }
    config->m_aTb._setMulInverseMul(config->m_transformA, *trB);
    hkSimdFloat32 radiusSum = hkSimdFloat32::fromFloat(cdBodyA.m_leafShape->m_convexRadius) +
                           hkSimdFloat32::fromFloat(shapeB->m_convexRadius);
    hkSimdFloat32 penetration;
    penetration.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), -(gskDistance - radiusSum));
    hkSimdFloat32 remaining = tolerance - penetration;
    const int numVerticesB = shapeB->getNumberOfSupportVertices();
    const hkcdVertex* vertices = shapeB->getSupportVertices(vertexBufferB, 256);
    config->m_numVerticesB = numVerticesB;
    config->m_verticesB = vertices;
    hkSimdFloat32 m;
    m.setMin(remaining, radiusSum);
    remaining.sub(m);
    config->m_extraConvexRadius.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), radiusSum - remaining);
    config->m_allowedPenetration = remaining;
    config->m_gskDistance = gskDistance;
    return READY;
}
}   // namespace ns_hknpWeldingUtil_setupMotionWeldConfigBodyB
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141901850  Havok/common/base/algorithm/sort/hkSort.inl:143
namespace ns_hkAlgorithm_quickSort_hknpWeldingUtil {
// src: PC_PDB_2019 0x141901850
// hkAlgorithm::quickSort<hknpWeldingUtil::ManifoldData, hkAlgorithm::less<hknpWeldingUtil::ManifoldData>>
// Sorts the array with the given comparison.

namespace hkAlgorithm
{

template <class T>
class less
{
};

template <class T, class LESS>
void quickSortRecursive(T* pArr, int iLeft, int iRight, LESS cmpLess);

template <class T, class LESS>
void quickSort(T* pArr, int iSize, LESS cmpLess)
{
	if (iSize > 1)
	{
		quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
	}
}

}   // namespace hkAlgorithm

class hknpWeldingUtil
{
public:
	struct ManifoldData
	{
	};
};

template void hkAlgorithm::quickSort<hknpWeldingUtil::ManifoldData, hkAlgorithm::less<hknpWeldingUtil::ManifoldData>>(hknpWeldingUtil::ManifoldData* pArr, int iSize, hkAlgorithm::less<hknpWeldingUtil::ManifoldData> cmpLess);
}   // namespace ns_hkAlgorithm_quickSort_hknpWeldingUtil

// @f4 0x141901870  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_hknpWeldingUtil {
// src: PC_PDB_2019 0x141901870





namespace hknpWeldingUtil {
struct ManifoldData {
    hkVector4f m_triangleNormal;
    hkVector4f m_normal;
    hkVector4f m_gskPosition;
    union { float m_value; uint32_t m_intValue; } m_distance;
    uint8_t m_dimB;
    hkBool m_isTriangleOrQuad;
    hknpManifold* m_manifold;
    uint16_t m_weldedBy;
    __forceinline bool operator<(const ManifoldData& o) const { return m_distance.m_intValue < o.m_distance.m_intValue; }
};
}

namespace hkAlgorithm {
template <typename T> class less { public: __forceinline int operator()(const T& a, const T& b) const { return (a < b); } };
template <typename T, typename L> void quickSortRecursive(T* pArr, int d, int h, L cmpLess);
}
typedef hkAlgorithm::less<hknpWeldingUtil::ManifoldData> CmpFn_t;
template <>
void hkAlgorithm::quickSortRecursive<hknpWeldingUtil::ManifoldData, hkAlgorithm::less<hknpWeldingUtil::ManifoldData>>(hknpWeldingUtil::ManifoldData* pArr, int d, int h, CmpFn_t cmpLess) {
    int i, j;
    __declspec(align(16)) hknpWeldingUtil::ManifoldData str;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (cmpLess(pArr[j], str)) { j++; }
        while (cmpLess(str, pArr[i])) { i--; }
        if (i >= j) {
            if (i != j) {
                hknpWeldingUtil::ManifoldData* pi = pArr + i;
                hknpWeldingUtil::ManifoldData* pj = pArr + j;
                __declspec(align(16)) hknpWeldingUtil::ManifoldData zal;
                zal = *pi; *pi = *pj; *pj = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) { quickSortRecursive(pArr, d, i, cmpLess); }
    if (j < h) { d = j; goto begin; }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hknpWeldingUtil
