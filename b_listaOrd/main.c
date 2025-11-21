#include <stdio.h>
#include <stdlib.h>

// nodo -> nodo
typedef struct Nodo
{
    int valor;
    struct Nodo *siguiente;
} Nodo;

// crea la lista vacía
Nodo *crearLista()
{
    return NULL;
}

Nodo *obtieneUltimoNodo(Nodo *head)
{
    if (head == NULL)
    {
        return NULL;
    }

    Nodo *actual = head;
    while (actual->siguiente != NULL)
    {
        actual = actual->siguiente;
    }
    return actual;
}

// head es el primer puntero que apunta al primer nodo de la lista
// funcion para agregar un elemento al final de la lista
Nodo *addOrdenado(int valor, Nodo *head)
{
    Nodo *nuevo = malloc(sizeof(Nodo));
    nuevo->valor = valor;
    nuevo->siguiente = NULL;

    // Caso 1: la lista está vacía o el nuevo va al inicio
    if (head == NULL || valor < head->valor)
    {
        nuevo->siguiente = head;
        return nuevo; // nuevo ahora es la cabeza
    }

    // Caso 2: insertar en el medio o final
    Nodo *actual = head;
    while (actual->siguiente != NULL && actual->siguiente->valor < valor)
    {
        actual = actual->siguiente;
    }

    // Insertar nodo
    nuevo->siguiente = actual->siguiente;
    actual->siguiente = nuevo;

    return head;
}

// muestra todos los elementos de la lista
void print(Nodo *head)
{
    Nodo *actual = head;
    while (actual != NULL)
    {
        printf("Valor: %d\n", actual->valor);
        actual = actual->siguiente;
    }
}

// muestra el largo de la lista (parecido a mostrar los elementos pero contando)
int largoLista(Nodo *head)
{
    int count = 0;
    Nodo *actual = head;
    while (actual != NULL)
    {
        count++;
        actual = actual->siguiente;
    }
    return count;
}

// devuelve el valor del n pedido
int obtenerElemento(Nodo *head, int n)
{
    int i = 0; //
    Nodo *actual = head;
    while (actual != NULL)
    {
        if (i == n)
        {
            return actual->valor;
        }
        actual = actual->siguiente;
        i++;
    }
    printf("indice fuera de rango\n");
    return -1;
}

// elimina el valor del n pedido
Nodo *eliminarElemento(Nodo *head, int n)
{
    if (head == NULL)
        return NULL;

    if (n == 0)
    {
        Nodo *temp = head;
        head = head->siguiente;
        free(temp);
        return head;
    }

    Nodo *actual = head;
    for (int i = 0; actual != NULL && i < n - 1; i++)
    {
        actual = actual->siguiente;
    }

    if (actual == NULL || actual->siguiente == NULL)
    {
        printf("indice fuera de rango\n");
        return head;
    }

    Nodo *temp = actual->siguiente;
    actual->siguiente = temp->siguiente;
    free(temp);

    return head;
}

int main()
{
    Nodo *head = crearLista(); // lista vacia

    // Agregar elementos
    head = add(4, head);
    head = add(2, head);
    head = add(6, head);
    head = add(1, head);

    printf("Lista original:\n");
    print(head);

    printf("\nLargo de la lista: %d\n", largoLista(head));

    printf("\nElemento en la posicion 3: %d\n", obtenerElemento(head, 2));

    head = eliminarElemento(head, 1);
    printf("\nLista despues de eliminar el elemento en posicion 1:\n");
    print(head);

    // Liberar memoria al final
    while (head != NULL)
    {
        head = eliminarElemento(head, 0);
    }

    return 0;
}