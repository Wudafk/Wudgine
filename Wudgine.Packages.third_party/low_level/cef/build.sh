# === Build ===
if [[ -n WUDGINE_ROOT ]]; then
  SCRIPT_DIR="$(cd "$(dirname "$(realpath "${BASH_SOURCE[0]}")")" && pwd)"
  WUDGINE_ROOT=$(realpath ${SCRIPT_DIR}/../../.wudgine)
fi
INSTALL_DIR="${WUDGINE_ROOT}/.third_party/cef/install"
echo "INSTALL_DIR = ${INSTALL_DIR}"
mkdir -p "${INSTALL_DIR}" && cd "${INSTALL_DIR}"
cmake ..
cmake --build .