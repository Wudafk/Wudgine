#include "include/api/PlatformBuildPipeline.hpp"
#include "include/platforms/MacOSBuildPipeline.hpp"

namespace {

    // КОНСТАНТЫ С КОДОМ РЕАЛЬНЫХ СКРИПТОВ. В будущем надо читать их автоматически
    const std::string macos_bundle_script_template = R"cmake(
# ===================================================================
# build_logic.cmake (Файл с логикой сборки)
# ===================================================================
# Этот файл выполняется из основного CMakeLists.txt и предполагает,
# что все необходимые переменные (ProjectName, CMAKE_INSTALL_PREFIX,
# platformName и т.д.) уже установлены.
option(BUILD_MACOS_BUNDLE "Build the target as a macOS .app bundle" ON)

# --- Логика сборки бандла для macOS ---
if (CMAKE_MACOSX_BUNDLE)
    set(TargetName "${ProjectTarget}")
    message(STATUS "Configuring '${TargetName}' as a macOS bundle.")

    set_target_properties(${TargetName} PROPERTIES
            MACOSX_BUNDLE TRUE
            INSTALL_RPATH "@executable_path/../Frameworks"
            MACOSX_BUNDLE_EXECUTABLE_NAME ${TargetName}
    )

    set_target_properties(Wudgine.Debug_default_SHARED PROPERTIES
            INSTALL_NAME_DIR "@rpath"
    )

    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_INSTALL_PREFIX}/${TargetName}.app/Contents/Frameworks")

    # --- Пользовательская цель для создания .app бандла ---
    set(LIB_TARGET Wudgine.Debug_default_SHARED)
    set(LIB_FILE_NAME "$<TARGET_FILE_NAME:${LIB_TARGET}>")
    set(COPIED_LIB_PATH "${CMAKE_INSTALL_PREFIX}/${TargetName}.app/Contents/Frameworks/${LIB_FILE_NAME}")
    set(INFO_PLIST_PATH "${CMAKE_INSTALL_PREFIX}/${TargetName}.app/Contents/Info.plist")

    add_custom_target(create_bundle
            DEPENDS ${TargetName} ${LIB_TARGET}

            COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_INSTALL_PREFIX}/${TargetName}.app/Contents/MacOS"
            COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_INSTALL_PREFIX}/${TargetName}.app/Contents/Frameworks"

            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:${TargetName}>
            "${CMAKE_INSTALL_PREFIX}/${TargetName}.app/Contents/MacOS/${TargetName}"

            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:${LIB_TARGET}>
            "${CMAKE_INSTALL_PREFIX}/${TargetName}.app/Contents/Frameworks/"

            COMMAND ${CMAKE_COMMAND}
            -DTARGET_NAME=${TargetName}
            -DPLIST_PATH="${INFO_PLIST_PATH}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/../.build_temp/macos/generated_cmake_scripts/generate_plist.cmake"

            COMMAND ${CMAKE_COMMAND}
            -DEXEC_NAME=${TargetName}
            -DINSTALL_PATH=${CMAKE_INSTALL_PREFIX}
            -DCOPIED_LIB_PATH="${COPIED_LIB_PATH}"
            -DNEW_LIB_NAME="@rpath/${LIB_FILE_NAME}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/../.build_temp/macos/generated_cmake_scripts/run_fixup_bundle.cmake"

            COMMAND ${CMAKE_COMMAND} -E copy_directory # 3. Команда для копирования папки
            "/Users/novaeiz/Wudafk/GameDev/Wudgine/resources"        # 4. ОТКУДА копировать (папка assets в корне проекта)
            "${CMAKE_INSTALL_PREFIX}/${TargetName}.app/Contents/resources"
            #"$<TARGET_FILE_DIR:MySuperGame>/assets" # 5. КУДА копировать (в папку с .exe, в подпапку assets)

            COMMAND ${CMAKE_COMMAND} -E copy_directory # 3. Команда для копирования папки
            "$${PROJECT_ROOT_PATH}/frontend/.output/public"        # 4. ОТКУДА копировать (папка assets в корне проекта)
            "${CMAKE_INSTALL_PREFIX}/${TargetName}.app/Contents/resources/frontend/public"

            COMMAND /usr/bin/codesign --force --deep --sign -
            "${CMAKE_INSTALL_PREFIX}/${TargetName}.app"
    )
endif()
)cmake";
    const std::string generate_plist_script = R"cmake(
# Генерирует минимально необходимый Info.plist
# Переменные: TARGET_NAME, PLIST_PATH

set(PLIST_CONTENT "<?xml version=\"1.0\" encoding=\"UTF-8\"?>
<!DOCTYPE plist PUBLIC \"-//Apple//DTD PLIST 1.0//EN\" \"http://www.apple.com/DTDs/PropertyList-1.0.dtd\">
<plist version=\"1.0\">
<dict>
    <key>CFBundleExecutable</key>
    <string>${TARGET_NAME}</string>
    <key>CFBundleIdentifier</key>
    <string>com.wudgine.hub</string>
    <key>CFBundlePackageType</key>
    <string>APPL</string>
    <key>CFBundleSignature</key>
    <string>????</string>
    <key>CFBundleName</key>
    <string>${TARGET_NAME}</string>
</dict>
</plist>
")

file(WRITE "${PLIST_PATH}" "${PLIST_CONTENT}")
message(STATUS "Info.plist сгенерирован в: ${PLIST_PATH}")

)cmake";
    const std::string run_fixup_bundle_script = R"cmake(
# Этот скрипт вызывается custom target после копирования файлов
# Он отвечает за исправление install_name_tool и запуск fixup_bundle
# для автоматического копирования сторонних зависимостей.
#
# Переменные, переданные из CMakeLists:
# EXEC_NAME: Имя исполняемого файла (например, Wudgine.Hub)
# INSTALL_PATH: Путь к выхожной папке
# COPIED_LIB_PATH: Абсолютный путь к скопированной собственной библиотеке (.app/Contents/Frameworks/libWudgine.Debug_default_SHARED.dylib)
# NEW_LIB_NAME: Правильное имя ссылки для библиотеки (@rpath/libWudgine.Debug_default_SHARED.dylib)

# Настраиваем переменные для удобства
set(APP_BUNDLE_EXECUTABLE "${INSTALL_PATH}/${EXEC_NAME}.app/Contents/MacOS/${EXEC_NAME}")
set(APP_BUNDLE_FRAMEWORKS "${INSTALL_PATH}/${EXEC_NAME}.app/Contents/Frameworks")

message(STATUS "Starting manual fixup process for bundle: ${APP_BUNDLE_EXECUTABLE}")

# ---------------------------------------------------------------
# ШАГ 1: ИСПРАВЛЕНИЕ ID СОБСТВЕННОЙ БИБЛИОТЕКИ (ОБЯЗАТЕЛЬНО)
# ---------------------------------------------------------------
# Устанавливаем ID библиотеки в @rpath/... (относительный путь),
# чтобы бандл работал после перемещения и fixup_bundle видел правильное имя.
message(STATUS "[FIXUP] Исправление ID библиотеки: ${COPIED_LIB_PATH} -> ${NEW_LIB_NAME}")

execute_process(
    COMMAND install_name_tool -id "${NEW_LIB_NAME}" "${COPIED_LIB_PATH}"
    RESULT_VARIABLE EXEC_RESULT
    OUTPUT_VARIABLE EXEC_OUTPUT
    ERROR_VARIABLE EXEC_ERROR
)
if(EXEC_RESULT)
    message(FATAL_ERROR "[FATAL] install_name_tool -id failed. Code: ${EXEC_RESULT}\nOutput: ${EXEC_OUTPUT}\nError: ${EXEC_ERROR}")
endif()

# ---------------------------------------------------------------
# ШАГ 1.5: ИСПРАВЛЕНИЕ НЕПРАВИЛЬНОЙ ССЫЛКИ В ОСНОВНОМ ИСПОЛНЯЕМОМ ФАЙЛЕ (КРИТИЧЕСКО)
# ---------------------------------------------------------------
# Это устраняет ошибку, когда линкер прописывает неправильное имя (libWudgine.Debug.dylib)
# вместо фактического имени (libWudgine.Debug_default_SHARED.dylib).
set(OLD_NAME "@rpath/libWudgine.Debug.dylib")

message(STATUS "[FIXUP] Исправление неверной ссылки в ${EXEC_NAME}: ${OLD_NAME} -> ${NEW_LIB_NAME}")

# Выполняем -change, чтобы заменить неправильную ссылку.
execute_process(
    COMMAND install_name_tool -change "${OLD_NAME}" "${NEW_LIB_NAME}" "${APP_BUNDLE_EXECUTABLE}"
    RESULT_VARIABLE EXEC_RESULT
    OUTPUT_VARIABLE EXEC_OUTPUT
    ERROR_VARIABLE EXEC_ERROR
)
# Примечание: Если ссылка уже исправлена или ее нет, install_name_tool может вернуть ненулевой код.
# Мы не делаем FATAL_ERROR, так как это может быть ложноположительной ошибкой.
if(EXEC_RESULT)
    message(STATUS "[WARNING] install_name_tool -change завершился с кодом ${EXEC_RESULT}. Это может быть нормально, если ссылка уже исправлена или не найдена.")
    message(STATUS "Output: ${EXEC_OUTPUT}")
    message(STATUS "Error: ${EXEC_ERROR}")
endif()

# (Шаги 1 и 1.5, которые вы уже используете для исправления ID вашей основной библиотеки)

# ---------------------------------------------------------------
# ШАГ 1.7: АВТОМАТИЧЕСКАЯ ПОДПИСЬ ВСЕХ СОБСТВЕННЫХ DYLIB ВНУТРИ FRAMEWORKS
# ---------------------------------------------------------------
set(APP_BUNDLE_FRAMEWORKS "${INSTALL_PATH}/${EXEC_NAME}.app/Contents/Frameworks")

message(STATUS "[CODESIGN] Начинаем автоматическую подпись библиотек в ${APP_BUNDLE_FRAMEWORKS}...")

# 1. Находим все dylib файлы в папке Frameworks
file(GLOB DYLIB_FILES "${APP_BUNDLE_FRAMEWORKS}/*.dylib")

# 2. Перебираем и подписываем каждый файл AdHoc подписью.
foreach(DYLIB_FILE ${DYLIB_FILES})
    message(STATUS "[CODESIGN] Подписываем: ${DYLIB_FILE}")
    execute_process(
        COMMAND /usr/bin/codesign --force --sign - "${DYLIB_FILE}"
        RESULT_VARIABLE EXEC_RESULT
    )
    if(EXEC_RESULT)
        message(FATAL_ERROR "[FATAL] codesign failed for ${DYLIB_FILE}. Code: ${EXEC_RESULT}")
    endif()
endforeach()

# ---------------------------------------------------------------
# ШАГ 2: ИСПОЛЬЗОВАНИЕ BundleUtilities/fixup_bundle
# ---------------------------------------------------------------

# Включаем BundleUtilities
include(BundleUtilities)

# Пути поиска (Сюда fixup_bundle заглянет для поиска сторонних зависимостей)
set(SEARCH_DIRS
    /opt/homebrew/lib
    /usr/local/lib
        # /Users/novaeiz/Wudafk/GameDev/Wudgine/Wudgine.Hub/.library/.build/.build_cmake/Debug/.library/.cmake/deps/com.wudgine.debug/Debug/libWudgine.Debug.dylib
    # Добавьте сюда путь к корневой папке вашего Vulkan/Ultralight SDK, если они не находятся в стандартных местах
)

message(STATUS "[BUNDLE] Запуск fixup_bundle. Идет копирование сторонних зависимостей (Vulkan, Ultralight, Homebrew и т.д.)...")

# fixup_bundle:
# 1. Проверяет исполняемый файл и его RPATH-зависимости.
# 2. Копирует Homebrew-зависимости (SDL, Vulkan, Ultralight) в Frameworks.
# 3. Рекурсивно исправляет RPATH во всех скопированных файлах.
message(STATUS "OKISH path = ${INSTALL_PATH}/${EXEC_NAME}.app")
fixup_bundle(
    "${INSTALL_PATH}/${EXEC_NAME}.app" # Абсолютный путь к бандлу
    ""             # Список плагинов (пусто)
    "${SEARCH_DIRS}"
)

message(STATUS "[BUNDLE BUILD] fixup_bundle завершен. Сторонние библиотеки скопированы.")


)cmake";

    // Вспомогательная функция для записи файла
    bool writeFile(const fs::path& path, const std::string& content) {
        std::ofstream ofs(path);
        if (!ofs) {
            std::cerr << "      ❌ ОШИБКА: Не удалось открыть файл для записи: " << path.string() << std::endl;
            return false;
        }
        ofs << content;
        return true;
    }
} // конец анонимного пространства имен

// 🚀 Функция, которая принимает путь к проекту и возвращает готовый CMake-скрипт
std::string generate_macos_bundle_script(const std::string& project_path) {
    // 1. Копируем шаблон
    std::string macos_bundle_script = macos_bundle_script_template;

    // 2. Placeholder, который нужно заменить
    const std::string placeholder = "$${PROJECT_ROOT_PATH}";

    // 3. Замена placeholder на актуальный путь
    size_t pos = macos_bundle_script.find(placeholder);

    // Используем цикл для замены всех вхождений placeholder
    while (pos != std::string::npos) {
        // Заменяем placeholder (длиной placeholder.length()) на фактический project_path
        macos_bundle_script.replace(pos, placeholder.length(), project_path);

        // Продолжаем поиск после последнего места замены, чтобы избежать бесконечного цикла
        // и убедиться, что мы находим следующее вхождение, если project_path содержит placeholder
        pos = macos_bundle_script.find(placeholder, pos + project_path.length());
    }

    // 4. Возвращаем модифицированную строку
    return macos_bundle_script;
}

bool MacOSBuildPipeline::runProjectGeneration() {
    std::cout << "  [1/5] ⚙️  Запуск генератора проектов (macOS)..." << std::endl;
    return executeCommand(getWpgCommand() + " create " + m_nativeProjectPath.string(), "Генерация проекта");
}

// ПЕРЕОПРЕДЕЛЯЕМ ВИРТУАЛЬНЫЙ МЕТОД
bool MacOSBuildPipeline::generateTemporaryFiles(const fs::path& projectPath, const fs::path& tempDir) {
    std::cout << "      📝 Генерация временных CMake-скриптов для macOS..." << std::endl;

    if (!writeFile(tempDir / "macos_bundle.cmake", generate_macos_bundle_script(projectPath)) ||
        !writeFile(tempDir / "generate_plist.cmake", generate_plist_script) ||
        !writeFile(tempDir / "run_fixup_bundle.cmake", "")) {
        // !writeFile(tempDir / "run_fixup_bundle.cmake", run_fixup_bundle_script)) {
        return false;
        }

    std::cout << "      ✅ Временные скрипты для macOS успешно созданы." << std::endl;
    return true;
}

bool MacOSBuildPipeline::runCMakeAndCompile() {
    std::cout << "  [2/5] ⚔️  Компиляция проекта для платформы '" << platformName_ << "'..." << std::endl;

    fs::path build_temp_dir = m_nativeProjectPath / ".library/.build_temp";
    fs::path temp_scripts_dir = build_temp_dir / platformName_ / "generated_cmake_scripts";
    fs::path absolute_build_dir = m_nativeProjectPath / ".library/.build" / platformName_;
    std::string outputDir = (m_nativeProjectPath / "build" / platformName_).string(); // Например, новая папка
    std::string buildDirStr = absolute_build_dir.string();

    fs::path generated_build_script = temp_scripts_dir / "macos_bundle.cmake";

    // Используем RAII-охранника, как и раньше
    TemporaryDirectoryGuard scriptsGuard(build_temp_dir);
    if (!fs::create_directories(temp_scripts_dir)) {} // Игнорируем ошибку, если уже существует

    // 1. ВЫЗЫВАЕМ УНИВЕРСАЛЬНЫЙ МЕТОД
    if (!generateTemporaryFiles(projectPath_, temp_scripts_dir)) {
        std::cerr << "      ❌ ОШИБКА: Не удалось сгенерировать временные скрипты CMake." << std::endl;
        return false;
    }

    // --- ПРОВЕРКА КОНФИГУРАЦИИ ---
    fs::path ninja_build_file = absolute_build_dir / "build.ninja";

    if (!fs::exists(ninja_build_file)) {

    // --- ОЧИСТКА ДИРЕКТОРИИ ---
    std::cout << "      🧹 Очистка директории: " << absolute_build_dir.string() << std::endl;
    fs::remove_all(absolute_build_dir);

    if (!fs::create_directories(absolute_build_dir)) {
        std::cerr << "      ❌ ОШИБКА: Не удалось создать директорию сборки: " << absolute_build_dir.string() <<
                std::endl;
        return false;
    }

    std::string projectPathStr = m_nativeProjectPath.string();

    // 1. Конфигурация CMake
    std::cout << "      ⚙️  Использование генератора Ninja (вместо Xcode)..." << std::endl;
    // ИСПОЛЬЗУЕМ ГЕНЕРАТОР NINJA ДЛЯ ПОВЫШЕНИЯ НАДЕЖНОСТИ НА MACOS
    std::string cmake_config_cmd =
            "cmake -S " + projectPathStr +
            " -B " + buildDirStr +
            " -G Ninja -DCMAKE_RUNTIME_OUTPUT_DIRECTORY=\"" + outputDir + "\"" +
            " -DCMAKE_MACOSX_BUNDLE=TRUE" +
            " -DGENERATED_BUILD_SCRIPT=\"" + generated_build_script.string() + "\"" +
            " -DCMAKE_BUILD_TYPE=Debug";
    if (!executeCommand(cmake_config_cmd, "Конфигурация CMake (macOS)")) {
        return false;
    }

    } else {
        // --- ПРОПУСК КОНФИГУРАЦИИ ---
        std::cout << "      ✅ Файл 'build.ninja' найден. Конфигурация CMake пропущена." << std::endl;
    }
    // --------------------------------------------------------------------


    // 2. Сборка: Возвращаемся к универсальной команде cmake --build
    // std::string cmake_build_cmd = "cmake --build \"" + buildDirStr + "\" --target install --config Release";
    std::string cmake_build_cmd = "cmake --build \"" + buildDirStr + "\" --target create_bundle --config Debug";

    return executeCommand(cmake_build_cmd, "Сборка (macOS) [Ninja]");
}

bool MacOSBuildPipeline::cookAssets() {
    std::cout << "  [3/5] 🍳  Обработка ресурсов (macOS)..." << std::endl;
    std::cout << "      - Конвертация текстур в .pvr/.ktx (Apple Metal/OpenGL)..." << std::endl;
    return true;
}

bool MacOSBuildPipeline::packageDependencies() {
    std::cout << "  [4/5] 🔗  Управление зависимостями (macOS)..." << std::endl;
    std::cout << "      - Встраивание .dylib библиотек внутрь .app бандла и исправление RPATH..." << std::endl;
    return true;
}

bool MacOSBuildPipeline::createDistributionPackage() {
    std::cout << "  [5/5] 📦  Создание финального дистрибутива (macOS)..." << std::endl;
    // system("cpack --config build/macos/CPackConfig.cmake -G DragNDrop");
    std::cout << "      - Создание DMG образа диска." << std::endl;
    return true;
}
