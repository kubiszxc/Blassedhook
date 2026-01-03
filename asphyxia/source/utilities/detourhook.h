#pragma once

#include "../../dependencies/minhook/minhook.h"
#include "log.h"

template <typename T>
class CBaseHookObject
{
public:
	bool Create(void* pFunction, void* pDetour)
	{
		if (pFunction == nullptr || pDetour == nullptr)
			return false;

		pBaseFn = pFunction;
		pReplaceFn = pDetour;

		if (const MH_STATUS status = MH_CreateHook(pBaseFn, pReplaceFn, &pOriginalFn); status != MH_OK)
		{
#ifdef _DEBUG
			L_PRINT(LOG_ERROR) << CS_XOR("failed to create hook, status: \"") << MH_StatusToString(status)
				<< CS_XOR("\" with base address: ")
				<< L::AddFlags(LOG_MODE_INT_SHOWBASE | LOG_MODE_INT_FORMAT_HEX)
				<< reinterpret_cast<std::uintptr_t>(pBaseFn);
#else
			L_PRINT(LOG_ERROR) << CS_XOR("failed to create hook");
#endif
			CS_ASSERT(false);
			return false;
		}

		return Replace();
	}

	bool Replace()
	{
		if (pBaseFn == nullptr)
			return false;

		if (bIsHooked)
			return false;

		if (const MH_STATUS status = MH_EnableHook(pBaseFn); status != MH_OK)
		{
#ifdef _DEBUG
			L_PRINT(LOG_ERROR) << CS_XOR("failed to enable hook, status: \"") << MH_StatusToString(status)
				<< CS_XOR("\" with base address: ")
				<< L::AddFlags(LOG_MODE_INT_SHOWBASE | LOG_MODE_INT_FORMAT_HEX)
				<< reinterpret_cast<std::uintptr_t>(pBaseFn);
#else
			L_PRINT(LOG_ERROR) << CS_XOR("failed to enable hook");
#endif
			CS_ASSERT(false);
			return false;
		}

		bIsHooked = true;
		return true;
	}

	bool Remove()
	{
		if (!Restore())
			return false;

		if (const MH_STATUS status = MH_RemoveHook(pBaseFn); status != MH_OK)
		{
#ifdef _DEBUG
			L_PRINT(LOG_ERROR) << CS_XOR("failed to remove hook, status: \"") << MH_StatusToString(status)
				<< CS_XOR("\" with base address: ")
				<< L::AddFlags(LOG_MODE_INT_SHOWBASE | LOG_MODE_INT_FORMAT_HEX)
				<< reinterpret_cast<std::uintptr_t>(pBaseFn);
#else
			L_PRINT(LOG_ERROR) << CS_XOR("failed to remove hook");
#endif
			CS_ASSERT(false);
			return false;
		}

		return true;
	}

	bool Restore()
	{
		if (!bIsHooked)
			return false;

		if (const MH_STATUS status = MH_DisableHook(pBaseFn); status != MH_OK)
		{
#ifdef _DEBUG
			L_PRINT(LOG_ERROR) << CS_XOR("failed to restore hook, status: \"") << MH_StatusToString(status)
				<< CS_XOR("\" with base address: ")
				<< L::AddFlags(LOG_MODE_INT_SHOWBASE | LOG_MODE_INT_FORMAT_HEX)
				<< reinterpret_cast<std::uintptr_t>(pBaseFn);
#else
			L_PRINT(LOG_ERROR) << CS_XOR("failed to restore hook");
#endif
			CS_ASSERT(false);
			return false;
		}

		bIsHooked = false;
		return true;
	}

	CS_INLINE T GetOriginal()
	{
		return reinterpret_cast<T>(pOriginalFn);
	}

	CS_INLINE bool IsHooked() const
	{
		return bIsHooked;
	}

private:
	bool bIsHooked = false;
	void* pBaseFn = nullptr;
	void* pReplaceFn = nullptr;
	void* pOriginalFn = nullptr;
};