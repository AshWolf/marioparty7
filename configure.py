#!/usr/bin/env python3

###
# Generates build files for the project.
# This file also includes the project configuration,
# such as compiler flags and the object matching status.
#
# Usage:
#   python3 configure.py
#   ninja
#
# Append --help to see available options.
###

import argparse
import sys
from pathlib import Path
from typing import Any, Dict, List

from tools.project import (
    Object,
    ProgressCategory,
    ProjectConfig,
    calculate_progress,
    generate_build,
    is_windows,
)

# Game versions
DEFAULT_VERSION = 0
VERSIONS = [
    "GP7E01",  # 0
]

parser = argparse.ArgumentParser()
parser.add_argument(
    "mode",
    choices=["configure", "progress"],
    default="configure",
    help="script mode (default: configure)",
    nargs="?",
)
parser.add_argument(
    "-v",
    "--version",
    choices=VERSIONS,
    type=str.upper,
    default=VERSIONS[DEFAULT_VERSION],
    help="version to build",
)
parser.add_argument(
    "--build-dir",
    metavar="DIR",
    type=Path,
    default=Path("build"),
    help="base build directory (default: build)",
)
parser.add_argument(
    "--binutils",
    metavar="BINARY",
    type=Path,
    help="path to binutils (optional)",
)
parser.add_argument(
    "--compilers",
    metavar="DIR",
    type=Path,
    help="path to compilers (optional)",
)
parser.add_argument(
    "--map",
    action="store_true",
    help="generate map file(s)",
)
parser.add_argument(
    "--no-asm",
    action="store_true",
    help="don't incorporate .s files from asm directory",
)
parser.add_argument(
    "--debug",
    action="store_true",
    help="build with debug info (non-matching)",
)
if not is_windows():
    parser.add_argument(
        "--wrapper",
        metavar="BINARY",
        type=Path,
        help="path to wibo or wine (optional)",
    )
parser.add_argument(
    "--dtk",
    metavar="BINARY | DIR",
    type=Path,
    help="path to decomp-toolkit binary or source (optional)",
)
parser.add_argument(
    "--objdiff",
    metavar="BINARY | DIR",
    type=Path,
    help="path to objdiff-cli binary or source (optional)",
)
parser.add_argument(
    "--sjiswrap",
    metavar="EXE",
    type=Path,
    help="path to sjiswrap.exe (optional)",
)
parser.add_argument(
    "--verbose",
    action="store_true",
    help="print verbose output",
)
parser.add_argument(
    "--non-matching",
    dest="non_matching",
    action="store_true",
    help="builds equivalent (but non-matching) or modded objects",
)
parser.add_argument(
    "--no-progress",
    dest="progress",
    action="store_false",
    help="disable progress calculation",
)
args = parser.parse_args()

config = ProjectConfig()
config.version = str(args.version)
version_num = VERSIONS.index(config.version)

# Apply arguments
config.build_dir = args.build_dir
config.dtk_path = args.dtk
config.objdiff_path = args.objdiff
config.binutils_path = args.binutils
config.compilers_path = args.compilers
config.generate_map = args.map
config.non_matching = args.non_matching
config.sjiswrap_path = args.sjiswrap
config.progress = args.progress
if not is_windows():
    config.wrapper = args.wrapper
# Don't build asm unless we're --non-matching
if not config.non_matching:
    config.asm_dir = None

# Tool versions
config.binutils_tag = "2.42-1"
config.compilers_tag = "20240706"
config.dtk_tag = "v1.3.0"
config.objdiff_tag = "v3.0.0-beta.4"
config.sjiswrap_tag = "v1.2.0"
config.wibo_tag = "0.6.11"

# Project
config.config_path = Path("config") / config.version / "config.yml"
config.check_sha_path = Path("config") / config.version / "build.sha1"
config.asflags = [
    "-mgekko",
    "--strip-local-absolute",
    "-I include",
    f"-I build/{config.version}/include",
    f"--defsym BUILD_VERSION={version_num}",
    f"--defsym VERSION_{config.version}",
]
config.ldflags = [
    "-fp hardware",
    "-nodefaults",
]
if args.debug:
    config.ldflags.append("-g")  # Or -gdwarf-2 for Wii linkers
if args.map:
    config.ldflags.append("-mapunused")
    # config.ldflags.append("-listclosure") # For Wii linkers

# Use for any additional files that should cause a re-configure when modified
config.reconfig_deps = []

# Optional numeric ID for decomp.me preset
# Can be overridden in libraries or objects
config.scratch_preset_id = None

# Base flags, common to most GC/Wii games.
# Generally leave untouched, with overrides added below.
cflags_base = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions off",
    # "-W all",
    "-O4,p",
    "-inline auto",
    '-pragma "cats off"',
    '-pragma "warn_notinlined off"',
    "-maxerrors 1",
    "-nosyspath",
    "-RTTI off",
    "-fp_contract on",
    "-str reuse",
    "-multibyte",  # For Wii compilers, replace with `-enc SJIS`
    "-DMUSY_TARGET=MUSY_TARGET_DOLPHIN",
    "-i include",
    f"-i build/{config.version}/include",
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",
]

# Debug flags
if args.debug:
    # Or -sym dwarf-2 for Wii compilers
    cflags_base.extend(["-sym on", "-DDEBUG=1"])
else:
    cflags_base.append("-DNDEBUG=1")

# Metrowerks library flags
cflags_runtime = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-gccinc",
    "-common off",
    "-inline auto",
]

# REL flags
cflags_rel = [
    *cflags_base,
    "-O0,p",
    "-inline noauto",
    "-char unsigned",
    "-fp_contract off",
    "-sdata 0",
    "-sdata2 0",
    "-pool off",
    "-DMATH_EXPORT_CONST",
]

# Optimized RELs (bootDll, m701, m702, m703, m704, m710, m789, ...): their _prolog keeps
# _ctors in r0 before r31 (tools/rel_queue.py marks them "opt").
cflags_rel_opt = [
    *cflags_base,
    "-O4,p",
    "-schedule off",  # scheduling stays on from -O4,p unless turned off; the target is unscheduled
    "-opt nopeephole",
    "-inline noauto",
    "-char unsigned",
    "-fp_contract off",
    "-sdata 0",
    "-sdata2 0",
    "-pool off",
    "-DMATH_EXPORT_CONST",
]

# Game flags
cflags_game = [
    *cflags_base,
    "-O0,p",
    "-char unsigned",
    "-fp_contract off",
]

# Game flags
cflags_board = [
    *cflags_base,
    "-O0,p",
    "-char unsigned",
    "-fp_contract off",
]

# Zlib flags
cflags_zlib = [
    *cflags_base,
    "-O0,p",
    "-fp_contract off",
]

# Game flags
cflags_libhu = [
    *cflags_base,
    "-O0,p",
    "-char unsigned",
    "-fp_contract off",
]

# Game flags
cflags_msm = [
    *cflags_base,
]
config.linker_version = "GC/2.6"
config.rel_strip_partial = False


# Helper function for Dolphin libraries
def DolphinLib(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_base,
        "host": False,
        "objects": objects,
    }


# Helper function for REL script objects
def Rel(lib_name: str, objects: List[Object], cflags: List[str] = cflags_rel) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.3.2",
        "cflags": cflags,
        "host": True,
        "objects": objects,
    }


Matching = True                   # Object matches and should be linked
NonMatching = False               # Object does not match and should not be linked
Equivalent = config.non_matching  # Object should be linked when configured with --non-matching


# Object is only matching for specific versions
def MatchingFor(*versions):
    return config.version in versions


config.warn_missing_config = True
config.warn_missing_source = False
config.libs = [
    {
        "lib": "Runtime.PPCEABI.H",
        "mw_version": config.linker_version,
        "cflags": cflags_runtime,
        "host": False,
        "progress_category": "sdk",  # str | List[str]
        "objects": [
            Object(NonMatching, "Runtime.PPCEABI.H/global_destructor_chain.c"),
            Object(NonMatching, "Runtime.PPCEABI.H/__init_cpp_exceptions.cpp"),
        ],
    },
    {
        "lib": "Game",
        "mw_version": config.linker_version,
        "cflags": cflags_game,
        "host": False,
        "objects": [
            Object(Matching, "game/frand.c"),
            Object(NonMatching, "game/main.c"),
            Object(NonMatching, "game/pad.c"),
            Object(NonMatching, "game/dvd.c"),
            Object(NonMatching, "game/data.c"),
            Object(NonMatching, "game/decode.c"),
            Object(NonMatching, "game/font.c"),
            Object(NonMatching, "game/init.c"),
            Object(NonMatching, "game/jmp.c"),
            Object(NonMatching, "game/malloc.c"),
            Object(NonMatching, "game/memory.c"),
            Object(NonMatching, "game/printfunc.c"),
            Object(NonMatching, "game/process.c"),
            Object(NonMatching, "game/sprman.c"),
            Object(NonMatching, "game/sprput.c"),
            Object(NonMatching, "game/hsfload.c"),
            Object(NonMatching, "game/hsfdraw.c"),
            Object(NonMatching, "game/hsfman.c"),
            Object(NonMatching, "game/hsfmotion.c"),
            Object(NonMatching, "game/hsfanim.c"),
            Object(NonMatching, "game/hsfex.c"),
            Object(NonMatching, "game/perf.c"),
            Object(NonMatching, "game/objmain.c"),
            Object(NonMatching, "game/fault.c"),
            Object(NonMatching, "game/gamework.c"),
            Object(NonMatching, "game/objsysobj.c"),
            Object(NonMatching, "game/objdll.c"),
            Object(NonMatching, "game/audio.c"),
            Object(NonMatching, "game/EnvelopeExec.c"),
            Object(NonMatching, "game/gamemes.c"),
            Object(NonMatching, "game/esprite.c"),
            Object(NonMatching, "game/ovllist.c"),
            Object(NonMatching, "game/ClusterExec.c"),
            Object(NonMatching, "game/ShapeExec.c"),
            Object(NonMatching, "game/wipe.c"),
            Object(NonMatching, "game/window.c"),
            Object(NonMatching, "game/card.c"),
            Object(NonMatching, "game/armem.c"),
            Object(NonMatching, "game/charman.c"),
            Object(NonMatching, "game/mapspace.c"),
            Object(NonMatching, "game/THPSimple.c"),
            Object(NonMatching, "game/THPDraw.c"),
            Object(NonMatching, "game/thpmain.c"),
            Object(NonMatching, "game/mgdata.c"),
            Object(NonMatching, "game/objsub.c"),
            Object(NonMatching, "game/flag.c"),
            Object(NonMatching, "game/saveload.c"),
            Object(NonMatching, "game/sreset.c"),
            Object(NonMatching, "game/mgtimer.c"),
            Object(NonMatching, "game/mgscore.c"),
            Object(NonMatching, "game/seqman.c"),
            Object(NonMatching, "game/colman.c"),
            Object(NonMatching, "game/actman.c"),
            Object(NonMatching, "game/mggamemes.c"),
            Object(NonMatching, "game/mic.c"),
            Object(NonMatching, "game/kerent.c"),
        ],
    },
    {
        "lib": "zlib",
        "mw_version": config.linker_version,
        "cflags": cflags_zlib,
        "host": False,
        "objects": [
            Object(NonMatching, "zlib/adler32.c"),
            Object(NonMatching, "zlib/inflate.c"),
            Object(NonMatching, "zlib/infblock.c"),
            Object(NonMatching, "zlib/infcodes.c"),
            Object(NonMatching, "zlib/infutil.c"),
            Object(NonMatching, "zlib/inftrees.c"),
            Object(NonMatching, "zlib/inffast.c"),
            Object(NonMatching, "zlib/zutil.c"),
        ],
    },
    {
        "lib": "board",
        "mw_version": config.linker_version,
        "cflags": cflags_board,
        "host": False,
        "objects": [
            Object(NonMatching, "board/pausewatch.c"),
            Object(NonMatching, "board/main.c"),
            Object(NonMatching, "board/math.c"),
            Object(NonMatching, "board/camera.c"),
            Object(NonMatching, "board/player.c"),
            Object(NonMatching, "board/modeleff.c"),
            Object(NonMatching, "board/model.c"),
            Object(NonMatching, "board/window.c"),
            Object(NonMatching, "board/audio.c"),
            Object(NonMatching, "board/comchoice.c"),
            Object(NonMatching, "board/scroll.c"),
            Object(NonMatching, "board/masu.c"),
            Object(NonMatching, "board/coin.c"),
            Object(NonMatching, "board/star.c"),
            Object(NonMatching, "board/padall.c"),
            Object(NonMatching, "board/sai.c"),
            Object(NonMatching, "board/status.c"),
            Object(NonMatching, "board/opening.c"),
            Object(NonMatching, "board/pause.c"),
            Object(NonMatching, "board/tutorial.c"),
            Object(NonMatching, "board/capselect.c"),
            Object(NonMatching, "board/capitem.c"),
            Object(NonMatching, "board/capmasu.c"),
            Object(NonMatching, "board/captrap.c"),
            Object(NonMatching, "board/capspecial.c"),
            Object(NonMatching, "board/capevent.c"),
            Object(NonMatching, "board/capsule.c"),
            Object(NonMatching, "board/capmain.c"),
            Object(NonMatching, "board/shopevent.c"),
            Object(NonMatching, "board/guide.c"),
            Object(NonMatching, "board/branch.c"),
            Object(NonMatching, "board/mgcall.c"),
            Object(NonMatching, "board/effectold.c"),
            Object(NonMatching, "board/effect.c"),
            Object(NonMatching, "board/pauseconfig.c"),
            Object(NonMatching, "board/gate.c"),
            Object(NonMatching, "board/last5.c"),
            Object(NonMatching, "board/telop.c"),
            Object(NonMatching, "board/wipe.c"),
            Object(NonMatching, "board/single.c"),
            Object(NonMatching, "board/malloc.c"),
        ],
    },
    {
        "lib": "libhu",
        "mw_version": config.linker_version,
        "cflags": cflags_libhu,
        "host": False,
        "objects": [
            Object(NonMatching, "libhu/setvf.c"),
            Object(NonMatching, "libhu/subvf.c"),
        ],
    },
    {
        "lib": "msm",
        "mw_version": "GC/1.2.5",
        "cflags": cflags_msm,
        "host": False,
        "objects": [
            Object(NonMatching, "msm/msmsys.c"),
            Object(NonMatching, "msm/msmmem.c"),
            Object(NonMatching, "msm/msmfio.c"),
            Object(NonMatching, "msm/msmmus.c"),
            Object(NonMatching, "msm/msmse.c"),
            Object(NonMatching, "msm/msmstream.c"),
        ],
    },
    {
        "lib": "REL",
        "mw_version": "GC/1.3.2",
        "cflags": cflags_rel,
        "host": True,
        "objects": [
            Object(Matching, "REL/executor.c"),  # shared by every REL's splits
            Object(Matching, "REL/executor_b.c", cflags=cflags_rel_opt),  # for optimized RELs
            Object(Matching, "REL/executor_c.c", cflags=cflags_rel_opt),  # for the C++ engine RELs
        ],
    },
    Rel(
        "m778Dll",  # Minigame "rollbar" (m778)
        objects=[
            Object(Matching, "REL/m778Dll/main.c"),
            Object(
                Matching,
                "REL/m778Dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m785Dll",  # Minigame m785
        objects=[
            Object(NonMatching, "REL/m785Dll/main.c"),
            Object(
                Matching,
                "REL/m785Dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m705dll",  # Minigame m705
        objects=[
            Object(Matching, "REL/m705dll/main.c"),
            Object(
                Matching,
                "REL/m705dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m707Dll",  # Minigame m707
        objects=[
            Object(NonMatching, "REL/m707Dll/main.c"),
            Object(Matching, "REL/m707Dll/camera.c"),
            Object(Matching, "REL/m707Dll/stage.c"),
            Object(Matching, "REL/m707Dll/ball.c"),
            Object(NonMatching, "REL/m707Dll/player.c"),
            Object(Matching, "REL/m707Dll/group.c"),
            Object(
                Matching,
                "REL/m707Dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m757dll",  # Minigame m757
        objects=[
            Object(Matching, "REL/m757dll/main.c"),
            Object(Matching, "REL/m757dll/game.c"),
            Object(
                Matching,
                "REL/m757dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m789Dll",  # Minigame m789
        objects=[
            Object(Matching, "REL/m789Dll/main.c", cflags=cflags_rel_opt),
            Object(Matching, "REL/m789Dll/player.c", cflags=cflags_rel_opt),
            Object(Matching, "REL/m789Dll/camera.c"),
            Object(Matching, "REL/m789Dll/stage.c"),
            Object(Matching, "REL/m789Dll/light.c"),
            Object(Matching, "REL/m789Dll/prop.c", cflags=cflags_rel_opt),
            Object(Matching, "REL/m789Dll/effect.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m789Dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
                cflags=cflags_rel,
            ),
        ],
    ),
    Rel(
        "m746dll",  # Minigame m746
        objects=[
            Object(Matching, "REL/m746dll/main.c"),
            Object(NonMatching, "REL/m746dll/game.c"),
            Object(
                Matching,
                "REL/m746dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m715dll",  # Minigame m715
        objects=[
            Object(NonMatching, "REL/m715dll/main.c", extra_cflags=["-inline auto"]),
            Object(
                Matching,
                "REL/m715dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m780Dll",  # Minigame m780
        objects=[
            Object(Matching, "REL/m780Dll/main.c", extra_cflags=["-inline auto"]),
            Object(NonMatching, "REL/m780Dll/sub.c", extra_cflags=["-inline auto"]),
            Object(
                Matching,
                "REL/m780Dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m760dll",  # Minigame m760
        objects=[
            Object(NonMatching, "REL/m760dll/main.c"),
            Object(
                Matching,
                "REL/m760dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m710Dll",  # Minigame m710
        objects=[
            Object(NonMatching, "REL/m710Dll/main.c", cflags=cflags_rel_opt, extra_cflags=["-inline auto"]),
            Object(NonMatching, "REL/m710Dll/group.c", cflags=cflags_rel_opt, extra_cflags=["-inline auto"]),
            Object(Matching, "REL/m710Dll/effect.c"),
            Object(Matching, "REL/m710Dll/sub.c", cflags=cflags_rel_opt),
            Object(Matching, "REL/m710Dll/stage.c", cflags=cflags_rel_opt),
            Object(NonMatching, "REL/m710Dll/prop.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m710Dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m703Dll",  # Minigame m703
        objects=[
            Object(NonMatching, "REL/m703Dll/main.c"),
            Object(Matching, "REL/m703Dll/frame.c"),
            Object(
                Matching,
                "REL/m703Dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m762dll",  # Minigame m762
        objects=[
            Object(NonMatching, "REL/m762dll/main.c"),
            Object(
                Matching,
                "REL/m762dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m712dll",  # Minigame m712
        objects=[
            Object(NonMatching, "REL/m712dll/main.c"),
            Object(NonMatching, "REL/m712dll/sub1.c"),
            Object(NonMatching, "REL/m712dll/sub2.c"),
            Object(NonMatching, "REL/m712dll/sub3.c"),
            Object(NonMatching, "REL/m712dll/sub4.c"),
            Object(Matching, "REL/m712dll/sub5.c"),
            Object(
                Matching,
                "REL/m712dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m758dll",  # Minigame m758
        objects=[
            Object(Matching, "REL/m758dll/main.c"),
            Object(Matching, "REL/m758dll/game.c"),
            Object(
                Matching,
                "REL/m758dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m736dll",  # Minigame m736
        objects=[
            Object(NonMatching, "REL/m736dll/main.c"),
            Object(
                Matching,
                "REL/m736dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m740dll",  # Minigame m740
        objects=[
            Object(Matching, "REL/m740dll/main.c"),
            Object(NonMatching, "REL/m740dll/game.c"),
            Object(
                Matching,
                "REL/m740dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m791dll",  # Minigame m791
        objects=[
            Object(Matching, "REL/m791dll/main.c"),
            Object(Matching, "REL/m791dll/player.c"),
            Object(Matching, "REL/m791dll/button.c"),
            Object(Matching, "REL/m791dll/effect.c"),
            Object(Matching, "REL/m791dll/map.c"),
            Object(Matching, "REL/m791dll/camera.c"),
            Object(Matching, "REL/m791dll/game.c"),
            Object(
                Matching,
                "REL/m791dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m728dll",  # Minigame m728
        objects=[
            Object(NonMatching, "REL/m728dll/main.c"),
            Object(
                Matching,
                "REL/m728dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m755dll",  # Minigame m755
        objects=[
            Object(Matching, "REL/m755dll/main.c"),
            Object(
                Matching,
                "REL/m755dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m743dll",  # Minigame m743
        objects=[
            Object(Matching, "REL/m743dll/main.c"),
            Object(Matching, "REL/m743dll/cpu.c"),
            Object(
                Matching,
                "REL/m743dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m719Dll",  # Minigame m719
        objects=[
            Object(NonMatching, "REL/m719Dll/main.c"),
            Object(Matching, "REL/m719Dll/effect.c"),
            Object(Matching, "REL/m719Dll/stage.c"),
            Object(NonMatching, "REL/m719Dll/vehicle.c"),
            Object(
                Matching,
                "REL/m719Dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m734dll",  # Minigame m734
        objects=[
            Object(Matching, "REL/m734dll/main.c"),
            Object(NonMatching, "REL/m734dll/game.c"),
            Object(
                Matching,
                "REL/m734dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m721dll",  # Minigame m721
        objects=[
            Object(Matching, "REL/m721dll/main.c"),
            Object(Matching, "REL/m721dll/com.c"),
            Object(
                Matching,
                "REL/m721dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m788dll",  # Minigame m788
        objects=[
            Object(Matching, "REL/m788dll/main.c"),
            Object(Matching, "REL/m788dll/fb.c"),
            Object(
                Matching,
                "REL/m788dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m714dll",  # Minigame m714
        objects=[
            Object(Matching, "REL/m714dll/main.c"),
            Object(Matching, "REL/m714dll/game.c"),
            Object(
                Matching,
                "REL/m714dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m787dll",  # Minigame m787
        objects=[
            Object(Matching, "REL/m787dll/main.c"),
            Object(
                Matching,
                "REL/m787dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m764dll",  # Minigame m764
        objects=[
            Object(Matching, "REL/m764dll/main.c"),
            Object(Matching, "REL/m764dll/hit.c"),
            Object(NonMatching, "REL/m764dll/effect.c"),
            Object(Matching, "REL/m764dll/stage.c"),
            Object(Matching, "REL/m764dll/camera.c"),
            Object(NonMatching, "REL/m764dll/player.c"),
            Object(NonMatching, "REL/m764dll/chara.c"),
            Object(NonMatching, "REL/m764dll/cpu.c"),
            Object(Matching, "REL/m764dll/object.c"),
            Object(Matching, "REL/m764dll/intro.c"),
            Object(Matching, "REL/m764dll/result.c"),
            Object(
                Matching,
                "REL/m764dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m768dll",  # Minigame m768
        objects=[
            Object(Matching, "REL/m768dll/main.c"),
            Object(Matching, "REL/m768dll/stage.c"),
            Object(Matching, "REL/m768dll/model.c"),
            Object(Matching, "REL/m768dll/camera.c"),
            Object(NonMatching, "REL/m768dll/player.c"),
            Object(Matching, "REL/m768dll/com.c"),
            Object(Matching, "REL/m768dll/object.c"),
            Object(Matching, "REL/m768dll/event.c"),
            Object(Matching, "REL/m768dll/chara.c"),
            Object(NonMatching, "REL/m768dll/effect.c"),
            Object(
                Matching,
                "REL/m768dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m744Dll",  # Minigame m744
        objects=[
            Object(NonMatching, "REL/m744Dll/main.c"),
            Object(Matching, "REL/m744Dll/player.c"),
            Object(Matching, "REL/m744Dll/spline.c"),
            Object(Matching, "REL/m744Dll/collision.c"),
            Object(Matching, "REL/m744Dll/camera.c", extra_cflags=["-inline auto"]),
            Object(Matching, "REL/m744Dll/mem.c"),
            Object(Matching, "REL/m744Dll/effect.c"),
            Object(Matching, "REL/m744Dll/effect2.c"),
            Object(Matching, "REL/m744Dll/effect3.c"),
            Object(
                Matching,
                "REL/m744Dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m729dll",  # Minigame m729
        objects=[
            Object(NonMatching, "REL/m729dll/main.c"),
            Object(Matching, "REL/m729dll/com.c", extra_cflags=["-inline auto"]),
            Object(
                Matching,
                "REL/m729dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m767dll",  # Minigame m767
        objects=[
            Object(Matching, "REL/m767dll/main.c"),
            Object(Matching, "REL/m767dll/hit.c"),
            Object(Matching, "REL/m767dll/stage.c"),
            Object(Matching, "REL/m767dll/model.c"),
            Object(Matching, "REL/m767dll/camera.c"),
            Object(NonMatching, "REL/m767dll/d.c"),
            Object(Matching, "REL/m767dll/e.c"),
            Object(Matching, "REL/m767dll/f.c"),
            Object(NonMatching, "REL/m767dll/effect.c"),
            Object(Matching, "REL/m767dll/event.c"),
            Object(Matching, "REL/m767dll/chara.c"),
            Object(
                Matching,
                "REL/m767dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m790dll",  # Minigame m790
        objects=[
            Object(NonMatching, "REL/m790dll/main.c"),
            Object(
                Matching,
                "REL/m790dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m773Dll",  # Minigame m773
        objects=[
            Object(Matching, "REL/m773Dll/main.c"),
            Object(Matching, "REL/m773Dll/b.c"),
            Object(NonMatching, "REL/m773Dll/player.c"),
            Object(NonMatching, "REL/m773Dll/stageobj.c", extra_cflags=["-inline auto"]),
            Object(Matching, "REL/m773Dll/effect.c"),
            Object(Matching, "REL/m773Dll/colman.c"),
            Object(
                Matching,
                "REL/m773Dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m738Dll",  # Minigame m738
        objects=[
            Object(Matching, "REL/m738Dll/main.c"),
            Object(NonMatching, "REL/m738Dll/b.c"),
            Object(NonMatching, "REL/m738Dll/c.c"),
            Object(Matching, "REL/m738Dll/d.c"),
            Object(Matching, "REL/m738Dll/e.c"),
            Object(NonMatching, "REL/m738Dll/f.c"),
            Object(Matching, "REL/m738Dll/g.c"),
            Object(
                Matching,
                "REL/m738Dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m770Dll",  # Minigame m770
        objects=[
            Object(Matching, "REL/m770Dll/main.c"),
            Object(Matching, "REL/m770Dll/b.c"),
            Object(Matching, "REL/m770Dll/c.c"),
            Object(Matching, "REL/m770Dll/d.c"),
            Object(Matching, "REL/m770Dll/e.c"),
            Object(Matching, "REL/m770Dll/f.c"),
            Object(
                Matching,
                "REL/m770Dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m769Dll",  # Minigame m769
        objects=[
            Object(Matching, "REL/m769Dll/main.c"),
            Object(Matching, "REL/m769Dll/b.c"),
            Object(Matching, "REL/m769Dll/c.c"),
            Object(Matching, "REL/m769Dll/d.c"),
            Object(Matching, "REL/m769Dll/e.c"),
            Object(Matching, "REL/m769Dll/f.c"),
            Object(Matching, "REL/m769Dll/g.c"),
            Object(Matching, "REL/m769Dll/h.c"),
            Object(
                Matching,
                "REL/m769Dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m774Dll",  # Minigame m774
        objects=[
            Object(Matching, "REL/m774Dll/main.c"),
            Object(Matching, "REL/m774Dll/b.c"),
            Object(Matching, "REL/m774Dll/c.c"),
            Object(NonMatching, "REL/m774Dll/d.c"),
            Object(Matching, "REL/m774Dll/e.c"),
            Object(Matching, "REL/m774Dll/f.c"),
            Object(
                Matching,
                "REL/m774Dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m771Dll",  # Minigame m771
        objects=[
            Object(Matching, "REL/m771Dll/main.c"),
            Object(Matching, "REL/m771Dll/b.c"),
            Object(Matching, "REL/m771Dll/c.c"),
            Object(Matching, "REL/m771Dll/d.c"),
            Object(Matching, "REL/m771Dll/e.c"),
            Object(NonMatching, "REL/m771Dll/f.c"),
            Object(Matching, "REL/m771Dll/g.c"),
            Object(
                Matching,
                "REL/m771Dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m772Dll",  # Minigame m772
        objects=[
            Object(Matching, "REL/m772Dll/main.c"),
            Object(Matching, "REL/m772Dll/b.c"),
            Object(Matching, "REL/m772Dll/c.c"),
            Object(Matching, "REL/m772Dll/d.c"),
            Object(Matching, "REL/m772Dll/e.c"),
            Object(Matching, "REL/m772Dll/f.c"),
            Object(
                Matching,
                "REL/m772Dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m742Dll",  # Minigame m742
        objects=[
            Object(Matching, "REL/m742Dll/main.c"),
            Object(Matching, "REL/m742Dll/b.c"),
            Object(NonMatching, "REL/m742Dll/c.c"),
            Object(NonMatching, "REL/m742Dll/d.c"),
            Object(Matching, "REL/m742Dll/e.c"),
            Object(Matching, "REL/m742Dll/f.c"),
            Object(Matching, "REL/m742Dll/g.c"),
            Object(
                Matching,
                "REL/m742Dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m706Dll",  # Minigame m706
        objects=[
            Object(Matching, "REL/m706Dll/main.c"),
            Object(Matching, "REL/m706Dll/b.c"),
            Object(Matching, "REL/m706Dll/c.c"),
            Object(Matching, "REL/m706Dll/d.c"),
            Object(Matching, "REL/m706Dll/e.c"),
            Object(Matching, "REL/m706Dll/f.c"),
            Object(Matching, "REL/m706Dll/g.c"),
            Object(
                Matching,
                "REL/m706Dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m765dll",  # Minigame m765
        objects=[
            Object(Matching, "REL/m765dll/main.c"),
            Object(Matching, "REL/m765dll/hit.c"),
            Object(NonMatching, "REL/m765dll/c.c"),
            Object(NonMatching, "REL/m765dll/d.c"),
            Object(Matching, "REL/m765dll/camera.c"),
            Object(Matching, "REL/m765dll/f.c"),
            Object(NonMatching, "REL/m765dll/g.c"),
            Object(Matching, "REL/m765dll/result.c"),
            Object(Matching, "REL/m765dll/i.c"),
            Object(Matching, "REL/m765dll/j.c"),
            Object(NonMatching, "REL/m765dll/k.c"),
            Object(
                Matching,
                "REL/m765dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m766dll",  # Minigame m766
        objects=[
            Object(Matching, "REL/m766dll/main.c"),
            Object(Matching, "REL/m766dll/hit.c"),
            Object(Matching, "REL/m766dll/c.c"),
            Object(Matching, "REL/m766dll/model.c"),
            Object(Matching, "REL/m766dll/camera.c"),
            Object(NonMatching, "REL/m766dll/f.c"),
            Object(NonMatching, "REL/m766dll/g.c"),
            Object(NonMatching, "REL/m766dll/h.c"),
            Object(NonMatching, "REL/m766dll/event.c"),
            Object(Matching, "REL/m766dll/chara.c"),
            Object(NonMatching, "REL/m766dll/j.c"),
            Object(
                Matching,
                "REL/m766dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m763dll",  # Minigame m763
        objects=[
            Object(Matching, "REL/m763dll/main.c"),
            Object(Matching, "REL/m763dll/hit.c"),
            Object(Matching, "REL/m763dll/c.c"),
            Object(Matching, "REL/m763dll/player.c"),
            Object(NonMatching, "REL/m763dll/d.c"),
            Object(Matching, "REL/m763dll/camera.c"),
            Object(Matching, "REL/m763dll/e.c"),
            Object(Matching, "REL/m763dll/g.c"),
            Object(Matching, "REL/m763dll/h.c"),
            Object(Matching, "REL/m763dll/stage.c"),
            Object(NonMatching, "REL/m763dll/event.c"),
            Object(Matching, "REL/m763dll/chara.c"),
            Object(NonMatching, "REL/m763dll/j.c"),
            Object(
                Matching,
                "REL/m763dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m786dll",  # Minigame m786
        objects=[
            Object(NonMatching, "REL/m786dll/main.c", extra_cflags=["-inline auto"]),
            Object(Matching, "REL/m786dll/com.c"),
            Object(
                Matching,
                "REL/m786dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m776Dll",  # Minigame m776
        objects=[
            Object(NonMatching, "REL/m776Dll/main.c"),
            Object(
                Matching,
                "REL/m776Dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m754dll",  # Minigame m754
        objects=[
            Object(NonMatching, "REL/m754dll/main.c"),
            Object(NonMatching, "REL/m754dll/sub1.c"),
            Object(NonMatching, "REL/m754dll/sub2.c"),
            Object(NonMatching, "REL/m754dll/sub3.c"),
            Object(NonMatching, "REL/m754dll/sub4.c"),
            Object(Matching, "REL/m754dll/sub5.c"),
            Object(
                Matching,
                "REL/m754dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m733dll",  # Minigame m733
        objects=[
            Object(NonMatching, "REL/m733dll/main.c"),
            Object(Matching, "REL/m733dll/sub.c"),
            Object(
                Matching,
                "REL/m733dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m747dll",  # Minigame m747
        objects=[
            Object(NonMatching, "REL/m747dll/main.c"),
            Object(NonMatching, "REL/m747dll/sub1.c"),
            Object(Matching, "REL/m747dll/sub2.c"),
            Object(NonMatching, "REL/m747dll/sub3.c"),
            Object(NonMatching, "REL/m747dll/sub4.c"),
            Object(Matching, "REL/m747dll/sub5.c"),
            Object(
                Matching,
                "REL/m747dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m750dll",  # Minigame m750
        objects=[
            Object(NonMatching, "REL/m750dll/main.c"),
            Object(NonMatching, "REL/m750dll/sub1.c"),
            Object(NonMatching, "REL/m750dll/sub2.c"),
            Object(NonMatching, "REL/m750dll/sub3.c"),
            Object(NonMatching, "REL/m750dll/sub4.c"),
            Object(NonMatching, "REL/m750dll/sub5.c"),
            Object(NonMatching, "REL/m750dll/sub6.c"),
            Object(Matching, "REL/m750dll/sub7.c"),
            Object(
                Matching,
                "REL/m750dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m713dll",  # Minigame m713
        objects=[
            Object(NonMatching, "REL/m713dll/main.c"),
            Object(NonMatching, "REL/m713dll/sub1.c"),
            Object(NonMatching, "REL/m713dll/sub2.c"),
            Object(NonMatching, "REL/m713dll/sub3.c"),
            Object(NonMatching, "REL/m713dll/sub4.c"),
            Object(NonMatching, "REL/m713dll/sub5.c"),
            Object(NonMatching, "REL/m713dll/sub6.c"),
            Object(Matching, "REL/m713dll/sub7.c"),
            Object(
                Matching,
                "REL/m713dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m724dll",  # Minigame m724
        objects=[
            Object(NonMatching, "REL/m724dll/main.c"),
            Object(Matching, "REL/m724dll/sub1.c"),
            Object(NonMatching, "REL/m724dll/sub2.c"),
            Object(Matching, "REL/m724dll/sub3.c"),
            Object(NonMatching, "REL/m724dll/sub4.c"),
            Object(NonMatching, "REL/m724dll/sub5.c"),
            Object(NonMatching, "REL/m724dll/sub6.c"),
            Object(Matching, "REL/m724dll/sub7.c"),
            Object(
                Matching,
                "REL/m724dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m717dll",  # Minigame
        objects=[
            Object(NonMatching, "REL/m717dll/main.c"),
            Object(Matching, "REL/m717dll/sub1.c"),
            Object(NonMatching, "REL/m717dll/sub2.c"),
            Object(NonMatching, "REL/m717dll/sub3.c"),
            Object(Matching, "REL/m717dll/sub4.c"),
            Object(NonMatching, "REL/m717dll/sub5.c"),
            Object(Matching, "REL/m717dll/sub6.c"),
            Object(
                Matching,
                "REL/m717dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m723dll",  # Minigame m723
        objects=[
            Object(NonMatching, "REL/m723dll/main.c"),
            Object(Matching, "REL/m723dll/sub1.c"),
            Object(NonMatching, "REL/m723dll/sub2.c"),
            Object(Matching, "REL/m723dll/sub3.c"),
            Object(NonMatching, "REL/m723dll/sub4.c"),
            Object(NonMatching, "REL/m723dll/sub5.c"),
            Object(NonMatching, "REL/m723dll/sub6.c"),
            Object(NonMatching, "REL/m723dll/sub7.c"),
            Object(NonMatching, "REL/m723dll/sub8.c"),
            Object(Matching, "REL/m723dll/sub9.c"),
            Object(
                Matching,
                "REL/m723dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m704dll",  # Minigame m704
        objects=[
            Object(NonMatching, "REL/m704dll/main.c"),
            Object(Matching, "REL/m704dll/sub1.c"),
            Object(NonMatching, "REL/m704dll/sub2.c"),
            Object(NonMatching, "REL/m704dll/sub3.c"),
            Object(NonMatching, "REL/m704dll/sub4.c"),
            Object(NonMatching, "REL/m704dll/dust.c"),
            Object(NonMatching, "REL/m704dll/sub5.c"),
            Object(Matching, "REL/m704dll/sub6.c"),
            Object(NonMatching, "REL/m704dll/sub7.c"),
            Object(Matching, "REL/m704dll/sub8.c"),
            Object(
                Matching,
                "REL/m704dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
    Rel(
        "m702DLL",  # Minigame m702
        objects=[
            Object(NonMatching, "REL/m702DLL/game.c"),
            Object(NonMatching, "REL/m702DLL/lib.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m702DLL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
            Object(NonMatching, "REL/m702DLL/math.c"),
            Object(NonMatching, "REL/m702DLL/post.c"),
        ],
    ),
    Rel(
        "m782DLL",  # Minigame m782
        objects=[
            Object(NonMatching, "REL/m782DLL/game.c"),
            Object(NonMatching, "REL/m782DLL/lib.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m782DLL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
            Object(NonMatching, "REL/m782DLL/scorebox.c"),
            Object(NonMatching, "REL/m782DLL/post.c"),
        ],
    ),
    Rel(
        "m701DLL",  # Minigame m701
        objects=[
            Object(NonMatching, "REL/m701DLL/game.c"),
            Object(NonMatching, "REL/m701DLL/lib.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m701DLL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
            Object(NonMatching, "REL/m701DLL/scorebox.c"),
            Object(NonMatching, "REL/m701DLL/post.c"),
        ],
    ),
    Rel(
        "m716DLL",  # Minigame m716
        objects=[
            Object(NonMatching, "REL/m716DLL/game.c"),
            Object(NonMatching, "REL/m716DLL/lib.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m716DLL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
            Object(NonMatching, "REL/m716DLL/post.c"),
        ],
    ),
    Rel(
        "m731DLL",  # Minigame m731
        objects=[
            Object(NonMatching, "REL/m731DLL/game.c"),
            Object(NonMatching, "REL/m731DLL/lib.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m731DLL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
            Object(NonMatching, "REL/m731DLL/post.c"),
        ],
    ),
    Rel(
        "m720DLL",  # Minigame m720
        objects=[
            Object(NonMatching, "REL/m720DLL/game.c"),
            Object(NonMatching, "REL/m720DLL/lib.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m720DLL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
            Object(NonMatching, "REL/m720DLL/post.c"),
        ],
    ),
    Rel(
        "m749DLL",  # Minigame m749
        objects=[
            Object(NonMatching, "REL/m749DLL/game.c"),
            Object(NonMatching, "REL/m749DLL/lib.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m749DLL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
            Object(NonMatching, "REL/m749DLL/scorebox.c"),
            Object(NonMatching, "REL/m749DLL/post.c"),
        ],
    ),
    Rel(
        "m752DLL",  # Minigame m752
        objects=[
            Object(NonMatching, "REL/m752DLL/game.c"),
            Object(NonMatching, "REL/m752DLL/lib.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m752DLL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
            Object(NonMatching, "REL/m752DLL/scorebox.c"),
            Object(NonMatching, "REL/m752DLL/post.c"),
        ],
    ),
    Rel(
        "m735DLL",  # Minigame m735
        objects=[
            Object(NonMatching, "REL/m735DLL/game.c"),
            Object(NonMatching, "REL/m735DLL/lib.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m735DLL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
            Object(NonMatching, "REL/m735DLL/scorebox.c"),
            Object(NonMatching, "REL/m735DLL/post.c"),
        ],
    ),
    Rel(
        "m756DLL",  # Minigame m756
        objects=[
            Object(NonMatching, "REL/m756DLL/game.c"),
            Object(NonMatching, "REL/m756DLL/lib.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m756DLL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
            Object(NonMatching, "REL/m756DLL/scorebox.c"),
            Object(NonMatching, "REL/m756DLL/post.c"),
        ],
    ),
    Rel(
        "m711DLL",  # Minigame m711
        objects=[
            Object(NonMatching, "REL/m711DLL/game.c"),
            Object(NonMatching, "REL/m711DLL/lib.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m711DLL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
            Object(NonMatching, "REL/m711DLL/scorebox.c"),
            Object(NonMatching, "REL/m711DLL/post.c"),
        ],
    ),
    Rel(
        "m784DLL",  # Minigame m784
        objects=[
            Object(NonMatching, "REL/m784DLL/game.c"),
            Object(NonMatching, "REL/m784DLL/lib.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m784DLL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
            Object(NonMatching, "REL/m784DLL/post.c"),
        ],
    ),
    Rel(
        "m777DLL",  # Minigame m777
        objects=[
            Object(NonMatching, "REL/m777DLL/game.c"),
            Object(NonMatching, "REL/m777DLL/lib.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m777DLL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
            Object(NonMatching, "REL/m777DLL/scorebox.c"),
            Object(NonMatching, "REL/m777DLL/post.c"),
        ],
    ),
    Rel(
        "m708DLL",  # Minigame m708
        objects=[
            Object(NonMatching, "REL/m708DLL/game.c"),
            Object(NonMatching, "REL/m708DLL/lib.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m708DLL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
            Object(NonMatching, "REL/m708DLL/shadow.c"),
            Object(NonMatching, "REL/m708DLL/scorebox.c"),
            Object(NonMatching, "REL/m708DLL/sub1.c"),
            Object(NonMatching, "REL/m708DLL/post.c"),
            Object(NonMatching, "REL/m708DLL/sub2.c"),
            Object(NonMatching, "REL/m708DLL/thread.c"),
        ],
    ),
    Rel(
        "m741DLL",  # Minigame m741
        objects=[
            Object(NonMatching, "REL/m741DLL/game.c"),
            Object(NonMatching, "REL/m741DLL/lib.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m741DLL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
            Object(NonMatching, "REL/m741DLL/shadow.c"),
            Object(NonMatching, "REL/m741DLL/scorebox.c"),
            Object(NonMatching, "REL/m741DLL/post.c"),
            Object(NonMatching, "REL/m741DLL/thread.c"),
        ],
    ),
    Rel(
        "m779DLL",  # Minigame m779
        objects=[
            Object(NonMatching, "REL/m779DLL/game.c"),
            Object(NonMatching, "REL/m779DLL/lib.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m779DLL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
            Object(NonMatching, "REL/m779DLL/shadow.c"),
            Object(NonMatching, "REL/m779DLL/scorebox.c"),
            Object(NonMatching, "REL/m779DLL/sub1.c"),
            Object(NonMatching, "REL/m779DLL/post.c"),
            Object(NonMatching, "REL/m779DLL/sub2.c"),
            Object(NonMatching, "REL/m779DLL/thread.c"),
        ],
    ),
    Rel(
        "m781DLL",  # Minigame m781
        objects=[
            Object(NonMatching, "REL/m781DLL/game.c"),
            Object(NonMatching, "REL/m781DLL/lib.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m781DLL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
            Object(NonMatching, "REL/m781DLL/scorebox.c"),
            Object(NonMatching, "REL/m781DLL/post.c"),
        ],
    ),
    Rel(
        "m783DLL",  # Minigame m783
        objects=[
            Object(NonMatching, "REL/m783DLL/game.c"),
            Object(NonMatching, "REL/m783DLL/lib.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m783DLL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
            Object(NonMatching, "REL/m783DLL/math.c"),
            Object(NonMatching, "REL/m783DLL/post.c"),
        ],
    ),
    Rel(
        "m748DLL",  # Minigame m748
        objects=[
            Object(NonMatching, "REL/m748DLL/game.c"),
            Object(NonMatching, "REL/m748DLL/lib.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m748DLL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
            Object(NonMatching, "REL/m748DLL/post.c"),
        ],
    ),
    Rel(
        "m732DLL",  # Minigame m732
        objects=[
            Object(NonMatching, "REL/m732DLL/game.c"),
            Object(NonMatching, "REL/m732DLL/lib.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m732DLL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
            Object(NonMatching, "REL/m732DLL/post.c"),
        ],
    ),
    Rel(
        "m727DLL",  # Minigame m727
        objects=[
            Object(NonMatching, "REL/m727DLL/game.c"),
            Object(NonMatching, "REL/m727DLL/lib.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m727DLL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
            Object(NonMatching, "REL/m727DLL/scorebox.c"),
            Object(NonMatching, "REL/m727DLL/post.c"),
        ],
    ),
    Rel(
        "m726DLL",  # Minigame m726
        objects=[
            Object(NonMatching, "REL/m726DLL/game.c"),
            Object(NonMatching, "REL/m726DLL/lib.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m726DLL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
            Object(NonMatching, "REL/m726DLL/post.c"),
        ],
    ),
    Rel(
        "m709DLL",  # Minigame m709
        objects=[
            Object(NonMatching, "REL/m709DLL/game.c"),
            Object(NonMatching, "REL/m709DLL/lib.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m709DLL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
            Object(NonMatching, "REL/m709DLL/post.c"),
        ],
    ),
    Rel(
        "m761DLL",  # Minigame m761
        objects=[
            Object(NonMatching, "REL/m761DLL/game.c"),
            Object(NonMatching, "REL/m761DLL/lib.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m761DLL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
            Object(NonMatching, "REL/m761DLL/post.c"),
        ],
    ),
    Rel(
        "m722DLL",  # Minigame m722
        objects=[
            Object(NonMatching, "REL/m722DLL/game.c"),
            Object(NonMatching, "REL/m722DLL/lib.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m722DLL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
            Object(NonMatching, "REL/m722DLL/shadow.c"),
            Object(NonMatching, "REL/m722DLL/math.c"),
            Object(NonMatching, "REL/m722DLL/post.c"),
        ],
    ),
    Rel(
        "m725DLL",  # Minigame m725
        objects=[
            Object(NonMatching, "REL/m725DLL/game.c"),
            Object(NonMatching, "REL/m725DLL/lib.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m725DLL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
            Object(NonMatching, "REL/m725DLL/shadow.c"),
            Object(NonMatching, "REL/m725DLL/scorebox.c"),
            Object(NonMatching, "REL/m725DLL/sub1.c"),
            Object(NonMatching, "REL/m725DLL/post.c"),
            Object(NonMatching, "REL/m725DLL/sub2.c"),
            Object(NonMatching, "REL/m725DLL/thread.c"),
        ],
    ),
    Rel(
        "m753DLL",  # Minigame m753
        objects=[
            Object(NonMatching, "REL/m753DLL/game.c"),
            Object(NonMatching, "REL/m753DLL/lib.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m753DLL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
            Object(NonMatching, "REL/m753DLL/post.c"),
        ],
    ),
    Rel(
        "m751DLL",  # Minigame m751
        objects=[
            Object(NonMatching, "REL/m751DLL/game.c"),
            Object(NonMatching, "REL/m751DLL/lib.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m751DLL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
            Object(NonMatching, "REL/m751DLL/post.c"),
        ],
    ),
    Rel(
        "m737DLL",  # Minigame m737
        objects=[
            Object(NonMatching, "REL/m737DLL/game.c"),
            Object(NonMatching, "REL/m737DLL/lib.c", cflags=cflags_rel_opt),
            Object(
                Matching,
                "REL/m737DLL/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
            Object(NonMatching, "REL/m737DLL/scorebox.c"),
            Object(NonMatching, "REL/m737DLL/sub1.c"),
            Object(NonMatching, "REL/m737DLL/post.c"),
            Object(NonMatching, "REL/m737DLL/sub2.c"),
            Object(NonMatching, "REL/m737DLL/thread.c"),
        ],
    ),
    Rel(
        "m775dll",  # Minigame m775
        objects=[
            Object(NonMatching, "REL/m775dll/main.c"),
            Object(
                Matching,
                "REL/m775dll/runtime.c",
                source="Runtime.PPCEABI.H/runtime.c",
                mw_version=config.linker_version,
            ),
        ],
    ),
]


# Optional callback to adjust link order. This can be used to add, remove, or reorder objects.
# This is called once per module, with the module ID and the current link order.
#
# For example, this adds "dummy.c" to the end of the DOL link order if configured with --non-matching.
# "dummy.c" *must* be configured as a Matching (or Equivalent) object in order to be linked.
def link_order_callback(module_id: int, objects: List[str]) -> List[str]:
    # Don't modify the link order for matching builds
    if not config.non_matching:
        return objects
    if module_id == 0:  # DOL
        return objects + ["dummy.c"]
    return objects

# Uncomment to enable the link order callback.
# config.link_order_callback = link_order_callback


# Optional extra categories for progress tracking
# Adjust as desired for your project
config.progress_categories = [
    ProgressCategory("game", "Game Code"),
    ProgressCategory("sdk", "SDK Code"),
]
config.progress_each_module = args.verbose

if args.mode == "configure":
    # Write build.ninja and objdiff.json
    generate_build(config)
elif args.mode == "progress":
    # Print progress and write progress.json
    calculate_progress(config)
else:
    sys.exit("Unknown mode: " + args.mode)
