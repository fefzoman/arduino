"""Generate machine-specific Arduino CLI configuration in .build/."""

import json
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


if __name__ == "__main__":
    action, project = sys.argv[1:3]
    if action == "cli-config":
        cli_config(Path(project))
    else:
        raise SystemExit("Unknown configuration type: " + action)
