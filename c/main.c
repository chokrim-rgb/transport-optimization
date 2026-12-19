

#include <stdio.h>
#include <stdbool.h>
#include <limits.h>
#include <time.h>
#include <ctype.h>

#define N 6
#define INF INT_MAX

// ==========================================
// 1. CREATION DU RESEAU
// ==========================================

char stations[N] = {'A', 'B', 'C', 'D', 'E', 'F'};

int graph[N][N];

void initializeGraph(void) {

    // Initialisation de la matrice
    for (int i = 0; i < N; i++) {

        for (int j = 0; j < N; j++) {

            if (i == j) {
                graph[i][j] = 0;
            } else {
                graph[i][j] = INF;
            }
        }
    }

    // Connexions entre les stations
    int edges[][3] = {
        {0, 1, 4},  // A-B
        {0, 5, 7},  // A-F
        {1, 2, 3},  // B-C
        {1, 5, 6},  // B-F
        {2, 3, 5},  // C-D
        {2, 4, 6},  // C-E
        {3, 4, 2},  // D-E
        {4, 5, 4},  // E-F
        {1, 4, 8}   // B-E
    };

    int edgeCount = sizeof(edges) / sizeof(edges[0]);

    // Ajouter les connexions dans les deux sens
    for (int k = 0; k < edgeCount; k++) {

        int u = edges[k][0];
        int v = edges[k][1];
        int duration = edges[k][2];

        graph[u][v] = duration;
        graph[v][u] = duration;
    }
}


// ==========================================
// 2. RECHERCHE D'UNE STATION
// ==========================================

int findStation(char name) {

    name = (char)toupper((unsigned char)name);

    for (int i = 0; i < N; i++) {

        if (stations[i] == name) {
            return i;
        }
    }

    return -1;
}


// ==========================================
// 3. CHERCHER LA DISTANCE MINIMALE
// ==========================================

int findMinDistance(int distances[], bool visited[]) {

    int min = INF;
    int minIndex = -1;

    for (int i = 0; i < N; i++) {

        if (!visited[i] && distances[i] < min) {

            min = distances[i];
            minIndex = i;
        }
    }

    return minIndex;
}


// ==========================================
// 4. ALGORITHME DE DIJKSTRA
// ==========================================

void dijkstra(int source, int distances[], int previous[]) {

    bool visited[N] = {false};

    // Initialisation
    for (int i = 0; i < N; i++) {

        distances[i] = INF;
        previous[i] = -1;
    }

    distances[source] = 0;

    for (int count = 0; count < N; count++) {

        int current = findMinDistance(distances, visited);

        if (current == -1) {
            break;
        }

        visited[current] = true;

        // Examiner les voisins
        for (int neighbor = 0; neighbor < N; neighbor++) {

            if (!visited[neighbor] &&
                graph[current][neighbor] != INF &&
                distances[current] != INF) {

                int newDistance =
                    distances[current] + graph[current][neighbor];

                if (newDistance < distances[neighbor]) {

                    distances[neighbor] = newDistance;
                    previous[neighbor] = current;
                }
            }
        }
    }
}


// ==========================================
// 5. AFFICHER LE CHEMIN
// ==========================================

void printPath(int previous[], int destination) {

    int path[N];
    int length = 0;

    int current = destination;

    while (current != -1 && length < N) {

        path[length] = current;
        length++;

        current = previous[current];
    }

    // Afficher le chemin dans le bon ordre
    for (int i = length - 1; i >= 0; i--) {

        printf("%c", stations[path[i]]);

        if (i > 0) {
            printf(" -> ");
        }
    }

    printf("\n");
}


// ==========================================
// 6. PROGRAMME PRINCIPAL
// ==========================================

int main(void) {

    initializeGraph();

    char departure;
    char arrival;

    printf("====================================\n");
    printf(" OPTIMISATION DES ITINERAIRES\n");
    printf("====================================\n");

    printf("Stations disponibles : A, B, C, D, E, F\n");

    printf("Station de depart : ");
    if (scanf(" %c", &departure) != 1) {
        printf("Erreur de saisie.\n");
        return 1;
    }

    printf("Station d'arrivee : ");
    if (scanf(" %c", &arrival) != 1) {
        printf("Erreur de saisie.\n");
        return 1;
    }

    int source = findStation(departure);
    int destination = findStation(arrival);

    if (source == -1 || destination == -1) {

        printf("Erreur : station invalide.\n");
        return 1;
    }

    int distances[N];
    int previous[N];

    // Mesurer le temps d'execution
    clock_t start = clock();

    dijkstra(source, distances, previous);

    clock_t end = clock();

    double executionTime =
        (double)(end - start) / CLOCKS_PER_SEC;

    if (distances[destination] == INF) {

        printf("Aucun itineraire disponible.\n");
        return 0;
    }

    printf("\n========== RESULTAT ==========\n");

    printf("Depart : %c\n", stations[source]);
    printf("Arrivee : %c\n", stations[destination]);

    printf("Itineraire optimal : ");
    printPath(previous, destination);

    printf("Duree totale : %d minutes\n", distances[destination]);

    printf("Temps d'execution : %.8f secondes\n", executionTime);

    printf("==============================\n");

    return 0;
}
