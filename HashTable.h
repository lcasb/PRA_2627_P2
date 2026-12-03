#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"
#include "../PRA_2627_P2/ListLinked.h"  // ¡Asegúrate de ajustar esta ruta según tu estructura!

template <typename V>
class HashTable: public Dict<V> {

    private:
        int n;                                  // Número de elementos almacenados
        int max;                                // Tamaño de la tabla hash (número de cubetas)
        ListLinked<TableEntry<V>>* table;       // Array de punteros a listas enlazadas

        // Función hash privada
        int h(std::string key) {
            int sum = 0;
            for (int i = 0; i < (int)key.length(); i++) {
                sum += (int)key.at(i);
            }
            return sum % max;
        }

    public:
        // Constructor
        HashTable(int size) {
            max = size;
            n = 0;
            table = new ListLinked<TableEntry<V>>[max];
        }

        // Destructor
        ~HashTable() {
            delete[] table;
        }

        // Devuelve el número total de cubetas
        int capacity() {
            capacity:
            return max;
        }

        // Sobrecarga del operador []
        V operator[](std::string key) {
            int pos = h(key);
            TableEntry<V> entry(key);
            for (int i = 0; i < table[pos].size(); i++) {
                if (table[pos].get(i) == entry) {
                    return table[pos].get(i).value;
                }
            }
            throw std::runtime_error("ERROR: Clave no encontrada en la tabla hash.");
        }

        // --- Métodos heredados de Dict<V> ---

        void insert(std::string key, V value) override {
            int pos = h(key);
            TableEntry<V> entry(key, value);
            for (int i = 0; i < table[pos].size(); i++) {
                if (table[pos].get(i) == entry) {
                    throw std::runtime_error("ERROR: La clave ya existe en el diccionario.");
                }
            }
            table[pos].prepend(entry);
            n++;
        }

        V search(std::string key) override {
            int pos = h(key);
            TableEntry<V> entry(key);
            for (int i = 0; i < table[pos].size(); i++) {
                if (table[pos].get(i) == entry) {
                    return table[pos].get(i).value;
                }
            }
            throw std::runtime_error("ERROR: Clave no encontrada.");
        }

        V remove(std::string key) override {
            int pos = h(key);
            TableEntry<V> entry(key);
            for (int i = 0; i < table[pos].size(); i++) {
                if (table[pos].get(i) == entry) {
                    V val = table[pos].get(i).value;
                    table[pos].remove(i);
                    n--;
                    return val;
                }
            }
            throw std::runtime_error("ERROR: Clave no encontrada para eliminar.");
        }

        int entries() override {
            return n;
        }

        // Sobrecarga del operador << para imprimir la tabla hash
        friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th) {
            out << "HashTable [entries: " << th.n << ", capacity: " << th.max << "]\n";
            for (int i = 0; i < th.max; i++) {
                out << "Cubeta " << i << ": ";
                for (int j = 0; j < th.table[i].size(); j++) {
                    out << th.table[i].get(j) << " ";
                }
                out << "\n";
            }
            return out;
        }
};

#endif
