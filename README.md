# Arduino: практический курс на русском

Уроки по **Arduino Projects Book** для **Arduino Starter Kit с Arduino UNO R3**. Английские названия сохранены рядом с переводом: resistor (резистор), breadboard (макетная плата), sketch (скетч).

Начните с [урока 00: подготовка и Blink](lessons/00-setup.md), затем проходите проекты по порядку. На каждый проект собирайте новую схему из деталей набора, предварительно отключив питание. Детали используются повторно.

Это учебная адаптация приложенной [книги](arduino_projects_book.pdf), с объяснениями, упражнениями и исправлениями для вашего комплекта. [Соответствие страницам и отличия от оригинала](reference/book-map.md). В этом PDF 175 страниц, включая обложку и служебные страницы; название комплекта «170-page book» не используется как номер последней страницы файла.

## Уроки

| № | Урок / название в книге | Чему научитесь | Программа |
| --- | --- | --- | --- |
| 00 | [Подготовка](lessons/00-setup.md) / Introduction | IDE, плата, порт, загрузка | [Blink](src/00_blink/00_blink.ino) |
| 01 | [Знакомство с инструментами](lessons/01-get-to-know-your-tools.md) / Get to Know Your Tools | Цепь, закон Ома, кнопки | Программа не нужна |
| 02 | [Пульт космического корабля](lessons/02-spaceship-interface.md) / Spaceship Interface | Цифровой вход и выход, `if` | [Скетч 02](src/02_spaceship_interface/02_spaceship_interface.ino) |
| 03 | [Индикатор тепла](lessons/03-love-o-meter.md) / Love-o-Meter | TMP36, ADC, Serial Monitor | [Скетч 03](src/03_love_o_meter/03_love_o_meter.ino) |
| 04 | [Лампа смешения цветов](lessons/04-color-mixing-lamp.md) / Color Mixing Lamp | RGB, фототранзисторы, PWM | [Скетч 04](src/04_color_mixing_lamp/04_color_mixing_lamp.ino) |
| 05 | [Указатель настроения](lessons/05-mood-cue.md) / Mood Cue | Потенциометр, Servo, `map` | [Скетч 05](src/05_mood_cue/05_mood_cue.ino) |
| 06 | [Световой терменвокс](lessons/06-light-theremin.md) / Light Theremin | Калибровка, частота, `tone` | [Скетч 06](src/06_light_theremin/06_light_theremin.ino) |
| 07 | [Клавишный инструмент](lessons/07-keyboard-instrument.md) / Keyboard Instrument | Резистивная клавиатура, массивы | [Скетч 07](src/07_keyboard_instrument/07_keyboard_instrument.ino) |
| 08 | [Цифровые песочные часы](lessons/08-digital-hourglass.md) / Digital Hourglass | `millis`, таймер, датчик наклона | [Скетч 08](src/08_digital_hourglass/08_digital_hourglass.ino) |
| 09 | [Моторизованная вертушка](lessons/09-motorized-pinwheel.md) / Motorized Pinwheel | MOSFET, двигатель, защитный диод | [Скетч 09](src/09_motorized_pinwheel/09_motorized_pinwheel.ino) |
| 10 | [Зоотроп](lessons/10-zoetrope.md) / Zoetrope | L293D, скорость и направление | [Скетч 10](src/10_zoetrope/10_zoetrope.ino) |
| 11 | [Хрустальный шар](lessons/11-crystal-ball.md) / Crystal Ball | LCD 16×2, `switch`, `random` | [Скетч 11](src/11_crystal_ball/11_crystal_ball.ino) |
| 12 | [Замок по стуку](lessons/12-knock-lock.md) / Knock Lock | Пьезодатчик, функции, состояния | [Скетч 12](src/12_knock_lock/12_knock_lock.ino) |
| 13 | [Сенсорная лампа](lessons/13-touchy-feely-lamp.md) / Touchy-feely Lamp | Ёмкостный сенсор, библиотека | [Скетч 13](src/13_touchy_feely_lamp/13_touchy_feely_lamp.ino) |
| 14 | [Управление изображением](lessons/14-tweak-the-arduino-logo.md) / Tweak the Arduino Logo | Передача байтов в Processing | [Arduino](src/14_tweak_the_arduino_logo/14_tweak_the_arduino_logo.ino), [Processing](src/processing/logo_control/logo_control.pde) |
| 15 | [Электронное нажатие кнопки](lessons/15-hacking-buttons.md) / Hacking Buttons | 4N35, оптическая развязка | [Скетч 15](src/15_hacking_buttons/15_hacking_buttons.ino) |

## Как заниматься

1. Прочитайте цель, новые термины и список деталей.
2. При отключённых USB и батарее соберите соединения по таблице. Узлы Mermaid показывают электрические связи или логику программы; геометрия рисунка не обозначает отверстия breadboard (макетной платы).
3. Откройте связанный `.ino`, нажмите **Verify (Проверить)**, затем **Upload (Загрузить)**.
4. Сравните результат с разделом проверки урока. Записывайте реальные показания датчиков.
5. Выполните эксперимент, меняя один параметр за раз, и ответьте на вопросы самопроверки.

## Справочники

- [Ваш набор и дополнительные материалы](reference/kit.md).
- [Питание, макетная плата и выводы компонентов](reference/wiring.md).
- [Англо-русский словарь](reference/glossary.md).
- [Памятка по программированию](reference/programming.md).
- [VS Code: Arduino LSP, настройки и Makefile](reference/vscode.md).
- [Проблемы при сборке и загрузке](reference/troubleshooting.md).
- [Карта книги, источники и лицензия адаптации](reference/book-map.md).

## Структура и проверка программ

Все программы находятся в `src/` **в корне этого проекта**, а не в системном каталоге `/src`. У каждого Arduino-скетча своя папка с тем же именем, что и `.ino`. Поэтому уроки открываются и компилируются независимо. Программа для компьютера находится в `src/processing/`.

Для платы выберите **Arduino Uno**, пакет **Arduino AVR Boards**. Нужны библиотеки **Servo** (05, 12), **LiquidCrystal** (11), **CapacitiveSensor** (13). Установка описана в [уроке 00](lessons/00-setup.md).

Для VS Code создайте рабочую область с Arduino Language Server:

```sh
make vscode SKETCH=src/00_blink
```

Откройте созданный `.build/vscode/00_blink.code-workspace` и установите рекомендованный Generic LSP Client. Подробности — в [инструкции VS Code](reference/vscode.md).

Из корня проекта можно проверить один скетч (на macOS Makefile находит Arduino CLI внутри Arduino IDE):

```sh
make compile SKETCH=src/00_blink
```

Все скетчи, без загрузки на плату:

```sh
make compile-all
```

Проверка компиляции не проверяет физические соединения. Результаты подготовки материалов записаны в [отчёте о проверке](reference/verification.md).
