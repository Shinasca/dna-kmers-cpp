# Mini Sistema de Análisis Genómico (HIV / k-mers)

**Curso:** Estructura de Datos y Algoritmos II · Universidad de Lima

Sistema desarrollado en **C++** para el procesamiento, almacenamiento y análisis de frecuencia de *k-mers* sobre secuencias genómicas en formato FASTA, implementando estructuras de datos avanzadas desde cero.

## Instrucciones de Ejecución (Code::Blocks)

1. Descarga o clona este repositorio en tu computadora.
2. Abre el archivo `ProyectoGenomico.cbp` con **Code::Blocks**.
3. Presiona **F9** (*Build and Run*) para compilar y ejecutar el proyecto.
4. En el menú principal:
   - **Opción 1:** Presiona `Enter` para cargar automáticamente el dataset incluido (`HIV2_ALL_2021_env_DNA.2000 (2).fasta`).
   - **Opción 3:** Ingresa un identificador de secuencia (por ejemplo: `MAC.US.x.239.M33262`).
   - **Opciones 4, 5, 6 y 7:** Ejecuta las pruebas de *Double Hashing*, búsqueda de *k-mers*, *Max-Heap* y el *Grafo / Matriz de Adyacencia* (Khan et al., 2024).

## Estructura de Archivos

| Archivo | Descripción |
| :--- | :--- |
| `Utilidades.h` | `struct DNASequence` y funciones auxiliares de lectura. |
| `HashLinearProbing.h/.cpp` | Tabla Hash 1 con direccionamiento abierto (*Linear Probing*) y rehashing primo. |
| `HashDoubleHashing.h/.cpp` | Tabla Hash 2 con *Double Hashing* (tamaño $4^k$). |
| `MaxHeap.h/.cpp` | Cola de prioridad (*Max-Heap*) para extraer los $N$ *k-mers* más frecuentes. |
| `ListaLados.h/.cpp` | Nodo de lista enlazada ponderada para la representación del grafo. |
| `Grafo.h/.cpp` | Grafo dirigido ponderado y matriz de adyacencia para transiciones. |
| `main.cpp` | Parser de archivos FASTA y menú textual interactivo. |
