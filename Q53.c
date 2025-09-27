 Write the simulation program to implement demand paging and show the page scheduling 
and total number of page faults for the following given page reference string. Give input n as 
the number of memory frames. 
Reference String : 12,15,12,18,6,8,11,12,19,12,6,8,12,15,19,8 
Implement OPT

#include <stdio.h>

#define MAX_FRAMES 20
#define MAX_REF 100

// Check if a page is present in frames
int isPagePresent(int frames[], int n, int page) {
    for (int i = 0; i < n; i++) {
        if (frames[i] == page)
            return 1;
    }
    return 0;
}

// Find the page to replace using OPT algorithm
int findOptimalPage(int frames[], int n, int refString[], int refLen, int currentIndex) {
    int farthest = currentIndex;
    int replaceIndex = -1;

    for (int i = 0; i < n; i++) {
        int j;
        for (j = currentIndex; j < refLen; j++) {
            if (frames[i] == refString[j]) {
                if (j > farthest) {
                    farthest = j;
                    replaceIndex = i;
                }
                break;
            }
        }
        // If page is never used again, replace it immediately
        if (j == refLen) {
            return i;
        }
    }

    if (replaceIndex == -1) {
        // If all pages are going to be used soon, replace first frame by default
        return 0;
    }
    return replaceIndex;
}

int main() {
    int n; // number of frames

    // Given page reference string
    int refString[] = {12,15,12,18,6,8,11,12,19,12,6,8,12,15,19,8};
    int refLen = sizeof(refString) / sizeof(refString[0]);

    printf("Enter number of memory frames: ");
    scanf("%d", &n);

    int frames[MAX_FRAMES];
    int pageFaults = 0;

    // Initialize frames to -1 indicating empty
    for (int i = 0; i < n; i++)
        frames[i] = -1;

    printf("\nPage Reference String: ");
    for (int i = 0; i < refLen; i++)
        printf("%d ", refString[i]);
    printf("\n\n");

    printf("Page Replacement Process:\n");
    printf("--------------------------\n");

    for (int i = 0; i < refLen; i++) {
        int currentPage = refString[i];

        if (isPagePresent(frames, n, currentPage)) {
            // No page fault
            printf("Page %d --> No Page Fault: [", currentPage);
        } else {
            // Page fault
            pageFaults++;

            // Check for empty frame
            int emptyIndex = -1;
            for (int j = 0; j < n; j++) {
                if (frames[j] == -1) {
                    emptyIndex = j;
                    break;
                }
            }

            if (emptyIndex != -1) {
                // Place page in empty frame
                frames[emptyIndex] = currentPage;
            } else {
                // Replace page using OPT algorithm
                int replaceIndex = findOptimalPage(frames, n, refString, refLen, i + 1);
                frames[replaceIndex] = currentPage;
            }

            printf("Page %d --> Page Fault: [", currentPage);
        }

        // Print current frame status
        for (int k = 0; k < n; k++) {
            if (frames[k] != -1)
                printf("%d", frames[k]);
            else
                printf("-");
            if (k != n - 1) printf(" ");
        }
        printf("]\n");
    }

    printf("\nTotal Page Faults = %d\n", pageFaults);

    return 0;
}
