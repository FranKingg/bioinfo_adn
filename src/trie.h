#pragma once 

// #pragma once es una directiva del preprocesador que asegura que este archivo 
// de cabecera solo se incluya una vez en la compilación, evitando redefiniciones.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- Estructura para la Lista de Posiciones ---
// Cada nodo de la lista guarda la posición inicial de un gen.
typedef struct NodoLista {
    int posicion;
    struct NodoLista *siguiente;
} NodoLista;

typedef NodoLista *ListaInt;

// --- Estructura para el Nodo del Trie (Árbol 4-ario) ---
typedef struct NodoTrie {
    // Los hijos: 0='A', 1='C', 2='G', 3='T'
    struct NodoTrie *hijos[4]; 
    
    // Almacenamiento en el nivel final
    ListaInt posiciones;
    int frecuencia; 
} NodoTrie;

// --- Prototipos de Funciones ---

// Auxiliar: Mapea 'A','C','G','T' a 0, 1, 2, 3
int char_a_indice(char base);

// Creación y Liberación
NodoTrie *crear_nodo();
NodoTrie *crear_arbol(int m);
void liberar_arbol(NodoTrie *nodo);
void liberar_lista(ListaInt lista);

// Inserción
void insertar_posicion(ListaInt *head, int posicion);
void insertar_gen(NodoTrie *raiz, const char *secuencia_gen, int m, int posicion);

// Búsqueda (bio search)
void buscar_gen(NodoTrie *raiz, const char *gen, int m);

// Recorrido (bio max, bio min, bio all)
void recorrer_y_reportar(NodoTrie *nodo, char *prefijo, int nivel, int m, int *max_freq, int *min_freq, const char *operacion);