// https://adventofgene.com/2026/day-10.html
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

int main() {
    //FILE *f = fopen("10_test.txt", "r");
    FILE *f = fopen("10_toy_genes.txt", "r");
    char exonnames[500][100];
    char exonseqs[500][100];
    int exonlen = 0;
    char line[1024];
    while (fgets(line, sizeof(line), f) != NULL) {
	if (line[0] == '\n') break;
	line[strlen(line)-1] = 0;
	strcpy(exonnames[exonlen], line+1);
	fgets(line, sizeof(line), f);
	line[strlen(line)-1] = 0;
	strcpy(exonseqs[exonlen], line);
	exonlen++;
    }

    for (int i = 0 ; i < exonlen; i++) {
	printf("## '%s' = '%s'\n", exonnames[i], exonseqs[i]);
    }

    char seq[10000];
    int valids = 0;
    while (fgets(line, sizeof(line), f) != NULL) {
	printf("##1 %s", line);
	int seqlen = 0;
	int i = 0;
	while (line[i] != ' ') i++;
	i++;
	int start = i;
	char has_start = -1;
	char has_finished = -1;
	while (line[i]) {
	    if (line[i] == ' ' || line[i] == '\n') {
		line[i] = 0;
		if (has_start == -1) {
		    has_start = strncmp("START-", line+start, strlen("START-")) == 0;
		    if (!has_start) break;
		}
		has_finished = strncmp("FINISHED-", line+start, strlen("FINISHED-")) == 0;
		//printf("##5 %d..%d = %s\n", start, i, line+start);
		for (int j = 0; j <= exonlen; j++) {
		    if (j == exonlen) { printf("BAD\n"); exit(1); }
		    //printf("##2 '%s' == '%s' = '%s'\n", line+start, exonnames[j], exonseqs[j]);
		    if (strcmp(line+start, exonnames[j]) == 0) {
			//printf("##2 '%s' == '%s' = '%s'\n", line+start, exonnames[j], exonseqs[j]);
			strcpy(seq+seqlen, exonseqs[j]);
			seqlen += strlen(exonseqs[j]);
			break;
		    }
		}
		start = i+1;
	    }
	    i++;
	}
	seq[seqlen] = 0;
	//printf("##2 '%s'\n", seq);

	bool valid = true;
	if (!has_start || has_start == -1) { printf("##BAD 1\n"); continue; }
	if (!has_finished) { printf("## bad 2\n"); continue; }

	for (int j = seq[0] == '|' ? 1 : 0; j < seqlen; j+=3) {
	    //printf("## j=%d/%d c=%c,%c %s\n", j, seqlen, seq[j], seq[j+4], seq+j);
	    if (seq[j] == '|') {
		j += 1 - 3; continue;
	    }
	    if (j+2 < seqlen && (seq[j+1] == '|' || seq[j+2] == '|')) {
		valid = false; printf("## bad6\n"); break;
	    }
	    if (false) {
		if (j+1 == seqlen) break;
		if (j+1 < seqlen && seq[j+1] == '|') { j+=1-3; continue; }
		if ((j+4 >= seqlen || seq[j+4] != '|')) {
		    valid = false; printf("## bad 3\n"); break; }
		if (strncmp(seq+j+1, "TAA", 3) == 0
		    || strncmp(seq+j+1, "TAG", 3) == 0
		    || strncmp(seq+j+1, "TGA", 3) == 0) {
		    valid = false; printf("## bad4\n"); break; }
		j++;;
	    }

	    if (j+5 < seqlen && (strncmp(seq+j, "TAA", 3) == 0
				 || strncmp(seq+j, "TAG", 3) == 0
				 || strncmp(seq+j, "TGA", 3) == 0)) {
		valid  = false; printf("## bad5\n"); break; 
	    }
	    
	}
	if (!valid) continue;
	printf("##3 valid\n");
	valids++;
    }
    
    printf("=%d\n", valids);
    // 88 wrong
    // 460 wrong
    // 340 correct
}
