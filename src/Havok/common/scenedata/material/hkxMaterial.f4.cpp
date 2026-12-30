// Functions of Havok/common/scenedata/material/hkxMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include "havok_base.h"
#include "types/hkxAttributeHolder.h"

// @f4 0x141ab5ae0  Havok/common/scenedata/material/hkxMaterial.cpp:13
namespace ns_hkxMaterial_dtor {

extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};




template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};


class hkxMaterial : public hkxAttributeHolder {
public:
    struct TextureStage {
        hkRefPtr<hkReferencedObject> m_texture;
        uint64_t unk08;
    };

    virtual ~hkxMaterial();

    hkStringPtr m_name;
    hkObjArray<TextureStage> m_stages;
    uint8_t unk38[0x48];
    hkObjArray<hkRefPtr<hkReferencedObject> > m_subMaterials;
    hkRefPtr<hkReferencedObject> m_extraData;
    uint8_t unk98[0x30];
    hkPodArray<uint64_t> m_properties;
};

// src: PC_PDB_2019 0x141ab5ae0
hkxMaterial::~hkxMaterial() {
}
}   // namespace ns_hkxMaterial_dtor

// @f4 0x141ab5d20  Havok/common/scenedata/material/hkxMaterial.cpp:30
class hkxMaterial {
public:
  enum TextureType { Unknown };
  struct TextureStage {
    hkRefVariant m_texture;
    hkEnum<TextureType, int> m_usageHint;
    int m_tcoordChannel;
    bool operator<(const TextureStage &other) const {
      return m_usageHint < other.m_usageHint ||
             (m_usageHint == other.m_usageHint &&
              m_tcoordChannel < other.m_tcoordChannel);
    }
  };
  char materialHeader[40];
  hkArray<TextureStage> m_stages;
  void sortTextureStageOrder();
};

// src: PC_PDB_2019 0x141ab5d20
void hkxMaterial::sortTextureStageOrder() {
  TextureStage *stages = m_stages.begin();
  int count = m_stages.getSize();
  for (int i = 0; i < count; ++i) {
    TextureStage value = stages[i];
    int j = i;
    while (j > 0 && value < stages[j - 1]) {
      stages[j] = stages[j - 1];
      --j;
    }
    stages[j] = value;
  }
}

// @f4 0x141ab6390  Havok/common/base/algorithm/sort/hkSort.inl:76
namespace ns_hkAlgorithm_insertionSort_hkxMaterial_TextureStage_texStageLessFn {
class hkxMaterial {
public:
  enum TextureType { Unknown };
  struct TextureStage {
    hkRefVariant m_texture;
    hkEnum<TextureType, int> m_usageHint;
    int m_tcoordChannel;
    bool operator<(const TextureStage &other) const {
      return m_usageHint < other.m_usageHint ||
             (m_usageHint == other.m_usageHint &&
              m_tcoordChannel < other.m_tcoordChannel);
    }
  };
};
class _texStageLessFn {
public:
  bool operator()(const hkxMaterial::TextureStage &a, const hkxMaterial::TextureStage &b) const {
    return a < b;
  }
};
namespace hkAlgorithm {
template<class T, class Less>
// src: PC_PDB_2019 0x141ab6390
void insertionSort(T *pArr, int size, Less cmpLess) {
  for (int i = 0; i < size; ++i) {
    T key = pArr[i];
    int j = i;
    while (j > 0 && cmpLess(key, pArr[j - 1])) {
      pArr[j] = pArr[j - 1];
      --j;
    }
    pArr[j] = key;
  }
}
template void insertionSort(hkxMaterial::TextureStage *, int, _texStageLessFn);
}
}   // namespace ns_hkAlgorithm_insertionSort_hkxMaterial_TextureStage_texStageLessFn
