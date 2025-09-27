Write the simulation program to implement demand paging and show the page scheduling 
and total number of page faults for the following given page reference string. Give input n as the 
number of memory frames. 
Reference String: 7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2 
i. Implement LRU 

#include <stdio.h>
#include <stdlib.h>

#define MAX_FRAMES 10
#define MAX_REF 100

// Function to check if a page is present in frames
int isPresent(int frames[], int n, int page) {
    for (int i = 0; i < n; i++) {
        if (frames[i] == page)
            return 1;
    }
    return 0;
}

// Find the index of the least recently used page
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

    // Initialize frames and time arrays
    for (int i = 0; i < n; i++) {
        frames[i] = -1;  // -1 indicates empty frame
        time[i] = 0;
    }

    int page_faults = 0;
    int timer = 0;

    printf("\nPage Reference String Processing with LRU:\n");
    printf("Page\tFrames\t\tPage Fault\n");
    printf("-----------------------------------------\n");

    for (int i = 0; i < ref_len; i++) {
        int page = reference_string[i];
        timer++;

        if (isPresent(frames, n, page)) {
            // Update time since page is accessed now
            for (int j = 0; j < n; j++) {
                if (frames[j] == page) {
                    time[j] = timer;
                    break;
                }
            }
            // No page fault
            printf("%d\t", page);
            for (int k = 0; k < n; k++)
                if (frames[k] != -1)
                    printf("%d ", frames[k]);
            printf("\tNo\n");
        } else {
            // Page fault occurs
            page_faults++;

            // Check if there is empty frame
            int placed = 0;
            for (int j = 0; j < n; j++) {
                if (frames[j] == -1) {
                    frames[j] = page;
                    time[j] = timer;
                    placed = 1;
                    break;
                }
            }

            // If no empty frame, replace LRU page
            if (!placed) {
                int lru_index = findLRU(time, n);
                frames[lru_index] = page;
                time[lru_index] = timer;
            }

            printf("%d\t", page);
            for (int k = 0; k < n; k++)
                if (frames[k] != -1)
                    printf("%d ", frames[k]);
            printf("\tYes\n");
        }
    }

    printf("\nTotal Page Faults = %d\n", page_faults);

    return 0;
}
