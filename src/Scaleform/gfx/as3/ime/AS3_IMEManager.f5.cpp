// Functions of Scaleform/gfx/as3/ime/AS3_IMEManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>

// @f4 0x14241b790  Scaleform/gfx/as3/ime/AS3_IMEManager.h:95
namespace Scaleform {
    struct AllocInfo {
        unsigned int StatId;
    };

    class MemoryHeap {
    public:
        struct HeapDesc;
        struct LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, void* sysAlloc);
        virtual void DestroyArena(size_t arena);
        virtual bool ArenaIsEmpty(size_t arena);
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
        virtual void SetLimitHandler(LimitHandler* handler);
        virtual void SetLimit(size_t newLimit);
        virtual void AddRef();
        virtual void Release();
        virtual void* Alloc(size_t size, const AllocInfo* info);
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info);
        virtual void* Realloc(void* oldPtr, size_t newSize);
        virtual void Free(void* ptr);
    };

    namespace Memory {
        extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
    }

    class Log;

    namespace GFx {
        class Movie;

        class Value {
        public:
            enum ValueType {
                VT_Undefined = 0,
                VT_Null = 1,
                VT_DisplayObject = 10,
                VTC_ManagedBit = 0x40,
                VTC_TypeMask = 0x8F
            };

            class ObjectInterface {
            public:
                bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
                bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj);
                void ObjectAddRef(Value* val, void* pobj);
                void ObjectRelease(Value* val, void* pobj);
            };

            Value(const Value& src)
                : pObjectInterface(NULL)
                , Type(src.Type)
                , mValue(src.mValue)
                , DataAux(src.DataAux) {
                if (src.IsManagedValue()) {
                    AcquireManagedValue(src);
                }
            }

            ~Value() {
                if (IsManagedValue()) {
                    ReleaseManagedValue();
                }
                Type = VT_Undefined;
            }

            const Value& operator=(const Value& src) {
                if (this != &src) {
                    if (IsManagedValue()) {
                        ReleaseManagedValue();
                    }
                    Type = src.Type;
                    mValue = src.mValue;
                    DataAux = src.DataAux;
                    if (src.IsManagedValue()) {
                        AcquireManagedValue(src);
                    }
                }
                return *this;
            }

            ValueType GetType() const {
                return static_cast<ValueType>(Type & VTC_TypeMask);
            }

            bool IsUndefined() const {
                return GetType() == VT_Undefined;
            }

            bool IsNull() const {
                return GetType() == VT_Null;
            }

            bool IsDisplayObject() const {
                return GetType() == VT_DisplayObject;
            }

            bool GetMember(const char* name, Value* pval) const {
                return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
            }

            bool Invoke(const char* name, Value* presult, const Value* pargs, unsigned __int64 nargs) {
                return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
            }

        protected:
            void AcquireManagedValue(const Value& src) {
                pObjectInterface = src.pObjectInterface;
                pObjectInterface->ObjectAddRef(this, mValue.pData);
            }

            void ReleaseManagedValue() {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = NULL;
            }

        private:
            bool IsManagedValue() const {
                return (Type & VTC_ManagedBit) != 0;
            }

            union ValueUnion {
                void* pData;
            };

            ObjectInterface* pObjectInterface;
            ValueType Type;
            ValueUnion mValue;
            unsigned __int64 DataAux;
        };

        class IMEManagerBase {
        public:
            virtual ~IMEManagerBase();

        protected:
            uint64_t RefCountData;
            uint64_t pImpl;
            uint64_t pTextField;
            Movie* pActiveMovie;
            uint64_t ActiveMovieState0;
            uint64_t ActiveMovieState1;
            uint64_t CandidateListPath0;
            uint64_t CandidateListPath1;
            uint64_t CandidateListPath2;
            uint64_t StyleData0;
            uint64_t StyleData1;
            uint64_t StyleData2;
            uint64_t StyleData3;
            uint64_t StyleData4;
            uint64_t StyleData5;
            uint64_t StyleData6;
            uint64_t StyleData7;
            uint64_t StyleData8;
            uint64_t StyleData9;
        };

        class ASIMEManager : public IMEManagerBase {
        public:
            virtual bool Invoke(const char* pmethodName, Value* presult, const Value* pargFmt, unsigned int numArgs);
        };

        namespace AS3 {
            class IMEManager : public ASIMEManager {
            public:
                virtual bool Invoke(const char* pmethodName, Value* presult, const Value* pargFmt, unsigned int numArgs);

            private:
                unsigned int UnsupportedIMEWindowsFlag;
                Log* pLog;
                long CandidateListState;
                Value CandListVal;
                void* pCustomFunc;
            };

            // src: PC_PDB_2019 0x14241b790
            bool IMEManager::Invoke(const char* pmethodName, Value* presult, const Value* pargFmt, unsigned int numArgs) {
                if (pActiveMovie == NULL) {
                    return false;
                }
                if (CandListVal.IsUndefined() || CandListVal.IsNull()) {
                    return false;
                }

                int length = static_cast<int>(strlen(pmethodName));
                char* mem = static_cast<char*>(Memory::Scaleform_Memory_pGlobalHeap->Alloc(length + 1, NULL));
                const char* name = NULL;
                char* context = NULL;
                memcpy(mem, pmethodName, length);
                mem[length] = '\0';

                char* token = strtok_s(mem, ".", &context);
                Value object = CandListVal;
                Value func = CandListVal;
                while (!object.IsNull() && token != NULL) {
                    object = func;
                    name = token;
                    object.GetMember(token, &func);
                    token = strtok_s(NULL, ".", &context);
                }
                if (!object.IsNull()) {
                    object.Invoke(name, presult, pargFmt, numArgs);
                }
                Memory::Scaleform_Memory_pGlobalHeap->Free(mem);
                return false;
            }
        }
    }
}
