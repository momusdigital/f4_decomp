#include "f4_common.h"

// Scaleform::String::InitStruct vftable
extern const void* const Scaleform_String_InitStruct_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MsgFormat;

    class StringDataPtr
    {
    public:
        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }

        const char* pStr;
        UPInt Size;
    };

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
        LongFormatter(long val);

        virtual void Convert();
        UPInt Scaleform_LongFormatter_GetSize() const;

        void SetBase(unsigned base) { Base = base; }
        void SetBigLetters(bool v) { BigLetters = v; }
        // returns the formatted text; the out-of-line helper has no symbol-map name
        StringDataPtr GetResult() const;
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

            struct ThunkInfo;

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eInvalidRadixError = 1003,
                    eInvokeOnIncompatibleObjectError = 1004
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
            };

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4
                };
                typedef double Number;

                void Assign(const ASString& v);
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNumber() const { return GetKind() == kNumber; }
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;

                unsigned Flags;
                void* Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                } value;
            };

            UPInt SF_ECMA_dtostr(char* buffer, int bufSize, double val);

            namespace NumberUtil
            {
                inline bool IsNaNOrInf(double v)
                {
                    const unsigned __int64 bits = *reinterpret_cast<const unsigned __int64*>(&v);
                    return (bits & 0x7FF0000000000000ULL) == 0x7FF0000000000000ULL;
                }
            }

            namespace InstanceTraits
            {
                namespace fl
                {
                    class Number
                    {
                    public:
                        static void AS3toString(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
                    };

                    // src: PC_PDB_2019 0x14217e380
                    void Number::AS3toString(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
                    {
                        unsigned long radix = 10;
                        if (!_this.IsNumber())
                        {
                            vm.ThrowUninitializedError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm));
                            return;
                        }
                        if (argc > 0 && !argv[0].IsUndefined())
                        {
                            if (!argv[0].Convert2UInt32(radix))
                                return;
                            if (radix < 2 || radix > 36)
                            {
                                vm.ThrowSecurityError(VM::Error(VM::eInvalidRadixError, vm));
                                return;
                            }
                        }
                        const Value::Number v = _this.AsNumber();
                        if (radix == 10 || NumberUtil::IsNaNOrInf(v))
                        {
                            char buffer[40];
                            const UPInt len = SF_ECMA_dtostr(buffer, sizeof(buffer), v);
                            result.Assign(vm.GetStringManager().CreateString(buffer, len));
                        }
                        else
                        {
                            long iv;
                            if (!_this.Convert2Int32(iv))
                                return;
                            LongFormatter f(iv);
                            f.SetBase(radix);
                            f.SetBigLetters(false);
                            static_cast<Formatter&>(f).Convert();
                            const StringDataPtr r = f.GetResult();
                            result.Assign(vm.GetStringManager().CreateString(r.ToCStr(), r.GetSize()));
                        }
                    }
                }
            }
        }
    }
}
