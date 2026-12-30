#include "f4_common.h"
#include "MemoryManager.h"
#include <functional>
#include <memory>

// @f4-second-body 0x140021bd0
inline void operator delete[](void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

template<class T, int N> class DynamicMemoryManagementPol {};

// BSStringT<char,-1,DynamicMemoryManagementPol> fields from the PDB.
template<class T, int N, template<class, int> class Policy>
class BSStringT : public Policy<T, N>
{
public:
    BSStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}

    bool Set(const T* apString, uint64_t auiLen);

    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform
{
    enum BNetResult : int {};

    class BSBethesdaPlatform
    {
    public:
        BNetResult Logout();
        uint64_t LoginAsync(const char* astrUsername, const char* astrPassword,
                            std::function<void(BNetResult, uint64_t)> aCallback);
    };
}

extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern BSString LoginFunctions_strLastUsername;
extern BSString LoginFunctions_strLastPassword;
extern unsigned int LoginFunctions_iAuthResult;

namespace LoginFunctions
{
    void LoginCallback(BSPlatform::BNetResult aResult, uint64_t auiValue);
    void ShowSpinnerText(const char* apText);
    void ReturnToLoginAfterFailure(BSPlatform::BNetResult aResult);

    // src: PC_PDB_2019 0x1412a3e90
    bool AttemptLogin(const char* astrUsername, const char* astrPassword)
    {
        if (!astrUsername || !*astrUsername || !astrPassword || !*astrPassword)
            return false;

        BSTSingletonSDMBase_pinstanceS_BSPlatform->Logout();
        const uint64_t uiRequest = BSTSingletonSDMBase_pinstanceS_BSPlatform->LoginAsync(
            astrUsername, astrPassword, LoginCallback);

        {
            BSString strUsername;
            strUsername.Set(astrUsername, 0);
            char* const pOld = LoginFunctions_strLastUsername.pString;
            if (pOld) // Q14: Branch-local copies preserve the username field order.
            {
                LoginFunctions_strLastUsername.pString = strUsername.pString;
                LoginFunctions_strLastUsername.sLen = strUsername.sLen;
                LoginFunctions_strLastUsername.sMaxLen = strUsername.sMaxLen;

                std::unique_ptr<char[]> pPrevious(pOld); // Q14: Keep the array cleanup inline.
            }
            else
            {
                LoginFunctions_strLastUsername.pString = strUsername.pString; // Q14: Keep the buffer store first.
                LoginFunctions_strLastUsername.sLen = strUsername.sLen; // Q14: Keep the length store second.
                LoginFunctions_strLastUsername.sMaxLen = strUsername.sMaxLen; // Q14: Keep the capacity store last.
            }
        }

        {
            BSString strPassword;
            strPassword.Set(astrPassword, 0);
            char* const pOld = LoginFunctions_strLastPassword.pString;
            LoginFunctions_strLastPassword.pString = strPassword.pString;
            LoginFunctions_strLastPassword.sLen = strPassword.sLen;
            LoginFunctions_strLastPassword.sMaxLen = strPassword.sMaxLen;
            if (pOld)
            {
                std::unique_ptr<char[]> pPrevious(pOld); // Q14: Keep the array cleanup inline.
            }
        }

        if (uiRequest != static_cast<uint64_t>(-1))
        {
            ShowSpinnerText("$Logging you in...");
            return true;
        }

        if (LoginFunctions_iAuthResult == 0)
            ReturnToLoginAfterFailure(static_cast<BSPlatform::BNetResult>(0x142));

        return false;
    }
}
