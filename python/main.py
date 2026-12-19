
import time

# ==========================================
# 1. CREATION DU RESEAU
# ==========================================

stations = ["A", "B", "C", "D", "E", "F"]

N = len(stations)
INF = float("inf")

# Matrice d'adjacence
graph = [[INF for _ in range(N)] for _ in range(N)]

# La distance d'une station vers elle-même = 0
for i in range(N):
    graph[i][i] = 0

# Connexions entre les stations
edges = [
    ("A", "B", 4),
    ("A", "F", 7),
    ("B", "C", 3),
    ("B", "F", 6),
    ("C", "D", 5),
    ("C", "E", 6),
    ("D", "E", 2),
    ("E", "F", 4),
    ("B", "E", 8)
]

# Le reseau est bidirectionnel
for start, end, duration in edges:
    i = stations.index(start)
    j = stations.index(end)

    graph[i][j] = duration
    graph[j][i] = duration


# ==========================================
# 2. ALGORITHME DE DIJKSTRA
# ==========================================

def dijkstra(graph, source):

    n = len(graph)

    # Distance minimale connue
    distances = [INF] * n

    # Stations deja visitees
    visited = [False] * n

    # Station precedente pour reconstruire le chemin
    previous = [None] * n

    # Distance de depart = 0
    distances[source] = 0

    for _ in range(n):

        current = None
        min_distance = INF

        # Chercher la station non visitee
        # ayant la plus petite distance
        for i in range(n):

            if not visited[i] and distances[i] < min_distance:
                min_distance = distances[i]
                current = i

        # Arret si aucune station accessible
        if current is None:
            break

        visited[current] = True

        # Examiner les voisins
        for neighbor in range(n):

            if graph[current][neighbor] != INF and not visited[neighbor]:

                new_distance = (
                    distances[current] + graph[current][neighbor]
                )

                # Mise a jour si on trouve un chemin plus court
                if new_distance < distances[neighbor]:

                    distances[neighbor] = new_distance
                    previous[neighbor] = current

    return distances, previous


# ==========================================
# 3. RECONSTRUCTION DU CHEMIN
# ==========================================

def reconstruct_path(previous, source, destination):

    path = []
    current = destination

    while current is not None:

        path.append(current)
        current = previous[current]

    path.reverse()

    # Verifier que le depart est bien atteint
    if not path or path[0] != source:
        return []

    return path


# ==========================================
# 4. PROGRAMME PRINCIPAL
# ==========================================

def main():

    print("====================================")
    print(" OPTIMISATION DES ITINERAIRES")
    print("====================================")

    print("Stations disponibles :", ", ".join(stations))

    departure = input("Station de depart : ").strip().upper()
    arrival = input("Station d'arrivee : ").strip().upper()

    # Verifier les stations
    if departure not in stations or arrival not in stations:
        print("Erreur : station invalide.")
        return

    source = stations.index(departure)
    destination = stations.index(arrival)

    # Mesurer le temps d'execution de Dijkstra
    start_time = time.perf_counter()

    distances, previous = dijkstra(graph, source)

    end_time = time.perf_counter()

    execution_time = end_time - start_time

    # Verifier si une solution existe
    if distances[destination] == INF:
        print("Aucun itineraire disponible.")
        return

    # Reconstruire le chemin
    path = reconstruct_path(previous, source, destination)

    route = " -> ".join(stations[i] for i in path)

    print("\n========== RESULTAT ==========")
    print("Depart :", departure)
    print("Arrivee :", arrival)
    print("Itineraire optimal :", route)
    print("Duree totale :", distances[destination], "minutes")
    print(f"Temps d'execution : {execution_time:.8f} secondes")
    print("==============================")


if __name__ == "__main__":
    main()
