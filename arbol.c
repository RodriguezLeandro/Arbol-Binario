/* Árbol binario de búsqueda. Las claves repetidas no crean nodos. */
#include <stdio.h>
#include <stdlib.h>

typedef struct Nodo {
    int dato;
    struct Nodo *izq, *der;
} Nodo;

static void insertar(Nodo **raiz, int dato) {
    while (*raiz) {
        if (dato == (*raiz)->dato) return;
        raiz = dato < (*raiz)->dato ? &(*raiz)->izq : &(*raiz)->der;
    }
    Nodo *nuevo = malloc(sizeof *nuevo);
    if (!nuevo) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    *nuevo = (Nodo){.dato = dato};
    *raiz = nuevo;
}

static void eliminar(Nodo **raiz, int dato) {
    while (*raiz && (*raiz)->dato != dato)
        raiz = dato < (*raiz)->dato ? &(*raiz)->izq : &(*raiz)->der;
    if (!*raiz) return;
    Nodo *borrar = *raiz;
    if (borrar->izq && borrar->der) {
        Nodo **sucesor = &borrar->der;
        while ((*sucesor)->izq) sucesor = &(*sucesor)->izq;
        borrar->dato = (*sucesor)->dato;
        raiz = sucesor;
        borrar = *sucesor;
    }
    *raiz = borrar->izq ? borrar->izq : borrar->der;
    free(borrar);
}

static void mostrar(const Nodo *raiz, int orden) {
    if (!raiz) return;
    if (orden == 2) printf(" %d", raiz->dato);
    mostrar(raiz->izq, orden);
    if (orden == 3) printf(" %d", raiz->dato);
    mostrar(raiz->der, orden);
    if (orden == 4) printf(" %d", raiz->dato);
}

static void liberar(Nodo **raiz) {
    if (!*raiz) return;
    liberar(&(*raiz)->izq);
    liberar(&(*raiz)->der);
    free(*raiz);
    *raiz = NULL;
}

int main(void) {
    Nodo *raiz = NULL;
    int opcion, dato, estado = EXIT_SUCCESS;
    puts("1 insertar | 2 preorden | 3 inorden | 4 postorden | 5 borrar | 6 vaciar | 7 salir");
    while ((estado = scanf("%d", &opcion)) == 1 && opcion != 7) {
        if (opcion == 1 || opcion == 5) {
            if (scanf("%d", &dato) != 1) { estado = 0; break; }
            if (opcion == 1) insertar(&raiz, dato);
            else eliminar(&raiz, dato);
        } else if (opcion >= 2 && opcion <= 4) {
            printf("Recorrido:");
            mostrar(raiz, opcion);
            putchar('\n');
        } else if (opcion == 6) {
            liberar(&raiz);
        } else {
            estado = 0;
            break;
        }
    }
    liberar(&raiz);
    if (estado == 0) {
        fputs("Entrada inválida.\n", stderr);
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
