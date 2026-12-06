
# Act 3.2 

## Descripción

En esta actividad hice dos tablas hash para guardar las
matrículas de los alumnos, en donde una utiliza encadenamiento y
la otra sondeo lineal.

También hice pruebas dando de alta y de baja alumnos,
buscando matrículas y cambiando el tamaño de las tablas
para comparar su funcionamiento.

Para las pruebas utilicé un csv de 28 matrículas.
## Predicciones

### Paso 1

Creo que el sondeo lineal tendrá un peor promedio de
búsqueda porque la tabla está casi llena y cuando hay
colisiones se tienen que revisar más casillas.

Resultado: mi predicción fue correcta, el promedio de
encadenamiento fue de 2.04 comparaciones y el de sondeo
lineal fue de 3.32 sondeos.

### Paso 3

Creo que sin lápidas van a fallar 3 búsquedas de alumnos
que siguen inscritos, ya que la búsqueda se puede
detener antes de llegar a su matrícula.

Resultado: fallaron 3 búsquedas de alumnos inscritos.

### Función polinomial con m = 31

Creo que tendrá más colisiones porque la base de la
función es igual al tamaño de la tabla.

Resultado: quedaron 23 casillas vacías en encadenamiento
y la lista más larga tuvo 7 matrículas. Esto pasa porque
al usar base 31 y mod 31 solamente influye el último
caracter de la matrícula.

## Mi función hash

Para mi función decidí utilizar una función polinomial
con base 37 en lugar de 31.

La idea es tomar en cuenta todos los caracteres de la
matrícula y evitar que la base sea igual al tamaño de
la tabla. Esto puede ayudar a distribuir mejor las
matrículas y reducir las colisiones.

## Comparación de funciones hash

| Función | m | Vacías enc. | Vacías sondeo | Lista más larga | Bloque más largo |

| Número mod m | 31 | 17 | 3 | 6 | 28 |
| Número mod m | 67 | 41 | 39 | 2 | 6 |
| Polinomial base 31 | 31 | 23 | 3 | 7 | 28 |
| Polinomial base 31 | 67 | 41 | 39 | 2 | 4 |
| Mi función base 37 | 31 | 14 | 3 | 3 | 18 |
| Mi función base 37 | 67 | 45 | 39 | 3 | 7 |

## Comparación de estadísticas

| Método | Promedio inicial | Después de las altas | Después del rehash |

| Encadenamiento | 2.04 | 1.93 | 1.11 |
| Sondeo lineal | 3.32 | 3.32 | 1.21 |

Después de las altas tenemos la misma cantidad de alumnos.
El promedio de encadenamiento bajó un poco y el de sondeo
lineal se mantuvo igual.

Después del rehash los dos promedios disminuyeron porque
hay más espacio en las tablas.

## Preguntas

### 1. ¿Por qué sin lápidas fallan búsquedas de alumnos que sí están inscritos? ¿Por qué en encadenamiento no pasa?

Porque cuando eliminamos una matrícula y dejamos la
casilla vacía, la búsqueda se detiene aunque la matrícula
que estamos buscando esté más adelante.

En encadenamiento esto no pasa porque las matrículas
están en una lista y al eliminar una se mantienen
conectadas las demás.

En mis pruebas fallaron 3 búsquedas sin lápidas.

### 2. ¿Por qué buscar A01287161 cuesta muchos sondeos? ¿Qué pasaría si hubiera cientos de bajas?

Porque esta matrícula se dio de baja y la búsqueda tiene
que seguir revisando las casillas hasta encontrar una
vacía para confirmar que ya no está.

En mi prueba se necesitaron 21 sondeos, si hubiera cientos
de bajas se podrían acumular muchas lápidas y las búsquedas
tardarían más. Una solución sería hacer un rehash.

### 3. ¿Qué habría pasado con A00846007 si insertar usara la primera lápida sin seguir buscando?

Se habría insertado una matrícula repetida en la casilla
17, ya que esta matrícula todavía está en la casilla 18.

Por eso es importante guardar la posición de la primera
lápida, pero seguir buscando antes de insertar.

### 4. Con un factor de carga de 0.90, ¿cuál método se degrada más y por qué? ¿Qué cambia con m = 67?

El sondeo lineal se degrada más porque quedan pocas
casillas vacías y se forman bloques de casillas ocupadas.

Con m = 31 el bloque más largo fue de 28 casillas.
Al cambiar el tamaño a 67, el factor de carga bajó de
0.90 a 0.42 y el bloque más largo quedó en 6 casillas.

También disminuyó el promedio de sondeos de 3.32 a 1.21.

### 5. ¿Qué hace buena o mala a una función hash para matrículas?

Una buena función hash distribuye las matrículas entre
las diferentes casillas para evitar que se acumulen
en un mismo lugar.

Mi función con base 37 funcionó mejor con m = 31 porque
redujo la lista más larga de 6 a 3 matrículas y el bloque
más largo de 28 a 18 casillas.

Solo que con m = 67 la función polinomial de base 31
tuvo un bloque más pequeño. Esto demuestra que el
funcionamiento también depende del tamaño de la tabla.

