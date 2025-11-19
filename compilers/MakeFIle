# Makefile para compilar desde la carpeta 'compilers/'
# El ejecutable se crea en la carpeta principal (BioSearch/)

# 1. VARIABLES
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g

# Definición de rutas
# DIR_DESTINO: La carpeta principal del proyecto (arriba de 'compilers')
DIR_DESTINO = ../
SRC_DIR = ../src

# Archivos fuente
SRC = $(SRC_DIR)/main.c $(SRC_DIR)/trie.c
# Ejecutable destino: ahora apunta a la carpeta principal
TARGET = $(DIR_DESTINO)bio

# 2. REGLA PRINCIPAL
all: $(TARGET)

# 3. REGLA DE COMPILACIÓN
$(TARGET): $(SRC)
	@echo "Compilando BioSearch..."
	# La bandera -I$(SRC_DIR) le dice al compilador dónde buscar trie.h
	$(CC) $(CFLAGS) $(SRC) -I$(SRC_DIR) -o $@
	@echo "¡Compilación exitosa! Ejecutable creado en: $(TARGET)"

# 4. REGLA DE LIMPIEZA
.PHONY: clean
clean:
	@echo "Limpiando archivos binarios y objetos de la carpeta principal..."
	# Elimina el ejecutable 'bio' de la carpeta principal
	rm -f $(DIR_DESTINO)bio
	# Elimina el posible ejecutable '.exe' de Windows
	rm -f $(DIR_DESTINO)bio.exe
	@echo "Limpieza completa."

# 5. REGLA DE AYUDA (omitiendo por brevedad)