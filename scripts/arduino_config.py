"""Generate machine-specific Arduino CLI and VS Code files in .build/."""

import json
import os
from pathlib import Path
import sys


def write_json(path, value):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(value, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")


def cli_config(root):
    config = json.load(sys.stdin)["config"]
    config.setdefault("build_cache", {})["path"] = str(root / ".build/cache")
    directories = config.setdefault("directories", {})
    default_data = Path.home() / ("Library/Arduino15" if sys.platform == "darwin" else ".arduino15")
    ide_libraries = Path(directories.get("data") or default_data) / "libraries"
    if ide_libraries.is_dir():
        builtin = directories.setdefault("builtin", {})
        if not builtin.get("libraries"):
            builtin["libraries"] = str(ide_libraries)
    # JSON is also valid YAML; this avoids a third-party YAML dependency.
    write_json(root / ".build/arduino-cli.yaml", config)


def vscode(root, sketch):
    launcher = str(root / "scripts/arduino.sh")
    environment = {key: os.environ[key] for key in (
        "ARDUINO_CLI", "ARDUINO_LANGUAGE_SERVER", "CLANGD", "FQBN", "ARDUINO_CLI_CONFIG"
    )}
    compile_task = {
        "label": "Arduino: compile sketch",
        "type": "process",
        "command": "bash",
        "args": [launcher, "compile", str(sketch)],
        "options": {"cwd": str(root), "env": environment},
        "group": {"kind": "build", "isDefault": True},
        "problemMatcher": ["$gcc"],
    }
    workspace = {
        # ALS initializes against the first folder: keep the sketch first.
        "folders": [
            {"name": sketch.name, "path": str(sketch)},
            {"name": "Уроки", "path": str(root / "lessons")},
            {"name": "Справочники", "path": str(root / "reference")},
        ],
        "settings": {
            "files.associations": {"*.ino": "cpp"},
            "C_Cpp.intelliSenseEngine": "disabled",
            "glspc.serverCommand": "/bin/bash",
            "glspc.serverCommandArguments": [launcher, "lsp", str(sketch)],
            "glspc.languageId": "cpp",
            "glspc.environmentVariables": environment,
        },
        "extensions": {"recommendations": ["llllvvuu.llllvvuu-glspc"]},
        "tasks": {"version": "2.0.0", "tasks": [compile_task]},
    }
    path = root / ".build/vscode" / (sketch.name + ".code-workspace")
    write_json(path, workspace)
    print("Откройте в VS Code через File → Open Workspace from File:")
    print(path)


if __name__ == "__main__":
    action, project = sys.argv[1:3]
    if action == "cli-config":
        cli_config(Path(project))
    elif action == "vscode":
        vscode(Path(project), Path(sys.argv[3]))
    else:
        raise SystemExit("Unknown configuration type: " + action)
