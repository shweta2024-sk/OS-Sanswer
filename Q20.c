 Write the simulation program using FCFS. The arrival time and first CPU bursts of different 
jobs should be input to the system. Assume the fixed I/O waiting time (2 units). The next CPU 
burst should be generated using random function. The output should give the Gantt chart, 
Turnaround Time and Waiting time for each process and average times 

#include <stdio.h>
#include <stdlib.h>

#define MAX_FRAMES 10
#define MAX_REF 100

// Function to check if page is present in frames
int isPresent(int frames[], int n, int page) {
    for (int i = 0; i < n; i++)
        if (frames[i] == page)
            return 1;
    return 0;
}

// Find the LRU page index
int findLRU(int time[], int n) {
    int min = time[0], pos = 0;
    for (int i = 1; i < n; i++) {
        if (time[i] < min) {
            min = time[i];
            pos = i;
        }
    }
    return pos;
}

int main() {
    int n, frames[MAX_FRAMES], time[MAX_FRAMES];
    int reference_string[] = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2};
    int ref_len = sizeof(reference_string) / sizeof(reference_string[0]);

    printf("Enter number of memory frames: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++)
        frames[i] = -1;

    int page_faults = 0;
    int timer = 0;

    printf("\nPage Reference String Processing with LRU:\n");

    for (int i = 0; i < ref_len; i++) {
        int page = reference_string[i];
        timer++;

        if (isPresent(frames, n, page)) {
            // Update recent time for this page
            for (int j = 0; j < n; j++) {
                if (frames[j] == page)
                    time[j] = timer;
            }
            printf("Page %d found in frame. No page fault.\n", page);
        } else {
            // Page fault
            page_faults++;

            // Find empty frame
            int placed = 0;
            for (int j = 0; j < n; j++) {
                if (frames[j] == -1) {
                    frames[j] = page;
                    time[j] = timer;
                    placed = 1;
                    break;
                }
            }

            // If no empty frame, replace LRU
            if (!placed) {
                int lru_index = findLRU(time, n);
                printf("Page %d replaced page %d.\n", page, frames[lru_index]);
                frames[lru_index] = page;
                time[lru_index] = timer;
            }

            // Print current frames
            printf("Page %d caused a page fault. Frames: ", page);
            for (int k = 0; k < n; k++)
                printf("%d ", frames[k]);
            printf("\n");
        }
    }

    printf("\nTotal Page Faults: %d\n", page_faults);

    return 0;
}
