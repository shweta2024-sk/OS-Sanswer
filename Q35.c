 Write the simulation program to implement demand paging and show the page 
scheduling and total number of page faults for the following given page reference string. 
Give input n as the number of memory frames. 
Reference String : 12,15,12,18,6,8,11,12,19,12,6,8,12,15,19,8 
Implement OPT

def find_optimal_page(frames, ref_str, index):
    farthest = index
    replace_index = -1
    for i in range(len(frames)):
        j = index
        while j < len(ref_str):
            if frames[i] == ref_str[j]:
                if j > farthest:
                    farthest = j
                    replace_index = i
                break
            j += 1
        # If page not found in future, best to replace it
        if j == len(ref_str):
            return i
    return replace_index if replace_index != -1 else 0

def demand_paging_OPT(frames_count, reference_string):
    frames = []
    page_faults = 0

    print(f"Number of frames: {frames_count}")
    print("Reference String:", reference_string)
    print("\nPage Replacement Process:\n")

    for i in range(len(reference_string)):
        page = reference_string[i]

        if page in frames:
            # No page fault
            print(f"Page {page} -> No page fault. Frames: {frames}")
        else:
            page_faults += 1
            if len(frames) < frames_count:
                # Still free frames
                frames.append(page)
                print(f"Page {page} -> Page fault, inserted. Frames: {frames}")
            else:
                # Need to replace using OPT
                replace_index = find_optimal_page(frames, reference_string, i+1)
                replaced_page = frames[replace_index]
                frames[replace_index] = page
                print(f"Page {page} -> Page fault, replaced page {replaced_page}. Frames: {frames}")

    print(f"\nTotal Page Faults: {page_faults}")

# Input
frames_count = int(input("Enter number of frames: "))
reference_string = [12,15,12,18,6,8,11,12,19,12,6,8,12,15,19,8]

demand_paging_OPT(frames_count, reference_string)
