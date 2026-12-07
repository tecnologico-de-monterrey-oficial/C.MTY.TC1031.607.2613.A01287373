
# Evidencia 4 

Carolina Vildosola A01287373

## Descripción

Este programa permite consultar diferentes rutas entre ciudades europeas utilizando los datos de EuropeCities2026.csv. 
Se pueden consultar las ciudades en orden alfabético, las conexiones entre ellas, los recorridos BFS y DFS y las rutas más cortas y rápidas en tren y carro.

Para poder hacer este programa use una tabla hash, un grafo dirigido y ponderado, un Min Heap, Merge Sort y el algoritmo de Dijkstra.

## Compilación y ejecución

Desde la carpeta Evidence4:

```bash
g++ -std=c++20 src/main.cpp -o main
./main
```

Para ejecutar las pruebas:

```bash
g++ -std=c++20 src/tests.cpp -o tests
./tests
```

## Validación del CSV

Se validaron los datos antes de agregarlos al grafo para evitar conexiones incorrectas.

Los resultados fueron: 

```text
linea 44: origen y destino son iguales
linea 55: datos de tren invalidos
linea 68: no tiene 6 campos
linea 103: ciudad vacia
linea 118: datos de tren invalidos
linea 191: conexion duplicada
linea 236: no hay conexion por ningun medio

renglones leidos: 237
renglones validos: 230
renglones descartados: 7
ciudades: 85
```

## Opción 1. Ordenamiento de ciudades

Use merge sort para ordenar las ciudades considerando sus nombres sin acentos y en minúsculas.

```text
algoritmo: merge sort
ciudades: 85
comparaciones: 432
```

Málaga quedó en la posición 46 y Östersund en la posición 54.

Archivo generado: out/output602-1.out

## Opción 2. Lista de adyacencias

Se muestran las conexiones de cada ciudad junto con sus tiempos y distancias en tren y carro. Las ciudades y sus vecinos se muestran en orden alfabético.

Estadísticas de la tabla hash:

```text
tamaño de la tabla: 197
elementos: 85
factor de carga: 0.431472
casillas vacias: 127
lista mas larga: 3
rehashes: 4
promedio de comparaciones: 1.2
```

Archivo generado: out/output602-2.out

## Opción 3. BFS y DFS

Se realizaron ambos recorridos utilizando Madrid como ciudad de inicio.

```text
ciudades alcanzables: 82
ultima ciudad BFS: Bari
ultima ciudad DFS: Santiago de Compostela
No alcanzables: Akureyri, Höfn, Reykjavik
```

Archivos generados:

- out/output602-3.out
- out/output602-4.out

## Opción 4. Búsqueda de rutas

Se utilizó Dijkstra con un Min Heap propio para calcular las rutas por tiempo y distancia en ambos medios de transporte.


### Caso 1. Lisboa - Helsinki

```text
tren por distancia
ruta: Lisboa -> Faro -> Sevilla -> Barcelona -> Montpellier -> Marseille -> Nice -> Milan -> Venice -> Vienna -> Warsaw -> Bialystok -> Vilnius -> Riga -> Tallinn -> Helsinki
distancia: 4691 km
tiempo: 63:50
tramos: 15
push: 83
pop: 83
pop descartados: 2
relajaciones: 82

tren por tiempo
ruta: Lisboa -> Faro -> Sevilla -> Madrid -> Barcelona -> Montpellier -> Marseille -> Lyon -> Paris -> Frankfurt -> Hamburg -> Copenhagen -> Stockholm -> Tallinn -> Helsinki
distancia: 5642 km
tiempo: 46:51
tramos: 14
push: 88
pop: 88
pop descartados: 7
relajaciones: 87

carro por distancia
ruta: Lisboa -> Faro -> Sevilla -> Madrid -> Bordeaux -> Paris -> Frankfurt -> Hamburg -> Copenhagen -> Stockholm -> Tallinn -> Helsinki
distancia: 5207 km
tiempo: 55:57
tramos: 11
push: 85
pop: 85
pop descartados: 3
relajaciones: 84

carro por tiempo
ruta: Lisboa -> Faro -> Sevilla -> Madrid -> Bordeaux -> Paris -> Frankfurt -> Hamburg -> Copenhagen -> Stockholm -> Tallinn -> Helsinki
distancia: 5207 km
tiempo: 55:57
tramos: 11
push: 84
pop: 84
pop descartados: 2
relajaciones: 83

en tren las rutas son diferentes
en carro las rutas son iguales
el tren es mas rapido
```

Resultado: Se encontraron rutas en ambos medios de transporte. En tren, la ruta más corta es diferente a la más rápida, mientras que en carro ambas rutas son iguales.

### Caso 2. Barcelona - Sevilla y Sevilla - Barcelona

#### Barcelona - Sevilla

```text
tren por distancia
ruta: Barcelona -> Sevilla
distancia: 550 km
tiempo: 5:40
tramos: 1
push: 85
pop: 85
pop descartados: 4
relajaciones: 84

tren por tiempo
ruta: Barcelona -> Madrid -> Sevilla
distancia: 1099 km
tiempo: 5:20
tramos: 2
push: 89
pop: 89
pop descartados: 8
relajaciones: 88

carro por distancia
ruta: Barcelona -> Sevilla
distancia: 994 km
tiempo: 9:49
tramos: 1
push: 87
pop: 87
pop descartados: 5
relajaciones: 86

carro por tiempo
ruta: Barcelona -> Sevilla
distancia: 994 km
tiempo: 9:49
tramos: 1
push: 86
pop: 86
pop descartados: 4
relajaciones: 85

en tren las rutas son diferentes
en carro las rutas son iguales
el tren es mas rapido
```

#### Sevilla - Barcelona

```text
tren por distancia
ruta: Sevilla -> Barcelona
distancia: 550 km
tiempo: 5:40
tramos: 1
push: 83
pop: 83
pop descartados: 2
relajaciones: 82

tren por tiempo
ruta: Sevilla -> Madrid -> Barcelona
distancia: 1099 km
tiempo: 5:05
tramos: 2
push: 88
pop: 88
pop descartados: 7
relajaciones: 87

carro por distancia
ruta: Sevilla -> Barcelona
distancia: 993 km
tiempo: 10:16
tramos: 1
push: 85
pop: 85
pop descartados: 3
relajaciones: 84

carro por tiempo
ruta: Sevilla -> Madrid -> Barcelona
distancia: 1056 km
tiempo: 9:20
tramos: 2
push: 84
pop: 84
pop descartados: 2
relajaciones: 83

en tren las rutas son diferentes
en carro las rutas son diferentes
el tren es mas rapido
```

Resultado: Se comprobó que el grafo es dirigido, ya que al invertir el origen y el destino se pueden obtener diferentes tiempos, distancias y caminos.

### Caso 3. Madrid - Dubrovnik

```text
tren por distancia
no hay ruta en tren de Madrid a Dubrovnik
push: 83
pop: 83
pop descartados: 2
relajaciones: 82

tren por tiempo
no hay ruta en tren de Madrid a Dubrovnik
push: 87
pop: 87
pop descartados: 6
relajaciones: 86

carro por distancia
ruta: Madrid -> Barcelona -> Montpellier -> Marseille -> Nice -> Milan -> Venice -> Ljubljana -> Zagreb -> Split -> Dubrovnik
distancia: 2719 km
tiempo: 32:22
tramos: 10
push: 85
pop: 85
pop descartados: 3
relajaciones: 84

carro por tiempo
ruta: Madrid -> Barcelona -> Montpellier -> Marseille -> Nice -> Milan -> Venice -> Ljubljana -> Zagreb -> Split -> Dubrovnik
distancia: 2719 km
tiempo: 32:22
tramos: 10
push: 83
pop: 83
pop descartados: 1
relajaciones: 82

en carro las rutas son iguales
```

Resultado: El programa identificó correctamente que no existe una ruta en tren, pero sí existe una ruta en carro.

### Caso 4. Madrid - Reykjavik

```text
tren por distancia
no hay ruta en tren de Madrid a Reykjavik
push: 83
pop: 83
pop descartados: 2
relajaciones: 82

tren por tiempo
no hay ruta en tren de Madrid a Reykjavik
push: 87
pop: 87
pop descartados: 6
relajaciones: 86

carro por distancia
no hay ruta en carro de Madrid a Reykjavik
push: 85
pop: 85
pop descartados: 3
relajaciones: 84

carro por tiempo
no hay ruta en carro de Madrid a Reykjavik
push: 83
pop: 83
pop descartados: 1
relajaciones: 82
```

Resultado: El programa identificó correctamente que no existe una ruta en ninguno de los dos medios de transporte.

### Caso 5. Ciudad de un renglón inválido

Se utilizó Geneva, ya que aparece en el renglón 55 del CSV, el cual fue descartado por tener un tiempo inválido.

Renglón del CSV:

```text
Lyon,Geneva,1:75,150,1:40,151
```

Salida de la consola:

```text
ciudad de origen: Geneva
esa ciudad no existe, intenta otra vez
ciudad de origen: Madrid
comparaciones hash: 1
ciudad de destino: Barcelona
comparaciones hash: 1
```

Resultado: El programa rechazó Geneva correctamente y permitió ingresar otra ciudad sin necesidad de reiniciar el programa.

### Caso 6. Diferencia entre la ruta más corta y la más rápida

Se utilizó Barcelona como origen y Madrid como destino.

```text
tren por distancia
ruta: Barcelona -> Valencia -> Madrid
distancia: 619 km
tiempo: 5:50
tramos: 2
push: 85
pop: 85
pop descartados: 4
relajaciones: 84

tren por tiempo
ruta: Barcelona -> Madrid
distancia: 625 km
tiempo: 2:45
tramos: 1
push: 89
pop: 89
pop descartados: 8
relajaciones: 88

carro por distancia
ruta: Barcelona -> Madrid
distancia: 623 km
tiempo: 7:11
tramos: 1
push: 87
pop: 87
pop descartados: 5
relajaciones: 86

carro por tiempo
ruta: Barcelona -> Valencia -> Madrid
distancia: 699 km
tiempo: 7:08
tramos: 2
push: 86
pop: 86
pop descartados: 4
relajaciones: 85

en tren las rutas son diferentes
en carro las rutas son diferentes
el tren es mas rapido
```

Resultado: Se comprobó que recorrer menos kilómetros no siempre significa llegar más rápido. Esto ocurrió tanto en tren como en carro.

## Experimento de funciones hash

Compare 2 funciones hash utilizando las mismas 85 ciudades y las mismas condiciones de rehash.

| Indicador | Base 31 | Primer carácter |
| Elementos | 85 | 85 |
| Tamaño de tabla | 197 | 197 |
| Factor de carga | 0.431472 | 0.431472 |
| Casillas vacías | 127 | 176 |
| Lista más larga | 3 | 15 |
| Rehashes | 4 | 4 |
| Promedio de comparaciones | 1.2 | 3.64706 |

La función polinomial base 31 obtuvo mejores resultados porque distribuyó mejor las ciudades dentro de la tabla. La función del primer carácter generó más colisiones debido a que varias ciudades empiezan con la misma letra.

## Pruebas unitarias

Se realizaron pruebas de la tabla hash, Min Heap, Merge Sort, validación de datos, BFS, DFS y Dijkstra.

```text
resultados
pruebas correctas: 58
pruebas incorrectas: 0
todo bien
```

## Video

https://drive.google.com/file/d/1baea1Z6CSUsjMc8N_flUVi4YGJ53dZGp/view?usp=sharing 