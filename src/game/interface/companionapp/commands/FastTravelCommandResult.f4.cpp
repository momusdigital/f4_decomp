// Functions of game/interface/companionapp/commands/FastTravelCommandResult in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x1409f8d30  game/interface/companionapp/commands/FastTravelCommandResult.cpp:32
// src: PC_PDB_2019 0x1409f8d30
// FastTravelCommandResult::FastTravelCommandResult(unsigned int, bool, bool, const BSStringT<char,-1,...>&)
// (Game/Interface/CompanionApp/Commands/FastTravelCommandResult.cpp).

extern const char str_empty[];   // ""

// src: PC_PDB_2019 (DynamicMemoryManagementPol<T,N>, the string's allocation policy)
template <class T, int N>
class DynamicMemoryManagementPol
{
};

// src: PC_PDB_2019 (BSStringT<char,-1,DynamicMemoryManagementPol>)
template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N>
{
public:
    BSStringT(const BSStringT& other) : pString(0), sLen(0), sMaxLen(0) { Set(other.c_str()); }

    const T* c_str() const { return pString ? pString : str_empty; }
    bool Set(const T* string, uint64_t maxLength = 0);

    T* pString;         // 00
    uint16_t sLen;      // 08
    uint16_t sMaxLen;   // 0a
};

// src: PC_PDB_2019 (PipboyCommandResult)
class PipboyCommandResult
{
public:
    PipboyCommandResult(unsigned int auiCommandId, bool abSucceeded, bool abHasData);
    virtual ~PipboyCommandResult();

    unsigned int uiCommandId;   // 08
    bool bSucceeded;            // 0c
    bool bHasData;              // 0d
};

// src: PC_PDB_2019 (FastTravelCommandResult)
class FastTravelCommandResult : public PipboyCommandResult
{
public:
    FastTravelCommandResult(unsigned int auiCommandId, bool abSucceeded, bool abFastTravelAllowed,
                            const BSStringT<char, -1, DynamicMemoryManagementPol>& arFailureMessage);

    bool bFastTravelAllowed;                                         // 10
    BSStringT<char, -1, DynamicMemoryManagementPol> FailureMessage;  // 18
};

FastTravelCommandResult::FastTravelCommandResult(unsigned int auiCommandId, bool abSucceeded,
                                                 bool abFastTravelAllowed,
                                                 const BSStringT<char, -1, DynamicMemoryManagementPol>& arFailureMessage)
    : PipboyCommandResult(auiCommandId, abSucceeded, true), bFastTravelAllowed(abFastTravelAllowed),
      FailureMessage(arFailureMessage)
{
}
