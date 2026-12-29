cmake_minimum_required(VERSION 3.14)
project(Inventario LANGUAGES CXX)

# Estándar de C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ¡CLAVE PARA VSCODIUM! Genera el archivo de compilación para clangd, si es que tienes vscode/codium
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Descargar FTXUI automáticamente
include(FetchContent)
FetchContent_Declare(
  ftxui
  GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI.git
  GIT_TAG v5.0.0
)
FetchContent_MakeAvailable(ftxui)

# Definir nuestro ejecutable
add_executable(Inventario src/main.cpp)

# Enlazar las librerías de FTXUI a nuestro ejecutable
target_link_libraries(Inventario
  PRIVATE ftxui::screen
  PRIVATE ftxui::dom
  PRIVATE ftxui::component
)
