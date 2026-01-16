# Práctica 12. Algoritmos en paralelo

Este repositorio contiene la implementación y el análisis de diversos patrones de algoritmos paralelos utilizando la librería OpenMP. El objetivo es comprender la sincronización, la reducción y la división de tareas entre hilos.

## Objetivos de la Práctica
1. Identificar y resolver **Condiciones de Carrera** (Race Conditions).
2. Implementar **Descomposición de Datos** mediante el constructor `for`.
3. Implementar **Descomposición Funcional** mediante el constructor `sections`.
4. Utilizar **Sincronización** explícita (`barrier`) e implícita.

---

## Guía de Actividades

### Actividad 1: Búsqueda del Máximo (Exclusión Mutua)
* **Algoritmo:** Búsqueda lineal paralela.
* **Concepto:** Uso de `#pragma omp critical` para proteger la variable compartida `max`.
* **Optimización:** Aplicar el patrón de "Double-Checked Locking" para minimizar el tiempo que los hilos pasan bloqueados en la región crítica.

### Actividad 2: Producto Punto (Reducción de Datos)
* **Algoritmo:** Producto escalar de dos vectores $\mathbf{a} \cdot \mathbf{b} = \sum_{i=0}^{n-1} a_i b_i$.
* **Concepto:** Comparar la gestión manual de resultados parciales (usando un arreglo `resp[n_hilos]`) contra la cláusula automática `reduction(+:res)`.
* **Análisis:** Observar cómo la reducción evita el falso intercambio (*false sharing*).

### Actividad 3: Cálculo de $\pi$ (Integración Numérica)
* **Algoritmo:** Regla del trapecio para resolver $\int_0^1 \frac{4}{1+x^2} dx$.
* **Concepto:** Transformar un ciclo iterativo serial en uno paralelo con reducción.
* **Métrica:** Calcular el *Speedup* comparando el tiempo serial vs. el tiempo paralelo.

### Actividad 4: Descomposición de Datos vs. Funcional
* **Algoritmo:** Suma de múltiples arreglos de gran tamaño ($N=100,000$).
* **Tarea:** Implementar una versión con `sections` (paralelismo de tareas) y otra con `for` (paralelismo de datos).
* **Pregunta Crítica:** ¿Cómo afecta la granularidad y el balance de carga al tiempo total de ejecución?

### Actividad 5: Sincronización y Control de Hilos
* **Algoritmo:** Inicialización, lectura y modificación secuencial de un arreglo.
* **Concepto:** Diferencia entre los hilos `master` (sin barrera) y `single` (con barrera implícita).
* **Experimento:** Eliminar el `#pragma omp barrier` y observar la inconsistencia de datos resultante.

---

## Instrucciones de Ejecución

1.  **Compilación:**
    ```bash
    gcc -fopenmp actividad_X.c -o actividad_X
    ```
2.  **Configuración de hilos:**
    Antes de ejecutar, define el número de núcleos a utilizar:
    ```bash
    export OMP_NUM_THREADS=4
    ```
3.  **Ejecución:**
    ```bash
    ./actividad_X
    ```

## Entregables
* Código fuente documentado para cada actividad.
* Reporte comparativo de tiempos (Actividad 4).
* Análisis de los efectos de la barrera de sincronización (Actividad 5).
