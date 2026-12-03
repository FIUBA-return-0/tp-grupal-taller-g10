# Instalación de Stardew Valley G10

El instalador está pensado para **Ubuntu 24.04**. Instala las dependencias, compila el proyecto, corre
los tests unitarios.

## Instalar

```bash
git clone git@github.com:FIUBA-return-0/tp-grupal-taller-g10.git
cd tp-grupal-taller-g10
./install.sh
```

También se puede ejecutar con doble click sobre `install.sh`.

El instalador pide la contraseña de `sudo` una sola vez, para instalar los paquetes del sistema y
SDL2pp. Si algún test unitario falla, la instalación se corta y no se copia nada.

### Opciones

| Comandos          | Qué hace                                                     |
|-----------------|--------------------------------------------------------------|
| `--skip-deps`   | No instala paquetes del sistema (útil para reinstalar)       |
| `--skip-tests`  | No corre los tests unitarios                                 |
| `--no-editor`   | No compila ni instala el editor de mapas (evita instalar Qt) |
| `--uninstall`   | Desinstala el juego, conservando las partidas guardadas      |
| `--help`        | Muestra la ayuda                                             |

## Qué se instala y dónde

| Qué                                 | Dónde                                                        |
|-------------------------------------|--------------------------------------------------------------|
| Ejecutables                         | `~/.local/bin/stardew-g10-server`, `stardew-g10-client`, `stardew-g10-editor` |
| Assets del cliente y del editor     | `~/.local/share/stardew-g10/client/`, `~/.local/share/stardew-g10/editor/` |
| Mapas del server                    | `~/.local/share/stardew-g10/server/`                         |
| Partidas guardadas                  | `~/.local/share/stardew-g10/server/parties/` y `persistence.toml` |
| Configuración del server            | `~/.config/stardew-g10/config.toml`                          |
| Accesos directos                    | Menú de aplicaciones y escritorio                            |

Si `~/.local/bin` no está en el `PATH`, el instalador lo avisa al final. Para agregarlo:

```bash
echo 'export PATH="$HOME/.local/bin:$PATH"' >> ~/.bashrc
source ~/.bashrc
```

## Jugar

1. **Levantar el server.** Desde el acceso directo *Stardew G10 Server* (escucha en el puerto 25565) o
   desde una terminal:

   ```bash
   stardew-g10-server 25565 -
   ```

   Para cerrarlo, escribir `q` y Enter.

2. **Abrir el cliente.** Desde el acceso directo *Stardew G10 Client* o con `stardew-g10-client`. En la
   pantalla de conexión, ingresar un nombre de usuario, la IP o dominio del server (`localhost` si está
   en la misma máquina) y el puerto `25565`.

3. **Editor de mapas** (opcional): acceso directo *Stardew G10 Editor* o `stardew-g10-editor`.

## Configuración

El server lee `~/.config/stardew-g10/config.toml` cada vez que arranca: ahí se ajustan la velocidad del
día, la vida y energía de los jugadores, los enemigos, etc. Si se reinstala con una config modificada,
la anterior se guarda como `config.toml.bak`.

## Reinstalar y desinstalar

```bash
./install.sh --skip-deps      # recompila e instala de nuevo, sin tocar las partidas guardadas
./install.sh --uninstall      # borra el juego, conserva partidas y config
```

Para borrar también las partidas y la configuración:

```bash
rm -rf ~/.local/share/stardew-g10 ~/.config/stardew-g10
```
