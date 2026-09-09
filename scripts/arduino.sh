#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
ACTION="${1:-tools}"
FQBN="${FQBN:-arduino:avr:uno}"
IDE_RESOURCES="${ARDUINO_IDE_RESOURCES:-/Applications/Arduino IDE.app/Contents/Resources/app/lib/backend/resources}"

fail() { printf 'Ошибка: %s\n' "$*" >&2; exit 1; }

find_tool() {
  local override="$1" name="$2" found
  if [[ -n "$override" ]]; then
    found="$(command -v "$override")" || fail "Не найден $override"
  elif [[ -x "$IDE_RESOURCES/$name" ]]; then
    found="$IDE_RESOURCES/$name"
  else
    found="$(command -v "$name")" || fail "Не найден $name. См. reference/vscode.md"
  fi
  [[ -x "$found" ]] || fail "Файл не исполняемый: $found"
  printf '%s\n' "$found"
}

select_sketch() {
  local selected="${1:-src/00_blink}"
  [[ "$selected" = /* ]] || selected="$ROOT/$selected"
  if [[ "$selected" = *.ino ]]; then
    [[ -f "$selected" ]] || fail "Нет файла $selected"
    selected="$(dirname "$selected")"
  fi
  [[ -d "$selected" ]] || fail "Нет папки скетча: $selected"
  SKETCH_DIR="$(cd "$selected" && pwd -P)"
  case "$SKETCH_DIR" in
    "$ROOT"/src/*) ;;
    *) fail "Выберите скетч внутри $ROOT/src" ;;
  esac
  SKETCH_NAME="$(basename "$SKETCH_DIR")"
  [[ -f "$SKETCH_DIR/$SKETCH_NAME.ino" ]] || fail "Нужен файл $SKETCH_NAME.ino в одноимённой папке"
}

prepare_config() {
  command -v python3 >/dev/null || fail 'Нужен Python 3 для генерации конфигурации'
  local config_args=(config dump --json)
  if [[ -n "${ARDUINO_CLI_CONFIG:-}" ]]; then
    [[ -f "$ARDUINO_CLI_CONFIG" ]] || fail "Нет конфигурации $ARDUINO_CLI_CONFIG"
    config_args=(--config-file "$ARDUINO_CLI_CONFIG" "${config_args[@]}")
  elif [[ -f "$HOME/.arduinoIDE/arduino-cli.yaml" ]]; then
    config_args=(--config-file "$HOME/.arduinoIDE/arduino-cli.yaml" "${config_args[@]}")
  fi
  CLI_CONFIG="$ROOT/.build/arduino-cli.yaml"
  "$ARDUINO_CLI" "${config_args[@]}" |
    python3 "$ROOT/scripts/arduino_config.py" cli-config "$ROOT"
}

compile_sketch() {
  "$ARDUINO_CLI" --config-file "$CLI_CONFIG" compile \
    --fqbn "$FQBN" --build-path "$ROOT/.build/sketches/$SKETCH_NAME" "$SKETCH_DIR"
}

case "$ACTION" in
  tools|vscode|lsp|compile|compile-all|boards|upload|libraries) ;;
  *) fail "Неизвестная команда $ACTION. Список: make help" ;;
esac

if [[ "$ACTION" = upload && -z "${PORT:-}" ]]; then
  fail 'Укажите PORT, например: make upload PORT=/dev/cu.usbmodem...'
fi
case "$ACTION" in
  vscode|lsp|compile|upload) select_sketch "${2:-${SKETCH:-src/00_blink}}" ;;
esac

ARDUINO_CLI="$(find_tool "${ARDUINO_CLI:-}" arduino-cli)"
case "$ACTION" in
  tools|vscode|lsp)
    ARDUINO_LANGUAGE_SERVER="$(find_tool "${ARDUINO_LANGUAGE_SERVER:-}" arduino-language-server)"
    CLANGD="$(find_tool "${CLANGD:-}" clangd)"
    export ARDUINO_CLI ARDUINO_LANGUAGE_SERVER CLANGD FQBN
    ;;
esac

if [[ "$ACTION" = tools ]]; then
  printf 'Arduino CLI: %s\nArduino LSP: %s\nclangd: %s\nBoard: %s\n' \
    "$ARDUINO_CLI" "$ARDUINO_LANGUAGE_SERVER" "$CLANGD" "$FQBN"
  "$ARDUINO_CLI" version
  "$CLANGD" --version
  exit 0
fi

prepare_config
case "$ACTION" in
  vscode)
    export ARDUINO_CLI_CONFIG="$CLI_CONFIG"
    python3 "$ROOT/scripts/arduino_config.py" vscode "$ROOT" "$SKETCH_DIR"
    ;;
  lsp)
    cd "$SKETCH_DIR"
    # stdout belongs exclusively to the LSP JSON-RPC stream.
    exec "$ARDUINO_LANGUAGE_SERVER" -cli "$ARDUINO_CLI" -clangd "$CLANGD" \
      -cli-config "$CLI_CONFIG" -fqbn "$FQBN"
    ;;
  compile) compile_sketch ;;
  compile-all)
    for candidate in "$ROOT"/src/[0-9][0-9]_*/; do
      select_sketch "$candidate"
      compile_sketch
    done
    ;;
  boards) "$ARDUINO_CLI" --config-file "$CLI_CONFIG" board list ;;
  upload)
    compile_sketch
    "$ARDUINO_CLI" --config-file "$CLI_CONFIG" upload --fqbn "$FQBN" \
      --port "$PORT" --input-dir "$ROOT/.build/sketches/$SKETCH_NAME" "$SKETCH_DIR"
    ;;
  libraries)
    "$ARDUINO_CLI" --config-file "$CLI_CONFIG" lib update-index
    "$ARDUINO_CLI" --config-file "$CLI_CONFIG" lib install Servo LiquidCrystal CapacitiveSensor
    ;;
esac
