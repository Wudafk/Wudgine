#!/bin/bash

# Выходим немедленно, если команда завершилась с ненулевым статусом.
set -e

SCRIPT_DIR="$(cd "$(dirname "$(realpath "${BASH_SOURCE[0]}")")" && pwd)"

if [ -z ${PROJECT_ROOT} ]; then
  parent_path=$(dirname "$0")
  parent_dir_name=$(basename "$parent_path")
  if [ ${parent_dir_name} == ".library" ]; then
    cd "${SCRIPT_DIR}/.."
  fi

  PROJECT_ROOT=$(pwd)
  export PROJECT_ROOT
fi

cd "${SCRIPT_DIR}"
source "./args.sh"
cd "${PROJECT_ROOT}"

LIBRARY_ROOT="${PROJECT_ROOT}/.wudgine"
export LIBRARY_ROOT
WUDGINE_ROOT=${LIBRARY_ROOT}
export WUDGINE_ROOT

DEPS_SOURCES_DIR="${LIBRARY_ROOT}/.deps"
export DEPS_SOURCES_DIR

DEPS_BUILD_DIR="${LIBRARY_ROOT}/.build"
export DEPS_BUILD_DIR

DEPS_INSTALL_DIR="${LIBRARY_ROOT}/.install"
export DEPS_INSTALL_DIR


DEPS_DIR="${PROJECT_ROOT}/deps"
export DEPS_DIR


PROJECT_GODOT_DEMO_ROOT_DIR="${PROJECT_ROOT}/demo/"
export PROJECT_GODOT_DEMO_ROOT_DIR

PROJECT_GODOT_DEMO_ROOT_BUILD_DIR="${PROJECT_GODOT_DEMO_ROOT_DIR}/addons/WudgineGodotExtension"
export PROJECT_GODOT_DEMO_ROOT_BUILD_DIR



PROJECT_ROOT_BUILD_DIR="${PROJECT_ROOT}/.build"
export PROJECT_ROOT_BUILD_DIR


PROJECT_ROOT_BUILD_TYPE_BIN_DIR="${PROJECT_ROOT_BUILD_DIR}/${BUILD_TYPE_LOWER}/bin"
export PROJECT_ROOT_BUILD_TYPE_BIN_DIR

PROJECT_ROOT_BUILD_TYPE_LIB_DIR="${PROJECT_ROOT_BUILD_DIR}/${BUILD_TYPE_LOWER}/lib"
export PROJECT_ROOT_BUILD_TYPE_LIB_DIR


PROJECT_GODOT_DEMO_ROOT_BUILD_TYPE_BIN_DIR="${PROJECT_GODOT_DEMO_ROOT_BUILD_DIR}/${BUILD_TYPE_LOWER}/bin"
export PROJECT_GODOT_DEMO_ROOT_BUILD_TYPE_BIN_DIR

PROJECT_GODOT_DEMO_ROOT_BUILD_TYPE_LIB_DIR="${PROJECT_GODOT_DEMO_ROOT_BUILD_DIR}/${BUILD_TYPE_LOWER}/lib"
export PROJECT_GODOT_DEMO_ROOT_BUILD_TYPE_LIB_DIR

ALL_CONFIG_VARS=(
  LIBRARY_ROOT
  DEPS_DIR BUILD_TYPE_LOWER BUILD_TYPE
  DEPS_SOURCES_DIR DEPS_BUILD_DIR DEPS_INSTALL_DIR
  PROJECT_ROOT_BUILD_DIR PROJECT_ROOT_BUILD_TYPE_BIN_DIR PROJECT_ROOT_BUILD_TYPE_LIB_DIR
  PROJECT_GODOT_DEMO_ROOT_DIR PROJECT_GODOT_DEMO_ROOT_BUILD_TYPE_BIN_DIR PROJECT_GODOT_DEMO_ROOT_BUILD_TYPE_LIB_DIR
  PROJECT_ROOT WUDGINE_ROOT
)

# Generate CMake arguments
generate_cmake_args() {
  cmake_args=()
  for var in "${ALL_CONFIG_VARS[@]}"; do
#    OTHER_SHELL_ARGS="${OTHER_SHELL_ARGS:+$OTHER_SHELL_ARGS }-D${var}=${!var}"

#    [[ "$var" =~ ^PROJECT_NAME|PROJECT_VERSION|ENABLE_LOGGING|MAX_CONNECTIONS|DEFAULT_TIMEOUT ]] && continue
    cmake_args+=("-D${var}=${!var}")
  done
  for var in "${OTHER_SHELL_ARGS[@]}"; do
#    OTHER_SHELL_ARGS="${OTHER_SHELL_ARGS:+$OTHER_SHELL_ARGS }-D${var}=${!var}"

#    [[ "$var" =~ ^PROJECT_NAME|PROJECT_VERSION|ENABLE_LOGGING|MAX_CONNECTIONS|DEFAULT_TIMEOUT ]] && continue
    cmake_args+=("${var}")
  done
}
generate_cmake_args

generate_cpp_args_json() {
  json="{"
  for var in "${ALL_CONFIG_VARS[@]}"; do
    value="${!var}"
    # Экранируем кавычки и обратные слэши
    escaped_value=$(printf '%s' "$value" | sed 's/\\/\\\\/g; s/"/\\"/g')
    json+="\"$var\":\"$escaped_value\","
  done
  for var in "${OTHER_SHELL_ARGS[@]}"; do
    value="${!var}"
    # Экранируем кавычки и обратные слэши
    escaped_value=$(printf '%s' "$value" | sed 's/\\/\\\\/g; s/"/\\"/g')
    json+="\"$var\":\"$escaped_value\","
  done
  json="${json%,}}"
  echo "$json"
}

# Entry point
if [[ "${GENERATE_CPP_VARIABLES}" = true ]]; then
  echo $(generate_cpp_args_json)
fi