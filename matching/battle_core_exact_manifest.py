#!/usr/bin/env python3
"""Build the canonical exact-function manifest for the native battle port.

This continues the symbol-driven runtime pass by combining the recovered battle-state
mapping with the exact ELF extraction output. The result is meant to be the final live
manifest for byte-level matching and porting work, without broad binary-wide disassembly.
"""

from __future__ import annotations

import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
TARGETS_PATH = ROOT / "analysis" / "engine_symbol_targets.txt"
EXACT_PATH = ROOT / "analysis" / "exact_function_extract.txt"
OUTPUT_PATH = ROOT / "analysis" / "battle_core_exact_manifest.json"

TARGET_PATTERN = re.compile(
    r"^(?P<index>\d+):\s+(?P<address>[0-9a-fA-F]+)\s+(?P<size>\d+)\s+FUNC\s+GLOBAL\s+DEFAULT\s+\d+\s+(?P<symbol>\S+)$"
)
EXACT_PATTERN = re.compile(
    r"^\[(?P<symbol>.+?)\]\s+address=0x(?P<address>[0-9a-fA-F]+)\s+size=(?P<size>\d+)\s+bytes=(?P<bytes>\d+)$"
)

RUNTIME_CHAIN = [
    "AppMain",
    "Title::TitleNewGameDecision",
    "Field::InitField",
    "_Z10BattleMainv",
    "Battle::CValkyrieBattleApp::InitInstance",
    "CMenuBattleMain::Init",
    "CMenuBattleMain::Action",
    "Start_MainLoop",
    "Action_MainLoop",
    "BtlAway_MainLoop",
    "BtlLose_MainLoop",
    "BtlWin_MainLoop",
    "GameOverPicture::updateEv",
]

PRIORITY = {
    "_Z10BattleMainv": 10,
    "_Z14Start_MainLoopv": 20,
    "_Z15Action_MainLoopv": 30,
    "_Z16BtlAway_MainLoopv": 40,
    "_Z16BtlLose_MainLoopv": 50,
    "_Z15BtlWin_MainLoopv": 60,
    "_ZN6Battle15GameOverPicture6updateEv": 70,
    "_ZN5Field9InitFieldEv": 80,
    "_ZN5Field13InitFieldDataEv": 90,
    "_ZN5Field9InitFieldEP5CBiosPK12ITEMINITDATA": 100,
    "_ZN5Title20TitleNewGameDecisionEPv": 110,
    "_ZN15CMenuBattleMain4InitEv": 120,
    "_ZN15CMenuBattleMain6ActionEv": 130,
    "_ZN15CMenuBattleMain7controlEv": 140,
    "_ZN15CMenuBattleMain4DrawEv": 150,
    "_ZN7cocos2d11Application3runEv": 200,
    "_ZN7cocos2d8DirectorC2Ev": 210,
    "_ZN7cocos2d8Director16setDefaultValuesEv": 220,
    "_ZN7cocos2d8Director18setEventDispatcherEPNS_15EventDispatcherE": 230,
    "_ZN7cocos2d15EventDispatcher19dispatchCustomEventERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEPv": 240,
    "_ZN7cocos2d16FileUtilsAndroid15setassetmanagerEP13AAssetManager": 250,
    "_ZN7cocos2d13IMEDispatcherC1Ev": 260,
    "Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeInit": 300,
    "Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeRender": 310,
    "Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeOnResume": 320,
    "Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeOnPause": 330,
    "Java_org_cocos2dx_lib_Cocos2dxHelper_nativeSetContext": 340,
    "Java_org_cocos2dx_lib_Cocos2dxHelper_nativeSetApkPath": 350,
}

PHASES = {
    "_Z10BattleMainv": "battle-dispatcher",
    "_Z14Start_MainLoopv": "battle-bootstrap",
    "_Z15Action_MainLoopv": "battle-main-loop",
    "_Z16BtlAway_MainLoopv": "transition-branch",
    "_Z16BtlLose_MainLoopv": "result-branch",
    "_Z15BtlWin_MainLoopv": "result-branch",
    "_ZN6Battle15GameOverPicture6updateEv": "result-branch",
    "_ZN5Field9InitFieldEv": "field-init",
    "_ZN5Field13InitFieldDataEv": "field-init",
    "_ZN5Field9InitFieldEP5CBiosPK12ITEMINITDATA": "field-init",
    "_ZN5Title20TitleNewGameDecisionEPv": "title-flow",
    "_ZN15CMenuBattleMain4InitEv": "battle-menu",
    "_ZN15CMenuBattleMain6ActionEv": "battle-menu",
    "_ZN15CMenuBattleMain7controlEv": "battle-menu",
    "_ZN15CMenuBattleMain4DrawEv": "battle-menu",
    "_ZN7cocos2d11Application3runEv": "engine-bootstrap",
    "_ZN7cocos2d8DirectorC2Ev": "engine-bootstrap",
    "_ZN7cocos2d8Director16setDefaultValuesEv": "engine-bootstrap",
    "_ZN7cocos2d8Director18setEventDispatcherEPNS_15EventDispatcherE": "engine-bootstrap",
    "_ZN7cocos2d15EventDispatcher19dispatchCustomEventERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEPv": "engine-bootstrap",
    "_ZN7cocos2d16FileUtilsAndroid15setassetmanagerEP13AAssetManager": "engine-bootstrap",
    "_ZN7cocos2d13IMEDispatcherC1Ev": "engine-bootstrap",
    "Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeInit": "jni-bridge",
    "Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeRender": "jni-bridge",
    "Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeOnResume": "jni-bridge",
    "Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeOnPause": "jni-bridge",
    "Java_org_cocos2dx_lib_Cocos2dxHelper_nativeSetContext": "jni-bridge",
    "Java_org_cocos2dx_lib_Cocos2dxHelper_nativeSetApkPath": "jni-bridge",
}

STATE_GROUPS = {
    "_Z10BattleMainv": {
        "description": "State groups recovered from the battle dispatcher jump table",
        "groups": [
            {"states": [2, 3], "target": "0x537154", "family": "battle loop / post-init dispatcher", "semantic": "main combat family"},
            {"states": [4, 5, 6], "target": "0x536cac", "family": "battle instance creation / init path", "semantic": "setup/init family"},
            {"states": [7, 8, 13], "target": "0x537080", "family": "transition / loop path", "semantic": "away/transition family"},
            {"states": [9, 10, 14], "target": "0x537038", "family": "transition / load / cleanup path", "semantic": "load/resource family"},
            {"states": [11, 12, 15], "target": "0x5370b8", "family": "end-of-round / resolution path", "semantic": "resolution family"},
        ],
    }
}

RESOLUTION_OUTCOME_MAP = {
    "11": {"state_id": 11, "symbol": "_Z15BtlWin_MainLoopv", "role": "victory result branch", "phase": "resolution"},
    "12": {"state_id": 12, "symbol": "_Z16BtlLose_MainLoopv", "role": "defeat result branch", "phase": "resolution"},
    "15": {"state_id": 15, "symbol": "_ZN6Battle15GameOverPicture6updateEv", "role": "terminal game-over update", "phase": "game_over"},
}

SUBLOOP_ROLE = {
    "_Z14Start_MainLoopv": "battle bootstrap initializer",
    "_Z15Action_MainLoopv": "primary combat frame loop",
    "_Z16BtlAway_MainLoopv": "transition loop",
    "_Z16BtlLose_MainLoopv": "defeat result branch",
    "_Z15BtlWin_MainLoopv": "victory result branch",
    "_ZN6Battle15GameOverPicture6updateEv": "terminal game-over update",
}


def parse_symbol_targets(path: Path) -> dict[str, dict]:
    entries: dict[str, dict] = {}
    for line in path.read_text(encoding="utf-8").splitlines():
        match = TARGET_PATTERN.match(line.strip())
        if not match:
            continue
        symbol = match.group("symbol")
        entries[symbol] = {
            "address": "0x" + match.group("address").lower(),
            "size": int(match.group("size")),
            "canonical_order": int(match.group("index")),
            "phase": PHASES.get(symbol, "misc"),
            "priority": PRIORITY.get(symbol, 9999),
        }
    return entries


def parse_exact_targets(path: Path) -> dict[str, dict]:
    data: dict[str, dict] = {}
    for line in path.read_text(encoding="utf-8").splitlines():
        match = EXACT_PATTERN.match(line.strip())
        if not match:
            continue
        symbol = match.group("symbol")
        data[symbol] = {
            "address": "0x" + match.group("address").lower(),
            "size": int(match.group("size")),
            "bytes": int(match.group("bytes")),
        }
    return data


def build_manifest() -> dict:
    symbols = parse_symbol_targets(TARGETS_PATH)
    exact = parse_exact_targets(EXACT_PATH)

    entries = []
    for symbol in sorted(symbols, key=lambda s: (symbols[s]["priority"], symbols[s]["canonical_order"])):
        info = symbols[symbol]
        match = exact.get(symbol)
        entry = {
            "symbol": symbol,
            "address": info["address"],
            "size": info["size"],
            "phase": info["phase"],
            "priority": info["priority"],
            "canonical_order": info["canonical_order"],
        }
        if match:
            entry.update(
                {
                    "exact_bytes": match["bytes"],
                    "exact_address": match["address"],
                    "matched": True,
                }
            )
        else:
            entry["matched"] = False
        if symbol in SUBLOOP_ROLE:
            entry["subloop_role"] = SUBLOOP_ROLE[symbol]
        entries.append(entry)

    manifest = {
        "source": "analysis/engine_symbol_targets.txt + analysis/exact_function_extract.txt",
        "canonical_runtime_chain": RUNTIME_CHAIN,
        "battle_dispatch_state_groups": STATE_GROUPS["_Z10BattleMainv"],
        "resolution_outcome_map": RESOLUTION_OUTCOME_MAP,
        "entries": entries,
        "notes": [
            "This manifest is the canonical byte-level shortlist for the battle/native porting pass.",
            "The functions are ordered by the recovered runtime chain rather than broad binary-wide symbol order.",
            "The exact resolution-family match remains a static best effort: states 11, 12, 15 resolve to win, lose, and game-over branches respectively under the recovered dispatcher evidence.",
        ],
    }
    return manifest


def main() -> None:
    manifest = build_manifest()
    OUTPUT_PATH.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"Wrote canonical battle byte-match manifest to {OUTPUT_PATH}")


if __name__ == "__main__":
    main()
