#!/bin/zsh
# Runs the whole voice-generation pipeline (see scripts/voicegen/README.md). Each step skips work already done.
#   scripts/voicegen/run_all.sh [synth.py options, e.g. --files 3600-3699 --categories char,narration,char_ctx]
set -e
HERE=${0:A:h}
REPO=${HERE:h:h}
VENV=${VOICEGEN_VENV:-$REPO/../voicegen-venv}
WORK=${VOICEGEN_WORK:-$REPO/../voicegen-work}
PY=$VENV/bin/python
mkdir -p $WORK
if [ ! -f $REPO/docs/unvoiced/all_lines.tsv ]; then
  $REPO/scripts/unvoiced/build.sh $WORK/decomp_tool
  python3 -I $REPO/scripts/unvoiced/gen_unvoiced.py --data-root $REPO --tool $WORK/decomp_tool --out $REPO/docs/unvoiced
fi
python3 $HERE/extract_voices.py --repo $REPO --work $WORK
$PY $HERE/transcribe.py --work $WORK --device mps --procs 2
$PY $HERE/embed.py --work $WORK
python3 $HERE/attrib.py --repo $REPO --work $WORK
$PY $HERE/refs.py --repo $REPO --work $WORK
$PY $HERE/synth.py --repo $REPO --work $WORK --procs 1 --cpu-procs 2 "$@"
$PY $HERE/check.py --out $REPO/custom-voices --procs 1
