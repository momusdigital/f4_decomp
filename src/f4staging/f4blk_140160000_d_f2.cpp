// src/f4staging/f4blk_140160000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x14016d240
namespace f4m_14016d240 {
// src: PC_PDB_2019 0x14016d240
// Per-entry update functor from BGSAnimAudioStateManager (anonymous lambda in
// the original source, written as a named functor here).

class NiAVObject;
class BSISoundDescriptor { public: struct ExtraResolutionData; };

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTryDescendants, bool abTryCaseInsensitive);
};

class BSSoundHandle {
public:
    bool Play();
    void SetObjectToFollow(NiAVObject* apObject);
    unsigned int uiSoundID;
    unsigned char bAssumeSuccess;
    unsigned char cState;
};

class BSAudioManager {
public:
    float GetListenerDistanceSq(const NiPoint3& arPos) const;
    bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afDistance, unsigned int auiFlags, BSISoundDescriptor::ExtraResolutionData* apExtra);
};

// unbound helpers: BSAudioManager::QPlatformInstance, BSSoundHandle::Stop, BSSoundHandle::GetSoundType
BSAudioManager* FUN_141ac9a70();
bool FUN_141ac8110(BSSoundHandle* apHandle);
bool FUN_141ac81f0(BSSoundHandle* apHandle);

struct SoundForm {
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    BSISoundDescriptor Descriptor;
};

struct AnimAudioEntry {
    unsigned int uiRefCount;
    BSSoundHandle Handle;
    BSFixedString NodeName;
    SoundForm* pSound;
    float fMaxDistanceSq;
    bool bPlaying;
    bool bActive;
};

class RefObject {
public:
    virtual void Unknown000();
    virtual void Unknown008();
    virtual void Unknown010();
    virtual void Unknown018();
    virtual void Unknown020();
    virtual void Unknown028();
    virtual void Unknown030();
    virtual void Unknown038();
    virtual void Unknown040();
    virtual void Unknown048();
    virtual void Unknown050();
    virtual void Unknown058();
    virtual void Unknown060();
    virtual void Unknown068();
    virtual void Unknown070();
    virtual void Unknown078();
    virtual void Unknown080();
    virtual void Unknown088();
    virtual void Unknown090();
    virtual void Unknown098();
    virtual void Unknown0A0();
    virtual void Unknown0A8();
    virtual void Unknown0B0();
    virtual void Unknown0B8();
    virtual void Unknown0C0();
    virtual void Unknown0C8();
    virtual void Unknown0D0();
    virtual void Unknown0D8();
    virtual void Unknown0E0();
    virtual void Unknown0E8();
    virtual void Unknown0F0();
    virtual void Unknown0F8();
    virtual void Unknown100();
    virtual void Unknown108();
    virtual void Unknown110();
    virtual void Unknown118();
    virtual void Unknown120();
    virtual void Unknown128();
    virtual void Unknown130();
    virtual void Unknown138();
    virtual void Unknown140();
    virtual void Unknown148();
    virtual void Unknown150();
    virtual void Unknown158();
    virtual void Unknown160();
    virtual void Unknown168();
    virtual void Unknown170();
    virtual void Unknown178();
    virtual void Unknown180();
    virtual void Unknown188();
    virtual void Unknown190();
    virtual void Unknown198();
    virtual void Unknown1A0();
    virtual void Unknown1A8();
    virtual void Unknown1B0();
    virtual void Unknown1B8();
    virtual void Unknown1C0();
    virtual void Unknown1C8();
    virtual void Unknown1D0();
    virtual void Unknown1D8();
    virtual void Unknown1E0();
    virtual void Unknown1E8();
    virtual void Unknown1F0();
    virtual void Unknown1F8();
    virtual void Unknown200();
    virtual void Unknown208();
    virtual void Unknown210();
    virtual void Unknown218();
    virtual void Unknown220();
    virtual void Unknown228();
    virtual void Unknown230();
    virtual void Unknown238();
    virtual void Unknown240();
    virtual void Unknown248();
    virtual void Unknown250();
    virtual void Unknown258();
    virtual void Unknown260();
    virtual void Unknown268();
    virtual void Unknown270();
    virtual void Unknown278();
    virtual void Unknown280();
    virtual void Unknown288();
    virtual void Unknown290();
    virtual void Unknown298();
    virtual void Unknown2A0();
    virtual void Unknown2A8();
    virtual void Unknown2B0();
    virtual void Unknown2B8();
    virtual void Unknown2C0();
    virtual void Unknown2C8();
    virtual void Unknown2D0();
    virtual void Unknown2D8();
    virtual void Unknown2E0();
    virtual void Unknown2E8();
    virtual void Unknown2F0();
    virtual void Unknown2F8();
    virtual void Unknown300();
    virtual void Unknown308();
    virtual void Unknown310();
    virtual void Unknown318();
    virtual void Unknown320();
    virtual void Unknown328();
    virtual void Unknown330();
    virtual void Unknown338();
    virtual void Unknown340();
    virtual void Unknown348();
    virtual void Unknown350();
    virtual void Unknown358();
    virtual void Unknown360();
    virtual void Unknown368();
    virtual void Unknown370();
    virtual void Unknown378();
    virtual void Unknown380();
    virtual void Unknown388();
    virtual void Unknown390();
    virtual void Unknown398();
    virtual void Unknown3A0();
    virtual void Unknown3A8();
    virtual void Unknown3B0();
    virtual void Unknown3B8();
    virtual void Unknown3C0();
    virtual void Unknown3C8();
    virtual void Unknown3D0();
    virtual void Unknown3D8();
    virtual void Unknown3E0();
    virtual void Unknown3E8();
    virtual void Unknown3F0();
    virtual void Unknown3F8();
    virtual void Unknown400();
    virtual void Unknown408();
    virtual void Unknown410();
    virtual void Unknown418();
    virtual void Unknown420();
    virtual void Unknown428();
    virtual void Unknown430();
    virtual void Unknown438();
    virtual void Unknown440();
    virtual void Unknown448();
    virtual void Unknown450();
    virtual void Unknown458();
    virtual NiAVObject* Get3D() const;  // slot 0x460
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    NiPoint3 Location;  // +0xD0
};

struct NiAVObjectData {
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    NiPoint3 WorldTranslate;  // +0xA0
};

// player singleton (runtime-initialized)
extern RefObject* DAT_1459d6fd0;

enum ForEachResult { kStop = 0, kContinue = 1 };

struct FUN_14016d240 {
    RefObject*& rpRef;
    ForEachResult operator()(void* __formal, AnimAudioEntry* const& arspEntry, bool& arRemoveEntry) const;
};

ForEachResult FUN_14016d240::operator()(void*, AnimAudioEntry* const& arspEntry, bool& arRemoveEntry) const
{
    if (arspEntry->bActive) {
    bool bHasName = arspEntry->NodeName.QLength() != 0;
    NiAVObject* p3D = rpRef->Get3D();
    NiAVObject* pNode = bHasName ? BSUtilities::GetObjectByName(p3D, arspEntry->NodeName, true, true) : 0;
    float fDistSq = 0.0f;
    if (rpRef != DAT_1459d6fd0) {
        const NiPoint3& rPos = pNode ? ((NiAVObjectData*)pNode)->WorldTranslate : rpRef->Location;
        fDistSq = FUN_141ac9a70()->GetListenerDistanceSq(rPos);
    }
    if (arspEntry->bPlaying && fDistSq > arspEntry->fMaxDistanceSq) {
        FUN_141ac8110(&arspEntry->Handle);
        arspEntry->bPlaying = false;
    } else if (!arspEntry->bPlaying && !(fDistSq > arspEntry->fMaxDistanceSq)) {
        NiAVObject* pFollow = bHasName ? pNode : p3D;
        if (pFollow) {
            BSISoundDescriptor* pDesc = arspEntry->pSound ? &arspEntry->pSound->Descriptor : 0;
            FUN_141ac9a70()->GetSoundHandle(arspEntry->Handle, *pDesc, sqrtf(fDistSq), 0x10, 0);
            arspEntry->Handle.SetObjectToFollow(pFollow);
            arspEntry->Handle.Play();
        }
        arspEntry->bPlaying = true;
    }
    } else if (!FUN_141ac81f0(&arspEntry->Handle)) {
        arRemoveEntry = true;
    }
    return kContinue;
}
}   // namespace f4m_14016d240
