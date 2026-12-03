#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

template <typename T> 
class BSTree {
    private:
        //miembros privados
	int nelem; 
	BSNode<T>* root;

	//Método recursivo privado para la búsqueda de elementos
	BSNode<T>* search(BSNode<T>* n, T e) const{
		if(n==nullptr){
			throw std::invalid_argument("Elemento no encontrado");
		}else if(n->elem < e){
			return search(n->right, e);
		}else if(n->elem > e){
			return search(n->left, e);
		}else{
			return n;
		}
	}

	//Método recursivo privado para la inserción ordenada de elementos
	BSNode<T>* insert(BSNode<T>* n, T e){
		if(n == nullptr){
			return new BSNode<T>(e);
		}else if(n->elem == e){
			throw std::runtime_error("Elemento duplicado");
		}else if(n->elem < e){
			n->right = insert(n->right, e);
		}else{
			n->left = insert(n->left, e);
		}
		return n;
	}
	//Recorrido inorden para mostrar los elementos ordenados de menor a mayor
		void print_inorder(std::ostream& out, BSNode<T>* n) const{
			if(n != nullptr){
				print_inorder(out, n->left);
				out << n->elem << " ";
				print_inorder(out, n->right);
			}
		}	
	//Método recursivo que devuelve el elemento de máximo valor
		T max(BSNode<T>* n) const{
			if(n == nullptr){
				throw std::runtime_error("Árbol vacío");
			}else if(n->right != nullptr){
				return max(n->right);
			}else{
				return n->elem;
			}
		}
	//Método recursivo que elimina el elemento de máximo valor
		BSNode<T>* remove_max(BSNode<T>* n){
			if(n->right == nullptr){
				BSNode<T>* aux = n->left;
				delete n;
				return aux;
			}else{
				n->right = remove_max(n->right);
				return n;
			}
		}
	//Método recursivo para la eliminación de elementos
		BSNode<T>* remove(BSNode<T>* n, T e){
			if(n == nullptr){
				throw std::runtime_error("Elemento no encontrado");
			}else if(n->elem < e){
				n->right = remove(n->right, e);
			}else if(n->elem > e){
				n->left = remove(n->left, e);
			}else{
				if(n->left == nullptr && n->right != nullptr) {
					n->elem = max(n->left);
					n->left = remove_max(n->left);
				}else{
					BSNode<T>* aux = (n->left != nullptr) ? n->left : n->right;
					delete n;
					return aux;
				}
			}
			return n;
		}
		//Método Recursivo para liberación de memoria dinámica
			void delete_cascade(BSNode<T>* n){
				if(n != nullptr){
					delete_cascade(n->left);
					delete_cascade(n->right);
					delete n;
				}
			}
    public:
        // Constructor por defecto 
	   BSTree():nelem(0), root(nullptr) {}
	//Destructor
	   ~BSTree(){
		delete_cascade(root);
	}
	//Devuelve el número de elementos del árbol
	int size() const{
		return nelem;
	}
        //Método lanzadera de búsqueda
	T search(T e) const{
		return search(root, e)->elem;
	}
	//Sobrecarga del operador[]
	T operator[](T e) const{
		return search(e);
	}
	//Método lanzadera de inserción
	void insert(T e){
		root = insert(root, e);
		nelem++;
	}
	//Método lanzadera de eliminación
	void remove(T e){
		root = remove(root, e);
		nelem--;
	} 
	//Sobrecarga global del operador << para imprimir el ABB en orden
	friend std::ostream& operator<<(std::ostream& out, const BSTree<T>& bst){
		bst.print_inorder(out, bst.root);
		return out;
	}
};	
#endif
