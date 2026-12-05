# Stardew Valley G10 🏡🐄

Recreación multijugador de **Stardew Valley** desarrollada como Trabajo Práctico Final para la materia **Taller de Programación (TA045)** - Catedra Veiga - Facultad de Ingeniería, Universidad de Buenos Aires.

El proyecto consta de tres aplicaciones: un **servidor**, un **cliente gráfico** y un **editor de mapas**.

---

## El juego 🎮

Cada partida es una granja compartida: un jugador la crea y los demás se unen con el código de la partida.

- **Granja:** arar, regar y cosechar cultivos; criar vacas y gallinas.
- **Pueblo:** comprar y vender en las tiendas de los NPCs.
- **Mina:** picar menas y pelear contra enemigos, bajando de piso en piso.
- **Centro comunitario:** completar los bundles donando items y oro. Al completarlos todos se gana la partida.
- **Multijugador:** chat entre jugadores, regalos de items y minimapa con la ubicación de todos.
- **Partidas guardadas:** el servidor guarda el progreso y se puede volver a entrar más tarde.

---

## Instalación 🔩

El instalador está pensado para **Ubuntu 24.04**. Instala las dependencias, compila el proyecto, corre los tests e instala los ejecutables:

El detalle de qué se instala, dónde y cómo desinstalar está en [INSTALL.md](docs/INSTALL.md).

### Dependencias

Las instala `install.sh`: `g++-14`, `cmake`, SDL2 (`image`, `mixer`, `ttf`), SDL2pp 0.18.1, `toml++`, `nlohmann-json` y GoogleTest. El editor necesita además Qt6.

---

## Documentación 📖

- [Documentacion tecnica del cliente](/docs/client/documentacion_tecnica.md)
- [Documentacion tecnica del servidor](/docs/client)
- [Documentacion tecnica del protocolo](/docs/protocol/documentacion_tecnica.md)
- [Manual del proyecto](/docs/MANUAL_PROYECTO.md)
- [Manual de usuario](/docs/manual_de_usuario/manual_de_usuario.md)
- [Video promocional del juego (Extended look)](https://youtu.be/FDqIHvO-GOA)

---

## Créditos 🎖️

### Sockets

La implementación de las clases `Socket` y `Resolver` está basada en el código provisto por la cátedra:

- https://github.com/eldipa/sockets-en-cpp
- Licencia: GPL v2

### Threads y Queue

La implementación de las clases `Thread` y `Queue` está basada en el código provisto por la cátedra:

- https://github.com/eldipa/hands-on-threads
- Licencia: GPL v2

---

## Referencias 🔎

- Stardew Valley: https://www.stardewvalley.net/
