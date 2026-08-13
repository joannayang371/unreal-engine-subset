// Copyright Epic Games, Inc. All Rights Reserved.

// Stand-in for Core's automation test framework, sufficient to compile and run
// IMPLEMENT_SIMPLE_AUTOMATION_TEST test bodies outside the engine.
// See Tools/HeadlessTests/README.md.

#pragma once

#include "CoreMinimal.h"

#include <string>
#include <type_traits>
#include <vector>

namespace EAutomationTestFlags
{
	enum Type : int32
	{
		None            = 0,
		EditorContext   = 1 << 0,
		ClientContext   = 1 << 1,
		ServerContext   = 1 << 2,
		CommandletContext = 1 << 3,
		ProgramContext  = 1 << 4,
		SmokeFilter     = 1 << 5,
		EngineFilter    = 1 << 6,
		ProductFilter   = 1 << 7,
		PerfFilter      = 1 << 8,
		StressFilter    = 1 << 9,
		NegativeFilter  = 1 << 10,
	};
}

inline constexpr int32 EAutomationTestFlags_ApplicationContextMask =
	EAutomationTestFlags::EditorContext
	| EAutomationTestFlags::ClientContext
	| EAutomationTestFlags::ServerContext
	| EAutomationTestFlags::CommandletContext
	| EAutomationTestFlags::ProgramContext;

class FAutomationTestBase;

namespace UE::HeadlessTests
{
	inline std::vector<FAutomationTestBase*>& GetRegistry()
	{
		static std::vector<FAutomationTestBase*> Registry;
		return Registry;
	}

	inline std::string ToUtf8(const FString& InString)
	{
		const std::wstring& Wide = InString.ToStdString();
		std::string Narrow;
		Narrow.reserve(Wide.size());
		for (const wchar_t Char : Wide)
		{
			// Test names and messages are ASCII; anything else is rendered as '?'.
			Narrow.push_back(Char < 0x80 ? static_cast<char>(Char) : '?');
		}
		return Narrow;
	}
}

class FAutomationTestBase
{
public:
	FAutomationTestBase(const char* InTestName, int32 InFlags)
		: TestName(InTestName)
		, Flags(InFlags)
	{
		UE::HeadlessTests::GetRegistry().push_back(this);
	}

	virtual ~FAutomationTestBase() = default;

	virtual bool RunTest(const FString& Parameters) = 0;

	const std::string& GetTestName() const { return TestName; }
	int32 GetTestFlags() const { return Flags; }

	const std::vector<std::string>& GetErrors() const { return Errors; }
	bool HasAnyErrors() const { return !Errors.empty(); }

	void AddError(const FString& InError) { Errors.push_back(UE::HeadlessTests::ToUtf8(InError)); }
	void AddWarning(const FString& InWarning) { Warnings.push_back(UE::HeadlessTests::ToUtf8(InWarning)); }
	void AddInfo(const FString& InInfo) { Infos.push_back(UE::HeadlessTests::ToUtf8(InInfo)); }

	bool TestTrue(const FString& What, bool Value)
	{
		if (!Value)
		{
			AddError(FString::Printf(TEXT("Expected '%s' to be true."), *What));
			return false;
		}
		return true;
	}

	bool TestFalse(const FString& What, bool Value)
	{
		if (Value)
		{
			AddError(FString::Printf(TEXT("Expected '%s' to be false."), *What));
			return false;
		}
		return true;
	}

	template <typename ValueType>
	bool TestEqual(const FString& What, const ValueType& Actual, const ValueType& Expected)
	{
		if (!(Actual == Expected))
		{
			AddError(FString::Printf(TEXT("Expected '%s' to be %s, but it was %s."),
				*What, *ToDisplayString(Expected), *ToDisplayString(Actual)));
			return false;
		}
		return true;
	}

private:
	template <typename ValueType>
	static FString ToDisplayString(const ValueType& Value)
	{
		if constexpr (std::is_same_v<ValueType, FString>)
		{
			return Value;
		}
		else if constexpr (std::is_same_v<ValueType, FName>)
		{
			return Value.ToString();
		}
		else if constexpr (std::is_floating_point_v<ValueType>)
		{
			return FString::Printf(TEXT("%f"), static_cast<double>(Value));
		}
		else if constexpr (std::is_integral_v<ValueType> || std::is_enum_v<ValueType>)
		{
			return FString::Printf(TEXT("%lld"), static_cast<long long>(Value));
		}
		else
		{
			return FString(TEXT("<value>"));
		}
	}

	std::string TestName;
	int32 Flags = EAutomationTestFlags::None;
	std::vector<std::string> Errors;
	std::vector<std::string> Warnings;
	std::vector<std::string> Infos;
};

#define IMPLEMENT_SIMPLE_AUTOMATION_TEST(TClass, PrettyName, TFlags) \
	class TClass : public FAutomationTestBase \
	{ \
	public: \
		TClass() : FAutomationTestBase(PrettyName, TFlags) {} \
		virtual bool RunTest(const FString& Parameters) override; \
	}; \
	namespace { TClass TClass##AutomationTestInstance; }

#define UTEST_TRUE(What, Value) \
	if (!TestTrue(FString(What), Value)) { return false; }

#define UTEST_FALSE(What, Value) \
	if (!TestFalse(FString(What), Value)) { return false; }

#define UTEST_EQUAL(What, Actual, Expected) \
	if (!TestEqual(FString(What), Actual, Expected)) { return false; }
