SHELL := /bin/bash
.DEFAULT_GOAL := help

SKETCH ?= src/00_blink
FQBN ?= arduino:avr:uno
PORT ?=
export SKETCH FQBN PORT

.PHONY: help tools compile compile-all boards upload libraries

help:
	@printf '%s\n' \
	  'make tools                         Проверить инструменты' \
	  'make compile SKETCH=src/00_blink    Проверить скетч для UNO R3' \
	  'make compile-all                   Проверить все Arduino-скетчи' \
	  'make boards                        Показать подключённые платы' \
	  'make upload SKETCH=src/00_blink PORT=/dev/cu.usbmodem... ' \
	  'make libraries                     Установить библиотеки курса'

tools compile compile-all boards upload libraries:
	@bash scripts/arduino.sh $@ "$$SKETCH"
