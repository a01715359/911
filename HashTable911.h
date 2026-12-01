#ifndef HASHTABLE911_H
#define HASHTABLE911_H

#include <string>
#include <sstream>

template <class Key, class Value>
class HashTable911 {
private:
	unsigned int size;
	unsigned int count;

	Key *keys;
	Key initialKeyContent;
	Value *values;

	unsigned int myHash(const Key k) const;
	long indexOf(const Key) const;

public:
	HashTable911(unsigned int, Key);
	~HashTable911();
	bool full() const;
	bool put(Key, Value);
	bool contains(const Key) const;
	Value get(const Key) ;
	void clear();
	std::string toString() const;
};

template <class Key, class Value>
HashTable911<Key, Value>::HashTable911(unsigned int sze, Key init) 
	: size(sze), count(0), initialKeyContent(init) {
		keys = new Key[size];
		values = new Value[size];
		for (unsigned int i = 0; i < size; i++) {
			keys[i] = initialKeyContent;
		}
	}

template <class Key, class Value>
HashTable911<Key, Value>::~HashTable911() {
    delete [] keys;
	delete [] values;
    keys = 0;
	values = 0;
    size = 0;
    count = 0;
}

template <class Key, class Value>
bool HashTable911<Key, Value>::full() const {
    return (count == size); 
}

template <class Key, class Value>
unsigned int HashTable911<Key, Value>::myHash(const Key k) const {
	unsigned int acum = 0;
	for (unsigned int i = 0; i < k.size(); i++) {
		acum += (int) k[i];
	}
	return acum;
}

template <class Key, class Value>
long HashTable911<Key, Value>::indexOf(const Key k) const {
    if (k == initialKeyContent) {
		return -1;
	}
	
	unsigned int pos = myHash(k) % size; 
	for (unsigned int i = 0; i < size; i++) {
		unsigned int actual = (pos + i) % size;
		if (keys[actual] == k) {
			return actual;
		}
		else if (keys[actual] == initialKeyContent) {
			return -1;
		}	
	}
	return -1;
}

template <class Key, class Value>
bool HashTable911<Key, Value>::put(Key k, Value v) {
    if (k == initialKeyContent) {
		return false;
	}
	long pos = indexOf(k);
	if (pos != -1) {
		values[pos] = v;
		return true;
	}
	if (full() == true) {
		return false;
	}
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
	count = 0;
	for (unsigned int i = 0; i < size; i++) {
		keys[i] = initialKeyContent;
		values[i] = Value();
	}
}

template <class Key, class Value>
std::string HashTable911<Key, Value>::toString() const {
	std::stringstream aux;

	for (unsigned int i = 0; i < size; i++) {
		if (keys[i] != initialKeyContent) {
			aux << "[ " << i << ", " << keys[i] << ", " << values[i] << "]\n";
		}
	}
	return aux.str();
}

#endif /* HASHTABLE911_H */
