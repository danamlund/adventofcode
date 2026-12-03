// https://adventofcode.com/2026/day/2
#include <stdio.h>
#include <string.h>

int d1() {
    FILE *f = fopen("2.input", "r");
    char line[100000];
    fgets(line, sizeof(line), f);
    int len = strlen(line)-1;
    line[len] = 0;

    char pat[] = "roygbv";
    int patlen = strlen(pat);
    char to_pos[200];
    for (int i = 0; pat[i]; i++) {
	to_pos[pat[i]] = i;
    }

    //strcpy(line, "obbvb");
    //strcpy(line, "roygbv");
    len = strlen(line);
    char cur = 'r';
    int total = 0;
    for (int i = 0; i < len; i++) {
	char next = line[i];
	int steps = to_pos[next] - to_pos[cur];
	if (steps <= 0) steps += patlen;
	//printf("## %c=%d -> %c=%d = %d\n", cur, to_pos[cur], next, to_pos[next], steps);
	total += steps;
	cur = next;
    }
	
    printf("=%d\n", total);
}

int d2() {
    FILE *f = fopen("2.input", "r");
    char line[100000];
    fgets(line, sizeof(line), f);
    int len = strlen(line)-1;
    line[len] = 0;

    char pat[] = "roygbv";
    int patlen = strlen(pat);
    char to_pos[200];
    for (int i = 0; pat[i]; i++) {
	to_pos[pat[i]] = i;
    }

    /* strcpy(line, "rybryb"); */
    /* strcpy(line, "vrvbvg"); */
    len = strlen(line);

    int lefts[200] = {0};
    for (int i = 0; i < len; i++) {
	lefts[to_pos[line[i]]]++;
    }
    
    int cur = to_pos['r'];
    int total = 0;
    for (int i = 0; i < len; i++) {
	for (int k = 0; k < patlen; k++) {
	    int next = (patlen + (cur-k)) % patlen;
	    if (lefts[next] > 0) {
		//printf("## next=%d + %d  i=%d  %s\n", next, patlen-k, i, line);
		lefts[next]--;
		total += patlen-k;
		cur = next;
		break;
	    }
	}
    }
	
    printf("=%d\n", total);
}

int main() {
    d2();
}
