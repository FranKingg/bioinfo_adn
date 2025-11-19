#pragma once 

// #pragma once es una directiva del preprocesador que asegura que este archivo 
// de cabecera solo se incluya una vez en la compilación, evitando redefiniciones.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h> // Necesario para asegurar que size_t esté definido

// --- Estructura para la Lista de Posiciones ---
// Nota: Renombrada de 'NodoLista' a 'PosicionNodo' por claridad.
typedef struct PosicionNodo {
    int posicion; // <-- El miembro se llama 'posicion'
    struct PosicionNodo *siguiente;
} PosicionNodo;

// Nota: Renombrada de 'ListaInt' a 'ListaPosiciones' por claridad.
typedef PosicionNodo *ListaPosiciones;

// --- Estructura para el Nodo del Trie (Árbol 4-ario) ---
typedef struct NodoTrie {
    // Los hijos: 0='A', 1='C', 2='G', 3='T'
    struct NodoTrie *hijos[4]; 
    
    // Almacenamiento en el nivel final
    ListaPosiciones posiciones; // Usar el nuevo typedef
    int frecuencia; 
} NodoTrie;

// --- Prototipos de Funciones ---

// Auxiliar: Mapea 'A','C','G','T' a 0, 1, 2, 3
int char_a_indice(char base);

// Creación y Liberación
NodoTrie *crear_nodo();
NodoTrie *crear_arbol(size_t m); // Coherente con g_tamano_gen (size_t)
void liberar_arbol(NodoTrie *nodo);
void liberar_lista(ListaPosiciones lista); // Usar el nuevo typedef

// Inserción
void insertar_posicion(ListaPosiciones *head, int posicion); // Usar el nuevo typedef
void insertar_gen(NodoTrie *raiz, const char *secuencia_gen, size_t m, int posicion); // ¡Correcto!

// Búsqueda (bio search)
void buscar_gen(NodoTrie *raiz, const char *gen, size_t m); // CORRECCIÓN: Usar size_t para 'm'

// Recorrido (bio max, bio min, bio all)
// CORRECCIÓN: Usar size_t para 'm'
void recorrer_y_reportar(NodoTrie *nodo, char *prefijo, int nivel, size_t m, int *max_freq, int *min_freq, const char *operacion);