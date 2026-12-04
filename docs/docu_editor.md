# Editor de mundos

## 1. Guía de uso

El editor permite diseñar los mapas de una partida. Cada **mundo** reúne 18 **escenarios** en un único archivo JSON: la granja, el pueblo, el centro comunitario, las cinco salas de bundles y los diez niveles de la mazmorra. Cada escenario tiene una grilla de terreno y una capa de objetos.

### Abrir un mundo

Si instalaste el proyecto con el editor, abrí **Stardew G10 Editor** o ejecutá `stardew-g10-editor`. Al iniciar, cada escenario tiene 32 × 32 celdas de terreno `Void`. Para partir de un mapa existente, usá **Import World** (`Ctrl+O`) y elegí un JSON de [server/maps/available](../server/maps/available). La importación reemplaza todos los escenarios abiertos y pide confirmación si hay cambios pendientes.

### Editar un escenario

Elegí el mapa en **Scenario**. Usá **Zoom** para cambiar la escala entre 50 %, 100 %, 150 % y 200 %, y **Grid** para mostrar u ocultar la grilla. Al pasar el cursor sobre el mapa, la barra de estado muestra las coordenadas, el ID del terreno y el nombre del objeto, si lo hay.

| Herramienta                                                            | Cómo se usa                                                                                                                                                                                                                                                 |
| ---------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **Terrain**                                                            | Elegí un tipo de terreno y hacé clic izquierdo o arrastrá para pintar. Pintá primero terreno transitable, como **Grass**, donde quieras colocar objetos.                                                                                                    |
| **Buildings**, **Teleports**, **Spawns**, **Bundles**, **Decorations** | Elegí un objeto y hacé clic izquierdo en la celda donde comienza su huella rectangular. La vista previa muestra el sprite y la huella. El objeto debe caber en el mapa, apoyarse sobre terreno transitable y respetar los objetos y puertas existentes.     |
| **Erase** (`E`)                                                        | Hacé clic izquierdo o arrastrá. Al tocar cualquier celda de la huella, se quita el objeto completo. Si la celda está libre, vuelve al terreno base `Void`. Para cambiar de lugar un objeto, borralo y volvé a colocarlo.                                    |
| **Resize**                                                             | Ingresá el ancho y el alto, entre 16 y 255 celdas, y presioná **Resize**. El mapa conserva su esquina superior izquierda. Al agrandar se agregan celdas `Void`. Al achicar se recorta el terreno y se rechaza la operación si alguna huella quedaría fuera. |

### Guardar el mundo y usarlo en una partida

Usá **Export World** (`Ctrl+Shift+S`) para guardar todos los escenarios en un JSON. El editor valida los siguientes requisitos antes de escribir el archivo.

| Escenario          | Elementos requeridos                                                                                                                         |
| ------------------ | -------------------------------------------------------------------------------------------------------------------------------------------- |
| Granja             | Punto de aparición de jugadores, al menos una cabaña, portal al pueblo y entrada a la mazmorra.                                              |
| Pueblo             | Tiendas de Marnie, Clint, Pierre y Robin, edificio del centro comunitario y portal a la granja.                                              |
| Centro comunitario | Portal al pueblo y un portal a cada sala de bundles: animales, minería, granja, oro y enemigos.                                              |
| Salas de bundles   | Un portal de regreso al centro comunitario por sala.                                                                                         |
| Mazmorra           | Diez niveles. Cada nivel necesita un marcador de entrada y un portal a la granja. Los niveles 1 a 9 también necesitan un portal de descenso. |

Si el editor informa que falta un elemento, agregalo en el escenario indicado y volvé a exportar. El editor te pide confirmación si intentás cerrar con cambios pendientes.

Para usar el mundo en una partida nueva, guardá el JSON con un nombre propio, por ejemplo `mi_granja.json`, en el directorio `maps/available` que usa el servidor.

## 2. Documentación técnica

### componentes y flujo de edición

- [TerrainCanvas](../editor/terrain_canvas.cpp):Convierte posiciones del mouse a celdas, dibuja terreno, objetos, grilla y vista previa.

- [EditorController](../editor/editor_controller.cpp): Funciona como intermediario entre la vista y el modelo. Mantiene en atributos privados el escenario y herramienta seleccionados. Delega con `applyTo` cada edición al escenario activo.

- [Scenario](../editor/scenario.cpp): Almacena el terreno en un vector de `TileCell` y los objetos en un vector de `PlacedObject`. Se encarga de las reglas de edicíon y redimensión.

- [Catalog](../common/world/catalog_definitions.h): Funciona como un gran diccionario con toda la informacion tanto para el editor como servidory cliente sobre las propiedades de cada elemento del juego.

`TerrainCanvas` traduce el clic a coordenadas de celda y llama a `EditorController::applyTo(x, y)`. El controlador ejecuta `setTerrain`, `placeObject` o `removeObject` según la herramienta activa. Si cambia el escenario, el lienzo emite `scenarioEdited` y la ventana lo marca como modificado.

### Parse a JSON

La raíz es un objeto cuyas claves son los nombres internos de los escenarios. Cada escenario contiene cuatro campos:

| Campo             | Contenido                                                                                                                                                                                                |
| ----------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `width`, `height` | Dimensiones enteras. El editor admite de 16 a 255 celdas por lado.                                                                                                                                       |
| `terrain`         | Matriz de IDs del catálogo. Tiene `height` filas con `width` celdas cada una. La celda `(x, y)` se lee como `terrain[y][x]`.                                                                             |
| `objects`         | Lista de objetos con `definition_id`, `x` e `y`. Las coordenadas identifican la esquina superior izquierda. El catálogo aporta el tamaño, el rol y la posición relativa de la puerta cuando corresponde. |

> Los nombres que espera el servidor son `farm`, `town`, `community_center`, `dungeon1` a `dungeon10`, `animals_bundle`, `mine_bundle`, `farm_bundle`, `gold_bundle` y `enemy_bundle`. Los JSON incluidos en [server/maps/available](../server/maps/available) muestran el formato completo.

### Importación y exportación

- [WorldImporter](../editor/world_importer.cpp) lee el JSON, verifica las dimensiones y la forma de la matriz, carga el terreno y luego aplica las reglas de colocación a cada objeto.

- [WorldExporter](../editor/world_exporter.cpp) ejecuta [WorldValidator](../editor/world_validator.cpp) antes de serializar. El validador revisa los elementos obligatorios de cada escenario presente y exige diez escenarios con nombres que empiezan con `dungeon`.

- Al crear una partida, [JsonParser](../server/json_parser.cpp) exige todos los escenarios del catálogo y rechaza nombres desconocidos. [WorldBuilder](../server/world_builder.cpp) usa los roles y las posiciones para enlazar portales, preparar interiores y determinar dónde aparecen los jugadores.
