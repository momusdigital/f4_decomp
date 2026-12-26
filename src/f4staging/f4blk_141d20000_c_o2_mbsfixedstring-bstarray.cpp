// src/f4staging/f4blk_141d20000_c_o2_mbsfixedstring-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include <emmintrin.h>
#include <utility>

// @f4 0x141d2c430
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141d2c430 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
class BSTObjectArenaScrapAllocBase {
  public:
    void *pScrapHeap;
    BSTObjectArenaScrapAllocBase() throw();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};
template <class T, class Allocator, int PageSize> class BSTObjectArena : private Allocator {
  public:
    struct Page {
        char buffer[sizeof(T) * PageSize];
        Page *pNext;
    };

    struct const_iterator {
        const T *pPos;
        const Page *pPage;

        const_iterator(const T *apPos, const Page *apPage) throw()
            : pPos(apPos), pPage(apPage) {}
        const_iterator(const const_iterator &aRhs) throw()
            : pPos(aRhs.pPos), pPage(aRhs.pPage) {}

        const T &operator*() const throw() { return *pPos; }
        bool operator!=(const const_iterator &aRhs) const throw() { return pPos != aRhs.pPos; }
        const_iterator &operator++() throw() {
            ++pPos;
            if (reinterpret_cast<const char *>(pPos) >= pPage->buffer + sizeof(pPage->buffer)) {
                pPage = pPage->pNext;
                if (pPage)
                    pPos = reinterpret_cast<const T *>(pPage);
            }
            return *this;
        }
    };

    BSTObjectArena() throw()
        : pHead(0), ppNext(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0), uiSize(0) {}
    ~BSTObjectArena() throw();

    unsigned size() const { return uiSize; }
    const_iterator end() const throw() {
        const T *pPos = pEnd;
        if (pTail &&
            reinterpret_cast<const char *>(pPos) >= pTail->buffer + sizeof(pTail->buffer) &&
            pTail->pNext)
            pPos = reinterpret_cast<const T *>(pTail->pNext);
        return const_iterator(pPos, 0);
    }
    const_iterator begin() const throw() {
        return pBegin == pEnd ? end() : const_iterator(pHead ? pBegin : 0, pHead);
    }

  private:
    Page *pHead;
    Page **ppNext;
    Page *pTail;
    Page *pFree;
    T *pEnd;
    T *pBegin;
    unsigned uiSize;
};

template <class T> class NiPointer;
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAVObject;
class NiAlphaProperty;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObject;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class PerformOpFunc;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
class NiObject : public NiRefObject {
  public:
    virtual NiRTTI const *GetRTTI() const;
    virtual NiNode *IsNode();
    virtual NiNode const *IsNode() const;
    virtual NiSwitchNode *IsSwitchNode();
    virtual BSFadeNode *IsFadeNode();
    virtual BSMultiBoundNode *IsMultiBoundNode();
    virtual BSGeometry *IsGeometry();
    virtual NiTriStrips *IsTriStrips();
    virtual BSTriShape *IsTriShape();
    virtual BSDynamicTriShape *IsDynamicTriShape();
    virtual BSSegmentedTriShape *IsSegmentedTriShape();
    virtual BSSubIndexTriShape *IsSubIndexTriShape();
    virtual NiGeometry *IsNiGeometry();
    virtual NiTriBasedGeom *IsNiTriBasedGeom();
    virtual NiTriShape *IsNiTriShape();
    virtual NiParticles *IsParticlesGeom();
    virtual NiParticleSystem *IsParticleSystem();
    virtual BSLines *IsLinesGeom();
    virtual NiLight *IsLight();
    virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
    virtual bhkRigidBody *IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &stream);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *pObject);
    virtual void ProcessClone(NiCloningProcess &kCloning);
    virtual unsigned int GetBlockAllocationSize() const;
    virtual void PostLinkObject(NiStream &);
    virtual NiRTTI const *GetStreamableRTTI() const;
    virtual void SetGroup(NiObjectGroup *);
    virtual NiObjectGroup *GetGroup() const;
    virtual NiControllerManager *IsNiControllerManager();
    virtual const NiControllerManager *IsNiControllerManager() const;
};
class NiExtraData;
class NiObjectNET : public NiObject {
  public:
    BSFixedString m_kName;
    void *m_spControllers, *pExtra;
    NiExtraData *GetExtraData(const BSFixedString &) const;
    bool RemoveExtraData(const BSFixedString &);
};
class NiAVObject : public NiObjectNET {
  public:
    virtual void UpdateControllers(NiUpdateData &arData);
    virtual void PerformOp(PerformOpFunc &arOperation);
    virtual void AttachProperty(NiAlphaProperty *);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual bool GetAppCulled() const;
    virtual void SetAppCulled(bool bAppCulled);
    virtual NiAVObject *GetObjectByName(BSFixedString const &kName);
    virtual void SetSelectiveUpdateFlags(bool &bSelectiveUpdate,
                                         bool bSelectiveUpdateTransforms, bool &bRigid);
    virtual void UpdateDownwardPass(NiUpdateData &arData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData &arData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData &arData, unsigned int uFlags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData *apData);
    virtual void UpdateTransformAndBounds(NiUpdateData &arData);
    virtual void UpdateTransforms(NiUpdateData &arData);
    virtual void PreAttachUpdate(NiNode *pEventualParent, NiUpdateData &arData);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess &);
    NiNode *m_pkParent;
    __declspec(align(16)) NiTransform m_kLocal, m_kWorld;
};
class NiNode : public NiAVObject {
  public:
    virtual void AttachChild(NiAVObject *, bool);
    virtual void InsertChildAt(unsigned, NiAVObject *);
    virtual void DetachChild(NiAVObject *);
    virtual void DetachChild(NiAVObject *, NiPointer<NiAVObject> &);
    virtual void DetachChildAt(unsigned);
    virtual void DetachChildAt(unsigned, NiPointer<NiAVObject> &);
    virtual void SetAt(unsigned, NiAVObject *);
    virtual void SetAt(unsigned, NiAVObject *, NiPointer<NiAVObject> &);
    virtual void UpdateUpwardPass(NiUpdateData &);
};
class BSTreeNode;
class BSLeafAnimNode;
class BSFadeNode : public NiNode {
  public:
    virtual BSTreeNode *IsTreeNode();
    virtual BSLeafAnimNode *IsLeafAnimNode();
};
class BSTriShape : public NiAVObject {
  public:
    char geometryState[0x160 - 0xb0];
    unsigned uiNumTriangles;
};
typedef BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32> ShapeArena;
struct CollectShapes {
    ShapeArena &shapes;
};
extern unsigned FUN_141d2ee90(NiNode *, CollectShapes &);
// Only the descriptor entry supplies DescriptorAllocator. Its array destructor
// releases the nested shape arrays before destroying the two array bases.
template <class Entry>
class BSTArray<Entry, typename Entry::DescriptorAllocator> : public BSTArrayHeapAllocator,
                                                             public BSTArrayBase {
  public:
    ~BSTArray();
};
template <class T> class NiPointer {
  public:
    T *m_pObject;
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};
template <>
class BSTArray<NiPointer<BSTriShape>, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator,
                                                               public BSTArrayBase {
  public:
    ~BSTArray() {
        NiPointer<BSTriShape> *objects = static_cast<NiPointer<BSTriShape> *>(data);
        if (objects) {
            const unsigned count = size;
            for (unsigned i = 0; i < count; ++i)
                objects[i].~NiPointer<BSTriShape>();
            Deallocate();
            size = 0;
        }
    }
};
class BSMeshCombiner {
  public:
    struct ShapeEntry;
    struct DescEntry {
        typedef BSTArrayHeapAllocator DescriptorAllocator;
        unsigned __int64 uldesc;
        BSTArray<ShapeEntry, BSTArrayHeapAllocator> shapes[3];
        unsigned uiNumVerts;
        float fExtraLeafAnimData[2];
        bool bHasExtraLeafAnimData;
    };
    struct Markers : BSTArray<NiPointer<BSTriShape>, BSTArrayHeapAllocator> {};
    BSTArray<DescEntry, BSTArrayHeapAllocator> entries;
    Markers markers;
    bool bGenerateExtra;
    BSMeshCombiner() : bGenerateExtra(false) {}
    void AddTriShape(BSTriShape *, bool, unsigned short, unsigned, unsigned, BSLeafAnimNode *,
                     unsigned *);
    NiNode *DoCombine(const char *);
};
class FixedLengthMemoryManagementPol {};
template <class C, int N, class Policy> class BSStringT {
  public:
    C storage[N];
    C *pString;
    unsigned short size, capacity;
    BSStringT() {}
    explicit BSStringT(const C *value);
    const C *c_str() const;
    ~BSStringT() { pString = 0; }
    BSStringT &operator+=(const C *);
};
// In 0x141d2c430 (as in sibling UndoCombinations 0x141d2c2d0 and CombineIntoCombinedTriShapes 0x141d2c9c0),
// the N=128 string has an unwind entry while the N=10 suffix does not; dropping this empty specialization
// adds an extra cleanup-table state for suffix.
template <> inline BSStringT<char, 10, FixedLengthMemoryManagementPol>::~BSStringT() {}
extern const float DAT_142c48d60;
extern const char DAT_142c4bb83[];
extern const char DAT_142e36d08[];
template <class C, int N, class P> inline const C *BSStringT<C, N, P>::c_str() const {
    return pString ? pString : DAT_142c4bb83;
}
typedef BSStringT<char, 128, FixedLengthMemoryManagementPol> ShapeName;
extern bool FUN_140c9ea80(ShapeName *, const char *, size_t);
template <> inline ShapeName::BSStringT(const char *value) : pString(0), size(0), capacity(0) {
    FUN_140c9ea80(this, value, 0);
}
extern void FUN_141b97810(NiObjectNET *, BSFixedString &&);
namespace DirectX {
struct __declspec(align(16)) XMVECTORF32 {
    __m128 v;
};
extern const XMVECTORF32 g_XMIdentityR3;
extern const XMVECTORF32 g_XMOne;
} // namespace DirectX
static __forceinline __m128 TransformDirection(__m128 translation, __m128 x, __m128 y,
                                               __m128 z) {
    // Weight the rotation rows by the three translation components.
    translation =
        _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0xaa), z),
                   _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0), x),
                              _mm_mul_ps(_mm_shuffle_ps(translation, translation, 0x55), y)));
    return translation;
}
static __forceinline void InvertTransform(const NiTransform &source, NiTransform &dest) {
    __m128 x = _mm_load_ps(source.m_Rotate.m_pEntry[0].m_pt);
    __m128 y = _mm_load_ps(source.m_Rotate.m_pEntry[1].m_pt);
    __m128 z = _mm_load_ps(source.m_Rotate.m_pEntry[2].m_pt);
    __m128 w = DirectX::g_XMIdentityR3.v;
    const __m128 xy = _mm_shuffle_ps(x, y, 0x44);
    const __m128 xyHigh = _mm_shuffle_ps(x, y, 0xee);
    const __m128 zw = _mm_shuffle_ps(z, w, 0x44);
    __m128 translation = _mm_load_ps(&source.m_Translate.x);
    x = _mm_shuffle_ps(xy, zw, 0x88);
    y = _mm_shuffle_ps(xy, zw, 0xdd);
    const __m128 zwHigh = _mm_shuffle_ps(z, w, 0xee);
    z = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
    __m128 scale =
        _mm_div_ps(DirectX::g_XMOne.v, _mm_shuffle_ps(translation, translation, 0xff));
    translation = _mm_sub_ps(_mm_setzero_ps(), translation);
    __m128 inv = _mm_mul_ps(TransformDirection(translation, x, y, z), scale);
    // Store the reciprocal scale in the W component.
    inv = _mm_shuffle_ps(inv, inv, 0x27);
    inv = _mm_move_ss(inv, scale);
    inv = _mm_shuffle_ps(inv, inv, 0x27);
    _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, x);
    _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, y);
    _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, z);
    _mm_store_ps(&dest.m_Translate.x, inv);
}
namespace BSGraphics {
namespace Utility {
// src: PC_PDB_2019 0x141d2c430
void CombineIntoTriShapes(NiNode *root, bool detach) {
    ShapeArena shapes;
    CollectShapes collector = {shapes};
    FUN_141d2ee90(root, collector);
    BSLeafAnimNode *leaf;
    if (root->IsFadeNode()) {
        BSFadeNode *node = root->IsFadeNode();
        leaf = node->IsLeafAnimNode();
    } else
        leaf = 0;
    if (shapes.size() > 1) {
        BSMeshCombiner combiner;
        for (ShapeArena::const_iterator it = shapes.begin(), end = shapes.end(); it != end;
             ++it) {
            BSTriShape *shape = *it;
            const unsigned count = shape->uiNumTriangles;
            combiner.AddTriShape(shape, false, 0, count, 0, leaf, 0);
        }
        NiNode *combined = combiner.DoCombine(0);
        {
            const char *rootName = root->m_kName.QString();
            ShapeName name(rootName);
            BSStringT<char, 10, FixedLengthMemoryManagementPol> suffix;
            suffix.size = 0;
            suffix.capacity = 10;
            suffix.pString = suffix.storage;
            const char *text = DAT_142e36d08;
            if (text + 8 > suffix.storage && suffix.storage + 8 > text)
                memmove_s(suffix.storage, 8, text, 8);
            else
                memcpy_s(suffix.storage, 8, text, 8);
            suffix.pString[8] = 0;
            suffix.size = 8;
            name += suffix.c_str();
            {
                BSFixedString combinedName(name.c_str());
                FUN_141b97810(combined, std::move(combinedName));
            }
        }
        NiTransform inverse;
        inverse.m_fScale = DAT_142c48d60;
        InvertTransform(root->m_kWorld, inverse);
        for (unsigned row = 0; row < 3; ++row) {
            const NiPoint4 &in = inverse.m_Rotate.m_pEntry[row];
            NiPoint4 &out = combined->m_kLocal.m_Rotate.m_pEntry[row];
            out.v.x = in.v.x;
            out.v.y = in.v.y;
            out.v.z = in.v.z;
            out.v.w = in.v.w;
        }
        combined->m_kLocal.m_Translate.x = inverse.m_Translate.x;
        combined->m_kLocal.m_Translate.y = inverse.m_Translate.y;
        combined->m_kLocal.m_Translate.z = inverse.m_Translate.z;
        combined->m_kLocal.m_fScale = inverse.m_fScale;
        root->AttachChild(combined, true);
        for (ShapeArena::const_iterator it = shapes.begin(), end = shapes.end(); it != end;
             ++it) {
            if (detach) {
                BSTriShape *shape = *it;
                if (shape->m_pkParent)
                    shape->m_pkParent->DetachChild(shape);
            } else
                (*it)->SetAppCulled(true);
        }
    }
}
} // namespace Utility
} // namespace BSGraphics
}   // namespace f4m_141d2c430
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
