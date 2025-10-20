#!/bin/sh

# Временно отключил
## Проверяем, что скрипт был source-нут, а не запущен напрямую
#if [ "${BASH_SOURCE[0]}" = "$0" ]; then
#  echo "Error: This script must be sourced, not executed directly."
#  echo "Use: source parse_args.sh \"\$@\""
#  exit 1
#fi

# Сброс переменных
BUILD_TYPE="Debug"
export BUILD_TYPE

INSTALL=false
REBUILD=false
REBUILD_DEPENDENCIES=false
BUILD_WITH_MAKE=true
RESET=false
export RESET
LAUNCH_APP=false
GENERATE_CPP_VARIABLES=false
TARGETS=""
OTHER_SHELL_ARGS=()

# Парсим аргументы
for arg in "$@"; do
  case "$arg" in
    --ninja|-n|n)
      BUILD_WITH_MAKE=false
      ;;
    --install|-i|i)
      INSTALL=true
      ;;
    --release|-f|f)
      BUILD_TYPE="Release"
      ;;
    --release_rebuild_with_dependencies|-frbd)
      BUILD_TYPE="Release"
      REBUILD=true
      REBUILD_DEPENDENCIES=true
      ;;
    --release_rebuild|-frb)
      BUILD_TYPE="Release"
      REBUILD=true
      ;;
    --use_make_builder|-umb)
      BUILD_WITH_MAKE=true
      ;;
    --rebuild_dependencies|-rd|rd)
      REBUILD_DEPENDENCIES=true
      ;;
    --rebuild|-r|r)
      REBUILD=true
      ;;
    --rebuild_with_dependencies|-rbd)
      REBUILD=true
      REBUILD_DEPENDENCIES=true
      ;;
    --reset|-res)
      RESET=true
      ;;
    --launch|-l|l)
      LAUNCH_APP=true
      ;;
    --cpp|cpp)
      GENERATE_CPP_VARIABLES=true
      ;;
    *)
      # Остальные аргументы считаем целями сборки
      if [ "${arg:0:2}" != "-D" ]; then
        TARGETS="${TARGETS:+$TARGETS }$arg"
      else
        OTHER_SHELL_ARGS+=$arg
      fi
      ;;
  esac
done



BUILD_TYPE_LOWER=$(echo "$BUILD_TYPE" | tr '[:upper:]' '[:lower:]')
export BUILD_TYPE_LOWER