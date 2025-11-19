## 🧬 BioSearch: Buscador de Genes con Árboles Trie

Este proyecto implementa un sistema eficiente de búsqueda de patrones (genes) dentro de una secuencia genética larga (secuencia $S$). Utiliza la estructura de datos **Árbol Trie (4-ario)** y Listas Enlazadas para registrar la frecuencia y las posiciones de inicio de todas las subcadenas de longitud fija ($m$) dentro de la secuencia.

-----

## 1\. ⚙️ Requisitos del Sistema

Para compilar y ejecutar el programa, asegúrate de tener instalados:

  * **Compilador de C:** Un compilador compatible con el estándar C99 o posterior (se recomienda **GCC**).
  * **Utilidad Make:** Necesaria para automatizar el proceso de compilación a través del `Makefile`.

-----

## 2\. 🛠️ Compilación del Programa

El proceso de compilación está centralizado en el archivo `Makefile`.

### 2.1. Compilar (`make`)

Ejecuta el comando `make` en el directorio raíz del proyecto. Esto compilará los archivos `main.c` y `trie.c`, generando el ejecutable principal.

```bash
make
```

**Resultado:** Se creará el archivo ejecutable llamado `./bio`.

### 2.2. Limpiar (`make clean`)

Este comando elimina el ejecutable `./bio` y cualquier archivo objeto (`.o`) temporal, preparando el directorio para una compilación fresca o para el envío final.

```bash
make clean
```

-----

## 3\. 🚀 Guía de Uso (Comandos Interactivos)

Una vez compilado, ejecuta el programa y espera comandos interactivos con el prefijo `>bio`.

```bash
./bio
```

### 3.1. Iniciar el Sistema (`start`)

Este es el primer comando obligatorio. Define la longitud ($m$) de los genes que se buscarán, inicializando la estructura del Trie con esa profundidad.

| Comando | Parámetros | Descripción |
| :--- | :--- | :--- |
| `bio start <m>` | `<m>`: Tamaño del gen (entero positivo). | Crea la estructura del **Trie** con una altura igual a $m$. |
| **Ejemplo** | `>bio start 4` | Inicializa el sistema para buscar genes de 4 bases. |

### 3.2. Cargar la Secuencia (`read`)

Procesa un archivo de texto que contiene la secuencia genética $S$. El programa recorre $S$ e inserta la posición de cada subcadena de longitud $m$ en el nodo hoja correspondiente del Trie.

| Comando | Parámetros | Descripción |
| :--- | :--- | :--- |
| `bio read <archivo>` | `<archivo>`: Nombre del archivo de texto (ej. `adn.txt`). | Lee la secuencia $S$ y carga las listas enlazadas en las hojas del Trie. |
| **Ejemplo** | `>bio read secuencia.txt` | Carga la secuencia desde el archivo. |

### 3.3. Consultas y Búsquedas

Una vez que el Trie está cargado, puedes realizar varias consultas de frecuencia y posición.

| Comando | Descripción | Salida Esperada |
| :--- | :--- | :--- |
| `bio search <gen>` | Busca un gen específico (de longitud $m$) e indica sus posiciones. | Lista de posiciones separadas por espacio (ej: `4 7`) o `-1` si no está presente. |
| `bio max` | Muestra el/los gen(es) con la **máxima** frecuencia de aparición, junto a sus posiciones. | `AA 4 7` |
| `bio min` | Muestra el/los gen(es) con la **mínima** frecuencia de aparición (frecuencia \> 0), junto a sus posiciones. | `AC 1` |
| `bio all` | Muestra **todos** los genes presentes en la secuencia $S$ junto a sus listas de posiciones. | Lista completa de genes y sus posiciones. |

### 3.4. Finalizar y Limpiar (`exit`)

Este comando es **crítico** para la gestión de la memoria.

| Comando | Descripción |
| :--- | :--- |
| `bio exit` | Llama a la función `liberar_arbol()`, liberando toda la memoria dinámica (Nodos Trie y Listas Enlazadas), y cierra el programa. |

-----

## 4\. 📝 Ejemplo de Sesión Completa

A continuación, se muestra un flujo de comandos de ejemplo:

```bash
>bio start 2
Tree created with height 2
>bio read adn.txt
Sequence S read from file
>bio search CC
-1
>bio search AA
4 7 
>bio max
AA 4 7
AG 5 8
TA 0 3
>bio min
AC 1
CT 2
GA 6
GC 9
>bio all
AA 4 7
AC 1
AG 5 8
CT 2
GA 6
GC 9
TA 0 3
>bio exit
Clearing cache and exiting…
```