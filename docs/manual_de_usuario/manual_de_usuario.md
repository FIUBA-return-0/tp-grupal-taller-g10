# Manual de usuario
¡Bienvenido!, gracias por probar nuestro juego. Se trata de una copia con funcionalidades reducidas del Stardew Valley original, donde podrás cultivar, tener animales, comerciar e incluso adentrarte en las desafiantes cavernas. Ganás la partida cuando completas todos los bundles del centro comunitario, pero podrás seguir jugando después de eso; lo importante es que te diviertas y hagas lo mejor de tu granja.
![jugador en granja](./imgs/1.png)

## Índice
- [Instalación](#instalación)
- [Ejecución](#ejecución)
  - [Sobre jugar en LAN](#sobre-jugar-en-lan)
  - [Conexión de servidor en diferentes redes](#conexión-de-servidor-en-diferentes-redes)
  - [Entrando al juego](#entrando-al-juego)
- [Menú principal](#menú-principal)
  - [Crear partida](#crear-partida)
  - [Unirse a una partida](#unirse-a-una-partida)
- [Primeros pasos en el juego](#primeros-pasos-en-el-juego)
  - [Controles](#controles)
- [Cultivos parte 1](#cultivos-parte-1)
- [Interactuar con NPCs](#interactuar-con-npcs)
- [Tipos de cultivos](#tipos-de-cultivos)
- [Cultivos parte 2](#cultivos-parte-2)
  - [Cosechar](#cosechar)
  - [Calidad de ítems](#calidad-de-ítems)
- [Animales](#animales)
- [Minería](#minería)
- [Enemigos](#enemigos)
- [Sobre las cavernas](#sobre-las-cavernas)
- [Sobre los desmayos](#sobre-los-desmayos)
- [Sobre dormir](#sobre-dormir)
- [Centro comunitario](#centro-comunitario)
- [Decoración](#decoración)
  - [Uso del cofre](#uso-del-cofre)
- [Chat](#chat)
- [Regalos](#regalos)
- [Cheats](#cheats)
- [Editor](#editor)
- [Configuración del servidor](#configuración-del-servidor)
  - [Cargar un mapa del editor en el servidor](#cargar-un-mapa-del-editor-en-el-servidor)
- [Listo, ¡A disfrutar!](#listo-a-disfrutar)

## Instalación
Antes que nada, veamos cómo acceder al juego. Es de acceso libre y está disponible en nuestro [repo de GitHub](https://github.com/FIUBA-return-0/tp-grupal-taller-g10), está probado y diseñado para funcionar a la perfección en Ubuntu 24.04, pero podes probar jugarlo en tu sistema operativo favorito y si algo no funciona, puedes [abrirnos un issue](https://github.com/FIUBA-return-0/tp-grupal-taller-g10/issues/new/choose).


Dicho esto, vamos a instalarlo. Ejecutá el siguiente comando que va a clonar el repositorio e instalarte el juego de manera automática.

> [!NOTE]
> Es probable que se te pida tu contraseña para sudo, porque tal vez no tengas todas las dependencias para el juego en tu sistema, pero es solo para correr apt.

```bash
git clone https://github.com/FIUBA-return-0/tp-grupal-taller-g10.git
cd tp-grupal-taller-g10
./install.sh
```

Una vez ejecutado lo anterior, ya deberías tener en tu escritorio los tres accesos directos para correr el juego (servidor, cliente y editor).

## Ejecución
Para jugar, debes tener en cuenta que requerís un servidor para que uno o varios clientes jueguen. Si querés jugar con amigos, tenés que considerar el hecho de que alguno tenga el servidor y los otros accedan a él.

(Si vas a jugar solo ignora estas aclaraciones)
### Sobre jugar en LAN
Si todos están en la misma red LAN (o sea, conectados al mismo Wi-Fi o por cable al router), vas a poder acceder simplemente con el puerto y la IP interna o privada, para conocerla, en Ubuntu ejecutá: `hostname -I`, de todas formas tenés que revisar que la computadora con el servidor no tenga el firewall bloqueando la conexión entrante, si no lo activaste vos, en Ubuntu no hay ninguno por defecto.

### Conexión de servidor en diferentes redes
Ahora, si no están en el mismo lugar físico y no están bajo conexión LAN, deben usar algún método para lograr la conexión, hay dos métodos sin intermediarios, abrir puertos en tu router y usar IPv4 (podes buscar en YouTube como hacerlo según la marca de tu router), o, usar IPv6 si ambos la tienen disponible, esta última no requiere abrir puertos. Fijate si tenés disponible, acá [https://test-ipv6.com/](https://test-ipv6.com/) y simplemente pasásela a tu amigo.


Otro método es usar algún túnel VPN que crean artificialmente una conexión LAN entre computadores en distintas redes, a través de la Internet, para eso puedes buscar más información en YouTube, te recomiendo el método de IPv6 si todos tus amigos la tienen disponible.


Una vez hayas elegido el método a usar, tene en cuenta también que si activaste algún firewall en el sistema que tiene el servidor, no van a podes acceder a él tus amigos, tené en cuenta abrir el puerto correspondiente en el mismo. Luego, abri el servidor usando el acceso directo en tu escritorio.

### Entrando al juego
Teniendo todos acceso al servidor, o si vas a jugar solo, podes entonces abrir el cliente desde el acceso directo en tu escritorio. Vas a ver lo siguiente:
![pantalla de conexión](./imgs/2.png)
allí debes completar tu nombre de usuario (el que se va a ver en tu nametag y en el chat), la ip del servidor, ya sea la IPv4 o IPv6, o podes poner simplemente `localhost` si estás jugando solo o sos el que está corriendo el servidor en su computadora. Con respecto al puerto, deja el default, a menos que lo hayas cambiado al abrir puertos o al abrir el servidor.

## Menú principal
Una vez hayas podido conectarte vas a ver lo siguiente:
![menu principal](./imgs/3.png)
como podrás ver tenés tres botones, si sos el primero de tus amigos que entra o vas a jugar solo, tenés que tocar NEW, si no, JOIN, con el código que te dio tu amigo que la creo.

### Crear partida
El primero que entre deberá crearla; una vez apretado el botón NEW, verás lo siguiente:
![pantalla de customización en new](./imgs/4.png)
aquí deberás vestir a tu personaje a tu gusto, luego elegir un nombre para la partida y un mapa, aquí seguramente te aparecerán los que están creados por defecto, pero luego podrás importar los tuyos propios que hagas con el editor.


Una vez creada la partida, cuando presiones el `Ok`, te llevará al juego, una vez adentro, tocá <kbd>ESC</kbd> y podrás ver el código de la partida, guardalo porque lo necesitas para volver a entrar o pasarselo a tus amigos para que entren.

### Unirse a una partida
Si en vez de `NEW` tocas `JOIN`, vas a ver lo siguiente:
![pantalla de insertar codigo de partida para join](./imgs/5.png)
aquí lo que tienes que hacer es colocar el código que te paso tu amigo que haya creado la partida o el de una partida que ya hayas creado antes y estuviste jugando.


Si es la primera vez que entras, también te va a pedir que vistas tu personaje, si no, se guarda solo.

## Primeros pasos en el juego
No te voy a decir especificamente qué hacer en bien entras al juego, porque no hay ningún requisito específico, podes hacer lo que quieras en el mundo, empezar recorriendolo, ir directo a las cavernas, o a poner tu cama en la casa, ¡Lo que elijas!


### Controles
Lo que sí, te indico los controles básicos para que tengas en cuenta:
- <kbd>W</kbd>, <kbd>A</kbd>, <kbd>S</kbd>, <kbd>D</kbd>: mover tu jugador.
- <kbd>M</kbd>: Abrir el minimapa.
- <kbd>T</kbd>: Abrir el chat.
- <kbd>ESC</kbd>: Menú de pausa
- <kbd>F11</kbd>: Alternar la pantalla completa.


Todas las interfaces que abras por encima del juego, como el chat, el minimapa o la interfaz de un NPC, se pueden cerrar tanto con <kbd>ESC</kbd> como con la cruz arriba a la derecha.


Para interactuar con las cosas del mundo o el terreno vas a usar tu mouse, cosas como arar la tierra o regar un cultivo son con click izquierdo y poner la cama o plantar una semilla son con click derecho, pero no te preocupes, te explico mejor a continuación en cada paso.


## Cultivos parte 1
Gran parte del juego es la granja, la misma la vas a ir creando tanto con cultivos como con animales, lo primero que tenés que hacer para plantar algo es arar la tierra:


Necesitas tener la azada <img src="./imgs/azada.png" alt="azada" width="18" height="18" /> en la mano (tocá <kbd>3</kbd> o movete por tu inventario con la ruedita del mouse). Luego hace click izquierdo sobre un terreno arable, tené en cuenta que no vas a poder arar por ejemplo en caminos, pero sí en el pasto.


Perfecto, ahora tienes el terreno arado, pero, ¿qué plantamos?, vamos a buscar una semilla...


Para conseguir semillas vas a necesitar ir a ver a Pierre, busca su casa en el minimapa (<kbd>M</kbd>) y ve hasta allí. Tené en cuenta que para cambiar de la granja al pueblo vas a ver un teleport: <img src="./imgs/teleport.png" alt="teleport" width="18" height="18" />, pasalo por encima y cambias de mapa.


## Interactuar con NPCs
Cuando llegues entra a su casa caminando hacia la puerta y, una vez adentro, tocalo a él para ver su interfaz de comercio: vas a ver lo siguiente:
![ventana de pierre](./imgs/6.png)
La ventana de los npcs es bastante intuitiva, verás que tenés a la derecha una lista de items, esos son los que le podes comprar, hay varios NPCs en el juego, luego puedes ir a verlos y ver qué compran y qué venden, en este caso tenemos a Pierre que se encarga de las cosas de la granja, podemos comprarle semillas o venderle los frutos de nuestra cosecha.


Para comprarle algo a un NPC solo debes clickear en algún item en la lista de la derecha y si tienes dinero y espacio en tu inventario, te lo otorgará. Mientras que para venderle algo, puedes tocarlo en tu inventario o en la lista más pequeña a la izquierda.

## Tipos de cultivos
Te explico brevemente los tipos de cultivos que tiene el juego para que puedas elegir (considerá también el dinero que tenés disponible mirando arriba a la izquierda).

- Frutilla <img src="./imgs/base.png" alt="frutilla" width="18" height="18" /><br>
La debes regar dos veces al día y tarda cuatro días en estar lista, además tiene la peculiaridad de después de la primera cosecha vuelve a dar fruta a los dos días.
- Cebolla de verdeo <img src="./imgs/cebolla.png" alt="cebolla" width="18" height="18" /><br>
Tiene que ser regada tres veces al día y está lista en solo dos días, es la más rápida.
- Papa <img src="./imgs/papa.png" alt="papa" width="20" height="18" /><br>
Debe ser regada dos veces al día, pero es la menos quisquillosa, si te llegases a saltear un riego no pasa nada (evitalo porque perdes calidad), la podes cosechar en tres días.
- Calabaza <img src="./imgs/calabaza.png" alt="calabaza" width="20" height="18" /><br>
Es la que menos riego necesita, con una vez por día basta, pero tarda siete días para estar terminada.


Entonces, nos quedamos en comprar alguna para plantar, elegí sabiamente y cuando la tengas, volve a la granja.

## Cultivos parte 2
Simplemente, sobre la tierra arada que habías dejado, dale click derecho con la semilla que compraste y se va a plantar (si no podes, considera que podes interactuar con las cosas, hasta con dos bloques de distancia).


Como te había dicho en cada tipo de cultivo, vas a necesitar regarlos dependiendo de cada tipo, según requiera cada uno, para regarlo busca en tu inventario la regadera <img src="./imgs/regadera.png" alt="regadera" width="18" height="18" />, con esta seleccionada, tocá la planta y la regas, ¡así de simple!


Recordá regar tus plantas todos los días y según cada una requiera, así logras conseguir los items de mejor calidad (valen más dinero y sirven para completar el juego), a continuación te explico qué calidades hay:

### Calidad de ítems
- **Base** <img src="./imgs/base.png" alt="item base" width="18" height="18" />
- **Bueno** <img src="./imgs/bueno.png" alt="item bueno" width="18" height="18" /> (estrella plateada)
- **Excelente** <img src="./imgs/excelente.png" alt="item excelente" width="18" height="18" /> (estrella dorado)
- **Increíble** <img src="./imgs/increible.png" alt="item increíble" width="18" height="18" /> (estrella violeta)
- **Perfecta** <img src="./imgs/perfecto.png" alt="item perfecto" width="18" height="18" /> (contorno blanco)


La calidad de los ítems te influye en el precio que tienen al venderlos y es importante porque algunas habitaciones del centro comunitario requieren un ítem de una calidad específica para completarlas.

### Cosechar
Para cosechar un cultivo, cuando veas un signo de exclamación arriba de él, es porque ya está listo, simplemente dale click derecho encima y lo obtendras si tienes espacio en tu inventario

## Animales
Aparte de los cultivos, otra cosa que puedes hacer para hacer próspera tu granja, es llenarla de animales, los disponible son dos, gallina y vaca, las vacas las podrás ordeñar cada dos días y obtener leche, haciendoles click sin nada en la mano, mientras que las gallinas dejarán huevos en tu granja que podrás recoger pasandoles por encima. Para conseguirlos ve a ver a Marnie, busca su tienda en tu mapa. Una vez se los compres aparecerán solos en tu granja, de la misma manera que si los vendes, desaparecerán solos en de tu granja. Tené en cuenta que hay un límite de animales de cada tipo que puedes tener.

## Minería
Una parte no menor del juego es adentrarte en las cavernas y conseguir minerales, estos los puedes vender en el pueblo y también los necesitas para completar una habitación del centro comunitario.


Para encontrar las cavernas, buscala la entrada en tu minimapa y dirigete hacia ella, una vez adentro, ten mucho cuidado con los enemigos, de los cuales hablaremos en un momento. Toma tu pico y busca las menas que aparecen allí dentro, ten en cuenta que algunas requieren que piques varias veces hasta obtener el mineral.


Entre las cosas que podes encontrar están:
- Carbón <img src="./imgs/carbon.png" alt="mena de carbon" width="32" height="32" /><br>
el cual es muy común y fácil de minar, pero también poco valioso
- Lapislázuli <img src="./imgs/lapis.png" alt="mena de lapislázuli" width="32" height="32" /><br>
es medianamente común y valioso, tiene la pecularidad de que algunas veces se puede romper y que no obtengas nada ¡mina con cuidado!
- Plata <img src="./imgs/plata.png" alt="mena de plata" width="32" height="32" /><br>
es mucho más valioso y poco común, pero cuando lo obtengas ten cuidado, porque siempre los orcos están atentos a él.
- Oro <img src="./imgs/oro.png" alt="mena de oro" width="32" height="32" /><br>
Solo aparece después del quinto nivel y es poco común, pero si lo ves minalo, porque es muy valioso.


Una vez obtenidos los minerales, para comerciarlos puedes buscar en tu minimapa la casa de Clint y visitarlo, o también, puedes dirigirte al centro comunitario y comenzar a completar la habitación de minerales.

## Enemigos
Como te dije recién, debés tener mucho cuidado porque puedes morir si entras desprevenido en las cavernas, hay varios tipos de enemigos, te hago un resumen a continuación:


- Esqueletos <img src="./imgs/esqueleto.png" alt="esqueleto enemigo" width="17" height="17" /><br>
Combaten cuerpo a cuerpo y no son tan dificiles de matar, pero debes tener cuidado porque pueden revivir luego de un tiempo
- Orcos <img src="./imgs/orco.png" alt="orco enemigo" width="24" height="17" /><br>
Son de una dificultad un poco superior y su particularidad es que aparecen siempre en grupo, ¡mucho cuidado!
- Vampiros <img src="./imgs/vampiro.png" alt="vampiro enemigo" width="14" height="18" /><br>
Son los más dificiles a los cuales te puedes enfrentar, siempre aparecen en pareja, la vampira es rápida y el vampiro hace más daño, pero tené cuidado si matas a uno porque el otro que quede en pie se volverá el doble de violento. También tene especial cuidado porque si moris e intentas volver, por tu sangre derramada, reviven si se murieron.
- Calaveras <img src="./imgs/calavera.png" alt="calavera enemigo" width="17" height="30" /><br>
Contra estas directamente no debés enfrentarte porque no tienes capacidad de vencerlas, debes huir lo más rapido que puedas si ves una, te empezará a disparar llamas, las azules son las comunes y las verdes teneles especial cuidado porque hacen el doble de daño, aunque son más lentas.


Lo bueno que cualquiera de estos, una vez muertos, puede que te den oro, que también podrás comerciar con Clint.


Si te les acercas y entras en su rango, te empezarán a perseguir, la mayoría te intentará atacar cuerpo a cuerpo, mientras que la calavera te disparará llamas. Para defenderte de ellos debes sacar tu espada y darles click, así los golpearás, verás como baja la barra de vida. Está atento abajo a la derecha a tu vida y energía, porque golpear gasta energía y si te golpean pierdes vida, y si te quedas sin alguna de las dos te puedes desmayar, pero ya te detallaré sobre eso en un momento.

## Sobre las cavernas
Tené en cuenta que la caverna tiene diez niveles, pero cuando entres siempre entrarás por el nivel 1, para pasar al siguiente nivel debes llegar hasta una escalera <img src="./imgs/escalera.png" alt="escalera para pasar de nivel" width="18" height="18" /> que todos los niveles tienen, una vez llegues al último, habrás completado la caverna y saldrás devuelta a tu granja.

## Sobre los desmayos
Si se diese el caso que no fueras tan bueno contra los enemigos y tu vida llegase a 0, te desmayarías, esto va a provocar que pase el día pero tendrás la penalización de que aparecerás con mitad de vida y energía al día siguiente. También puede pasar que te desmayes por otras dos situaciones, que te quedes sin energía por hacer muchas cosas o que lleguen las dos de la mañana y no hayas estado durmiendo, cualquiera de estas opciones te harán desmayarte y pasará el día, aparecerás devuelta en tu cama. Tené en cuenta que si hay otros jugadores, tendrás que esperar a que todos duerman para que pase el día.

## Sobre dormir
Como dije, el no dormir antes de las dos de la mañana, te acarrea una penalización, así que lo mejor es que coloques tu cama en la cabaña y la des click derecho para poder dormir, te preguntará por confirmación, y si estás solo, pasará el día, si hay varios jugadores, deberás esperar a que todos duerman o se desmayen.
![jugador a punto de dormir](./imgs/11.png)
Cuando duermas se guardará tu progreso en el juego, si todos los jugadores salen antes, se perderá.

## Centro comunitario
Ahora que ya sabes todo esto, te puedo contar sobre el centro comunitario, como ya había adelantado, para terminar el juego se requiere que completes todas las habitaciones del centro comunitario, para encontrarlo, buscalo en tu minimapa y dirígete a él, allí dentro vas a ver indicadores para entrar a las distintas habitaciones como estos: <img src="./imgs/teleport_centro.png" alt="teleport centro comunitatio" width="18" height="18" />, camina sobre él y entrarás, allí dentro te aparecerá el botón para mostrar la misión que se requiere hacer para completar esa habitación: <img src="./imgs/repair.png" alt="repair button" width="45" height="18" />, tocalo y vas a ver la interfaz con instrucciones:
![bundle sin completar](./imgs/7.png)
Como habras intuido, con donar, si tienes lo necesario, se irá completando, por ejemplo, aquí tengo 32 de oro y toqué el botón y me marca el avance:
![bundle intermedio](./imgs/8.png)
una vez lo termines por completo, se pondrá todo verde y habrás terminado esa habitación
![bundle terminado](./imgs/9.png)
una vez termines todas, habrás ganado el juego.


Tené en cuenta el caso especial de la habitación que requiere cosas de combate: que no hay botón de donar porque las cosas se van a marcar solas cuando las vayas logrando.


Otra importante aclaración que tengo que hacerte es que si estás jugando con amigos, no tienen que preocuparse por lograr todos lo mismo, porque el centro comunitario lo pueden lograr todos juntos, si uno dona algo o logra alguna misión, se les marcará a todos.

## Decoración
Puede que tu granja te parezca un poco vacía y falta de gracia, así que, cuando consigas algo de dinero, puedes considerar visitar a Robin, buscala en el mapa y visita su tienda, allí puedes adquirir todo tipo de decoraciones que podrás poner en tu granja con click derecho, y para sacarlo simplemente es con click izquierdo, siempre y cuando tengas espacio en tu inventario. Tené en cuenta que no vas a poder poner cosas en el pueblo, solo en tu granja. Una de las cosas que te recomiendo que le compres es un cofre, que podrás usar para guardar tus cosas, te será muy útil mientras progreses porque no te alcanzará tu inventario.

### Uso del cofre
Para poner cosas en un cofre, acercate a él, abrilo con click derecho y podes poner tus cosas en él tocandolas en tu inventario, de la misma manera, si las tocas en el cofre y tenés espacio, se te van a ir al inventario.

## Chat
Usar el chat es muy simple, debes tocar la <kbd>T</kbd> y se abrirá, para un mensaje para todos solo debes escribirlo y tocar enter, pero si quieres enviar uno privado, debes anteponer un `@` y el nombre del jugador, ejemplo: `@jugador1 hola` y solo le llegará a él.

## Regalos
Otra cosa que tal vez te sea útil es enviar regalos a otro jugador, lo único que debes hacer es seleccionarlo en tu inventario con el número o la rueda del mouse y luego tocar al otro jugador, esto hará que al otro se le abra la interfaz para aceptarlo o rechazarlo:
![ventana de ofrecimiento de regalo](./imgs/10.png)
una vez lo acepete, saldrá de tu inventario y se agregará al suyo. Tené en cuenta que debes estar cerca para poder hacerlo y que no se pueden regalar los ítems con los que apareciste (pico, espada, cama, etc.).

## Cheats
Si querés probar rápido alguna parte del juego, o saltearte algo, podes usar los cheats, hay de varios tipos, todos antepuestos de una barra, se escriben en el chat, algunos con argumentos y otros no:

- `/hp <nueva vida>`: cambia tu vida a la que pongas.
- `/energy <nueva energía>`: cambia tu energía a la que pongas.
- `/gold <cantidad>`: suma o resta la cantidad de oro que pongas, a tu oro (cantidad puede ser un valor negativo o positivo).
- `/bundle <tipo>`: completa automáticamente el tipo de habitación del centro comunitario que pongas, los tipos disponible son: `crops` , `metals`, `animals`, `money`, `enemies`.
- `/bundles`: completa automáticamente todas las habitaciones del centro comunitario y gana el juego.

## Editor
El editor te va a servir para poder personalizar tus mapas, aunque también puedes hacer tus mapas desde 0. Para abrirlo, usa el tercer acceso directo en tu escritorio que se creó luego de la instalación
![editor](./imgs/12.png)
Usá el botón de importar mapas si ya tenías alguno o para usar alguno de los que vienen por defecto como base (puedes buscarlos en `$HOME/.local/share/stardew-g10/server/maps/available`).


Si no elegís algun mapa como base, vas a ver una ventana con el mapa completamente vacío, a tu derecha tendrás tres columnas para seleccionar, con cosas para colocar, tiles de terreno, edificios y puntos de teletransporte (para moverte entre mapas).
![pallete de cosas para colocar](./imgs/14.png)
simplemente elijes algo y haciendo click en el lienzo se coloca, también puedes arrastrar y pintar deslizando.


Para cambiar el mapa que estás editando arriba en el centro está el dropdown para poder hacerlo.
![dropdown](./imgs/13.png)


Una vez hayas terminado de dejar a tu gusto todos los mapas, arriba a la izquierda tienes el botón para exportarlo, para poder hacerlo el mapa tiene que ser válido, es decir, tener todos los teleports necesarios, edificios requeridos, etc. Si algo falta, te lo hará saber.
![export](./imgs/15.png)

## Configuración del servidor
Con las configuraciones por defecto vas a poder jugar sin ningún problema, pero si quieres puedes editar varios ajustes de la partida en un archivo del servidor, tené en cuenta que no se aplica hasta que lo reinicies.


Para hacerlo, abrí en tu editor favorito el archivo `$HOME/.config/stardew-g10/config.toml`


En ese archivo hay una extensa cantidad de cosas que puedes configurar, los nombres son explicativos, pero te dejo algunos de los que capaz te sean útiles, aquí listados:
- [party_config]: `max_players`: cantidad máxima de jugadores por partida.
- [global_config] `day_velocity`: puede ser `slow`, `medium` o `fast`, cambia la velocidad con la que pasa el tiempo en el juego.
- [global_config.player] `default_energy`, `default_hp`: la vida con la que aparecen después de dormir y cuando entran por primera vez los jugadores.


Puedes revisar el resto e ir probando, puedes modificar muchas cosas, como los enemigos, su daño y velocidad de aparición, costos y precios de venta, etc.


### Cargar un mapa del editor en el servidor
Para cargar un mapa a tu servidor y que te salga en la pantalla de configurar partida debes exportar el mapa desde el editor a: `$HOME/.local/share/stardew-g10/server/maps/available`, con eso y reiniciarlo ya aparecerá en la lista.


## Listo, ¡A disfrutar!
Eso es todo lo que necesitás saber para empezar. Ahora te toca a vos, espero que te guste nuestro juego. Si algo no funciona como esperabas o tenés ideas para mejorar el juego, podés [abrir un issue](https://github.com/FIUBA-return-0/tp-grupal-taller-g10/issues/new/choose) en el repo.

¡Gracias por jugar!
