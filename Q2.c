//Write the simulation program to implement demand paging and show the page scheduling 
and total number of page faults for the following given page reference string. Give input n=3 as 
the number of memory frames. 
Reference String :3, 4, 5, 6, 3, 4, 7, 3, 4, 5, 6, 7, 2, 4, 6 
Implement FIFO 

#include <stdio.h>
#include <stdbool.h>

#define MAX_REF 100

int main() {
    int frames[3];
    int n = 3; // Number of frames
    int page_faults = 0;
    int ref_string[] = {3, 4, 5, 6, 3, 4, 7, 3, 4, 5, 6, 7, 2, 4, 6};
    int ref_len = sizeof(ref_string) / sizeof(ref_string[0]);
    int i, j, k, pos = 0;
    bool found;

    // Initialize frames to -1 (empty)
    for (i = 0; i < n; i++) {
        frames[i] = -1;
    }

    printf("Page reference string simulation with FIFO page replacement:\n");
    printf("Frame status after each page reference:\n");

    for (i = 0; i < ref_len; i++) {
        found = false;
        // Check if page is already in frames (page hit)
        for (j = 0; j < n; j++) {
            if (frames[j] == ref_string[i]) {
                found = true;
                break;
            }
        }

        if (!found) {
            // Page fault occurs
            frames[pos] = ref_string[i];
            pos = (pos + 1) % n;
            page_faults++;
        }

        // Print frame status after this reference
        printf("After referencing %d: ", ref_string[i]);
        for (k = 0; k < n; k++) {
            if (frames[k] == -1)
                printf("- ");
            else
                printf("%d ", frames[k]);
        }
        printf("\n");
    }

    printf("Total number of page faults = %d\n", page_faults);

    return 0;
}
