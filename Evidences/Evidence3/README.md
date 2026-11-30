
# Evidencia 3 - Estructuras de Datos Jerárquicas

**Alumna:** Carolina Vildósola Guzmán  
**Matrícula:** A01287373  

## Descripción

En esta evidencia se desarrolló un programa en C++ que permite leer, validar, ordenar y buscar registros de una bitácora en formato json. Para esto se utilizaron las estructuras MaxHeap, MinHeap y BST, además del algoritmo Heap Sort.

## Organización de las carpetas

- data: contiene el archivo log607-3.json.
- docs: contiene el PDF de la evidencia.
- include: contiene las estructuras de datos y la librería json.hpp.
- out: contiene los archivos de salida del ordenamiento.
- src: contiene main.cpp y tests.cpp.

## Archivos principales

- NodeT.h: estructura de los nodos del BST.
- BST.h: árbol binario de búsqueda.
- Heap.h: implementación de MaxHeap y MinHeap.
- HeapSort.h: algoritmo de ordenamiento.
- Registro.h: validación y comparación de los registros.
- json.hpp: librería para leer archivos json.
- main.cpp: lectura del archivo y menú principal.
- tests.cpp: pruebas de las estructuras de la parte A.

## Compilación y ejecución

Desde la carpeta Evidence3, ejecutar los siguientes comandos:

```bash
g++ -std=c++17 src/main.cpp -o /tmp/evidence3_main
/tmp/evidence3_main
```

## Menú principal

1. Ordenar los registros de mayor a menor con MaxHeap.
2. Ordenar los registros de menor a mayor con MinHeap.
3. Mostrar las 10 ips con más apariciones.
4. Buscar una ip dentro del BST.
5. Salir del programa.

## Pruebas de la parte A

Para ejecutar las pruebas:

```bash
g++ -std=c++17 src/tests.cpp -o /tmp/evidence3_tests
/tmp/evidence3_tests
```

Se realizaron 40 pruebas para comprobar el funcionamiento de las estructuras y del algoritmo Heap Sort. Todas las pruebas mostraron un resultado correcto.

## Resultados

- Registros leídos: 7309
- Registros válidos: 7301
- Registros inválidos: 8
- IPs diferentes: 1881
- Altura del BST original: 24
- Altura del BST con ips ordenadas: 1881

Los archivos generados por el ordenamiento son:

- output607-1.out
- output607-2.out

## Uso de IA

Así como mis evidencias pasadas utilice ChatGPT como una herramienta para apoyarme y comprender mi actividad,  me ayudó a entender algunos conceptos, organizar
mi proyecto y estructurar mis ideas para poder desarrollar partes del código que no sabía
siempre cómo comenzar, también pude revisar lógica y corregir errores. 

## Video explicativo

Link del video:  https://drive.google.com/file/d/1XGx3sToI7705UXKo3wmljaSKSgE7hYCU/view?usp=sharing 