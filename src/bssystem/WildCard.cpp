// Functions of bssystem/WildCard in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <utility>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>

// @f4 0x141b468b0  bssystem/WildCard.cpp:253
namespace ns_WildCard_MatchAny {
// A scratch allocation handed out by the memory manager.  // src: PDB 1.10.155
struct AutoScrapBuffer
{
	char* pPtr;
};

extern "C"
{
	void MemoryManager_AutoScrapBuffer_ctor_uint64(AutoScrapBuffer* buffer, size_t size, size_t alignment);
	void MemoryManager_AutoScrapBuffer_dtor(AutoScrapBuffer* buffer);
	void WildCard_MakeString(char* dst, const char* src, size_t count, unsigned int flags);
	int WildCard_RecMatch(const char* first, const char* second, unsigned int flags);
}

namespace WildCard
{
	bool MatchAny(const char* apString, const char* apPattern, unsigned int aFlags)  // src: PC_PDB_2019 0x141b468b0
	{
		bool matched = false;
		size_t patternLength = strlen(apPattern) + 1;
		AutoScrapBuffer buffer;
		MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, patternLength, 8);
		char* accumulated = buffer.pPtr;
		*accumulated = 0;
		unsigned int accumulatedLength = 0;

		while (apPattern != nullptr)
		{
			char ch = *apPattern;
			if (ch == 0 || matched)
				break;

			if (ch == '|')
			{
				size_t stringLength = strlen(apString) + 1;
				size_t bufferLength = strlen(accumulated) + 1;
				AutoScrapBuffer combined;
				MemoryManager_AutoScrapBuffer_ctor_uint64(&combined, stringLength + bufferLength, 8);
				char* first = combined.pPtr;
				char* second = first + stringLength;
				WildCard_MakeString(first, apString, stringLength, aFlags);
				WildCard_MakeString(second, accumulated, bufferLength, aFlags);
				matched = WildCard_RecMatch(first, second, aFlags) == 1;
				MemoryManager_AutoScrapBuffer_dtor(&combined);
				*accumulated = 0;
				accumulatedLength = 0;
				++apPattern;
			}
			else
			{
				accumulated[accumulatedLength++] = ch;
				++apPattern;
				accumulated[accumulatedLength] = 0;
				if (*apPattern == 0)
				{
					size_t stringLength = strlen(apString) + 1;
					size_t bufferLength = strlen(accumulated) + 1;
					AutoScrapBuffer combined;
					MemoryManager_AutoScrapBuffer_ctor_uint64(&combined, stringLength + bufferLength, 8);
					char* first = combined.pPtr;
					char* second = first + stringLength;
					WildCard_MakeString(first, apString, stringLength, aFlags);
					WildCard_MakeString(second, accumulated, bufferLength, aFlags);
					matched = WildCard_RecMatch(first, second, aFlags) == 1;
					MemoryManager_AutoScrapBuffer_dtor(&combined);
				}
			}
		}
		MemoryManager_AutoScrapBuffer_dtor(&buffer);
		return matched;
	}
}
}   // namespace ns_WildCard_MatchAny

// @f4 0x141b46bc0  bssystem/WildCard.cpp:33
namespace ns_WildCard_MakeString {
namespace WildCard { void MakeString(char * apDest, char const * apSrc, unsigned __int64 auiBufferLength, unsigned int aFlags); }

// src: PC_PDB_2019 0x141b46bc0
void WildCard::MakeString(char * apDest, char const * apSrc, unsigned __int64 auiBufferLength, unsigned int aFlags)
{
    char * a2 = (char *)apSrc;
    struct { char *v; } w_v1;
    char v2;
    char drive;
    char ext [256];
    char dir [256];
    char fname [256];

    if ((aFlags & 8) != 0) {
        v2 = *a2;
        while ((v2 != '\0' && (v2 == ' '))) {
            w_v1.v = a2 + 1;
            a2 = a2 + 1;
            v2 = *w_v1.v;
        }
    }
    if ((aFlags & 6) != 0) {
        _splitpath_s(a2,&drive,3,dir,0x100,fname,0x100,ext,0x100);
        if ((aFlags & 2) == 0) {
            drive = '\0';
            dir[0] = '\0';
        }
        if ((aFlags & 4) == 0) {
            ext[0] = '\0';
        }
        _makepath_s(apDest,auiBufferLength,&drive,dir,fname,ext);
    }
    else {
        strcpy_s(apDest,auiBufferLength,a2);
    }
    if ((aFlags & 1) == 0) {
        _strlwr_s(apDest,auiBufferLength);
    }
    return;
}
}   // namespace ns_WildCard_MakeString

// @f4 0x141b46cf0  bssystem/WildCard.cpp:84
namespace ns_WildCard_RecMatch {
enum PatternResult { NoMatch, Matched, Exhausted };

PatternResult WildCard_RecMatch(const char* apString, const char* apPattern, unsigned aFlags)
{
    char token = *apPattern++;
    if (!token)
        return *apString ? NoMatch : Matched;
    if (token == '?') {
        return apString ? WildCard_RecMatch(apString + 1, apPattern, aFlags) : NoMatch;
    }
    if (token == '*') {
        if (!*apPattern)
            return Matched;
        while (*apString) {
            PatternResult result = WildCard_RecMatch(apString, apPattern, aFlags);
            if (result != NoMatch)
                return result;
            ++apString;
        }
        return Exhausted;
    }
    if (token == '[') {
        const char current = *apString;
        if (!current)
            return NoMatch;
        const bool negate = *apPattern == '^';
        if (negate)
            ++apPattern;
        const char* end = apPattern;
        bool escaped = false;
        while (*end) {
            if (escaped)
                escaped = false;
            else if (*end == '\\')
                escaped = true;
            else if (*end == ']')
                break;
            ++end;
        }
        if (*end != ']')
            return NoMatch;

        char first = 0;
        escaped = *apPattern == '-';
        while (apPattern < end) {
            if ((aFlags & 0x10) && !escaped && *apPattern == '\\') {
                escaped = true;
            } else if (!escaped && *apPattern == '-') {
                first = apPattern[-1];
            } else {
                if (apPattern[1] != '-') {
                    if (!first)
                        first = *apPattern;
                    for (; first <= *apPattern; ++first) {
                        if (first == current) {
                            return !negate ? WildCard_RecMatch(apString + 1, end + 1, aFlags) : NoMatch;
                        }
                    }
                }
                escaped = false;
                first = 0;
            }
            ++apPattern;
        }
        return negate ? WildCard_RecMatch(apString + 1, end + 1, aFlags) : NoMatch;
    }
    if ((aFlags & 0x10) && token == '\\') {
        token = *apPattern++;
        if (!token)
            return NoMatch;
    }
    return token == *apString ? WildCard_RecMatch(apString + 1, apPattern, aFlags) : NoMatch;
}
}   // namespace ns_WildCard_RecMatch
