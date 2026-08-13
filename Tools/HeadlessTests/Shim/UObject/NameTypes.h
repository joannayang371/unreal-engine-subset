// Copyright Epic Games, Inc. All Rights Reserved.

// Minimal FName stand-in for the headless harness. Reproduces the two properties the engine's
// FName guarantees and that code under test relies on: comparison is case-insensitive, and a
// default-constructed name is NAME_None. See Tools/HeadlessTests/README.md.

#pragma once

#include "Containers/UnrealString.h"

#include <cwctype>

class FName
{
public:
	FName() = default;
	FName(const TCHAR* InName) : Name(InName ? InName : TEXT("")) {}
	FName(const FString& InName) : Name(InName.ToStdString()) {}

	FString ToString() const { return FString(Name); }
	bool IsNone() const { return Name.empty(); }

	bool operator==(const FName& Other) const { return EqualsIgnoreCase(Name, Other.Name); }
	bool operator!=(const FName& Other) const { return !(*this == Other); }

private:
	static bool EqualsIgnoreCase(const std::wstring& Lhs, const std::wstring& Rhs)
	{
		if (Lhs.size() != Rhs.size())
		{
			return false;
		}
		for (std::size_t Index = 0; Index < Lhs.size(); ++Index)
		{
			if (std::towlower(Lhs[Index]) != std::towlower(Rhs[Index]))
			{
				return false;
			}
		}
		return true;
	}

	std::wstring Name;
};
