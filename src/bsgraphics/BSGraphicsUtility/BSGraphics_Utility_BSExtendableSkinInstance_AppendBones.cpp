#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <new>
#include "NiPoint3A.h"
#include "BSFixedString.h"
#include "NiObjectNET.h"
#include "NiPointer.h"

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x141d2f810 (function name, parameter names and the local spolddata)
// src: PDB 1.10.155 (class, struct, member, method and parameter names, bases, layouts and template arguments of the
// stand-in types; untouched ranges are gaps named by their offset)

class NiAVObject;
class NiUpdateData;
class PerformOpFunc;
class NiAlphaProperty;
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;




// src: PDB 1.10.155 (base, the destructor, virtual slots 40 to 46 with their parameters, m_pkParent, m_kWorld; the
// size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);

    NiNode* m_pkParent;                              // 28
    uint8_t unknown030[0x40];
    NiTransform m_kWorld;                            // 70
    uint8_t unknown0b0[0x70];
};

// src: PDB 1.10.155 (member, QBuffer with the body of the game's own copy; the size, 0x10)
class BSTAlignedHeapArrayAllocatorBase
{
public:
    void* QBuffer() { return pBuffer; }
    const void* QBuffer() const { return pBuffer; }

    void* pBuffer;
    unsigned int iAllocSize;
    uint8_t unknown00c[4];
};

// src: PDB 1.10.155 (the nested allocator and its base); the nested class is defined out of class, as the lint
// otherwise compares its bare name with another shared header's
template <unsigned int ByteAlignment>
struct BSTAlignedHeapArrayAllocator
{
    class Allocator;
};

// src: PDB 1.10.155 (the nested allocator and its base)
template <unsigned int ByteAlignment>
class BSTAlignedHeapArrayAllocator<ByteAlignment>::Allocator : public BSTAlignedHeapArrayAllocatorBase
{
};

// src: PDB 1.10.155 (class template, QSize, operator[] with their parameters)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }
};

namespace BSSkin
{
    class BoneData;

    // src: PDB 1.10.155 (members; the size, 0x50)
    struct BoundTransform
    {
        NiBound Bound;         // 00
        NiTransform Transform; // 10
    };

    // src: PC_PDB_2019 0x141bb4920 (the constructor and its parameter), 0x141d30590 (Set and its parameters);
    // src: PDB 1.10.155 (base, the destructor, operator[] and its parameter, member; the size, 0x28)
    class BoneData : public NiObject
    {
    public:
        BoneData(unsigned int auiSize);
        virtual ~BoneData();

        const BoundTransform& operator[](unsigned int auiIndex) const { return DataA[auiIndex]; }

        void Set(unsigned int auiIndex, const NiBound& arBound, const NiTransform& arTrans);

        BSTArray<BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator> DataA;   // 10
    };
}


namespace BSSkin
{

    // src: PC_PDB_2019 0x141bb3860 (SetNumBones and its parameter); src: PDB 1.10.155 (base, the destructor,
    // members; the size, 0xc0)
    class Instance : public NiObject
    {
    public:
        virtual ~Instance();

    protected:
        void SetNumBones(unsigned int auiBones);

    public:
        BSTArray<const NiAVObject*, BSTArrayHeapAllocator> BoneA;        // 10
        BSTArray<const NiTransform*, BSTArrayHeapAllocator> BoneTransA;   // 28
        NiPointer<BoneData> spBoneData;                                  // 40
        const NiAVObject* pRootParent;                                   // 48
        NiPoint3A* pScaleA;                                              // 50
        ::BSSpinLock ProcessingBonesLock;                                 // 58
        NiTransform kPivotOriginOffset;                                  // 60
        void* pvBoneMatrices;                                            // a0
        void* pvPrevBoneMatrices;                                        // a8
        unsigned int uiNumMatrices;                                      // b0
        unsigned int uiNumRegisters;                                     // b4
        unsigned int uiAllocatedSize;                                    // b8
        unsigned int uiFrameID;                                          // bc
    };
}

namespace BSGraphics
{
    namespace Utility
    {
        // src: PDB 1.10.155 (base; the size, 0xc0)
        class BSExtendableSkinInstance : public BSSkin::Instance
        {
        public:
            void AppendBones(const BSTArray<const NiAVObject*, BSTArrayHeapAllocator>& aNewBones,
                             const BSSkin::BoneData& aNewBoneData);
        };
    }
}

// src: PC_PDB_2019 0x141d2f810
void BSGraphics::Utility::BSExtendableSkinInstance::AppendBones(
    const BSTArray<const NiAVObject*, BSTArrayHeapAllocator>& aNewBones, const BSSkin::BoneData& aNewBoneData)
{
    unsigned int uiOldBoneCount = BoneA.QSize();
    unsigned int uiTotalBoneCount = uiOldBoneCount + aNewBones.QSize();
    if (spBoneData)
    {
        NiPointer<BSSkin::BoneData> spolddata = spBoneData;
        spBoneData = new BSSkin::BoneData(uiTotalBoneCount);
        for (unsigned int uiBoneIndex = 0; uiBoneIndex < uiOldBoneCount; ++uiBoneIndex)
            spBoneData->Set(uiBoneIndex, (*spolddata)[uiBoneIndex].Bound, (*spolddata)[uiBoneIndex].Transform);
    }
    SetNumBones(uiTotalBoneCount);
    for (unsigned int uiBoneIndex = uiOldBoneCount; uiBoneIndex < uiTotalBoneCount; ++uiBoneIndex)
    {
        BoneA[uiBoneIndex] = aNewBones[uiBoneIndex - uiOldBoneCount];
        BoneTransA[uiBoneIndex] = &aNewBones[uiBoneIndex - uiOldBoneCount]->m_kWorld;
        spBoneData->Set(uiBoneIndex, aNewBoneData[uiBoneIndex - uiOldBoneCount].Bound,
                        aNewBoneData[uiBoneIndex - uiOldBoneCount].Transform);
    }
}
