/*
- Proyecto 
- Rashell Aleck Jiménez Almánzar
- A01715359
- 28/11/2026
 */

/*
- Clase MaxHeap911
- Implementa una cola de prioridad (Max-Heap) mediante memoria dinámica
- para almacenar apuntadores a objetos de tipo T ordenados de mayor a menor
- prioridad (urgencia).
 */

#ifndef MAXHEAP911_H
#define MAXHEAP911_H

template <class T>
class MaxHeap911 {
private:
    int *priorities;            // Arreglo dinámico que almacena las prioridades
    T **data;                   // Arreglo dinámico de apuntadores a los objetos
    unsigned int size;          // Capacidad máxima del Heap
    unsigned int count;         // Cantidad actual de elementos almacenados

    /**
- Calcula el índice del nodo padre de una posición dada.
     *
- Complejidad: O(1)
- @param pos índice del nodo hijo.
- @return índice del nodo padre.
     */
    unsigned int parent(unsigned int pos) const;

    /**
- Calcula el índice del hijo izquierdo de una posición dada.
     *
- Complejidad: O(1)
- @param pos índice del nodo padre.
- @return índice del hijo izquierdo.
     */
    unsigned int left(unsigned int pos) const;

    /**
- Calcula el índice del hijo derecho de una posición dada.
     *
- Complejidad: O(1)
- @param pos índice del nodo padre.
- @return índice del hijo derecho.
     */
    unsigned int right(unsigned int pos) const;

    /**
- Reacomoda el subárbol hacia abajo a partir de una posición
- para conservar la propiedad de Max-Heap.
     *
- Complejidad: O(log n)
- @param pos índice desde donde inicia el reacomodo.
     */
    void heapify(unsigned int);

    /**
- Intercambia dos elementos y sus respectivas prioridades
- dentro de los arreglos internos del Heap.
     *
- Complejidad: O(1)
- @param i primer índice a intercambiar.
- @param j segundo índice a intercambiar.
     */
    void swap(unsigned int, unsigned int);

public:
    /**
- Constructor con parámetros.
     *
- Reserva la memoria dinámica para los arreglos de prioridades
- y apuntadores según la capacidad especificada.
     *
- Complejidad: O(1)
- @param sze capacidad máxima del Heap.
     */
    MaxHeap911(unsigned int) ;

    /**
- Destructor.
     *
- Libera la memoria dinámica de todos los objetos pendientes
- y de los arreglos internos del Heap.
     *
- Complejidad: O(n)
     */
    ~MaxHeap911();

    /**
- Verifica si el Heap se encuentra vacío.
     *
- Complejidad: O(1)
- @return true si no hay elementos, false en caso contrario.
     */
    bool empty() const;

    /**
- Verifica si el Heap alcanzó su capacidad máxima.
     *
- Complejidad: O(1)
- @return true si está lleno, false en caso contrario.
     */
    bool full() const;

    /**
- Inserta un nuevo elemento en el Heap y lo sube hasta su
- posición correspondiente según su urgencia.
     *
- Complejidad: O(log n)
- @param urgency valor de urgencia del elemento.
- @param obj apuntador al objeto que se va a almacenar.
     */
    void add(int, T*);

    /**
- Extrae y devuelve el elemento con mayor urgencia (raíz del Heap),
- reacomodando el árbol para mantener el orden.
     *
- Complejidad: O(log n)
- @return apuntador al objeto más urgente, o 0 si el Heap está vacío.
     */
    T* remove();

    /**
- Obtiene la cantidad actual de elementos en el Heap.
     *
- Complejidad: O(1)
- @return número de elementos almacenados.
     */
    unsigned int getCount() const;

    /**
- Accede al apuntador almacenado en una posición específica
- sin alterar la estructura del Heap (lectura no destructiva).
     *
- Complejidad: O(1)
- @param i índice del elemento a consultar.
- @return apuntador al objeto en la posición i, o 0 si está fuera de rango.
     */
    T* getAt(unsigned int i) const;
};

// Implementaciones de los métodos

template <class T>
unsigned int MaxHeap911<T>::parent(unsigned int pos) const {
    return (pos - 1) / 2;
}

template <class T>
unsigned int MaxHeap911<T>::left(unsigned int pos) const {
    return ((2 * pos) + 1);
}

template <class T>
unsigned int MaxHeap911<T>::right(unsigned int pos) const {
    return ((2 * pos) + 2);
}

template <class T>
MaxHeap911<T>::MaxHeap911(unsigned int sze)  {
    size = sze;
    count = 0;
    priorities = new int[size];
    data = new T*[size];
}

template <class T>
MaxHeap911<T>::~MaxHeap911() {
    delete [] priorities;
    for (unsigned int i = 0; i < count; i++ ) {
        delete data[i];
    }
    delete [] data;
}

template <class T>
bool MaxHeap911<T>::empty() const {
    return (count == 0);
}

template <class T>
bool MaxHeap911<T>::full() const {
    return (count == size);
}

template <class T>
void MaxHeap911<T>::swap(unsigned int i, unsigned int j) {
    int auxPriorities = priorities[i];
    priorities[i] = priorities[j];
    priorities[j] = auxPriorities;

    T* auxData = data[i];
    data[i] = data[j];
    data[j] = auxData;
}

template <class T>
void MaxHeap911<T>::heapify(unsigned int pos) {
    unsigned int le = left(pos);
    unsigned int ri = right(pos);
    unsigned int max_idx = pos; 

    if (le < count && priorities[le] > priorities[max_idx]) {
        max_idx = le;
    }
    if (ri < count && priorities[ri] > priorities[max_idx]) {
        max_idx = ri;
    }
    if (max_idx != pos) {
        swap(pos, max_idx);
        heapify(max_idx);
    }
}

template <class T>
void MaxHeap911<T>::add(int urgency, T* obj)  {
    if (full()) {
        return; 
    }

    unsigned int pos = count;
    count++;
    
    while (pos > 0 && urgency > priorities[parent(pos)]) {
        priorities[pos] = priorities[parent(pos)];
        data[pos] = data[parent(pos)];
        pos = parent(pos);
    }
    priorities[pos] = urgency;
    data[pos] = obj;
}

template <class T>
T* MaxHeap911<T>::remove()  {
    if (empty()) {
        return 0;
    }

    T* auxData = data[0];
    count--;
    priorities[0] = priorities[count];
    data[0] = data[count];
    heapify(0);
    return auxData;
}

template <class T>
unsigned int MaxHeap911<T>::getCount() const { 
    return count; 
}

template <class T>
T* MaxHeap911<T>::getAt(unsigned int i) const { 
    return (i < count) ? data[i] : 0; 
}

#endif /* MAXHEAP911_H */
