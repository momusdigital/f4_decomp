#include "f4_common.h"
#include <intrin.h>

// src: PC_PDB_2019 0x14205fb80 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, union, member, method and enumerator names, layouts, virtual slots, template
// arguments)
namespace Scaleform
{
    class MemoryHeap
    {
    public:
        // src: PDB 1.10.155 (Free, slot 12); the slots before it are named by their vtable offsets
        virtual ~MemoryHeap();
        virtual void unknown008();
        virtual void unknown010();
        virtual void unknown018();
        virtual void unknown020();
        virtual void unknown028();
        virtual void unknown030();
        virtual void unknown038();
        virtual void unknown040();
        virtual void unknown048();
        virtual void unknown050();
        virtual void unknown058();
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    class StringBuffer;

    // src: PDB 1.10.155 (members, the nested DataDesc with its members, GetSize and Release, constructor, destructor,
    // GetData, ToCStr, GetSize): the descriptor's address with two flag bits below it, and the size's top bit a flag
    class String
    {
    public:
        struct DataDesc
        {
            unsigned __int64 GetSize() const { return Size & 0x7fffffffffffffffull; }

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Memory::Free(this);
            }

            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];
        };

        String();
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(unsigned __int64)3); }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetSize() const { return GetData()->GetSize(); }

    private:
        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (members, the nested Sink with its DataType, SinkDataType and StrDataType, constructor,
    // destructor in slot 0, Parse, FormatD1, FinishFormatD, GetStrSize); the ranges this function does not touch are
    // gaps
    class MsgFormat
    {
    public:
        class Sink
        {
        public:
            enum DataType
            {
                tStr = 0
            };

            struct StrDataType
            {
                const char* pStr;
                unsigned __int64 Size;
            };

            union SinkDataType
            {
                SinkDataType(String& target) : pStr(&target) {}

                String* pStr;
                StringBuffer* pStrBuffer;
                StrDataType DataPtr;
            };

            Sink(String& target) : Type(tStr), SinkData(target) {}

        private:
            DataType Type;
            SinkDataType SinkData;
        };

        MsgFormat(const Sink& output);
        virtual ~MsgFormat();

        void Parse(const char* pattern);
        template <typename Argument>
        void FormatD1(const Argument& value);
        void FinishFormatD();

        unsigned __int64 GetStrSize() const { return StrSize; }

    private:
        uint8_t unknown008[0x8];
        unsigned __int64 StrSize;
        uint8_t unknown018[0x3e0];
    };

    // src: PDB 1.10.155 (Format<int> and its parameters): one value formatted into the sink's string
    template <typename First>
    inline unsigned __int64 Format(const MsgFormat::Sink& output, const char* pattern, const First& first)
    {
        MsgFormat parsed(output);

        parsed.Parse(pattern);
        parsed.FormatD1(first);
        parsed.FinishFormatD();
        return parsed.GetStrSize();
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members, AddRef, Release)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            uint8_t unknown008[0x10];
            unsigned long RefCount;
            uint8_t unknown01c[0xc];
        };

        // src: PDB 1.10.155 (member, constructors, destructor, the assignment, AssignNode)
        class ASString
        {
        public:
            explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
            ASString(const ASString& source) : pNode(source.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void operator=(const ASString& source) { AssignNode(source.pNode); }

            void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }

        private:
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (member, GetEmptyStringNode, CreateStringNode, CreateString); the range this function
        // does not touch is a gap
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

            ASStringNode* CreateStringNode(const char* text, unsigned __int64 length);

            ASString CreateString(const String& text) { return ASString(CreateStringNode(text.ToCStr(), text.GetSize())); }

        private:
            uint8_t unknown000[0x40];
            ASStringNode EmptyStringNode;
        };

        // src: PDB 1.10.155 (member, CreateString, CreateEmptyString); the builtin strings' range is a gap here
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateString(const String& text) const { return pStringManager->CreateString(text); }
            ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }

        private:
            uint8_t unknown000[0x208];
            ASStringManager* pStringManager;
        };

        namespace AS3
        {
            enum BuiltinType
            {
            };

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (member, GetStringManager, ErrorID, the nested Error with its members and constructor);
            // the range this function does not touch is a gap
            class VM
            {
            public:
                enum ErrorID
                {
                    eNotImplementedError = 1001
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                private:
                    ErrorID ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }

            private:
                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
            };

            // An error of the given number, its message the number alone ("Error #<n>").
            VM::Error::Error(VM::ErrorID id, VM& vm) : ID(id), Message(vm.GetStringManager().CreateEmptyString())
            {
                String fullMsg;
                const int ind = (int)id;

                Format(fullMsg, "Error #{0}", ind);

                Message = vm.GetStringManager().CreateString(fullMsg);
            }
        }
    }
}
