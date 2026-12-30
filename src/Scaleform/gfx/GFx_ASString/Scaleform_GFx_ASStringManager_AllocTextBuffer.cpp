#include "f4_common.h"

// Scaleform::GFx::ASStringManager vftable
extern const void* const Scaleform_GFx_ASStringManager_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, const void* pinfo = 0);
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    namespace Memory
    {
        inline void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    }

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        C* pObject;
    };

    class String
    {
    public:
        static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);
    };

    class StringLH
    {
    public:
        StringLH();

        void* pData;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class C, class HashF>
    class HashsetEntry
    {
    public:
        __int64 NextInChain;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        HashSetBase() : pTable(0) {}

        template <class CRef>
        void Add(void* pheapAddr, const CRef& key)
        {
            UPInt hashValue = HashF()(key);
            add(pheapAddr, key, hashValue);
        }

        template <class K>
        bool GetAlt(const K& key, C* pvalue) const
        {
            __int64 index = findIndexAlt(key);
            if (index >= 0)
            {
                if (pvalue)
                    *pvalue = E(index).Value;
                return true;
            }
            return false;
        }

    private:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        const Entry& E(UPInt index) const { return *(((const Entry*)(pTable + 1)) + index); }

        template <class K>
        __int64 findIndexAlt(const K& key) const
        {
            if (pTable == 0)
                return -1;
            UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class K>
        __declspec(noalias) __int64 findIndexCore(const K& key, UPInt hashValue) const;

        template <class CRef>
        __declspec(noalias) void add(void* pheapAddr, const CRef& key, UPInt hashValue);

        TableType* pTable;
    };

    template <class C, class HashF, class AltHashF, int SID>
    class HashSetUncachedLH : public HashSetBase<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >
    {
    public:
        template <class CRef>
        void Add(const CRef& key) { HashSetBase<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >::Add(this, key); }
    };

    namespace GFx
    {
        class ASStringManager;
        class LogState;

        struct ASStringNode
        {
            enum
            {
                Flag_HashMask = 0xFFFFFF,
                Flag_Builtin = 0x80000000,
                Flag_ConstData = 0x40000000,
                Flag_IsNull = 0x08000000
            };

            const char* pData;
            ASStringManager* pManager;
            union
            {
                ASStringNode* pLower;
                ASStringNode* pNextAlloc;
            };
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        struct ASStringKey
        {
            ASStringKey() {}
            ASStringKey(const char* pstr, UPInt hashValue, UPInt length)
                : pStr(pstr), HashValue(hashValue), Length(length)
            {
            }

            const char* pStr;
            UPInt HashValue;
            UPInt Length;
        };

        template <class C>
        class ASStringNodeHashFunc
        {
        public:
            UPInt operator()(const C& data) const { return data->HashFlags; }
            UPInt operator()(const ASStringKey& str) const { return str.HashValue; }
        };

        class ASStringManager;
    }

    // The ASStringManager vftable (Scaleform_GFx_ASStringManager_vftable, no symbol-map name) is stored by hand right after
    // the refcount base is built, where the compiler would store the real one.
    template <>
    inline RefCountBase<GFx::ASStringManager, 324>::RefCountBase()
    {
        *reinterpret_cast<const void* const**>(this) = Scaleform_GFx_ASStringManager_vftable;
    }

    namespace GFx
    {
        // The game's ASStringManager vftable (Scaleform_GFx_ASStringManager_vftable) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) ASStringManager : public RefCountBase<ASStringManager, 324>
        {
        public:
            struct StringNodePage;
            struct TextPage
            {
                enum
                {
                    BuffSize = 16,
                    TextBufferCount = 126
                };

                struct Entry
                {
                    union
                    {
                        Entry* pNextAlloc;
                        char Buff[BuffSize];
                    };
                };

                Entry Entries[TextBufferCount];
                TextPage* pNext;
                void* pMem;
            };

            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASStringNode* CreateStringNode(const char* pstr1, UPInt l1, const char* pstr2, UPInt l2);

            char* AllocTextBuffer(UPInt length)
            {
                if (length < TextPage::BuffSize)
                {
                    if (!pFreeTextBuffers)
                        AllocateTextBuffers();
                    char* pbuffer = 0;
                    if (pFreeTextBuffers)
                    {
                        pbuffer = pFreeTextBuffers->Buff;
                        pFreeTextBuffers = pFreeTextBuffers->pNextAlloc;
                    }
                    return pbuffer;
                }
                return (char*)pHeap->Alloc(length + 1);
            }

            void FreeTextBuffer(char* pbuffer, UPInt length)
            {
                if (length < TextPage::BuffSize)
                {
                    TextPage::Entry* pentry = (TextPage::Entry*)pbuffer;
                    pentry->pNextAlloc = pFreeTextBuffers;
                    pFreeTextBuffers = pentry;
                }
                else
                {
                    Memory::Free(pbuffer);
                }
            }

            ASStringNode* AllocStringNode()
            {
                if (!pFreeStringNodes)
                    AllocateStringNodes();
                ASStringNode* pnode = pFreeStringNodes;
                if (pnode)
                    pFreeStringNodes = pnode->pNextAlloc;
                return pnode;
            }

        private:
            void AllocateStringNodes();
            void AllocateTextBuffers();
            void FreeStringNode(ASStringNode* pnode);
            char* AllocTextBuffer(const char* pbuffer, UPInt length);

        public:

            HashSetUncachedLH<ASStringNode*, ASStringNodeHashFunc<ASStringNode*>, ASStringNodeHashFunc<ASStringNode*>, 324> StringSet;
            MemoryHeap* pHeap;
            ASStringNode* pFreeStringNodes;
            StringNodePage* pStringNodePages;
            TextPage::Entry* pFreeTextBuffers;
            TextPage* pTextBufferPages;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            Ptr<LogState> pLog;
            StringLH FileName;
        };

        // src: PC_PDB_2019 0x1421ab990
        char* ASStringManager::AllocTextBuffer(const char* pbuffer, UPInt length)
        {
            char* pnewBuffer = AllocTextBuffer(length);
            if (pnewBuffer)
            {
                memcpy(pnewBuffer, pbuffer, length);
                pnewBuffer[length] = 0;
            }
            return pnewBuffer;
        }
    }
}
