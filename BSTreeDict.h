#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"

template <typename V>
class BSTreeDict: public Dict<V> {

    private:
        BSTree<TableEntry<V>>* tree;

    public:
	//Constructor
        BSTreeDict(){
	    tree = new BSTree<TableEntry<V>>();
	}
	//Destructor
	~BSTreeDict(){
	    delete tree;
	}
	//Inserta una clave y su valor en el diccionario
	void insert(std::string key, V value) override{
		tree->insert(TableEntry<V>(key, value));
	}
	//Busca valor asociado a una clave
	V search(std::string key) const override{
		TableEntry<V> entry = tree->search(TableEntry<V>(key));
		return entry.value;
	}
	//Elimina una clave del diccionario y devuelve su valor
		V remove(std::string key) override{
			V val = search(key);
			tree->remove(TableEntry<V>(key));
			return val;
	}
        //Devuelve el número de elementos en el diccionario
	int entries() const override{
		return tree->size();
	}	
	//Sobrecarga del operador[]
	 V operator[](std::string key) const{
		return search(key);
	 }	
	//Sobrecarga del operador << para imprimir el diccionario
		friend std::ostream& operator<<(std::ostream& out, const BSTreeDict<V>& btd){
			out << *(btd.tree);
			return out;
		} 
};

#endif
