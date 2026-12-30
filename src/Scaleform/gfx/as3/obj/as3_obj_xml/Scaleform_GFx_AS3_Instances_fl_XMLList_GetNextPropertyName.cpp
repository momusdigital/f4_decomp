#include "f4_common.h"

// Scaleform::String::InitStruct vftable
extern const void* const Scaleform_String_InitStruct_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MsgFormat;

    class Formatter
    {
    public:
        virtual ~Formatter();
        virtual void vf08();
        virtual void vf10();
        virtual void Convert();

        MsgFormat* pParentFmt;
        bool IsConverted;
    };

    // stand-in without virtuals: the game's InitStruct vftable (Scaleform_String_InitStruct_vftable) has no symbol-map
    // name, so the dtor stores it by hand.
    class String
    {
    public:
        class InitStruct
        {
        public:
            ~InitStruct() { vfptr = Scaleform_String_InitStruct_vftable; }

            const void* const* vfptr;
        };
    };

    class NumericBase
    {
    public:
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(unsigned long val);

        virtual void Convert();
        UPInt GetSize() const;

        void SetBase(unsigned base) { Base = base; }
        const char* ToCStr() const { return ValueStr; }

        unsigned int Base : 5;
        const bool SignedValue : 1;
        bool IsLongLong : 1;
        const __int64 Value;
        char Buff[29];
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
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
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }

            void Append(const char* str, UPInt len);

            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                void* unk00[2];
                StringManager& StringManagerRef;
            };

            class Value
            {
            public:
                void Assign(const ASString& v);

                unsigned Flags;
                void* Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                } value;
            };

            class GlobalSlotIndex
            {
            public:
                explicit GlobalSlotIndex(unsigned ind) : Index(ind) {}
                unsigned Get() const { return Index; }

            private:
                unsigned Index;
            };

            class Traits
            {
            public:
                char unk00[0x80];
                VM* pVM;
            };

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the fields reached here
                    class XMLList
                    {
                    public:
                        virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;

                        VM& GetVM() const { return *pTraits->pVM; }

                        void* unk08[4];
                        Traits* pTraits;
                        void* unk30[5];
                        void* ListData;
                        UPInt ListSize;
                    };

                    // src: PC_PDB_2019 0x142193440
                    void XMLList::GetNextPropertyName(Value& name, GlobalSlotIndex ind) const
                    {
                        StringManager& sm = GetVM().GetStringManager();
                        if (ind.Get() <= (unsigned)ListSize)
                        {
                            LongFormatter f(ind.Get() - 1);
                            f.Convert();
                            const char* s = f.ToCStr();
                            name.Assign(sm.CreateString(s, f.GetSize()));
                        }
                        else
                            name.Assign(sm.GetBuiltin(2));
                    }
                }
            }
        }
    }
}
