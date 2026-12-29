# Audio asset pipeline

Run python Scripts/generate_prototype_audio.py from the repository root. It creates four original WAV prototypes under Content/Audio/Generated/:
- city_ambience_prototype.wav — distant low city bed and passing traffic texture.
- footsteps_concrete_prototype.wav — short concrete footstep sequence.
- vehicle_idle_loop_prototype.wav — synthetic low idle loop.
- ui_confirm_prototype.wav — short interface confirmation cue.

These are original generated placeholders, not recordings of Konya or final field audio.

## Unreal Engine 5.6 import
1. Generate the WAVs, then open the project in Unreal Editor.
2. Import the WAV files into Content/Audio/Generated/.
3. Set ambience and engine loops to looping; keep footsteps and UI cues non-looping.
4. Create Sound Classes: SFX, Ambience, Vehicle, UI. Route sounds through Sound Mixes so settings can control volume.
5. Use attenuation for world sounds and keep UI sounds non-spatial.
6. Add concurrency limits for repeated footsteps, engine loops, and ambient emitters.
7. Profile audio voices and choose compression appropriate to each asset.

## Final sound production
Record or license city ambience, market/street beds, traffic pass-bys, vehicle interiors/exteriors, footsteps on multiple surfaces, doors, interactions, and UI feedback. Keep creator, source, license, and attribution records in Docs/ASSET_LICENSES.md. Do not commit third-party binaries unless redistribution is explicitly permitted.
