#pragma once
#include <memory>
#include <vector>

#include "../common.h"

#pragma region memory_definitions
#pragma warning(push)
#pragma warning(disable: 6255)
#define MEM_STACKALLOC(SIZE) _malloca(SIZE)
#pragma warning(pop)
#define MEM_STACKFREE(MEMORY) static_cast<void>(0)

#define MEM_PAD(SIZE)            \
private:                         \
	char CS_CONCATENATE(pad_0, __COUNTER__)[SIZE]; \
public:
#pragma endregion

class CUtlBuffer;
class CKeyValues3;
struct KV3ID_t;

namespace MEM
{
	bool Setup();

	[[nodiscard]] void* HeapAlloc(const std::size_t nSize);
	void HeapFree(void* pMemory);
	void* HeapRealloc(void* pMemory, const std::size_t nNewSize);

	[[nodiscard]] void* GetModuleBaseHandle(const wchar_t* wszModuleName);
	[[nodiscard]] const wchar_t* GetModuleBaseFileName(const void* hModuleBase, const bool bGetFullPath = false);
	[[nodiscard]] void* GetExportAddress(const void* hModuleBase, const char* szProcedureName);

	[[nodiscard]] bool GetSectionInfo(const void* hModuleBase, const char* szSectionName, std::uint8_t** ppSectionStart, std::size_t* pnSectionSize);

	template <typename T = std::uint8_t>
	[[nodiscard]] T* GetAbsoluteAddress(T* pRelativeAddress, int nPreOffset = 0x0, int nPostOffset = 0x0)
	{
		pRelativeAddress += nPreOffset;
		pRelativeAddress += sizeof(std::int32_t) + *reinterpret_cast<std::int32_t*>(pRelativeAddress);
		pRelativeAddress += nPostOffset;
		return pRelativeAddress;
	}

	[[nodiscard]] CS_INLINE std::uint8_t* ResolveRelativeAddress(std::uint8_t* nAddressBytes, std::uint32_t nRVAOffset, std::uint32_t nRIPOffset)
	{
		std::uint32_t nRVA = *reinterpret_cast<std::uint32_t*>(nAddressBytes + nRVAOffset);
		std::uint64_t nRIP = reinterpret_cast<std::uint64_t>(nAddressBytes) + nRIPOffset;
		return reinterpret_cast<std::uint8_t*>(nRVA + nRIP);
	}

	template <typename T = void*>
	[[nodiscard]] CS_INLINE T GetVFunc(const void* thisptr, std::size_t nIndex)
	{
		return (*static_cast<T* const*>(thisptr))[nIndex];
	}

	template <typename T, std::size_t nIndex, class CBaseClass, typename... Args_t>
	static CS_INLINE T CallVFunc(CBaseClass* thisptr, Args_t... argList)
	{
		using VirtualFn_t = T(__thiscall*)(const void*, decltype(argList)...);
		return (*reinterpret_cast<VirtualFn_t* const*>(reinterpret_cast<std::uintptr_t>(thisptr)))[nIndex](thisptr, argList...);
	}

	template <typename T = void*>
	inline T GetVMethod(void* class_, unsigned int index) {
		if (!class_)
			return T{};

		void** table = *static_cast<void***>(class_);
		if (!table)
			return T{};

		return reinterpret_cast<T>(table[index]);
	}

	template <typename T, typename... Args>
	inline T CallVirtual(void* class_, unsigned int index, Args... args) {
		auto func = GetVMethod<T(__thiscall*)(void*, Args...)>(class_, index);

		return func(class_, args...);
	}

	[[nodiscard]] std::uint8_t* FindPattern(const wchar_t* wszModuleName, const char* szPattern);
	[[nodiscard]] std::uint8_t* FindPattern(const wchar_t* wszModuleName, const char* szBytePattern, const char* szByteMask);
	[[nodiscard]] std::uint8_t* FindPatternEx(const std::uint8_t* pRegionStart, const std::size_t nRegionSize, const std::uint8_t* arrByteBuffer, const std::size_t nByteCount, const char* szByteMask = nullptr);
	[[nodiscard]] std::vector<std::uint8_t*> FindPatternAllOccurrencesEx(const std::uint8_t* pRegionStart, const std::size_t nRegionSize, const std::uint8_t* arrByteBuffer, const std::size_t nByteCount, const char* szByteMask = nullptr);

	std::size_t PatternToBytes(const char* szPattern, std::uint8_t* pOutByteBuffer, char* szOutMaskBuffer);
	std::size_t BytesToPattern(const std::uint8_t* pByteBuffer, const std::size_t nByteCount, char* szOutBuffer);

	inline unsigned long(CS_STDCALL* fnUnDecorateSymbolName)(const char*, char*, unsigned long, unsigned long) = nullptr;

	inline std::int64_t(CS_FASTCALL* fnCreateMaterial)(void*, void*, const char*, void*, unsigned int, unsigned int);

	inline void(CS_FASTCALL* fnUtlBufferInit)(CUtlBuffer*, int, int, int);
	inline void(CS_FASTCALL* fnUtlBufferPutString)(CUtlBuffer*, const char*);
	inline void(CS_FASTCALL* fnUtlBufferEnsureCapacity)(CUtlBuffer*, int);
}