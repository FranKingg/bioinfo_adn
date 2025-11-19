#include "trie.h"

// Variables de estado global
NodoTrie *g_raiz = NULL; 
size_t g_tamano_gen = 0; 

// Prototipos de manejo de comandos
void handle_start(const char *arg);
void handle_read(const char *arg);
void handle_search(const char *arg);
void handle_max();
void handle_min();
void handle_all();
void handle_help();
void handle_exit();

// Auxiliar para validar el contenido del gen
int es_gen_valido(const char *gen, size_t m) {
    if (strlen(gen) != m) return 0;
    
    for (size_t i = 0; i < m; i++) { 
        if (char_a_indice(gen[i]) == -1) return 0;
    }
    return 1;
}

// Función principal
int main(void) {
    char linea[1024]; 
    char comando[32]; 
    char argumento[1024]; 
    int args_leidos;

    printf("--- BioSearch v1.0 ---\n");
    
    while (1) {
        printf(">bio ");
        
        if (fgets(linea, sizeof(linea), stdin) == NULL) {
            handle_exit();
            break; 
        }
        
        argumento[0] = '\0'; 
        args_leidos = sscanf(linea, "%31s %1023[^\n]", comando, argumento);

        if (args_leidos < 1) continue; 
        
        // --- Despacho de Comandos ---
        
        if (strcmp(comando, "start") == 0) {
            if (args_leidos == 2) handle_start(argumento);
            else printf("Error: Uso correcto: bio start <tamano_gen>\n");
        } 
        else if (strcmp(comando, "read") == 0) {
            if (g_raiz == NULL) printf("Error: Debe inicializar el arbol primero con 'bio start'.\n");
            else if (args_leidos == 2) handle_read(argumento);
            else printf("Error: Uso correcto: bio read <archivo.txt>\n");
        } 
        else if (strcmp(comando, "search") == 0) {
            if (g_raiz == NULL) printf("Error: Debe inicializar el arbol primero con 'bio start'.\n");
            else if (args_leidos == 2) handle_search(argumento);
            else printf("Error: Uso correcto: bio search <gen>\n");
        } 
        else if (strcmp(comando, "max") == 0) {
            if (g_raiz == NULL) printf("Error: Debe inicializar el arbol primero con 'bio start'.\n");
            else handle_max();
        }
        else if (strcmp(comando, "min") == 0) {
            if (g_raiz == NULL) printf("Error: Debe inicializar el arbol primero con 'bio start'.\n");
            else handle_min();
        }
        else if (strcmp(comando, "all") == 0) {
            if (g_raiz == NULL) printf("Error: Debe inicializar el arbol primero con 'bio start'.\n");
            else handle_all();
        }
        else if (strcmp(comando, "exit") == 0) {
            handle_exit();
            break;
        } else if (strcmp(comando, "help") == 0) {
            handle_help();
            // Eliminado el 'break' para que el programa no se cierre al usar 'help'
        } 
        else {
            printf("Error: Comando desconocido. Comandos validos: start, read, search, max, min, all, help, exit.\n");
        }
    }

    return 0;
}

// --- Implementación de Handlers ---

void handle_start(const char *arg) {
    int m = atoi(arg);
    if (m <= 0) {
        printf("Error: El tamano del gen debe ser un entero positivo.\n");
        return;
    }
    
    if (g_raiz != NULL) {
        liberar_arbol(g_raiz);
    }

    g_tamano_gen = (size_t)m;
    // Llamada a crear_arbol con el tipo corregido size_t
    g_raiz = crear_arbol(g_tamano_gen); 
    
    if (g_raiz != NULL) {
        // CORREGIDO: Usar %zu para imprimir size_t
        printf("Tree created with height %zu\n", g_tamano_gen);
    } else {
        printf("Error: Fallo la creacion del arbol (problema de memoria).\n");
    }
}

void handle_read(const char *arg) {
    FILE *f = fopen(arg, "r");
    if (f == NULL) {
        perror("Error al abrir el archivo");
        return;
    }

    char *secuencia_S = NULL;
    size_t capacidad = 0;
    size_t total_leido = 0;
    const size_t BLOCK_SIZE = 4096;

    // --- 1. Lectura Dinámica del Archivo ---
    char buffer[BLOCK_SIZE];
    
    while (fgets(buffer, sizeof(buffer), f) != NULL) {
        size_t len_leida = strlen(buffer);
        size_t nuevo_total = total_leido + len_leida;

        if (nuevo_total + 1 > capacidad) {
            capacidad = nuevo_total + BLOCK_SIZE;
            char *temp = (char *)realloc(secuencia_S, capacidad);
            if (temp == NULL) {
                perror("Error de realloc");
                if (secuencia_S) free(secuencia_S);
                fclose(f);
                return;
            }
            secuencia_S = temp;
        }

        strcpy(secuencia_S + total_leido, buffer);
        total_leido = nuevo_total;
    }
    
    fclose(f);

    // --- 2. Limpieza de Saltos de Línea y Validación ---
    
    if (secuencia_S == NULL) {
        printf("Error: Archivo vacio o no se pudo leer la secuencia S.\n");
        return;
    }

    size_t i = 0;
    size_t j = 0;
    while (i < total_leido) {
        char c = secuencia_S[i];
        if (c != '\n' && c != '\r') {
            secuencia_S[j++] = c;
        }
        i++;
    }
    
    total_leido = j; 
    secuencia_S[total_leido] = '\0'; 

    
    // --- 3. Validación de Longitud ---
    
    if (total_leido < g_tamano_gen) {
        // CORREGIDO: Usar %zu para imprimir size_t
        printf("Advertencia: Secuencia S (%zu) es demasiado corta para genes de tamano %zu.\n", total_leido, g_tamano_gen);
        free(secuencia_S);
        return;
    }

    // --- 4. Carga de Genes en el Trie ---
    
    size_t n = total_leido; // total_leido ya es size_t
    size_t m = g_tamano_gen;
    char gen_temp[m + 1]; 
    
    for (size_t i = 0; i <= n - m; i++) {
        strncpy(gen_temp, secuencia_S + i, m);
        gen_temp[m] = '\0'; 
        
        // Llamada a insertar_gen con los tipos correctos
        insertar_gen(g_raiz, gen_temp, m, i);
    }
    
    free(secuencia_S);
    printf("Sequence S read from file\n");
}
// --- Implementación de Funciones de Consulta ---


void handle_search(const char *arg) {
    // La variable m ya no se usa como int, se toma directamente de la global size_t
    
    if (!es_gen_valido(arg, g_tamano_gen)) {
        // CORREGIDO: Usar %zu para imprimir size_t
        printf("Error: El gen '%s' debe tener longitud %zu y solo contener A, C, G, T.\n", arg, g_tamano_gen);
        printf("-1\n");
        return;
    }
    
    // Llamada a buscar_gen con el tipo corregido size_t
    buscar_gen(g_raiz, arg, g_tamano_gen);
}

void handle_all() {
    char prefijo[g_tamano_gen + 1];
    int dummy = 0; 

    // Llamada a recorrer_y_reportar con el tipo corregido size_t
    recorrer_y_reportar(g_raiz, prefijo, 0, g_tamano_gen, &dummy, &dummy, "ALL");
}

void handle_max() {
    char prefijo[g_tamano_gen + 1];
    int max_freq = -1;
    int dummy = 0; 

    // Fase 1: Encontrar la frecuencia máxima
    recorrer_y_reportar(g_raiz, prefijo, 0, g_tamano_gen, &max_freq, &dummy, "GET_MAX");

    if (max_freq <= 0) {
        printf("No hay genes presentes en la secuencia S.\n");
        return;
    }

    // Fase 2: Imprimir todos los genes que coincidan con max_freq
    recorrer_y_reportar(g_raiz, prefijo, 0, g_tamano_gen, &max_freq, &dummy, "REPORT_MAX");
}

void handle_min() {
    char prefijo[g_tamano_gen + 1];
    int min_freq = -1;
    int dummy = 0;
    
    // Fase 1: Encontrar la frecuencia mínima
    recorrer_y_reportar(g_raiz, prefijo, 0, g_tamano_gen, &dummy, &min_freq, "GET_MIN");

    if (min_freq <= 0) {
        printf("No hay genes presentes en la secuencia S.\n");
        return;
    }
    
    // Fase 2: Imprimir todos los genes que coincidan con min_freq
    recorrer_y_reportar(g_raiz, prefijo, 0, g_tamano_gen, &dummy, &min_freq, "REPORT_MIN");
}

void handle_help() {
    printf("\n");
    printf("--- 🧬 Ayuda de BioSearch ---\n");
    printf("Programa para busqueda y analisis de patrones geneticos usando Arboles Trie.\n");
    printf("\n");
    printf("Comandos Disponibles:\n");
    printf("-------------------------------------------------------------------\n");
    printf("1. start <m>     : Inicializa el sistema. Crea el Trie para genes de longitud m.\n");
    printf("                   Ejemplo: bio start 4\n");
    printf("2. read <archivo>: Lee la secuencia S del archivo y la carga en el Trie.\n");
    printf("                   Ejemplo: bio read adn.txt\n");
    printf("3. search <gen>  : Busca un gen de longitud m e imprime sus posiciones de inicio.\n");
    printf("                   Ejemplo: bio search AACT\n");
    printf("4. max           : Muestra el/los gen(es) con la maxima frecuencia de aparicion.\n");
    printf("5. min           : Muestra el/los gen(es) con la minima frecuencia de aparicion (> 0).\n");
    printf("6. all           : Muestra todos los genes presentes y sus posiciones.\n");
    printf("7. help          : Muestra esta guia de comandos.\n");
    printf("8. exit          : Libera la memoria (liberar_arbol) y cierra el programa.\n");
    printf("-------------------------------------------------------------------\n");
    printf("\n");
}

void handle_exit() {
    printf("Clearing cache and exiting…\n");
    liberar_arbol(g_raiz);
    g_raiz = NULL;
    g_tamano_gen = 0;
}