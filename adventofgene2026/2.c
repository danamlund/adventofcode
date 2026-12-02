// https://adventofgene.com/2026/day-02.html
#include <stdio.h>
#include <string.h>

int is_xmascandy(char *wreath, int i) {
    for (int j = 0; j < 2; j++) {
	if (j == 1) return 0;
	char c1 = wreath[i+1];
	if (!(c1 == 'A' || c1 == 'C')) continue; // M = A C
	if (!(wreath[i+2] == 'A')) continue; // A = A
	char c3 = wreath[i+3];
	if (!(c3 == 'C' || c3 == 'G')) continue; // S = C or G
	if (!(wreath[i+4] == 'C')) continue; // C
	if (!(wreath[i+5] == 'A')) continue; // A
	// N
	char c7 = wreath[i+7];
	if (!(c7 == 'A' || c7 == 'G' || c7 == 'T')) continue; // D = A or G or T
	char c8 = wreath[i+8];
	if (!(c8 == 'C' || c8 == 'T')) continue; // Y = C or T
	return 1;
    }
}

int main() {
    char wreath[10000];
    FILE *f = fopen("2_wreath.fasta", "r");
    int wreathi = 0;
    char line[1024];
    while (fgets(line, sizeof(line), f) != NULL) {
	if (line[0] == '>') continue;
	int len = strlen(line);
	line[len-1] = 0;
	len--;
	strcpy(wreath + wreathi, line);
	wreathi += len;
    }
    wreath[wreathi] = 0;

    /* strcpy(wreath, "AGTTGGTCACCAGATGGGCATGCTTCGGAAACC"); */
    /* int wreathi = strlen(wreath); */
    strcpy(wreath+wreathi, strdup(wreath));
    printf("## '%s'\n", wreath);

    int cuts[100];
    int cutsi = 0;

    char revcomp[1024];
    for (int k = 0; k < 2; k++) {
	if (k == 1) {
	    printf("##1 '%s'\n", wreath);
	    int len = 0;
	    for (int i = 0; wreath[i]; i++) {
		len = i+1;
		char c = wreath[i];
		if (c == 'A') wreath[i] = 'T';
		else if (c == 'T') wreath[i] = 'A';
		else if (c == 'C') wreath[i] = 'G';
		else if (c == 'G') wreath[i] = 'C';
	    }
	    printf("##2 '%s'\n", wreath);
	    // 6/2 = 3 (0,1,2,3,4,5)
	    // 5/2 = 2.5 (0,1,2,3,4)
	    for (int i = 0; i < len/2; i++) {
		char tmp = wreath[i];
		wreath[i] = wreath[len-1-i];
		wreath[len-1-i] = tmp;
	    }
	    printf("##3 '%s'\n", wreath);
	}
    for (int i = 0; i < wreathi; i++) {
	if (!is_xmascandy(wreath, i)) continue;

	int cut = i;
	if (k == 1) cut = wreathi - i - 9;
// 1234567890123456789
// AGTTGGTCACCAGATGGGCATGCTTCGGAAACC
//       TCACCAGAT	
//                  GCATGCTTC
// 

	for (int j = 0; j <= cutsi; j++) {
	    if (j == cutsi) {
		cuts[cutsi++] = cut;
	    }
	    if (cuts[j] == cut) break;
	}
	char tmp = wreath[i+9];
	wreath[i+9] = 0;
	printf("## i=%d str=%s\n", cut, wreath+i);
	wreath[i+9] = tmp;
    }
      
    }
    
    
    printf("=%d\n", cutsi);
}
