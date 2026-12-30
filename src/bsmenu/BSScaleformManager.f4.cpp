// Functions of bsmenu/BSScaleformManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "Setting.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "types/SFRendererInitializedEvent.h"
#include "types/BSScaleformRenderer.h"

// @f4 0x142111000  bsmenu/BSScaleformManager.cpp:301
namespace ns_BSScaleformManager_ProcessEvent {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};



// Sent once the Scaleform renderer exists.  src: PC_PDB_2019 (SFRendererInitializedEvent)

// The global Scaleform heap; the class is not identified yet.
class MemoryHeap {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void* Alloc(size_t size, const void* info);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The reference-counted base of Scaleform objects; the class is not identified yet.
class Unknown_RefCounted {
public:
    void* operator new(size_t size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
    void operator delete(void* memory);

    // Drops one reference.
    void Scaleform_RefCountImpl_Release();

    void* vtable;
    uint32_t refCount;
};

namespace Scaleform {
namespace Render {
class TextureManager;
}
}

// The renderer of the Scaleform menus.  src: PC_PDB_2019 (BSScaleformRenderer)
class BSScaleformRenderer {
public:
    Scaleform::Render::TextureManager* GetTextureManager() const;
};

// The Scaleform image loader of the game.  src: PC_PDB_2019 (BSScaleformImageLoader, 80 bytes)
class BSScaleformImageLoader : public Unknown_RefCounted {
public:
    explicit BSScaleformImageLoader(Scaleform::Render::TextureManager* apTextureManager);

    uint64_t unk10;
    uint64_t pTextureManager_pObject;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t TextureDataMap_pTerminator;
    uint64_t unk40;
    uint64_t TextureDataMap_pTable;
};

// The Scaleform movie loader; the class is not identified yet.
class StateBag {
public:
    virtual void GetStateBagImpl();
    virtual void Unk08();
    virtual void SetState(uint32_t aeState, Unknown_RefCounted* apState);
};

// A Scaleform smart pointer that takes over the reference it is given.  src: PC_PDB_2019 (Scaleform::Ptr)
template <class T>
class Unknown_Ptr {
public:
    void Attach(T* apObject)
    {
        if (pObject) {
            pObject->Scaleform_RefCountImpl_Release();
        }
        pObject = apObject;
    }

    T* pObject;
};

// Owns the Scaleform loader and renderer of the game.  src: PC_PDB_2019 (BSScaleformManager, 64 bytes)
class BSScaleformManager : public BSTEventSink<SFRendererInitializedEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const SFRendererInitializedEvent& arEvent, BSTEventSource<SFRendererInitializedEvent>*);

    uint64_t unk08;
    StateBag* pLoader;
    BSScaleformRenderer* pRenderer;
    void* spTextManager;
    Unknown_Ptr<BSScaleformImageLoader> spImageLoader;
    uint64_t ValidNameChars;
    uint64_t unk38;
};

// src: PC_PDB_2019 0x142111000
BSEventNotifyControl BSScaleformManager::ProcessEvent(const SFRendererInitializedEvent&, BSTEventSource<SFRendererInitializedEvent>*)
{
    BSScaleformImageLoader* pImageLoader = new BSScaleformImageLoader(pRenderer->GetTextureManager());
    spImageLoader.Attach(pImageLoader);
    pLoader->SetState(14, pImageLoader);
    return BSEventNotify_Continue;
}
}   // namespace ns_BSScaleformManager_ProcessEvent

// @f4 0x1421113e0  bsmenu/BSScaleformManager.cpp:316
namespace ns_BSScaleformManager_ParseFontConfig {
// src: PC_PDB_2019 0x1421113e0

// Reads the font configuration: font libraries to load, font name mappings
// with their style, and the characters allowed in names.

template <class T, int N, class Pol>
class BSStringT
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT()
    {
        if (pString) {
            MemoryManager::Instance().Deallocate(pString, false);
            pString = 0;
        }
    }
    bool Set(const T* apString, uint64_t auiLength);
    BSStringT& operator+=(const T* apString);
    uint64_t QLength() const;
    operator const T*() const { return pString ? pString : ""; }

    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSResource
{
    class Location;

    struct Info
    {
        Info() : modifyTime(0), fileSize(0), unk10(0), unk18(0), unk20(0), unk28(0) {}

        uint64_t modifyTime;
        uint64_t fileSize;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
    };

    class Stream
    {
    public:
        virtual ~Stream();
        virtual void Unk08();
        virtual void Unk10();
        virtual void Unk18();
        virtual void DoGetInfo(Info& arInfo);
    };
}

class BSResourceNiBinaryStream
{
public:
    BSResourceNiBinaryStream(const char* apName, bool abWrite, BSResource::Location* apLocation, bool abOptional);
    virtual ~BSResourceNiBinaryStream();

    uint64_t unk08[5];
};

class BSStreamParserData
{
public:
    virtual ~BSStreamParserData() {}
    virtual bool Begin() = 0;
    virtual void End() = 0;
    virtual BSResource::Stream* GetStream() = 0;
};

class BSResourceStreamParser : public BSResourceNiBinaryStream, public BSStreamParserData
{
public:
    BSResourceStreamParser(const char* apName) : BSResourceNiBinaryStream(apName, false, 0, false) {}
    virtual ~BSResourceStreamParser();
    virtual bool Begin();
    virtual void End();
    virtual BSResource::Stream* GetStream();

    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

template <class T>
class BSStreamParser
{
public:
    BSStreamParser(BSStreamParserData* apData) : pCurrent(0), pData(apData), uiSize(0)
    {
        buffer[0] = 0;
        BSResource::Stream* pstream = pData->GetStream();
        if (pstream) {
            BSResource::Info info;
            pstream->DoGetInfo(info);
            uiSize = info.fileSize;
        }
    }
    ~BSStreamParser()
    {
        if (pData)
            delete pData;
    }

    bool BeginParse()
    {
        pCurrent = buffer;
        return pData->Begin();
    }
    void EndParse()
    {
        pData->End();
        pCurrent = 0;
    }
    bool BufferStream();
    bool GetToken(BSStringT<T, -1, DynamicMemoryManagementPol>& arToken, const T* apDelimiters);

    T buffer[256];
    T* pCurrent;
    BSStreamParserData* pData;
    uint64_t uiSize;
};

namespace Scaleform
{
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        long refCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C& robj) : pObject(&robj) {}
        Ptr(C* pobj)
        {
            if (pobj)
                pobj->AddRef();
            pObject = pobj;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    namespace GFx
    {
        class State : public RefCountVImpl
        {
        };

        class Resource
        {
        public:
            virtual ~Resource();
            void AddRef();
            void Release();
        };

        class MovieDef : public Resource
        {
        };

        class FontLib : public State
        {
        public:
            void AddFontsFrom(MovieDef* md, bool pin);
        };

        class FontMap : public State
        {
        public:
            enum MapFontFlags
            {
                MFF_Normal = 0,
                MFF_Italic = 1,
                MFF_Bold = 2,
                MFF_BoldItalic = 3,
                MFF_Original = 0x10
            };
            bool MapFont(const char* pfontName, const char* pnewFontName, MapFontFlags mff, float scaleFactor = 1.0f);
        };

        class Loader
        {
        public:
            virtual ~Loader();
            virtual void Unk08();
            virtual void Unk10();
            virtual State* GetStateAddRef(int state) const;

            Ptr<FontLib> GetFontLib() const { return *(FontLib*)GetStateAddRef(0x14); }
            Ptr<FontMap> GetFontMap() const { return *(FontMap*)GetStateAddRef(0x17); }

            MovieDef* CreateMovie(const char* pfilename, unsigned loadConstants, uint64_t memoryArena);
        };
    }
}

// BSStringT members and the tokenizer: header templates, so their bodies are part of this unit.
// Q14: the match needs them visible (token pointers stay in registers across calls). They are not matched
// functions themselves.
template <class T, int N, class Pol>
uint64_t BSStringT<T, N, Pol>::QLength() const
{
    if (!pString)
        return 0;
    return sLen != 0xFFFF ? sLen : strlen(pString);
}

template <class T, int N, class Pol>
bool BSStringT<T, N, Pol>::Set(const T* apString, uint64_t auiLength)
{
    uint64_t uiLength = apString ? strlen(apString) : 0;
    uint64_t uiSize = auiLength > uiLength + 1 ? auiLength : uiLength + 1;
    if (uiSize > sMaxLen) {
        if (pString)
            MemoryManager::Instance().Deallocate(pString, false);
        sMaxLen = static_cast<uint16_t>(uiSize);
        pString = static_cast<T*>(MemoryManager::Instance().Allocate(sMaxLen, 0, false));
    }
    sLen = static_cast<uint16_t>(uiLength);
    if (pString)
        memcpy(pString, apString ? apString : "", uiLength + 1);
    return pString != 0;
}

template <class T, int N, class Pol>
BSStringT<T, N, Pol>& BSStringT<T, N, Pol>::operator+=(const T* apString)
{
    uint64_t uiOld = QLength();
    uint64_t uiLength = uiOld + (apString ? strlen(apString) : 0);
    T* pnew = static_cast<T*>(MemoryManager::Instance().Allocate(uiLength + 1, 0, false));
    memcpy(pnew, pString ? pString : "", uiOld);
    memcpy(pnew + uiOld, apString ? apString : "", uiLength - uiOld + 1);
    if (pString)
        MemoryManager::Instance().Deallocate(pString, false);
    pString = pnew;
    sLen = static_cast<uint16_t>(uiLength);
    sMaxLen = static_cast<uint16_t>(uiLength + 1);
    return *this;
}

// Skips leading delimiters, then returns the text up to the next delimiter, refilling the buffer as needed.
template <class T>
bool BSStreamParser<T>::GetToken(BSStringT<T, -1, DynamicMemoryManagementPol>& arToken, const T* apDelimiters)
{
    static __declspec(thread) uint32_t uiDelimiters[8];

    bool bfound = false;
    if (pCurrent) {
        for (const T* pc = apDelimiters; pc && *pc; ++pc)
            uiDelimiters[(*pc >> 5) & 7] |= 1 << (*pc & 31);

        while (*pCurrent || BufferStream()) {
            while (!bfound && *pCurrent && (uiDelimiters[(*pCurrent >> 5) & 7] & (1 << (*pCurrent & 31))))
                ++pCurrent;
            if (*pCurrent) {
                T* pstart = pCurrent;
                while (*pCurrent && !(uiDelimiters[(*pCurrent >> 5) & 7] & (1 << (*pCurrent & 31))))
                    ++pCurrent;
                if (*pCurrent) {
                    *pCurrent = 0;
                    ++pCurrent;
                    if (!bfound)
                        arToken.Set(pstart, 0);
                    else
                        arToken += pstart;
                    bfound = true;
                    break;
                }
                if (!bfound)
                    arToken.Set(pstart, 0);
                else
                    arToken += pstart;
                bfound = arToken.QLength() != 0;
            }
        }

        for (const T* pc = apDelimiters; pc && *pc; ++pc)
            uiDelimiters[(*pc >> 5) & 7] &= ~(1 << (*pc & 31));
    }
    return bfound;
}

extern const char* sFontConfigFile_uValue_str;

class BSScaleformImageLoader;
class BSScaleformManager
{
public:
    uint64_t unk00[2];
    Scaleform::GFx::Loader* pLoader;
    BSScaleformRenderer* pRenderer;
    void* spTextManager;
    BSScaleformImageLoader* spImageLoader;
    BSString ValidNameChars;

protected:
    void SetupTextManager(Scaleform::GFx::MovieDef* apMovieDef);
    void ParseFontConfig();
};

void BSScaleformManager::ParseFontConfig()
{
    BSStreamParser<char> parser(new BSResourceStreamParser(sFontConfigFile_uValue_str));
    if (parser.BeginParse()) {
        BSString token;
        Scaleform::Ptr<Scaleform::GFx::FontLib> spfontLib = pLoader->GetFontLib();
        Scaleform::Ptr<Scaleform::GFx::FontMap> spfontMap = pLoader->GetFontMap();
        while (parser.GetToken(token, " \n\r")) {
            if (*token == '[')
                break;
            if (!_stricmp("fontlib", token)) {
                parser.GetToken(token, "\"");
                const char* pname = token.pString ? token.pString : "";  // Q14: spelled out; the conversion operator drops the empty-string load
                if (pname && *pname) {
                    Scaleform::GFx::MovieDef* pmovieDef = pLoader->CreateMovie(pname, 0x82, 0);
                    if (pmovieDef) {
                        Scaleform::Ptr<Scaleform::GFx::MovieDef> spmovieDef = pmovieDef;
                        pmovieDef->Release();
                        spfontLib->AddFontsFrom(spmovieDef, true);
                        SetupTextManager(spmovieDef);
                    }
                }
            } else if (!_stricmp("map", token)) {
                BSString fontSymbol;
                BSString fontName;
                if (parser.GetToken(fontSymbol, "\"") && parser.GetToken(token, "\"") && parser.GetToken(fontName, "\"") && parser.GetToken(token, " \n\r")) {
                    // Q14: one MapFont call per style; a shared flags variable gives different code
                    if (!_stricmp("Normal", token))
                        spfontMap->MapFont(fontSymbol, fontName, Scaleform::GFx::FontMap::MFF_Normal);
                    else if (!_stricmp("Bold", token))
                        spfontMap->MapFont(fontSymbol, fontName, Scaleform::GFx::FontMap::MFF_Bold);
                    else if (!_stricmp("Italic", token))
                        spfontMap->MapFont(fontSymbol, fontName, Scaleform::GFx::FontMap::MFF_Italic);
                    else if (!_stricmp("BoldItalic", token))
                        spfontMap->MapFont(fontSymbol, fontName, Scaleform::GFx::FontMap::MFF_BoldItalic);
                    else
                        spfontMap->MapFont(fontSymbol, fontName, Scaleform::GFx::FontMap::MFF_Original);
                }
            } else if (!_stricmp("validNameChars", token)) {
                parser.GetToken(ValidNameChars, "\n\r");
            }
        }
    }
    parser.EndParse();
}
}   // namespace ns_BSScaleformManager_ParseFontConfig

// @f4 0x142111960  bsmenu/BSScaleformManager.cpp:568
namespace ns_BSScaleformManager_SetupTextManager {
namespace Scaleform {
class MemoryHeap
{
    struct AllocInfo;
    struct VirtualMethods
    {
        void* precedingAlloc[10];
        void* (*Alloc)(MemoryHeap*, size_t, const AllocInfo*);
        void* precedingFree;
        void (*Free)(MemoryHeap*, void*);
    };

    const VirtualMethods* methods;

public:
    void* Alloc(size_t size) { return methods->Alloc(this, size, nullptr); }
    void Free(void* memory) { methods->Free(this, memory); }
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String
{
    struct DataDesc
    {
        size_t Size;
        volatile long RefCount;
    };
    uintptr_t HeapTypeBits;

public:
    void operator=(const char* text);
    ~String()
    {
        DataDesc* data = reinterpret_cast<DataDesc*>(HeapTypeBits & ~uintptr_t(3));
        if (_InterlockedDecrement(&data->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(data);
    }
};

class RefCountNTSImpl
{
public:
    void Release() const;
};

template <class T> class Ptr
{
public:
    T* operator->() const { return pObject; }
    T* GetPtr() const { return pObject; }
    void Pick(T* object)
    {
        if (pObject)
            pObject->Release();
        pObject = object;
    }

private:
    T* pObject;
};

namespace GFx {
class MovieDef;

class DrawTextManager : public RefCountNTSImpl
{
public:
    enum Align { Align_Left };
    enum VAlign { VAlign_Top };
    enum FontStyleType { Normal };

    struct TextParams
    {
        TextParams();
        unsigned TextColor;
        Align HAlignment;
        VAlign VAlignment;
        FontStyleType FontStyle;
        float FontSize;
        String FontName;
        bool Underline;
        bool Multiline;
        bool WordWrap;
    };

    explicit DrawTextManager(MovieDef* movieDef);
    void SetDefaultTextParams(const TextParams& params);

private:
    unsigned char ManagerState[0x28];
};
}
}

extern "C" const float fDebugFontSize_uValue_str;
extern "C" const char* sDebugTextFont_uValue_str;
enum MEM_CONTEXT { kScaleformTextContext = 0x42 };
extern "C" __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }
    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class BSScaleformManager
{
protected:
    void SetupTextManager(Scaleform::GFx::MovieDef* movieDef);

private:
    unsigned char ManagerState[0x20];
    Scaleform::Ptr<Scaleform::GFx::DrawTextManager> pTextManager;
};

// src: PC_PDB_2019 0x142111960
void BSScaleformManager::SetupTextManager(Scaleform::GFx::MovieDef* apFontLib)
{
    using Scaleform::GFx::DrawTextManager;
    const AutoMemContext context(kScaleformTextContext);
    if (!pTextManager.GetPtr())
    {
        void* storage = Scaleform::Scaleform_Memory_pGlobalHeap->Alloc(sizeof(DrawTextManager));
        pTextManager.Pick(storage ? new (storage) DrawTextManager(apFontLib) : nullptr);

        DrawTextManager::TextParams textParams;
        textParams.FontName = sDebugTextFont_uValue_str;
        textParams.TextColor |= 0x00ffffff;
        textParams.FontSize = fDebugFontSize_uValue_str;
        textParams.FontStyle = DrawTextManager::Normal;
        textParams.HAlignment = DrawTextManager::Align_Left;
        textParams.Multiline = false;
        pTextManager->SetDefaultTextParams(textParams);
    }
}
}   // namespace ns_BSScaleformManager_SetupTextManager

// @f4 0x142111c40  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFixedStringWCS {
// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019
class BSFixedStringWCS {
public:
    // src: PC_PDB_2019 0x141b42c00
    ~BSFixedStringWCS();

    const char* data;
};

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t ChunkSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

private:
    template <class Functor>
    void KillTable(Functor& functor, bool freeEntries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    entry_type* sentinel;
    typename Traits::allocator_type allocator;
    entry_type* entries;
};

// Hands every used entry to the functor, destroys it and optionally frees the entry block.
// src: PC_PDB_2019 0x142111c40
template <class Traits>
template <class Functor>
void BSTScatterTableBase<Traits>::KillTable(Functor& aFunctor, bool abFreeMemory)
{
    if (entries) {
        entry_type* entry = entries;
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entry->next) {
                aFunctor(entry->key, entry->value);
                entry->next = 0;
                entry->~entry_type();
            }
            ++entry;
        }
        if (abFreeMemory) {
            allocator.Deallocate(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
}

typedef BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage> TableEntry;
typedef BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

template void BSTScatterTableBase<TableTraits>::KillTable(
    void (&functor)(BSFixedStringWCS const&, BSFixedStringWCS const&), bool freeEntries);
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedStringWCS

// @f4 0x142b15540  bsmenu/BSScaleformManager.cpp:51
namespace ns_init_bFileUncacheOnMenuOpen {
// src: PC_PDB_2019 0x142b15540: bFileUncacheOnMenuOpen. One definition, two functions: its dynamic initializer 0x142b15540 and its atexit
// destructor 0x142c01220.
SettingT<INISettingCollection> bFileUncacheOnMenuOpen("bFileUncacheOnMenuOpen:Interface", false);
}   // namespace ns_init_bFileUncacheOnMenuOpen

// @f4 0x142b158b0  bsmenu/BSScaleformManager.cpp:43
namespace ns_init_sDebugTextFont {
// src: PC_PDB_2019 0x142b158b0: sDebugTextFont. One definition, two functions: its dynamic initializer 0x142b158b0 and its atexit
// destructor 0x142c01420.
SettingT<INISettingCollection> sDebugTextFont("sDebugTextFont:Fonts", "$ConsoleFont");
}   // namespace ns_init_sDebugTextFont

// @f4 0x142b15910  bsmenu/BSScaleformManager.cpp:41
namespace ns_init_sFontConfigFile {
// src: PC_PDB_2019 0x142b15910: sFontConfigFile. One definition, two functions: its dynamic initializer 0x142b15910 and its atexit
// destructor 0x142c01460.
SettingT<INISettingCollection> sFontConfigFile("sFontConfigFile:Fonts", "Interface\\FontConfig.txt");
}   // namespace ns_init_sFontConfigFile

// @f4 0x142c01220
// src: PC_PDB_2019 0x142b15540: bFileUncacheOnMenuOpen. One definition, two functions: its dynamic initializer 0x142b15540 and its atexit
// destructor 0x142c01220.
SettingT<INISettingCollection> bFileUncacheOnMenuOpen("bFileUncacheOnMenuOpen:Interface", false);

// @f4 0x142c01260
// src: PC_PDB_2019 0x142b155a0: fDebugFontSize. One definition, two functions: its dynamic initializer 0x142b155a0 and its atexit
// destructor 0x142c01260.
SettingT<INISettingCollection> fDebugFontSize("fDebugFontSize:Interface", 13.0f);

// @f4 0x142c01420
namespace ns_atexit_sDebugTextFont {
// src: PC_PDB_2019 0x142b158b0: sDebugTextFont. One definition, two functions: its dynamic initializer 0x142b158b0 and its atexit
// destructor 0x142c01420.
SettingT<INISettingCollection> sDebugTextFont("sDebugTextFont:Fonts", "$ConsoleFont");
}   // namespace ns_atexit_sDebugTextFont

// @f4 0x142c01460
namespace ns_atexit_sFontConfigFile {
// src: PC_PDB_2019 0x142b15910: sFontConfigFile. One definition, two functions: its dynamic initializer 0x142b15910 and its atexit
// destructor 0x142c01460.
SettingT<INISettingCollection> sFontConfigFile("sFontConfigFile:Fonts", "Interface\\FontConfig.txt");
}   // namespace ns_atexit_sFontConfigFile
