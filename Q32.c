Write the simulation program to implement demand paging and show the page scheduling 
and total number of page faults for the following given page reference string. Give input n as the 
number of memory frames. 
Reference String: 0, 2, 1, 6, 4, 0, 1, 0, 3, 1, 2, 1 
 
Implement FIFO 

#include <stdio.h>
#include <stdbool.h>

#define MAX_REF 12

int main() {
    int n; // Number of frames
    int frames[20];  // Assume max 20 frames for safety
    int ref_string[MAX_REF] = {0, 2, 1, 6, 4, 0, 1, 0, 3, 1, 2, 1};
    int i, j, k;
    int page_faults = 0;
    int next_replace = 0;  // FIFO pointer
    
    printf("Enter number of memory frames: ");
    scanf("%d", &n);

    // Initialize frames to -1 (empty)
    for (i = 0; i < n; i++) {
        frames[i] = -1;
    }

    printf("\nPage Reference String: ");
    for (i = 0; i < MAX_REF; i++) {
        printf("%d ", ref_string[i]);
    }
    printf("\n\n");

    printf("Step\tPage\tFrames\n");
    printf("-------------------------\n");

    for (i = 0; i < MAX_REF; i++) {
        int page = ref_string[i];
        bool hit = false;

        // Check if page is already in frame (hit)
        for (j = 0; j < n; j++) {
            if (frames[j] == page) {
                hit = true;
                break;
            }
        }

        if (!hit) {
            // Page fault occurs
            frames[next_replace] = page;
            next_replace = (next_replace + 1) % n;
            page_faults++;
        }

        // Print current step info
        printf("%2d\t %d\t", i+1, page);
        for (k = 0; k < n; k++) {
            if (frames[k] == -1) printf("- ");
            else printf("%d ", frames[k]);
        }
        if (hit) printf(" (Hit)\n");
        else printf(" (Page Fault)\n");
    }

    printf("\nTotal Page Faults = %d\n", page_faults);

    return 0;
}
