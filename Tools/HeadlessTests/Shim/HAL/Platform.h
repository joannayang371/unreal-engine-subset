// Copyright Epic Games, Inc. All Rights Reserved.

// Minimal stand-in for Engine/Source/Runtime/Core/Public/HAL/Platform.h, providing only the
// fundamental type aliases and macros the headless harness needs. See Tools/HeadlessTests/README.md.

#pragma once

#include <cstdint>

using int8   = std::int8_t;
using int16  = std::int16_t;
using int32  = std::int32_t;
using int64  = std::int64_t;
using uint8  = std::uint8_t;
using uint16 = std::uint16_t;
using uint32 = std::uint32_t;
using uint64 = std::uint64_t;

using ANSICHAR = char;
using WIDECHAR = wchar_t;
using TCHAR    = WIDECHAR;

#define TEXT_PASTE(x) L##x
#define TEXT(x) TEXT_PASTE(x)

#define FORCEINLINE inline
#define FORCENOINLINE
#define CORE_API
#define AUDIOMIXERCORE_API
#define UE_DEPRECATED(Version, Message)
