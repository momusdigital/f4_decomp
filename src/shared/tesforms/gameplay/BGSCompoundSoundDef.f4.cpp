// Functions of shared/tesforms/gameplay/BGSCompoundSoundDef in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <utility>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include <new>
#include <stdlib.h>
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSISoundOutputModel.h"
#include "shared/BSISoundCategory.h"
#include "types/BGSSoundDescriptorForm.h"

// @f4 0x1402ce060  shared/tesforms/gameplay/BGSCompoundSoundDef.cpp:202
namespace ns_BGSCompoundSoundDef_InitItem {
// Resolves the form IDs a compound sound definition was loaded with into the sound descriptor forms they name.


// src: PC_PDB_2019

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy;

// One slot of a scatter table; `next` is null while the slot is free.  src: PC_PDB_2019
template <class Key, class Value, class KeyValuePolicy>
struct BSTScatterTableEntry {
    Key key;
    BSTScatterTableEntry* next;
};

// src: PC_PDB_2019

// src: PC_PDB_2019
template <class Key, class Value, class KeyValuePolicy, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, KeyValuePolicy> Entry;
};

// The marker that ends every chain of a scatter table.
extern const uint64_t BSTScatterTableKernel_deadbeef_BGSSoundDescriptorForm_BSTSetKeyValuePolicy;

// Walks the used slots of a scatter table.
template <class Entry>
struct BSTScatterTableIterator {
    BSTScatterTableIterator(Entry* entries, uint32_t capacity) : current(0), end(0)
    {
        if (entries) {
            current = entries;
            end = entries + capacity;
            while (OnFreeSlot()) {
                ++current;
            }
        }
    }

    bool OnFreeSlot() const { return current < end && !current->next; }

    BSTScatterTableIterator& operator++()
    {
        do {
            ++current;
        } while (current < end && !current->next);
        return *this;
    }

    bool operator!=(const Entry* other) const { return current != other; }
    Entry* operator->() const { return current; }

    Entry* current;
    Entry* end;
};

// The storage shared by the engine's hash tables.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::Entry Entry;
    typedef BSTScatterTableIterator<Entry> Iterator;

    Iterator begin() const { return Iterator(entries, capacity); }
    Entry* end() const
    {
        if (entries) {
            return entries + capacity;
        }
        return 0;
    }

    void Swap(BSTScatterTableBase& other)
    {
        std::swap(capacity, other.capacity);
        std::swap(free, other.free);
        std::swap(lastFree, other.lastFree);
        std::swap(sentinel, other.sentinel);
        std::swap(entries, other.entries);    }

protected:
    BSTScatterTableBase() : capacity(0), free(0), lastFree(0), sentinel(&BSTScatterTableKernel_deadbeef_BGSSoundDescriptorForm_BSTSetKeyValuePolicy), entries(0) {}
    ~BSTScatterTableBase();

public:
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    const void* sentinel;
    uint64_t allocator;
    Entry* entries;
};

// A hash set.  src: PC_PDB_2019
template <class T>
class BSTSet
    : public BSTScatterTableBase<BSTScatterTableTraits<T, T, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<T>,
                                                       BSTScatterTableHeapAllocator<BSTScatterTableEntry<T, T, BSTSetKeyValuePolicy> >, 8> > {
};

typedef BSTSet<BGSSoundDescriptorForm*> SoundDescriptorSet;

// src: PC_PDB_2019
class BGSSoundDescriptor {
public:
    virtual ~BGSSoundDescriptor();
    virtual void InitItem(TESForm* form);

    uint64_t pCategory;
    uint64_t unk10;
    uint64_t unk18;
};

// src: PC_PDB_2019
class BGSCompoundSoundDef : public BGSSoundDescriptor {
public:
    virtual void InitItem(TESForm* form);

    SoundDescriptorSet descriptors;
};

enum ForEachResult {
    kStop = 0,
    kContinue = 1
};

// Collects the descriptor forms named by the loaded form IDs of `form`'s file.  src: reasoned name
struct DescriptorResolver {
    explicit DescriptorResolver(TESForm* form) : form(form) {}

    TESForm* form;
    uint64_t unk08;
    SoundDescriptorSet resolved;
};

ForEachResult ResolveDescriptorFormsFunctor_operator_call(DescriptorResolver* resolver, BGSSoundDescriptorForm* formID);

// src: PC_PDB_2019 0x1402ce060
void BGSCompoundSoundDef::InitItem(TESForm* apOwner)
{
    BGSSoundDescriptor::InitItem(apOwner);
    DescriptorResolver kfunctor(apOwner);
    SoundDescriptorSet::Iterator it = descriptors.begin();
    SoundDescriptorSet::Entry* last = descriptors.end();
    ForEachResult result = kContinue;
    for (; it != last && result == kContinue; ++it) {
        result = ResolveDescriptorFormsFunctor_operator_call(&kfunctor, it->key);
    }
    descriptors.Swap(kfunctor.resolved);
}
}   // namespace ns_BGSCompoundSoundDef_InitItem

// @f4 0x1402ceb60  shared/tesforms/gameplay/BGSCompoundSoundDef.cpp:351
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSCompoundSoundDef_lambda_9a949e21_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name, parameter and the local)
// src: PDB 1.10.155 (class, struct, member, method and layout names of the stand-in types; untouched ranges are gaps named by their offset)

class BGSSoundDescriptorForm;

namespace BSStringPool
{
    class Entry;
}

// the function-local static `empty` of BSFixedString::QEmptyString (src: PDB 1.10.155), read through placeholders: its init guard (public ??_B?1??QEmptyString@BSFixedString@@SAAEBV1@XZ@51),
// its dynamic atexit destructor (the function QEmptyString::`2'::`dynamic atexit destructor for 'empty'; the shared map names this stub under BSShaderDataEmptyPath) and its storage
// (public ?empty@?1??QEmptyString@BSFixedString@@SAAEBV2@XZ@4V2@A)
extern unsigned int BSFixedString_QEmptyString_local_static_guard;      // the init guard
extern "C" void atexit_BSFixedString_QEmptyString_empty();       // the atexit destructor
class BSFixedString;
extern BSFixedString BSFixedString_QEmptyString_empty;     // the storage

// src: PC_PDB_2019 0x141b41d40, 0x141b41fe0; src: PDB 1.10.155 (member, the constructor, the destructor, QString and QEmptyString)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    const char* QString() const;

    static const BSFixedString& QEmptyString()
    {
        if (!(BSFixedString_QEmptyString_local_static_guard & 1))
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            ::new (&BSFixedString_QEmptyString_empty) BSFixedString("");
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        return BSFixedString_QEmptyString_empty;
    }

    BSStringPool::Entry* pData;
};

namespace BSResource
{
    // src: PDB 1.10.155 (struct FileID: the file identifier members and size, 0x8; the assignment)
    struct FileID
    {
        unsigned __int64 QFileAndExt() const
        {
            return static_cast<unsigned __int64>(uiFile) | (static_cast<unsigned __int64>(uiExt) << 32);
        }

        void SetFileAndExt(unsigned __int64 aulFileAndExt)
        {
            uiFile = static_cast<unsigned int>(aulFileAndExt);
            uiExt = static_cast<unsigned int>(aulFileAndExt >> 32);
        }

        const FileID& operator=(const FileID& aRhs)
        {
            uiFile = aRhs.uiFile;
            uiExt = aRhs.uiExt;
            return *this;
        }

        unsigned int uiFile;
        unsigned int uiExt;
    };

    // src: PC_PDB_2019 0x141b6f0e0; src: PDB 1.10.155 (struct ID: the base and dir member and the size, 0xc; the assignment)
    struct ID : public FileID
    {
        ID(const char* apPath);

        const ID& operator=(const ID& aRhs)
        {
            uiDir = aRhs.uiDir;
            SetFileAndExt(aRhs.QFileAndExt());
            return *this;
        }

        unsigned int uiDir;
    };
}

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

namespace BSAudioMonitor
{
    // src: PDB 1.10.155 (class Request: the members and the size, 0x8)
    class Request
    {
    public:
        float fSendLevel;
        unsigned short usMonitorID;
        unsigned char unknown006[2];
    };
}

// src: PC_PDB_2019 0x141b11be0 (Deallocate); src: PDB 1.10.155 (members, Initialize, QAllocSize and QBuffer)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (struct template BSTSmallArrayHeapAllocator: the constructor, QAllocSize, QBuffer and Deallocate)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template BSTArray: the protected allocator base, the array base, the constructors, the destructor,
// Clear, operator[], Add, AddUninitialized and ConstructDefaultItems)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }

    unsigned int Add()
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
            ConstructDefaultItems(uiIndex, 1);
        return uiIndex;
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = Add();
        (*this)[uiIndex] = arItem;
        return uiIndex;
    }

    template <class TDestElement, class TDestAllocator>
    bool CopyTo(BSTArray<TDestElement, TDestAllocator>& arDestArray) const;

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PDB 1.10.155 (class template BSScrapArray: base and constructors)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
};

// src: PDB 1.10.155 (class template BSTSmallArray: the base and the default constructor)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (class BSISoundDescriptor: the nested types, the virtual slots, Resolve and the size, 0x8)
class BSISoundDescriptor
{
public:
    struct ExtraResolutionData
    {
        unsigned int uiTypeID;
        unsigned char unknown004[4];
        void* pPayload;
    };

    struct BSIPlaybackCharacteristics;

    struct Resolution
    {
        Resolution()
            : File(BSFixedString::QEmptyString().QString()), uiSourceID(0), uiAlternateID(0), uiFlags(0), pPlayback(0), pOutput(0),
              pCategory(0)
        {
        }

        Resolution(const Resolution& arOther);

        void CopyTo(Resolution& arkOther) const
        {
            arkOther.File = File;
            arkOther.uiSourceID = uiSourceID;
            arkOther.uiAlternateID = uiAlternateID;
            arkOther.uiFlags = uiFlags;
            arkOther.pPlayback = pPlayback;
            arkOther.pOutput = pOutput;
            arkOther.pCategory = pCategory;
            MonitorsA.CopyTo(arkOther.MonitorsA);
        }

        Resolution& operator=(const Resolution& arOther)
        {
            arOther.CopyTo(*this);
            return *this;
        }

        BSResource::ID File;
        unsigned int uiSourceID;
        unsigned int uiAlternateID;
        unsigned int uiFlags;
        const BSIPlaybackCharacteristics* pPlayback;
        const BSISoundOutputModel* pOutput;
        const BSISoundCategory* pCategory;
        BSTSmallArray<BSAudioMonitor::Request, 3> MonitorsA;
    };

    virtual ~BSISoundDescriptor();
    virtual bool DoResolve(Resolution& arResolution, float afDistance, ExtraResolutionData* apData) const = 0;
    virtual bool DoMultiResolve(BSScrapArray<Resolution>& arResolutionA, ExtraResolutionData* apData) const = 0;
    virtual bool DoAudibilityTest(float afDistance) const = 0;
    virtual bool DoGetMultiResolves() const = 0;

    bool Resolve(Resolution& arResolution, float afDistance, ExtraResolutionData* apData) const
    {
        return DoResolve(arResolution, afDistance, apData);
    }
};

// src: PDB 1.10.155 (bases)
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is BGSCompoundSoundDef::DoMultiResolve.
// src: PDB 1.10.155 (the lambda type and its captures)
class lambda_9a949e21a00a02c892d18425be3d9c13
{
public:
    BSISoundDescriptor::ExtraResolutionData*& apData;
    BSScrapArray<BSISoundDescriptor::Resolution>& arResolutionA;
    bool& bresult;

    BSContainer::ForEachResult operator()(BGSSoundDescriptorForm* apDesc) const;
};

// src: PDB 1.10.155 0x1402ceb60
BSContainer::ForEachResult lambda_9a949e21a00a02c892d18425be3d9c13::operator()(BGSSoundDescriptorForm* apDesc) const
{
    BSISoundDescriptor::Resolution res;
    if (apDesc->Resolve(res, 0.0f, apData))
    {
        arResolutionA[arResolutionA.Add()] = res;
        bresult = true;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSCompoundSoundDef_lambda_9a949e21_operator_call
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
