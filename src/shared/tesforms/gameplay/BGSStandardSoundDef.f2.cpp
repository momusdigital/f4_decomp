// Functions of shared/tesforms/gameplay/BGSStandardSoundDef in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "shared/BSISoundOutputModel.h"
#include "TESObjectREFR.h"
#include "shared/BSISoundCategory.h"
#include "TESForm.h"
#include "shared/TESCondition.h"
#include "types/BGSAudioEffectChain.h"
#include "types/BGSSoundOutput.h"

// @f4 0x1404c2080  shared/tesforms/gameplay/BGSStandardSoundDef.cpp:223
namespace ns_BGSStandardSoundDef_DoResolve {

extern TESObjectREFR* pPlayer_2;

namespace BSRandom
{
int Int(int aiMin, int aiMax);
}

namespace BGSAudioMonitors
{
bool QAudioRumbleEnabled();
unsigned int QBigRumbleMonitor();
}

extern unsigned int BGSAudioMonitors_QSmallRumbleMonitor(); // BGSAudioMonitors::QSmallRumbleMonitor
extern unsigned int BGSAudioMonitors_QSidechainMonitor(); // BGSAudioMonitors::QSidechainMonitor

namespace BSResource
{
struct FileID
{
    unsigned int uiFile;
    unsigned int uiExt;

    unsigned __int64 fileID() const
    {
        return uiFile | (static_cast<unsigned __int64>(uiExt) << 32);
    }

    void setFileID(unsigned __int64 id)
    {
        uiFile = static_cast<unsigned int>(id);
        uiExt = static_cast<unsigned int>(id >> 32);
    }
};

struct ID : FileID
{
    unsigned int uiDir;
};
}

template<unsigned int Bytes>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int capacity;

    union
    {
        void* heap;
        unsigned char local[Bytes];
    } storage;

    void* data()
    {
        return capacity & 0x80000000u ? storage.local : storage.heap;
    }
};

class BSAudioMonitor
{
public:
    static float clamp(float gain)
    {
        if (gain > 1.0f)
            return 1.0f;
        if (gain < 0.0f)
            return 0.0f;
        return gain;
    }

    struct Request
    {
        Request(unsigned int auiID, float afSendLevel)
            : gain(clamp(afSendLevel)), id(static_cast<unsigned short>(auiID))
        {
        }

        float gain;
        unsigned short id;
    };
};

struct MonitorArray : BSTSmallArrayHeapAllocator<24>
{
    BSTArrayBase base;

    void append(const BSAudioMonitor::Request& request)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> > functor(this);
        unsigned int index = base.AddUninitialized(functor, capacity & 0x7fffffffu, sizeof(request));
        new (static_cast<BSAudioMonitor::Request*>(data()) + index) BSAudioMonitor::Request(request);
    }
};


class BSISoundDescriptor
{
public:
    virtual ~BSISoundDescriptor();

    struct ExtraResolutionData;

    struct BSIPlaybackCharacteristics
    {
        virtual ~BSIPlaybackCharacteristics();
    };

    struct Resolution
    {
        BSResource::ID File;
        unsigned int uiSourceID;
        unsigned int uiAlternateID;
        unsigned int uiFlags;
        const BSIPlaybackCharacteristics* pPlayback;
        const BSISoundOutputModel* pOutput;
        const BSISoundCategory* pCategory;
        MonitorArray MonitorsA;
    };
};




struct BGSSoundCategory
{
    uint8_t unknown000[0x30];
    uint8_t category[8];
};

class BGSSoundDescriptor : public BSISoundDescriptor
{
protected:
    BGSSoundCategory* pCategory;
    unsigned int uiAlternateID;
};

class BGSStandardSoundDef : public BGSSoundDescriptor
{
    struct FileArray
    {
        BSResource::ID* data;
        unsigned int capacity;
        unsigned int unknown00c;
        BSTArrayBase base;
    };

    FileArray FileA;
    uint8_t Playback[16];
    TESCondition* pConditions;
    BGSSoundOutput* pOutputModel;
    unsigned int uiFlags;
    mutable unsigned int uiLastResolvedTo;

protected:
    virtual bool DoResolve(BSISoundDescriptor::Resolution& arResolution, float, BSISoundDescriptor::ExtraResolutionData*) const;
};

// src: PC_PDB_2019 0x1404c2080
bool BGSStandardSoundDef::DoResolve(BSISoundDescriptor::Resolution& arResolution, float, BSISoundDescriptor::ExtraResolutionData*) const
{
    if (!FileA.base.size || (pConditions && !pConditions->IsTrue(pPlayer_2, pPlayer_2)))
        return false;

    unsigned int index = BSRandom::Int(0, FileA.base.size);
    if (FileA.base.size > 1 && index == uiLastResolvedTo)
        index = (index + 1) % FileA.base.size;
    uiLastResolvedTo = index;

    arResolution.uiAlternateID = uiAlternateID;

    const BSResource::ID& file = FileA.data[index];
    arResolution.File.uiDir = file.uiDir;
    arResolution.File.setFileID(file.fileID());

    unsigned int uiSoundFlags = uiFlags; // Q14: a copy of the sound flags, kept for the bytes (the PDB lists no such local); 868 B with it, 871 B without
    unsigned int flags = 2;
    if (pOutputModel && (pOutputModel->uiFlags & 1))
        flags = (pOutputModel->eMode == 0) ? 1 : 4;
    arResolution.uiFlags = flags;
    arResolution.uiFlags |= uiSoundFlags;

    arResolution.pPlayback = reinterpret_cast<const BSISoundDescriptor::BSIPlaybackCharacteristics*>(Playback);
    arResolution.pOutput = pOutputModel;
    arResolution.pCategory = pCategory ? reinterpret_cast<const BSISoundCategory*>(pCategory->category) : 0;

    if (BGSAudioMonitors::QAudioRumbleEnabled())
    {
        unsigned char level = (uiFlags >> 24) & 15;
        if (level)
        {
            float gain = level * (1.0f / 15.0f);
            if (gain > 1.0f)
                gain = 1.0f;
            else if (gain < 0.0f)
                gain = 0.0f;
            arResolution.MonitorsA.append(BSAudioMonitor::Request(BGSAudioMonitors_QSmallRumbleMonitor(), gain));
        }
    }

    if (BGSAudioMonitors::QAudioRumbleEnabled())
    {
        unsigned char level = (uiFlags >> 28) & 15;
        if (level)
        {
            float gain = level * (1.0f / 15.0f);
            if (gain > 1.0f)
                gain = 1.0f;
            else if (gain < 0.0f)
                gain = 0.0f;
            arResolution.MonitorsA.append(BSAudioMonitor::Request(BGSAudioMonitors::QBigRumbleMonitor(), gain));
        }
    }

    unsigned short usSidechainSend = static_cast<unsigned short>(uiFlags >> 16); // the shifted flags held as a short, read twice as an unsigned char
    if (static_cast<unsigned char>(usSidechainSend))
    {
        float gain = static_cast<unsigned char>(usSidechainSend) * 0.01f;
        if (gain > 1.0f)
            gain = 1.0f;
        else if (gain < 0.0f)
            gain = 0.0f;
        arResolution.MonitorsA.append(BSAudioMonitor::Request(BGSAudioMonitors_QSidechainMonitor(), gain));
    }

    return true;
}
}   // namespace ns_BGSStandardSoundDef_DoResolve
