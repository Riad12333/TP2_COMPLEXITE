import pandas as pd
import matplotlib.pyplot as plt

# Lecture des données
try:
    df = pd.read_csv("resultats_recherche.csv")
except FileNotFoundError:
    print("Erreur: Le fichier resultats_recherche.csv est introuvable.")
    exit()

plt.figure(figsize=(12, 8))

# Tracer les 3 fonctions de recherche dans le pire cas (comme demandé dans le TP Q4)
# Note: La recherche dichotomique est O(log n), donc quasi instantanée vs O(n)
plt.plot(df["n"], df["NonTries_Worst"], marker='o', linestyle='-', label="Recherche Linéaire (Non Trié)")
plt.plot(df["n"], df["Tries_Worst"], marker='x', linestyle='--', label="Recherche Séquentielle (Trié)")
plt.plot(df["n"], df["Dicho_Worst"], marker='^', linestyle='-.', label="Recherche Dichotomique")

# Mise en forme
plt.xlabel("Taille du tableau (N)")
plt.ylabel("Temps d'exécution (secondes)")
plt.title("Variation de T(N) - 3 Fonctions de Recherche - Pire Cas\n(Note: La courbe Dichotomique est très proche de 0 car beaucoup plus rapide)")
plt.legend()
plt.grid(True)

# Définition précise des ticks de l'axe X
ticks_x = [100000, 200000, 400000, 600000, 800000, 1000000, 1200000, 1400000, 1600000, 1800000]
plt.xticks(ticks_x, [str(x) for x in ticks_x], rotation=45)

# Sauvegarde
output_file = "graphe_comparaison_pire_cas.png"
plt.savefig(output_file)
print(f"Graphe généré avec succès: {output_file}")
plt.show()