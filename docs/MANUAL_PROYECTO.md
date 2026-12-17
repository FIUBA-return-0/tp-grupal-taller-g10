# Manual de Proyecto

## Integrantes y división de tareas

| Integrante              | Área principal | Trabajo realizado |
|-------------------------|----------------|-------------------|
| **Facundo Vila**        | Protocolo, servidor y editor | CMake inicial. Diseño e implementación del protocolo propio (serializer, `Sender`/`Receiver`, requests y responses compartidas en `common/`). Jerarquía de requests y arranque del patrón Visitor. `GameState` y su envío a los clientes. Mazmorra, enemigos (`EnemyFactory`), drops de oro y plata. Editor de mapas (lógica y validador de mundos). Tests unitarios del protocolo y documentación del protocolo.Máquina de estados en el `ClientHandler`. |
| **Gerónimo Carullo**    | Servidor (lógica de juego y persistencia) | `GameMonitor`, `ClientHandler` y lobby (crear/unirse a partidas, código multiplayer). Persistencia completa de partidas (jugadores, cultivos, animales, tierra tratada, etc.) y parsers de configuración TOML. Granja: cultivos, cosecha, calidades y animales. Visitors del servidor, centro comunitario y bundles, cheats, gasto de energía. Instalador (`install.sh`) y documentación del servidor. |
| **Bernardo Zmijak**     | Cliente (UI y renderizado) | Componentes de UI reutilizables (layouts, paneles, form fields, scrollbar, selector de mapas). Renderizado del mundo: capas de cultivos, minerales de la mazmorra, movimiento suave de las entidades. Assets del cliente y del editor, música por zona y efectos de sonido. UI del editor de mapas. Refactors de limpieza (constantes, código repetido) y documentación técnica del cliente. |
| **Facundo I. Lattandi** | Cliente (core, pantallas y red) | Ventana SDL inicial y árbol de manejo de eventos/teclado. Pantallas (`Screen`), cámara y `WorldView`, renderizado suavizado del jugador, minimapa. Manejo de errores de conexión y cierre ordenado del cliente, pantallas de kickeo y fin de partida. CI en GitHub Actions (build con caché, g++ 14, SDL2pp). |

## Organización semanal

El proyecto duró unas 7 semanas, del **16/10/2026** a principios de diciembre. El equipo se
dividió en dos grupos: **Facundo Vila y Gerónimo Carullo en el servidor y el protocolo**, y
**Bernardo Zmijak y Facundo I. Lattandi en el cliente**. Cada grupo avanzaba en paralelo
sobre su parte y se coordinaba con el otro a través de los mensajes compartidos en `common/`.
Todo cambio entraba por rama y Pull Request, con las tareas organizadas en un tablero Kanban.

El trabajo se dio en tres etapas:

1. **Base (primeras ~3 semanas):** armado del repo, CMake, hooks de pre-commit y CI. Diseño del
   protocolo propio y de la arquitectura de concurrencia (monitor de partidas, hilos por cliente y
   colas). En el cliente, la ventana, las pantallas y el manejo de eventos. Fue la etapa de menor
   ritmo y la que definió las bases sobre las que se construyó todo lo demás.
2. **Features (siguientes ~3 semanas):** la mayor parte de las mecánicas del juego. Granja, cultivos y animales,
   persistencia, mazmorra y enemigos, mercado, centro comunitario, cheats y editor de mapas en el
   servidor; renderizado del mundo, cámara, UI, minimapa y sonido en el cliente. Concentró la mayor
   parte de los commits.
3. **Cierre (última semana):** instalador, tests, corrección de bugs, manejo de errores de
   conexión, limpieza de código y documentación.

### Diferencias con el plan inicial

La principal diferencia con el plan inicial fue que las features que se arrancaban no se
terminaban en el plazo estipulado: casi siempre necesitaban una semana más de cierre (bugs,
integración con la otra parte, detalles pendientes). Eso fue corriendo el cronograma y hizo que
la mayor parte del trabajo se concentrara en las últimas semanas.

## Herramientas utilizadas

- **IDEs / editores:** VS Code y CLion.
- **Compilación:** CMake, g++ 14, C++20.
- **Formato y linters** (corridos automáticamente con **pre-commit**, ver `.pre-commit-config.yaml`):
  - `clang-format` (estilo definido en `.clang-format`)
  - `cpplint` (configurado en `CPPLINT.cfg`)
  - `cppcheck`
- **Integración continua:** GitHub Actions (`.github/workflows/ci.yml`), corre en cada PR.
- **Tests:** GoogleTest para los tests unitarios del protocolo (`tests/`).
- **Verificación:** Valgrind para detectar memory leaks y ThreadSanitizer (TSan) para detectar
  data races.
- **Librerías:** SDL2 / SDL2pp (juego), Qt (menús y editor), toml++ (configuración), nlohmann/json (mapas).
- **Organización:** GitHub (ramas, Pull Requests y code review) y tablero Kanban (tareas `KAN-*` referenciadas en los commits).
- **Uso de IA:** algunos chats de inteligencia artificial fueron utilizados para completar
  snippets menores de código o agilizar la escritura repetitiva del mismo. En ningún caso se usó
  para la generación de features completas. También involucramos IA para la generación de los
  mapas que se encuentran disponibles para probar, así como para la modificación de algunos de
  los sprites provistos por la cátedra.

## Documentación consultada

- **Patrones de diseño:** los patrones usados en el proyecto se tomaron del **template provisto por
  Jonathan Dominguez** (`docs/Template Taller.pdf`, sección *Links útiles*), que referencia a
  [Refactoring Guru](https://refactoring.guru/es/design-patterns). Del template se usaron:
  - **Command** — manejo de teclado y cheats en el cliente (`docs/client/keyboard.md`).
  - **State** — máquina de estados del handler de conexión (`docs/protocol/documentacion_tecnica.md`).
  - **Template Method** — movimiento suave de las entidades (`docs/client/movement.md`).
  - **Flyweight** — managers de imágenes, fuentes y sonidos (`docs/client/managers.md`).
  - **Composite** — componentes de la interfaz (`docs/client/components.md`).
  - **Visitor** — despacho de las requests en el servidor (`server/visitors/`).
  - **Singleton** — acceso global a la configuración del servidor (`server/utils/configuration.h`).

  Los patrones que **no** estaban en el template también se sacaron de
  [Refactoring Guru](https://refactoring.guru/es/design-patterns):
  - **Factory** — creación de enemigos (`server/utils/enemy_factory.h`).
  - **Builder** — armado del mundo a partir de los mapas (`server/world_builder.h`).

  El patrón **Type Object** se sacó de
  [Game Programming Patterns](https://gameprogrammingpatterns.com/type-object.html) (Robert Nystrom):
  - **Type Object** — NPCs y cultivos. En lugar de una subclase por cada NPC o cultivo, hay una
    sola clase (`NPC`, `Crop`) que tiene un objeto con los atributos de su tipo
    (`NPCAttributes`, `CropAttributes`), armado a partir de la configuración TOML
    (`server/entities/npc/npc_attributes.h`, `server/farm/crop_attributes.h`).
- **Template del TP** (`docs/Template Taller.pdf`): checklist de requisitos técnicos y entregables, y
  links a Constant Rate Loop, arquitectura cliente/servidor, flujos de trabajo en GitHub y SDL2pp.
- Documentación oficial de [SDL2pp](https://github.com/libSDL2pp/libSDL2pp),
  [Qt](https://doc.qt.io/), [toml++](https://marzer.github.io/tomlplusplus/),
  [nlohmann/json](https://json.nlohmann.me/) y [GoogleTest](https://google.github.io/googletest/).
- [Constant Rate Loop](https://book-of-gehn.github.io/articles/2019/10/23/Constant-Rate-Loop.html)
  (Book of Gehn), para el gameloop con tick constante del servidor y del cliente.
- [cppreference](https://en.cppreference.com/) para C++20 y la STL.
- Material de la cátedra: clases, recaps, hands-on y los TPs individuales (sockets, threads, colas
  bloqueantes).

## Temas que creemos que deberían darse en Taller

Creemos que valdría la pena incentivar, antes del TP final, el diseño de una mejor comunicación
asíncrona entre cliente y servidor (hilos de envío y recepción, colas, manejo de mensajes que
llegan en cualquier momento). En el TP final es una de las partes más difíciles y la que más
condiciona el resto del diseño; trabajarla antes permitiría balancear mejor esa dificultad.

## Puntos más problemáticos

- **Diseño del protocolo:** una de las partes lo diseñaba y la otra tenía que adaptarse a ese
  diseño, porque era el más adecuado y limpio. Coordinar esos cambios entre servidor y cliente
  hizo que la otra parte tuviera que rehacer código varias veces.
- **Repartir la carga cuando arrancó el editor:** el editor es un programa aparte, y cuando hubo
  que empezarlo se tuvo que sacar gente de cliente y servidor sin frenar el avance de ninguno de
  los dos.
- **Requests más generales:** para que el cliente fuera lo más dummy posible, en vez de una
  request específica por acción se tuvieron que diseñar requests más generales (el cliente manda
  la intención del jugador y el servidor decide qué significa). Pensar esa abstracción y migrar
  las requests que ya existían costó bastante.

## ¿Llegamos con todo?

Llegamos con casi todo lo pedido en el enunciado. Lo que quedó sin implementar fue:

- En la mazmorra, las **trampas** (pinches y lanzallamas en las paredes, activados por tiempo).
- En la mazmorra, los **cofres abandonados con oro**.
- El **listado de partidas** para retomar. No fue algo que faltó por tiempo: lo decidimos al
  principio del proyecto.

## Errores conocidos

No hay errores conocidos al momento de la entrega.

## Qué cambiaríamos si volviéramos a hacer el proyecto

- **Achicar el desfasaje entre servidor y cliente:** muchas veces una feature quedaba
  implementada en el servidor y tardaba en terminarse en el cliente. Trataríamos de que cada
  feature se cierre de punta a punta (servidor y cliente) antes de pasar a la siguiente.
- **Aumentar el ritmo en las primeras semanas:** para cerrar features lo antes posible y no
  acumular trabajo para el final.
- **Documentar a medida que se desarrolla**, en lugar de dejarlo para el final.

## Documentación relacionada

- [Instalación](INSTALL.md)
- Documentación técnica del cliente: [índice](client/documentacion_tecnica.md) y
  [decisiones de diseño](client/decisiones_de_disenio.md)
- [Documentación técnica del protocolo](protocol/documentacion_tecnica.md)
- Documentación técnica del servidor: [`GameState`](server/class_diagrams/game_state.md),
  [sistemas del juego](server/class_diagrams/game_systems.md),
  [partida](server/class_diagrams/party.md), [jugador](server/class_diagrams/player.md) y
  [mundo](server/class_diagrams/world.md)
