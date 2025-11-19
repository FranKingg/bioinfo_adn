#include "trie.h"

// Variables de estado global
NodoTrie *g_raiz = NULL; 
int g_tamano_gen = 0; 

// Prototipos de manejo de comandos
void handle_start(const char *arg);
void handle_read(const char *arg);
void handle_search(const char *arg);
void handle_max();
void handle_min();
void handle_all();
void handle_exit();

// Auxiliar para validar el contenido del gen
int es_gen_valido(const char *gen, int m) {
    if (strlen(gen) != m) return 0;
    for (int i = 0; i < m; i++) {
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
        
        // Limpiar el argumento antes de leer para evitar basura de comandos anteriores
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
        } 
        else {
            printf("Error: Comando desconocido. Comandos validos: start, read, search, max, min, all, exit.\n");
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

    g_tamano_gen = m;
    g_raiz = crear_arbol(m); 
    
    if (g_raiz != NULL) {
        printf("Tree created with height %d\n", g_tamano_gen);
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

    // Usaremos un buffer temporal más grande para lecturas iniciales y luego realloc.
    // La secuencia S se lee en su totalidad, asumiendo que está en una o pocas líneas.
    
    char *secuencia_S = NULL;
    size_t capacidad = 0;
    size_t total_leido = 0;
    const size_t BLOCK_SIZE = 4096; // Tamaño del bloque para realloc

    // --- 1. Lectura Dinámica del Archivo ---
    
    // Leer el contenido del archivo de forma dinámica.
    // Esto es más eficiente que realloc() en cada fgets().
    char buffer[BLOCK_SIZE];
    
    while (fgets(buffer, sizeof(buffer), f) != NULL) {
        size_t len_leida = strlen(buffer);
        
        // Determinar el nuevo tamaño total necesario
        size_t nuevo_total = total_leido + len_leida;

        // Asegurar la capacidad para el nuevo bloque + el caracter nulo ('\0')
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

        // Copiar el buffer al final de la secuencia_S
        strcpy(secuencia_S + total_leido, buffer);
        total_leido = nuevo_total;

        // Si fgets leyó una línea completa, buffer termina en '\n'.
        // Si la línea es más larga que BLOCK_SIZE, buffer NO termina en '\n'.
    }
    
    // Terminamos de leer el archivo, cerramos el puntero.
    fclose(f);

    // --- 2. Limpieza de Saltos de Línea y Validación ---
    
    if (secuencia_S == NULL) {
        printf("Error: Archivo vacio o no se pudo leer la secuencia S.\n");
        return;
    }

    // Recorrer y eliminar todos los caracteres de salto de línea ('\n' y '\r')
    // para cumplir con la expectativa de que S es un "string gigante" plano.
    // Esto es robusto contra formatos LF (Linux) y CRLF (Windows).
    int i = 0;
    int j = 0;
    while (i < total_leido) {
        char c = secuencia_S[i];
        if (c != '\n' && c != '\r') {
            secuencia_S[j++] = c; // Mover caracteres validos hacia adelante
        }
        i++;
    }
    // El nuevo tamaño de la secuencia S limpia
    total_leido = j; 
    secuencia_S[total_leido] = '\0'; // Asegurar la terminacion final

    
    // --- 3. Validación de Longitud ---
    
    if (total_leido < g_tamano_gen) {
        printf("Advertencia: Secuencia S (%zu) es demasiado corta para genes de tamano %d.\n", total_leido, g_tamano_gen);
        free(secuencia_S);
        return;
    }

    // --- 4. Carga de Genes en el Trie (Paso Faltante) ---
    
    // Esta parte es la que faltaba en tu código original para completar la tarea.
    int n = (int)total_leido;
    int m = g_tamano_gen;
    char gen_temp[m + 1]; 
    
    for (i = 0; i <= n - m; i++) {
        // Extraer el gen de tamaño m a partir de la posicion i
        strncpy(gen_temp, secuencia_S + i, m);
        gen_temp[m] = '\0'; 
        
        // Podrías añadir una validación final de 'A, C, G, T' si la secuencia S 
        // podría contener caracteres no genéticos (ej: espacios, N, etc.)
        
        insertar_gen(g_raiz, gen_temp, m, i);
    }
    
    free(secuencia_S);
    printf("Sequence S read from file\n");
}
// --- Manejo de Recorrido ---

void handle_all() {
    char prefijo[g_tamano_gen + 1];
    int dummy = 0; // Se usa como placeholder ya que 'all' no necesita max/min
    
    // Usamos NULL para indicar que la operación es solo imprimir (ALL)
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
    int min_freq = -1; // Usamos -1 como bandera de "no inicializado"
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

void handle_exit() {
    printf("Clearing cache and exiting…\n");
    liberar_arbol(g_raiz);
    g_raiz = NULL;
    g_tamano_gen = 0;
}