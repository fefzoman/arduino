# VS Code: Arduino Language Server и сборка

[К курсу](../README.md) · [Первая программа](../lessons/00-setup.md)

Для `.ino` используется официальный [Arduino Language Server](https://github.com/arduino/arduino-language-server): он связывает Arduino CLI и clangd с редактором по Language Server Protocol (протоколу языкового сервера). В VS Code его запускает расширение [Generic LSP Client](https://marketplace.visualstudio.com/items?itemName=llllvvuu.llllvvuu-glspc). Это даёт completion (автодополнение), hover (подсказки при наведении), переход к определению и diagnostics (диагностику).

## Первый запуск

Нужны Bash, Make, Python 3, Arduino CLI, Arduino Language Server и clangd. На macOS скрипт автоматически находит три Arduino-инструмента внутри `/Applications/Arduino IDE.app`. На Linux инструменты должны быть в `PATH` или заданы явно. На Windows эти скрипты запускайте через WSL и VS Code Remote — WSL; инструменты и пакет платы устанавливаются внутри WSL.

1. Установите **Arduino AVR Boards** через Boards Manager (менеджер плат) в Arduino IDE. Библиотеки курса перечислены в [уроке 00](../lessons/00-setup.md#библиотеки-для-следующих-уроков).
2. В VS Code установите **Generic LSP Client**, идентификатор `llllvvuu.llllvvuu-glspc`. Расширение добавлено в рекомендации проекта. Если команда `code` доступна, можно выполнить `code --install-extension llllvvuu.llllvvuu-glspc`.
3. В терминале из корня проекта выполните:

   ```sh
   make tools
   make vscode SKETCH=src/00_blink
   ```

4. Через **File → Open Workspace from File…** откройте созданный `.build/vscode/00_blink.code-workspace`. Или выполните `code .build/vscode/00_blink.code-workspace`.
5. Откройте [00_blink.ino](../src/00_blink/00_blink.ino) и дождитесь первой индексации. Наведите курсор на `digitalWrite`; **F12** открывает определение. **Ctrl+Space** вызывает автодополнение. **Terminal → Run Build Task** запускает компиляцию выбранного скетча.

Для следующего урока выполните, например, `make vscode SKETCH=src/05_mood_cue` и откройте новый workspace (рабочую область). Первый каталог workspace — выбранный скетч: Arduino LSP должен анализировать его как отдельную программу. Рядом доступны уроки и справочники. Открытие одного только корня репозитория не запускает Arduino LSP; там есть задача **Arduino: configure LSP for active sketch** для активного `.ino`.

## Команды проекта

| Команда | Действие |
| --- | --- |
| `make tools` | Показывает пути инструментов и выбранную плату |
| `make vscode SKETCH=src/00_blink` | Создаёт конфигурацию LSP для скетча |
| `make compile SKETCH=src/00_blink` | Компилирует один скетч |
| `make compile-all` | Компилирует все Arduino-скетчи курса; останавливается при ошибке |
| `make libraries` | Скачивает Servo, LiquidCrystal и CapacitiveSensor в библиотечный каталог пользователя Arduino CLI |
| `make boards` | Показывает подключённые платы и порты |
| `make upload SKETCH=src/00_blink PORT=/dev/cu.usbmodem…` | Собирает и загружает скетч в явно выбранный порт |

Замените пример порта результатом `make boards`. Загрузка запускается только отдельной командой `upload`. По умолчанию выбрана UNO R3: `FQBN=arduino:avr:uno`, где FQBN — Fully Qualified Board Name (полный идентификатор платы).

Без Make можно вызвать тот же скрипт: `bash scripts/arduino.sh vscode src/00_blink` или `bash scripts/arduino.sh compile src/00_blink`.

## Пути и библиотеки

Для другой установки задайте абсолютные пути; они сохранятся в создаваемом workspace:

```sh
ARDUINO_CLI=/path/to/arduino-cli \
ARDUINO_LANGUAGE_SERVER=/path/to/arduino-language-server \
CLANGD=/path/to/clangd \
make vscode SKETCH=src/00_blink
```

`ARDUINO_IDE_RESOURCES` меняет каталог поиска инструментов Arduino IDE. `ARDUINO_CLI_CONFIG` позволяет использовать свой исходный `arduino-cli.yaml`. Иначе скрипт использует конфигурацию Arduino IDE из `~/.arduinoIDE/arduino-cli.yaml`, если она есть, либо конфигурацию Arduino CLI по умолчанию.

В `.build/arduino-cli.yaml` создаётся локальная копия настроек. Кэш и результаты сборки находятся в `.build/`. Если в каталоге данных Arduino есть `libraries/`, он подключается как дополнительный каталог встроенных библиотек: это позволяет видеть библиотеки установленной Arduino IDE. Пользовательский каталог библиотек остаётся доступным. Основание: [настройки Arduino CLI](https://docs.arduino.cc/arduino-cli/configuration/). Сгенерированные файлы содержат локальные пути и исключены из Git; после перемещения проекта повторите `make vscode`.

## Если подсказки не появились

- Убедитесь, что открыт созданный `.code-workspace`, установлен Generic LSP Client, а язык файла в строке состояния — **C++**.
- Выполните `make compile SKETCH=src/нужный_скетч`. Ошибку отсутствующего пакета платы исправьте через Boards Manager; отсутствующие библиотеки установите через `make libraries` или Library Manager.
- После установки библиотеки выполните **Generic LSP Client: Restart Server** из Command Palette (палитры команд) или перезагрузите окно.
- В **View → Output** проверьте канал **glspc**. Первый запуск требует времени на подготовку скетча и индексацию заголовков.
- В созданной рабочей области отключён IntelliSense расширения Microsoft C/C++, чтобы диагностику выдавал Arduino LSP. Если установлен отдельный clangd-клиент или другой сервер C++, отключите его для этой рабочей области через **Disable (Workspace)**. Уже установленные настройки VS Arduino в папках скетчей не изменяются.
