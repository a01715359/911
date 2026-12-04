/*
 * Proyecto
 * Rashell Aleck Jiménez Almánzar
 * A01715359
 * 20/09/2026
 */

/*
 * Clase HashTable911
 * Guarda datos en pares de llave y valor usando una tabla hash.
 * Permite agregar, buscar y consultar información de forma rápida
 * usando sondeo lineal cuando dos llaves caen en el mismo lugar.
 */

#ifndef HASHTABLE911_H
#define HASHTABLE911_H

#include <string>
#include <sstream>

template <class Key, class Value>
class HashTable911 {
private:
	unsigned int size;      // Capacidad máxima de la tabla
	unsigned int count;     // Cantidad de elementos guardados actualmente

	Key *keys;              // Arreglo para guardar las llaves
	Key initialKeyContent;  // Valor especial que marca una casilla vacía
	Value *values;          // Arreglo para guardar los valores

	/**
	 * Convierte una llave en un número para calcular su posición.
	 *
	 * Recorre cada letra de la llave y suma su valor numérico (código ASCII)
	 *
	 * @param k Llave a la que se le va a calcular el número.
	 * @return Número obtenido a partir de la llave.
	 */
	unsigned int myHash(const Key k) const;

	/**
	 * Busca la posición donde está guardada una llave en la tabla.
	 *
	 * Calcula la casilla inicial y avanza de uno en uno hasta encontrar
	 * la llave o toparse con una casilla vacía.
	 *
	 * @param k Llave que se desea buscar.
	 * @return Índice donde está la llave, o -1 si no existe.
	 */
	long indexOf(const Key) const;

public:
	/**
	 * Constructor con parámetros.
	 *
	 * Crea los arreglos de llaves y valores con el tamaño indicado
	 * y llena todas las casillas con el valor de casilla vacía.
	 *
	 * @param sze Tamaño total de la tabla.
	 * @param init Valor que representa una casilla vacía.
	 * @return Objeto HashTable911 listo para usarse.
	 */
	HashTable911(unsigned int, Key);

	/**
	 * Destructor de la tabla hash.
	 *
	 * Libera la memoria de los arreglos de llaves y valores para
	 * evitar fugas de memoria.
	 *
	 * @param
	 * @return
	 */
	~HashTable911();

	/**
	 * Revisa si la tabla ya está completamente llena.
	 *
	 * @param
	 * @return true si ya no caben más datos, false si todavía hay espacio.
	 */
	bool full() const;

	/**
	 * Agrega una llave con su valor a la tabla.
	 *
	 * Si la llave ya existe, solo actualiza su valor. Si es nueva,
	 * busca la primera casilla libre y la guarda ahí.
	 *
	 * @param k Llave a guardar.
	 * @param v Valor asociado a esa llave.
	 * @return true si se guardó o actualizó con éxito, false si no se pudo.
	 */
	bool put(Key, Value);

	/**
	 * Revisa si una llave existe dentro de la tabla.
	 *
	 * @param k Llave que se quiere verificar.
	 * @return true si la llave está guardada, false si no se encontró.
	 */
	bool contains(const Key) const;

	/**
	 * Obtiene el valor guardado para una llave específica.
	 *
	 * @param k Llave que se quiere consultar.
	 * @return Valor asociado a la llave, o un valor vacío por defecto 
	 * si no existe.
	 */
	Value get(const Key) ;

	/**
	 * Borra todos los elementos de la tabla.
	 *
	 * Reinicia el contador a cero y vuelve a marcar todas las casillas 
	 * como vacías.
	 *
	 * @param
	 * @return
	 */
	void clear();

	/**
	 * Convierte el contenido de la tabla en un texto legible.
	 *
	 * Recorre la tabla y junta únicamente las casillas que sí tienen datos.
	 *
	 * @param
	 * @return Cadena con la posición, llave y valor de cada elemento 
	 * guardado.
	 */
	std::string toString() const;
};

// Implementaciones de los métodos

template <class Key, class Value>
HashTable911<Key, Value>::HashTable911(unsigned int sze, Key init)
	: size(sze), count(0), initialKeyContent(init) {
		// Reserva espacio para llaves y valores
		keys = new Key[size];
		values = new Value[size];
		// Marca todas las casillas como vacías al inicio
		for (unsigned int i = 0; i < size; i++) {
			keys[i] = initialKeyContent;
		}
	}

template <class Key, class Value>
HashTable911<Key, Value>::~HashTable911() {
    // Libera la memoria dinámica y reinicia los atributos
    delete [] keys;
	delete [] values;
    keys = 0;
	values = 0;
    size = 0;
    count = 0;
}

template <class Key, class Value>
bool HashTable911<Key, Value>::full() const {
    // Está llena cuando los elementos guardados igualan el tamaño total
    return (count == size); 
}

template <class Key, class Value>
unsigned int HashTable911<Key, Value>::myHash(const Key k) const {
	unsigned int acum = 0;
	// Suma el valor numérico de cada carácter de la llave
	for (unsigned int i = 0; i < k.size(); i++) {
		acum += (int) k[i];
	}
	return acum;
}

template <class Key, class Value>
long HashTable911<Key, Value>::indexOf(const Key k) const {
    // No permite buscar el valor que representa una casilla vacía
    if (k == initialKeyContent) {
		return -1;
	}
	
	// Calcula la casilla donde debería empezar la búsqueda
	unsigned int pos = myHash(k) % size; 
	for (unsigned int i = 0; i < size; i++) {
		// Avanza de uno en uno dando la vuelta al llegar al final
		unsigned int actual = (pos + i) % size;
		if (keys[actual] == k) {
			return actual;
		}
		// Si encuentra un espacio vacío, significa que la llave no está
		else if (keys[actual] == initialKeyContent) {
			return -1;
		}	
	}
	return -1;
}

template <class Key, class Value>
bool HashTable911<Key, Value>::put(Key k, Value v) {
    // Rechaza guardar una llave igual al valor de casilla vacía
    if (k == initialKeyContent) {
		return false;
	}

	// Si la llave ya existe, solo reemplaza su valor
	long pos = indexOf(k);
	if (pos != -1) {
		values[pos] = v;
		return true;
	}

	// Si la tabla está llena, ya no se pueden agregar llaves nuevas
	if (full() == true) {
		return false;
	}

	// Busca la primera casilla libre a partir de la posición inicial
	unsigned int initial = myHash(k) % size;
	for (unsigned int i = 0; i < size; i++) {
		unsigned int actual = (initial + i) % size;
		if (keys[actual] == initialKeyContent) {
			keys[actual] = k;
			values[actual] = v;
			count++;
			return true;
		}
	}
	return false;
}

template <class Key, class Value>
bool HashTable911<Key, Value>::contains(const Key k) const {
	// Si indexOf devuelve una posición válida, la llave sí está
	long pos = indexOf(k);
	if (pos != -1) {
		return true;
	}
	else {
		return false;
	}
}

template <class Key, class Value>
Value HashTable911<Key, Value>::get(const Key k)  {
	// Busca la llave; si existe regresa su valor, si no regresa un valor
	// por defecto
	long pos = indexOf(k);
	if (pos != -1) {
		return values[pos];
	}
	else {
		return Value();
	}
}

template <class Key, class Value>
void HashTable911<Key, Value>::clear() {
	// Reinicia el contador y limpia todas las casillas
	count = 0;
	for (unsigned int i = 0; i < size; i++) {
		keys[i] = initialKeyContent;
		values[i] = Value();
	}
}

template <class Key, class Value>
std::string HashTable911<Key, Value>::toString() const {
	std::stringstream aux;

	// Agrega al texto únicamente las casillas que no están vacías
	for (unsigned int i = 0; i < size; i++) {
		if (keys[i] != initialKeyContent) {
			aux << "[ " << i << ", " << keys[i] << ", " 
			<< values[i] << "]\n";
		}
	}
	return aux.str();
}

#endif /* HASHTABLE911_H */
