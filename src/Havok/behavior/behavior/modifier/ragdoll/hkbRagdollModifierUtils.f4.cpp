// Functions of Havok/behavior/behavior/modifier/ragdoll/hkbRagdollModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fccd90  Havok/behavior/behavior/modifier/ragdoll/hkbRagdollModifierUtils.cpp:358
template <class T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity) throw()
    {
        m_initialCapacity = capacity;
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    }
    __forceinline ~hkLocalArray() throw()
    {
        if (m_localMemory == this->m_data)
        {
            this->m_size = 0;
        }
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

template <class T>
class hkLocalBuffer
{
public:
    __forceinline hkLocalBuffer(int n) throw() : m_size(n) { m_data = hkAllocateStack<T>(n); }
    __forceinline ~hkLocalBuffer() throw() { hkDeallocateStack<T>(m_data, m_size); }
    T* m_data;
    int m_size;
};

extern void hkMapBase_ctor_uint64(void* self, void* buffer, int sizeInBytes) throw();

class hkInfoIndexMap : public hkPointerMap<int, int>
{
public:
    __forceinline hkInfoIndexMap() : hkPointerMap<int, int>(UNINITIALIZED) {}
};

namespace hkAlgorithm
{
template <class T>
class less
{
public:
    bool operator()(const T&, const T&) const;
};
template <class T, class Less>
void quickSortRecursive(T*, int, int, Less);
template <class T, class Less>
inline void quickSort(T* data, int size, Less less)
{
    if (size > 1)
    {
        quickSortRecursive(data, 0, size - 1, less);
    }
}
template <class T>
inline void quickSort(T* data, int size)
{
    quickSort(data, size, less<T>());
}
} // namespace hkAlgorithm

class hkbGeneratorOutput
{
public:
    struct TrackHeader
    {
        short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
        float m_onFraction;
        signed char m_flags, m_type;
    };
    struct Tracks
    {
        int m_numBytes, m_numTracks;
        char masterAlignment[8];
        TrackHeader m_trackHeaders[1];
    }* m_tracks;
    bool trackExists(int id) const { return m_tracks->m_numTracks > id && !(m_tracks->m_trackHeaders[id].m_flags & 16); }

    class ConstTrack
    {
    public:
        ConstTrack(TrackHeader* header, char* data) : m_header(header), m_data(data) {}
        TrackHeader* m_header;
        char* m_data;
    };
    class Track : public ConstTrack
    {
    public:
        Track(TrackHeader* header, char* data) : ConstTrack(header, data) {}
    };
    Track accessTrack(int id)
    {
        TrackHeader* header = &(m_tracks->m_trackHeaders[id]);
        char* data = reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[id].m_dataOffset;
        return Track(header, data);
    }
};

class hkbGeneratorOutputUtils
{
public:
    static void overlaySparseTrack(const hkbGeneratorOutput::ConstTrack& trackIn, hkbGeneratorOutput::Track& trackInOut);
};

class hkbBoneIndexArray : public hkReferencedObject
{
public:
    char m_pad[0x30 - sizeof(hkReferencedObject)];
    hkArray<hkInt16> m_boneIndices;
};

class hkbKeyframeBonesModifier
{
public:
    struct KeyframeInfo
    {
        hkVector4f m_keyframedPosition;
        hkQuaternionf m_keyframedRotation;
        hkInt16 m_boneIndex;
        hkBool m_isValid;
    };
    char m_pad[0x58];
    hkArray<KeyframeInfo> m_keyframeInfo;
    hkbBoneIndexArray* m_keyframedBonesList;
};

class hkbRagdollModifierUtils
{
public:
    static void keyframeBonesModifierModify(const hkbKeyframeBonesModifier& mod, hkbGeneratorOutput& inOut);
};

// src: PC_PDB_2019 0x141fccd90
void hkbRagdollModifierUtils::keyframeBonesModifierModify(const hkbKeyframeBonesModifier& mod, hkbGeneratorOutput& inOut)
{
    if (inOut.trackExists(0x12))
    {
        hkbGeneratorOutput::Track trackInOut = inOut.accessTrack(0x12);
        const int numPalette = trackInOut.m_header->m_capacity;
        if (numPalette == 0)
        {
            return;
        }
        const int numKeyframed = (mod.m_keyframeInfo.getSize() < numPalette) ? mod.m_keyframeInfo.getSize() : numPalette;
        if (numKeyframed > 0)
        {
            const int dataBytes = (trackInOut.m_header->m_elementSizeBytes * numPalette + 15) & ~15;
            hkLocalBuffer<char> bufferStorage(dataBytes + numPalette);
            char* buffer = bufferStorage.m_data;
            hkQsTransformf* transforms = reinterpret_cast<hkQsTransformf*>(buffer);
            hkUint8* boneIdx = reinterpret_cast<hkUint8*>(transforms + numPalette);
            const int mapBytes = hkPointerMap<int, int>::getSizeInBytesFor(numPalette);
            hkLocalBuffer<char> mapStorage(mapBytes);
            char* mapBuffer = mapStorage.m_data;
            hkInfoIndexMap boneIndexToIndexMap;
            hkMapBase_ctor_uint64(&boneIndexToIndexMap, mapBuffer, mapBytes);
            hkLocalArray<int> boneIndicesArray(numPalette);
            for (int i = 0; i < numKeyframed; i++)
            {
                const hkbKeyframeBonesModifier::KeyframeInfo& info = mod.m_keyframeInfo[i];
                if (info.m_isValid)
                {
                    boneIndicesArray.pushBackUnchecked(info.m_boneIndex);
                    boneIndexToIndexMap.insert(info.m_boneIndex, i);
                }
            }
            const int numBones = boneIndicesArray.getSize();
            if (numBones > 0)
            {
                hkAlgorithm::quickSort(boneIndicesArray.begin(), numBones);
                for (int i = 0; i < numBones; i++)
                {
                    const int infoIndex = boneIndexToIndexMap.getWithDefault(boneIndicesArray[i], -1);
                    const hkbKeyframeBonesModifier::KeyframeInfo& info = mod.m_keyframeInfo[infoIndex];
                    transforms[i].m_rotation = info.m_keyframedRotation;
                    transforms[i].m_translation = info.m_keyframedPosition;
                    transforms[i].m_scale.set(1.0f, 1.0f, 1.0f, 0.0f);
                    boneIdx[i] = static_cast<hkUint8>(info.m_boneIndex);
                }
                hkbGeneratorOutput::TrackHeader header;
                header.m_capacity = numPalette;
                header.m_numData = numBones;
                header.m_dataOffset = 0;
                header.m_elementSizeBytes = 0x30;
                header.m_onFraction = 1.0f;
                header.m_flags = 8;
                header.m_type = 1;
                hkbGeneratorOutput::ConstTrack trackIn(&header, buffer);
                hkbGeneratorOutputUtils::overlaySparseTrack(trackIn, trackInOut);
                trackInOut.m_header->m_onFraction = 1.0f;
            }
        }
    }
    if (inOut.trackExists(0x11))
    {
        hkbGeneratorOutput::Track trackInOut = inOut.accessTrack(0x11);
        if (trackInOut.m_header->m_numData > 0)
        {
            const int capacity = trackInOut.m_header->m_capacity;
            float* weights = reinterpret_cast<float*>(trackInOut.m_data);
            for (unsigned int i = 0; static_cast<int>(i) <= capacity - 1; i++)
            {
                weights[i] = 0.0f;
            }
            const int numBones = (mod.m_keyframedBonesList == 0) ? 0 : mod.m_keyframedBonesList->m_boneIndices.getSize();
            for (int i = 0; i < numBones; i++)
            {
                const int bone = mod.m_keyframedBonesList->m_boneIndices[i];
                if (bone >= 0 && bone < capacity)
                {
                    weights[bone] = 1.0f;
                }
            }
            trackInOut.m_header->m_onFraction = 1.0f;
        }
    }
}
