#!/usr/bin/env bash
# Instalador de stardew-g10 para Ubuntu 24.04.
#
#   ./install.sh                 dependencias + compilacion + tests + instalacion
#   ./install.sh --skip-deps     no instala paquetes del sistema
#   ./install.sh --skip-tests    no corre los tests unitarios
#   ./install.sh --no-editor     no compila ni instala el editor de mapas
#   ./install.sh --uninstall     borra lo instalado (las partidas guardadas se conservan)

set -euo pipefail

# con doble click no hay terminal: se vuelve a abrir en una para ver el progreso y pedir sudo
if [[ ! -t 0 && -z "${STARDEW_IN_TERMINAL:-}" ]] && command -v gnome-terminal >/dev/null; then
    exec gnome-terminal -- env STARDEW_IN_TERMINAL=1 bash -c \
        '"$0" "$@"; echo; read -rp "Presiona Enter para cerrar"' "$(realpath "$0")" "$@"
fi

NAME="stardew-g10"
SERVER_DEFAULT_PORT="8080"
SDL2PP_VERSION="0.18.1"
# el mismo compilador que usa el grupo (Ubuntu 24.04 trae g++ 13 por defecto)
CXX_COMPILER="g++-14"

SRC_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="$SRC_DIR/build-install"
JOBS="$(nproc)"

BIN_DIR="$HOME/.local/bin"
APPLICATIONS_DIR="$HOME/.local/share/applications"
DESKTOP_DIR="$(xdg-user-dir DESKTOP 2>/dev/null || echo "$HOME/Desktop")"
LIB_DIR="$HOME/.local/lib/$NAME"
DATA_DIR="$HOME/.local/share/$NAME"
CONFIG_DIR="$HOME/.config/$NAME"

SKIP_DEPS=0
SKIP_TESTS=0
WITH_EDITOR=1

APT_PACKAGES=(
    build-essential g++-14 cmake git pkg-config xdg-user-dirs
    libsdl2-dev libsdl2-image-dev libsdl2-mixer-dev libsdl2-ttf-dev
    libtomlplusplus-dev nlohmann-json3-dev libgtest-dev
)
EDITOR_APT_PACKAGES=(qt6-base-dev libgl1-mesa-dev)

info() { printf '\033[1;34m==>\033[0m %s\n' "$*"; }
fail() { printf '\033[1;31mError:\033[0m %s\n' "$*" >&2; exit 1; }

sudo_run() {
    if [[ $EUID -eq 0 ]]; then "$@"; else sudo "$@"; fi
}

install_apt_packages() {
    local packages=("${APT_PACKAGES[@]}")
    if [[ $WITH_EDITOR -eq 1 ]]; then
        packages+=("${EDITOR_APT_PACKAGES[@]}")
    fi
    local missing=()
    for package in "${packages[@]}"; do
        dpkg -s "$package" >/dev/null 2>&1 || missing+=("$package")
    done
    if [[ ${#missing[@]} -eq 0 ]]; then
        info "Paquetes del sistema ya instalados"
        return
    fi
    info "Instalando paquetes: ${missing[*]}"
    sudo_run apt-get update
    sudo_run env DEBIAN_FRONTEND=noninteractive apt-get install -y "${missing[@]}"
}

sdl2pp_installed() {
    [[ -f /usr/local/include/SDL2pp/Config.hh ]] &&
        grep -q "SDL2PP_VERSION \"$SDL2PP_VERSION\"" /usr/local/include/SDL2pp/Config.hh
}

install_sdl2pp() {
    if sdl2pp_installed; then
        info "SDL2pp $SDL2PP_VERSION ya instalado"
        return
    fi
    info "Compilando SDL2pp $SDL2PP_VERSION"
    local tmp
    tmp="$(mktemp -d)"
    local attempt
    for attempt in 1 2 3; do
        git clone --depth 1 --branch "$SDL2PP_VERSION" https://github.com/libSDL2pp/libSDL2pp.git \
            "$tmp/libSDL2pp" && break
        [[ $attempt -lt 3 ]] || fail "no se pudo descargar SDL2pp (revisa la conexion)"
        rm -rf "$tmp/libSDL2pp"
        sleep 5
    done
    cmake -S "$tmp/libSDL2pp" -B "$tmp/build" -DCMAKE_BUILD_TYPE=Release \
        -DSDL2PP_WITH_IMAGE=ON -DSDL2PP_WITH_MIXER=ON -DSDL2PP_WITH_TTF=ON \
        -DSDL2PP_WITH_TESTS=OFF -DSDL2PP_WITH_EXAMPLES=OFF
    cmake --build "$tmp/build" -j "$JOBS"
    sudo_run cmake --install "$tmp/build"
    rm -rf "$tmp"
}

build() {
    info "Compilando server, cliente y tests"
    cmake -S "$SRC_DIR" -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE=Release -DWARNINGS_AS_ERRORS=OFF \
        -DBUILD_TESTING=ON -DCMAKE_CXX_COMPILER="$CXX_COMPILER"
    cmake --build "$BUILD_DIR" -j "$JOBS"

    if [[ $WITH_EDITOR -eq 1 ]]; then
        info "Compilando el editor"
        cmake -S "$SRC_DIR/editor" -B "$BUILD_DIR/editor" -DCMAKE_BUILD_TYPE=Release \
            -DCMAKE_CXX_COMPILER="$CXX_COMPILER"
        cmake --build "$BUILD_DIR/editor" --target taller_editor -j "$JOBS"
    fi
}

run_tests() {
    info "Corriendo tests unitarios"
    ctest --test-dir "$BUILD_DIR" --output-on-failure || fail "fallaron los tests, no se instala"
}

# el binario real va en LIB_DIR y en BIN_DIR queda un lanzador que entra a la carpeta de datos,
# porque los programas buscan sus archivos relativos al directorio actual
write_launcher() {
    local launcher="$BIN_DIR/$1" workdir="$2" binary="$3"
    cat >"$launcher" <<EOF
#!/bin/sh
cd "$workdir" || exit 1
exec "$binary" "\$@"
EOF
    chmod 755 "$launcher"
}

# sin argumentos (doble click) levanta en el puerto por defecto y no cierra la ventana al terminar
write_server_launcher() {
    local launcher="$BIN_DIR/$NAME-server"
    cat >"$launcher" <<EOF
#!/bin/sh
cd "$DATA_DIR/server" || exit 1
if [ \$# -gt 0 ]; then
    exec "$LIB_DIR/server" "\$@"
fi
echo "Server escuchando en el puerto $SERVER_DEFAULT_PORT. Escribi q y Enter para cerrarlo."
"$LIB_DIR/server" $SERVER_DEFAULT_PORT -
echo
printf "Server cerrado. Presiona Enter para salir."
read -r _
EOF
    chmod 755 "$launcher"
}

# acceso directo en el menu de aplicaciones y en el escritorio
write_desktop_entry() {
    local id="$1" title="$2" command="$3" terminal="$4"
    local entry="$APPLICATIONS_DIR/$NAME-$id.desktop"
    mkdir -p "$APPLICATIONS_DIR"
    cat >"$entry" <<EOF
[Desktop Entry]
Type=Application
Name=$title
Exec=$command
Icon=$DATA_DIR/icon.png
Terminal=$terminal
Categories=Game;
EOF
    chmod 755 "$entry"
    if [[ -d "$DESKTOP_DIR" ]]; then
        install -m 755 "$entry" "$DESKTOP_DIR/$NAME-$id.desktop"
        gio set "$DESKTOP_DIR/$NAME-$id.desktop" metadata::trusted true 2>/dev/null || true
    fi
}

install_config() {
    local source="$1" target="$CONFIG_DIR/$(basename "$1")"
    if [[ -f "$target" ]] && ! cmp -s "$source" "$target"; then
        cp "$target" "$target.bak"
        info "Config previa guardada en $target.bak"
    fi
    install -m 644 "$source" "$target"
}

install_files() {
    info "Instalando en $BIN_DIR, $DATA_DIR y $CONFIG_DIR"
    mkdir -p "$BIN_DIR" "$LIB_DIR" "$CONFIG_DIR"

    install -m 755 "$BUILD_DIR/server" "$LIB_DIR/server"
    install -m 755 "$BUILD_DIR/client" "$LIB_DIR/client"

    install_config "$SRC_DIR/server/config.toml"

    local server_dir="$DATA_DIR/server"
    mkdir -p "$server_dir/maps/available" "$server_dir/parties"
    cp "$SRC_DIR"/server/maps/available/*.json "$server_dir/maps/available/"
    cp "$SRC_DIR"/server/maps/available/*.json "$SRC_DIR"/server/maps/fixed/*.json "$server_dir/"
    # las partidas guardadas no se pisan al reinstalar
    [[ -f "$server_dir/persistence.toml" ]] ||
        install -m 644 "$SRC_DIR/server/persistence.toml" "$server_dir/persistence.toml"
    ln -sfn "$CONFIG_DIR/config.toml" "$server_dir/config.toml"

    local client_dir="$DATA_DIR/client"
    rm -rf "$client_dir/assets"
    mkdir -p "$client_dir"
    cp -r "$SRC_DIR/client/assets" "$client_dir/assets"

    install -m 644 "$SRC_DIR/client/assets/ui/logos/logo_big.png" "$DATA_DIR/icon.png"

    write_server_launcher
    write_launcher "$NAME-client" "$client_dir" "$LIB_DIR/client"
    write_desktop_entry server "Stardew G10 Server" "$BIN_DIR/$NAME-server" true
    write_desktop_entry client "Stardew G10 Client" "$BIN_DIR/$NAME-client" false

    if [[ $WITH_EDITOR -eq 1 ]]; then
        install -m 755 "$BUILD_DIR/editor/taller_editor" "$LIB_DIR/editor"
        local editor_dir="$DATA_DIR/editor"
        rm -rf "$editor_dir/assets"
        mkdir -p "$editor_dir"
        cp -r "$SRC_DIR/editor/assets" "$editor_dir/assets"
        write_launcher "$NAME-editor" "$editor_dir" "$LIB_DIR/editor"
        write_desktop_entry editor "Stardew G10 Editor" "$BIN_DIR/$NAME-editor" false
    fi
}

uninstall() {
    info "Desinstalando $NAME"
    for id in server client editor; do
        rm -f "$BIN_DIR/$NAME-$id" "$APPLICATIONS_DIR/$NAME-$id.desktop" \
            "$DESKTOP_DIR/$NAME-$id.desktop"
    done
    rm -rf "$LIB_DIR" "$DATA_DIR/client" "$DATA_DIR/editor" "$DATA_DIR/icon.png"
    if [[ -d "$DATA_DIR/server" ]]; then
        find "$DATA_DIR/server" -mindepth 1 -maxdepth 1 \
            ! -name parties ! -name persistence.toml -exec rm -rf {} +
    fi
    info "Se conservan las partidas en $DATA_DIR/server y la config en $CONFIG_DIR"
}

for arg in "$@"; do
    case "$arg" in
        --skip-deps) SKIP_DEPS=1 ;;
        --skip-tests) SKIP_TESTS=1 ;;
        --no-editor) WITH_EDITOR=0 ;;
        --uninstall) uninstall; exit 0 ;;
        -h | --help) sed -n '2,9p' "$0" | sed 's/^# \{0,1\}//'; exit 0 ;;
        *) fail "opcion desconocida: $arg (ver --help)" ;;
    esac
done

if [[ $SKIP_DEPS -eq 0 ]]; then
    install_apt_packages
    install_sdl2pp
fi
build
[[ $SKIP_TESTS -eq 1 ]] || run_tests
install_files

info "Listo. Comandos instalados: $NAME-server, $NAME-client$(
    [[ $WITH_EDITOR -eq 1 ]] && echo ", $NAME-editor")"
case ":$PATH:" in
    *":$BIN_DIR:"*) ;;
    *) info "Agrega $BIN_DIR al PATH: echo 'export PATH=\"\$HOME/.local/bin:\$PATH\"' >> ~/.bashrc" ;;
esac
