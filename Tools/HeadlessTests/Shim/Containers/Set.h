// Copyright Epic Games, Inc. All Rights Reserved.

// Minimal TSet stand-in for the headless harness. Linear lookup is fine at test scale.
// See Tools/HeadlessTests/README.md.

#pragma once

#include "Containers/Array.h"

template <typename ElementType>
class TSet
{
public:
	void Add(const ElementType& Element)
	{
		if (!Contains(Element))
		{
			Elements.Add(Element);
		}
	}

	bool Contains(const ElementType& Element) const { return Elements.Contains(Element); }
	int32 Num() const { return Elements.Num(); }

	auto begin() { return Elements.begin(); }
	auto end() { return Elements.end(); }
	auto begin() const { return Elements.begin(); }
	auto end() const { return Elements.end(); }

private:
	TArray<ElementType> Elements;
};
