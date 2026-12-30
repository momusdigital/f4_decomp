#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "NiBound.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "Setting.h"
#define hkQsTransformf_identityStorage hkQsTransformf_identityStorage_2
#include "hkPlanarPrelude.h"
#include <math.h>
#include <stddef.h>
#include <new>
#include <DirectXMath.h>
#include "NiPointer.h"
#include "shared/BSTAtomicValue.h"

// src: PC_PDB_2019 0x141dab860 (function name, parameters and recorded locals)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and layout of the stand-in types)

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_HAVOK_SYSTEM = 0x32
};

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

// src: Havok 2014.1.0 SDK, hkLocalArray.h (the local array over the stack allocator)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline hkBool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (!wasReallocated())
        {
            hkArray<T>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

// src: Havok 2014.1.0 SDK, hkLocalBuffer.h (stack buffer with a fixed count)
template <typename T>
class hkFixedArray
{
public:
    __forceinline T& operator[](int i) { return m_data[i]; }
    __forceinline T* begin() { return m_data; }

protected:
    hkPadSpu<T*> m_data;
    hkPadSpu<int> m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    __forceinline hkLocalBuffer(int n)
    {
        this->m_data = hkAllocateStack<T>(n);
        this->m_size = n;
    }
    __forceinline ~hkLocalBuffer()
    {
        hkDeallocateStack<T>(this->m_data.val(), this->m_size);
    }
};

// src: PDB 1.10.155 (class BSTArrayConstIterator: the member, the constructor, the destructor, operator!=)
template <class T>
class BSTArrayConstIterator
{
    template <class, class> friend class BSTArray;

public:
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
public:
    // Q14: the recorded iterator destructor keeps the iterator in memory.
    ~BSTArrayConstIterator() {}
protected:

    const T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArrayIterator: the base, the constructor, the destructor, operator* and operator++)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    template <class, class> friend class BSTArray;

public:
    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
public:
    ~BSTArrayIterator() {}
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: the constructors with the reserve count, the
// destructor, begin, end, operator[], SetSize, AddUninitialized, Add and Clear)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    BSTArray(unsigned int aiReserveSize)
    {
        InitialReserve(BSTArrayAllocatorFunctor<TAllocator>(this), aiReserveSize, sizeof(T));
    }
    ~BSTArray() { Clear(true); }

    unsigned int QSize() const { return size; }
    unsigned int QAllocSize() const { return TAllocator::QAllocSize(); }

    BSTArrayIterator<T> begin() { const unsigned int uiSize = size; return BSTArrayIterator<T>(uiSize == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { const unsigned int uiSize = size; return BSTArrayIterator<T>(uiSize == 0 ? 0 : static_cast<T*>(this->QBuffer()) + uiSize); }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer()); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer() + size); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

    bool SetSize(unsigned int auiSize);

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    template <class TArg>
    unsigned int Add(const TArg& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
            new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    // Q14: stand-in member: Add without the failed-add test (the game's code for this element type has none)
    template <class TArg>
    unsigned int Push(const TArg& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

// src: Havok 2014.1.0 SDK, hkBitField.h (storage name and layout)
template <typename ArrayType>
struct hkBitFieldStorage {
    ArrayType m_words;
    int m_numBits;

    hkBitFieldStorage() : m_numBits(0) {}
    int getOffset() const { return 0; }

    hkBitFieldStorage& operator=(const hkBitFieldStorage& arOther);
};

// src: Havok 2014.1.0 SDK, hkBitField.h (the base template)
template <typename Storage>
class hkBitFieldBase {
public:
    hkBitFieldBase() {}

    // src: Havok 2014.1.0 SDK, hkBitField.inl
    int get(int index) const {
        const int wordIdx = (index >> 5) - m_storage.getOffset();
        return (m_storage.m_words[wordIdx] >> (index & 31)) & 1;
    }
    void set(int index) {
        const int wordIdx = (index >> 5) - m_storage.getOffset();
        m_storage.m_words[wordIdx] |= 1 << (index & 31);
    }
    // Q14: inline the reverse word loop from the Havok bitwise helper here.
    template <typename S>
    void orWith(const hkBitFieldBase<S>& other) {
        hkUint32* pDst = m_storage.m_words.begin();
        const hkUint32* pSrc = other.m_storage.m_words.begin();
        int n = other.m_storage.m_words.getSize();
        while (n--)
            pDst[n] |= pSrc[n];
    }

    Storage m_storage;
};

class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > > {
public:
    hkBitField() {}
};

class NiObjectNET;
class NiAVObject;
class NiNode;
class NiRTTI;
class NiStream;
class NiCloningProcess;
class NiCullingProcess;
class NiAlphaProperty;
class NiGeometry;
class NiLight;
class NiParticles;
class NiParticleSystem;
class NiTriShape;
class NiTriStrips;
class NiTriBasedGeom;
class NiObjectGroup;
class NiControllerManager;
class NiUpdateData;
class PerformOpFunc;
class BSGeometry;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSFadeNode;
class BSMultiBoundNode;
class BSLines;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiSwitchNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class hkLocalFrame;
class hclSimClothData;
class hclSimClothInstance;
class hclBufferDefinition;
class hclTransformSetDefinition;
class hclOperator;
class hclAction;
class hclBuffer;


// src: PC_PDB_2019 NiTFlags<unsigned __int64,NiAVObject> (the member, the size, 0x8)
template <class T, class Owner>
class NiTFlags
{
public:
    T Flags;   // 0x0
};

template <class T>
class NiTNewInterface;

// src: PC_PDB_2019 NiTArray<NiPointer<NiAVObject>,NiTNewInterface<NiPointer<NiAVObject> > > (the members, the size, 0x18)
template <class T, class TAlloc>
class NiTArray
{
public:
    virtual ~NiTArray();

    T* m_pBase;                    // 0x8
    unsigned short m_usMaxSize;    // 0x10
    unsigned short m_usSize;       // 0x12
    unsigned short m_usESize;      // 0x14
    unsigned short m_usGrowBy;     // 0x16
};

// src: PC_PDB_2019 NiTObjectArray<NiPointer<NiAVObject> > (the base, the size, 0x18)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};


// src: PDB 1.10.155 (base, the destructor, the constructors, the copy assignment, virtual slots 2 to 39)
// src: PDB 1.10.155 (base, the destructor, the constructor, the members, the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    enum CopyType;

protected:
    NiObjectNET();

public:
    virtual ~NiObjectNET();

    // NiObjectNET::SetName (src: PDB 1.10.155): the shared map has no name at this address.
    void SetName(const BSFixedString& strName);
    void SetName(BSFixedString&& amName);

    static const NiRTTI ms_RTTI;
    static NiObjectNET::CopyType ms_eCopyType;
    static char ms_cAppendCharacter;

    BSFixedString m_kName;                          // 0x10
    NiPointer<NiTimeController> m_spControllers;    // 0x18
    NiExtraDataContainer* pExtra;                   // 0x20
};

// src: PDB 1.10.155 (the members, the default constructor, the size, 0x40)
class NiTransform
{
public:
    NiTransform() { m_fScale = 1.0f; }

    NiMatrix3 m_Rotate;     // 0x0
    NiPoint3 m_Translate;   // 0x30
    float m_fScale;         // 0x3c
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 40 to 57, the members, the size, 0x120)
class NiAVObject : public NiObjectNET
{
protected:
    NiAVObject();

public:
    // src: PC_PDB_2019 0x140042a00
    static void* operator new(size_t blocksize)
    {
        return MemoryManager::Instance().Allocate(blocksize, 16, true);
    }

    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData&);
    virtual void UpdateTransforms(NiUpdateData&);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData&);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    static const NiRTTI ms_RTTI;

    // Q14: local setters pass the point by value and copy each rotation row through its named destination fields.
    void SetTranslate(NiPoint3 akTranslate) { m_kLocal.m_Translate = akTranslate; }
    void SetRotate(const NiMatrix3& akRotate)
    {
        for (int i = 0; i < 3; ++i)
        {
            NiPoint4::NiPoint4Struct& dest = m_kLocal.m_Rotate.m_pEntry[i].v;
            dest.x = akRotate.m_pEntry[i].v.x;
            dest.y = akRotate.m_pEntry[i].v.y;
            dest.z = akRotate.m_pEntry[i].v.z;
            dest.w = akRotate.m_pEntry[i].v.w;
        }
    }

    NiNode* m_pkParent;                                  // 0x28
    NiTransform m_kLocal;                                // 0x30
    NiTransform m_kWorld;                                // 0x70
    NiBound m_kWorldBound;                               // 0xb0
    NiTransform m_kPreviousWorld;                        // 0xc0
    NiPointer<NiCollisionObject> m_spCollisionObject;    // 0x100
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;     // 0x108
    unsigned __int64 uiUserData;                         // 0x110
    float fFadeAmount;                                   // 0x118
    unsigned char eMultType;                             // 0x11c
    unsigned char cMeshLODFadingLevel;                   // 0x11d
    unsigned char ucCurrentMeshLODLevel;                 // 0x11e
    unsigned char ucPreviousMeshLODLevel;                // 0x11f
};
static_assert(sizeof(NiObjectNET) == 0x28, "NiObjectNET size");
static_assert(offsetof(NiAVObject, m_kLocal) == 0x30, "NiAVObject::m_kLocal");
static_assert(offsetof(NiAVObject, m_kWorldBound) == 0xb0, "NiAVObject::m_kWorldBound");
static_assert(offsetof(NiAVObject, m_uFlags) == 0x108, "NiAVObject::m_uFlags");
static_assert(sizeof(NiAVObject) == 0x120, "NiAVObject size");

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 58 to 66, the size, 0x140)
class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int uiNumChildren);

    virtual ~NiNode();
    virtual void AttachChild(NiAVObject* pkChild, bool bFirstAvail);
    virtual void InsertChildAt(unsigned int, NiAVObject*);
    virtual void DetachChild(NiAVObject*);
    virtual void DetachChild(NiAVObject*, NiPointer<NiAVObject>&);
    virtual void DetachChildAt(unsigned int);
    virtual void DetachChildAt(unsigned int, NiPointer<NiAVObject>&);
    virtual void SetAt(unsigned int, NiAVObject*);
    virtual void SetAt(unsigned int, NiAVObject*, NiPointer<NiAVObject>&);
    virtual void UpdateUpwardPass(NiUpdateData&);

    static const NiRTTI ms_RTTI;

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;    // 0x120
    BSTAtomicValue<unsigned int> DirtyState;               // 0x138
    float fMeshLODFadeAmount;                              // 0x13c
};
static_assert(offsetof(NiNode, DirtyState) == 0x138, "NiNode::DirtyState");
static_assert(sizeof(NiNode) == 0x140, "NiNode size");

// src: PDB 1.10.155 (the members, the constructor, Normalize and ToRotation, the size, 0x10)
class NiQuaternion
{
public:
    NiQuaternion() {}   // Q14: inline empty default constructor (used by HK2NINS)

    void Normalize()
    {
        float fLength = sqrtf(m_fW * m_fW + m_fX * m_fX + m_fY * m_fY + m_fZ * m_fZ);
        float fScale = 1.0f / fLength;
        m_fW *= fScale;
        m_fX *= fScale;
        m_fY *= fScale;
        m_fZ *= fScale;
    }

    float m_fW;   // 0x0
    float m_fX;   // 0x4
    float m_fY;   // 0x8
    float m_fZ;   // 0xc
};

// src: PC_PDB_2019 0x1401a27b0
// Q14: expose NiQuaternion::ToRotation so the caller sees that the matrix address does not escape.
// @f4-second-body 0x1401a27b0
void NiQuaternion_ToRotation(const NiQuaternion* q, NiMatrix3& rot)
{
    float fTx = 2.0f * q->m_fX;
    float fTy = 2.0f * q->m_fY;
    float fTz = 2.0f * q->m_fZ;
    float fTwx = fTx * q->m_fW;
    float fTwy = fTy * q->m_fW;
    float fTwz = fTz * q->m_fW;
    float fTxx = fTx * q->m_fX;
    float fTxy = fTy * q->m_fX;
    float fTxz = fTz * q->m_fX;
    float fTyy = fTy * q->m_fY;
    float fTyz = fTz * q->m_fY;
    float fTzz = fTz * q->m_fZ;

    rot.m_pEntry[0].Set(1.0f - (fTyy + fTzz), fTxy + fTwz, fTxz - fTwy, 0.0f);
    rot.m_pEntry[1].Set(fTxy - fTwz, 1.0f - (fTxx + fTzz), fTyz + fTwx, 0.0f);
    rot.m_pEntry[2].Set(fTxz + fTwy, fTyz - fTwx, 1.0f - (fTxx + fTyy), 0.0f);
}

// src: PDB 1.10.155 (the members, the size, 0x10)
class hkaBone
{
public:
    hkStringPtr m_name;          // 0x0
    hkBool m_lockTranslation;    // 0x8
};

// src: PDB 1.10.155 (base, the members, the size, 0x88)
class hkaSkeleton : public hkReferencedObject
{
public:
    // src: PC_PDB_2019 hkaSkeleton::LocalFrameOnBone (the members, the size, 0x10)
    struct LocalFrameOnBone
    {
        hkRefPtr<hkLocalFrame> m_localFrame;    // 0x0
        short m_boneIndex;                      // 0x8
    };

    // src: PC_PDB_2019 hkaSkeleton::Partition (the members, the size, 0x10)
    struct Partition
    {
        hkStringPtr m_name;        // 0x0
        short m_startBoneIndex;    // 0x8
        short m_numBones;          // 0xa
    };

    hkStringPtr m_name;                                                  // 0x10
    hkArray<short, hkContainerHeapAllocator> m_parentIndices;            // 0x18
    hkArray<hkaBone, hkContainerHeapAllocator> m_bones;                  // 0x28
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_referencePose;   // 0x38
    hkArray<float, hkContainerHeapAllocator> m_referenceFloats;          // 0x48
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_floatSlots;         // 0x58
    hkArray<LocalFrameOnBone, hkContainerHeapAllocator> m_localFrames;   // 0x68
    hkArray<Partition, hkContainerHeapAllocator> m_partitions;           // 0x78
};
static_assert(sizeof(hkaBone) == 0x10, "hkaBone size");
static_assert(offsetof(hkaSkeleton, m_parentIndices) == 0x18, "hkaSkeleton::m_parentIndices");
static_assert(offsetof(hkaSkeleton, m_bones) == 0x28, "hkaSkeleton::m_bones");
static_assert(offsetof(hkaSkeleton, m_referencePose) == 0x38, "hkaSkeleton::m_referencePose");
static_assert(sizeof(hkaSkeleton) == 0x88, "hkaSkeleton size");

// src: PDB 1.10.155 (the members, the constructor, the size, 0x18)
struct hclTransformSetUsage
{
    struct TransformTracker
    {
        hkBitField m_read;               // 0x0
        hkBitField m_readBeforeWrite;    // 0x18
        hkBitField m_written;            // 0x30

        // src: PC_PDB_2019 0x141db2150
        ~TransformTracker();
    };

    hclTransformSetUsage()
    {
        m_perComponentFlags[0] = 0;
        m_perComponentFlags[1] = 0;
    }

    // src: PC_PDB_2019 0x141db2740
    hclTransformSetUsage& operator=(const hclTransformSetUsage& arOther);

    unsigned char m_perComponentFlags[2];   // 0x0
    hkArray<TransformTracker, hkContainerHeapAllocator> m_perComponentTransformTrackers;   // 0x8
};
static_assert(sizeof(hclTransformSetUsage::TransformTracker) == 0x48, "TransformTracker size");
static_assert(sizeof(hclTransformSetUsage) == 0x18, "hclTransformSetUsage size");

// src: PDB 1.10.155 (base, virtual slots 4 to 6, the members, the size, 0x30)
class hclTransformSet : public hkReferencedObject
{
public:
    virtual hkResult notifyBeginAccess(const hclTransformSetUsage&);
    virtual hkResult notifyEndAccess();
    virtual void getDebugDisplayTransform(hkQsTransformf&) const;

    // src: PC_PDB_2019 0x141e19a50
    void updateInverseTransposesOrthonormal();

    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_transforms;           // 0x10
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_inverseTransposes;    // 0x20
};

class hclClothState;
class hclClothData;

// src: PDB 1.10.155 (base, the members, the size, 0x60)
class hclClothInstance : public hkReferencedObject
{
public:
    const hclClothData* m_clothData;   // 0x10
    unsigned int m_currentState;       // 0x18
    float m_stateTiming;               // 0x1c
    hkArray<hclSimClothInstance*, hkContainerHeapAllocator> m_simClothInstances;   // 0x20
    hkArray<hclBuffer*, hkContainerHeapAllocator> m_buffers;                       // 0x30
    hkArray<hclTransformSet*, hkContainerHeapAllocator> m_transformSets;           // 0x40
    hkArray<const hclAction*, hkContainerHeapAllocator> m_actions;                 // 0x50
};
static_assert(offsetof(hclClothInstance, m_clothData) == 0x10, "hclClothInstance::m_clothData");
static_assert(sizeof(hclClothInstance) == 0x60, "hclClothInstance size");

// src: PC_PDB_2019 hclBufferUsage (the members, the size, 0x5)
struct hclBufferUsage
{
    unsigned char m_perComponentFlags[4];    // 0x0
    hkBool m_trianglesRead;                  // 0x4
};

// src: PDB 1.10.155 (base, the members, the size, 0x58)
class hclClothState : public hkReferencedObject
{
public:
    // src: PC_PDB_2019 hclClothState::BufferAccess (the members, the size, 0x10)
    struct BufferAccess
    {
        unsigned int m_bufferIndex;          // 0x0
        hclBufferUsage m_bufferUsage;        // 0x4
        unsigned int m_shadowBufferIndex;    // 0xc
    };

    struct TransformSetAccess
    {
        unsigned int m_transformSetIndex;   // 0x0
        hclTransformSetUsage m_transformSetUsage;   // 0x8
    };

    hkStringPtr m_name;   // 0x10
    hkArray<unsigned int, hkContainerHeapAllocator> m_operators;                 // 0x18
    hkArray<BufferAccess, hkContainerHeapAllocator> m_usedBuffers;               // 0x28
    hkArray<TransformSetAccess, hkContainerHeapAllocator> m_usedTransformSets;   // 0x38
    hkArray<unsigned int, hkContainerHeapAllocator> m_usedSimCloths;             // 0x48
};
static_assert(sizeof(hclClothState::BufferAccess) == 0x10, "BufferAccess size");
static_assert(sizeof(hclClothState::TransformSetAccess) == 0x20, "TransformSetAccess size");
static_assert(offsetof(hclClothState, m_usedTransformSets) == 0x38, "hclClothState::m_usedTransformSets");
static_assert(sizeof(hclClothState) == 0x58, "hclClothState size");

// src: PDB 1.10.155 (base, the members, the size, 0x80)
class hclClothData : public hkReferencedObject
{
public:
    enum Platform;

    hkStringPtr m_name;   // 0x10
    hkArray<const hclSimClothData*, hkContainerHeapAllocator> m_simClothDatas;                       // 0x18
    hkArray<const hclBufferDefinition*, hkContainerHeapAllocator> m_bufferDefinitions;               // 0x28
    hkArray<const hclTransformSetDefinition*, hkContainerHeapAllocator> m_transformSetDefinitions;   // 0x38
    hkArray<const hclOperator*, hkContainerHeapAllocator> m_operators;                               // 0x48
    hkArray<const hclClothState*, hkContainerHeapAllocator> m_clothStateDatas;   // 0x58
    hkArray<const hclAction*, hkContainerHeapAllocator> m_actions;            // 0x68
    hkEnum<Platform, unsigned int> m_targetPlatform;                          // 0x78
};
static_assert(offsetof(hclClothData, m_clothStateDatas) == 0x58, "hclClothData::m_clothStateDatas");
static_assert(sizeof(hclClothData) == 0x80, "hclClothData size");

// src: PC_PDB_2019 0x140834350
hkQsTransformf& NI2HKNS(hkQsTransformf& arhkTran, const NiTransform& arNiTran);

// src: PC_PDB_2019 0x140834280
inline NiTransform& HK2NINS(NiTransform& arNiTran, const hkQsTransformf& arhkTran)
{
    // Q14: assign x, y, z, w in load order. Broadcast scale.x directly and pack it with XYZ in one aligned store.
    NiQuaternion niq;
    niq.m_fX = arhkTran.getRotation()(0);
    niq.m_fY = arhkTran.getRotation()(1);
    niq.m_fZ = arhkTran.getRotation()(2);
    niq.m_fW = arhkTran.getRotation()(3);
    niq.Normalize();
    NiQuaternion_ToRotation(&niq, arNiTran.m_Rotate);
    _mm_store_ps(&arNiTran.m_Translate.x, DirectX::XMVectorOrInt(
        DirectX::XMVectorAndInt(_mm_shuffle_ps(arhkTran.m_scale.m_quad, arhkTran.m_scale.m_quad, 0), DirectX::g_XMMaskW),
        DirectX::XMVectorAndInt(arhkTran.getTranslation().getQuad(), DirectX::g_XMMask3)));
    return arNiTran;
}

// Q14: MultiplyRotation is a local name for the Havok product. Read both real parts from the cached vectors.
static __forceinline void MultiplyRotation(hkQuaternionf& result, const hkQuaternionf& q0, const hkQuaternionf& q1)
{
    const hkVector4f left = q0.m_vec;
    const hkVector4f right = q1.m_vec;
    const hkSimdFloat32 leftW = left.getComponent<3>();
    const hkSimdFloat32 rightW = right.getComponent<3>();
    hkVector4f cross;
    cross.setCross(left, right);
    cross.addMul(leftW, right);
    cross.addMul(rightW, left);
    result.m_vec.setXYZ_W(cross, leftW * rightW - left.dot<3>(right));
}

// Q14: SetRelativePose expands hkQsTransformf::setMulInverseMul. Conjugate XYZ with the Havok sign mask
// and refine the packed reciprocal estimate once, as in hkMath::quadReciprocal.
static __forceinline void SetRelativePose(hkQsTransformf& out, const hkQsTransformf& root, const hkQsTransformf& bone)
{
    hkQsTransformf h;
    h.m_translation.setRotatedInverseDir(root.m_rotation, root.m_translation);
    h.m_translation.setNeg<4>(h.m_translation);
    const __m128i sign = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
    h.m_rotation.m_vec.m_quad = _mm_xor_ps(root.m_rotation.m_vec.m_quad,
        _mm_castsi128_ps(_mm_shuffle_epi32(sign, _MM_SHUFFLE(1, 0, 0, 0))));
    hkVector4f estimate;
    estimate.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(root.m_scale);
    hkVector4f two;
    two.m_quad = _mm_load_ps(reinterpret_cast<const float*>(hkMath::hkSse_floatTwo));
    hkVector4f correction;
    correction.setSubMul(two, root.m_scale, estimate);
    h.m_scale.setMul(estimate, correction);
    h.m_scale.zeroComponent<3>();
    hkVector4f delta;
    delta._setRotatedDir(h.m_rotation, bone.getTranslation());
    out.m_translation.setAdd(h.m_translation, delta);
    MultiplyRotation(out.m_rotation, h.m_rotation, bone.m_rotation);
    // Q14: keep the bone scale in a local and multiply it by the inverse scale.
    const hkVector4f scale = bone.m_scale;
    out.m_scale.setMul(scale, h.m_scale);
}

namespace BSClothUtils
{
// src: PDB 1.10.155 (enumeration BSClothLODLevel)
enum BSClothLODLevel
{
    LOD_ANIMATED = 0,
    LOD_SIMULATED = 1
};
}

class hkaSkeletonUtils
{
public:
    // src: PC_PDB_2019 0x1418853a0
    static void transformLocalPoseToModelPose(int numTransforms, const short* parentIndices, const hkQsTransformf* __restrict poseLocal, hkQsTransformf* __restrict poseModelOut);
    // src: PC_PDB_2019 0x141886f40
    static void getAncestors(const hkaSkeleton& skeleton, short startBone, hkArray<short, hkContainerHeapAllocator>& bonesOut);
};

class BSUtilities
{
public:
    // src: PC_PDB_2019 0x141c93980
    static NiAVObject* GetObjectByName(NiAVObject* apScene, const BSFixedString& aName, bool bTestScenegraph, bool abDefer);
};

namespace hkAlgorithm
{
template <class T>
class less
{
public:
    bool operator()(const T& a, const T& b) const { return a < b; }
};

// src: PC_PDB_2019 0x141db1210
template <class T, class Less>
void quickSortRecursive(T* aArray, int aiLeft, int aiRight, Less aLess);

// Q14: stand-in for the Havok quickSort wrappers (sort only when there are two or more elements)
template <class T, class Less>
inline void quickSort(T* aArray, int aiNumElements, Less aLess)
{
    if (aiNumElements > 1)
        quickSortRecursive(aArray, 0, aiNumElements - 1, aLess);
}

template <class T>
inline void quickSort(T* aArray, int aiNumElements)
{
    quickSort(aArray, aiNumElements, less<T>());
}

// Q14: stand-in for the Havok sorted-list helper (keeps the first of each run of equal values, returns the new count)
template <class T>
int removeDuplicatesFromSortedList(T* aArray, int aiNumElements)
{
    int iLast = 0;
    if (aiNumElements != 0)
    {
        for (int i = 1; i < aiNumElements; ++i)
        {
            if (aArray[iLast] != aArray[i])
            {
                ++iLast;
                aArray[iLast] = aArray[i];
            }
        }
        ++iLast;
    }
    return iLast;
}
}

namespace BSClothUtils
{
// src: PDB 1.10.155 (base, virtual slots, the members, the size, 0x1c0)
class BSTransformSet : public hclTransformSet
{
public:
    struct DeformationBone
    {
        DeformationBone(unsigned int auiBoneIndex) : uiBoneIndex(auiBoneIndex)
        {
            PreviousStepTransform.setIdentity();
        }

        hkQsTransformf PreviousStepTransform;   // 0x0
        unsigned int uiBoneIndex;               // 0x30
    };

    BSTransformSet(NiAVObject& arRoot3d, const hkaSkeleton& arSkeleton,
                   const hkArray<unsigned short, hkContainerHeapAllocator>& arDeformedBoneIdxA, const char* apClothName,
                   hclClothInstance* apCloth, const NiTransform& arRootTransf, const BSFixedString& arClothAssetPath);

    virtual ~BSTransformSet();
    virtual hkResult notifyBeginAccess(const hclTransformSetUsage&);
    virtual hkResult notifyEndAccess();
    virtual void getDebugDisplayTransform(hkQsTransformf&) const;

    // Q14: TryGetParentSlot is a local helper. Separate the missing-parent sentinel from an empty map entry.
    bool TryGetParentSlot(short index, const NiPointer<NiAVObject>*& slot) const
    {
        if (index == -1)
            return false;
        slot = &BoneMap[index];
        return true;
    }

    hkRefPtr<const hkaSkeleton> spSkeleton;   // 0x30
    NiPointer<NiNode> spUnparentedClothNode;   // 0x38
    hkBitField TransformsWritten;              // 0x40
    hkBitField TransformsNeededForScaling;     // 0x58
    hkBitField TransformsToPredict;            // 0x70
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> BoneMap;   // 0x88
    BSTArray<NiPoint3A, BSTArrayHeapAllocator> SkinBoneScales;   // 0xa0
    BSTArray<unsigned short, BSTArrayHeapAllocator> SkinBoneScalesIndices;   // 0xb8
    BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> DeformationBoneChainA;   // 0xd0
    BSTArray<DeformationBone, BSTArrayHeapAllocator> DeformationBoneA;   // 0xe8
    hkArray<hkQsTransformf, hkContainerHeapAllocator> ReferencePoseFromRoot;   // 0x100
    hkArray<hkQsTransformf, hkContainerHeapAllocator> FrameTransforms;   // 0x110
    hkArray<hkQsTransformf, hkContainerHeapAllocator> LastClothUpdateResultTransforms;   // 0x120
    hkArray<hkQsTransformf, hkContainerHeapAllocator> ScaleFixupTransformsCache;   // 0x130
    hkQsTransformf PreviousRootTransform;   // 0x140
    NiPoint3A SimulationOffset;   // 0x170
    hclClothInstance* pCloth;   // 0x180
    unsigned int uiRootIdx;   // 0x188
    unsigned int uiNumSteps;   // 0x18c
    unsigned int uiStepCounter;   // 0x190
    BSClothLODLevel eTargetLodLevel;   // 0x194
    int AnimateStateIndex;   // 0x198
    int SimulateStateIndex;   // 0x19c
    int TransitionToSimulateStage;   // 0x1a0
    float fFrameDelta;   // 0x1a4
    float fStepLength;   // 0x1a8
    float fPreviousFrameRemainder;   // 0x1ac
    float fCurrentFrameRemainder;   // 0x1b0
    bool bFirstFrame;   // 0x1b4
    bool bFirstStep;   // 0x1b5
    bool bFirstStepInSimulate;   // 0x1b6
    bool bSettleOnTransitionToSim;   // 0x1b7
};
static_assert(sizeof(BSTransformSet::DeformationBone) == 0x40, "DeformationBone size");
static_assert(offsetof(BSTransformSet, BoneMap) == 0x88, "BSTransformSet::BoneMap");
static_assert(offsetof(BSTransformSet, PreviousRootTransform) == 0x140, "BSTransformSet::PreviousRootTransform");
static_assert(offsetof(BSTransformSet, pCloth) == 0x180, "BSTransformSet::pCloth");
static_assert(sizeof(BSTransformSet) == 0x1c0, "BSTransformSet size");
}

// src: PC_PDB_2019 0x141dab860
BSClothUtils::BSTransformSet::BSTransformSet(NiAVObject& arRoot3d, const hkaSkeleton& arSkeleton,
                                             const hkArray<unsigned short, hkContainerHeapAllocator>& arDeformedBoneIdxA,
                                             const char* apClothName, hclClothInstance* apCloth, const NiTransform& arRootTransf,
                                             const BSFixedString& arClothAssetPath)
    : hclTransformSet(),
      spSkeleton(&arSkeleton),
      DeformationBoneA(arDeformedBoneIdxA.getSize() * 2),
      SimulationOffset(NiPoint3::ZERO),
      pCloth(apCloth),
      uiRootIdx(0xffffffff),
      uiNumSteps(0),
      uiStepCounter(0),
      eTargetLodLevel(LOD_SIMULATED),
      AnimateStateIndex(-1),
      SimulateStateIndex(-1),
      TransitionToSimulateStage(-1),
      fFrameDelta(0.0f),
      fStepLength(0.0f),
      fPreviousFrameRemainder(0.0f),
      fCurrentFrameRemainder(0.0f),
      bFirstFrame(true),
      bFirstStep(true),
      bFirstStepInSimulate(false),
      bSettleOnTransitionToSim(false)
{
    AutoMemContext memContext(MC_HAVOK_SYSTEM, false, __FILE__, __LINE__);

    NI2HKNS(PreviousRootTransform, arRootTransf);

    m_transforms.setSize(arSkeleton.m_bones.getSize(), hkMatrix4f::getIdentity());
    FrameTransforms.setSize(m_transforms.getSize());
    LastClothUpdateResultTransforms.setSize(m_transforms.getSize());
    ScaleFixupTransformsCache.setSize(m_transforms.getSize());
    updateInverseTransposesOrthonormal();
    BoneMap.SetSize(arSkeleton.m_bones.getSize());
    SkinBoneScalesIndices.SetSize(arSkeleton.m_bones.getSize());
    for (unsigned short& boneScaleIdx : SkinBoneScalesIndices)
        boneScaleIdx = 0xffff;

    hkLocalBuffer<hkQsTransformf> modelPoseA(arSkeleton.m_bones.getSize());
    hkaSkeletonUtils::transformLocalPoseToModelPose(arSkeleton.m_bones.getSize(), arSkeleton.m_parentIndices.begin(), arSkeleton.m_referencePose.begin(), modelPoseA.begin());

    NiNode* pRootNode = arRoot3d.IsNode();
    hkLocalArray<short> ancestorA(arSkeleton.m_bones.getSize());
    unsigned int iAncestorCount = 0xffffffff;
    int iRootBoneIdx = -1;

    for (unsigned int i = 0; i < static_cast<unsigned int>(arSkeleton.m_bones.getSize()); ++i)
    {
        // Q14: read the name directly from the skeleton.
        BSFixedString boneNameFs(arSkeleton.m_bones[i].m_name.cString());
        NiAVObject* pBoneObj = BSUtilities::GetObjectByName(&arRoot3d, boneNameFs, true, false);
        if (pBoneObj)
        {
            BoneMap[i] = pBoneObj;
            ancestorA.clear();
            hkaSkeletonUtils::getAncestors(arSkeleton, static_cast<short>(i), ancestorA);
            if (static_cast<unsigned int>(ancestorA.getSize()) < iAncestorCount)
            {
                iAncestorCount = ancestorA.getSize();
                iRootBoneIdx = i;
            }
            if (i == 0 && pBoneObj->IsNode())
            {
                pRootNode = static_cast<NiNode*>(pBoneObj);
            }
        }
        else
        {
            if (arDeformedBoneIdxA.indexOf(static_cast<unsigned short>(i)) != -1)
            {
                // Q14: assign the new node directly before naming it through the map entry.
                BoneMap[i] = new NiNode(0);
                BoneMap[i]->SetName(boneNameFs);
            }
        }
    }

    for (const unsigned short boneIdx : arDeformedBoneIdxA)
    {
        // Q14: named reference to the parent table (changes how the later loops are compiled)
        const hkArray<short, hkContainerHeapAllocator>& rParentIndices = arSkeleton.m_parentIndices;
        const short parentIdx = rParentIndices[boneIdx];
        // Q14: check the returned slot and call IsNode through the indexed smart pointer.
        const NiPointer<NiAVObject>* parentSlot;
        NiNode* pParentNode = (TryGetParentSlot(parentIdx, parentSlot) && *parentSlot)
            ? BoneMap[parentIdx]->IsNode() : nullptr;
        if (pParentNode)
        {
            pParentNode->AttachChild(BoneMap[boneIdx], true);

            NiTransform localSpaceTransf;
            HK2NINS(localSpaceTransf, arSkeleton.m_referencePose[boneIdx]);
            BoneMap[boneIdx]->SetTranslate(localSpaceTransf.m_Translate);
            BoneMap[boneIdx]->SetRotate(localSpaceTransf.m_Rotate);

            NiNode* pBoneNode = BoneMap[boneIdx]->IsNode();
            if (arDeformedBoneIdxA.indexOf(static_cast<unsigned short>(parentIdx)) == -1 && pBoneNode)
                DeformationBoneChainA.Add(pBoneNode);
        }
        else
        {
            if (!spUnparentedClothNode)
            {
                spUnparentedClothNode = new NiNode(0);
                spUnparentedClothNode->SetName(BSFixedString(apClothName));
                if (pRootNode)
                {
                    pRootNode->AttachChild(spUnparentedClothNode, true);
                    DeformationBoneChainA.Add(spUnparentedClothNode);
                }
            }
            spUnparentedClothNode->AttachChild(BoneMap[boneIdx], true);

            NiTransform modelSpaceTransf;
            HK2NINS(modelSpaceTransf, modelPoseA[boneIdx]);
            BoneMap[boneIdx]->SetTranslate(modelSpaceTransf.m_Translate);
            BoneMap[boneIdx]->SetRotate(modelSpaceTransf.m_Rotate);
        }
    }

    hkArray<unsigned short, hkContainerTempAllocator> bonesToAdd;
    bonesToAdd.reserve(DeformationBoneA.QAllocSize());
    for (const unsigned short boneIdx : arDeformedBoneIdxA)
    {
        const short parentIdx = arSkeleton.m_parentIndices[boneIdx];
        if (parentIdx != -1)
            bonesToAdd.pushBack(static_cast<unsigned short>(parentIdx));
        bonesToAdd.pushBack(boneIdx);
    }
    hkAlgorithm::quickSort(bonesToAdd.begin(), bonesToAdd.getSize());

    const int uiNumUniqueBones = hkAlgorithm::removeDuplicatesFromSortedList(bonesToAdd.begin(), bonesToAdd.getSize());
    for (int i = 0; i < uiNumUniqueBones; ++i)
    {
        DeformationBoneA.Push(DeformationBone(bonesToAdd[i]));
    }

    uiRootIdx = iRootBoneIdx;
    if (static_cast<int>(uiRootIdx) != -1)
    {
        // Q14: named reference to the array (the game keeps its address in one register for the resize and the loop)
        hkArray<hkQsTransformf, hkContainerHeapAllocator>& rPoses = ReferencePoseFromRoot;
        rPoses.setSize(arSkeleton.m_bones.getSize());
        for (unsigned int i = 0; i < static_cast<unsigned int>(arSkeleton.m_bones.getSize()); ++i)
        {
            SetRelativePose(rPoses[i], modelPoseA[uiRootIdx], modelPoseA[i]);
        }
    }
    else
    {
        ReferencePoseFromRoot.setSize(arSkeleton.m_bones.getSize(), hkQsTransformf::getIdentity());
    }

    hclTransformSetUsage transformUsage;
    transformUsage.m_perComponentTransformTrackers.setSize(2);
    if (pCloth && pCloth->m_clothData && pCloth->m_clothData->m_clothStateDatas.getSize() != 0)
    {
        transformUsage = pCloth->m_clothData->m_clothStateDatas[0]->m_usedTransformSets[0].m_transformSetUsage;
        for (int i = 1; i < pCloth->m_clothData->m_clothStateDatas.getSize(); ++i)
        {
            const hclClothState* pOtherState = pCloth->m_clothData->m_clothStateDatas[i];
            // Q14: name the tracker array so the component index uses the same base in each merge.
            const auto& otherTrackers = pOtherState->m_usedTransformSets[0].m_transformSetUsage.m_perComponentTransformTrackers;
            for (int c = 0; c < 2; ++c)
            {
                transformUsage.m_perComponentTransformTrackers[c].m_read.orWith(otherTrackers[c].m_read);
                transformUsage.m_perComponentTransformTrackers[c].m_written.orWith(otherTrackers[c].m_written);
                transformUsage.m_perComponentTransformTrackers[c].m_readBeforeWrite.orWith(otherTrackers[c].m_readBeforeWrite);
            }
        }
    }

    TransformsWritten = transformUsage.m_perComponentTransformTrackers[0].m_written;
    TransformsNeededForScaling = transformUsage.m_perComponentTransformTrackers[0].m_read;
    TransformsNeededForScaling.orWith(transformUsage.m_perComponentTransformTrackers[1].m_read);
    for (int i = 0; i < m_transforms.getSize(); ++i)
    {
        if (TransformsWritten.get(i))
        {
            const short parentIdx = spSkeleton->m_parentIndices[i];
            if (parentIdx != -1 && !TransformsWritten.get(parentIdx))
                TransformsNeededForScaling.set(parentIdx);
        }
    }
    TransformsToPredict = TransformsWritten;
    for (int i = 0; i < m_transforms.getSize(); ++i)
    {
        if (TransformsWritten.get(i))
        {
            const short parentIdx = spSkeleton->m_parentIndices[i];
            if (parentIdx != -1)
                TransformsToPredict.set(parentIdx);
        }
    }

    if (pCloth && pCloth->m_clothData)
    {
        for (int i = 0; i < pCloth->m_clothData->m_clothStateDatas.getSize(); ++i)
        {
            const hclClothState* pState = pCloth->m_clothData->m_clothStateDatas[i];
            if (pState->m_name.cString() && hkString::strCmp(pState->m_name.cString(), "Animate") == 0)
                AnimateStateIndex = i;
            else if (pState->m_name.cString() && hkString::strCmp(pState->m_name.cString(), "Simulate") == 0)
                SimulateStateIndex = i;
        }
    }
}
