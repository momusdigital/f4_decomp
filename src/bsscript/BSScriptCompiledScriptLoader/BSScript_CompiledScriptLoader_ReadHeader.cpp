#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include "BSScript_ErrorLogger.h"
#include "BSScript_ICachedErrorMessage.h"

class BSFixedStringCS
{
public:
    BSFixedStringCS();
    ~BSFixedStringCS();
    BSFixedStringCS& operator<<(const char* apString);
    BSFixedStringCS& operator=(const BSFixedStringCS& arString);
    static const BSFixedStringCS& QEmptyString();

    BSStringPool::Entry* pData;
};

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kOK = 0
    };
}

class BSStorage : public BSIntrusiveRefCounted
{
public:
    typedef BSStorageDefs::ErrorCode ErrorCode;

    virtual ~BSStorage();
    virtual uint64_t GetSize() const = 0;
    virtual uint64_t GetPosition() const = 0;
    virtual ErrorCode Seek(int64_t aiOffset, int aeFrom) const = 0;
    virtual ErrorCode Read(uint64_t auiNumBytes, unsigned char* const apBytes) const = 0;

    template<class T>
    ErrorCode ReadValue(T& arValue) const
    {
        union
        {
            T value;
            unsigned char buffer[sizeof(T)];
        } data;
        ErrorCode error = Read(sizeof(T), data.buffer);
        if (!error)
            arValue = data.value;
        return error;
    }

    ErrorCode ReadString(BSFixedString& arString, bool ab16Bit) const;

    __forceinline ErrorCode SkipString(BSFixedString& arDest) const
    {
        BSFixedStringCS string;
        unsigned short size = 0;
        ErrorCode error = ReadValue(size);
        unsigned int length = size;
        if (!error) {
            if (length) {
                MemoryManager::AutoScrapBuffer buffer(length + 1, 8);
                char* text = static_cast<char*>(buffer.pPtr);
                error = Read(length, reinterpret_cast<unsigned char*>(text));
                text[length] = '\0';
                string << text;
            } else {
                string = BSFixedStringCS::QEmptyString();
            }
        }
        arDest = BSFixedString(string);
        return error;
    }
};

extern "C" const BSFixedString sUnknownFilenameC; // sUnknownFilenameC
extern "C" const BSFixedString sUnknownUsernameC; // sUnknownUsernameC
extern "C" const BSFixedString sUnknownComputerNameC; // sUnknownComputerNameC

namespace BSScript
{
    class IStore : public BSStorage
    {
    public:
        virtual ErrorCode Write(uint64_t auiNumBytes, const unsigned char* apBytes) = 0;
        virtual bool Open(const char* apName) = 0;
        virtual void Close() = 0;
        virtual const BSFixedString& GetName() const = 0;
    };

    namespace UnlinkedTypes
    {
        struct Object
        {
            BSFixedString sSourceFilename;
            int64_t CompilationTime;
            BSFixedString sUsername;
            BSFixedString sComputerName;
        };
    }

    extern "C" void BSScript_ErrorLogger_PostCachedError_char_(ErrorLogger* apLogger,
        const ICachedErrorMessage& arMessage, const char* apFilename, ErrorLogger::Severity aeSeverity);
    extern "C" void BSScript_ErrorLogger_PostError_char_40_(ErrorLogger* apLogger,
        const char (&arMessage)[40], const char* apFilename, ErrorLogger::Severity aeSeverity);
    extern "C" void BSScript_ErrorLogger_PostError_char_35_(ErrorLogger* apLogger,
        const char (&arMessage)[35], const char* apFilename, ErrorLogger::Severity aeSeverity);

    namespace Internal
    {
        struct DiagnosticTable;
        extern "C" const DiagnosticTable BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_vftable;
        extern "C" const DiagnosticTable BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_vftable;
        extern "C" const DiagnosticTable BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_vftable;

        // CachedErrorMessageImpl specialized for header version and game-ID lambda diagnostics.
        template<class Context>
        class __declspec(novtable) CachedHeaderError : public ICachedErrorMessage
        {
        public:
            CachedHeaderError(const DiagnosticTable& arTable, const Context& arContext)
                : message(Bind(arTable, arContext)) {}
            virtual void GetErrorMsg(BSFixedString& arMessage) const;

        private:
            const Context* Bind(const DiagnosticTable& arTable, const Context& arContext)
            {
                const DiagnosticTable* dispatch = &arTable;
                memcpy(this, &dispatch, sizeof(dispatch));
                return &arContext;
            }

            const Context* message;
            BSFixedString sCachedValue;
        };

        struct ReadableStringTable
        {
            void* pLock;
            void* pEntries;
            void* pFormat;
        };
    }

    class ILoader
    {
    public:
        virtual ~ILoader();
    };

    class CompiledScriptLoader : public ILoader
    {
    protected:
        bool ReadHeader(UnlinkedTypes::Object& arUnlinkedClass);

        static __forceinline void PostHeaderError(ErrorLogger& arLogger, const char* apMessage, const char* apFilename)
        {
            Internal::CachedErrorMessageImpl<const char*> cached(apMessage);
            BSScript_ErrorLogger_PostCachedError_char_(&arLogger, cached, apFilename, ErrorLogger::ERR_FATAL);
        }

        template<class T>
        static __forceinline void PostVersionError(ErrorLogger& arLogger, const Internal::DiagnosticTable& arTable,
            T* apContext, const char* apFilename)
        {
            Internal::CachedHeaderError<T*> cached(arTable, apContext);
            BSScript_ErrorLogger_PostCachedError_char_(&arLogger, cached, apFilename, ErrorLogger::ERR_FATAL);
        }

        ErrorLogger& rErrorHandler;
        IStore* pScriptStore;
        Internal::ReadableStringTable StringTable;
        unsigned char ucFileMajorVersion;
        unsigned char ucFileMinorVersion;
        unsigned char ucLoadFlags;
    };

    // src: PC_PDB_2019 0x14271dde0
    bool CompiledScriptLoader::ReadHeader(UnlinkedTypes::Object& arUnlinkedClass)
    {
        bool success = true;
        unsigned int magic;
        if (pScriptStore->ReadValue(magic)) {
            PostHeaderError(rErrorHandler, "Error reading script header from store.", pScriptStore->GetName().QString());
            success = false;
        }
        if (success) {
            if (magic != 0xFA57C0DE) {
                PostHeaderError(rErrorHandler, "Magic number doesn't match, file is not a compiled script.",
                    pScriptStore->GetName().QString());
                success = false;
            }
            if (success) {
                BSStorage::ErrorCode error = pScriptStore->ReadValue(ucFileMajorVersion);
                if (!error)
                    error = pScriptStore->ReadValue(ucFileMinorVersion);
                if (error) {
                    PostHeaderError(rErrorHandler, "Error reading script header from store.", pScriptStore->GetName().QString());
                    success = false;
                }
                if (success) {
                    if (ucFileMajorVersion > 3 || (ucFileMajorVersion == 3 && ucFileMinorVersion > 9)) {
                        PostVersionError(rErrorHandler, Internal::BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_vftable, this, pScriptStore->GetName().QString());
                        success = false;
                    }
                }
            }
        }

        if (ucFileMajorVersion < 3) {
            PostVersionError(rErrorHandler, Internal::BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_vftable, this, pScriptStore->GetName().QString());
            success = false;
        }

        unsigned short usfileGameID = 0;
        if (success) {
            if (pScriptStore->ReadValue(usfileGameID)) {
                PostHeaderError(rErrorHandler, "Error reading script header from store.", pScriptStore->GetName().QString());
                success = false;
            } else if (usfileGameID != 2) {
                const BSFixedString& name = pScriptStore->GetName();
                PostVersionError(rErrorHandler, Internal::BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_vftable, &usfileGameID, name.QString());
                success = false;
            } else if (pScriptStore->ReadValue(arUnlinkedClass.CompilationTime)) {
                PostHeaderError(rErrorHandler, "Error reading script header from store.", pScriptStore->GetName().QString());
                success = false;
            }
        }

        arUnlinkedClass.sSourceFilename = sUnknownFilenameC;
        arUnlinkedClass.sUsername = sUnknownUsernameC;
        arUnlinkedClass.sComputerName = sUnknownComputerNameC;
        if (success) {
            if (ucLoadFlags & 1) {
                if (pScriptStore->ReadString(arUnlinkedClass.sSourceFilename, true)) {
                    BSScript_ErrorLogger_PostError_char_40_(&rErrorHandler, "Error reading script header from store.",
                        pScriptStore->GetName().QString(), ErrorLogger::ERR_FATAL);
                    return false;
                }
                if (pScriptStore->ReadString(arUnlinkedClass.sUsername, true)) {
                    BSScript_ErrorLogger_PostError_char_40_(&rErrorHandler, "Error reading script header from store.",
                        pScriptStore->GetName().QString(), ErrorLogger::ERR_FATAL);
                    return false;
                }
                if (pScriptStore->ReadString(arUnlinkedClass.sComputerName, true)) {
                    BSScript_ErrorLogger_PostError_char_40_(&rErrorHandler, "Error reading script header from store.",
                        pScriptStore->GetName().QString(), ErrorLogger::ERR_FATAL);
                    return false;
                }
            } else {
                BSFixedString sdummy;
                success = !pScriptStore->SkipString(sdummy) &&
                          !pScriptStore->SkipString(sdummy) &&
                          !pScriptStore->SkipString(sdummy);
                if (!success) {
                    BSScript_ErrorLogger_PostError_char_35_(&rErrorHandler, "Error skipping header information.",
                        pScriptStore->GetName().QString(), ErrorLogger::ERR_FATAL);
                }
            }
        }
        return success;
    }
}
