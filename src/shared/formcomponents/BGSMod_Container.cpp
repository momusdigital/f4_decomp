// Functions of shared/formcomponents/BGSMod_Container in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <typeinfo>
#include <stdint.h>
#include "TESForm.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/BSDataBufferHeapAllocator.h"
#include "shared/BSTDataBuffer.h"
#include "shared/ManagedObject.h"
#include "shared/ArrayCount.h"
#include "types/BGSKeyword.h"
#include "enums/BSContainer.h"
#include "enums/NV_COOLER_ACTIVITY_LEVEL.h"

// @f4 0x14004a130  shared/formcomponents/BGSMod_Container.cpp:53
namespace ns_BGSMod_Attachment_Instance_Init {
extern "C" uint64_t TESForm_GetFile(void*, int32_t);
extern "C" void TESForm_AddCompileIndex(uint32_t*, uint64_t);
namespace BGSMod { namespace Attachment { class Mod : public TESForm { public: virtual ~Mod() {} }; } }
extern "C" TESForm* TESForm_GetFormByNumericID(uint32_t);
struct Instance { void* f0; };
void BGSMod_Attachment_Instance_Init(Instance* self, void* apOwner)
{
    uint32_t v = *(uint32_t*)self;
    if (!v || !apOwner)
        return;
    uint64_t a = TESForm_GetFile(apOwner, -1);
    TESForm_AddCompileIndex(&v, a);
    TESForm* f = TESForm_GetFormByNumericID(v);
    self->f0 = dynamic_cast<BGSMod::Attachment::Mod*>(f);
    if (!self->f0)
        self->f0 = nullptr;
}
}   // namespace ns_BGSMod_Attachment_Instance_Init

// @f4 0x14004a1f0  shared/formcomponents/BGSMod_Container.cpp:83
namespace ns_BGSMod_Attachment_Instance_Save {
struct Instance {
    void* ptr;
    uint8_t b8;
    uint8_t b9;
};

struct ScrapStreamer {
    uint8_t unk00[0x10];
    uint8_t* pos;
};

void BGSMod_Attachment_Instance_Save(Instance* self, ScrapStreamer* arStream)
{
    if (!self->ptr)
        return;
    uint32_t v = *(uint32_t*)((char*)self->ptr + 0x14);
    *arStream->pos++ = (uint8_t)v;
    uint8_t* b = (uint8_t*)&v;
    *arStream->pos++ = b[1];
    *arStream->pos++ = b[2];
    *arStream->pos++ = b[3];
    *arStream->pos++ = self->b8;
    *arStream->pos++ = (uint8_t)(self->b9 & 1);
    *arStream->pos++ = (uint8_t)((self->b9 >> 1) & 1);
}
}   // namespace ns_BGSMod_Attachment_Instance_Save

// @f4 0x14004a280  shared/formcomponents/BGSMod_Container.cpp:97
namespace ns_BGSMod_Attachment_Instance_Load {
struct ScrapStreamer
{
    const uint8_t* start;
    const uint8_t* limit;
    const uint8_t* cursor;
    uint16_t version;

    template<class T>
    T Read()
    {
        T value;
        unsigned char* bytes = reinterpret_cast<unsigned char*>(&value);
        for (size_t index = 0; index < sizeof(T); ++index)
            bytes[index] = *cursor++;
        return value;
    }
};

struct Instance
{
    uint64_t referenceId;
    uint8_t state;
    uint8_t active : 1;
    uint8_t visible : 1;
    void Load(ScrapStreamer* reader);
};

void Instance::Load(ScrapStreamer* arStream)
{
    referenceId = arStream->Read<uint32_t>();
    if (arStream->version > 0x30)
    {
        state = *arStream->cursor;
        ++arStream->cursor;
        const uint8_t active = arStream->Read<uint8_t>();
        const uint8_t visible = arStream->Read<uint8_t>();
        this->active = active;
        this->visible = visible;
    }
    else
    {
        this->active = NVAPI_ACTIVE;
        this->visible = 1;
        state = 0;
    }
}
}   // namespace ns_BGSMod_Attachment_Instance_Load

// @f4 0x14004a320  shared/formcomponents/BGSMod_Container.cpp:269
namespace ns_BGSMod_Container_Data_Compare {
class TESForm;

namespace BGSMod
{
    namespace Property
    {
        // src: PC_PDB_2019 (BGSMod::Property::Mod: one property change, 0x10 bytes)
        class Mod
        {
        public:
            bool Compare(const Mod& arMod) const;

            char cData[0x10];
        };
    }

    namespace Attachment
    {
        // src: PC_PDB_2019 (BGSMod::Attachment::Instance: one attached object, 0x10 bytes: the mod form, its index
        // and two flags; member names assumed)
        class Instance
        {
        public:
            bool operator==(const Instance& arInstance) const
            {
                return pMod == arInstance.pMod && cIndex == arInstance.cIndex && bFlag0 == arInstance.bFlag0 && bFlag1 == arInstance.bFlag1;
            }

            TESForm* pMod;               // 0x0
            char cIndex;                 // 0x8
            unsigned char bFlag0 : 1;    // 0x9
            unsigned char bFlag1 : 1;
        };
    }

    namespace Container
    {
        // src: PC_PDB_2019 (BGSMod::Container::Data: the attachments, the property changes and their counts)
        struct Data
        {
            bool Compare(const Data& arData) const;

            Attachment::Instance* AttachmentA;   // 0x00
            Property::Mod* PropertyModA;         // 0x08
            unsigned int uiAttachmentCount;      // 0x10
            unsigned int uiPropertyModCount;     // 0x14
        };

        // Whether the two differ: in their counts, in any attachment, or in any property change.
        // src: PC_PDB_2019 0x14004a320
        bool Data::Compare(const Data& arData) const
        {
            bool bDiffers = false;
            if (uiAttachmentCount != arData.uiAttachmentCount)
                bDiffers = true;
            else if (uiPropertyModCount != arData.uiPropertyModCount)
                bDiffers = true;
            else
            {
                unsigned int i = 0;
                while (!bDiffers && i < uiAttachmentCount)
                {
                    if (AttachmentA[i] == arData.AttachmentA[i])
                        bDiffers = false;
                    else
                        bDiffers = true;
                    ++i;
                }
                i = 0;
                while (!bDiffers && i < uiPropertyModCount)
                {
                    bDiffers = PropertyModA[i].Compare(arData.PropertyModA[i]);
                    ++i;
                }
            }
            return bDiffers;
        }
    }
}
}   // namespace ns_BGSMod_Container_Data_Compare

// @f4 0x14004a400  shared/formcomponents/BGSMod_Container.cpp:370
namespace ns_BGSMod_Container_Data_Load {
struct ScrapStreamer
{
    uint8_t pad0[0x10];
    uint8_t* pCur;
    uint16_t uiRemaining;

    ScrapStreamer& operator>>(uint32_t& value)
    {
        ((uint8_t*)&value)[0] = *pCur;
        ++pCur;
        ((uint8_t*)&value)[1] = *pCur;
        ++pCur;
        ((uint8_t*)&value)[2] = *pCur;
        ++pCur;
        ((uint8_t*)&value)[3] = *pCur;
        ++pCur;
        return *this;
    }
};

struct Data
{
    void* AttachmentA;
    void* PropertyModA;
    uint32_t uiAttachmentCount;
    uint32_t uiPropertyModCount;

    void Load(ScrapStreamer& arStream);
};

void Data::Load(ScrapStreamer& arStream)
{
    if (arStream.uiRemaining >= 0x30)
    {
        arStream >> uiAttachmentCount >> uiPropertyModCount;
    }
}
}   // namespace ns_BGSMod_Container_Data_Load

// @f4 0x14004a490  shared/formcomponents/BGSMod_Container.cpp:312
namespace ns_BGSMod_Container_Data_GetSaveSize {
extern "C" void BGSMod_Container_Data_ForEachAttachment_lambda_cb3a2497(void*, void**);
    struct Data { char pad[8]; void* f8; char pad2[4]; uint32_t f14;
    uint32_t GetSaveSize();
};
uint32_t Data::GetSaveSize()
{
    uint32_t uisize = 8;
    void* p = &uisize;
    BGSMod_Container_Data_ForEachAttachment_lambda_cb3a2497(this, &p);
    if (f8 && f14) {
        uint32_t n3 = f14 + f14 * 2;
        return uisize + n3 * 8;
    }
    return uisize;
}
}   // namespace ns_BGSMod_Container_Data_GetSaveSize

// @f4 0x14004a580  shared/formcomponents/BGSMod_Container.cpp:131
namespace ns_BGSMod_Container_ctor {
struct Container { void* f0; uint32_t f8; };
struct Data { uint64_t a, b, c; };
extern "C" void BGSMod_Container_GetData(void* p, Data* t);
extern "C" void BGSMod_Container_Set(Container* self, Data* t);
Container* BGSMod_Container_ctor(Container* self, void* arCopy) {
    self->f0 = nullptr;
    self->f8 = 0;
    Data copyData = {0, 0, 0};
    BGSMod_Container_GetData(arCopy, &copyData);
    BGSMod_Container_Set(self, &copyData);
    return self;
}
}   // namespace ns_BGSMod_Container_ctor

// @f4 0x14004a5d0  shared/formcomponents/BGSMod_Container.cpp:145
namespace ns_BGSMod_Container_ctor_Data {

// Template parameter and field names are guesses.
template <unsigned int ALIGNMENT, class Allocator>
class BSTDataBuffer
{
public:
    BSTDataBuffer() : pBuffer(0), uiSize(0) {}

    void* pBuffer;
    unsigned int uiSize;
};

namespace BGSMod
{
namespace Attachment { struct Instance; }
namespace Property { struct Mod; }

class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator>
{
public:
    struct Data
    {
        Attachment::Instance* AttachmentA;
        Property::Mod* PropertyModA;
        unsigned int uiAttachmentCount;
        unsigned int uiPropertyModCount;

        Data() : AttachmentA(0), PropertyModA(0), uiAttachmentCount(0), uiPropertyModCount(0) {}
    };

    Container(const Container& arCopy, const Data& arData);
    Data& GetData(Data& arData) const;
    void Set(const Data& arData);
};
}

// The two lambdas of the constructor; capture names are guesses.
struct lambda_e0b977ee06925b59690a47a89aa05611
{
    unsigned int* puiCount;
    BGSMod::Container::Data* pData;
    BGSMod::Attachment::Instance** ppSource;

    lambda_e0b977ee06925b59690a47a89aa05611(unsigned int* a, BGSMod::Container::Data* b, BGSMod::Attachment::Instance** c) : puiCount(a), pData(b), ppSource(c) {}
};

struct lambda_1586e76944aaf17bbb2946cb4482d236
{
    unsigned int* puiCount;
    BGSMod::Container::Data* pData;
    BGSMod::Property::Mod** ppSource;

    lambda_1586e76944aaf17bbb2946cb4482d236(unsigned int* a, BGSMod::Container::Data* b, BGSMod::Property::Mod** c) : puiCount(a), pData(b), ppSource(c) {}
};

void BGSMod_Container_ForEachAttachment_lambda_e0b977ee(BGSMod::Container* apContainer, const lambda_e0b977ee06925b59690a47a89aa05611& aLambda);
void BGSMod_Container_ForEachPropertyMod_lambda_1586e769(BGSMod::Container* apContainer, const lambda_1586e76944aaf17bbb2946cb4482d236& aLambda);

// src: PC_PDB_2019 0x14004a5d0
BGSMod::Container::Container(const BGSMod::Container& arCopy, const BGSMod::Container::Data& arData)
{
    Data copyData;
    arCopy.GetData(copyData);

    {
        Data newData = copyData;
        newData.AttachmentA = 0;
        newData.PropertyModA = 0;
        newData.uiAttachmentCount = arData.uiAttachmentCount + copyData.uiAttachmentCount;
        newData.uiPropertyModCount += arData.uiPropertyModCount;
        Set(newData);
    }

    unsigned int uicount = 0;
    Attachment::Instance* poModA = arData.AttachmentA;
    BGSMod_Container_ForEachAttachment_lambda_e0b977ee(this, lambda_e0b977ee06925b59690a47a89aa05611(&uicount, &copyData, &poModA));

    Property::Mod* pmodA = arData.PropertyModA;
    uicount = 0;
    BGSMod_Container_ForEachPropertyMod_lambda_1586e769(this, lambda_1586e76944aaf17bbb2946cb4482d236(&uicount, &copyData, &pmodA));
}
}   // namespace ns_BGSMod_Container_ctor_Data

// @f4 0x14004a6c0  shared/formcomponents/BGSMod_Container.cpp:199
namespace ns_BGSMod_Container_Set {
template <unsigned int N, class Allocator>
class BSTDataBuffer
{
public:
	void* pBuffer;
	uint32_t uiSize;
	uint32_t uiPad0C;

	bool Allocate(unsigned int auiBytes)
	{
		bool bResult = (uiSize == 0);
		if (bResult)
		{
			BSTDataBuffer_2_BSDataBufferHeapAllocator_AllocateBuffer(static_cast<BGSMod::Container*>(this), auiBytes);
		}
		return bResult;
	}

private:
	void _AllocateBuffer(unsigned int auiBytes);
	char* _AllocateBlock(unsigned char aucBlock, unsigned int auiBytes);

	friend class BGSMod_Container_Access;
};

namespace BGSMod
{
	namespace Attachment
	{
		struct Instance
		{
			uint64_t pMod;
			uint64_t uiIndexAndFlags;
		};
	}

	namespace Property
	{
		struct Mod
		{
			uint32_t uiValue1;
			uint32_t uiValue2;
			uint32_t uiFlags;
			uint32_t uiPad0C;
		};
	}

	class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator>
	{
	public:
		struct Data
		{
			Attachment::Instance* AttachmentA;
			Property::Mod* PropertyModA;
			unsigned int uiAttachmentCount;
			unsigned int uiPropertyModCount;
		};

		void Set(Data const& arData);
	};
}

struct AttachmentCapture
{
	BGSMod::Attachment::Instance** ppMods;
};

struct PropertyModCapture
{
	BGSMod::Property::Mod** ppMods;
};

extern void BGSMod_Container_ForEachAttachment_lambda_505f0c71(BGSMod::Container* apThis, const AttachmentCapture& arFunctor);
extern void BGSMod_Container_ForEachPropertyMod_lambda_bb92ab3f(BGSMod::Container* apThis, const PropertyModCapture& arFunctor);
extern void BSTDataBuffer_2_BSDataBufferHeapAllocator_AllocateBuffer(BGSMod::Container* apThis, unsigned int auiBytes);
extern char* BSTDataBuffer_2_BSDataBufferHeapAllocator_AllocateBlock(BGSMod::Container* apThis, unsigned char aucBlock, unsigned int auiBytes);

// src: PC_PDB_2019 0x14004a6c0
void BGSMod::Container::Set(Data const& arData)
{
	unsigned int uiAttachmentCount = arData.uiAttachmentCount;
	unsigned int uiPropertyModCount = arData.uiPropertyModCount;
	unsigned int uiValidPropertyMods = uiPropertyModCount;

	if (arData.AttachmentA)
	{
		for (unsigned int i = 0; i < arData.uiAttachmentCount; ++i)
		{
			if (!arData.AttachmentA[i].pMod)
			{
				--uiAttachmentCount;
			}
		}
	}

	if (arData.PropertyModA)
	{
		for (unsigned int i = 0; i < arData.uiPropertyModCount; ++i)
		{
			if ((arData.PropertyModA[i].uiFlags & 0xe000) == 0
				&& arData.PropertyModA[i].uiValue1 >= 0xFFFFFFFFu
				&& arData.PropertyModA[i].uiValue2 >= 0xFFFFFFFFu)
			{
				--uiValidPropertyMods;
			}
		}
	}

	if (Allocate((uiPropertyModCount + uiAttachmentCount) * 16))
	{
		BSTDataBuffer_2_BSDataBufferHeapAllocator_AllocateBlock(this, 0, uiAttachmentCount * 16);
		BSTDataBuffer_2_BSDataBufferHeapAllocator_AllocateBlock(this, 1, uiValidPropertyMods * 16);

		if (arData.AttachmentA)
		{
			Attachment::Instance* pmods = arData.AttachmentA;
			AttachmentCapture capture = { &pmods };
			BGSMod_Container_ForEachAttachment_lambda_505f0c71(this, capture);
		}

		if (arData.PropertyModA)
		{
			Property::Mod* pmods = arData.PropertyModA;
			PropertyModCapture capture = { &pmods };
			BGSMod_Container_ForEachPropertyMod_lambda_bb92ab3f(this, capture);
		}
	}
}
}   // namespace ns_BGSMod_Container_Set

// @f4 0x14004a7d0  shared/formcomponents/BGSMod_Container.cpp:734
namespace ns_BGSMod_Container_CollectAttachments {
// src: PC_PDB_2019
class BGSKeyword;
struct INSTANCE_FILTER;
template <class T> class BSScrapArray;
template <class First, class Second> struct BSTTuple;


// src: reasoned name for the packed buffer's block table entry
struct BlockHeader {
    uint32_t byteSize : 24;
    uint32_t type : 8;
};

// src: PC_PDB_2019 for the buffer type, fields inferred from its block table lookup
template <unsigned int BlockCount, class Allocator>
class BSTDataBuffer {
protected:
    // src: reasoned name for the lookup of a typed block
    uint32_t FindBlock(uint8_t blockType, uint32_t elementSize, const uint8_t*& block) const
    {
        const uint8_t* data = buffer;
        if (data) {
            const BlockHeader* blockTable = reinterpret_cast<const BlockHeader*>(data + blockTableOffset);
            if (blockTable) {
                // src: reasoned names for the header cursor and cumulative payload offset
                struct BlockCursor {
                    const BlockHeader* header;
                    uint32_t offset;
                    uint32_t index;
                };
                BlockCursor cursor = { blockTable, 0, 0 };
                while (cursor.index < BlockCount) {
                    const uint8_t type = static_cast<uint8_t>(cursor.header->type);
                    if (type == blockType) {
                        block = data + cursor.offset;
                        return cursor.header->byteSize / elementSize;
                    }
                    if (type == 0xff)
                        break;
                    cursor.offset += cursor.header->byteSize;
                    ++cursor.index;
                    ++cursor.header;
                }
            }
        }
        block = nullptr;
        return 0;
    }

    const uint8_t* buffer;
    uint32_t blockTableOffset;
};

namespace BGSMod {
namespace Attachment {
struct Instance;
}

// src: PC_PDB_2019 for the container name, layout inferred from its block table lookup
class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator> {
public:
    void CollectAttachments(const INSTANCE_FILTER& arFilter,
                            BSScrapArray<Attachment::Instance>& arOutModA,
                            BSScrapArray<const BGSKeyword*>& arOutParentA,
                            BSScrapArray<BSTTuple<const BGSKeyword*, unsigned int> >& arUsedParentsA) const;
};
}

// src: PC_PDB_2019, CollectModsFromModInstance
extern "C" void BGSMod_CollectModsFromModInstance(const BGSMod::Attachment::Instance& attachment,
                              const INSTANCE_FILTER& filter,
                              BSScrapArray<BGSMod::Attachment::Instance>& mods,
                              BSScrapArray<const BGSKeyword*>& parents,
                              BSScrapArray<BSTTuple<const BGSKeyword*, unsigned int> >& usedParents,
                              BGSKeyword* parent, int level);

// src: PC_PDB_2019 0x14004a7d0
void BGSMod::Container::CollectAttachments(
    const INSTANCE_FILTER& arFilter,
    BSScrapArray<Attachment::Instance>& arOutModA,
    BSScrapArray<const BGSKeyword*>& arOutParentA,
    BSScrapArray<BSTTuple<const BGSKeyword*, unsigned int> >& arUsedParentsA) const
{
    // src: reasoned names from the attachment block type and record size
    const uint8_t attachmentBlockType = 0;
    const uint32_t attachmentSize = 16;
    const uint8_t* attachments;
    const uint32_t count = FindBlock(attachmentBlockType, attachmentSize, attachments);

    for (uint32_t index = 0; index < count; ++index, attachments += attachmentSize) {
        const Attachment::Instance& attachment = *reinterpret_cast<const Attachment::Instance*>(attachments);
        BGSMod_CollectModsFromModInstance(attachment, arFilter, arOutModA, arOutParentA, arUsedParentsA, nullptr, -1);
    }
}
}   // namespace ns_BGSMod_Container_CollectAttachments

// @f4 0x14004b000  shared/formcomponents/BGSMod_Container.cpp:301
uint64_t BGSMod_Container_GetData(uint64_t, uint64_t);
uint64_t BGSMod_Container_Data_Compare(uint64_t, uint64_t);

uint64_t BGSMod_Container_Compare(uint64_t self, uint64_t arComp)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
    };
    LocalHelperState1 localState1;
    struct LocalHelperState2 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
    };
    LocalHelperState2 localState2;
    localState2.value1 = static_cast<uint64_t>(0);
    localState2.value2 = static_cast<uint64_t>(0);
    localState2.value3 = static_cast<uint64_t>(0);
    localState1.value1 = static_cast<uint64_t>(0);
    localState1.value2 = static_cast<uint64_t>(0);
    localState1.value3 = static_cast<uint64_t>(0);
    const uint64_t callResult1 = BGSMod_Container_GetData(arComp, reinterpret_cast<uintptr_t>(&localState1));
    const uint64_t callResult2 = BGSMod_Container_GetData(self, reinterpret_cast<uintptr_t>(&localState2));
    const uint64_t callResult3 = BGSMod_Container_Data_Compare(callResult2, callResult1);
    return callResult3;
}

// @f4 0x14004b070  shared/formcomponents/BGSMod_Container.cpp:349
namespace ns_BGSMod_Container_SaveMods {
// addr: 0x14004b070
// src: reasoned, PC_PDB_2019 0x14004b070
// BGSMod::Container::SaveMods, runs the functor walk and then saves each property mod


namespace BSStreamer
{
    class ScrapStreamer;
}

namespace BGSMod
{
    namespace Property
    {
        class Mod
        {
        public:
            void BGSMod_Property_Mod_Save(BSStreamer::ScrapStreamer& arStreamer) const;
            uint64_t uiData0;   // 0x00
            uint64_t uiData1;   // 0x08
        };
    }

    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };

    class SaveModDataFunctor
    {
    public:
        SaveModDataFunctor(BSStreamer::ScrapStreamer& arStreamer) : pStreamer(&arStreamer) {}
        BSStreamer::ScrapStreamer* pStreamer;   // 0x00

        ForEachResult operator()(const Property::Mod& arMod) const
        {
            arMod.BGSMod_Property_Mod_Save(*pStreamer);
            return kContinue;
        }
    };

    class SaveModFunctor
    {
    public:
        SaveModFunctor(BSStreamer::ScrapStreamer& arStreamer) : pStreamer(&arStreamer) {}
        BSStreamer::ScrapStreamer* pStreamer;   // 0x00
    };

    struct ChunkHeader
    {
        uint32_t uiSize : 24;
        uint32_t ucType : 8;
    };

    class LocalContainer
    {
    public:
        void* data;             // 0x00
        uint32_t uiCapacity;    // 0x08
        uint32_t uiUnknown;     // 0x0c

        void BGSMod_Container_ForEachAttachment_lambda_06da87d9(const SaveModFunctor& arFunctor) const;
        void BGSMod_Container_SaveMods(BSStreamer::ScrapStreamer& arStream) const;

        void GetChunk(uint32_t auiType, const void*& arpData, uint32_t& auiCount) const
        {
            if (data)
            {
                const char* pData = static_cast<const char*>(data);
                const ChunkHeader* pHeader = reinterpret_cast<const ChunkHeader*>(pData + uiCapacity);
                if (pHeader)
                {
                    uint32_t uiOffset = 0;
                    for (uint32_t i = 0; i < 2; ++i)
                    {
                        if (pHeader->ucType == auiType)
                        {
                            arpData = pData + uiOffset;
                            auiCount = (*reinterpret_cast<const uint32_t*>(pHeader) >> 4) & 0xFFFFF;
                            return;
                        }
                        if (pHeader->ucType == 0xFF)
                            break;
                        uiOffset += pHeader->uiSize;
                        ++pHeader;
                    }
                }
            }
            arpData = 0;
            auiCount = 0;
        }

        template <class Functor>
        ForEachResult ForEachMod(const Functor& arFunctor) const
        {
            const void* pData;
            uint32_t uiModCount;
            GetChunk(1, pData, uiModCount);
            const Property::Mod* pMods = static_cast<const Property::Mod*>(pData);
            ForEachResult eResult = kContinue;
            for (uint32_t i = 0; eResult == kContinue && i < uiModCount; ++i)
                eResult = arFunctor(pMods[i]);
            return eResult;
        }
    };
}

void BGSMod::LocalContainer::BGSMod_Container_SaveMods(BSStreamer::ScrapStreamer& arStream) const
{
    BGSMod_Container_ForEachAttachment_lambda_06da87d9(SaveModFunctor(arStream));

    ForEachMod(SaveModDataFunctor(arStream));
}
}   // namespace ns_BGSMod_Container_SaveMods

// @f4 0x14004b120  shared/formcomponents/BGSMod_Container.cpp:382
namespace ns_BGSMod_Container_LoadMods {
// addr: 0x14004b120
// src: public symbol name, PC_PDB_2019 0x14004b120
// BGSMod::Container::LoadMods

namespace BSStreamer
{
    class ScrapStreamer;
}

class BSDataBufferHeapAllocator;

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BGSMod
{
    namespace Attachment
    {
        class Instance
        {
        public:
            void BGSMod_Attachment_Instance_Load(BSStreamer::ScrapStreamer& arStream);
            uint64_t uiData0;   // 0x00
            uint64_t uiData1;   // 0x08
        };
    }

    namespace Property
    {
        class Mod
        {
        public:
            void BGSMod_Property_Mod_Load(BSStreamer::ScrapStreamer& arStream);
            uint64_t uiData0;   // 0x00
            uint64_t uiData1;   // 0x08
        };
    }

    struct ChunkHeader
    {
        uint32_t uiSize : 24;
        uint32_t ucType : 8;
    };

    struct LoadFunctor
    {
        BSStreamer::ScrapStreamer* pStream;   // 0x00

        BSContainer::ForEachResult operator()(Attachment::Instance& arInstance) const
        {
            arInstance.BGSMod_Attachment_Instance_Load(*pStream);
            return BSContainer::kContinue;
        }

        BSContainer::ForEachResult operator()(Property::Mod& arMod) const
        {
            arMod.BGSMod_Property_Mod_Load(*pStream);
            return BSContainer::kContinue;
        }
    };

    class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator>
    {
    public:
        void LoadMods(BSStreamer::ScrapStreamer& arStream);

        template <class T, class F>
        BSContainer::ForEachResult ForEachChunkItem(uint32_t auiType, const F& arFunctor)
        {
            void* pData;
            uint32_t uiCount;
            GetChunk(auiType, pData, uiCount);
            T* pItems = static_cast<T*>(pData);
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            for (uint32_t i = 0; eResult == BSContainer::kContinue && i < uiCount; ++i)
                eResult = arFunctor(pItems[i]);
            return eResult;
        }

        void GetChunk(uint32_t auiType, void*& arpData, uint32_t& auiCount)
        {
            if (data)
            {
                char* pData = static_cast<char*>(data);
                ChunkHeader* pHeader = reinterpret_cast<ChunkHeader*>(pData + uiCapacity);
                if (pHeader)
                {
                    uint32_t uiOffset = 0;
                    for (uint32_t i = 0; i < 2; ++i)
                    {
                        if (pHeader->ucType == auiType)
                        {
                            arpData = pData + uiOffset;
                            auiCount = (*reinterpret_cast<uint32_t*>(pHeader) >> 4) & 0xFFFFF;
                            return;
                        }
                        if (pHeader->ucType == 0xFF)
                            break;
                        uiOffset += pHeader->uiSize;
                        ++pHeader;
                    }
                }
            }
            arpData = 0;
            auiCount = 0;
        }
    };
}

void BGSMod::Container::LoadMods(BSStreamer::ScrapStreamer& arStream)
{
    LoadFunctor kFunctor = { &arStream };
    ForEachChunkItem<Attachment::Instance>(0, kFunctor);
    ForEachChunkItem<Property::Mod>(1, kFunctor);
}
}   // namespace ns_BGSMod_Container_LoadMods

// @f4 0x14004b240  shared/formcomponents/BGSMod_Container.cpp:403
namespace ns_BGSMod_Container_SortPropertyMods {
// src: PC_PDB_2019 0x14004b240
// Shared/FormComponents/BGSMod_Container.cpp

namespace BGSMod
{
namespace Property
{
class BridgeI
{
public:
    virtual void Unk00() = 0;
};

class Mod
{
public:
    Mod() : uiValue(0), uiPriority(0), uiType(0), usValue(0) { ClearData(); }
    void ClearData();

    unsigned long long unk00;   // 0x00
    unsigned int uiValue : 11;  // 0x08
    unsigned int uiPriority : 2;
    unsigned int uiType : 3;
    unsigned int uiUnk : 16;    // 0x0a
    unsigned short usValue;     // 0x0c
    unsigned short usUnk0E;     // 0x0e
};
} // namespace Property

// The packed block buffer: the block headers sit at the end of the buffer,
// each one carrying a 24-bit byte size and an 8-bit block type.
template <unsigned int N, class Allocator>
class BSTDataBuffer
{
public:
    void GetBlock(unsigned char aucType, unsigned int& auiCount,
                  Property::Mod*& apBlock)
    {
        if (pBuffer)
        {
            unsigned char* pHeader = (unsigned char*)pBuffer + uiSize;
            if (pHeader)
            {
                unsigned int uiOffset = 0;
                for (unsigned int i = 0; i < N; ++i)
                {
                    if (pHeader[3] == aucType)
                    {
                        apBlock = (Property::Mod*)((unsigned char*)pBuffer + uiOffset);
                        auiCount = (*(unsigned int*)pHeader >> 4) & 0xFFFFF;
                        return;
                    }
                    if (pHeader[3] == 0xFF)
                        break;

                    uiOffset += *(unsigned int*)pHeader & 0xFFFFFF;
                    pHeader += 4;
                }
            }
        }

        apBlock = 0;
        auiCount = 0;
    }

    void* pBuffer;          // 0x00
    unsigned int uiSize;    // 0x08
    unsigned int uiUnk0C;   // 0x0c
};

class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator>
{
public:
    void SortPropertyMods(Property::BridgeI const* apBridge);
};

void Container::SortPropertyMods(Property::BridgeI const* apBridge)
{
    unsigned int uiCount;
    Property::Mod* pMods;
    GetBlock(1, uiCount, pMods);

    Property::Mod swap;

    bool swapped;
    do
    {
        swapped = false;
        for (int i = 0; i < (int)uiCount - 1; ++i)
        {
            int iPriority = (int)pMods[i].uiPriority;
            int iNextPriority = (int)pMods[i + 1].uiPriority;
            if (iPriority > iNextPriority)
            {
                memcpy_s(&swap, sizeof(swap), &pMods[i], sizeof(Property::Mod));
                memcpy_s(&pMods[i], sizeof(Property::Mod), &pMods[i + 1],
                         sizeof(Property::Mod));
                memcpy_s(&pMods[i + 1], sizeof(Property::Mod), &swap,
                         sizeof(Property::Mod));
                swapped = true;
            }
        }
    } while (swapped);
}
} // namespace BGSMod
}   // namespace ns_BGSMod_Container_SortPropertyMods

// @f4 0x14004b390  shared/formcomponents/BGSMod_Container.cpp:438
namespace ns_BGSMod_Container_Init {

namespace BSContainer {
    enum ForEachResult {
        kContinue = 0,
        kStop = 1
    };
}


template <int N, class Allocator>
class BSTDataBuffer {
public:
    union Header {
        uint32_t uiRaw;
        struct {
            uint8_t ucLow[3];
            uint8_t ucType;
        };
    };

    uint8_t* pBuffer;
    uint32_t uiDataSize;
    uint32_t uiCapacity;

    template <class T>
    uint32_t GetData(uint8_t auiType, T*& arpData) const {
        if (pBuffer) {
            Header* pHeader = reinterpret_cast<Header*>(pBuffer + uiDataSize);
            if (pHeader) {
                uint32_t uiOffset = 0;
                for (uint32_t i = 0; i < static_cast<uint32_t>(N); ++i, ++pHeader) {
                    if (pHeader->ucType == auiType) {
                        arpData = reinterpret_cast<T*>(pBuffer + uiOffset);
                        return (pHeader->uiRaw & 0xFFFFFF) / sizeof(T);
                    }
                    if (pHeader->ucType == 0xFF) {
                        break;
                    }
                    uiOffset += (pHeader->uiRaw & 0xFFFFFF);
                }
            }
        }
        arpData = nullptr;
        return 0;
    }
};

namespace BGSMod {
    namespace Property {
        class BridgeI;

        class Mod {
        public:
            uint64_t data[2];
            void Init(TESForm* apOwner);
        };
    }

    class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator> {
    public:
        struct InitFunctor {
            TESForm** ppOwner;
        };

        template <class Functor>
        BSContainer::ForEachResult ForEachAttachment(const Functor& arFunctor);

        Property::Mod* PropertyMods(unsigned int& auiCount) const {
            Property::Mod* pMods;
            auiCount = GetData<Property::Mod>(1, pMods);
            return pMods;
        }

        template <class Functor>
        BSContainer::ForEachResult ForEachPropertyMod(Functor& arFunctor) {
            unsigned int uiCount;
            Property::Mod* pMods = PropertyMods(uiCount);
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            for (unsigned int i = 0; eResult == BSContainer::kContinue && i < uiCount; ++i)
                eResult = arFunctor(pMods[i]);
            return eResult;
        }

        struct InitModFunctor {
            TESForm*& rOwner;
            BSContainer::ForEachResult operator()(Property::Mod& arMod) { arMod.Init(rOwner); return BSContainer::kContinue; }
        };

    protected:
        void SortPropertyMods(const Property::BridgeI* apBridge);
        void Init(TESForm* apOwner);
    };
}

// src: PC_PDB_2019 0x14004b390
void BGSMod::Container::Init(TESForm* apOwner) {
    InitFunctor functor = { &apOwner };
    ForEachAttachment(functor);
    InitModFunctor modFunctor = { apOwner };
    ForEachPropertyMod(modFunctor);
    SortPropertyMods(nullptr);
}
}   // namespace ns_BGSMod_Container_Init

// @f4 0x14004b460  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSMod_Container_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x14004b4b0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSMod_Container_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x14004b520  bsmain/Setting.h:704
namespace ns_BGSMod_Container_lambda_b4f61d57_operator_call {
struct S { uint8_t* flag; void* obj; };
int BGSMod_Container_lambda_b4f61d57_operator_call(S* self, void* a, void* apSetting) {
    if (apSetting) {
        void* obj = self->obj;
        uint8_t* flag = self->flag;
        void** vt = *(void***)obj;
        bool r = ((bool(*)(void*, void*))vt[3])(obj, apSetting);
        *flag &= (uint8_t)r;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSMod_Container_lambda_b4f61d57_operator_call

// @f4 0x14004b580  bsmain/Setting.h:728
namespace ns_BGSMod_Container_lambda_8070c6ed_operator_call {
struct S { uint8_t* flag; void* obj; };
int BGSMod_Container_lambda_8070c6ed_operator_call(S* self, void* a, void* apSetting) {
    if (apSetting) {
        void* obj = self->obj;
        uint8_t* flag = self->flag;
        void** vt = *(void***)obj;
        bool r = ((bool(*)(void*, void*))vt[4])(obj, apSetting);
        *flag &= (uint8_t)r;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSMod_Container_lambda_8070c6ed_operator_call

// @f4 0x14004b860  shared/formcomponents/BGSMod_Container.cpp:316
// src: PC_PDB_2019 0x14004b860 (declaration types; members are read and written at byte offsets)

uint32_t BGSMod_Attachment_Mod_Data_GetSaveSize(uint8_t*);
uint8_t* BGSMod_Container_GetData(uint8_t*, uint8_t*);

uint32_t BGSMod_Container_lambda_cb3a2497_operator_call(uint64_t self, uint8_t* arMod)
{
    uint64_t l28[4];
    uint64_t v0;
    uint32_t v1;
    uint64_t t0;
    uint64_t t1;
    uint32_t saveSize;
    t0 = *(uint64_t*)(arMod);
    *(uint64_t*)(l28) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)l28 + 0x10) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)l28 + 0x18) = 0x2b;
    *(uint8_t*)((uint8_t*)l28 + 0x1c) = (uint8_t)0x0;
    if ((t0 != (uint64_t)0)) {
        *(uint8_t*)((uint8_t*)l28 + 0x1b) = (uint8_t)((uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)t0 + 0xc6) & (uint8_t)0x1);
        *(uint8_t*)((uint8_t*)l28 + 0x1c) = (uint8_t)((uint8_t)((uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)(t0 + (uint64_t)0x88) + 0x3e) >> (uint8_t)0x1) & (uint8_t)0x1);
        *(uint8_t*)((uint8_t*)l28 + 0x18) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)(t0 + (uint64_t)0x88) + 0x3a);
        *(uint8_t*)((uint8_t*)l28 + 0x19) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)(t0 + (uint64_t)0x88) + 0x3b);
        *(uint8_t*)((uint8_t*)l28 + 0x1a) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)(t0 + (uint64_t)0x88) + 0x3c);
        BGSMod_Container_GetData((uint8_t*)(t0 + (uint64_t)0x88), ((uint8_t*)l28));
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)self);
        saveSize = BGSMod_Attachment_Mod_Data_GetSaveSize(((uint8_t*)l28));
        *(uint32_t*)((uint8_t*)(uint8_t*)t1) = (*(uint32_t*)((uint8_t*)(uint8_t*)t1) + saveSize);
        v0 = t1;
        v1 = saveSize;
    } else {
        v0 = self;
        v1 = 0;
    }
    return 1;
}

// @f4 0x14004b930  shared/formcomponents/BGSMod_Container.cpp:352
extern void BGSMod_Attachment_Instance_Save(void*, void*);

int BGSMod_Container_lambda_06da87d9_operator_call(void** pp, void* b)
{
    BGSMod_Attachment_Instance_Save(b, *pp);
    return 1;
}

// @f4 0x14004b970  shared/formcomponents/BGSMod_Container.cpp:359
extern void BGSMod_Property_Mod_Save(void*, void*);

int BGSMod_Container_lambda_a328e4c7_operator_call(void** pp, void* b)
{
    BGSMod_Property_Mod_Save(b, *pp);
    return 1;
}

// @f4 0x14004b9b0  shared/formcomponents/BGSMod_Container.cpp:387
void BGSMod_Attachment_Instance_Load(void*, void*);

int BGSMod_Container_lambda_81a3423c_operator_call(void* apArg1, void* apArg2)
{
    BGSMod_Attachment_Instance_Load(apArg2, *(void**)apArg1);
    return 1;
}

// @f4 0x14004b9f0  shared/formcomponents/BGSMod_Container.cpp:393
void BGSMod_Property_Mod_Load(void*, void*);

int BGSMod_Container_lambda_95fc2f7a_operator_call(void* apArg1, void* apArg2)
{
    BGSMod_Property_Mod_Load(apArg2, *(void**)apArg1);
    return 1;
}

// @f4 0x14004ba30  shared/formcomponents/BGSMod_Container.cpp:440
namespace ns_BGSMod_Container_lambda_4ee126a6_operator_call {
// src: PDB 1.10.155
namespace BGSMod {
namespace Attachment {

struct Mod {
    void* vftable;
};

struct Instance {
    Mod* pMod;
};

} // namespace Attachment
} // namespace BGSMod

class TESForm;

// src: PDB 1.10.155 (BGSMod::Attachment::Instance::Init)
void BGSMod_Attachment_Instance_Init(BGSMod::Attachment::Instance* instance, TESForm* form);

// Copies the mod's form into the destination attachment instance.
// src: PDB 1.10.155 (<lambda_4ee126a6629ff57b8bc8d17cdcbe0255>::operator())
__int64 BGSMod_Container_lambda_4ee126a6_operator_call(BGSMod::Attachment::Instance* arMod, BGSMod::Attachment::Instance* a2)
{
    BGSMod_Attachment_Instance_Init(a2, (TESForm*)arMod->pMod->vftable);
    return BSContainer::Continue;
}
}   // namespace ns_BGSMod_Container_lambda_4ee126a6_operator_call

// @f4 0x14004ba70  shared/formcomponents/BGSMod_Container.cpp:445
extern void BGSMod_Property_Mod_Init(void*, void*);

int BGSMod_Container_lambda_37a9abd6_operator_call(void*** pp, void* b)
{
    BGSMod_Property_Mod_Init(b, **pp);
    return 1;
}

// @f4 0x14004c2a0  shared/formcomponents/BGSMod_Container.cpp:537
namespace ns_BGSMod_Container_lambda_4067664c_operator_call {
class BSScrapArrayAllocator;
template <class T, class Allocator> class BSTArray;
typedef BSTArray<void*, BSScrapArrayAllocator> ScrapPointerArray;

uint32_t AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(ScrapPointerArray* entries, void* const& entry);

// src: the shared callee searches the scrap array and appends only missing pointers.
int CollectUniquePointer(ScrapPointerArray* const& entries, void* apKeyword)
{
    if (apKeyword)
        AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(entries, apKeyword);
    return BSContainer::Continue;
}
}   // namespace ns_BGSMod_Container_lambda_4067664c_operator_call

// @f4 0x14004c530  shared/formcomponents/BGSMod_Container.cpp:768
namespace ns_BGSMod_Container_lambda_d416128d_operator_call {
class BSScrapArrayAllocator;
template <class T, class Allocator> class BSTArray;
typedef BSTArray<void*, BSScrapArrayAllocator> ScrapPointerArray;

uint32_t AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(ScrapPointerArray* entries, void* const& entry);

// src: the shared callee searches the scrap array and appends only missing pointers.
int CollectUniquePointer(ScrapPointerArray* const& entries, void* apKeyword)
{
    if (apKeyword)
        AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(entries, apKeyword);
    return BSContainer::Continue;
}
}   // namespace ns_BGSMod_Container_lambda_d416128d_operator_call

// @f4 0x14004c570  shared/formcomponents/BGSMod_Container.cpp:796
namespace ns_BGSMod_Container_lambda_d8d906d4_operator_call {
class BSScrapArrayAllocator;
template <class T, class Allocator> class BSTArray;
typedef BSTArray<void*, BSScrapArrayAllocator> ScrapPointerArray;

bool RemoveFirstEqual_BGSKeyword_BSScrapArrayAllocator_BGSKeyword_BGSMod_Container(ScrapPointerArray* entries, void* const& entry);

// src: the callee searches for the pointer and shifts subsequent elements down.
int RemovePointerFromCollection(ScrapPointerArray* const& entries, void* apParent)
{
    RemoveFirstEqual_BGSKeyword_BSScrapArrayAllocator_BGSKeyword_BGSMod_Container(entries, apParent);
    return BSContainer::Continue;
}
}   // namespace ns_BGSMod_Container_lambda_d8d906d4_operator_call

// @f4 0x14004c5b0  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSMod_Container_lambda_8b4cec35_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x14004c630  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSMod_Container_lambda_91d20124_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x14004c6c0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSMod_Container_lambda_b9324350_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x14004c710  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSMod_Container_lambda_b9324350_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x14004c790  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool BGSMod_Container_lambda_205a75fc_operator_call(void* context, void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x14004c7b0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSMod_Container_lambda_205a75fc_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x14004c8a0  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container {
class ScrapHeap;

struct BSScrapArrayOfPointers {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void** Items() { return static_cast<void**>(allocator.data); }

    uint32_t Find(void* const& item)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
            if (Items()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    uint32_t Push(void* const& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
        if (index != 0xFFFFFFFF) {
            new (&Items()[index]) void*(item);
        }
        return index;
    }

    uint32_t AddUnique(void* const& item);
};

// Returns the index of the item, appending it when the array does not hold it yet.
uint32_t BSScrapArrayOfPointers::AddUnique(void* const& arValue)
{
    uint32_t index = Find(arValue);
    if (index == 0xFFFFFFFF) {
        index = Push(arValue);
    }
    return index;
}
}   // namespace ns_AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container

// @f4 0x14004c950  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator {
// src: PC_PDB_2019 0x14004c950
// Shared/FormComponents/BGSMod_Container.cpp


template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T, class U>
bool operator==(BSTTuple<T, U> const& lhs, BSTTuple<T, U> const& rhs)
{
    return lhs.first == rhs.first && lhs.second == rhs.second;
}


template <class T, class Allocator>
class BSTArray
{
public:
    Allocator allocator;    // 0x00
    BSTArrayBase base;      // after the allocator
};


typedef BSTTuple<BGSKeyword const*, unsigned int> KeywordIndexPair;
typedef BSTArray<KeywordIndexPair, BSScrapArrayAllocator> KeywordIndexArray;

template <class T, class Allocator>
uint32_t FindIndex(BSTArray<T, Allocator> const& arArray, T const& arValue)
{
    uint32_t index = uint32_t(-1);
    for (uint32_t i = 0; i < arArray.base.size && index == uint32_t(-1); ++i)
    {
        if (static_cast<T*>(arArray.allocator.data)[i] == arValue)
            index = i;
    }
    return index;
}

template <class T, class Allocator>
uint32_t AppendValue(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    BSTArrayAllocatorFunctor<Allocator> allocator(&arArray.allocator);
    uint32_t index = arArray.base.AddUninitialized(allocator, arArray.allocator.capacity, sizeof(T));
    if (index != uint32_t(-1))
    {
        T* pEntry = static_cast<T*>(arArray.allocator.data) + index;
        if (pEntry)
        {
            pEntry->first = arValue.first;
            pEntry->second = arValue.second;
        }
    }
    return index;
}

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    uint32_t index = FindIndex(arArray, arValue);
    if (index == uint32_t(-1))
        index = AppendValue(arArray, arValue);
    return index;
}
template unsigned int AddUnique<KeywordIndexPair, BSScrapArrayAllocator>(KeywordIndexArray& arArray, KeywordIndexPair const& arValue);
}   // namespace ns_AddUnique_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator

// @f4 0x14004caf0  bscore/bstarrayalg.h:197
struct SearchEntry
{
    void* value;
    uint32_t key;
    uint8_t unknown00c[0x4];
};

struct SearchArray
{
    uint8_t unknown000[0x8];
    SearchEntry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
    uint32_t key;
};

int Find_BSTTuple_BGSKeyword_ArrayEqualFunctor_BSScrapArrayAllocator(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].value == target->value &&
            object->entries[startIndex].key == target->key)
            result = (int)startIndex;
    }
    return result;
}

// @f4 0x14004cb50  bscore/bstarrayalg.h:220
namespace ns_Find_BSTTuple_BGSKeyword_uint_BSScrapArrayAllocator {
// Key of 16 bytes: a pointer-sized id and a 32-bit sub id.
struct EntryKey
{
    uint64_t id;
    uint32_t subId;
};

// Array of keys with the count at 0x18.
struct EntryKeyList
{
    void* unk00;
    EntryKey* entries;  // 0x08
    uint8_t unk10[8];
    uint32_t count;     // 0x18
};

// Returns the index of the entry equal to key, or 0xffffffff.
uint32_t Find_BSTTuple_BGSKeyword_uint_BSScrapArrayAllocator(EntryKeyList* arArray, const EntryKey* arValue)
{
    uint32_t found = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray->count && found == (uint32_t)-1; ++i) {
        if (arArray->entries[i].id == arValue->id && arArray->entries[i].subId == arValue->subId)
            found = i;
    }
    return found;
}
}   // namespace ns_Find_BSTTuple_BGSKeyword_uint_BSScrapArrayAllocator

// @f4 0x14004cbb0  shared/formcomponents/BGSMod_Container.h:282
namespace ns_BGSMod_Container_ForEachAttachment_lambda_06da87d9 {
// addr: 0x14004cbb0
// src: reasoned, PC_PDB_2019 0x14004cbb0
// BGSMod::Container::ForEachAttachment, instantiated for the attachment saving functor

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSStreamer
{
    struct ScrapStreamer
    {
        char pad00[0x10];
        uint8_t* pCursor;   // 0x10

    };
}

namespace BGSMod
{
    struct AttachmentForm
    {
        char pad00[0x14];
        uint32_t uiFormID;   // 0x14
    };

    struct Attachment
    {
        AttachmentForm* pMod;   // 0x00
        uint8_t ucIndex;                  // 0x08
        uint8_t bFlag0 : 1;               // 0x09
        uint8_t bFlag1 : 1;
    };

    class SaveAttachmentFunctor
    {
    public:
        BSStreamer::ScrapStreamer* pStreamer;   // 0x00

        BSContainer::ForEachResult operator()(const Attachment& arAttachment) const
        {
            BSStreamer::ScrapStreamer& rStreamer = *pStreamer;
            if (arAttachment.pMod)
            {
                uint32_t uiFormID = arAttachment.pMod->uiFormID;
                const uint8_t* pBytes = (const uint8_t*)&uiFormID;
                *rStreamer.pCursor++ = pBytes[0];
                *rStreamer.pCursor++ = pBytes[1];
                *rStreamer.pCursor++ = pBytes[2];
                *rStreamer.pCursor++ = pBytes[3];
                *rStreamer.pCursor++ = arAttachment.ucIndex;
                *rStreamer.pCursor++ = arAttachment.bFlag0;
                *rStreamer.pCursor++ = arAttachment.bFlag1;
            }
            return BSContainer::kContinue;
        }
    };

    struct ChunkHeader
    {
        uint32_t uiSize : 24;
        uint32_t ucType : 8;
    };

    class LocalContainer
    {
    public:
        void* data;             // 0x00
        uint32_t uiCapacity;    // 0x08
        uint32_t uiUnknown;     // 0x0c

        BSContainer::ForEachResult BGSMod_Container_ForEachAttachment_lambda_06da87d9(const SaveAttachmentFunctor& arFunctor) const;

        void GetChunk(uint32_t auiType, const void*& arpData, uint32_t& auiCount) const
        {
            if (data)
            {
                const char* pData = static_cast<const char*>(data);
                const ChunkHeader* pHeader = reinterpret_cast<const ChunkHeader*>(pData + uiCapacity);
                if (pHeader)
                {
                    uint32_t uiOffset = 0;
                    for (uint32_t i = 0; i < 2; ++i)
                    {
                        if (pHeader->ucType == auiType)
                        {
                            arpData = pData + uiOffset;
                            auiCount = (*reinterpret_cast<const uint32_t*>(pHeader) >> 4) & 0xFFFFF;
                            return;
                        }
                        if (pHeader->ucType == 0xFF)
                            break;
                        uiOffset += pHeader->uiSize;
                        ++pHeader;
                    }
                }
            }
            arpData = 0;
            auiCount = 0;
        }
    };
}

BSContainer::ForEachResult BGSMod::LocalContainer::BGSMod_Container_ForEachAttachment_lambda_06da87d9(const SaveAttachmentFunctor& arFunctor) const
{
    const void* pData;
    uint32_t uiCount;
    GetChunk(0, pData, uiCount);
    const Attachment* pAttachments = static_cast<const Attachment*>(pData);
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; eResult == BSContainer::kContinue && i < uiCount; ++i)
        eResult = arFunctor(pAttachments[i]);
    return eResult;
}
}   // namespace ns_BGSMod_Container_ForEachAttachment_lambda_06da87d9

// @f4 0x14004ccc0  shared/formcomponents/BGSMod_Container.h:208
namespace ns_BGSMod_Container_ForEachAttachment_lambda_4ee126a6 {
namespace BSContainer {
enum ForEachResult {
    kAbort = 0,
    kContinue = 1
};
} // namespace BSContainer

class TESFile;

class TESForm {
public:
    virtual ~TESForm();
    TESFile* GetFile(int32_t aiIndex);
    static void AddCompileIndex(uint32_t& aruiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

namespace BGSMod {

namespace Attachment {
class Mod : public TESForm {
public:
    virtual ~Mod();
};
} // namespace Attachment

class Container {
public:
    struct AttachmentEntry {
        union {
            uint32_t uiFormID;
            Attachment::Mod* pMod;
        };
        uint64_t f08;
    };

    struct BlockHeader {
        uint32_t uiSize : 24;
        uint32_t uiType : 8;
    };

    struct InitFunctor {
        TESForm** ppOwner;

        BSContainer::ForEachResult operator()(AttachmentEntry& arEntry) const {
            TESForm* pOwner = *ppOwner;
            uint32_t uiFormID = arEntry.uiFormID;
            if (uiFormID != 0 && pOwner != 0) {
                TESFile* pFile = pOwner->GetFile(-1);
                TESForm::AddCompileIndex(uiFormID, pFile);
                TESForm* pForm = TESForm::GetFormByNumericID(uiFormID);
                Attachment::Mod* pMod = dynamic_cast<Attachment::Mod*>(pForm);
                arEntry.pMod = pMod;
                if (!pMod) {
                    arEntry.pMod = 0;
                }
            }
            return BSContainer::kContinue;
        }
    };

    BlockHeader* GetHeaders() const {
        if (pBuffer) {
            return reinterpret_cast<BlockHeader*>(pBuffer + uiBufferSize);
        }
        return 0;
    }

    void GetData(uint8_t aucType, AttachmentEntry*& arpData, uint32_t& aruiCount) const {
        BlockHeader* pHeader = GetHeaders();
        if (pHeader) {
            uint32_t uiOffset = 0;
            for (uint32_t i = 0; i < 2; ++i) {
                uint8_t ucType = static_cast<uint8_t>(pHeader->uiType);
                if (ucType == aucType) {
                    arpData = reinterpret_cast<AttachmentEntry*>(pBuffer + uiOffset);
                    aruiCount = pHeader->uiSize / sizeof(AttachmentEntry);
                    return;
                }
                if (ucType == 0xff) {
                    break;
                }
                uiOffset += pHeader->uiSize;
                ++pHeader;
            }
        }
        arpData = 0;
        aruiCount = 0;
    }

    // src: PC_PDB_2019 0x14004ccc0
    template <class Functor>
    BSContainer::ForEachResult ForEachAttachment(const Functor& arFunctor);

    uint8_t* pBuffer;
    uint32_t uiBufferSize;
};

// src: PC_PDB_2019 0x14004ccc0
template <>
BSContainer::ForEachResult Container::ForEachAttachment<Container::InitFunctor>(const InitFunctor& arFunctor) {
    AttachmentEntry* pData;
    uint32_t uiCount;
    GetData(0, pData, uiCount);

    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    uint32_t i = 0;
    do {
        if (i >= uiCount) {
            break;
        }
        eResult = arFunctor(pData[i]);
        ++i;
    } while (eResult == BSContainer::kContinue);
    return eResult;
}

} // namespace BGSMod
}   // namespace ns_BGSMod_Container_ForEachAttachment_lambda_4ee126a6

// @f4 0x14004cdd0  shared/formcomponents/BGSMod_Container.h:208
namespace ns_BGSMod_Container_ForEachAttachment_lambda_505f0c71 {
// addr: 0x14004cdd0
// src: PC_PDB_2019 0x14004cdd0
// src: reasoned from the function's data layout
// BGSMod::Container::ForEachAttachment<<lambda_505f0c714c41c2990f633f19743ce878> >
// Shared/FormComponents/BGSMod_Container.cpp

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

// One attachment slot in the container's packed data.
struct Instance
{
    void* pMod;
    uint64_t unk08;
};

struct Container
{
    const uint8_t* pBuffer;
    uint32_t chunkOffset;
    uint32_t unk0C;
};

// The lambda captures a cursor into a slot array by reference.
struct Functor
{
    Instance** ppCursor;
};

ForEachResult BGSMod_Container_ForEachAttachment_lambda_505f0c71(const Container* apThis, Functor& arFunctor)
{
    // Locate the attachment chunk (type 0) in the chunk header table.
    const uint32_t* header = 0;
    uint32_t offset;
    const uint8_t* data = apThis->pBuffer;
    if (data != 0)
    {
        const uint8_t* chunk = data + apThis->chunkOffset;
        if (chunk != 0)
        {
            uint32_t chunkStart = 0;
            for (uint32_t i = 0; i < 2; ++i)
            {
                uint8_t type = chunk[3];
                if (type == 0)
                {
                    offset = chunkStart;
                    header = (const uint32_t*)chunk;
                    break;
                }
                if (type == 0xFF)
                    break;
                chunkStart += *(const uint32_t*)chunk & 0xFFFFFF;
                chunk += 4;
            }
        }
    }

    Instance* instances;
    uint32_t count;
    if (header != 0)
    {
        instances = (Instance*)(apThis->pBuffer + offset);
        count = (*header >> 4) & 0xFFFFF;
    }
    else
    {
        instances = 0;
        count = 0;
    }

    ForEachResult result = kContinue;
    uint32_t i = 0;
    while (result == kContinue && i < count)
    {
        while ((*arFunctor.ppCursor)->pMod == 0)
            ++*arFunctor.ppCursor;
        instances[i] = **arFunctor.ppCursor;
        ++*arFunctor.ppCursor;
        result = kContinue;
        ++i;
    }
    return result;
}
}   // namespace ns_BGSMod_Container_ForEachAttachment_lambda_505f0c71

// @f4 0x14004ce90  shared/formcomponents/BGSMod_Container.h:208
namespace ns_BGSMod_Container_ForEachAttachment_lambda_81a3423c {
void BGSMod_Attachment_Instance_Load(void*, void*);

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSStreamer
{
    class ScrapStreamer;
}

class BSDataBufferHeapAllocator;

namespace BGSMod
{
    namespace Property
    {
        class Mod
        {
        public:
            uint64_t uiData0;
            uint64_t uiData1;
        };
    }

    class SaveModFunctor
    {
    public:
        BSStreamer::ScrapStreamer* pStreamer;

        BSContainer::ForEachResult operator()(const Property::Mod& arMod) const
        {
            BGSMod_Attachment_Instance_Load((void*)&arMod, pStreamer);
            return BSContainer::kContinue;
        }
    };

    struct ChunkHeader
    {
        uint32_t uiSize : 24;
        uint32_t ucType : 8;
    };

    class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator>
    {
    public:
        BSContainer::ForEachResult ForEachAttachment(const SaveModFunctor& arFunctor) const;

        void GetChunk(uint32_t auiType, const void*& arpData, uint32_t& auiCount) const
        {
            if (data)
            {
                const char* pData = static_cast<const char*>(data);
                const ChunkHeader* pHeader = reinterpret_cast<const ChunkHeader*>(pData + uiCapacity);
                if (pHeader)
                {
                    uint32_t uiOffset = 0;
                    for (uint32_t i = 0; i < 2; ++i)
                    {
                        uint8_t ucType = pHeader->ucType;
                        if (ucType == 0)
                        {
                            arpData = pData + uiOffset;
                            auiCount = (*reinterpret_cast<const uint32_t*>(pHeader) >> 4) & 0xFFFFF;
                            return;
                        }
                        if (ucType == 0xFF)
                            break;
                        uiOffset += pHeader->uiSize;
                        ++pHeader;
                    }
                }
            }
            arpData = 0;
            auiCount = 0;
        }
    };
}

BSContainer::ForEachResult BGSMod::Container::ForEachAttachment(const SaveModFunctor& arFunctor) const
{
    const void* pData;
    uint32_t uiModCount;
    GetChunk(1, pData, uiModCount);
    const Property::Mod* pMods = static_cast<const Property::Mod*>(pData);
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; eResult == BSContainer::kContinue && i < uiModCount; ++i)
        eResult = arFunctor(pMods[i]);
    return eResult;
}
}   // namespace ns_BGSMod_Container_ForEachAttachment_lambda_81a3423c

// @f4 0x14004cf30  shared/formcomponents/BGSMod_Container.h:148
namespace ns_BGSMod_Container_Data_ForEachAttachment_lambda_cb3a2497 {
namespace BGSMod {
namespace Property { struct Mod; }
namespace Attachment { struct Instance; }

class Container {
public:
    struct Data {
        Attachment::Instance* AttachmentA;
        Property::Mod* PropertyModA;
        unsigned uiAttachmentCount;
        unsigned uiPropertyModCount;

        Data() : AttachmentA(0), PropertyModA(0), uiAttachmentCount(0), uiPropertyModCount(0) {}
        template<class F> void ForEachAttachment(const F& arFunctor) const;
    };
    Data& GetData(Data&) const;
};

namespace Attachment {
struct Mod {
    struct Data : Container::Data {
        unsigned char target, priority, rank, flag0, flag1;
        Data() : Container::Data(), target(43), priority(0), rank(0), flag0(0), flag1(0) {}
        unsigned GetSaveSize() const;
    };
    unsigned char unknown[0x88];
    Container container;
    unsigned char unknown89[0x39];
    unsigned char target, priority, rank, unknownC5, flags;
};
struct Instance {
    Mod* attachment;
    unsigned long long unknown;

    static void GetData(const Mod& mod, Mod::Data& data) {
        data.flag0 = mod.flags & 1;
        data.flag1 = (mod.flags >> 1) & 1;
        data.target = mod.target;
        data.priority = mod.priority;
        data.rank = mod.rank;
        mod.container.GetData(data);
    }
};
}

struct SaveSizeFunctor { unsigned& size; };

// src: PC_PDB_2019 0x14004cf30
template<> void Container::Data::ForEachAttachment(const SaveSizeFunctor& arFunctor) const
{
    if (!AttachmentA) return;
    for (unsigned i = 0; i < uiAttachmentCount; ++i) {
        Attachment::Mod::Data data;
        const Attachment::Instance& instance = AttachmentA[i];
        if (instance.attachment) {
            instance.GetData(*instance.attachment, data);
            arFunctor.size += data.GetSaveSize();
        }
    }
}
}
}   // namespace ns_BGSMod_Container_Data_ForEachAttachment_lambda_cb3a2497

// @f4 0x14004d020  shared/formcomponents/BGSMod_Container.h:208
namespace ns_BGSMod_Container_ForEachAttachment_lambda_e0b977ee {
// addr: 0x14004d020
// src: reasoned, PC_PDB_2019 0x14004d020
// BGSMod::Container::ForEachAttachment, instantiated for an attachment copying functor

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BGSMod
{
    struct Attachment
    {
        uint64_t uiData0;   // 0x00
        uint64_t uiData1;   // 0x08
    };

    struct AttachmentSource
    {
        Attachment* pCurrent;   // 0x00
        uint64_t uiUnknown08;                              // 0x08
        uint32_t uiCount;                                  // 0x10
    };

    class CopyAttachmentFunctor
    {
    public:
        uint32_t* pIndex;                                       // 0x00
        AttachmentSource* pSource;                    // 0x08
        Attachment** ppFallback;     // 0x10

        BSContainer::ForEachResult operator()(Attachment& arAttachment) const
        {
            if (*pIndex < pSource->uiCount)
            {
                ++*pIndex;
                arAttachment = *pSource->pCurrent++;
            }
            else
            {
                arAttachment = *(*ppFallback)++;
            }
            return BSContainer::kContinue;
        }
    };

    struct ChunkHeader
    {
        uint32_t uiSize : 24;
        uint32_t ucType : 8;
    };

    class LocalContainer
    {
    public:
        void* data;             // 0x00
        uint32_t uiCapacity;    // 0x08
        uint32_t uiUnknown;     // 0x0c

        BSContainer::ForEachResult BGSMod_Container_ForEachAttachment_lambda_e0b977ee(const CopyAttachmentFunctor& arFunctor) const;

        void GetChunk(uint32_t auiType, void*& arpData, uint32_t& auiCount) const
        {
            if (data)
            {
                char* pData = static_cast<char*>(data);
                const ChunkHeader* pHeader = reinterpret_cast<const ChunkHeader*>(pData + uiCapacity);
                if (pHeader)
                {
                    uint32_t uiOffset = 0;
                    for (uint32_t i = 0; i < 2; ++i)
                    {
                        if (pHeader->ucType == auiType)
                        {
                            arpData = pData + uiOffset;
                            auiCount = (*reinterpret_cast<const uint32_t*>(pHeader) >> 4) & 0xFFFFF;
                            return;
                        }
                        if (pHeader->ucType == 0xFF)
                            break;
                        uiOffset += pHeader->uiSize;
                        ++pHeader;
                    }
                }
            }
            arpData = 0;
            auiCount = 0;
        }
    };
}

BSContainer::ForEachResult BGSMod::LocalContainer::BGSMod_Container_ForEachAttachment_lambda_e0b977ee(const CopyAttachmentFunctor& arFunctor) const
{
    void* pData;
    uint32_t uiCount;
    GetChunk(0, pData, uiCount);
    Attachment* pAttachments = static_cast<Attachment*>(pData);
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; eResult == BSContainer::kContinue && i < uiCount; ++i)
        eResult = arFunctor(pAttachments[i]);
    return eResult;
}
}   // namespace ns_BGSMod_Container_ForEachAttachment_lambda_e0b977ee

// @f4 0x14004d140  shared/tesforms/character/BGSKeyword.h:463
namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_4067664c {
void* BGSKeyword_GetTypedKeywordByIndex(uint32_t, uint16_t);
void AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(void*, void**);

struct S {
    uint16_t* data;
    uint32_t count;
};

void BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_4067664c(S* self, void** aFunc)
{
    for (uint32_t i = 0; i < self->count; i++) {
        void* r = BGSKeyword_GetTypedKeywordByIndex(2, self->data[i]);
        if (r)
            AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(*aFunc, &r);
    }
}
}   // namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_4067664c

// @f4 0x14004d1a0  shared/tesforms/character/BGSKeyword.h:463
namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_d416128d {
void* BGSKeyword_GetTypedKeywordByIndex(uint32_t, uint16_t);
void AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(void*, void**);

struct S {
    uint16_t* data;
    uint32_t count;
};

void BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_d416128d(S* self, void** aFunc)
{
    for (uint32_t i = 0; i < self->count; i++) {
        void* r = BGSKeyword_GetTypedKeywordByIndex(2, self->data[i]);
        if (r)
            AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(*aFunc, &r);
    }
}
}   // namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_d416128d

// @f4 0x14004d200  shared/tesforms/character/BGSKeyword.h:463
namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_d8d906d4 {
struct HandleList
{
    uint16_t* keys;
    uint32_t count;
    uint32_t unk0c;
};

struct HandleSet
{
    uint8_t unk00[8];
    BSTArrayHeapAllocator heap;
    BSTArrayBase items;
};

struct HandleHolder
{
    HandleSet* set;
};

uint64_t BGSKeyword_GetTypedKeywordByIndex(uint32_t type, uint16_t id);

void BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_d8d906d4(HandleList* list, HandleHolder* aFunc)
{
    for (uint32_t i = 0; i < list->count; ++i)
    {
        uint64_t handle = BGSKeyword_GetTypedKeywordByIndex(2, list->keys[i]);
        HandleSet* set = aFunc->set;
        uint32_t count = set->items.size;
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < count; ++index)
        {
            if (found != UINT32_MAX)
                break;
            if (static_cast<const uint64_t*>(set->heap.data)[index] == handle)
                found = index;
        }
        if (found != UINT32_MAX)
        {
            if (count == 1)
            {
                if (set->heap.data)
                    set->items.size = 0;
            }
            else
            {
                set->items.MoveItems(set->heap.data, found, found + 1, count - found - 1, sizeof(uint64_t));
                --set->items.size;
            }
        }
    }
}
}   // namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_d8d906d4

// @f4 0x14004d310  shared/formcomponents/BGSMod_Container.h:269
namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_1586e769 {
namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };
}


template<int N, class Allocator>
class BSTDataBuffer
{
public:
    unsigned char* pBuffer;   // name guessed
    unsigned int uiSize;      // name guessed: blocks before the block headers

    // Name guessed: finds the block of the given type (0 attachments, 1 property mods).
    void GetEntry(unsigned int auiType, void*& arpData, unsigned int& auiCount) const
    {
        if (pBuffer)
        {
            const unsigned int* pHeader = reinterpret_cast<const unsigned int*>(pBuffer + uiSize);
            if (pHeader)
            {
                unsigned int uiOffset = 0;
                for (unsigned int i = 0; i < N; i++, pHeader++)
                {
                    unsigned char ucType = reinterpret_cast<const unsigned char*>(pHeader)[3];
                    if (ucType == auiType)
                    {
                        arpData = pBuffer + uiOffset;
                        auiCount = (*pHeader >> 4) & 0xFFFFF;
                        return;
                    }
                    if (ucType == 0xFF)
                        break;
                    uiOffset += *pHeader & 0xFFFFFF;
                }
            }
        }
        arpData = 0;
        auiCount = 0;
    }
};

namespace BGSMod
{
namespace Attachment { struct Instance; }
namespace Property { struct Mod
{
    unsigned long long uiUnknown0;   // meaning unknown
    unsigned long long uiUnknown8;   // meaning unknown
}; }

class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator>
{
public:
    struct Data
    {
        Attachment::Instance* AttachmentA;
        Property::Mod* PropertyModA;
        unsigned int uiAttachmentCount;
        unsigned int uiPropertyModCount;
    };

    template<class T> BSContainer::ForEachResult ForEachPropertyMod(const T& arFunctor);
};
}

struct lambda_1586e76944aaf17bbb2946cb4482d236
{
    unsigned int* puiCount;
    BGSMod::Container::Data* pData;
    BGSMod::Property::Mod** ppSource;

    BSContainer::ForEachResult operator()(BGSMod::Property::Mod& arMod) const
    {
        if (*puiCount < pData->uiPropertyModCount)
        {
            ++*puiCount;
            arMod = *pData->PropertyModA++;
        }
        else
        {
            arMod = **ppSource;
            ++*ppSource;
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x14004d310
template<class T>
BSContainer::ForEachResult BGSMod::Container::ForEachPropertyMod(const T& arFunctor)
{
    void* pData;
    unsigned int uiCount;
    GetEntry(1, pData, uiCount);
    Property::Mod* pMods = static_cast<Property::Mod*>(pData);
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (unsigned int i = 0; eResult == BSContainer::kContinue && i < uiCount; i++)
        eResult = arFunctor(pMods[i]);
    return eResult;
}


template BSContainer::ForEachResult BGSMod::Container::ForEachPropertyMod(const lambda_1586e76944aaf17bbb2946cb4482d236&);
}   // namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_1586e769

// @f4 0x14004d3f0  shared/formcomponents/BGSMod_Container.h:269
namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_37a9abd6 {
class TESForm;

// A 16-byte record of the type-1 section.
struct SectionRecord {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0C;
};

// Resolves the record's form reference against the owning form.
void BGSMod_Property_Mod_Init(SectionRecord* record, TESForm* owner);

// Fixes up each record against the captured owning form.
struct RecordFixup {
    TESForm*& owner;

    int operator()(SectionRecord& record) const
    {
        BGSMod_Property_Mod_Init(&record, owner);
        return 1;
    }
};

// One entry of the section table: 24-bit byte size, 8-bit type (0xFF ends the table).
struct SectionHeader {
    uint32_t size : 24;
    uint32_t type : 8;
};

// The records of one section.
struct SectionRange {
    SectionRecord* records;
    uint32_t count;

    SectionRange(SectionRecord* r, uint32_t c) : records(r), count(c) {}
};

// A block of packed sections with a section table at headerOffset.
struct Container {
    uint8_t* data;
    uint32_t headerOffset;

    SectionRange GetRecords() const
    {
        const uint8_t* base = data;
        if (base) {
            const SectionHeader* header = reinterpret_cast<const SectionHeader*>(base + headerOffset);
            if (header) {
                uint32_t offset = 0;
                for (uint32_t i = 0; i < 2; ++i) {
                    if (header->type == 1)
                        return SectionRange(reinterpret_cast<SectionRecord*>(data + offset), header->size / sizeof(SectionRecord));
                    if (header->type == 0xff)
                        break;
                    offset += header->size;
                    ++header;
                }
            }
        }
        return SectionRange(0, 0);
    }


    int BGSMod_Container_ForEachPropertyMod_lambda_37a9abd6(RecordFixup& fixup);
};

// Runs the fixup over every record of the type-1 section, stopping when it returns 0.
int Container::BGSMod_Container_ForEachPropertyMod_lambda_37a9abd6(RecordFixup& arFunctor)
{
    SectionRange range = GetRecords();
    int result = 1;
    for (uint32_t i = 0; result && i < range.count; ++i)
        result = arFunctor(range.records[i]);
    return result;
}
}   // namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_37a9abd6

// @f4 0x14004d4d0  shared/formcomponents/BGSMod_Container.h:269
namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_95fc2f7a {
// addr: 0x14004d570
// src: reasoned, PC_PDB_2019 0x14004d570
// BGSMod::Container::ForEachPropertyMod, instantiated for the mod-saving functor

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSStreamer
{
    class ScrapStreamer;
}

class BSDataBufferHeapAllocator;

namespace BGSMod
{
    namespace Property
    {
        class Mod
        {
        public:
            void BGSMod_Property_Mod_Load(BSStreamer::ScrapStreamer& arStreamer) const;
            uint64_t uiData0;   // 0x00
            uint64_t uiData1;   // 0x08
        };
    }

    class SaveModFunctor
    {
    public:
        BSStreamer::ScrapStreamer* pStreamer;   // 0x00

        BSContainer::ForEachResult operator()(const Property::Mod& arMod) const
        {
            arMod.BGSMod_Property_Mod_Load(*pStreamer);
            return BSContainer::kContinue;
        }
    };

    struct ChunkHeader
    {
        uint32_t uiSize : 24;
        uint32_t ucType : 8;
    };

    class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator>
    {
    public:
        BSContainer::ForEachResult ForEachPropertyMod(const SaveModFunctor& arFunctor) const;

        void GetChunk(uint32_t auiType, const void*& arpData, uint32_t& auiCount) const
        {
            if (data)
            {
                const char* pData = static_cast<const char*>(data);
                const ChunkHeader* pHeader = reinterpret_cast<const ChunkHeader*>(pData + uiCapacity);
                if (pHeader)
                {
                    uint32_t uiOffset = 0;
                    for (uint32_t i = 0; i < 2; ++i)
                    {
                        if (pHeader->ucType == auiType)
                        {
                            arpData = pData + uiOffset;
                            auiCount = (*reinterpret_cast<const uint32_t*>(pHeader) >> 4) & 0xFFFFF;
                            return;
                        }
                        if (pHeader->ucType == 0xFF)
                            break;
                        uiOffset += pHeader->uiSize;
                        ++pHeader;
                    }
                }
            }
            arpData = 0;
            auiCount = 0;
        }
    };
}

BSContainer::ForEachResult BGSMod::Container::ForEachPropertyMod(const SaveModFunctor& arFunctor) const
{
    const void* pData;
    uint32_t uiModCount;
    GetChunk(1, pData, uiModCount);
    const Property::Mod* pMods = static_cast<const Property::Mod*>(pData);
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; eResult == BSContainer::kContinue && i < uiModCount; ++i)
        eResult = arFunctor(pMods[i]);
    return eResult;
}
}   // namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_95fc2f7a

// @f4 0x14004d570  shared/formcomponents/BGSMod_Container.h:312
namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_a328e4c7 {
// addr: 0x14004d570
// src: reasoned, PC_PDB_2019 0x14004d570
// BGSMod::Container::ForEachPropertyMod, instantiated for the mod-saving functor

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSStreamer
{
    class ScrapStreamer;
}

class BSDataBufferHeapAllocator;

namespace BGSMod
{
    namespace Property
    {
        class Mod
        {
        public:
            void BGSMod_Property_Mod_Save(BSStreamer::ScrapStreamer& arStreamer) const;
            uint64_t uiData0;   // 0x00
            uint64_t uiData1;   // 0x08
        };
    }

    class SaveModFunctor
    {
    public:
        BSStreamer::ScrapStreamer* pStreamer;   // 0x00

        BSContainer::ForEachResult operator()(const Property::Mod& arMod) const
        {
            arMod.BGSMod_Property_Mod_Save(*pStreamer);
            return BSContainer::kContinue;
        }
    };

    struct ChunkHeader
    {
        uint32_t uiSize : 24;
        uint32_t ucType : 8;
    };

    class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator>
    {
    public:
        BSContainer::ForEachResult ForEachPropertyMod(const SaveModFunctor& arFunctor) const;

        void GetChunk(uint32_t auiType, const void*& arpData, uint32_t& auiCount) const
        {
            if (data)
            {
                const char* pData = static_cast<const char*>(data);
                const ChunkHeader* pHeader = reinterpret_cast<const ChunkHeader*>(pData + uiCapacity);
                if (pHeader)
                {
                    uint32_t uiOffset = 0;
                    for (uint32_t i = 0; i < 2; ++i)
                    {
                        if (pHeader->ucType == auiType)
                        {
                            arpData = pData + uiOffset;
                            auiCount = (*reinterpret_cast<const uint32_t*>(pHeader) >> 4) & 0xFFFFF;
                            return;
                        }
                        if (pHeader->ucType == 0xFF)
                            break;
                        uiOffset += pHeader->uiSize;
                        ++pHeader;
                    }
                }
            }
            arpData = 0;
            auiCount = 0;
        }
    };
}

BSContainer::ForEachResult BGSMod::Container::ForEachPropertyMod(const SaveModFunctor& arFunctor) const
{
    const void* pData;
    uint32_t uiModCount;
    GetChunk(1, pData, uiModCount);
    const Property::Mod* pMods = static_cast<const Property::Mod*>(pData);
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; eResult == BSContainer::kContinue && i < uiModCount; ++i)
        eResult = arFunctor(pMods[i]);
    return eResult;
}
}   // namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_a328e4c7

// @f4 0x14004d610  shared/formcomponents/BGSMod_Container.h:269
namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_bb92ab3f {
// Shared/FormComponents/BGSMod_Container.cpp

namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 1
    };
}

// a growable byte buffer
template <unsigned int NUM_DESCRIPTORS, class Allocator>
class BSTDataBuffer : public Allocator
{
public:
    unsigned char* m_pvBuffer;  // 0x00
    unsigned int   m_uiLength;  // 0x08
};

// walks the property mods of a mod container
class BGSModPropertyModReader
{
public:
    struct Entry
    {
        union
        {
            void*         pForm;    // 0x00
            struct
            {
                unsigned int  uiFormLo;   // 0x00
                unsigned int  uiFormHi;   // 0x04
            };
        };
        unsigned int  uiFlags;  // 0x08
        unsigned int  uiValue;  // 0x0c

        bool IsEmpty() const
        {
            return (uiFlags & 0xE000) == 0 && uiFormLo >= 0xFFFFFFFF && uiFormHi >= 0xFFFFFFFF;
        }
    };

    void Skip()
    {
        m_pEntry += 1;
    }

    Entry* m_pEntry;
};

// copies the next used property mod out of the reader
struct BGSModPropertyModCopyFunctor
{
    void operator()(BGSModPropertyModReader::Entry& arEntry) const
    {
        while (m_pReader->m_pEntry->IsEmpty())
            m_pReader->m_pEntry += 1;

        arEntry = *m_pReader->m_pEntry;
        m_pReader->Skip();
    }

    BGSModPropertyModReader* m_pReader;
};

namespace BGSMod
{
    class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator>
    {
    public:
        // four bytes at the end of the buffer: the size of a block and its type
        struct Descriptor
        {
            unsigned int uiSize : 24;
            unsigned int uiType : 8;
        };

        // the descriptor of the property mod block: the number of mods
        struct PropertyModDescriptor
        {
            unsigned int uiUnknown : 4;
            unsigned int uiCount : 20;
            unsigned int uiType : 8;
        };

        template <class Functor>
        BSContainer::ForEachResult ForEachPropertyMod(const Functor& arFunctor) const;
    };

    template <class Functor>
    // src: PC_PDB_2019 0x14004d610
    BSContainer::ForEachResult Container::ForEachPropertyMod(const Functor& arFunctor) const
    {
        BGSModPropertyModReader::Entry* pMods = 0;
        unsigned int uiCount = 0;
        bool bFound = false;
        Descriptor* pDescriptor;
        if (m_pvBuffer != 0)
            pDescriptor = (Descriptor*)(m_pvBuffer + m_uiLength);
        else
            pDescriptor = 0;
        if (pDescriptor != 0)
        {
            unsigned int uiOffset = 0;
            for (unsigned int uiIndex = 0; uiIndex < 2; ++uiIndex, ++pDescriptor)
            {
                if (pDescriptor->uiType == 1)
                {
                    pMods = (BGSModPropertyModReader::Entry*)(m_pvBuffer + uiOffset);
                    uiCount = ((PropertyModDescriptor*)pDescriptor)->uiCount;
                    bFound = true;
                    break;
                }
                if (pDescriptor->uiType == 0xFF)
                    break;

                uiOffset += pDescriptor->uiSize;
            }
        }

        if (!bFound)
        {
            pMods = 0;
            uiCount = 0;
        }

        unsigned int uiIndex = 0;
        bool bDone = false;
        while (!bDone)
        {
            if (uiIndex >= uiCount)
            {
                bDone = true;
                break;
            }

            const unsigned int uiElement = uiIndex;
            arFunctor(pMods[uiElement]);
            ++uiIndex;
        }

        return BSContainer::kContinue;
    }

    template BSContainer::ForEachResult Container::ForEachPropertyMod<BGSModPropertyModCopyFunctor>(const BGSModPropertyModCopyFunctor&) const;
}
}   // namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_bb92ab3f

// @f4 0x14004d750  shared/formcomponents/TESForm.h:1165
class TESFile;


namespace BGSMod {
namespace Attachment {
class Mod : public TESForm {
};
}
}

union TESForm_InitItemTT_BGSMod_Slot {
    uint32_t formId;
    BGSMod::Attachment::Mod* mod;
};

TESForm* TESForm_GetFormByNumericID(uint32_t formId);

// Resolves a stored form id into a mod form, remapping the id through the owning file's compile index first.
bool TESForm_InitItemTT_BGSMod(TESForm_InitItemTT_BGSMod_Slot* slot, uint32_t* resolvedId, TESForm* owner)
{
    uint32_t formId = slot->formId;
    *resolvedId = formId;
    if (formId && owner) {
        TESForm::AddCompileIndex(*resolvedId, owner->GetFile(-1));
        BGSMod::Attachment::Mod* mod = dynamic_cast<BGSMod::Attachment::Mod*>(TESForm_GetFormByNumericID(*resolvedId));
        slot->mod = mod;
        return mod ? true : false;
    }
    return true;
}

// @f4 0x14004d7e0  bscore/bstarrayalg.h:409
namespace ns_RemoveFirstEqual_BGSMod_Container {
struct Resource;
struct ArrayAllocator;

void BSTArrayBase_MoveItems(uint32_t* count, Resource** entries, uint32_t destination,
                   uint32_t source, uint32_t length, uint32_t entrySize);

struct ResourceArray
{
    ArrayAllocator* allocator;
    Resource** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    int32_t Find(Resource* const& resource) const
    {
        int32_t found = -1;
        uint32_t index = 0;
        if (count)
        {
            size_t offset = 0;
            do
            {
                if (found != -1)
                    break;
                const char* bytes = reinterpret_cast<const char*>(entries);
                if (*reinterpret_cast<Resource* const*>(bytes + offset) == resource)
                    found = index;
                ++index;
                offset += sizeof(*entries);
            } while (index < count);
        }
        return found;
    }

    void Erase(uint32_t index)
    {
        if (count == 1)
        {
            if (entries)
                count = 0;
        }
        else
        {
            BSTArrayBase_MoveItems(&count, entries, index, index + 1, count - index - 1, sizeof(*entries));
            --count;
        }
    }

    bool RemoveFirstEqual_BGSMod_Container(Resource* const& resource);
};

bool ResourceArray::RemoveFirstEqual_BGSMod_Container(Resource* const& arValue)
{
    const int32_t found = Find(arValue);
    if (found != -1)
        Erase(found);
    return found != -1;
}
}   // namespace ns_RemoveFirstEqual_BGSMod_Container

// @f4 0x14004d890  bscore/bstarrayalg.h:417
namespace ns_RemoveFirstEqual_BGSKeyword_BSScrapArrayAllocator_BGSKeyword_BGSMod_Container {
// Ordered erase: finds the first element equal to the value, then shifts the
// rest down by one and shrinks the array.
// src: reasoned name (ordered erase by value)

struct PointerList {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

bool RemoveFirstEqual_BGSKeyword_BSScrapArrayAllocator_BGSKeyword_BGSMod_Container(PointerList* arArray, void** arValue)
{
    uint32_t count = arArray->base.size;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue)
            index = i;
    }

    if (index != ~0u) {
        if (arArray->base.size == 1) {
            if (arArray->allocator.data != 0)
                arArray->base.size = 0;
        } else {
            arArray->base.MoveItems(arArray->allocator.data, index, index + 1,
                                 arArray->base.size - index - 1, sizeof(void*));
            --arArray->base.size;
        }
    }

    return index != ~0u;
}
}   // namespace ns_RemoveFirstEqual_BGSKeyword_BSScrapArrayAllocator_BGSKeyword_BGSMod_Container

// @f4 0x14004d960  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_unsigned_int_ctor_BGSMod_Container {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_unsigned_int_ctor_BGSMod_Container(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 4);
    return storage;
}
}   // namespace ns_BSScrapArray_unsigned_int_ctor_BGSMod_Container
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14004d9d0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSTTuple_BGSKeyword_unsigned_int_ctor_BGSMod_Container {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BSTTuple_BGSKeyword_unsigned_int_ctor_BGSMod_Container();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BSTTuple_BGSKeyword_unsigned_int_ctor_BGSMod_Container()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BSTTuple_BGSKeyword_unsigned_int_ctor_BGSMod_Container

// @f4 0x14004da00  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BGSMod_Attachment_Instance_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BGSMod_Attachment_Instance_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BGSMod_Attachment_Instance_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BGSMod_Attachment_Instance_ctor

// @f4 0x14004da30  bscore/BSTArray.inl:56
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BGSMod_Container {
// The scrap heap a scratch array takes its blocks from.
class ScrapHeap;

void* BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t count, uint32_t itemSize);

// An array of 32-bit items taken from a scrap heap.
class UintScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

// Builds an empty array with room for count items and returns it.
UintScrapBSTArray* BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BGSMod_Container(UintScrapBSTArray* array, uint32_t aiReserveSize)
{
    array->heap = nullptr;
    array->data = nullptr;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    BSTArrayBase_InitialReserve(array, &functor, aiReserveSize, sizeof(uint32_t));
    return array;
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BGSMod_Container

// @f4 0x14004daa0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_ctor_BGSMod_Container {
struct ScrapArrayAllocator
{
    void* heap;
    void* entries;
    uint32_t capacity;
};


ArrayCount* BSTArrayBase_ctor(ArrayCount* size);

struct ScrapArray
{
    ScrapArrayAllocator allocator;
    ArrayCount size;

    ScrapArray* BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_ctor_BGSMod_Container();
};

ScrapArray* ScrapArray::BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_ctor_BGSMod_Container()
{
    allocator.heap = 0;
    allocator.entries = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&size);
    return this;
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_ctor_BGSMod_Container

// @f4 0x14004dad0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSMod_Attachment_Instance_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_BGSMod_Attachment_Instance_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_BGSMod_Attachment_Instance_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_BGSMod_Attachment_Instance_BSScrapArrayAllocator_ctor

// @f4 0x14004db00  bsmain/bsdatabuffer.h:97
namespace ns_BSTDataBuffer_2_BSDataBufferHeapAllocator_ctor {
extern "C" void BSTDataBuffer_2_BSDataBufferHeapAllocator_AllocateBuffer(void*);
struct S { uint64_t f00; uint32_t f08; };
S* BSTDataBuffer_2_BSDataBufferHeapAllocator_ctor(S* self)
{
    self->f00 = 0;
    self->f08 = 0;
    BSTDataBuffer_2_BSDataBufferHeapAllocator_AllocateBuffer(self);
    return self;
}
}   // namespace ns_BSTDataBuffer_2_BSDataBufferHeapAllocator_ctor

// @f4 0x14004db20  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_Instance {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_Instance(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_Instance

// @f4 0x14004db80  bsmain/Setting.h:998
extern "C" {
    extern void* SettingT_GameSettingCollection_vftable[];
    extern __declspec(thread) uint32_t etMemContextS;
    extern void __fastcall SettingT_GameSettingCollection_InitCollection();
}

struct Coll {
    virtual void v0() = 0;
    virtual void __fastcall Register(void* setting) = 0;
};

extern "C" Coll* SettingT_GameSettingCollection_pCollection;

struct Setting {
    void* vtbl;
    uint32_t name;
    uint32_t pad0c;
    void* defVal;

    // src: reasoned name
    Setting(void* a2, uint32_t a3);
};

Setting::Setting(void* a2, uint32_t a3)
    : defVal(a2), name(a3), vtbl(SettingT_GameSettingCollection_vftable)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(this);
    etMemContextS = saved;
}

// @f4 0x14004dca0  shared/tesforms/objects/BGSMod_Property.h:158
namespace ns_BGSMod_Property_Mod_ctor {
struct Mod
{
    char pad00[8];
    uint32_t index : 11;    // 0x08
    uint32_t extra : 5;
    uint32_t high : 16;
    uint16_t word0c;        // 0x0c
};

void BGSMod_Property_Mod_ClearData(Mod* self);

Mod* BGSMod_Property_Mod_ctor(Mod* self, uint32_t auiTarget)
{
    self->index = auiTarget;
    self->extra = 0;
    self->word0c = 0;
    BGSMod_Property_Mod_ClearData(self);
    return self;
}
}   // namespace ns_BGSMod_Property_Mod_ctor

// @f4 0x14004dd10
namespace ns_BSScrapArray_BSTTuple_BGSKeyword_unsigned_int_dtor_BGSMod_Container {
struct BSTTupleBGSKeywordUint;  // BSTTuple<BGSKeyword*,uint>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSKeywordUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSTTuple_BGSKeyword_unsigned_int_dtor_BGSMod_Container();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleBGSKeywordUintArrayScrap::BSScrapArray_BSTTuple_BGSKeyword_unsigned_int_dtor_BGSMod_Container()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSTTuple_BGSKeyword_unsigned_int_dtor_BGSMod_Container

// @f4 0x14004dd40
namespace ns_BSScrapArray_BGSMod_Attachment_Instance_dtor {
struct BGSMod_Attachment_Instance;  // BGSMod::Attachment::Instance
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BGSMod::Attachment::Instance, BSScrapArrayAllocator>
struct BGSMod_Attachment_InstanceArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BGSMod_Attachment_Instance_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSMod_Attachment_InstanceArrayScrap::BSScrapArray_BGSMod_Attachment_Instance_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BGSMod_Attachment_Instance_dtor

// @f4 0x14004dd70  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_dtor_BGSMod_Container {
extern "C" void BSScrapArrayAllocator_Deallocate(void*);
extern "C" void BSTArrayBase_dtor(void*);
struct S { char pad00[8]; void* field08; char pad10[8]; uint32_t field18; };
void BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_dtor_BGSMod_Container(S* self)
{
    if (self->field08) {
        BSScrapArrayAllocator_Deallocate(self);
        self->field18 = 0;
    }
    return BSTArrayBase_dtor(&self->field18);
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_dtor_BGSMod_Container

// @f4 0x14004dda0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSMod_Attachment_Instance_BSScrapArrayAllocator_dtor {
extern "C" void BSScrapArrayAllocator_Deallocate(void*);
extern "C" void BSTArrayBase_dtor(void*);
struct S { char pad00[8]; void* field08; char pad10[8]; uint32_t field18; };
void BSTArray_BGSMod_Attachment_Instance_BSScrapArrayAllocator_dtor(S* self)
{
    if (self->field08) {
        BSScrapArrayAllocator_Deallocate(self);
        self->field18 = 0;
    }
    return BSTArrayBase_dtor(&self->field18);
}
}   // namespace ns_BSTArray_BGSMod_Attachment_Instance_BSScrapArrayAllocator_dtor

// @f4 0x14004dde0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_Instance {
typedef uint64_t ArenaSlot[2];

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor_Instance(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_dtor_Instance

// @f4 0x14004dfe0  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSMod_Attachment_Mod_operator_call {
namespace BGSMod { namespace Attachment { class Mod : public TESForm { public: virtual void g() {} }; } }
extern void* TESForm_GetFormByNumericID(uint32_t);
BGSMod::Attachment::Mod* TESForm_DefaultFormIDResolver_BGSMod_Attachment_Mod_operator_call(void* a, uint32_t* auiID)
{
    TESForm* obj = (TESForm*)TESForm_GetFormByNumericID(*auiID);
    return dynamic_cast<BGSMod::Attachment::Mod*>(obj);
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSMod_Attachment_Mod_operator_call

// @f4 0x14004e010  bscore/BSTArray.inl:584
struct Outer { char pad[8]; void* data; uint32_t count; uint32_t f14; BSTArrayBase array; };
uint32_t BSTArray_unsigned_int_BSScrapArrayAllocator_Add(Outer* self, uint32_t* value)
{
    uint32_t count = self->count;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> f((BSScrapArrayAllocator*)self);
    uint32_t idx = self->array.AddUninitialized(f, count, 4);
    if (idx != 0xFFFFFFFFu) {
        uint32_t* slot = &((uint32_t*)self->data)[idx];
        if (slot) *slot = *value;
    }
    return idx;
}

// @f4 0x14004e070  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_Add_BGSMod_Container {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_BGSKeyword_BSScrapArrayAllocator_Add_BGSMod_Container(ScrapArray* array, void** aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_Add_BGSMod_Container

// @f4 0x14004e0d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_Add_BGSMod_Container {
// The same machine code as BSTArray<BSTTuple<BGSKeyword*,uint>,BSScrapArrayAllocator>::Add(BSTTuple<BGSKeyword*,uint>&) (0x14015f120); the declarations below are named after that copy's types.

// BSTTuple<BGSKeyword*,uint>
struct BSTTupleBGSKeywordUint {
    BSTTupleBGSKeywordUint(const BSTTupleBGSKeywordUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};
class ScrapHeap;

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSKeywordUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_Add(const BSTTupleBGSKeywordUint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleBGSKeywordUintArrayScrap::BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_Add(const BSTTupleBGSKeywordUint& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSKeywordUint));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleBGSKeywordUint*>(data)[index]) BSTTupleBGSKeywordUint(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_Add_BGSMod_Container

// @f4 0x14004e140  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSMod_Attachment_Instance_BSScrapArrayAllocator_Add {
// BGSMod::Attachment::Instance
struct Instance {
    uint64_t pMod;
    uint64_t value1;
};
class ScrapHeap;

// BSTArray<BGSMod::Attachment::Instance, BSScrapArrayAllocator>
struct BGSMod_Attachment_InstanceArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const Instance& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BGSMod_Attachment_InstanceArrayScrap::Add(const Instance& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Instance));
    if (index != (uint32_t)-1) {
        new (&static_cast<Instance*>(data)[index]) Instance(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BGSMod_Attachment_Instance_BSScrapArrayAllocator_Add

// @f4 0x14004e1b0  bscore/BSTObjectArena.h:176
extern "C" void* BSTObjectArena_Reserve_Instance(void*);
struct S { char pad[0x38]; uint32_t field38; };
uint32_t BSTObjectArena_Add_Instance(S* self, uint64_t* value)
{
    uint64_t* p = (uint64_t*)BSTObjectArena_Reserve_Instance(self);
    if (p) { p[0] = value[0]; p[1] = value[1]; }
    return self->field38 - 1;
}

// @f4 0x14004e1f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_AddUninitialized {
class ScrapHeap;

// BSTArray<uint, BSScrapArrayAllocator>
struct UintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UintArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(uint) */);
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_AddUninitialized

// @f4 0x14004e230  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSMod_Container {
struct BSTTupleBGSKeywordUint;  // BSTTuple<BGSKeyword*,uint>
class ScrapHeap;

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSKeywordUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBGSKeywordUintArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BGSKeyword*,uint>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSMod_Container

// @f4 0x14004e270  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSMod_Attachment {
struct BGSMod_Attachment_Instance;  // BGSMod::Attachment::Instance
class ScrapHeap;

// BSTArray<BGSMod::Attachment::Instance, BSScrapArrayAllocator>
struct BGSMod_Attachment_InstanceArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSMod_Attachment_InstanceArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSMod::Attachment::Instance) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSMod_Attachment

// @f4 0x14004e320  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_Instance {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_Begin_Instance();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_Begin_Instance() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_Begin_Instance

// @f4 0x14004e390  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_Clear_BGSMod_Container {
extern "C" void BSScrapArrayAllocator_Deallocate(void*);
struct S { char pad[8]; void* field08; char pad10[8]; uint32_t field18; };
void BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_Clear_BGSMod_Container(S* self, uint8_t abFreeMemory)
{
    if (self->field08) {
        if (abFreeMemory)
            BSScrapArrayAllocator_Deallocate(self);
        self->field18 = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_Clear_BGSMod_Container

// @f4 0x14004e3c0  bscore/BSTArray.inl:1188
extern "C" void BSScrapArrayAllocator_Deallocate(void* a);

void BSTArray_BGSMod_Attachment_Instance_BSScrapArrayAllocator_Clear(char* self, bool b)
{
    if (*(void**)(self + 8)) {
        if (b)
            BSScrapArrayAllocator_Deallocate(self);
        *(uint32_t*)(self + 0x18) = 0;
    }
}

// @f4 0x14004e3f0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_Instance {
typedef uint64_t ArenaSlot[2];

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_Instance(ObjectArena* arena, bool abFreeMemory)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, abFreeMemory);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, abFreeMemory);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (abFreeMemory) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace ns_BSTObjectArena_Clear_Instance

// @f4 0x14004e540  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_Instance {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)
class ScrapHeap;
class BSTObjectArenaScrapAlloc {
public:
    // BSTObjectArenaScrapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTObjectArenaScrapAlloc_Deallocate(void* block);

    ScrapHeap* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// A stand-in for BGSMod::Attachment::Instance (16 bytes, read from the page size).  src: reasoned
struct BGSMod_Attachment_InstanceItem {
    uint8_t bytes[0x10];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BGSMod_Attachment_InstanceItem, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool abFreeMemory)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<BGSMod_Attachment_InstanceItem*>(link)) {
        Page* next = *link;
        if (page == last) {
            tail = &head;
            back = 0;
            front = 0;
            last = 0;
        } else {
            front = next->items;
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(page);
            head = next;
        } else {
            *link = freePages;
            freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace ns_BSTObjectArena_ClearFront_Instance

// @f4 0x14004e630  bsmain/bsdatabuffer.h:267
namespace ns_BSTDataBuffer_2_BSDataBufferHeapAllocator_FreeBuffer {
struct Object
{
    void* allocation;
    uint32_t size;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* counter);

void BSTDataBuffer_2_BSDataBufferHeapAllocator_FreeBuffer(Object* object)
{
    void* allocation = object->allocation;
    if (allocation != NULL)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(allocation, false);
    }
    object->allocation = NULL;
    object->size = 0;
}
}   // namespace ns_BSTDataBuffer_2_BSDataBufferHeapAllocator_FreeBuffer

// @f4 0x14004e6a0  shared/formcomponents/BGSMod_Container.h:190
namespace ns_BGSMod_Container_GetData {
// addr: 0x14004e6a0
// src: PC_PDB_2019 0x14004e6a0
// src: public symbol name BGSMod::Container::GetData, PC_PDB_2019 0x14004e6a0

struct SectionHeader
{
    uint8_t bytes[4];

    uint32_t Word() const { return *(const uint32_t*)this; }
    uint32_t Size() const { return Word() & 0xFFFFFF; }
    uint32_t Count() const { return (Word() >> 4) & 0xFFFFF; }
    uint8_t Type() const { return bytes[3]; }
};

struct Data
{
    void* AttachmentA;              // 0x00
    void* PropertyModA;             // 0x08
    uint32_t uiAttachmentCount;     // 0x10
    uint32_t uiPropertyModCount;    // 0x14
};

struct Container
{
    uint8_t* pBuffer;                 // 0x00
    uint32_t uiSize;        // 0x08

    void* FindSection(uint8_t type, uint32_t& count) const
    {
        void* result;
        uint8_t* base = pBuffer;
        if (base)
        {
            const SectionHeader* hdr = (const SectionHeader*)(base + uiSize);
            if (hdr)
            {
                uint32_t offset = 0;
                for (uint32_t i = 0; i < 2; ++i, ++hdr)
                {
                    uint8_t t = hdr->Type();
                    if (t == type)
                    {
                        result = base + offset;
                        count = hdr->Count();
                        goto done;
                    }
                    if (t == 0xFF)
                        break;
                    offset += hdr->Size();
                }
            }
        }
        result = 0;
        count = 0;
    done:
        return result;
    }

    Data& BGSMod_Container_GetData(Data& arDest) const;
};

Data& Container::BGSMod_Container_GetData(Data& arDest) const
{
    arDest.AttachmentA = FindSection(0, arDest.uiAttachmentCount);
    arDest.PropertyModA = FindSection(1, arDest.uiPropertyModCount);
    return arDest;
}
}   // namespace ns_BGSMod_Container_GetData

// @f4 0x14004e770  shared/tesforms/objects/BGSMod_Object.h:258
uint64_t BGSMod_Container_GetData(uint64_t);

uint64_t BGSMod_Attachment_Mod_GetData(uint64_t self, uint64_t arDest)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0xc6);
    *reinterpret_cast<uint8_t*>(arDest + 0x1b) = (static_cast<uint8_t>(static_cast<uint32_t>(value1)) & 1);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>((self + 0x88) + 0x3e);
    *reinterpret_cast<uint8_t*>(arDest + 0x1c) = ((static_cast<uint8_t>(static_cast<uint32_t>(value3)) >> 1) & 1);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>((self + 0x88) + 0x3a);
    *reinterpret_cast<uint8_t*>(arDest + 0x18) = static_cast<uint8_t>(static_cast<uint32_t>(value5));
    const uint8_t value7 = *reinterpret_cast<const uint8_t*>((self + 0x88) + 0x3b);
    *reinterpret_cast<uint8_t*>(arDest + 0x19) = static_cast<uint8_t>(static_cast<uint32_t>(value7));
    const uint8_t value9 = *reinterpret_cast<const uint8_t*>((self + 0x88) + 0x3c);
    *reinterpret_cast<uint8_t*>(arDest + 0x1a) = static_cast<uint8_t>(static_cast<uint32_t>(value9));
    BGSMod_Container_GetData((self + 0x88));
    return arDest;
}

// @f4 0x14004e7f0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BGSMod_Attachment_Instance_BSScrapArrayAllocator_MoveItems {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_BGSMod_Attachment_Instance_BSScrapArrayAllocator_MoveItems(char* apThis, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	pArray->kBase.MoveItems(pArray->kAlloc.data, aiDestIndex, aiSrcIndex, aiCount, 0x10);
}
}   // namespace ns_BSTArray_BGSMod_Attachment_Instance_BSScrapArrayAllocator_MoveItems

// @f4 0x14004e8d0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_BGSMod_Attachment_Instance_BSScrapArrayAllocator_Remove {
struct ArrayStorage
{
    void* allocator;
    void* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t size;
};

void BSTArrayBase_MoveItems(uint32_t* size, void* entries, uint32_t destination,
                   uint32_t source, uint32_t count, uint32_t entrySize);

void BSTArray_BGSMod_Attachment_Instance_BSScrapArrayAllocator_Remove(ArrayStorage* array, uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == array->size)
    {
        if (array->entries)
            array->size = 0;
    }
    else
    {
        BSTArrayBase_MoveItems(&array->size, array->entries, aiIndex, aiIndex + aiHowMany,
                      array->size - aiIndex - aiHowMany, 16);
        array->size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_BGSMod_Attachment_Instance_BSScrapArrayAllocator_Remove

// @f4 0x14004e940  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_Instance {
struct QueueRecord
{
    uint64_t firstWord;
    uint64_t secondWord;
};

struct QueueNode
{
    QueueRecord records[32];
    QueueNode* next;
};

struct NodeQueue
{
    void* allocator;
    QueueNode* front;
    QueueNode** tailLink;
    QueueNode* last;
    QueueNode* freeList;
    QueueRecord* writePosition;
    QueueRecord* readPosition;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue);

void BSTObjectArena_RemoveHeadPage_Instance(NodeQueue* queue, bool abFreeMemory)
{
    QueueNode*& front = queue->front;
    const unsigned shouldRelease = abFreeMemory;
    QueueNode* node = front;
    QueueNode* next = node->next;
    if (node == queue->last)
    {
        queue->tailLink = &front;
        queue->writePosition = 0;
        queue->readPosition = 0;
        queue->last = 0;
    }
    else
    {
        queue->readPosition = reinterpret_cast<QueueRecord*>(next);
    }

    if (static_cast<uint8_t>(shouldRelease))
    {
        BSTObjectArenaScrapAlloc_Deallocate(queue);
        front = next;
    }
    else
    {
        node->next = queue->freeList;
        QueueNode* recycled = front;
        front = next;
        queue->freeList = recycled;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_Instance

// @f4 0x14004e9c0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_Instance {
struct Pool;

extern "C" void* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, unsigned int size);

struct Block
{
    unsigned char data[0x200];
    Block* next;
};

struct Pool
{
    unsigned char header[0x10];
    Block** tail;
    Block* current;
    Block* recycled;
    unsigned char* cursor;
    Block* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc(Pool* pool)
{
    Block* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x200)
    {
        Block* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block*)BSTObjectArenaScrapAlloc_Allocate(pool, 0x208);
        }
        if (fresh != 0)
        {
            Block** link = &fresh->next;
            *link = 0;
            Block** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x10;
    return result;
}
}   // namespace ns_BSTObjectArena_Reserve_Instance

// @f4 0x14004ea50  bsmain/bsdatabuffer.h:128
extern "C" void BSTDataBuffer_2_BSDataBufferHeapAllocator_AllocateBuffer(void* a);

bool BSTDataBuffer_2_BSDataBufferHeapAllocator_SetSize(uint32_t* self)
{
    bool empty = (*(uint32_t*)((char*)self + 8) == 0);
    if (empty)
        BSTDataBuffer_2_BSDataBufferHeapAllocator_AllocateBuffer(self);
    return empty;
}

// @f4 0x14004eaa0  bsmain/bsdatabuffer.h:369
namespace ns_BSTDataBuffer_2_BSDataBufferHeapAllocator_AllocateBlock {

template <unsigned int BlockCount, class Allocator>
class BSTDataBuffer {
    struct Block {
        unsigned int size : 24;
        unsigned int id : 8;
    };

    enum { unused = 0xff };

    char* pBuffer;
    unsigned int uiSize;

    Block* Blocks() const
    {
        return pBuffer ? reinterpret_cast<Block*>(pBuffer + uiSize) : 0;
    }

    Block* FindBlock(unsigned char id, unsigned int& offset) const
    {
        Block* block = Blocks();
        if (block) {
            unsigned int size = 0;
            for (unsigned int i = 0; i < BlockCount; ++i, ++block) {
                if (block->id == id) {
                    offset = size;
                    return block;
                }
                if (block->id == unused)
                    break;
                size += block->size;
            }
        }
        offset = 0;
        return 0;
    }

    char* _AllocateBlock(unsigned char aucID, unsigned int auiSize);
};

// src: PC_PDB_2019 0x14004eaa0
template <>
char* BSTDataBuffer<2, BSDataBufferHeapAllocator>::_AllocateBlock(unsigned char aucID, unsigned int auiSize)
{
    unsigned int offset;
    // The existing-ID lookup does not prevent allocation in the release build.
    FindBlock(aucID, offset);
    Block* block = FindBlock(unused, offset);
    char* result = 0;
    if (block) {
        result = pBuffer + offset;
        if (result + auiSize <= reinterpret_cast<char*>(Blocks())) {
            block->size = auiSize;
            block->id = aucID;
        } else {
            result = 0;
        }
    }
    return result;
}
}   // namespace ns_BSTDataBuffer_2_BSDataBufferHeapAllocator_AllocateBlock

// @f4 0x14004eb70  bsmain/bsdatabuffer.h:306
namespace ns_BSTDataBuffer_2_BSDataBufferHeapAllocator_AllocateBuffer {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);

struct Buffer
{
    uint32_t* data;
    uint32_t count;
};

void BSTDataBuffer_2_BSDataBufferHeapAllocator_AllocateBuffer(Buffer* buffer, uint32_t auiSize)
{
    if (auiSize == 0)
        return;

    buffer->count = auiSize;

    uint32_t size = auiSize + 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    uint32_t* data = (uint32_t*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, 0);
    buffer->data = data;

    uint32_t* end;
    if (data)
        end = (uint32_t*)((uint8_t*)data + buffer->count);
    else
        end = 0;

    if (end)
        *end = 0xff000000;

    uint32_t* tail = end + 1;
    if (tail)
        *tail = 0xff000000;
}
}   // namespace ns_BSTDataBuffer_2_BSDataBufferHeapAllocator_AllocateBuffer

// @f4 0x1429a2800  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSMod_Container();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSMod_Container()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSMod_Container);
}

// @f4 0x1429a2810  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSMod_Container();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSMod_Container()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSMod_Container);
}

// @f4 0x1429a2820  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSMod_Container();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSMod_Container()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSMod_Container);
}

// @f4 0x1429a2830  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSMod_Container[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSMod_Container()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSMod_Container, 0);
}

// @f4 0x1429a2840  shared/formcomponents/BGSMod_Container.cpp:37
namespace ns_init_iLootJoyEpicCollectionLevelsAllowedBelow {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char iLootJoyEpicCollectionLevelsAllowedBelow[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_iLootJoyEpicCollectionLevelsAllowedBelow();
int atexit_atonexit(void (*callback)());

// src: string iLootJoyEpicCollectionLevelsAllowedBelow; registers the game setting and its exit handler.
int RegisterILootJoyEpicCollectionLevelsAllowedBelow() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(iLootJoyEpicCollectionLevelsAllowedBelow);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_iLootJoyEpicCollectionLevelsAllowedBelow);
}
}   // namespace ns_init_iLootJoyEpicCollectionLevelsAllowedBelow

// @f4 0x142b527c0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSMod_Container()
{
}

// @f4 0x142b527d0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSMod_Container()
{
}

// @f4 0x142b527e0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSMod_Container()
{
}

// @f4 0x142b527f0
namespace ns_atexit_iLootJoyEpicCollectionLevelsAllowedBelow {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "iLootJoyEpicCollectionLevelsAllowedBelow".
extern SettingT<GameSettingCollection> iLootJoyEpicCollectionLevelsAllowedBelow;

// Exit-time destructor of the game setting "iLootJoyEpicCollectionLevelsAllowedBelow".  src: STRING "iLootJoyEpicCollectionLevelsAllowedBelow" (the setting's key)
void DestroyGameSetting_iLootJoyEpicCollectionLevelsAllowedBelow()
{
    iLootJoyEpicCollectionLevelsAllowedBelow.~SettingT();
}
}   // namespace ns_atexit_iLootJoyEpicCollectionLevelsAllowedBelow
