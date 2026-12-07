// https://adventofgene.com/2026/day-07.html
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#define MEM 100

int starts_with(char *seq, char *prefix) {
    for (int i = 0; seq[i] && prefix[i]; i++) {
	if (seq[i] != prefix[i]) return false;
    }
    return true;
}
int ends_with(char *seq, char *prefix) {
    int seqlen = strlen(seq);
    int prefixlen = strlen(prefix);
    for (int i = 0; seqlen-i >= 0 && prefixlen-i >= 0; i++) {
	if (seq[seqlen-i] != prefix[prefixlen-i]) return false;
    }
    return true;
}
int trimdepth = 0;
int trim(char *seq, char **adapls, char **adaprs, int adapi) {
    trimdepth++;
    int seqlen = strlen(seq);
    if (seqlen == 0) return true;
    for (int i = 0; i < adapi; i++) {
	if (strlen(adapls[i]) + strlen(adaprs[i]) <= seqlen
	    && starts_with(seq, adapls[i]) && ends_with(seq, adaprs[i])) {
	    //printf("## trim %s %s i=%d  depth=%d:\n   %s\n", adapls[i], adaprs[i], i, trimdepth, seq);
	    int start = strlen(adapls[i]);
	    int end = seqlen - strlen(adaprs[i]);
	    char tmp = seq[end];
	    seq[end] = 0;
	    char *seq2 = seq+start;
	    //printf("   %s\n", seq2);
	    if (trim(seq2, adapls, adaprs, adapi)) { trimdepth--; return true; }
	    seq[end] = tmp;
	    //printf("   %s\n", seq);
	}
    }
    trimdepth--;
    return false;
}

int main() {
    //FILE *f = fopen("7_test.txt", "r");
    FILE *f = fopen("7_tree_reads.txt", "r");

    char *adapls[MEM];
    char *adaprs[MEM];
    int adapi = 0;
    
    char line[1024];
    while (fgets(line, sizeof(line), f) != NULL) {
	if (line[0] == '\n') break;
	line[strlen(line)-1] = 0;
	int r = 0;
	while (line[r] != ' ') r++;
	r++;
	line[r-1] = 0;
	adapls[adapi] = strdup(line);
	adaprs[adapi] = strdup(line+r);
	/* strcpy(adapls[adapi], line); */
	/* strcpy(adaprs[adapi], line+r); */
	adapi++;
    }

    for (int i = 0; i < adapi; i++) {
	printf("## %d: '%s' '%s'\n", i, adapls[i], adaprs[i]);
    }

    if (false) {
    srand(1);
    for (int i = 0; i < 1; i++) {
	int as[100];
	int ai = 0;
	for (int j = 0; j < 10; j++) {
	    int r = rand() % adapi;
	    if (r < 0) r = -r;
	    as[ai++] = r;
	    //printf("##? %s %s %d\n", adapls[as[j]], adaprs[as[j]], as[j]);
	}
	int linei = 0;
	for (int j = 0; j < ai; j++) {
	    strcpy(line+linei, adapls[as[j]]);
	    linei += strlen(adapls[as[j]]);
	}
	line[linei++] = 'N';
	for (int j = 0; j < ai; j++) {
	    strcpy(line+linei, adaprs[as[ai-1-j]]);
	    linei += strlen(adaprs[as[ai-1-j]]);
	}
	line[linei] = 0;
	char isp = trim(line, adapls, adaprs, adapi);
	printf("## %d %s\n", isp, line);
	if (isp) printf("## ARGH\n");
    }
    return 0;
    }

    int alls = 0;
    int reals = 0;
    while (fgets(line, sizeof(line), f) != NULL) {
	alls++;
	line[strlen(line)-1] = 0;
	printf("###### '%s'\n", line);
	char is_plastic = trim(line, adapls, adaprs, adapi);
	if (!is_plastic)
	    reals++;
	else printf("## plastic\n");
    }
    printf("=%d/%d\n", reals, alls);
    // 611 wrong
    // 1019-611 = 408 wrong
    // 1008 wrong
    // 620 correct time=40s
}
