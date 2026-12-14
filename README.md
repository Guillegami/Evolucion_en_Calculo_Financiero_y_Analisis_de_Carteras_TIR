# Evolución en C++: Cálculo Financiero y Análisis de Carteras (TIR)

Colección de cuatro prácticas progresivas desarrolladas en **C++** que documentan la evolución en el dominio del lenguaje: desde la lógica condicional básica hasta el diseño modular con estructuras de datos, métodos numéricos (bisección) y procesamiento de ficheros binarios y de texto.

---

## Objetivo del repositorio

Este repositorio recoge la progresión completa de un proyecto académico de **matemática financiera**. En lugar de mostrar únicamente el resultado final, se incluyen las cuatro etapas de desarrollo para reflejar cómo evoluciona la arquitectura del código a medida que aumentan la complejidad del problema y los recursos de C++ aplicados.

---

## Evolución del proyecto por fases

| Fase | Archivo | Problema resuelto | Conceptos de C++ aplicados |
| :--- | :--- | :--- | :--- |
| **Fase 1** | `01_interes_simple.cpp` | Cálculo de interés simple con conversión de unidades de tiempo y divisas. | Entrada/salida (`cin`/`cout`), validación de datos, estructuras condicionales (`if`/`else`, `switch`). |
| **Fase 2** | `02_biseccion_tir_arrays.cpp` | Simulación de interés compuesto a 50 años (índice MSCI World), detección del año de independencia financiera y cálculo de la TIR. | Arrays estáticos, bucles iterativos, método numérico de **bisección (Teorema de Bolzano)** con tolerancia de error (`1e-8`). |
| **Fase 3** | `03_carteras_structs.cpp` | Gestión de carteras multifondo con fechas exactas y selección del fondo con mayor rentabilidad. | Diseño modular con funciones, paso por referencia (`&`), estructuras (`struct`/`typedef`), cadenas C (`char[]`, `strcmp`, `strcpy`), cálculo de años bisiestos y fracciones de año. |
| **Fase 4** | `04_gestor_carteras_ficheros.cpp` | Versión completa: lectura de fondos desde fichero de texto y operaciones desde fichero binario, cálculo de TIR por fondo y exportación ordenada cronológicamente. | Manejo de ficheros de texto y binarios (`FILE*`, `fopen`, `fscanf`, `fgets`, `fread`, `fprintf`), algoritmo de **ordenación por inserción** sobre arrays de `struct`. |

---

## Estructura del repositorio

```text
calculo-financiero-tir-cpp/
├── README.md
└── src/
    ├── 01_interes_simple.cpp            # Fase 1: Interés simple y divisas
    ├── 02_biseccion_tir_arrays.cpp      # Fase 2: Interés compuesto y método de bisección
    ├── 03_carteras_structs.cpp          # Fase 3: Carteras de inversión con structs
    └── 04_gestor_carteras_ficheros.cpp  # Fase 4: Procesamiento de ficheros binarios y ordenación
```

---

## Cómo compilar y ejecutar

Cada archivo es un programa independiente con su propia función `main()`. Puedes compilar y ejecutar cualquiera de las fases desde la terminal usando `g++`:

```bash
# Ejemplo con la Fase 3 (incluye juegos de pruebas integrados)
g++ src/03_carteras_structs.cpp -o carteras
./carteras
```

> **Nota sobre la Fase 4 (`04_gestor_carteras_ficheros.cpp`):** Este programa solicita por consola un fichero de texto con los fondos, un fichero binario con las operaciones (`struct Operacion`) y el nombre del fichero de salida. Además, conserva el uso original de `gets()` tal como se desarrolló en la práctica académica; si tu compilador moderno de C++ lo rechaza, compila especificando un estándar anterior (por ejemplo, `-std=c++98`).

---

## Autores (Equipo A02)

Proyecto académico desarrollado en equipo por:
- **Guillermo García de Miguel** — [LinkedIn](https://www.linkedin.com/in/guillermo-garc%C3%ADa-de-miguel-7b6a00382/)
- **Alejandro Córdoba Ruiz**
- **Jorge Martínez Clavero**