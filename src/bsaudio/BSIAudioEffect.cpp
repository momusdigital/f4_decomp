// Functions of bsaudio/BSIAudioEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "MemoryManager.h"
#include <math.h>
#include "hkPlanarPrelude.h"
#include "shared/BSIAudioEffectParameters.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/FixedString.h"
#include "shared/IBSTCreator.h"
#include "shared/StreamBuffer.h"
#include "BSTSingletonImplicit.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/ScatterEntry.h"
#include "enums/BSCRC32.h"

// @f4 0x141aeb9b0  bsaudio/BSIAudioEffect.cpp:15
// src: RTTI
class BSIAudioEffectChain
{
public:
    BSIAudioEffectChain() {}
    virtual ~BSIAudioEffectChain();

    void BSIAudioEffectChain_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSIAudioEffectChain::BSIAudioEffectChain_dtor()
{
    this->BSIAudioEffectChain::BSIAudioEffectChain();
}

// @f4 0x141aeb9d0  bsaudio/BSIAudioEffect.cpp:50
namespace ns_BSAudioEffects_ForEachEffectTypeImpl {
struct Element
{
    void* unknown000;
    uint32_t unknown008;
};

class BSAudioEffectTypeVisitorBase
{
public:
    virtual uint32_t unknown000(void* source, uint32_t value);
};

extern uint32_t EffectIDA_iSize;
extern Element** EffectIDA;

void BSAudioEffects_ForEachEffectTypeImpl(BSAudioEffectTypeVisitorBase* arVisitor)
{
    uint32_t count = EffectIDA_iSize;
    Element** data = EffectIDA;
    Element** begin = count == 0 ? 0 : data;
    Element** end = count == 0 ? 0 : data + count;
    for (Element** iterator = begin; iterator != end; ++iterator)
    {
        Element* element = *iterator;
        uint32_t result = arVisitor->unknown000(element->unknown000, element->unknown008);
        if (result != 1)
            break;
    }
}
}   // namespace ns_BSAudioEffects_ForEachEffectTypeImpl

// @f4 0x141aeba70  bsaudio/BSIAudioEffect.cpp:69
namespace ns_BSAudioEffects_BSOverdriveParams_GetKeyS {
extern unsigned int S2_BSIAudioEffect;
extern unsigned int uiid_BSIAudioEffect;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "BSOverdrive", cached in a function-local static)
unsigned int GetTypeCRC_BSOverdrive()
{
    if (!(S2_BSIAudioEffect & 1))
    {
        S2_BSIAudioEffect |= 1;
        unsigned int crc;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "BSOverdrive", BSCRC32::FORCE_CASE_NONE, 0);
        uiid_BSIAudioEffect = crc;
    }
    return uiid_BSIAudioEffect;
}
}   // namespace ns_BSAudioEffects_BSOverdriveParams_GetKeyS

// @f4 0x141aebac0  bsaudio/BSIAudioEffect.cpp:69
namespace ns_BSAudioEffects_BSOverdriveParams_GetKey {
extern unsigned int S2_BSIAudioEffect;
extern unsigned int uiid_BSIAudioEffect;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// A BSOverdrive type object's CRC getter (it does not use the object).
struct LocalBSOverdrive {
    unsigned int GetTypeCRC() const;
};

// src: string (CRC32 of "BSOverdrive", cached in a function-local static; another copy hashes the same string, so the address is appended)
unsigned int LocalBSOverdrive::GetTypeCRC() const
{
    if (!(S2_BSIAudioEffect & 1))
    {
        S2_BSIAudioEffect |= 1;
        unsigned int crc;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "BSOverdrive", BSCRC32::FORCE_CASE_NONE, 0);
        uiid_BSIAudioEffect = crc;
    }
    return uiid_BSIAudioEffect;
}
}   // namespace ns_BSAudioEffects_BSOverdriveParams_GetKey

// @f4 0x141aebb10  bsaudio/BSIAudioEffect.cpp:69
namespace ns_BSAudioEffects_BSOverdriveParams_GetNameS {
extern char BSAudioEffects_sBSOverdriveParamsNameC;

class BGSProcedureRangeExecState
{
public:
    const void* BSAudioEffects_BSOverdriveParams_GetNameS() const;
};

const void* BGSProcedureRangeExecState::BSAudioEffects_BSOverdriveParams_GetNameS() const
{
    return &BSAudioEffects_sBSOverdriveParamsNameC;
}
}   // namespace ns_BSAudioEffects_BSOverdriveParams_GetNameS

// @f4 0x141aebb20  bsaudio/BSIAudioEffect.cpp:69
namespace ns_BSAudioEffects_BSOverdriveParams_GetName {
extern char BSAudioEffects_sBSOverdriveParamsNameC;

class BGSProcedureRangeExecState
{
public:
    const void* BSAudioEffects_BSOverdriveParams_GetName() const;
};

const void* BGSProcedureRangeExecState::BSAudioEffects_BSOverdriveParams_GetName() const
{
    return &BSAudioEffects_sBSOverdriveParamsNameC;
}
}   // namespace ns_BSAudioEffects_BSOverdriveParams_GetName

// @f4 0x141aebb30  bsaudio/BSIAudioEffect.cpp:76
namespace ns_BSAudioEffects_BSOverdriveParams_Clone {
namespace BSCRC32
{
    enum ForceCaseMode
    {
        FORCE_CASE_NONE = 0,
    };

    unsigned int GenerateCRC(unsigned int& aruiCRC, const char* __restrict apString, ForceCaseMode aeMode, unsigned int auiSeed);
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}


// src: PC_PDB_2019 (BSTFactoryManager: the creators by class id, in a hash map; capacity at 0x0c, the end-of-chain entry at
// 0x18, the entries at 0xe0)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Key, Creator, N, Singleton> >
{
public:
    struct Entry
    {
        Key kKey;
        const Creator* pValue;
        Entry* pNext;
    };

    // Copies the key's creator to arCreator; whether the key is registered.
    bool GetAt(const Key& arKey, const Creator*& arCreator) const
    {
        Entry* pEntry = Find(arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arCreator = pEntry->pValue;
        return bFound;
    }

    // The entry of the key, or null.
    __forceinline Entry* Find(const Key& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey, 0);
        Entry* pFound = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    // A new object of the class with the id, or null.
    char cData00[0x0c];
    unsigned int uiCapacity;   // 0x0c
    char cData10[0x08];
    Entry* pSentinel;          // 0x18
    char cData20[0xc0];
    Entry* pEntries;           // 0xe0
};


typedef BSTFactoryManager<unsigned int, IBSTCreator<BSIAudioEffectParameters>, 3, BSTSingletonImplicit> AudioEffectFactory;

extern unsigned int S2_BSIAudioEffect;   // first-use guard of the class id
extern unsigned int uiid_BSIAudioEffect;   // the class id

namespace BSAudioEffects
{
    // src: PC_PDB_2019 (BSOverdriveParams, 24 bytes)
    class BSOverdriveParams : public BSIAudioEffectParameters
    {
    public:
        virtual BSIAudioEffectParameters* Clone() const;

        // The id the factory knows this class by: the CRC of its name.
        static unsigned int GetClassID()
        {
            if (!(S2_BSIAudioEffect & 1))
            {
                S2_BSIAudioEffect |= 1;
                unsigned int uiCRC;
                BSCRC32::GenerateCRC(uiCRC, "BSOverdrive", BSCRC32::FORCE_CASE_NONE, 0);
                uiid_BSIAudioEffect = uiCRC;
            }
            return uiid_BSIAudioEffect;
        }

        float fInGain;       // 0x08
        float fOutGain;      // 0x0c
        float fLowThresh;    // 0x10
        float fHighThresh;   // 0x14
    };

    // A new set of the same parameters, made by the factory.
    // src: PC_PDB_2019 0x141aebb30
    BSIAudioEffectParameters* BSOverdriveParams::Clone() const
    {
        const unsigned int uiClassID = GetClassID();
        BSIAudioEffectParameters* pNew = 0;
        const AudioEffectFactory::Entry* pEntry = AudioEffectFactory::QInstance().Find(uiClassID);
        if (pEntry && pEntry->pValue)
            pNew = pEntry->pValue->Create();
        BSOverdriveParams* pClone = static_cast<BSOverdriveParams*>(pNew);
        pClone->fInGain = fInGain;
        pClone->fOutGain = fOutGain;
        pClone->fLowThresh = fLowThresh;
        pClone->fHighThresh = fHighThresh;
        return pClone;
    }
}
}   // namespace ns_BSAudioEffects_BSOverdriveParams_Clone

// @f4 0x141aebcc0  bsaudio/BSIAudioEffect.cpp:101
namespace ns_BSAudioEffects_BSOverdriveParams_QSerializationSize {
struct BSIntrusiveRefCounted
{
	BSIntrusiveRefCounted() : refCount(0) {}
	uint32_t refCount;     // 0x08
};

class BSStorage : public BSIntrusiveRefCounted
{
public:
	BSStorage() : info(0) {}
	virtual void v0();

	void* info;         // 0x10
};

class BSCounterStorage : public BSStorage
{
public:
	BSCounterStorage() : flag(0), b(0), c(0) {}
	virtual void v0();

	uint8_t flag;       // 0x18
	uint64_t b;         // 0x20
	uint64_t c;         // 0x28
};

class BSOverdriveParams
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void Run(BSCounterStorage* storage);
};

uint64_t BSCounterStorage_GetPosition(BSCounterStorage* storage) throw();
void BSStorage_dtor(BSCounterStorage* storage) throw();

uint32_t BSAudioEffects_BSOverdriveParams_QSerializationSize(BSOverdriveParams* self)
{
	BSCounterStorage sizeCounter;
	self->Run(&sizeCounter);
	uint64_t result = BSCounterStorage_GetPosition(&sizeCounter);
	BSStorage_dtor(&sizeCounter);
	return (uint32_t)result;
}
}   // namespace ns_BSAudioEffects_BSOverdriveParams_QSerializationSize

// @f4 0x141aebd20  bsaudio/BSIAudioEffect.cpp:111
namespace ns_BSAudioEffects_BSOverdriveParams_Serialize {
struct BSStorage;
extern int BSStorage_PrepareStreamBuffer(BSStorage*, unsigned);

struct OutputMethods {
    void (*operations[5])();
    int (*write)(BSStorage*, unsigned, const void*);
};

struct BSStorage {
    OutputMethods* methods;
    void* source;
    StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;

    template <class T>
    int put(T& value) {
        int error;
        if (UseStreamBuffer && upStreamBuffer) {
            error = BSStorage_PrepareStreamBuffer(this, sizeof(T));
            if (!error) {
                StreamBuffer* active = upStreamBuffer;
                *reinterpret_cast<T*>(active->cursor) = value;
                active->cursor += sizeof(T);
            }
        } else {
            error = methods->write(this, sizeof(T), &value);
        }
        return error;
    }
};

struct BSOverdriveParams {
    void* methods;
    float gain, mix, output, drive;
};

bool BSAudioEffects_BSOverdriveParams_Serialize(const BSOverdriveParams* effect, BSStorage& stream) {
    {
        unsigned version = 1;
        if (stream.put(version)) goto failed;
    }
    {
        float gain = effect->gain;
        if (stream.put(gain)) goto failed;
    }
    {
        float mix = effect->mix;
        if (stream.put(mix)) goto failed;
    }
    {
        float drive = effect->drive;
        if (stream.put(drive)) goto failed;
    }
    {
        float output = effect->output;
        if (stream.put(output)) goto failed;
    }
    return true;
failed:
    return false;
}
}   // namespace ns_BSAudioEffects_BSOverdriveParams_Serialize

// @f4 0x141aebf40  bsaudio/BSIAudioEffect.cpp:124
namespace ns_BSAudioEffects_BSOverdriveParams_Deserialize {
namespace BSStorageDefs
{
    enum ErrorCode { kSuccess };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(uint64_t position);
    virtual BSStorageDefs::ErrorCode Read(uint64_t size, unsigned char* destination) const;

    template <class T> BSStorageDefs::ErrorCode Read(T& value) const
    {
        T stored;
        const BSStorageDefs::ErrorCode result = Read(sizeof(T), reinterpret_cast<unsigned char*>(&stored));
        if (result == BSStorageDefs::kSuccess) {
            value = stored;
        }
        return result;
    }
};

namespace BSAudioEffects
{
    class BSOverdriveParams
    {
    public:
        virtual bool Deserialize(const BSStorage& aStorage);

    private:
        float inputGain;
        float drive;
        float outputGain;
        float mix;
    };

    // src: PC_PDB_2019 0x141aebf40
    bool BSOverdriveParams::Deserialize(const BSStorage& arBuffer)
    {
        unsigned int version = 0;
        bool readVersion = arBuffer.Read(version) == BSStorageDefs::kSuccess;
        if (readVersion) {
            switch (version) {
            case 1:
                readVersion = arBuffer.Read(inputGain) == BSStorageDefs::kSuccess &&
                    arBuffer.Read(drive) == BSStorageDefs::kSuccess &&
                    arBuffer.Read(mix) == BSStorageDefs::kSuccess &&
                    arBuffer.Read(outputGain) == BSStorageDefs::kSuccess &&
                    arBuffer.GetPosition() == arBuffer.GetSize();
                break;
            default:
                readVersion = false;
                break;
            }
        }
        return readVersion;
    }
}
}   // namespace ns_BSAudioEffects_BSOverdriveParams_Deserialize

// @f4 0x141aec0a0  bsaudio/BSIAudioEffect.cpp:172
float asinf_2(float, float, float);

float BSAudioEffects_BSStateVariableFilterParams_CalculateMaxCenterFreq(float afSampleRate, float afQValue)
{
    const float value41 = 2.0f;
    const float value201 = 1.0f;
    const float callResult391 = asinf_2((value201 - (value201 / (afQValue * value41))), (afQValue * value41), (value201 / (afQValue * value41)));
    const float value441 = 0.318309873f;
    return (callResult391 * (afSampleRate * value441));
}

// @f4 0x141aec0f0  bsaudio/BSIAudioEffect.cpp:154
namespace ns_BSAudioEffects_BSStateVariableFilterParams_GetKeyS {
extern unsigned int S3_BSIAudioEffect;
extern unsigned int uiid_BSIAudioEffect_2;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "BSStateVariableFilter", cached in a function-local static)
unsigned int GetTypeCRC_BSStateVariableFilter()
{
    if (!(S3_BSIAudioEffect & 1))
    {
        S3_BSIAudioEffect |= 1;
        unsigned int crc;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "BSStateVariableFilter", BSCRC32::FORCE_CASE_NONE, 0);
        uiid_BSIAudioEffect_2 = crc;
    }
    return uiid_BSIAudioEffect_2;
}
}   // namespace ns_BSAudioEffects_BSStateVariableFilterParams_GetKeyS

// @f4 0x141aec140  bsaudio/BSIAudioEffect.cpp:154
namespace ns_BSAudioEffects_BSStateVariableFilterParams_GetKey {
extern unsigned int S3_BSIAudioEffect;
extern unsigned int uiid_BSIAudioEffect_2;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// A BSStateVariableFilter type object's CRC getter (it does not use the object).
struct LocalBSStateVariableFilter {
    unsigned int GetTypeCRC() const;
};

// src: string (CRC32 of "BSStateVariableFilter", cached in a function-local static; another copy hashes the same string, so the address is appended)
unsigned int LocalBSStateVariableFilter::GetTypeCRC() const
{
    if (!(S3_BSIAudioEffect & 1))
    {
        S3_BSIAudioEffect |= 1;
        unsigned int crc;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "BSStateVariableFilter", BSCRC32::FORCE_CASE_NONE, 0);
        uiid_BSIAudioEffect_2 = crc;
    }
    return uiid_BSIAudioEffect_2;
}
}   // namespace ns_BSAudioEffects_BSStateVariableFilterParams_GetKey

// @f4 0x141aec190  bsaudio/BSIAudioEffect.cpp:154
namespace ns_BSAudioEffects_BSStateVariableFilterParams_GetNameS {
extern char BSAudioEffects_sBSStateVariableFilterParamsNameC;

class BGSProcedureRangeExecState
{
public:
    const void* BSAudioEffects_BSStateVariableFilterParams_GetNameS() const;
};

const void* BGSProcedureRangeExecState::BSAudioEffects_BSStateVariableFilterParams_GetNameS() const
{
    return &BSAudioEffects_sBSStateVariableFilterParamsNameC;
}
}   // namespace ns_BSAudioEffects_BSStateVariableFilterParams_GetNameS

// @f4 0x141aec1a0  bsaudio/BSIAudioEffect.cpp:154
namespace ns_BSAudioEffects_BSStateVariableFilterParams_GetName {
extern char BSAudioEffects_sBSStateVariableFilterParamsNameC;

class BGSProcedureRangeExecState
{
public:
    const void* BSAudioEffects_BSStateVariableFilterParams_GetName() const;
};

const void* BGSProcedureRangeExecState::BSAudioEffects_BSStateVariableFilterParams_GetName() const
{
    return &BSAudioEffects_sBSStateVariableFilterParamsNameC;
}
}   // namespace ns_BSAudioEffects_BSStateVariableFilterParams_GetName

// @f4 0x141aec1b0  bsaudio/BSIAudioEffect.cpp:181
namespace ns_BSAudioEffects_BSStateVariableFilterParams_Clone {
namespace BSCRC32
{
    enum ForceCaseMode
    {
        kNone = 0
    };

    unsigned int GenerateCRC(unsigned int& arCRC, const char* __restrict apString, ForceCaseMode aeCaseMode, unsigned int auiInitialCRC);
    void GenerateCRC(unsigned int& arCRC, unsigned int auiValue, unsigned int auiInitialCRC);
}


struct IBSTCreator_AudioParams
{
    virtual ~IBSTCreator_AudioParams();
    virtual BSIAudioEffectParameters* Create() const = 0;
};

struct FactoryEntry
{
    uint32_t key;
    IBSTCreator_AudioParams* value;
    FactoryEntry* pNext;
};

struct FactoryManager
{
    uint8_t pad00[0x0c];
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    const FactoryEntry* pSentinel;
    uint8_t pad20[0xc0];
    FactoryEntry* pEntries;
};

FactoryManager& BSTSingletonImplicit_QInstance_BSIAudioEffectParameters();

extern uint32_t uiid_BSIAudioEffect_2;
extern uint32_t S3_BSIAudioEffect;

namespace BSAudioEffects
{
    class BSStateVariableFilterParams : public BSIAudioEffectParameters
    {
    public:
        enum FILTER_MODE
        {
            kLowPass = 0
        };

        virtual BSIAudioEffectParameters* Clone() const;

        float fCenterFreq;
        float fQValue;
        FILTER_MODE eFilterMode;
    };
}

inline uint32_t GetFilterTypeCRC()
{
    if ((S3_BSIAudioEffect & 1) == 0)
    {
        S3_BSIAudioEffect |= 1;
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, "BSStateVariableFilter", BSCRC32::kNone, 0);
        uiid_BSIAudioEffect_2 = crc;
    }
    return uiid_BSIAudioEffect_2;
}

inline uint32_t CalcHash(uint32_t auiKey)
{
    uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, auiKey, 0);
    return uiHash;
}

inline const FactoryEntry* FindEntryInChain(const FactoryEntry* pEntry, uint32_t uiKey, const FactoryEntry* pSentinel)
{
    const FactoryEntry* pFound = 0;
    do
    {
        if (pEntry->key == uiKey)
        {
            pFound = pEntry;
            break;
        }
        pEntry = pEntry->pNext;
    } while (pEntry && pEntry != pSentinel);
    return pFound;
}

// src: PC_PDB_2019 0x141aec1b0
BSIAudioEffectParameters* BSAudioEffects::BSStateVariableFilterParams::Clone() const
{
    uint32_t uiKey = GetFilterTypeCRC();
    BSIAudioEffectParameters* pCreated = 0;
    FactoryManager& rFactory = BSTSingletonImplicit_QInstance_BSIAudioEffectParameters();
    uint32_t uiHash = CalcHash(uiKey);
    if (rFactory.pEntries)
    {
        const FactoryEntry* pEntry = &rFactory.pEntries[uiHash & (rFactory.uiSize - 1)];
        if (pEntry && pEntry->pNext)
        {
            const FactoryEntry* pFound = FindEntryInChain(pEntry, uiKey, rFactory.pSentinel);
            if (pFound && pFound->value)
            {
                pCreated = pFound->value->Create();
            }
        }
    }
    BSStateVariableFilterParams* pClone = static_cast<BSStateVariableFilterParams*>(pCreated);
    pClone->fCenterFreq = fCenterFreq;
    pClone->fQValue = fQValue;
    pClone->eFilterMode = eFilterMode;
    return pClone;
}
}   // namespace ns_BSAudioEffects_BSStateVariableFilterParams_Clone

// @f4 0x141aec330  bsaudio/BSIAudioEffect.cpp:205
namespace ns_BSAudioEffects_BSStateVariableFilterParams_QSerializationSize {
struct BSIntrusiveRefCounted
{
	BSIntrusiveRefCounted() : refCount(0) {}
	uint32_t refCount;     // 0x08
};

class BSStorage : public BSIntrusiveRefCounted
{
public:
	BSStorage() : info(0) {}
	virtual void v0();

	void* info;         // 0x10
};

class BSCounterStorage : public BSStorage
{
public:
	BSCounterStorage() : flag(0), b(0), c(0) {}
	virtual void v0();

	uint8_t flag;       // 0x18
	uint64_t b;         // 0x20
	uint64_t c;         // 0x28
};

class BSStateVariableFilterParams
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void Run(BSCounterStorage* storage);
};

uint64_t BSCounterStorage_GetPosition(BSCounterStorage* storage) throw();
void BSStorage_dtor(BSCounterStorage* storage) throw();

uint32_t BSAudioEffects_BSStateVariableFilterParams_QSerializationSize(BSStateVariableFilterParams* self)
{
	BSCounterStorage sizeCounter;
	self->Run(&sizeCounter);
	uint64_t result = BSCounterStorage_GetPosition(&sizeCounter);
	BSStorage_dtor(&sizeCounter);
	return (uint32_t)result;
}
}   // namespace ns_BSAudioEffects_BSStateVariableFilterParams_QSerializationSize

// @f4 0x141aec390  bsaudio/BSIAudioEffect.cpp:215
namespace ns_BSAudioEffects_BSStateVariableFilterParams_Serialize {
// Storage the audio-effect parameters serialize through. The stream buffer is the byte
// window PrepareStreamBuffer grows; pvCurrent is where the next value lands.
namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSucceeded = 0,
    };

    struct StreamBuffer
    {
        void* unk00;
        void* GetSize;
        float* pvCurrent;
    };
}


class BSStorage
{
public:
    virtual ~BSStorage();
    virtual int GetSize();
    virtual int GetPosition();
    virtual int Seek();
    virtual int Read();
    virtual BSStorageDefs::ErrorCode Write(unsigned long long uiSize, const void* pvData);

    // Append one value: straight into the stream buffer when there is one, otherwise
    // through the storage's own write. Four bytes for every parameter field.
    template <class T>
    __forceinline bool Put(T value);

    BSIntrusiveRefCounted refCounted;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

// Growing the stream buffer is private to BSStorage; called through its address.
extern BSStorageDefs::ErrorCode BSStorage_PrepareStreamBuffer(BSStorage* pStorage, unsigned long long uiSize);

template <class T>
__forceinline bool BSStorage::Put(T value)
{
    if (UseStreamBuffer && upStreamBuffer) {
        if (BSStorage_PrepareStreamBuffer(this, sizeof(T)) != 0) {
            return false;
        }
        BSStorageDefs::StreamBuffer* buf = upStreamBuffer;
        *(T*)buf->pvCurrent = value;
        buf->pvCurrent += 1;
    } else {
        if (Write(sizeof(T), &value) != 0) {
            return false;
        }
    }
    return true;
}

namespace BSAudioEffects
{
    class BSIAudioEffectParameters
    {
    public:
        virtual ~BSIAudioEffectParameters();
        virtual int GetSize();
        virtual int GetPosition();
        virtual int Seek();
        virtual int Read();
        virtual int unk28();
    };

    class BSStateVariableFilterParams : public BSIAudioEffectParameters
    {
    public:
        enum FILTER_MODE
        {
            kModeLowPass = 0,
            kModeHighPass = 1,
        };

        float fCenterFreq;
        float fQValue;
        FILTER_MODE eFilterMode;

        virtual bool Serialize(BSStorage& arBuffer) const;
    };

    // src: PC_PDB_2019 0x141aec390
    bool BSStateVariableFilterParams::Serialize(BSStorage& arBuffer) const
    {
        // The parameters are written as a version word, then the two filter floats and
        // the filter mode, each four bytes wide.
        if (!arBuffer.Put((uint32_t)1)) {
            goto fail;
        }
        if (!arBuffer.Put(fCenterFreq)) {
            goto fail;
        }
        if (!arBuffer.Put(fQValue)) {
            goto fail;
        }
        if (!arBuffer.Put(eFilterMode)) {
            goto fail;
        }
        return true;

    fail:
        return false;
    }
}
}   // namespace ns_BSAudioEffects_BSStateVariableFilterParams_Serialize

// @f4 0x141aec540  bsaudio/BSIAudioEffect.cpp:227
namespace ns_BSAudioEffects_BSStateVariableFilterParams_Deserialize {
namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0
    };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(uint64_t auiOffset, int aeMode) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t auiBytes, uint8_t* apBuffer) const;

    template <class T>
    bool ReadValue(T& arValue) const
    {
        T tmp;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), reinterpret_cast<uint8_t*>(&tmp));
        if (eResult == BSStorageDefs::kSuccess)
            arValue = tmp;
        return eResult == BSStorageDefs::kSuccess;
    }
};

namespace BSAudioEffects
{
    class BSStateVariableFilterParams : public BSIAudioEffectParameters
    {
    public:
        enum FILTER_MODE
        {
            kLowPass = 0
        };

        virtual bool Deserialize(const BSStorage& arBuffer);

        float fCenterFreq;
        float fQValue;
        FILTER_MODE eFilterMode;
    };
}

// src: PC_PDB_2019 0x141aec540
bool BSAudioEffects::BSStateVariableFilterParams::Deserialize(const BSStorage& arBuffer)
{
    uint32_t uiVersion = 0;
    bool bResult = arBuffer.ReadValue(uiVersion);
    if (bResult)
    {
        switch (uiVersion)
        {
        case 1:
            {
            bResult = arBuffer.ReadValue(fCenterFreq) && arBuffer.ReadValue(fQValue);
            uint32_t uiMode = 0;
            bResult = bResult && arBuffer.ReadValue(uiMode);
            eFilterMode = (FILTER_MODE)uiMode;
            bResult = bResult && arBuffer.GetPosition() == arBuffer.GetSize();
            }
            break;
        default:
            bResult = false;
            break;
        }
    }
    return bResult;
}
}   // namespace ns_BSAudioEffects_BSStateVariableFilterParams_Deserialize

// @f4 0x141aec680  bsaudio/BSIAudioEffect.cpp:256
extern uint32_t S4_BSIAudioEffect;
extern uint32_t uiid_BSIAudioEffect_3;

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* text, uint32_t length, uint32_t seed);

// Type identifier of the delay effect: the hash of its name, computed on first use.
uint32_t BSAudioEffects_BSDelayEffectParams_GetKeyS()
{
    if (!(S4_BSIAudioEffect & 1))
    {
        S4_BSIAudioEffect |= 1;
        uint32_t hash;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "BSDelayEffect", BSCRC32::FORCE_CASE_NONE, 0);
        uiid_BSIAudioEffect_3 = hash;
    }
    return uiid_BSIAudioEffect_3;
}

// @f4 0x141aec6d0  bsaudio/BSIAudioEffect.cpp:256
namespace ns_BSAudioEffects_BSDelayEffectParams_GetKey {
extern unsigned int S4_BSIAudioEffect;
extern unsigned int uiid_BSIAudioEffect_3;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// A BSDelayEffect type object's CRC getter (it does not use the object).
struct LocalBSDelayEffect {
    unsigned int GetTypeCRC() const;
};

// src: string (CRC32 of "BSDelayEffect", cached in a function-local static)
unsigned int LocalBSDelayEffect::GetTypeCRC() const
{
    if (!(S4_BSIAudioEffect & 1))
    {
        S4_BSIAudioEffect |= 1;
        unsigned int crc;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "BSDelayEffect", BSCRC32::FORCE_CASE_NONE, 0);
        uiid_BSIAudioEffect_3 = crc;
    }
    return uiid_BSIAudioEffect_3;
}
}   // namespace ns_BSAudioEffects_BSDelayEffectParams_GetKey

// @f4 0x141aec720  bsaudio/BSIAudioEffect.cpp:256
namespace ns_BSAudioEffects_BSDelayEffectParams_GetNameS {
extern char BSAudioEffects_sBSDelayEffectParamsNameC;

class BGSProcedureRangeExecState
{
public:
    const void* BSAudioEffects_BSDelayEffectParams_GetNameS() const;
};

const void* BGSProcedureRangeExecState::BSAudioEffects_BSDelayEffectParams_GetNameS() const
{
    return &BSAudioEffects_sBSDelayEffectParamsNameC;
}
}   // namespace ns_BSAudioEffects_BSDelayEffectParams_GetNameS

// @f4 0x141aec730  bsaudio/BSIAudioEffect.cpp:256
namespace ns_BSAudioEffects_BSDelayEffectParams_GetName {
extern char BSAudioEffects_sBSDelayEffectParamsNameC;

class BGSProcedureRangeExecState
{
public:
    const void* BSAudioEffects_BSDelayEffectParams_GetName() const;
};

const void* BGSProcedureRangeExecState::BSAudioEffects_BSDelayEffectParams_GetName() const
{
    return &BSAudioEffects_sBSDelayEffectParamsNameC;
}
}   // namespace ns_BSAudioEffects_BSDelayEffectParams_GetName

// @f4 0x141aec740  bsaudio/BSIAudioEffect.cpp:271
namespace ns_BSAudioEffects_BSDelayEffectParams_Clone {
namespace BSAudioEffects {
// src: PC_PDB_2019 0x141aec740
class BSDelayEffectParams : public BSIAudioEffectParameters {
public:
    static unsigned int GetKeyS(); // src: PC_PDB_2019 0x141aec680
    virtual BSIAudioEffectParameters* Clone() const;

private:
    float WetPct;
    float FeedbackPct;
    unsigned int DelayMS;
};
}

// src: PC_PDB_2019 0x141b10470
namespace BSCRC32 {
enum ForceCaseMode {
    PreserveCase // src: reasoned name for the default CRC mode
};

unsigned int GenerateCRC(unsigned int& crc, const char* __restrict text, ForceCaseMode mode, unsigned int seed) throw();
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed); // src: PC_PDB_2019 0x141b107a0
}



// src: PC_PDB_2019 0x1402cb120
template <class Key, class Creator, int CapacityBits, template <class> class Singleton>
class BSTFactoryManager {
public:
    // src: reasoned names for the creator table and its collision chains
    struct Entry {
        Key key;
        const Creator* creator;
        Entry* next;
    };

    // src: reasoned names for looking up an effect's registered creator
    const Entry* Find(const Key& key) const {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);

        if (!entries) {
            return nullptr;
        }

        const Entry* entry = &entries[(capacity - 1) & hash];
        if (!entry || !entry->next) {
            return nullptr;
        }

        do {
            if (entry->key == key) {
                goto found;
            }
            entry = entry->next;
        } while (entry && entry != sentinel);
        entry = nullptr;

    found:
        return entry;
    }

    // src: reasoned names for the scatter table layout
    uint64_t reserved;
    unsigned int reservedFlags;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    const Entry* sentinel;
    Entry inlineEntries[1 << CapacityBits];
    Entry* entries;
};

extern unsigned int uiid_BSIAudioEffect_3; // src: cached "BSDelayEffect" CRC
extern unsigned int S4_BSIAudioEffect; // src: initialization flags for the cached CRC

inline unsigned int BSAudioEffects::BSDelayEffectParams::GetKeyS() {
    const unsigned int initialized = 1;
    const unsigned int flags = S4_BSIAudioEffect;
    if (!(flags & initialized)) {
        S4_BSIAudioEffect = flags | initialized;
        unsigned int key;
        BSCRC32::GenerateCRC(key, "BSDelayEffect", BSCRC32::PreserveCase, 0);
        uiid_BSIAudioEffect_3 = key;
        return key;
    }
    return uiid_BSIAudioEffect_3;
}

// src: PC_PDB_2019 0x141aec740
BSIAudioEffectParameters* BSAudioEffects::BSDelayEffectParams::Clone() const {
    const unsigned int key = GetKeyS();

    typedef BSTFactoryManager<unsigned int, IBSTCreator<BSIAudioEffectParameters>, 3, BSTSingletonImplicit> Factory;
    BSIAudioEffectParameters* result = nullptr;
    Factory& factory = BSTSingletonImplicit<Factory>::QInstance();
    const Factory::Entry* entry = factory.Find(key);
    if (entry) {
        const IBSTCreator<BSIAudioEffectParameters>* creator = entry->creator;
        if (creator) {
            result = creator->Create();
        }
    }

    *static_cast<BSDelayEffectParams*>(result) = *this;
    return result;
}
}   // namespace ns_BSAudioEffects_BSDelayEffectParams_Clone

// @f4 0x141aec8c0  bsaudio/BSIAudioEffect.cpp:298
namespace ns_BSAudioEffects_BSDelayEffectParams_QSerializationSize {
class BSCounterStorage;

extern "C" uint64_t BSCounterStorage_GetPosition(BSCounterStorage* aStorage);
extern "C" void BSStorage_dtor(BSCounterStorage* aStorage);

class BSStorage
{
public:
    BSStorage() : uiRefCount(0), upStreamBuffer__Myptr(0), UseStreamBuffer(0) {}
    virtual void vf0();

    uint32_t uiRefCount;
    void* upStreamBuffer__Myptr;
    uint8_t UseStreamBuffer;
};

class BSCounterStorage : public BSStorage
{
public:
    BSCounterStorage() : uiBufferSize(0), uiCurrentPos(0) {}

    void* uiBufferSize;
    void* uiCurrentPos;
};

namespace BSAudioEffects
{
class BSIAudioEffectParameters
{
public:
    virtual ~BSIAudioEffectParameters();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void Serialize(BSCounterStorage& aStorage) const;
    virtual unsigned int QSerializationSize() const;
};

class BSDelayEffectParams : public BSIAudioEffectParameters
{
public:
    virtual unsigned int QSerializationSize() const;

    float WetPct;
    float FeedbackPct;
    unsigned int DelayMS;
};
}

// src: PC_PDB_2019 0x141aec8c0
unsigned int BSAudioEffects::BSDelayEffectParams::QSerializationSize() const
{
    BSCounterStorage sizeCounter;
    Serialize(sizeCounter);
    uint64_t size = BSCounterStorage_GetPosition(&sizeCounter);
    BSStorage_dtor(&sizeCounter);
    return static_cast<unsigned int>(size);
}
}   // namespace ns_BSAudioEffects_BSDelayEffectParams_QSerializationSize

// @f4 0x141aec920  bsaudio/BSIAudioEffect.cpp:309
namespace ns_BSAudioEffects_BSDelayEffectParams_Serialize {
namespace BSStorageDefs {
enum ErrorCode {
  kNone = 0
};
}

class BSStorage {
public:
  virtual ~BSStorage();
  virtual unsigned __int64 GetSize() const = 0;
  virtual unsigned __int64 GetPosition() const = 0;
  virtual int Seek(unsigned __int64, int) const = 0;
  virtual int Read(unsigned __int64, unsigned char *) const = 0;
  virtual int Write(unsigned __int64, const unsigned char *) = 0;
  struct Buffer {
    char *start;
    char *end;
    char *cursor;
  };
  unsigned references;
  unsigned char streamFlags[4];
  Buffer *buffer;
  bool buffered;

protected:
  BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 aSize);

public:
  template <class T> int WriteData(T &value) {
    int error;
    if (buffered && buffer) {
      error = PrepareStreamBuffer(sizeof(T));
      if (!error) {
        Buffer *active = buffer;
        *reinterpret_cast<T *>(active->cursor) = value;
        active->cursor += sizeof(T);
      }
    } else {
      error = Write(sizeof(T), reinterpret_cast<const unsigned char *>(&value));
    }
    return error;
  }
};


namespace BSAudioEffects {
class BSDelayEffectParams : public BSIAudioEffectParameters {
public:
  virtual bool Serialize(BSStorage &arBuffer) const;
  float WetPct;
  float FeedbackPct;
  unsigned int DelayMS;
};
} // namespace BSAudioEffects

// src: PC_PDB_2019 0x141aec920
bool BSAudioEffects::BSDelayEffectParams::Serialize(BSStorage &arBuffer) const {
  {
    unsigned version = 1;
    if (arBuffer.WriteData(version))
      goto failed;
  }
  {
    float wetPct = WetPct;
    if (arBuffer.WriteData(wetPct))
      goto failed;
  }
  {
    float feedbackPct = FeedbackPct;
    if (arBuffer.WriteData(feedbackPct))
      goto failed;
  }
  {
    unsigned delayMS = DelayMS;
    if (arBuffer.WriteData(delayMS))
      goto failed;
  }
  return true;
failed:
  return false;
}
}   // namespace ns_BSAudioEffects_BSDelayEffectParams_Serialize

// @f4 0x141aecad0  bsaudio/BSIAudioEffect.cpp:322
namespace ns_BSAudioEffects_BSDelayEffectParams_Deserialize {
namespace BSStorageDefs
{
    enum ErrorCode { kSuccess = 0 };
    enum SeekMode { kSeekSet = 0 };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const;                                                    // +0x08
    virtual unsigned __int64 GetPosition() const;                                                // +0x10
    virtual BSStorageDefs::ErrorCode Seek(unsigned __int64 auiOffset, BSStorageDefs::SeekMode aeMode) const;   // +0x18
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, unsigned char* apBytes) const;         // +0x20

    template <class T>
    __forceinline bool ReadValue(T& arValue) const
    {
        T kValue;
        if (Read(sizeof(T), reinterpret_cast<unsigned char*>(&kValue)) != BSStorageDefs::kSuccess)
            return false;
        arValue = kValue;
        return true;
    }

    template <class T>
    bool ReadVersion(T& arValue) const
    {
        T kValue;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), reinterpret_cast<unsigned char*>(&kValue));
        if (eResult == BSStorageDefs::kSuccess)
            arValue = kValue;
        return eResult == BSStorageDefs::kSuccess;
    }

    char pad08[0x18];
};


namespace BSAudioEffects
{
    class BSDelayEffectParams : public BSIAudioEffectParameters
    {
    public:
        virtual bool Deserialize(const BSStorage& arBuffer);

        float WetPct;          // +0x08
        float FeedbackPct;     // +0x0c
        unsigned int DelayMS;  // +0x10
    };
}

// src: PC_PDB_2019 0x141aecad0
bool BSAudioEffects::BSDelayEffectParams::Deserialize(const BSStorage& arBuffer)
{
    unsigned int uiVersion = 0;
    bool bResult = arBuffer.ReadVersion(uiVersion);
    if (bResult) {
        switch (uiVersion) {
        case 1:
            bResult = arBuffer.ReadValue(WetPct) && arBuffer.ReadValue(FeedbackPct) && arBuffer.ReadValue(DelayMS)
                && arBuffer.GetPosition() == arBuffer.GetSize();
            break;
        default:
            bResult = false;
            break;
        }
    }
    return bResult;
}
}   // namespace ns_BSAudioEffects_BSDelayEffectParams_Deserialize

// @f4 0x141aecc10  bscore/BSTArray.h:700
namespace ns_BSTArray_EffectIDData_BSTArrayHeapAllocator_ForEach_lambda_1a25823b {
class BSAudioEffectTypeVisitorBase
{
public:
    virtual uint32_t unknown000(void* data, uint32_t value);
};

class Visitor
{
public:
    BSAudioEffectTypeVisitorBase* callback;
};

class Item
{
public:
    void* data;
    uint32_t value;
};

class ItemArray
{
public:
    uint32_t BSTArray_EffectIDData_BSTArrayHeapAllocator_ForEach_lambda_1a25823b(Visitor* visitor) const;

    Item** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_EffectIDData_BSTArrayHeapAllocator_ForEach_lambda_1a25823b(Visitor* functor) const
{
    uint32_t result = 1;
    Item* const* begin = count == 0 ? 0 : items;
    Item* const* end = count == 0 ? 0 : items + count;
    for (Item* const* element = begin; element != end; ++element)
    {
        Item* item = *element;
        BSAudioEffectTypeVisitorBase* callback = functor->callback;
        uint32_t value = item->value;
        result = callback->unknown000(item->data, value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EffectIDData_BSTArrayHeapAllocator_ForEach_lambda_1a25823b

// @f4 0x141aecc90  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSIAudioEffect {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSIAudioEffectParameters(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSIAudioEffect(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSIAudioEffectParameters(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSIAudioEffect

// @f4 0x141aece00  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSIAudioEffect {
extern "C" void BSCRC32_GenerateCRC_2(void* out, uint32_t value, uint32_t zero);
extern "C" bool BSTScatterTableKernel_SetAt_BSIAudioEffect(void* self, void* a, uint32_t b, void* c, void* d, void* e);
extern "C" void BSTScatterTableBase_Rehash_BSIAudioEffectParameters(void* self);

extern "C" void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSIAudioEffect(void* self, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    uint32_t local;
    BSCRC32_GenerateCRC_2(&local, *aKey, 0);
    uint32_t r14d = local;
    void* rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xd8);
    if (!BSTScatterTableKernel_SetAt_BSIAudioEffect(self, rdx, r14d, aKey, aValue, arPreviousValue)) {
        do {
            BSTScatterTableBase_Rehash_BSIAudioEffectParameters(self);
            rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xd8);
        } while (!BSTScatterTableKernel_SetAt_BSIAudioEffect(self, rdx, r14d, aKey, aValue, arPreviousValue));
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSIAudioEffect

// @f4 0x141aecea0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BSDelayEffectParams {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_BSDelayEffectParams[];
extern const void* const AutoRegisterCreator_vftable_BSDelayEffectParams[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_BSIAudioEffectParameters();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSIAudioEffect_2(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_BSDelayEffectParams(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_BSDelayEffectParams(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_BSDelayEffectParams;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSIAudioEffect_2(BSTSingletonImplicit_QInstance_BSIAudioEffectParameters()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_BSDelayEffectParams;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_BSDelayEffectParams

// @f4 0x141aecef0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BSOverdriveParams {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_BSOverdriveParams[];
extern const void* const AutoRegisterCreator_vftable_BSOverdriveParams[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_BSIAudioEffectParameters();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSIAudioEffect_2(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_BSOverdriveParams(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_BSOverdriveParams(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_BSOverdriveParams;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSIAudioEffect_2(BSTSingletonImplicit_QInstance_BSIAudioEffectParameters()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_BSOverdriveParams;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_BSOverdriveParams

// @f4 0x141aecf40  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BSStateVariableFilterParams {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_BSStateVariableFilterParams[];
extern const void* const AutoRegisterCreator_vftable_BSStateVariableFilterParams[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_BSIAudioEffectParameters();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSIAudioEffect_2(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_BSStateVariableFilterParams(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_BSStateVariableFilterParams(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_BSStateVariableFilterParams;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSIAudioEffect_2(BSTSingletonImplicit_QInstance_BSIAudioEffectParameters()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_BSStateVariableFilterParams;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_BSStateVariableFilterParams

// @f4 0x141aecf90  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSDelayEffectParams {
namespace BSAudioEffects
{
    class BSDelayEffectParams;
}

struct AudioEffectFactoryMap;
typedef BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters> DelayEffectCreator;

template <class Key, class Product, int BucketCount>
class BSTCreateFactoryManager;

typedef BSTCreateFactoryManager<uint32_t, BSIAudioEffectParameters, 3> AudioEffectFactoryManager;

template <class Creator, class Manager>
class AutoRegisterFactory;

typedef AutoRegisterFactory<DelayEffectCreator, AudioEffectFactoryManager> DelayEffectFactory;

struct AudioEffectFactoryMap
{
    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSIAudioEffect_2(const uint32_t& key, DelayEffectFactory* const& factory);
};

template <class Key, class Product, int BucketCount>
class BSTCreateFactoryManager
{
public:
    const void* dispatch;
    AudioEffectFactoryMap factories;

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_BSIAudioEffectParameters();
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const uint32_t& key)
    {
        Manager::BSTSingletonImplicit_QInstance_BSIAudioEffectParameters()->factories.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSIAudioEffect_2(key, this);
    }

    AutoRegisterFactory* AutoRegisterFactory_ctor_BSDelayEffectParams(const uint32_t& key);
};

template <>
DelayEffectFactory* DelayEffectFactory::AutoRegisterFactory_ctor_BSDelayEffectParams(const uint32_t& aIdentifier)
{
    this->AutoRegisterFactory::AutoRegisterFactory(aIdentifier);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_BSDelayEffectParams

// @f4 0x141aecfe0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSOverdriveParams {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const AutoRegisterFactory_vftable_BSOverdriveParams[];

struct Key {
    const void* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_BSIAudioEffectParameters();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSIAudioEffect_2(void* factories, const Key& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct LocalAutoRegisterFactory {
    const void* const* vftable;

    LocalAutoRegisterFactory* AutoRegisterFactory_ctor_BSOverdriveParams(const Key& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
LocalAutoRegisterFactory* LocalAutoRegisterFactory::AutoRegisterFactory_ctor_BSOverdriveParams(const Key& aIdentifier)
{
    vftable = AutoRegisterFactory_vftable_BSOverdriveParams;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSIAudioEffect_2(BSTSingletonImplicit_QInstance_BSIAudioEffectParameters()->factories, aIdentifier, self);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_BSOverdriveParams

// @f4 0x141aed030  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSStateVariableFilterParams {
namespace BSAudioEffects
{
    class BSStateVariableFilterParams;
}

struct AudioEffectFactoryMap;
typedef BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters> StateVariableFilterCreator;

template <class Key, class Product, int BucketCount>
class BSTCreateFactoryManager;

typedef BSTCreateFactoryManager<uint32_t, BSIAudioEffectParameters, 3> AudioEffectFactoryManager;

template <class Creator, class Manager>
class AutoRegisterFactory;

typedef AutoRegisterFactory<StateVariableFilterCreator, AudioEffectFactoryManager> StateVariableFilterFactory;

struct AudioEffectFactoryMap
{
    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSIAudioEffect_2(const uint32_t& key, StateVariableFilterFactory* const& factory);
};

template <class Key, class Product, int BucketCount>
class BSTCreateFactoryManager
{
public:
    const void* dispatch;
    AudioEffectFactoryMap factories;

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_BSIAudioEffectParameters();
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const uint32_t& key)
    {
        Manager::BSTSingletonImplicit_QInstance_BSIAudioEffectParameters()->factories.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSIAudioEffect_2(key, this);
    }

    AutoRegisterFactory* AutoRegisterFactory_ctor_BSStateVariableFilterParams(const uint32_t& key);
};

template <>
StateVariableFilterFactory* StateVariableFilterFactory::AutoRegisterFactory_ctor_BSStateVariableFilterParams(const uint32_t& aIdentifier)
{
    this->AutoRegisterFactory::AutoRegisterFactory(aIdentifier);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_BSStateVariableFilterParams

// @f4 0x141aed080  bscore/BSTArray.inl:43
namespace ns_BSTArray_EffectIDData_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_EffectIDData_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_EffectIDData_BSTArrayHeapAllocator_ctor

// @f4 0x141aed190  bsaudio/BSIAudioEffect.cpp:26
namespace ns_EffectIDData_ctor {
class Registered;

extern BSTArrayHeapAllocator EffectIDA;
extern BSTArrayBase EffectIDA_iSize;

class Registered {
public:
    __forceinline Registered(void* newOwner, uint32_t newId) : owner(newOwner), id(newId) {
        uint32_t index = EffectIDA_iSize.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&EffectIDA), EffectIDA.capacity, sizeof(Registered*));
        if (index != 0xffffffff) {
            new (&static_cast<Registered**>(EffectIDA.data)[index]) Registered*(this);
        }
    }

    void* owner;
    uint32_t id;
};

// Constructs an entry and records it in the global registry.
Registered EffectIDData_ctor(void* arsName, uint32_t auiID) {
    return Registered(arsName, auiID);
}
}   // namespace ns_EffectIDData_ctor

// @f4 0x141aed270  bscore/BSTArray.inl:155
namespace ns_BSTArray_EffectIDData_BSTArrayHeapAllocator_dtor {
struct Anonymous_namespace_EffectIDData;  // `anonymous_namespace'::EffectIDData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<`anonymous_namespace'::EffectIDData*, BSTArrayHeapAllocator>
struct Anonymous_namespace_EffectIDDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_EffectIDData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Anonymous_namespace_EffectIDDataPtrArray::BSTArray_EffectIDData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_EffectIDData_BSTArrayHeapAllocator_dtor

// @f4 0x141aed3c0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BSDelayEffectParams {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSAudioEffects {
    class BSDelayEffectParams;
}

class BSIAudioEffectParameters;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSDelayEffectParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@)
template <>
struct BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters> : public IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBSDelayEffectParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@V?$BSTCreateFactoryManager@IVBSIAudioEffectParameters@@$02@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> : public BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VBSDelayEffectParams@BSAudioEffects@@V?$BSTCreateFactoryManager@IVBSIAudioEffectParameters@@$02@@@@)
template <>
struct AutoRegisterCreator<BSAudioEffects::BSDelayEffectParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> : public AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<BSAudioEffects::BSDelayEffectParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<BSAudioEffects::BSDelayEffectParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<BSAudioEffects::BSDelayEffectParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BSDelayEffectParams

// @f4 0x141aed410
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BSOverdriveParams {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSAudioEffects {
    class BSOverdriveParams;
}

class BSIAudioEffectParameters;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSOverdriveParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@)
template <>
struct BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters> : public IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBSOverdriveParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@V?$BSTCreateFactoryManager@IVBSIAudioEffectParameters@@$02@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> : public BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VBSOverdriveParams@BSAudioEffects@@V?$BSTCreateFactoryManager@IVBSIAudioEffectParameters@@$02@@@@)
template <>
struct AutoRegisterCreator<BSAudioEffects::BSOverdriveParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> : public AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<BSAudioEffects::BSOverdriveParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<BSAudioEffects::BSOverdriveParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<BSAudioEffects::BSOverdriveParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BSOverdriveParams

// @f4 0x141aed460
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BSStateVariableFilterParams {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSAudioEffects {
    class BSStateVariableFilterParams;
}

class BSIAudioEffectParameters;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSStateVariableFilterParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@)
template <>
struct BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters> : public IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBSStateVariableFilterParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@V?$BSTCreateFactoryManager@IVBSIAudioEffectParameters@@$02@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> : public BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VBSStateVariableFilterParams@BSAudioEffects@@V?$BSTCreateFactoryManager@IVBSIAudioEffectParameters@@$02@@@@)
template <>
struct AutoRegisterCreator<BSAudioEffects::BSStateVariableFilterParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> : public AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<BSAudioEffects::BSStateVariableFilterParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<BSAudioEffects::BSStateVariableFilterParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<BSAudioEffects::BSStateVariableFilterParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BSStateVariableFilterParams

// @f4 0x141aed4b0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSDelayEffectParams {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSAudioEffects {
    class BSDelayEffectParams;
}

class BSIAudioEffectParameters;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSDelayEffectParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@)
template <>
struct BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters> : public IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBSDelayEffectParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@V?$BSTCreateFactoryManager@IVBSIAudioEffectParameters@@$02@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> : public BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSDelayEffectParams

// @f4 0x141aed500
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSOverdriveParams {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSAudioEffects {
    class BSOverdriveParams;
}

class BSIAudioEffectParameters;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSOverdriveParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@)
template <>
struct BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters> : public IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBSOverdriveParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@V?$BSTCreateFactoryManager@IVBSIAudioEffectParameters@@$02@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> : public BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSOverdriveParams

// @f4 0x141aed550
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSStateVariableFilterParams {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSAudioEffects {
    class BSStateVariableFilterParams;
}

class BSIAudioEffectParameters;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSStateVariableFilterParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@)
template <>
struct BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters> : public IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBSStateVariableFilterParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@V?$BSTCreateFactoryManager@IVBSIAudioEffectParameters@@$02@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> : public BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSStateVariableFilterParams

// @f4 0x141aed5a0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BSDelayEffectParams {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSAudioEffects {
    class BSDelayEffectParams;
}

class BSIAudioEffectParameters;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSDelayEffectParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@)
template <>
struct BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters> : public IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters>* object, unsigned int flags)
{
    object->BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BSDelayEffectParams

// @f4 0x141aed5f0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BSOverdriveParams {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSAudioEffects {
    class BSOverdriveParams;
}

class BSIAudioEffectParameters;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSOverdriveParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@)
template <>
struct BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters> : public IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters>* object, unsigned int flags)
{
    object->BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BSOverdriveParams

// @f4 0x141aed640
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BSStateVariableFilterParams {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSAudioEffects {
    class BSStateVariableFilterParams;
}

class BSIAudioEffectParameters;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSStateVariableFilterParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@)
template <>
struct BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters> : public IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>* object, unsigned int flags)
{
    object->BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BSStateVariableFilterParams

// @f4 0x141aed690
namespace ns_IBSTCreator_BSIAudioEffectParameters_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSIAudioEffectParameters;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (slot 0 of IBSTCreator<BSIAudioEffectParameters>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IBSTCreator<BSIAudioEffectParameters>* object, unsigned int flags)
{
    object->IBSTCreator<BSIAudioEffectParameters>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_IBSTCreator_BSIAudioEffectParameters_scalar_deleting_dtor

// @f4 0x141aed6e0
namespace ns_BSAudioEffects_BSDelayEffectParams_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSIAudioEffectParameters@@)
class BSIAudioEffectParameters {
public:
    virtual ~BSIAudioEffectParameters() {}
};

// src: RTTI (.?AVBSDelayEffectParams@BSAudioEffects@@)
namespace BSAudioEffects {
    class BSDelayEffectParams : public BSIAudioEffectParameters {
    public:
        virtual ~BSDelayEffectParams() {}
    };
}

// src: RTTI (slot 0 of BSAudioEffects::BSDelayEffectParams's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSAudioEffects::BSDelayEffectParams* object, unsigned int flags)
{
    object->BSAudioEffects::BSDelayEffectParams::~BSDelayEffectParams();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSAudioEffects_BSDelayEffectParams_scalar_deleting_dtor

// @f4 0x141aed730
namespace ns_BSIAudioEffectParameters_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSIAudioEffectParameters@@)
class BSIAudioEffectParameters {
public:
    virtual ~BSIAudioEffectParameters() {}
};

// src: RTTI (slot 0 of BSIAudioEffectParameters's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSIAudioEffectParameters* object, unsigned int flags)
{
    object->BSIAudioEffectParameters::~BSIAudioEffectParameters();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSIAudioEffectParameters_scalar_deleting_dtor

// @f4 0x141aed780
namespace ns_BSAudioEffects_BSOverdriveParams_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSIAudioEffectParameters@@)
class BSIAudioEffectParameters {
public:
    virtual ~BSIAudioEffectParameters() {}
};

// src: RTTI (.?AVBSOverdriveParams@BSAudioEffects@@)
namespace BSAudioEffects {
    class BSOverdriveParams : public BSIAudioEffectParameters {
    public:
        virtual ~BSOverdriveParams() {}
    };
}

// src: RTTI (slot 0 of BSAudioEffects::BSOverdriveParams's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSAudioEffects::BSOverdriveParams* object, unsigned int flags)
{
    object->BSAudioEffects::BSOverdriveParams::~BSOverdriveParams();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSAudioEffects_BSOverdriveParams_scalar_deleting_dtor

// @f4 0x141aed7d0
namespace ns_BSAudioEffects_BSStateVariableFilterParams_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSIAudioEffectParameters@@)
class BSIAudioEffectParameters {
public:
    virtual ~BSIAudioEffectParameters() {}
};

// src: RTTI (.?AVBSStateVariableFilterParams@BSAudioEffects@@)
namespace BSAudioEffects {
    class BSStateVariableFilterParams : public BSIAudioEffectParameters {
    public:
        virtual ~BSStateVariableFilterParams() {}
    };
}

// src: RTTI (slot 0 of BSAudioEffects::BSStateVariableFilterParams's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSAudioEffects::BSStateVariableFilterParams* object, unsigned int flags)
{
    object->BSAudioEffects::BSStateVariableFilterParams::~BSStateVariableFilterParams();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSAudioEffects_BSStateVariableFilterParams_scalar_deleting_dtor

// @f4 0x141aed820  bscore/BSTArray.inl:584
namespace ns_BSTArray_EffectIDData_BSTArrayHeapAllocator_Add {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_EffectIDData_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_EffectIDData_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_EffectIDData_BSTArrayHeapAllocator_Add

// @f4 0x141aed880  bscore/BSTArray.inl:731
namespace ns_BSTArray_EffectIDData_BSTArrayHeapAllocator_AddUninitialized {
struct Anonymous_namespace_EffectIDData;  // `anonymous_namespace'::EffectIDData

// BSTArray<`anonymous_namespace'::EffectIDData*, BSTArrayHeapAllocator>
struct Anonymous_namespace_EffectIDDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_EffectIDDataPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Anonymous_namespace_EffectIDData*));
}
}   // namespace ns_BSTArray_EffectIDData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141aed8d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_EffectIDData_BSTArrayHeapAllocator_Clear {
struct Anonymous_namespace_EffectIDData;  // `anonymous_namespace'::EffectIDData

// BSTArray<`anonymous_namespace'::EffectIDData*, BSTArrayHeapAllocator>
struct Anonymous_namespace_EffectIDDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Anonymous_namespace_EffectIDDataPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_EffectIDData_BSTArrayHeapAllocator_Clear

// @f4 0x141aed920  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_BSDelayEffectParams {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

namespace BSAudioEffects {
class BSDelayEffectParams : public BSIAudioEffectParameters {
public:
    BSDelayEffectParams() : feedback(0.0f), wetMix(0.0f), delayMS(0) {}
    static void* operator new(size_t size) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    virtual ~BSDelayEffectParams();
private:
    float feedback;
    float wetMix;
    unsigned delayMS;
};
}


template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

typedef BSAudioEffects::BSDelayEffectParams DelayParams;

template <>
// src: PC_PDB_2019 0x141aed920
BSIAudioEffectParameters* BSTDerivedCreator<DelayParams, BSIAudioEffectParameters>::Create() const {
    return new DelayParams;
}
}   // namespace ns_BSTDerivedCreator_Create_BSDelayEffectParams

// @f4 0x141aed980  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_BSOverdriveParams {
// 107 B: once-init + Allocate(0x18) + BSOverdriveParams vftable factory with
// four float constants.
namespace BSAudioEffects {
    class BSOverdriveParams {
    public:
        virtual void v00();
    };
}

struct O {
    void* vptr;
    float f8;
    float fc;
    float f10;
    float f14;
};

extern unsigned char MemoryManager_Instance_cbuffer;               // MemoryManager object
extern int MemoryManager_Instance_uiinitFence;                         // heap once-init state
extern void MemoryManager_UpdateInitState(void* a, void* b);
extern void* MemoryManager_Allocate(void* heap, unsigned long long size, unsigned int align, bool zero);

// src: reasoned name (audio effect params factory)
void* BSTDerivedCreator_Create_BSOverdriveParams()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, 0);
    if (mem)
    {
        O* p = (O*)mem;
        p->f8 = 1.0f;
        p->fc = 1.0f;
        p->f10 = 0.25f;
        p->f14 = 0.75f;
        ((BSAudioEffects::BSOverdriveParams*)mem)
            ->BSAudioEffects::BSOverdriveParams::BSOverdriveParams();
        return mem;
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_BSOverdriveParams

// @f4 0x141aed9f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_BSStateVariableFilterParams {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

class BSIAudioEffectParameters
{
public:
    virtual ~BSIAudioEffectParameters() {}
};

namespace BSAudioEffects
{
    // src: RTTI
    class BSStateVariableFilterParams : public BSIAudioEffectParameters
    {
    public:
        BSStateVariableFilterParams() : frequency(1000.0f), gain(1.0f), q(0.0f) {}
        virtual ~BSStateVariableFilterParams() {}

        float frequency;    // 0x08
        float gain;         // 0x0c
        float q;            // 0x10
    };
}

template <class Derived, class Base>
class BSTDerivedCreator
{
public:
    virtual Base* Create();
};

template <>
BSIAudioEffectParameters* BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>::Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x18, 0, false);
    return memory ? new (memory) BSAudioEffects::BSStateVariableFilterParams() : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_BSStateVariableFilterParams

// @f4 0x141aeda50  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSIAudioEffectParameters_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSIAudioEffectParameters_DESTRUCTOR_DECLARED
#define BSIAudioEffectParameters_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_BSDelayEffectParams(void*, BSIAudioEffectParameters* product)
{
    delete product;
}
#pragma pop_macro("BSIAudioEffectParameters_DESTRUCTOR_DECLARED")

// @f4 0x141aeda70  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSIAudioEffectParameters_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSIAudioEffectParameters_DESTRUCTOR_DECLARED
#define BSIAudioEffectParameters_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_BSOverdriveParams(void*, BSIAudioEffectParameters* product)
{
    delete product;
}
#pragma pop_macro("BSIAudioEffectParameters_DESTRUCTOR_DECLARED")

// @f4 0x141aeda90  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSIAudioEffectParameters_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSIAudioEffectParameters_DESTRUCTOR_DECLARED
#define BSIAudioEffectParameters_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_BSStateVariableFilterParams(void*, BSIAudioEffectParameters* product)
{
    delete product;
}
#pragma pop_macro("BSIAudioEffectParameters_DESTRUCTOR_DECLARED")

// @f4 0x141aedab0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_EffectIDData_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x141aedac0  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<uint, IBSTCreator<BSIAudioEffectParameters>*>: one slot of the hash table.
struct UintIBSTCreatorBSIAudioEffectParametersEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorBSIAudioEffectParametersEntry* next;
};

// BSTScatterTableKernel for keys uint and values IBSTCreator<BSIAudioEffectParameters>*: the counts of a hash table.
struct UintIBSTCreatorBSIAudioEffectParametersEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorBSIAudioEffectParametersEntry* GetNewEntry(UintIBSTCreatorBSIAudioEffectParametersEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintIBSTCreatorBSIAudioEffectParametersEntry* UintIBSTCreatorBSIAudioEffectParametersEntryKernel::GetNewEntry(UintIBSTCreatorBSIAudioEffectParametersEntry* entries)
{
    UintIBSTCreatorBSIAudioEffectParametersEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}

// @f4 0x141aedb60  bssystem/bstfactory.h:100
namespace ns_BSTFactoryManager_RegisterFactory_BSIAudioEffectParameters {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory_BSIAudioEffectParameters(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSIAudioEffect_2(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory_BSIAudioEffectParameters(Arg* arName, Arg* apFactory)
{
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSIAudioEffect_2(&member, arName, &apFactory);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_BSIAudioEffectParameters

// @f4 0x141aedb80  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSIAudioEffectParameters {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_BSIAudioEffect_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_BSIAudioEffectParameters(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0xd8);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x8;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0xd8) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, *reinterpret_cast<uint32_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_BSIAudioEffect_2(self, *reinterpret_cast<void**>(base + 0xd8), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSIAudioEffectParameters

// @f4 0x141aedc40  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSIAudioEffect_2 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSIAudioEffectParameters(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSIAudioEffect_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSIAudioEffectParameters(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSIAudioEffect_2

// @f4 0x141aedd90  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSIAudioEffect_2 {
// Retry helper: builds a key from a value, then asks the owner object to
// accept the key, advancing it once per attempt until it is accepted.

struct Unk {
    uint8_t pad[0xd8];
    void* field_d8;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t value, uint32_t arg);
extern bool BSTScatterTableKernel_SetAt_BSIAudioEffect(Unk* self, void* field, uint32_t key, uint32_t* value, void* extra,
                          void* result);
extern void BSTScatterTableBase_Rehash_BSIAudioEffectParameters(Unk* self);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSIAudioEffect_2(Unk* self, uint32_t* aKey, void* aValue)
{
    uint32_t key;
    uint8_t result;

    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t id = key;
    if (!BSTScatterTableKernel_SetAt_BSIAudioEffect(self, self->field_d8, id, aKey, aValue, &result)) {
        do {
            BSTScatterTableBase_Rehash_BSIAudioEffectParameters(self);
        } while (!BSTScatterTableKernel_SetAt_BSIAudioEffect(self, self->field_d8, id, aKey, aValue, &result));
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSIAudioEffect_2

// @f4 0x142aeb4e0  bsaudio/BSIAudioEffect.cpp:256
namespace ns_init_BSAudioEffects_BSDelayEffectParamsEffectIDData {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> HeapAllocatorFunctor;

struct Entry {
    void* unk00;
    uint32_t unk08;
};

class EntryArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;    // 0x10
};

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* result, const char* name, uint32_t seed, uint32_t hash);

extern EntryArray EffectIDA;
extern uint8_t BSAudioEffects_sBSDelayEffectParamsNameC[];
extern Entry BSAudioEffects_BSDelayEffectParamsEffectIDData;
extern uint32_t uiid_BSIAudioEffect_3;
extern uint32_t S4_BSIAudioEffect;

void init_BSAudioEffects_BSDelayEffectParamsEffectIDData()
{
    if (!(S4_BSIAudioEffect & 1)) {
        S4_BSIAudioEffect |= 1;
        uint32_t identifier;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&identifier, "BSDelayEffect", BSCRC32::FORCE_CASE_NONE, 0);
        uiid_BSIAudioEffect_3 = identifier;
    }
    BSAudioEffects_BSDelayEffectParamsEffectIDData.unk00 = BSAudioEffects_sBSDelayEffectParamsNameC;
    BSAudioEffects_BSDelayEffectParamsEffectIDData.unk08 = uiid_BSIAudioEffect_3;
    HeapAllocatorFunctor allocator(&EffectIDA);
    uint32_t capacity = EffectIDA.capacity;
    uint32_t index = EffectIDA.base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != UINT32_MAX) {
        Entry** slot = (Entry**)EffectIDA.data + index;
        if (slot)
            *slot = &BSAudioEffects_BSDelayEffectParamsEffectIDData;
    }
}
}   // namespace ns_init_BSAudioEffects_BSDelayEffectParamsEffectIDData

// @f4 0x142aeb590  bsaudio/BSIAudioEffect.cpp:69
namespace ns_init_BSAudioEffects_BSOverdriveParamsEffectIDData {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> HeapAllocatorFunctor;

struct Entry {
    void* unk00;
    uint32_t unk08;
};

class EntryArray;

struct EntryArrayView : BSTArrayHeapAllocator {
    BSTArrayBase base;    // 0x10
};

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* result, const char* name, uint32_t seed, uint32_t hash);

extern EntryArray EffectIDA;
extern uint8_t BSAudioEffects_sBSOverdriveParamsNameC[];
extern Entry BSAudioEffects_BSOverdriveParamsEffectIDData;
extern uint32_t uiid_BSIAudioEffect;
extern uint32_t S2_BSIAudioEffect;

void init_BSAudioEffects_BSOverdriveParamsEffectIDData()
{
    if (!(S2_BSIAudioEffect & 1)) {
        S2_BSIAudioEffect |= 1;
        uint32_t identifier;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&identifier, "BSOverdrive", BSCRC32::FORCE_CASE_NONE, 0);
        uiid_BSIAudioEffect = identifier;
    }
    EntryArrayView& entries = (EntryArrayView&)EffectIDA;
    BSAudioEffects_BSOverdriveParamsEffectIDData.unk00 = BSAudioEffects_sBSOverdriveParamsNameC;
    BSAudioEffects_BSOverdriveParamsEffectIDData.unk08 = uiid_BSIAudioEffect;
    HeapAllocatorFunctor allocator(&entries);
    uint32_t capacity = entries.capacity;
    uint32_t index = entries.base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != UINT32_MAX) {
        Entry** slot = (Entry**)entries.data + index;
        if (slot)
            *slot = &BSAudioEffects_BSOverdriveParamsEffectIDData;
    }
}
}   // namespace ns_init_BSAudioEffects_BSOverdriveParamsEffectIDData

// @f4 0x142aeb640  bsaudio/BSIAudioEffect.cpp:154
namespace ns_init_BSAudioEffects_BSStateVariableFilterParamsEffectIDData {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> HeapAllocatorFunctor;

struct Entry {
    void* unk00;
    uint32_t unk08;
};

class EntryArray;

struct EntryArrayView : BSTArrayHeapAllocator {
    BSTArrayBase base;    // 0x10
};

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* result, const char* name, uint32_t seed, uint32_t hash);

extern EntryArray EffectIDA;
extern uint8_t BSAudioEffects_sBSStateVariableFilterParamsNameC[];
extern Entry BSAudioEffects_BSStateVariableFilterParamsEffectIDData;
extern uint32_t uiid_BSIAudioEffect_2;
extern uint32_t S3_BSIAudioEffect;

void init_BSAudioEffects_BSStateVariableFilterParamsEffectIDData()
{
    if (!(S3_BSIAudioEffect & 1)) {
        S3_BSIAudioEffect |= 1;
        uint32_t identifier;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&identifier, "BSStateVariableFilter", BSCRC32::FORCE_CASE_NONE, 0);
        uiid_BSIAudioEffect_2 = identifier;
    }
    EntryArrayView& entries = (EntryArrayView&)EffectIDA;
    BSAudioEffects_BSStateVariableFilterParamsEffectIDData.unk00 = BSAudioEffects_sBSStateVariableFilterParamsNameC;
    BSAudioEffects_BSStateVariableFilterParamsEffectIDData.unk08 = uiid_BSIAudioEffect_2;
    HeapAllocatorFunctor allocator(&entries);
    uint32_t capacity = entries.capacity;
    uint32_t index = entries.base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != UINT32_MAX) {
        Entry** slot = (Entry**)entries.data + index;
        if (slot)
            *slot = &BSAudioEffects_BSStateVariableFilterParamsEffectIDData;
    }
}
}   // namespace ns_init_BSAudioEffects_BSStateVariableFilterParamsEffectIDData

// @f4 0x142aeb6f0  bsaudio/BSIAudioEffect.cpp:21
namespace ns_init_EffectIDA {
extern unsigned char EffectIDA[];
extern unsigned char EffectIDA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_EffectIDA();

void init_EffectIDA()
{
    BSTArrayHeapAllocator_ctor(EffectIDA);
    BSTArrayBase_ctor(EffectIDA_iSize);
    atexit_atonexit(atexit_EffectIDA);
}
}   // namespace ns_init_EffectIDA

// @f4 0x142aeb720  bsaudio/BSIAudioEffect.cpp:256
namespace ns_init_BSAudioEffects_sBSDelayEffectParamsCreator {
namespace BSAudioEffects {
class BSDelayEffectParams;
}

// src: RTTI

template <class Creator, class Manager>
class AutoRegisterFactory;

// src: RTTI
template <class Key, class Effect, unsigned int InitialSizeBits>
class BSTCreateFactoryManager;

typedef BSTCreateFactoryManager<uint32_t, BSIAudioEffectParameters, 3> AudioEffectFactoryManager;

// src: reasoned from the key, factory pointer and linked entries
struct AudioEffectFactoryEntry {
    uint32_t key;
    void* factory;
    AudioEffectFactoryEntry* next;
};

struct AudioEffectFactoryTable {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    const AudioEffectFactoryEntry* sentinel;
    AudioEffectFactoryEntry initialEntries[8];
    AudioEffectFactoryEntry* entries;
};

template <class Key, class Effect, unsigned int InitialSizeBits>
class BSTCreateFactoryManager {
public:
    BSSpinLock lock;
    AudioEffectFactoryTable factories;
};

AudioEffectFactoryManager* BSTSingletonImplicit_QInstance_BSIAudioEffectParameters();
bool BSTScatterTableKernel_SetAt_BSIAudioEffect(AudioEffectFactoryTable* table, AudioEffectFactoryEntry* entries, uint32_t hash,
                   const uint32_t& key, const void* factory, uint32_t& result);
void BSTScatterTableBase_Rehash_BSIAudioEffectParameters(AudioEffectFactoryTable* table);
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* name, uint32_t length, uint32_t seed);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

template <class Creator, class Manager>
class AutoRegisterFactory {
public:
    AutoRegisterFactory(const uint32_t& key, uint32_t& result) throw()
    {
        AutoRegisterFactory* factory = this;
        AudioEffectFactoryTable& factories = BSTSingletonImplicit_QInstance_BSIAudioEffectParameters()->factories;
        uint32_t keyHash;
        BSCRC32_GenerateCRC_2(&keyHash, key, 0);
        const uint32_t hash = keyHash;

        while (!BSTScatterTableKernel_SetAt_BSIAudioEffect(&factories, factories.entries, hash, key, &factory, result)) {
            BSTScatterTableBase_Rehash_BSIAudioEffectParameters(&factories);
        }
    }

    virtual ~AutoRegisterFactory();
    virtual BSIAudioEffectParameters* Create();
    virtual void Destroy(BSIAudioEffectParameters* effect);
};

// src: RTTI
template <class Effect, class Manager>
struct AutoRegisterCreator : AutoRegisterFactory<BSTDerivedCreator<Effect, BSIAudioEffectParameters>, Manager> {
    AutoRegisterCreator(const uint32_t& key, uint32_t& result) throw()
        : AutoRegisterFactory<BSTDerivedCreator<Effect, BSIAudioEffectParameters>, Manager>(key, result)
    {
    }

    virtual ~AutoRegisterCreator();
};

typedef AutoRegisterCreator<BSAudioEffects::BSDelayEffectParams, AudioEffectFactoryManager> DelayEffectRegistration;

extern DelayEffectRegistration BSAudioEffects_sBSDelayEffectParamsCreator;
extern uint32_t uiid_BSIAudioEffect_3;
extern uint32_t S4_BSIAudioEffect;

void atexit_BSAudioEffects_sBSDelayEffectParamsCreator();
void atexit_atonexit(void (*cleanup)());

inline uint32_t GetDelayEffectKey(uint32_t& result)
{
    if ((S4_BSIAudioEffect & 1) == 0) {
        S4_BSIAudioEffect |= 1;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&result, "BSDelayEffect", BSCRC32::FORCE_CASE_NONE, 0);
        return uiid_BSIAudioEffect_3 = result;
    }
    return uiid_BSIAudioEffect_3;
}

// src: reasoned from registration of the BSDelayEffect creator
void InitializeDelayEffectFactory()
{
    {
        uint32_t result;
        const uint32_t key = GetDelayEffectKey(result);
        new (&BSAudioEffects_sBSDelayEffectParamsCreator) DelayEffectRegistration(key, result);
    }
    return atexit_atonexit(atexit_BSAudioEffects_sBSDelayEffectParamsCreator);
}
}   // namespace ns_init_BSAudioEffects_sBSDelayEffectParamsCreator

// @f4 0x142aeb830  bsaudio/BSIAudioEffect.cpp:256
namespace ns_init_BSAudioEffects_sBSDelayEffectParamsNameC {
class BSFixedString;

extern BSFixedString BSAudioEffects_sBSDelayEffectParamsNameC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSAudioEffects_sBSDelayEffectParamsNameC();

// src: The initializer's string literal supplies the name.
void InitializeBSDelayEffectFixedString()
{
    BSFixedString_ctor_char(&BSAudioEffects_sBSDelayEffectParamsNameC, "BSDelayEffect");
    atexit_atonexit(atexit_BSAudioEffects_sBSDelayEffectParamsNameC);
}
}   // namespace ns_init_BSAudioEffects_sBSDelayEffectParamsNameC

// @f4 0x142aeb860  bsaudio/BSIAudioEffect.cpp:69
namespace ns_init_BSAudioEffects_sBSOverdriveParamsCreator {
namespace BSAudioEffects {
class BSOverdriveParams;
}

// src: RTTI

template <class Creator, class Manager>
class AutoRegisterFactory;

// src: RTTI
template <class Key, class Effect, unsigned int InitialSizeBits>
class BSTCreateFactoryManager;

typedef BSTCreateFactoryManager<uint32_t, BSIAudioEffectParameters, 3> AudioEffectFactoryManager;

// src: reasoned from the key, factory pointer and linked entries
struct AudioEffectFactoryEntry {
    uint32_t key;
    void* factory;
    AudioEffectFactoryEntry* next;
};

struct AudioEffectFactoryTable {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    const AudioEffectFactoryEntry* sentinel;
    AudioEffectFactoryEntry initialEntries[8];
    AudioEffectFactoryEntry* entries;
};

template <class Key, class Effect, unsigned int InitialSizeBits>
class BSTCreateFactoryManager {
public:
    BSSpinLock lock;
    AudioEffectFactoryTable factories;
};

AudioEffectFactoryManager* BSTSingletonImplicit_QInstance_BSIAudioEffectParameters();
bool BSTScatterTableKernel_SetAt_BSIAudioEffect(AudioEffectFactoryTable* table, AudioEffectFactoryEntry* entries, uint32_t hash,
                   const uint32_t& key, const void* factory, uint32_t& result);
void BSTScatterTableBase_Rehash_BSIAudioEffectParameters(AudioEffectFactoryTable* table);
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* name, uint32_t length, uint32_t seed);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

template <class Creator, class Manager>
class AutoRegisterFactory {
public:
    AutoRegisterFactory(const uint32_t& key, uint32_t& result) throw()
    {
        AutoRegisterFactory* factory = this;
        AudioEffectFactoryTable& factories = BSTSingletonImplicit_QInstance_BSIAudioEffectParameters()->factories;
        uint32_t keyHash;
        BSCRC32_GenerateCRC_2(&keyHash, key, 0);
        const uint32_t hash = keyHash;

        while (!BSTScatterTableKernel_SetAt_BSIAudioEffect(&factories, factories.entries, hash, key, &factory, result)) {
            BSTScatterTableBase_Rehash_BSIAudioEffectParameters(&factories);
        }
    }

    virtual ~AutoRegisterFactory();
    virtual BSIAudioEffectParameters* Create();
    virtual void Destroy(BSIAudioEffectParameters* effect);
};

// src: RTTI
template <class Effect, class Manager>
struct AutoRegisterCreator : AutoRegisterFactory<BSTDerivedCreator<Effect, BSIAudioEffectParameters>, Manager> {
    AutoRegisterCreator(const uint32_t& key, uint32_t& result) throw()
        : AutoRegisterFactory<BSTDerivedCreator<Effect, BSIAudioEffectParameters>, Manager>(key, result)
    {
    }

    virtual ~AutoRegisterCreator();
};

typedef AutoRegisterCreator<BSAudioEffects::BSOverdriveParams, AudioEffectFactoryManager> DelayEffectRegistration;

extern DelayEffectRegistration BSAudioEffects_sBSOverdriveParamsCreator;
extern uint32_t uiid_BSIAudioEffect;
extern uint32_t S2_BSIAudioEffect;

void atexit_BSAudioEffects_sBSOverdriveParamsCreator();
void atexit_atonexit(void (*cleanup)());

inline uint32_t GetDelayEffectKey(uint32_t& result)
{
    if ((S2_BSIAudioEffect & 1) == 0) {
        S2_BSIAudioEffect |= 1;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&result, "BSOverdrive", BSCRC32::FORCE_CASE_NONE, 0);
        return uiid_BSIAudioEffect = result;
    }
    return uiid_BSIAudioEffect;
}

// src: reasoned from registration of the BSOverdrive creator
void InitializeOverdriveEffectFactory()
{
    {
        uint32_t result;
        const uint32_t key = GetDelayEffectKey(result);
        new (&BSAudioEffects_sBSOverdriveParamsCreator) DelayEffectRegistration(key, result);
    }
    return atexit_atonexit(atexit_BSAudioEffects_sBSOverdriveParamsCreator);
}
}   // namespace ns_init_BSAudioEffects_sBSOverdriveParamsCreator

// @f4 0x142aeb970  bsaudio/BSIAudioEffect.cpp:69
class BSFixedString;

extern BSFixedString BSAudioEffects_sBSOverdriveParamsNameC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSAudioEffects_sBSOverdriveParamsNameC();

// src: The initializer's string literal supplies the name.
void InitializeBSOverdriveFixedString()
{
    BSFixedString_ctor_char(&BSAudioEffects_sBSOverdriveParamsNameC, "BSOverdrive");
    atexit_atonexit(atexit_BSAudioEffects_sBSOverdriveParamsNameC);
}

// @f4 0x142aeb9a0  bsaudio/BSIAudioEffect.cpp:154
namespace ns_init_BSAudioEffects_sBSStateVariableFilterParamsCreator {
namespace BSAudioEffects {
class BSStateVariableFilterParams;
}

// src: RTTI

template <class Creator, class Manager>
class AutoRegisterFactory;

// src: RTTI
template <class Key, class Effect, unsigned int InitialSizeBits>
class BSTCreateFactoryManager;

typedef BSTCreateFactoryManager<uint32_t, BSIAudioEffectParameters, 3> AudioEffectFactoryManager;

// src: reasoned from the key, factory pointer and linked entries
struct AudioEffectFactoryEntry {
    uint32_t key;
    void* factory;
    AudioEffectFactoryEntry* next;
};

struct AudioEffectFactoryTable {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    const AudioEffectFactoryEntry* sentinel;
    AudioEffectFactoryEntry initialEntries[8];
    AudioEffectFactoryEntry* entries;
};

template <class Key, class Effect, unsigned int InitialSizeBits>
class BSTCreateFactoryManager {
public:
    BSSpinLock lock;
    AudioEffectFactoryTable factories;
};

AudioEffectFactoryManager* BSTSingletonImplicit_QInstance_BSIAudioEffectParameters();
bool BSTScatterTableKernel_SetAt_BSIAudioEffect(AudioEffectFactoryTable* table, AudioEffectFactoryEntry* entries, uint32_t hash,
                   const uint32_t& key, const void* factory, uint32_t& result);
void BSTScatterTableBase_Rehash_BSIAudioEffectParameters(AudioEffectFactoryTable* table);
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* name, uint32_t length, uint32_t seed);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

template <class Creator, class Manager>
class AutoRegisterFactory {
public:
    AutoRegisterFactory(const uint32_t& key, uint32_t& result) throw()
    {
        AutoRegisterFactory* factory = this;
        AudioEffectFactoryTable& factories = BSTSingletonImplicit_QInstance_BSIAudioEffectParameters()->factories;
        uint32_t keyHash;
        BSCRC32_GenerateCRC_2(&keyHash, key, 0);
        const uint32_t hash = keyHash;

        while (!BSTScatterTableKernel_SetAt_BSIAudioEffect(&factories, factories.entries, hash, key, &factory, result)) {
            BSTScatterTableBase_Rehash_BSIAudioEffectParameters(&factories);
        }
    }

    virtual ~AutoRegisterFactory();
    virtual BSIAudioEffectParameters* Create();
    virtual void Destroy(BSIAudioEffectParameters* effect);
};

// src: RTTI
template <class Effect, class Manager>
struct AutoRegisterCreator : AutoRegisterFactory<BSTDerivedCreator<Effect, BSIAudioEffectParameters>, Manager> {
    AutoRegisterCreator(const uint32_t& key, uint32_t& result) throw()
        : AutoRegisterFactory<BSTDerivedCreator<Effect, BSIAudioEffectParameters>, Manager>(key, result)
    {
    }

    virtual ~AutoRegisterCreator();
};

typedef AutoRegisterCreator<BSAudioEffects::BSStateVariableFilterParams, AudioEffectFactoryManager> DelayEffectRegistration;

extern DelayEffectRegistration BSAudioEffects_sBSStateVariableFilterParamsCreator;
extern uint32_t uiid_BSIAudioEffect_2;
extern uint32_t S3_BSIAudioEffect;

void atexit_BSAudioEffects_sBSStateVariableFilterParamsCreator();
void atexit_atonexit(void (*cleanup)());

inline uint32_t GetDelayEffectKey(uint32_t& result)
{
    if ((S3_BSIAudioEffect & 1) == 0) {
        S3_BSIAudioEffect |= 1;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&result, "BSStateVariableFilter", BSCRC32::FORCE_CASE_NONE, 0);
        return uiid_BSIAudioEffect_2 = result;
    }
    return uiid_BSIAudioEffect_2;
}

// src: reasoned from registration of the BSStateVariableFilter creator
void InitializeStateVariableFilterEffectFactory()
{
    {
        uint32_t result;
        const uint32_t key = GetDelayEffectKey(result);
        new (&BSAudioEffects_sBSStateVariableFilterParamsCreator) DelayEffectRegistration(key, result);
    }
    return atexit_atonexit(atexit_BSAudioEffects_sBSStateVariableFilterParamsCreator);
}
}   // namespace ns_init_BSAudioEffects_sBSStateVariableFilterParamsCreator

// @f4 0x142aebab0  bsaudio/BSIAudioEffect.cpp:154
namespace ns_init_BSAudioEffects_sBSStateVariableFilterParamsNameC {
class BSFixedString;

extern BSFixedString BSAudioEffects_sBSStateVariableFilterParamsNameC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSAudioEffects_sBSStateVariableFilterParamsNameC();

// src: The initializer's string literal supplies the name.
void InitializeBSStateVariableFilterFixedString()
{
    BSFixedString_ctor_char(&BSAudioEffects_sBSStateVariableFilterParamsNameC, "BSStateVariableFilter");
    atexit_atonexit(atexit_BSAudioEffects_sBSStateVariableFilterParamsNameC);
}
}   // namespace ns_init_BSAudioEffects_sBSStateVariableFilterParamsNameC

// @f4 0x142bfcd00
namespace ns_atexit_EffectIDA {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray EffectIDA;
void BSTArray_EffectIDData_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_EffectIDA()
{
    if (EffectIDA.heap.data) {
        BSTArray_EffectIDData_BSTArrayHeapAllocator_DestructItems(&EffectIDA, 0, EffectIDA.base.size);
        EffectIDA.heap.Deallocate();
        EffectIDA.base.size = 0;
    }
    BSTArrayBase_dtor(&EffectIDA.base);
    BSTArrayHeapAllocator_dtor(&EffectIDA.heap);
}
}   // namespace ns_atexit_EffectIDA

// @f4 0x142bfcd60
namespace ns_atexit_BSAudioEffects_sBSDelayEffectParamsCreator {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSIAudioEffectParameters_vftable;
extern void* BSAudioEffects_sBSDelayEffectParamsCreator;

void atexit_BSAudioEffects_sBSDelayEffectParamsCreator()
{
    BSAudioEffects_sBSDelayEffectParamsCreator = &IBSTCreator_BSIAudioEffectParameters_vftable;
}
}   // namespace ns_atexit_BSAudioEffects_sBSDelayEffectParamsCreator

// @f4 0x142bfcd70
namespace ns_atexit_BSAudioEffects_sBSDelayEffectParamsNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSAudioEffects_sBSDelayEffectParamsNameC;
void BSFixedString_dtor(void *object);

void atexit_BSAudioEffects_sBSDelayEffectParamsNameC() { BSFixedString_dtor(&BSAudioEffects_sBSDelayEffectParamsNameC); }
}   // namespace ns_atexit_BSAudioEffects_sBSDelayEffectParamsNameC

// @f4 0x142bfcd80
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSIAudioEffectParameters_vftable;
extern void* BSAudioEffects_sBSOverdriveParamsCreator;

void atexit_BSAudioEffects_sBSOverdriveParamsCreator()
{
    BSAudioEffects_sBSOverdriveParamsCreator = &IBSTCreator_BSIAudioEffectParameters_vftable;
}

// @f4 0x142bfcd90
namespace ns_atexit_BSAudioEffects_sBSOverdriveParamsNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSAudioEffects_sBSOverdriveParamsNameC;
void BSFixedString_dtor(void *object);

void atexit_BSAudioEffects_sBSOverdriveParamsNameC() { BSFixedString_dtor(&BSAudioEffects_sBSOverdriveParamsNameC); }
}   // namespace ns_atexit_BSAudioEffects_sBSOverdriveParamsNameC

// @f4 0x142bfcda0
namespace ns_atexit_BSAudioEffects_sBSStateVariableFilterParamsCreator {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSIAudioEffectParameters_vftable;
extern void* BSAudioEffects_sBSStateVariableFilterParamsCreator;

void atexit_BSAudioEffects_sBSStateVariableFilterParamsCreator()
{
    BSAudioEffects_sBSStateVariableFilterParamsCreator = &IBSTCreator_BSIAudioEffectParameters_vftable;
}
}   // namespace ns_atexit_BSAudioEffects_sBSStateVariableFilterParamsCreator

// @f4 0x142bfcdb0
namespace ns_atexit_BSAudioEffects_sBSStateVariableFilterParamsNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSAudioEffects_sBSStateVariableFilterParamsNameC;
void BSFixedString_dtor(void *object);

void atexit_BSAudioEffects_sBSStateVariableFilterParamsNameC() { BSFixedString_dtor(&BSAudioEffects_sBSStateVariableFilterParamsNameC); }
}   // namespace ns_atexit_BSAudioEffects_sBSStateVariableFilterParamsNameC
