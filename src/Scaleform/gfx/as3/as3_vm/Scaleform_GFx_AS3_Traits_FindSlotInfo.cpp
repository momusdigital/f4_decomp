#include "f4_common.h"

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned long UInt32;
    typedef long SInt32;

    class StringDataPtr
    {
    public:
        const char* pStr;
        UPInt Size;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class VM;

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            namespace Abc
            {
                enum NamespaceKind
                {
                    NS_Public = 0
                };

                class NamespaceInfo
                {
                public:
                    NamespaceKind GetKind() const { return Kind; }
                    const StringDataPtr& GetNameURI() const { return NameURI; }

                    NamespaceKind Kind;
                    StringDataPtr NameURI;
                };

                template <class T>
                struct ConstArray
                {
                    const T& operator[](UPInt i) const { return Data[i]; }

                    T* Data;
                    UPInt Size;
                    UPInt Capacity;
                };

                class ConstPool
                {
                public:
                    const NamespaceInfo& GetNamespace(SPInt ind) const
                    {
                        if (ind == 0)
                            return AnyNamespace;
                        return const_namespace[ind];
                    }

                    void* unk00[11];
                    ConstArray<NamespaceInfo> const_namespace;
                    void* unk70[6];
                    NamespaceInfo AnyNamespace;
                };

                class File
                {
                public:
                    const ConstPool& GetConstPool() const { return Const_Pool; }

                    void* unk00[5];
                    ConstPool Const_Pool;
                };

                class Multiname
                {
                public:
                    const NamespaceInfo& GetNamespace(const ConstPool& cp) const { return cp.GetNamespace(Ind); }
                    SInt32 GetNameInd() const { return NameIndex; }

                    long Ind;
                    long NextIndex;
                    long NameIndex;
                    int Kind;
                };
            }

            class VMFile
            {
            public:
                ASString GetInternedString(UPInt ind);
            };

            // stand-in: only the ABC file pointer is reached here
            class VMAbcFile : public VMFile
            {
            public:
                const Abc::ConstPool& GetConstPool() const { return File->GetConstPool(); }

                void* unk00[19];
                Abc::File* File;
            };

            class VM
            {
            public:
                Instances::fl::Namespace& GetInternedNamespace(Abc::NamespaceKind kind, const StringDataPtr& uri) const;
            };

            class AbsoluteIndex
            {
            public:
                SPInt Get() const { return Index; }
                bool IsValid() const { return Index >= 0; }

                SPInt Index;
            };

            class SlotInfo
            {
            public:
                void* unk00[5];
            };

            class Slots
            {
            public:
                struct Entry
                {
                    void* unk00;
                    void* unk08;
                    SlotInfo Second;
                };

                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
                {
                    if ((UPInt)ind.Get() < FirstOwnSlotNum)
                        return Parent->GetSlotInfo(ind);
                    return VArray[(UInt32)ind.Get() - FirstOwnSlotNum].Second;
                }

            protected:
                AbsoluteIndex FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const;

            public:
                UPInt FirstOwnSlotNum;
                const Slots* Parent;
                Entry* VArray;
                UPInt VArraySize;
                UPInt VArrayPolicy;
                void* Set;
            };

            // GC ref-counted base of the traits (vtable, count and collector links)
            class GASRefCountBase
            {
            public:
                virtual ~GASRefCountBase();

                void* unk08[4];
            };

            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }
                const SlotInfo* FindSlotInfo(VMAbcFile& file, const Abc::Multiname& mn) const;
                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
                {
                    const AbsoluteIndex ind = FindSlotInfoIndex(name, ns);
                    if (ind.IsValid())
                        return &GetSlotInfo(ind);
                    return NULL;
                }

                AbsoluteIndex FirstOwnSlotInd;
                unsigned __int64 FixedValueSlotNumber;
                unsigned MemSize;
                __int64 Flags;
                int TraitsType;
                VM* pVM;
            };

            // src: PC_PDB_2019 0x14209c440
            const SlotInfo* Traits::FindSlotInfo(VMAbcFile& file, const Abc::Multiname& mn) const
            {
                const Abc::NamespaceInfo& ns_info = mn.GetNamespace(file.GetConstPool());
                const Instances::fl::Namespace& ns = GetVM().GetInternedNamespace(ns_info.GetKind(), ns_info.GetNameURI());
                return FindSlotInfo(file.GetInternedString(mn.GetNameInd()), ns);
            }
        }
    }
}
