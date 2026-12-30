#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "MemoryManager.h"
#include "types/ScrapHeap.h"


template <typename T> class hkFixedArray {
public:
    __forceinline T* begin() { return m_data; }
protected:
    __forceinline hkFixedArray() {}
    hkPadSpu<T*> m_data;
    hkPadSpu<int> m_size;
};
// __forceinline on the constructor and destructor: the game inlines the lifo-stack allocation and release (the
// hkLifoAllocator slab test and the slowBlockFree call sit in the listing); the SDK's own hkLocalBuffer is inline.
template <typename T> class hkLocalBuffer : public hkFixedArray<T> {
public:
    __forceinline hkLocalBuffer(int capacity, const char* what = 0)
    {
        this->m_data = hkAllocateStack<T>(capacity);
        this->m_size = capacity;
    }
    __forceinline ~hkLocalBuffer() { hkDeallocateStack(this->m_data.val(), this->m_size); }
};
class hkBitField {
public:
    hkBitField() : m_numBits(0) {}
    hkArray<hkUint32> m_words;
    int m_numBits;
};

// Private stand-ins (Q5 debt): the kit's hkbGeneratorOutput.h declares Tracks only.
class hkbGeneratorOutput {
public:
    enum { NUM_TRACKS = 21 };
    struct Tracks;
};

class hkbBehaviorGraph;
extern int hkbBehaviorGraph_getNumAttributes(const hkbBehaviorGraph* self);   // hkbBehaviorGraph::getNumVariables

class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<char> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<hkFloat32> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
};
class hkbRagdollInterface : public hkReferencedObject {
public:
    virtual bool isInWorld() const;
    virtual void clone();
    virtual void scaleBy();
    virtual void getRigidBodyOfBone();
    virtual void getConstraintOfBone();
    virtual void updateConstraints();
    virtual const hkaSkeleton* getSkeleton() const;
};
class hkbCharacterSetup {
public:
    char mapperData[0x20];
    hkaSkeleton* m_animationSkeleton;
};
class hkbCharacter {
public:
    char pad00[0x48];
    hkbRagdollInterface* m_ragdollInterface;
    char pad50[0x78 - 0x50];
    hkbCharacterSetup* m_setup;
};

class hkbGeneratorOutputUtils {
public:
    struct TrackInfo {
        hkInt16 m_capacity;
        hkInt16 m_elementSizeBytes;
        hkInt8 m_flags;
        hkInt8 m_type;
    };
    static void initTrackInfos(int numBones, int numRagdollBones, int numAttributes, int numHands, int numFloatSlots,
                               int numTracks, TrackInfo* trackInfos, const hkBitField& enabledTracks = hkBitField());
    static int computeTrackBufferSizeBytes(int numTracks, TrackInfo* trackInfos);
    static void initTracks(int numBytes, int numTracks, const TrackInfo* trackInfos, hkbGeneratorOutput::Tracks* tracks);
};

namespace {
// The scrap-heap track buffer of a temporary generator output.
struct BShkbAutoScrapTracks {
    hkbGeneratorOutput::Tracks* pTracks;
    bool bExternal;
};
}

// src: PC_PDB_2019 0x141632ef0
// Departs from the PDB (a constructor, BShkbAutoScrapTracks::BShkbAutoScrapTracks in an anonymous namespace, whose
// unit-specific decoration the checker cannot bind): written as the free function BShkbAutoScrapTracks_ctor taking the object
// first, as the pack names it. It returns this, as the constructor does (the listing ends with mov rax, rdi).
BShkbAutoScrapTracks* BShkbAutoScrapTracks_ctor(BShkbAutoScrapTracks* self, const hkbCharacter& arCharacter, const hkbBehaviorGraph& arGraph,
                   void* pWorkingMemory)
{
    const int numRagdollBones =
        arCharacter.m_ragdollInterface ? (hkInt16)arCharacter.m_ragdollInterface->getSkeleton()->m_bones.getSize() : 0;
    const int numVariables = hkbBehaviorGraph_getNumAttributes(&arGraph);
    int numBones = 0;
    int numFloatSlots = 0;
    if (arCharacter.m_setup && arCharacter.m_setup->m_animationSkeleton) {
        numBones = arCharacter.m_setup->m_animationSkeleton->m_bones.getSize();
        numFloatSlots = arCharacter.m_setup->m_animationSkeleton->m_floatSlots.getSize();
    }
    hkLocalBuffer<hkbGeneratorOutputUtils::TrackInfo> trackInfos(hkbGeneratorOutput::NUM_TRACKS);
    hkbGeneratorOutputUtils::initTrackInfos(numBones, numRagdollBones, numVariables, 0, numFloatSlots,
                                            hkbGeneratorOutput::NUM_TRACKS, trackInfos.begin());
    const int numBytes =
        hkbGeneratorOutputUtils::computeTrackBufferSizeBytes(hkbGeneratorOutput::NUM_TRACKS, trackInfos.begin());
    const int numQuads = numBytes >> 4;
    if (!pWorkingMemory) {
        self->bExternal = false;
        ScrapHeap* pHeap = MemoryManager::Instance().GetThreadScrapHeap();
        self->pTracks = static_cast<hkbGeneratorOutput::Tracks*>(pHeap->Allocate(sizeof(hkVector4f) * numQuads, 16));
    } else {
        self->pTracks = static_cast<hkbGeneratorOutput::Tracks*>(pWorkingMemory);
        self->bExternal = true;
    }
    hkbGeneratorOutputUtils::initTracks(numBytes, hkbGeneratorOutput::NUM_TRACKS, trackInfos.begin(), self->pTracks);
    return self;
}
