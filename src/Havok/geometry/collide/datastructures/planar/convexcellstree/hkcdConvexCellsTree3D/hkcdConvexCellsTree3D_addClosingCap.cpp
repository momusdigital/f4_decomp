// src: PC_PDB_2019 0x141fdbfc0
extern "C" __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkcdConvexCellsTree3D[16*4];
extern "C" const unsigned char hkVector4Comparison_maskToFirstIndex_2[16];
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdConvexCellsTree3D
#define hkVector4Comparison_maskToFirstIndex hkVector4Comparison_maskToFirstIndex_2
#include "hkPlanarPrelude.h"
class hkBitField;
struct hkGeometry;
class hkPseudoRandomGenerator;
extern "C" char hkContainerHeapAllocator_s_alloc[64];
struct HkHeapAlloc { hkMemoryAllocator& get(const void*) { return *(hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc; } };
template <typename T>
struct hkDefaultFreeListArrayOperations
{
	__forceinline static void setEmpty(T& element, hkUint32 next) { (hkUint32&)element = next; }
	__forceinline static hkUint32 getNext(const T& element) { return (hkUint32&)element; }
};
template <typename VALUE_TYPE>
struct hkFreeListArrayElement
{
	 __forceinline void* __cdecl operator new(hk_size_t nbytes) { ; void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkFreeListArrayElement)); ; return obj; } __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { ; ; hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkFreeListArrayElement)); } } __forceinline void* __cdecl operator new(hk_size_t n, void* p){ ; return p; } __forceinline void* __cdecl operator new[](hk_size_t, void* p){ return p; } __forceinline void __cdecl operator delete(void*, void*) { } __forceinline void __cdecl operator delete[](void*, void*) { }  class MustEndWithSemiColon;
	static const struct hkInternalClassMember Members[]; static const hkClass& __cdecl staticClass(); struct DefaultStruct;
	hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;
	VALUE_TYPE m_pod;
};
template < typename VALUE_TYPE, typename INDEX_TYPE, int GROWTH, typename OPERATIONS = hkDefaultFreeListArrayOperations<VALUE_TYPE> >
struct hkFreeListArray
{
	public:
		typedef hkFreeListArray<VALUE_TYPE, INDEX_TYPE, GROWTH, OPERATIONS>	ThisType;
		enum
		{
			ARRAY_GROWTH = GROWTH
		};
	public:
		 __forceinline void* __cdecl operator new(hk_size_t nbytes) { ; void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkFreeListArray)); ; return obj; } __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { ; ; hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkFreeListArray)); } } __forceinline void* __cdecl operator new(hk_size_t n, void* p){ ; return p; } __forceinline void* __cdecl operator new[](hk_size_t, void* p){ return p; } __forceinline void __cdecl operator delete(void*, void*) { } __forceinline void __cdecl operator delete[](void*, void*) { }  class MustEndWithSemiColon;
		static const struct hkInternalClassMember Members[]; static const hkClass& __cdecl staticClass(); struct DefaultStruct;
		hkFreeListArray(hkFinishLoadedObjectFlag f) : m_elements(f) {}
		__forceinline hkFreeListArray();
		__forceinline ~hkFreeListArray();
		__forceinline void clear();
		__forceinline void copy(const hkFreeListArray& other);
		__forceinline INDEX_TYPE allocate();
		__forceinline INDEX_TYPE allocate(const VALUE_TYPE& valueToCopy);
		__forceinline void release(INDEX_TYPE index);
		 void grow(int growth = GROWTH);
		 void compact();
		__forceinline void swapStorage(hkArray<VALUE_TYPE>& newStorage);
		__forceinline	VALUE_TYPE& operator[](INDEX_TYPE index);
		__forceinline	const VALUE_TYPE& operator[](INDEX_TYPE index) const;
		__forceinline hkBool32 isAllocated(INDEX_TYPE index) const;
		__forceinline hkBool32 isFull() const;
		__forceinline int getCapacity() const;
		__forceinline const VALUE_TYPE* getBuffer() const;
		__forceinline INDEX_TYPE getMaxIndex() const;
		__forceinline	const VALUE_TYPE& getAtWithCache(INDEX_TYPE index) const;
		__forceinline const hkArray<VALUE_TYPE>& getStorage() const;
		class Iterator
		{
			public:
				 __forceinline void* __cdecl operator new(hk_size_t nbytes) { ; void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(ThisType::Iterator)); ; return obj; } __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { ; ; hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(ThisType::Iterator)); } } __forceinline void* __cdecl operator new(hk_size_t n, void* p){ ; return p; } __forceinline void* __cdecl operator new[](hk_size_t, void* p){ return p; } __forceinline void __cdecl operator delete(void*, void*) { } __forceinline void __cdecl operator delete[](void*, void*) { }  class MustEndWithSemiColon;
				__forceinline Iterator( const ThisType& freeListArray );
				__forceinline void next();
				__forceinline bool isValid() const;
				__forceinline INDEX_TYPE getIndex() const;
				__forceinline const VALUE_TYPE& getValue() const;
			protected:
				const ThisType& m_freeListArray;
				int m_index;
		};
	private:
		typedef hkFreeListArrayElement<VALUE_TYPE> ElementAsPod;
		class OperationsImplementIsEmpty
		{
			protected:
				typedef char Yes;
				typedef long No;
				template <typename T, T> struct TypeCheck;
				typedef hkBool32 (__cdecl *IsEmptyPtr) (const VALUE_TYPE&);
				template <typename T> static Yes HasIsEmpty(TypeCheck< IsEmptyPtr, &T::isEmpty >*);
				template <typename T> static No  HasIsEmpty(...);
			public:
				enum { VALUE = (sizeof(HasIsEmpty<OPERATIONS>(0)) == sizeof(Yes)) };
		};
		typedef hkTrait::TraitBool<true> CanCheckForEmpty;
		typedef hkTrait::TraitBool<false> CanNotCheckForEmpty;
	private:
		__forceinline void _clear(CanCheckForEmpty notUsed);
		__forceinline void _clear(CanNotCheckForEmpty notUsed);
		__forceinline hkBool32 _isAllocated(INDEX_TYPE index, CanCheckForEmpty notUsed) const;
		__forceinline hkBool32 _isAllocated(INDEX_TYPE index, CanNotCheckForEmpty notUsed) const;
	protected:
		hkArray<ElementAsPod> m_elements;
		hkInt32 m_firstFree;
};
namespace hkcdPlanarGeometryPrimitives
{
	template <int LogMaxN>
	class Collection : public hkReferencedObject
	{
		public:
			static const struct hkInternalClassMember Members[]; static const hkClass& __cdecl staticClass(); struct DefaultStruct;
			enum
			{
				LOG_MIN_BLOCK_SIZE	= 2,
				LOG_MAX_BLOCK_SIZE	= LogMaxN,
				MIN_BLOCK_SIZE		= (1 << LOG_MIN_BLOCK_SIZE),
				MAX_BLOCK_SIZE		= (1 << LOG_MAX_BLOCK_SIZE),
				LOG_MAX_DIVISIONS	= 5,
				MAX_DIVISIONS		= (1 << LOG_MAX_DIVISIONS),
				NUM_SECONDARY_BMPS	= LOG_MAX_BLOCK_SIZE - LOG_MIN_BLOCK_SIZE,
				INVALID_BLOCK_ADDR	= 0,
				END_PAYLOAD_BIT		= LogMaxN			+ 1,
				END_BLOCK_BIT		= END_PAYLOAD_BIT	+ 1,
				FREE_BLOCK_BIT		= END_BLOCK_BIT		+ 1,
				END_PAYLOAD_FLAG	= 1 << END_PAYLOAD_BIT,
				END_BLOCK_FLAG		= 1 << END_BLOCK_BIT,
				FREE_BLOCK_FLAG		= 1 << FREE_BLOCK_BIT,
				BLOCK_FLAGS_MASK	= (hkUint32)(-1 << END_PAYLOAD_BIT),
				PAYLOAD_MASK		= ~BLOCK_FLAGS_MASK,
			};
		protected:
			struct Block
			{
				__forceinline void setAllocated();
				__forceinline int isAllocated() const;
				__forceinline void setFree();
				__forceinline int isFree() const;
				__forceinline void setSize(int size);
				__forceinline hkUint32 getSize() const;
				__forceinline hkUint32 getPrevBlockAddress() const;
				__forceinline void setPrevBlockAddress(hkUint32 prevAddr);
				__forceinline hkUint32 getNextBlockAddress() const;
				__forceinline void setNextBlockAddress(hkUint32 nextAddr);
				hkUint32 m_prevBlockAddr;
				hkUint32 m_nextBlockAddr;
				hkUint32 m_size;
				hkUint32 m_endTerminator;
			};
		public:
			__forceinline Collection() {}
			Collection(class hkFinishLoadedObjectFlag flag)
			:	hkReferencedObject(flag)
			,	m_storage(flag)
			{}
			hkUint32 blockAlloc(hkUint32& blockSize);
			__forceinline void blockFree(hkUint32 blockAddr);
			void blockFree(hkUint32 blockAddr, hkUint32 payloadLen);
			void create(int initialFreeSize);
			void clear();
			void copy(const Collection& other);
			__forceinline void expandStorage(hkUint32 allocSize);
		protected:
			__forceinline const Block* getFreeBlock(hkUint32 polyId) const;
			__forceinline Block* accessFreeBlock(hkUint32 polyId);
			__forceinline void computeMapIndicesAlloc(hkUint32 allocSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;
			__forceinline hkUint32 searchForSuitableBlock(hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;
			__forceinline void computeMapIndicesSearch(hkUint32 blockSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;
			__forceinline void insert(hkUint32 blockAddr);
			__forceinline void remove(hkUint32 blockAddr, hkUint32 primaryIdx, hkUint32 secondaryIdx);
			__forceinline int isPrevPhysicalBlockFree(hkUint32 blockAddr) const;
			__forceinline hkUint32 getPrevFreePhysicalBlockSize(hkUint32 blockAddr) const;
			__forceinline hkUint32 computeBlockSize(hkUint32 blockAddr) const;
			__forceinline hkUint32 computePayloadSize(hkUint32 blockAddr) const;
			__forceinline hkUint32 getNextAllocatedAddress(hkUint32 blockAddr) const;
			__forceinline hkUint32 getPrevAllocatedAddress(int blockAddr) const;
		protected:
			hkArray<int> m_storage;
			hkUint32 m_primaryBitmap;
			hkUint32 m_secondaryBitmaps[NUM_SECONDARY_BMPS];
			hkUint32 m_freeBlocks[NUM_SECONDARY_BMPS][MAX_DIVISIONS];
	};
}
class  hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
{
	public:
		 __forceinline void* __cdecl operator new(hk_size_t nbytes) { ; hkReferencedObject* b = static_cast<hkReferencedObject*>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)));; ; return b; } __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { hkReferencedObject* b = static_cast<hkReferencedObject*>(p); ; hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags()); } __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; } __forceinline void* __cdecl operator new[](hk_size_t, void* p){ __debugbreak();; return p; } __forceinline void __cdecl operator delete(void*, void*) { } __forceinline void __cdecl operator delete[](void*, void*) { __debugbreak();; }  class MustEndWithSemiColon;
		static const struct hkInternalClassMember Members[]; static const hkClass& __cdecl staticClass(); struct DefaultStruct;
		struct PolygonIdDiscriminant {}; typedef hkHandle<hkUint32, INVALID_BLOCK_ADDR, PolygonIdDiscriminant> PolygonId;
		struct VertexIdDiscriminant {}; typedef hkHandle<hkUint32, PAYLOAD_MASK, VertexIdDiscriminant> VertexId;
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
	public:
		struct Polygon
		{
			 __forceinline void* __cdecl operator new(hk_size_t nbytes) { ; void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkcdPlanarGeometryPolygonCollection::Polygon)); ; return obj; } __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { ; ; hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkcdPlanarGeometryPolygonCollection::Polygon)); } } __forceinline void* __cdecl operator new(hk_size_t n, void* p){ ; return p; } __forceinline void* __cdecl operator new[](hk_size_t, void* p){ return p; } __forceinline void __cdecl operator delete(void*, void*) { } __forceinline void __cdecl operator delete[](void*, void*) { }  class MustEndWithSemiColon;
			friend class hkcdPlanarGeometryPolygonCollection;
			enum
			{
				MATERIAL_ID_OFFSET		= 0,
				POSITIVE_CELL_ID_OFFSET	= 1,
				NEGATIVE_CELL_ID_OFFSET	= 2,
				SUPPORT_PLANE_ID_OFFSET	= 3,
				BOUNDARY_PLANES_OFFSET	= 4,
			};
			public:
				__forceinline hkUint32 getMaterialId() const;
				__forceinline void setMaterialId(int mtlId);
				__forceinline PlaneId getSupportPlaneId() const;
				__forceinline void setSupportPlaneId(PlaneId pid);
				__forceinline PlaneId getBoundaryPlaneId(int i) const;
				__forceinline void setBoundaryPlaneId(int i, PlaneId pid);
				__forceinline VertexId getVertexId(int i) const;
				__forceinline void setVertexId(int i, VertexId vid);
				__forceinline hkUint32 getNegCellId() const;
				__forceinline void setNegCellId(hkUint32 cellId);
				__forceinline hkUint32 getPosCellId() const;
				__forceinline void setPosCellId(hkUint32 cellId);
			protected:
				hkUint32 m_materialId;
				hkUint32 m_posCellId;
				hkUint32 m_negCellId;
				hkUint32 m_supportId;
		};
	public:
		hkcdPlanarGeometryPolygonCollection();
		hkcdPlanarGeometryPolygonCollection(const hkcdPlanarGeometryPolygonCollection& other);
		hkcdPlanarGeometryPolygonCollection(class hkFinishLoadedObjectFlag flag);
		void compactStorage();
	public:
		__forceinline const Polygon& getPolygon(PolygonId polyId) const;
		__forceinline Polygon& accessPolygon(PolygonId polyId);
		__forceinline int getNumBoundaryPlanes(PolygonId polyId) const;
		__forceinline void flipWinding(PolygonId polyId);
		__forceinline PolygonId alloc(PlaneId supportPlaneId, hkUint32 materialId, int numBoundaryPlanes);
		__forceinline void freePolygon(PolygonId polyId);
		__forceinline PolygonId getFirstPolygonId() const;
		__forceinline PolygonId getLastPolygonId() const;
		__forceinline PolygonId getNextPolygonId(PolygonId polyId) const;
		__forceinline PolygonId getPrevPolygonId(PolygonId polyId) const;
		__forceinline int getNumPolygons() const;
};
__forceinline void hkcdPlanarGeometryPolygonCollection::Polygon::setMaterialId(int mtlId)
{
	;
	m_materialId = (mtlId & PAYLOAD_MASK) | (m_materialId & BLOCK_FLAGS_MASK);
}
__forceinline void hkcdPlanarGeometryPolygonCollection::Polygon::setSupportPlaneId(PlaneId pid)
{
	m_supportId = (m_supportId & BLOCK_FLAGS_MASK) | (pid.valueUnchecked() & PAYLOAD_MASK);
}
__forceinline hkcdPlanarGeometryPolygonCollection::PlaneId hkcdPlanarGeometryPolygonCollection::Polygon::getBoundaryPlaneId(int i) const
{
	return PlaneId((&m_supportId)[1 + (i << 1)] & PAYLOAD_MASK);
}
__forceinline void hkcdPlanarGeometryPolygonCollection::Polygon::setBoundaryPlaneId(int i, PlaneId pid)
{
	hkUint32& p = (&m_supportId)[1 + (i << 1)];
	p = (p & BLOCK_FLAGS_MASK) | (pid.valueUnchecked() & PAYLOAD_MASK);
}
__forceinline void hkcdPlanarGeometryPolygonCollection::Polygon::setVertexId(int i, VertexId vid)
{
	hkUint32& v = (&m_supportId)[2 + (i << 1)];
	v = (v & BLOCK_FLAGS_MASK) | (vid.valueUnchecked() & PAYLOAD_MASK);
}
__forceinline const hkcdPlanarGeometryPolygonCollection::Polygon& hkcdPlanarGeometryPolygonCollection::getPolygon(PolygonId polyId) const
{
	return *reinterpret_cast<const Polygon*>(&m_storage[polyId.value()]);
}
__forceinline hkcdPlanarGeometryPolygonCollection::Polygon& hkcdPlanarGeometryPolygonCollection::accessPolygon(PolygonId polyId)
{
	return *reinterpret_cast<Polygon*>(&m_storage[polyId.value()]);
}
__forceinline hkcdPlanarGeometryPolygonCollection::PolygonId hkcdPlanarGeometryPolygonCollection::alloc(PlaneId supportPlaneId, hkUint32 materialId, int numBoundaryPlanes)
{
	const int numDataElem	= numBoundaryPlanes << 1;
	hkUint32 allocSize		= hkMath::max2<hkUint32>(MIN_BLOCK_SIZE, (sizeof(Polygon) / sizeof(int)) + numDataElem);
	const PolygonId polyId(blockAlloc(allocSize));
	Polygon& poly = accessPolygon(polyId);
	poly.setMaterialId(materialId);
	poly.setSupportPlaneId(supportPlaneId);
	hkUint32* planes = &poly.m_supportId;
	planes[numDataElem] |= END_PAYLOAD_FLAG;
	return polyId;
}
#pragma once
typedef long LONG;
typedef struct _RTL_CRITICAL_SECTION {
    void* DebugInfo;
    LONG LockCount;
    LONG RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long SpinCount;
} CRITICAL_SECTION, *LPCRITICAL_SECTION, *PCRITICAL_SECTION;
class  hkCriticalSection
{
	public:
		 __forceinline void* __cdecl operator new(hk_size_t nbytes) { ; void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkCriticalSection)); ; return obj; } __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { ; ; hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkCriticalSection)); } } __forceinline void* __cdecl operator new(hk_size_t n, void* p){ ; return p; } __forceinline void* __cdecl operator new[](hk_size_t, void* p){ return p; } __forceinline void __cdecl operator delete(void*, void*) { } __forceinline void __cdecl operator delete[](void*, void*) { }  class MustEndWithSemiColon;
		hkCriticalSection( int spinCount = 0);
		inline ~hkCriticalSection();
		void enter();
		void leave();
		static inline void __cdecl setTimersEnabled();
		static inline void __cdecl setTimersDisabled();
		static __forceinline hkUint32 __cdecl atomicExchangeAdd(hkUint32* var, int value);
		static hkUint32 waitForValueEqual( hkUint32* var, hkUint32 value );
		static hkUint32 waitForValueNotEqual( hkUint32* var, hkUint32 value );
		static hkUint16 waitForValueNotEqual( hkUint16* var, hkUint16 value );
	public:
		CRITICAL_SECTION  m_section;
};
class  hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
	public:
		 __forceinline void* __cdecl operator new(hk_size_t nbytes) { ; hkReferencedObject* b = static_cast<hkReferencedObject*>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)));; ; return b; } __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { hkReferencedObject* b = static_cast<hkReferencedObject*>(p); ; hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags()); } __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; } __forceinline void* __cdecl operator new[](hk_size_t, void* p){ __debugbreak();; return p; } __forceinline void __cdecl operator delete(void*, void*) { } __forceinline void __cdecl operator delete[](void*, void*) { __debugbreak();; }  class MustEndWithSemiColon;
		static const struct hkInternalClassMember Members[]; static const hkClass& __cdecl staticClass(); struct DefaultStruct;
		typedef hkcdPlanarGeometryPrimitives::Plane			Plane;
		typedef hkcdPlanarGeometryPrimitives::PlaneId		PlaneId;
		typedef hkcdPlanarGeometryPredicates::Orientation	Orientation;
	public:
		enum Bounds
		{
			BOUND_POS_X	= 0,
			BOUND_NEG_X	= 1,
			BOUND_POS_Y	= 2,
			BOUND_NEG_Y	= 3,
			BOUND_POS_Z	= 4,
			BOUND_NEG_Z	= 5,
			NUM_BOUNDS	= 6,
		};
		typedef hkcdPlanarGeometryPredicates::OrientationCacheBase<12>		OrientationCache;
	public:
		hkcdPlanarGeometryPlanesCollection();
		hkcdPlanarGeometryPlanesCollection(const hkAabb& coordinateConversionAabb, int initialPlaneCapacity = 0);
		hkcdPlanarGeometryPlanesCollection(const hkcdPlanarGeometryPlanesCollection& other);
		hkcdPlanarGeometryPlanesCollection(class hkFinishLoadedObjectFlag flag);
		virtual ~hkcdPlanarGeometryPlanesCollection();
	public:
		void applyTransform(const hkQTransform& transform, int numBitsTransform, bool simplifyEquations = true, int startPlaneIdx = NUM_BOUNDS, int endPlaneIdx = -1);
		void computeMaxNumUsedBits(int& numBitsNormal, int& numBitsOffset) const;
		void append(const hkcdPlanarGeometryPlanesCollection& src, hkArray<PlaneId>* appendedPlaneIdsOut = 0);
		void weldPlanes(hkArray<int>* planesRemapTableOut);
		void removePlanes(const hkBitField& planesToRemove, hkArray<int>* planeRemapOut);
		static hkcdPlanarGeometryPlanesCollection* __cdecl createMergedCollection(	const hkcdPlanarGeometryPlanesCollection* planesCollectionA,
																					const hkcdPlanarGeometryPlanesCollection* planesCollectionB,
																					hkArray<int>* planesRemapTableOut);
		static void __cdecl computeMappingBetweenPlaneSets(	const hkcdPlanarGeometryPlanesCollection* planedIncluded,
															const hkcdPlanarGeometryPlanesCollection* planesGlobal,
															hkArray<int>& remapTableOut);
	public:
		__forceinline void getPlane(PlaneId planeId, Plane& planeOut) const;
		__forceinline Plane& accessPlane(PlaneId planeId);
		__forceinline PlaneId addPlane(const Plane& plane);
		__forceinline PlaneId allocPlane();
		__forceinline int getNumPlanes() const;
		__forceinline void clear();
		__forceinline const Plane& getBoundaryPlane(Bounds b) const;
		__forceinline OrientationCache* getOrientationCache() const;
		__forceinline void clearCaches();
		__forceinline void lock() const;
		__forceinline void unlock() const;
	public:
		__forceinline const hkVector4& getPositionOffset() const;
		__forceinline void setPositionOffset(hkVector4Parameter vOffset);
		__forceinline const hkSimdReal getPositionScale() const;
		__forceinline void setPositionScale(hkSimdRealParameter scale);
		__forceinline void convertWorldPosition(hkVector4Parameter vSrc, hkIntVector& vDst) const;
		__forceinline void convertFixedPosition(hkIntVectorParameter vSrc, hkVector4& vDst) const;
		__forceinline void convertWorldDirection(hkVector4Parameter vSrc, hkIntVector& vDst) const;
	protected:
		void createBoundaryPlanes();
	protected:
		hkVector4 m_offsetAndScale;
		hkArray<Plane> m_planes;
		mutable OrientationCache* m_cache;
		mutable hkCriticalSection* m_criticalAccess;
};
__forceinline void hkcdPlanarGeometryPlanesCollection::getPlane(PlaneId planeId, Plane& planeOut) const
{
	const int idx = planeId.value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
	const Plane& p = m_planes[idx];
	if ( planeId.value() & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG )
	{
		planeOut.setOpposite(p);
	}
	else
	{
		planeOut = p;
	}
}
class  hkcdPlanarEntityDebugger : public hkReferencedObject
{
	public:
		 __forceinline void* __cdecl operator new(hk_size_t nbytes) { ; hkReferencedObject* b = static_cast<hkReferencedObject*>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)));; ; return b; } __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { hkReferencedObject* b = static_cast<hkReferencedObject*>(p); ; hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags()); } __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; } __forceinline void* __cdecl operator new[](hk_size_t, void* p){ __debugbreak();; return p; } __forceinline void __cdecl operator delete(void*, void*) { } __forceinline void __cdecl operator delete[](void*, void*) { __debugbreak();; }  class MustEndWithSemiColon;
	public:
		hkcdPlanarEntityDebugger()
		:	hkReferencedObject()
		{}
	public:
		virtual void addTrace(const char* debugTraceString, const class hkcdPlanarEntity* callerEntity) {}
		virtual int addGeometry(const char* geometryName, const hkGeometry* tempGeometry) { return -1; }
};
class  hkcdPlanarEntity : public hkReferencedObject
{
	public:
		 __forceinline void* __cdecl operator new(hk_size_t nbytes) { ; hkReferencedObject* b = static_cast<hkReferencedObject*>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)));; ; return b; } __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { hkReferencedObject* b = static_cast<hkReferencedObject*>(p); ; hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags()); } __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; } __forceinline void* __cdecl operator new[](hk_size_t, void* p){ __debugbreak();; return p; } __forceinline void __cdecl operator delete(void*, void*) { } __forceinline void __cdecl operator delete[](void*, void*) { __debugbreak();; }  class MustEndWithSemiColon;
		static const struct hkInternalClassMember Members[]; static const hkClass& __cdecl staticClass(); struct DefaultStruct;
	public:
		typedef hkcdPlanarGeometryPrimitives::Plane						Plane;
		typedef hkcdPlanarGeometryPrimitives::PlaneId					PlaneId;
		typedef hkcdPlanarGeometryPolygonCollection::Polygon			Polygon;
		typedef hkcdPlanarGeometryPolygonCollection::PolygonId			PolygonId;
		typedef hkcdPlanarGeometryPredicates::Orientation				Orientation;
		typedef hkcdPlanarGeometryPlanesCollection::OrientationCache	OrientationCache;
		typedef hkcdPlanarGeometryPlanesCollection						PlanesCollection;
	public:
		hkcdPlanarEntity(hkcdPlanarEntityDebugger* debugger = 0)
		:	hkReferencedObject()
		,	m_debugger(debugger)
		{}
		hkcdPlanarEntity(const hkcdPlanarEntity& other)
		:	hkReferencedObject()
		,	m_debugger(other.m_debugger)
		{}
		hkcdPlanarEntity(class hkFinishLoadedObjectFlag flag)
		:	hkReferencedObject(flag)
		{}
		virtual void extractGeometry(hkGeometry& geomOut) const {}
	public:
		__forceinline const hkcdPlanarEntityDebugger* getDebugger()	const	{	return m_debugger;	}
		__forceinline hkcdPlanarEntityDebugger* accessDebugger()				{	return m_debugger;	}
	protected:
		__forceinline void addTrace(const char* debugString) const
		{
			if ( m_debugger )
			{
				m_debugger->addTrace(debugString, this);
			}
		}
	protected:
		hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};
class  hkcdPlanarGeometry : public hkcdPlanarEntity
{
	public:
		 __forceinline void* __cdecl operator new(hk_size_t nbytes) { ; hkReferencedObject* b = static_cast<hkReferencedObject*>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)));; ; return b; } __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { hkReferencedObject* b = static_cast<hkReferencedObject*>(p); ; hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags()); } __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; } __forceinline void* __cdecl operator new[](hk_size_t, void* p){ __debugbreak();; return p; } __forceinline void __cdecl operator delete(void*, void*) { } __forceinline void __cdecl operator delete[](void*, void*) { __debugbreak();; }  class MustEndWithSemiColon;
		static const struct hkInternalClassMember Members[]; static const hkClass& __cdecl staticClass(); struct DefaultStruct;
		enum
		{
			INVALID_MATERIAL_ID	= 0x0FFFFFFF,
		};
		typedef hkcdPlanarGeometryPolygonCollection::VertexId		VertexId;
		struct VertexStorage : public hkReferencedObject, public hkArray<hkVector4d>
		{
			 __forceinline void* __cdecl operator new(hk_size_t nbytes) { ; hkReferencedObject* b = static_cast<hkReferencedObject*>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)));; ; return b; } __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { hkReferencedObject* b = static_cast<hkReferencedObject*>(p); ; hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags()); } __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; } __forceinline void* __cdecl operator new[](hk_size_t, void* p){ __debugbreak();; return p; } __forceinline void __cdecl operator delete(void*, void*) { } __forceinline void __cdecl operator delete[](void*, void*) { __debugbreak();; }  class MustEndWithSemiColon;
			virtual ~VertexStorage()
			{}
		};
	public:
		hkcdPlanarGeometry(PlanesCollection* planesCollection = 0, int initialPolyCapacity = 0, hkcdPlanarEntityDebugger* debugger = 0);
		hkcdPlanarGeometry(PlanesCollection* planesCollection, hkcdPlanarGeometryPolygonCollection* polygonCollection, hkcdPlanarEntityDebugger* debugger = 0);
		hkcdPlanarGeometry(const hkcdPlanarGeometry& other);
		hkcdPlanarGeometry(class hkFinishLoadedObjectFlag flag);
		virtual ~hkcdPlanarGeometry();
	public:
		void getAllPolygons(hkArray<PolygonId>& polygonsOut) const;
		void getAllPolygonsPlanes(const hkArray<PolygonId>& polygonsIn, hkArray<PlaneId>& planesOut, bool collectBoundaryPlanes) const;
		hkcdPlanarGeometryPredicates::Orientation approxClassify(PolygonId polygonId, PlaneId planeId) const;
		hkcdPlanarGeometryPredicates::Orientation classify(PolygonId polygonId, PlaneId planeId) const;
		void split(PolygonId polygonId, PlaneId splitPlaneId, PolygonId& insidePolygonIdOut, PolygonId& outsidePolygonIdOut);
		bool check2dIntersection(const PolygonId& polygonA, const PolygonId& polygonB) const;
		static bool __cdecl check2dIntersection(const hkcdPlanarGeometry& geomA, const PolygonId& polygonIdA,
												const hkcdPlanarGeometry& geomB, const PolygonId& polygonIdB);
		hkUint32 clipPolygon(PlaneId supportPlaneId, PlaneId*& boundsIn, PlaneId*& boundsOut, int numBounds, const PlaneId* clippingPlanesIn, int numClippingPlanesIn);
		void removePolygons(const hkArray<PolygonId>& polygonIds);
		void keepPolygons(const hkArray<PolygonId>& polygonIds);
		void remapPolygonMaterialIds(hkArray<hkUint32>& remapTable);
		virtual void extractGeometry(hkGeometry& geomOut) const override;
		void extractPolygonGeometry(PolygonId polyId, hkGeometry& geomOut) const;
		void extractPolygonsGeometry(const hkArray<PolygonId>& polyIds, hkGeometry& geomOut) const;
		void weldPlanes(hkArray<int>* planeRemapTable = 0);
		void weldPolygonVertices();
		void appendGeometryPolygons(const hkcdPlanarGeometry& srcGeom, int* __restrict planeRemapTable, hkUint32 maxPlaneIdValue, const hkArray<PolygonId>& polygonIdsToAdd, hkArray<PolygonId>& addedPolygonIdsOut, bool flipWinding = false, int materialOffset = 0);
		void appendGeometryPolygons(const hkcdPlanarGeometry& srcGeom, const hkArray<PolygonId>& srcPolygonIds, bool flipWinding, hkArray<PolygonId>& dstPolygonIds, int materialOffset = 0);
		void collectUsedPlaneIds(hkBitField& usedPlaneIdsOut) const;
		void collectUsedMaterialIds(hkBitField& usedMatIdsOut) const;
		bool containsPolygonsWithInvalidMaterial() const;
	public:
		void setPlanesCollection(PlanesCollection* newPlanes, const int* __restrict planeRemapTable);
		void shiftPlaneIds(int offsetValue);
		bool checkPlanesConsistency() const;
		void computePolygonApproxVertices(const PolygonId& polyId);
		void checkPolygonCachedValues(const PolygonId& polyId);
		void checkPolygonConvexity(const PolygonId& polyId);
		void recomputeVerticesCache(int nbEstimatedVertices = 0);
		void transformVerticesCache(const hkQTransform& tranform, bool rotate);
		void copyVerticesCacheFrom(const hkcdPlanarGeometry& other);
		__forceinline const PlanesCollection* getPlanesCollection() const;
		__forceinline PlanesCollection* accessPlanesCollection();
		__forceinline PolygonId addPolygon(PlaneId supportPlane, hkUint32 material, int numBounds);
		__forceinline const Polygon& getPolygon(PolygonId polyId) const;
		__forceinline Polygon& accessPolygon(PolygonId polyId);
		__forceinline int getNumBoundaryPlanes(PolygonId polyId) const;
		__forceinline const hkcdPlanarGeometryPolygonCollection& getPolygons() const;
		__forceinline hkcdPlanarGeometryPolygonCollection& accessPolygons();
		__forceinline void setPolygons(hkcdPlanarGeometryPolygonCollection* polys);
	protected:
		hkRefPtr<PlanesCollection> m_planes;
		hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
		hkRefPtr<VertexStorage> m_vertices;
};
__forceinline hkcdPlanarGeometry::PolygonId hkcdPlanarGeometry::addPolygon(PlaneId supportPlane, hkUint32 material, int numBounds)
{
	const PolygonId newPolyId	= m_polys->alloc(supportPlane, material, numBounds);
	Polygon& newPoly			= accessPolygon(newPolyId);
	for (int i = 0 ; i < numBounds ; i++)
	{
		newPoly.setVertexId(i, VertexId::invalid());
	}
	return newPolyId;
}
__forceinline const hkcdPlanarGeometry::Polygon& hkcdPlanarGeometry::getPolygon(PolygonId polyId) const
{
	return m_polys->getPolygon(polyId);
}
__forceinline hkcdPlanarGeometry::Polygon& hkcdPlanarGeometry::accessPolygon(PolygonId polyId)
{
	return m_polys->accessPolygon(polyId);
}
__forceinline const hkcdPlanarGeometryPolygonCollection& hkcdPlanarGeometry::getPolygons() const	{	return *m_polys;	}
__forceinline hkcdPlanarGeometryPolygonCollection& hkcdPlanarGeometry::accessPolygons()			{	return *m_polys;	}
__forceinline void hkcdPlanarGeometry::setPolygons(hkcdPlanarGeometryPolygonCollection* polys)	{   m_polys = polys;	}
__forceinline const hkcdPlanarGeometryPlanesCollection* hkcdPlanarGeometry::getPlanesCollection() const	{	return m_planes;	}
__forceinline hkcdPlanarGeometryPlanesCollection* hkcdPlanarGeometry::accessPlanesCollection()			{	return m_planes;	}
class  hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:
		 __forceinline void* __cdecl operator new(hk_size_t nbytes) { ; hkReferencedObject* b = static_cast<hkReferencedObject*>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)));; ; return b; } __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { hkReferencedObject* b = static_cast<hkReferencedObject*>(p); ; hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags()); } __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; } __forceinline void* __cdecl operator new[](hk_size_t, void* p){ __debugbreak();; return p; } __forceinline void __cdecl operator delete(void*, void*) { } __forceinline void __cdecl operator delete[](void*, void*) { __debugbreak();; }  class MustEndWithSemiColon;
		static const struct hkInternalClassMember Members[]; static const hkClass& __cdecl staticClass(); struct DefaultStruct;
	public:
		struct Node;
		struct NodeIdDiscriminant {}; typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;
		struct NodeStorage : public hkReferencedObject
		{
			 __forceinline void* __cdecl operator new(hk_size_t nbytes) { ; hkReferencedObject* b = static_cast<hkReferencedObject*>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)));; ; return b; } __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { hkReferencedObject* b = static_cast<hkReferencedObject*>(p); ; hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags()); } __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; } __forceinline void* __cdecl operator new[](hk_size_t, void* p){ __debugbreak();; return p; } __forceinline void __cdecl operator delete(void*, void*) { } __forceinline void __cdecl operator delete[](void*, void*) { __debugbreak();; }  class MustEndWithSemiColon;
			static const struct hkInternalClassMember Members[]; static const hkClass& __cdecl staticClass(); struct DefaultStruct;
			NodeStorage()
			:	hkReferencedObject()
			,	m_firstFreeNodeId(NodeId::invalid())
			{}
			NodeStorage(const NodeStorage& other)
			:	hkReferencedObject()
			,	m_firstFreeNodeId(other.m_firstFreeNodeId)
			{
				m_storage.append(other.m_storage);
			}
			NodeStorage(class hkFinishLoadedObjectFlag flag)
			:	hkReferencedObject(flag)
			,	m_storage(flag)
			,	m_firstFreeNodeId(flag)
			{}
			virtual ~NodeStorage()
			{}
		public:
			__forceinline const Node& getNode(NodeId nodeId) const;
			__forceinline Node& accessNode(NodeId nodeId);
			__forceinline NodeId allocate();
			__forceinline void clear();
			__forceinline int getCapacity() const;
			__forceinline void release(NodeId nodeId);
			__forceinline void swapStorage(hkArray<Node>& storage);
			__forceinline void compact();
		protected:
			hkArray<Node> m_storage;
			NodeId m_firstFreeNodeId;
		};
	public:
		enum NodeTypes
		{
			NODE_TYPE_INTERNAL	= 0x0,
			NODE_TYPE_IN		= 0x1,
			NODE_TYPE_OUT		= 0x2,
			NODE_TYPE_UNKNOWN	= 0x3,
			NODE_TYPE_INVALID	= 0x4,
			NODE_TYPE_FREE		= 0xF,
		};
		struct Node
		{
			 __forceinline void* __cdecl operator new(hk_size_t nbytes) { ; void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkcdPlanarSolid::Node)); ; return obj; } __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { ; ; hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkcdPlanarSolid::Node)); } } __forceinline void* __cdecl operator new(hk_size_t n, void* p){ ; return p; } __forceinline void* __cdecl operator new[](hk_size_t, void* p){ return p; } __forceinline void __cdecl operator delete(void*, void*) { } __forceinline void __cdecl operator delete[](void*, void*) { }  class MustEndWithSemiColon;
			static const struct hkInternalClassMember Members[]; static const hkClass& __cdecl staticClass(); struct DefaultStruct;
			__forceinline Node()
			:	m_parent(NodeId::invalid())
			,	m_typeAndFlags(NODE_TYPE_FREE)
			{}
			__forceinline Node(class hkFinishLoadedObjectFlag flag)
			{}
			__forceinline bool isAllocated() const;
			__forceinline void clear();
			__forceinline static void setEmpty(Node& element, hkUint32 next);
			__forceinline static hkUint32 getNext(const Node& element);
			__forceinline void setChildId(int childIdx, NodeId childNodeId);
			NodeId	m_parent;
			NodeId	m_left;
			NodeId	m_right;
			NodeId	m_nextFreeNodeId;
			PlaneId m_planeId;
			hkUint32 m_data;
			hkUint32 m_typeAndFlags;
		};
		struct ArraySlot
		{
			 __forceinline void* __cdecl operator new(hk_size_t nbytes) { ; void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkcdPlanarSolid::ArraySlot)); ; return obj; } __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { ; ; hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkcdPlanarSolid::ArraySlot)); } } __forceinline void* __cdecl operator new(hk_size_t n, void* p){ ; return p; } __forceinline void* __cdecl operator new[](hk_size_t, void* p){ return p; } __forceinline void __cdecl operator delete(void*, void*) { } __forceinline void __cdecl operator delete[](void*, void*) { }  class MustEndWithSemiColon;
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;
			__forceinline ArraySlot() {}
			hkUint32 m_offset;
			hkUint32 m_size;
		};
		struct ArrayIdDiscriminant {}; typedef hkHandle<hkUint32, 0xFFFFFFFFU, ArrayIdDiscriminant> ArrayId;
		struct ArrayMgr : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
		{
		public:
			 __forceinline void* __cdecl operator new(hk_size_t nbytes) { ; hkReferencedObject* b = static_cast<hkReferencedObject*>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)));; ; return b; } __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { hkReferencedObject* b = static_cast<hkReferencedObject*>(p); ; hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags()); } __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; } __forceinline void* __cdecl operator new[](hk_size_t, void* p){ __debugbreak();; return p; } __forceinline void __cdecl operator delete(void*, void*) { } __forceinline void __cdecl operator delete[](void*, void*) { __debugbreak();; }  class MustEndWithSemiColon;
		public:
			__forceinline ArrayMgr();
		public:
			__forceinline ArrayId allocArraySlot();
			__forceinline ArraySlot& getArraySlot(ArrayId aid);
			__forceinline PolygonId getPolygonId(ArrayId aid, int k);
			__forceinline void allocArrayStorage(ArrayId arraySlot, const PolygonId* __restrict srcPolyIds, int numPolygons);
			__forceinline void allocArrayStorage(ArrayId arraySlot, const hkArray<PolygonId>& srcPolyIds);
			__forceinline void freeArray(ArrayId arraySlot);
			__forceinline void reset();
		protected:
			hkFreeListArray<ArraySlot, ArrayId, 128> m_arrays;
		};
	public:
		hkcdPlanarSolid(const PlanesCollection* planesCollection, int initialNodeCapacity = 0, hkcdPlanarEntityDebugger* debugger = 0);
		hkcdPlanarSolid(NodeStorage* nodeStorage, NodeId rootNodeId, const PlanesCollection* planesCollection, hkcdPlanarEntityDebugger* debugger = 0);
		hkcdPlanarSolid(const hkcdPlanarSolid& other);
		hkcdPlanarSolid(class hkFinishLoadedObjectFlag flag);
		virtual ~hkcdPlanarSolid();
	public:
		void buildConvex(const PlaneId* __restrict planesIn, int numPlanes);
		void buildTree(hkcdPlanarGeometry& polySoup, hkPseudoRandomGenerator& rng, hkArray<PlaneId>& planes, const hkArray<PolygonId>& polygons, bool useBoundaryPlanes, hkcdPlanarEntityDebugger* debugger);
		void buildTree2D(hkcdPlanarGeometry& polySoup, hkPseudoRandomGenerator& rng, hkArray<PlaneId>& planes, const hkArray<PolygonId>& polygons, hkcdPlanarEntityDebugger* debugger);
		void setPlanesCollection(const PlanesCollection* newPlanes, int* __restrict planeRemapTable, bool addMissingPlanes = false);
		void shiftPlaneIds(int offsetValue);
		hkBool32 collapseIdenticalLabels();
		void optimizeStorage();
		hkBool32 collapseUnknownLabels();
		__forceinline void classifyPolygons(	hkcdPlanarGeometry& polySoup, const hkArray<PolygonId>& polygonsIn,
												hkArray<PolygonId>& insidePieces, hkArray<PolygonId>& boundaryPieces, hkArray<PolygonId>& outsidePieces, ArrayMgr* arrayMgr = 0) const;
		void classifyInsideOrBoundaryPolygons(hkcdPlanarGeometry& polySoup, const hkArray<PolygonId>& polygonsIn, hkArray<PolygonId>& insideOrBoundPolyIds, ArrayMgr* arrayMgr = 0);
		void collectUsedPlaneIds(hkBitField& usedPlaneIdsOut) const;
		void computeBoundary(class hkcdConvexCellsTree3D* cellGraph, hkcdPlanarGeometry& boundaryGeomOut, hkcdPlanarEntityDebugger* debugger = 0);
		int computeMaxDepth() const;
		void clear();
		void replaceAllocatedNodesByDefaultNodes();
		int computeNumNodesWithLabel(hkUint32 label) const;
		int computeNumLeafNodes() const;
		void dbgPrint() const;
	public:
		__forceinline const Node& getNode(NodeId nodeId) const;
		__forceinline Node& accessNode(NodeId nodeId);
		__forceinline const NodeStorage* getNodes() const;
		__forceinline NodeStorage* accessNodes();
		__forceinline PlanesCollection* accessPlanesCollection();
		__forceinline const PlanesCollection* getPlanesCollection() const;
		__forceinline bool isValid() const;
		__forceinline bool isEmpty() const;
		__forceinline bool isInternal(NodeId nodeId) const;
		__forceinline NodeId createInsideNode(NodeId parentId);
		__forceinline NodeId createOutsideNode(NodeId parentId);
		__forceinline NodeId createUnknownNode(NodeId parentId);
		__forceinline const NodeId getRootNodeId() const;
		__forceinline NodeTypes getNodeLabel(NodeId nodeId) const;
		__forceinline NodeId createNode(PlaneId splitPlaneId, NodeId leftChild, NodeId rightChild);
		__forceinline void setRootNode(NodeId rootNodeId);
		__forceinline bool canCollapse(NodeId nodeId) const;
	protected:
		int pickSplittingPlane(	const hkcdPlanarGeometry& polySoup, hkPseudoRandomGenerator& rng,
								const PlaneId* __restrict planeIds, int numPlaneIds,
								const PolygonId* __restrict polygonIds, int numPolygonIds);
		void classifyPolygons(	hkcdPlanarGeometry& polySoup, NodeId nodeId,
								const hkArray<PolygonId>& polygonsIn,
								hkArray<PolygonId>& insidePieces, hkArray<PolygonId>& boundaryPieces, hkArray<PolygonId>& outsidePieces, ArrayMgr& arrayMgr) const;
	protected:
		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const PlanesCollection> m_planes;
		NodeId m_rootNodeId;
};
class  hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
{
	public:
		 __forceinline void* __cdecl operator new(hk_size_t nbytes) { ; hkReferencedObject* b = static_cast<hkReferencedObject*>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)));; ; return b; } __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { hkReferencedObject* b = static_cast<hkReferencedObject*>(p); ; hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags()); } __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; } __forceinline void* __cdecl operator new[](hk_size_t, void* p){ __debugbreak();; return p; } __forceinline void __cdecl operator delete(void*, void*) { } __forceinline void __cdecl operator delete[](void*, void*) { __debugbreak();; }  class MustEndWithSemiColon;
		struct CellIdDiscriminant {}; typedef hkHandle<hkUint32, INVALID_BLOCK_ADDR, CellIdDiscriminant> CellId;
		typedef hkcdPlanarGeometryPrimitives::PlaneId			PlaneId;
		typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
	public:
		enum Labels
		{
			CELL_UNKNOWN		= 0,
			CELL_EMPTY			= 1,
			CELL_SOLID			= 2,
		};
		enum
		{
			CELL_EMPTY_BIT		= 0,
			CELL_SOLID_BIT		= 1,
			CELL_LEAF_BIT		= 2,
			CELL_VISITED_BIT	= 3,
			CELL_EMPTY_MASK		= (1 << CELL_EMPTY_BIT),
			CELL_SOLID_MASK		= (1 << CELL_SOLID_BIT),
			CELL_LEAF_MASK		= (1 << CELL_LEAF_BIT),
			CELL_VISITED_MASK	= (1 << CELL_VISITED_BIT),
		};
	public:
		struct Cell
		{
			friend class hkcdConvexCellsCollection;
			enum
			{
				USER_DATA_OFFSET		= 0,
				FLAGS_OFFSET			= 1,
				BOUNDARY_POLY_OFFSET	= 2,
			};
		public:
			__forceinline bool isLeaf() const;
			__forceinline PolygonId getBoundaryPolygonId(int i) const;
			__forceinline void setBoundaryPolygonId(int i, PolygonId pid);
			__forceinline Labels getLabel() const;
			__forceinline void setLabel(Labels l);
			__forceinline int isEmpty() const;
			__forceinline int isSolid() const;
			__forceinline int isUnknown() const;
			__forceinline int isVisited() const;
			__forceinline void setEmpty();
			__forceinline void setSolid();
			__forceinline void setVisited(bool visited);
			__forceinline void setLeaf(bool leaf);
			__forceinline hkUint32 getUserData() const;
			__forceinline void setUserData(hkUint32 data);
		protected:
			hkUint32 m_userData;
			hkUint32 m_flags;
		};
	public:
		hkcdConvexCellsCollection()
		{
			clear();
		}
		__forceinline const Cell& getCell(CellId cellId) const;
		__forceinline Cell& accessCell(CellId cellId);
		__forceinline int getNumBoundaryPolygons(CellId cellId) const;
		__forceinline CellId allocCell(int numBoundaryPolys);
		__forceinline void freeCell(CellId cellId);
	public:
		__forceinline CellId getFirstCellId() const;
		__forceinline CellId getLastCellId() const;
		__forceinline CellId getNextCellId(CellId polyId) const;
		__forceinline CellId getPrevCellId(CellId polyId) const;
};
template <class CellType, class CellIdType, class CellStorage>
class hkcdConvexCellsTree : public hkcdPlanarEntity
{
	public:
		 __forceinline void* __cdecl operator new(hk_size_t nbytes) { ; hkReferencedObject* b = (hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)));; ; return b; } __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { hkReferencedObject* b = p; ; hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags()); } __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; } __forceinline void* __cdecl operator new[](hk_size_t, void* p){ __debugbreak();; return p; } __forceinline void __cdecl operator delete(void*, void*) { } __forceinline void __cdecl operator delete[](void*, void*) { __debugbreak();; }  class MustEndWithSemiColon;
	public:
		typedef CellType					Cell;
		typedef CellIdType					CellId;
		typedef hkcdPlanarSolid::NodeId		NodeId;
		typedef hkcdPlanarSolid::Node		Node;
		typedef PlanesCollection::Bounds	Bounds;
	public:
		hkcdConvexCellsTree(hkcdPlanarGeometry* geom);
		hkcdConvexCellsTree(CellStorage* cells, hkcdPlanarGeometry* geom);
		hkcdConvexCellsTree(const hkcdConvexCellsTree& other);
	public:
		__forceinline const CellStorage* getCells() const;
		__forceinline CellStorage* accessCells();
		__forceinline const hkcdPlanarGeometry* getGeometry() const;
		__forceinline hkcdPlanarGeometry* accessGeometry();
	protected:
 		hkRefPtr<CellStorage> m_cells;
 		hkRefPtr<hkcdPlanarGeometry> m_mesh;
};
template <class CT, class IDT, class CS>
__forceinline const CS* hkcdConvexCellsTree<CT, IDT, CS>::getCells() const					{	return m_cells;	}
template <class CT, class IDT, class CS>
__forceinline CS* hkcdConvexCellsTree<CT, IDT, CS>::accessCells()								{	return m_cells;	}
template <class CT, class IDT, class CS>
__forceinline const hkcdPlanarGeometry* hkcdConvexCellsTree<CT, IDT, CS>::getGeometry() const	{	return m_mesh;	}
template <class CT, class IDT, class CS>
__forceinline hkcdPlanarGeometry* hkcdConvexCellsTree<CT, IDT, CS>::accessGeometry()			{	return m_mesh;	}
class hkcdConvexCellsTree3D : public hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkcdConvexCellsCollection::CellId, hkcdConvexCellsCollection>
{
	public:
		 __forceinline void* __cdecl operator new(hk_size_t nbytes) { ; hkReferencedObject* b = static_cast<hkReferencedObject*>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)));; ; return b; } __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { hkReferencedObject* b = static_cast<hkReferencedObject*>(p); ; hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags()); } __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; } __forceinline void* __cdecl operator new[](hk_size_t, void* p){ __debugbreak();; return p; } __forceinline void __cdecl operator delete(void*, void*) { } __forceinline void __cdecl operator delete[](void*, void*) { __debugbreak();; }  class MustEndWithSemiColon;
		typedef hkcdConvexCellsCollection::Labels		CellLabel;
	public:
		enum PolygonSurfaceType
		{
			POLY_SURFACE_OPEN			= 0,
			POLY_SURFACE_DIRECT			= 0x01,
			POLY_SURFACE_INDIRECT		= 0x02,
			POLY_SURFACE_WATERTIGHT		= POLY_SURFACE_DIRECT | POLY_SURFACE_INDIRECT,
			POLY_SURFACE_INVALID		= 0x04,
			POLY_VISITED_FLAG			= 0x10,
		};
	public:
		hkcdConvexCellsTree3D(hkcdPlanarGeometry* geom, bool withConnectivity = false);
		hkcdConvexCellsTree3D(hkcdConvexCellsCollection* cells, hkcdPlanarGeometry* geom, const hkcdConvexCellsTree3D& other);
		hkcdConvexCellsTree3D(hkcdConvexCellsCollection* cells, hkcdPlanarGeometry* geom, bool withConnectivity);
		hkcdConvexCellsTree3D(const hkcdConvexCellsTree3D& other);
		virtual ~hkcdConvexCellsTree3D();
	public:
		void buildFromSolid(hkcdPlanarSolid* planes);
		void splitCell(hkcdPlanarSolid* solid, CellId cellId, PlaneId splitPlaneId, CellId& insideCellIdOut, CellId& outsideCellIdOut);
		CellId createBoundaryCell();
		void collectLeafCells(hkArray<CellId>& cellIdsOut) const;
		void collectSolidCells(hkArray<CellId>& cellIdsOut) const;
		void extractCellGeometry(CellId cellId, hkGeometry& cellGeomOut) const;
		void debugPrint() const;
		void computeCellVertices(CellId cellId, hkArray<hkVector4>& verticesPos, bool useFastConversion = false) const;
		void removeCellsOfType(CellLabel cellLabel);
		hkcdPlanarSolid* buildSolidFromSubsetOfCells(const hkArray<CellId>& cellIdsIn);
		void extractBoundaryPolygonsFromCellIds(const hkArray<CellId>& cellIdsIn, hkcdPlanarGeometry& geomOut, hkArray<PolygonId>& boundaryPolygonIdsOut);
		void getUniquePolygonIdsFromCellIds(const hkArray<CellId>& cellIdsIn, hkArray<PolygonId>& polygonIdsOut);
		void computeSolidRegionIslands(hkArray< hkArray<CellId> >& islands);
		void relabelCellsFromSolid(const hkcdPlanarSolid* solid);
		void reassignSolidGeomLabels(const hkcdPlanarGeometry& originalGeom, hkcdPlanarSolid* solid, const hkArray<PolygonId>& originalBoundaryPolygonIds, hkcdPlanarEntityDebugger* debugger = 0);
		void collectUsedPlaneIds(hkBitField& usedPlaneIdsOut, bool resetBitField) const;
		__forceinline void enableConnectivityCollection(bool doEnable);
		__forceinline bool hasManifoldCells() const;
		__forceinline const Cell& getCell(CellId cellId) const;
		__forceinline Cell& accessCell(CellId cellId);
		__forceinline int getNumBoundaryPlanes(CellId cellId) const;
		__forceinline void createSplittingPolygon(PlaneId splitPlaneId, PlaneId* boundsOut) const;
	protected:
		__forceinline PolygonId addClosingCap(const PlaneId* cellPlaneIds, int numPlanes, PlaneId splitPlaneId);
		__forceinline bool canGoFromCellThroughPoly(CellId fromCellId, PolygonId throughPolygonId, bool fromOutside);
		void inferCellsLabels(hkcdPlanarEntityDebugger* debugger = 0);
		void markBoundaryCells(const hkcdPlanarGeometry& originalGeom, const hkArray<PolygonId>& originalBoundaryPolygonIds, hkcdPlanarEntityDebugger* debugger = 0);
		void updateConnectivity(hkcdPlanarSolid* solid, CellId cellId, PolygonId splitPolygonId, PolygonId insidePolyId, PolygonId outsidePolyId, PlaneId splitPlaneId);
		CellId findOutputCell();
	protected:
		PolygonId m_boundingPolys[PlanesCollection::NUM_BOUNDS];
		bool m_buildCellConnectivity;
};
__forceinline void hkcdConvexCellsTree3D::createSplittingPolygon(PlaneId splitPlaneId, PlaneId* boundsOut) const
{
	const PlanesCollection* planesCol = m_mesh->getPlanesCollection();
	Plane splitPlane;	planesCol->getPlane(splitPlaneId, splitPlane);
	hkInt64Vector4 iNrm;			splitPlane.getExactNormal(iNrm);
	hkInt64Vector4 absN;			absN.setAbs(iNrm);
	const int maxIdx				= absN.getIndexOfMaxComponent<3>();
	const hkVector4fComparison cmpN	= iNrm.lessZero();
	const Bounds boundsTemplate		= (Bounds)(((cmpN.getMask() >> maxIdx) & 1) | (maxIdx << 1));
	const Polygon& polyTemplate	= m_mesh->getPolygon(m_boundingPolys[boundsTemplate]);
	boundsOut[0] = polyTemplate.getBoundaryPlaneId(0);
	boundsOut[1] = polyTemplate.getBoundaryPlaneId(1);
	boundsOut[2] = polyTemplate.getBoundaryPlaneId(2);
	boundsOut[3] = polyTemplate.getBoundaryPlaneId(3);
}
__forceinline hkcdConvexCellsTree3D::PolygonId hkcdConvexCellsTree3D::addClosingCap(const PlaneId* clippingPlanes, int numPlanes, PlaneId splitPlaneId)
{
	const hkUint32 maxNumBounds	= 4 + numPlanes;
	hkInplaceArray<PlaneId, 1024, HkHeapAlloc> boundsBuffer;
	boundsBuffer.setSize(maxNumBounds << 1);
	PlaneId* inputBounds	= &boundsBuffer[0];
	PlaneId* clippedBounds	= &boundsBuffer[maxNumBounds];
	createSplittingPolygon(splitPlaneId, inputBounds);
	const hkUint32 numBounds	= m_mesh->clipPolygon(splitPlaneId, inputBounds, clippedBounds, 4, clippingPlanes, numPlanes);
	const PolygonId splitPolyId = m_mesh->addPolygon(splitPlaneId, 0, numBounds);
	Polygon& poly				= m_mesh->accessPolygon(splitPolyId);
	for (int k = numBounds - 1; k >= 0; k--)
	{
		poly.setBoundaryPlaneId(k, clippedBounds[k]);
	}
	m_mesh->computePolygonApproxVertices(splitPolyId);
	return splitPolyId;
}
struct hkcdConvexCellsTree3D_Accessor : hkcdConvexCellsTree3D {
    static hkcdPlanarGeometryPolygonCollection::PolygonId (hkcdConvexCellsTree3D::* g_fn)(
        const hkcdPlanarGeometryPrimitives::PlaneId*, int, hkcdPlanarGeometryPrimitives::PlaneId);
};
hkcdPlanarGeometryPolygonCollection::PolygonId (hkcdConvexCellsTree3D::* hkcdConvexCellsTree3D_Accessor::g_fn)(
    const hkcdPlanarGeometryPrimitives::PlaneId*, int, hkcdPlanarGeometryPrimitives::PlaneId) = &hkcdConvexCellsTree3D_Accessor::addClosingCap;
