#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "NiPointer_NiTexture.h"
#include <d3d11.h>
#include <string.h>
#include "types/BSByteBuffer.h"

enum BSEventNotifyControl
{
    Continue = 0,
    Stop = 1
};

template <class T>
class BSTEventSource;

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& event, BSTEventSource<T>* source);
};

class OnCompanionDisconnected
{
public:
    struct Event
    {
    };
};

class LocalMapRendered
{
public:
    struct Event
    {
        NiPoint3 TopLeft;
        NiPoint3 TopRight;
        NiPoint3 BottomLeft;
    };
};

class LocalMapPostRendered
{
public:
    struct Event
    {
        NiPoint3 TopLeft;
        NiPoint3 TopRight;
        NiPoint3 BottomLeft;
    };
};

namespace BSGraphics
{
    class Texture;

    enum Map
    {
        MAP_READ = 1,
        MAP_WRITE = 2,
        MAP_READ_WRITE = 3,
        MAP_WRITE_DISCARD = 4,
        MAP_WRITE_NO_OVERWRITE = 5
    };

    class TextureAccess
    {
    public:
        D3D11_MAPPED_SUBRESOURCE MappedResource;
    };

    class Renderer
    {
    public:
        void Lock();
        void Unlock();
        bool MapTexture(Texture* texture, Map map, TextureAccess& textureAccess);
        void UnmapTexture(Texture* texture);
    };

    extern Renderer BSGraphics_gRenderer;
}

class NiTexture
{
public:
    unsigned char unknown000[0x38];
    BSGraphics::Texture* pRendererTexture;
};

extern unsigned int BSGraphics_gRenderTargetManager_pRenderTargetDataA_20_uiWidth;
extern unsigned int BSGraphics_gRenderTargetManager_pRenderTargetDataA_20_uiHeight;


template <class T>
class BSCompanionService : public BSTEventSink<OnCompanionDisconnected::Event>
{
public:
    unsigned char unknown008[0x198 - 8];
};

class PipboyCompanionService : public BSCompanionService<PipboyCompanionService>,
    private BSTEventSink<LocalMapRendered::Event>,
    private BSTEventSink<LocalMapPostRendered::Event>
{
public:
    virtual BSEventNotifyControl ProcessEvent(const LocalMapPostRendered::Event& e, BSTEventSource<LocalMapPostRendered::Event>* source);

    void SendCachedMapData();
    void WriteInt(int value, int index, unsigned char* buffer)
    {
        buffer[index] = (unsigned char)value;
        value >>= 8;
        buffer[index + 1] = (unsigned char)value;
        value >>= 8;
        buffer[index + 2] = (unsigned char)value;
        value >>= 8;
        buffer[index + 3] = (unsigned char)value;
    }
    void WriteFloat(float value, int index, unsigned char* buffer)
    {
        unsigned char* bytes = (unsigned char*)&value;
        buffer[index] = bytes[0];
        buffer[index + 1] = bytes[1];
        buffer[index + 2] = bytes[2];
        buffer[index + 3] = bytes[3];
    }

    volatile bool bFullSyncDone;
    volatile int UpdateSentThisFrame;
    unsigned char* pCachedMapData;
    unsigned int pCachedMapMemorySize;
    NiPointer<NiTexture> spLocalMapTexture;
    BSByteBuffer SerializationBuffer;
};

// src: PC_PDB_2019 0x1409fd750
BSEventNotifyControl PipboyCompanionService::ProcessEvent(const LocalMapPostRendered::Event& e, BSTEventSource<LocalMapPostRendered::Event>* source)
{
    BSGraphics::TextureAccess textureAccess;
    int uiWidth;
    int uiHeight;
    unsigned int DepthPitch;
    unsigned char* pOldMapData;
    void* pMapData;
    unsigned int uiNewSize;

    uiWidth = (int)BSGraphics_gRenderTargetManager_pRenderTargetDataA_20_uiWidth;
    uiHeight = (int)BSGraphics_gRenderTargetManager_pRenderTargetDataA_20_uiHeight;
    BSGraphics::BSGraphics_gRenderer.Lock();

    BSGraphics::BSGraphics_gRenderer.MapTexture(spLocalMapTexture.m_pObject->pRendererTexture, BSGraphics::MAP_READ, textureAccess);
    DepthPitch = textureAccess.MappedResource.DepthPitch;
    pOldMapData = pCachedMapData;
    pMapData = textureAccess.MappedResource.pData;
    uiNewSize = DepthPitch + 32;

    if (pOldMapData == nullptr)
    {
        void* newData = MemoryManager::Instance().Allocate(uiNewSize, 0, false);
        pCachedMapMemorySize = uiNewSize;
        pCachedMapData = (unsigned char*)newData;
    }
    else if (pCachedMapMemorySize != uiNewSize)
    {
        MemoryManager::Instance().Deallocate(pOldMapData, false);
        void* newData = MemoryManager::Instance().Allocate(uiNewSize, 0, false);
        pCachedMapMemorySize = uiNewSize;
        pCachedMapData = (unsigned char*)newData;
    }

    memcpy_s(pCachedMapData + 32, DepthPitch, pMapData, DepthPitch);
    WriteInt(uiWidth, 0, pCachedMapData);
    WriteInt(uiHeight, 4, pCachedMapData);
    WriteFloat(e.TopLeft.x, 8, pCachedMapData);
    WriteFloat(e.TopLeft.y, 12, pCachedMapData);
    WriteFloat(e.TopRight.x, 16, pCachedMapData);
    WriteFloat(e.TopRight.y, 20, pCachedMapData);
    WriteFloat(e.BottomLeft.x, 24, pCachedMapData);
    WriteFloat(e.BottomLeft.y, 28, pCachedMapData);

    BSGraphics::BSGraphics_gRenderer.UnmapTexture(spLocalMapTexture.m_pObject->pRendererTexture);
    BSGraphics::BSGraphics_gRenderer.Unlock();

    if (pCachedMapMemorySize > 0 && pCachedMapData != nullptr)
        SendCachedMapData();

    return Continue;
}
