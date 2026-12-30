#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkbGeneratorOutput.h"

template <class T> class hkLocalBuffer
{
  public:
    __forceinline hkLocalBuffer(int n)
    {
        m_data = hkAllocateStack<T>(n);
        m_size = n;
    }
    __forceinline ~hkLocalBuffer() { hkDeallocateStack<T>(m_data, m_size); }
    T* m_data;
    int m_size;
};

struct hkbGeneratorOutput::Tracks
{
    struct TrackHeader
    {
        short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
        float m_onFraction;
        signed char m_flags, m_type;
    };
    int m_numBytes, m_numTracks;
    char m_unused[8];
    TrackHeader m_trackHeaders[1];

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
};

static inline bool trackExists(const hkbGeneratorOutput& output, int id)
{
    return output.m_tracks->m_numTracks > id && !(output.m_tracks->m_trackHeaders[id].m_flags & 16);
}

static inline hkbGeneratorOutput::Tracks::Track accessTrack(hkbGeneratorOutput& output, int id)
{
    hkbGeneratorOutput::Tracks::TrackHeader* header = &(output.m_tracks->m_trackHeaders[id]);
    char* data = reinterpret_cast<char*>(output.m_tracks) + output.m_tracks->m_trackHeaders[id].m_dataOffset;
    return hkbGeneratorOutput::Tracks::Track(header, data);
}

// Both arguments are track views, with the input first and the writable destination second.
extern void hkbGeneratorOutputUtils_overlayPaletteTrack(const hkbGeneratorOutput::Tracks::ConstTrack& trackIn,
                          hkbGeneratorOutput::Tracks::Track& trackInOut);

// The bone index fill takes an integer byte value as its second argument.
extern void hkString_memSet(void* buf, int val, int n);
// The mode copy takes a source address as its second argument and copies eight bytes.
extern void hkString_memCpy(void* dst, const void* src, int n);
extern void hkMapBase_ctor_uint64(void* self, void* buffer, int sizeInBytes);

class hkInfoIndexMap : public hkPointerMap<int, int>
{
  public:
    __forceinline hkInfoIndexMap() : hkPointerMap<int, int>(UNINITIALIZED) {}
};

union WeightKey {
    hkReal weight;
    int bits;
    WeightKey(hkReal value) : weight(value) {}
};

struct __declspec(align(16)) hkbPoweredRagdollControlData
{
    union {
        struct
        {
            hkReal m_maxForce, m_tau, m_damping, m_proportionalRecoveryVelocity, m_constantRecoveryVelocity;
        } m_parameters;
        __m128 m_rows[2];
    };
};

class hkbBoneIndexArray : public hkReferencedObject
{
  public:
    char m_bindable[0x30 - sizeof(hkReferencedObject)];
    hkArray<hkInt16> m_boneIndices;
};

class hkbBoneWeightArray : public hkReferencedObject
{
  public:
    char m_bindable[0x30 - sizeof(hkReferencedObject)];
    hkArray<hkReal> m_boneWeights;
};

struct hkbWorldFromModelModeData
{
    hkInt16 m_poseMatchingBone0, m_poseMatchingBone1, m_poseMatchingBone2;
    hkInt8 m_mode;
};

class __declspec(align(16)) hkbPoweredRagdollControlsModifier
{
  public:
    char m_modifier[0x60];
    hkbPoweredRagdollControlData m_controlData;
    hkRefPtr<hkbBoneIndexArray> m_bones;
    hkbWorldFromModelModeData m_worldFromModelModeData;
    hkRefPtr<hkbBoneWeightArray> m_boneWeights;
    hkReal m_animationBlendFraction;
    int getNumWeights() const
    {
        if (!m_boneWeights)
            return 0;
        return m_boneWeights->m_boneWeights.getSize();
    }
    int getNumBones() const
    {
        if (!m_bones)
            return 0;
        return m_bones->m_boneIndices.getSize();
    }
};

class hkbRagdollModifierUtils
{
  public:
    static void poweredRagdollControlsModifierModify(const hkbPoweredRagdollControlsModifier& mod,
                                                     hkbGeneratorOutput& inOut);

  private:
    static void setRealTrackData(hkbGeneratorOutput& inOut, int track, hkReal trackData);
};

// src: PC_PDB_2019 0x141fcc500
void hkbRagdollModifierUtils::poweredRagdollControlsModifierModify(
    const hkbPoweredRagdollControlsModifier& mod, hkbGeneratorOutput& inOut)
{
    const int numBones = mod.getNumBones();
    const int numWeights = mod.getNumWeights();
    if (trackExists(inOut, 0xf))
    {
        int numData = 0;
        hkbGeneratorOutput::Tracks::Track trackInOut = accessTrack(inOut, 0xf);
        const int numPalette = trackInOut.m_header->m_capacity;
        if (numPalette == 0)
        {
            return;
        }
        const int dataBytes = (trackInOut.m_header->m_elementSizeBytes * numPalette + 15) & ~15;
        hkLocalBuffer<char> bufferStorage(dataBytes + numPalette);
        char* buffer = bufferStorage.m_data;
        hkbPoweredRagdollControlData* palette = reinterpret_cast<hkbPoweredRagdollControlData*>(buffer);
        hkUint8* boneIdx = reinterpret_cast<hkUint8*>(buffer + dataBytes);
        if (numWeights > 0)
        {
            const int n = (numWeights < numPalette) ? numWeights : numPalette;
            const int mapBytes = hkPointerMap<int, int>::getSizeInBytesFor(n);
            hkLocalBuffer<char> mapStorage(mapBytes);
            hkInfoIndexMap weightToPaletteIndex;
            hkMapBase_ctor_uint64(&weightToPaletteIndex, mapStorage.m_data, mapBytes);
            hkLocalBuffer<hkReal> uniqueWeights(n + 1);
            if (n < numPalette)
            {
                uniqueWeights.m_data[0] = 1.0f;
                weightToPaletteIndex.insert(WeightKey(uniqueWeights.m_data[0]).bits, 0);
                numData = 1;
            }
            for (int i = 0; i < n; i++)
            {
                const hkReal weight = mod.m_boneWeights->m_boneWeights[i];
                if (!weightToPaletteIndex.isValid(weightToPaletteIndex.findKey(*reinterpret_cast<const int*>(&weight))))
                {
                    uniqueWeights.m_data[numData] = weight;
                    weightToPaletteIndex.insert(WeightKey(weight).bits, numData);
                    numData++;
                }
            }
            if (numData > 0)
            {
                for (int i = 0; i < numData; i++)
                {
                    palette[i] = mod.m_controlData;
                    palette[i].m_parameters.m_maxForce *= uniqueWeights.m_data[i];
                }
                for (int i = 0; i < numPalette; i++)
                {
                    hkReal weight = 1.0f;
                    if (i < n)
                    {
                        weight = mod.m_boneWeights->m_boneWeights[i];
                    }
                    boneIdx[i] =
                        static_cast<hkUint8>(weightToPaletteIndex.getWithDefault(WeightKey(weight).bits, -1));
                }
            }
        }
        else
        {
            palette[0] = mod.m_controlData;
            numData = 1;
            hkString_memSet(boneIdx, numBones ? -1 : 0, numPalette);
            for (int i = 0; i < numBones; i++)
            {
                const hkInt16 bone = mod.m_bones->m_boneIndices[i];
                if (bone < numPalette)
                {
                    boneIdx[bone] = 0;
                }
            }
        }
        if (numData > 0)
        {
            hkbGeneratorOutput::Tracks::TrackHeader header;
            header.m_capacity = static_cast<hkInt16>(numPalette);
            header.m_dataOffset = 0;
            header.m_elementSizeBytes = 0x20;
            header.m_flags = 4;
            header.m_type = 0;
            header.m_numData = static_cast<hkInt16>(numData);
            header.m_onFraction = 1.0f;
            hkbGeneratorOutput::Tracks::ConstTrack trackIn(&header, buffer);
            hkbGeneratorOutputUtils_overlayPaletteTrack(trackIn, trackInOut);
            trackInOut.m_header->m_onFraction = 1.0f;
        }
    }
    if (trackExists(inOut, 0x10) && mod.m_worldFromModelModeData.m_mode != 3)
    {
        hkbGeneratorOutput::Tracks::Track trackInOut = accessTrack(inOut, 0x10);
        hkString_memCpy(trackInOut.m_data, &mod.m_worldFromModelModeData, 8);
        trackInOut.m_header->m_onFraction = 1.0f;
    }
    setRealTrackData(inOut, 0x13, mod.m_animationBlendFraction);
}
