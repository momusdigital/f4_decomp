// src: PC_PDB_2019 0x141372aa0
#include "BSSpinLock.h"

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* m_data;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& outCrc, uint64_t val, uint32_t seed);
}

class LocalObjectBindPolicy;

namespace BSScript {

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

class ErrorLogger {
public:
    enum Severity {
        kSeverity_0 = 0
    };
private:
    friend class ::LocalObjectBindPolicy;
    void PostCachedError(const ICachedErrorMessage& msg, Severity severity);
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T val) : m_val(val) {}

    T m_val;
    BSFixedString m_str;
};

}  // namespace Internal
}  // namespace BSScript

struct ScatterEntry {
    uint64_t key;
    BSScript::ErrorLogger* value;
    ScatterEntry* next;
};

struct ScatterTable {
    bool Find(const uint64_t& key, BSScript::ErrorLogger*& out) const {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        ScatterEntry* table = entries;
        ScatterEntry* found = nullptr;
        if (table) {
            uint32_t idx = crc & (capacity - 1);
            ScatterEntry* cur = &table[idx];
            if (cur && cur->next != nullptr) {
                do {
                    if (cur->key == key) {
                        found = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        bool ok = (found != nullptr);
        if (ok) {
            out = found->value;
        }
        return ok;
    }

    uint64_t m_unk00;
    uint32_t m_unk08;
    uint32_t capacity;
    uint64_t m_unk10;
    ScatterEntry* sentinel;
    uint64_t m_unk20;
    ScatterEntry* entries;
};

class LocalObjectBindPolicy {
public:
    bool PostError(const uint64_t& key, const char* msg, BSScript::ErrorLogger::Severity severity);

    char m_unk00[0x8750];
    BSSpinLock m_lock;
    ScatterTable m_loggers;
};

bool LocalObjectBindPolicy::PostError(const uint64_t& asLogName, const char* asMsg, BSScript::ErrorLogger::Severity aeSeverity) {
    bool posted = false;
    BSAutoLock<BSSpinLock> guard(m_lock);
    BSScript::ErrorLogger* logger;
    if (m_loggers.Find(asLogName, logger) && logger) {
        posted = true;
        BSScript::Internal::CachedErrorMessageImpl<const char*> cachedMsg(asMsg);
        logger->PostCachedError(cachedMsg, aeSeverity);
    }
    return posted;
}
