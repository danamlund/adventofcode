// https://adventofgene.com/2026/day-05.html
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#define MEM 10000

char *genes[MEM];
int genesi;
char (*inhibits)[MEM];
char (*activates)[MEM];
char (*seens)[MEM];
int represses = 0;
long seenloops[MEM];
int seenloopsi = 0;
int seengenes[MEM] = {0};

// A -> B -> C -> A
// A -> B -> D -> A

void checkloop(int *loop, int loopi) {
    long loopid = 0;
    for (int k = 1; k < loopi; k++) {
	loopid += genesi * loop[k];
    }
    for (int l = 0; l < seenloopsi; l++) {
	if (seenloops[l] == loopid) return;
    }
    seenloops[seenloopsi++] = loopid;
    
    
    
    /* for (int k = 1; k < loopi; k++) { */
    /* 	if (seens[loop[k-1]][loop[k]]) return; */
    /* } */
    int inhibitsnum = 0;
    for (int k = 1; k < loopi; k++) {
	//seens[loop[k-1]][loop[k]] = true;
	if (inhibits [loop[k-1]] [loop[k]] ) inhibitsnum++;
    }
    //seens[loop[0]][loop[1]] = true;
    char repressilator = loopi >= 4 && inhibitsnum % 2 == 1;
    if (repressilator) represses++;

    /* int counts[MEM] = {0}; */
    /* for (int k = 0; k < loopi-1; k++) { */
    /* 	counts[loop[k]]++; */
    /* 	if (counts[loop[k]] > 1) { */
    /* 	    printf("## ARGH!\n"); */
    /* 	} */
    /* } */

    printf("## LOOP: ");
    for (int k = 0; k < loopi; k++) {
	printf("%s, ", genes[loop[k]]);
    }
    printf(" os=%d %d %d out=%d\n", repressilator, loopi, inhibitsnum, represses);
}

int foo = 0;

void findloops(int cur, int *loop, int loopi) {
    if (loopi >= MEM) {printf("## OOM\n"); exit(1);}
    if (seens[loop[loopi-1]][cur]) return;
    if (seengenes[cur]) return;

    if (foo++ % 1000000 == 0) {
    printf("## foo %d/%d: ", loop[0], genesi);
    for (int k = 0; k < loopi; k++) {
	printf("%s, ", genes[loop[k]]);
    }
    printf("\n");
    }

    for (int j = 0; j < genesi; j++) {
	if (j == cur) continue;
	if (seens[cur][j]) continue;
	if (seengenes[j]) continue;
	for (int m = 0; m < 2; m++) {
	    char (*arr)[MEM] = m == 0 ? inhibits : activates;
	    if (arr[cur][j]) {
		char hit = false;
		loop[loopi] = j;
		for (int k = 0; k < loopi; k++) {
		    if (loop[k] == j) { checkloop(loop+k, loopi+1-k); hit = true; }
		}
		if (!hit)
		    findloops(j, loop, loopi+1);
	    }
	}
	//seens[cur][j] = true;
    }
    //seens[loop[loopi-1]][cur] = true;
    //if (!hit) seens[loop[loopi-1]][cur] = true;
    //seens[loop[loopi-1]][cur] = true;
    /* if (!hit) */
    /* for (int k = 1; k < loopi; k++) { */
    /* 	seens[loop[k-1]][loop[k]] = true; */
    /* } */
}

int main() {
    genesi = 0;
    inhibits = malloc(sizeof(char[MEM][MEM]));
    activates = malloc(sizeof(char[MEM][MEM]));
    seens = malloc(sizeof(char[MEM][MEM]));

    for (int i = 0; i < MEM; i++) {
	for (int j = 0; j < MEM; j++) {
	    inhibits[i][j] = false;
	    activates[i][j] = false;
	    seens[i][j] = false;
	}
    }
    
    
    //FILE *f = fopen("5_test1.txt", "r");
    FILE *f = fopen("5_network.txt", "r");
    char line[1024];
    while (fgets(line, sizeof(line), f) != NULL) {
	line[strlen(line)-1] = 0;
	int arrow = -1;
	int g2 = -1;
	int i = 0;
	for (; line[i] != ' '; i++);
	line[i] = 0;
	arrow = i+1;
	i++;
	for (; line[i] != ' '; i++);
	line[i] = 0;
	g2 = i+1;

	char *gene1 = line;
	int gene1i = -1;
	for (gene1i = 0; gene1i <= genesi; gene1i++) {
	    if (gene1i == genesi) genes[genesi++] = strdup(gene1);
	    if (strcmp(gene1, genes[gene1i]) == 0) break;
	}
	char *gene2 = line + g2;
	int gene2i = -1;
	for (gene2i = 0; gene2i <= genesi; gene2i++) {
	    if (gene2i == genesi) genes[genesi++] = strdup(gene2);
	    if (strcmp(gene2, genes[gene2i]) == 0) break;
	}
	if ((line+arrow)[1] == '|') {
	    inhibits[gene1i][gene2i] = true;
	} else {
	    activates[gene1i][gene2i] = true;
	}
    }

    for (int i = 0; i < genesi; i++) {
	printf("## '%s' inhibits=", genes[i]);
	for (int j = 0; j < genesi; j++) {
	    if (inhibits[i][j]) printf("%s, ", genes[j]);
	}
	printf(" activates=");
	for (int j = 0; j < genesi; j++) {
	    if (activates[i][j]) printf("%s, ", genes[j]);
	}
	printf("\n");
    }
    printf("sdfd\n");

    represses = 0;
    int loop[1000];
    int loopi = 0;
    for (int i = 0; i < genesi; i++) {
	loop[0] = i;
	loopi = 1;
	findloops(i, loop, loopi);
	seengenes[i] = true;
    }

    printf("=%d\n", represses);
    // 79 wrong
    // 86 wrong
    // 88 wrong
    // 92 correct
}
