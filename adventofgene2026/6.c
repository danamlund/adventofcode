// https://adventofgene.com/2026/day-06.html
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#define MEM 3000
#define MAX(a,b) ((a)>(b)?(a):(b))
#define MIN(a,b) ((a)<(b)?(a):(b))

int is_parent(int ca, int ct, int cc, int cg,
	      int p1a, int p1t, int p1c, int p1g,
	      int p2a, int p2t, int p2c, int p2g,
	      int p1left, int p2left) {
    if (ca < 0 || ct < 0 || cc < 0 || cg < 0) return false;
    if (p1a < 0 | p1t < 0 || p1c < 0 || p1g < 0) return false;
    if (p2a < 0 | p2t < 0 || p2c < 0 || p2g < 0) return false;
    if (p1left < 0 || p2left < 0) return false;

    if (ca == 0 && ct == 0 && cc == 0 && cg == 0 && p1left == 0 && p2left == 0) return true;

    int out = false;

    out |= is_parent(ca-1, ct, cc, cg,
		     p1a-1, p1t, p1c, p1g,
		     p2a, p2t, p2c, p2g,
		     p1left-1, p2left);
    out |= is_parent(ca-1, ct, cc, cg,
		     p1a, p1t, p1c, p1g,
		     p2a-1, p2t, p2c, p2g,
		     p1left, p2left-1);

    out |= is_parent(ca, ct-1, cc, cg,
		     p1a, p1t-1, p1c, p1g,
		     p2a, p2t, p2c, p2g,
		     p1left-1, p2left);
    out |= is_parent(ca, ct-1, cc, cg,
		     p1a, p1t, p1c, p1g,
		     p2a, p2t-1, p2c, p2g,
		     p1left, p2left-1);
    
    out |= is_parent(ca, ct, cc-1, cg,
		     p1a, p1t, p1c-1, p1g,
		     p2a, p2t, p2c, p2g,
		     p1left-1, p2left);
    out |= is_parent(ca, ct, cc-1, cg,
		     p1a, p1t, p1c, p1g,
		     p2a, p2t, p2c-1, p2g,
		     p1left, p2left-1);

    out |= is_parent(ca, ct, cc, cg-1,
		     p1a, p1t, p1c, p1g-1,
		     p2a, p2t, p2c, p2g,
		     p1left-1, p2left);
    out |= is_parent(ca, ct, cc, cg-1,
		     p1a, p1t, p1c, p1g,
		     p2a, p2t, p2c, p2g-1,
		     p1left, p2left-1);
    return out;
}

int main() {
    int ids[MEM] = {0};
    int idsi = 0;
    char sites[MEM][MEM];
    for (int i = 0; i < MEM; i++) {
	for (int j = 0; j < MEM; j++) {
	    sites[i][j] = -1;
	}
    }
    
    //FILE *f = fopen("6_test1.txt", "r");
    //FILE *f = fopen("6_test2.txt", "r");
    FILE *f = fopen("6_herd_genotypes.txt", "r");
    char line[10000];
    while (fgets(line, sizeof(line), f) != NULL) {
	//printf("## %s", line);
	if (idsi >= MEM) printf("ARGH2\n");
	int id = atoi(line);
	ids[idsi] = id;
	int sitei = 0;
	for (int i = 6; line[i]; i += 9) {
	    int as = 0, ts = 0, cs = 0, gs = 0;
	    for (int j = 0; j < 8; j++) {
		if (line[i+j] == 'A') as++;
		else if (line[i+j] == 'T') ts++;
		else if (line[i+j] == 'C') cs++;
		else if (line[i+j] == 'G') gs++;
		else printf("ARGH1\n");
		//printf("##? i=%d c=%c  site=%d atc=%d %d %d %d\n", i+j, line[i+j], sitei, as, ts, cs, gs);
	    }
	    sites[idsi][sitei++] = as;
	    sites[idsi][sitei++] = ts;
	    sites[idsi][sitei++] = cs;
	    sites[idsi][sitei++] = gs;
	    //printf("##?? sitei=%d  %d\n", sitei, sites[idsi][sitei-1]);
	    if (sitei >= MEM) printf("ARGH2\n");
	}
	idsi++;
    }

    if(false)
    for (int i = 0; i < idsi; i++) {
	//if (i != 0 && ids[i] != 2874 && ids[i] != 7020 && ids[i] != 6780) continue;
	printf("## id=%d sites=", ids[i]);
	for (int j = 0; sites[i][j] >= 0; j+=4) {
	    printf("%dA %dT %dC %dG, ", sites[i][j], sites[i][j+1], sites[i][j+2], sites[i][j+3]);
	}
	printf("\n");
    }

    for (int p1 = 1; p1 < idsi; p1++) {
	for (int p2 = p1+1; p2 < idsi; p2++) {
	char possible = true;
	// fast
	for (int j = 0; sites[0][j] >= 0; j+=4) {
	    for (int k = 0; k < 4; k++) {
		int numchild = sites[0][j+k];
		int nump1 = sites[p1][j+k];
		int nump2 = sites[p2][j+k];
		int maxps = MIN(4, nump1) + MIN(4, nump2);
		if (maxps < numchild) possible = false;
		// 8A min 4A, 7A min 3A, 6A min 2A, 5A min 1A, 4A min 0A: XA min (X-4)A
		int minps = MAX(0, nump1-4) + MAX(0, nump2-4);
		if (minps > numchild) possible = false;
		/* printf("## %d,%d: child=%d, p1=%d, p2=%d minps=%d maxps=%d\n", j, k, numchild, */
		/*        nump1, nump2, minps, maxps); */
	    }
	}
	// slow
	if (possible) {
	    for (int j = 0; sites[0][j] >= 0; j+=4) {
		if (possible)
		    if (!is_parent(sites[0][j+0], sites[0][j+1], sites[0][j+2], sites[0][j+3],
				   sites[p1][j+0], sites[p1][j+1], sites[p1][j+2], sites[p1][j+3],
				   sites[p2][j+0], sites[p2][j+1], sites[p2][j+2], sites[p2][j+3],
				   4, 4)) {
			possible = false;
		    }
	    }
	}
	if (possible) printf("## parents: %d and %d = %d\n", ids[p1], ids[p2], ids[p1]+ids[p2]);
	}
    }
}
