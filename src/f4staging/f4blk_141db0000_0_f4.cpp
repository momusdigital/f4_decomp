// src/f4staging/f4blk_141db0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "hkPlanarPrelude.h"
#include "NiExtraData.h"
#include <new>
#include <string.h>

// @f4 0x141db0420
namespace f4m_141db0420 {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.

namespace BSStringPool {
class Entry;
}

// src: PDB 1.10.155 (class BSFixedString: the member pData, the copy and assignment, QString and the destructor)
// The interned-string handle: the shared header gives only the entry pointer, so the copy, assignment, text and
// destruction used here are declared on this stand-in, at the same layout.
class BSFixedString {
public:
    BSFixedString(const BSFixedString& rhs);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& rhs);
    const char* QString() const;

    BSStringPool::Entry* pData;
};

class BSTriShape;
class BSDynamicTriShape;

// src: PDB 1.10.155 (class NiStringExtraData, base, the member m_kString at 0x18)
class NiStringExtraData : public NiExtraData {
public:
    BSFixedString m_kString;
};

// The scene object base, with the tri-shape query in its slot and the name at its offset.
// src: PDB 1.10.155 (class NiObjectNET: the member m_kName at 0x10 and GetExtraData; the virtual slots are NiObject's, whose IsTriShape is slot 10, offset 0x50)
class NiObjectNET {
public:
    virtual ~NiObjectNET();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual BSTriShape* IsTriShape();

    NiExtraData* GetExtraData(const BSFixedString& name) const;

    char unknown008[8];
    BSFixedString m_kName;
};

// src: PDB 1.10.155 (class BSGeometry, base, the member ucType at 0x158; the range before it is a gap)
class BSGeometry : public NiObjectNET {
public:
    char unknown018[0x140];
    uint8_t ucType;
};

// src: PDB 1.10.155 (class BSTriShape, base)
class BSTriShape : public BSGeometry {};

namespace BSClothUtils {
// src: PC_PDB_2019 0x141daf630 (function name and parameter)
BSDynamicTriShape* ConvertBSTriShapeToBSDynamicTriShape(BSTriShape* shape);

// src: PDB 1.10.155 (class BSInstantiationUtil, the nested struct Mesh: the members pName at 0 and SectionA at 8, the size, 0x28; the array class is a stand-in of ours)
class BSInstantiationUtil {
public:
    struct Mesh {
        char* pName;
        // The scrap array of converted shapes (the shared headers give the allocator and the array base;
        // the element store on append is written here).
        class BSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
        public:
            void Add(BSDynamicTriShape* const& value)
            {
                const uint32_t capacity = this->capacity;
                uint32_t index;
                {
                    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
                    index = AddUninitialized(allocator, capacity, sizeof(BSDynamicTriShape*));
                }
                new (static_cast<BSDynamicTriShape**>(data) + index) BSDynamicTriShape*(value);
            }
        } SectionA;
    };
};
}

// The buffer definition reached through the second capture: only its name string is read here.
// src: PDB 1.10.155 (class hclBufferDefinition, the member m_name at 0x10, the size, 0x48; the base and the range before the name are a gap)
struct hclBufferDefinition {
    char unknown000[0x10];
    hkStringPtr m_name;
};

// The cached extra-data name the geometry name is replaced from, when present.
extern BSFixedString DAT_146544230;

// src: PDB 1.10.155 (the lambda class, named as the PDB names it, with its two pointer captures)
class lambda_ce4fe95da14229312382f38b92f82bcb {
public:
    int operator()(BSGeometry* apGeom) const;

    BSClothUtils::BSInstantiationUtil::Mesh* pmesh;
    const hclBufferDefinition* apBufferDefinition;
};

// src: PDB 1.10.155 0x141db0420 (the lambda's call operator and its parameter)
int lambda_ce4fe95da14229312382f38b92f82bcb::operator()(BSGeometry* apGeom) const
{
    if (apGeom) {
        BSTriShape* shape = apGeom->IsTriShape();
        if (shape) {
            const uint8_t type = shape->ucType;
            if ((static_cast<uint8_t>(type - 3) & 0xfa) == 0 && type != 7) {
                const size_t nameLength = apBufferDefinition->m_name ? apBufferDefinition->m_name.getLength() : 0; // Q14: the buffer-name length, kept for the bytes (the PDB lists no such local); 356 B with it, 330 B with the length recomputed at the comparison call
                BSFixedString geometryName(apGeom->m_kName);
                const NiExtraData* extra = apGeom->GetExtraData(DAT_146544230);
                if (extra)
                    geometryName = static_cast<const NiStringExtraData*>(extra)->m_kString;

                if (apBufferDefinition->m_name) {
                    const char* name = geometryName.QString(); // Q14: the geometry-name text, kept for the bytes (the PDB lists no such local); 356 B with it, 347 B with the text query written inline at the comparison call
                    if (strncmp(apBufferDefinition->m_name, name, nameLength) == 0)
                        pmesh->SectionA.Add(BSClothUtils::ConvertBSTriShapeToBSDynamicTriShape(shape));
                } else {
                    pmesh->SectionA.Add(BSClothUtils::ConvertBSTriShapeToBSDynamicTriShape(shape));
                }
            }
        }
    }

    return 0;
}
}   // namespace f4m_141db0420

// @f4 0x141db0dc0
namespace f4m_141db0dc0 {
// src: Havok 2014 SDK Common/Base/Container/Array/hkArrayUtil.inl:50-56 (constructWithArray, TypeIsClass); Common/Base/Container/BitField/hkBitField.h:52-85,240-311,455-474 and hkBitField.inl:47-51,555-583 (copy ctor, copy); layouts from PDB (PC_PDB_2019 1.10.155)

// havok/source/common/base/container/bitfield/hkbitfield.h:43  (size 0x18)
template<class T0> struct hkBitFieldStorage;
template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
    __forceinline hkBitFieldStorage(int startBit, int numBits)   // hkBitField.h:58
    :   m_words((numBits + 31 ) >> 5)
    ,   m_numBits(numBits)
    {
        m_words.setSize((numBits + 31 ) >> 5);
    }
    __forceinline int getOffset() const { return 0; }   // hkBitField.h:80
    __forceinline int getSize() const { return m_numBits; }   // hkBitField.h:84
    hkArray<unsigned int,hkContainerHeapAllocator> m_words;   // 0x0
    int m_numBits;   // 0x10
};

// havok/source/common/base/container/bitfield/hkbitfield.h:231  (size 0x18)
template<class T0> class hkBitFieldBase;
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
    typedef hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > Storage;
    __forceinline hkBitFieldBase(const hkBitFieldBase& other)   // hkBitField.inl:47
    :   m_storage(other.getStartBit(), other.getSize())
    {
        copy(other);
    }
    __forceinline int getSize() const { return m_storage.getSize(); }
    __forceinline int getStartBit() const { return m_storage.getOffset() << 5; }
    __forceinline int getOffset() const { return m_storage.getOffset(); }
    __forceinline int getNumWords() const { return m_storage.getOffset() + m_storage.m_words.getSize(); }
    __forceinline unsigned int* accessWords() { return m_storage.m_words.begin(); }
    __forceinline const unsigned int* getWords() const { return m_storage.m_words.begin(); }
    __forceinline void copy(const hkBitFieldBase& other)   // hkBitField.inl:577
    {
        copy(other.getWords(), other.getOffset(), other.getNumWords() - other.getOffset());
    }
    __forceinline void copy(const unsigned int* __restrict ptrOther, int otherOffset, int otherNumWords)   // hkBitField.inl:555
    {
        const int s0 = getOffset();
        const int s = hkMath::max2(s0, otherOffset);
        const int e = hkMath::min2(getNumWords(), otherOffset + otherNumWords);
        const int len = e - s;
        unsigned int* __restrict wThis = &accessWords()[s - s0];
        const unsigned int* __restrict wOther = &ptrOther[s - otherOffset];
        hkString::memCpy4(wThis, wOther, len);
    }
    Storage m_storage;   // 0x0
};

// havok/source/common/base/container/bitfield/hkbitfield.h:455  (size 0x18)
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
    typedef hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > > Base;
    __forceinline hkBitField(const hkBitField& other) : Base(other) {}   // hkBitField.h:471
};

struct hclTransformSetUsage
{
    struct TransformTracker
    {
        __forceinline TransformTracker(const TransformTracker& o) : m_read(o.m_read), m_readBeforeWrite(o.m_readBeforeWrite), m_written(o.m_written) {}
        hkBitField m_read;   // 0x0
        hkBitField m_readBeforeWrite;   // 0x18
        hkBitField m_written;   // 0x30
    };
};

void FUN_141db0dc0(hclTransformSetUsage::TransformTracker* t, int n, const hclTransformSetUsage::TransformTracker* tcopy, hkTrait::TraitBool<0> tag)
{
    hkArrayUtil::constructWithArray(t, n, tcopy, tag);
}
}   // namespace f4m_141db0dc0
