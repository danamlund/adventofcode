// https://adventofgene.com/2026/day-04.html
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include <ctype.h>
#define MIN(a,b) (((a)<(b))?(a):(b))
#define MAX(a,b) (((a)>(b))?(a):(b))

int main() {
    //FILE *f1 = fopen("4_test1.fasta", "r");
    FILE *f1 = fopen("4_protein.fasta", "r");
    char seq[100000];
    int seqi = 0;
    char line[10000];
    while (fgets(line, sizeof(line), f1) != NULL) {
	if (line[0] == '>') continue;
	int linelen = strlen(line)-1;
	line[linelen] = 0;
	strcpy(seq+seqi, line);
	seqi += linelen;
    }
    int seqlen = strlen(seq);

    printf("## seq='%s'\n", seq);

    int sym_weights[200] = {0};
    int glitter = 25;
    
    //FILE *f = fopen("4_test1.txt", "r");
    FILE *f = fopen("4_spectra.txt", "r");
    while (fgets(line, sizeof(line), f) != NULL) {
	if (strcmp(line, "masses") == 0) continue;
	if (strncmp(line, "glitter", strlen("glitter")) == 0) {
	    glitter = atoi(line+strlen("glitter "));
	    fgets(line, sizeof(line), f);
	    break;
	}
	sym_weights[line[0]] = atoi(line+2);
    }

    char outs[1000];
    int outsi = 0;
    while (true) {
	int pstart = 0;
	int pend = 0;
	int precursor = 0;
	int bs[1000];
	int bsi = 0;
	int ys[1000];
	int ysi = 0;
    
	if (fgets(line, sizeof(line), f) == NULL) break;
	sscanf(line, "peptide %d-%d", &pstart, &pend);
	fgets(line, sizeof(line), f);
	sscanf(line, "precursor %d", &precursor);
	fgets(line, sizeof(line), f);
	for (int i = 1; line[i] != '\n'; i++) {
	    if (!isdigit(line[i])) {
		bs[bsi++] = atoi(line+i+1);
	    }
	}
	fgets(line, sizeof(line), f);
	for (int i = 1; line[i] != '\n'; i++) {
	    if (!isdigit(line[i])) {
		ys[ysi++] = atoi(line+i+1);
	    }
	}
	fgets(line, sizeof(line), f);

	int symweight = 19;
	for (int i = pstart-1; i < pend; i++) {
	    symweight += sym_weights[seq[i]];
	}
	int glitters = (precursor - symweight)/glitter;
	printf("##1 precursor=%d sw=%d len=%d=%d..%d\n", precursor, symweight, (pend-pstart-1), pstart, pend);
	//if (glitters >= 1) {
	    printf("## p=%d..%d w=%d b=", pstart, pend, precursor);
	    for (int i = 0; i < bsi; i++) printf("%d, ", bs[i]);
	    printf(" y=");
	    for (int i = 0; i < ysi; i++) printf("%d, ", ys[i]);
	    char tmp = seq[pend];
	    seq[pend] = 0;
	    printf(" seq=%s glits=%d\n", seq+pstart-1, glitters);
	    seq[pend] = tmp;

	if (glitters >= 1) {
	    int pos_is[10000] = {0};
	    int pos_isnot[10000] = {0};
	    int pos_minglits[10000];
	    int pos_maxglits[10000];
	    for (int i = 0; i < seqlen; i++) {
		pos_minglits[i] = 99;
		pos_maxglits[i] = -1;
	    }
	    for (int i = pstart-1+1; i < pend; i++) {
		int fbseen = 0;
		for (int fb = 0; fb <= 1; fb++) {
		    char a[100];
		    int start, end;
		    if (fb == 0) {
			start = pstart-1;
			end = start+i-pstart+1;
		    } else {
			start = i;
			end = start+pend-i;
		    }
		    memmove(a, seq+start, end-start);
		    a[end-start] = 0;
		    int weight = fb == 0 ? 1 : 19;
		    for (int j = 0; a[j]; j++) {
			weight += sym_weights[a[j]];
		    }
		    int *expecteds = fb == 0 ? bs : ys;
		    int expectedsi = fb == 0 ? bsi : ysi;
		    int state = 99;
		    int posglits = 99;
		    for (int j = 0; j < expectedsi; j++) {
			/* printf("#### j=%d wg=%d ex=%d  foo=%d %d %d\n", j, weight, expecteds[j], */
			/*        (expecteds[j]-weight), (expecteds[j]-weight) / 25, glitters); */
			if ((expecteds[j]-weight) % 25 == 0) {
			    int tmp = (expecteds[j]-weight) / 25;
			    if (tmp >= 0 && tmp <= glitters)
				posglits = tmp;
			}
			if (expecteds[j] == weight) {
			    state = -1; // is not glitter
			    break;
			} else if (expecteds[j] == weight+25) {
			    state = 1; // is glitter
			    break;
			}
		    }
		    if (state != 99) {
			fbseen = 1;
			for (int j = pstart-1; j < pend; j++) {
			    if (j >= start && j < end)
				if (state == 1) pos_is[j] = 1;
			        else pos_isnot[j] = 1;
			    else
				if (state == -1) pos_is[j] = 1;
			        else pos_isnot[j] = 1;
			}
		    }
		    if (posglits != 99) {
			for (int j = pstart-1; j < pend; j++) {
			    int glits = (j >= start && j < end) ? posglits : glitters-posglits;
			    pos_minglits[j] = MIN(pos_minglits[j], glits);
			    pos_maxglits[j] = MAX(pos_maxglits[j], glits);
			}
		    }
		    printf("## i=%d fb=%d '%s' w=%d state=%d posglits=%d\n", i, fb, a, weight, state, posglits);
		}
		if (!fbseen) printf("## arghfoo\n");
	    }
	    int glitsleft= glitters;
	    for (int i = pstart-1; i < pend; i++) {
		printf("## pos=%d, char=%c is=%d isnot=%d minmax=%d..%d\n", i, seq[i],
		       pos_is[i], pos_isnot[i],pos_minglits[i],  pos_maxglits[i]);
		if (pos_is[i] && !pos_isnot[i]) {
		    //outs[outsi++] = seq[i];
		}

		if (i > pstart-1 && pos_minglits[i] != pos_minglits[i-1]) {
		    if (pos_minglits[i] > pos_minglits[i-1])
			outs[outsi++] = seq[i];
		    if (pos_minglits[i] < pos_minglits[i-1])
			outs[outsi++] = seq[i-1];
		    printf("## FOUND GLiT %c\n", outs[outsi-1]);
		    glitsleft--;
		    i++;
		}
	    }
	    if (glitsleft != 0) printf("## missing %d/%d glits\n", glitsleft, glitters);
	} else {
	    printf("## skip, %d\n", (precursor-symweight));
	}
    }
    outs[outsi] = 0;
    printf("=%s\n", outs);
}
