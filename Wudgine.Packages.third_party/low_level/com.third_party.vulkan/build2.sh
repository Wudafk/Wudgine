#!/bin/bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "$(realpath "${BASH_SOURCE[0]}")")" && pwd)"

open ${THIRD_PARTY_DEPS_SOURCES_DIR}/vulkan/install/vulkansdk-macOS-1.4.321.0.app

## Путь к файлу .app
#VULKAN_APP_PATH="/Users/novaeiz/MyFolder/OLD/GameDev/Godot4Games/WudgineHull/.wudgine/install/vulkan/vulkan/vulkansdk-macOS-1.4.321.0.app"
#
#sudo "sudo ${VULKAN_APP_PATH}"
#
#INSTALL_DIR="/Users/novaeiz/MyFolder/OLD/GameDev/Godot4Games/WudgineHull/.third_party/vulkan"
#LOG_PREFIX="[vulkan-installer]"
#
## 1. Проверка, существует ли файл .app
#if [[ ! -d "$VULKAN_APP_PATH" ]]; then
#    echo "$LOG_PREFIX ❌ Ошибка: файл $VULKAN_APP_PATH не найден."
#    exit 1
#fi
#
## 2. Выполнение инсталлятора в режиме командной строки
#echo "$LOG_PREFIX Запуск инсталлятора в командной строке..."
#
#if [[ -d "$INSTALL_DIR" ]]; then
#    echo "$LOG_PREFIX Очистка существующей папки '$INSTALL_DIR'..."
#    sudo rm -rf "$INSTALL_DIR"
#fi
## Запрос списка доступных компонентов
## Этот шаг помогает определить, какие компоненты доступны для вашей версии инсталлятора
#COMPONENT_LIST=$(sudo "$VULKAN_APP_PATH/Contents/MacOS/vulkansdk-macOS-1.4.321.0" --list-components)
#AVAILABLE_COMPONENT=$(echo "$COMPONENT_LIST" | grep 'lunarg' | head -n 1)
#
#if [[ -z "$AVAILABLE_COMPONENT" ]]; then
#    echo "$LOG_PREFIX ❌ Ошибка: не найдены доступные компоненты для установки."
#    exit 1
#fi
#
#echo "$LOG_PREFIX Найден доступный компонент: $AVAILABLE_COMPONENT"
#
#sudo "$VULKAN_APP_PATH/Contents/MacOS/vulkansdk-macOS-1.4.321.0" \
#    --root "$INSTALL_DIR" \
#    --accept-licenses \
#    --default-answer \
#    --confirm-command install "$AVAILABLE_COMPONENT"
#
#echo "$LOG_PREFIX Установка завершена. 🎉"