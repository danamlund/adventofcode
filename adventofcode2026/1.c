// https://adventofcode.com/2026/day/1
#include <stdio.h>
#include <stdlib.h>

int compar(const void *a, const void *b) {
    return *(int*)a - *(int*)b;
}

int d1s1() {
    FILE *f = fopen("1_input", "r");
    char line[1024];

    int nums[100000];
    int numi = 0;
    
    while (fgets(line, sizeof(line), f) != NULL) {
	nums[numi++] = atoi(line);
    }

    qsort(nums, numi, sizeof(int), compar);

    int maxnum[3] = {0,0,0};
    int maxlen[3] = {0,0,0};
    
    int curnum = -1;
    int curstart = -1;
    for (int i = 0; i < numi; i++) {
	//printf("## %d\n", nums[i]);
	if (curnum != nums[i]) {
	    int len = i - curstart;
	    for (int j = 0; j < 3; j++) {
		if (len > maxlen[j]) {
		    for (int k = 2; k > j; k--) {
			maxnum[k] = maxnum[k-1];
			maxlen[k] = maxlen[k-1];
		    }
		    maxlen[j] = len;
		    maxnum[j] = curnum;
		    printf("## newmax j=%d len=%d num=%d  maxx=%d %d %d\n",
			   j, len, curnum, maxlen[0], maxlen[1], maxlen[2]);
		    break;
		}
	    }

	    curstart = i;
	    curnum = nums[i];
	}
    }
	
    printf("## %d %d %d\n", maxnum[0], maxnum[1], maxnum[2]);
    printf("=%ld\n", (long) maxnum[0]*maxnum[1]*maxnum[2]);
    // 106907920 too low
    // 329571312 correct
    return 0;
}
int d1s2() {
    FILE *f = fopen("1_input", "r");
    char line[1024];

    int nums[100000];
    int numi = 0;
    
    while (fgets(line, sizeof(line), f) != NULL) {
	nums[numi++] = atoi(line);
    }

    qsort(nums, numi, sizeof(int), compar);

    int maxnum[3] = {0,0,0};
    int maxlen[3] = {999,999,999};
    
    int curnum = -1;
    int curstart = -999;
    for (int i = 0; i < numi; i++) {
	//printf("## %d\n", nums[i]);
	if (curnum != nums[i]) {
	    int len = i - curstart;
	    for (int j = 0; j < 3; j++) {
		if (len < maxlen[j]) {
		    for (int k = 2; k > j; k--) {
			maxnum[k] = maxnum[k-1];
			maxlen[k] = maxlen[k-1];
		    }
		    maxlen[j] = len;
		    maxnum[j] = curnum;
		    printf("## newmax j=%d len=%d num=%d  maxx=%d %d %d\n",
			   j, len, curnum, maxlen[0], maxlen[1], maxlen[2]);
		    break;
		}
	    }

	    curstart = i;
	    curnum = nums[i];
	}
    }
	
    printf("## %d %d %d\n", maxnum[0], maxnum[1], maxnum[2]);
    printf("=%ld\n", (long) maxnum[0]*maxnum[1]*maxnum[2]);
    // 158870400 correct
    return 0;
}
int main() {
    d1s2();
    return 0;
}
