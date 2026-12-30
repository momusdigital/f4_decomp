// Functions of gamebryo/corelibs/nimain/NiSkinData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include <string.h>

// @f4 0x141bcc810  gamebryo/corelibs/nimain/NiSkinData.cpp:255
struct NiBinaryStream {
    struct Methods {
        void* unknown[5];
        size_t (*read)(NiBinaryStream*, void*, size_t);
    };

    const Methods* methods;
    size_t m_uiAbsoluteCurrentPos;

    template<class T>
    void Read(T& value) {
        m_uiAbsoluteCurrentPos += methods->read(this, &value, sizeof(value));
    }
};

struct NiStream {
    uint8_t streamHeader[0xc];
    char streamName[260];
    uint8_t headerState[0xf4];
    uint32_t userVersion;
    char sourceName[260];
    uint8_t objectState[0x8c];
    NiBinaryStream* input;
    uint8_t loadState[0x148];
    uint32_t error;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int*);

struct NiAllocator {
    static void* operator new[](size_t bytes) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(bytes, 0, false);
    }
};


void NiObject_LoadBinary(NiObject*, NiStream&);
void NiTransform_LoadBinary(NiTransform*, NiStream&);
void NiBound_LoadBinary(NiBound*, NiStream&);
void NiStream_SetLastError(NiStream*, uint32_t);
int FormatTextBuffer(char* out, size_t length, const char* format, ...);
extern const char str_Meshes_Creatures_Rat_mange_NIF[], str_s_s_contains_old_skin_info_and_needs_to[], str_s_contains_old_skin_info_and_needs_to_be[], str_Old_Version[];
extern void (*NiMessageBox_ms_pfnMessageBox)(const char* message, const char* caption, bool);

struct BoneVertexWeight : NiAllocator {
    uint16_t index;
    float weight;
    BoneVertexWeight() : index(0), weight(0.0f) {}
};
struct BoneData;
void NiSkinData_BoneData_ctor(BoneData*);
struct BoneData : NiAllocator {
    NiTransform skinToBone;
    NiBound bound;
    BoneVertexWeight* weights;
    uint16_t numVertices;
    BoneData() { NiSkinData_BoneData_ctor(this); }
};
struct NiSkinData : NiObject {
    NiTransform rootTransform;
    BoneData* bones;
    uint32_t numBones;
    void LoadBinary(NiStream& stream);
};

static_assert(sizeof(BoneData) == 0x60, "bone record stride");
static_assert(offsetof(NiStream, userVersion) == 0x204, "user version offset");
static_assert(offsetof(NiStream, input) == 0x398, "input offset");
static_assert(offsetof(NiStream, error) == 0x4e8, "stream error offset");

// src: NiSkinData RTTI and stream virtual slot. The legacy diagnostics reference
// a named mesh exception and two constant format strings in the image.
void NiSkinData::LoadBinary(NiStream& stream)
{
    NiObject_LoadBinary(this, stream);
    NiTransform_LoadBinary(&rootTransform, stream);
    stream.input->Read(numBones);
    bones = new BoneData[numBones];
    bool hasWeights;
    stream.input->Read(hasWeights);

    if (stream.userVersion < 11 && !stream.error && numBones &&
        _stricmp(stream.sourceName, str_Meshes_Creatures_Rat_mange_NIF) != 0) {
        NiStream_SetLastError(&stream, 3);
        char message[512];
        if (*stream.streamName)
            FormatTextBuffer(message, sizeof(message), str_s_s_contains_old_skin_info_and_needs_to, stream.streamName, stream.sourceName);
        else
            FormatTextBuffer(message, sizeof(message), str_s_contains_old_skin_info_and_needs_to_be, stream.sourceName);
        if (NiMessageBox_ms_pfnMessageBox)
            NiMessageBox_ms_pfnMessageBox(message, str_Old_Version, false);
    }

    for (uint32_t i = 0; i < numBones; ++i) {
        BoneData& bone = bones[i];
        NiTransform_LoadBinary(&bone.skinToBone, stream);
        NiBound_LoadBinary(&bone.bound, stream);
        stream.input->Read(bone.numVertices);
        if (hasWeights) {
            bone.weights = new BoneVertexWeight[bone.numVertices];
            for (uint32_t j = 0; j < bone.numVertices; ++j) {
                BoneVertexWeight& vertex = bone.weights[j];
                stream.input->Read(vertex.index);
                stream.input->Read(vertex.weight);
            }
        } else {
            bone.weights = 0;
        }
    }
}
