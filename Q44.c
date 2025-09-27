 Write the simulation program to implement demand paging and show the page scheduling 
and total number of page faults for the following given page reference string. Give input n as the 
number of memory frames. 
Reference String :7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2 
Implement LRU 

def lru_page_replacement(pages, n):
    frames = []
    page_faults = 0

    # For tracking last used indices of pages in frames
    last_used = {}

    print(f"Number of frames: {n}")
    print(f"Page Reference String: {pages}\n")

    for i, page in enumerate(pages):
        if page not in frames:
            # Page fault occurs
            page_faults += 1

            if len(frames) < n:
                frames.append(page)
            else:
                # Find least recently used page
                lru_page = min(last_used, key=last_used.get)
                lru_index = frames.index(lru_page)
                frames[lru_index] = page

        # Update last used time for this page
        last_used[page] = i

        print(f"After referencing page {page}: Frames = {frames}")

    print(f"\nTotal Page Faults: {page_faults}")

# Inputs
n = int(input("Enter number of memory frames: "))
pages = [7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2]

lru_page_replacement(pages, n)
