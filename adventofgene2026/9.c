// https://adventofgene.com/2026/day-09.html
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#define MIN(a,b) ((a)<(b)?(a):(b))
#define MAX(a,b) ((a)>(b)?(a):(b))

int find(int *parent, int id) {
    if (parent[id] == id) return id;
    parent[parent[id]] = find(parent, parent[id]);
    return parent[parent[id]];
}
char is_kissing(char *seq1, char *seq2) {
    char same = true;
    for (int k = 0; k < 6; k++) {
	char c1 = seq1[k];
	char c2 = seq2[6-1-k];
	if (!(((c1 == 'A' && c2 == 'U') || (c1 == 'U' && c2 == 'A'))
	      || ((c1 == 'G' && c2 == 'C') || (c1 == 'C' && c2 == 'G'))
	      || ((c1 == 'G' && c2 == 'U') || (c1 == 'U' && c2 == 'G'))))
	    same = false;
    }
    return same;
}

int main() {
    /* int par[10]; */
    /* for (int i = 0; i < 10; i++) par[i] = i; */
    /* par[find(par, 2)] = find(par, 3); */
    /* par[find(par, 3)] = find(par, 4); */
    /* par[find(par, 4)] = find(par, 1); */
    /* //par[find(par, MIN(4, 1))] = find(par, MAX(4,1)); */
    /* for (int i = 0; i < 10; i++) printf("## %d = %d\n", i, find(par, i)); */
    /* return 0; */
    
    //FILE *f = fopen("9_test.txt", "r");
    FILE *f = fopen("9_snowflake_rna.txt", "r");

    char line[1000];
    char line2[1000];
    char seqss[1100][6][7];
    int seqi = 0;
    while (fgets(line, sizeof(line), f) != NULL) {
	fgets(line, sizeof(line), f); // bases
	fgets(line2, sizeof(line2), f); // loops

	int snowi = 0;
	int start = -1;
	for (int i = 1; line[i] != '\n'; i++) {
	    if (line2[i-1] == '(' && line2[i] == '(') {
		start = i+1;
	    }
	    if (line2[i-1] == ')' && line2[i] == ')') {
		line[i-1] = 0;
		strcpy(seqss[seqi][snowi], line+start);
		snowi++;
	    }
	}
	seqi++;
    }

    for (int i = 0; i < seqi; i++) {
	printf("## i=%d: '%s' '%s' '%s' '%s' '%s' '%s'\n",
	       i, seqss[i][0], seqss[i][1], seqss[i][2],
	       seqss[i][3], seqss[i][4], seqss[i][5]);
    }

    int parent[1100*6];
    for (int i = 0; i < seqi; i++) {
	for (int is = 0; is < 6; is++) {
	    parent[i*6+is] = i*6+is;
	}
    }

    int conns = 0;
    for (int i = 0; i < seqi; i++) {
	for (int is = 0; is < 6; is++) {
	    char seq1[7];
	    strcpy(seq1, seqss[i][is]);
	    for (int k = 0; k < 6/2; k++) {
		char tmp = seq1[k];
		seq1[k] = seq1[6-1-k];
		seq1[6-1-k] = tmp;
	    }
	    for (int j = i+1; j < seqi; j++) {
		for (int js = 0; js < 6; js++) {
		    int same = 1;
		    for (int k = 0; k < 6; k++) {
			char c1 = seq1[k];
			char c2 = seqss[j][js][k];
			if (!(((c1 == 'A' && c2 == 'U') || (c1 == 'U' && c2 == 'A'))
			      || ((c1 == 'G' && c2 == 'C') || (c1 == 'C' && c2 == 'G'))
			      || ((c1 == 'G' && c2 == 'U') || (c1 == 'U' && c2 == 'G'))))
			    same = 0;
		    }
		    if (same) {
			conns++;
			printf("##1 %d/%d == %d/%d, %s == %s\n", i, is, j, js, seqss[i][is], seqss[j][js]);
			//parent[find(parent, i*6+is)] = parent[find(parent, j*6+js)];
			parent[find(parent, i*6+is)] = find(parent, j*6+js);
		    }
		}
	    }
	}
    }
    printf("## conns=%d\n", conns);

    int sets[1100];
    int setsi = 0;
    for (int i = 0; i < seqi; i++) {
	for (int is = 0; is < 6; is++) {
	    //printf("##2 %d/%d = %d = %d = %d\n", i, is, i*6+is, parent[i*6+is], find(parent, i*6+is));
	    printf("##2 %d/%d = %d\n", i, is, find(parent, i*6+is));
	}
    }
    for (int i = 0; i < seqi; i++) {
	for (int is = 0; is < 6; is++) {
	    int id = i*6+is;
	    int idp = find(parent, id);
	    if (idp != id) {
		for (int k = 0; k <= setsi; k++) {
		    if (k == setsi) { sets[setsi++] = idp; break; }
		    if (sets[k] == idp) break;
		}
	    }
	}
    }

    int totalbreaks = 0;
    printf("## sets=%d\n", setsi);
    for (int s = 0; s < setsi; s++) {
	int id = sets[s];
	int size = 0;
	int ids[1100];
	int idi = 0;
	for (int i = 0; i < seqi; i++) {
	    for (int is = 0; is < 6; is++) {
		if (find(parent, i*6+is) == id) {
		    ids[idi++] = i*6+is;
		    size++;
		}
	    }
	}
	printf("## s=%d id=%d size=%d\n", s, id, size);

	int minbreaks = 999;
	long onoffslen = 1 << size;
	for (long onoffs = 0; onoffs < onoffslen; onoffs++) {
	    int conns = 0;
	    int breaks = 0;
	    for (int i = 0; i < idi; i++) {
		if (onoffs & (1<<i)) { breaks++; continue; }
		for (int j = i+1; j < idi; j++) {
		    if (onoffs & (1<<j)) continue;
		    int id1 = ids[i];
		    int id2 = ids[j];
		    /* printf("##2 '%s' '%s' = %d\n", seqss[id1/6][id1%6], seqss[id2/6][id2%6], */
		    /* 	   is_kissing(seqss[id1/6][id1%6], seqss[id2/6][id2%6])); */
		    if (is_kissing(seqss[id1/6][id1%6], seqss[id2/6][id2%6])) conns++;
		}
	    }
	    //printf("## onoffs=%ld, conns=%d, breaks=%d\n", onoffs, conns, breaks);
	    if (conns > 0) continue;
	    minbreaks = MIN(minbreaks, breaks);
	}
	totalbreaks += minbreaks;
    }
    printf("=%d\n", totalbreaks);
    // 112 correct
}

