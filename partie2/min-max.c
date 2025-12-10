#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
int gettimeofday(struct timeval * tp, struct timezone * tzp) {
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

// Gestion globale pour éviter optimisation
volatile int prevent_opt_min, prevent_opt_max;

double get_time() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec + tv.tv_usec * 1e-6;
}

/* 1.a Approche Naïve */
void MaxEtMinA(int T[], int n, int *min, int *max, long *comps) {
    *min = T[0];
    *max = T[0];
    *comps = 0;
    
    for (int i = 1; i < n; i++) {
        (*comps)++;
        if (T[i] < *min) {
            *min = T[i];
        } else {
            (*comps)++;
            if (T[i] > *max) {
                *max = T[i];
            }
        }
    }
}

/* 2.a Algorithme plus efficace (Par Paires) */
void MaxEtMinB(int T[], int n, int *min, int *max, long *comps) {
    *comps = 0;
    
    // i. Comparaison par paire
    // On s'assure que T[i] <= T[i+1] pour i pair
    // Les "petits" seront en indices pairs (0, 2, ...), les "grands" en impairs (1, 3, ...)
    for (int i = 0; i < n - 1; i += 2) {
        (*comps)++;
        if (T[i] > T[i+1]) {
            int temp = T[i];
            T[i] = T[i+1];
            T[i+1] = temp;
        }
    }
    
    // ii. Recherche du MIN parmi les indices pairs (tous les petits candidats)
    *min = T[0];
    for (int i = 2; i < n; i += 2) {
        (*comps)++;
        if (T[i] < *min) {
            *min = T[i];
        }
    }
    
    // iii. Recherche du MAX parmi les indices impairs (tous les grands candidats)
    *max = T[1];
    for (int i = 3; i < n; i += 2) {
        (*comps)++;
        if (T[i] > *max) {
            *max = T[i];
        }
    }
    
    // Cas particulier: Si n est impair, le dernier élément T[n-1] n'a pas été comparé
    // Il faut le comparer au min courant ET au max courant
    if (n % 2 != 0) {
        (*comps)++;
        if (T[n-1] < *min) {
            *min = T[n-1];
        } else {
            (*comps)++;
            if (T[n-1] > *max) {
                *max = T[n-1];
            }
        }
    }
}

int main() {
    srand(time(NULL));

    // Tailles pour l'expérimentation
    // N'allons pas trop haut pour que ça reste rapide
    int ns[] = { 
        100000, 200000, 400000, 600000, 800000, 
        1000000, 2000000, 3000000, 4000000, 5000000 
    };
    int count = sizeof(ns) / sizeof(ns[0]);

    FILE *f = fopen("resultats_minmax.csv", "w");
    fprintf(f, "n,A_comps,B_comps,A_time,B_time\n");
    
    printf("Comparaison MaxEtMin A vs B...\n");

    for (int k = 0; k < count; k++) {
        int n = ns[k];
        int *T_A = malloc(n * sizeof(int));
        int *T_B = malloc(n * sizeof(int)); 
        
        // Remplissage aléatoire
        for(int i=0; i<n; i++) {
            int val = rand();
            T_A[i] = val;
            T_B[i] = val;
        }

        int min, max;
        long comps_A = 0, comps_B = 0;
        double start, end;
        double time_A, time_B;

        /* MESURE ONE-SHOT PROPRE POUR LE TEMPS (et Comps) */
        
        // A
        start = get_time();
        MaxEtMinA(T_A, n, &min, &max, &comps_A);
        end = get_time();
        time_A = end - start;
        
        // B (sur copie fraiche pour être sûr que le tableau soit bien dans l'état initial non trié par paires)
        // La copie prend du temps mais on ne la compte pas
        for(int x=0; x<n; x++) T_B[x] = T_A[x];
        start = get_time();
        MaxEtMinB(T_B, n, &min, &max, &comps_B);
        end = get_time();
        time_B = end - start;

        printf("N=%d | A: %ld comps, %.6fs | B: %ld comps, %.6fs\n", n, comps_A, time_A, comps_B, time_B);
        fprintf(f, "%d,%ld,%ld,%.9f,%.9f\n", n, comps_A, comps_B, time_A, time_B);

        free(T_A);
        free(T_B);
    }
    
    fclose(f);
    printf("Termine. Resultats dans 'resultats_minmax.csv'.\n");
    return 0;
}
