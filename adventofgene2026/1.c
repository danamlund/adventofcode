#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main() {
    FILE *f_nouns = fopen("1_nouns.txt", "r");
    FILE *f_proteome = fopen("1_human_proteome.fasta", "r");

    char** nouns = malloc(sizeof(char*)*100000);
    int nounsi = 0;

    char line[1024];
    while (fgets(line, 1024, f_nouns) != NULL) {
	line[strlen(line)-1] = 0;
	for (int i = 0; line[i]; i++) {
	    if (islower(line[i])) {
		line[i] -= 'a'-'A';
	    }
	}
	nouns[nounsi++] = strdup(line);
    }

    int best_index = -1;
    int best_len = 0;

    if(0){
	// wrong (does not consider proteins separately)
	char *pline = malloc(100000000);
	int plinei = 0;
	while (fgets(line, 1024, f_proteome) != NULL) {
	    if (line[0] == '>') continue;
	    int linelen = strlen(line)-1;
	    line[linelen] = 0;
	    //printf("## %d %d\n", plinei, linelen);
	    strcpy(pline+plinei, line);
	    plinei += linelen;
	    //printf("## %d\n", plinei);
	}
	//printf("## %d\n", plinei);
	pline[plinei] = 0;
	for (int j = 0; j < nounsi; j++) {
	    int nounlen = strlen(nouns[j]);
	    if (nounlen <= best_len) continue;
	    if (strstr(pline, nouns[j]) != NULL) {
		best_len = nounlen;
		best_index = j;
		//printf("## '%s' %d %d\n", nouns[j], best_len, best_index);
	    }
	}
	// time=24s
    }
    if (1) {
	char pline[1000000];
	int plinei = 0;
	int linenum = 0;
	while (fgets(line, 1024, f_proteome) != NULL) {
	    linenum++;
	    //if (linenum % 1000 == 0) printf("line %d\n", linenum);
	    //printf("#### '%s'", line);
	    if (line[0] == '>') {
		if (plinei == 0) continue;
		//printf("## prot len=%d '%s'\n", plinei, pline);

		for (int j = 0; j < nounsi; j++) {
		    int nounlen = strlen(nouns[j]);
		    if (nounlen <= best_len) continue;
		    if (strstr(pline, nouns[j]) != NULL) {
			best_len = nounlen;
			best_index = j;
			//printf("## '%s' %d %d\n", nouns[j], best_len, best_index);
		    }
		}
		/* for (int i = 0; pline[i]; i++) { */
		/* 	for (int j = 0; nouns[j]; j++) { */
		/* 	    int nounlen = strlen(nouns[j]); */
		/* 	    if (nounlen <= best_len) continue; */
		/* 	    if (strstr(pline, nouns[j]) != NULL) { */
		/* 		//if (nounlen > best_len && strncmp(pline+i, nouns[j], nounlen) == 0) { */
		/* 		best_len = nounlen; */
		/* 		best_index = j; */
		/* 		printf("## %s\n", nouns[j]); */
		/* 	    } */
		/* 	} */
		/* } */
		//break;
		plinei = 0;
		continue;
	    }
	    for (int i = 0; line[i]; i++) {
		if (line[i] == '\n') continue;
		pline[plinei++] = line[i];
	    }
	    pline[plinei] = 0;
	}
	// time=16s
    }

    printf("= %s\n", nouns[best_index]);
    // 8 wrong
    // reversal
    
    return 0;
}
