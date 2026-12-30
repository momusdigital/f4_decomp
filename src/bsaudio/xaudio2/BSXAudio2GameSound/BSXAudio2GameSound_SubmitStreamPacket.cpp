#include "f4_common.h"
#include <intrin.h>
#include <pshpack4.h>
#include "types/IXAudio2Voice.h"
#include "types/BSAudioManager.h"
#include "enums/BSXAudio2LoopState.h"

struct XAUDIO2_BUFFER
{
    unsigned int Flags;
    unsigned int AudioBytes;
    const void* pAudioData;
    unsigned int PlayBegin;
    unsigned int PlayLength;
    unsigned int LoopBegin;
    unsigned int LoopLength;
    unsigned int LoopCount;
    void* pContext;
};

struct XAUDIO2_BUFFER_WMA
{
    const unsigned int* pDecodedPacketCumulativeBytes;
    unsigned int PacketCount;
};

#include <poppack.h>

struct XAUDIO2_VOICE_DETAILS;
struct XAUDIO2_VOICE_SENDS;
struct XAUDIO2_EFFECT_CHAIN;
struct XAUDIO2_FILTER_PARAMETERS;


class IXAudio2SourceVoice : public IXAudio2Voice
{
public:
    virtual long Start(unsigned int Flags, unsigned int OperationSet) = 0;
    virtual long Stop(unsigned int Flags, unsigned int OperationSet) = 0;
    virtual long SubmitSourceBuffer(const XAUDIO2_BUFFER* pBuffer, const XAUDIO2_BUFFER_WMA* pWmaBuffer) = 0;
    virtual long FlushSourceBuffers() = 0;
};

struct BSXAudio2StreamState
{
    uint8_t unknown000[0x94];
    unsigned char LoopState;
};


BSAudioManager& BSAudioManager_QInstance(); // BSAudioManager::QInstance (src: PC_PDB_2019 0x141ac9a70)

class BSXAudio2DataSrc
{
public:
    struct StreamPacket
    {
        volatile long uiRefCount;
        unsigned int uiPlaybackBufferUtilization;
        unsigned int uiDataOffset;
        unsigned int uiFlags;
        unsigned int uiReleasesQueued;
        unsigned int uiSubmitOrdinal;
        unsigned int pDPDSPackets[70];
        unsigned char pPlaybackBuffer[65536];
        struct AlignedBuffer
        {
            uint8_t unknown000[0x20];
            void* pDataStart;
        };
        AlignedBuffer AlignedReadBuffer;
    };

    uint8_t unknown000[0x2c];
    unsigned short usBlockAlign;
    uint8_t unknown02e[0x2a];
    unsigned short* pFormatTag;
    uint8_t unknown060[0x60];
    unsigned int* pCumulativeBytes;

    bool IsLastStreamPacket(StreamPacket& arPacket);
    void GetLoopPoints(unsigned int& arLoopStart, unsigned int& arLoopEnd) const;
    unsigned int GetSampleIndexForDataOffset(unsigned int auiOffset) const;
};

class BSXAudio2GameSound
{
    uint8_t unknown000[0x68];
    struct SourcePointer
    {
        BSXAudio2DataSrc* pPtr;
    };
    SourcePointer spSource;
    uint8_t unknown070[0x20];
    unsigned int uiSoundID;
    unsigned int uiSoundTypeFlags;
    unsigned int uiStateFlags;
    uint8_t unknown09c[0x184];
    IXAudio2SourceVoice* pSourceVoice;
    struct StreamStatePointer
    {
        BSXAudio2StreamState* pPtr;
    };
    StreamStatePointer spStreamState;
    uint8_t unknown230[0xc];
    int iSeekSampleOffset;
    unsigned int uiPacketsSubmitted;
    unsigned short usPacketsInQueue;

    long StartXAudio2Voice(unsigned int uiSeekSampleOffset);
    BSXAudio2DataSrc* QSrc() { return spSource.pPtr; }

public:
    void SubmitStreamPacket(BSXAudio2DataSrc::StreamPacket& arPacket);
};

// src: PC_PDB_2019 0x141afc730
void BSXAudio2GameSound::SubmitStreamPacket(BSXAudio2DataSrc::StreamPacket& arPacket)
{
    if (pSourceVoice == 0)
        return;

    arPacket.uiFlags |= 2;

    unsigned int uiloopStart;
    unsigned int uiloopEnd;

    XAUDIO2_BUFFER submissionBuffer = { 0 };

    unsigned int uiNewFlags; // Q14: the packet flags being built, kept for the bytes (the PDB lists no such local); 832 B with it, 826 B as direct flag stores
    if (!QSrc()->IsLastStreamPacket(arPacket) ||
        (((uiSoundTypeFlags & 0x800) != 0 || (uiSoundTypeFlags & 0x2000) != 0 || (uiSoundTypeFlags & 0x1000) != 0)
         && ((unsigned char)(uiStateFlags >> 12) & 1) == 0))
    {
        uiNewFlags = arPacket.uiFlags & 0xfffffffe;
    }
    else
    {
        submissionBuffer.Flags = 64;
        uiNewFlags = arPacket.uiFlags | 1;
    }
    arPacket.uiFlags = uiNewFlags;

    submissionBuffer.pAudioData = arPacket.AlignedReadBuffer.pDataStart;
    submissionBuffer.AudioBytes = arPacket.uiPlaybackBufferUtilization;
    submissionBuffer.pContext = &arPacket;
    uiloopStart = 0;
    uiloopEnd = 0;
    QSrc()->GetLoopPoints(uiloopStart, uiloopEnd);

    unsigned int SampleIndexForDataOffset = QSrc()->GetSampleIndexForDataOffset(arPacket.uiDataOffset);
    unsigned int uiDataOffset = arPacket.uiDataOffset; // Q14: the packet data offset, kept for the bytes (the PDB lists no such local); 832 B either way, but without it the end-offset addition's operand order differs
    unsigned int EndSampleIndex = QSrc()->GetSampleIndexForDataOffset(arPacket.uiPlaybackBufferUtilization + uiDataOffset);

    XAUDIO2_BUFFER_WMA wmaBuffer = { 0 };
    XAUDIO2_BUFFER_WMA* p_wmaBuffer = 0;

    if (353 == *QSrc()->pFormatTag)
    {
        wmaBuffer.PacketCount = submissionBuffer.AudioBytes / QSrc()->usBlockAlign;
        unsigned int uiStartPacket = arPacket.uiDataOffset / QSrc()->usBlockAlign;
        p_wmaBuffer = &wmaBuffer;
        if (uiStartPacket != 0)
        {
            unsigned int* pCumulative = QSrc()->pCumulativeBytes; // Q14: the cumulative packet byte array, kept for the bytes (the PDB lists no such local); 832 B with it, 845 B without
            memset(arPacket.pDPDSPackets, 0, 0x118);
            memcpy_s(arPacket.pDPDSPackets, 0x118, pCumulative + uiStartPacket, wmaBuffer.PacketCount * sizeof(unsigned int));
            unsigned int uiAdjust = pCumulative[uiStartPacket - 1];
            for (unsigned int i = 0; i < wmaBuffer.PacketCount; ++i)
                arPacket.pDPDSPackets[i] -= uiAdjust;
            wmaBuffer.pDecodedPacketCumulativeBytes = arPacket.pDPDSPackets;
        }
        else
        {
            wmaBuffer.pDecodedPacketCumulativeBytes = QSrc()->pCumulativeBytes;
        }
    }

    if (iSeekSampleOffset != -1)
    {
        submissionBuffer.PlayBegin = iSeekSampleOffset - SampleIndexForDataOffset;
    }
    else
    {
        if (((uiSoundTypeFlags & 0x800) != 0 || (uiSoundTypeFlags & 0x2000) != 0 || (uiSoundTypeFlags & 0x1000) != 0)
            && SampleIndexForDataOffset < uiloopStart
            && EndSampleIndex > uiloopStart
            && spStreamState.pPtr->LoopState != Prologue)
        {
            submissionBuffer.PlayBegin = uiloopStart - SampleIndexForDataOffset;
        }
    }

    if (((uiSoundTypeFlags & 0x800) != 0 || (uiSoundTypeFlags & 0x2000) != 0 || (uiSoundTypeFlags & 0x1000) != 0)
        && SampleIndexForDataOffset < uiloopEnd
        && EndSampleIndex >= uiloopEnd
        && iSeekSampleOffset < (int)uiloopEnd
        && ((unsigned char)(uiStateFlags >> 12) & 1) == 0)
    {
        submissionBuffer.PlayLength = uiloopEnd - submissionBuffer.PlayBegin - SampleIndexForDataOffset;
    }

    bool bSucceeded;
    if (iSeekSampleOffset != -1)
    {
        if (((unsigned char)(uiStateFlags >> 7) & 1) == 0 && ((unsigned char)(uiStateFlags >> 9) & 1) == 0 ||
            pSourceVoice->Stop(0, 0) >= 0 &&
            pSourceVoice->FlushSourceBuffers() >= 0)
        {
            pSourceVoice->SubmitSourceBuffer(&submissionBuffer, p_wmaBuffer);
        }
        bSucceeded = StartXAudio2Voice(iSeekSampleOffset) >= 0;
        iSeekSampleOffset = -1;
        BSAudioManager_QInstance().SignalSeekComplete(uiSoundID);
    }
    else
    {
        bSucceeded = pSourceVoice->SubmitSourceBuffer(&submissionBuffer, p_wmaBuffer) >= 0;
    }

    if (bSucceeded)
    {
        ++usPacketsInQueue;
        ++uiPacketsSubmitted;
        _InterlockedIncrement(&arPacket.uiRefCount);
    }
    else
    {
        uiStateFlags |= 0x400;
    }
}
