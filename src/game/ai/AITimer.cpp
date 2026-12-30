// Functions of game/ai/AITimer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include "shared/BGSSaveLoadBuffer.h"

// @f4 0x140e8f060  game/ai/AITimer.cpp:21
namespace ns_AITimer_SaveGame {
// src: PC_PDB_2019 0x140e8f060 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and static names, layouts, the save helpers' layering)

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for float 0x1400088c0, SaveSimpleData<float> 0x1400086d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// AITimer::fTimer (src: PDB 1.10.155), the timers' shared clock, a static member not named in the shared map
extern float AITimer_fTimer;

// src: PDB 1.10.155 (members, SaveGame; the size, 0x8)
class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    float fStartTime;
    float fTargetTime;
};

// Saves the start time relative to the shared clock (a start time at either float limit is saved as it is), then the
// target time. The metadata argument is unused by these writes and the game's code shows no value for it: written 0.
void AITimer::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    float foffsetStartTime = fStartTime;
    if (fStartTime < FLT_MAX && fStartTime > -FLT_MAX)
        foffsetStartTime -= AITimer_fTimer;
    apSaveGameBuffer->SaveData(&foffsetStartTime, sizeof(foffsetStartTime), 0);
    apSaveGameBuffer->SaveData(&fTargetTime, sizeof(fTargetTime), 0);
}
}   // namespace ns_AITimer_SaveGame

// @f4 0x140e8f110  game/ai/AITimer.cpp:34
namespace ns_AITimer_LoadGame {
class AITimer;
class BGSLoadGameBuffer;
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* dst, uint32_t a, uint32_t b);
extern "C" float real_7f7fffff;
extern "C" float real_ff7fffff;
extern "C" float AITimer_fTimer;

extern "C" void AITimer_LoadGame(void* self, void* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, static_cast<uint8_t*>(self) + 4, 4, 4);
    float* p = reinterpret_cast<float*>(self);
    if (*p < real_7f7fffff && *p > real_ff7fffff) {
        *p = *p + AITimer_fTimer;
    }
}
}   // namespace ns_AITimer_LoadGame

// @f4 0x140e8f200  game/ai/AITimer.cpp:57
struct SaveStream;
void BGSLoadGameBuffer_LoadDataEndian(SaveStream* stream, void* buffer, uint32_t size, uint32_t elementSize);
extern const float real_7f7fffff;
extern const float real_ff7fffff;
extern const float AITimer_fTimer;

void AITimeStamp_LoadGame(float* value, SaveStream* stream)
{
    BGSLoadGameBuffer_LoadDataEndian(stream, value, 4, 4);
    if (*value < real_7f7fffff && *value > real_ff7fffff)
        *value += AITimer_fTimer;
}
