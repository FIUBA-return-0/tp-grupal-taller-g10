### Sobre la decisión de diseño del almacenamiento de los parches

Hubo que elegir entre un map con las coordenadas y un vector con un parche por lugar, se terminó decidiendo por el vector debido a que se presupone que la cantidad de parches totales es menor que la cantidad de tiles que entran en la pantalla, por lo que, en cada frame, en vez de tener que revisar en todas las tiles en la camera actualmente, si hay algo en el map, se recorre el vector de parches y se renderiza lo que corresponda.
