// https://adventofgene.com/2026/day-11.html
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define A 0
#define C 1
#define G 2
#define T 3
#define ABS(a) ? ((a<0)?(-(a)):(a))

int main() {
    char bases[129];
    bases['A'] = A;
    bases['C'] = C;
    bases['G'] = G;
    bases['T'] = T;
    char complement[4] = { T, G, C, A };
    int scores[4][9] = {
	{3,1,0,8,0,1,9,0},
	{1,9,10,0,6,5,0,0},
	{5,0,0,1,4,0,1,10},
	{1,0,0,1,0,4,0,0}	
    };

    char *seq = malloc(sizeof(char)*300000);
    int seqlen = 0;

    char line[1000];
    FILE *f = fopen("11_chromosome.fasta", "r");
    while (fgets(line, sizeof(line), f) != NULL) {
	if (line[0] == '>') continue;
	int len = strlen(line)-1;
	line[len] = 0;
	strcpy(seq+seqlen, line);
	seqlen += len;
    }
    seq[seqlen] = 0;
    
    /* strcpy(seq, "TTACCATAAGTCCCACTAGATGATACCCCTAGTCTGGAGGCACTTGTGGTAGCTGGGGGTAGT"); */
    /* seqlen = strlen(seq); */

    printf("## %d: %s\n", seqlen, seq);

    int sites[10000];
    int siteslen = 0;
    for (int i = 0; i < seqlen-8; i++) {
	int score1 = 0;
	int score2 = 0;
	//printf("### %s\n", seq+i);
	for (int j = 0; j < 8; j++) {
	    score1 += scores[bases[seq[i+j]]][j];
	    score2 += scores[complement[bases[seq[i+j]]]][7-j];
	    //printf("## i=%d, j=%d, c=%c, s1=%d s2=%d\n", i, j, seq[j], score1, score2);
	}
	if (score1 >= 50) {
	    sites[siteslen++] = i;
	    printf("## %d: >> %d = %d\n", siteslen-1, i, score1);
	} else if (score2 >= 50) {
	    sites[siteslen++] = -i;
	    printf("## %d: << %d = %d\n", siteslen-1, i, score2);
	}
	if (score1 >= 50 || score2 >= 50) {
	    if (sites[siteslen-2]+8 >= i) printf("## HUH\n");
	    i += 8;
	}
	if (i == 359) {
	    char tmp = seq[i+8];
	    seq[i+8] = 0;
	    printf("## %d: %d/%d, %s\n", i, score1, score2, seq+i);
	    seq[i+8] = tmp;
	    score1 = score2 = 0;
	    for (int j = 0; j < 8; j++) {
		score1 += scores[bases[seq[i+j]]][j];
		score2 += scores[complement[bases[seq[i+j]]]][7-j];
		printf("## i=%d, j=%d, c=%c, s1=%d s2=%d  b=%d %d\n", i, j, seq[i+j], score1, score2,
		       bases[seq[i+j]], scores[bases[seq[i+j]]][j]);
	    }
	}
    }
    // >> 359 ???

    int maxlen = -1;
    for (int swap = -1; swap < siteslen; swap++) {
	if (swap >= 0) sites[swap] = -sites[swap];
	for (int i = 0; i < siteslen-1; i++) {
	    int js, je;
	    int s = abs(sites[i])+1;
	    for (int j = i; j >= -1; j--) {
		if (j < 0) { s = -1; break; }
		if (sites[j] >= 0) { s = sites[j];  js=j; break; }
	    }
	    if (s < 0) break;
	    int e = abs(sites[i])+1;
	    for (int j = i+1; j <= siteslen; j++) {
		if (j == siteslen) { e = -1; break; }
		if (sites[j] < 0) { e = abs(sites[j]); je=j; break; }
	    }
	    if (e < 0) break;
	    if (e-s > maxlen) {
		maxlen = e-s;
		printf("## swap=%d i=%d = %d..%d = %d..%d = %d\n", swap, i, s, e, js, je, e-s);
	    }
	    //printf("## swap=%d i=%d = %d..%d = %d..%d = %d\n", swap, i, s, e, js, je, e-s);
	}
	if (swap >= 0) sites[swap] = -sites[swap];
	//break;
    }
    
    printf("=%d\n", maxlen);
    // 7384 wrong
    // 
}
