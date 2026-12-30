#include "f4_common.h"

union hash_state;
int sha224_done(hash_state* state, unsigned char* digest);
void CryptLibrary_CryptLogger_Log(const char* message, ...);
extern const char str_Supplied_hash_string_needs_to_be_twice_a[]; // "Supplied hash string needs to be twice as long ..."

static inline bool FormatDigestHex(const unsigned char* digest, char* text, size_t capacity)
{
    const size_t digestSize = 28;
    if (capacity < 2 * digestSize + 1) {
        CryptLibrary_CryptLogger_Log(str_Supplied_hash_string_needs_to_be_twice_a);
        return false;
    }

    // Q14: initialize the input index before the number of characters written.
    size_t i = 0;
    size_t written = 0;
    // Q14: address each output pair from the second digit.
    char* secondDigitBase = text + 1;
    for (; i < digestSize; ++i) {
        unsigned char low = digest[i];
        unsigned char high = low;
        low &= 0x0F;
        high >>= 4;
        if (high < 10)
            high += '0';
        else
            high += 'A' - 10;
        secondDigitBase[written - 1] = static_cast<char>(high);

        // Q14: advance the output index within each low-digit branch.
        if (low < 10) {
            ++written;
            secondDigitBase[written - 1] = static_cast<char>(low + '0');
            ++written;
        } else {
            ++written;
            secondDigitBase[written - 1] = static_cast<char>(low + 'A' - 10);
            ++written;
        }
    }
    text[written] = '\0';
    return true;
}

namespace CryptLibrary
{
	// Hash state held by the streaming interface.
	template <unsigned int Size>
	struct Hasher
	{
		hash_state* state;

		void EndDataAndGetHashString(char* out, unsigned __int64 outSize);
	};

	// src: inferred from hash finalization and conversion to uppercase hex.
	template <>
	void Hasher<224>::EndDataAndGetHashString(char* out, unsigned __int64 outSize)
	{
		unsigned char digest[28];

		sha224_done(state, digest);
        FormatDigestHex(digest, out, outSize);
    }
}
