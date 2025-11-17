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
        return NULL; // Devuelve NULL en caso de error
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
NodoTrie *crear_arbol_recursivo(int nivel, int m) {
    NodoTrie *nodo = crear_nodo();
    if (nodo == NULL) return NULL;

    // Si no hemos llegado a las hojas (nivel < m - 1), creamos hijos recursivamente.
    if (nivel < m - 1) {
        int i;
        for (i = 0; i < 4; i++) {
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

NodoTrie *crear_arbol(int m) {
    if (m <= 0) return NULL;
    return crear_arbol_recursivo(0, m);
}

// --- Listas Enlazadas (Posiciones) ---

void insertar_posicion(ListaInt *head, int posicion) {
    NodoLista *nuevo_nodo = (NodoLista *)malloc(sizeof(NodoLista));
    if (nuevo_nodo == NULL) {
        perror("Error al asignar memoria para NodoLista");
        exit(EXIT_FAILURE);
    }
    
    nuevo_nodo->posicion = posicion;
    nuevo_nodo->siguiente = *head; 
    *head = nuevo_nodo;            
}

void liberar_lista(ListaInt lista) {
    NodoLista *actual = lista;
    NodoLista *temp;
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

void insertar_gen(NodoTrie *raiz, const char *secuencia_gen, int m, int posicion) {
    if (raiz == NULL) return;
    NodoTrie *actual = raiz;
    int i, indice;

    for (i = 0; i < m; i++) {
        indice = char_a_indice(secuencia_gen[i]);
        if (indice == -1) {
            fprintf(stderr, "Advertencia: Caracter '%c' invalido en la secuencia S. Omitiendo gen.\n", secuencia_gen[i]);
            return;
        }
        
        // Moverse al hijo (el nodo debe existir porque el árbol fue pre-creado)
        actual = actual->hijos[indice];
        if (actual == NULL) {
            // Error, no deberia suceder si crear_arbol_recursivo funcionó correctamente.
            fprintf(stderr, "Error interno: Rama nula al insertar gen.\n");
            return;
        }
    }
    
    // 'actual' es la Hoja: registrar la posición y aumentar la frecuencia
    insertar_posicion(&(actual->posiciones), posicion);
    actual->frecuencia++;
}

// --- Búsqueda (bio search G) ---

static NodoTrie *buscar_gen_nodo(NodoTrie *raiz, const char *gen, int m) {
    NodoTrie *actual = raiz;
    int i, indice;
    
    if (raiz == NULL) return NULL;
    
    for (i = 0; i < m; i++) {
        indice = char_a_indice(gen[i]);
        // Si el gen tiene un caracter inválido o la rama está vacía (no debería)
        if (indice == -1 || actual->hijos[indice] == NULL) {
            return NULL; 
        }
        actual = actual->hijos[indice];
    }
    return actual;
}

void buscar_gen(NodoTrie *raiz, const char *gen, int m) {
    NodoTrie *hoja = buscar_gen_nodo(raiz, gen, m);
    
    if (hoja == NULL || hoja->frecuencia == 0) {
        printf("-1\n");
    } else {
        // Imprimir las posiciones. Como insertamos al inicio, las imprimimos en orden inverso
        // al de aparición en S (es aceptable).
        NodoLista *actual = hoja->posiciones;
        while (actual != NULL) {
            printf("%d ", actual->posicion);
            actual = actual->siguiente;
        }
        printf("\n");
    }
}

// --- Recorrido (bio max, bio min, bio all) ---

// Función auxiliar para imprimir el gen y sus posiciones.
static void imprimir_gen_posiciones(const char *gen, ListaInt posiciones) {
    printf("%s ", gen);
    NodoLista *actual = posiciones;
    while (actual != NULL) {
        printf("%d ", actual->posicion);
        actual = actual->siguiente;
    }
    printf("\n");
}

/*
 * Recorre recursivamente el Trie.
 * - Si operacion es NULL: Imprime todos los genes presentes ('bio all').
 * - Si operacion es "GET_MAX/MIN": Solo actualiza max_freq/min_freq.
 * - Si operacion es "REPORT_MAX/MIN": Imprime los genes que igualan la frecuencia target.
 */
void recorrer_y_reportar(NodoTrie *nodo, char *prefijo, int nivel, int m, int *max_freq, int *min_freq, const char *operacion) {
    if (nodo == NULL) return;

    // Si hemos llegado a la hoja (nivel m-1)
    if (nivel == m - 1) {
        if (nodo->frecuencia > 0) {
            
            // 1. Fase de CÁLCULO (MAX/MIN)
            if (strcmp(operacion, "GET_MAX") == 0) {
                if (nodo->frecuencia > *max_freq) *max_freq = nodo->frecuencia;
            } else if (strcmp(operacion, "GET_MIN") == 0) {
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
    
    // Recorrer nodos internos (nivel < m-1)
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