#!/usr/bin/env python3
"""Filter the ELF symbol dump down to the Cocos2d bootstrap and JNI bridge targets relevant to the porting phase."""

from __future__ import annotations

import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
ELF_SYMBOLS = ROOT / "analysis" / "elf_symbols.txt"
OUTPUT = ROOT / "analysis" / "engine_symbol_targets.txt"

TARGET_PATTERNS = [
    r"Java_org_cocos2dx_lib_Cocos2dxRenderer_",
    r"Java_org_cocos2dx_lib_Cocos2dxHelper_",
    r"Java_org_cocos2dx_cpp_AppActivity_",
    r"_ZN7cocos2d11Application3runEv",
    r"_ZN7cocos2d8DirectorC2Ev",
    r"_ZN7cocos2d8Director16setDefaultValuesEv",
    r"_ZN7cocos2d8Director18setEventDispatcherEPNS_15EventDispatcherE",
    r"_ZN7cocos2d15EventDispatcher19dispatchCustomEventERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEPv",
    r"_ZN7cocos2d13IMEDispatcherC1Ev",
    r"_ZN7cocos2d16FileUtilsAndroid15setassetmanagerEP13AAssetManager",
    r"_ZN7cocos2d16FileUtilsAndroidD0Ev",
    r"_Z10BattleMainv",
    r"_Z14Start_MainLoopv",
    r"_Z15Action_MainLoopv",
    r"_Z16BtlAway_MainLoopv",
    r"_Z16BtlLose_MainLoopv",
    r"_Z15BtlWin_MainLoopv",
    r"_ZN6Battle15GameOverPicture6updateEv",
    r"_ZN5Field9InitFieldEv",
    r"_ZN5Field13InitFieldDataEv",
    r"_ZN5Field9InitFieldEP5CBiosPK12ITEMINITDATA",
    r"_ZN5Title20TitleNewGameDecisionEPv",
    r"_ZN15CMenuBattleMain4InitEv",
    r"_ZN15CMenuBattleMain6ActionEv",
    r"_ZN15CMenuBattleMain7controlEv",
    r"_ZN15CMenuBattleMain4DrawEv",
]

compiled = [re.compile(p) for p in TARGET_PATTERNS]

matches = []
with ELF_SYMBOLS.open("r", encoding="utf-8", errors="replace") as fh:
    for line in fh:
        stripped = line.strip()
        if not stripped:
            continue
        if any(pattern.search(stripped) for pattern in compiled):
            matches.append(stripped)

OUTPUT.write_text("# Engine/native bridge symbol targets\n\n" + "\n".join(matches) + "\n", encoding="utf-8")

print(f"Wrote {len(matches)} matching symbol entries to {OUTPUT}")
