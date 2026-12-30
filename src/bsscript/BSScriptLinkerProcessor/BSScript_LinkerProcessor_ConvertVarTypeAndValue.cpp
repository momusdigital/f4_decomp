#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScript_ErrorLogger.h"
#include "BSScript_ICachedErrorMessage.h"
#include <stdlib.h>
#include <new>

// src: PC_PDB_2019 0x14279b790 (function name, parameter and local names)

template <class T>
class BSTThreadScrapFunction;

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_cd1bdde0_vftable[];   // CachedErrorMessageImpl<lambda> table (type conversion failed)
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_a7eab265_vftable[];   // CachedErrorMessageImpl<lambda> table (unknown literal type)
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_4c8747d9_vftable[];   // CachedErrorMessageImpl<lambda> table (value type mismatch)

namespace BSScript
{
    class IComplexType;

    class TypeInfo
    {
    public:
        enum RawType : unsigned int
        {
            NONE = 0,
            OBJECT = 1,
            STRING = 2,
            INT = 3,
            FLOAT = 4,
            BOOL = 5,
            VAR = 6,
            STRUCT = 7,
            ARRAY_OBJECT = 11,
            ARRAY_STRUCT = 0x11,
            ARRAY_TYPE_MAX = 0x12
        };

        TypeInfo(RawType aeRawType)
        {
            uData.pComplexTypeInfo = 0;
            uData.eRawType = aeRawType;
        }

        RawType GetRawType() const;

        bool IsArray() const
        {
            if (uData.eRawType >= ARRAY_OBJECT && uData.eRawType <= ARRAY_STRUCT)
                return true;
            return uData.eRawType >= ARRAY_TYPE_MAX && (uData.uiRaw & 1) != 0;
        }

        union
        {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
            unsigned __int64 uiRaw;
        } uData;
    };

    class Variable
    {
    public:
        Variable() : VarType(TypeInfo::NONE), uiValue(0) {}
        Variable(const TypeInfo& aType) : VarType(aType), uiValue(0) {}
        Variable(const TypeInfo& aType, const bool& abValue) : VarType(aType), uiValue(0) { SetBool(abValue); }
        Variable(const TypeInfo& aType, const int& aiValue) : VarType(aType), uiValue(0) { SetInt(aiValue); }
        Variable(const TypeInfo& aType, const float& afValue) : VarType(aType), uiValue(0) { SetFloat(afValue); }
        explicit Variable(const BSFixedString& asValue) : VarType(TypeInfo::STRING), uiValue(0) { FromString(asValue); }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }

        static void SwapType(TypeInfo& arA, TypeInfo& arB)
        {
            TypeInfo kTemp = arA;
            arA = arB;
            arB = kTemp;
        }
        static void SwapValue(unsigned __int64& arA, unsigned __int64& arB)
        {
            unsigned __int64 uiTemp = arA;
            arA = arB;
            arB = uiTemp;
        }

        Variable& operator=(Variable&& arOther)
        {
            SwapType(arOther.VarType, VarType);
            SwapValue(arOther.uiValue, uiValue);
            return *this;
        }

        void Swap(Variable& arOther)
        {
            TypeInfo kType = VarType;
            VarType = arOther.VarType;
            arOther.VarType = kType;
            unsigned __int64 uiTemp = uiValue;
            uiValue = arOther.uiValue;
            arOther.uiValue = uiTemp;
        }

        void SetBool(bool abValue)
        {
            if (VarType.GetRawType() == TypeInfo::BOOL)
                uiValue = abValue ? 1 : 0;
        }
        void SetInt(int aiValue)
        {
            if (VarType.GetRawType() == TypeInfo::INT)
                uiValue = (unsigned int)aiValue;
        }
        void SetFloat(float afValue)
        {
            if (VarType.GetRawType() == TypeInfo::FLOAT)
                uiValue = *reinterpret_cast<unsigned int*>(&afValue);
        }
        void FromString(const BSFixedString& asValue);

        bool IsNoneObject() const
        {
            TypeInfo::RawType eType = VarType.GetRawType();
            return (VarType.IsArray() || eType == TypeInfo::OBJECT || eType == TypeInfo::VAR || eType == TypeInfo::STRUCT) && !uiValue;
        }

        TypeInfo VarType;
        unsigned __int64 uiValue;

    private:
        void Cleanup();
        void Assign(const Variable& arOther);
    };

    namespace ByteCode
    {
        class Argument
        {
        public:
            enum Type
            {
                kNone = 0,
                kIdentifier = 1,
                kString = 2,
                kInt = 3,
                kFloat = 4,
                kBool = 5
            };

            void GetStringLiteral(BSFixedString& arValue) const;
            void GetIntLiteral(int& arValue) const;   // GetIntLiteral
            void GetFloatLiteral(float& arValue) const;   // GetFloatLiteral
            void GetBoolLiteral(bool& arValue) const;

            Type kType;
            char cValBuffer[8];
        };
    }

    namespace Internal
    {
        class VirtualMachine
        {
        public:
            static __forceinline void PostCachedError(ErrorLogger& arLogger, const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity)
            {
                arLogger.PostCachedError(arMessage, aeSeverity);
            }
        };

        template <class TLambda>
        class __declspec(novtable) LambdaErrorHead : public ICachedErrorMessage
        {
        public:
            __forceinline LambdaErrorHead(const void* const* apVtable, const TLambda& arLambda)
            {
                *reinterpret_cast<const void* const**>(this) = apVtable;
                pLambda = &arLambda;
            }

            const TLambda* pLambda;
        };

        template <class TLambda>
        class __declspec(novtable) LambdaErrorMessage : public LambdaErrorHead<TLambda>
        {
        public:
            __forceinline LambdaErrorMessage(const void* const* apVtable, const TLambda& arLambda)
                : LambdaErrorHead<TLambda>(apVtable, arLambda)
            {
            }

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            BSFixedString sCachedValue;
        };

        template <class TLambda>
        static __forceinline void PostLambdaError(ErrorLogger& arLogger, const void* const* apVtable, const TLambda& arLambda, ErrorLogger::Severity aeSeverity)
        {
            LambdaErrorMessage<TLambda> kMsg(apVtable, arLambda);
            VirtualMachine::PostCachedError(arLogger, kMsg, aeSeverity);
        }
    }

    class IObjectProcessor
    {
    public:
        virtual ~IObjectProcessor();
    };

    class LinkerProcessor : public IObjectProcessor
    {
    public:
        virtual ~LinkerProcessor();

        bool ConvertVariableType(const BSFixedString& asType, TypeInfo& arType);

    protected:
        bool ConvertVarTypeAndValue(const BSFixedString& aType, const ByteCode::Argument& aValue, TypeInfo& arConvertedType,
                                    Variable& arConvertedValue, const BSTThreadScrapFunction<BSFixedString(void)>& aNameFunctor);

    private:
        void* pVM;
        ErrorLogger& rErrorHandler;
    };
}

struct NameErrorLambda
{
    NameErrorLambda(const BSTThreadScrapFunction<BSFixedString(void)>& arNameFunctor) : rNameFunctor(arNameFunctor) {}

    const BSTThreadScrapFunction<BSFixedString(void)>& rNameFunctor;
};

extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;   // noneVar
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
void atexit_BSScript_Variable_QNoneValue_noneVar();

// src: PC_PDB_2019 0x14279b790
bool BSScript::LinkerProcessor::ConvertVarTypeAndValue(const BSFixedString& aType, const ByteCode::Argument& aValue, TypeInfo& arConvertedType,
                                                       Variable& arConvertedValue, const BSTThreadScrapFunction<BSFixedString(void)>& aNameFunctor)
{
    bool bResult = true;
    if (!ConvertVariableType(aType, arConvertedType))
    {
        {
            ErrorLogger& rLogger = rErrorHandler;
            NameErrorLambda klambda(aNameFunctor);
            Internal::LambdaErrorMessage<NameErrorLambda> kMsg(BSScript_Internal_CachedErrorMessageImpl_lambda_cd1bdde0_vftable, klambda);
            Internal::VirtualMachine::PostCachedError(rLogger, kMsg, ErrorLogger::ERR_ERROR);
        }
        bResult = false;
    }

    switch (aValue.kType)
    {
    case ByteCode::Argument::kNone:
        break;
    case ByteCode::Argument::kString:
        {
            BSFixedString stringValue;
            aValue.GetStringLiteral(stringValue);
            Variable kValue((TypeInfo(TypeInfo::STRING)));
            kValue.FromString(stringValue);
            arConvertedValue = static_cast<Variable&&>(kValue);
        }
        break;
    case ByteCode::Argument::kInt:
        {
            int intValue = 0;
            aValue.GetIntLiteral(intValue);
            arConvertedValue = Variable(TypeInfo(TypeInfo::INT), intValue);
        }
        break;
    case ByteCode::Argument::kFloat:
        {
            float floatValue = 0.0f;
            aValue.GetFloatLiteral(floatValue);
            arConvertedValue = Variable(TypeInfo(TypeInfo::FLOAT), floatValue);
        }
        break;
    case ByteCode::Argument::kBool:
        {
            bool boolValue = false;
            aValue.GetBoolLiteral(boolValue);
            arConvertedValue = Variable(TypeInfo(TypeInfo::BOOL), boolValue);
        }
        break;
    default:
        {
            ErrorLogger& rLogger = rErrorHandler;
            Internal::VirtualMachine::PostCachedError(rLogger, Internal::LambdaErrorMessage<NameErrorLambda>(BSScript_Internal_CachedErrorMessageImpl_lambda_a7eab265_vftable, NameErrorLambda(aNameFunctor)), ErrorLogger::ERR_ERROR);
            bResult = false;
        }
        break;
    }

    TypeInfo::RawType eType = arConvertedValue.VarType.GetRawType();
    if (eType != TypeInfo::NONE &&
        !((arConvertedValue.VarType.IsArray() || eType == TypeInfo::OBJECT || eType == TypeInfo::VAR || eType == TypeInfo::STRUCT) && !arConvertedValue.uiValue) &&
        arConvertedType.uData.uiRaw != arConvertedValue.VarType.uData.uiRaw)
    {
        bResult = false;
        NameErrorLambda klambda(aNameFunctor);
        Internal::PostLambdaError(rErrorHandler, BSScript_Internal_CachedErrorMessageImpl_lambda_4c8747d9_vftable, klambda, ErrorLogger::ERR_ERROR);
        if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
        {
            BSScript_Variable_QNoneValue_local_static_guard |= 1;
            new (&BSScript_Variable_QNoneValue_noneVar) Variable();
            atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        arConvertedValue = BSScript_Variable_QNoneValue_noneVar;
    }
    return bResult;
}
