Write the simulation program to implement demand paging and show the page scheduling 
and total number of page faults for the following given page reference string. Give input n =3 as 
the number of memory frames. 
Reference String : 12,15,12,18,6,8,11,12,19,12,6,8,12,15,19,8 
Implement OPT 

#include <stdio.h>

#define MAX_FRAMES 3
#define MAX_REF 100

// Check if page is present in frames
int isPresent(int frames[], int n, int page) {
    for (int i = 0; i < n; i++) {
        if (frames[i] == page)
            return 1;
    }
    return 0;
}

// Find the index of the page to replace using Optimal algorithm
int findOptimal(int frames[], int n, int ref_str[], int ref_len, int current_index) {
    int farthest = current_index;
    int replace_index = -1;

    for (int i = 0; i < n; i++) {
        int j;
        for (j = current_index; j < ref_len; j++) {
            if (frames[i] == ref_str[j]) {
                if (j > farthest) {
                    farthest = j;
                    replace_index = i;
                }
                break;
            }
        }
        // If a frame is never used again, replace it immediately
        if (j == ref_len) {
            return i;
        }
    }

    if (replace_index == -1) 
        return 0;  // Default replacement if no better found

    return replace_index;
}

int main() {
    int n = MAX_FRAMES;
    int reference_string[] = {12, 15, 12, 18, 6, 8, 11, 12, 19, 12, 6, 8, 12, 15, 19, 8};
    int ref_len = sizeof(reference_string) / sizeof(reference_string[0]);

    int frames[MAX_FRAMES];
    for (int i = 0; i < n; i++) frames[i] = -1;

    int page_faults = 0;

    printf("Page Reference String Processing with OPTIMAL (3 frames):\n");
    printf("Page\tFrames\t\tPage Fault\n");
    printf("-----------------------------------------\n");

    for (int i = 0; i < ref_len; i++) {
        int page = reference_string[i];

        if (isPresent(frames, n, page)) {
            // No page fault
            printf("%d\t", page);
            for (int k = 0; k < n; k++)
                if (frames[k] != -1)
                    printf("%d ", frames[k]);
            printf("\tNo\n");
        } else {
            // Page fault occurs
            page_faults++;

            // Check if empty frame available
            int placed = 0;
            for (int j = 0; j < n; j++) {
                if (frames[j] == -1) {
                    frames[j] = page;
                    placed = 1;
                    break;
                }
            }

            // If no empty frame, replace page using OPT algorithm
            if (!placed) {
                int replace_index = findOptimal(frames, n, reference_string, ref_len, i + 1);
                frames[replace_index] = page;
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
