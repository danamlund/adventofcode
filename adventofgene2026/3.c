// https://adventofgene.com/2026/day-03.html
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

int pairs(char a, char b) {
    if (a == 'A' && b == 'U') return true;
    if (a == 'U' && b == 'A') return true;
    if (a == 'G' && b == 'C') return true;
    if (a == 'C' && b == 'G') return true;
    if (a == 'G' && b == 'U') return true;
    if (a == 'U' && b == 'G') return true;
    return false;
}

int main() {
    char line[10000];
    char *snowflakes[100];
    int snowflakesi = 0;

    FILE *f1 = fopen("3_snowflakes.txt", "r");
    while (fgets(line, sizeof(line), f1) != NULL) {
	line[strlen(line)-1] = 0;
	snowflakes[snowflakesi++] = strdup(line);
    }

    /* for (int i = 0; i < snowflakesi; i++) { */
    /* 	printf("## '%s'\n", snowflakes[i]); */
    /* } */
    
    //FILE *f2 = fopen("3_test1.fasta", "r");
    FILE *f2 = fopen("3_fridge_tubes.fasta", "r");

    int seens = 0;
    while (fgets(line, sizeof(line), f2) != NULL) {
	if (line[0] == '>') continue;
	int len = strlen(line)-1;
	line[len] = 0;
	strcpy(line+len+1, line+1);
	line[len] = line[0];

	int is_snowflake = false;
	for (int i = 0; i < len; i++) {
	    for (int j = 0; j < snowflakesi; j++) {
		if (strlen(snowflakes[j]) != len) continue;
		char stack[200];
		int stacki = 0;
		is_snowflake = true;
		for (int k = 0; k < len; k++) {
		    char pat = snowflakes[j][k];
		    char sym = line[i+k];
		    if (pat == '.') ;
		    else if (pat == '(') {
			stack[stacki++] = sym;
		    }
		    else if (pat == ')') {
			if (!pairs(sym, stack[stacki-1])) {
			    is_snowflake = false;
			    break;
			}
			stacki--;
		    }
		}
		if (is_snowflake) break;
	    }
	    if (is_snowflake) break;
	}
	if (is_snowflake) seens++;
    }
	
    printf("= %d\n", seens);
    // 460 correct
}
