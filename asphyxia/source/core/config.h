#pragma once

#include <vector>
#include <typeinfo>
#include <dbghelp.h>

#include "../common.h"
#include "../sdk/datatypes/color.h"

#include "../utilities/log.h"
#include "../utilities/memory.h"
#include "../utilities/fnv1a.h"

#define C_ADD_VARIABLE(TYPE, NAME, DEFAULT) const std::size_t NAME = C::AddVariable<TYPE>(FNV1A::HashConst(#NAME), FNV1A::HashConst(#TYPE), DEFAULT);
#define C_ADD_VARIABLE_ARRAY(TYPE, SIZE, NAME, DEFAULT) const std::size_t NAME = C::AddVariableArray<TYPE[SIZE]>(FNV1A::HashConst(#NAME), FNV1A::HashConst(#TYPE "[]"), DEFAULT);
#define C_ADD_VARIABLE_ARRAY_ARRAY(TYPE, SIZE, SUBSIZE, NAME, DEFAULT) const std::size_t NAME = C::AddVariableArray<TYPE[SIZE][SUBSIZE]>(FNV1A::HashConst(#NAME), FNV1A::HashConst(#TYPE "[][]"), DEFAULT);
#define C_INVALID_VARIABLE static_cast<std::size_t>(-1)
#define C_GET(TYPE, NAME) C::Get<TYPE>(NAME)
#define C_GET_ARRAY(TYPE, SIZE, NAME, INDEX) C::Get<TYPE[SIZE]>(NAME)[INDEX]

enum class EKeyBindMode : int
{
	HOLD = 0,
	TOGGLE
};

struct KeyBind_t
{
	constexpr KeyBind_t(const char* szName, const unsigned int uKey = 0U, const EKeyBindMode nMode = EKeyBindMode::HOLD) :
		szName(szName), uKey(uKey), nMode(nMode) {
	}

	bool bEnable = false;
	const char* szName = nullptr;
	unsigned int uKey = 0U;
	EKeyBindMode nMode = EKeyBindMode::HOLD;
};

struct ColorPickerVar_t
{
	constexpr ColorPickerVar_t(const Color_t& colValue = Color_t(255, 255, 255), const bool bRainbow = false, const float flRainbowSpeed = 0.5f) :
		colValue(colValue), bRainbow(bRainbow), flRainbowSpeed(flRainbowSpeed) {
	}

	constexpr ColorPickerVar_t(const std::uint8_t r, const std::uint8_t g, const std::uint8_t b, const std::uint8_t a = 255) :
		colValue(r, g, b, a), bRainbow(false), flRainbowSpeed(0.5f) {
	}

	constexpr ColorPickerVar_t(const int r, const int g, const int b, const int a = 255) :
		colValue(r, g, b, a), bRainbow(false), flRainbowSpeed(0.5f) {
	}

	explicit constexpr ColorPickerVar_t(const std::uint8_t arrColor[4]) :
		colValue(arrColor), bRainbow(false), flRainbowSpeed(0.5f) {
	}

	explicit constexpr ColorPickerVar_t(const ImU32 uPackedColor) :
		colValue(uPackedColor), bRainbow(false), flRainbowSpeed(0.5f) {
	}

	constexpr ColorPickerVar_t(const float r, const float g, const float b, const float a = 1.0f) :
		colValue(r, g, b, a), bRainbow(false), flRainbowSpeed(0.5f) {
	}

	void UpdateRainbow();

	Color_t colValue = Color_t(255, 255, 255);
	bool bRainbow = false;
	float flRainbowSpeed = 0.5f;
};

struct TextOverlayVar_t
{
	constexpr TextOverlayVar_t(const bool bEnable, const float flThickness = 1.f, const Color_t& colPrimary = Color_t(255, 255, 255), const Color_t& colOutline = Color_t(0, 0, 0)) :
		bEnable(bEnable), flThickness(flThickness), colPrimary(colPrimary), colOutline(colOutline) {
	}

	bool bEnable = false;
	float flThickness = 1.f;

	Color_t colPrimary = Color_t(255, 255, 255);
	Color_t colOutline = Color_t(0, 0, 0);
};

struct FrameOverlayVar_t
{
	constexpr FrameOverlayVar_t(const bool bEnable, const float flThickness = 1.f, const float flRounding = 0.f, const Color_t& colPrimary = Color_t(255, 255, 255), const Color_t& colOutline = Color_t(0, 0, 0)) :
		bEnable(bEnable), flThickness(flThickness), flRounding(flRounding), colPrimary(colPrimary), colOutline(colOutline) {
	}

	bool bEnable = false;
	float flThickness = 1.f;
	float flRounding = 0.f;

	Color_t colPrimary = Color_t(255, 255, 255);
	Color_t colOutline = Color_t(0, 0, 0);
};

struct BarOverlayVar_t
{
	constexpr BarOverlayVar_t(const bool bEnable, const bool bGradient = false, const bool bUseFactorColor = false, const float flThickness = 1.f, const Color_t& colPrimary = Color_t(255, 255, 255), const Color_t& colSecondary = Color_t(255, 255, 255), const Color_t& colBackground = Color_t(), const Color_t& colOutline = Color_t()) :
		bEnable(bEnable), bGradient(bGradient), bUseFactorColor(bUseFactorColor), flThickness(flThickness), colPrimary(colPrimary), colSecondary(colSecondary), colBackground(colBackground), colOutline(colOutline) {
	}

	bool bEnable = false;
	bool bGradient = false;
	bool bUseFactorColor = false;

	float flThickness = 1.f;

	Color_t colPrimary = Color_t(255, 255, 255);
	Color_t colSecondary = Color_t(255, 255, 255);

	Color_t colBackground = Color_t{};
	Color_t colOutline = Color_t{};
};

namespace C
{
	struct UserDataMember_t
	{
		template <typename T, typename C>
		constexpr UserDataMember_t(const FNV1A_t uNameHash, const FNV1A_t uTypeHash, const T C::* pMember) :
			uNameHash(uNameHash), uTypeHash(uTypeHash), nDataSize(sizeof(std::remove_pointer_t<T>)), uBaseOffset(reinterpret_cast<std::size_t>(std::addressof(static_cast<C*>(nullptr)->*pMember))) {
		}

		FNV1A_t uNameHash = 0U;
		FNV1A_t uTypeHash = 0U;
		std::size_t nDataSize = 0U;
		std::size_t uBaseOffset = 0U;
	};

	struct UserDataType_t
	{
		[[nodiscard]] std::size_t GetSerializationSize() const;

		FNV1A_t uTypeHash = 0U;
		std::vector<UserDataMember_t> vecMembers = {};
	};

	struct VariableObject_t
	{
		template <typename T> requires (!std::is_void_v<T>&& std::is_trivially_copyable_v<T>)
			VariableObject_t(const FNV1A_t uNameHash, const FNV1A_t uTypeHash, const T& valueDefault) :
			uNameHash(uNameHash), uTypeHash(uTypeHash), nStorageSize(sizeof(T))
		{
#ifndef CS_NO_RTTI
			this->pTypeInfo = &typeid(std::remove_cvref_t<T>);
#endif

			if constexpr (sizeof(T) > sizeof(this->storage.uLocal))
				this->storage.pHeap = MEM::HeapAlloc(this->nStorageSize);

			SetStorage(&valueDefault);
		}

		VariableObject_t(VariableObject_t&& other) noexcept :
			uNameHash(other.uNameHash), uTypeHash(other.uTypeHash), nStorageSize(other.nStorageSize)
		{
#ifndef CS_NO_RTTI
			this->pTypeInfo = other.pTypeInfo;
#endif

			if (this->nStorageSize <= sizeof(this->storage.uLocal))
				CRT::MemoryCopy(&this->storage.uLocal, &other.storage.uLocal, sizeof(this->storage.uLocal));
			else
			{
				this->storage.pHeap = other.storage.pHeap;
				other.storage.pHeap = nullptr;
			}
		}

		VariableObject_t(const VariableObject_t& other) :
			uNameHash(other.uNameHash), uTypeHash(other.uTypeHash), nStorageSize(other.nStorageSize)
		{
#ifndef CS_NO_RTTI
			this->pTypeInfo = other.pTypeInfo;
#endif

			if (this->nStorageSize <= sizeof(this->storage.uLocal))
				CRT::MemoryCopy(&this->storage.uLocal, &other.storage.uLocal, sizeof(this->storage.uLocal));
			else if (other.storage.pHeap != nullptr)
			{
				this->storage.pHeap = MEM::HeapAlloc(this->nStorageSize);
				CRT::MemoryCopy(this->storage.pHeap, other.storage.pHeap, this->nStorageSize);
			}
		}

		~VariableObject_t()
		{
			if (this->nStorageSize > sizeof(this->storage.uLocal) && this->storage.pHeap != nullptr)
				MEM::HeapFree(this->storage.pHeap);
		}

		VariableObject_t& operator=(VariableObject_t&& other) noexcept
		{
			if (this->nStorageSize > sizeof(this->storage.uLocal) && this->storage.pHeap != nullptr)
				MEM::HeapFree(this->storage.pHeap);

			this->uNameHash = other.uNameHash;
			this->uTypeHash = other.uTypeHash;
			this->nStorageSize = other.nStorageSize;

#ifndef CS_NO_RTTI
			this->pTypeInfo = other.pTypeInfo;
#endif

			if (this->nStorageSize <= sizeof(this->storage.uLocal))
				CRT::MemoryCopy(&this->storage.uLocal, &other.storage.uLocal, sizeof(this->storage.uLocal));
			else
			{
				this->storage.pHeap = other.storage.pHeap;
				other.storage.pHeap = nullptr;
			}

			return *this;
		}

		VariableObject_t& operator=(const VariableObject_t& other)
		{
			if (this->nStorageSize > sizeof(this->storage.uLocal) && this->storage.pHeap != nullptr)
				MEM::HeapFree(this->storage.pHeap);

			this->uNameHash = other.uNameHash;
			this->uTypeHash = other.uTypeHash;
			this->nStorageSize = other.nStorageSize;

#ifndef CS_NO_RTTI
			this->pTypeInfo = other.pTypeInfo;
#endif

			if (this->nStorageSize <= sizeof(this->storage.uLocal))
				CRT::MemoryCopy(&this->storage.uLocal, &other.storage.uLocal, sizeof(this->storage.uLocal));
			else if (other.storage.pHeap != nullptr)
			{
				this->storage.pHeap = MEM::HeapAlloc(this->nStorageSize);
				CRT::MemoryCopy(this->storage.pHeap, other.storage.pHeap, this->nStorageSize);
			}

			return *this;
		}

		template <typename T, bool bTypeSafe = true> requires (std::is_object_v<T>)
			[[nodiscard]] const T* GetStorage() const
		{
#ifndef CS_NO_RTTI
			if constexpr (bTypeSafe)
			{
				if (const std::type_info& currentTypeInfo = typeid(std::remove_cvref_t<T>); this->pTypeInfo != nullptr && CRT::StringCompare(this->pTypeInfo->raw_name(), currentTypeInfo.raw_name()) != 0)
				{
					if (char szPresentTypeName[64] = {}, szAccessTypeName[64] = {};
						MEM::fnUnDecorateSymbolName(this->pTypeInfo->raw_name() + 1U, szPresentTypeName, CS_ARRAYSIZE(szPresentTypeName), UNDNAME_NO_ARGUMENTS) != 0UL &&
						MEM::fnUnDecorateSymbolName(currentTypeInfo.raw_name() + 1U, szAccessTypeName, CS_ARRAYSIZE(szAccessTypeName), UNDNAME_NO_ARGUMENTS) != 0UL)
					{
						L_PRINT(LOG_ERROR) << CS_XOR("accessing variable of type: \"") << szPresentTypeName << CS_XOR("\" with wrong type: \"") << szAccessTypeName << CS_XOR("\"");
					}

					CS_ASSERT(false);
					return nullptr;
				}
			}
#endif

			if (this->nStorageSize <= sizeof(this->storage.uLocal))
				return reinterpret_cast<const std::remove_cvref_t<T>*>(&this->storage.uLocal);

			CS_ASSERT(this->storage.pHeap != nullptr);
			return static_cast<const std::remove_cvref_t<T>*>(this->storage.pHeap);
		}

		template <typename T, bool bTypeSafe = true> requires (std::is_object_v<T>)
			[[nodiscard]] T* GetStorage()
		{
			return const_cast<T*>(static_cast<const VariableObject_t*>(this)->GetStorage<T, bTypeSafe>());
		}

		void SetStorage(const void* pValue);
		[[nodiscard]] std::size_t GetSerializationSize() const;

		FNV1A_t uNameHash = 0x0;
		FNV1A_t uTypeHash = 0x0;
#ifndef CS_NO_RTTI
		const std::type_info* pTypeInfo = nullptr;
#endif
		std::size_t nStorageSize = 0U;

		union
		{
			void* pHeap;
			std::uint8_t uLocal[sizeof(std::uintptr_t)];
		} storage = { nullptr };
	};

	bool Setup(const wchar_t* wszDefaultFileName);

	void Refresh();
	void AddUserType(const FNV1A_t uTypeHash, std::initializer_list<UserDataMember_t> vecUserMembers);
	bool SaveFileVariable(const std::size_t nFileIndex, const VariableObject_t& variable);
	bool LoadFileVariable(const std::size_t nFileIndex, VariableObject_t& variable);
	bool RemoveFileVariable(const std::size_t nFileIndex, const VariableObject_t& variable);
	bool CreateFile(const wchar_t* wszFileName);
	bool SaveFile(const std::size_t nFileIndex);
	bool LoadFile(const std::size_t nFileIndex);
	void RemoveFile(const std::size_t nFileIndex);

	inline std::vector<wchar_t*> vecFileNames = {};
	inline std::vector<UserDataType_t> vecUserTypes = {};
	inline std::vector<VariableObject_t> vecVariables = {};

	[[nodiscard]] std::size_t GetVariableIndex(const FNV1A_t uNameHash);

	template <typename T>
	[[nodiscard]] T& Get(const std::size_t nIndex)
	{
		return *vecVariables[nIndex].GetStorage<T>();
	}

	template <typename T> requires (!std::is_array_v<T>)
		std::size_t AddVariable(const FNV1A_t uNameHash, const FNV1A_t uTypeHash, const T& valueDefault)
	{
		vecVariables.emplace_back(uNameHash, uTypeHash, valueDefault);
		return vecVariables.size() - 1U;
	}

	template <typename T> requires (std::is_array_v<T>)
		std::size_t AddVariableArray(const FNV1A_t uNameHash, const FNV1A_t uTypeHash, const std::remove_pointer_t<std::decay_t<T>> valueDefault)
	{
		using BaseType_t = std::remove_pointer_t<std::decay_t<T>>;

		T arrValueDefault;
		for (std::size_t i = 0U; i < sizeof(T) / sizeof(BaseType_t); i++)
			arrValueDefault[i] = valueDefault;

		vecVariables.emplace_back(uNameHash, uTypeHash, arrValueDefault);
		return vecVariables.size() - 1U;
	}

	template <typename T> requires (std::is_array_v<T>)
		std::size_t AddVariableArray(const FNV1A_t uNameHash, const FNV1A_t uTypeHash, std::initializer_list<std::remove_pointer_t<std::decay_t<T>>> vecValuesDefault)
	{
		using BaseType_t = std::remove_pointer_t<std::decay_t<T>>;

		T arrValueDefault;
		CRT::MemorySet(arrValueDefault, 0U, sizeof(T));
		CRT::MemoryCopy(arrValueDefault, vecValuesDefault.begin(), vecValuesDefault.size() * sizeof(BaseType_t));

		vecVariables.emplace_back(uNameHash, uTypeHash, arrValueDefault);
		return vecVariables.size() - 1U;
	}

	inline void RemoveVariable(const std::size_t nIndex)
	{
		vecVariables.erase(vecVariables.begin() + nIndex);
	}
}