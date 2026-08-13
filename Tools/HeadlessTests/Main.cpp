// Copyright Epic Games, Inc. All Rights Reserved.

// Headless runner for the automation tests compiled into this harness.
// See Tools/HeadlessTests/README.md.

#include "Misc/AutomationTest.h"

#include <cstdio>
#include <cstring>
#include <string>

int main(int argc, char** argv)
{
	const char* Filter = nullptr;
	for (int Index = 1; Index < argc; ++Index)
	{
		const char* FilterPrefix = "--filter=";
		if (std::strncmp(argv[Index], FilterPrefix, std::strlen(FilterPrefix)) == 0)
		{
			Filter = argv[Index] + std::strlen(FilterPrefix);
		}
		else
		{
			std::fprintf(stderr, "Unknown argument '%s'. Usage: %s [--filter=<test name substring>]\n", argv[Index], argv[0]);
			return 2;
		}
	}

	std::vector<FAutomationTestBase*>& Tests = UE::HeadlessTests::GetRegistry();

	int32 NumRun = 0;
	int32 NumFailed = 0;
	for (FAutomationTestBase* Test : Tests)
	{
		const std::string& Name = Test->GetTestName();
		if (Filter && Name.find(Filter) == std::string::npos)
		{
			continue;
		}

		++NumRun;
		const bool bPassed = Test->RunTest(FString()) && !Test->HasAnyErrors();
		std::printf("%s %s\n", bPassed ? "[  PASSED  ]" : "[  FAILED  ]", Name.c_str());
		for (const std::string& Error : Test->GetErrors())
		{
			std::printf("             %s\n", Error.c_str());
		}

		if (!bPassed)
		{
			++NumFailed;
		}
	}

	if (NumRun == 0)
	{
		std::fprintf(stderr, "No tests matched%s%s.\n", Filter ? " filter " : "", Filter ? Filter : "");
		return 2;
	}

	std::printf("\n%d test(s) run, %d failed.\n", NumRun, NumFailed);
	return NumFailed == 0 ? 0 : 1;
}
