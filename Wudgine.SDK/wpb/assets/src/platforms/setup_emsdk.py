import sys
import os
import subprocess
import requests
import zipfile
import shutil
from pathlib import Path
import stat # <-- ДОБАВЛЕНО: для работы с правами доступа

# URL для загрузки emsdk-portable
EMSDK_URL = "https://github.com/emscripten-core/emsdk/archive/refs/heads/main.zip"

def run_command(command, cwd):
    """Запускает команду в указанной директории."""
    print(f"      -> Выполнение: {' '.join(command)} в {cwd}")
    try:
        is_shell = sys.platform.startswith('win')
        result = subprocess.run(command, cwd=cwd, check=True, text=True, capture_output=True, shell=is_shell)
        print(result.stdout)
        if result.stderr:
            print(result.stderr)
        return True
    except subprocess.CalledProcessError as e:
        print(f"      ❌ ОШИБКА при выполнении команды:", file=sys.stderr)
        print(e.stdout, file=sys.stderr)
        print(e.stderr, file=sys.stderr)
        return False
    except FileNotFoundError:
        print(f"      ❌ ОШИБКА: Команда '{command[0]}' не найдена. Убедитесь, что она в PATH.", file=sys.stderr)
        return False


def main(install_dir_str):
    """Главная функция для установки Emscripten SDK."""
    install_dir = Path(install_dir_str).resolve()
    emsdk_repo_dir = install_dir / "emsdk-main"

    if (emsdk_repo_dir / "emsdk").exists() or (emsdk_repo_dir / "emsdk.bat").exists():
        #print(f"      ✅ Emscripten SDK уже существует в {emsdk_repo_dir}")
        print(emsdk_repo_dir)
        return 0

    print(f"      - Установка Emscripten SDK в директорию: {install_dir}")
    install_dir.mkdir(parents=True, exist_ok=True)
    zip_path = install_dir / "emsdk.zip"

    try:
        print(f"      - Скачивание Emsdk с {EMSDK_URL}...")
        with requests.get(EMSDK_URL, stream=True) as r:
            r.raise_for_status()
            with open(zip_path, 'wb') as f:
                for chunk in r.iter_content(chunk_size=8192):
                    f.write(chunk)
    except requests.exceptions.RequestException as e:
        print(f"      ❌ ОШИБКА: Не удалось скачать Emscripten SDK: {e}", file=sys.stderr)
        return 1

    print(f"      - Распаковка архива {zip_path}...")
    with zipfile.ZipFile(zip_path, 'r') as zip_ref:
        zip_ref.extractall(install_dir)
    zip_path.unlink()

    # --- НОВЫЙ БЛОК КОДА ДЛЯ ИСПРАВЛЕНИЯ ПРАВ ДОСТУПА ---
    # На macOS/Linux нужно явно дать права на исполнение.
    if not sys.platform.startswith('win'):
        emsdk_script_path = emsdk_repo_dir / "emsdk"
        if emsdk_script_path.exists():
            print(f"      - Установка прав на исполнение для {emsdk_script_path}...")
            # Получаем текущие права и добавляем право на исполнение для владельца (S_IXUSR)
            st = os.stat(emsdk_script_path)
            os.chmod(emsdk_script_path, st.st_mode | stat.S_IXUSR)
    # --- КОНЕЦ НОВОГО БЛОКА ---

    emsdk_script = "./emsdk.bat" if sys.platform.startswith('win') else "./emsdk"
    emcc_script = "../../../upstream/emscripten/emcc.bat" if sys.platform.startswith('win') else "../../../upstream/emscripten/emcc"

    if not run_command([emsdk_script, "install", "latest"], cwd=emsdk_repo_dir):
        return 1

    if not run_command([emsdk_script, "activate", "latest"], cwd=emsdk_repo_dir):
        return 1

    # 3. Генерация конфигурационного файла
    #if not run_command([emcc_script, "--generate-config"], cwd=emsdk_repo_dir):
    #    return 1

    print("\n      🎉 Emscripten SDK успешно установлен!")
    print(emsdk_repo_dir)


# --- ИНСТРУКЦИЯ ДЛЯ РЕШЕНИЯ ПРОБЛЕМЫ С CMAKE (ОБНОВЛЕНО) ---
    print("\n\n--- ВАЖНО ДЛЯ ИСПОЛЬЗОВАНИЯ С CMAKE (решение вашей ошибки) ---")
    print("Чтобы CMake правильно нашел компиляторы Emscripten (emcc/em++),")
    print("необходимо настроить переменные окружения и использовать скрипт-обертку 'emcmake' **при ручном запуске**.")
    print("\nЕсли вы вызываете CMake из собственного C++ скрипта (как в вашем случае):")
    print("Вам **не нужно** использовать 'emcmake', достаточно явного указания '-DCMAKE_TOOLCHAIN_FILE'.")
    print("\nДля ручного или скриптового запуска, не использующего ваш C++ код:")
    print(f"1. В терминале, откуда запускается ваш CMake-билд, выполните:")
    print(f"   source {emsdk_repo_dir}/emsdk_env.sh (для macOS/Linux) ИЛИ")
    print(f"   {emsdk_repo_dir}/emsdk_env.bat (для Windows)")
    print("2. Затем запустите CMake через 'emcmake':")
    print("   emcmake cmake <...ваши аргументы CMake...>")
    print("-----------------------------------------------------------------")


    # sdk_path = "/Users/novaeiz/Wudafk/GameDev/Wudgine/Wudgine.Hub/.library/emsdk/emsdk-main"
    # print(sdk_path)
    return 0

if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Использование: python setup_emsdk.py <путь_для_установки>", file=sys.stderr)
        sys.exit(1)

    install_path = sys.argv[1]
    sys.exit(main(install_path))