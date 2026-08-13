// Copyright Epic Games, Inc. All Rights Reserved.

// Minimal FString stand-in for the headless harness. See Tools/HeadlessTests/README.md.

#pragma once

#include "HAL/Platform.h"

#include <cstdarg>
#include <cwchar>
#include <string>
#include <vector>

class FString
{
public:
	FString() = default;
	FString(const TCHAR* InStr) : Data(InStr ? InStr : TEXT("")) {}
	FString(const ANSICHAR* InStr) { for (const ANSICHAR* It = InStr; It && *It; ++It) { Data.push_back(static_cast<TCHAR>(*It)); } }
	explicit FString(std::wstring InStr) : Data(std::move(InStr)) {}

	const TCHAR* operator*() const { return Data.c_str(); }

	int32 Len() const { return static_cast<int32>(Data.size()); }
	bool IsEmpty() const { return Data.empty(); }

	const std::wstring& ToStdString() const { return Data; }

	bool operator==(const FString& Other) const { return Data == Other.Data; }
	bool operator!=(const FString& Other) const { return !(*this == Other); }

	FString& operator+=(const FString& Other)
	{
		Data += Other.Data;
		return *this;
	}

	friend FString operator+(FString Lhs, const FString& Rhs)
	{
		Lhs += Rhs;
		return Lhs;
	}

	template <typename... ArgTypes>
	static FString Printf(const TCHAR* Format, ArgTypes... Args)
	{
		// The engine's %s consumes a TCHAR* — the C library's wide %s consumes a char*, so
		// widen the conversion to %ls before handing the format to swprintf.
		const std::wstring FixedFormat = WidenStringConversions(Format);

		// Grow until the formatted result fits.
		for (std::size_t Capacity = 256; Capacity <= (1u << 20); Capacity *= 2)
		{
			std::vector<TCHAR> Buffer(Capacity);
			const int Written = std::swprintf(Buffer.data(), Capacity, FixedFormat.c_str(), Args...);
			if (Written >= 0)
			{
				return FString(std::wstring(Buffer.data(), static_cast<std::size_t>(Written)));
			}
		}
		return FString(TEXT("<format error>"));
	}

private:
	static std::wstring WidenStringConversions(const TCHAR* Format)
	{
		std::wstring Out;
		for (const TCHAR* It = Format; It && *It; ++It)
		{
			Out.push_back(*It);
			if (*It != TEXT('%'))
			{
				continue;
			}
			if (It[1] == TEXT('%'))
			{
				Out.push_back(*++It);
			}
			else if (It[1] == TEXT('s') || It[1] == TEXT('c'))
			{
				Out.push_back(TEXT('l'));
			}
		}
		return Out;
	}

	std::wstring Data;
};
