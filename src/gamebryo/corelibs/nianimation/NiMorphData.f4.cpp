// Functions of gamebryo/corelibs/nianimation/NiMorphData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"
#include "NiObject.h"

// @f4 0x141c3f690  gamebryo/corelibs/nianimation/NiMorphData.cpp:169
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// src: reasoned name, a binary input stream with a running byte position
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void Seek(int offset);
    virtual void GetPosition();
    virtual void SetPosition();
    virtual void SetEndianSwap();
    virtual size_t Read(void* buffer, unsigned int size);

    size_t m_uiAbsoluteCurrentPos;
};

class NiStream;

// src: reasoned name, a stream that loads serialized scene objects
class NiStream
{
public:
    void Read(void* buffer, unsigned int size)
    {
        NiBinaryStream* input = binaryInput;
        input->m_uiAbsoluteCurrentPos += input->Read(buffer, size);
    }

private:
    // src: reasoned names for the stream state preceding its binary input
    void* vtable;
    void* streamState[114];
    NiBinaryStream* binaryInput;
};

// src: reasoned name, a member initialized separately within each morph target
class BSFixedString;
void BSFixedString_ctor(BSFixedString* name) throw();

class BSFixedString
{
public:
    BSFixedString() throw() { BSFixedString_ctor(this); }

private:
    const char* pData;
};

// src: reasoned name, one set of vertex data and animation keys for a morph
struct MorphTarget
{
    void* vertices;
    BSFixedString name;
    unsigned int keyCount;
    void* keys;

    MorphTarget() throw() : vertices(NULL), keyCount(0), keys(NULL) {}
    ~MorphTarget();

    static void* operator new[](size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
};

// src: RTTI
class NiMorphData
{
public:
    // src: reasoned name, loads the morph data from a binary stream
    virtual void LoadBinary(NiStream& stream);

private:
    uint32_t refCount;
    uint32_t objectFlags;
    unsigned int targetCount;
    unsigned int vertexCount;
    MorphTarget* targets;
    bool relativeTargets;
};

void NiObject_LoadBinary(NiMorphData* data, NiStream* stream);
void NiMorphData_MorphTarget_LoadBinary(MorphTarget* target, NiStream* stream, unsigned int vertexCount);

void NiMorphData::LoadBinary(NiStream& stream)
{
    NiObject_LoadBinary(this, &stream);
    stream.Read(&targetCount, sizeof(targetCount));
    stream.Read(&vertexCount, sizeof(vertexCount));

    uint8_t bRelativeTargets;
    stream.Read(&bRelativeTargets, sizeof(bRelativeTargets));
    relativeTargets = bRelativeTargets == 1;

    targets = new MorphTarget[targetCount];
    for (unsigned int i = 0; i < targetCount; ++i)
        NiMorphData_MorphTarget_LoadBinary(&targets[i], &stream, vertexCount);
}
