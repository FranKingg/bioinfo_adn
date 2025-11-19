## 🧬 BioSearch: Buscador de Genes con Árboles Trie

Este proyecto implementa un sistema eficiente de búsqueda de patrones (genes) dentro de una secuencia genética larga (secuencia $S$). Utiliza la estructura de datos **Árbol Trie (4-ario)** y Listas Enlazadas para registrar la frecuencia y las posiciones de inicio de todas las subcadenas de longitud fija ($m$) dentro de la secuencia.

-----

## 1\. ⚙️ Requisitos del Sistema y Compatibilidad

El programa está escrito en **C estándar**, pero su compilación requiere herramientas específicas que varían según el sistema operativo.

| Sistema Operativo | Herramientas Requeridas | Método de Compilación |
| :--- | :--- | :--- |
| **Linux / macOS** | **GCC** y **Utilidad `make`** (vienen instalados por defecto). | Usar `make` en la terminal. |
| **Windows** | **GCC** y una **Shell Compatible** (MinGW/MSYS2 o WSL). | Usar el script `MAKE.bat` o `make` dentro del entorno GNU. |

-----

## 2\. 🛠️ Compilación del Programa

El proceso de compilación está centralizado en el archivo `Makefile` (para entornos Unix) y el script `MAKE.bat` (para Windows).

### 2.1. Compilar en Linux / macOS / WSL (`make`)

Ejecuta el comando `make` en la carpeta compilers que esta en la raíz del proyecto.

```bash
make
```

**Resultado:** Se creará el ejecutable llamado `./bio`.

### 2.2. Compilar en Windows (`MAKE.bat`)

Si estás utilizando la terminal de Windows (**Símbolo del Sistema** o **PowerShell**), debes tener **GCC** accesible en la variable PATH y usar el script.

| Comando | Acción |
| :--- | :--- |
| `MAKE` | Compila el programa, generando el ejecutable `bio.exe`. |
| `MAKE CLEAN` | Elimina el ejecutable y archivos temporales. |

```bash
# Ejemplo de compilación en CMD/PowerShell
MAKE
```

### 2.3. Limpiar

Este comando elimina el ejecutable (`./bio` o `bio.exe`) y cualquier archivo objeto (`.o`).

```bash
# Para Linux/macOS/WSL
make clean

# Para Windows (si usas el script)
MAKE CLEAN
```

-----

## 3\. 🚀 Guía de Uso (Comandos Interactivos)

Una vez compilado, ejecuta el programa y espera comandos interactivos con el prefijo `>bio`.

  * **Linux / macOS / WSL:** `./bio`
  * **Windows (CMD / PowerShell):** `bio.exe`

### 3.1. Iniciar el Sistema (`start`)

| Comando | Parámetros | Descripción |
| :--- | :--- | :--- |
| `bio start <m>` | `<m>`: Tamaño del gen. | Crea la estructura del **Trie** con una altura igual a $m$. |
| **Ejemplo** | `>bio start 4` | Inicializa el sistema para buscar genes de 4 bases. |

### 3.2. Cargar la Secuencia (`read`)

El programa lee el archivo, limpia los caracteres de fin de línea (`\n`, `\r`) para garantizar la compatibilidad entre sistemas operativos y carga las subcadenas en el Trie.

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

| Comando | Descripción |
| :--- | :--- |
| `bio exit` | Llama a la función `liberar_arbol()`, liberando toda la memoria dinámica (Nodos Trie y Listas Enlazadas), y cierra el programa. **CRÍTICO para evitar fugas de memoria.** |

-----

## 4\. 📝 Ejemplo de Sesión Completa

```bash
# Iniciar, cargar y consultar (igual en todos los sistemas)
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
TA 0 3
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