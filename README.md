# Árbol binario de búsqueda en C

Ejercicio de INSPT · UTN de 2016. La [edición portable](arbol.c) conserva las operaciones de inserción, búsqueda para borrado y recorrido. Usa C11 y libera los nodos al eliminarlos. La [versión histórica](Estructura%20Arbol.txt) permite comparar el manejo de memoria.

## Ejemplo

```sh
cc -std=c11 -Wall -Wextra -pedantic arbol.c -o arbol
echo "1 5 1 2 1 7 3 7" | ./arbol
```

Los tres comandos de inserción agregan 5, 2 y 7. La opción 3 recorre el árbol en orden y muestra `Recorrido: 2 5 7`. La opción 7 cierra el programa.

La prueba `python3 tests/check.py` compara la salida con un conjunto ordenado durante 300 operaciones reproducibles. El árbol no se balancea automáticamente. Si los elementos se insertan en orden, la altura puede llegar a ser lineal.
