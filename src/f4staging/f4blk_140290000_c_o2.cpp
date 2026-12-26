// src/f4staging/f4blk_140290000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x14029c1f0
namespace f4m_14029c1f0 {
class NiPoint4
{
public:
    struct NiPoint4Struct
    {
        float x;
        float y;
        float z;
        float w;
    };

    void Set(float fX, float fY, float fZ, float fW) throw() { v.x = fX; v.y = fY; v.z = fZ; v.w = fW; }
    NiPoint4& operator=(const NiPoint4& pt) throw() { Set(pt.v.x, pt.v.y, pt.v.z, pt.v.w); return *this; }

    union
    {
        NiPoint4Struct v;
        float m_pt[4];
    };
};

class NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& mat) throw()
    {
        for (int i = 0; i < 3; i++)
            m_pEntry[i] = mat.m_pEntry[i];
        return *this;
    }

    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiAVObject : public NiRefObject
{
public:
    unsigned char pad10[0x70 - 0x10];
    NiTransform m_kWorld;
};

class NiNode : public NiAVObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const throw() { return m_pObject; }

    T* m_pObject;
};

class TESModel
{
public:
    void* pVTable;
    BSFixedString cModel;
    unsigned char pad10[0x20];
};

class TESRace
{
public:
    unsigned char pad00[0xc0];
    TESModel pSkeletonModel[2];
};

enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

namespace BSResource
{
    enum ErrorCode
    {
        EC_NONE = 0
    };
}

namespace BSModelDB
{
namespace DBTraits
{
    struct ArgsType
    {
        ArgsType() throw() : pData(0), bFlag0(false), bFlag1(false), bFlag2(false), bFlag3(false), bFlag4(false), bFlag5(true) {}

        void* pData;
        unsigned char bFlag0 : 1;
        unsigned char bFlag1 : 1;
        unsigned char bFlag2 : 1;
        unsigned char bFlag3 : 1;
        unsigned char bFlag4 : 1;
        unsigned char bFlag5 : 1;
    };
}
}

namespace BSModelDB
{
    BSResource::ErrorCode Demand(const char* apPath, NiPointer<NiNode>& arspNode, const DBTraits::ArgsType& arArgs) throw();
}

struct UpdateRequest
{
    UpdateRequest() throw() : fTime(0.0f), pData0(0), pData1(0), uiFlags(0) {}

    float fTime;
    void* pData0;
    void* pData1;
    unsigned int uiFlags;
};

void ProcessForwardableRequest(void* apObject, void* apRequest) throw();

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTryCore, bool abDFS) throw();
};

namespace BSDismember
{
    // src: PC_PDB_2019 0x14029c1f0
    bool GetReferencePoseForBone(TESRace* apRace, BSFixedString const& arBoneName, NiTransform& arReferencePose, SEX aeGender) throw()
    {
        bool bFound = false;
        if (apRace)
        {
            TESModel* pModel = &apRace->pSkeletonModel[aeGender];
            if (!pModel->cModel.QLength())
                pModel = &apRace->pSkeletonModel[SEX_MALE];

            NiPointer<NiNode> spNode;
            BSModelDB::DBTraits::ArgsType argstype;
            BSModelDB::Demand(pModel->cModel.QString(), spNode, argstype);

            UpdateRequest request;
            ProcessForwardableRequest(spNode, &request);

            bool update = true;
            NiAVObject* spskeleton = BSUtilities::GetObjectByName(spNode, arBoneName, update, update);
            if (spskeleton)
            {
                bFound = true;
                arReferencePose = spskeleton->m_kWorld;
            }
        }
        return bFound;
    }
}
}   // namespace f4m_14029c1f0

// @f4 0x14029c3d0
namespace f4m_14029c3d0 {
extern const __m128 DAT_142c49380;
extern const __m128 DAT_142c49390;

struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};

struct PackedRotation {
  __m128 row[3];
  __m128 rotate(__m128 v) const {
    PackedRotation weighted;
    weighted.row[0] = _mm_mul_ps(row[0], _mm_shuffle_ps(v, v, 0));
    weighted.row[1] = _mm_mul_ps(row[1], _mm_shuffle_ps(v, v, 0x55));
    weighted.row[2] = _mm_mul_ps(row[2], _mm_shuffle_ps(v, v, 0xaa));
    __m128 sum = _mm_add_ps(weighted.row[1], weighted.row[0]);
    return _mm_add_ps(sum, weighted.row[2]);
  }
};

struct AffineMatrix {
  PackedRotation rotation;
  __m128 origin;
  __m128 vector() const { return origin; }
  void setVector(__m128 v) { origin = v; }
};

struct NiMatrix3 {
  struct Row {
    float cells[4];
    Row &operator=(const Row &rhs) {
      cells[0] = rhs.cells[0];
      cells[1] = rhs.cells[1];
      cells[2] = rhs.cells[2];
      cells[3] = rhs.cells[3];
      return *this;
    }
    operator __m128() const { return _mm_load_ps(cells); }
    Row &operator=(__m128 v) {
      _mm_store_ps(cells, v);
      return *this;
    }
  };
  __declspec(align(16)) Row row[3];
};
// The translation and uniform scale occupy one aligned four-float row.
struct NiTransform {
  NiMatrix3 rotation;
  union {
    float packed[4];
    struct {
      NiPoint3 translation;
      float scale;
    };
  };

  __m128 vector() const { return _mm_load_ps(packed); }
  void setVector(__m128 v) { _mm_store_ps(packed, v); }

  NiTransform() : scale(1.0f) {}

  explicit NiTransform(const AffineMatrix &m) : scale(1.0f) { store(m); }

  NiTransform &operator=(const NiTransform &src) {
    store(src.load());
    return *this;
  }
  AffineMatrix load() const {
    AffineMatrix value;
    value.setVector(vector());
    value.rotation.row[2] = static_cast<__m128>(rotation.row[2]);
    value.rotation.row[0] = static_cast<__m128>(rotation.row[0]);
    value.rotation.row[1] = static_cast<__m128>(rotation.row[1]);
    return value;
  }
  void store(const AffineMatrix &value) {
    rotation.row[0] = value.rotation.row[0];
    rotation.row[1] = value.rotation.row[1];
    rotation.row[2] = value.rotation.row[2];
    setVector(value.vector());
  }
};

struct TransformKey {
  const char *text;
};
struct SourceRecord {
  void *recordHeader[2];
  TransformKey name;
};
struct TransformEntry {
  void *entryData[2];
  NiTransform transform;
};
struct TransformList {
  void *listHeader[2];
  TransformEntry *entries;
};
struct TransformTarget {
  unsigned char state[0x40];
  TransformList *list;
  unsigned char geometry[0x18];
  NiTransform transform;
};
struct TransformLookup;
extern bool FUN_14029c1f0(TransformLookup *, const TransformKey &,
                          NiTransform &, unsigned int);
struct TransformSearch {
  TransformLookup *const &lookup;
  const unsigned int &key;
  TransformTarget *const &target;
  unsigned int &index;
};
int FUN_14029c3d0(const TransformSearch &search, SourceRecord *const &record) {
  NiTransform found;
  if (record && FUN_14029c1f0(search.lookup, record->name, found, search.key)) {
    TransformTarget *target = search.target;
    const NiTransform &rhs = target->list->entries[search.index].transform;
    AffineMatrix product;
    const AffineMatrix right = rhs.load();
    const AffineMatrix left = found.load();
    const PackedRotation &basis = left.rotation;
    product.rotation.row[0] = basis.rotate(right.rotation.row[0]);
    product.rotation.row[1] = basis.rotate(right.rotation.row[1]);
    product.rotation.row[2] = basis.rotate(right.rotation.row[2]);
    const __m128 offset = right.vector();
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0), basis.row[0]);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0xaa), basis.row[2]);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0x55), basis.row[1]);
    __m128 rotated = _mm_add_ps(_mm_add_ps(y, x), z);
    __m128 factor = _mm_shuffle_ps(left.vector(), left.vector(), 0xff);
    __m128 translation = _mm_and_ps(left.vector(), DAT_142c49380);
    __m128 w = _mm_and_ps(right.vector(), DAT_142c49390);
    __m128 xyz = _mm_and_ps(rotated, DAT_142c49380);
    __m128 composed = _mm_or_ps(w, xyz);
    product.setVector(_mm_add_ps(_mm_mul_ps(composed, factor), translation));
    NiTransform result;
    result = NiTransform(product);
    target->transform.rotation = result.rotation;
    target->transform.translation = result.translation;
    target->transform.scale = result.scale;
    return 0;
  }
  ++search.index;
  return 1;
}
}   // namespace f4m_14029c3d0

// @f4 0x14029c6b0
namespace f4m_14029c6b0 {
extern const __m128 DAT_142c49380;
extern const __m128 DAT_142c49390;

struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};

struct PackedRotation {
  __m128 row[3];
  __m128 rotate(__m128 v) const {
    PackedRotation weighted;
    weighted.row[0] = _mm_mul_ps(row[0], _mm_shuffle_ps(v, v, 0));
    weighted.row[1] = _mm_mul_ps(row[1], _mm_shuffle_ps(v, v, 0x55));
    weighted.row[2] = _mm_mul_ps(row[2], _mm_shuffle_ps(v, v, 0xaa));
    __m128 sum = _mm_add_ps(weighted.row[1], weighted.row[0]);
    return _mm_add_ps(sum, weighted.row[2]);
  }
};

struct AffineMatrix {
  PackedRotation rotation;
  __m128 origin;
  __m128 vector() const { return origin; }
  void setVector(__m128 v) { origin = v; }
};

struct NiMatrix3 {
  struct Row {
    float cells[4];
    Row &operator=(const Row &rhs) {
      cells[0] = rhs.cells[0];
      cells[1] = rhs.cells[1];
      cells[2] = rhs.cells[2];
      cells[3] = rhs.cells[3];
      return *this;
    }
    operator __m128() const { return _mm_load_ps(cells); }
    Row &operator=(__m128 v) {
      _mm_store_ps(cells, v);
      return *this;
    }
  };
  __declspec(align(16)) Row row[3];
};
// The translation and uniform scale occupy one aligned four-float row.
struct NiTransform {
  NiMatrix3 rotation;
  union {
    float packed[4];
    struct {
      NiPoint3 translation;
      float scale;
    };
  };

  __m128 vector() const { return _mm_load_ps(packed); }
  void setVector(__m128 v) { _mm_store_ps(packed, v); }

  NiTransform() : scale(1.0f) {}

  explicit NiTransform(const AffineMatrix &m) : scale(1.0f) { store(m); }

  NiTransform &operator=(const NiTransform &src) {
    store(src.load());
    return *this;
  }
  AffineMatrix load() const {
    AffineMatrix value;
    value.setVector(vector());
    value.rotation.row[2] = static_cast<__m128>(rotation.row[2]);
    value.rotation.row[0] = static_cast<__m128>(rotation.row[0]);
    value.rotation.row[1] = static_cast<__m128>(rotation.row[1]);
    return value;
  }
  void store(const AffineMatrix &value) {
    rotation.row[0] = value.rotation.row[0];
    rotation.row[1] = value.rotation.row[1];
    rotation.row[2] = value.rotation.row[2];
    setVector(value.vector());
  }
};

struct TransformKey {
  const char *text;
};
struct SourceRecord {
  void *recordHeader[2];
  TransformKey name;
};
struct TransformEntry {
  void *entryData[2];
  NiTransform transform;
};
struct TransformList {
  void *listHeader[2];
  TransformEntry *entries;
};
struct TransformTarget {
  unsigned char state[0x40];
  TransformList *list;
  unsigned char geometry[0x18];
  NiTransform transform;
};
struct TransformLookup;
extern bool FUN_140299250(TransformLookup *, const TransformKey &,
                          NiTransform &);
struct TransformSearch {
  TransformLookup *const &lookup;
  TransformTarget *const &target;
  unsigned int &index;
};
int FUN_14029c6b0(const TransformSearch &search, SourceRecord *const &record) {
  NiTransform found;
  if (record && FUN_140299250(search.lookup, record->name, found)) {
    TransformTarget *target = search.target;
    const NiTransform &rhs = target->list->entries[search.index].transform;
    AffineMatrix product;
    const AffineMatrix right = rhs.load();
    const AffineMatrix left = found.load();
    const PackedRotation &basis = left.rotation;
    product.rotation.row[0] = basis.rotate(right.rotation.row[0]);
    product.rotation.row[1] = basis.rotate(right.rotation.row[1]);
    product.rotation.row[2] = basis.rotate(right.rotation.row[2]);
    const __m128 offset = right.vector();
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0), basis.row[0]);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0xaa), basis.row[2]);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0x55), basis.row[1]);
    __m128 rotated = _mm_add_ps(_mm_add_ps(y, x), z);
    __m128 factor = _mm_shuffle_ps(left.vector(), left.vector(), 0xff);
    __m128 translation = _mm_and_ps(left.vector(), DAT_142c49380);
    __m128 w = _mm_and_ps(right.vector(), DAT_142c49390);
    __m128 xyz = _mm_and_ps(rotated, DAT_142c49380);
    __m128 composed = _mm_or_ps(w, xyz);
    product.setVector(_mm_add_ps(_mm_mul_ps(composed, factor), translation));
    NiTransform result;
    result = NiTransform(product);
    target->transform.rotation = result.rotation;
    target->transform.translation = result.translation;
    target->transform.scale = result.scale;
    return 0;
  }
  ++search.index;
  return 1;
}
}   // namespace f4m_14029c6b0

// @f4 0x14029c980
namespace f4m_14029c980 {
struct Target
{
	void FUN_1402994a0();
};

// src: reasoned - functor: runs FUN_1402994a0 on the captured object; always returns 0.
struct DeferredCall
{
	uint32_t FUN_14029c980();

	Target** target;  // 00
};

uint32_t DeferredCall::FUN_14029c980()
{
	(*target)->FUN_1402994a0();
	return 0;
}
}   // namespace f4m_14029c980
