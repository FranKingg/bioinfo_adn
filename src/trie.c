#include "trie.h"

// --- Auxiliares y Creación ---

int char_a_indice(char base) {
    switch (base) {
        case 'A': return 0;
        case 'C': return 1;
        case 'G': return 2;
        case 'T': return 3;
        default: return -1;
    }
}

NodoTrie *crear_nodo() {
    NodoTrie *nodo = (NodoTrie *)malloc(sizeof(NodoTrie));
    if (nodo == NULL) {
        perror("Error al asignar memoria para NodoTrie");
        return NULL;
    }
    
    int i;
    for (i = 0; i < 4; i++) {
        nodo->hijos[i] = NULL;
    }
    nodo->posiciones = NULL;
    nodo->frecuencia = 0;
    return nodo;
}

// Función auxiliar recursiva para crear el árbol completo de altura m.
// CORRECCIÓN: 'm' y 'nivel' deberían ser size_t para consistencia, pero int funciona aquí si se maneja correctamente.
NodoTrie *crear_arbol_recursivo(int nivel, size_t m) { 
    NodoTrie *nodo = crear_nodo();
    if (nodo == NULL) return NULL;

    // Si no hemos llegado a las hojas (nivel < m), creamos hijos recursivamente.
    // El Trie para genes de tamaño M tiene M niveles (0 a M-1).
    if (nivel < m) { 
        int i;
        for (i = 0; i < 4; i++) {
            // Pasamos 'm' como size_t, aunque la función auxiliar lo recibe como int
            nodo->hijos[i] = crear_arbol_recursivo(nivel + 1, m); 
            if (nodo->hijos[i] == NULL) {
                // Manejo de error: liberar lo que ya se creó si falla una rama.
                int j;
                for(j=0; j<i; j++) liberar_arbol(nodo->hijos[j]);
                free(nodo);
                return NULL;
            }
        }
    }
    return nodo;
}

// CORRECCIÓN: La firma debe coincidir con trie.h (size_t m)
NodoTrie *crear_arbol(size_t m) {
    if (m == 0) return NULL;
    // La función auxiliar recursiva espera un int para 'nivel'
    return crear_arbol_recursivo(0, m); 
}

// --- Listas Enlazadas (Posiciones) ---

// CORRECCIÓN: La firma usa ListaPosiciones y el miembro 'posicion'
void insertar_posicion(ListaPosiciones *cabeza_ptr, int posicion) {
    // 1. Crear el nuevo nodo
    PosicionNodo *nuevo_nodo = (PosicionNodo *)malloc(sizeof(PosicionNodo));
    
    if (nuevo_nodo == NULL) {
        fprintf(stderr, "Error de memoria al crear nodo de posicion.\n");
        return;
    }
    
    // CORRECCIÓN: El miembro se llama 'posicion' en trie.h
    nuevo_nodo->posicion = posicion; 
    nuevo_nodo->siguiente = NULL; 

    // 2. Adjuntar a la lista:
    
    // Caso A: La lista está vacía
    if (*cabeza_ptr == NULL) {
        *cabeza_ptr = nuevo_nodo;
        return;
    }
    
    // Caso B: Recorrer hasta el final (la cola)
    PosicionNodo *actual = *cabeza_ptr;
    while (actual->siguiente != NULL) {
        actual = actual->siguiente;
    }
    
    // Conectar el último nodo existente al nuevo nodo
    actual->siguiente = nuevo_nodo;
}

// CORRECCIÓN: Usar ListaPosiciones y PosicionNodo
void liberar_lista(ListaPosiciones lista) {
    PosicionNodo *actual = lista;
    PosicionNodo *temp;
    while (actual != NULL) {
        temp = actual;
        actual = actual->siguiente;
        free(temp);
    }
}

// --- Liberación de Memoria ---

void liberar_arbol(NodoTrie *nodo) {
    if (nodo == NULL) return;

    int i;
    for (i = 0; i < 4; i++) {
        liberar_arbol(nodo->hijos[i]);
    }
    
    liberar_lista(nodo->posiciones);
    
    free(nodo);
}

// --- Inserción de Genes (Carga) ---

void insertar_gen(NodoTrie *raiz, const char *secuencia_gen, size_t m, int posicion) {
    if (raiz == NULL) return;
    NodoTrie *actual = raiz;
    int indice;

    for (size_t i = 0; i < m; i++) {
        indice = char_a_indice(secuencia_gen[i]);
        
        if (indice == -1) {
            fprintf(stderr, "Advertencia: Caracter '%c' invalido. Omitiendo gen.\n", secuencia_gen[i]);
            return;
        }
        
        // ** CREAR EL NODO SI NO EXISTE (Lógica Dinámica) **
        if (actual->hijos[indice] == NULL) {
            actual->hijos[indice] = crear_nodo(); 
            
            if (actual->hijos[indice] == NULL) {
                fprintf(stderr, "Error de memoria al crear nuevo nodo Trie.\n");
                return;
            }
        }
        
        // Moverse al siguiente nodo
        actual = actual->hijos[indice];
    }
    
    // Al finalizar el bucle, 'actual' es la hoja
    insertar_posicion(&(actual->posiciones), posicion); 
    actual->frecuencia++;
}
// --- Búsqueda (bio search G) ---

// CORRECCIÓN: Usar size_t m
static NodoTrie *buscar_gen_nodo(NodoTrie *raiz, const char *gen, size_t m) { 
    NodoTrie *actual = raiz;
    int indice; // i debe ser size_t para ser coherente con el argumento m
    
    if (raiz == NULL) return NULL;
    
    for (size_t i = 0; i < m; i++) {
        indice = char_a_indice(gen[i]);
        // Si el gen tiene un caracter inválido o la rama está vacía 
        if (indice == -1 || actual->hijos[indice] == NULL) {
            return NULL; 
        }
        actual = actual->hijos[indice];
    }
    return actual;
}

// CORRECCIÓN: La firma debe coincidir con trie.h (size_t m)
void buscar_gen(NodoTrie *raiz, const char *gen, size_t m) { 
    NodoTrie *hoja = buscar_gen_nodo(raiz, gen, m);
    
    if (hoja == NULL || hoja->frecuencia == 0) {
        printf("-1\n");
    } else {
        // CORRECCIÓN: Usar PosicionNodo y el miembro 'posicion'
        PosicionNodo *actual_pos = hoja->posiciones;
        while (actual_pos != NULL) {
            printf("%d ", actual_pos->posicion);
            actual_pos = actual_pos->siguiente;
        }
        printf("\n");
    }
}

// --- Recorrido (bio max, bio min, bio all) ---

// Función auxiliar para imprimir el gen y sus posiciones.
// CORRECCIÓN: Usar ListaPosiciones
static void imprimir_gen_posiciones(const char *gen, ListaPosiciones posiciones) {
    printf("%s ", gen);
    // CORRECCIÓN: Usar PosicionNodo
    PosicionNodo *actual = posiciones; 
    while (actual != NULL) {
        // CORRECCIÓN: Usar el miembro 'posicion'
        printf("%d ", actual->posicion); 
        actual = actual->siguiente;
    }
    printf("\n");
}

/*
 * Recorre recursivamente el Trie.
 */
// CORRECCIÓN: La firma debe coincidir con trie.h (size_t m)
void recorrer_y_reportar(NodoTrie *nodo, char *prefijo, int nivel, size_t m, int *max_freq, int *min_freq, const char *operacion) {
    if (nodo == NULL) return;

    // Si hemos llegado a la hoja (nivel == m)
    if (nivel == m) {
        if (nodo->frecuencia > 0) {
            
            // 1. Fase de CÁLCULO (MAX/MIN)
            if (strcmp(operacion, "GET_MAX") == 0) {
                if (nodo->frecuencia > *max_freq) *max_freq = nodo->frecuencia;
            } else if (strcmp(operacion, "GET_MIN") == 0) {
                // Solo inicializa min_freq si el gen actual es la primera frecuencia > 0
                if (nodo->frecuencia < *min_freq || *min_freq == -1) *min_freq = nodo->frecuencia;
            }
            
            // 2. Fase de REPORTE (ALL, MAX, MIN)
            else if (strcmp(operacion, "ALL") == 0) {
                imprimir_gen_posiciones(prefijo, nodo->posiciones);
            } else if (strcmp(operacion, "REPORT_MAX") == 0 && nodo->frecuencia == *max_freq) {
                imprimir_gen_posiciones(prefijo, nodo->posiciones);
            } else if (strcmp(operacion, "REPORT_MIN") == 0 && nodo->frecuencia == *min_freq) {
                imprimir_gen_posiciones(prefijo, nodo->posiciones);
            }
        }
        return;
    }
    
    // Recorrer nodos internos (nivel < m)
    const char bases[] = "ACGT";
    int i;
    for (i = 0; i < 4; i++) {
        if (nodo->hijos[i] != NULL) {
            // Reconstruir el gen (prefijo) para el siguiente nivel
            prefijo[nivel] = bases[i];
            prefijo[nivel + 1] = '\0';
            
            recorrer_y_reportar(nodo->hijos[i], prefijo, nivel + 1, m, max_freq, min_freq, operacion);
        }
    }
}