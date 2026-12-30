// Functions of Havok/behavior/utilities/utils/hkbScriptAssetLoader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkStringMapOperations.h"

// @f4 0x141a5db40  Havok/behavior/utilities/utils/hkbScriptAssetLoader.cpp:17
namespace ns_hkbScriptAssetLoader_ScriptEntry_ctor {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

namespace hkbScriptAssetLoader
{

struct ScriptEntry
{
    ScriptEntry(const hkStringPtr& filePath, int contentBufferSize);

    bool m_precompiled;
    hkArray<char, hkContainerHeapAllocator> m_content;
    hkStringPtr m_filePath;
};

// src: PC_PDB_2019 0x141a5db40
ScriptEntry::ScriptEntry(const hkStringPtr& filePath, int contentBufferSize)
{
    m_precompiled = false;
    m_filePath = filePath;
    m_content._setSize(hkContainerHeapAllocator_s_alloc, contentBufferSize);
}

}
}   // namespace ns_hkbScriptAssetLoader_ScriptEntry_ctor

// @f4 0x141a5dbe0  Havok/behavior/utilities/utils/hkbScriptAssetLoader.cpp:34
namespace ns_hkbScriptAssetLoader_loadScript {
class Dummy;

extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;
extern int hkError_messageWarning(int id, const char* description, const char* file, int line) throw();
extern void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(void* self, Dummy* it, hkUlong val) throw();
extern void* hkLoadUtil_ctor_char(void* self, const char* fname) throw();
extern void hkLoadUtil_dtor(void* self) throw();
extern bool hkLoadUtil_toArray_hkContainerTempAllocator(void* self, void* out) throw();
extern void hkErrStream_ctor(void* self, void* buf, int size) throw();
extern void hkErrStream_dtor(void* self) throw();
extern void* hkOstream_operator_shl_char_2(void* self, const char* s) throw();

struct ScriptTempAllocator
{
    hkMemoryAllocator& get(const void*) const { return hkContainerTempAllocator_s_alloc; }
};

template <class Ops, class A>
class hkCachedHashMap
{
public:
    hkUlong getWithDefault(hkUlong key, hkUlong def) const throw();
    Dummy* findKey(hkUlong key) const throw();
    hkBool isValid(Dummy* it) const throw();
    hkUlong getKey(Dummy* it) const throw();
    void insert(hkUlong key, hkUlong val) throw();

    hkUlong m_mapState[3];
};

class ErrOut
{
public:
    __forceinline ErrOut(void* stream) throw() : m_stream(stream) {}
    __forceinline ErrOut operator<<(const char* s) throw() { return ErrOut(hkOstream_operator_shl_char_2(m_stream, s)); }
    void* m_stream;
};

class ErrBuf
{
public:
    __forceinline ErrBuf(void* buf, int size) throw() { hkErrStream_ctor(this, buf, size); }
    __forceinline ~ErrBuf() throw() { hkErrStream_dtor(this); }
    __forceinline ErrOut operator<<(const char* s) throw() { return ErrOut(hkOstream_operator_shl_char_2(this, s)); }
    char m_data[0x20];
};

class hkbScriptAssetLoader;

class hkbScriptAssetLoader;

class hkbScriptAssetLoader : public hkReferencedObject
{
public:
    struct ScriptEntry
    {
        ScriptEntry(const hkStringPtr& filePath, int contentBufferSize) throw();
        __forceinline void* operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(ScriptEntry)); }
        __forceinline void operator delete(void* p, hk_size_t nbytes) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(ScriptEntry)); }

        bool m_precompiled;
        hkArray<char> m_content;
        hkStringPtr m_filePath;
    };

    virtual ~hkbScriptAssetLoader();
    virtual void loadScript(const char* fullPath, bool forceLoad = false);
    virtual void clearEntries();

    bool m_precompileScripts;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_scriptEntries;
};


// src: PC_PDB_2019 0x141a5dbe0
void hkbScriptAssetLoader::loadScript(const char* filePath, bool forceLoad)
{
    ScriptEntry* entry = reinterpret_cast<ScriptEntry*>(m_scriptEntries.getWithDefault(reinterpret_cast<hkUlong>(filePath), 0));
    if (entry && !forceLoad)
    {
        return;
    }

    hkArray<char, ScriptTempAllocator> pFile;
    bool failed;
    {
        char loadUtil[0x20];
        failed = !hkLoadUtil_toArray_hkContainerTempAllocator(hkLoadUtil_ctor_char(loadUtil, filePath), &pFile);
        hkLoadUtil_dtor(loadUtil);
    }
    if (failed)
    {
        char assertBuf[512];
        ErrBuf ostr(assertBuf, sizeof(assertBuf));
        ostr << "Could not load script file: " << filePath << " Skipped.";
        hkError_messageWarning(0x49084017, assertBuf, "Utils\\hkbScriptAssetLoader.cpp", 46);
    }
    else
    {
        if (!entry)
        {
            entry = new ScriptEntry(filePath, 0);
            Dummy* it = m_scriptEntries.findKey(reinterpret_cast<hkUlong>(filePath));
            hkBool valid = m_scriptEntries.isValid(it);
            if (!valid)
            {
                m_scriptEntries.insert(reinterpret_cast<hkUlong>(hkString::strDup(filePath, hkContainerHeapAllocator::s_alloc)), reinterpret_cast<hkUlong>(entry));
            }
            else
            {
                m_scriptEntries.getKey(it);
                hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(&m_scriptEntries, it, reinterpret_cast<hkUlong>(entry));
            }
        }
        else
        {
            entry->m_content.clearAndDeallocate();
        }
        entry->m_content._append(hkContainerHeapAllocator::s_alloc, pFile.begin(), pFile.getSize());
    }
}
}   // namespace ns_hkbScriptAssetLoader_loadScript
