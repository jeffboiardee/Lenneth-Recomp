# Voice generation for the unvoiced lines

Makes `custom-voices/uv-<file>-<msg>.ogg` for dialogue lines that the game shows without a voice. Each line gets
its speaker's voice, cloned zero-shot by F5-TTS from that character's clips in the game's own voice data. Run
everything with `run_all.sh` (setup: `custom-voices/README.md`). The work folder (`../voicegen-work`, or
`VOICEGEN_WORK`) holds decoded clips, transcripts and references. Nothing from the game is committed: the line
texts come from `docs/unvoiced/` (git-ignored) at run time.

| Step | Script | Output (work folder) |
|---|---|---|
| 1 | `extract_voices.py`: every non-music soundData.cpk entry the game maps to a PS1 file number (`CCD::fileNoToSoundCpkIdx` table 0x8f6e78) decoded to 24 kHz mono | `voices/f<file>.wav`, `voices.tsv` |
| 2 | `transcribe.py`: faster-whisper small.en (MPS or CPU, parallel) | `transcripts.tsv` |
| 2b | `embed.py`: Resemblyzer speaker embeddings | `embeddings.npz` |
| 3 | `attrib.py`: speaker of every unvoiced line | `lines.tsv`, `voiced.tsv` |
| 4 | `refs.py`: speaker of the clips, reference voices, speaker → voice map | `voices.json`, `refs/*.wav`, `speakers.tsv`, `clip_speakers.tsv` |
| 5 | `synth.py`: F5-TTS, workers on MPS and CPU, resumable | `custom-voices/uv-*.ogg`, `manifest.tsv` |
| 6 | `check.py`: Whisper transcribes each file back; `--delete-below 0.6` then `synth.py --seed-offset 1` remakes the bad ones | `custom-voices/qa.tsv` |

## Who speaks

- **Lines** (`attrib.py`): the message's name line (`\x0bcd`), else its first line when that is a name.
  - `char`: a named speaker.
  - `char_ctx`: no name line, but the line reads as speech (first or second person, `?`, `!`). It gets the
    speaker of the previous message in the same file. This is a guess, so it is off by default.
  - `narration`: no speaker, in a field file whose dialogue is mostly one einherjar (their story). It gets that
    character.
  - Left out: other narration (`narration_none`: God camp reports, tutorials, signs), UI text (`ui`: item finds,
    map and menu labels, debug menus), `silent` lines ("...") and the battle tutorial (file 1988, `fragment`: one
    screen line per message, headings and half sentences).
- **Clips** (`refs.py`):
  - The voice table at 0x8fe2a8 (`CNV_FNo2VoiceIndex`, 0x4da rows) holds every character's battle voices as one
    block, in character id order (`g_pCharacterName`: Valkyrie, Freya, Arngrim, Jelanda, … Lezard, Brahms). Each
    block starts at the character's battle-start lines (files 1526-1637).
  - Event clips get the speaker of the voiced line their transcript matches. For a playable character they must
    also sound like that character's battle voice.
  - The remaining event clips are clustered into a pool of extra voices, each with a pitch-based gender guess.
- **Voices**:
  - A character with clips is cloned from a 6-11 s reference of their clearest clips, conversational lines first
    and spell incantations last. Only dry clips qualify: a clip whose speech decays for 200 ms or more
    (reverb or echo from caves, temples and the like) is never a reference, since the clone keeps the room.
  - Any other speaker (NPCs) gets a pool voice of their gender, picked by a hash of the name, so the same NPC
    always sounds the same.

## Text

Control codes and the speaker line are removed, page breaks are joined, and `{@`, `$` and broken page codes are
dropped. The game has no player-name variable (Lenneth is "Valkyrie"), so no substitution is needed.
