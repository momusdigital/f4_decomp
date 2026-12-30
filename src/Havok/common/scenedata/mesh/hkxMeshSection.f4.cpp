// Functions of Havok/common/scenedata/mesh/hkxMeshSection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkxVertexBuffer.h"
#include "types/hkxIndexBuffer.h"
#include "types/hkxVertexAnimation.h"

// @f4 0x141a9a4c0  Havok/common/scenedata/mesh/hkxMeshSection.cpp:15
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkxMeshSection_ctor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;




// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    void clear() { m_size = 0; }
    // src: PC_PDB_2019 (bound name)
    void _append(hkMemoryAllocator& alloc, const T* a, int numElems);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    HK_FORCE_INLINE ~hkArray() { releaseMemory(); }
    HK_FORCE_INLINE void releaseMemory()
    {
        this->clear();
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * (int)sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
    HK_FORCE_INLINE void append(const T* a, int numElems) { this->_append(Allocator::get(), a, numElems); }
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (this->m_size == this->getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), &this->m_data, sizeof(T));
        new (this->m_data + this->m_size) T(t);
        this->m_size++;
    }
    // Resizes the array: destroys the elements past n, default-constructs the new ones.  src: reasoned
    HK_FORCE_INLINE void setSize(int n)
    {
        if (this->getCapacity() < n) {
            int capacity = 2 * this->getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &this->m_data, n < capacity ? capacity : n, sizeof(T));
        }
        destruct(this->m_data + n, this->m_size - n);
        construct(this->m_data + this->m_size, n - this->m_size);
        this->m_size = n;
    }
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    static HK_FORCE_INLINE void construct(T* p, int n)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T();
    }
};

class hkxMaterial : public hkReferencedObject {
};
// Which skeleton bones a mesh section's bone matrices stand for.  src: modding community (Havok headers)
struct hkMeshBoneIndexMapping {
    hkArray<short, hkContainerHeapAllocator> m_mapping;
};

// One section of an exported mesh.  src: PC_PDB_2019 (class name)
class hkxMeshSection : public hkReferencedObject {
public:
    // src: PC_PDB_2019 0x141a9a4c0
    hkxMeshSection(const hkxMeshSection& other);

    hkRefPtr<hkxVertexBuffer> m_vertexBuffer;                                            // +10
    hkArray<hkRefPtr<hkxIndexBuffer>, hkContainerHeapAllocator> m_indexBuffers;          // +18
    hkRefPtr<hkxMaterial> m_material;                                                    // +28
    hkArray<hkRefVariant, hkContainerHeapAllocator> m_userChannels;                     // +30
    hkArray<hkRefPtr<hkxVertexAnimation>, hkContainerHeapAllocator> m_vertexAnimations;  // +40
    hkArray<float, hkContainerHeapAllocator> m_linearKeyFrameHints;                      // +50
    hkArray<hkMeshBoneIndexMapping, hkContainerHeapAllocator> m_boneMatrixMap;           // +60
};

// Copies the section; it shares the buffers, material and user channels.  src: PC_PDB_2019 0x141a9a4c0
hkxMeshSection::hkxMeshSection(const hkxMeshSection& other) : hkReferencedObject(other)
{
    for (int i = 0; i < other.m_indexBuffers.getSize(); i++)
        m_indexBuffers.pushBack(other.m_indexBuffers[i]);
    for (int i = 0; i < other.m_userChannels.getSize(); i++)
        m_userChannels.pushBack(other.m_userChannels[i]);
    m_material = other.m_material;
    m_vertexBuffer = other.m_vertexBuffer;
    m_boneMatrixMap.setSize(other.m_boneMatrixMap.getSize());
    for (int i = 0; i < other.m_boneMatrixMap.getSize(); i++) {
        const hkArray<short, hkContainerHeapAllocator>& src = other.m_boneMatrixMap[i].m_mapping;
        hkArray<short, hkContainerHeapAllocator>& mapping = m_boneMatrixMap[i].m_mapping;
        mapping.clear();
        mapping.append(src.m_data, src.getSize());
    }
}
}   // namespace ns_hkxMeshSection_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141a9ab20  Havok/common/scenedata/mesh/hkxMeshSection.cpp:96
namespace ns_hkxMeshSection_appendGeometry {
struct hkGeometry : hkReferencedObject {
  struct Triangle {
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
    int m_a, m_b, m_c, m_material;
  };
  hkArray<hkVector4f> m_vertices;
  hkArray<Triangle> m_triangles;
};
extern int hkError_messageWarning(int, const char *, const char *, int);
class hkxIndexBuffer : public hkReferencedObject {
public:
  signed char m_indexType;
  hkArray<unsigned short> m_indices16;
  hkArray<unsigned> m_indices32;
};
class hkxMeshSection : public hkReferencedObject {
  hkReferencedObject *m_vertexBuffer;
  hkArray<hkRefPtr<hkxIndexBuffer>> m_indexBuffers;

public:
  void collectVertexPositions(hkArray<hkVector4f> &) const;
  void appendGeometry(hkGeometry &, int);
};

// src: PC_PDB_2019 0x141a9ab20
void hkxMeshSection::appendGeometry(hkGeometry &geometryInOut,
                                    int materialIndex) {
  collectVertexPositions(geometryInOut.m_vertices);
  for (int i = 0; i < m_indexBuffers.getSize(); ++i) {
    const hkxIndexBuffer *buf = m_indexBuffers[i];
    const int count = buf->m_indices16.getSize() | buf->m_indices32.getSize();
    const bool shortIndices = buf->m_indices16.getSize() > 0;
    for (int j = 0; j < count;) {
      hkGeometry::Triangle tri;
      switch (buf->m_indexType) {
      case 1:
        if (shortIndices) {
          tri.m_a = buf->m_indices16[j];
          tri.m_b = buf->m_indices16[j + 1];
          tri.m_c = buf->m_indices16[j + 2];
        } else {
          tri.m_a = buf->m_indices32[j];
          tri.m_b = buf->m_indices32[j + 1];
          tri.m_c = buf->m_indices32[j + 2];
        }
        j += 3;
        break;
      case 2:
        if (j < 2) {
          ++j;
          continue;
        }
        if (j == 2) {
          if (shortIndices) {
            tri.m_a = buf->m_indices16[0];
            tri.m_b = buf->m_indices16[1];
            tri.m_c = buf->m_indices16[2];
          } else {
            tri.m_a = buf->m_indices32[0];
            tri.m_b = buf->m_indices32[1];
            tri.m_c = buf->m_indices32[2];
          }
          j = 3;
        } else {
          const hkGeometry::Triangle &last = geometryInOut.m_triangles.back();
          tri.m_a = last.m_c;
          tri.m_b = last.m_b;
          tri.m_c = shortIndices ? buf->m_indices16[j] : buf->m_indices32[j];
          ++j;
        }
        break;
      default: {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Unsupported index buffer type - Ignoring";
        hkError_messageWarning(0xabbaa883, assertBuf, "Mesh\\hkxMeshSection.cpp", 155);
        goto nextBuffer;
      }
      }
      tri.m_material = materialIndex;
      geometryInOut.m_triangles.pushBack(tri);
    }
  nextBuffer:;
  }
}
}   // namespace ns_hkxMeshSection_appendGeometry
