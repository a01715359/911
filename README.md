# Administración de Emergencias para asignar equipo de atención

Este proyecto tiene como objetivo consolidar y priorizar llamadas al 911 para organizar los reportes según el tipo de atención que requieren. Simula un sistema de gestión que recibe llamadas de emergencias registradas por su ID, tipo, distancia, prioridad, tiempo de espera y urgencia (que se calcula a partir de la prioridad y el tiempo de espera). El propósito es determinar qué equipo necesita cada emergencia para que sea atendida de la manera correcta (ya que, por ejemplo, un esguince de rodilla o un asalto no necesitan de bomberos, así como un incendio necesita más que solo una patrulla), despachar primero las más críticas y mantener los reportes ordenados y respaldados en archivo.

---

## SICT0301: Evalúa los componentes

### 1. Algoritmo de ordenamiento (`MergeSort911`)
Merge Sort siempre es O(n log n) y esto es una ventaja porque no importa si es el peor caso (donde los datos vienen en orden completamente inverso al deseado), caso promedio (donde las emergencias llegan en orden aleatorio), o el mejor caso (donde los datos ya vienen ordenados como se desea): garantizamos que siempre será O(n log n), lo que significa que el tiempo de ejecución siempre será predecible sin importar cómo entren los reportes. A diferencia de otros sorts, como Quicksort, donde en el peor de los casos cae a O(n^2), Merge Sort asegura siempre la misma complejidad. Sí ocupa más espacio que otros algoritmos porque usa un vector auxiliar de tamaño O(n), pero como para este proyecto no se maneja una cantidad masiva de datos, realmente no afecta el rendimiento.

| Acción / Método | Complejidad temporal |
| :--- | :--- |
| **`ordenarReporte`** (Ordenamiento completo) | O(n log n) | 
| **`mergeSplit`** (División de la lista) | O(log n) niveles | 
| **`mergeArray` y `copyArray`** (Unión y copia) | O(n) por nivel |

### 2. Demás componentes del programa
* **`MaxHeap911`:** Tanto insertar una emergencia (`add`) como sacar la más urgente (`remove` + `heapify`) tienen complejidad O(log n) en el peor caso. Consultar cuántas emergencias hay (`getCount`) y acceder a una posición (`getAt`) toman O(1).

| Acción / Método | Complejidad temporal |
| :--- | :--- |
| **`add`** (Registrar emergencia) | Mejor caso: O(1)<br>Peor caso: O(log n) | 
| **`remove`** (Despachar más urgente) | O(log n) | 
| **`getAt`** (Consultar sin extraer) | O(1) | 

* **`HashTable911`:** Guardar un equipo (`put`) y consultarlo (`contains`, `get`) toman O(1) en caso promedio gracias a la función hash. En un peor caso teórico donde todas las claves cayeran en el mismo índice sería O(n), pero usando un tamaño primo (en este caso 59) se mantiene constante, ya que como un número primo solo se divide entre sí mismo y el 1, habrá un número de residuos más amplio, lo que hará que quede mejor distribuido por todas las casillas, evitando así muchas colisiones.

| Acción / Método | Complejidad temporal | 
| :--- | :--- |
| **`put`** (Insertar o actualizar) | Promedio: O(1)<br>Peor caso: O(n) | 
| **`get` y `contains`** (Consultar equipo) | Promedio: O(1)<br>Peor caso: O(n) | 
| **`clear` y `toString`** (Limpiar y mostrar) | O(n) | 

* **Lectura y escritura de archivos:** Cargar `equipos911.txt` toma O(n) porque lee línea por línea e inserta en la Tabla Hash en O(1). Cargar `Emergencia.csv` toma O(n log n) porque lee n emergencias y cada una se inserta en el Heap en O(log n). Por otro lado, guardar cambios con `saveCSV()` toma O(n) porque recorre las n emergencias activas del Heap para reescribir el archivo.

`CentroDespacho`:

| Acción / Método | Complejidad temporal | 
| :--- | :--- |
| **`loadEquipment`** (Cargar equipos) | Promedio: O(n)<br>Peor caso: O(n^2) | 
| **`loadCSV`** (Cargar emergencias) | O(n log n) |
| **`registrarEmergencia`** (Registrar nueva) | O(n) (inserta en Heap en O(log n), pero valida ID duplicado y guarda con `saveCSV()` en O(n))|
| **`despacharEmergencia`** (Atender más urgente) | O(n) (extrae del Heap en O(log n), pero actualiza el archivo con `saveCSV()` en O(n))| 
| **`consultarEquipo`** (Buscar equipo) | Promedio: O(1)<br>Peor caso: O(n) |
| **`mostrarReporteOrdenado`** (Generar reporte) | O(n log n) |

### 3. Complejidad final del programa

| Tipo | Complejidad | Explicación |
| :--- | :--- | :--- |
| **Temporal** | **O(n log n)** | Aunque las búsquedas en la tabla hash (O(1)) y los reacomodos del heap (O(log n)) son muy rápidos, el rendimiento general del programa está marcado por sus procesos más pesados, que son cargar las n emergencias iniciales desde el archivo CSV y ordenar el reporte completo con Merge Sort, ambos de orden O(n log n). |
| **Espacial** | **O(n)** | El uso de memoria crece de forma lineal respecto al número de emergencias almacenadas en el Max-Heap, los equipos registrados en la Tabla Hash y la copia temporal que genera Merge Sort para mostrar el reporte.|

--- 

## SICT0302: Toma decisiones
Para no estar duplicando información, se diseñó un controlador central (`CentroDespacho`) que coordina tres estructuras distintas, cada una pensada para resolver una parte específica del problema:

* **Max-Heap (`MaxHeap911`):** Se escogió una cola de prioridad porque en un centro 911 no se pueden atender las llamadas conforme van llegando (FIFO); si entra un incendio o un paro cardíaco, tiene que pasar antes que un incidente menor. Con el Max-Heap podemos sacar la emergencia más urgente en O(log n) y consultar cuál sigue en O(1) sin tener que reordenar todo cada vez que llega una llamada. Además, el Heap guarda apuntadores (`Emergencia*`) manejados con memoria dinámica (`new` y `delete`), así que cuando los elementos cambian de posición solo se mueven direcciones de memoria y no se copian objetos completos.
* **Tabla Hash (`HashTable911`):** Se usó para relacionar cada tipo de emergencia con el equipo que necesita (cargado desde `equipos911.txt`). En lugar de recorrer toda una lista buscando qué unidad le toca a cada incidente, la Tabla Hash encuentra el equipo correspondiente en tiempo constante O(1) en promedio. 
* **Merge Sort (`MergeSort911`):** Aunque el Heap ya mantiene la llamada más urgente hasta arriba, no ordena el resto de las emergencias por otros criterios. Cuando el operador quiere ver todas las llamadas activas ordenadas por **tiempo de espera** o por **distancia**, el sistema saca una copia temporal de las emergencias activas y las ordena con Merge Sort. Se escogió este algoritmo porque, al ser estable, respeta el orden relativo en caso de empate y garantiza siempre un rendimiento O(n log n)

---

## SICT0303: Implementa acciones científicas
Este proyecto cuenta con las siguientes clases: 

- **`CentroDespacho.h`:** Administra las estructuras, coordina el registro/despacho de llamadas y maneja los archivos.
- **`Emergencia.h`:** Modela cada llamada con sus atributos y el cálculo de urgencia.
- **`HashTable911.h`:** Almacena y consulta el equipo asignado a cada tipo de emergencia.
- **`MaxHeap911.h`:** Mantiene priorizadas las emergencias activas para despachar primero la más crítica.
- **`MergeSort911.h`:** Ordena las emergencias activas por tiempo de espera o distancia para el reporte.

### Consulta de información en las estructuras
Y permite consultar los datos almacenados de diferentes formas desde el menu:

- **Tabla Hash (`HashTable911`):** Con la opción *Consultar equipo por tipo*, el usuario busca un tipo de emergencia y obtiene el equipo asignado.
- **Max-Heap (`MaxHeap911`):** Con la opción *Despachar emergencia más urgente*, se consulta y extrae la emergencia con mayor prioridad.
- **Reporte ordenado (`MergeSort911`):** Con la opción *Mostrar reporte ordenado*, se extraen las emergencias activas del heap y se ordenan para consulta según el criterio elegido (mayor tiempo de espera o menor distancia).

### Lectura de archivos (carga de datos)
Al iniciar el programa se cargan automáticamente los datos iniciales desde archivos locales hacia las estructuras:
Lee el archivo de texto "equipos911.txt" con los tipos de emergencia y sus equipos asignados, y los inserta en la hash.
De igual forma, lee el archivo csv "Emergencia.csv" línea por línea, separa los campos de cada emergencia (ID, tipo, prioridad, espera y distancia) y los carga en el heap.

### Escritura de archivos (guardado de datos)
El sistema actualiza automáticamente el archivo **`Emergencia.csv`**. Cada vez que cambian las emergencias activas en el `MaxHeap911` (al registrar una nueva o despachar la más urgente), el archivo se sobrescribe con los datos actualizados para que la información se conserve entre ejecuciones.

---

## SEG0701: Cultura digital

Utilizo un programa en C++ para simular el funcionamiento de una central de despacho 911, permitiendo al operador registrar llamadas, atender primero las más urgentes, consultar qué equipo enviar y ver reportes ordenados desde un menú sencillo en consola. 

Elegí las herramientas que se usaron en el proyecto porque se adaptan justo a lo que necesita el sistema: un Max-Heap para sacar siempre la emergencia más crítica, una Tabla Hash para buscar rápido el equipo asignado, Merge Sort para ordenar los reportes sin desacomodar las llamadas activas, y archivos CSV y de texto para cargar y guardar los cambios automáticamente sin usar una base de datos compleja.

---

## Manejo de Archivos
1. **`equipos911.txt`:** Guarda el catálogo de atención separado por punto y coma. Si al registrar una llamada el usuario escribe un tipo de emergencia que no está en este archivo, el sistema no rechaza la llamada, sino que le asigna automáticamente `"Unidad medica estandar"` como respaldo.
2. **`Emergencia.csv`:** Guarda las emergencias activas con el formato `id,type,priority,waitTime,distance`. Cada vez que se despacha una emergencia (y se borra de memoria) o se registra una nueva (validando antes que su ID no exista ya en el sistema), `saveCSV()` recorre el Heap de forma no destructiva usando `getCount()` y `getAt(i)` para actualizar el archivo automáticamente.

---

## Limitaciones y casos donde puede fallar el programa

El programa funciona correctamente en condiciones normales, pero hay algunos casos donde puede fallar o comportarse distinto si los datos no se ingresan como se espera:

- **Validación de entrada en consola:** El usuario siempre debe poner el tipo de dato indicado en cada campo (enteros o decimales en opciones de menú, prioridad, tiempo de espera y distancia). Si se escribe texto por error, la lectura de consola (`cin`) puede fallar y trabar las siguientes preguntas, ya que se mantuvo una lectura sencilla sin manejo avanzado de errores.
- **Errores en los archivos de entrada:** Se asume que los archivos de datos tienen sus columnas completas, sin comas extra dentro de los textos y con números válidos donde corresponde. Si el archivo está mal escrito, el programa puede fallar al cargarlo.
- **Límite de espacio:** Tanto el Max-Heap como la tabla hash tienen un tamaño fijo. Si llegan a llenarse, ya no aceptan más registros nuevos.
- **Búsquedas exactas en la tabla hash:** Al consultar equipo, la palabra debe escribirse exactamente igual a como está guardada, respetando mayúsculas, minúsculas, acentos y espacios.

---

## Instrucciones y consideraciones

Descarga todos los archivos `.h`, `main.cpp`, `equipos911.txt` y `Emergencia.csv` en la misma carpeta y corre el programa en la terminal. 

Compilar con: `g++ main.cpp -o main`

Correr en Linux: `./main`

Correr en Windows: `main.exe`
