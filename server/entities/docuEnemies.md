# Docu enemigos

docu muy basica para entender y no olvidarme lo que hice :)

La idea es que todos los enemigos (skull,orc,vampire,skeleton) heredan de una clase base Enemy.

> pq hiciste un polimorfismo distinto al que uso gero para los npcs?

porque es muy distinto a los npcs y cultivos, esos compartían mucha info ( entre atributos y mecánicas) en cambio los
enemigos son bastante mas variados en lo que hacen cuando se mueren y demas. Solo comparten atributos ( y hasta ahí
nomas, no todos comparten ). Por ejemplo, todos los enemigos tienen hp,range of attack, detection range y bla bla, pero
al morir todos tienen un comportamiento distinto ( algunos ni lo tienen) entonces para eso es mejro tener una clase base
que guarde toda la infor en comun y tenga un metodo update comun para todos ( ya que todos se updatean moviendose y
seleccionando un target ) y después cada uno va a agregar sobre esa logica si lo necesita.

> pq tenes funcinoes globales en `Enemy.cpp` ?

porque todavia no se donde ponerlas je. Pienso que position_t debería pasar a ser una clase, pero habría que cambiar
muchas partes del codigo. de paso, uno de esos métodos lo encontre viendo un video que es la distancia entre dos puntos
pero para untablero, se llama distancia de chevychev ( proba flashbacks ). La otra funcion es para clacular el signo de
un numero nada mas, lo que me determina en que direccion me tengo que mover hacia un personaje.

## Skeleton

como tiene un comportamiento especifcio pero que solo interviene cuando el skeleton ya está muerto, no tiene un override
de onDeath ( de hecho este metodo esta overrideado pero no hace nada ) sino que cuando yo quiera updatear el enemigo, se
va a llamar a este update overrideado que se fija si esta muerto y hace _cositas_ y una vez termina, llama al `update`
de enemy, su clase padre, que se va a encargar de decirle como tiene que udpatearse en cuanto a su movimiento.

## Orc

La verdad no hay mucho para decir pq lo unico interesante no lo implementé todavía pq no se como droppear algo :p.

## Skull

Lo mismo, lo interesante que tiene es eltema del flame. Faltaría ver bajo que criterio aparecen con una u otra flame y
el tema de en que direccion atacan, o capaz no es tan necesario. Desde el cliente quizas se puede trazar una linea desde
la posición de la skull al jugador y listo. creeeeo que no es una logica tan wow.

## Vampires

Es el mas feo pq aca hay cosas técnicas :

> Pq usaste un weak_ptr?

Porque sino hay una cosa de _dependencia circular_. Con unique_ptr ni compila porque pide una propiedad exclusiva, asi
que supongamos que usamos un shared_ptr ( pq punteros crudos jamas):

tenes una clase A que apunta a B y una clase B que apunta a A, ambas llamadas o creadas desde main
entonces el contador de "dueños" de cada una es 2 ( una ref de main y otra de la otra clase), cuando termien main y se
libere, estos contadores bajan de 2 a 1. El recurso se libera unicamente cuando el counter llega a 0, asi que los dos
quedan vivos en memoria y hay un memory leak.

por eso se usan weak_ptr y el lock lo unico que hace es que como no tenes un contador, vos primero tenes que asegurarte
que ese recurso existe, entoncces lo que haces es `weak_ptr.lock()` para "castear" ese weak_ptr a un shared_ptr:

```c++
void Vampire::onDeath() { // cuando yo me muera
    if (auto p = partner.lock()) {  // el puntero a mi pareja es valido?
        if (!p->isDead()) {  //esta viv@? 
            p->becomeCrazy(); // me vuelvo loco.
        }
    }
}
```

respecto al tema de los numeros mágicos en vampire::update() no se mucho, o sea chequear por sangre cerca cada 20 ticks
me parece bien, lo que no se mucho es el 3 ese que es como el rango en el que tiene que haber sangre. Me parece que 3
está bien peron o se si debería estar harcodeado o venir del toml. Si fuese lo segundo tendreia sentido ponerlo dentro
de behaviour, pero ahí estariamos obligando que todos los enemigos tengan ese campo. Escucho ofertas...
