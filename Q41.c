2 Write the simulation program to implement demand paging and show the page scheduling 
and total number of page faults for the following given page reference string. Give input n =3 as 
the number of memory frames. 
Reference String : 0, 2, 1, 6, 4, 0, 1, 0, 3, 1, 2, 1 
Implement FIFO 

#include <stdio.h>

#define MAX_FRAMES 3
#define REF_LENGTH 12

int main() {
    int frames[MAX_FRAMES];
    int reference_string[REF_LENGTH] = {0, 2, 1, 6, 4, 0, 1, 0, 3, 1, 2, 1};
    int page_faults = 0;
    int i, j;
    int pointer = 0;  // Points to the oldest frame for FIFO replacement
    int frame_count = 0;

    // Initialize frames to -1 indicating empty
    for(i = 0; i < MAX_FRAMES; i++) {
        frames[i] = -1;
    }

    printf("Page Reference String: ");
    for(i = 0; i < REF_LENGTH; i++) {
        printf("%d ", reference_string[i]);
    }
    printf("\n\n");

    printf("Frame status after each page reference:\n");

    for(i = 0; i < REF_LENGTH; i++) {
        int current_page = reference_string[i];
        int found = 0;

        // Check if current page is already in frame
        for(j = 0; j < frame_count; j++) {
            if(frames[j] == current_page) {
                found = 1;
                break;
            }
        }

        if(!found) {
            // Page fault occurs
            page_faults++;

            if(frame_count < MAX_FRAMES) {
                // Fill empty frame
                frames[frame_count] = current_page;
                frame_count++;
            } else {
                // Replace the oldest page (FIFO)
                frames[pointer] = current_page;
                pointer = (pointer + 1) % MAX_FRAMES;
            }
        }

        // Print current frames
        printf("After referencing %d: ", current_page);
        for(j = 0; j < frame_count; j++) {
            printf("%d ", frames[j]);
        }
        printf("\n");
    }

    printf("\nTotal Page Faults: %d\n", page_faults);

    return 0;
}
