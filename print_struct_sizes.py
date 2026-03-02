# import re
# from pathlib import Path

# HEADER_PATH = Path("info_blk_with_comment.h")

# struct_decl_re = re.compile(r"^struct\s+([A-Za-z_][A-Za-z0-9_]*)")
# comment_re = re.compile(r"//\s*([^,]+),\s*([^,]+),")


# def parse_int(s):
#     try:
#         return int(float(str(s).strip()))
#     except Exception:
#         return None


# lines = HEADER_PATH.read_text(encoding="utf-8", errors="replace").splitlines()

# results = []

# current = None
# in_struct = False
# brace_depth = 0
# struct_depth_start = 0
# min_offset = None
# max_end = None
# pending_struct = None

# for line in lines:
#     stripped = line.strip()

#     if not in_struct:
#         # If we previously saw "struct NAME" and now we meet "{"
#         if pending_struct and "{" in line:
#             current = pending_struct
#             pending_struct = None

#             brace_depth += line.count("{") - line.count("}")
#             in_struct = True
#             struct_depth_start = brace_depth
#             min_offset = None
#             max_end = None
#             continue

#         m = struct_decl_re.match(stripped)
#         if m:
#             # store name, but don't require "{" on same line
#             pending_struct = m.group(1)

#             # If "{" on same line, start immediately
#             if "{" in line:
#                 current = pending_struct
#                 pending_struct = None

#                 brace_depth += line.count("{") - line.count("}")
#                 in_struct = True
#                 struct_depth_start = brace_depth
#                 min_offset = None
#                 max_end = None
#             # IMPORTANT: do not continue before updating brace_depth for non-struct lines
#             continue

#         brace_depth += line.count("{") - line.count("}")
#         continue

#     # We are inside a struct
#     # Check for comments with offset information
#     if "//" in line:
#         comment_match = comment_re.search(line)
#         if comment_match:
#             offset_val = parse_int(comment_match.group(1))
#             size_val = parse_int(comment_match.group(2))
#             if offset_val is not None and size_val is not None:
#                 min_offset = offset_val if min_offset is None else min(min_offset, offset_val)
#                 max_end = offset_val + size_val if max_end is None else max(max_end, offset_val + size_val)
#     # Update brace depth and check if we've left the struct
#     brace_depth += line.count("{") - line.count("}")
#     if brace_depth < struct_depth_start:
#         # We've exited the struct
#         if current:
#             if min_offset is None or max_end is None:
#                 start = 0
#                 end = 0
#                 size = 0
#             else:
#                 start = min_offset
#                 end = max_end
#                 size = end - start
#             ok = (size % 512 == 0)
#             status = "OK" if ok else "NOT_512"
#             results.append((current, start, end, size, status))
        
#         current = None
#         in_struct = False
#         min_offset = None
#         max_end = None
#         struct_depth_start = 0

# # Handle file ending mid-struct
# if in_struct and current:
#     if min_offset is None or max_end is None:
#         start = 0
#         end = 0
#         size = 0
#     else:
#         start = min_offset
#         end = max_end
#         size = end - start
#     ok = (size % 512 == 0)
#     status = "OK" if ok else "NOT_512"
#     results.append((current, start, end, size, status))

# # Modified print section - now shows name, size, and status only
# for name, start, end, size, status in results:
#     print(f"{name:<45} {size:<8} {status}")

# print(f"\nTotal structs: {len(results)}")
# print(f"OK structs: {sum(1 for r in results if r[4]=='OK')}")


















# import re
# from pathlib import Path

# HEADER_PATH = Path("info_blk_with_comment.h")

# struct_decl_re = re.compile(r"^struct\s+([A-Za-z_][A-Za-z0-9_]*)")
# # // offset, length, ...
# comment_re = re.compile(r"//\s*([^,]+)\s*,\s*([^,]+)\s*,")  # group1=offset, group2=length


# def parse_int(s):
#     try:
#         return int(float(str(s).strip()))
#     except Exception:
#         return None


# lines = HEADER_PATH.read_text(encoding="utf-8", errors="replace").splitlines()

# results = []

# current = None
# in_struct = False
# brace_depth = 0
# struct_depth_start = 0
# pending_struct = None

# sum_len = 0  # <-- NEW: sum of lengths for current struct

# for line in lines:
#     stripped = line.strip()

#     if not in_struct:
#         # If we previously saw "struct NAME" and now we meet "{"
#         if pending_struct and "{" in line:
#             current = pending_struct
#             pending_struct = None

#             brace_depth += line.count("{") - line.count("}")
#             in_struct = True
#             struct_depth_start = brace_depth
#             sum_len = 0  # reset for this struct
#             continue

#         m = struct_decl_re.match(stripped)
#         if m:
#             pending_struct = m.group(1)

#             # If "{" on same line, start immediately
#             if "{" in line:
#                 current = pending_struct
#                 pending_struct = None

#                 brace_depth += line.count("{") - line.count("}")
#                 in_struct = True
#                 struct_depth_start = brace_depth
#                 sum_len = 0  # reset for this struct
#             continue

#         brace_depth += line.count("{") - line.count("}")
#         continue

#     # ---- We are inside a struct ----
#     if "//" in line:
#         cm = comment_re.search(line)
#         if cm:
#             length_val = parse_int(cm.group(2))  # group(2) = length
#             if length_val is not None:
#                 sum_len += length_val

#     # Update brace depth and check if we've left the struct
#     brace_depth += line.count("{") - line.count("}")
#     if brace_depth < struct_depth_start:
#         # struct ended
#         if current:
#             ok = (sum_len % 512 == 0)
#             status = "OK" if ok else "NOT_512"
#             results.append((current, sum_len, status))

#         current = None
#         in_struct = False
#         struct_depth_start = 0
#         sum_len = 0

# # Handle file ending mid-struct
# if in_struct and current:
#     ok = (sum_len % 512 == 0)
#     status = "OK" if ok else "NOT_512"
#     results.append((current, sum_len, status))

# # Print
# for name, total_len, status in results:
#     print(f"{name:<45} {total_len:<8} {status}")

# print(f"\nTotal structs: {len(results)}")
# print(f"OK structs: {sum(1 for r in results if r[2] == 'OK')}")
















import re
from pathlib import Path

HEADER_PATH = Path("info_blk_with_comment.h")

struct_decl_re = re.compile(r"^struct\s+([A-Za-z_][A-Za-z0-9_]*)")
# Updated regex to capture offset and length, ignoring the rest
comment_re = re.compile(r"//\s*(\d+),\s*(\d+)")


def parse_int(s):
    try:
        return int(float(str(s).strip()))
    except Exception:
        return None


lines = HEADER_PATH.read_text(encoding="utf-8", errors="replace").splitlines()

results = []

current = None
in_struct = False
brace_depth = 0
struct_depth_start = 0
total_length = 0  # Track running total length for current struct
pending_struct = None

for line in lines:
    stripped = line.strip()

    if not in_struct:
        # If we previously saw "struct NAME" and now we meet "{"
        if pending_struct and "{" in line:
            current = pending_struct
            pending_struct = None

            brace_depth += line.count("{") - line.count("}")
            in_struct = True
            struct_depth_start = brace_depth
            total_length = 0  # Reset total length for new struct
            continue

        m = struct_decl_re.match(stripped)
        if m:
            # store name, but don't require "{" on same line
            pending_struct = m.group(1)

            # If "{" on same line, start immediately
            if "{" in line:
                current = pending_struct
                pending_struct = None

                brace_depth += line.count("{") - line.count("}")
                in_struct = True
                struct_depth_start = brace_depth
                total_length = 0  # Reset total length for new struct
            # IMPORTANT: do not continue before updating brace_depth for non-struct lines
            continue

        brace_depth += line.count("{") - line.count("}")
        continue

    # We are inside a struct
    # Check for comments with offset and length information
    if "//" in line:
        comment_match = comment_re.search(line)
        if comment_match:
            length_val = parse_int(comment_match.group(2))  # Get the length (second value)
            if length_val is not None:
                total_length += length_val
    
    # Update brace depth and check if we've left the struct
    brace_depth += line.count("{") - line.count("}")
    if brace_depth < struct_depth_start:
        # We've exited the struct
        if current:
            ok = (total_length % 512 == 0)
            status = "OK" if ok else "NOT_512"
            results.append((current, total_length, status))
        
        current = None
        in_struct = False
        total_length = 0
        struct_depth_start = 0

# Handle file ending mid-struct
if in_struct and current:
    ok = (total_length % 512 == 0)
    status = "OK" if ok else "NOT_512"
    results.append((current, total_length, status))

# Print results - now shows name, total length, and status only
for name, length, status in results:
    print(f"{name:<45} {length:<8} {status}")

print(f"\nTotal structs: {len(results)}")
print(f"OK structs: {sum(1 for r in results if r[2]=='OK')}")