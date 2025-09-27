Write the simulation program to implement demand paging and show the page scheduling and 
total number of page faults for the following given page reference string. Give input n=3 as the 
number of memory frames. 
Reference String : 12,15,12,18,6,8,11,12,19,12,6,8,12,15,19,8 
Implement OPT

#include <stdio.h>

#define MAX_FRAMES 3
#define MAX_PAGES 100

// Function to check if page is in frame
int isPageInFrame(int frames[], int size, int page) {
    for (int i = 0; i < size; i++) {
        if (frames[i] == page)
            return 1;
    }
    return 0;
}

// Function to find the page to replace using OPT algorithm
int findPageToReplace(int frames[], int n, int pages[], int currIndex, int numPages) {
    int farthest = currIndex;
    int replaceIndex = -1;

    for (int i = 0; i < n; i++) {
        int j;
        for (j = currIndex; j < numPages; j++) {
            if (frames[i] == pages[j]) {
                if (j > farthest) {
                    farthest = j;
                    replaceIndex = i;
                }
                break;
            }
        }
        // If page not found in future, replace this one immediately
        if (j == numPages) {
            return i;
        }
    }

    // If all pages are found in future, replace the one with farthest use
    if (replaceIndex == -1)
        return 0; // Default to first frame

    return replaceIndex;
}

int main() {
    int frames[MAX_FRAMES];
    int n = MAX_FRAMES; // Number of frames
    int page_faults = 0;

    // Given reference string
    int pages[] = {12, 15, 12, 18, 6, 8, 11, 12, 19, 12, 6, 8, 12, 15, 19, 8};
    int numPages = sizeof(pages) / sizeof(pages[0]);

    // Initialize frames to -1 (empty)
    for (int i = 0; i < n; i++) {
        frames[i] = -1;
    }

    printf("Page reference string:\n");
    for (int i = 0; i < numPages; i++) {
        printf("%d ", pages[i]);
    }
    printf("\n\n");

    printf("Page frames status during the simulation:\n");

    for (int i = 0; i < numPages; i++) {
        printf("Page %d: ", pages[i]);

        if (isPageInFrame(frames, n, pages[i])) {
            // Page hit, no replacement
            printf("No page fault. Frames: ");
            for (int k = 0; k < n; k++)
                if(frames[k] != -1) printf("%d ", frames[k]);
            printf("\n");
            continue;
        }

        // Page fault occurs
        page_faults++;

        // Check for empty frame
        int placed = 0;
        for (int j = 0; j < n; j++) {
            if (frames[j] == -1) {
                frames[j] = pages[i];
                placed = 1;
                break;
            }
        }

        if (!placed) {
            // Need to replace a page using OPT
            int replaceIndex = findPageToReplace(frames, n, pages, i + 1, numPages);
            frames[replaceIndex] = pages[i];
        }

        // Print frames after insertion/replacement
        printf("Page fault. Frames: ");
        for (int k = 0; k < n; k++) {
            if (frames[k] != -1)
                printf("%d ", frames[k]);
        }
        printf("\n");
    }

    printf("\nTotal Page Faults = %d\n", page_faults);

    return 0;
}
