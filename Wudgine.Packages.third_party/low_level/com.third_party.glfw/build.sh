cd ${THIRD_PARTY_DEPS_SOURCES_DIR}/com.third_party.glfw.${DEPENDENCY_INSTALL_FOLDER_NAME}@${PKG_VERSION}
mkdir build && cd build
# Собираем и "устанавливаем" GLFW в папку .third_party/glfw/install
cmake .. -DCMAKE_INSTALL_PREFIX=../install
cmake --build . --config Release
cmake --install . --config Release