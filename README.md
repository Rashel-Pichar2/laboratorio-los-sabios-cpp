# Sistema de Gestion de Laboratorio - Centro Educativo Los Sabios

## Descripcion del caso
El laboratorio de informatica del **Centro Educativo Los Sabios** controla sus computadoras en un cuaderno y en ocasiones asigna equipos ocupados o danados. Esta aplicacion de consola en C++ utiliza una clase `Computadora` (con atributos privados, constructor, getters/setters con validacion de RAM > 0, `asignar()`, `liberar()`, `reportarDano()`, `reparar()` y `mostrarInformacion()`) y un `std::vector<Computadora>` para administrar el inventario mediante un menu interactivo.

## Datos de entrada
- Cantidad inicial de equipos (minimo 3) y datos de cada computadora (codigo, marca y memoria RAM en GB).
- Seleccion de opcion del menu principal y del equipo sobre el cual operar.
- Nuevos valores de memoria RAM al actualizar.

## Proceso
- Se almacenan los objetos `Computadora` en un `std::vector` usando `push_back()`.
- Se validan las entradas del usuario (por ejemplo, que la RAM sea mayor que 0) y se evitan operaciones invalidas (como asignar un equipo ocupado o danado, o liberar uno disponible).
- Se aplican las restricciones del diseno: sin herencia, sin polimorfismo, sin atributos publicos, sin variables globales y sin `goto`.

## Salida y capturas de pantalla
El programa muestra mensajes claros de confirmacion o error en consola y permite consultar todos los equipos registrados y su estado actual.

- Captura 1 (Inventario / listado de equipos): `![Captura 1](captura1.png)`
- Captura 2 (Validacion de error / estado del equipo): `![Captura 2](captura2.png)`
