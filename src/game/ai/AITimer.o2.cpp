// Functions of game/ai/AITimer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x140e8f180  game/ai/AITimer.cpp:45
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiCount);

    void SaveData(const float* apData, uint32_t auiSize, uint32_t auiCount)
    {
        if (auiSize == sizeof(float)) {
            const float fValue = *apData;
            const uint32_t uiNewPosition = uiPosition + auiSize;
            if (uiNewPosition > uiCapacity) {
                ExpandBuffer(uiNewPosition);
            }
            *reinterpret_cast<float*>(pBuffer + uiPosition) = fValue;
            uiPosition = uiNewPosition;
        } else {
            SaveDataEndian(apData, auiSize, sizeof(float), auiCount);
        }
    }

protected:
    void ExpandBuffer(uint32_t auiMinSize);

public:
    char* pBuffer;        // 08
    uint32_t uiCapacity;  // 10
    uint32_t uiPosition;  // 14
};

extern float AITimer_fTimer;

// Converts the absolute AI time stamp into an offset from the current AI time before saving it.
class AITimeStamp
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fTimeStamp;
};

// src: PC_PDB_2019 0x140e8f180
void AITimeStamp::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    float foffsetTimeStamp = fTimeStamp;
    if (!(foffsetTimeStamp >= FLT_MAX) && foffsetTimeStamp > -FLT_MAX) {
        foffsetTimeStamp -= AITimer_fTimer;
    }
    apSaveGameBuffer->SaveData(&foffsetTimeStamp, sizeof(foffsetTimeStamp), 1);
}
