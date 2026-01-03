#pragma once
#include <cstdint>
#include "crt.h"

using FNV1A_t = std::uint64_t;

namespace FNV1A
{
	consteval FNV1A_t HashConst(const char* szString, const FNV1A_t uKey = 0xCBF29CE484222325ULL) noexcept
	{
		return (szString[0] == '\0') ? uKey : HashConst(&szString[1], (uKey ^ static_cast<FNV1A_t>(szString[0])) * 0x100000001B3ULL);
	}

	inline FNV1A_t Hash(const char* szString, FNV1A_t uKey = 0xCBF29CE484222325ULL) noexcept
	{
		const std::size_t nLength = CRT::StringLength(szString);

		for (std::size_t i = 0U; i < nLength; ++i)
			uKey = (uKey ^ szString[i]) * 0x100000001B3ULL;

		return uKey;
	}
}