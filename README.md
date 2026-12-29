# Plantilla TUI en C++ con FTXUI

Plantilla universal para crear interfaces de usuario en terminal (TUI) en C++ usando la librería FTXUI. Incluye un proyecto de ejemplo funcional: un sistema de inventario para añadir, ver y buscar productos.

## Características principales

- CMake configurado para descargar FTXUI automáticamente.
- Proyecto de ejemplo incluido (sistema de inventario).
- Configuración para autocompletado con clangd.
- Archivo .gitignore limpio, para no subir archivos generados al repositorio.

## Requisitos previos

- Compilador compatible con C++17.
- CMake 3.14 o superior.
- clangd (para el autocompletado).
- Make, Git y conexión a internet (para compilar y descargar FTXUI).

## Compilación y ejecución

Desde la raíz del repositorio, ejecuta los siguientes comandos.

1. Crea el directorio de compilación y entra en él:

Comando:

    mkdir build && cd build

2. Configura el proyecto y genera compile_commands.json:

Comando:

    cmake -DCMAKE_EXPORT_COMPILE_COMMANDS=ON ..

3. Compila:

Comando:

    make

4. Ejecuta el programa:

Comando:

    ./Inventario

## Autocompletado con clangd

Primero completa el paso 2 de la sección anterior, ya que clangd necesita el archivo build/compile_commands.json.

### VS Code / VSCodium

Instala la extensión clangd (llvm-vs-code-extensions.vscode-clangd) y añade lo siguiente a tu settings.json para desactivar IntelliSense de Microsoft:

    {
        "C_Cpp.intelliSenseEngine": "disabled",
        "clangd.arguments": ["--compile-commands-dir=build"]
    }

### Neovim

Con Neovim 0.11 o superior y el plugin nvim-lspconfig instalado, añade esto a tu init.lua:

    vim.lsp.config('clangd', {
        cmd = { 'clangd', '--compile-commands-dir=build' },
    })
    vim.lsp.enable('clangd')

Abre Neovim desde la raíz del repositorio para que la ruta build se resuelva correctamente.
