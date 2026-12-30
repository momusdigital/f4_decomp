// Functions of Havok/common/base/types/geometry/localframe/hkLocalFrame in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "types/hkLocalFrame.h"
#include "types/hkLocalFrameCollector.h"

// @f4 0x14198b590  Havok/common/base/types/geometry/localframe/hkLocalFrame.cpp:13
namespace ns_hkLocalFrame_getTransformToRoot {
struct hkTransformf {
    uint8_t unk00[0x40];
};

struct hkLocalFrame {
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getLocalTransform(hkTransformf* out);
    virtual void setLocalTransform();
    virtual void getLocalPosition();
    virtual void getNearbyFrames();
    virtual void getName();
    virtual hkLocalFrame* getParentFrame();
    void getTransformToRoot(void* dest);
};

void hkTransformf_setMul(void* dest, hkTransformf* a, hkTransformf* b);

void hkLocalFrame::getTransformToRoot(void* transform)
{
    if (getParentFrame() != 0)
    {
        __declspec(align(16)) hkTransformf rootFromParent;
        __declspec(align(16)) hkTransformf parentFromMe;
        hkLocalFrame* node = getParentFrame();
        node->getTransformToRoot(&rootFromParent);
        getLocalTransform(&parentFromMe);
        hkTransformf_setMul(transform, &rootFromParent, &parentFromMe);
    }
    else
    {
        getLocalTransform((hkTransformf*)transform);
    }
}
}   // namespace ns_hkLocalFrame_getTransformToRoot

// @f4 0x14198b620  Havok/common/base/types/geometry/localframe/hkLocalFrame.cpp:36
namespace ns_hkLocalFrame_getPositionInRoot {
typedef void (*Callback0V)(void);
typedef uint64_t (*Callback1R)(uint64_t);
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void hkVector4f_setTransformedPos_hkTransformf(uint64_t, uint64_t, uint64_t);

void hkLocalFrame_getPositionInRoot(int64_t *self,uint64_t position)
{
  int64_t *value1;
  uint8_t parentTransform [64];

  ((Callback0V)(*(uint64_t *)(*self + 0x30)))();
  for (value1 = (int64_t *)((Callback1R)(*(uint64_t *)(*self + 0x48)))((uint64_t)(self)); value1 != (int64_t *)0x0;
      value1 = (int64_t *)((Callback1R)(*(uint64_t *)(*value1 + 0x48)))((uint64_t)(value1))) {
    ((Callback2V)(*(uint64_t *)(*value1 + 0x20)))((uint64_t)(value1), (uint64_t)(parentTransform));
    hkVector4f_setTransformedPos_hkTransformf((uint64_t)(position), (uint64_t)(parentTransform), (uint64_t)(position));
  }
  return;
}
}   // namespace ns_hkLocalFrame_getPositionInRoot

// @f4 0x14198b690  Havok/common/base/types/geometry/localframe/hkLocalFrame.cpp:51
namespace ns_hkLocalFrame_getLocalPosition {
// src: PC_PDB_2019 0x14198b690
// hkLocalFrame::getLocalPosition


struct __declspec(align(16)) hkTransformf
{
    unsigned char m_rotation[0x30];     // 0x00
    hkVector4f m_translation;           // 0x30
};

class hkLocalFrame
{
public:
    virtual void slot0();
    virtual void slot1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getTransform(hkTransformf& transform) const;    // slot 4 (0x20)
    virtual void getLocalPosition(hkVector4f& position) const;
};

void hkLocalFrame::getLocalPosition(hkVector4f& position) const
{
    hkTransformf t;
    getTransform(t);
    position.m_quad = t.m_translation.m_quad;
}
}   // namespace ns_hkLocalFrame_getLocalPosition

// @f4 0x14198b6c0  Havok/common/base/types/geometry/localframe/hkLocalFrame.cpp:62
namespace ns_hkLocalFrame_getDescendants {
typedef float hkReal;


class hkLocalFrameGroup;

class hkLocalFrame : public hkReferencedObject
{
public:
    virtual void getLocalTransform(hkTransformf& transform) const = 0;
    virtual void setLocalTransform(const hkTransformf& transform) = 0;
    virtual void getLocalPosition(hkVector4f& position) const;
    virtual void getNearbyFrames(const hkVector4f& target, hkReal maxDistance, hkLocalFrameCollector& collector) const = 0;
    virtual const char* getName() const = 0;
    virtual const hkLocalFrame* getParentFrame() const = 0;
    virtual void setParentFrame(const hkLocalFrame* parentFrame) = 0;
    virtual int getNumChildFrames() const = 0;
    virtual hkLocalFrame* getChildFrame(int i) const = 0;
    virtual const hkLocalFrameGroup* getGroup() const = 0;
    virtual void setGroup(const hkLocalFrameGroup* localFrameGroup) = 0;
    virtual void getDescendants(hkArrayBase<const hkLocalFrame*>& descendants, hkMemoryAllocator& a) const;
};

// Appends every frame below this one, depth first.
// src: PC_PDB_2019 0x14198b6c0
void hkLocalFrame::getDescendants(hkArrayBase<const hkLocalFrame*>& descendants, hkMemoryAllocator& a) const
{
    if (getNumChildFrames() == 0)
    {
        return;
    }
    for (int i = 0; i < getNumChildFrames(); i++)
    {
        const hkLocalFrame* child = getChildFrame(i);
        if (child)
        {
            descendants._pushBack(a, child);
            child->getDescendants(descendants, a);
        }
    }
}
}   // namespace ns_hkLocalFrame_getDescendants

// @f4 0x14198b8a0  Havok/common/base/types/geometry/localframe/hkLocalFrame.cpp:98
struct SourceData {
    uint8_t unknown000[0x10];
    __m128 unknown010;
    __m128 unknown020;
    __m128 unknown030;
    __m128 unknown040;
};

void hkSimpleLocalFrame_getLocalTransform(SourceData* source, __m128* destination)
{
    destination[0] = source->unknown010;
    destination[1] = source->unknown020;
    destination[2] = source->unknown030;
    destination[3] = source->unknown040;
}

// @f4 0x14198b8d0  Havok/common/base/types/geometry/localframe/hkLocalFrame.cpp:103
namespace ns_hkSimpleLocalFrame_setLocalTransform {
// src: PDB 1.10.155 (names and layouts of this function and its classes)


class hkSimpleLocalFrame
{
public:
    uint8_t base[0x10];
    hkTransformf m_transform;
    uint8_t unknown050[0x30];
};

void hkSimpleLocalFrame_setLocalTransform(hkSimpleLocalFrame* object, const hkTransformf& transform)
{
    object->m_transform = transform;
}
}   // namespace ns_hkSimpleLocalFrame_setLocalTransform

// @f4 0x14198b900  Havok/common/base/types/geometry/localframe/hkLocalFrame.cpp:108
namespace ns_hkSimpleLocalFrame_getLocalPosition {

class hkTransformf
{
public:
    hkVector4f m_rotation[3];
    hkVector4f m_translation;
};

class hkSimpleLocalFrame
{
public:
    virtual void getLocalPosition(hkVector4f& position) const;

    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
    hkTransformf m_transform;
};

// The frame's position relative to its parent is the translation of its transform.
// src: PC_PDB_2019 0x14198b900
void hkSimpleLocalFrame::getLocalPosition(hkVector4f& position) const
{
    position.m_quad = m_transform.m_translation.m_quad;
}
}   // namespace ns_hkSimpleLocalFrame_getLocalPosition

// @f4 0x14198b910  Havok/common/base/types/geometry/localframe/hkLocalFrame.cpp:113
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
// src: rebuilt from the listing and PDB layouts; virtual names and order follow SDK Common/Base/Types/Geometry/LocalFrame/hkLocalFrame.h:46-57 and :145-154 (declarations only)
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
class hkLocalFrameGroup;
class hkSimpleLocalFrame;
class hkSimpleLocalFrame : public hkLocalFrame
{
public:
    virtual void getLocalTransform(hkTransformf& transform) const;
    virtual void setLocalTransform(const hkTransformf& transform);
    virtual void getLocalPosition(hkVector4f& position) const;
    virtual void getNearbyFrames(hkVector4f const & target, float maxDistance, hkLocalFrameCollector & collector) const;
    hkTransformf m_transform;   // 0x10
    hkArray<hkLocalFrame *,hkContainerHeapAllocator> m_children;   // 0x50
    const hkLocalFrame* m_parentFrame;   // 0x60
    const hkLocalFrameGroup* m_group;   // 0x68
    hkStringPtr m_name;   // 0x70
};

void hkSimpleLocalFrame::getNearbyFrames(hkVector4f const & target, float maxDistance, hkLocalFrameCollector & collector) const
{
    hkVector4f diff;
    diff.setSub(target, m_transform.getTranslation());
    float dist = diff.lengthSquared<3>().sqrt<HK_ACC_23_BIT,HK_SQRT_SET_ZERO>().getReal();
    if (!(dist > maxDistance))
        collector.addFrame(this, dist);
    if (m_children.getSize() > 0) {
        hkVector4f localTarget;
        localTarget.setTransformedInversePos(m_transform, target);
        for (int i = 0; i < m_children.getSize(); i++)
            m_children[i]->getNearbyFrames(localTarget, maxDistance, collector);
    }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14198ba10  Havok/common/base/types/geometry/localframe/hkLocalFrame.cpp:155
// src: PC_PDB_2019 0x14198ba10  virtual int hkSimpleLocalFrame::getNumChildFrames() const
struct hkSimpleLocalFrame_getNumChildFrames
{
    uint8_t pad0[0x58];   // 0x00
    int value;                // 0x58
    int get() const;
};

int hkSimpleLocalFrame_getNumChildFrames::get() const
{
    return value;
}

// @f4 0x14198ba20  Havok/common/base/types/geometry/localframe/hkLocalFrame.cpp:160
namespace ns_hkSimpleLocalFrame_getChildFrame {
// src: PC_PDB_2019 0x14198ba20
//
// hkSimpleLocalFrame::getChildFrame: the frame keeps its children in an array,
// so a child is the array's data block indexed by the child's position. The
// array's own header is not modelled here; its block pointer is read by offset.

class hkLocalFrame;

class hkSimpleLocalFrame
{
public:
	virtual hkLocalFrame* getChildFrame(int i) const;
};

hkLocalFrame* hkSimpleLocalFrame::getChildFrame(int i) const
{
	hkLocalFrame* const* pChildren = *(hkLocalFrame* const* const*)((char*)this + 0x50);
	return pChildren[i];
}
}   // namespace ns_hkSimpleLocalFrame_getChildFrame

// @f4 0x14198ba40  Havok/common/base/types/geometry/localframe/hkLocalFrame.cpp:139
namespace ns_hkSimpleLocalFrame_setGroup {
struct hkSimpleLocalFrame;

class hkLocalFrameGroup;
struct hkSimpleLocalFrame
{
    uint8_t pad0[0x68];
    void* m_group; // +0x68
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkSimpleLocalFrame_setGroup(hkSimpleLocalFrame* apArg1, void* group)
{
    if (group != 0)
    {
        HkAddReference(group);
    }
    if (apArg1->m_group != 0)
    {
        HkRemoveReference(apArg1->m_group);
    }
    apArg1->m_group = group;
}
}   // namespace ns_hkSimpleLocalFrame_setGroup

// @f4 0x14198bb10  Havok/common/base/types/geometry/localframe/hkLocalFrame.h:133
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkSimpleLocalFrame_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x14198bb80
namespace ns_hkSimpleLocalFrame_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkSimpleLocalFrame_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkSimpleLocalFrame_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkSimpleLocalFrame_scalar_deleting_dtor

// @f4 0x14198bbe0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkLocalFrame_pushBack {

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x14198bbe0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<const hkLocalFrame*>::_pushBack(hkMemoryAllocator& alloc, const hkLocalFrame* const& t);
}   // namespace ns_hkArrayBase_hkLocalFrame_pushBack

// @f4 0x14198bc40  Havok/common/base/types/geometry/localframe/hkLocalFrame.h:172
namespace ns_hkSimpleLocalFrame_getGroup {
struct hkSimpleLocalFrame
{
    char pad[104];
    __int64 m_group;
};

__int64 hkSimpleLocalFrame_getGroup(const hkSimpleLocalFrame* p)
{
    return p->m_group;
}
}   // namespace ns_hkSimpleLocalFrame_getGroup

// @f4 0x14198bc50  Havok/common/base/types/geometry/localframe/hkLocalFrame.h:157
struct UnkObject {
    uint8_t unk00[0x70];
    uint64_t unk70;
};

uint64_t hkSimpleLocalFrame_getName(UnkObject* obj)
{
    return obj->unk70 & ~1ull;
}

// @f4 0x14198bc60  Havok/common/base/types/geometry/localframe/hkLocalFrame.h:160
namespace ns_hkSimpleLocalFrame_getParentFrame {
struct hkSimpleLocalFrame
{
    char pad[96];
    __int64 m_parentFrame;
    __int64 hkSimpleLocalFrame_getParentFrame();
};

__int64 hkSimpleLocalFrame::hkSimpleLocalFrame_getParentFrame()
{
    return m_parentFrame;
}
}   // namespace ns_hkSimpleLocalFrame_getParentFrame

// @f4 0x14198bc70  Havok/common/base/types/geometry/localframe/hkLocalFrame.h:163
namespace ns_hkSimpleLocalFrame_setParentFrame {
class hkLocalFrame;
class hkSimpleLocalFrame { public: unsigned __int64 prefix[11]; const hkLocalFrame* m_parentFrame; virtual void setParentFrame(const hkLocalFrame*); };
// src: PC_PDB_2019 0x14198bc70
void hkSimpleLocalFrame::setParentFrame(const hkLocalFrame* parentFrame) { m_parentFrame = parentFrame; }
}   // namespace ns_hkSimpleLocalFrame_setParentFrame
