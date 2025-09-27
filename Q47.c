Write the simulation program to implement demand paging and show the page scheduling 
and total number of page faults for the following given page reference string. Give input n =3 as 
the number of memory frames. 
Reference String : 12,15,12,18,6,8,11,12,19,12,6,8,12,15,19,8 
Implement OPT 

#include <stdio.h>

#define MAX_FRAMES 10
#define MAX_REF 100

// Function to check if a page is present in frames
int isPagePresent(int frames[], int n, int page) {
    for (int i = 0; i < n; i++)
        if (frames[i] == page)
            return 1;
    return 0;
}

// Function to find the index of the page to be replaced using OPT algorithm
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

    // If all pages are going to be used, replace the one with farthest usage
    if (index == -1) {
        // If no page is found farthest, replace the first frame by default
        return 0;
    }

    return index;
}

int main() {
    int n = 3;  // Number of frames

    int refString[] = {12,15,12,18,6,8,11,12,19,12,6,8,12,15,19,8};
    int refLen = sizeof(refString)/sizeof(refString[0]);

    int frames[MAX_FRAMES];
    int pageFaults = 0;

    // Initialize frames as empty (-1 means empty)
    for (int i = 0; i < n; i++) {
        frames[i] = -1;
    }

    printf("Reference String: ");
    for (int i = 0; i < refLen; i++)
        printf("%d ", refString[i]);
    printf("\n\n");

    printf("Frame status after each page reference:\n");
    printf("--------------------------------------\n");

    for (int i = 0; i < refLen; i++) {
        int currentPage = refString[i];

        if (isPagePresent(frames, n, currentPage)) {
            // Page already present, no fault
            printf("Page %d --> No page fault: [", currentPage);
            for (int k = 0; k < n; k++) {
                if (frames[k] != -1) printf("%d", frames[k]);
                else printf("-");
                if (k != n-1) printf(" ");
            }
            printf("]\n");
        } else {
            // Page fault occurs
            pageFaults++;

            // Check if there is empty frame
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
                // Replace a page using OPT
                int replaceIndex = findOptimalPage(frames, n, refString, refLen, i+1);
                frames[replaceIndex] = currentPage;
            }

            // Print frame status after page fault
            printf("Page %d --> Page Fault: [", currentPage);
            for (int k = 0; k < n; k++) {
                if (frames[k] != -1) printf("%d", frames[k]);
                else printf("-");
                if (k != n-1) printf(" ");
            }
            printf("]\n");
        }
    }

    printf("\nTotal number of page faults = %d\n", pageFaults);

    return 0;
}
