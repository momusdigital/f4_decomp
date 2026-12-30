// Functions of Scaleform/render/text/Text_DocView in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include "shared/ObjectSlot.h"
#include "shared/RefCounted.h"

// @f4 0x1422815d0  Scaleform/kernel/sf_hash.h:383
namespace ns_Scaleform_HashSetBase_GetAlt_TextFormat {
// src: PC_PDB_2019 0x1422815d0
// Scaleform HashSetBase<HashNode<const TextFormat*, Ptr<FontHandle>>>::GetAlt: looks the text format up (identity
// hash) and returns its node, or null when it is not in the table.

namespace Scaleform
{
namespace Render
{
namespace Text
{
class TextFormat;
class FontHandle;
}
}

template <class C>
class Ptr
{
public:
    C* pObject;
};

// HashSetBase<...TextFormat...>::findIndexCore<const TextFormat*> (not bound to its name in the symbol map)
__int64 Scaleform_HashSetBase_findIndexCore_HashNode_Render_Text_Text_DocView(const void* apSet, const void* apKey, unsigned __int64 auiHashValue);

template <class C>
class IdentityHash
{
public:
    unsigned __int64 operator()(const C& data) const { return (unsigned __int64)data; }
};

template <class T, int SID>
struct AllocatorDH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return (unsigned __int64)HashF()(data);
        }
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    __int64 NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class K>
    C* GetAlt(const K& key);

    template <class K>
    const C* GetAlt(const K& key) const
    {
        const TableType* ptable = pTable;
        if (!ptable)
            return 0;
        __int64 index = Scaleform_HashSetBase_findIndexCore_HashNode_Render_Text_Text_DocView(this, &key, AltHashF()(key) & ptable->SizeMask);
        if (index >= 0)
            return &(ptable + 1)[index].Value;
        return 0;
    }

private:
    const Entry& E(unsigned __int64 index) const { return (pTable + 1)[index]; }

    template <class K>
    __int64 findIndexAlt(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    U* Get(const C& key);

    Container mHash;
};

typedef const Render::Text::TextFormat* MovieDefKey;
typedef Ptr<Render::Text::FontHandle> LoadedInfo;
typedef HashNode<MovieDefKey, LoadedInfo, IdentityHash<MovieDefKey> > LoadedNode;
typedef HashsetNodeEntry<LoadedNode, LoadedNode::NodeHashF> LoadedEntry;
typedef HashSet<LoadedNode, LoadedNode::NodeHashF, LoadedNode::NodeAltHashF, AllocatorDH<MovieDefKey, 74>, LoadedEntry>
    LoadedSet;

template <>
template <>
LoadedNode* HashSetBase<LoadedNode, LoadedNode::NodeHashF, LoadedNode::NodeAltHashF, AllocatorDH<MovieDefKey, 74>,
                        LoadedEntry>::GetAlt<MovieDefKey>(const MovieDefKey& key)
{
    TableType* ptable = pTable;
    if (!ptable)
        return 0;
    __int64 index = Scaleform_HashSetBase_findIndexCore_HashNode_Render_Text_Text_DocView(this, &key, LoadedNode::NodeAltHashF()(key) & ptable->SizeMask);
    if (index >= 0)
        return &reinterpret_cast<LoadedEntry*>(ptable + 1)[index].Value;
    return 0;
}
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_TextFormat

// @f4 0x142281610  Scaleform/kernel/sf_alg.h:564
extern void Scaleform_Alg_LowerBoundSliced_DocView(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_Alg_LowerBound_DocView(int64_t arr,uint64_t val,uint64_t less)
{
  Scaleform_Alg_LowerBoundSliced_DocView((uint64_t)(arr), (uint64_t)(0), (uint64_t)(*(uint64_t *)(arr + 8)), (uint64_t)(val), (uint64_t)(less));
  return;
}

// @f4 0x142281630  Scaleform/kernel/sf_alg.h:515
namespace ns_Scaleform_Alg_LowerBoundSliced_DocView {
struct Element
{
    uint8_t unk00[0x38];
};

struct Container
{
    Element* data;
};

typedef int (*Compare)(Element* element, void* context);

int64_t Scaleform_Alg_LowerBoundSliced_DocView(Container* arr, int64_t start, int64_t end, void* val, Compare less)
{
    int64_t count = end - start;
    while (count > 0)
    {
        int64_t half = count >> 1;
        int64_t mid = half + start;
        Element* element = &arr->data[mid];
        if (less(element, val))
        {
            start = mid + 1;
            count += -1 - half;
        }
        else
        {
            count = half;
        }
    }
    return start;
}
}   // namespace ns_Scaleform_Alg_LowerBoundSliced_DocView

// @f4 0x1422816f0  Scaleform/kernel/sf_hash.h:263
namespace ns_Scaleform_HashSetBase_Set_FontHandle {
struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Table
{
    Object entries[1];
};

struct Holder
{
    Table* table;
};

struct Source
{
    uint64_t* value;
    uint64_t* binding;
};

int64_t Scaleform_HashSetBase_findIndexCore_HashNode_Render_Text_Text_DocView_2(Holder* holder, Source* source, uint64_t filter);
void Scaleform_RefCountImpl_AddRef(void*);
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_HashSetBase_add_TextFormat_FontHandle(Holder* holder, uint64_t context, Source* source, uint64_t value);

void Scaleform_HashSetBase_Set_TextFormat(Holder* holder, uint64_t pmemAddr, Source* key)
{
    uint64_t value = *key->value;
    Table* table = holder->table;

    if (table)
    {
        int64_t index = Scaleform_HashSetBase_findIndexCore_HashNode_Render_Text_Text_DocView_2(holder, key, table->entries[0].unk08 & value);
        if (index >= 0)
        {
            table->entries[index + 1].unk00 = value;
            uint64_t* binding = key->binding;
            Object* slot = &table->entries[index + 1];
            uint64_t owner = *binding;
            if (owner)
                Scaleform_RefCountImpl_AddRef((void*)owner);
            if (slot->unk08)
                Scaleform_RefCountImpl_Release((void*)slot->unk08);
            slot->unk08 = *binding;
            return;
        }
    }

    Scaleform_HashSetBase_add_TextFormat_FontHandle(holder, pmemAddr, key, value);
}
}   // namespace ns_Scaleform_HashSetBase_Set_FontHandle

// @f4 0x142281b70  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_HashNode_Render_Text_Text_DocView {
struct Object {
    int64_t next;
    uint64_t hash;
    uint64_t unk10;
};

struct Table {
    uint64_t unk00;
    uint64_t mask;
    Object entries[1];
};

struct HashMap {
    Table* table;
};

int64_t Scaleform_HashSetBase_findIndexCore_HashNode_Render_Text_Text_DocView(HashMap* self, uint64_t* key, int64_t hashValue)
{
    Table* table = self->table;
    int64_t index = hashValue;
    Object* entry = &table->entries[index];
    if (entry->next != -2 && (entry->hash & table->mask) == hashValue)
    {
        uint64_t mask = table->mask;
        for (;;)
        {
            uint64_t hash = entry->hash;
            if ((hash & mask) == hashValue && hash == *key)
                return index;
            index = entry->next;
            if (index == -1)
                break;
            entry = &table->entries[index];
        }
    }
    return -1;
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_HashNode_Render_Text_Text_DocView

// @f4 0x142281be0  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_HashNode_Render_Text_Text_DocView_2 {
// src: PC_PDB_2019 0x142281be0

namespace Scaleform {
    namespace Render {
        namespace Text {
            class TextFormat;
            class FontHandle;
        }
    }

    template <class T>
    class Ptr {
    public:
        T* pObject;
    };

    template <class C>
    class IdentityHash {
    public:
        unsigned __int64 operator()(const C& data) const {
            return (unsigned __int64)data;
        }
    };

    template <class C, class U, class HashF>
    struct HashNode {
        typedef HashNode<C, U, HashF> SelfType;
        C First;
        U Second;

        struct NodeRef {
            const C* pFirst;
            const U* pSecond;

            NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
            NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) {}

            inline unsigned __int64 GetHash() const { return HashF()(*pFirst); }
            operator const C& () const { return *pFirst; }
        };

        template <class K>
        bool operator==(const K& src) const { return (First == src); }

        template <class K>
        static unsigned __int64 CalcHash(const K& data) { return HashF()(data); }
        inline unsigned __int64 GetHash() const { return HashF()(First); }

        struct NodeHashF {
            template <class K>
            unsigned __int64 operator()(const K& data) const { return data.GetHash(); }
        };

        struct NodeAltHashF {
            template <class K>
            unsigned __int64 operator()(const K& data) const { return HashNode<C, U, HashF>::CalcHash(data); }
        };
    };

    template <class T, int SID>
    struct AllocatorDH {};

    template <class C, class HashF>
    class HashsetNodeEntry {
    public:
        __int64 NextInChain;
        C Value;

        bool IsEmpty() const { return NextInChain == -2; }
        bool IsEndOfChain() const { return NextInChain == -1; }
        unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const {
            return HashF()(Value) & maskValue;
        }
        void SetCachedHash(unsigned __int64 hashValue) {}
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase {
    public:
        typedef struct {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        } TableType;
        TableType* pTable;

        const Entry& E(unsigned __int64 index) const {
            return *(((const Entry*)(pTable + 1)) + index);
        }

    private:
        template <class K>
        __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    template <class K>
    __int64 HashSetBase<C, HashF, AltHashF, Allocator, Entry>::findIndexCore(const K& key, unsigned __int64 hashValue) const
    {
        unsigned __int64 index = hashValue;
        const Entry* e = &E(index);

        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;

        while (1)
        {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
            {
                return index;
            }

            index = e->NextInChain;
            if (index == (unsigned __int64)-1)
                break;

            e = &E(index);
        }
        return -1;
    }
}

typedef Scaleform::Render::Text::TextFormat const* TextFormatPtr;
typedef Scaleform::Ptr<Scaleform::Render::Text::FontHandle> FontHandlePtr;
typedef Scaleform::IdentityHash<TextFormatPtr> TextFormatHash;
typedef Scaleform::HashNode<TextFormatPtr, FontHandlePtr, TextFormatHash> TextFormatHashNode;
typedef TextFormatHashNode::NodeHashF TextFormatNodeHashF;
typedef TextFormatHashNode::NodeAltHashF TextFormatNodeAltHashF;
typedef Scaleform::AllocatorDH<TextFormatHashNode, 74> TextFormatAllocator;
typedef Scaleform::HashsetNodeEntry<TextFormatHashNode, TextFormatNodeHashF> TextFormatEntry;

typedef Scaleform::HashSetBase<
    TextFormatHashNode,
    TextFormatNodeHashF,
    TextFormatNodeAltHashF,
    TextFormatAllocator,
    TextFormatEntry
> TextFormatHashSetBase;

template __int64 TextFormatHashSetBase::findIndexCore<TextFormatHashNode::NodeRef>(
    TextFormatHashNode::NodeRef const&,
    unsigned __int64
) const;
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_HashNode_Render_Text_Text_DocView_2

// @f4 0x142281c90  Scaleform/kernel/sf_hash.h:1147
// src: PC_PDB_2019 0x142281c90

namespace Scaleform {
namespace Render {
namespace Text {

class TextFormat;
class FontHandle;

// A counted handle to a font; one pointer, no other state.
class Ptr {
public:
    FontHandle* p;
};

typedef const TextFormat* Key;

}  // namespace Text
}  // namespace Render
}  // namespace Scaleform

void Scaleform_RefCountImpl_AddRef(Scaleform::Render::Text::FontHandle* apFont);

// A hash bucket node: the key, the value, and the chain link the hash set adds.
struct HashNode {
    HashNode(HashNode const& src);

    Scaleform::Render::Text::Key key;
    Scaleform::Render::Text::Ptr value;
};

HashNode::HashNode(HashNode const& src) {
    key = src.key;
    if (src.value.p)
        Scaleform_RefCountImpl_AddRef(src.value.p);
    value.p = src.value.p;
}

// @f4 0x142281cd0  Scaleform/kernel/sf_hash.h:1148
namespace ns_Scaleform_HashNode_ctor_Render_Text_TextFormat_Ptr_FontHandle_IdentityHash_NodeRef {
void Scaleform_RefCountImpl_AddRef(void* object);

struct HandleSlot
{
    void* value;
};

struct Object
{
    HandleSlot* first;
    HandleSlot* second;
};

struct Result
{
    void* first;
    void* second;
};

Result* Scaleform_HashNode_ctor_TextFormat(Result* destination, Object* src)
{
    destination->first = src->first->value;

    HandleSlot* second = src->second;
    if (second->value != nullptr)
        Scaleform_RefCountImpl_AddRef(second->value);

    destination->second = second->value;
    return destination;
}
}   // namespace ns_Scaleform_HashNode_ctor_Render_Text_TextFormat_Ptr_FontHandle_IdentityHash_NodeRef

// @f4 0x142281d40  Scaleform/kernel/sf_hash.h:1199
namespace ns_Scaleform_HashsetNodeEntry_ctor_Render_Text_TextFormat_Ptr_FontHandle_IdentityHash_int64 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void Scaleform_RefCountImpl_AddRef(void*, Object2*, void*);

Object* Scaleform_HashsetNodeEntry_ctor_Render_Text_TextFormat_Ptr_FontHandle_IdentityHash_int64(Object* apArg1, Object2* key, void* next)
{
    apArg1->m0 = next;
    apArg1->m8 = key->m0;
    if (key->m8 != 0)
    {
        Scaleform_RefCountImpl_AddRef(key->m8, key, next);
    }
    apArg1->m10 = key->m8;
    return apArg1;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_ctor_Render_Text_TextFormat_Ptr_FontHandle_IdentityHash_int64

// @f4 0x142281d80  Scaleform/kernel/sf_hash.h:1201
namespace ns_Scaleform_HashsetNodeEntry_ctor_Render_Text_TextFormat_Ptr_FontHandle_IdentityHash_NodeRef {
void Scaleform_RefCountImpl_AddRef(void* object);

struct Slot
{
    void* value;
};

struct Source
{
    Slot* first;
    Slot* second;
};

struct Result
{
    void* unk00;
    void* unk08;
    void* unk10;
};

Result* Scaleform_HashsetNodeEntry_ctor_Render_Text_TextFormat_Ptr_FontHandle_IdentityHash_NodeRef(Result* result, Source* keyRef, void* next)
{
    result->unk00 = next;
    result->unk08 = keyRef->first->value;

    Slot* second = keyRef->second;
    if (second->value != nullptr)
        Scaleform_RefCountImpl_AddRef(second->value);

    result->unk10 = second->value;
    return result;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_ctor_Render_Text_TextFormat_Ptr_FontHandle_IdentityHash_NodeRef

// @f4 0x142281dc0  Scaleform/kernel/sf_hash.h:1197
namespace ns_Scaleform_HashsetNodeEntry_ctor_Text_DocView {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlotPair
{
    ObjectSlot first;
    ObjectSlot second;
    void* pointer;
};

ObjectSlotPair* Scaleform_HashsetNodeEntry_ctor_Text_DocView(ObjectSlotPair* destination, ObjectSlotPair* e)
{
    destination->first = e->first;
    destination->second = e->second;
    void* pointer = e->pointer;
    if (pointer)
        Scaleform_RefCountImpl_AddRef(pointer);
    destination->pointer = e->pointer;
    return destination;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_ctor_Text_DocView

// @f4 0x142281e80  Scaleform/kernel/SF_RefCount.h:397
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_Render_Text_FontManagerBase_ctor(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}

// @f4 0x142282100  Scaleform/render/text/Text_DocView.h:764
namespace ns_Scaleform_Render_Text_DocView_DocumentText_ctor {
struct DocumentText;

struct DocumentText
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    void* pDocument; // +0x48
};

extern unsigned char Scaleform_Render_Text_DocView_DocumentText_vftable[];
void Scaleform_Render_Text_StyledText_ctor(void*, void*, void*);

void* Scaleform_Render_Text_DocView_DocumentText_ctor(DocumentText* apArg1, void* pdoc, void* pallocator)
{
    Scaleform_Render_Text_StyledText_ctor(apArg1, pallocator, pallocator);
    apArg1->pDocument = pdoc;
    apArg1->m0 = Scaleform_Render_Text_DocView_DocumentText_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_DocView_DocumentText_ctor

// @f4 0x142282190  Scaleform/render/text/Text_DocView.h:312
namespace ns_Scaleform_Render_Text_DocView_FindFontInfo_ctor {
namespace Scaleform {

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void Scaleform_RefCountImpl_Release() throw();       // Release
    long RefCount;
};

template <class T>
class Ptr
{
public:
    Ptr() throw() : pObject(0) {}
    ~Ptr() throw() { if (pObject) pObject->Scaleform_RefCountImpl_Release(); }
    Ptr& operator=(T* p) throw()
    {
        if (p)
            p->RefCount++;
        if (pObject)
            pObject->Scaleform_RefCountImpl_Release();
        pObject = p;
        return *this;
    }
    T* pObject;
};

template <class C> class IdentityHash {};

template <class K, class V, int N, class H>
class HashIdentityDH {};

namespace Render {
namespace Text {

class TextFormat;
class FontHandle : public RefCountVImpl {};

class DocView
{
public:
    struct FindFontInfo
    {
        typedef HashIdentityDH<const TextFormat*, Ptr<FontHandle>, 74, IdentityHash<const TextFormat*> > FontCache;

        FindFontInfo(FontCache* pfc);

        FontCache* pFontCache;                  // 0x00
        const TextFormat* pCurrentFormat;       // 0x08
        const TextFormat* pPrevFormat;          // 0x10
        Ptr<FontHandle> pCurrentFont;           // 0x18
    };
};

// src: PC_PDB_2019 0x142282190
DocView::FindFontInfo::FindFontInfo(FontCache* pfc)
    : pFontCache(pfc)
{
    pPrevFormat = 0;
    pCurrentFormat = 0;
    pCurrentFont = 0;
}

}
}
}
}   // namespace ns_Scaleform_Render_Text_DocView_FindFontInfo_ctor

// @f4 0x1422821d0  Scaleform/render/text/text_fontmanager.h:125
namespace ns_Scaleform_Render_Text_FontManagerBase_FontSearchPathInfo_ctor {
struct FontSearchPathInfo;

struct FontSearchPathInfo
{
    int Indent; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

extern void* Scaleform_Memory_pGlobalHeap;
void Scaleform_StringBuffer_ctor_SF_String_2(void*, void*);

FontSearchPathInfo* Scaleform_Render_Text_FontManagerBase_FontSearchPathInfo_ctor(FontSearchPathInfo* apArg1, int indent)
{
    apArg1->Indent = indent;
    Scaleform_StringBuffer_ctor_SF_String_2(&apArg1->m8, Scaleform_Memory_pGlobalHeap);
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_FontManagerBase_FontSearchPathInfo_ctor

// @f4 0x142282220  Scaleform/render/text/Text_DocView.cpp:884
namespace ns_Scaleform_Render_Text_GFxLineCursor_ctor_DocView {
struct GFxLineCursor;

struct GFxLineCursor
{
    void* __restrict m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* pComposStr;
    __int64 m30;
    void* __restrict m38;
    void* ComposStrCurPos;
    void* m48;
    void* pParagraph;
    void* m58;
    void* m60;
    void* m68;
    uint8_t m70;
    uint8_t pad71[0x3fu];
    void* mb0;
    void* mb8;
    unsigned short mc0;
    uint8_t padc2[0x6];
    void* mc8;
    int md0;
    char padd4[0x4];
    void* md8;
    void* me0;
    void* me8;
    int32_t mf0;
    uint8_t padf4[0x4];
    void* mf8;
    uint32_t m100;
    bool pad104[0x4];
    void* m108;
    void* m110;
    void* m118;
    void* m120;
    int m128;
    unsigned int m12c;
    int m130;
    uint8_t pad134[0x4];
    void* m138;
    void* m140;
    unsigned short m148;
    bool pad14a[0x6];
    unsigned char m150;
    uint8_t pad151[0x7u];
    void* m158;
};

void Scaleform_Render_Text_Paragraph_CharactersIterator_ctor(void*, void*, int) throw();
void* Scaleform_Render_Text_GFxLineCursor_ctor_DocView(GFxLineCursor* apArg1, void* pview, void* ppara)
{
    apArg1->m0 = 0;
    (&apArg1->m8)[0] = 0;
    (&apArg1->m10)[0] = 0;
    (&apArg1->m18)[0] = 0;
    (&apArg1->m20)[0] = 0;
    apArg1->pComposStr = 0;
    (&apArg1->m48)[0] = pview;
    (&apArg1->m30)[0] = -1;
    (&apArg1->m38)[0] = 0;
    (&apArg1->ComposStrCurPos)[0] = 0;
    (&apArg1->pParagraph)[0] = ppara;
    (&apArg1->m58)[0] = 0;
    (&apArg1->m60)[0] = 0;
    (&apArg1->m68)[0] = 0;
    Scaleform_Render_Text_Paragraph_CharactersIterator_ctor(&apArg1->m70, ppara, (0));
    (&apArg1->mb0)[0] = 0;
    (&apArg1->mb8)[0] = 0;
    (&apArg1->mc0)[0] = 0;
    (&apArg1->mc8)[0] = 0;
    apArg1->md0 = 0;
    (&apArg1->md8)[0] = 0;
    (&apArg1->me0)[0] = 0;
    (&apArg1->me8)[0] = 0;
    (&apArg1->mf0)[0] = 0;
    (&apArg1->mf8)[0] = 0;
    (&apArg1->m100)[0] = 0x3f800000;
    (&apArg1->m108)[0] = 0;
    (&apArg1->m110)[0] = 0;
    (&apArg1->m118)[0] = 0;
    (&apArg1->m120)[0] = 0;
    (&apArg1->m128)[0] = 0;
    (&apArg1->m12c)[0] = 0xffffffff;
    (&apArg1->m130)[0] = 0;
    (&apArg1->m138)[0] = 0;
    (&apArg1->m140)[0] = 0;
    (&apArg1->m148)[0] = 0;
    *(unsigned short*)(((((uint8_t*)apArg1))) + 0x151) = 0;
    *(void**)((((uint8_t*)apArg1)) + 0x158) = 0;
    apArg1->m150 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_GFxLineCursor_ctor_DocView

// @f4 0x142282340  Scaleform/render/text/Text_DocView.cpp:869
inline void ClearRange2(uint64_t *p)
{
    p[0] = 0;
    p[1] = 0;
    *(uint16_t *)(p + 2) = 0;
}

inline void ClearRange4(uint64_t *p)
{
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    *(uint16_t *)(p + 4) = 0;
}

uint64_t * Scaleform_Render_Text_GFxLineCursor_ctor_Text_DocView(uint64_t *self)
{
    *self = 0;
    self[1] = 0;
    self[2] = 0;
    self[3] = 0;
    self[4] = 0;
    self[5] = 0;
    self[7] = 0;
    self[8] = 0;
    self[9] = 0;
    self[10] = 0;
    self[0xb] = 0;
    self[0xc] = 0;
    self[0xd] = 0;
    self[6] = 0xffffffffffffffff;
    ClearRange2(self + 0xe);
    self[0x11] = 0;
    self[0x12] = 0;
    self[0x13] = 0xffffffffffffffff;
    ClearRange4(self + 0x14);
    self[0x19] = 0;
    *(uint32_t *)(self + 0x1a) = 0;
    self[0x1b] = 0;
    self[0x1c] = 0;
    self[0x1d] = 0;
    *(uint32_t *)(self + 0x1e) = 0;
    self[0x1f] = 0;
    *(uint32_t *)(self + 0x20) = 0x3f800000;
    self[0x21] = 0;
    self[0x22] = 0;
    self[0x23] = 0;
    self[0x24] = 0;
    *(uint32_t *)(self + 0x25) = 0;
    *(uint32_t *)(self + 0x26) = 0;
    *(uint32_t *)((int64_t)self + 300) = 0xffffffff;
    self[0x27] = 0;
    self[0x28] = 0;
    *(uint16_t *)(self + 0x29) = 0;
    *(uint16_t *)((int64_t)self + 0x151) = 0;
    self[0x2b] = 0;
    *(uint8_t *)(self + 0x2a) = 0;
    return self;
}

// @f4 0x142282460  Scaleform/render/text/Text_LineBuffer.h:161
namespace ns_Scaleform_Render_Text_LineBuffer_GlyphEntry_ctor {
struct GlyphEntry { void* ptr; };
GlyphEntry* Scaleform_Render_Text_LineBuffer_GlyphEntry_ctor(GlyphEntry* h) { memset(h, 0, sizeof(*h)); return h; }
}   // namespace ns_Scaleform_Render_Text_LineBuffer_GlyphEntry_ctor

// @f4 0x142282470  Scaleform/render/text/Text_LineBuffer.h:387
namespace ns_Scaleform_Render_Text_LineBuffer_GlyphInserter_ctor_Text_DocView {
struct GlyphInserter;
struct Object2;

struct GlyphInserter
{
    void* pGlyphs; // +0x0
    void* pNextFormatData; // +0x8
    int GlyphIndex; // +0x10
    int m14; // +0x14
    int FormatDataIndex; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
};


Object2* Scaleform_Render_Text_LineBuffer_GlyphInserter_ctor_Text_DocView(Object2* apArg1, GlyphInserter* gi)
{
    apArg1->m0 = gi->pGlyphs;
    apArg1->m8 = gi->pNextFormatData;
    apArg1->m10 = gi->GlyphIndex;
    apArg1->m14 = gi->m14;
    apArg1->m18 = gi->FormatDataIndex;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_GlyphInserter_ctor_Text_DocView

// @f4 0x1422824a0  Scaleform/render/text/Text_LineBuffer.h:386
namespace ns_Scaleform_Render_Text_LineBuffer_GlyphInserter_ctor_GlyphEntry {
struct GlyphInserter;

struct GlyphInserter
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
};


GlyphInserter* Scaleform_Render_Text_LineBuffer_GlyphInserter_ctor_GlyphEntry(GlyphInserter* apArg1, void* pglyphs, unsigned int glyphsCount, void* pfmtData)
{
    apArg1->m0 = pglyphs;
    apArg1->m8 = pfmtData;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m14 = glyphsCount;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_GlyphInserter_ctor_GlyphEntry

// @f4 0x1422824c0  Scaleform/render/text/Text_LineBuffer.h:382
namespace ns_Scaleform_Render_Text_LineBuffer_GlyphInserter_ctor_Text_DocView_2 {
struct GlyphInserter;

struct GlyphInserter
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
};


GlyphInserter* Scaleform_Render_Text_LineBuffer_GlyphInserter_ctor_Text_DocView_2(GlyphInserter* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_GlyphInserter_ctor_Text_DocView_2

// @f4 0x1422824e0  Scaleform/render/text/Text_LineBuffer.h:324
namespace ns_Scaleform_Render_Text_LineBuffer_GlyphIterator_ctor_Text_DocView {
struct GlyphIterator;

struct GlyphIterator
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    uint8_t pad18[0x8];
    void* m20; // +0x20
    void* m28; // +0x28
    __int64 m30; // +0x30
    void* m38; // +0x38
    __int64 m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    unsigned char m68; // +0x68
    uint8_t pad69[0x7];
    void* m70; // +0x70
    void* m78; // +0x78
    void* m80; // +0x80
    void* m88; // +0x88
    void* m90; // +0x90
};

void Scaleform_Render_Text_LineBuffer_GlyphIterator_UpdateDesc(GlyphIterator*, void*, int, void*) throw();
GlyphIterator* Scaleform_Render_Text_LineBuffer_GlyphIterator_ctor_Text_DocView(GlyphIterator* apArg1, void* pglyphs, unsigned int glyphsCount, void* pfmtData)
{
    apArg1->m30 = -1;
    (&apArg1->m40)[0] = -1;
    apArg1->m38 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m28 = 0;
    apArg1->m20 = 0;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    apArg1->m80 = 0;
    (&apArg1->m88)[0] = 0;
    apArg1->m90 = 0;
    apArg1->m0 = pglyphs;
    apArg1->m8 = ((uint8_t*)pglyphs + ((unsigned __int64)(unsigned int)glyphsCount) * 8);
    apArg1->m10 = pfmtData;
    Scaleform_Render_Text_LineBuffer_GlyphIterator_UpdateDesc(apArg1, pglyphs, glyphsCount, pfmtData);
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_GlyphIterator_ctor_Text_DocView

// @f4 0x142282590  Scaleform/render/text/Text_DocView.h:788
namespace ns_Scaleform_Render_Text_DocView_HighlightDescLoc_ctor {
struct HighlightDescLoc;

struct HighlightDescLoc
{
    uint8_t pad0[0x38];
    unsigned int m38; // +0x38
    unsigned int m3c; // +0x3c
    unsigned short m40; // +0x40
};

void Scaleform_Render_Text_Highlighter_ctor(void*);

void* Scaleform_Render_Text_DocView_HighlightDescLoc_ctor(HighlightDescLoc* apArg1)
{
    Scaleform_Render_Text_Highlighter_ctor(apArg1);
    apArg1->m40 = 0;
    apArg1->m38 = 0xbf800000;
    apArg1->m3c = 0xbf800000;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_DocView_HighlightDescLoc_ctor

// @f4 0x1422826b0  Scaleform/render/text/Text_DocView.cpp:1137
namespace ns_Scaleform_Render_Text_ParagraphFormatter_ctor {
struct ParagraphFormatter;
struct DocView;
struct Object3;
struct MemoryHeap;
struct Object5;
struct Object6;

struct ParagraphFormatter
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0x15f];
    unsigned char m180; // +0x180
    uint8_t pad181[0xf];
    void* m190; // +0x190
    void* m198; // +0x198
    void* m1a0; // +0x1a0
    void* m1a8; // +0x1a8
    unsigned char m1b0; // +0x1b0
    uint8_t pad1b1[0x15f];
    unsigned char m310; // +0x310
    uint8_t pad311[0x15f];
    unsigned char m470; // +0x470
    uint8_t pad471[0x38f];
    void* m800; // +0x800
    void* m808; // +0x808
    void* m810; // +0x810
    void* m818; // +0x818
    uint8_t pad820[0x8];
    void* m828; // +0x828
    uint8_t pad830[0x430];
    void* mc60; // +0xc60
    void* mc68; // +0xc68
    void* mc70; // +0xc70
    uint8_t padc78[0xc];
    unsigned short mc84; // +0xc84
};

struct DocView
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x10];
    Object5* m10; // +0x10
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf3();
    virtual void vf2();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void* vf15(void*);
};

struct Object5
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};

struct Object6
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void* Scaleform_RefCountImpl_Release(void*);
void* Scaleform_Render_Text_GFxLineCursor_ctor_Text_DocView(void*);

void* Scaleform_Render_Text_ParagraphFormatter_ctor(ParagraphFormatter* apArg1, DocView* pdoc, void* plog)
{
    apArg1->m0 = pdoc;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    Scaleform_Render_Text_GFxLineCursor_ctor_Text_DocView(&apArg1->m20);
    void* value4;
    if (!pdoc->m10->m10)
    {
        void* result2 = Scaleform_Memory_pGlobalHeap->vf15(pdoc->m10);
        value4 = result2;
    }
    else
    {
        value4 = pdoc->m10->m10->m30;
    }
    Object6* sub = (Object6*)&apArg1->m180;
    sub->m0 = 0;
    sub->m8 = value4;
    apArg1->m190 = sub;
    (&apArg1->m1a8)[0] = 0;
    (&apArg1->m1a0)[0] = 0;
    apArg1->m198 = 0;
    if ((&apArg1->m1a8)[0] != 0)
    {
        auto t1 = apArg1->m1a8;
        Scaleform_RefCountImpl_Release(t1);
    }
    apArg1->m1a8 = 0;
    Scaleform_Render_Text_GFxLineCursor_ctor_Text_DocView(&apArg1->m1b0);
    Scaleform_Render_Text_GFxLineCursor_ctor_Text_DocView(&apArg1->m310);
    Scaleform_Render_Text_GFxLineCursor_ctor_Text_DocView(&apArg1->m470);
    apArg1->m828 = 0;
    apArg1->mc60 = 0;
    apArg1->mc68 = 0;
    apArg1->mc84 = 0;
    apArg1->mc70 = plog;
    apArg1->m800 = 0;
    apArg1->m808 = 0;
    apArg1->m810 = 0;
    apArg1->m818 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormatter_ctor

// @f4 0x142282830  Scaleform/render/text/Text_FilterDesc.h:49
// src: PC_PDB_2019 0x142282830 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_Render_Text_TextFilter_vftable[];
void Scaleform_Render_Text_TextFilter_SetDefaultShadow(uint8_t*);

uint64_t Scaleform_Render_Text_TextFilter_ctor(uint8_t* self)
{
    *(uint32_t*)(self + 0x8) = 1;
    ((uint64_t*)(self))[0] = (uint64_t)Scaleform_Render_Text_TextFilter_vftable;
    *(uint32_t*)(self + 0x20) = 1;
    *(uint32_t*)(self + 0x24) = 0x42c80000;
    ((uint64_t*)(self + 0x28))[0] = (uint64_t)0x42c80000;
    *(uint32_t*)(self + 0x1c) = 0;
    *(uint32_t*)(self + 0x30) = 0;
    ((uint32_t*)(self + 0x34))[0] = 0x3f800000;
    *(uint32_t*)(self + 0x39) = 0xff0000;
    *(uint8_t*)(self + 0x38) = (uint8_t)0x0;
    *(uint16_t*)(self + 0x3d) = (uint16_t)0x0;
    *(uint8_t*)(self + 0x3f) = (uint8_t)0x0;
    Scaleform_Render_Text_TextFilter_SetDefaultShadow(self);
    return (uint64_t)self;
}

// @f4 0x142282950  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_FontHandle {
// src: PC_PDB_2019 0x142282950
// Scaleform HashSetBase<HashNode<const TextFormat*, Ptr<FontHandle>>>::~HashSetBase: drops the font handles of all used
// entries, marks them empty, frees the table through the global heap and leaves the set without a table.

namespace Scaleform
{
namespace Render
{
namespace Text
{
class TextFormat;

class FontHandle
{
public:
    void Scaleform_RefCountImpl_Release();   // drops a reference (not bound to its name)
};
}
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Scaleform_RefCountImpl_Release();
    }

    C* pObject;
};

template <class C>
class IdentityHash
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
    };

    C First;
    U Second;
};

class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

template <class T, int SID>
struct AllocatorDH
{
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    ~HashSetBase();

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef HashNode<const Render::Text::TextFormat*, Ptr<Render::Text::FontHandle>, IdentityHash<const Render::Text::TextFormat*> > SetC;
typedef SetC::NodeHashF SetHashF;
typedef SetC::NodeAltHashF SetAltHashF;
typedef AllocatorDH<SetC, 2> SetAllocator;
typedef HashsetNodeEntry<SetC, SetHashF> SetEntry;

template <>
HashSetBase<SetC, SetHashF, SetAltHashF, SetAllocator, SetEntry>::~HashSetBase()
{
    if (pTable)
    {
        unsigned __int64 i, n = pTable->SizeMask;
        for (i = 0; i <= n; i++)
        {
            SetEntry* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        SetAllocator::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSetBase_dtor_FontHandle

// @f4 0x142282a70  Scaleform/render/text/Text_DocView.cpp:66
namespace ns_Scaleform_Render_Text_DocView_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
namespace Scaleform
{
namespace Render
{
namespace Text
{

struct DocView;
struct Object2;
struct Object3;

struct DocView
{
    ~DocView();
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    Object3* m28; // +0x28
    void* m30; // +0x30
    uint8_t pad38[0x18];
    unsigned char m50; // +0x50
    uint8_t pad51[0x87];
    void* md8; // +0xd8
    unsigned char me0; // +0xe0
    uint8_t pade1[0x4f];
    void* m130; // +0x130
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

struct Object3
{
    void* m0; // +0x0
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_Text_DocView_vftable[];
void* Scaleform_ArrayDataBase_dtor_DocView(void*);
void Scaleform_RefCountImplCore_dtor(void*);
void* Scaleform_RefCountNTSImplCore_dtor(void*);
void* Scaleform_RefCountImpl_Release(void*);
void* Scaleform_RefCountNTSImpl_Release(void*);
void* Scaleform_Render_Text_DocView_Close(DocView*);
void* Scaleform_Render_Text_LineBuffer_dtor(void*);

// src: PC_PDB_2019 0x142282a70
DocView::~DocView()
{
    this->m0 = Scaleform_Render_Text_DocView_vftable;
    Scaleform_Render_Text_DocView_Close(this);
    void* value5 = this->m30;
    if (this->m30 != 0)
    {
        void* value2 = this->m30;
        Scaleform_ArrayDataBase_dtor_DocView(this->m30);
        Scaleform_Memory_pGlobalHeap->vf12(value2);
        value5 = value2;
    }
    Object3* value6 = this->m28;
    this->m30 = 0;
    if (value6 != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(value6->m0);
        Scaleform_Memory_pGlobalHeap->vf12(value6);
    }
    if (this->m130 != 0)
    {
        Scaleform_RefCountImpl_Release(this->m130);
    }
    Scaleform_RefCountNTSImplCore_dtor(&this->me0);
    if (this->md8 != 0)
    {
        Scaleform_RefCountImpl_Release(this->md8);
    }
    Scaleform_Render_Text_LineBuffer_dtor(&this->m50);
    if (this->m20 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(this->m20);
    }
    if (this->m18 != 0)
    {
        Scaleform_RefCountImpl_Release(this->m18);
    }
    if (this->m10 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(this->m10);
    }
    Scaleform_RefCountImplCore_dtor(this);
}
}
}
}
}   // namespace ns_Scaleform_Render_Text_DocView_dtor

// @f4 0x142282b90
namespace ns_Scaleform_Render_Text_ParagraphFormatter_TreatBidirectionalTextInLine_FormatDataEntry_dtor {
namespace Scaleform {

class RefCountNTSImpl { public: void Release() const throw(); };
void Scaleform_RefCountImpl_Release(void* p) throw();

namespace Render { namespace Text {

class ParagraphFormatter
{
public:
    void TreatBidirectionalTextInLine();
};

void ParagraphFormatter::TreatBidirectionalTextInLine()
{
    struct FormatDataEntry_
    {
        FormatDataEntry_() : first(0), second(0), third(0) {}
        ~FormatDataEntry_()
        {
            if (third)
                third->Release();
            if (second)
                Scaleform_RefCountImpl_Release(second);
        }
        void* first;
        void* second;
        RefCountNTSImpl* third;
    };
    FormatDataEntry_ entry;
}

} }
}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormatter_TreatBidirectionalTextInLine_FormatDataEntry_dtor

// @f4 0x142282bc0  Scaleform/render/text/Text_DocView.cpp:890
namespace ns_Scaleform_Render_Text_GFxLineCursor_dtor {
struct MemoryHeap
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void Realloc();
    virtual void Free(void* p);   // 0x60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class RefCountVImpl_Scaleform_RefCountImpl_Release
{
public:
    void Scaleform_RefCountImpl_Release() throw();
};

template <class T>
class Ptr
{
public:
    ~Ptr() throw()
    {
        if (pObject)
            pObject->Release();
    }
    T* pObject;
};

namespace Render {
namespace Text {

class TextFormat
{
public:
    ~TextFormat() throw();
    void Release() throw()
    {
        if (--RefCount == 0)
        {
            this->~TextFormat();
            Scaleform_Memory_pGlobalHeap->Free(this);
        }
    }
    uint64_t pad;
    uint32_t RefCount;
};

class FontHandle : public RefCountVImpl_Scaleform_RefCountImpl_Release
{
public:
    void Release() throw() { Scaleform_RefCountImpl_Release(); }
};

class CompositionStringBase : public RefCountVImpl_Scaleform_RefCountImpl_Release
{
public:
    void Release() throw() { Scaleform_RefCountImpl_Release(); }
};

class GFxLineCursor
{
public:
    ~GFxLineCursor() throw();

    char pad0[8];
    Ptr<FontHandle> pLastFont;                  // 0x08
    char pad1[0x28 - 0x10];
    Ptr<CompositionStringBase> pComposStr;      // 0x28
    char pad2[0x70 - 0x30];
    Ptr<TextFormat> pCharIterFormat;            // 0x70
    char pad3[0xb0 - 0x78];
    Ptr<TextFormat> pCharInfoFormat;            // 0xb0
    char pad4[0x138 - 0xb8];
    Ptr<TextFormat> pRLFormat;                  // 0x138
    char pad5[352 - 0x140];
};

// src: PC_PDB_2019 0x142282bc0
GFxLineCursor::~GFxLineCursor() throw()
{
}

}
}
}
}   // namespace ns_Scaleform_Render_Text_GFxLineCursor_dtor

// @f4 0x142282c70
namespace ns_Scaleform_Render_Text_LineBuffer_GlyphIterator_dtor {
void Scaleform_RefCountNTSImpl_Release(void* ptr);
void Scaleform_RefCountImpl_Release(void* ptr);

struct GlyphIterator
{
    uint8_t unk00[0x80];
    void* unk80;
    void* unk88;
};

void Scaleform_Render_Text_LineBuffer_GlyphIterator_dtor(GlyphIterator* self)
{
    if (self->unk88)
        Scaleform_RefCountNTSImpl_Release(self->unk88);
    if (self->unk80)
        Scaleform_RefCountImpl_Release(self->unk80);
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_GlyphIterator_dtor

// @f4 0x142282d00  Scaleform/render/text/Text_DocView.cpp:1151
namespace ns_Scaleform_Render_Text_ParagraphFormatter_dtor {
struct ParagraphFormatter;
struct DocView;
struct MemoryHeap;

struct ParagraphFormatter
{
    DocView* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned char m20; // +0x20
    uint8_t pad21[0x15f];
    unsigned char m180; // +0x180
    uint8_t pad181[0x27];
    void* m1a8; // +0x1a8
    unsigned char m1b0; // +0x1b0
    uint8_t pad1b1[0x15f];
    unsigned char m310; // +0x310
    uint8_t pad311[0x15f];
    unsigned char m470; // +0x470
    uint8_t pad471[0x397];
    void* m808; // +0x808
    void* m810; // +0x810
    void* m818; // +0x818
    uint8_t pad820[0x8];
    void* m828; // +0x828
    uint8_t pad830[0x430];
    void* mc60; // +0xc60
};

struct DocView
{
    uint8_t pad0[0xa0];
    unsigned char ma0; // +0xa0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_HashSetBase_dtor_FontHandle(void*);
void Scaleform_Render_Text_GFxLineCursor_dtor(void*);
void Scaleform_Render_Text_LineBuffer_TextLineAllocator_FreeLine(void*, void*);

void Scaleform_Render_Text_ParagraphFormatter_dtor(ParagraphFormatter* apArg1)
{
    if (apArg1->mc60 != 0)
    {
        Scaleform_Render_Text_LineBuffer_TextLineAllocator_FreeLine(&apArg1->m0->ma0, apArg1->mc60);
    }
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m808);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m810);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m818);
    if (apArg1->m828 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m828);
    }
    Scaleform_Render_Text_GFxLineCursor_dtor(&apArg1->m470);
    Scaleform_Render_Text_GFxLineCursor_dtor(&apArg1->m310);
    Scaleform_Render_Text_GFxLineCursor_dtor(&apArg1->m1b0);
    if (apArg1->m1a8 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m1a8);
    }
    Scaleform_HashSetBase_dtor_FontHandle(&apArg1->m180);
    Scaleform_Render_Text_GFxLineCursor_dtor(&apArg1->m20);
}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormatter_dtor

// @f4 0x142282dc0
namespace ns_Scaleform_Render_Text_RightToLeftIterator_dtor {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_Render_Text_TextFormat_dtor(uint64_t);

void Scaleform_Render_Text_RightToLeftIterator_dtor(int64_t self)
{
  int *value1;
  int64_t value2;

  value2 = *(int64_t *)(self + 0x30);
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Scaleform_Render_Text_TextFormat_dtor((uint64_t)(value2));
                     ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
      return;
    }
  }
  return;
}
}   // namespace ns_Scaleform_Render_Text_RightToLeftIterator_dtor

// @f4 0x142282e10  Scaleform/kernel/sf_memory.h:238
namespace ns_Scaleform_NewOverrideBase_74_operator_new {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(void*, void*, void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_NewOverrideBase_74_operator_new(void* sz, void* adr)
{
    int tmp;
    tmp = 0x4a;
    Scaleform_Memory_pGlobalHeap->vf14(adr, sz, &tmp);
}
}   // namespace ns_Scaleform_NewOverrideBase_74_operator_new

// @f4 0x142282e40
namespace ns_Scaleform_HashNode_operator_assign_Text_DocView {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_HashNode_operator_assign_Text_DocView(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    if (apArg2->m8 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2->m8, apArg2);
    }
    if (apArg1->m8 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m8);
    }
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_Text_DocView

// @f4 0x142282e90  Scaleform/kernel/sf_hash.h:1149
namespace ns_Scaleform_HashNode_operator_assign_Render_Text_TextFormat_Ptr_FontHandle_IdentityHash_NodeRef {
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

struct RefSlot {
    void* object;
};

struct Source {
    RefSlot* first;
    RefSlot* second;
};

struct Dest {
    void* field0;
    void* field1;
};

void* Scaleform_HashNode_operator_assign_Render_Text_TextFormat_Ptr_FontHandle_IdentityHash_NodeRef(Dest* self, const Source* src)
{
    self->field0 = src->first->object;
    RefSlot* second = src->second;
    if (second->object)
        Scaleform_RefCountImpl_AddRef(second->object);
    if (self->field1)
        Scaleform_RefCountImpl_Release(self->field1);
    return self->field1 = second->object;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_Render_Text_TextFormat_Ptr_FontHandle_IdentityHash_NodeRef

// @f4 0x142282ee0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_ImageDesc_operator_assign_Text_DocView {

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_Scaleform_Render_Text_ImageDesc_operator_assign_Text_DocView(Holder* holder, RefCounted* psrc)
{
    if (psrc != NULL)
        ++psrc->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->object = psrc;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_ImageDesc_operator_assign_Text_DocView

// @f4 0x142282f30  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_operator_assign_Text_CompositionStringBase_Text_DocView {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_operator_assign_Text_CompositionStringBase_Text_DocView(Object2* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m0, src);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_operator_assign_Text_CompositionStringBase_Text_DocView

// @f4 0x142282f70  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_operator_assign_Text_CompositionStringBase_Text_DocView_2 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_operator_assign_Text_CompositionStringBase_Text_DocView_2(Object* apArg1, void* psrc)
{
    if (psrc != 0)
    {
        Scaleform_RefCountImpl_AddRef(psrc, psrc);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = psrc;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_operator_assign_Text_CompositionStringBase_Text_DocView_2

// @f4 0x142282fb0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_operator_assign_DocView {

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_operator_assign_DocView(Holder* holder, RefCounted* psrc)
{
    if (psrc != NULL)
        ++psrc->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->object = psrc;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_operator_assign_DocView

// @f4 0x142283000  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_DocView_DocumentText_operator_assign {
namespace Scaleform {
class RefCountNTSImpl { public: void Release() const; uint64_t unk00; uint64_t unk08; };
template <class Base, int StatType> class RefCountBaseNTS : public Base {};
template <class C>
class Ptr {
public:
    const Ptr<C>& operator=(C& robj);
    C* pObject;
};
namespace Render { namespace Text {
class DocView {
public:
    class DocumentText : public RefCountBaseNTS<RefCountNTSImpl, 2> {};
};
}}
}

using namespace Scaleform;

// src: PC_PDB_2019 0x142283000
template <>
const Ptr<Render::Text::DocView::DocumentText>& Ptr<Render::Text::DocView::DocumentText>::operator=(Render::Text::DocView::DocumentText& robj) {
    if (pObject)
        pObject->Release();
    pObject = &robj;
    return *this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_DocView_DocumentText_operator_assign

// @f4 0x142283040  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_DocView_DocumentText_operator_assign_2 {

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_Scaleform_Render_Text_DocView_DocumentText_operator_assign(Holder* holder, RefCounted* psrc)
{
    if (psrc != NULL)
        ++psrc->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->object = psrc;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_DocView_DocumentText_operator_assign_2

// @f4 0x142283090  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_EditorKitBase_operator_assign {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_Render_Text_EditorKitBase_operator_assign(Object* apArg1, void* psrc)
{
    if (psrc != 0)
    {
        Scaleform_RefCountImpl_AddRef(psrc, psrc);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = psrc;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_EditorKitBase_operator_assign

// @f4 0x1422830d0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_FontHandle_operator_assign_Text_DocView {
// src: PC_PDB_2019 0x1422830d0
namespace Scaleform
{
	namespace Render
	{
		namespace Text
		{
			class FontHandle;
		}
	}
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Render::Text::FontHandle>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_FontHandle_operator_assign_Text_DocView

// @f4 0x142283110
namespace ns_Scaleform_Render_Text_GFxLineCursor_operator_assign {
// The line cursor used while formatting a paragraph; copying it copies every member in declaration order, with
// the font and composition string references counted.

namespace Scaleform {

class RefCountVImpl
{
public:
    // AddRef and Release; the shared symbol list does not name these two yet.
    void Scaleform_RefCountImpl_AddRef();
    void Scaleform_RefCountImpl_Release();
};

template <class C>
class Ptr
{
public:
    Ptr& operator=(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->Scaleform_RefCountImpl_AddRef();
        if (pObject)
            pObject->Scaleform_RefCountImpl_Release();
        pObject = src.pObject;
        return *this;
    }

    C* pObject;
};

namespace Render { namespace Text {

class FontHandle : public RefCountVImpl
{
};

class CompositionStringBase : public RefCountVImpl
{
};

class DocView;
class TextFormat;

class Paragraph
{
public:
    struct CharacterInfo
    {
        CharacterInfo& operator=(const CharacterInfo& src);

        Ptr<TextFormat> pFormat;
        unsigned __int64 Index;
        wchar_t Character;
    };

    class CharactersIterator
    {
    public:
        CharacterInfo PlaceHolder;
        const Paragraph* pParagraph;
        const void* pFormatIter;
        unsigned __int64 CurTextIndex;
        unsigned __int64 FormatIndex;
        unsigned __int64 ParaLength;
    };
};

class LineBuffer
{
public:
    struct GlyphEntry;

    class GlyphInserter
    {
    public:
        GlyphInserter& operator=(const GlyphInserter& src)
        {
            pGlyphs = src.pGlyphs;
            pLine = src.pLine;
            GlyphIndex = src.GlyphIndex;
            GlyphsCount = src.GlyphsCount;
            NextGlyphIndex = src.NextGlyphIndex;
            return *this;
        }

        GlyphEntry* pGlyphs;
        void* pLine;
        unsigned GlyphIndex;
        unsigned GlyphsCount;
        unsigned NextGlyphIndex;
    };
};

class RightToLeftIterator
{
public:
    const void* pBuffer;
    const void* pBegin;
    const void* pEnd;
    const void* pCur;
    unsigned Index;
    unsigned Length;
    unsigned Pos;
    Paragraph::CharacterInfo CharInfo;
};

class GFxLineCursor
{
public:
    GFxLineCursor& operator=(const GFxLineCursor& src);

    LineBuffer::GlyphEntry* pPrevGrec;
    Ptr<FontHandle> pLastFont;
    unsigned LastCharCode;
    unsigned LastGlyphIndex;
    float LastAdvance;
    int LastGlyphWidth;
    int FirstGlyphWidth;
    unsigned long LastColor;
    Ptr<CompositionStringBase> pComposStr;
    unsigned __int64 ComposStrPosition;
    unsigned __int64 ComposStrLength;
    unsigned __int64 ComposStrCurPos;
    DocView* pDocView;
    const Paragraph* pParagraph;
    int LineWidth;
    int LineWidthWithoutTrailingSpaces;
    unsigned LineLength;
    float MaxFontAscent;
    float MaxFontDescent;
    float MaxFontLeading;
    Paragraph::CharactersIterator CharIter;
    Paragraph::CharacterInfo CharInfoHolder;
    int Indent;
    int LeftMargin;
    int RightMargin;
    LineBuffer::GlyphInserter GlyphIns;
    unsigned NumOfSpaces;
    unsigned NumOfTrailingSpaces;
    float FontScaleFactor;
    RightToLeftIterator RLCharIter;
    bool RightToLeft;
    bool LastKerning;
    bool LineHasNewLine;
    unsigned __int64 NumChars;
};

// src: PC_PDB_2019 0x142283110
GFxLineCursor& GFxLineCursor::operator=(const GFxLineCursor& src)
{
    pPrevGrec = src.pPrevGrec;
    pLastFont = src.pLastFont;
    LastCharCode = src.LastCharCode;
    LastGlyphIndex = src.LastGlyphIndex;
    LastAdvance = src.LastAdvance;
    LastGlyphWidth = src.LastGlyphWidth;
    FirstGlyphWidth = src.FirstGlyphWidth;
    LastColor = src.LastColor;
    pComposStr = src.pComposStr;
    ComposStrPosition = src.ComposStrPosition;
    ComposStrLength = src.ComposStrLength;
    ComposStrCurPos = src.ComposStrCurPos;
    pDocView = src.pDocView;
    pParagraph = src.pParagraph;
    LineWidth = src.LineWidth;
    LineWidthWithoutTrailingSpaces = src.LineWidthWithoutTrailingSpaces;
    LineLength = src.LineLength;
    MaxFontAscent = src.MaxFontAscent;
    MaxFontDescent = src.MaxFontDescent;
    MaxFontLeading = src.MaxFontLeading;
    CharIter = src.CharIter;
    CharInfoHolder = src.CharInfoHolder;
    Indent = src.Indent;
    LeftMargin = src.LeftMargin;
    RightMargin = src.RightMargin;
    GlyphIns = src.GlyphIns;
    NumOfSpaces = src.NumOfSpaces;
    NumOfTrailingSpaces = src.NumOfTrailingSpaces;
    FontScaleFactor = src.FontScaleFactor;
    RLCharIter = src.RLCharIter;
    RightToLeft = src.RightToLeft;
    LastKerning = src.LastKerning;
    LineHasNewLine = src.LineHasNewLine;
    NumChars = src.NumChars;
    return *this;
}

}}
}
}   // namespace ns_Scaleform_Render_Text_GFxLineCursor_operator_assign

// @f4 0x1422833e0
namespace ns_Scaleform_Render_Text_RightToLeftIterator_operator_assign {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
namespace Render {
namespace Text {
class Paragraph
{
public:
    struct CharacterInfo
    {
        CharacterInfo& operator=(const CharacterInfo& src);
    };
};

class RightToLeftIterator
{
public:
    RightToLeftIterator& operator=(const RightToLeftIterator& __that);
    const Paragraph* pParagraph;
    const wchar_t* ParaText;
    const unsigned int* IndexMap;
    const bool* MirroredBits;
    unsigned int ParaLen;
    int Index;
    unsigned int VIndex;
    uint8_t pad2c[0x4];
    Paragraph::CharacterInfo PlaceHolder;
};
}
}
}

void Scaleform_Render_Text_Paragraph_CharacterInfo_operator_assign(void*, const void*);

namespace Scaleform {
namespace Render {
namespace Text {
// src: PC_PDB_2019 0x1422833e0
RightToLeftIterator& RightToLeftIterator::operator=(const RightToLeftIterator& __that)
{
    pParagraph = __that.pParagraph;
    ParaText = __that.ParaText;
    IndexMap = __that.IndexMap;
    MirroredBits = __that.MirroredBits;
    ParaLen = __that.ParaLen;
    Index = __that.Index;
    VIndex = __that.VIndex;
    Scaleform_Render_Text_Paragraph_CharacterInfo_operator_assign(&PlaceHolder, &__that.PlaceHolder);
    return *this;
}
}
}
}
}   // namespace ns_Scaleform_Render_Text_RightToLeftIterator_operator_assign

// @f4 0x142283790  Scaleform/render/text/Text_DocView.cpp:752
namespace ns_Scaleform_Render_Text_RightToLeftIterator_operator_mul {
namespace Scaleform
{
    // src: Scaleform SDK (MemoryHeap; only the slots up to Free)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena();
        virtual void DestroyArena();
        virtual bool ArenaIsEmpty();
        virtual MemoryHeap* CreateHeap();
        virtual void SetLimitHandler();
        virtual void SetLimit();
        virtual void AddRef();
        virtual void Release();
        virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info);
        virtual void* Alloc(unsigned __int64 size, const void* info);
        virtual void* Realloc(void* oldPtr, unsigned __int64 newSize);
        virtual void Free(void* ptr);
    };
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform
{
    // src: Scaleform SDK (Ptr<C>, reduced)
    template <class C>
    class Ptr
    {
    public:
        __forceinline Ptr& operator=(C* pobj)
        {
            if (pobj)
                pobj->AddRef();
            if (pObject)
                pObject->Release();
            pObject = pobj;
            return *this;
        }

        C* pObject;
    };

namespace Render
{
namespace Text
{
    // src: PC_PDB_2019 (Scaleform::Render::Text::TextFormat, reduced): non-thread-safe reference count at +8
    class TextFormat
    {
    public:
        ~TextFormat();

        static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }

        void AddRef() { ++RefCount; }
        __forceinline void Release()
        {
            if (--RefCount == 0)
                delete this;
        }

        void* pAllocator;   // 00
        int RefCount;       // 08
    };

    // src: PC_PDB_2019 (Scaleform::Render::Text::Paragraph, reduced)
    class Paragraph
    {
    public:
        // src: PC_PDB_2019 (Paragraph::CharacterInfo)
        struct CharacterInfo
        {
            Ptr<TextFormat> pFormat;      // 00
            unsigned __int64 Index;       // 08
            wchar_t Character;            // 10
        };

        TextFormat* GetTextFormatPtr(unsigned __int64 index) const;
    };

    // src: PC_PDB_2019 (Scaleform::Render::Text::RightToLeftIterator)
    class RightToLeftIterator
    {
    public:
        Paragraph::CharacterInfo& operator*();

        const Paragraph* pParagraph;            // 00
        const wchar_t* ParaText;                // 08
        const unsigned int* IndexMap;           // 10
        const bool* MirroredBits;               // 18
        unsigned int ParaLen;                   // 20
        int Index;                              // 24
        unsigned int VIndex;                    // 28
        Paragraph::CharacterInfo PlaceHolder;   // 30
    };

    // src: PC_PDB_2019 0x142283790 (Scaleform/Render/Text/Text_DocView.cpp)
    Paragraph::CharacterInfo& RightToLeftIterator::operator*()
    {
        if (Index >= 0) {
            PlaceHolder.Character = ParaText[Index];
            PlaceHolder.Index = VIndex;
            PlaceHolder.pFormat = pParagraph->GetTextFormatPtr(IndexMap[Index]);
        } else {
            PlaceHolder.Character = 0;
            PlaceHolder.Index = 0;
            PlaceHolder.pFormat = 0;
        }
        return PlaceHolder;
    }
}
}
}
}   // namespace ns_Scaleform_Render_Text_RightToLeftIterator_operator_mul

// @f4 0x142283970  Scaleform/render/text/Text_DocView.cpp:910
namespace ns_Scaleform_Render_Text_GFxLineCursor_operator_add_assign {
namespace Scaleform {
namespace Render {
namespace Text {

class CompositionStringBase {
public:
    virtual ~CompositionStringBase();
    virtual uint64_t GetPosition() const = 0;
    virtual uint64_t GetLength() const = 0;
};

class Paragraph {
public:
    class CharactersIterator {
    public:
        void* pParagraph;
        void* pTextPos;
        void* pFormatPos;
        void* pCurFormat;
        uint64_t CurTextIndex;
        uint64_t FormatRunLen;
        uint64_t FormatRunPos;
        uint64_t CurIndex;

        void operator+=(uint64_t n);
    };

    uint64_t pVtableOrBase;
    uint64_t Field08;
    uint64_t Field10;
    uint64_t Field18;
    uint64_t Field20;
    uint64_t Field28;
    uint64_t Field30;
    uint64_t StartIndex;
};

class RightToLeftIterator {
public:
    uint64_t Field00;
    uint64_t Field08;
    uint64_t Field10;
    uint64_t Field18;
    uint32_t Field20;
    int32_t CurIndex;
    uint32_t CurOffset;
    uint32_t Field2C;
    uint64_t Field30;
    uint64_t Field38;
    uint64_t Field40;

    void operator+=(unsigned int n) {
        if (CurIndex >= 0) {
            CurIndex -= static_cast<int32_t>(n);
            CurOffset += n;
        }
    }
};

class GFxLineCursor {
public:
    void operator+=(unsigned int n);

private:
    void* pPrevGrec;
    void* pLastFont;
    uint32_t LastCharCode;
    uint32_t LastGlyphIndex;
    float LastAdvance;
    int32_t LastGlyphWidth;
    int32_t FirstGlyphWidth;
    uint32_t LastColor;
    CompositionStringBase* pComposStr;
    uint64_t ComposStrPosition;
    uint64_t ComposStrLength;
    uint64_t ComposStrCurPos;
    void* pDocView;
    const Paragraph* pParagraph;
    int32_t LineWidth;
    int32_t LineWidthWithoutTrailingSpaces;
    uint32_t LineLength;
    float MaxFontAscent;
    float MaxFontDescent;
    float MaxFontLeading;
    Paragraph::CharactersIterator CharIter;
    uint64_t CharInfo0;
    uint64_t CharInfo1;
    uint64_t CharInfo2;
    int32_t Indent;
    int32_t LeftMargin;
    int32_t RightMargin;
    uint32_t MarginPad;
    uint64_t GlyphIns0;
    uint64_t GlyphIns1;
    uint64_t GlyphIns2;
    uint64_t GlyphIns3;
    uint32_t NumOfSpaces;
    uint32_t NumOfTrailingSpaces;
    float FontScaleFactor;
    uint32_t ScalePad;
    RightToLeftIterator RLCharIter;
    bool RightToLeft;
    bool LastKerning;
    bool LineHasNewLine;
    uint64_t NumChars;
};

// src: PC_PDB_2019 0x142283970
void GFxLineCursor::operator+=(unsigned int n) {
    if (pComposStr && pComposStr->GetLength() != 0) {
        uint64_t curPos = pParagraph->StartIndex + CharIter.CurIndex;
        if (curPos <= pComposStr->GetPosition()) {
            uint64_t count = n;
            uint64_t origN = n;
            if (curPos + count >= pComposStr->GetPosition()) {
                uint64_t diff = pComposStr->GetPosition() - curPos;
                if (diff < count) {
                    count = diff;
                }
                uint64_t newComposPos = ComposStrCurPos + (origN - count);
                if (newComposPos > pComposStr->GetLength()) {
                    count = ComposStrCurPos + origN - pComposStr->GetLength();
                    uint64_t composLen = pComposStr->GetLength();
                    NumChars += composLen;
                    ComposStrCurPos = composLen;
                } else {
                    ComposStrCurPos = newComposPos;
                    NumChars += origN - count;
                }
                n = static_cast<unsigned int>(count);
            }
        }
    }

    if (n != 0) {
        uint64_t delta = n;
        if (!RightToLeft) {
            CharIter += delta;
            NumChars += delta;
            return;
        }
        RLCharIter += static_cast<unsigned int>(delta);
        NumChars += delta;
    }
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_GFxLineCursor_operator_add_assign

// @f4 0x142283ad0
namespace ns_Scaleform_Render_Text_ParagraphFormatter_TreatBidirectionalTextInLine_FormatDataEntry_vector_deleting_dtor {
// Scaleform release helpers and the aligned block allocator used by this destructor.
extern "C" void Scaleform_RefCountNTSImpl_Release(void* object);   // Scaleform::RefCountNTSImpl::Release
extern "C" void Scaleform_RefCountImpl_Release(void* object);   // Scaleform::RefCountVImpl::Release
extern "C" void operator_delete_BGSAIWorldLocation(void* block);    // operator delete

// src: PDB 1.10.155
struct FormatDataEntry_ {
    void* reserved00;
    void* pFont;
    void* pImage;
    void* reserved18;
}; // 0x20 bytes

// src: reasoned
struct FormatDataHeader_ {
    int count;
    int reserved04;
};

void* Scaleform_Render_Text_ParagraphFormatter_TreatBidirectionalTextInLine_FormatDataEntry_vector_deleting_dtor(FormatDataEntry_* object, unsigned int flags) // src: PC_PDB_2019 0x142283ad0
{
    unsigned int bits = flags;
    if ((bits & 2) != 0)
    {
        FormatDataHeader_* header = reinterpret_cast<FormatDataHeader_*>(
            reinterpret_cast<char*>(object) - 8);
        char* block = reinterpret_cast<char*>(header);
        int count = header->count;
        __int64 entryOffset = static_cast<__int64>(count) * 32 + 8;
        if (--count >= 0)
        {
            void** cursor = reinterpret_cast<void**>(
                reinterpret_cast<char*>(object) + entryOffset);
            do
            {
                void* image = cursor[-3];
                cursor -= 4;
                if (image)
                    Scaleform_RefCountNTSImpl_Release(image);
                if (*cursor)
                    Scaleform_RefCountImpl_Release(*cursor);
            } while (--count >= 0);
        }
        if ((bits & 1) != 0)
            operator_delete_BGSAIWorldLocation(block);
        return block;
    }

    void* image = object->pImage;
    if (image)
        Scaleform_RefCountNTSImpl_Release(image);
    void* font = object->pFont;
    if (font)
        Scaleform_RefCountImpl_Release(font);
    if ((bits & 1) != 0)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormatter_TreatBidirectionalTextInLine_FormatDataEntry_vector_deleting_dtor

// @f4 0x142283ba0
namespace ns_Scaleform_HashNode_scalar_deleting_dtor_TextFormat {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_RefCountImpl_Release(void*, int);

void* Scaleform_HashNode_scalar_deleting_dtor_TextFormat(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m8, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_HashNode_scalar_deleting_dtor_TextFormat

// @f4 0x142283be0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_DocView {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_DocView(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_DocView

// @f4 0x142283c20
namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_TextFilter {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseNTS_scalar_deleting_dtor_TextFilter(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_TextFilter

// @f4 0x142283c60
namespace ns_Scaleform_Render_Text_DocView_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_Text_DocView_dtor(void*, int);

void* Scaleform_Render_Text_DocView_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_Text_DocView_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_DocView_scalar_deleting_dtor

// @f4 0x142283ca0
namespace ns_Scaleform_Render_Text_DocView_DocumentText_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_Text_StyledText_dtor(void*, int);

void* Scaleform_Render_Text_DocView_DocumentText_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_Text_StyledText_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_DocView_DocumentText_scalar_deleting_dtor

// @f4 0x142283ce0
namespace ns_Scaleform_Render_Text_DocView_HighlightDescLoc_scalar_deleting_dtor {
struct MemoryHeap;
struct HighlightDescLoc;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

struct HighlightDescLoc
{
    void* m0; // +0x0
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void* Scaleform_Render_Text_DocView_HighlightDescLoc_scalar_deleting_dtor(HighlightDescLoc* apArg1, int apArg2)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_DocView_HighlightDescLoc_scalar_deleting_dtor

// @f4 0x142283d30
namespace ns_Scaleform_Render_Text_DocView_ImageSubstitutor_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ArrayDataBase_dtor_DocView(void*, int);

void* Scaleform_Render_Text_DocView_ImageSubstitutor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_ArrayDataBase_dtor_DocView(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_DocView_ImageSubstitutor_scalar_deleting_dtor

// @f4 0x142283d70
namespace ns_Scaleform_Render_Text_TextFilter_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_Render_Text_TextFilter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_TextFilter_scalar_deleting_dtor

// @f4 0x142283e30  Scaleform/render/text/Text_DocView.cpp:3375
namespace ns_Scaleform_Render_Text_DocView_AddHighlight {
struct DocView;
struct MemoryHeap;
struct Object3;

struct DocView
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
    bool AddHighlight(void* apArg2);
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free();
    virtual void vf13();
    virtual Object3* vf14(void*, int, void*);
};

struct Object3
{
    uint8_t pad0[0x38];
    unsigned int m38; // +0x38
    unsigned int m3c; // +0x3c
    unsigned short m40; // +0x40
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void* Scaleform_Render_Text_Highlighter_ctor(Object3*);
void* Scaleform_Render_Text_Highlighter_CreateNewHighlighter(void*, void*);

bool DocView::AddHighlight(void* pdesc)
{
    int tmp;
    if (m28 == 0)
    {
        tmp = 0x4a;
        Object3* result = (Object3*)(Scaleform_Memory_pGlobalHeap->vf14(this, 0 + 0x48, &tmp));
        Object3* value4;
        if (result != 0)
        {
            Scaleform_Render_Text_Highlighter_ctor(result);
            result->m38 = 0xbf800000;
            result->m3c = 0xbf800000;
            result->m40 = 0;
            value4 = result;
        }
        else
        {
            value4 = 0;
        }
        m28 = value4;
    }
    void* result3 = Scaleform_Render_Text_Highlighter_CreateNewHighlighter(m28, pdesc);
    return (result3 != 0);
}
}   // namespace ns_Scaleform_Render_Text_DocView_AddHighlight

// @f4 0x142283f10  Scaleform/render/text/Text_DocView.cpp:117
namespace ns_Scaleform_Render_Text_DocView_ImageSubstitutor_AddImageDesc {
namespace Scaleform {

struct ArrayDefaultPolicy;
template <class T, int Stat> struct AllocatorLH;

template <class T, class Allocator, class Policy>
struct ArrayData {
    typedef T ValueType;

    T* Data;
    size_t Size;
    size_t Capacity;
};

template <class Data>
class ArrayBase {
    Data Storage;

public:
    size_t GetSize() const { return Storage.Size; }
    const typename Data::ValueType& operator[](size_t index) const { return Storage.Data[index]; }
    void InsertAt(size_t index, const typename Data::ValueType& value);
};

template <class T, int Stat, class Policy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Stat>, Policy> > {};

template <class T>
class Ptr {
    T* pObject;

public:
    ~Ptr();
};

namespace Alg {
template <class Array, class Value, class Compare>
size_t LowerBoundSliced(const Array& array, size_t first, size_t last, const Value& value,
                        Compare less)
{
    ptrdiff_t count = last - first;
    while (count > 0) {
        const ptrdiff_t half = count >> 1;
        const size_t middle = first + half;
        if (less(array[middle], value)) {
            first = middle + 1;
            count -= half + 1;
        } else {
            count = half;
        }
    }
    return first;
}

template <class Array, class Value, class Compare>
size_t LowerBound(const Array& array, const Value& value, Compare less)
{
    return LowerBoundSliced(array, 0, array.GetSize(), value, less);
}
}

namespace Render {
namespace Text {

struct ImageDesc;

class DocView {
public:
    struct ImageSubstitutor {
        struct Element;
        void AddImageDesc(const Element& element);
        ImageDesc* FindImageDesc(const wchar_t* text, size_t length, size_t* foundLength);

    private:
        ArrayLH<Element, 2, ArrayDefaultPolicy> Elements;
    };
};

struct DocView::ImageSubstitutor::Element {
    wchar_t Text[20];
    Ptr<ImageDesc> Image;
    unsigned char Length;
};

class ImageSubstCmp {
public:
    struct Comparable {
        const wchar_t* Text;
        size_t Length;
    };

    static int StrCompare(const wchar_t* text, size_t length, const wchar_t* other,
                          size_t otherLength, bool prefix)
    {
        int difference;
        if (length) {
            const size_t originalLength = length;
            const size_t originalOtherLength = otherLength;
            int first;
            int second;
            do {
                first = *text++;
                second = *other++;
            } while (--length && first && first == second && --otherLength);

            if (first == second && otherLength && (!prefix || length))
                difference = static_cast<int>(originalLength - originalOtherLength);
            else
                difference = first - second;
        } else {
            difference = -static_cast<int>(otherLength);
        }
        return difference;
    }

    static int InsLess(const DocView::ImageSubstitutor::Element& element, const Comparable& value)
    {
        return -StrCompare(value.Text, value.Length, element.Text, element.Length, true) < 0;
    }
};

// src: PC_PDB_2019 0x142283f10
void DocView::ImageSubstitutor::AddImageDesc(const Element& elem)
{
    if (!FindImageDesc(elem.Text, elem.Length, nullptr)) {
        const ImageSubstCmp::Comparable comparable = {elem.Text, elem.Length};
        const size_t index = Alg::LowerBound(Elements, comparable, ImageSubstCmp::InsLess);
        Elements.InsertAt(index, elem);
    }
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_DocView_ImageSubstitutor_AddImageDesc

// @f4 0x142284040  Scaleform/kernel/sf_allocator.h:200
class AllocatorBase
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void* unknown050(uint64_t count, const uint32_t& flags, uint32_t line);
};

void* Scaleform_AllocatorBaseDH_74_Alloc(const void* object, uint64_t count, const char* file, uint32_t line)
{
    AllocatorBase* allocator = (AllocatorBase*)object;
    uint32_t flags = 0x4a;
    return allocator->unknown050(count, flags, line);
}

// @f4 0x142284070  Scaleform/render/text/Text_DocView.cpp:519
namespace ns_Scaleform_Render_Text_DocView_AppendHtml_char {
// src: PC_PDB_2019 0x142284070

namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID, class Policy = ArrayDefaultPolicy>
class ArrayDH {};

namespace Render {
namespace Text {

class StyleManagerBase;
class TextFormat;
class ParagraphFormat;

class StyledText {
public:
    struct HTMLImageTagInfo {};

protected:
    friend class DocView;
    bool ParseHtml(
        char const* putf8Str,
        unsigned __int64 utf8Len,
        ArrayDH<HTMLImageTagInfo, 2, ArrayDefaultPolicy>* pimgInfoArr = 0,
        bool multiline = true,
        bool condenseWhite = false,
        StyleManagerBase const* pstyleMgr = 0,
        TextFormat const* pdefTextFmt = 0,
        ParagraphFormat const* pdefParaFmt = 0);
};

class DocView {
public:
    enum
    {
        Flags_Multiline = 0x4
    };

    enum
    {
        ViewNotify_TextChange            = 0x2,
        ViewNotify_ScrollingParamsChange = 0x4
    };

    virtual ~DocView();
    virtual void OnDocumentChanged(unsigned int notifyMask);

    void AppendHtml(
        char const* putf8Str,
        unsigned __int64 utf8Len,
        bool condenseWhite,
        ArrayDH<StyledText::HTMLImageTagInfo, 2, ArrayDefaultPolicy>* pimgInfoArr);

    bool IsMultiline() const { return (Flags & Flags_Multiline) != 0; }

protected:
    char pad08[8];
    StyledText* pDocument;
    char pad18[328 - 24];
    unsigned char Flags;
    char pad149[336 - 329];
};

void DocView::AppendHtml(
    char const* putf8Str,
    unsigned __int64 utf8Len,
    bool condenseWhite,
    ArrayDH<StyledText::HTMLImageTagInfo, 2, ArrayDefaultPolicy>* pimgInfoArr)
{
    if (utf8Len == (unsigned __int64)-1)
        utf8Len = strlen(putf8Str);
    pDocument->ParseHtml(putf8Str, utf8Len, pimgInfoArr, IsMultiline(), condenseWhite);
    OnDocumentChanged(ViewNotify_TextChange | ViewNotify_ScrollingParamsChange);
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_DocView_AppendHtml_char

// @f4 0x1422840e0  Scaleform/render/text/Text_DocView.cpp:511
struct DispatchObject
{
    virtual void unk00();
    virtual void unk08(int code);
    uint64_t field08;
    void* target;
    uint8_t unk18[0x130];
    uint8_t flags;
};

int64_t Scaleform_SFwcslen(void* source);
void Scaleform_Render_Text_StyledText_ParseHtml_wchar_t(void* target, void* source, int64_t index, void* arg5, uint8_t bit, uint8_t flag, uint64_t zero1, uint64_t zero2, uint64_t zero3);

void Scaleform_Render_Text_DocView_AppendHtml_wchar_t(DispatchObject* object, void* source, int64_t index, uint8_t flag, void* pimgInfoArr)
{
    if (index == -1)
        index = Scaleform_SFwcslen(source);

    uint8_t bit = (uint8_t)(object->flags >> 2) & 1;
    Scaleform_Render_Text_StyledText_ParseHtml_wchar_t(object->target, source, index, pimgInfoArr, bit, flag, 0, 0, 0);
    object->unk08(6);
}

// @f4 0x142284170  Scaleform/render/text/Text_DocView.cpp:499
namespace ns_Scaleform_Render_Text_DocView_AppendText_char {
namespace Scaleform {
namespace Render {
namespace Text {

class TextFormat;
class ParagraphFormat;

enum NewLinePolicy
{
    NEW_LINE_POLICY_0 = 0,
    NEW_LINE_POLICY_1 = 1
};

class StyledText
{
public:
    uint64_t GetLength() const;
    bool GetTextAndParagraphFormat(TextFormat const** textFormat, ParagraphFormat const** paragraphFormat, uint64_t index);
    uint64_t AppendString(char const* text, uint64_t len, NewLinePolicy policy);
    uint64_t AppendString(char const* text, uint64_t len, NewLinePolicy policy, TextFormat const* textFormat, ParagraphFormat const* paragraphFormat);
};

class DocView_284170
{
public:
    uint8_t pad00[0x10];
    StyledText* pDocument;
    uint8_t pad18[0x133];
    uint8_t FlagsEx;

    void AppendText(char const* putf8Str, unsigned __int64 utf8Len);
};

}
}
}

uint64_t Scaleform_Render_Text_StyledText_GetLength(Scaleform::Render::Text::StyledText* styledText);
bool Scaleform_Render_Text_StyledText_GetTextAndParagraphFormat(Scaleform::Render::Text::StyledText* styledText,
    Scaleform::Render::Text::TextFormat const** textFormat,
    Scaleform::Render::Text::ParagraphFormat const** paragraphFormat,
    uint64_t index);
uint64_t Scaleform_Render_Text_StyledText_AppendString_char(Scaleform::Render::Text::StyledText* styledText, char const* text, uint64_t len,
    Scaleform::Render::Text::NewLinePolicy policy);
uint64_t Scaleform_Render_Text_StyledText_AppendString_char_NewLinePolicy_TextFormat(Scaleform::Render::Text::StyledText* styledText, char const* text, uint64_t len,
    Scaleform::Render::Text::NewLinePolicy policy,
    Scaleform::Render::Text::TextFormat const* textFormat,
    Scaleform::Render::Text::ParagraphFormat const* paragraphFormat);

// src: PC_PDB_2019 0x142284170
void Scaleform::Render::Text::DocView_284170::AppendText(char const* putf8Str, unsigned __int64 utf8Len)
{
    Scaleform::Render::Text::TextFormat const* ptxtfmt;
    Scaleform::Render::Text::ParagraphFormat const* pparafmt;
    uint64_t length = Scaleform_Render_Text_StyledText_GetLength(pDocument);

    if (length != 0 && Scaleform_Render_Text_StyledText_GetTextAndParagraphFormat(pDocument, &ptxtfmt, &pparafmt, length - 1))
    {
        uint64_t textFormat = *(uint64_t*)&ptxtfmt;
        uint64_t paragraphFormat = *(uint64_t*)&pparafmt;
        *(uint64_t*)(uint8_t*)&ptxtfmt = textFormat;
        *(uint64_t*)(uint8_t*)&pparafmt = paragraphFormat;
        Scaleform_Render_Text_StyledText_AppendString_char_NewLinePolicy_TextFormat(pDocument, putf8Str, utf8Len,
            (Scaleform::Render::Text::NewLinePolicy)((~(FlagsEx >> 3)) & 1), ptxtfmt, pparafmt);
    }
    else
    {
        Scaleform_Render_Text_StyledText_AppendString_char(pDocument, putf8Str, utf8Len,
            (Scaleform::Render::Text::NewLinePolicy)((~(FlagsEx >> 3)) & 1));
    }

    void** vtable = *(void***)this;
    ((void (__fastcall *)(DocView_284170*, int))vtable[1])(this, 6);
}
}   // namespace ns_Scaleform_Render_Text_DocView_AppendText_char

// @f4 0x142284230  Scaleform/render/text/Text_DocView.cpp:487
namespace ns_Scaleform_Render_Text_DocView_AppendText_wchar_t {
// src: PC_PDB_2019 0x142284230
// Scaleform::Render::Text::DocView::AppendText: append a string using the formats of the document's last character
// (when there is one), then tell the view the text changed.

namespace Scaleform {
namespace Render {
namespace Text {

class TextFormat;
class ParagraphFormat;

class StyledText
{
public:
    enum NewLinePolicy
    {
        NLP_ReplaceCRLF,
        NLP_CompressCRLF
    };

    unsigned __int64 GetLength() const;
    bool GetTextAndParagraphFormat(const TextFormat** ppdestTextFmt, const ParagraphFormat** ppdestParaFmt,
        unsigned __int64 pos);
    unsigned __int64 AppendString(const wchar_t* pstr, unsigned __int64 length, NewLinePolicy newLinePolicy);
    unsigned __int64 AppendString(const wchar_t* pstr, unsigned __int64 length, NewLinePolicy newLinePolicy,
        const TextFormat* pdefTextFmt, const ParagraphFormat* pdefParaFmt);
};

class DocView
{
public:
    class DocumentText : public StyledText
    {
    };

    enum ViewNotificationMasks
    {
        ViewNotify_SignificantTextChange = 0x2,
        ViewNotify_TextChange = 0x4
    };

    enum RTFlagsType
    {
        RTFlags_ReplaceCRLF = 0x8
    };

    virtual ~DocView();
    virtual void OnDocumentChanged(unsigned notifyMask);

    StyledText::NewLinePolicy GetNewLinePolicy() const
    {
        return (RTFlags & RTFlags_ReplaceCRLF) ? StyledText::NLP_ReplaceCRLF : StyledText::NLP_CompressCRLF;
    }

    void AppendText(const wchar_t* pwStr, unsigned __int64 strLen);

    int RefCount;                   // 08 (RefCountImpl)
    DocumentText* pDocument;        // 10 (Ptr<DocumentText>)
    char Fields18[0x14b - 0x18];
    unsigned char RTFlags;          // 14B
};

void DocView::AppendText(const wchar_t* pwStr, unsigned __int64 strLen)
{
    const TextFormat* ptxtfmt;
    const ParagraphFormat* pparafmt;
    unsigned __int64 len = pDocument->GetLength();
    if (len > 0 && pDocument->GetTextAndParagraphFormat(&ptxtfmt, &pparafmt, len - 1))
        pDocument->AppendString(pwStr, strLen, GetNewLinePolicy(), ptxtfmt, pparafmt);
    else
        pDocument->AppendString(pwStr, strLen, GetNewLinePolicy());
    OnDocumentChanged(ViewNotify_SignificantTextChange | ViewNotify_TextChange);
}

}
}
}
}   // namespace ns_Scaleform_Render_Text_DocView_AppendText_wchar_t

// @f4 0x1422842f0  Scaleform/render/text/Text_LineBuffer.h:738
namespace ns_Scaleform_Render_Text_LineBuffer_Line_Begin_Text_DocView {
namespace Scaleform { namespace Render { namespace Text {
class LineBuffer {
public:
    union FormatDataEntry { void* pFont; void* pFormat; };
    class GlyphIterator {
    public:
        GlyphIterator(void* pglyphs, unsigned glyphsCount, FormatDataEntry* pfmtData);
        uint64_t m_data[8];
    };
    class Line {
    public:
        bool IsData8() const { return ((Flags >> 31) & 1) != 0; }
        unsigned GetNumGlyphs() const { return IsData8() ? Data8.GlyphsCount : Data32.GlyphsCount; }
        void* GetGlyphs() const { return IsData8() ? (void*)Data8.Glyphs : (void*)Data32.Glyphs; }
        FormatDataEntry* GetFormatData() const;
        GlyphIterator Begin() const;
        unsigned Flags;   // 00
        union {
            struct { unsigned GlyphsCount; uint8_t pad[0x22]; uint8_t Glyphs[1]; } Data32;   // count 04, glyphs 2a
            struct { uint8_t pad[0x18]; uint8_t GlyphsCount; uint8_t pad2; uint8_t Glyphs[1]; } Data8;   // count 1c, glyphs 1e
        };
    };
};
}}}

using namespace Scaleform::Render::Text;

// src: PC_PDB_2019 0x1422842f0
LineBuffer::GlyphIterator LineBuffer::Line::Begin() const {
    unsigned numGlyphs = GetNumGlyphs();
    void* pglyphs = GetGlyphs();
    return GlyphIterator(pglyphs, numGlyphs, GetFormatData());
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_Line_Begin_Text_DocView

// @f4 0x1422843a0  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_TextFormat {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_FontHandle(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_TextFormat(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_FontHandle(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_FontHandle(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_TextFormat

// @f4 0x1422843f0  Scaleform/render/text/Text_LineBuffer.h:1110
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_Text_LineBuffer_CheckIntegrity() {
}

// @f4 0x142284660  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_FontHandle {
// src: PC_PDB_2019 0x142284660
// Scaleform HashSetBase<HashNode<const TextFormat*, Ptr<FontHandle>>>::Clear: drops the font handles of all used
// entries, marks them empty, frees the table through the global heap and leaves the set without a table.

namespace Scaleform
{
namespace Render
{
namespace Text
{
class TextFormat;

class FontHandle
{
public:
    void Scaleform_RefCountImpl_Release();   // drops a reference (not bound to its name)
};
}
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Scaleform_RefCountImpl_Release();
    }

    C* pObject;
};

template <class C>
class IdentityHash
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
    };

    C First;
    U Second;
};

class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

template <class T, int SID>
struct AllocatorDH
{
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    void Clear();

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef HashNode<const Render::Text::TextFormat*, Ptr<Render::Text::FontHandle>, IdentityHash<const Render::Text::TextFormat*> > SetC;
typedef SetC::NodeHashF SetHashF;
typedef SetC::NodeAltHashF SetAltHashF;
typedef AllocatorDH<SetC, 2> SetAllocator;
typedef HashsetNodeEntry<SetC, SetHashF> SetEntry;

template <>
void HashSetBase<SetC, SetHashF, SetAltHashF, SetAllocator, SetEntry>::Clear()
{
    if (pTable)
    {
        unsigned __int64 i, n = pTable->SizeMask;
        for (i = 0; i <= n; i++)
        {
            SetEntry* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        SetAllocator::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSetBase_Clear_FontHandle

// @f4 0x1422846f0  Scaleform/kernel/sf_hash.h:1209
namespace ns_Scaleform_HashsetNodeEntry_Clear_TextFormat {
struct Object;

struct Object
{
    __int64 m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

void Scaleform_RefCountImpl_Release(void*);

void Scaleform_HashsetNodeEntry_Clear_TextFormat(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m10);
    }
    apArg1->m0 = -2;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_Clear_TextFormat

// @f4 0x1422847a0  Scaleform/render/text/Text_DocView.h:488
namespace ns_Scaleform_Render_Text_DocView_ClearImageSubstitutor {
namespace Scaleform
{
	class MemoryHeap
	{
	public:
		virtual ~MemoryHeap();
		virtual void V01();
		virtual void V02();
		virtual void V03();
		virtual void V04();
		virtual void V05();
		virtual void V06();
		virtual void V07();
		virtual void V08();
		virtual void V09();
		virtual void* Alloc(size_t aSize, const void* apInfo);
		virtual void* Realloc(void* apOld, size_t aNewSize);
		virtual void Free(void* apMem);
	};

	extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

	template <class T, int Stat>
	struct AllocatorLH
	{
	};

	struct ArrayDefaultPolicy
	{
		size_t Capacity;
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase
	{
		~ArrayDataBase();

		T* Data;
		size_t Size;
		SizePolicy Policy;
	};

	namespace Render
	{
		namespace Text
		{
			class DocView
			{
			public:
				struct ImageSubstitutor
				{
					struct Element
					{
						void* pImageDesc;
						uint64_t SubString;
					};

					static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }

					ArrayDataBase<Element, AllocatorLH<Element, 2>, ArrayDefaultPolicy> Elements;
				};

				void ClearImageSubstitutor();

				const void* const* vtable;
				volatile int RefCount;
				void* pDocument;
				void* pFontManager;
				void* pDocumentListener;
				void* pHighlight;
				ImageSubstitutor* pImageSubstitutor;
			};

			// src: PC_PDB_2019 0x1422847a0
			void DocView::ClearImageSubstitutor()
			{
				delete pImageSubstitutor;
				pImageSubstitutor = 0;
			}
		}
	}
}
}   // namespace ns_Scaleform_Render_Text_DocView_ClearImageSubstitutor

// @f4 0x142284870  Scaleform/render/text/Text_DocView.cpp:2874
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct DocViewLayout
{
    uint8_t unknown000[0x148];
    uint8_t Flags;
    uint8_t unknown149[2];
    uint8_t RTFlags;
};

void Scaleform_Render_Text_DocView_ClearWordWrap(DocViewLayout* object)
{
    uint8_t flags = object->Flags;
    if ((flags & 8) != 0)
    {
        object->Flags = flags & 0xf7;
        object->RTFlags |= 2;
    }
}

// @f4 0x142284890  Scaleform/render/text/Text_DocView.cpp:540
namespace ns_Scaleform_Render_Text_DocView_Close {
// src: PC_PDB_2019 0x142284890

extern "C" void Scaleform_RefCountImpl_Release(void*);

namespace Scaleform {

class RefCountNTSImpl {
public:
    void Release() const;
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr() : pObject(0) {}
    Ptr(T* p) : pObject(p) {}

    void Clear() {
        if (pObject)
            pObject->Release();
        pObject = 0;
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* GetPtr() const { return pObject; }
    bool operator!() const { return pObject == 0; }
};

namespace Render {
namespace Text {

class LineBuffer {
public:
    struct LineArray {
        void* Data;
        unsigned int Size;
        unsigned int Capacity;
    } Lines;
    char pad[0x44 - sizeof(LineArray)];
    unsigned char DummyLineFlag;
    char pad2[96 - 0x45];

    void RemoveLines(unsigned int start, unsigned int count);

    void Clear() {
        unsigned char& f = DummyLineFlag;
        f |= 1;
        RemoveLines(0, Lines.Size);
    }
};

class FontManagerBase;

class DocView {
public:
    class DocumentText : public RefCountNTSImpl {};
    class DocumentListener : public RefCountNTSImpl {};
    class EditorKitBase {
    public:
        void Release() {
            Scaleform_RefCountImpl_Release(this);
        }
    };

    void* vfptr;
    uint64_t pad08;
    Ptr<DocumentText> pDocument;
    Ptr<FontManagerBase> pFontManager;
    Ptr<DocumentListener> pDocumentListener;
    void* pHighlight;
    void* pImageSubstitutor;
    uint64_t BeginSelection;
    uint64_t EndSelection;
    uint64_t pad48;
    LineBuffer mLineBuffer;
    char ViewRect[16];
    unsigned int TextWidth;
    unsigned int TextHeight;
    unsigned int MaxLength;
    char MaxVScroll[12];
    Ptr<EditorKitBase> pEditorKit;
    char Filter[80];
    void* pLog;
    unsigned long BorderColor;
    unsigned long BackgroundColor;
    unsigned short FormatCounter;
    unsigned short FontScaleFactor;
    float Outline;
    unsigned char Flags;
    unsigned char AlignProps;
    unsigned char FlagsEx;
    unsigned char RTFlags;
    char padEnd[4];

    void Close();
};

void DocView::Close() {
    if (!pDocument)
        return;

    pDocument.Clear();
    pDocumentListener.Clear();
    pEditorKit.Clear();
    mLineBuffer.Clear();
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_DocView_Close

// @f4 0x142284980  Scaleform/render/text/Text_DocView.cpp:552
namespace ns_Scaleform_Render_Text_DocView_ContainsNonLeftAlignment {
// src: PC_PDB_2019 0x142284980
// Walks the document's lines and reports the first one that is not left-aligned.

namespace Scaleform
{
	namespace Render
	{
		namespace Text
		{
			class Format
			{
			public:
				bool IsNonLeftAligned() const { return (m_usFlags & 0x600) != 0; }

				unsigned char m_unk0[0x22];     // 0x0
				unsigned short m_usFlags;       // 0x22
			};

			class Line
			{
			public:
				unsigned char m_unk0[0x18];     // 0x0
				Format* pFormat;                // 0x18
			};

			class DocView
			{
			public:
				class DocumentText
				{
				public:
					Line* GetLine(unsigned int i) const { return (i < m_uiLineCount) ? m_pLines[i] : 0; }

					unsigned char m_unk0[0x18];     // 0x0
					Line** m_pLines;                // 0x18
					unsigned int m_uiLineCount;     // 0x20
				};

				bool ContainsNonLeftAlignment() const;

			private:
				unsigned char m_unk0[0x10];     // 0x0
				DocumentText* pDocument;        // 0x10
			};

			bool DocView::ContainsNonLeftAlignment() const
			{
				unsigned int uiCount = pDocument->m_uiLineCount;
				unsigned int i = 0;

				while (i < uiCount)
				{
					Line* pLine = pDocument->GetLine(i);

					if (pLine->pFormat->IsNonLeftAligned())
						return true;

					i++;
				}

				return false;
			}
		}
	}
}
}   // namespace ns_Scaleform_Render_Text_DocView_ContainsNonLeftAlignment

// @f4 0x1422849d0  Scaleform/render/render_types2d.h:492
namespace ns_Scaleform_Render_Rect_float_Contract_Text_DocView {
struct Object
{
    float left;
    float top;
    float right;
    float bottom;
};

Object* Scaleform_Render_Rect_float_Contract(Object* rect, float val)
{
    rect->left = rect->left + val;
    rect->right = rect->right - val;
    rect->top = rect->top + val;
    rect->bottom = rect->bottom - val;
    return rect;
}
}   // namespace ns_Scaleform_Render_Rect_float_Contract_Text_DocView

// @f4 0x142284a10  Scaleform/render/render_types2d.h:491
namespace ns_Scaleform_Render_Rect_float_Contract_Text_DocView_2 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Rect
{
public:
    // Moves each edge inwards by the given amount.
    // src: PC_PDB_2019 0x142284a10
    Rect& Contract(T l, T t, T r, T b)
    {
        x2 -= r;
        x1 += l;
        y1 += t;
        y2 -= b;
        return *this;
    }

    T x1;
    T y1;
    T x2;
    T y2;
};

template Rect<float>& Rect<float>::Contract(float l, float t, float r, float b);

}
}
}   // namespace ns_Scaleform_Render_Rect_float_Contract_Text_DocView_2

// @f4 0x142284a50  Scaleform/kernel/sf_allocator.h:377
void* memmove_2(void* dest, const void* src, size_t count);

void* Scaleform_ConstructorMov_CopyArrayBackward_Render(void* dest, const void* src, size_t count)
{
    return memmove_2(dest, src, count * 0x38);
}

// @f4 0x142284a60  Scaleform/kernel/sf_allocator.h:372
void* memmove_2(void* dest, const void* src, size_t count);

void* Scaleform_ConstructorMov_CopyArrayForward_Render(void* dest, const void* src, size_t count)
{
    return memmove_2(dest, src, count * 0x38);
}

// @f4 0x142284a70  Scaleform/render/text/text_fontmanager.h:154
namespace ns_Scaleform_Render_Text_FontManagerBase_CreateFontHandle {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
namespace Render
{
namespace Text
{
struct FontHandle;

class FontManagerBase
{
public:
    struct FontSearchPathInfo;

    virtual void* unknown000(uint32_t flags);
    virtual FontHandle* unknown008(const char* name, uint32_t style, bool allowList, FontSearchPathInfo* searchInfo) = 0;
    virtual FontHandle* unknown010() = 0;
    virtual void unknown018() = 0;
};
}
}
}

Scaleform::Render::Text::FontHandle* Scaleform_Render_Text_FontManagerBase_CreateFontHandle(
    Scaleform::Render::Text::FontManagerBase* object,
    const char* pfontName,
    bool bold,
    bool italic,
    bool device,
    bool allowListOfFonts,
    Scaleform::Render::Text::FontManagerBase::FontSearchPathInfo* searchInfo);

Scaleform::Render::Text::FontHandle* Scaleform_Render_Text_FontManagerBase_CreateFontHandle(
    Scaleform::Render::Text::FontManagerBase* object,
    const char* pfontName,
    bool bold,
    bool italic,
    bool device,
    bool allowListOfFonts,
    Scaleform::Render::Text::FontManagerBase::FontSearchPathInfo* searchInfo)
{
    return object->unknown008(pfontName,
        (bold ? 2 : 0) | (italic ? 1 : 0) | (device ? 0x10 : 0),
        allowListOfFonts, searchInfo);
}
}   // namespace ns_Scaleform_Render_Text_FontManagerBase_CreateFontHandle

// @f4 0x142284b40  Scaleform/render/text/Text_DocView.cpp:2630
namespace ns_Scaleform_Render_Text_DocView_CreateVisibleTextLayout {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp, DocView::CreateVisibleTextLayout
// src: PC_PDB_2019 0x142284b40

namespace Scaleform { namespace Render {

struct GlyphParam
{
    void*          pFont;
    unsigned short GlyphIndex;
    unsigned short FontSize;
    unsigned short Flags;
    unsigned short BlurX;
    unsigned short BlurY;
    unsigned short BlurStrength;

    enum FlagsType
    {
        OptRead    = 0x0001,
        AutoFit    = 0x0002,
        FauxBold   = 0x0008,
        FauxItalic = 0x0010,
        BitmapFont = 0x0100,
        OutlineMask= 0xF000
    };
    void Clear() { pFont=0; GlyphIndex=0; FontSize=0; Flags=0; BlurX=0; BlurY=0; BlurStrength=16; }
    void SetOptRead(bool f)       { if(f) Flags |= OptRead;    else Flags &= ~OptRead; }
    void SetAutoFit(bool f)       { if(f) Flags |= AutoFit;    else Flags &= ~AutoFit; }
    void SetStretch(bool f)       { if(f) Flags |= 4;          else Flags &= ~4; }
    void SetFauxBold(bool f)      { if(f) Flags |= FauxBold;   else Flags &= ~FauxBold; }
    void SetFauxItalic(bool f)    { if(f) Flags |= FauxItalic; else Flags &= ~FauxItalic; }
    void SetBitmapFont(bool f)
    {
        if(f)
        {
            Flags |= BitmapFont;
            SetOptRead(true);
            SetAutoFit(false);
            SetStretch(false);
        }
        else
        {
            Flags &= ~BitmapFont;
        }
    }
    void SetOutline(unsigned outline)
    {
        Flags &= ~OutlineMask;
        Flags |= (outline & 0xF) << 12;
    }
};

struct TextFieldParam
{
    GlyphParam   TextParam;
    GlyphParam   ShadowParam;
    unsigned int ShadowColor;
    float        ShadowOffsetX;
    float        ShadowOffsetY;
    void Clear() { TextParam.Clear(); ShadowParam.Clear(); ShadowColor = 0; ShadowOffsetX = 0; ShadowOffsetY = 0; }
    TextFieldParam() { Clear(); }
};

struct RectF
{
    float x1, y1, x2, y2;
    void SetRect(float l, float t, float r, float b) { x1=l; y1=t; x2=r; y2=b; }
    void SetRect(const RectF& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
};

class Color
{
public:
    Color(unsigned raw32) { Raw = raw32; }
    unsigned char GetAlpha() const { return Channels.Alpha; }
private:
    struct Rgb32 { unsigned char Blue, Green, Red, Alpha; };
    union { Rgb32 Channels; unsigned Raw; };
};

class TextLayout
{
public:
    class Builder
    {
    public:
        void SetBackground(unsigned long bkColor, unsigned long brColor);
        void SetBounds(const RectF& b) { Bounds.SetRect(b); }
    private:
        TextFieldParam Param;
        RectF          Bounds;
    };
};

namespace Text {

class CompositionStringBase;

class Highlighter
{
public:
    void UpdateGlyphIndices(const CompositionStringBase* pcs);
    bool IsValid() const { return Valid; }
    void Validate() { Valid = true; }
private:
    char pad[48];
    bool Valid;
};

class EditorKitBase
{
public:
    virtual ~EditorKitBase();
    virtual void AddDrawCursorInfo(TextLayout::Builder& bld);
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual const CompositionStringBase* GetCompositionString();
};

struct TextFilter { char pad[80]; };

void LoadTextFieldParamFromTextFilter(TextFieldParam& params, const TextFilter& filter);

class LineBuffer
{
public:
    void CreateVisibleTextLayout(TextLayout::Builder& bld, const Highlighter* phighlighter, const TextFieldParam& textFieldParam);
private:
    char pad[96];
};

class DocView
{
public:
    void CreateVisibleTextLayout(TextLayout::Builder& bld);
    void Format();

    struct HighlightDescLoc
    {
        Highlighter HighlightManager;
    };

private:
    bool IsBidirectionalTextRTFlagSet() const { return (RTFlags & 0x40) != 0; }
    bool HasEditorKit() const { return pEditorKit != 0; }
    EditorKitBase* GetEditorKit() const { return pEditorKit; }
    bool IsAAForReadability() const { return (Flags & 0x40) != 0; }
    bool IsAutoFit() const { return (Flags & 0x80) != 0; }
    bool IsBitmapFontFlagSet() const { return (RTFlags & 0x20) != 0; }
    bool GetFauxBold() const { return (FlagsEx & 1) != 0; }
    bool GetFauxItalic() const { return (FlagsEx & 2) != 0; }
    float GetOutline() const { return Outline; }
    bool IsReformatReq() const { return (RTFlags & 3) != 0; }
    const RectF& GetViewRect()
    {
        if (IsReformatReq())
        {
            Format();
            RTFlags &= ~3;
        }
        return ViewRect;
    }

    char             pad0[40];
    HighlightDescLoc* pHighlight;
    char             pad1[32];
    LineBuffer       mLineBuffer;
    RectF            ViewRect;
    char             pad2[24];
    EditorKitBase*   pEditorKit;
    TextFilter       Filter;
    char             pad3[8];
    unsigned long    BorderColor;
    unsigned long    BackgroundColor;
    char             pad4[4];
    float            Outline;
    unsigned char    Flags;
    unsigned char    AlignProps;
    unsigned char    FlagsEx;
    unsigned char    RTFlags;
};

void DocView::CreateVisibleTextLayout(TextLayout::Builder& bld)
{
    if (!IsBidirectionalTextRTFlagSet() && pHighlight && !pHighlight->HighlightManager.IsValid())
    {
        pHighlight->HighlightManager.UpdateGlyphIndices
            ((HasEditorKit()) ? GetEditorKit()->GetCompositionString() : 0);
        pHighlight->HighlightManager.Validate();
    }

    TextFieldParam param;
    LoadTextFieldParamFromTextFilter(param, Filter);

    if (IsAAForReadability())
    {
        param.TextParam.SetOptRead(true);
        param.ShadowParam.SetOptRead(true);
    }
    if (IsAutoFit())
    {
        param.TextParam.SetAutoFit(true);
        param.ShadowParam.SetAutoFit(true);
    }
    param.TextParam.SetBitmapFont(IsBitmapFontFlagSet());
    param.TextParam.SetFauxBold(GetFauxBold());
    param.TextParam.SetFauxItalic(GetFauxItalic());
    param.TextParam.SetOutline((unsigned)GetOutline());

    mLineBuffer.CreateVisibleTextLayout(bld,
        (pHighlight && !IsBidirectionalTextRTFlagSet()) ? &pHighlight->HighlightManager : 0,
        param);

    if (Color(BorderColor).GetAlpha() > 0 || Color(BackgroundColor).GetAlpha() > 0)
    {
        bld.SetBackground(BackgroundColor, BorderColor);
    }

    if (pEditorKit)
        pEditorKit->AddDrawCursorInfo(bld);
    bld.SetBounds(GetViewRect());
}

}}}


}   // namespace ns_Scaleform_Render_Text_DocView_CreateVisibleTextLayout

// @f4 0x1422853e0  Scaleform/render/text/Text_DocView.cpp:111
namespace ns_Scaleform_Render_Text_ImageSubstCmp_Equals {
struct FixedWStr {
    unsigned short Data[24]; // +0x00
    unsigned char Len;       // +0x30
};

struct WStrRef {
    const unsigned short* pStr; // +0x00
    unsigned __int64 Len;       // +0x08
};

static inline int CompareWStr2(const unsigned short* s1, unsigned __int64 len1, const unsigned short* s2, unsigned __int64 len2) {
    if (len1) {
        int ilen2 = static_cast<int>(len2);
        int ilen1 = static_cast<int>(len1);
        unsigned int c1, c2;
        do {
            c1 = *s1++;
            c2 = *s2++;
            --len1;
        } while (len1 && c1 && c1 == c2 && --len2);
        if (c1 == c2 && len2)
            return ilen1 - ilen2;
        return static_cast<int>(c1) - static_cast<int>(c2);
    }
    return -static_cast<int>(len2);
}

int EqualWStr(const FixedWStr& p1, const WStrRef& p2) {
    return CompareWStr2(p2.pStr, p2.Len, p1.Data, p1.Len) == 0;
}
}   // namespace ns_Scaleform_Render_Text_ImageSubstCmp_Equals

// @f4 0x142285fd0  Scaleform/render/text/Text_DocView.cpp:131
namespace ns_Scaleform_Render_Text_DocView_ImageSubstitutor_FindImageDesc {
// src: PC_PDB_2019 0x142285fd0
// Scaleform::Render::Text::DocView::ImageSubstitutor::FindImageDesc

namespace Scaleform {
namespace Render {
namespace Text {

struct ImageDesc;

namespace DocView {

struct ImageSubstitutor {
    struct Element {
        wchar_t SubString[20];
        ImageDesc* pImageDesc;
        unsigned char SubStringLen;
    };

    struct ElementArray {
        Element* Data;
        unsigned __int64 Size;
        unsigned __int64 Policy;
    };

    ElementArray Elements;

    // Compares the text (limited to n1 characters) with a substring of n2 characters.
    static int CompareSubString(const wchar_t* p1, unsigned __int64 n1, const wchar_t* p2, unsigned __int64 n2)
    {
        int r;
        unsigned __int64 a = n1;
        unsigned __int64 len = n2;
        if (n1 != 0) {
            unsigned __int64 total = len;
            int c1, c2;
            do {
                c1 = *p1++;
                c2 = *p2++;
                if (--a == 0 || c1 == 0 || c1 != c2) break;
            } while (--len != 0);
            if (c1 != c2 || len == 0) r = c1 - c2;
            else r = (int)n1 - (int)total;
        } else {
            r = -(int)len;
        }
        return r;
    }

    ImageDesc* FindImageDesc(const wchar_t* pstr, unsigned __int64 maxlen, unsigned __int64* ptextLen);
};

ImageDesc* ImageSubstitutor::FindImageDesc(const wchar_t* pstr, unsigned __int64 maxlen, unsigned __int64* ptextLen)
{
    unsigned __int64 index = 0;
    __int64 count = Elements.Size;
    while (count > 0) {
        __int64 half = count >> 1;
        unsigned __int64 mid = index + half;
        Element& e = Elements.Data[mid];
        if (-CompareSubString(pstr, maxlen, e.SubString, e.SubStringLen) < 0) {
            index = mid + 1;
            count = count - half - 1;
        } else {
            count = half;
        }
    }
    if (index < Elements.Size) {
        Element& e = Elements.Data[index];
        if (CompareSubString(pstr, maxlen, e.SubString, e.SubStringLen) == 0) {
            if (ptextLen) *ptextLen = Elements.Data[index].SubStringLen;
            return Elements.Data[index].pImageDesc;
        }
    }
    return 0;
}

}
}
}
}
}   // namespace ns_Scaleform_Render_Text_DocView_ImageSubstitutor_FindImageDesc

// @f4 0x142286170  Scaleform/render/text/Text_DocView.cpp:2883
namespace ns_Scaleform_Render_Text_DocView_ForceReformat {
struct Object;

struct DocView
{
    uint8_t unk000[0x14b];
    uint8_t Flags;
    bool ForceReformat();
};
void Scaleform_Render_Text_DocView_Format(Object*);

bool DocView::ForceReformat()
{
    if ((Flags & 3) != 0)
    {
        Scaleform_Render_Text_DocView_Format((Object*)this);
        Flags &= 0xfc;
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_Text_DocView_ForceReformat

// @f4 0x1422885d0  Scaleform/kernel/sf_hash.h:1215
namespace ns_Scaleform_HashsetNodeEntry_Free_TextFormat {
struct Object;

struct Object
{
    __int64 m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

void Scaleform_RefCountImpl_Release(void*);

void Scaleform_HashsetNodeEntry_Free_TextFormat(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m10);
    }
    apArg1->m0 = -2;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_Free_TextFormat

// @f4 0x142288610  Scaleform/kernel/sf_hash.h:1349
namespace ns_Scaleform_Hash_Get_TextFormat {
// src: PC_PDB_2019 0x142288610
// Scaleform Hash<const Render::Text::TextFormat*, Ptr<FontHandle>>::Get: looks the text format up (identity
// hash) and returns a pointer to its font handle, or null when it is not in the table.

namespace Scaleform
{
namespace Render
{
namespace Text
{
class TextFormat;
class FontHandle;
}
}

template <class C>
class Ptr
{
public:
    C* pObject;
};

// HashSetBase<...TextFormat...>::findIndexCore<const TextFormat*> (not bound to its name in the symbol map)
__int64 Scaleform_HashSetBase_findIndexCore_HashNode_Render_Text_Text_DocView(const void* apSet, const void* apKey, unsigned __int64 auiHashValue);

template <class C>
class IdentityHash
{
public:
    unsigned __int64 operator()(const C& data) const { return (unsigned __int64)data; }
};

template <class T, int SID>
struct AllocatorDH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return (unsigned __int64)HashF()(data);
        }
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    __int64 NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class K>
    const C* GetAlt(const K& key) const
    {
        const TableType* ptable = pTable;
        if (!ptable)
            return 0;
        __int64 index = Scaleform_HashSetBase_findIndexCore_HashNode_Render_Text_Text_DocView(this, &key, AltHashF()(key) & ptable->SizeMask);
        if (index >= 0)
            return &reinterpret_cast<const Entry*>(ptable + 1)[index].Value;
        return 0;
    }

private:
    const Entry& E(unsigned __int64 index) const { return (pTable + 1)[index]; }

    template <class K>
    __int64 findIndexAlt(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    U* Get(const C& key);

    Container mHash;
};

typedef const Render::Text::TextFormat* MovieDefKey;
typedef Ptr<Render::Text::FontHandle> LoadedInfo;
typedef HashNode<MovieDefKey, LoadedInfo, IdentityHash<MovieDefKey> > LoadedNode;
typedef HashsetNodeEntry<LoadedNode, LoadedNode::NodeHashF> LoadedEntry;
typedef HashSet<LoadedNode, LoadedNode::NodeHashF, LoadedNode::NodeAltHashF, AllocatorDH<MovieDefKey, 74>, LoadedEntry>
    LoadedSet;

template <>
LoadedInfo* Hash<MovieDefKey, LoadedInfo, IdentityHash<MovieDefKey>, AllocatorDH<MovieDefKey, 74>, LoadedNode,
                 LoadedEntry, LoadedSet>::Get(const MovieDefKey& key)
{
    const LoadedNode* p = mHash.GetAlt(key);
    if (p)
        return const_cast<LoadedInfo*>(&p->Second);
    return 0;
}
}
}   // namespace ns_Scaleform_Hash_Get_TextFormat

// @f4 0x142288660  Scaleform/render/text/Text_DocView.cpp:1318
extern float real_3d4ccccd;
extern float real_3f800000;

struct SubA_142288660
{
    uint8_t unk00[0x46];
    uint16_t unk46;
};

struct SubB_142288660
{
    uint8_t unk00[0x28];
    float unk28;
};

struct SubC_142288660
{
    uint8_t unk00[0x142];
    uint16_t unk142;
    uint8_t unk144[0x14b - 0x144];
    uint8_t unk14b;
};

struct Obj_142288660
{
    SubC_142288660* unk00;
    uint8_t unk08[0x198 - 0x08];
    SubA_142288660* unk198;
    uint8_t unk1a0[0x1a8 - 0x1a0];
    SubB_142288660* unk1a8;
};

float Scaleform_Render_Text_ParagraphFormatter_GetActualFontSize(Obj_142288660* obj)
{
    float scale = real_3d4ccccd;
    float result = (float)(int)obj->unk198->unk46 * scale;
    float factor = obj->unk1a8->unk28;
    if (factor != real_3f800000)
        result *= factor;
    if ((obj->unk00->unk14b & 4) != 0)
        result *= (float)(int)obj->unk00->unk142 * scale;
    return result;
}

// @f4 0x1422886c0  Scaleform/render/text/Text_LineBuffer.h:293
namespace ns_Scaleform_Render_Text_LineBuffer_GlyphEntry_GetAdvance {
// src: PC_PDB_2019 0x1422886c0

namespace Scaleform
{
namespace Render
{
namespace Text
{
class LineBuffer
{
public:
    class GlyphEntry
    {
    public:
        int GetAdvance() const;

        unsigned short Index;
        unsigned short Advance;
        unsigned short LenAndFontSize;
        unsigned short Flags;
    };
};

int LineBuffer::GlyphEntry::GetAdvance() const
{
    bool neg = (Flags >> 6) & 1;
    if (neg)
        return -(int)Advance;
    return Advance;
}
}
}
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_GlyphEntry_GetAdvance

// @f4 0x1422886e0  Scaleform/render/text/Text_DocView.h:634
namespace ns_Scaleform_Render_Text_DocView_GetAlignment {
struct DocView;

struct DocView
{
    uint8_t pad0[0x149];
    unsigned char m149; // +0x149
    int GetAlignment();
};


int DocView::GetAlignment()
{
    return m149 & 3;
}
}   // namespace ns_Scaleform_Render_Text_DocView_GetAlignment

// @f4 0x1422886f0  Scaleform/render/text/Text_LineBuffer.h:695
struct UnkObject_1422886f0 {
    uint32_t flags;
};

uint32_t Scaleform_Render_Text_LineBuffer_Line_GetAlignment(UnkObject_1422886f0* obj)
{
    return (obj->flags >> 0x1b) & 3;
}

// @f4 0x142288700  Scaleform/render/text/Text_DocView.h:317
namespace ns_Scaleform_Render_Text_DocView_GetAllocator {
struct DocView;

struct DocView
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void GetAllocator();
};

void Scaleform_Render_Text_StyledText_GetAllocator(void*);

void DocView::GetAllocator()
{
    Scaleform_Render_Text_StyledText_GetAllocator(m10);
}
}   // namespace ns_Scaleform_Render_Text_DocView_GetAllocator

// @f4 0x142288710  Scaleform/render/Render_Font.h:298
// Scaleform::Render::Font layout (relevant prefix): Ascent is a float at offset 0x10.
struct FontFields
{
    char     _pad[0x10];
    float    Ascent;
};

// Return the Font's ascent metric.
float Scaleform_Render_Font_GetAscent(const FontFields* thisPtr)
{
    return thisPtr->Ascent;
}

// @f4 0x142288720  Scaleform/render/text/Text_LineBuffer.h:715
struct ValueState_142288720
{
    uint32_t flags;
    uint8_t unk04[0x1a - 0x04];
    uint16_t valueA;
    uint8_t unk1c[0x26 - 0x1c];
    uint16_t valueB;
};

float Scaleform_Render_Text_LineBuffer_Line_GetAscent(const ValueState_142288720* state)
{
    uint32_t shifted = state->flags >> 31;
    if ((uint8_t)shifted & 1)
        return (float)(int)state->valueA;
    return (float)(int)state->valueB;
}

// @f4 0x142288750  Scaleform/render/text/Text_Highlight.h:116
namespace ns_Scaleform_Render_Text_HighlightInfo_GetBackgroundColor {
// src: PC_PDB_2019 0x142288750

namespace Scaleform
{
    namespace Render
    {
        // Stand-in for Scaleform::Render::Color: a 32-bit colour whose
        // default constructor clears every channel.
        class Color
        {
        public:
            struct Rgb32
            {
                uint8_t Red;
                uint8_t Green;
                uint8_t Blue;
                uint8_t Alpha;
            };

            union
            {
                Rgb32 Channels;
                uint32_t Raw;
            };

            Color()
            {
                Channels.Green = 0;
                Channels.Blue = 0;
                Channels.Red = 0;
                Channels.Alpha = 0;
            }

            Color(const Color& other) : Raw(other.Raw) {}
        };

        namespace Text
        {
            // Stand-in for Scaleform::Render::Text::HighlightInfo (16 bytes).
            struct HighlightInfo
            {
                Color BackgroundColor;   // +0x00
                Color TextColor;         // +0x04
                Color UnderlineColor;    // +0x08
                uint8_t Flags;           // +0x0c
                uint8_t pad0D[3];

                Color GetBackgroundColor() const;
            };

            Color HighlightInfo::GetBackgroundColor() const
            {
                Color result = (Flags & 8) ? BackgroundColor : Color();
                return result;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Text_HighlightInfo_GetBackgroundColor

// @f4 0x142288790  Scaleform/render/text/Text_LineBuffer.h:713
struct ValueState_142288790
{
    uint32_t flags;
    uint8_t unk04[0x1a - 0x04];
    uint16_t valueA;
    uint8_t unk1c[0x26 - 0x1c];
    uint16_t valueB;
};

float Scaleform_Render_Text_LineBuffer_Line_GetBaseLineOffset(const ValueState_142288790* state)
{
    uint32_t shifted = state->flags >> 31;
    if ((uint8_t)shifted & 1)
        return (float)(int)state->valueA;
    return (float)(int)state->valueB;
}

// @f4 0x1422887c0  Scaleform/render/text/Text_LineBuffer.h:507
struct Rec1422887c0_1422887c0 {
    uint8_t unk00[0x22];
    uint16_t unk22;
};

float Scaleform_Render_Text_LineBuffer_LineData32_GetBaseLineOffset(Rec1422887c0_1422887c0* self)
{
    return (float)self->unk22;
}

// @f4 0x1422887d0  Scaleform/render/text/Text_LineBuffer.h:600
struct Rec1422887d0_1422887d0 {
    uint8_t unk00[0x16];
    uint16_t unk16;
};

float Scaleform_Render_Text_LineBuffer_LineData8_GetBaseLineOffset(Rec1422887d0_1422887d0* self)
{
    return (float)self->unk16;
}

// @f4 0x1422887e0  Scaleform/render/text/Text_Core.h:126
float Scaleform_Render_Text_ImageDesc_GetBaseLineX(float* param)
{
	return param[6];
}

// @f4 0x1422887f0  Scaleform/render/text/Text_Core.h:127
// Pathing movement parameter block (RTTI: MovementParameters).
class MovementParameters {
public:
    virtual float Scaleform_Render_Text_ImageDesc_GetBaseLineY();

    int uiRefCount;
    int unk0C;
    int MaxRotationSpeedMult_x;
    int MaxRotationSpeedMult_y;
    int MaxRotationSpeedMult_z;
    float fMaxSpeed;
};

// Read-only accessor for the float stored at +0x1c.
float MovementParameters::Scaleform_Render_Text_ImageDesc_GetBaseLineY() {
    return fMaxSpeed;
}

// @f4 0x142288800  Scaleform/render/text/Text_DocView.cpp:3329
namespace ns_Scaleform_Render_Text_DocView_GetBottomVScroll {
namespace Scaleform { namespace Render { namespace Text {

class LineBuffer {
public:
    class Line;
    Line** lines;
    size_t count;
    uint8_t pad10[0x10];
    unsigned int firstVisibleLine;
    uint8_t pad24[0x20];
    uint8_t geometryFlags;
    unsigned int GetVScrollOffsetInFixp() const;
    bool IsLineVisible(unsigned int lineIndex, float offset) const;

    class Iterator {
    public:
        Iterator(const LineBuffer* owner, unsigned int n, float dy)
            : buffer(owner), context(0), index(n), offset(dy), isStatic((owner->geometryFlags & 4) != 0) {}
        bool IsFinished() const {
            return !buffer || index >= buffer->count || static_cast<int>(index) < 0;
        }
        bool IsVisible() const { return isStatic || buffer->IsLineVisible(index, offset); }
        Iterator& operator++() {
            if (index < buffer->count) ++index;
            return *this;
        }
        const LineBuffer* buffer;
        const void* context;
        unsigned int index;
        float offset;
        bool isStatic;
    };
    Iterator BeginVisible() const {
        return Iterator(this, firstVisibleLine, -static_cast<float>(GetVScrollOffsetInFixp()));
    }
};

class DocView {
public:
    uint8_t pad00[0x50];
    LineBuffer mLineBuffer;
    bool ForceReformat();
    unsigned int GetBottomVScroll();
};

// src: PC_PDB_2019 0x142288800
unsigned int DocView::GetBottomVScroll()
{
    ForceReformat();
    LineBuffer::Iterator it = mLineBuffer.BeginVisible();
    unsigned int bottom = 0;
    for (; !it.IsFinished() && it.IsVisible(); ++it)
        bottom = it.index;
    return bottom;
}
}}}
}   // namespace ns_Scaleform_Render_Text_DocView_GetBottomVScroll

// @f4 0x142288e30  Scaleform/render/text/Text_DocView.cpp:2983
namespace ns_Scaleform_Render_Text_DocView_GetCursorPosAtPoint {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp, DocView::GetCursorPosAtPoint
// src: PC_PDB_2019 0x142288e30

namespace Scaleform { namespace Render { namespace Text {

typedef unsigned __int64 UPInt;
typedef __int64          SPInt;

template<class T>
struct RectData
{
    T x1, y1, x2, y2;
};

template<>
struct __declspec(align(16)) RectData<float>
{
    float x1, y1, x2, y2;
};

typedef RectData<float> RectF;

class Line;
class LineBuffer;

class LineBufferIterator
{
    friend class LineBuffer;
    LineBuffer*         pLineBuffer;
    const void*         pHighlight;
    unsigned            CurrentPos;
    float               YOffset;
    bool                StaticText;
public:
    inline LineBufferIterator(LineBuffer& lb, unsigned pos, float yoffset = 0);
    LineBufferIterator() : pLineBuffer(0), pHighlight(0), CurrentPos(0), YOffset(0), StaticText(false) {}
    LineBufferIterator(const LineBufferIterator& it) :
        pLineBuffer(it.pLineBuffer), pHighlight(it.pHighlight), CurrentPos(it.CurrentPos), YOffset(it.YOffset),
        StaticText(it.StaticText) {}
    inline bool IsFinished() const;
    unsigned GetIndex() const { return ((int)CurrentPos >= 0) ? unsigned(CurrentPos) : ~0u; }
    LineBufferIterator operator+(unsigned delta) const { return LineBufferIterator(*pLineBuffer, CurrentPos + delta, YOffset); }
    LineBufferIterator operator-(unsigned delta) const { return LineBufferIterator(*pLineBuffer, CurrentPos - delta, YOffset); }
};

struct LineBufferGeometry
{
    unsigned    FirstVisibleLinePos;
    RectF       VisibleRect;
    unsigned    HScrollOffset;
    enum { Flag_StaticText = 0x04 };
    unsigned char Flags;
    bool IsStaticText() const { return (Flags & Flag_StaticText) != 0; }
};

template<class T>
class ArrayLH
{
public:
    T*    Data;
    UPInt Size;
    UPInt Capacity;
    UPInt GetSize() const { return Size; }
};

class LineBuffer
{
public:
    ArrayLH<Line*>      Lines;
    LineBufferGeometry  Geom;
    char                pad[8];
    unsigned            LastHScrollOffset;

    LineBufferIterator Begin() { return LineBufferIterator(*this, 0); }
    LineBufferIterator Scaleform_Render_Text_LineBuffer_FindLineAtYOffset(float yoff);
    unsigned GetVScrollOffsetInFixp() const;
    unsigned Scaleform_Render_Text_LineBuffer_GetVScrollOffsetInFixp() const;
    unsigned GetSize() const { return (unsigned)Lines.GetSize(); }
    bool IsStaticText() const { return Geom.IsStaticText(); }
};

inline LineBufferIterator::LineBufferIterator(LineBuffer& lb, unsigned pos, float yoffset) :
    pLineBuffer(&lb), pHighlight(0), CurrentPos(pos), YOffset(yoffset), StaticText(lb.IsStaticText()) {}
inline bool LineBufferIterator::IsFinished() const
{
    return !pLineBuffer || CurrentPos >= pLineBuffer->Lines.GetSize() || (int)CurrentPos < 0;
}

class DocView
{
public:
    UPInt GetCursorPosAtPoint(float x, float y);
    void Scaleform_Render_Text_DocView_Format();
    UPInt Scaleform_Render_Text_DocView_GetCursorPosInLineByOffset(unsigned lineIndex, float relativeOffsetX);
    void ForceReformat() { if (RTFlags & 3) { Scaleform_Render_Text_DocView_Format(); RTFlags &= ~3; } }
private:
    char        pad0[80];
    LineBuffer  mLineBuffer;
    RectF       ViewRect;
    char        pad2[331 - 192];
    unsigned char RTFlags;
};

UPInt DocView::GetCursorPosAtPoint(float x, float y)
{
    ForceReformat();
    x -= mLineBuffer.Geom.VisibleRect.x1 - ViewRect.x1;
    y -= mLineBuffer.Geom.VisibleRect.y1 - ViewRect.y1;
    LineBufferIterator it = mLineBuffer.Scaleform_Render_Text_LineBuffer_FindLineAtYOffset(y + mLineBuffer.Scaleform_Render_Text_LineBuffer_GetVScrollOffsetInFixp());
    if (it.IsFinished())
    {
        if (y <= 0)
            it = mLineBuffer.Begin();
        else
            it = mLineBuffer.Begin() + mLineBuffer.GetSize() - 1;
    }
    if (!it.IsFinished())
    {
        return Scaleform_Render_Text_DocView_GetCursorPosInLineByOffset(it.GetIndex(), x);
    }
    return (mLineBuffer.GetSize() == 0) ? 0 : (UPInt)-1;
}

}}}
}   // namespace ns_Scaleform_Render_Text_DocView_GetCursorPosAtPoint

// @f4 0x142288f60  Scaleform/render/text/Text_DocView.cpp:2936
namespace ns_Scaleform_Render_Text_DocView_GetCursorPosInLine {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace Render { namespace Text {
class DocView;
} } }

unsigned __int64 Scaleform_Render_Text_DocView_GetCursorPosInLine(Scaleform::Render::Text::DocView* object, unsigned int offset, float scale);

namespace Scaleform { namespace Render { namespace Text {

class DocView
{
public:
    void Format();
    uint8_t unknown000[0x58];
    uint32_t unknown058;
    uint8_t unknown05c[0xef];
    uint8_t unknown14b;

protected:
    unsigned __int64 GetCursorPosInLineByOffset(unsigned int offset, float scale);

    friend unsigned __int64 ns_Scaleform_Render_Text_DocView_GetCursorPosInLine::Scaleform_Render_Text_DocView_GetCursorPosInLine(DocView* object, unsigned int offset, float scale);
};

} } }

unsigned __int64 Scaleform_Render_Text_DocView_GetCursorPosInLine(Scaleform::Render::Text::DocView* object, unsigned int lineIndex, float x)
{
    if (lineIndex >= object->unknown058)
        return -1;
    if ((object->unknown14b & 3) != 0)
    {
        object->Format();
        object->unknown14b &= 0xfc;
    }
    return object->GetCursorPosInLineByOffset(lineIndex, x);
}
}   // namespace ns_Scaleform_Render_Text_DocView_GetCursorPosInLine

// @f4 0x1422896b0  Scaleform/render/text/Text_DocView.cpp:3318
namespace ns_Scaleform_Render_Text_DocView_GetFirstCharInParagraph {
struct DocView
{
    uint64_t unk00;
    uint64_t pDocument;
    void* data;
    int64_t GetFirstCharInParagraph(void* key);
};

struct Object
{
    uint64_t unk00;
    int32_t count;
};

struct LookupResult
{
    Object* entry;
    int64_t index;
};

void Scaleform_Render_Text_StyledText_GetParagraphByIndex(void* data, LookupResult* result, void* key, int64_t* outOffset);

int64_t DocView::GetFirstCharInParagraph(void* indexOfChar)
{
    LookupResult pit;
    int64_t indexInPara = -1;

    Scaleform_Render_Text_StyledText_GetParagraphByIndex(data, &pit, indexOfChar, &indexInPara);

    if (pit.entry == 0 || pit.index < 0 || pit.index >= (int64_t)pit.entry->count)
        return -1;

    return (int64_t)indexOfChar - indexInPara;
}
}   // namespace ns_Scaleform_Render_Text_DocView_GetFirstCharInParagraph

// @f4 0x142289840  Scaleform/render/text/Text_DocView.cpp:2709
namespace ns_Scaleform_Render_Text_DocView_GetHScrollOffset {
struct DocView
{
    char unk00[0x90];
    uint32_t value;
    char unk94[0x14b - 0x94];
    uint8_t flags;
    uint32_t GetHScrollOffset();
};

void Scaleform_Render_Text_DocView_Format(DocView* object);

uint32_t DocView::GetHScrollOffset()
{
    if ((flags & 3) != 0)
    {
        Scaleform_Render_Text_DocView_Format(this);
        flags &= 0xfc;
    }
    return value;
}
}   // namespace ns_Scaleform_Render_Text_DocView_GetHScrollOffset

// @f4 0x142289900  Scaleform/render/text/Text_LineBuffer.h:724
namespace ns_Scaleform_Render_Text_LineBuffer_Line_GetHeight {
struct Line
{
    uint32_t flags;
    uint8_t unk04[0x16 - 0x04];
    uint16_t shortValue;
    uint32_t longValue;
    uint32_t GetHeight() const;
};

uint32_t Line::GetHeight() const
{
    if ((uint8_t)(flags >> 31) & 1)
        return shortValue;
    return longValue;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_Line_GetHeight

// @f4 0x142289920  Scaleform/render/text/Text_LineBuffer.h:521
namespace ns_Scaleform_Render_Text_LineBuffer_LineData32_GetHeight {
// src: PC_PDB_2019 0x142289920
namespace Scaleform {
namespace Render {
namespace Text {
namespace LineBuffer {
class LineData32 {
public:
    int GetHeight() const;
};
}
}
}
}

int Scaleform::Render::Text::LineBuffer::LineData32::GetHeight() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x14);
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_LineData32_GetHeight

// @f4 0x142289930  Scaleform/render/text/Text_LineBuffer.h:614
namespace ns_Scaleform_Render_Text_LineBuffer_LineData8_GetHeight {
// Object whose 16-bit field at offset 0x12 this getter reads. Only the
// fields up to the accessed offset are laid out here.
class LineData8 {
public:
    unsigned short Scaleform_Render_Text_LineBuffer_LineData8_GetHeight() const;

    void* unk00;
    unsigned int OffsetX;
    unsigned short unk0C;
    unsigned short unk0E;
    unsigned short unk10;
    unsigned short unk12;
};

static_assert(offsetof(LineData8, unk12) == 0x12, "field offset");

// Returns the 16-bit field at offset 0x12, zero-extended.
unsigned short LineData8::Scaleform_Render_Text_LineBuffer_LineData8_GetHeight() const
{
    return unk12;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_LineData8_GetHeight

// @f4 0x142289940  Scaleform/render/text/Text_DocView.cpp:448
namespace ns_Scaleform_Render_Text_DocView_GetHtml {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void Scaleform_Render_Text_StyledText_GetHtml(void*, void*);

void* Scaleform_Render_Text_DocView_GetHtml(Object* apArg1, void* apArg2)
{
    Scaleform_Render_Text_StyledText_GetHtml(apArg1->m10, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_Render_Text_DocView_GetHtml

// @f4 0x142289a40  Scaleform/render/text/Text_DocView.cpp:3102
namespace ns_Scaleform_Render_Text_DocView_GetLineIndexAtPoint {
namespace Scaleform {
namespace Render {
namespace Text {

class LineBuffer
{
public:
    class Line;

    class Iterator
    {
    public:
        Iterator() throw() : pLineBuffer(0), pLine(0), Index(0) {}
        bool IsFinished() const { return !pLineBuffer || Index >= pLineBuffer->LinesSize; }
        unsigned GetIndex() const { return Index; }
        LineBuffer* pLineBuffer;
        Line* pLine;
        unsigned Index;
    };

    Iterator FindLineAtYOffset(float yoffset) throw();
    unsigned GetVScrollOffsetInFixp() const throw();

    Line** LinesData;       // 0x00
    uint64_t LinesSize;     // 0x08
};

class DocView
{
public:
    unsigned int GetLineIndexAtPoint(float x, float y);
    void Format() throw();

    char pad00[0x50];
    LineBuffer mLineBuffer;         // 0x50
    char pad60[0x14b - 0x50 - sizeof(LineBuffer)];
    unsigned char RTFlags;          // 0x14b
};

// src: PC_PDB_2019 0x142289a40
unsigned int DocView::GetLineIndexAtPoint(float x, float y)
{
    if (RTFlags & 3)
    {
        Format();
        RTFlags &= 0xfc;
    }
    LineBuffer::Iterator it = mLineBuffer.FindLineAtYOffset(y + (float)mLineBuffer.GetVScrollOffsetInFixp());
    if (!it.IsFinished())
    {
        int idx = (int)it.GetIndex();
        if (idx >= 0)
            return idx;
    }
    return ~0u;
}

}
}
}
}   // namespace ns_Scaleform_Render_Text_DocView_GetLineIndexAtPoint

// @f4 0x142289ac0  Scaleform/render/text/Text_DocView.cpp:3115
namespace ns_Scaleform_Render_Text_DocView_GetLineIndexOfChar {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace Render { namespace Text {

struct Line
{
    uint8_t unknown000[8];
    uint64_t count;
};

class LineBuffer
{
public:
    class Iterator
    {
    public:
        Line* line;
        uint8_t unknown008[8];
        uint32_t index;
        uint8_t unknown014[0xc];
    };
    Iterator FindLineByTextPos(uint64_t textPos);
    uint8_t unknown000[0x50];
};

class DocView
{
public:
    void Format();
    uint8_t unknown000[0x50];
    LineBuffer lineBuffer;
    uint8_t unknown0a0[0xab];
    uint8_t flags014b;
};

}}}

uint32_t Scaleform_Render_Text_DocView_GetLineIndexOfChar(Scaleform::Render::Text::DocView* object, uint64_t indexOfChar)
{
    if ((object->flags014b & 3) != 0)
    {
        object->Format();
        object->flags014b &= 0xfc;
    }
    Scaleform::Render::Text::LineBuffer::Iterator it = object->lineBuffer.FindLineByTextPos(indexOfChar);
    if (it.line != NULL)
    {
        uint32_t index = it.index;
        if ((uint64_t)index < it.line->count)
        {
            if ((int32_t)index >= 0)
                return index;
        }
    }
    return 0xffffffff;
}
}   // namespace ns_Scaleform_Render_Text_DocView_GetLineIndexOfChar

// @f4 0x142289b20  Scaleform/render/text/Text_DocView.cpp:3139
namespace ns_Scaleform_Render_Text_DocView_GetLineLength {
namespace Scaleform {
namespace Render {
namespace Text {

class LineBuffer {
public:
    struct Line {
        uint32_t sizeAndFlags;
        union {
            struct { uint8_t pad[7]; uint8_t length; } shortLine;
            struct { uint8_t pad[28]; uint32_t length; } longLine;
        };
        enum { Compact = 1 };
        uint8_t HeaderFlags() const { return static_cast<uint8_t>(sizeAndFlags >> 31); }
        bool HasNewLine() const;
        unsigned int GetLength() const {
            return (HeaderFlags() & Compact) ? shortLine.length : longLine.length;
        }
    };
    Line** lines;
    size_t count;
    uint8_t bufferPadding[0x34];
    uint8_t geometryFlags;

    class Iterator {
    public:
        Iterator(LineBuffer* owner, unsigned int lineIndex)
            : buffer(owner), context(0), index(lineIndex), offset(0),
              isStatic(owner && (owner->geometryFlags & 4) != 0)
        {}
        bool IsFinished() const
        {
            return !buffer || index >= buffer->count || static_cast<int>(index) < 0;
        }
        Line* operator->() const { return buffer->lines[index]; }
        LineBuffer* buffer;
        const void* context;
        unsigned int index;
        int offset;
        bool isStatic;
    };
    Iterator GetLine(unsigned int n)
    {
        Iterator it(this, n);
        return Iterator(it);
    }
};

class DocView {
public:
    uint8_t pad00[0x50];
    LineBuffer mLineBuffer;
    uint8_t pad98[0x14b - 0x98];
    uint8_t RTFlags;
    void Format();
    unsigned __int64 GetLineLength(unsigned int lineIndex, bool* phasNewLine);
};

// src: PC_PDB_2019 0x142289b20
unsigned __int64 DocView::GetLineLength(unsigned int lineIndex, bool* phasNewLine)
{
    if (RTFlags & 3) {
        Format();
        RTFlags &= ~3;
    }
    LineBuffer::Iterator it = mLineBuffer.GetLine(lineIndex);
    if (!it.IsFinished()) {
        if (phasNewLine)
            *phasNewLine = it->HasNewLine();
        return it->GetLength();
    }
    if (phasNewLine)
        *phasNewLine = false;
    return static_cast<size_t>(-1);
}
}}}
}   // namespace ns_Scaleform_Render_Text_DocView_GetLineLength

// @f4 0x142289bb0  Scaleform/render/text/Text_DocView.cpp:3189
namespace ns_Scaleform_Render_Text_DocView_GetLineMetrics {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp, DocView::GetLineMetrics
// src: PC_PDB_2019 0x142289bb0

namespace Scaleform { namespace Render { namespace Text {

typedef unsigned __int64 UPInt;

struct LineData32
{
    unsigned          GlyphsCount;
    unsigned          TextPos;
    int               OffsetX, OffsetY;
    unsigned          Width, Height;
    unsigned          ParagraphId;
    unsigned          TextLength;
    unsigned short    ParagraphModId;
    unsigned short    BaseLineOffset;
    short             Leading;
    float GetBaseLineOffset() const { return float(BaseLineOffset); }
    int   GetLeading() const       { return int(Leading); }
    int  GetWidth() const  { return int(Width);  }
    int  GetHeight() const { return int(Height); }
    int  GetOffsetX() const { return OffsetX; }
};

struct LineData8
{
    unsigned        ParagraphId;
    unsigned        TextPosAndLength;
    int             OffsetX, OffsetY;
    unsigned short  Width, Height;
    unsigned short  ParagraphModId;
    unsigned short  BaseLineOffset;
    unsigned char   GlyphsCount;
    signed char     Leading;
    float GetBaseLineOffset() const { return float(BaseLineOffset); }
    int   GetLeading() const       { return int(Leading); }
    int  GetWidth() const  { return int(Width);  }
    int  GetHeight() const { return int(Height); }
    int  GetOffsetX() const { return OffsetX; }
};

class Line
{
    unsigned MemSize;
    union
    {
        LineData32  Data32;
        LineData8   Data8;
    };
public:
    inline bool IsData8() const  { return (MemSize & 0x80000000u) != 0; }
    float GetBaseLineOffset() const         { return (IsData8()) ? Data8.GetBaseLineOffset() : Data32.GetBaseLineOffset(); }
    float GetAscent() const  { return GetBaseLineOffset(); }
    float GetDescent() const { return GetHeight() - GetBaseLineOffset(); }
    int   GetLeading() const       { return (IsData8()) ? Data8.GetLeading() : Data32.GetLeading(); }
    int  GetWidth() const  { return (IsData8()) ? Data8.GetWidth() : Data32.GetWidth(); }
    int  GetHeight() const { return (IsData8()) ? Data8.GetHeight() : Data32.GetHeight(); }
    int  GetOffsetX() const { return (IsData8()) ? Data8.GetOffsetX() : Data32.GetOffsetX(); }
};

class LineBuffer;

class LineBufferIterator
{
    friend class LineBuffer;
    LineBuffer*         pLineBuffer;
    const void*         pHighlight;
    unsigned            CurrentPos;
    float               YOffset;
    bool                StaticText;
    LineBufferIterator(LineBuffer& lb, unsigned pos, float yoffset = 0);
public:
    LineBufferIterator operator+(unsigned delta) const { return LineBufferIterator(*pLineBuffer, CurrentPos + delta, YOffset); }
    inline bool IsFinished() const;
    inline Line& operator*() const;
};

class LineBuffer
{
public:
    Line** Lines;
    UPInt  LinesSize;
    char   pad[80];
    LineBufferIterator Begin();
    Line& operator[](unsigned i) { return *Lines[i]; }
};

inline LineBufferIterator::LineBufferIterator(LineBuffer& lb, unsigned pos, float yoffset) :
    pLineBuffer(&lb), pHighlight(0), CurrentPos(pos), YOffset(yoffset), StaticText(false) {}
inline LineBufferIterator LineBuffer::Begin() { return LineBufferIterator(*this, 0); }
inline bool LineBufferIterator::IsFinished() const
{
    return !pLineBuffer || CurrentPos >= pLineBuffer->LinesSize || (int)CurrentPos < 0;
}
inline Line& LineBufferIterator::operator*() const
{
    return (*pLineBuffer)[CurrentPos];
}

class DocView
{
public:
    struct LineMetrics
    {
        unsigned Width, Height, Ascent, Descent;
        int FirstCharXOff, Leading;
    };
    bool GetLineMetrics(unsigned lineIndex, LineMetrics* pmetrics);
    void Scaleform_Render_Text_DocView_Format();
    void ForceReformat() { if (RTFlags & 3) { Scaleform_Render_Text_DocView_Format(); RTFlags &= ~3; } }
private:
    char        pad0[80];
    LineBuffer  mLineBuffer;
    char        pad2[331 - 80 - sizeof(LineBuffer)];
    unsigned char RTFlags;
};

bool DocView::GetLineMetrics(unsigned lineIndex, LineMetrics* pmetrics)
{
    if (!pmetrics)
        return false;
    ForceReformat();
    LineBufferIterator it = mLineBuffer.Begin() + lineIndex;
    if (!it.IsFinished())
    {
        Line& line = *it;
        pmetrics->Ascent        = (unsigned)line.GetAscent();
        pmetrics->Descent       = (unsigned)line.GetDescent();
        pmetrics->Width         = (unsigned)line.GetWidth();
        pmetrics->Height        = (unsigned)line.GetHeight();
        pmetrics->Leading       = line.GetLeading();
        pmetrics->FirstCharXOff = (int)line.GetOffsetX();
        return true;
    }
    return false;
}

}}}
}   // namespace ns_Scaleform_Render_Text_DocView_GetLineMetrics

// @f4 0x142289ce0  Scaleform/render/text/Text_DocView.cpp:3127
namespace ns_Scaleform_Render_Text_DocView_GetLineOffset {
namespace Scaleform { namespace Render { namespace Text {
class LineBuffer {
public:
    class Line {
    public:
        bool IsData8() const { return ((Flags >> 31) & 1) != 0; }
        unsigned GetTextPos() const {
            if (IsData8()) {
                unsigned pos = TextPos & 0xffffff;
                return (pos == 0xffffff) ? ~0u : pos;
            }
            return TextPos;
        }
        unsigned Flags;
        unsigned pad04;
        unsigned TextPos;   // 08
    };
    size_t GetSize() const { return Size; }
    const Line* operator[](unsigned i) const { return Lines[i]; }
    Line** Lines;
    size_t Size;
};
class DocView {
public:
    void Format();
    size_t GetLineOffset(unsigned lineIndex);
    bool IsReformatReq() const { return (RTFlags & 3) != 0; }
    void ClearReformatReq() { RTFlags &= ~3; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    LineBuffer mLineBuffer;   // 50
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint16_t unk148;
    uint8_t unk14a;
    uint8_t RTFlags;          // 14b
};
}}}

using namespace Scaleform::Render::Text;

// src: PC_PDB_2019 0x142289ce0
size_t DocView::GetLineOffset(unsigned lineIndex) {
    if (IsReformatReq()) {
        Format();
        ClearReformatReq();
    }
    const LineBuffer* plines = &mLineBuffer;
    if (plines && lineIndex < plines->GetSize() && static_cast<int>(lineIndex) >= 0)
        return (*plines)[lineIndex]->GetTextPos();
    return ~static_cast<size_t>(0);
}
}   // namespace ns_Scaleform_Render_Text_DocView_GetLineOffset

// @f4 0x142289d90  Scaleform/render/text/Text_DocView.cpp:3155
namespace ns_Scaleform_Render_Text_DocView_GetLineText {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp, DocView::GetLineText
// src: PC_PDB_2019 0x142289d90

namespace Scaleform { namespace Render { namespace Text {

typedef unsigned __int64 UPInt;

struct LineData32
{
    unsigned          GlyphsCount;
    unsigned          TextPos;
    int               OffsetX, OffsetY;
    unsigned          Width, Height;
    unsigned          ParagraphId;
    unsigned          TextLength;
    unsigned short    ParagraphModId;
    unsigned short    BaseLineOffset;
    short             Leading;
    float GetBaseLineOffset() const { return float(BaseLineOffset); }
    int   GetLeading() const       { return int(Leading); }
    int  GetWidth() const  { return int(Width);  }
    int  GetHeight() const { return int(Height); }
    int  GetOffsetX() const { return OffsetX; }
    unsigned GetTextPos() const { return TextPos; }
    unsigned GetTextLength() const { return TextLength; }
};

struct LineData8
{
    unsigned        ParagraphId;
    unsigned        TextPosAndLength;
    int             OffsetX, OffsetY;
    unsigned short  Width, Height;
    unsigned short  ParagraphModId;
    unsigned short  BaseLineOffset;
    unsigned char   GlyphsCount;
    signed char     Leading;
    float GetBaseLineOffset() const { return float(BaseLineOffset); }
    int   GetLeading() const       { return int(Leading); }
    int  GetWidth() const  { return int(Width);  }
    int  GetHeight() const { return int(Height); }
    int  GetOffsetX() const { return OffsetX; }
    unsigned GetTextPos() const
    {
        unsigned v = TextPosAndLength & 0xFFFFFFu;
        return (v == 0xFFFFFFu) ? ~0u : v;
    }
    unsigned GetTextLength() const { return (TextPosAndLength >> 24) & 0xFF; }
};

class Line
{
    unsigned MemSize;
    union
    {
        LineData32  Data32;
        LineData8   Data8;
    };
public:
    inline bool IsData8() const  { return (MemSize & 0x80000000u) != 0; }
    float GetBaseLineOffset() const         { return (IsData8()) ? Data8.GetBaseLineOffset() : Data32.GetBaseLineOffset(); }
    float GetAscent() const  { return GetBaseLineOffset(); }
    float GetDescent() const { return GetHeight() - GetBaseLineOffset(); }
    int   GetLeading() const       { return (IsData8()) ? Data8.GetLeading() : Data32.GetLeading(); }
    int  GetWidth() const  { return (IsData8()) ? Data8.GetWidth() : Data32.GetWidth(); }
    int  GetHeight() const { return (IsData8()) ? Data8.GetHeight() : Data32.GetHeight(); }
    int  GetOffsetX() const { return (IsData8()) ? Data8.GetOffsetX() : Data32.GetOffsetX(); }
    unsigned GetTextPos() const      { return (IsData8()) ? Data8.GetTextPos() : Data32.GetTextPos(); }
    unsigned GetTextLength() const   { return (IsData8()) ? Data8.GetTextLength() : Data32.GetTextLength(); }
};

class LineBuffer;
typedef long long SPInt;

class LineBufferIterator
{
    friend class LineBuffer;
    LineBuffer*         pLineBuffer;
    const void*         pHighlight;
    unsigned            CurrentPos;
    float               YOffset;
    bool                StaticText;
    LineBufferIterator(LineBuffer& lb, unsigned pos, float yoffset = 0);
public:
    LineBufferIterator operator+(unsigned delta) const { return LineBufferIterator(*pLineBuffer, CurrentPos + delta, YOffset); }
    inline bool IsFinished() const;
    inline Line& operator*() const;
    inline Line* operator->() const;
};

class LineBuffer
{
public:
    Line** Lines;
    UPInt  LinesSize;
    char   pad[80];
    LineBufferIterator Begin();
    Line& operator[](unsigned i) { return *Lines[i]; }
};

inline LineBufferIterator::LineBufferIterator(LineBuffer& lb, unsigned pos, float yoffset) :
    pLineBuffer(&lb), pHighlight(0), CurrentPos(pos), YOffset(yoffset), StaticText(false) {}
inline LineBufferIterator LineBuffer::Begin() { return LineBufferIterator(*this, 0); }
inline bool LineBufferIterator::IsFinished() const
{
    return !pLineBuffer || CurrentPos >= pLineBuffer->LinesSize || (int)CurrentPos < 0;
}
inline Line& LineBufferIterator::operator*() const
{
    return (*pLineBuffer)[CurrentPos];
}
inline Line* LineBufferIterator::operator->() const
{
    return &(*pLineBuffer)[CurrentPos];
}


class Paragraph
{
public:
    wchar_t* pText;
    UPInt    Size;
    UPInt    Allocated;
    const wchar_t* GetText() const { return pText; }
};

class ParagraphPtrWrapper
{
    mutable Paragraph* pPara;
public:
    ParagraphPtrWrapper() : pPara(0) {}
    Paragraph* GetPtr() { return pPara; }
};

class ParagraphArray
{
public:
    ParagraphPtrWrapper* pData;
    UPInt Size;
    UPInt Capacity;
    UPInt GetSize() const { return Size; }
    ParagraphPtrWrapper& operator[](UPInt i) { return pData[i]; }
};

class ParagraphsIterator
{
public:
    ParagraphArray* pArray;
    SPInt           CurIndex;
    ParagraphsIterator() : pArray(0), CurIndex(-1) {}
    bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }
    ParagraphPtrWrapper& operator*() const { return (*pArray)[CurIndex]; }
    ParagraphPtrWrapper* operator->() const { return &(*pArray)[CurIndex]; }
};

class StyledText
{
public:
    ParagraphsIterator Scaleform_Render_Text_StyledText_GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph);
    ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph = 0) { return Scaleform_Render_Text_StyledText_GetParagraphByIndex(index, pindexInParagraph); }
};

class DocView
{
public:
    const wchar_t* GetLineText(unsigned lineIndex, UPInt* plen);
    void Scaleform_Render_Text_DocView_Format();
    void ForceReformat() { if (RTFlags & 3) { Scaleform_Render_Text_DocView_Format(); RTFlags &= ~3; } }
private:
    char        pad0[16];
    StyledText* pDocument;
    char        pad1[80 - 24];
    LineBuffer  mLineBuffer;
    char        pad2[331 - 80 - sizeof(LineBuffer)];
    unsigned char RTFlags;
};

const wchar_t* DocView::GetLineText(unsigned lineIndex, UPInt* plen)
{
    if (!plen)
        return 0;
    ForceReformat();
    LineBufferIterator it = mLineBuffer.Begin() + lineIndex;
    if (!it.IsFinished())
    {
        unsigned pos = it->GetTextPos();
        UPInt indexInPara = 0;
        ParagraphsIterator pit = pDocument->GetParagraphByIndex(pos, &indexInPara);
        if (!pit.IsFinished())
        {
            *plen = it->GetTextLength();
            return pit->GetPtr()->GetText() + indexInPara;
        }
    }
    return 0;
}

}}}
}   // namespace ns_Scaleform_Render_Text_DocView_GetLineText

// @f4 0x142289ea0  Scaleform/render/text/Text_DocView.cpp:2756
namespace ns_Scaleform_Render_Text_DocView_GetLinesCount {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
namespace Render
{
namespace Text
{

class DocView
{
public:
    void Format(void);
    unsigned int GetLinesCount(void);

    uint8_t unknown000[0x58];
    uint32_t linesCount058;
    uint8_t unknown05c[0x14b - 0x5c];
    uint8_t flags014b;
};

}
}
}

unsigned int Scaleform::Render::Text::DocView::GetLinesCount(void)
{
    if ((flags014b & 3) != 0)
    {
        Format();
        flags014b &= 0xfc;
    }
    return linesCount058;
}
}   // namespace ns_Scaleform_Render_Text_DocView_GetLinesCount

// @f4 0x142289ed0  Scaleform/render/text/Text_DocView.cpp:2782
extern void Scaleform_Render_Text_DocView_Format(void);
extern void Scaleform_Render_Text_DocView_GetMaxHScrollValue(uint64_t);

void Scaleform_Render_Text_DocView_GetMaxHScroll(int64_t self)
{
  if ((*(uint8_t *)(self + 0x14b) & 3) != 0) {
    Scaleform_Render_Text_DocView_Format();
    *(uint8_t *)(self + 0x14b) = *(uint8_t *)(self + 0x14b) & 0xfc;
  }
  Scaleform_Render_Text_DocView_GetMaxHScrollValue((uint64_t)(self));
  return;
}

// @f4 0x142289f00  Scaleform/render/text/Text_DocView.cpp:2767
namespace ns_Scaleform_Render_Text_DocView_GetMaxHScrollValue {
namespace Scaleform {
namespace Render {
namespace Text {

class EditorKitBase {
public:
    virtual ~EditorKitBase();
    virtual void Reserved1();
    virtual bool IsReadOnly() const = 0;
};

struct RectF {
    float x1;
    float y1;
    float x2;
    float y2;
};

class DocView {
public:
    uint8_t pad00[0x80];
    RectF visibleRect;
    uint8_t pad90[0x30];
    unsigned int TextWidth;
    uint8_t padC4[0x14];
    EditorKitBase* pEditorKit;
    uint8_t padE0[0x68];
    unsigned char Flags;

    unsigned int GetMaxHScrollValue() const;
};

// src: PC_PDB_2019 0x142289f00
unsigned int DocView::GetMaxHScrollValue() const {
    if (Flags & 8) {
        return 0;
    }

    int extra = (pEditorKit && !pEditorKit->IsReadOnly()) ? 1200 : 0;
    float textWidth = (TextWidth != 0) ? static_cast<float>(TextWidth) : 0.0f;
    float maxHScroll = textWidth - (visibleRect.x2 - visibleRect.x1) + static_cast<float>(extra);
    return static_cast<unsigned int>((maxHScroll < 0.0f) ? 0.0f : maxHScroll);
}

}  // namespace Text
}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_DocView_GetMaxHScrollValue

// @f4 0x142289fa0  Scaleform/render/text/Text_DocView.cpp:2793
#pragma push_macro("GFX_EDIT_HSCROLL_DELTA")
#pragma push_macro("GFX_MIN_LINE_HEIGHT_FOR_AUTOSIZE")
#pragma push_macro("GFX_TEXT_GUTTER")
#pragma push_macro("SF_MAX_FLOAT")
namespace ns_Scaleform_Render_Text_DocView_GetMaxVScroll {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp, DocView::GetMaxVScroll
// src: PC_PDB_2019 0x142289fa0

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64          SPInt;
typedef unsigned int     UInt32;
typedef int              SInt32;
typedef unsigned short   UInt16;
typedef short            SInt16;
typedef unsigned char    UInt8;
typedef signed char      SInt8;
typedef unsigned char    UByte;

#define SF_MAX_FLOAT 3.402823466e+38f

namespace Alg {
template <typename T> inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
template <typename T> inline const T Max(const T a, const T b) { return (b < a) ? a : b; }
template <typename T> inline int IRound(const T a) { return (a > 0.0) ? (int)(a + 0.5) : (int)(a - 0.5); }
}

class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void Pad4() = 0;
    virtual void Pad5() = 0;
    virtual void Pad6() = 0;
    virtual void Pad7() = 0;
    virtual void Pad8() = 0;
    virtual void Pad9() = 0;
    virtual void* Alloc(UPInt size, UPInt info) = 0;
    virtual void Pad11() = 0;
    virtual void Free(void* ptr) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class Log;

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl() {}
    void Release();
    int RefCount;
};

template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    operator C*() const { return pObject; }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }
};

struct AllocatorDH
{
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template<class C, class U>
struct HashNode
{
    C First;
    U Second;
};

template<class C>
class HashsetNodeEntry
{
public:
    SPInt NextInChain;
    C     Value;
    bool  IsEmpty() const { return NextInChain == -2; }
    void  Clear()
    {
        Value.~C();
        NextInChain = -2;
    }
    void  Free() { Clear(); }
};

template<class C, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType* pTable;

    ~HashSetBase()
    {
        if (pTable)
        {
            for (UPInt i = 0, n = pTable->SizeMask; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            Allocator::Free(pTable);
            pTable = 0;
        }
    }
    Entry& E(UPInt index) { return *(((Entry*)(pTable + 1)) + index); }
};

template<class C, class U>
class HashIdentityDH
{
public:
    HashSetBase<HashNode<C, U>, AllocatorDH, HashsetNodeEntry<HashNode<C, U> > > mHash;
};

template<class T>
class ArrayLH
{
public:
    struct DataType
    {
        T*    Data;
        UPInt Size;
        UPInt Capacity;
    } Data;
    UPInt GetSize() const { return Data.Size; }
    T& operator[](UPInt index) { return Data.Data[index]; }
    const T& operator[](UPInt index) const { return Data.Data[index]; }

    class Iterator
    {
        ArrayLH<T>* pArray;
        SPInt       CurIndex;
    public:
        Iterator(ArrayLH<T>* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}
        Iterator& operator++()
        {
            if (pArray)
            {
                if (CurIndex < (SPInt)pArray->GetSize())
                    ++CurIndex;
            }
            return *this;
        }
        T& operator*() const { return (*pArray)[CurIndex]; }
        bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }
    };
    Iterator Begin() { return Iterator(this); }
};

namespace Render {

namespace Text {
template <typename T> inline T PixelsToFixp(T x) { return T((x) * T(20.)); }
}
#define GFX_TEXT_GUTTER         Render::Text::PixelsToFixp(2.f)
#define GFX_MIN_LINE_HEIGHT_FOR_AUTOSIZE PixelsToFixp(6)
#define GFX_EDIT_HSCROLL_DELTA PixelsToFixp(60)

template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};

template <>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};

template <class T>
class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;

    inline Rect(const Rect<T>& rc) { SetRect(rc); }
    inline void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    inline void SetRect(const Rect<T>& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline T Width() const  { return x2 - x1; }
    inline T Height() const { return y2 - y1; }
    inline void SetWidth(T width)   { x2 = (x1 + width); }
    inline void SetHeight(T height) { y2 = (y1 + height); }
    inline Rect<T>& Contract(T l, T t, T r, T b) { x1 += l; x2 -= r; y1 += t; y2 -= b; return *this; }
    inline Rect<T>& Contract(T val) { return Contract(val, val, val, val); }
    inline const Rect<T>& operator = (const Rect<T>& r) { SetRect(r); return *this; }
    inline bool operator != (const Rect<T>& r) const { return ((x1 != r.x1) || (x2 != r.x2) || (y1 != r.y1) || (y2 != r.y2)); }
};

typedef Rect<float> RectF;

class Font
{
public:
    enum FontFlags { FF_PixelAligned = 0x8000 };
    virtual ~Font() {}
    bool IsPixelAligned() const { return (Flags & FF_PixelAligned) != 0; }
    void*    Pad08;
    void*    Pad10;
    UInt32   Pad18;
    unsigned Flags;
};

namespace Text {

class TextFormat;
class CompositionStringBase;

class FontHandle : public RefCountVImpl
{
public:
    void*    Pad10;
    void*    Pad18;
    void*    Pad20;
    void*    Pad28;
    Font*    pFont;
    Font* GetFont() const { return pFont; }
};

class Paragraph
{
public:
    void*   pVtbl;
    void*   Pad08;
    void*   Pad10;
    void*   Pad18;
    void*   Pad20;
    void*   Pad28;
    void*   Pad30;
    UPInt   StartIndex;
    UInt32  UniqueId;
    UInt16  ModCounter;
    UPInt GetStartIndex() const { return StartIndex; }
    UPInt GetLength() const;
    UInt32 GetId() const        { return UniqueId; }
    UInt16 GetModCounter() const{ return ModCounter; }
};

class ParagraphPtrWrapper
{
    mutable Paragraph* pPara;
public:
    operator Paragraph*() const { return pPara; }
};

class StyledText
{
public:
    virtual ~StyledText() {}
    int RefCount;
    void* pTextAllocator;
    typedef ArrayLH<ParagraphPtrWrapper> ParagraphArrayType;
    typedef ParagraphArrayType::Iterator ParagraphsIterator;
    ParagraphArrayType Paragraphs;
    ParagraphsIterator GetParagraphIterator() { return Paragraphs.Begin(); }
};

class Highlighter
{
public:
    void UpdateGlyphIndices(const CompositionStringBase* pcs);
};

class EditorKitBase
{
public:
    virtual ~EditorKitBase() {}
    virtual void AddDrawCursorInfo(void* bld) = 0;
    virtual bool IsReadOnly() const = 0;
    virtual bool HasCompositionString() const = 0;
    virtual UPInt TextPos2GlyphOffset(UPInt textPos) = 0;
    virtual UPInt TextPos2GlyphPos(UPInt textPos) = 0;
    virtual UPInt GlyphPos2TextPos(UPInt glyphPos) = 0;
    virtual CompositionStringBase* GetCompositionString() = 0;
    int RefCount;
};

struct LineBufferGeometry
{
    unsigned    FirstVisibleLinePos;
    RectF       VisibleRect;
    unsigned    HScrollOffset;
    enum
    {
        Flag_InvalidCache       = 0x01,
        Flag_BatchHasUnderline  = 0x02,
        Flag_StaticText         = 0x04,
        Flag_Readability        = 0x08,
        Flag_CheckPreciseScale  = 0x10,
        Flag_NoClipping         = 0x20
    };
    UInt8    Flags;

    void InvalidateCache()          { Flags |= Flag_InvalidCache; }
    bool IsStaticText() const       { return (Flags & Flag_StaticText) != 0; }
    void SetNoClipping()            { Flags |= Flag_NoClipping; }
    void ClearNoClipping()          { Flags &= ~Flag_NoClipping; }
};

class LineBuffer
{
public:
    struct LineData32
    {
        UInt32                  GlyphsCount;
        UInt32                  TextPos;
        SInt32                  OffsetX, OffsetY;
        UInt32                  Width, Height;
        UInt32                  ParagraphId;
        UInt32                  TextLength;
        UInt16                  ParagraphModId;
        UInt16                  BaseLineOffset;
        SInt16                  Leading;

        unsigned GetTextPos() const         { return TextPos; }
        void     SetTextPos(unsigned tp)    { TextPos = tp; }
        unsigned GetNumGlyphs() const       { return GlyphsCount; }
        unsigned GetTextLength() const { return TextLength; }
        int   GetLeading() const       { return int(Leading); }
        int  GetWidth() const  { return int(Width);  }
        int  GetHeight() const { return int(Height); }
        int  GetOffsetX() const { return OffsetX; }
        int  GetOffsetY() const { return OffsetY; }
        void SetOffsetX(int x)  { OffsetX = x; }
        void SetOffsetY(int y)  { OffsetY = y; }
        unsigned GetParagraphId() const        { return ParagraphId; }
        UInt16   GetParagraphModId() const     { return ParagraphModId; }
    };
    struct LineData8
    {
        UInt32  ParagraphId;
        UInt32  TextPosAndLength;
        SInt32  OffsetX, OffsetY;
        UInt16  Width, Height;
        UInt16  ParagraphModId;
        UInt16  BaseLineOffset;
        UInt8   GlyphsCount;
        SInt8   Leading;
        enum
        {
            Mask_TextPos = 0xFFFFFFu,
            Shift_TextPos = 0,
            Mask_TextLength = 0xFF,
            Shift_TextLength = 24
        };

        unsigned GetTextPos() const
        {
            unsigned v = (TextPosAndLength >> Shift_TextPos) & Mask_TextPos;
            return (v == Mask_TextPos) ? ~0u : v;
        }
        void SetTextPos(unsigned tp)
        {
            TextPosAndLength =
                (TextPosAndLength & (~(Mask_TextPos << Shift_TextPos))) |
                ((tp & Mask_TextPos) << Shift_TextPos);
        }
        unsigned GetNumGlyphs() const { return GlyphsCount; }
        unsigned GetTextLength() const { return (TextPosAndLength >> Shift_TextLength) & Mask_TextLength; }
        int   GetLeading() const       { return int(Leading); }
        int  GetWidth() const  { return int(Width);  }
        int  GetHeight() const { return int(Height); }
        int  GetOffsetX() const { return OffsetX; }
        int  GetOffsetY() const { return OffsetY; }
        void SetOffsetX(int x) { OffsetX = x; }
        void SetOffsetY(int y) { OffsetY = y; }
        unsigned GetParagraphId() const         { return ParagraphId; }
        UInt16   GetParagraphModId() const      { return ParagraphModId; }
    };

    class Line
    {
        UInt32 MemSize;
        enum Flags
        {
            Flags_Data8         = 0x80000000u,
            Flags_Initialized   = 0x40000000u,
            Flags_RightToLeft   = 0x20000000u,
            Mask_MemSize        = 0x07FFFFFFu,
            Shift_MemSize       = 0,
            Mask_Alignment      = 0x3,
            Shift_Alignment     = 27
        };
        union
        {
            LineData32  Data32;
            LineData8   Data8;
        };
    public:
        enum Alignment
        {
            Align_Left   = 0,
            Align_Right  = 1,
            Align_Center = 2
        };
        inline bool IsData8() const  { return (MemSize & Flags_Data8) != 0; }
        Alignment GetAlignment() const { return (Alignment)((MemSize >> Shift_Alignment) & Mask_Alignment);}
        unsigned GetTextPos() const      { return (IsData8()) ? Data8.GetTextPos() : Data32.GetTextPos(); }
        void     SetTextPos(unsigned tp) { (IsData8()) ? Data8.SetTextPos(tp) : Data32.SetTextPos(tp); }
        unsigned GetNumGlyphs() const      { return (IsData8()) ? Data8.GetNumGlyphs() : Data32.GetNumGlyphs(); }
        unsigned GetTextLength() const   { return (IsData8()) ? Data8.GetTextLength() : Data32.GetTextLength(); }
        int   GetLeading() const       { return (IsData8()) ? Data8.GetLeading() : Data32.GetLeading(); }
        int  GetWidth() const  { return (IsData8()) ? Data8.GetWidth() : Data32.GetWidth(); }
        int  GetHeight() const { return (IsData8()) ? Data8.GetHeight() : Data32.GetHeight(); }
        int  GetOffsetX() const { return (IsData8()) ? Data8.GetOffsetX() : Data32.GetOffsetX(); }
        int  GetOffsetY() const { return (IsData8()) ? Data8.GetOffsetY() : Data32.GetOffsetY(); }
        void SetOffsetX(int x) { (IsData8()) ? Data8.SetOffsetX(x) : Data32.SetOffsetX(x); }
        void SetOffsetY(int y) { (IsData8()) ? Data8.SetOffsetY(y) : Data32.SetOffsetY(y); }
        unsigned GetParagraphId() const       { return (IsData8()) ? Data8.GetParagraphId() : Data32.GetParagraphId(); }
        UInt16   GetParagraphModId() const    { return (IsData8()) ? Data8.GetParagraphModId() : Data32.GetParagraphModId(); }
    };

    class Iterator
    {
        friend class LineBuffer;

        LineBuffer*         pLineBuffer;
        const Highlighter*  pHighlight;
        unsigned            CurrentPos;
        float               YOffset;
        bool                StaticText;

        Iterator(LineBuffer& lb):
            pLineBuffer(&lb), pHighlight(0), CurrentPos(0), YOffset(0), StaticText(lb.IsStaticText()) {}
        Iterator(LineBuffer& lb, unsigned pos, float yoffset = 0):
            pLineBuffer(&lb), pHighlight(0), CurrentPos(pos), YOffset(yoffset), StaticText(lb.IsStaticText()) {}
    public:
        Iterator(const Iterator& it):
            pLineBuffer(it.pLineBuffer), pHighlight(it.pHighlight), CurrentPos(it.CurrentPos), YOffset(it.YOffset),
            StaticText(it.StaticText) {}

        bool IsFinished() const
        {
            return !pLineBuffer || CurrentPos >= pLineBuffer->Lines.GetSize() || (int)CurrentPos < 0;
        }
        Iterator& operator++()
        {
            if (CurrentPos < pLineBuffer->Lines.GetSize())
                ++CurrentPos;
            return *this;
        }
        Iterator& operator--()
        {
            if ((int)CurrentPos >= 0)
                --CurrentPos;
            return *this;
        }
        Line* GetPtr() const
        {
            return &(*pLineBuffer)[CurrentPos];
        }
        Line& operator*() const
        {
            return (*pLineBuffer)[CurrentPos];
        }
        void Remove(unsigned num = 1)
        {
            if(!IsFinished())
            {
                pLineBuffer->RemoveLines(CurrentPos, num);
            }
        }
        Iterator operator+(unsigned delta) const
        {
            return Iterator(*pLineBuffer, CurrentPos + delta, YOffset);
        }
        unsigned GetIndex() const { return ((int)CurrentPos >= 0) ? unsigned(CurrentPos) : ~0u; }
    };

    Line& operator[](unsigned pos)
    {
        return *Lines[pos];
    }
    unsigned GetSize() const { return (unsigned)Lines.GetSize(); }

    Iterator Begin()                        { return Iterator(*this); }
    Iterator Last()                         { return Iterator(*this, (unsigned)Lines.GetSize() - 1); }

    void     SetVisibleRect(const RectF& bnd) { Geom.VisibleRect = bnd; }
    void     RemoveLines(unsigned lineIdx, unsigned num);
    void        SetFirstVisibleLine(unsigned line);
    unsigned    GetFirstVisibleLineIndex() const { return Geom.FirstVisibleLinePos; }
    void        SetHScrollOffset(unsigned offset);
    unsigned    GetHScrollOffset() const { return Geom.HScrollOffset; }
    void InvalidateCache()          { Geom.InvalidateCache(); }
    bool IsStaticText() const       { return Geom.IsStaticText(); }
    void Scale(float scaleFactor);
    int  GetMinLineHeight() const;
    FontHandle* FindFirstFontInfo() const;
    void CheckIntegrity() const {}

    ArrayLH<Line*>          Lines;
    LineBufferGeometry      Geom;

    class TextLineAllocator
    {
    public:
        void FreeLine(Line* ptr);
    } LineAllocator;

    unsigned                LastHScrollOffset;
};

template <class T>
struct CachedPrimValue
{
    mutable T       Value;
    mutable UInt16  FormatCounter;

    void SetValue(T v, UInt16 counter)
    {
        Value = v; FormatCounter = counter;
    }
    operator T() const { return Value; }
    bool IsValid(UInt16 fmtCnt)
    {
        return FormatCounter == fmtCnt;
    }
};

class DocView;

class GFxLineCursor
{
public:
    void*       pPrevGrec;
    void*       pLastFont;
    unsigned    LastCharCode;
    unsigned    LastGlyphIndex;
    float       LastAdvance;
    int         LastGlyphWidth;
    int         FirstGlyphWidth;
    UInt32      LastColor;
    void*       pComposStr;
    UPInt       ComposStrPosition;
    UPInt       ComposStrLength;
    UPInt       ComposStrCurPos;
    DocView*    pDocView;
    const Paragraph* pParagraph;
    int         LineWidth;
    int         LineWidthWithoutTrailingSpaces;
    unsigned    LineLength;
    float       MaxFontAscent;
    float       MaxFontDescent;
    float       MaxFontLeading;
    UPInt       CharIterData[13];
    UPInt       CharInfoHolderData[3];
    int         Indent;
    int         LeftMargin;
    int         RightMargin;
    UPInt       GlyphInsData[3];
    unsigned    NumOfSpaces;
    unsigned    NumOfTrailingSpaces;
    float       FontScaleFactor;
    UPInt       RLCharIterData[5];
    bool        RightToLeft;
    bool        LastKerning;
    bool        LineHasNewLine;
    UPInt       NumChars;

    ~GFxLineCursor();
};

class DocView
{
public:
    class DocumentText : public StyledText {};
    class DocumentListener
    {
    protected:
        enum
        {
            Mask_OnLineFormat       = 0x01,
            Mask_OnScroll           = 0x02,
            Mask_OnMaxScrollChanged = 0x04,
            Mask_OnViewChanged      = 0x08,
            Mask_BidirectionalText  = 0x10
        };
        int             RefCount;
        int             RefCountPad;
        UInt8           HandlersMask;
    public:
        bool DoesHandleOnMaxScrollChanged() const { return (HandlersMask & Mask_OnMaxScrollChanged) != 0; }
        bool DoesHandleOnViewChanged() const { return (HandlersMask & Mask_OnViewChanged) != 0; }

        virtual ~DocumentListener() {}
        virtual bool    View_OnLineFormat(DocView&, void*) { return false; }
        virtual bool    View_PrepareBidiText(DocView&, const wchar_t*, UPInt, wchar_t*, unsigned*, bool*) { return false; }
        virtual void    View_OnHScroll(DocView& , unsigned) { }
        virtual void    View_OnVScroll(DocView& , unsigned) { }
        virtual void    View_OnMaxScrollChanged(DocView&) {  }
        virtual void    View_OnChanged(DocView&)                  {}
    };
    struct HighlightDescLoc
    {
        Highlighter         HighlightManager;
    };
    class ImageSubstitutor;
    typedef HashIdentityDH<const TextFormat*, Ptr<FontHandle> > FontCache;
    struct FindFontInfo
    {
        FontCache*          pFontCache;
        const TextFormat*   pCurrentFormat;
        const TextFormat*   pPrevFormat;
        void*               pReserved;
        Ptr<FontHandle>     pCurrentFont;
    };

    enum ViewAlignment
    {
        Align_Left   = 0,
        Align_Right  = 1,
        Align_Center = 2
    };
    enum ViewVAlignment
    {
        VAlign_None   = 0,
        VAlign_Top    = 1,
        VAlign_Bottom = 2,
        VAlign_Center = 3
    };
    enum ViewTextAutoSize
    {
        TAS_None   = 0,
        TAS_Shrink = 1,
        TAS_Fit    = 2
    };
    enum
    {
        Align_Mask   = 0x3,
        Align_Shift  = 0,
        VAlign_Mask   = 0x3,
        VAlign_Shift  = 2,
        TAS_Mask  = 0x3,
        TAS_Shift = 4
    };
    enum UseType { UseInternally, UseExternally };
    enum
    {
        Flags_AutoSizeX     = 0x1,
        Flags_AutoSizeY     = 0x2,
        Flags_Multiline     = 0x4,
        Flags_WordWrap      = 0x8
    };
    enum
    {
        RTFlags_ReformatReq         = 0x1,
        RTFlags_CompleteReformatReq = 0x2,
        RTFlags_BitmapFontUsed      = 0x20
    };

    void*                       pVtbl;
    int                         RefCount;
    Ptr<DocumentText>           pDocument;
    Ptr<FontHandle>             pFontManager;
    Ptr<DocumentListener>       pDocumentListener;
    HighlightDescLoc*           pHighlight;
    ImageSubstitutor*           pImageSubstitutor;
    UPInt                       BeginSelection;
    UPInt                       EndSelection;
    LineBuffer                  mLineBuffer;
    RectF                       ViewRect;
    UInt32                      TextWidth;
    UInt32                      TextHeight;
    UInt32                      MaxLength;
    CachedPrimValue<unsigned>   MaxVScroll;
    Ptr<EditorKitBase>          pEditorKit;
    void*                       Filter[10];
    Ptr<Log>                    pLog;
    UInt32                      BorderColor;
    UInt32                      BackgroundColor;
    UInt16                      FormatCounter;
    UInt16                      FontScaleFactor;
    float                       Outline;
    UInt8                       Flags;
    UInt8                       AlignProps;
    UInt8                       FlagsEx;
    UInt8                       RTFlags;

    void Format();

    StyledText* GetStyledText() const { return pDocument; }
    void ClearReformatReq()   { RTFlags &= (~(RTFlags_ReformatReq | RTFlags_CompleteReformatReq)); }
    bool IsCompleteReformatReq() const{ return (RTFlags & RTFlags_CompleteReformatReq) != 0; }
    bool IsReformatReq() const{ return (RTFlags & (RTFlags_ReformatReq | RTFlags_CompleteReformatReq)) != 0; }
    void SetCompleteReformatReq()   { RTFlags |= RTFlags_CompleteReformatReq; }
    void SetBitmapFontFlag()     { RTFlags |= RTFlags_BitmapFontUsed; }
    void ClearBitmapFontFlag()   { RTFlags &= (~RTFlags_BitmapFontUsed); }
    bool IsAutoSizeX() const{ return (Flags & Flags_AutoSizeX) != 0; }
    bool IsAutoSizeY() const{ return (Flags & Flags_AutoSizeY) != 0; }
    bool IsMultiline() const{ return (Flags & Flags_Multiline) != 0; }
    bool IsWordWrap() const { return (Flags & Flags_WordWrap) != 0; }
    ViewAlignment GetAlignment() const { return ViewAlignment((AlignProps >> Align_Shift) & Align_Mask); }
    ViewVAlignment GetVAlignment() const { return ViewVAlignment((AlignProps >> VAlign_Shift) & VAlign_Mask); }
    ViewTextAutoSize GetTextAutoSize() const { return ViewTextAutoSize((AlignProps >> TAS_Shift) & TAS_Mask); }
    const RectF& GetTextRect() const { return mLineBuffer.Geom.VisibleRect; }
    EditorKitBase* GetEditorKit()             { return pEditorKit; }
    const EditorKitBase* GetEditorKit() const { return pEditorKit; }
    bool HasEditorKit() const                 { return (pEditorKit.GetPtr() != 0); }
    DocumentListener* GetDocumentListener() const { return pDocumentListener; }
    bool IsReadOnly() const
    {
        return !HasEditorKit() || GetEditorKit()->IsReadOnly();
    }
    UPInt TextPos2GlyphOffset(UPInt textPos)
    {
        if (pEditorKit)
            return pEditorKit->TextPos2GlyphOffset(textPos);
        return textPos;
    }
    unsigned GetMaxHScrollValue() const;
    unsigned GetMaxVScrollValue() const { return MaxVScroll.Value; }
    unsigned GetHScrollOffsetValue() const { return mLineBuffer.GetHScrollOffset(); }
    unsigned GetVScrollOffsetValue() const { return mLineBuffer.GetFirstVisibleLineIndex(); }
    unsigned GetMaxHScroll();

    unsigned GetMaxVScroll();
    unsigned GetBottomVScroll();
    bool SetHScrollOffset(unsigned hscroll);
    bool SetVScrollOffset(unsigned vscroll);
    void SetViewRect(const RectF& rect, UseType ut)
    {
        if (rect != ViewRect)
        {
            ViewRect = rect;
            RectF textRect = ViewRect;
            textRect.Contract(GFX_TEXT_GUTTER);
            mLineBuffer.SetVisibleRect(textRect);
            if (ut == UseExternally)
            {
                SetCompleteReformatReq();
            }
        }
    }
};

unsigned DocView::GetMaxVScroll()
{
    if (IsReformatReq())
    {
        Format();
        ClearReformatReq();
    }
    if (!MaxVScroll.IsValid(FormatCounter))
    {
        if (mLineBuffer.GetSize() == 0)
            MaxVScroll.SetValue(0, FormatCounter);
        else
        {
            unsigned l = 0;
            LineBuffer::Iterator linesIt = mLineBuffer.Last();
            const RectF& textRect = GetTextRect();

            const LineBuffer::Line* pbottomLine = linesIt.GetPtr();
            if (IsReadOnly() && pbottomLine->GetTextLength() == 0)
            {
                --linesIt;
                ++l;
            }
            if (!linesIt.IsFinished())
            {
                pbottomLine = linesIt.GetPtr();
                int   lineH = pbottomLine->GetHeight();
                float top = textRect.y1 + (pbottomLine->GetOffsetY() + lineH - textRect.y2);

                for(; !linesIt.IsFinished(); --linesIt, ++l)
                {
                    const LineBuffer::Line& line = *linesIt;

                    if (l > 0 && line.GetOffsetY() < top)
                        break;
                }
                MaxVScroll.SetValue(mLineBuffer.GetSize() - l, FormatCounter);
            }
            else
                MaxVScroll.SetValue(0, FormatCounter);
        }
    }
    return MaxVScroll;
}

}}} // Scaleform::Render::Text
}   // namespace ns_Scaleform_Render_Text_DocView_GetMaxVScroll
#pragma pop_macro("GFX_EDIT_HSCROLL_DELTA")
#pragma pop_macro("GFX_MIN_LINE_HEIGHT_FOR_AUTOSIZE")
#pragma pop_macro("GFX_TEXT_GUTTER")
#pragma pop_macro("SF_MAX_FLOAT")

// @f4 0x14228a170  Scaleform/render/text/Text_LineBuffer.h:720
struct CountSource
{
    uint32_t flags00;
    uint8_t unk04[0x1d - 0x04];
    uint8_t count1d;
    uint8_t unk1e[0x28 - 0x1e];
    int16_t count28;
};

int Scaleform_Render_Text_LineBuffer_Line_GetNonNegLeading(CountSource* source)
{
    if ((uint8_t)(source->flags00 >> 31) & 1)
    {
        int8_t count = (int8_t)source->count1d;
        if (count > 0)
            return count;
    }
    else
    {
        int16_t count = source->count28;
        if (count > 0)
            return count;
    }
    return 0;
}

// @f4 0x14228a1a0  Scaleform/render/text/Text_LineBuffer.h:511
namespace ns_Scaleform_Render_Text_LineBuffer_LineData32_GetNonNegLeading {
struct LineData32
{
    uint8_t unk00[0x24];
    int16_t count;
    int GetNonNegLeading();
};

int LineData32::GetNonNegLeading()
{
    int16_t value = count;
    if (value > 0)
        return value;
    return 0;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_LineData32_GetNonNegLeading

// @f4 0x14228a1b0  Scaleform/render/text/Text_LineBuffer.h:604
namespace ns_Scaleform_Render_Text_LineBuffer_LineData8_GetNonNegLeading {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace Render { namespace Text {

struct LineBuffer
{
    struct LineData8
    {
        uint32_t ParagraphId;
        uint32_t TextPosAndLength;
        int32_t OffsetX;
        int32_t OffsetY;
        uint16_t Width;
        uint16_t Height;
        uint16_t ParagraphModId;
        uint16_t BaseLineOffset;
        uint8_t GlyphsCount;
        int8_t Leading;
    };
};

} } }

int Scaleform_Render_Text_LineBuffer_LineData8_GetNonNegLeading(const Scaleform::Render::Text::LineBuffer::LineData8* object)
{
    int8_t leading = object->Leading;
    if (leading > 0)
        return leading;
    return 0;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_LineData8_GetNonNegLeading

// @f4 0x14228a1c0  Scaleform/render/text/Text_LineBuffer.h:703
namespace ns_Scaleform_Render_Text_LineBuffer_Line_GetNumGlyphs {
struct Line
{
    uint32_t flags;
    uint32_t value04;
    uint8_t unk08[0x1c - 0x08];
    uint8_t byte1c;
    uint32_t GetNumGlyphs() const;
};

uint32_t Line::GetNumGlyphs() const
{
    uint32_t flags = this->flags;
    if ((uint8_t)(flags >> 31) & 1)
        return byte1c;
    return value04;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_Line_GetNumGlyphs

// @f4 0x14228a1e0  Scaleform/render/text/Text_LineBuffer.h:495
// Scaleform_Render_Text_LineBuffer_LineData32_GetNumGlyphs: reads a 32-bit value at the object's first field and
// returns it.
int Scaleform_Render_Text_LineBuffer_LineData32_GetNumGlyphs(int* self)
{
    return *self;
}

// @f4 0x14228a1f0  Scaleform/render/text/Text_LineBuffer.h:585
namespace ns_Scaleform_Render_Text_LineBuffer_LineData8_GetNumGlyphs {
struct LineData8
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned char value;
    unsigned char GetNumGlyphs() const;
};
unsigned char LineData8::GetNumGlyphs() const
{
    return value;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_LineData8_GetNumGlyphs

// @f4 0x14228a200  Scaleform/render/text/Text_LineBuffer.h:728
// The shift of the flag word at offset 0 is computed into a local; the flag
// read is observable, so the sequence is never dropped.
struct Scaleform_Render_Text_LineBuffer_Line_GetOffsetX_Holder {
    volatile unsigned int flag;
    int unk04;
    int unk08;
    int result;
};

int Scaleform_Render_Text_LineBuffer_Line_GetOffsetX(Scaleform_Render_Text_LineBuffer_Line_GetOffsetX_Holder* self) {
    unsigned int v = self->flag >> 31;
    return (v & 1) ? self->result : self->result;
}

// @f4 0x14228a210  Scaleform/render/text/Text_LineBuffer.h:525
namespace ns_Scaleform_Render_Text_LineBuffer_LineData32_GetOffsetX {
// src: PC_PDB_2019 0x14228a210
namespace Scaleform {
namespace Render {
namespace Text {
namespace LineBuffer {
class LineData32 {
public:
    int GetOffsetX() const;
};
}
}
}
}

int Scaleform::Render::Text::LineBuffer::LineData32::GetOffsetX() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x8);
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_LineData32_GetOffsetX

// @f4 0x14228a220  Scaleform/render/text/Text_LineBuffer.h:621
namespace ns_Scaleform_Render_Text_LineBuffer_LineData8_GetOffsetX {
struct LineData8
{
    unsigned __int64 unk00;
    int value;
    int GetOffsetX() const;
};
int LineData8::GetOffsetX() const
{
    return value;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_LineData8_GetOffsetX

// @f4 0x14228a230  Scaleform/render/text/Text_LineBuffer.h:729
namespace ns_Scaleform_Render_Text_LineBuffer_Line_GetOffsetY {
struct Line
{
    uint32_t flags;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t value;
    uint32_t GetOffsetY();
};

uint32_t Line::GetOffsetY()
{
    uint32_t shifted = flags >> 31;
    if ((uint8_t)shifted & 1)
        return value;
    return value;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_Line_GetOffsetY

// @f4 0x14228a240  Scaleform/render/text/Text_LineBuffer.h:526
namespace ns_Scaleform_Render_Text_LineBuffer_LineData32_GetOffsetY {
// src: PC_PDB_2019 0x14228a240
namespace Scaleform {
namespace Render {
namespace Text {
namespace LineBuffer {
class LineData8 {
public:
    int GetOffsetY() const;
};
}
}
}
}

int Scaleform::Render::Text::LineBuffer::LineData8::GetOffsetY() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0xc);
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_LineData32_GetOffsetY

// @f4 0x14228a250  Scaleform/render/text/Text_LineBuffer.h:622
namespace ns_Scaleform_Render_Text_LineBuffer_LineData8_GetOffsetY {
struct LineData8
{
    unsigned __int64 unk00;
    unsigned int unk08;
    int value;
    int GetOffsetY() const;
};
int LineData8::GetOffsetY() const
{
    return value;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_LineData8_GetOffsetY

// @f4 0x14228a260  Scaleform/render/text/Text_DocView.h:568
namespace ns_Scaleform_Render_Text_DocView_GetOutline {
struct DocView;

struct DocView
{
    uint8_t pad0[0x144];
    float m144; // +0x144
    float GetOutline();
};


float DocView::GetOutline()
{
    return m144;
}
}   // namespace ns_Scaleform_Render_Text_DocView_GetOutline

// @f4 0x14228a270  Scaleform/render/text/Text_StyledText.h:491
namespace ns_Scaleform_Render_Text_StyledText_GetParagraph {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {
namespace Text {

class Paragraph;

class StyledText
{
public:
    uint8_t unknown000[0x18];
    Paragraph* const* paragraphs;
    uint32_t paragraphCount;
};

}
}
}

const Scaleform::Render::Text::Paragraph* Scaleform_Render_Text_StyledText_GetParagraph(const Scaleform::Render::Text::StyledText* object, uint32_t paragraphIndex)
{
    if (paragraphIndex < object->paragraphCount) {
        return object->paragraphs[paragraphIndex];
    }
    return 0;
}
}   // namespace ns_Scaleform_Render_Text_StyledText_GetParagraph

// @f4 0x14228a290  Scaleform/render/text/Text_LineBuffer.h:733
namespace ns_Scaleform_Render_Text_LineBuffer_Line_GetParagraphId {
struct Line
{
    uint32_t flags;
    uint32_t value04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t value1c;
    uint32_t GetParagraphId() const;
};

uint32_t Line::GetParagraphId() const
{
    if ((uint8_t)(flags >> 31) & 1)
        return value04;
    return value1c;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_Line_GetParagraphId

// @f4 0x14228a2b0  Scaleform/render/text/Text_LineBuffer.h:530
namespace ns_Scaleform_Render_Text_LineBuffer_LineData32_GetParagraphId {
// src: PC_PDB_2019 0x14228a2b0
namespace Scaleform {
namespace Render {
namespace Text {
namespace LineBuffer {
class LineData32 {
public:
    unsigned int GetParagraphId() const;
};
}
}
}
}

unsigned int Scaleform::Render::Text::LineBuffer::LineData32::GetParagraphId() const
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x18);
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_LineData32_GetParagraphId

// @f4 0x14228a2c0  Scaleform/render/text/Text_LineBuffer.h:626
// Scaleform_Render_Text_LineBuffer_LineData8_GetParagraphId: reads a 32-bit value at the object's first field and
// returns it.
int Scaleform_Render_Text_LineBuffer_LineData8_GetParagraphId(int* self)
{
    return *self;
}

// @f4 0x14228a2d0  Scaleform/render/text/Text_DocView.cpp:3176
namespace ns_Scaleform_Render_Text_DocView_GetParagraphLength {
struct LookupResult;
struct Object;

struct DocView {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[0x133];
    uint8_t flags;
    int64_t GetParagraphLength(void* arg);
};

struct LocalObject {
    void** items;
    int32_t count;
};

struct Handle {
    LocalObject* array;
    int64_t index;
};
void Scaleform_Render_Text_DocView_Format(Object*);
void Scaleform_Render_Text_StyledText_GetParagraphByIndex(void*,LookupResult*,void*,int64_t*);
int64_t Scaleform_Render_Text_Paragraph_GetLength(void* item);

int64_t DocView::GetParagraphLength(void* charIndex)
{
    if ((flags & 3) != 0)
    {
        Scaleform_Render_Text_DocView_Format((Object*)this);
        flags &= 0xfc;
    }

    Handle pit;
    void* indexInPara = 0;
    Scaleform_Render_Text_StyledText_GetParagraphByIndex(unk10, (LookupResult*)&pit, charIndex, (int64_t*)&indexInPara);

    LocalObject* array = pit.array;
    if (array != 0)
    {
        int64_t index = pit.index;
        if (index >= 0 && index < array->count)
        {
            void* item = array->items[index];
            return Scaleform_Render_Text_Paragraph_GetLength(item);
        }
    }
    return -1;
}
}   // namespace ns_Scaleform_Render_Text_DocView_GetParagraphLength

// @f4 0x14228a460  Scaleform/render/text/Text_DocView.cpp:3500
namespace ns_Scaleform_Render_Text_DocView_GetSelectionBackgroundColor {
namespace Scaleform {
namespace Render {
class Color {
    unsigned char Blue, Green, Red, Alpha;

public:
    Color(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha)
    {
        Red = red;
        Green = green;
        Blue = blue;
        Alpha = alpha;
    }

    unsigned long ToColor32() const { return *reinterpret_cast<const unsigned long*>(this); }
};

namespace Text {
struct HighlightInfo {
    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    unsigned Flags;

    enum { BackgroundColorFlag = 0x08 };

    Color GetBackgroundColor() const
    {
        return Flags & BackgroundColorFlag ? BackgroundColor : Color(0, 0, 0, 0);
    }
};

struct HighlightDesc {
    size_t StartPos;
    size_t Length;
    ptrdiff_t Offset;
    size_t AdjStartPos;
    size_t GlyphNum;
    unsigned Id;
    HighlightInfo Info;
};

class DocView {
protected:
    HighlightDesc* GetSelectionHighlighterDesc() const;

public:
    unsigned long GetSelectionBackgroundColor() const;
};

// src: PC_PDB_2019 0x14228a460
unsigned long DocView::GetSelectionBackgroundColor() const
{
    const HighlightDesc* selection = GetSelectionHighlighterDesc();
    return selection ? selection->Info.GetBackgroundColor().ToColor32() : 0xFF000000UL;
}
}
}
}
}   // namespace ns_Scaleform_Render_Text_DocView_GetSelectionBackgroundColor

// @f4 0x14228a4b0  Scaleform/render/text/Text_DocView.cpp:3416
namespace ns_Scaleform_Render_Text_DocView_GetSelectionHighlighterDesc {
struct HighlightDesc {
};

struct HighlightDescLoc : HighlightDesc {
};

struct DocView {
    uint8_t pad0[0x28];
    HighlightDescLoc* pHighlight;
    uint8_t pad1[0x11b];
    uint8_t RTFlags;

    HighlightDesc* GetSelectionHighlighterDesc();
};

struct MemoryHeap {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual HighlightDescLoc* create(DocView* object, uint32_t type, uint32_t* out);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_Render_Text_Highlighter_ctor(HighlightDescLoc* object);
extern "C" HighlightDesc* Scaleform_Render_Text_DocView_GetSelectionHighlighterDesc(DocView* object);

// src: PC_PDB_2019 0x14228a4b0
HighlightDesc* DocView::GetSelectionHighlighterDesc()
{
    if (RTFlags & 0x40) {
        return nullptr;
    }

    if (!pHighlight) {
        uint32_t local = 0x4a;
        HighlightDescLoc* created = Scaleform_Memory_pGlobalHeap->create(this, 0x48, &local);
        if (created) {
            Scaleform_Render_Text_Highlighter_ctor(created);
            *(float*)(created + 0x38) = -1.0f;
            *(uint16_t*)(created + 0x40) = 0;
            *(float*)(created + 0x3c) = -1.0f;
        } else {
            created = nullptr;
        }
        pHighlight = created;
    }

    return Scaleform_Render_Text_DocView_GetSelectionHighlighterDesc(this);
}
}   // namespace ns_Scaleform_Render_Text_DocView_GetSelectionHighlighterDesc

// @f4 0x14228a540  Scaleform/render/text/Text_DocView.cpp:3397
namespace ns_Scaleform_Render_Text_DocView_GetSelectionHighlighterDesc_2 {
namespace Scaleform {
namespace Render {
namespace Text {

struct HighlightInfo
{
    unsigned int BackColor;
    unsigned int Color;
    unsigned int Style;
    unsigned char Type;
};

struct HighlightDesc
{
    uint64_t StartPos;
    uint64_t Length;
    int64_t Offset;
    uint64_t AdjStartPos;
    uint64_t GlyphNum;
    unsigned int Id;
    HighlightInfo Info;
};

class Highlighter
{
public:
    HighlightDesc* GetHighlighterPtr(unsigned int id);
    HighlightDesc* CreateHighlighter(const HighlightDesc& desc);
};

class DocView
{
    char basePart[16];
    void* pDocument;
    void* pFontManager;
    void* pDocumentListener;
    Highlighter* pHighlight;
    char middlePart[283];
    unsigned char RTFlags;

protected:
    HighlightDesc* GetSelectionHighlighterDesc() const;
};

// src: PC_PDB_2019 0x14228a540
HighlightDesc* DocView::GetSelectionHighlighterDesc() const
{
    if (!pHighlight || (RTFlags & 0x40))
        return 0;

    HighlightDesc* desc = pHighlight->GetHighlighterPtr(0x7fffffffu);
    if (desc)
        return desc;

    HighlightDesc newDesc;
    newDesc.Offset = -1;
    newDesc.AdjStartPos = 0;
    newDesc.GlyphNum = 0;
    newDesc.Info.Style = 0;
    newDesc.StartPos = 0;
    newDesc.Length = 0;
    newDesc.Id = 0x7fffffffu;
    newDesc.Info.BackColor = 0xff000000u;
    newDesc.Info.Color = 0xffffffffu;
    newDesc.Info.Type = 0x18;
    return pHighlight->CreateHighlighter(newDesc);
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_DocView_GetSelectionHighlighterDesc_2

// @f4 0x14228a5c0  Scaleform/render/text/Text_DocView.cpp:3508
namespace ns_Scaleform_Render_Text_DocView_GetSelectionTextColor {
namespace Scaleform {
namespace Render {
class Color {
    unsigned char Blue, Green, Red, Alpha;

public:
    Color(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha)
    {
        Red = red;
        Green = green;
        Blue = blue;
        Alpha = alpha;
    }

    unsigned long ToColor32() const { return *reinterpret_cast<const unsigned long*>(this); }
};

namespace Text {
struct HighlightInfo {
    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    unsigned Flags;

    enum { BackgroundColorFlag = 0x08 };

    Color GetBackgroundColor() const
    {
        return Flags & BackgroundColorFlag ? BackgroundColor : Color(0, 0, 0, 0);
    }
};

struct HighlightDesc {
    size_t StartPos;
    size_t Length;
    ptrdiff_t Offset;
    size_t AdjStartPos;
    size_t GlyphNum;
    unsigned Id;
    HighlightInfo Info;
};

class DocView {
protected:
    HighlightDesc* GetSelectionHighlighterDesc() const;

public:
    unsigned long GetSelectionTextColor() const;
};

// src: PC_PDB_2019 0x14228a5c0
unsigned long DocView::GetSelectionTextColor() const
{
    const HighlightDesc* selection = GetSelectionHighlighterDesc();
    return selection ? selection->Info.GetBackgroundColor().ToColor32() : 0xFFFFFFFFUL;
}
}
}
}
}   // namespace ns_Scaleform_Render_Text_DocView_GetSelectionTextColor

// @f4 0x14228a650  Scaleform/render/text/Text_DocView.cpp:438
namespace ns_Scaleform_Render_Text_DocView_GetText {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void Scaleform_Render_Text_StyledText_GetText(void*, void*);

void* Scaleform_Render_Text_DocView_GetText(Object* apArg1, void* apArg2)
{
    Scaleform_Render_Text_StyledText_GetText(apArg1->m10, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_Render_Text_DocView_GetText

// @f4 0x14228a670  Scaleform/render/text/Text_DocView.cpp:443
namespace ns_Scaleform_Render_Text_DocView_GetText_String {
struct DocView;

struct DocView
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void GetText();
};

void Scaleform_Render_Text_StyledText_GetText_String(void*);

void DocView::GetText()
{
    Scaleform_Render_Text_StyledText_GetText_String(m10);
}
}   // namespace ns_Scaleform_Render_Text_DocView_GetText_String

// @f4 0x14228a680  Scaleform/render/text/Text_DocView.h:648
namespace ns_Scaleform_Render_Text_DocView_GetTextAutoSize {
struct DocView {
    uint8_t unk00[0x149];
    uint8_t unk149;
    uint32_t GetTextAutoSize() const;
};

uint32_t DocView::GetTextAutoSize() const
{
    return (unk149 >> 4) & 3;
}
}   // namespace ns_Scaleform_Render_Text_DocView_GetTextAutoSize

// @f4 0x14228a690  Scaleform/render/text/Text_Highlight.h:121
namespace ns_Scaleform_Render_Text_HighlightInfo_GetTextColor {
namespace Scaleform {
namespace Render {
class Color {
    unsigned char Blue, Green, Red, Alpha;

public:
    Color(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha)
    {
        Red = red;
        Green = green;
        Blue = blue;
        Alpha = alpha;
    }
};

namespace Text {
struct HighlightInfo {
    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    unsigned Flags;

    enum { TextColorFlag = 0x10 };

    Color GetTextColor() const;
};

// src: PC_PDB_2019 0x14228a690
Color HighlightInfo::GetTextColor() const
{
    return Flags & TextColorFlag ? TextColor : Color(0, 0, 0, 0);
}
}
}
}
}   // namespace ns_Scaleform_Render_Text_HighlightInfo_GetTextColor

// @f4 0x14228a6d0  Scaleform/render/text/Text_DocView.cpp:2743
extern void Scaleform_Render_Text_DocView_Format(void);

float Scaleform_Render_Text_DocView_GetTextHeight(int64_t self)
{
  float value1;

  if ((*(uint8_t *)(self + 0x14b) & 3) != 0) {
    Scaleform_Render_Text_DocView_Format();
    *(uint8_t *)(self + 0x14b) = *(uint8_t *)(self + 0x14b) & 0xfc;
  }
  value1 = 0.0;
  if (*(uint32_t *)(self + 0xc4) != 0) {
    value1 = (float)*(uint32_t *)(self + 0xc4);
  }
  return value1;
}

// @f4 0x14228a7b0  Scaleform/render/text/Text_DocView.cpp:2731
extern void Scaleform_Render_Text_DocView_Format(void);

float Scaleform_Render_Text_DocView_GetTextWidth(int64_t self)
{
  float value1;

  if ((*(uint8_t *)(self + 0x14b) & 3) != 0) {
    Scaleform_Render_Text_DocView_Format();
    *(uint8_t *)(self + 0x14b) = *(uint8_t *)(self + 0x14b) & 0xfc;
  }
  value1 = 0.0;
  if (*(uint32_t *)(self + 0xc0) != 0) {
    value1 = (float)*(uint32_t *)(self + 0xc0);
  }
  return value1;
}

// @f4 0x14228a800  Scaleform/render/text/Text_DocView.cpp:2720
namespace ns_Scaleform_Render_Text_DocView_GetVScrollOffset {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
namespace Render
{
namespace Text
{
struct DocView
{
    uint8_t unknown000[0x70];
    uint32_t unknown070;
    uint8_t unknown074[0xd7];
    uint8_t unknown14b;

    void Format();
    unsigned int GetVScrollOffset();
};
}
}
}

unsigned int Scaleform::Render::Text::DocView::GetVScrollOffset()
{
    if (this->unknown14b & 3)
    {
        this->Format();
        this->unknown14b &= 0xfc;
    }
    return this->unknown070;
}
}   // namespace ns_Scaleform_Render_Text_DocView_GetVScrollOffset

// @f4 0x14228a840  Scaleform/render/text/Text_DocView.cpp:2894
namespace ns_Scaleform_Render_Text_DocView_GetViewRect {
struct Object;

struct DocView {
    uint8_t unk00[0xb0];
    uint8_t data;
    uint8_t unk_b1[0x14b - 0xb1];
    uint8_t flags;
    uint8_t* GetViewRect();
};
void Scaleform_Render_Text_DocView_Format(Object*);

uint8_t* DocView::GetViewRect()
{
    if (flags & 3) {
        Scaleform_Render_Text_DocView_Format((Object*)this);
        flags &= 0xfc;
    }
    return &data;
}
}   // namespace ns_Scaleform_Render_Text_DocView_GetViewRect

// @f4 0x14228b270  Scaleform/render/text/Text_DocView.cpp:1232
namespace ns_Scaleform_Render_Text_ParagraphFormatter_InitBidiText {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14228b270
typedef __int64 ptrdiff_t;
extern "C" void* memset(void* dst, int value, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static MemoryHeap*  __stdcall GetGlobalHeap()                 { return Scaleform_Memory_pGlobalHeap; }
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template <class T>
class RangeData : public Range
{
};
template <class T, class Array = Scaleform::Array<RangeData<T> > >
class RangeDataArray
{
public:
    class ConstIterator
    {
        const RangeDataArray<T, Array>* pArray;
        SPInt                           Index;
    };
};
}
namespace Scaleform {
class String
{
};
class StringDH : public String
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
};
}}
namespace Scaleform {
template<class C>
class IdentityHash
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
private:
    struct TableType
    {
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
    void* pHeap;
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
public:
    Container   mHash;
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashDH
    : public Hash<C, U, HashF, AllocatorDH<C, SID>, HashNode, Entry,
                HashSetDH<HashNode, typename HashNode::NodeHashF,
                    typename HashNode::NodeAltHashF, SID, Entry> >
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedDH
    : public HashDH<C, U, HashF, StatId, HashNode<C,U,HashF>,
    HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
template<class C, class U, int SID = Stat_Default_Mem, class HashF = IdentityHash<C> >
class HashIdentityDH
    : public HashUncachedDH<C, U, HashF, SID>
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
protected:
    friend class FontManagerBase;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
private:
    class Allocator* pAllocator;
};
template <typename T>
struct CachedPrimValue
{
    mutable T       Value;
    mutable UInt16  FormatCounter;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Paragraph : public NewOverrideBase<StatRender_Text_Mem>
{
    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;
    class TextBuffer
    {
        wchar_t* pText;
    public:
        wchar_t* ToWStr() const
        {
            return pText;
        }
    };
public:
    struct CharacterInfo
    {
        Ptr<TextFormat>     pFormat;
        UPInt               Index;
        wchar_t             Character;
    };
    class CharactersIterator
    {
        CharacterInfo                       PlaceHolder;
        const TextFormatArrayType*          pFormatInfo;
        TextFormatArrayType::ConstIterator  FormatIterator;
        const TextBuffer*                   pText;
        UPInt                               CurTextIndex;
    };
public:
    UPInt GetLength() const;
    const wchar_t* GetText() const  { return Text.ToWStr(); }
private:
    TextBuffer              Text;
};
class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
public:
    class ParagraphPtrWrapper
    {
    };
    typedef ArrayLH<ParagraphPtrWrapper>        ParagraphArrayType;
};
}}}
namespace Scaleform { namespace Render {
struct BlurFilterParams
{
    unsigned            Mode;
    unsigned            Passes;
    float               BlurX, BlurY;
    PointF              Offset;
    float               Strength;
    Color               Colors[2];
};
}}
namespace Scaleform { namespace Render { namespace Text {
struct TextFilter : public RefCountBaseNTS<TextFilter, StatRender_Text_Mem>
{
    float            BlurX, BlurY;
    float            BlurStrength;
    BlurFilterParams ShadowParams;
    unsigned         ShadowFlags;
    float            ShadowAngle, ShadowDistance;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct LineBufferGeometry
{
    unsigned    FirstVisibleLinePos;
    RectF       VisibleRect;
    UInt8    Flags;
};
class LineBuffer
{
public:
    class GlyphEntry
    {
    };
    union FormatDataEntry
    {
        FontHandle*             pFont;
        ImageDesc*              pImage;
        UInt32                  ColorV;
    };
    class GlyphInserter
    {
        GlyphEntry*         pGlyphs;
        FormatDataEntry*    pNextFormatData;
        unsigned            GlyphIndex;
        unsigned            GlyphsCount;
        unsigned            FormatDataIndex;
    };
    class Line
    {
    };
public:
    ArrayLH<Line*>          Lines;
    LineBufferGeometry      Geom;
    class TextLineAllocator
    {
    public:
    } LineAllocator;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class CompositionStringBase : public RefCountBase<CompositionStringBase, StatRender_Text_Mem>
{
};
class EditorKitBase : public RefCountBase<EditorKitBase, StatRender_Text_Mem>
{
};
class DocView : public RefCountBase<DocView, StatRender_Text_Mem>
{
    friend class ParagraphFormatter;
public:
    typedef HashIdentityDH<const TextFormat*, Ptr<FontHandle>, StatRender_Text_Mem> FontCache;
public:
    struct LineFormatDesc
    {
    };
    class DocumentListener : public RefCountBaseNTS<DocumentListener, StatRender_Text_Mem>
    {
    protected:
        enum
        {
            Mask_OnLineFormat       = 0x01,
            Mask_OnScroll           = 0x02,
            Mask_OnMaxScrollChanged = 0x04,
            Mask_OnViewChanged      = 0x08,
            Mask_BidirectionalText  = 0x10,
            Mask_All = (Mask_OnLineFormat | Mask_OnScroll | Mask_OnMaxScrollChanged | Mask_OnViewChanged)
        };
        UInt8           HandlersMask;
    public:
        bool DoesHandleBidirectionalText() const { return (HandlersMask & Mask_BidirectionalText) != 0; }
        virtual bool    View_OnLineFormat(DocView&, LineFormatDesc&) ;
        virtual bool    View_PrepareBidiText(DocView&, const wchar_t* paraText, UPInt textLen,
                                             wchar_t* newParaText, unsigned* indexMap, bool* mirroredBits);
    };
    struct ImageSubstitutor : public NewOverrideBase<StatRender_Text_Mem>
    {
    };
    struct FindFontInfo
    {
        FontCache*          pFontCache;
        const TextFormat*   pCurrentFormat;
        const TextFormat*   pPrevFormat;
        Ptr<FontHandle>     pCurrentFont;
    };
protected:
    void SetBidirectionalTextRTFlag()     { RTFlags |= RTFlags_HasBidirectionalText; }
    void ClearBidirectionalTextRTFlag()   { RTFlags &= (~RTFlags_HasBidirectionalText); }
public:
    bool IsBidirectionalTextEnabled() const
    {
        return (FlagsEx & FlagsEx_BidiEnabled) && pDocumentListener &&
            pDocumentListener->DoesHandleBidirectionalText();
    }
public:
    class DocumentText : public StyledText
    {
    };
protected:
    Ptr<DocumentText>       pDocument;
    Ptr<FontManagerBase>    pFontManager;
    Ptr<DocumentListener>   pDocumentListener;
    struct HighlightDescLoc : public NewOverrideBase<StatRender_Text_Mem>
    {
    } *pHighlight;
    ImageSubstitutor*       pImageSubstitutor;
    UPInt                   BeginSelection, EndSelection;
    Text::LineBuffer        mLineBuffer;
    RectF                   ViewRect;
    unsigned                TextWidth;
    unsigned                TextHeight;
    unsigned                MaxLength;
    CachedPrimValue<unsigned> MaxVScroll;
    Ptr<EditorKitBase>      pEditorKit;
    TextFilter              Filter;
    Ptr<Log>                pLog;
    UInt32                  BorderColor, BackgroundColor;
    UInt16                  FormatCounter;
    float                   Outline;
    UInt8                   Flags;
    UInt8                   AlignProps;
    enum
    {
        FlagsEx_FauxBold    = 0x1,
        FlagsEx_FauxItalic  = 0x2,
        FlagsEx_BidiEnabled = 0x4,
        FlagsEx_ForceVector = 0x8
    };
    UInt8                           FlagsEx;
    enum
    {
        RTFlags_ReformatReq         = 0x1,
        RTFlags_CompleteReformatReq = 0x2,
        RTFlags_HasFontScaleFactor  = 0x4,
        RTFlags_CompressCRLF        = 0x8,
        RTFlags_FontErrorDetected   = 0x10,
        RTFlags_BitmapFontUsed      = 0x20,
        RTFlags_HasBidirectionalText= 0x40
    };
    UInt8                           RTFlags;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class RightToLeftIterator
{
    typedef Paragraph::CharacterInfo CharacterInfo;
public:
    void Init(const Paragraph& paragraph, const wchar_t* text, unsigned len,
        const unsigned* indexMap, const bool* mirroredBits)
    {
        pParagraph = &paragraph;
        ParaText   = text;
        ParaLen    = len;
        IndexMap   = indexMap;
        MirroredBits=mirroredBits;
        Index      = int(len) - 1;
        VIndex     = 0;
    }
protected:
    const Paragraph*            pParagraph;
    const wchar_t*              ParaText;
    const unsigned*             IndexMap;
    const bool*                 MirroredBits;
    unsigned                    ParaLen;
    int                         Index;
    unsigned                    VIndex;
    CharacterInfo               PlaceHolder;
};
class GFxLineCursor
{
public:
    LineBuffer::GlyphEntry*     pPrevGrec;
    Ptr<FontHandle>             pLastFont;
    unsigned                    LastCharCode;
    unsigned                    LastGlyphIndex;
    float                       LastAdvance;
    int                         LastGlyphWidth;
    int                         FirstGlyphWidth;
    Ptr<CompositionStringBase>  pComposStr;
    UPInt                       ComposStrPosition;
    UPInt                       ComposStrLength;
    UPInt                       ComposStrCurPos;
    DocView*                    pDocView;
    const Paragraph*            pParagraph;
    int                         LineWidthWithoutTrailingSpaces;
    unsigned                    LineLength;
    float                       MaxFontAscent;
    float                       MaxFontDescent;
    float                       MaxFontLeading;
    Paragraph::CharactersIterator CharIter;
    Paragraph::CharacterInfo    CharInfoHolder;
    int                         Indent;
    int                         LeftMargin;
    int                         RightMargin;
    LineBuffer::GlyphInserter   GlyphIns;
    unsigned                    NumOfSpaces;
    unsigned                    NumOfTrailingSpaces;
    float                       FontScaleFactor;
    RightToLeftIterator         RLCharIter;
    bool                        RightToLeft;
    UPInt                       NumChars;
};
class ParagraphFormatter
{
    DocView*                        pDocView;
    const Paragraph*                pParagraph;
    const ParagraphFormat*          pParaFormat;
    LineBuffer::Line*               pTempLine;
    GFxLineCursor                   LineCursor;
    DocView::FontCache              FontCache;
    DocView::FindFontInfo           FindFontInfo;
    GFxLineCursor                   StartPoint, HalfPoint, WordWrapPoint;
    float                           TextRectWidth;
    unsigned                        TabStopsNum, TabStopsIndex;
    unsigned                        DeltaText;
    int                             Pass;
    bool                            HyphenationRequested;
    unsigned                        RequestedWordWrapPos;
    wchar_t                         TextBufForCustomFormat[256];
    wchar_t*                        pTextBufForCustomFormat;
    UPInt                           TextBufLen;
    unsigned                        NewLen;
    unsigned                        NewSize;
    wchar_t*                        NewParaText;
    unsigned*                       IndexMap;
    bool*                           MirroredBits;
public:
    void InitBidiText();
};
void ParagraphFormatter::InitBidiText()
{
    if (pDocView->IsBidirectionalTextEnabled())
    {
        const UPInt len = pParagraph->GetLength();
        if (len > NewSize)
        {
            NewSize = unsigned(len);
            Scaleform::Memory::Free((NewParaText));
            Scaleform::Memory::Free((IndexMap));
            Scaleform::Memory::Free((MirroredBits));
            NewParaText = (wchar_t*)Scaleform::Memory::AllocInHeap((Memory::GetGlobalHeap()),(sizeof(wchar_t)*len));
            IndexMap = (unsigned*)Scaleform::Memory::AllocInHeap((Memory::GetGlobalHeap()),(sizeof(unsigned)*len));
            MirroredBits = (bool*)Scaleform::Memory::AllocInHeap((Memory::GetGlobalHeap()),(sizeof(bool)*len));
        }
        NewLen = unsigned(len);
        memset(NewParaText, 0, sizeof(NewParaText[0])*len);
        memset(IndexMap, 0, sizeof(IndexMap[0])*len);
        memset(MirroredBits, 0, sizeof(MirroredBits[0])*len);
        LineCursor.RightToLeft = pDocView->pDocumentListener->View_PrepareBidiText(*pDocView, pParagraph->GetText(),
            len, NewParaText, IndexMap, MirroredBits);
        if (LineCursor.RightToLeft)
        {
            LineCursor.RLCharIter.Init(*pParagraph, NewParaText, NewLen, IndexMap, MirroredBits);
            pDocView->SetBidirectionalTextRTFlag();
        }
        else
        {
            LineCursor.RightToLeft = false;
        }
    }
    else
        pDocView->ClearBidirectionalTextRTFlag();
}
}}}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormatter_InitBidiText

// @f4 0x14228b470  Scaleform/render/text/Text_DocView.cpp:1271
namespace ns_Scaleform_Render_Text_ParagraphFormatter_InitCustomWordWrapping {
// src: PC_PDB_2019 0x14228b470 (function name, class names)
// src: PDB 1.10.155 (member and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
    };

    // src: PDB 1.10.155 (member, operator->, conversion)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        namespace Text
        {
            class DocView;

            // src: PDB 1.10.155 (member, AllocText)
            class Allocator
            {
            public:
                wchar_t* AllocText(unsigned __int64 numChar) { return static_cast<wchar_t*>(pHeap->Alloc(numChar * sizeof(wchar_t), 0)); }

                uint8_t unknown000[0x30];
                MemoryHeap* pHeap;
            };

            // src: PDB 1.10.155 (GetAllocator)
            class StyledText
            {
                friend class DocView;

            protected:
                Allocator* GetAllocator() const;
            };

            // src: PDB 1.10.155 (slots)
            class CompositionStringBase
            {
            public:
                virtual ~CompositionStringBase();
                virtual void unknown008();
                virtual void unknown010();
                virtual const wchar_t* GetText() const = 0;
            };

            // src: PDB 1.10.155 (members, GetText, GetStartIndex, GetLength)
            class Paragraph
            {
            public:
                class TextBuffer
                {
                public:
                    wchar_t* ToWStr() const { return pText; }

                    wchar_t* pText;
                    uint8_t unknown008[0x10];
                };

                const wchar_t* GetText() const { return Text.ToWStr(); }
                unsigned __int64 GetStartIndex() const { return StartIndex; }
                unsigned __int64 GetLength() const;

                TextBuffer Text;
                uint8_t unknown018[0x20];
                unsigned __int64 StartIndex;
            };

            // src: PDB 1.10.155 (members, DocumentText, DocumentListener, GetAllocator)
            class DocView
            {
            public:
                class DocumentText : public StyledText
                {
                };

                class DocumentListener
                {
                public:
                    // 1: the listener formats lines itself
                    bool DoesHandleLineFormat() const { return (HandlersMask & 1) != 0; }

                    uint8_t unknown000[0x10];
                    unsigned char HandlersMask;
                };

                Allocator* GetAllocator() { return pDocument->GetAllocator(); }

                uint8_t unknown000[0x10];
                Ptr<DocumentText> pDocument;
                uint8_t unknown018[0x8];
                Ptr<DocumentListener> pDocumentListener;
            };

            // src: PDB 1.10.155 (members)
            class GFxLineCursor
            {
            public:
                uint8_t unknown000[0x28];
                Ptr<CompositionStringBase> pComposStr;
                unsigned __int64 ComposStrPosition;
                unsigned __int64 ComposStrLength;
                uint8_t unknown040[0x120];
            };

            // src: PDB 1.10.155 (members, InitCustomWordWrapping)
            class ParagraphFormatter
            {
            public:
                void InitCustomWordWrapping();

                DocView* pDocView;
                const Paragraph* pParagraph;
                uint8_t unknown010[0x10];
                GFxLineCursor LineCursor;
                uint8_t unknown180[0x46c];
                bool HasLineFormatHandler;
                wchar_t TextBufForCustomFormat[256];
                wchar_t* pTextBufForCustomFormat;
                unsigned __int64 TextBufLen;
            };

            void ParagraphFormatter::InitCustomWordWrapping()
            {
                HasLineFormatHandler = (pDocView->pDocumentListener && pDocView->pDocumentListener->DoesHandleLineFormat());
                pTextBufForCustomFormat = 0;

                // the line format handler gets the paragraph's text with the composition string put in
                if (HasLineFormatHandler)
                {
                    unsigned __int64 size = pParagraph->GetLength();
                    bool composing = (LineCursor.ComposStrPosition >= pParagraph->GetStartIndex() &&
                                      LineCursor.ComposStrPosition <= pParagraph->GetStartIndex() + pParagraph->GetLength());
                    if (composing)
                    {
                        size = pParagraph->GetLength() + LineCursor.ComposStrLength;
                    }

                    // the formatter's own buffer when the text fits, a heap one otherwise
                    wchar_t* buffer;
                    if (size < sizeof(TextBufForCustomFormat) / sizeof(TextBufForCustomFormat[0]))
                    {
                        buffer = TextBufForCustomFormat;
                    }
                    else
                    {
                        buffer = pDocView->GetAllocator()->AllocText(size + 1);
                    }

                    const wchar_t* text = pParagraph->GetText();
                    if (composing && LineCursor.ComposStrLength > 0)
                    {
                        unsigned __int64 offset = LineCursor.ComposStrPosition - pParagraph->GetStartIndex();
                        memcpy(buffer, text, offset * sizeof(wchar_t));
                        text += offset;
                        memcpy(buffer + offset, LineCursor.pComposStr->GetText(), LineCursor.ComposStrLength * sizeof(wchar_t));
                        memcpy(buffer + offset + LineCursor.ComposStrLength, text, (pParagraph->GetLength() - offset) * sizeof(wchar_t));
                    }
                    else
                    {
                        memcpy(buffer, text, size * sizeof(wchar_t));
                    }
                    buffer[size] = 0;
                    pTextBufForCustomFormat = buffer;
                    TextBufLen = size;
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormatter_InitCustomWordWrapping

// @f4 0x14228b980  Scaleform/render/text/Text_DocView.cpp:103
namespace ns_Scaleform_Render_Text_ImageSubstCmp_InsLess {
struct FixedWStr {
    unsigned short Data[24]; // +0x00
    unsigned char Len;       // +0x30
};

struct WStrRef {
    const unsigned short* pStr; // +0x00
    unsigned __int64 Len;       // +0x08
};

static inline int CompareWStr(const unsigned short* s1, unsigned __int64 len1, const unsigned short* s2, unsigned __int64 len2) {
    if (len1) {
        int ilen2 = static_cast<int>(len2);
        int ilen1 = static_cast<int>(len1);
        unsigned int c1, c2;
        do {
            c1 = *s1++;
            c2 = *s2++;
            --len1;
        } while (len1 && c1 && c1 == c2 && --len2);
        if (c1 == c2 && len2 && len1)
            return ilen1 - ilen2;
        return static_cast<int>(c1) - static_cast<int>(c2);
    }
    return -static_cast<int>(len2);
}

int LessWStr(const FixedWStr& p1, const WStrRef& p2) {
    return (-CompareWStr(p2.pStr, p2.Len, p1.Data, p1.Len)) < 0;
}
}   // namespace ns_Scaleform_Render_Text_ImageSubstCmp_InsLess

// @f4 0x14228ba10  Scaleform/kernel/sf_array.h:597
namespace ns_Scaleform_ArrayBase_InsertAt_DocView {
void* memmove_2(void* destination, const void* source, unsigned __int64 size);   // CRT memmove

namespace Scaleform {

template<class T, int N> struct AllocatorLH {
    static void ConstructArray(T* p, size_t n) {
        for (size_t i = 0; i < n; ++i) ::new (&p[i]) T();
    }
    static void Construct(T* p, const T& val) { ::new (p) T(val); }
    static void CopyArray(T* out, const T* in, size_t n) { memmove_2(out, in, n * sizeof(T)); }
};
struct ArrayDefaultPolicy { uint64_t Capacity; };

template<class T>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr& src) { if (src.pObject) ++src.pObject->RefCount; pObject = src.pObject; }
    T* pObject;
};

namespace Render { namespace Text {

class ImageDesc
{
public:
    uint64_t pad;
    uint32_t RefCount;
};

namespace DocView {
struct ImageSubstitutor
{
    struct Element
    {
        Element() {}
        wchar_t SubString[20];
        Ptr<ImageDesc> pImageDesc;
        unsigned char SubStringLen;
    };
};
}
}}

template<class T, class A, class P>
struct ArrayDataBase
{
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);
    T* Data;
    unsigned __int64 Size;
    P Policy;
};

template<class T, class A, class P>
struct ArrayData : public ArrayDataBase<T, A, P> {
    typedef A Allocator;
    void Resize(size_t newSize) {
        size_t oldSize = this->Size;
        this->ResizeNoConstruct(this, newSize);
        if (newSize > oldSize) {
            A::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    }
};

template<class D>
struct ArrayBase
{
    typedef Render::Text::DocView::ImageSubstitutor::Element T;
    void InsertAt(unsigned __int64 index, const T& val);
    size_t GetSize() const { return Data.Size; }
    D Data;
};

// src: PC_PDB_2019 0x14228ba10
template<class D>
void ArrayBase<D>::InsertAt(unsigned __int64 index, const T& val)
{
    Data.Resize(GetSize() + 1);
    if (index < GetSize() - 1)
        D::Allocator::CopyArray(Data.Data + index + 1, Data.Data + index, GetSize() - 1 - index);
    D::Allocator::Construct(Data.Data + index, val);
}

template struct ArrayBase<ArrayData<Render::Text::DocView::ImageSubstitutor::Element, AllocatorLH<Render::Text::DocView::ImageSubstitutor::Element, 2>, ArrayDefaultPolicy> >;

}
}   // namespace ns_Scaleform_ArrayBase_InsertAt_DocView

// @f4 0x14228bb10  Scaleform/render/text/Text_LineBuffer.h:1007
struct Counter
{
    void* target;
    uint32_t unk08;
    uint32_t unk0c;
    int32_t count;
};

void Scaleform_Render_Text_LineBuffer_InsertNewLine(void* target, int32_t index, int32_t a, int32_t b, int32_t c);

void Scaleform_Render_Text_LineBuffer_Iterator_InsertNewLine(Counter* counter, int32_t a, int32_t b, int32_t c)
{
    int32_t index = counter->count;
    if (index < 0)
        index = *(int32_t*)((uint8_t*)counter->target + 8);
    else if (index == -1)
        index = *(int32_t*)((uint8_t*)counter->target + 8);

    Scaleform_Render_Text_LineBuffer_InsertNewLine(counter->target, index, a, b, c);
    ++counter->count;
}

// @f4 0x14228bb50  Scaleform/render/text/Text_DocView.cpp:527
namespace ns_Scaleform_Render_Text_DocView_InsertText {
// src: PC_PDB_2019 0x14228bb50

namespace Scaleform {
namespace Render {
namespace Text {

struct StyledText
{
    enum NewLinePolicy
    {
        NewLinePolicy_None = 0,
        NewLinePolicy_Insert = 1
    };

    unsigned __int64 InsertString(wchar_t const* pstr, unsigned __int64 startPos, unsigned __int64 strLen, NewLinePolicy policy);
};

struct DocView
{
    void* vptr;
    unsigned __int64 refCount;
    StyledText* pDocument;

    unsigned __int64 InsertText(wchar_t const* pstr, unsigned __int64 startPos, unsigned __int64 strLen);
};

unsigned __int64 DocView::InsertText(wchar_t const* pstr, unsigned __int64 startPos, unsigned __int64 strLen)
{
    return pDocument->InsertString(pstr, startPos, strLen, StyledText::NewLinePolicy_Insert);
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_DocView_InsertText

// @f4 0x14228bbc0  Scaleform/render/text/Text_WWHelper.h:56
namespace ns_Scaleform_Render_Text_WordWrapHelper_IsAsianChar {
namespace Scaleform
{
	namespace Render
	{
		namespace Text
		{
			class WordWrapHelper
			{
			public:
				enum { WWT_NoHangulWrap = 4 };
				static bool IsAsianChar(unsigned wwMode, wchar_t c);

			private:
				static bool InRange(wchar_t c, wchar_t lo, wchar_t hi) { return static_cast<wchar_t>(c - lo) <= static_cast<wchar_t>(hi - lo); }
			};

			// src: PC_PDB_2019 0x14228bbc0
			bool WordWrapHelper::IsAsianChar(unsigned wwMode, wchar_t c)
			{
				if (wwMode & WWT_NoHangulWrap) {
					if (InRange(c, 0x1100, 0x11FF) || InRange(c, 0x3130, 0x318F) || InRange(c, 0xAC00, 0xD7A3))
						return false;
				}
				return InRange(c, 0x1100, 0x11FF) || InRange(c, 0x3000, 0xD7AF) || InRange(c, 0xF900, 0xFAFF) || InRange(c, 0xFF00, 0xFFDC);
			}
		}
	}
}
}   // namespace ns_Scaleform_Render_Text_WordWrapHelper_IsAsianChar

// @f4 0x14228bc60  Scaleform/render/text/Text_DocView.h:539
namespace ns_Scaleform_Render_Text_DocView_IsAutoFit {
struct DocView
{
    uint8_t unk000[0x148];
    uint8_t flags;
    uint32_t IsAutoFit();
};

uint32_t DocView::IsAutoFit()
{
    return flags >> 7;
}
}   // namespace ns_Scaleform_Render_Text_DocView_IsAutoFit

// @f4 0x14228bc70  Scaleform/render/text/Text_DocView.h:511
namespace ns_Scaleform_Render_Text_DocView_IsAutoSizeX {
struct DocView;

struct DocView
{
    uint8_t pad0[0x148];
    unsigned char m148; // +0x148
    int IsAutoSizeX();
};


int DocView::IsAutoSizeX()
{
    return m148 & 1;
}
}   // namespace ns_Scaleform_Render_Text_DocView_IsAutoSizeX

// @f4 0x14228bc80  Scaleform/render/text/Text_DocView.h:515
namespace ns_Scaleform_Render_Text_DocView_IsAutoSizeY {
struct DocView {
    uint8_t unk00[0x148];
    uint8_t flags;
    uint32_t IsAutoSizeY() const;
};

uint32_t DocView::IsAutoSizeY() const
{
    return (flags >> 1) & 1;
}
}   // namespace ns_Scaleform_Render_Text_DocView_IsAutoSizeY

// @f4 0x14228bc90  Scaleform/render/text/Text_DocView.h:542
struct Inner
{
    uint8_t unk00[0x10];
    uint8_t flags10;
};

struct Outer
{
    uint8_t unk00[0x20];
    Inner* inner;
    uint8_t unk28[0x122];
    uint8_t flags14a;
};

bool Scaleform_Render_Text_DocView_IsBidirectionalTextEnabled(Outer* outer)
{
    if ((outer->flags14a & 4) != 0)
    {
        Inner* inner = outer->inner;
        if (inner != 0 && (inner->flags10 & 0x10) != 0)
            return true;
    }
    return false;
}

// @f4 0x14228bcb0  Scaleform/render/text/Text_DocView.h:358
namespace ns_Scaleform_Render_Text_DocView_IsBidirectionalTextRTFlagSet {
struct DocView {
    uint8_t unk00[0x14b];
    uint8_t unk14b;
    uint32_t IsBidirectionalTextRTFlagSet();
};

uint32_t DocView::IsBidirectionalTextRTFlagSet()
{
    return (unk14b >> 6) & 1;
}
}   // namespace ns_Scaleform_Render_Text_DocView_IsBidirectionalTextRTFlagSet

// @f4 0x14228bcc0  Scaleform/render/text/Text_DocView.h:353
class Scaleform_Render_Text_DocView_IsBitmapFontFlagSet_Class
{
public:
    bool Scaleform_Render_Text_DocView_IsBitmapFontFlagSet() const;

    unsigned char unknown000[0x14b];
    uint8_t flags;
};

bool Scaleform_Render_Text_DocView_IsBitmapFontFlagSet_Class::Scaleform_Render_Text_DocView_IsBitmapFontFlagSet() const
{
    return (flags >> 5) & 1;
}

// @f4 0x14228bcd0  Scaleform/render/text/Text_Core.h:442
namespace ns_Scaleform_Render_Text_ParagraphFormat_IsCenterAlignment {
// src: PC_PDB_2019 0x14228bcd0
namespace Scaleform {
namespace Render {
namespace Text {

class ParagraphFormat {
    void* pAllocator;            // 0
    unsigned int RefCount;       // 8
    unsigned int* pTabStops;     // 16
    unsigned short BlockIndent;  // 24
    short Indent;                // 26
    short Leading;               // 28
    unsigned short LeftMargin;   // 30
    unsigned short RightMargin;  // 32
    union {
        unsigned short PresentMask;     // 34
        unsigned char PresentMaskByte;  // 34
    };

public:
    bool IsCenterAlignment() const;
};

bool ParagraphFormat::IsCenterAlignment() const {
    if ((PresentMaskByte & 1) && ((PresentMask & 0x600) == 0x600))
        return true;
    return false;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_ParagraphFormat_IsCenterAlignment

// @f4 0x14228bcf0  Scaleform/render/text/Text_DocView.h:322
class ScaleformDocView;

// Reads the RTFlags byte of the document view; bit 1 requests a complete reformat.
// src: PC_PDB_2019 0x14228bcf0
bool Scaleform_Render_Text_DocView_IsCompleteReformatReq(const ScaleformDocView* apView)
{
    return (*((const unsigned char*)apView + 0x14b) >> 1) & 1;
}

// @f4 0x14228bd00  Scaleform/render/text/Text_LineBuffer.h:673
namespace ns_Scaleform_Render_Text_LineBuffer_Line_IsData8 {
namespace Scaleform {
namespace Render {
namespace Text {

struct LineBuffer
{
    struct LineData32 { unsigned long Data[8]; };
    struct LineData8 { unsigned long Data[4]; };

    struct Line
    {
        unsigned long MemSize;
        LineData32 Data32;
        LineData8 Data8;

        bool IsData8() const;
    };
};

bool Scaleform::Render::Text::LineBuffer::Line::IsData8() const // src: PC_PDB_2019 0x14228bd00
{
    return (MemSize >> 31) != 0;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_LineBuffer_Line_IsData8

// @f4 0x14228bd10  Scaleform/kernel/sf_hash.h:1203
namespace ns_Scaleform_HashsetNodeEntry_IsEmpty_Render {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetNodeEntry_IsEmpty_Render(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace ns_Scaleform_HashsetNodeEntry_IsEmpty_Render

// @f4 0x14228bd20  Scaleform/render/text/Text_DocView.cpp:900
struct Target
{
    uint8_t unk00[0xa0];
    void* unkA0;
    uint64_t unkA8;
    uint8_t unkB0[0x12c - 0xb0];
    int32_t unk12C;
    uint8_t unk130[0x150 - 0x130];
    uint8_t unk150;
};

bool Scaleform_Render_Text_GFxLineCursor_IsFinished(Target* target)
{
    if (target->unk150 == 0)
    {
        void* block = target->unkA0;
        if (block != 0)
        {
            void* end = *(void**)((char*)block + 8);
            if (target->unkA8 < (uint64_t)end)
                return false;
        }

        return true;
    }

    if (target->unk12C < 0)
        return true;

    return false;
}

// @f4 0x14228bd60  Scaleform/render/text/Text_LineBuffer.h:404
namespace ns_Scaleform_Render_Text_LineBuffer_GlyphInserter_IsFinished {
struct GlyphInserter
{
    void* pGlyphs;
    uint8_t unknown008[0x8];
    uint32_t GlyphIndex;
    uint32_t GlyphsCount;
    bool IsFinished();
};

bool GlyphInserter::IsFinished()
{
    if (pGlyphs && GlyphIndex < GlyphsCount)
        return false;
    return true;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_GlyphInserter_IsFinished

// @f4 0x14228bd80  Scaleform/render/text/Text_LineBuffer.h:342
struct UnknownData
{
    uint64_t unknown000;
    uint64_t unknown008;
};

bool Scaleform_Render_Text_LineBuffer_GlyphIterator_IsFinished(const UnknownData* object)
{
    if (object->unknown000 == 0 || object->unknown000 >= object->unknown008)
        return true;
    return false;
}

// @f4 0x14228bda0  Scaleform/render/text/Text_LineBuffer.h:932
namespace ns_Scaleform_Render_Text_LineBuffer_Iterator_IsFinished {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Render {
namespace Text {

struct LineBuffer
{
    uint8_t unknown000[8];
    uint64_t length;
};

struct LineBufferIterator
{
    LineBuffer* buffer;
    uint8_t unknown008[8];
    uint32_t position;
};

bool Scaleform_Render_Text_LineBuffer_Iterator_IsFinished(const LineBufferIterator* object)
{
    LineBuffer* buffer = object->buffer;
    if (buffer != NULL)
    {
        uint64_t position = object->position;
        if (position < buffer->length && (int32_t)position >= 0)
            return false;
    }
    return true;
}

}
}
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_Iterator_IsFinished

// @f4 0x14228bdc0  Scaleform/render/text/Text_DocView.cpp:749
namespace ns_Scaleform_Render_Text_RightToLeftIterator_IsFinished {
struct RightToLeftIterator;

struct RightToLeftIterator
{
    uint8_t pad0[0x24];
    int Index; // +0x24
    bool IsFinished();
};


bool RightToLeftIterator::IsFinished()
{
    return (Index < 0);
}
}   // namespace ns_Scaleform_Render_Text_RightToLeftIterator_IsFinished

// @f4 0x14228bdd0  Scaleform/render/text/Text_DocView.cpp:950
namespace ns_Scaleform_Render_Text_GFxLineCursor_IsInsideComposStr {
struct GFxLineCursor;
struct CompositionStringBase;
struct Paragraph;
struct Object4;

struct GFxLineCursor
{
    uint8_t pad0[0x28];
    CompositionStringBase* m28;
    uint8_t pad30[0x10];
    void* m40;
    uint8_t pad48[0x8];
    Paragraph* m50;
    uint8_t pad58[0x18];
    unsigned char m70;
    bool IsInsideComposStr();
};

struct CompositionStringBase
{
    virtual void vf0();
    virtual void* GetPosition();
    virtual void* GetLength();
};

struct Paragraph
{
    uint8_t pad0[0x38];
    void* m38;
};

struct Object4
{
    uint8_t pad0[0x8];
    __int64 m8;
};

Object4* Scaleform_Render_Text_Paragraph_CharactersIterator_operator_mul(void*);

bool GFxLineCursor::IsInsideComposStr()
{
    if (m28 != 0)
    {
        if (m28->GetLength() != 0)
        {
            Object4* value = Scaleform_Render_Text_Paragraph_CharactersIterator_operator_mul(&m70);
            void* rbx = (uint8_t*)m50->m38 + value->m8;
            if (rbx >= m28->GetPosition())
            {
                if (m40 < m28->GetLength())
                {
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace ns_Scaleform_Render_Text_GFxLineCursor_IsInsideComposStr

// @f4 0x14228be70  Scaleform/render/text/Text_WWHelper.h:95
namespace ns_Scaleform_Render_Text_WordWrapHelper_IsLineBreakOpportunityAt {
// Deciding whether a line may break between two characters: after white space, around Asian characters or after a
// hyphen, unless the next character is white space or the characters forbid starting or ending a line.

namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
typedef unsigned long UInt32;

extern const UInt16 Scaleform_UnicodeSpaceBits[];

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0)
        return 0;
    if (offset == 1)
        return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

inline int SFiswspace(wchar_t charCode)
{
    return UnicodeCharIs(Scaleform_UnicodeSpaceBits, charCode);
}

namespace Render { namespace Text {

class WordWrapHelper
{
public:
    enum
    {
        Cannot_Start_Line = 1,
        Cannot_End_Line = 2
    };

    static bool IsAsianChar(unsigned wwMode, wchar_t c);
    static bool FindCharWithFlags(unsigned wwMode, wchar_t c, unsigned charBreakFlags);
    static bool IsLineBreakOpportunityAt(unsigned wwMode, wchar_t prevChar, wchar_t curChar);
};

// src: PC_PDB_2019 0x14228be70
bool WordWrapHelper::IsLineBreakOpportunityAt(unsigned wwMode, wchar_t prevChar, wchar_t curChar)
{
    if (prevChar == 0)
        return false;
    return (SFiswspace(prevChar) || IsAsianChar(wwMode, curChar) || IsAsianChar(wwMode, prevChar) || prevChar == '-') &&
           !SFiswspace(curChar) && !FindCharWithFlags(wwMode, curChar, Cannot_Start_Line) &&
           !FindCharWithFlags(wwMode, prevChar, Cannot_End_Line);
}

}}
}
}   // namespace ns_Scaleform_Render_Text_WordWrapHelper_IsLineBreakOpportunityAt

// @f4 0x14228bfe0  Scaleform/render/text/Text_WWHelper.h:72
namespace ns_Scaleform_Render_Text_WordWrapHelper_IsNonStartingChar {
extern "C" const unsigned short Scaleform_UnicodeSpaceBits[];

namespace Scaleform {
static int IsSpaceCharacter(wchar_t character)
{
    const unsigned page = Scaleform_UnicodeSpaceBits[character >> 8];
    if (!page)
        return 0;
    if (page == 1)
        return 1;
    const unsigned bits = Scaleform_UnicodeSpaceBits[page + ((character >> 4) & 15)];
    return (bits & (1u << (character & 15))) != 0;
}
namespace Render { namespace Text {
class WordWrapHelper {
public:
    static bool FindCharWithFlags(unsigned mode, wchar_t character, unsigned flags);
    static bool IsNonStartingChar(unsigned mode, wchar_t character);
};

// src: PC_PDB_2019 0x14228bfe0
bool WordWrapHelper::IsNonStartingChar(unsigned wwMode, wchar_t c)
{
    return IsSpaceCharacter(c) || FindCharWithFlags(wwMode, c, 1);
}
}}}
}   // namespace ns_Scaleform_Render_Text_WordWrapHelper_IsNonStartingChar

// @f4 0x14228c080  Scaleform/render/text/Text_DocView.cpp:2842
namespace ns_Scaleform_Render_Text_DocView_IsReadOnly {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct EditorKitBase
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual bool unknown010() = 0;
};

struct DocView
{
    uint8_t unknown000[0xd8];
    EditorKitBase* unknown0d8;
    bool IsReadOnly() const;
};

bool DocView::IsReadOnly() const
{
    EditorKitBase* iface = unknown0d8;
    if (iface != NULL && !iface->unknown010())
        return false;
    return true;
}
}   // namespace ns_Scaleform_Render_Text_DocView_IsReadOnly

// @f4 0x14228c6b0  Scaleform/render/text/Text_DocView.cpp:107
namespace ns_Scaleform_Render_Text_ImageSubstCmp_Less {
struct Element {
    unsigned short Data[24]; // +0x00
    unsigned char Len;       // +0x30
};

struct Comparable {
    const unsigned short* Str; // +0x00
    unsigned __int64 MaxSize;       // +0x08
};

static inline int CompareWStr2(const unsigned short* s1, unsigned __int64 len1, const unsigned short* s2, unsigned __int64 len2) {
    if (len1) {
        int ilen2 = static_cast<int>(len2);
        int ilen1 = static_cast<int>(len1);
        unsigned int c1, c2;
        do {
            c1 = *s1++;
            c2 = *s2++;
            --len1;
        } while (len1 && c1 && c1 == c2 && --len2);
        if (c1 == c2 && len2)
            return ilen1 - ilen2;
        return static_cast<int>(c1) - static_cast<int>(c2);
    }
    return -static_cast<int>(len2);
}

int LessWStr(const Element& p1, const Comparable& p2) {
    return (-CompareWStr2(p2.Str, p2.MaxSize, p1.Data, p1.Len)) < 0;
}
}   // namespace ns_Scaleform_Render_Text_ImageSubstCmp_Less

// @f4 0x14228c7d0  Scaleform/render/text/Text_DocView.cpp:619
namespace ns_Scaleform_Render_Text_DocView_OnDocumentChanged {
namespace Scaleform
{
namespace Render
{
namespace Text
{

// Layout per the 2019-10-20 PC development build symbols.
class DocView
{
public:
    // 0x00: RefCountBase<DocView,74>
    void *unk00;
    void *unk08;
    // 0x10: Ptr<DocView::DocumentText>
    void *pDocument;
    // 0x18: Ptr<FontManagerBase>
    void *pFontManager;
    // 0x20: Ptr<DocView::DocumentListener>
    void *pDocumentListener;
    // 0x28: DocView::HighlightDescLoc *
    void *pHighlight;
    // 0x30: DocView::ImageSubstitutor *
    void *pImageSubstitutor;
    unsigned __int64 BeginSelection;
    unsigned __int64 EndSelection;
    // 0x50: LineBuffer (96 bytes)
    unsigned __int64 mLineBuffer00;
    unsigned __int64 mLineBuffer08;
    unsigned __int64 mLineBuffer10;
    unsigned __int64 mLineBuffer18;
    unsigned __int64 mLineBuffer20;
    unsigned __int64 mLineBuffer28;
    unsigned __int64 mLineBuffer30;
    unsigned __int64 mLineBuffer38;
    unsigned __int64 mLineBuffer40;
    unsigned __int64 mLineBuffer48;
    unsigned __int64 mLineBuffer50;
    unsigned __int64 mLineBuffer58;
    // 0xA0: Rect<float> ViewRect
    float ViewRect00;
    float ViewRect04;
    float ViewRect08;
    float ViewRect0C;
    unsigned int TextWidth;
    unsigned int TextHeight;
    unsigned int MaxLength;
    // 0xCC: CachedPrimValue<unsigned int> MaxVScroll (12 bytes)
    unsigned int MaxVScroll00;
    unsigned int MaxVScroll04;
    unsigned int MaxVScroll08;
    // 0xD8: Ptr<EditorKitBase>
    void *pEditorKit;
    // 0xE0: TextFilter Filter (80 bytes)
    unsigned __int64 Filter00;
    unsigned __int64 Filter08;
    unsigned __int64 Filter10;
    unsigned __int64 Filter18;
    unsigned __int64 Filter20;
    unsigned __int64 Filter28;
    unsigned __int64 Filter30;
    unsigned __int64 Filter38;
    unsigned __int64 Filter40;
    unsigned __int64 Filter48;
    // 0x130: Ptr<Scaleform::Log>
    void *pLog;
    unsigned long BorderColor;
    unsigned long BackgroundColor;
    unsigned short FormatCounter;
    unsigned short FontScaleFactor;
    float Outline;
    unsigned char Flags;
    unsigned char AlignProps;
    unsigned char FlagsEx;
    unsigned char RTFlags;

    virtual void OnDocumentChanged(unsigned int notifyMask);
};

static_assert(offsetof(DocView, RTFlags) == 0x14b, "");
static_assert(sizeof(DocView) == 336, "");

// src: PC_PDB_2019 0x14228c7d0
void DocView::OnDocumentChanged(unsigned int notifyMask)
{
    if (notifyMask & (1 << 8))
        RTFlags |= 2;
    else
        RTFlags |= 1;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_DocView_OnDocumentChanged

// @f4 0x14228c7f0  Scaleform/render/text/Text_DocView.cpp:627
namespace ns_Scaleform_Render_Text_DocView_OnDocumentParagraphRemoving {
namespace Scaleform { namespace Render { namespace Text {

struct Paragraph
{
    char pad[0x40];
    uint32_t UniqueId;
};

struct Line
{
    uint32_t Flags;
    uint32_t ParagraphId;
    uint32_t Invalid;
    char pad[0x10];
    uint32_t ParaId2;
    bool IsData() const { return (Flags >> 31) & 1; }
    uint32_t GetParagraphId() const { return IsData() ? ParagraphId : ParaId2; }
    void Invalidate() { if (IsData()) Invalid |= 0xffffff; else Invalid = 0xffffffff; }
};

struct LineBuffer
{
    Line** Lines;
    uint64_t Size;
    struct Iterator
    {
        LineBuffer* pBuf;
        unsigned Index;
        Iterator(LineBuffer* b) : pBuf(b), Index(0) {}
        bool IsFinished() const { return !pBuf || (uint64_t)Index >= pBuf->Size || (int)Index < 0; }
        Line* GetLine() const { return pBuf->Lines[Index]; }
        void Next() { if ((uint64_t)Index < pBuf->Size) ++Index; }
    };
};

class DocView
{
public:
    char pad[0x48];
    LineBuffer mLineBuffer;
    char pad2[0x14b - 0x60];
    uint8_t RTFlags;
    virtual void OnDocumentParagraphRemoving(const Paragraph& para);
};

// src: PC_PDB_2019 0x14228c7f0
void DocView::OnDocumentParagraphRemoving(const Paragraph& para)
{
    LineBuffer::Iterator it(&mLineBuffer);
    bool found = false;
    while (!it.IsFinished())
    {
        Line* line = it.GetLine();
        if (para.UniqueId == line->GetParagraphId())
        {
            found = true;
            line->Invalidate();
        }
        else if (found)
            break;
        it.Next();
    }
    RTFlags |= 1;
}

}}}
}   // namespace ns_Scaleform_Render_Text_DocView_OnDocumentParagraphRemoving

// @f4 0x14228c880  Scaleform/render/text/Text_DocView.cpp:179
namespace ns_Scaleform_Render_Text_DocView_DocumentText_OnParagraphRemoving {
struct DocumentText;
struct DocView;

struct DocumentText
{
    uint8_t pad0[0x48];
    DocView* pDocument; // +0x48
};

struct DocView
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void Scaleform_Render_Text_DocView_DocumentText_OnParagraphRemoving(DocumentText* apArg1)
{
    apArg1->pDocument->vf2();
}
}   // namespace ns_Scaleform_Render_Text_DocView_DocumentText_OnParagraphRemoving

// @f4 0x14228c890  Scaleform/render/text/Text_DocView.cpp:190
namespace ns_Scaleform_Render_Text_DocView_DocumentText_OnTextInserting_char {
struct DocumentText;
struct DocView;

struct DocumentText
{
    uint8_t pad0[0x48];
    DocView* m48; // +0x48
};

struct DocView
{
    virtual void vf0();
    virtual void vf1(int);
};


void Scaleform_Render_Text_DocView_DocumentText_OnTextInserting_char(DocumentText* apArg1)
{
    apArg1->m48->vf1(2);
}
}   // namespace ns_Scaleform_Render_Text_DocView_DocumentText_OnTextInserting_char

// @f4 0x14228c8a0  Scaleform/render/text/Text_DocView.cpp:184
namespace ns_Scaleform_Render_Text_DocView_DocumentText_OnTextInserting_wchar_t {
struct DocumentText;
struct DocView;

struct DocumentText
{
    uint8_t pad0[0x48];
    DocView* m48; // +0x48
};

struct DocView
{
    virtual void vf0();
    virtual void vf1(int);
};


void Scaleform_Render_Text_DocView_DocumentText_OnTextInserting_wchar_t(DocumentText* apArg1)
{
    apArg1->m48->vf1(2);
}
}   // namespace ns_Scaleform_Render_Text_DocView_DocumentText_OnTextInserting_wchar_t

// @f4 0x14228c8b0  Scaleform/render/text/Text_DocView.cpp:196
namespace ns_Scaleform_Render_Text_DocView_DocumentText_OnTextRemoving {
struct DocumentText;
struct DocView;

struct DocumentText
{
    uint8_t pad0[0x48];
    DocView* m48; // +0x48
};

struct DocView
{
    virtual void vf0();
    virtual void OnDocumentChanged(int);
};


void Scaleform_Render_Text_DocView_DocumentText_OnTextRemoving(DocumentText* apArg1)
{
    apArg1->m48->OnDocumentChanged(2);
}
}   // namespace ns_Scaleform_Render_Text_DocView_DocumentText_OnTextRemoving

// @f4 0x14228ca70  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_DocView {
// Scaleform is built against the static C runtime: memmove is called directly, not through the import table, so this
// unit declares it itself instead of including the CRT headers (f4_common.h includes <string.h>, whose dllimport
// declaration gives the import-table call). Placement new is declared here for the same reason.
extern "C" void* __cdecl memmove(void* dst, const void* src, size_t count);

inline void* __cdecl operator new(size_t, void* where) { return where; }
inline void __cdecl operator delete(void*, void*) {}

// Scaleform array (SF_Array.h): removing one element; removing the last one clears the array.
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class RefCountNTSImpl
{
public:
    void Release() const;
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap(pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorDH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap(pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) {}
    static void Construct(void* p, const T& source) { *p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void Destruct(T*) {}
    static void DestructArray(T*, UPInt) {}
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;

    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void Clear() { Data.ResizeNoConstruct(&Data, 0); }

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    void RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::Destruct(Data.Data + index);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + 1, Data.Size - 1 - index);
            --Data.Size;
        }
    }

    void RemoveMultipleAt(UPInt index, UPInt num)
    {
        if (Data.Size == num)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::DestructArray(Data.Data + index, num);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + num, Data.Size - num - index);
            Data.Size -= num;
        }
    }

    ArrayData Data;
};

namespace Render { namespace Text {
class DocView
{
public:
    class ImageSubstitutor
    {
    public:
        struct Element
        {
            char Unk00[0x28];   // field names not known
            Ptr<RefCountNTSImpl> pImageDesc;
            UPInt Unk30;
        };
    };
};
} }

// src: PC_PDB_2019 0x14228ca70
template void ArrayBase<ArrayData<Render::Text::DocView::ImageSubstitutor::Element, AllocatorLH<Render::Text::DocView::ImageSubstitutor::Element, 2>, ArrayDefaultPolicy> >::RemoveAt(UPInt index);

}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_DocView

// @f4 0x14228cb00  Scaleform/render/text/Text_DocView.cpp:143
namespace ns_Scaleform_Render_Text_DocView_ImageSubstitutor_RemoveImageDesc {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14228cb00
extern "C" void* memmove(void* dst, const void* src, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
     void    Release() const;
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline bool operator == (C *pother) const              { return pObject == pother; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorMov
{
public:
    static void ConstructArray(void* p, UPInt count);
    static void Destruct(T* p)
    {
        p->~T();
        (p);
    }
    static void CopyArrayForward(T* dst, const T* src, UPInt count)
    {
        memmove(dst, src, count * sizeof(T));
    }
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    typedef Allocator                                   AllocatorType;
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    ValueType*  Data;
    UPInt       Size;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if(newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    typedef typename ArrayData::AllocatorType   AllocatorType;
    UPInt   GetSize()       const       { return Data.Size;  }
    void    Clear()                     { Data.Resize(0); }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
    void    RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            AllocatorType::Destruct(Data.Data + index);
            AllocatorType::CopyArrayForward(
                Data.Data + index,
                Data.Data + index + 1,
                Data.Size - 1 - index);
            --Data.Size;
        }
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class DocView : public RefCountBase<DocView, StatRender_Text_Mem>
{
public:
    struct ImageSubstitutor : public NewOverrideBase<StatRender_Text_Mem>
    {
        struct Element
        {
            wchar_t                 SubString[20];
            Ptr<ImageDesc>  pImageDesc;
            UByte                   SubStringLen;
        };
        ArrayLH<Element>           Elements;
        void RemoveImageDesc(ImageDesc*);
    };
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
void DocView::ImageSubstitutor::RemoveImageDesc(ImageDesc* pimgDesc)
{
    for(UPInt i = 0; i < Elements.GetSize();)
    {
        if (Elements[i].pImageDesc == pimgDesc)
            Elements.RemoveAt(i);
        else
            ++i;
    }
}
}}}
}   // namespace ns_Scaleform_Render_Text_DocView_ImageSubstitutor_RemoveImageDesc

// @f4 0x14228cbc0  Scaleform/render/text/Text_DocView.cpp:532
struct BufferOwner {
    uint64_t unk00;
    uint64_t unk08;
    char* buffer;
};

void Scaleform_Render_Text_StyledText_Remove(char* buffer, const char* begin, size_t length);
void* Scaleform_Render_Text_StyledText_InsertString(char* buffer, const char* arg2, const char* begin, void* arg5, uint32_t flag);

void* Scaleform_Render_Text_DocView_ReplaceTextA(BufferOwner* owner, const char* pstr, const char* begin, const char* end, void* strLen)
{
    size_t length = end >= begin ? (size_t)(end - begin) : 0;
    Scaleform_Render_Text_StyledText_Remove(owner->buffer, begin, length);
    return Scaleform_Render_Text_StyledText_InsertString(owner->buffer, pstr, begin, strLen, 1);
}

// @f4 0x14228cc20  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_DocView {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace Render {
namespace Text {
struct ImageDesc;
}
}
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
namespace Render {
namespace Text {
class DocView
{
public:
    struct ImageSubstitutor
    {
    public:
        struct Element
        {
            wchar_t SubString[20];
            Scaleform::Ptr<Scaleform::Render::Text::ImageDesc> pImageDesc;
            unsigned char SubStringLen;
        };
    };
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14228cc20
template <>
void ArrayDataBase<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, AllocatorLH<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::Text::DocView::ImageSubstitutor::Element, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::Text::DocView::ImageSubstitutor::Element*)Allocator::Realloc(Data, sizeof(Scaleform::Render::Text::DocView::ImageSubstitutor::Element) * newCapacity);
        } else {
            Data = (Scaleform::Render::Text::DocView::ImageSubstitutor::Element*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::Text::DocView::ImageSubstitutor::Element) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_DocView

// @f4 0x14228cd10  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_DocView {
struct Element {
    uint8_t unk00[0x28];
    uint64_t unk28;
    uint64_t unk30;
};

struct Object {
    Element* elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_DocView(Object* collection, Object* other, uint64_t newCount);

void Scaleform_ArrayData_Resize_DocView(Object* collection, uint64_t newSize)
{
    uint64_t oldCount = collection->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_DocView(collection, collection, newSize);
    if (newSize > oldCount) {
        Element* element = collection->elements + oldCount;
        uint64_t remaining = newSize - oldCount;
        while (remaining != 0) {
            if (element)
                element->unk28 = 0;
            ++element;
            --remaining;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_DocView

// @f4 0x14228cd80  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_DocView {
// src: PDB 1.10.155

extern "C" void Scaleform_RefCountNTSImpl_Release(void* p);
extern "C" void Scaleform_ArrayDataBase_Reserve_DocView(void* self, const void* heap, size_t newCap);

struct Element {
    uint8_t unk00[0x28];
    void* pImageDesc;
    uint64_t f30;
    ~Element() {
        if (pImageDesc) Scaleform_RefCountNTSImpl_Release(pImageDesc);
    }
};

struct ArrBase {
    Element* Data;
    size_t Size;
    size_t Capacity;

    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};

void ArrBase::ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
    size_t oldSize = Size;
    if (newSize < oldSize) {
        size_t count = oldSize - newSize;
        Element* p = Data + newSize + count - 1;
        for (size_t i = 0; i < count; ++i, --p) {
            p->~Element();
        }
        if (newSize < (Capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve_DocView(this, pheapAddr, newSize);
        }
    } else if (newSize > Capacity) {
        Scaleform_ArrayDataBase_Reserve_DocView(this, pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_DocView

// @f4 0x14228ce90  Scaleform/kernel/sf_hash.h:1295
namespace ns_Scaleform_Hash_Set_Text {
// src: PC_PDB_2019 0x14228ce90 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, template arguments and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct templates, the allocator arguments)
    template <class T, int StatTag>
    struct AllocatorDH
    {
    };

    template <class T>
    struct AllocatorGH
    {
    };

    // src: PDB 1.10.155 (class, member RefCount after the head; AddRef and Release stay in the library)
    class RefCountImpl
    {
    public:
        void AddRef();
        void Release();

        int RefCount;
    };

    // src: PDB 1.10.155 (class template, member pObject; assignment adds the new reference before dropping the old)
    template <class ObjT>
    class Ptr
    {
    public:
        Ptr(const Ptr<ObjT>& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            pObject = src.pObject;
        }

        void operator=(const Ptr<ObjT>& other)
        {
            if (other.pObject)
                other.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = other.pObject;
        }

        ObjT* pObject;
    };

    // src: PDB 1.10.155 (class template, the key is its own hash)
    template <class KeyT>
    class IdentityHash
    {
    public:
        size_t operator()(const KeyT& data) const { return (size_t)data; }
    };

    // src: PDB 1.10.155 (struct template, members First and Second, the NodeRef used to pass a pair without a temporary)
    template <class KeyT, class MappedT, class HasherT>
    struct HashNode
    {
        KeyT First;
        MappedT Second;

        struct NodeRef
        {
            const KeyT* pFirst;
            const MappedT* pSecond;

            NodeRef(const KeyT& f, const MappedT& s) : pFirst(&f), pSecond(&s) {}

            size_t GetHash() const { return HasherT()(*pFirst); }
            operator const KeyT&() const { return *pFirst; }
        };

        HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
        HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

        void operator=(const NodeRef& src)
        {
            First = *src.pFirst;
            Second = *src.pSecond;
        }

        template <class ProbeT>
        bool operator==(const ProbeT& src) const { return First == src; }

        size_t GetHash() const { return HasherT()(First); }

        struct NodeHashF
        {
            template <class ProbeT>
            size_t operator()(const ProbeT& data) const { return data.GetHash(); }
        };

        struct NodeAltHashF
        {
            template <class ProbeT>
            size_t operator()(const ProbeT& data) const { return HasherT()(data); }
        };
    };

    // src: PDB 1.10.155 (class template, members NextInChain and Value; the hash is recomputed from the value)
    template <class KeyT, class HasherT>
    class HashsetNodeEntry
    {
    public:
        HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
        HashsetNodeEntry(const typename KeyT::NodeRef& keyRef, ptrdiff_t next) : NextInChain(next), Value(keyRef) {}

        bool IsEmpty() const { return NextInChain == -2; }
        size_t GetCachedHash(size_t maskValue) const { return HasherT()(Value) & maskValue; }
        void SetCachedHash(size_t) {}

        ptrdiff_t NextInChain;
        KeyT Value;
    };

    // src: PDB 1.10.155 (class template, member pTable, the table header)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSetBase
    {
    public:
        struct TableType
        {
            size_t EntryCount;
            size_t SizeMask;
        };

        template <class RefT>
        void Set(void* pmemAddr, const RefT& key)
        {
            size_t hashValue = HashT()(key);
            ptrdiff_t index = -1;

            if (pTable != 0)
                index = findIndexCore(key, hashValue & pTable->SizeMask);

            if (index >= 0)
                E(index).Value = key;
            else
                add(pmemAddr, key, hashValue);
        }

        TableType* pTable;

    private:
        template <class ProbeT>
        ptrdiff_t findIndexCore(const ProbeT& key, size_t hashValue) const
        {
            size_t index = hashValue;
            const EntryT* e = &E(index);

            if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
                return -1;

            while (1)
            {
                if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                    return index;

                index = e->NextInChain;
                if (index == (size_t)-1)
                    break;

                e = &E(index);
            }
            return -1;
        }

        void CheckExpand(void* pmemAddr);

        template <class RefT>
        void add(void* pmemAddr, const RefT& key, size_t hashValue)
        {
            CheckExpand(pmemAddr);
            hashValue &= pTable->SizeMask;

            pTable->EntryCount++;

            ptrdiff_t index = hashValue;
            EntryT* naturalEntry = &E(index);

            if (naturalEntry->IsEmpty())
            {
                new (naturalEntry) EntryT(key, -1);
            }
            else
            {
                ptrdiff_t blankIndex = index;
                do
                {
                    blankIndex = (blankIndex + 1) & pTable->SizeMask;
                } while (!E(blankIndex).IsEmpty());

                EntryT* blankEntry = &E(blankIndex);

                if (naturalEntry->GetCachedHash(pTable->SizeMask) == (size_t)index)
                {
                    new (blankEntry) EntryT(*naturalEntry);

                    naturalEntry->Value = key;
                    naturalEntry->NextInChain = blankIndex;
                }
                else
                {
                    ptrdiff_t collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
                    for (;;)
                    {
                        EntryT* cell = &E(collidedIndex);
                        if (cell->NextInChain == index)
                        {
                            new (blankEntry) EntryT(*naturalEntry);
                            cell->NextInChain = blankIndex;
                            break;
                        }
                        collidedIndex = cell->NextInChain;
                    }

                    naturalEntry->Value = key;
                    naturalEntry->NextInChain = -1;
                }
            }
            naturalEntry->SetCachedHash(hashValue);
        }

        EntryT& E(size_t index) { return *(((EntryT*)(pTable + 1)) + index); }
        const EntryT& E(size_t index) const { return *(((const EntryT*)(pTable + 1)) + index); }
    };

    // src: PDB 1.10.155 (class template, the base set plus the heap pointer at +8)
    template <class KeyT, class HasherT, class AltHashF, int StatTag, class Entry>
    class HashSetDH : public HashSetBase<KeyT, HasherT, AltHashF, AllocatorDH<KeyT, StatTag>, Entry>
    {
    public:
        typedef HashSetBase<KeyT, HasherT, AltHashF, AllocatorDH<KeyT, StatTag>, Entry> BaseType;

        template <class RefT>
        void Set(const RefT& key)
        {
            BaseType::Set(pHeap, key);
        }

        void* pHeap;
    };

    // src: PDB 1.10.155 (class template, the hash table wrapper holding one set)
    template <class KeyT, class MappedT, class HasherT, class AllocT, class NodeT, class Entry, class Container>
    class Hash
    {
    public:
        void Set(const KeyT& key, const MappedT& value);

        Container mHash;
    };

    namespace Render
    {
        namespace Text
        {
            // src: PDB 1.10.155 (classes, referred to through pointers and the counted pointer only)
            class TextFormat;

            class FontHandle : public RefCountImpl
            {
            };
        }
    }

    typedef HashNode<const Render::Text::TextFormat*, Ptr<Render::Text::FontHandle>,
        IdentityHash<const Render::Text::TextFormat*> > FormatNode;
    typedef HashsetNodeEntry<FormatNode, FormatNode::NodeHashF> FormatEntry;

    template <>
    void Hash<const Render::Text::TextFormat*, Ptr<Render::Text::FontHandle>,
        IdentityHash<const Render::Text::TextFormat*>, AllocatorDH<const Render::Text::TextFormat*, 74>,
        FormatNode, FormatEntry,
        HashSetDH<FormatNode, FormatNode::NodeHashF, FormatNode::NodeAltHashF, 74, FormatEntry> >::
        Set(const Render::Text::TextFormat* const& key, const Ptr<Render::Text::FontHandle>& value)
    {
        FormatNode::NodeRef e(key, value);
        mHash.Set(e);
    }
}
}   // namespace ns_Scaleform_Hash_Set_Text

// @f4 0x14228d020  Scaleform/render/text/Text_DocView.cpp:2847
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

void Scaleform_Render_Text_DocView_SetAutoSizeX(uint8_t* object)
{
    uint8_t flags = object[0x148];
    if ((flags & 1) == 0)
    {
        object[0x148] = flags | 1;
        object[0x14b] |= 2;
    }
}

// @f4 0x14228d040  Scaleform/render/text/Text_DocView.cpp:2856
namespace ns_Scaleform_Render_Text_DocView_SetAutoSizeY {
struct DocView {
    char pad00[0x148];
    uint8_t flags148;
    char pad149[0x14b - 0x149];
    uint8_t flags14b;
    void SetAutoSizeY();
};

void DocView::SetAutoSizeY()
{
    if ((flags148 & 2) == 0) {
        flags148 |= 2;
        flags14b |= 2;
    }
}
}   // namespace ns_Scaleform_Render_Text_DocView_SetAutoSizeY

// @f4 0x14228d060  Scaleform/render/text/Text_Highlight.h:115
struct FlaggedValue
{
    uint32_t value;
    uint32_t unk04;
    uint32_t unk08;
    uint8_t flags;
};

void Scaleform_Render_Text_HighlightInfo_SetBackgroundColor(FlaggedValue* target, const uint32_t* source)
{
    target->flags |= 8;
    target->value = *source;
}

// @f4 0x14228d070  Scaleform/render/text/Text_LineBuffer.h:712
namespace ns_Scaleform_Render_Text_LineBuffer_Line_SetBaseLineOffset {
// src: PC_PDB_2019 0x14228d070
namespace Scaleform {
namespace Render {
namespace Text {

struct LineData8 {
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint16_t field14;
    uint16_t BaseLine;
};

struct LineData32 {
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t field14;
    uint32_t field18;
    uint32_t field1c;
    uint16_t field20;
    uint16_t BaseLine;
};

class LineBuffer {
public:
    class Line {
    public:
        unsigned long MemSize;
        union {
            LineData8 Data8;
            LineData32 Data32;
        };
        uint32_t tail;

        void SetBaseLineOffset(float baseLine);
    };
};

void LineBuffer::Line::SetBaseLineOffset(float baseLine)
{
    // The high bit of MemSize selects which of the two line layouts is in use.
    if (static_cast<unsigned char>(MemSize >> 31) & 1) {
        Data8.BaseLine = static_cast<short>(static_cast<int64_t>(baseLine));
    } else {
        Data32.BaseLine = static_cast<short>(static_cast<int64_t>(baseLine));
    }
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_LineBuffer_Line_SetBaseLineOffset

// @f4 0x14228d090  Scaleform/render/text/Text_LineBuffer.h:506
namespace ns_Scaleform_Render_Text_LineBuffer_LineData32_SetBaseLineOffset {
// Per-line data of a text line rendered with 32-bit glyphs.
struct LineData32 // src: PDB 1.10.155
{
    unsigned int GlyphsCount;
    unsigned int TextPos;
    int OffsetX;
    int OffsetY;
    unsigned int Width;
    unsigned int Height;
    unsigned int ParagraphId;
    unsigned int TextLength;
    unsigned __int16 ParagraphModId;
    unsigned __int16 BaseLineOffset;
    __int16 Leading;
    void SetBaseLineOffset(float baseLine);
};

// LineBuffer::LineData32::SetBaseLineOffset
void LineData32::SetBaseLineOffset(float baseLine) // src: PDB 1.10.155
{
    BaseLineOffset = (unsigned __int16)(__int64)baseLine;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_LineData32_SetBaseLineOffset

// @f4 0x14228d0a0  Scaleform/render/text/Text_LineBuffer.h:599
struct FloatHolder
{
    uint8_t unk00[0x16];
    uint16_t value;
};

void Scaleform_Render_Text_LineBuffer_LineData8_SetBaseLineOffset(FloatHolder* holder, float value)
{
    holder->value = (uint16_t)(int64_t)value;
}

// @f4 0x14228d0b0  Scaleform/render/text/Text_DocView.h:356
namespace ns_Scaleform_Render_Text_DocView_SetBidirectionalTextRTFlag {
// Owner class unknown (Scaleform code region); only the flag byte at 0x14b is used.
class DocView
{
public:
    void Scaleform_Render_Text_DocView_SetBidirectionalTextRTFlag();

    char          Unknown000[0x14b];
    unsigned char Flags;         // offset 0x14b
};

// Sets bit 6 (0x40) of the flag byte.
void DocView::Scaleform_Render_Text_DocView_SetBidirectionalTextRTFlag()
{
    Flags |= 0x40;
}
}   // namespace ns_Scaleform_Render_Text_DocView_SetBidirectionalTextRTFlag

// @f4 0x14228d0c0  Scaleform/render/render_glyphparam.h:144
namespace ns_Scaleform_Render_GlyphParam_SetBitmapFont {
namespace Scaleform { namespace Render {

struct FontCacheHandle;

struct GlyphParam
{
    FontCacheHandle* pFont;
    unsigned short GlyphIndex;
    unsigned short FontSize;
    unsigned short Flags;
    unsigned short BlurX;
    unsigned short BlurY;
    unsigned short BlurStrength;

    void SetBitmapFont(bool f);
};

// src: PC_PDB_2019 0x14228d0c0
void GlyphParam::SetBitmapFont(bool f)
{
    if (f)
    {
        struct { unsigned short bits : 16; } v;
        v.bits = Flags;
        v.bits = (unsigned short)(v.bits & 0xfff9);
        v.bits = (unsigned short)(v.bits | 0x101);
        Flags = (unsigned short)v.bits;
    }
    else
    {
        Flags &= 0xfeff;
    }
}

}}
}   // namespace ns_Scaleform_Render_GlyphParam_SetBitmapFont

// @f4 0x14228d0f0  Scaleform/render/text/Text_DocView.h:351
namespace ns_Scaleform_Render_Text_DocView_SetBitmapFontFlag {
namespace Scaleform { namespace Render { namespace Text {

class DocView
{
public:
    enum
    {
        RTFlags_BitmapFont = 0x20
    };

    void SetBitmapFontFlag();

    char RefCountBaseAndState[328];
    unsigned char Flags;
    unsigned char AlignProps;
    unsigned char FlagsEx;
    unsigned char RTFlags;
};

// src: PC_PDB_2019 0x14228d0f0
// Marks the view as using a bitmap font in its run-time flags.
void DocView::SetBitmapFontFlag()
{
    RTFlags |= RTFlags_BitmapFont;
}

} } }
}   // namespace ns_Scaleform_Render_Text_DocView_SetBitmapFontFlag

// @f4 0x14228d100  Scaleform/render/text/Text_DocView.cpp:3341
namespace ns_Scaleform_Render_Text_DocView_SetBottomVScroll {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14228d100
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef char                SInt8;
typedef unsigned char       UInt8;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
protected:
    friend class FontManagerBase;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Highlighter;
struct HighlightInfo : public NewOverrideBase<StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct LineBufferGeometry
{
    unsigned    FirstVisibleLinePos;
    RectF       VisibleRect;
    enum
    {
        Flag_InvalidCache       = 0x01,
        Flag_BatchHasUnderline  = 0x02,
        Flag_StaticText         = 0x04,
        Flag_Readability        = 0x08,
        Flag_CheckPreciseScale  = 0x10,
        Flag_NoClipping         = 0x20
    };
    UInt8    Flags;
    bool IsStaticText() const       { return (Flags & Flag_StaticText) != 0; }
};
class LineBuffer
{
public:
    class GlyphEntry
    {
    };
    union FormatDataEntry
    {
        FontHandle*             pFont;
        ImageDesc*              pImage;
        UInt32                  ColorV;
    };
    struct LineData32
    {
        UInt32                  GlyphsCount;
        UInt32                  TextPos;
        SInt32                  OffsetX, OffsetY;
        UInt32                  Width, Height;
        UInt32                  ParagraphId;
        UInt32                  TextLength;
        UInt16                  ParagraphModId;
        UInt16                  BaseLineOffset;
        SInt16                  Leading;
        int   GetNonNegLeading() const { return Leading > 0 ? int(Leading) : 0; }
        int  GetHeight() const { return int(Height); }
        int  GetOffsetY() const { return OffsetY; }
    };
    struct LineData8
    {
        UInt32  ParagraphId;
        UInt32  TextPosAndLength;
        SInt32  OffsetX, OffsetY;
        UInt16  Width, Height;
        UInt16  ParagraphModId;
        UInt16  BaseLineOffset;
        UInt8   GlyphsCount;
        SInt8   Leading;
        int   GetNonNegLeading() const { return Leading > 0 ? int(Leading) : 0; }
        int  GetHeight() const { return int(Height); }
        int  GetOffsetY() const { return OffsetY; }
    };
    class Line
    {
        UInt32 MemSize;
        enum Flags
        {
            Flags_Data8         = 0x80000000u,
            Flags_Initialized   = 0x40000000u,
            Flags_RightToLeft   = 0x20000000u,
            Mask_MemSize        = 0x07FFFFFFu,
            Shift_MemSize       = 0,
            Mask_Alignment      = 0x3,
            Shift_Alignment     = 27
        };
        union
        {
            LineData32  Data32;
            LineData8   Data8;
        };
    public:
        inline bool IsData8() const  { return (MemSize & Flags_Data8) != 0; }
        int   GetNonNegLeading() const { return (IsData8()) ? Data8.GetNonNegLeading() : Data32.GetNonNegLeading(); }
        int  GetHeight() const { return (IsData8()) ? Data8.GetHeight() : Data32.GetHeight(); }
        int  GetOffsetY() const { return (IsData8()) ? Data8.GetOffsetY() : Data32.GetOffsetY(); }
    };
public:
    Line& operator[](unsigned pos)
    {
        return *Lines[pos];
    }
    unsigned GetSize() const { return (unsigned)Lines.GetSize(); }
    class Iterator
    {
        friend class LineBuffer;
        LineBuffer*         pLineBuffer;
        const Highlighter*  pHighlight;
        unsigned            CurrentPos;
        float               YOffset;
        bool                StaticText;
        Iterator(LineBuffer& lb):
            pLineBuffer(&lb), pHighlight(0), CurrentPos(0), YOffset(0), StaticText(lb.IsStaticText()) {}
        Iterator(LineBuffer& lb, unsigned pos, float yoffset = 0):
            pLineBuffer(&lb), pHighlight(0), CurrentPos(pos), YOffset(yoffset), StaticText(lb.IsStaticText()) {}
    public:
        bool IsFinished() const
        {
            return !pLineBuffer || CurrentPos >= pLineBuffer->Lines.GetSize() || (int)CurrentPos < 0;
        }
        Iterator& operator--()
        {
            if ((int)CurrentPos >= 0)
                --CurrentPos;
            return *this;
        }
        Line& operator*() const
        {
            return (*pLineBuffer)[CurrentPos];
        }
        Iterator operator+(unsigned delta) const
        {
            return Iterator(*pLineBuffer, CurrentPos + delta, YOffset);
        }
    };
    Iterator Begin()                        { return Iterator(*this); }
    void        SetFirstVisibleLine(unsigned line);
    unsigned    GetFirstVisibleLineIndex() const { return Geom.FirstVisibleLinePos; }
    bool IsStaticText() const       { return Geom.IsStaticText(); }
public:
    ArrayLH<Line*>          Lines;
    LineBufferGeometry      Geom;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class DocView : public RefCountBase<DocView, StatRender_Text_Mem>
{
public:
    struct LineFormatDesc
    {
    };
    class DocumentListener : public RefCountBaseNTS<DocumentListener, StatRender_Text_Mem>
    {
    public:
        virtual bool    View_OnLineFormat(DocView&, LineFormatDesc&) ;
        virtual bool    View_PrepareBidiText(DocView&, const wchar_t* paraText, UPInt textLen,
                                             wchar_t* newParaText, unsigned* indexMap, bool* mirroredBits);
        virtual void    View_OnHScroll(DocView& , unsigned newScroll) ;
        virtual void    View_OnVScroll(DocView& , unsigned newScroll) ;
    };
    struct ImageSubstitutor : public NewOverrideBase<StatRender_Text_Mem>
    {
    };
public:
    DocumentListener* GetDocumentListener() const { return pDocumentListener; }
    const RectF& GetTextRect() const { return mLineBuffer.Geom.VisibleRect; }
    bool     SetVScrollOffset(unsigned vscroll);
    unsigned  GetMaxVScroll();
    bool     SetBottomVScroll(unsigned newBottomMostLine);
public:
    class DocumentText : public StyledText
    {
    };
protected:
    Ptr<DocumentText>       pDocument;
    Ptr<FontManagerBase>    pFontManager;
    Ptr<DocumentListener>   pDocumentListener;
    struct HighlightDescLoc : public NewOverrideBase<StatRender_Text_Mem>
    {
    } *pHighlight;
    ImageSubstitutor*       pImageSubstitutor;
    UPInt                   BeginSelection, EndSelection;
    Text::LineBuffer        mLineBuffer;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
// @f4-second-body 0x14228dcf0
bool    DocView::SetVScrollOffset(unsigned vscroll)
{
    bool rv = false;
    unsigned maxVScroll = GetMaxVScroll();
    if (vscroll > maxVScroll)
        vscroll = maxVScroll;
    if (mLineBuffer.GetFirstVisibleLineIndex() != vscroll)
    {
        mLineBuffer.SetFirstVisibleLine(vscroll);
        if (GetDocumentListener())
        {
            GetDocumentListener()->View_OnVScroll(*this, vscroll);
        }
        rv = true;
    }
    return rv;
}
bool DocView::SetBottomVScroll(unsigned newBottomMostLine)
{
    if (newBottomMostLine >= mLineBuffer.GetSize())
        newBottomMostLine = mLineBuffer.GetSize() - 1;
    SPInt l = newBottomMostLine;
    LineBuffer::Iterator linesIt = mLineBuffer.Begin() + newBottomMostLine;
    if (!linesIt.IsFinished())
    {
        const LineBuffer::Line& bottomLine = *linesIt;
        const RectF& textRect = GetTextRect();
        int lineH = bottomLine.GetHeight() + bottomLine.GetNonNegLeading();
        float top = textRect.y1 + (bottomLine.GetOffsetY() + lineH - textRect.y2);
        unsigned topMostLine = newBottomMostLine;
        for(; l >= 0 && !linesIt.IsFinished(); --linesIt)
        {
            const LineBuffer::Line& line = *linesIt;
            if (line.GetOffsetY() < top)
                break;
            topMostLine = (unsigned)l;
            --l;
        }
        return SetVScrollOffset(topMostLine);
    }
    return false;
}
}}}
}   // namespace ns_Scaleform_Render_Text_DocView_SetBottomVScroll

// @f4 0x14228d2c0  Scaleform/render/text/Text_DocView.cpp:3516
namespace ns_Scaleform_Render_Text_DocView_SetDefaultTextAndParaFormat {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14228d2c0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef ArrayBase<ArrayData>                SelfType;
    UPInt   GetSize()       const       { return Data.Size;  }
    class Iterator
    {
        SelfType*       pArray;
        SPInt           CurIndex;
    public:
        bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }
    };
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform {
namespace Render {
namespace Text {
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
public:
    class ParagraphPtrWrapper
    {
    };
    typedef ArrayLH<ParagraphPtrWrapper>        ParagraphArrayType;
    typedef ParagraphArrayType::Iterator        ParagraphsIterator;
public:
    bool GetTextAndParagraphFormat(const TextFormat** ppdestTextFmt, const ParagraphFormat** pdestParaFmt, UPInt pos);
    void SetDefaultTextFormat(const TextFormat* pdefaultTextFmt);
    void SetDefaultParagraphFormat(const ParagraphFormat* pdefaultParagraphFmt);
public:
    ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph = 0);
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class DocView : public RefCountBase<DocView, StatRender_Text_Mem>
{
public:
    void SetDefaultTextFormat(const TextFormat* pdefaultTextFmt)
    { pDocument->SetDefaultTextFormat(pdefaultTextFmt); }
    void SetDefaultParagraphFormat(const ParagraphFormat* pdefaultParagraphFmt)
    { pDocument->SetDefaultParagraphFormat(pdefaultParagraphFmt); }
    UPInt GetFirstCharInParagraph(UPInt indexOfChar);
public:
    void  SetDefaultTextAndParaFormat(UPInt cursorPos);
    class DocumentText : public StyledText
    {
    };
protected:
    Ptr<DocumentText>       pDocument;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
UPInt DocView::GetFirstCharInParagraph(UPInt indexOfChar)
{
    UPInt indexInPara = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF);
    StyledText::ParagraphsIterator pit = pDocument->GetParagraphByIndex(indexOfChar, &indexInPara);
    if (!pit.IsFinished())
    {
        return indexOfChar - indexInPara;
    }
    return Scaleform::UInt64(0xFFFFFFFFFFFFFFFF);
}
void DocView::SetDefaultTextAndParaFormat(UPInt cursorPos)
{
    const ParagraphFormat* pparaFmt = 0;
    const TextFormat* ptextFmt = 0;
    UPInt indexInPara = GetFirstCharInParagraph(cursorPos);
    if (indexInPara != Scaleform::UInt64(0xFFFFFFFFFFFFFFFF))
    {
        bool res;
        if (indexInPara != cursorPos)
            res = pDocument->GetTextAndParagraphFormat(&ptextFmt, &pparaFmt, cursorPos - 1);
        else
            res = pDocument->GetTextAndParagraphFormat(&ptextFmt, &pparaFmt, cursorPos);
        if (res)
        {
            SetDefaultParagraphFormat(pparaFmt);
            SetDefaultTextFormat(ptextFmt);
        }
    }
}
}}}
}   // namespace ns_Scaleform_Render_Text_DocView_SetDefaultTextAndParaFormat

// @f4 0x14228d3c0  Scaleform/render/text/Text_DocView.h:452
namespace ns_Scaleform_Render_Text_DocView_SetDocumentListener {

struct DocView
{
    char unk00[0x20];
    RefCounted* object;
    void SetDocumentListener(RefCounted* object);
};
void Scaleform_RefCountNTSImpl_Release(void*);

void DocView::SetDocumentListener(RefCounted* pdocumentListener)
{
    if (pdocumentListener != 0)
        ++pdocumentListener->refCount;

    RefCounted* previous = this->object;
    if (previous != 0)
        Scaleform_RefCountNTSImpl_Release(previous);

    this->object = pdocumentListener;
}
}   // namespace ns_Scaleform_Render_Text_DocView_SetDocumentListener

// @f4 0x14228d530  Scaleform/render/text/Text_DocView.cpp:2673
namespace ns_Scaleform_Render_Text_DocView_SetHScrollOffset {
struct Object;

struct DocumentListener
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18(void* owner, uint32_t value);
};

struct DocView
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    DocumentListener* listener;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint32_t value;
    uint32_t unk94;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint8_t unk148;
    uint8_t unk149;
    uint8_t unk14a;
    uint8_t flags;
    bool SetHScrollOffset(uint32_t value);
};
void Scaleform_Render_Text_DocView_Format(Object*);
uint32_t Scaleform_Render_Text_DocView_GetMaxHScrollValue(DocView* object);
void Scaleform_Render_Text_LineBuffer_SetHScrollOffset(void* target, uint32_t value);

bool DocView::SetHScrollOffset(uint32_t hscroll)
{
    if ((flags & 3) != 0)
    {
        Scaleform_Render_Text_DocView_Format((Object*)this);
        flags &= 0xfc;
    }

    uint32_t maxValue = Scaleform_Render_Text_DocView_GetMaxHScrollValue(this);
    if (hscroll > maxValue)
        hscroll = maxValue;

    if (this->value != hscroll)
    {
        Scaleform_Render_Text_LineBuffer_SetHScrollOffset(&unk50, hscroll);

        DocumentListener* listener = this->listener;
        if (listener != 0)
            listener->unk18(this, hscroll);

        return true;
    }

    return false;
}
}   // namespace ns_Scaleform_Render_Text_DocView_SetHScrollOffset

// @f4 0x14228d790  Scaleform/render/text/Text_DocView.cpp:173
namespace ns_Scaleform_Render_Text_DocView_SetParagraphFormat {
struct DocView;

struct DocView
{
    virtual void vf0();
    virtual void OnDocumentChanged(int);
    uint8_t pad8[0x8];
    void* pDocument; // +0x10
    void SetParagraphFormat();
};

void Scaleform_Render_Text_StyledText_SetParagraphFormat(void*);

void DocView::SetParagraphFormat()
{
    Scaleform_Render_Text_StyledText_SetParagraphFormat(pDocument);
    OnDocumentChanged(1);
}
}   // namespace ns_Scaleform_Render_Text_DocView_SetParagraphFormat

// @f4 0x14228d860  Scaleform/render/text/Text_DocView.cpp:3425
namespace ns_Scaleform_Render_Text_DocView_SetSelection {
struct DocView;
struct MemoryHeap;
struct Object3;
struct Object4;
struct HighlightDescLoc;

struct DocView
{
    uint8_t pad0[0x28];
    HighlightDescLoc* m28;
    uint8_t pad30[0x8];
    void* m38;
    void* m40;
    uint8_t pad48[0x103];
    unsigned char m14b;
    void SetSelection(void* apArg2, void* apArg3, bool highlightSelection);
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual Object3* vf14(void*, int, void*);
};

struct Object3
{
    uint8_t pad0[0x38];
    unsigned int m38;
    unsigned int m3c;
    unsigned short m40;
};

struct Object4
{
    void* m0;
    void* m8;
};

struct HighlightDescLoc
{
    uint8_t pad0[0x30];
    unsigned short m30;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
Object4* Scaleform_Render_Text_DocView_GetSelectionHighlighterDesc(DocView*);
Object3* Scaleform_Render_Text_Highlighter_ctor(Object3*);

void DocView::SetSelection(void* startPos, void* endPos, bool highlightSelection)
{
    int tmp;
    m38 = startPos;
    m40 = endPos;
    if (highlightSelection)
    {
        if (m28 == 0)
        {
            tmp = 0x4a;
            Object3* result = Scaleform_Memory_pGlobalHeap->vf14(this, 0 + 0x48, &tmp);
            Object3* value4;
            if (result != 0)
            {
                Scaleform_Render_Text_Highlighter_ctor(result);
                result->m38 = 0xbf800000;
                result->m3c = 0xbf800000;
                result->m40 = 0;
                value4 = result;
            }
            else
            {
                value4 = 0;
            }
            m28 = (HighlightDescLoc*)value4;
        }
        if (endPos < startPos)
        {
            void* value = endPos;
            endPos = startPos;
            startPos = value;
        }
        if ((m14b & 0x40) == 0)
        {
            if (m28 == 0)
            {
                tmp = 0x4a;
                Object3* result3 = Scaleform_Memory_pGlobalHeap->vf14(this, 0x48, &tmp);
                Object3* value10;
                if (result3 != 0)
                {
                    Scaleform_Render_Text_Highlighter_ctor(result3);
                    result3->m38 = 0xbf800000;
                    result3->m3c = 0xbf800000;
                    result3->m40 = 0;
                    value10 = result3;
                }
                else
                {
                    value10 = 0;
                }
                m28 = (HighlightDescLoc*)value10;
            }
            Object4* result5 = Scaleform_Render_Text_DocView_GetSelectionHighlighterDesc(this);
            uint64_t length = (uint8_t*)endPos - (uint8_t*)startPos;
            if (result5->m0 != startPos || result5->m8 != (void*)length)
            {
                result5->m0 = startPos;
                result5->m8 = (void*)length;
                m28->m30 = 0;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Text_DocView_SetSelection

// @f4 0x14228d990  Scaleform/render/text/Text_DocView.cpp:3474
namespace ns_Scaleform_Render_Text_DocView_SetSelectionBackgroundColor {
extern "C" void* Scaleform_Render_Text_Highlighter_ctor(void* p);

namespace Scaleform
{
struct AllocInfo
{
    unsigned int StatId;
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}
};

class MemoryHeap
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void* AllocAutoHeap(const void* thisPtr, unsigned __int64 size, const AllocInfo& info);
};

namespace Render
{
struct Color
{
    struct Rgb32
    {
        uint8_t Blue;
        uint8_t Green;
        uint8_t Red;
        uint8_t Alpha;
    };

    union
    {
        Rgb32 Channels;
        uint32_t Raw;
    };

    Color& operator=(const Color& other)
    {
        Raw = other.Raw;
        return *this;
    }
    explicit Color(uint32_t packed) : Raw(packed) {}
    Color() {}
    Color(uint8_t r, uint8_t g, uint8_t b, uint8_t a)
    {
        Channels.Red = r;
        Channels.Green = g;
        Channels.Blue = b;
        Channels.Alpha = a;
    }

    uint32_t ToColor32() const { return Raw; }
};

namespace Text
{
struct HighlightInfo
{
    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    uint8_t Flags;
    enum { BackgroundColorFlag = 8 };

    Color GetBackgroundColor() const
    {
        return (Flags & BackgroundColorFlag) ? BackgroundColor : Color(0, 0, 0, 0);
    }
    void SetBackgroundColor(unsigned long value)
    {
        Flags |= BackgroundColorFlag;
        BackgroundColor = Color(value);
    }
};

struct HighlightDesc
{
    uint8_t pad00[0x2c];
    HighlightInfo Info;
};

struct __declspec(align(8)) Highlighter
{
    uint8_t pad00[0x30];
    bool Valid;
    char HasUnderline;
    uint8_t pad32[6];

    Highlighter() { Scaleform_Render_Text_Highlighter_ctor(this); }
    void Invalidate()
    {
        Valid = false;
        HasUnderline = 0;
    }
};

class DocView
{
public:
    struct __declspec(align(8)) HighlightDescLoc
    {
        Highlighter HighlightManager;
        float HScrollOffset;
        float VScrollOffset;
        uint16_t FormatCounter;

        HighlightDescLoc()
        {
            HScrollOffset = -1.0f;
            FormatCounter = 0;
            VScrollOffset = -1.0f;
        }
    };

protected:
    HighlightDesc* GetSelectionHighlighterDesc() const;

public:
    uint8_t pad00[0x28];
    HighlightDescLoc* pHighlight;
    uint8_t pad30[0x11b];
    uint8_t RTFlags;

    void SetSelectionBackgroundColor(unsigned long color);
};
}
}
}

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 0x14228d990
void Scaleform::Render::Text::DocView::SetSelectionBackgroundColor(unsigned long color)
{
    if ((RTFlags & 0x40) != 0)
        return;

    if (pHighlight == 0)
    {
        AllocInfo info(0x4a);
        HighlightDescLoc* mem = (HighlightDescLoc*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, sizeof(HighlightDescLoc), info);
        HighlightDescLoc* highlight;
        if (mem != 0)
        {
            Scaleform_Render_Text_Highlighter_ctor(mem);
            mem->HScrollOffset = -1.0f;
            mem->FormatCounter = 0;
            mem->VScrollOffset = -1.0f;
            highlight = mem;
        }
        else
        {
            highlight = 0;
        }
        pHighlight = highlight;
    }

    HighlightDesc* desc = GetSelectionHighlighterDesc();
    HighlightInfo& info = desc->Info;
    if (info.GetBackgroundColor().ToColor32() != color)
    {
        info.SetBackgroundColor(color);
        pHighlight->HighlightManager.Invalidate();
    }
}
}   // namespace ns_Scaleform_Render_Text_DocView_SetSelectionBackgroundColor

// @f4 0x14228da60  Scaleform/render/text/Text_DocView.cpp:3487
namespace ns_Scaleform_Render_Text_DocView_SetSelectionTextColor {
extern "C" void* Scaleform_Render_Text_Highlighter_ctor(void* p);

namespace Scaleform
{
struct AllocInfo
{
    unsigned int StatId;
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}
};

class MemoryHeap
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void* AllocAutoHeap(const void* thisPtr, unsigned __int64 size, const AllocInfo& info);
};

namespace Render
{
struct Color
{
    struct Rgb32
    {
        uint8_t Blue;
        uint8_t Green;
        uint8_t Red;
        uint8_t Alpha;
    };

    union
    {
        Rgb32 Channels;
        uint32_t Raw;
    };

    Color& operator=(const Color& other)
    {
        Raw = other.Raw;
        return *this;
    }
    explicit Color(uint32_t packed) : Raw(packed) {}
    Color() {}
    Color(uint8_t r, uint8_t g, uint8_t b, uint8_t a)
    {
        Channels.Red = r;
        Channels.Green = g;
        Channels.Blue = b;
        Channels.Alpha = a;
    }

    uint32_t ToColor32() const { return Raw; }
};

namespace Text
{
struct HighlightInfo
{
    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    uint8_t Flags;
    enum { TextColorFlag = 0x10 };

    Color GetTextColor() const
    {
        return (Flags & TextColorFlag) ? TextColor : Color(0, 0, 0, 0);
    }
    void SetTextColor(unsigned long value)
    {
        Flags |= TextColorFlag;
        TextColor = Color(value);
    }
};

struct HighlightDesc
{
    uint8_t pad00[0x2c];
    HighlightInfo Info;
};

struct __declspec(align(8)) Highlighter
{
    uint8_t pad00[0x30];
    bool Valid;
    char HasUnderline;
    uint8_t pad32[6];

    Highlighter() { Scaleform_Render_Text_Highlighter_ctor(this); }
    void Invalidate()
    {
        Valid = false;
        HasUnderline = 0;
    }
};

class DocView
{
public:
    struct __declspec(align(8)) HighlightDescLoc
    {
        Highlighter HighlightManager;
        float HScrollOffset;
        float VScrollOffset;
        uint16_t FormatCounter;

        HighlightDescLoc()
        {
            HScrollOffset = -1.0f;
            FormatCounter = 0;
            VScrollOffset = -1.0f;
        }
    };

protected:
    HighlightDesc* GetSelectionHighlighterDesc() const;

public:
    uint8_t pad00[0x28];
    HighlightDescLoc* pHighlight;
    uint8_t pad30[0x11b];
    uint8_t RTFlags;

    void SetSelectionTextColor(unsigned long color);
};
}
}
}

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 0x14228da60
void Scaleform::Render::Text::DocView::SetSelectionTextColor(unsigned long color)
{
    if ((RTFlags & 0x40) != 0)
        return;

    if (pHighlight == 0)
    {
        AllocInfo info(0x4a);
        HighlightDescLoc* mem = (HighlightDescLoc*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, sizeof(HighlightDescLoc), info);
        HighlightDescLoc* highlight;
        if (mem != 0)
        {
            Scaleform_Render_Text_Highlighter_ctor(mem);
            mem->HScrollOffset = -1.0f;
            mem->FormatCounter = 0;
            mem->VScrollOffset = -1.0f;
            highlight = mem;
        }
        else
        {
            highlight = 0;
        }
        pHighlight = highlight;
    }

    HighlightDesc* desc = GetSelectionHighlighterDesc();
    HighlightInfo& info = desc->Info;
    if (info.GetTextColor().ToColor32() != color)
    {
        info.SetTextColor(color);
        pHighlight->HighlightManager.Invalidate();
    }
}
}   // namespace ns_Scaleform_Render_Text_DocView_SetSelectionTextColor

// @f4 0x14228db60  Scaleform/render/text/Text_DocView.cpp:154
namespace ns_Scaleform_Render_Text_DocView_SetText_char {
struct DocView;

struct DocView
{
    virtual void vf0();
    virtual void vf1(int);
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void SetText();
};

void Scaleform_Render_Text_StyledText_SetText_char(void*);

void DocView::SetText()
{
    Scaleform_Render_Text_StyledText_SetText_char(m10);
    vf1(0x106);
}
}   // namespace ns_Scaleform_Render_Text_DocView_SetText_char

// @f4 0x14228db90  Scaleform/render/text/Text_DocView.cpp:160
namespace ns_Scaleform_Render_Text_DocView_SetText_wchar_t {
struct DocView;

struct DocView
{
    virtual void vf0();
    virtual void vf1(int);
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void SetText();
};

void Scaleform_Render_Text_StyledText_SetText_wchar_t(void*);

void DocView::SetText()
{
    Scaleform_Render_Text_StyledText_SetText_wchar_t(m10);
    vf1(0x106);
}
}   // namespace ns_Scaleform_Render_Text_DocView_SetText_wchar_t

// @f4 0x14228dbf0  Scaleform/render/text/Text_DocView.cpp:166
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void Scaleform_Render_Text_StyledText_SetTextFormat(uint64_t);

void Scaleform_Render_Text_DocView_SetTextFormat(int64_t *self)
{
  *(uint8_t *)((int64_t)self + 0x14b) = *(uint8_t *)((int64_t)self + 0x14b) & 0xef;
  Scaleform_Render_Text_StyledText_SetTextFormat((uint64_t)(self[2]));
                     ((Callback2V)(*(uint64_t *)(*self + 8)))((uint64_t)(self), (uint64_t)(1));
  return;
}

// @f4 0x14228dcf0  Scaleform/render/text/Text_DocView.cpp:2691
namespace ns_Scaleform_Render_Text_DocView_SetVScrollOffset {
namespace Scaleform { namespace Render { namespace Text {
class DocView;
class DocumentListener {
public:
    virtual ~DocumentListener();
    virtual void v08(); virtual void v10(); virtual void v18();
    virtual void View_OnVScroll(DocView& view, unsigned newScroll);
};
class LineBuffer {
public:
    unsigned GetVScrollOffset() const { return FirstVisibleLinePos; }
    void SetFirstVisibleLine(unsigned line);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    unsigned FirstVisibleLinePos;   // 20
};
class DocView {
public:
    unsigned GetMaxVScroll();
    bool SetVScrollOffset(unsigned vscroll);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    DocumentListener* pDocumentListener;   // 20
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    LineBuffer mLineBuffer;                // 50
};
}}}

using namespace Scaleform::Render::Text;

// src: PC_PDB_2019 0x14228dcf0
bool DocView::SetVScrollOffset(unsigned vscroll) {
    unsigned maxVScroll = GetMaxVScroll();
    if (vscroll > maxVScroll)
        vscroll = maxVScroll;
    if (mLineBuffer.GetVScrollOffset() != vscroll) {
        mLineBuffer.SetFirstVisibleLine(vscroll);
        if (pDocumentListener)
            pDocumentListener->View_OnVScroll(*this, vscroll);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_Text_DocView_SetVScrollOffset

// @f4 0x14228dd60  Scaleform/render/text/Text_DocView.cpp:564
namespace ns_Scaleform_Render_Text_DocView_SetViewRect {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14228dd60
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef char                SInt8;
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* GetPtr() const               { return pObject; }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
    class Iterator
    {
    };
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template <class T>
class RangeData : public Range
{
};
template <class T, class Array = Scaleform::Array<RangeData<T> > >
class RangeDataArray
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect(const Rect<T> &rc)                         { SetRect(rc); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline T Width() const     { return x2-x1; }
    inline T Height() const    { return y2-y1; }
    inline Rect<T>& Contract(T l, T t, T r, T b)  { x1+=l; x2-=r; y1+=t; y2-=b; return *this; }
    inline Rect<T>& Contract(T val)               { return Contract(val,val,val,val); }
    inline const Rect<T>& operator =  (const Rect<T> &r)   { SetRect(r); return *this; }
    inline bool operator != (const Rect<T> &r) const       { return ((x1!=r.x1)||(x2!=r.x2)||(y1!=r.y1)||(y2!=r.y2) ); }
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
};
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
};
class FontManagerBase : public RefCountBase<FontManagerBase, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
template <typename T> T PixelsToFixp(T x) { return T((x) * T(20.)); }
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
public:
    enum AlignType
    {
        Align_Left      = 0,
        Align_Right     = 1,
        Align_Justify   = 2,
        Align_Center    = 3
    };
private:
    class Allocator* pAllocator;
protected:
    enum
    {
        PresentMask_Alignment     = 0x01,
        PresentMask_BlockIndent   = 0x02,
        PresentMask_Indent        = 0x04,
        PresentMask_Leading       = 0x08,
        PresentMask_LeftMargin    = 0x10,
        PresentMask_RightMargin   = 0x20,
        PresentMask_TabStops      = 0x40,
        PresentMask_Bullet        = 0x80,
        PresentMask_Display       = 0x100,
        Mask_Align      = 0x600,
        Shift_Align     = 9,
        Mask_Display    = 0x1800,
        Shift_Display   = 11,
        Mask_Bullet     = 0x8000
    };
    UInt16 PresentMask;
public:
    AlignType GetAlignment() const     { return (AlignType)((PresentMask & Mask_Align) >> Shift_Align); }
};
template <typename T>
struct CachedPrimValue
{
    mutable T       Value;
    mutable UInt16  FormatCounter;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Paragraph : public NewOverrideBase<StatRender_Text_Mem>
{
public:
    const ParagraphFormat* GetFormat() const { return pFormat.GetPtr(); }
private:
    Ptr<ParagraphFormat>    pFormat;
};
class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
public:
    class ParagraphPtrWrapper
    {
        mutable Paragraph* pPara;
    public:
        const Paragraph* GetPtr() const { return pPara; }
    };
    struct HTMLImageTagInfo : public NewOverrideBase<StatRender_Text_Mem>
    {
    };
    typedef ArrayLH<ParagraphPtrWrapper>        ParagraphArrayType;
public:
    const Paragraph* GetParagraph(unsigned paragraphIndex) const
    {
        return (paragraphIndex < GetParagraphsCount()) ? Paragraphs[paragraphIndex].GetPtr() : 0;
    }
    unsigned GetParagraphsCount() const { return (unsigned)Paragraphs.GetSize(); }
protected:
    ParagraphArrayType      Paragraphs;
};
}}}
namespace Scaleform { namespace Render {
struct BlurFilterParams
{
    unsigned            Mode;
    unsigned            Passes;
    float               BlurX, BlurY;
    PointF              Offset;
    float               Strength;
    Color               Colors[2];
};
}}
namespace Scaleform { namespace Render { namespace Text {
struct TextFilter : public RefCountBaseNTS<TextFilter, StatRender_Text_Mem>
{
    float            BlurX, BlurY;
    float            BlurStrength;
    BlurFilterParams ShadowParams;
    unsigned         ShadowFlags;
    float            ShadowAngle, ShadowDistance;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct LineBufferGeometry
{
    unsigned    FirstVisibleLinePos;
    RectF       VisibleRect;
    unsigned    HScrollOffset;
    enum
    {
        Flag_InvalidCache       = 0x01,
        Flag_BatchHasUnderline  = 0x02,
        Flag_StaticText         = 0x04,
        Flag_Readability        = 0x08,
        Flag_CheckPreciseScale  = 0x10,
        Flag_NoClipping         = 0x20
    };
    UInt8    Flags;
    void InvalidateCache()          { Flags |= Flag_InvalidCache; }
    bool IsNoClipping() const       { return (Flags & Flag_NoClipping) != 0; }
};
class LineBuffer
{
public:
    class Line
    {
    };
public:
    void     SetVisibleRect(const RectF& bnd) { Geom.VisibleRect = bnd; }
    void        SetFirstVisibleLine(unsigned line);
    unsigned    GetFirstVisibleLineIndex() const { return Geom.FirstVisibleLinePos; }
    unsigned    GetHScrollOffset() const { return Geom.HScrollOffset; }
    void InvalidateCache()          { Geom.InvalidateCache(); }
public:
    ArrayLH<Line*>          Lines;
    LineBufferGeometry      Geom;
    class TextLineAllocator
    {
    public:
    } LineAllocator;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class EditorKitBase : public RefCountBase<EditorKitBase, StatRender_Text_Mem>
{
};
class DocView : public RefCountBase<DocView, StatRender_Text_Mem>
{
public:
    struct LineFormatDesc
    {
    };
    class DocumentListener : public RefCountBaseNTS<DocumentListener, StatRender_Text_Mem>
    {
    public:
        virtual bool    View_OnLineFormat(DocView&, LineFormatDesc&) ;
        virtual bool    View_PrepareBidiText(DocView&, const wchar_t* paraText, UPInt textLen,
                                             wchar_t* newParaText, unsigned* indexMap, bool* mirroredBits);
        virtual void    View_OnHScroll(DocView& , unsigned newScroll) ;
        virtual void    View_OnVScroll(DocView& , unsigned newScroll) ;
    };
    enum ViewAlignment
    {
        Align_Left   = 0,
        Align_Right  = 1,
        Align_Center = 2,
    };
    enum ViewVAlignment
    {
        VAlign_None   = 0,
        VAlign_Top    = 1,
        VAlign_Bottom = 2,
        VAlign_Center = 3,
    };
    enum ViewTextAutoSize
    {
        TAS_None   = 0,
        TAS_Shrink = 1,
        TAS_Fit    = 2
    };
    enum
    {
        Align_Mask   = 0x3,
        Align_Shift  = 0,
        VAlign_Mask   = 0x3,
        VAlign_Shift  = 2,
        TAS_Mask  = 0x3,
        TAS_Shift = 4
    };
    struct ImageSubstitutor : public NewOverrideBase<StatRender_Text_Mem>
    {
    };
protected:
    enum UseType { UseInternally, UseExternally };
    void SetViewRect(const RectF& rect, UseType ut);
    bool ContainsNonLeftAlignment() const;
public:
    DocumentListener* GetDocumentListener() const { return pDocumentListener; }
    void SetCompleteReformatReq()   { RTFlags |= RTFlags_CompleteReformatReq; }
    bool IsWordWrap() const { return (Flags & Flags_WordWrap) != 0 ; }
    bool     SetHScrollOffset(unsigned hscroll);
    bool     SetVScrollOffset(unsigned vscroll);
    unsigned  GetMaxHScroll();
    unsigned  GetMaxVScroll();
    ViewAlignment GetAlignment() const { return ViewAlignment((AlignProps >> Align_Shift) & Align_Mask); }
    ViewVAlignment GetVAlignment() const { return ViewVAlignment((AlignProps >> VAlign_Shift) & VAlign_Mask); }
    ViewTextAutoSize GetTextAutoSize() const { return ViewTextAutoSize((AlignProps >> TAS_Shift) & TAS_Mask); }
public:
    unsigned GetHScrollOffsetValue() const { return mLineBuffer.GetHScrollOffset(); }
    unsigned GetVScrollOffsetValue() const { return mLineBuffer.GetFirstVisibleLineIndex(); }
    class DocumentText : public StyledText
    {
    };
protected:
    Ptr<DocumentText>       pDocument;
    Ptr<FontManagerBase>    pFontManager;
    Ptr<DocumentListener>   pDocumentListener;
    struct HighlightDescLoc : public NewOverrideBase<StatRender_Text_Mem>
    {
    } *pHighlight;
    ImageSubstitutor*       pImageSubstitutor;
    UPInt                   BeginSelection, EndSelection;
    Text::LineBuffer        mLineBuffer;
    RectF                   ViewRect;
    unsigned                TextWidth;
    unsigned                TextHeight;
    unsigned                MaxLength;
    CachedPrimValue<unsigned> MaxVScroll;
    Ptr<EditorKitBase>      pEditorKit;
    TextFilter              Filter;
    Ptr<Log>                pLog;
    UInt32                  BorderColor, BackgroundColor;
    UInt16                  FormatCounter;
    float                   Outline;
    enum
    {
        Flags_AutoSizeX     = 0x1,
        Flags_AutoSizeY     = 0x2,
        Flags_Multiline     = 0x4,
        Flags_WordWrap      = 0x8,
        Flags_PasswordMode  = 0x10,
        Flags_UseDeviceFont = 0x20,
        Flags_AAReadability = 0x40,
        Flags_AutoFit       = 0x80
    };
    UInt8                   Flags;
    UInt8                   AlignProps;
    UInt8                           FlagsEx;
    enum
    {
        RTFlags_ReformatReq         = 0x1,
        RTFlags_CompleteReformatReq = 0x2,
        RTFlags_HasFontScaleFactor  = 0x4,
        RTFlags_CompressCRLF        = 0x8,
        RTFlags_FontErrorDetected   = 0x10,
        RTFlags_BitmapFontUsed      = 0x20,
        RTFlags_HasBidirectionalText= 0x40
    };
    UInt8                           RTFlags;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
// @f4-second-body 0x142284980
bool DocView::ContainsNonLeftAlignment() const
{
    for (unsigned i = 0, n = pDocument->GetParagraphsCount(); i < n; ++i)
    {
        const Paragraph* ppara = pDocument->GetParagraph(i);
        if (ppara->GetFormat()->GetAlignment() != ParagraphFormat::Align_Left)
            return true;
    }
    return false;
}
void DocView::SetViewRect(const RectF& rect, UseType ut)
{
    if (rect != ViewRect)
    {
        unsigned oldW = (unsigned)ViewRect.Width();
        unsigned oldH = (unsigned)ViewRect.Height();
        ViewRect = rect;
        RectF textRect = ViewRect;
        textRect.Contract(Render::Text::PixelsToFixp(2.f));
        mLineBuffer.SetVisibleRect(textRect);
        if (ut == UseExternally)
        {
            unsigned newW = (unsigned)ViewRect.Width();
            unsigned newH = (unsigned)ViewRect.Height();
            if (GetTextAutoSize() != TAS_None ||
                (oldW != newW && (IsWordWrap() ||
                    (newW < oldW && mLineBuffer.Geom.IsNoClipping()) ||
                    GetAlignment() != Align_Left || ContainsNonLeftAlignment())) ||
                (newH < oldH && mLineBuffer.Geom.IsNoClipping()) ||
                (GetVAlignment() != VAlign_None && GetVAlignment() != VAlign_Top)
                )
            {
                SetCompleteReformatReq();
            }
            else
            {
                ++FormatCounter;
                unsigned maxHScroll = GetMaxHScroll();
                if(GetHScrollOffsetValue() > maxHScroll)
                {
                    SetHScrollOffset(maxHScroll);
                }
                unsigned maxVScroll = GetMaxVScroll();
                if(GetVScrollOffsetValue() > maxVScroll)
                {
                    SetVScrollOffset(maxVScroll);
                }
                mLineBuffer.InvalidateCache();
            }
        }
    }
}
// @f4-second-body 0x14228dcf0
bool    DocView::SetVScrollOffset(unsigned vscroll)
{
    bool rv = false;
    unsigned maxVScroll = GetMaxVScroll();
    if (vscroll > maxVScroll)
        vscroll = maxVScroll;
    if (mLineBuffer.GetFirstVisibleLineIndex() != vscroll)
    {
        mLineBuffer.SetFirstVisibleLine(vscroll);
        if (GetDocumentListener())
        {
            GetDocumentListener()->View_OnVScroll(*this, vscroll);
        }
        rv = true;
    }
    return rv;
}
}}}
}   // namespace ns_Scaleform_Render_Text_DocView_SetViewRect

// @f4 0x14228dfb0  Scaleform/render/text/Text_DocView.cpp:2865
namespace ns_Scaleform_Render_Text_DocView_SetWordWrap {
namespace Scaleform
{
	namespace Render
	{
		namespace Text
		{
			class DocView
			{
			public:
				enum { Flags_WordWrap = 0x08 };
				enum { RTFlags_ReformatReq = 0x02 };

				void SetWordWrap();
				bool IsWordWrap() const { return (Flags & Flags_WordWrap) != 0; }
				void SetReformatReq() { RTFlags |= RTFlags_ReformatReq; }

				uint8_t unk000[0x148];
				uint8_t Flags;     // 148
				uint8_t unk149[2];
				uint8_t RTFlags;   // 14B
			};

			// src: PC_PDB_2019 0x14228dfb0
			void DocView::SetWordWrap()
			{
				if (!IsWordWrap()) {
					Flags |= Flags_WordWrap;
					SetReformatReq();
				}
			}
		}
	}
}
}   // namespace ns_Scaleform_Render_Text_DocView_SetWordWrap

// @f4 0x14228dfd0  Scaleform/render/text/Text_LineBuffer.h:269
namespace ns_Scaleform_Render_Text_LineBuffer_GlyphEntry_SetWordWrapSeparator {
namespace Scaleform { namespace Render { namespace Text {
class LineBuffer { public: class GlyphEntry { public: unsigned int field00; unsigned short field04; unsigned short flags; void SetWordWrapSeparator(); }; };
// src: PC_PDB_2019 0x14228dfd0
void LineBuffer::GlyphEntry::SetWordWrapSeparator() { flags |= 8; }
} } }
}   // namespace ns_Scaleform_Render_Text_LineBuffer_GlyphEntry_SetWordWrapSeparator

// @f4 0x14228dfe0  Scaleform/render/text/Text_DocView.cpp:83
namespace ns_Scaleform_Render_Text_ImageSubstCmp_StrCompare {
namespace Scaleform {
namespace Render {
namespace Text {

struct ImageSubstCmp {
    static int StrCompare(const wchar_t* dst, unsigned __int64 dstlen, const wchar_t* src,
                          unsigned __int64 srclen, bool insertion);
};

}
}
}

// src: PC_PDB_2019 0x14228dfe0
int Scaleform::Render::Text::ImageSubstCmp::StrCompare(const wchar_t* dst, unsigned __int64 dstlen,
                                                       const wchar_t* src, unsigned __int64 srclen,
                                                       bool insertion)
{
    if (dstlen != 0)
    {
        int dstDiff = (int)dstlen;
        int srcDiff = (int)srclen;
        int a = 0, b = 0;

        do
        {
            a = *dst++;
            b = *src++;
            if (--dstlen == 0 || a == 0)
                break;
            if (a != b)
                return a - b;
        } while (--srclen != 0);

        if (a != b)
            return a - b;
        if (srclen == 0 || (insertion && dstlen == 0))
            return a - b;
        return dstDiff - srcDiff;
    }
    return -(int)srclen;
}
}   // namespace ns_Scaleform_Render_Text_ImageSubstCmp_StrCompare

// @f4 0x14228e0a0  Scaleform/render/text/Text_DocView.cpp:1033
namespace ns_Scaleform_Render_Text_GFxLineCursor_TrackFontParams {
extern const float real_44700000;  // default ascent (960)
extern const float real_42800000;  // default descent (64)

namespace Scaleform
{
	namespace Alg { template <class T> inline T Max(T a, T b) { return (a > b) ? a : b; } }

	namespace Render
	{
		class Font
		{
		public:
			float GetAscent() const { return Ascent != 0 ? Ascent : real_44700000; }
			float GetDescent() const { return Descent != 0 ? Descent : real_42800000; }
			float GetLeading() const { return Leading; }
			uint8_t unk00[0x10];
			float Ascent;   // 10
			float Descent;  // 14
			float Leading;  // 18
		};

		namespace Text
		{
			class GFxLineCursor
			{
			public:
				void TrackFontParams(Font* pfont, float scale);
				uint8_t unk00[0x64];
				float MaxFontAscent;   // 64
				float MaxFontDescent;  // 68
				float MaxFontLeading;  // 6C
			};

			// src: PC_PDB_2019 0x14228e0a0
			void GFxLineCursor::TrackFontParams(Font* pfont, float scale)
			{
				float ascent = pfont->Ascent;
				float descent = pfont->Descent;
				if (ascent == 0)
					ascent = real_44700000;
				if (descent == 0)
					descent = real_42800000;
				MaxFontAscent = Alg::Max(MaxFontAscent, ascent * scale);
				MaxFontDescent = Alg::Max(MaxFontDescent, descent * scale);
				MaxFontLeading = Alg::Max(MaxFontLeading, pfont->GetLeading() * scale);
			}
		}
	}
}
}   // namespace ns_Scaleform_Render_Text_GFxLineCursor_TrackFontParams

// @f4 0x14228e4f0  Scaleform/render/text/Text_DocView.cpp:3389
namespace ns_Scaleform_Render_Text_DocView_UpdateHighlight {
struct HighlightDescLoc
{
    uint8_t pad0[0x30];
    uint8_t HighlightManager_Valid;    // +0x30
    uint8_t HighlightManager_HasUnderline;    // +0x31
};

struct DocView
{
    uint8_t pad0[0x28];
    HighlightDescLoc* pHighlight;    // +0x28
    uint8_t pad30[0x11b];
    uint8_t RTFlags;    // +0x14b
    void UpdateHighlight();
};

void DocView::UpdateHighlight()
{
    HighlightDescLoc* obj2 = pHighlight;
    if (obj2 != nullptr && (RTFlags & 0x40) == 0)
    {
        obj2->HighlightManager_Valid = 0;
        obj2->HighlightManager_HasUnderline = 0;
    }
}
}   // namespace ns_Scaleform_Render_Text_DocView_UpdateHighlight

// @f4 0x14228e510  Scaleform/render/text/Text_DocView.h:791
namespace ns_Scaleform_Render_Text_DocView_HighlightDescLoc_Validate {
namespace Scaleform {
namespace Render {
namespace Text {

// Stand-in for Scaleform::Render::Text::Highlighter (56 bytes).
// NewOverrideBase<74> is empty and Highlighters starts at offset 0.
class Highlighter {
    // Scaleform::ArrayLH<HighlightDesc,2,ArrayDefaultPolicy> Highlighters (24 bytes)
    void* HighlightersData;
    uint32_t HighlightersCount;
    uint32_t HighlightersCapacity;
    uint64_t unk10;
    uint32_t LastId;
    uint32_t unk1C;
    uint64_t CorrectionPos;
    uint64_t CorrectionLen;
public:
    bool Valid;
    char HasUnderline;

    void Scaleform_Render_Text_DocView_HighlightDescLoc_Validate();
};

// src: PC_PDB_2019 0x14228e510
void Highlighter::Scaleform_Render_Text_DocView_HighlightDescLoc_Validate()
{
    Valid = true;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_DocView_HighlightDescLoc_Validate

// @f4 0x14228e520  Scaleform/render/text/Text_Highlight.h:252
namespace ns_Scaleform_Render_Text_Highlighter_Validate {
// src: PC_PDB_2019 0x14228e520
namespace Scaleform {

template <int>
class NewOverrideBase {};

namespace Render {
namespace Text {

// Scaleform::Render::Text::Highlighter, 56 bytes.
class Highlighter : public NewOverrideBase<74> {
public:
    void Validate();

    // Scaleform::ArrayLH<HighlightDesc> Highlighters; // offset 0, 24 bytes
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t LastId;        // 24
    uint32_t unk1C;         // 28
    uint64_t CorrectionPos; // 32
    uint64_t CorrectionLen; // 40
    bool Valid;             // 48
    char HasUnderline;      // 49
    uint32_t unk32;         // 52
};

void Highlighter::Validate()
{
    Valid = true;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_Highlighter_Validate

// @f4 0x14228e530  Scaleform/render/text/Text_DocView.h:314
namespace ns_Scaleform_Render_Text_DocView_FindFontInfo_init {
struct FindFontInfo;

struct FindFontInfo
{
    uint8_t pad0[0x8];
    void* pCurrentFormat; // +0x8
    void* pPrevFormat; // +0x10
    void* pCurrentFont; // +0x18
    void init();
};

void Scaleform_RefCountImpl_Release(void*);

void FindFontInfo::init()
{
    pPrevFormat = 0;
    pCurrentFormat = 0;
    if (pCurrentFont != 0)
    {
        Scaleform_RefCountImpl_Release(pCurrentFont);
    }
    pCurrentFont = 0;
}
}   // namespace ns_Scaleform_Render_Text_DocView_FindFontInfo_init

// @f4 0x14228e570  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_FontHandle {
// src: PC_PDB_2019 0x14228e570

extern "C" void Scaleform_RefCountImpl_Release(void* p);

namespace Scaleform {
namespace Alg {
uint8_t UpperBit(size_t val);
}

struct AllocInfo {
    uint32_t StatId;
    __forceinline AllocInfo(uint32_t id) : StatId(id) {}
};

class MemoryHeap {
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void* Alloc(size_t size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, size_t newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAutoHeapAlign(const void* pthis, size_t size, size_t align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* pthis, size_t size, const AllocInfo* info = 0);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <class T, int SID>
struct AllocatorLH {
    __forceinline static void* Alloc(const void* pheapAddr, size_t size) {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    __forceinline static void Free(void* ptr) {
        Scaleform_Memory_pGlobalHeap->Free(ptr);
    }
};

template <class T, int SID>
struct AllocatorGH {
    __forceinline static void* Alloc(void*, size_t size) {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    __forceinline static void Free(void* ptr) {
        if (ptr) {
            Scaleform_Memory_pGlobalHeap->Free(ptr);
        }
    }
};

template <class T, int SID>
struct AllocatorDH {
    __forceinline static void* Alloc(void* pheapAddr, size_t size) {
        AllocInfo info(SID);
        return static_cast<MemoryHeap*>(pheapAddr)->Alloc(size, &info);
    }
    __forceinline static void Free(void* ptr) {
        Scaleform_Memory_pGlobalHeap->Free(ptr);
    }
};

template <class C>
class Ptr {
public:
    C* pObject;
    __forceinline ~Ptr() {
        if (pObject) {
            Scaleform_RefCountImpl_Release(pObject);
        }
    }
};

template <class T>
class FixedSizeHash {
public:
    __forceinline size_t operator()(const T& data) const {
        size_t size = sizeof(T);
        const uint8_t* p = &data;
        size_t hash = 5381;
        while (size > 0) {
            --size;
            hash = hash * 65599 + p[size];
        }
        return hash;
    }
};

template <class T>
class IdentityHash {
public:
    __forceinline size_t operator()(const T& data) const {
        return (size_t)data;
    }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;

    struct NodeHashF {
        __forceinline size_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    ptrdiff_t NextInChain;
    size_t HashValue;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF>
class HashsetCachedEntry {
public:
    ptrdiff_t NextInChain;
    size_t HashValue;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF>
class HashsetNodeEntry {
public:
    ptrdiff_t NextInChain;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    enum { HashMinSize = 8 };
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
    };

    TableType* pTable;

    __forceinline HashSetBase() : pTable(0) {}

    __forceinline Entry& E(size_t index) {
        return *(reinterpret_cast<Entry*>(pTable + 1) + index);
    }

    void Clear();

private:
    template <class CRef>
    void add(void* pheapAddr, const CRef& key, size_t hashValue);
    void setRawCapacity(void* pheapAddr, size_t newSize);
};
}

namespace Scaleform { namespace Render { namespace Text {
class TextFormat;
class FontHandle;
}}}

typedef Scaleform::HashNode<
    const Scaleform::Render::Text::TextFormat*,
    Scaleform::Ptr<Scaleform::Render::Text::FontHandle>,
    Scaleform::IdentityHash<const Scaleform::Render::Text::TextFormat*> > NodeT;
typedef NodeT::NodeHashF HashFT;
typedef Scaleform::AllocatorDH<NodeT, 74> AllocT;
typedef Scaleform::HashsetNodeEntry<NodeT, HashFT> EntryT;
typedef Scaleform::HashSetBase<NodeT, HashFT, NodeT::NodeAltHashF, AllocT, EntryT> SelfSet;

template <>
void SelfSet::setRawCapacity(void* pheapAddr, size_t newSize) {

    if (newSize == 0) {
        Clear();
        return;
    }
    if (newSize < HashMinSize) {
        newSize = HashMinSize;
    } else {
        newSize = size_t(1) << (Scaleform::Alg::UpperBit(newSize - 1) + 1);
    }
    SelfSet newHash;
    newHash.pTable = static_cast<TableType*>(
        AllocT::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryT) * newSize));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    for (size_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }
    if (pTable) {
        for (size_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT* e = &E(i);
            if (!e->IsEmpty()) {
                size_t hv = HashFT()(e->Value);
                newHash.add<NodeT>(pheapAddr, e->Value, hv);
                e->Free();
            }
        }
        AllocT::Free(pTable);
    }
    pTable = newHash.pTable;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_FontHandle
