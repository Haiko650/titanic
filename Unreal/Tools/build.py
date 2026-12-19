"""Build the native game on a licensed UE 5.7 Windows or Linux host.

Reads the prepared archive or exports the sibling web project. Never installs the
engine, accepts agreements, publishes, uploads or signs for distribution.
"""
import argparse
import json
import os
from pathlib import Path
import platform
import shutil
import subprocess
import sys
import time
import zipfile

ROOT = Path(__file__).resolve().parents[1]
PROJECT = ROOT / "TitanicMobile.uproject"
DATA = ROOT / "BuildData"


def prepared():
    report = json.loads((DATA / "Report.json").read_text(encoding="utf-8"))
    count = int((DATA / "Count.txt").read_text())
    if count != len(report["chunks"]) or count < 1:
        raise ValueError("Part count mismatch")
    if len(report["stops"]) != 43 or not (DATA / "ShipPlan.inl").is_file():
        raise ValueError("Missing or incomplete ShipPlan")
    for number, chunk in enumerate(report["chunks"]):
        for level, faces in enumerate(chunk[9:11]):
            file = DATA / f"S{number}_{level}.mesh"
            if not faces:
                if file.exists():
                    raise ValueError(f"Stale {file.name}")
                continue
            with file.open("rb") as stream:
                if (stream.read(4) != b"RMS2" or int.from_bytes(stream.read(4), "little") != faces
                        or file.stat().st_size != 8 + 192 * faces):
                    raise ValueError(f"Bad mesh {file.name}")
    for name in ("Atlas", "Wood", "Steel", "Noise"):
        path = DATA / (name + ".bgra")
        with path.open("rb") as stream:
            w = int.from_bytes(stream.read(4), "little")
            h = int.from_bytes(stream.read(4), "little")
            if not (0 < w <= 2048 and 0 < h <= 2048 and path.stat().st_size == 8 + w*h*4):
                raise ValueError(f"Bad texture {path.name}")
    print(f"Verified the input for {count} static meshes", flush=True)
    return count


def verify_apk(apk):
    with zipfile.ZipFile(apk) as z:
        names = set(z.namelist())
        if "AndroidManifest.xml" not in names or "lib/arm64-v8a/libUnreal.so" not in names:
            raise ValueError(f"{apk.name} has no ARM64 Unreal payload")
        if not any(n.startswith("assets/") and n.endswith((".obb.png", ".pak", ".ucas", ".obb"))
                   for n in names):
            raise ValueError(f"{apk.name} has no packaged game data")
        bad = z.testzip()
        if bad:
            raise ValueError(f"Invalid entry {bad}")
    print(f"Android test build ready: {apk}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--ue", default=os.environ.get("UE_ROOT"), help="UE_5.7 folder containing Engine")
    parser.add_argument("--prepared", action="store_true", help="use prepared BuildData without Node.js")
    parser.add_argument("--check", action="store_true", help="verify the inputs only, no UE installation needed")
    parser.add_argument("--editor-only", action="store_true", help="build the editor module and bake, then stop")
    parser.add_argument("--plan", action="store_true", help="print build commands without running them")
    args = parser.parse_args()
    if args.check:
        prepared()
        return
    if not args.ue:
        parser.error("Set UE_ROOT or pass --ue with an installed UE 5.7 root")
    windows = platform.system() == "Windows"
    if not windows and platform.system() != "Linux":
        parser.error("This script supports Windows and Linux x86_64 hosts")
    host = "Win64" if windows else "Linux"
    engine = Path(args.ue).expanduser().resolve() / "Engine"
    scripts = engine / "Build" / "BatchFiles"
    build = scripts / ("Build.bat" if windows else "Linux/Build.sh")
    editor = engine / "Binaries" / host / ("UnrealEditor-Cmd.exe" if windows else "UnrealEditor")
    runuat = scripts / ("RunUAT.bat" if windows else "RunUAT.sh")
    if not args.plan:
        v = json.loads((engine / "Build" / "Build.version").read_text(encoding="utf-8-sig"))
        if (v["MajorVersion"], v["MinorVersion"]) != (5, 7):
            raise ValueError("Expected UE 5.7")
        for tool in (build, editor) if args.editor_only else (build, editor, runuat):
            if not tool.is_file():
                raise FileNotFoundError(tool)

    def run(*cmd):
        cmd = [str(x) for x in cmd]
        print(subprocess.list2cmdline(cmd), flush=True)
        if not args.plan:
            subprocess.run(cmd, check=True, cwd=ROOT)

    if not args.prepared:
        npm = "npm.cmd" if windows else "npm"
        run(shutil.which(npm) or npm, "ci", "--ignore-scripts", "--no-audit", "--no-fund")
        run("node", "Tools/export.cjs")
        run("node", "Tests/assets.cjs")
    if not args.plan:
        count = prepared()
    run(build, "TitanicMobileEditor", host, "Development", f"-Project={PROJECT}",
        "-WaitMutex", "-NoHotReloadFromIDE")
    run(editor, PROJECT, "-run=ShipBake", "-unattended", "-nop4", "-nosplash",
        "-stdout", "-FullStdOutLogOutput", "-AllowCommandletRendering")
    if not args.plan:
        ship = ROOT / "Content" / "Ship"
        required = ["M_Ship", "M_Openwork", "M_Ocean", "T_Atlas", "T_Steel", "T_Wood", "T_Noise"]
        for name in required + [f"S{i}" for i in range(count)]:
            if not (ship / f"{name}.uasset").is_file():
                raise FileNotFoundError(f"Missing generated package {name}")
    if args.editor_only:
        return
    archive = ROOT / "LocalBuilds" / "Android" / time.strftime("%Y%m%d-%H%M%S")
    run(runuat, "BuildCookRun", f"-project={PROJECT}", "-nop4", "-platform=Android",
        "-cookflavor=ASTC", "-clientconfig=Development", "-build", "-cook",
        "-map=/Engine/Maps/Entry", "-stage", "-pak", "-iostore", "-package",
        "-archive", f"-archivedirectory={archive}", "-utf8output", "-unattended")
    if not args.plan:
        apks = [p for p in archive.rglob("*.apk") if "titanicmobile" in p.name.lower()]
        if not apks:
            raise FileNotFoundError(f"No TitanicMobile APK in {archive}")
        for apk in apks:
            verify_apk(apk)


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError, zipfile.BadZipFile) as exc:
        sys.exit(f"Build failed: {exc}")
