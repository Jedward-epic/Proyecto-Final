# To-Do list

Programa de consola en C++ para organizar tareas escolares por clase y prioridad.

## Número de opción y qué hace

| Opción | Qué hace |

- | 1 | Agrega una o varias tareas 
- | 2 | Muestra las tareas en orden de prioridad 
- | 3 | Verifica si existe una tarea (por nombre y clase) 
- | 4 | Calcula el promedio de puntos obtenidos en una clase
- | 5 | Edita una tarea, la marca como completada y asigna su nota
- | 6 | Muestra las tareas completadas (todas o de una clase)
- | 7 | Sale del programa

## Requisitos

Un compilador con soporte para C++14 o superior.

## Uso

Al agregar una tarea, el programa pide:

- Clase
- Nombre de la tarea
- Dificultad (1 a 10)
- Días que faltan para la entrega
- Puntos que vale
- Comentarios (opcional)

Los nombres de clases y tareas distinguen entre mayúsculas y minúsculas.

## La prioridad se calcula

- prioridad = (días restantes × 100) + dificultad

Un número menor significa mayor prioridad.
Primero salen las tareas con la entrega más cercana. Si dos vencen el mismo día, sale primero la de menor dificultad.

## Estructura del código

- Tarea: guarda los datos de cada tarea.
- PriorityQueue: min-heap que ordena las tareas por prioridad. También contiene el menú, la edición y los reportes.
- map<string, set<Tarea>>: agrupa las tareas por clase.

## Limitaciones conocidas

- Los datos no se guardan: se pierden al cerrar el programa.
- El promedio usa los puntos obtenidos, no porcentajes, e incluye como 0 las tareas sin nota.
- Una entrada no numérica donde se espera un número puede causar un ciclo infinito o datos incorrectos.
- No se valida que la dificultad esté entre 1 y 10.
- Si se agrega dos veces la misma tarea en la misma clase, el heap guarda ambas, pero el agrupado por clase solo una.
- Al editar una tarea, el heap podría quedar desordenado, porque al eliminar solo se reacomoda hacia abajo.
- Los días restantes no se actualizan solos.
