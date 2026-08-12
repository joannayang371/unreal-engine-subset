# Unreal Engine — Subset (Audio)

Audio-subsystem subset of `joannayang371/UnrealEngine`, extracted so the codebase wiki can be
indexed: the full engine tree is ~3.9 GB / ~224,000 files, which is too large to index reliably.
This subset is ~28 MB / ~2,500 files.

Provenance: branch `release`, commit `71fe36aac5a8df5ccd66c763ffc902b29b6a9c43` ("5.8.1 release").
Paths are preserved exactly as in the source repo, so any file path here is valid upstream.

This is not a buildable engine tree — it is a read-only extract for documentation and search.

## What is included

Runtime modules (`Engine/Source/Runtime/`)
- `AudioExtensions` — the core audio plugin/extension interfaces (spatialization, occlusion,
  reverb, source data override, endpoints, soundfield formats, modulation, waveform transformations)
- `AudioMixer`, `AudioMixerCore` — mixer graph and platform backend interface
- `AudioLink` — external audio engine integration
- `AudioAnalyzer`, `SignalProcessing`, `SoundFieldRendering`
- `AudioCaptureCore`, `AudioCaptureImplementations`, `AudioChannelAgnosticCore`,
  `AudioDeviceEnumeration`, `AudioPlatformConfiguration`, `AudioPlatformSupport`
- Codecs/decoders: `AdpcmAudioDecoder`, `BinkAudioDecoder`, `OpusAudioDecoder`,
  `VorbisAudioDecoder`, `RadAudioCodec`, `NonRealtimeAudioRenderer`
- Platform mixer backends: `Windows/`, `Linux/`, `Apple/`, `Android/` audio modules
- Audio-relevant parts of the `Engine` module: `Classes/Sound/`, `Classes/Components/Audio*`,
  `Public/Audio*`, `Public/Subsystems/Audio*`, `Private/Audio*`, `Private/Sound*`,
  plus `ISubmixBufferListener.h`, `ActiveSoundUpdateInterface.h`, `AudioPluginUtilities.*`

Plugins (`Engine/Plugins/`)
- `Runtime/Metasound`, `Runtime/AudioModulation`, `Runtime/AudioSynesthesia`,
  `Runtime/AudioCapture`, `Runtime/AudioWidgets`, `Runtime/Synthesis`, `Runtime/SoundUtilities`,
  `Runtime/SoundFields`, `Runtime/Soundscape`, `Runtime/SoundCueTemplates`,
  `Runtime/ResonanceAudio`, `Runtime/AudioMotorSim`
- `AudioGameplay`, `AudioGameplayVolume`, `AudioInsights`, `AudioInsightsRuntime`,
  `AudioModulationInsights`

Also included: `Engine/Config/BaseEngine.ini`, `LICENSE.md`.

## What is excluded

Everything else in the engine, notably renderer, editor framework, build tooling (UBT/Horde/UBA),
animation, physics, Verse, MetaHuman, binaries, content, samples and templates.
