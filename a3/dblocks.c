#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <math.h>

long computeOverheadBlocks(long diskblocks) {
	//CODE HERE!
	
	// offset 12 diskblocks
	diskblocks -= 12;

	// if no more diskblocks, return 0 overhead
	if (diskblocks <= 0) return 0;

	// otherwise, there are more, create overhead count
	long overhead_count = 0;

	// divide diskblocks by 2048 to get overhead needed.
	overhead_count = diskblocks / 2048;
	// 1 overhead per 2048 diskblocks
	long remaining = diskblocks / 2048;

	// if there are additional diskblocks, add an overhead count for them
	if (diskblocks % 2048) {
		// add ot hoverhead count to give  apointer to these remaining.
		overhead_count++;
		// add to number of disk blocks remaining
		remaining++;
	}

	diskblocks = remaining;

	// otherwise, keep going
	// offset by 1 diskblock that doesn't get a pointer
	diskblocks -= 1;

	// if no diskblocks remaining, return overhead
	if (diskblocks <= 0) return overhead_count;

	// divide again into double indirect
	overhead_count += diskblocks / 2048;
	remaining = diskblocks / 2048;

	if (diskblocks % 2048) {
		overhead_count++;
		remaining++;
	}

	diskblocks = remaining;
	diskblocks--;

	if (diskblocks <= 0) return overhead_count;
	
	// divide again into triple indirect
	overhead_count += diskblocks / 2048;
	remaining = diskblocks / 2048;

	if (diskblocks % 2048) {
		overhead_count++;
		remaining++;
	}

	// if remaining disk blocks is more than 1, ggs too much
	if (remaining > 1) return -1;
	// js return
	return overhead_count;
}

int main(int argc, char *argv[]) {
	if (argc != 2) {
		printf("Usage: diskblocks <file size in KBs>\n");
		return -1;
	}

	//input file size is in KB.. 
	long filesize = atol(argv[1]);
	long diskblocks = filesize / 8;
	if (filesize % 8) 
		diskblocks++;
	//Alternate approach is to use ceil(). diskblocks = ceil(filesize / 8.0);

	printf("%ld %ld\n", diskblocks, computeOverheadBlocks(diskblocks));
}
