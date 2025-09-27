2 Write the simulation program to implement demand paging and show the page scheduling 
and total number of page faults for the following given page reference string. Give input n as the 
number of memory frames. 
Reference String :3, 4, 5, 6, 3, 4, 7, 3, 4, 5, 6, 7, 2, 4, 6 
Implement FIFO 

#include <stdio.h>

int main() {
    int n, frames[10], ref_len;
    int reference_string[] = {3,4,5,6,3,4,7,3,4,5,6,7,2,4,6};
    ref_len = sizeof(reference_string)/sizeof(reference_string[0]);

    printf("Enter number of memory frames: ");
    scanf("%d", &n);

    int page_faults = 0, index = 0;
    int frame_count = 0;

    printf("\nPage Reference String Processing with FIFO:\n");
    for (int i = 0; i < ref_len; i++) {
        int page = reference_string[i];
        int found = 0;

        // Check if page is already in frames
        for (int j = 0; j < frame_count; j++) {
            if (frames[j] == page) {
                found = 1;
                break;
            }
        }

        if (!found) {
            // Page fault occurs
            if (frame_count < n) {
                frames[frame_count++] = page;
            } else {
                frames[index] = page;
                index = (index + 1) % n;
            }
            page_faults++;

            printf("Page %d caused a page fault. Frames: ", page);
            for (int k = 0; k < frame_count; k++)
                printf("%d ", frames[k]);
            printf("\n");
        } else {
            printf("Page %d found in frame. No page fault.\n", page);
        }
    }

    printf("\nTotal Page Faults: %d\n", page_faults);

    return 0;
}
