#include "f4_common.h"
#include <new>
#include "BSFixedString.h"
#include "types/BSSmallBlockAllocator.h"

// src: PC_PDB_2019 MemoryManager. All used allocation methods have canonical bindings.
class IMemoryHeap; namespace CompactingStore { class Store; }
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager
{
public:
    struct ThreadScrapHeap;
    struct AutoScrapBuffer
    {
        AutoScrapBuffer(size_t,size_t=8);
        ~AutoScrapBuffer();
        void* pPtr;
    };
    static MemoryManager& GetSingleton()
    {
        if(MemoryManager_Instance_uiinitFence!=2)
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer),&MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer;
    }
    void* Allocate(size_t,unsigned int,bool);
    bool bInitialized;
    unsigned short iNumHeaps,iNumPhysicalHeaps;
    IMemoryHeap** ppHeaps;
    bool* pAllowOtherContextAllocs;
    IMemoryHeap* pHeapsByContextA[127];
    ThreadScrapHeap* pThreadScrapHeap;
    IMemoryHeap** ppPhysicalHeaps;
    IMemoryHeap* pBigAllocHeap;
    IMemoryHeap* pEmergencyHeap;
    BSSmallBlockAllocator* pSmallBlockAllocator;
    CompactingStore::Store* pCompactingStore;
    IMemoryHeap* pExternalHavokAllocator;
    bool bSpecialHeaps,bAllowPoolUse;
    unsigned int iSysAllocBytes,iMallocBytes,iAlignmentForPools,iMainThreadMemoryProblemPassSignal;
    unsigned __int64 iFailedAllocationSize;
    unsigned int iNumMemoryProblemPassesRun;
    unsigned __int64 iTimeOfLastMemoryProblemPass;
    IMemoryHeap* pDefaultHeap;
protected:
    static void UpdateInitState(char*,unsigned int*);
};
inline void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size,0,false); }
inline void* operator new[](size_t size) { return MemoryManager::GetSingleton().Allocate(size,0,false); }

enum MEM_CONTEXT : int {};
extern __declspec(thread) MEM_CONTEXT etMemContextS;
// src: PC_PDB_2019 AutoMemContext; body reconstructed from the scoped TLS accesses.
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT context) : iOldMemContext(etMemContextS) { etMemContextS=context; }
    ~AutoMemContext() { etMemContextS=iOldMemContext; }
    MEM_CONTEXT iOldMemContext;
};

namespace BSStringPool { class Entry; }
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class Policy> class BSTSmartPointer { public: T* pPtr; };
namespace BSResource
{
    enum SeekMode : int {};
    // Only the virtual destructor surface is needed here; the vtable is never dispatched.
    class StreamBase
    {
    public:
        virtual ~StreamBase();
        unsigned int uiTotalSize,uiFlags;
    };
    class Stream : public StreamBase {};
}
struct BSIOStreamTraits
{
    unsigned int Read(void*,unsigned int);
    unsigned int Seek(int,BSResource::SeekMode);
    unsigned int GetSize() const { return spStream.pPtr ? spStream.pPtr->uiTotalSize : 0; }
    BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount> spStream;
    bool bValid;
    BSFixedString FileName;
};
namespace BSTIOStream
{
    template<class Traits> class TIStream : public Traits { public: virtual ~TIStream(); };
}
class BSIStream : public BSTIOStream::TIStream<BSIOStreamTraits> {};

struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    unsigned int uiRefCount;
};
namespace BSExternalAudioIO
{
    struct ExternalLoad : public BSIntrusiveRefCounted
    {
        ExternalLoad() : uiBufferSize(0),uiSourceSize(0),uiStreamOffset(0),pBuffer(0) {}
        unsigned int uiBufferSize,uiSourceSize,uiStreamOffset;
        void* pBuffer;
    };
}
// The two 12-byte wire-header names/field names are inferred, not claimed as PDB type names.
struct LipContainerHeader { unsigned int magic,version,lipSize; };
struct LipDataHeader { unsigned int version,size,flags; };
class LipSynchAnim
{
public:
    LipSynchAnim() : uiNumPhonemeTargets(43),pPhonemes(0),bHasGestures(false)
    { iNumFrames=0;iStartingFrame=0;ppPhonemes=0;ppModifiers=0; }
    LipSynchAnim(unsigned int frames,int first,unsigned int targets,float* phonemes)
        : iNumFrames(frames),iStartingFrame(first),uiNumPhonemeTargets(targets),
          ppPhonemes(0),ppModifiers(0),pPhonemes(phonemes),bHasGestures(false),uiVersionNumber(0) {}
    static LipSynchAnim* LoadFromStream(BSIStream& arStream);
    unsigned int iNumFrames;
    int iStartingFrame;
    unsigned int uiNumPhonemeTargets;
    float** ppPhonemes;
    float** ppModifiers;
    float* pPhonemes;
    bool bHasGestures;
    unsigned int uiVersionNumber;
    BSExternalAudioIO::ExternalLoad VoiceData;
private:
    static LipSynchAnim* Scatter(const char*,unsigned int,bool,bool);
    static bool Decompress(BSIStream&,char*,unsigned int,unsigned int);
};

// src: PC_PDB_2019 0x1401d5600
LipSynchAnim* LipSynchAnim::LoadFromStream(BSIStream& arStream)
{
    AutoMemContext context(static_cast<MEM_CONTEXT>(0x56));
    LipSynchAnim* result=0;
    LipContainerHeader lvHead;
    arStream.Read(&lvHead,sizeof(lvHead));
    unsigned int streamBytes=arStream.GetSize();
    unsigned int lipStart=0;
    if(lvHead.magic==0x455a5546 || lvHead.magic==0x46555a45)
    {
        streamBytes=lvHead.lipSize;
        lipStart=sizeof(lvHead);
    }
    else arStream.Seek(0,static_cast<BSResource::SeekMode>(0));
    if(streamBytes)
    {
        LipDataHeader LHead;
        arStream.Read(&LHead,sizeof(LHead));
        unsigned int version=LHead.version;
        if(version!=0x334d4f54)
        {
            if(!(LHead.flags&8)) LHead.flags|=4;
            if(version!=1)
            {
                --streamBytes;
                arStream.Seek(lipStart+1,static_cast<BSResource::SeekMode>(0));
                MemoryManager::AutoScrapBuffer buffer(streamBytes);
                char* raw=static_cast<char*>(buffer.pPtr);
                if(!raw) raw=new char[streamBytes];
                arStream.Read(raw,streamBytes);
                unsigned int uncompressed=0,index=0;
                const char* end=raw+streamBytes;
                while(raw+index<end)
                {
                    if(raw[index]) { ++uncompressed;++index; }
                    else
                    {
                        ++index;
                        unsigned short run;
                        memcpy(&run,raw+index,2);
                        uncompressed+=run;
                        index+=2;
                    }
                }
                LHead.version=1;
                LHead.size=uncompressed;
                const bool flag4=(LHead.flags&4)!=0;
                LHead.flags=1|(static_cast<unsigned int>(flag4)<<2);
                arStream.Seek(lipStart,static_cast<BSResource::SeekMode>(0));
                if(!buffer.pPtr) delete[] raw;
            }
            else streamBytes-=sizeof(LHead);
            char* data=new char[LHead.size+16];
            bool decoded=true;
            if(LHead.flags&1)
            {
                decoded=Decompress(arStream,data,streamBytes,LHead.size);
                if(!decoded) delete[] data;
            }
            else arStream.Read(data,LHead.size);
            if(decoded && data)
            {
                result=Scatter(data,LHead.size,(LHead.flags&4)!=0,(LHead.flags&8)!=0);
                delete[] data;
            }
        }
        else
        {
            unsigned int uinumframesInStream,uinumphonemeTargets;
            int istartingframe;
            arStream.Read(&uinumframesInStream,4);
            arStream.Read(&istartingframe,4);
            arStream.Read(&uinumphonemeTargets,4);
            const unsigned int frames=uinumframesInStream;
            const unsigned int phonemeBytes=frames*uinumphonemeTargets*4;
            float* phonemes=new float[frames*uinumphonemeTargets];
            arStream.Read(phonemes,phonemeBytes);
            result=new LipSynchAnim(frames,istartingframe,uinumphonemeTargets,phonemes);
        }
        if(result) result->uiVersionNumber=version;
    }
    if(lvHead.magic==0x455a5546 || lvHead.magic==0x46555a45)
    {
        if(!result)
        {
            result=new LipSynchAnim();
            if(!result) return 0;
        }
        result->VoiceData.uiStreamOffset=lvHead.lipSize+lipStart;
        result->VoiceData.uiBufferSize=arStream.GetSize()-result->VoiceData.uiStreamOffset;
        result->VoiceData.pBuffer=new char[result->VoiceData.uiBufferSize];
        arStream.Seek(result->VoiceData.uiStreamOffset,static_cast<BSResource::SeekMode>(0));
        arStream.Read(result->VoiceData.pBuffer,result->VoiceData.uiBufferSize);
    }
    return result;
}
static_assert(sizeof(MemoryManager)==1152,"memory manager layout");
static_assert(sizeof(MemoryManager::AutoScrapBuffer)==8,"scrap buffer");
static_assert(sizeof(AutoMemContext)==4,"memory context");
static_assert(sizeof(BSResource::Stream)==16,"resource stream");
static_assert(offsetof(BSResource::StreamBase,uiTotalSize)==8,"stream size field");
static_assert(sizeof(BSIOStreamTraits)==24,"stream traits");
static_assert(sizeof(BSIStream)==32,"input stream");
static_assert(sizeof(BSExternalAudioIO::ExternalLoad)==24,"voice data");
static_assert(sizeof(LipSynchAnim)==72,"lip-sync layout");
static_assert(offsetof(LipSynchAnim,VoiceData)==48,"embedded voice data");
