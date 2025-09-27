Write the simulation program to implement demand paging and show the page scheduling 
and total number of page faults for the following given page reference string. Give input n=3 as 
the number of memory frames. 
Reference String : 7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2 
i. Implement LRU 

def lru_page_replacement(reference_string, frame_size):
    frames = []
    page_faults = 0
    recent_usage = []  # to keep track of page usage order (LRU)

    print(f"Reference String: {reference_string}")
    print(f"Frame Size: {frame_size}\n")

    for page in reference_string:
        if page not in frames:
            page_faults += 1
            if len(frames) < frame_size:
                frames.append(page)
            else:
                # Remove least recently used page
                lru_page = recent_usage.pop(0)
                frames.remove(lru_page)
                frames.append(page)
            print(f"Page {page} caused a page fault. Frames: {frames}")
        else:
            print(f"Page {page} found in frames. Frames: {frames}")

        # Update recent usage list
        if page in recent_usage:
            recent_usage.remove(page)
        recent_usage.append(page)

    print(f"\nTotal Page Faults: {page_faults}")

# Given data
reference_string = [7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2]
frame_size = 3

lru_page_replacement(reference_string, frame_size)
