# Administración de Emergencias para asignar equipo de atención

Este proyecto tiene como objetivo consolidar y priorizar llamadas al 911 para organizar los reportes según el tipo de atención que requieren. Simula un sistema de gestión que recibe llamadas de emergencias registradas por su ID, tipo, distancia, prioridad, tiempo de espera y urgencia (que se calcula a partir de la prioridad y el tiempo de espera). El propósito es determinar qué equipo necesita cada emergencia para que sea atendida de la manera correcta (ya que, por ejemplo, un esguince de rodilla o un asalto no necesitan de bomberos, así como un incendio necesita más que solo una patrulla), despachar primero las más críticas y mantener los reportes ordenados y respaldados en archivo.

---

## Elección de Tecnología y Estructuras de Datos

El programa está hecho en C++ estándar sin depender de librerías externas, por lo que compila y corre sin problemas en Windows, Linux y macOS. 

Para no estar duplicando información, se diseñó un controlador central (`CentroDespacho`) que coordina tres estructuras distintas, cada una pensada para resolver una parte específica del problema:

* **Max-Heap (`MaxHeap911`):** Se escogió una cola de prioridad porque en un centro 911 no se pueden atender las llamadas conforme van llegando (FIFO); si entra un incendio o un paro cardíaco, tiene que pasar antes que un incidente menor. Con el Max-Heap podemos sacar la emergencia más urgente en $O(\log n)$ y consultar cuál sigue en $O(1)$ sin tener que reordenar todo cada vez que llega una llamada. Además, el Heap guarda apuntadores (`Emergencia*`) manejados con memoria dinámica (`new` y `delete`), así que cuando los elementos cambian de posición solo se mueven direcciones de memoria y no se copian objetos completos.
* **Tabla Hash (`HashTable911`):** Se usó para relacionar cada tipo de emergencia con el equipo que necesita (cargado desde `equipos.txt`). En lugar de recorrer toda una lista buscando qué unidad le toca a cada incidente, la Tabla Hash encuentra el equipo correspondiente en tiempo constante $O(1)$ en promedio. 
* **Merge Sort (`MergeSort911`):** Aunque el Heap ya mantiene la llamada más urgente hasta arriba, no ordena el resto de las emergencias por otros criterios. Cuando el operador quiere ver todas las llamadas activas ordenadas por **tiempo de espera** o por **distancia**, el sistema saca una copia temporal de las emergencias activas y las ordena con Merge Sort. Se escogió este algoritmo porque, al ser estable, si dos emergencias tienen exactamente el mismo tiempo de espera o la misma distancia, respeta el orden en el que entraron.

---

## Análisis de Complejidad

Sea **$n$** la cantidad de emergencias activas en el sistema (con capacidad máxima de 100) y **$m$** la cantidad de tipos de emergencia registrados en el catálogo de equipos.

### 1. Algoritmo de ordenamiento (`MergeSort911`)
Merge Sort siempre es $O(n \log n)$ y esto es una ventaja porque no importa si es el peor caso (donde los datos vienen en orden completamente inverso al deseado), caso promedio (donde las emergencias llegan en orden aleatorio), o el mejor caso (donde los datos ya vienen ordenados como se desea): garantizamos que siempre será $O(n \log n)$, lo que significa que el tiempo de ejecución siempre será predecible sin importar cómo entren los reportes. A diferencia de otros sorts, como Quicksort, donde en el peor de los casos cae a $O(n^2)$, Merge Sort asegura siempre la misma complejidad. Sí ocupa más espacio que otros algoritmos porque usa un vector auxiliar de tamaño $O(n)$, pero como para este proyecto no se maneja una cantidad masiva de datos, realmente no afecta el rendimiento.

### 2. Demás componentes del programa
* **`MaxHeap911`:** Tanto insertar una emergencia (`add`) como sacar la más urgente (`remove` + `heapify`) tienen complejidad $O(\log n)$ en el peor caso, porque como máximo recorren la altura del árbol binario para reacomodar las prioridades. Consultar cuántas emergencias hay (`getCount`) y acceder a una posición (`getAt`) toman $O(1)$.
* **`HashTable911`:** Guardar un equipo (`put`) y consultarlo (`contains`, `get`) toman $O(1)$ en caso promedio gracias a la función hash. En un peor caso teórico donde todas las claves cayeran en el mismo índice sería $O(m)$, pero usando un tamaño primo (en este caso 59) se mantiene constante, ya que como un número primo solo se divide entre sí mismo y el 1, habrá un número de residuos más amplio, lo que hará que quede mejor distribuido por todas las casillas, evitando así muchas colisiones.
* **Lectura y escritura de archivos:** Cargar `equipos.txt` toma $O(m)$ porque lee línea por línea e inserta en la Tabla Hash en $O(1)$. Cargar `Emergencia.csv` toma $O(n \log n)$ porque lee $n$ emergencias y cada una se inserta en el Heap en $O(\log n)$. Por otro lado, guardar cambios con `saveCSV()` toma $O(n)$ porque recorre las $n$ emergencias activas del Heap para reescribir el archivo.

### 3. Complejidad por acción del sistema
Si vemos el programa desde lo que hace el usuario en el menú, cada acción tiene este costo:

| Acción en el menú | Qué hace internamente | Tiempo |
| :--- | :--- | :---: |
| **Carga inicial al abrir** | Lee `equipos.txt` ($O(m)$) y carga `Emergencia.csv` al Heap ($O(n \log n)$). | $O(m + n \log n)$ | 
| **1. Despachar emergencia** | Saca la raíz del Heap ($O(\log n)$), busca su equipo en la Hash ($O(1)$), libera memoria con `delete` ($O(1)$) y actualiza el CSV ($O(n)$). | $O(n)$ (sin CSV: $O(\log n)$)* |
| **2. Registrar emergencia** | Revisa que el ID no esté repetido ($O(n)$), la mete al Heap ($O(\log n)$), busca equipo sugerido ($O(1)$) y actualiza el CSV ($O(n)$). | $O(n)$ (sin CSV: $O(\log n)$)|
| **3. Consultar equipo** | Busca el tipo de emergencia directo en la Tabla Hash. | $O(1)$ promedio |
| **4. Mostrar reporte ordenado** | Copia las $n$ emergencias del Heap a un vector ($O(n)$), ordena con Merge Sort ($O(n \log n)$) e imprime la tabla ($O(n)$). | $O(n \log n)$ |
| **5. Salir del programa** | Corre el destructor `~MaxHeap911()` y libera con `delete` las emergencias que quedaron pendientes. | $O(n)$ |

### 4. Complejidad final del programa
* **Complejidad temporal final:** **$O(m + n \log n)$** en la carga inicial y **$O(n \log n)$** por ciclo de operación en el peor caso (cuando se genera un reporte ordenado con Merge Sort). Las operaciones diarias de despachar y registrar una llamada toman $O(\log n)$ en las estructuras de memoria, pero quedan acotadas a $O(n)$ porque el programa respalda los cambios en el CSV en cada movimiento.

---

## Manejo de Archivos y Persistencia

Para que los cambios no se pierdan al cerrar la terminal, el programa trabaja con dos archivos en la misma carpeta del ejecutable:
1. **`equipos.txt`:** Guarda el catálogo de atención separado por punto y coma (`TipoEmergencia;EquipoAsignado`). Si al registrar una llamada el usuario escribe un tipo de emergencia que no está en este archivo, el sistema no rechaza la llamada: le asigna automáticamente `"Unidad medica estandar"` como respaldo.
2. **`Emergencia.csv`:** Guarda las emergencias activas con el formato `id,type,priority,waitTime,distance`. Cada vez que se despacha una emergencia (y se borra de memoria) o se registra una nueva (validando antes que su ID no exista ya en el sistema), `saveCSV()` recorre el Heap de forma no destructiva usando `getCount()` y `getAt(i)` para actualizar el archivo automáticamente.

---

## Instrucciones y consideraciones

Descarga todos los archivos `.h`, `main.cpp`, `equipos.txt` y `Emergencia.csv` en la misma carpeta y corre el programa en la terminal. 

Compilar con: `g++ main.cpp -o main`

Correr en Linux: `./main`

Correr en Windows: `main.exe`
