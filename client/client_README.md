# README acerca del Client 

## Distribucion de archivos, organizacion de carpetas y TO DOs

### `/core:` 

Esencial para mantener vivo al cliente. Contiene:
- `application` arma los objetos y corre el loop del juego
- `window` ventana del juego y tiene el renderer para dibujar sobre la misma
- `game_state` se encarga de actualizar el estado de los jugadores en el juego
- `player_dto` --> revisar esto, deberia ir en **common ¿?**


## `/render:`

Se encarga de dibujar el mundo. Solo lee el estado y dibuja. Contiene:
- `sprite`
- `sprite_type`
- `player_view` se encarga de dibujar al jugador. 
- `texture_manager` es la cache que carga cada imagen una sola vez y se la presta al que la tiene que usar

**Obs:** quizas el texture_manager migre a una carpeta `resources` junto a los otros managers de recursos (TextManager, AudioManager)


## `/input:`

Se encarga de traducir la tecla que presiona el jugador a un pedido para el servidor. No toca nada del estado del juego, es decir, si le pegue a un enemigo, input no va a saber si le pegue o no solo manda al servidor el pedido de ataque. Contiene:
- `input_manager` lee el teclado y el mouse con SDL y sabe que teclas estan siendo apretadas.
- `input_handler` mapa para saber que a 'x' tecla le corresponde 'x' comando y ejecuta esa tecla.
- `commands` los comandos 

**TO DO:** El cambio de significado de las teclas: dentro del chat, W tiene que escribir una “w” y no caminar. 
Hay que usar el **patron State**: segun en que contexto esta el jugador, el mismo input_handler usa una tabla distinta de teclas.


## `/network:`

Se encarga de convertir una request del cliente en una tira de bytes. A su vez, convierte la respuesta del servidor (que es una tira de bytes) en una Response. Contiene:

- `client_protocol` serializa y deserializa  


## `/assets:`

Donde se van a cargar las imagenes

## `/ui:`

Elementos para que el usuario interactue: botones, paneles, campos de texto, menus. Vamos a usar el patron composite, es decir un panel contiene los botones y una pantalla contiene paneles. Van a estar:

- components: component, panel, button, label, etc
- screens: menu principal, settings, inventario, etc
- hud: barra de vida, reloj, hotbar, etc
