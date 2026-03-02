#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESOS 200   // por si quieren simular mas de 100

typedef struct {
    int id;   			// ID del proceso
    int arrival;                // Tiempo de llegada (t0, t1... tn)
    int burst;                  // Ráfaga de CPU original (tiempo cpu)
    int priority;               // Tiempo restante (para RR, SRTN)
    int remaining;		// Para algoritmos con prioridades
    int start_time;		// Primer instante en que se ejecuta
    int finish_time;		// Momento en que termina
    int waiting_time;		// Tiempo total de espera
    int turnaround;		// finish_time - arrival
    int response_time;          // primer instante en que el proceso recibe CPU − arrival
} Process;

// Funcion para mover el puntero a la siguiente línea de proceso
Process lecturaProceso(Process **procesos) {
    // Mover el puntero a la siguiente posición
    (*procesos)++;
    // Retornar el proceso en la nueva posición
    return **procesos;
}

// Función para regresar  el proceso que llega en el tiempo actual
Process nuevoProceso(Process *procesos,  int current_time) {
    Process nuevo = { .id = -1 }; // ID -1 indica que no hay nuevo proceso
    // Guardar el tiempo de llegada del proceso del puntero
    int arrival = procesos->arrival;
    
    if (arrival == current_time) {
        // El proceso llega exactamente en el tiempo actual
        return *procesos;
    } else if (arrival < current_time) {
        // El proceso ya llegó antes y no se ha procesaso
        fprintf(stderr, "ERROR: El proceso debio llegar desde hace rato  y no se ha procesado (arrival=%d < current_time=%d)\n ", 
                arrival, current_time);
        return nuevo; // Retornar el proceso actual, aunque ya haya llegado
    } else {
        // arrival > current_time: el proceso aún no ha llegado
        return nuevo;
    }
}

// Dado un proceso y el tiempo actual, 
// actualizar su estado (remaining, start_time, finish_time, turnaround, waiting_time, response_time)
// Regresa 1 si el proceso terminó, 0 si no ha terminado aún
int actualizarProceso(Process *proceso, int current_time) {
    if (proceso->start_time == -1) {
        proceso->start_time = current_time; // Establecer el tiempo de inicio si es la primera vez que se ejecuta
    }
    proceso->remaining--; // Decrementar el tiempo restante
    if (proceso->remaining == 0) {
        proceso->finish_time = current_time; // Establecer el tiempo de finalización
        proceso->turnaround = proceso->finish_time - proceso->arrival; // Calcular turnaround
        proceso->waiting_time = proceso->turnaround - proceso->burst; // Calcular waiting time
        proceso->response_time = proceso->start_time - proceso->arrival; // Calcular response time
        return 1; // Indicar que el proceso terminó
    }
    return 0; // El proceso no terminó aún
}

// Función para extraer el proceso con menor remaining de la cola
// Retorna el proceso y lo elimina del array, decrementando count
Process procesoMenorRemaining(Process *cola, int *count) {
    Process vacio = { .id = -1 };
    
    // Si la cola está vacía, retornar proceso vacío
    if (*count == 0) {
        return vacio;
    }
    
    // Buscar el índice del proceso con menor remaining
    int indice_minimo = 0;
    for (int i = 0; i < *count; i++) {
        if (cola[i].remaining < cola[indice_minimo].remaining) {
            indice_minimo = i;
        }
    }
    
    // Guardar el proceso a retornar
    Process proceso_extraido = cola[indice_minimo];
    
    // Eliminar el proceso del array (mover elementos hacia la izquierda)
    for (int i = indice_minimo; i < *count - 1; i++) {
        cola[i] = cola[i + 1];
    }
    
    // Decrementar el contador
    (*count)--;
    
    return proceso_extraido;
}




int main(void) {
    Process procesos[MAX_PROCESOS];
    int n = 0;

    // Lee desde stdin hasta EOF: cada línea debe tener id arrival burst priority
    while (scanf("%d %d %d %d",
                 &procesos[n].id,
                 &procesos[n].arrival,
                 &procesos[n].burst,
                 &procesos[n].priority) == 4) {

        procesos[n].remaining    = procesos[n].burst;
        procesos[n].start_time   = -1;
        procesos[n].finish_time  = 0;
        procesos[n].waiting_time = 0;
        procesos[n].turnaround   = 0;
        procesos[n].response_time= -1;
        n++;

        if (n >= MAX_PROCESOS) {
            fprintf(stderr, "Se alcanzó el límite MAX_PROCESOS=%d\n", MAX_PROCESOS);
            break;
        }
    }

    printf("Se leyeron %d procesos:\n", n);
    for (int i = 0; i < n; i++) {
        printf("P%3d: arrival=%3d burst=%2d priority=%d\n",
               procesos[i].id,
               procesos[i].arrival,
               procesos[i].burst,
               procesos[i].priority);
    }

    // Aquí ya puedes llamar a tus funciones de simulación:
    //void simulate_fcfs(Process *p, int n);
    //void simulate_rr(Process *p, int n, int quantum);
    //void simulate_sjf(Process *p, int n); 
    //void simulate_srtn(Process *p, int n);
    //void simulate_priority(Process *p, int n);

    return 0;
}
