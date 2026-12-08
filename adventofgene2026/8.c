// https://adventofgene.com/2026/day-08.html
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    //FILE *f = fopen("8_test.txt", "r");
    FILE *f = fopen("8_nose_lineages.txt", "r");
    char line[1024];
    fgets(line, sizeof(line), f);
    int divisions = atoi(line);
    int size = 1 << (divisions/2);
    printf("## d=%d size=%d\n", divisions, size);

    char *grid0 = malloc(size*size);
    char *grid1 = malloc(size*size);
    for (int y = 0; y < size; y++) {
	for (int x = 0;x < size; x++) {
	    grid0[y*size+x] = '.';
	    grid1[y*size+x] = '.';
	}
    }
    while (fgets(line, sizeof(line), f) != NULL) {
	line[strlen(line)-1] = 0;
	int x1 = 0;
	int x2 = size;
	int y1 = 0;
	int y2 = size;
	for (int i = 1; line[i]; i++) {
	    char c = line[i];
	    if (c == 'l') { x2 -= (x2-x1)/2; }
	    if (c == 'r') { x1 += (x2-x1)/2; }
	    if (c == 'v') { y1 += (y2-y1)/2; }
	    if (c == 'd') { y2 -= (y2-y1)/2; }
	}
	printf("## '%s' x=%d..%d y=%d..%d\n", line, x1, x2, y1, y2);
	for (int y = y1; y < y2; y++)
	    for (int x = x1; x < x2; x++)
		grid0[y*size+x] = '#';
    }

    for (int y = 0; y < size; y++) {
	for (int x = 0; x < size; x++) {
	    printf("%c", grid0[y*size+x]);
	}
	printf("\n");
    }
    printf("\n");

    int bads = 0;
    for (int y = 0; y < size; y++) {
	for (int x = 0; x < size/2; x++) {
	    if (grid0[y*size+x] != grid0[y*size+(size-1-x)]) bads++;
	}
    }

    printf("=%d\n", bads);
    // 27 correct
}
