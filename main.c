#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>

void get_mem_usage() {
	FILE *fp = fopen("/proc/meminfo", "r");
	if(fp == NULL) {
		perror("Could not open /proc/meminfo");
		return;
	}

	char label[32];
	long value;
	long total_mem = 0, free_mem=0;

	//we scan the file line by line
	while(fscanf(fp, "%s %ld kB", label, &value) !=EOF) {
		if(strcmp(label, "MemTotal:") == 0) {
			total_mem=value;
		} else if (strcmp(label, "MemFree:") == 0) {
			free_mem = value;
		}
	}
	
	fclose(fp);

	double used_pct = ((double)(total_mem - free_mem) / total_mem * 100);
	printf("RAM Usage: %.2f%%\n", used_pct);
}

int main() {
	while(1) {
		printf("\033[H\033[J"); // clear screen command
		get_mem_usage();
		sleep(1); // Wait 1 second before next  update
	}
	return 0;
}
