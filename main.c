#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "tdas/list.h"
#include "tdas/extra.h"

typedef enum {
    BAJO = 0,
    MEDIO = 1,
    ALTO = 2
} Prioridad;

typedef struct {
    int id;
    char descripcion[256];
    Prioridad prioridad;
    time_t hora_registro;
} Ticket;

// =================================================================
//      FUNCIONES AUXILIARES
// =================================================================

Ticket* find_ticket_by_id(List* tickets, int id) {
    for (Ticket* t = list_first(tickets); t != NULL; t = list_next(tickets)) {
        if (t->id == id) return t;
    }
    return NULL;
}


int compararTickets(const void* a, const void* b) {
    Ticket* t1 = *(Ticket**)a;
    Ticket* t2 = *(Ticket**)b;
    if (t1->prioridad > t2->prioridad) return -1;
    if (t1->prioridad < t2->prioridad) return 1;
    if (t1->hora_registro < t2->hora_registro) return -1;
    if (t1->hora_registro > t2->hora_registro) return 1;
    return 0;
}

const char* prioridadAString(Prioridad p) {
    if (p == ALTO) return "Alto";
    if (p == MEDIO) return "Medio";
    return "Bajo";
}


// Convierte un string a un enum Prioridad
Prioridad stringAPrioridad(const char* str) {
    char lower_str[10];
    for(int i = 0; str[i] && i < 9; i++) {
        lower_str[i] = tolower((unsigned char)str[i]);
    }
    lower_str[strlen(str)] = '\0';
    
    if (strcmp(lower_str, "alto") == 0) return ALTO;
    if (strcmp(lower_str, "medio") == 0) return MEDIO;
    if (strcmp(lower_str, "bajo") == 0) return BAJO;
    return -1; // Valor de error si la prioridad no es válida
}

// =================================================================
//      FUNCIONES DEL MENÚ (AHORA TODAS IMPLEMENTADAS)
// =================================================================

void mostrarMenu() {
    limpiarPantalla();
    puts("========================================");
    puts("   Sistema de Gestion de Tickets");
    puts("========================================");
    puts("1) Registrar ticket");
    puts("2) Asignar prioridad a ticket");
    puts("3) Mostrar lista de espera");
    puts("4) Atender al siguiente ticket");
    puts("5) Buscar ticket por ID");
    puts("6) Salir");
}

void registrar_ticket(List *tickets) {
    limpiarPantalla();
    puts(">> 1. Registrar Nuevo Ticket <<");
    int id;
    printf("Ingrese el ID del nuevo ticket: ");
    scanf("%d", &id);
    getchar();

    if (find_ticket_by_id(tickets, id) != NULL) {
        printf("\nError: El ID %d ya existe.\n", id);
        return;
    }

    Ticket* nuevo_ticket = (Ticket*)malloc(sizeof(Ticket));
    nuevo_ticket->id = id;

    printf("Ingrese la descripcion del problema: ");
    fgets(nuevo_ticket->descripcion, sizeof(nuevo_ticket->descripcion), stdin);
    nuevo_ticket->descripcion[strcspn(nuevo_ticket->descripcion, "\n")] = 0;
    
    nuevo_ticket->prioridad = BAJO;
    nuevo_ticket->hora_registro = time(NULL);

    list_pushBack(tickets, nuevo_ticket);
    printf("\nTicket %d registrado con exito.\n", id);
}

void asignar_prioridad(List *tickets) {
    limpiarPantalla();
    puts(">> 2. Asignar Prioridad a Ticket <<");
    int id;
    printf("Ingrese el ID del ticket a modificar: ");
    scanf("%d", &id);
    getchar();

    Ticket* ticket = find_ticket_by_id(tickets, id);
    if (ticket == NULL) {
        printf("\nError: No se encontro un ticket con el ID %d.\n", id);
        return;
    }

    char prioridad_str[10];
    printf("Prioridad actual: %s\n", prioridadAString(ticket->prioridad));
    printf("Ingrese la nueva prioridad (Alto, Medio, Bajo): ");
    scanf("%s", prioridad_str);
    getchar();
            
    Prioridad nueva_prioridad = stringAPrioridad(prioridad_str);
    if ((int)nueva_prioridad == -1) {
         printf("\nError: Prioridad no valida.\n");
         return;
    }
            
    ticket->prioridad = nueva_prioridad;
    printf("\nPrioridad del ticket %d actualizada a '%s'.\n", id, prioridadAString(nueva_prioridad));
}

void mostrar_lista_tickets(List *tickets) {
    limpiarPantalla();
    puts(">> 3. Lista de Tickets en Espera <<");
    if (list_size(tickets) == 0) {
        puts("No hay tickets pendientes.");
        return;
    }

    int count = list_size(tickets);
    Ticket** array_tickets = (Ticket**)malloc(sizeof(Ticket*) * count);
    int i = 0;
    for (Ticket* t = list_first(tickets); t != NULL; t = list_next(tickets)) {
        array_tickets[i++] = t;
    }

    qsort(array_tickets, count, sizeof(Ticket*), compararTickets);

    printf("| %-5s | %-10s | %-40s | %-24s |\n", "ID", "Prioridad", "Descripcion", "Hora de Registro");
    puts("----------------------------------------------------------------------------------");
    for (i = 0; i < count; i++) {
        Ticket* t = array_tickets[i];
        char buffer_hora[26];
        strftime(buffer_hora, 26, "%Y-%m-%d %H:%M:%S", localtime(&t->hora_registro));
        printf("| %-5d | %-10s | %-40s | %-24s |\n", t->id, prioridadAString(t->prioridad), t->descripcion, buffer_hora);
    }
    puts("----------------------------------------------------------------------------------");
    free(array_tickets);
}

void atender_siguiente_ticket(List *tickets) {
    limpiarPantalla();
    puts(">> 4. Atender Siguiente Ticket <<");
    if (list_size(tickets) == 0) {
        puts("No hay tickets para procesar.");
        return;
    }

    // Encontrar el ticket con la mayor prioridad
    Ticket* ticket_a_procesar = list_first(tickets);
    for (Ticket* t = list_next(tickets); t != NULL; t = list_next(tickets)) {
        if (compararTickets(&t, &ticket_a_procesar) < 0) {
            ticket_a_procesar = t;
        }
    }

    puts("--- Procesando Ticket ---");
    printf("ID:            %d\n", ticket_a_procesar->id);
    printf("Descripcion:   %s\n", ticket_a_procesar->descripcion);
    printf("Prioridad:     %s\n", prioridadAString(ticket_a_procesar->prioridad));

    // Para eliminarlo, debemos encontrarlo de nuevo para usar list_popCurrent
    for (Ticket* t = list_first(tickets); t != NULL; t = list_next(tickets)) {
        if (t->id == ticket_a_procesar->id) {
            list_popCurrent(tickets);
            break;
        }
    }
    
    free(ticket_a_procesar); // Liberar la memoria del ticket
    puts("\nTicket procesado y eliminado de la cola.");
}

void buscar_ticket(List *tickets) {
    limpiarPantalla();
    puts(">> 5. Buscar Ticket por ID <<");
    int id;
    printf("Ingrese el ID del ticket a buscar: ");
    scanf("%d", &id);
    getchar();

    Ticket* ticket = find_ticket_by_id(tickets, id);
    if (ticket) {
        puts("\n--- Detalles del Ticket ---");
        char buffer_hora[26];
        strftime(buffer_hora, 26, "%Y-%m-%d %H:%M:%S", localtime(&ticket->hora_registro));
        printf("Descripcion:   %s\n", ticket->descripcion);
        printf("Prioridad:     %s\n", prioridadAString(ticket->prioridad));
        printf("Hora Registro: %s\n", buffer_hora);
    } else {
        printf("\nError: No se encontro un ticket con el ID %d.\n", id);
    }
}

// --- FUNCIÓN PRINCIPAL ---
int main() {
    char opcion;
    List *tickets = list_create();

    do {
        mostrarMenu();
        printf("Ingrese su opcion: ");
        scanf(" %c", &opcion);
        getchar();

        switch (opcion) {
        case '1': registrar_ticket(tickets); break;
        case '2': asignar_prioridad(tickets); break;
        case '3': mostrar_lista_tickets(tickets); break;
        case '4': atender_siguiente_ticket(tickets); break;
        case '5': buscar_ticket(tickets); break;
        case '6': puts("Saliendo del sistema..."); break;
        default: puts("Opcion no valida.");
        }
        
        if (opcion != '6') {
            presioneTeclaParaContinuar();
        }

    } while (opcion != '6');

    Ticket* data;
    while ((data = list_popFront(tickets)) != NULL) {
        free(data);
    }
    list_clean(tickets);
    free(tickets);

    return 0;
}