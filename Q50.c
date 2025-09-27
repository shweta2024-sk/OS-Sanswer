Write the simulation program to implement demand paging and show the page scheduling 
and total number of page faults for the following given page reference string. Give input n=3 as 
the number of memory frames. 
Reference String : 12,15,12,18,6,8,11,12,19,12,6,8,12,15,19,8 
Implement OPT 

#include <stdio.h>

#define MAX_FRAMES 10
#define MAX_REF 100

// Check if page is present in frames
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
    int index = -1;

    for (int i = 0; i < n; i++) {
        int j;
        for (j = currentIndex; j < refLen; j++) {
            if (frames[i] == refString[j]) {
                if (j > farthest) {
                    farthest = j;
                    index = i;
                }
                break;
            }
        }
        // If the page is never used again, replace it immediately
        if (j == refLen) {
            return i;
        }
    }
    // If all pages will be used, replace the one with farthest usage
    if (index == -1) {
        // Default to first frame if none found
        return 0;
    }
    return index;
}

int main() {
    int n = 3; // Number of frames

    int refString[] = {12,15,12,18,6,8,11,12,19,12,6,8,12,15,19,8};
    int refLen = sizeof(refString) / sizeof(refString[0]);

    int frames[MAX_FRAMES];
    int pageFaults = 0;

    // Initialize frames as empty (-1)
    for (int i = 0; i < n; i++) {
        frames[i] = -1;
    }

    printf("Reference String: ");
    for (int i = 0; i < refLen; i++) {
        printf("%d ", refString[i]);
    }
    printf("\n\n");

    printf("Page replacement process (Frame contents after each reference):\n");
    printf("--------------------------------------------------------------\n");

    for (int i = 0; i < refLen; i++) {
        int currentPage = refString[i];

        if (isPagePresent(frames, n, currentPage)) {
            // No page fault
            printf("Page %d --> No Page Fault: [", currentPage);
            for (int j = 0; j < n; j++) {
                if (frames[j] != -1) printf("%d", frames[j]);
                else printf("-");
                if (j != n - 1) printf(" ");
            }
            printf("]\n");
        } else {
            // Page fault occurs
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
                // Put page in empty frame
                frames[emptyIndex] = currentPage;
            } else {
                // Replace a page using OPT algorithm
                int replaceIndex = findOptimalPage(frames, n, refString, refLen, i + 1);
                frames[replaceIndex] = currentPage;
            }

            printf("Page %d --> Page Fault: [", currentPage);
            for (int j = 0; j < n; j++) {
                if (frames[j] != -1) printf("%d", frames[j]);
                else printf("-");
                if (j != n - 1) printf(" ");
            }
            printf("]\n");
        }
    }

    printf("\nTotal number of page faults = %d\n", pageFaults);

    return 0;
}
