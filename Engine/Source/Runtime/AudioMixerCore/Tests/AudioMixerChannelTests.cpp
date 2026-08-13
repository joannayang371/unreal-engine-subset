// Copyright Epic Games, Inc. All Rights Reserved.

#include "AudioMixerChannel.h"
#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

namespace Audio::Tests
{
	// ------------------------------------------------------------------ helpers

	// Every channel enumerated by FOREACH_EAUDIOMIXERCHANNEL, i.e. every value that has a
	// string/name representation. Excludes ChannelTypeCount and the DefaultChannel alias.
	static TArray<EAudioMixerChannel::Type> AllNamedChannels()
	{
		TArray<EAudioMixerChannel::Type> Channels;
#define ADD_CHANNEL(X) Channels.Add(EAudioMixerChannel::X);
		FOREACH_EAUDIOMIXERCHANNEL(ADD_CHANNEL)
#undef ADD_CHANNEL
		return Channels;
	}

	// ================================================================== Tests ==

	// ToString must return the channel's own identifier, verbatim, for every named channel.
	IMPLEMENT_SIMPLE_AUTOMATION_TEST(
		FAudioMixerChannelToString,
		"System.AudioMixerCore.Channel.ToString",
		EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::EngineFilter)
	bool FAudioMixerChannelToString::RunTest(const FString&)
	{
#define UTEST_CHANNEL_STRING(X) \
		UTEST_EQUAL("ToString(" #X ")", FString(EAudioMixerChannel::ToString(EAudioMixerChannel::X)), FString(TEXT(#X)));
		FOREACH_EAUDIOMIXERCHANNEL(UTEST_CHANNEL_STRING)
#undef UTEST_CHANNEL_STRING
		return true;
	}

	// Values outside the named set have no representation and must fall through to "UNSUPPORTED"
	// rather than returning a bogus name or reading out of bounds.
	IMPLEMENT_SIMPLE_AUTOMATION_TEST(
		FAudioMixerChannelToStringUnsupported,
		"System.AudioMixerCore.Channel.ToStringUnsupported",
		EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::EngineFilter)
	bool FAudioMixerChannelToStringUnsupported::RunTest(const FString&)
	{
		UTEST_EQUAL("ToString(ChannelTypeCount) is UNSUPPORTED",
			FString(EAudioMixerChannel::ToString(EAudioMixerChannel::ChannelTypeCount)), FString(TEXT("UNSUPPORTED")));

		const EAudioMixerChannel::Type OutOfRange = static_cast<EAudioMixerChannel::Type>(EAudioMixerChannel::ChannelTypeCount + 10);
		UTEST_EQUAL("ToString(out of range) is UNSUPPORTED",
			FString(EAudioMixerChannel::ToString(OutOfRange)), FString(TEXT("UNSUPPORTED")));
		return true;
	}

	// ToName must agree with ToString for every named channel — the two representations are
	// used interchangeably by callers (logging vs. config/ini lookup).
	IMPLEMENT_SIMPLE_AUTOMATION_TEST(
		FAudioMixerChannelToNameMatchesToString,
		"System.AudioMixerCore.Channel.ToNameMatchesToString",
		EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::EngineFilter)
	bool FAudioMixerChannelToNameMatchesToString::RunTest(const FString&)
	{
		for (const EAudioMixerChannel::Type Channel : AllNamedChannels())
		{
			const FName Name = EAudioMixerChannel::ToName(Channel);
			const FString String = EAudioMixerChannel::ToString(Channel);
			if (Name != FName(*String))
			{
				AddError(FString::Printf(TEXT("ToName/ToString disagree for channel %d: name=%s string=%s"),
					static_cast<int32>(Channel), *Name.ToString(), *String));
				return false;
			}
		}
		return true;
	}

	// ToName caches its FName per channel; repeated calls must return the identical name.
	IMPLEMENT_SIMPLE_AUTOMATION_TEST(
		FAudioMixerChannelToNameIsStable,
		"System.AudioMixerCore.Channel.ToNameIsStable",
		EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::EngineFilter)
	bool FAudioMixerChannelToNameIsStable::RunTest(const FString&)
	{
		for (const EAudioMixerChannel::Type Channel : AllNamedChannels())
		{
			if (EAudioMixerChannel::ToName(Channel) != EAudioMixerChannel::ToName(Channel))
			{
				AddError(FString::Printf(TEXT("ToName is not stable across calls for channel %d"), static_cast<int32>(Channel)));
				return false;
			}
		}
		return true;
	}

	// Unnamed values share the "Unknown" fallback name, so ToName never yields an empty name.
	IMPLEMENT_SIMPLE_AUTOMATION_TEST(
		FAudioMixerChannelToNameUnsupported,
		"System.AudioMixerCore.Channel.ToNameUnsupported",
		EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::EngineFilter)
	bool FAudioMixerChannelToNameUnsupported::RunTest(const FString&)
	{
		const EAudioMixerChannel::Type OutOfRange = static_cast<EAudioMixerChannel::Type>(EAudioMixerChannel::ChannelTypeCount + 10);
		UTEST_EQUAL("ToName(out of range) falls back to Unknown",
			EAudioMixerChannel::ToName(OutOfRange).ToString(), FString(TEXT("Unknown")));
		return true;
	}

	// FromName(ToName(X)) == X for every named channel.
	IMPLEMENT_SIMPLE_AUTOMATION_TEST(
		FAudioMixerChannelNameRoundTrip,
		"System.AudioMixerCore.Channel.NameRoundTrip",
		EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::EngineFilter)
	bool FAudioMixerChannelNameRoundTrip::RunTest(const FString&)
	{
		for (const EAudioMixerChannel::Type Channel : AllNamedChannels())
		{
			const TOptional<EAudioMixerChannel::Type> RoundTripped = EAudioMixerChannel::FromName(EAudioMixerChannel::ToName(Channel));
			if (!RoundTripped.IsSet())
			{
				AddError(FString::Printf(TEXT("FromName failed to resolve channel %d (%s)"),
					static_cast<int32>(Channel), EAudioMixerChannel::ToString(Channel)));
				return false;
			}
			if (RoundTripped.GetValue() != Channel)
			{
				AddError(FString::Printf(TEXT("FromName round-trip mismatch: %s -> %d, expected %d"),
					EAudioMixerChannel::ToString(Channel), static_cast<int32>(RoundTripped.GetValue()), static_cast<int32>(Channel)));
				return false;
			}
		}
		return true;
	}

	// FName comparison is case-insensitive, so config values need not match the enum's casing.
	IMPLEMENT_SIMPLE_AUTOMATION_TEST(
		FAudioMixerChannelFromNameIsCaseInsensitive,
		"System.AudioMixerCore.Channel.FromNameIsCaseInsensitive",
		EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::EngineFilter)
	bool FAudioMixerChannelFromNameIsCaseInsensitive::RunTest(const FString&)
	{
		const TOptional<EAudioMixerChannel::Type> Lower = EAudioMixerChannel::FromName(TEXT("frontleft"));
		UTEST_TRUE("FromName(\"frontleft\") resolves", Lower.IsSet());
		UTEST_EQUAL("FromName(\"frontleft\") is FrontLeft",
			static_cast<int32>(Lower.GetValue()), static_cast<int32>(EAudioMixerChannel::FrontLeft));

		const TOptional<EAudioMixerChannel::Type> Upper = EAudioMixerChannel::FromName(TEXT("LOWFREQUENCY"));
		UTEST_TRUE("FromName(\"LOWFREQUENCY\") resolves", Upper.IsSet());
		UTEST_EQUAL("FromName(\"LOWFREQUENCY\") is LowFrequency",
			static_cast<int32>(Upper.GetValue()), static_cast<int32>(EAudioMixerChannel::LowFrequency));
		return true;
	}

	// Names that are not channels — including the "UNSUPPORTED" fallback string, the empty name
	// and the ChannelTypeCount sentinel's identifier — must return an unset optional.
	IMPLEMENT_SIMPLE_AUTOMATION_TEST(
		FAudioMixerChannelFromNameRejectsUnknownNames,
		"System.AudioMixerCore.Channel.FromNameRejectsUnknownNames",
		EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::EngineFilter)
	bool FAudioMixerChannelFromNameRejectsUnknownNames::RunTest(const FString&)
	{
		UTEST_FALSE("FromName(NAME_None) is unset", EAudioMixerChannel::FromName(FName()).IsSet());
		UTEST_FALSE("FromName(\"UNSUPPORTED\") is unset", EAudioMixerChannel::FromName(TEXT("UNSUPPORTED")).IsSet());
		UTEST_FALSE("FromName(\"ChannelTypeCount\") is unset", EAudioMixerChannel::FromName(TEXT("ChannelTypeCount")).IsSet());
		UTEST_FALSE("FromName(\"FrontLeftChannel\") is unset", EAudioMixerChannel::FromName(TEXT("FrontLeftChannel")).IsSet());
		return true;
	}

	// Every named channel has a distinct name — a copy/paste error in the FOREACH list would
	// otherwise silently make one channel unreachable through FromName.
	IMPLEMENT_SIMPLE_AUTOMATION_TEST(
		FAudioMixerChannelNamesAreUnique,
		"System.AudioMixerCore.Channel.NamesAreUnique",
		EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::EngineFilter)
	bool FAudioMixerChannelNamesAreUnique::RunTest(const FString&)
	{
		const TArray<EAudioMixerChannel::Type> Channels = AllNamedChannels();
		UTEST_EQUAL("All channel types except ChannelTypeCount are named",
			Channels.Num(), static_cast<int32>(EAudioMixerChannel::ChannelTypeCount));

		TSet<FName> SeenNames;
		for (const EAudioMixerChannel::Type Channel : Channels)
		{
			const FName Name = EAudioMixerChannel::ToName(Channel);
			if (SeenNames.Contains(Name))
			{
				AddError(FString::Printf(TEXT("Duplicate channel name %s for channel %d"), *Name.ToString(), static_cast<int32>(Channel)));
				return false;
			}
			SeenNames.Add(Name);
		}
		return true;
	}

	// Layout contract relied on by the platform backends: the first SPEAKER_COUNT entries are the
	// 5.1 speaker order, DefaultChannel is FrontLeft, and MaxSupportedChannel bounds the channels
	// the mixer will render.
	IMPLEMENT_SIMPLE_AUTOMATION_TEST(
		FAudioMixerChannelEnumLayout,
		"System.AudioMixerCore.Channel.EnumLayout",
		EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::EngineFilter)
	bool FAudioMixerChannelEnumLayout::RunTest(const FString&)
	{
		UTEST_EQUAL("DefaultChannel is FrontLeft",
			static_cast<int32>(EAudioMixerChannel::DefaultChannel), static_cast<int32>(EAudioMixerChannel::FrontLeft));

		// 5.1 ordering: FL, FR, FC, LFE, BL, BR
		UTEST_EQUAL("FrontLeft is index 0",    static_cast<int32>(EAudioMixerChannel::FrontLeft),    0);
		UTEST_EQUAL("FrontRight is index 1",   static_cast<int32>(EAudioMixerChannel::FrontRight),   1);
		UTEST_EQUAL("FrontCenter is index 2",  static_cast<int32>(EAudioMixerChannel::FrontCenter),  2);
		UTEST_EQUAL("LowFrequency is index 3", static_cast<int32>(EAudioMixerChannel::LowFrequency), 3);
		UTEST_EQUAL("BackLeft is index 4",     static_cast<int32>(EAudioMixerChannel::BackLeft),     4);
		UTEST_EQUAL("BackRight is index 5",    static_cast<int32>(EAudioMixerChannel::BackRight),    5);

		UTEST_EQUAL("Unknown is the last named channel",
			static_cast<int32>(EAudioMixerChannel::Unknown), static_cast<int32>(EAudioMixerChannel::ChannelTypeCount) - 1);

		UTEST_EQUAL("MaxSupportedChannel is TopCenter",
			EAudioMixerChannel::MaxSupportedChannel, static_cast<int32>(EAudioMixerChannel::TopCenter));
		UTEST_TRUE("MaxSupportedChannel excludes Unknown",
			EAudioMixerChannel::MaxSupportedChannel < static_cast<int32>(EAudioMixerChannel::Unknown));
		return true;
	}

} // namespace Audio::Tests

#endif // WITH_DEV_AUTOMATION_TESTS
