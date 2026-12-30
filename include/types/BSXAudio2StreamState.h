// BSXAudio2StreamState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"

struct BSXAudio2StreamEvent;

class BSXAudio2StreamState : public BSIntrusiveRefCounted, public BSTEventSource<BSXAudio2StreamEvent>
{
public:
    unsigned int GetActivePacketCount() const;
    void UnregisterForStreamEvents(BSTEventSink<BSXAudio2StreamEvent> *);
    void Update();
    void ResetStream();
    void Seek(unsigned int);

    void *pStreamPacketA[3];   // BSXAudio2DataSrc::StreamPacket *, 0x60
    __declspec(align(8)) uint8_t rDataSrc[0x8];   // BSXAudio2DataSrc &, 0x78
    unsigned int uiCurrentDataOffset;   // 0x80
    int iDesiredDataOffset;   // 0x84
    unsigned int uiLoopStartDataOffset;   // 0x88
    unsigned int uiLoopEndDataOffset;   // 0x8c
    unsigned int uiSubmitOrdinal;   // 0x90
    unsigned char LoopState;   // 0x94
    char cActivePacketIndex;   // 0x95
    bool bResetQueued;   // 0x96
    bool bStopped;   // 0x97

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned char QLoopState() const;
    void RegisterForStreamEvents(BSTEventSink<BSXAudio2StreamEvent> *);
};   // 0x98
