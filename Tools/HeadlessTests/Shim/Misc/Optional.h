// Copyright Epic Games, Inc. All Rights Reserved.

// Minimal TOptional stand-in for the headless harness. See Tools/HeadlessTests/README.md.

#pragma once

#include <optional>
#include <utility>

template <typename OptionalType>
class TOptional
{
public:
	TOptional() = default;
	TOptional(const OptionalType& InValue) : Value(InValue) {}

	bool IsSet() const { return Value.has_value(); }
	explicit operator bool() const { return IsSet(); }

	const OptionalType& GetValue() const { return Value.value(); }
	OptionalType& GetValue() { return Value.value(); }

	OptionalType Get(const OptionalType& DefaultValue) const { return Value.value_or(DefaultValue); }

	void Reset() { Value.reset(); }

private:
	std::optional<OptionalType> Value;
};
