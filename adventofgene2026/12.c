// https://adventofgene.com/2026/day-12.html
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int main() {

    int *poss = malloc(sizeof(int)*1000000);
    int *mins = malloc(sizeof(int)*1000000);
    int len = 0;
    
    //FILE *f = fopen("12_test.txt", "r");
    FILE *f = fopen("12_origins.txt", "r");
    char line[1024];
    int chrlen = 0;
    while (fgets(line, sizeof(line), f) != NULL) {
	poss[len] = atoi(line);
	if (poss[len] > chrlen) chrlen = poss[len];
	char *p = line;
	while (p[0] != ' ') p++; p++;
	mins[len] = atoi(p);
	len++;
    }
    //for (int i = 0; i < len; i++) printf("## %d %d\n", poss[i], mins[i]);

    int *forks = malloc(sizeof(int)*1000000);
    int forkslen = 0;
    char *chr = malloc(sizeof(char)*chrlen);
    int chrleft = chrlen;
    for (int i = 0; i < chrlen; i++) chr[i] = false;
    int licenses = 0;
    for (int m = 0; chrleft > 0; m++) {
	for (int f = 0; f < forkslen; f++) {
	    if (forks[f] == 0) continue;
	    if (forks[f] < 0) {
		forks[f]++;
		int pos = -(forks[f]+1);
		if (pos < 0 || chr[pos]) forks[f] = 0;
		else {
		    chr[pos] = true;
		    chrleft--;
		}
	    }
	    if (forks[f] >= 0) {
		forks[f]++;
		int pos = forks[f] - 1;
		if (pos >= chrlen || chr[pos]) forks[f] = 0;
		else {
		    chr[pos] = true;
		    chrleft--;
		}
	    }
	}
	for (int i = 0; i < len; i++) {
	    if (mins[i] == m && !chr[poss[i]]) {
		//printf("## m=%d pos=%d left=%d %d\n", m, poss[i], chrleft, chrlen-chrleft);
		licenses++;
		chr[poss[i]] = true;
		chrleft--;
		forks[forkslen++] = poss[i] + 1;
		forks[forkslen++] = -poss[i] - 1;
	    }
	}
	/* printf("%3d ", m); */
	/* for (int i = 0; i < chrlen; i++) { */
	/*     printf("%c", chr[i] ? '=' : '.'); */
	/* } */
	/* printf("\n"); */
    }
    
    
    printf("=%d\n", licenses);
    // 7183 wrong
    // 7103 correct
}
