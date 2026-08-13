// Copyright Epic Games, Inc. All Rights Reserved.

// Minimal TArray stand-in for the headless harness. See Tools/HeadlessTests/README.md.

#pragma once

#include "HAL/Platform.h"

#include <vector>

template <typename ElementType>
class TArray
{
public:
	int32 Num() const { return static_cast<int32>(Elements.size()); }
	bool IsEmpty() const { return Elements.empty(); }

	void Add(const ElementType& Element) { Elements.push_back(Element); }
	void Reset() { Elements.clear(); }

	void SetNumZeroed(int32 NewNum) { Elements.assign(static_cast<std::size_t>(NewNum), ElementType()); }
	void SetNumUninitialized(int32 NewNum) { Elements.resize(static_cast<std::size_t>(NewNum)); }

	ElementType* GetData() { return Elements.data(); }
	const ElementType* GetData() const { return Elements.data(); }

	ElementType& operator[](int32 Index) { return Elements[static_cast<std::size_t>(Index)]; }
	const ElementType& operator[](int32 Index) const { return Elements[static_cast<std::size_t>(Index)]; }

	bool Contains(const ElementType& Element) const
	{
		for (const ElementType& Existing : Elements)
		{
			if (Existing == Element)
			{
				return true;
			}
		}
		return false;
	}

	auto begin() { return Elements.begin(); }
	auto end() { return Elements.end(); }
	auto begin() const { return Elements.begin(); }
	auto end() const { return Elements.end(); }

private:
	std::vector<ElementType> Elements;
};
