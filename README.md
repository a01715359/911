# Administración de Emergencias para asignar equipo de atención
Este proyecto tiene como objetivo consolidar y priorizar llamadas al 911 para organizar los reportes según el tipo de atención que requieren. Simula un sistema de gestión que recibe llamadas de emergencias registradas por su id, tipo, distancia, prioridad, tiempo de espera y urgencia (que se calcula a partir de la prioridad y tiempo de espera). El propósito es determinar qué equipo necesita cada emergencia para que sea atendida de la manera correcta (ya que, por ejemplo, un esguince de rodilla o un asalto no necesitan de bomberos, así como un incendio necesita más que solo una patrulla) y mantener los reportes ordenados para su consulta y exportación.

# Análisis de Complejidad
Merge Sort siempre es n log n y esto es una ventaja porque no importa si es el peor caso (donde los datos vienen en orden completamente inverso al deseado), caso promedio (donde las emergencias llegan en orden aleatorio), o el mejor caso (donde los datos ya vienen ordenados como se desea), garantizamos que siempre será n log n (lo que significa que el tiempo de ejecución siempre será predecible sin importar cómo entren los reportes). A diferencia de otros Sorts, como por ejemplo el Bucket Sort o Quicksort, donde en el peor de los casos ambos son O(n^2), Merge Sort asegura que siempre será la misma complejidad. Sí, ocupa más espacio que otros Sorts (ya que es O(n)), pero como para este proyecto no se está manejando una masiva cantidad de datos, realmente no afecta mucho.

# Elección de Tecnología
Se escogió implementar un Merge Sort porque permite ordenar y agrupar los registros por tipo de emergencia para identificar qué equipo requiere cada bloque de reportes, manteniendo todos los datos completos para su exportación. Además, al ser un algoritmo estable, cuando varias emergencias comparten el mismo tipo (por ejemplo, varios incendios o varios choques), Merge Sort asegura que dentro de ese grupo la primera emergencia que llega sí quede antes que la segunda.

# Instrucciones y consideraciones
Descarga los archivos y corre el programa en la terminal. El programa solo corre en la consola y está hecho con C++ estándar por lo que corre en todos los sistemas operativos.

Añade la información de la emergencia que desees, sin embargo, recuerda asegurarte de ingresar de forma correcta el tipo de dato.

Compilar con: `g++ main.cpp -o main`

Correr en Linux: `./main`

Correr en Windows: `main.exe`
