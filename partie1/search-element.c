#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
// Implementation of gettimeofday for Windows if not present
int gettimeofday(struct timeval * tp, struct timezone * tzp) {
    // Note: This is a simplified version suitable for measuring intervals
    static const unsigned long long EPOCH = ((unsigned long long) 116444736000000000ULL);
    SYSTEMTIME  system_time;
    FILETIME    file_time;
    unsigned long long time;

    GetSystemTime( &system_time );
    SystemTimeToFileTime( &system_time, &file_time );
    time =  ((unsigned long long)file_time.dwLowDateTime )      ;
    time += ((unsigned long long)file_time.dwHighDateTime) << 32;

    tp->tv_sec  = (long) ((time - EPOCH) / 10000000L);
    tp->tv_usec = (long) (system_time.wMilliseconds * 1000);
    return 0;
}
#else
#include <sys/time.h>
#endif

// Variable globale pour empêcher l'optimisation
volatile int prevent_opt;

/* 1.a : Recherche dans un tableau NON TRIÉ */
int rechElets_TabNonTries(int T[], int n, int x) {
    for (int i = 0; i < n; i++) {
        if (T[i] == x) return 1;
    }
    return 0;
}

/* 2.1.a : Recherche séquentielle dans un tableau TRIÉ */
int rechElets_TabTries(int T[], int n, int x) {
    for (int i = 0; i < n; i++) {
        if (T[i] == x) return 1;
        if (T[i] > x) return 0; // Arrêt anticipé
    }
    return 0;
}

/* 2.2.a : Recherche Dichotomique */
int rechElets_Dicho(int T[], int n, int x) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (T[mid] == x) return 1;
        if (T[mid] < x) low = mid + 1;
        else high = mid - 1;
    }
    return 0;
}

double get_time() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec + tv.tv_usec * 1e-6;
}

int main() {
    srand(time(NULL));

    // Tailles n demandées
    int ns[] = {
       100000, 200000, 400000, 600000, 800000,
       1000000, 1200000, 1400000, 1600000, 1800000
    };
    int count = sizeof(ns) / sizeof(ns[0]);

    FILE *f_csv = fopen("resultats_recherche.csv", "w");
    if (!f_csv) {
        perror("Erreur ouverture fichier");
        return 1;
    }

    // Format CSV: n, puis temps pour chaque algo (best/worst)
    fprintf(f_csv, "n,NonTries_Best,NonTries_Worst,Tries_Best,Tries_Worst,Dicho_Best,Dicho_Worst\n");

    printf("Demarrage des mesures...\n");

    for (int k = 0; k < count; k++) {
        int n = ns[k];
        int *T = (int*)malloc(n * sizeof(int));
        if (!T) break;

        // Génération tableau trié (utilisé pour tous les cas pour simplifier, car l'ordre n'impacte pas le worst-case du non trié)
        for(int i=0; i<n; i++) T[i] = i * 2;

        // Définition des cles de recherche (x)
        
        // 1. Non Trié
        // Best: T[0] (0(1))
        // Worst: Valeur absente ou fin de tableau -> O(n). Utilisons -1 (absent)
        int x_nt_best = T[0];
        int x_nt_worst = -1;

        // 2. Trié Séquentiel
        // Best: T[0] (0(1))
        // Worst: Doit parcourir tout le tableau. x > T[n-1] -> O(n)
        int x_t_best  = T[0];
        int x_t_worst = T[n-1] + 2; 

        // 3. Dicho
        // Best: element central -> O(1)
        // Worst: absent -> O(log n)
        int x_d_best  = T[n/2];
        int x_d_worst = -1;

        // Nombre de répétitions (pour avoir un temps mesurable)
        long loops_lin = (n <= 500000) ? 500 : 100;
        long loops_dicho = 500000; // Dicho est très rapide

        double start, end;

        /* === MESURES === */

        // Non Trié
        start = get_time();
        for(int r=0; r<loops_lin; r++) prevent_opt = rechElets_TabNonTries(T, n, x_nt_best);
        end = get_time();
        double t_nt_best = (end - start) / loops_lin;

        start = get_time();
        for(int r=0; r<loops_lin; r++) prevent_opt = rechElets_TabNonTries(T, n, x_nt_worst);
        end = get_time();
        double t_nt_worst = (end - start) / loops_lin;

        // Trié
        start = get_time();
        for(int r=0; r<loops_lin; r++) prevent_opt = rechElets_TabTries(T, n, x_t_best);
        end = get_time();
        double t_t_best = (end - start) / loops_lin;

        start = get_time();
        for(int r=0; r<loops_lin; r++) prevent_opt = rechElets_TabTries(T, n, x_t_worst);
        end = get_time();
        double t_t_worst = (end - start) / loops_lin;

        // Dicho
        start = get_time();
        for(int r=0; r<loops_dicho; r++) prevent_opt = rechElets_Dicho(T, n, x_d_best);
        end = get_time();
        double t_d_best = (end - start) / loops_dicho;

        start = get_time();
        for(int r=0; r<loops_dicho; r++) prevent_opt = rechElets_Dicho(T, n, x_d_worst);
        end = get_time();
        double t_d_worst = (end - start) / loops_dicho;

        // Écriture
        fprintf(f_csv, "%d,%.9f,%.9f,%.9f,%.9f,%.9f,%.9f\n", 
            n, t_nt_best, t_nt_worst, t_t_best, t_t_worst, t_d_best, t_d_worst);

        printf("N=%d traite.\n", n);
        free(T);
    }

    fclose(f_csv);
    printf("Resultats sauvegardes dans 'resultats_recherche.csv'.\n");

    return 0;
}