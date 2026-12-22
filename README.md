# Rutas óptimas en un mapa con penalizaciones

Actividad T4 (Grafos) de Algoritmos y Estructuras de Datos I, Universidad de Murcia. Grupo 2.4.

Autores: Pablo Cano Dolera y Eduardo P. Tipatasig Morocho.

El programa busca la mejor ruta entre dos casillas de un mapa hexagonal, que representamos como un grafo con listas de adyacencia. Está hecho por niveles, y cada uno añade una mejora al anterior:

| Nivel | Qué hace | Función |
|---|---|---|
| 1 | Camino con menos saltos (BFS) | `buscaBFSLvL1` |
| 2 | BFS sin cruzar montañas | `buscaBFSLvL2` |
| 3 | Camino más barato según el terreno (Dijkstra) | `buscaDijkstraLvL3` |
| 4 | Dijkstra teniendo en cuenta también la pendiente | `buscaDijkstraLvL4` |

## Cómo compilar y ejecutar

Solo hace falta un compilador de C++17, como g++. Desde la raíz del proyecto:

```bash
cd Aed/Grafos
g++ -std=c++17 -Wall main.cpp casilla.cpp grafos.cpp resultado.cpp -o prog
./prog
```

Hay que ejecutarlo desde `Aed/Grafos`, porque el programa lee `mapa.txt` de esa carpeta.

## Cómo ver las rutas

Al ejecutar el programa se genera `resultado.js`. Después hay que abrir `visor.html` con doble clic. Si se vuelve a ejecutar el programa, se recarga la página con F5.

## Resultado esperado

Entre otras líneas, por pantalla debe salir:

```
suma = 950  reciprocas: ok
dijkstra (10,1) -> (14,9): (10,1) (11,2) (11,3) (12,4) (12,5) (13,6) (14,6) (15,6) (15,7) (15,8) (14,9)  coste = 4
resultado.js guardado
```

La suma de vecinas es 950 porque el grafo tiene 475 aristas y cada una se cuenta dos veces. Si no se cambia el mapa, los resultados son siempre los mismos.

## Archivos (en `Aed/Grafos`)

- `casilla.h` y `casilla.cpp`: cada casilla del mapa, con su terreno, altura, camino y vecinas.
- `grafos.h` y `grafos.cpp`: carga del mapa, construcción del grafo y los cuatro niveles.
- `resultado.h` y `resultado.cpp`: guardan las rutas en `resultado.js`.
- `main.cpp`: comprobaciones del grafo y pruebas de los cuatro niveles.
- `mapa.txt`: mapa de 16 x 11 casillas, con terreno, altura, caminos y pruebas.
- `visor.html`: muestra el mapa y las rutas en el navegador.

## Uso de la IA

Hemos usado IA generativa (Claude, de Anthropic) como apoyo. En el epígrafe 9 de la memoria explicamos en qué partes.
