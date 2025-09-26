#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct persona
{
    char nombre[50];
    char cliente; // p-preferente ó n-normal
    char tramite; // r-retiro ó d-deposito
    int id;
    struct persona *ant;
    struct persona *sig;
}Persona;

Persona *crearNodo(char *nombre, char cliente, char tramite, int id)
{
    Persona*nuevo=(Persona*)malloc(sizeof(Persona));

    if(nuevo==NULL)
    {
        printf("Error. No se pudo asignar memoria\n");
        exit(1);
    }

    strcpy(nuevo->nombre, nombre);
    nuevo->cliente = cliente;
    nuevo->tramite = tramite;
    nuevo->id = id;
    nuevo->sig = NULL;
    nuevo->ant = NULL;

    return nuevo;
}

void inserta(Persona **cab, char *nombre, char cliente, char tramite, int id, Persona **cola) 
{
    Persona *nueva = crearNodo(nombre, cliente, tramite, id);

    if (*cab == NULL)  
        *cab = *cola = nueva;
    else if (cliente == 'p') 
    { 
        nueva->sig = *cab;
        (*cab)->ant = nueva;
        *cab = nueva;
    } 
    else 
    { 
        nueva->ant = *cola;
        (*cola)->sig = nueva;
        *cola = nueva;
    }
}

void atender(Persona **cab, Persona **cola) 
{
    if (*cab == NULL) 
    {
        printf("La fila está vacía.\n");
        return;
    }

    Persona *temp = *cab;

    printf("Atendido:\n Id: %d, Nombre: %s, Cliente: %c, Trámite: %c\n",
           temp->id, temp->nombre, temp->cliente, temp->tramite);

    *cab = (*cab)->sig;
    if (*cab != NULL)
        (*cab)->ant = NULL;
    else
        *cola = NULL;

    free(temp);
}

void mostrar(Persona *cab) 
{
    if (cab == NULL) 
    {
        printf("La fila está vacía.\n");
        return;
    }

    while (cab != NULL) 
    {
        printf("Id: %d, Nombre: %s, Cliente: %c, Trámite: %c\n", 
               cab->id, cab->nombre, cab->cliente, cab->tramite);
        cab = cab->sig;
    }
}

void mostrarTramite(Persona *cab, char tramite) 
{
    if (cab == NULL) 
    {
        printf("Fila de %c está vacía.\n", tramite);
        return;
    }

    printf("Fila de %c:\n", tramite);
    while (cab != NULL) 
    {
        printf("Id: %d, Nombre: %s, Cliente: %c]\n", cab->id, cab->nombre, cab->cliente);
        cab = cab->sig;
    }
}

void separarNormales(Persona **cab, Persona **cola, Persona **cabN, Persona **colaN)
{
    Persona *actual = *cab;

    while (actual != NULL)
    {
        Persona *sig = actual->sig;

        if (actual->cliente == 'n') // mover a la nueva fila
        {
            if (actual->ant) 
                actual->ant->sig = actual->sig;
            if (actual->sig) 
                actual->sig->ant = actual->ant;

            if (actual == *cab) 
                *cab = actual->sig;
            if (actual == *cola) 
                *cola = actual->ant;

            actual->sig = NULL;
            actual->ant = NULL;

            if (*cabN == NULL)
                *cabN = *colaN = actual;
            else
            {
                (*colaN)->sig = actual;
                actual->ant = *colaN;
                *colaN = actual;
            }
        }
        actual = sig;
    }
}

int main() 
{
    Persona *inicio = NULL, *cola = NULL; 
    Persona *inicioN = NULL, *colaN = NULL; 

    int op, id;
    char nombre[50], cliente, tramite;

    while(op != 7)
    {
        printf("------ MENU ------\n");
        printf("1. Llegada a la fila\n");
        printf("2. Mostar Filas\n");
        printf("3. Mostar por Tramite\n");
        printf("4. Atender \n");
        printf("5. Atender Normales\n");
        printf("6. Separar Normales\n");
        printf("7. Salir\n");
        printf("Opcion: ");
        scanf("%d", &op);
        getchar();

        switch (op) 
        {
            case 1:
                printf("Nombre: ");
                scanf(" %[^\n]", nombre);

                printf("ID Cliente: ");
                scanf("%d", &id);

                printf("Tipo de cliente (p-Preferente ó n-Normal): ");
                scanf(" %c", &cliente);
                getchar();

                printf("Trámite (r-Retiro ó d-Depósito): ");
                scanf(" %c", &tramite);
                getchar();
                
                inserta(&inicio, nombre, cliente, tramite, id, &cola);

                break;

            case 2: 
                printf("Fila:\n");
                mostrar(inicio);
                printf("Fila Normales:\n");
                mostrar(inicioN);
                break;

            case 3: 
                mostrarTramite(inicio, 'r');
                mostrarTramite(inicio, 'd');    
                
            case 4:
                atender(&inicio, &cola);
                break;

            case 5: 
                atender(&inicioN, &colaN);
                break; 

            case 6:
                separarNormales(&inicio, &cola, &inicioN, &colaN);
                break;
         } 
    }
    return 0;
}
