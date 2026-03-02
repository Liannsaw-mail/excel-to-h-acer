import pandas as pd
import re

INPUT = "PS5028_InfoBlock.xlsx"
OUTPUT = "info_block_common.h"
TEMPLATE = "info_blk.h"
SHEET = "Infoblock"
HEADER_ROW = 4

# Load excel
df = pd.read_excel(INPUT, sheet_name=SHEET, header=HEADER_ROW)

# Normalize column names (strip + collapse spaces)
df.columns = [str(c).strip() for c in df.columns]

# Helper to safely get cell
def cell(row, name):
    if name not in row or pd.isna(row[name]):
        return ""
    return str(row[name]).strip()

# Helper to combine multi-line text into single line
def combine_to_single_line(text):
    if not text:
        return ""
    # Replace newlines with spaces and collapse multiple spaces
    text = text.replace('\r\n', ' ').replace('\n', ' ')
    text = re.sub(r'\s+', ' ', text)  # Collapse multiple spaces
    return text.strip()

# Helper to format comment fields with optional description
def format_comment(offset, length, bv, bc, cv, bm, fm, desc):
    base = f"{offset},{length},{bv},{bc},{cv},{bm},{fm}"
    if desc:
        return f"{base},{desc}"
    return base

# Function to detect if a description indicates bitfield
def is_bitfield_description(desc):
    """Check if description indicates this is a bitfield union"""
    if not desc:
        return False
    
    desc_lower = desc.lower()
    # Check for bitfield indicators
    bitfield_patterns = [
        r'bit\s*\d+\s*[:=]\s*\w+',  # "Bit 0 : something" or "Bit 0 = something"
        r'bit\s*\d+\s*-\s*\d+\s*[:=]\s*\w+',  # "Bit 0-7 : something"
        r'bits?\s*\d+\.\.\d+\s*[:=]\s*\w+',  # "Bits 0..7 : RSV"
        r'bit\s*\d+\s+[^\s]+',  # "Bit 0 something"
    ]
    
    for pattern in bitfield_patterns:
        if re.search(pattern, desc_lower):
            return True
    
    return False

# Function to parse bitfield from description
def parse_bitfield(desc, field_name):
    """Parse bitfield structure from description"""
    if not desc:
        return None
    
    # Clean up description for parsing
    desc_clean = desc.replace('\n', ' ').replace('\r', ' ')
    
    # Pattern 1: "Bit 0 : if_1_nvme_else_sata Bit 1..7 : RSV"
    # Pattern 2: "Bit 0 : en_abort_wr_after_wp Bit 1 : en_dummy_wr_after_wp Bit 2 : en_used_gpio_to_cfg_wp Bit 3..7 : RSV"
    bit_matches = re.findall(r'Bit\s+(\d+)(?:\.\.(\d+))?\s*[:=]\s*([^\s\.]+)', desc_clean, re.IGNORECASE)
    
    bits = []
    
    for match in bit_matches:
        if match[1]:  # Has range (e.g., 1..7)
            start_bit = int(match[0])
            end_bit = int(match[1])
            bit_name = match[2]
            
            # Handle RSV/Reserved
            if bit_name.lower() in ['rsv', 'reserved']:
                for bit in range(start_bit, end_bit + 1):
                    bits.append((bit, f"rsv"))
            else:
                # For now, just add the first bit with the name
                bits.append((start_bit, bit_name))
                # Mark remaining bits as rsv
                for bit in range(start_bit + 1, end_bit + 1):
                    bits.append((bit, f"rsv"))
        else:  # Single bit
            bits.append((int(match[0]), match[2]))
    
    # If no matches with the first pattern, try alternative pattern
    if not bits:
        # Alternative pattern: "Bit 0: tcg_opal_2"
        alt_matches = re.findall(r'Bit\s+(\d+)\s*[:=]\s*([^\s,]+)', desc_clean, re.IGNORECASE)
        for match in alt_matches:
            bits.append((int(match[0]), match[1]))
    
    # Sort by bit number
    bits.sort(key=lambda x: x[0])
    
    return bits

# Group data by Sector Type
sector_types = {}
current_sector = None
current_rows = []

for _, r in df.iterrows():
    # Check if this row has a Sector Type
    sector_type = cell(r, "Sector Type")
    
    if sector_type:
        # Save previous sector if exists
        if current_sector and current_rows:
            sector_types[current_sector] = current_rows.copy()
        
        # Start new sector
        current_sector = sector_type
        current_rows = [r]
    elif current_sector:
        # Continue adding to current sector
        current_rows.append(r)

# Add the last sector
if current_sector and current_rows:
    sector_types[current_sector] = current_rows

# Build sector rows keyed by struct name
sector_rows = {}
rows_by_offset = {}
rows_by_name = {}
rows_offset_index = {}
for sector_name, rows in sector_types.items():
    struct_name = sector_name.replace(" ", "_").upper()
    items = []
    name_map = {}
    for r in rows:
        if "Offset" not in df.columns or pd.isna(r["Offset"]):
            continue
        offset = int(float(r["Offset"]))
        length = int(float(r["Length"])) if not pd.isna(r["Length"]) else 1
        bv = cell(r, "Default Value")
        bc = cell(r, "Modify Value")
        cv = cell(r, "Change Valid")
        bm = cell(r, "Temporary Mask")
        fm = cell(r, "Final Mask")
        desc_text = cell(r, "Descriptions")
        desc = combine_to_single_line(desc_text) if desc_text else ""
        # Build name map for this struct (Param Name / FW Define)
        def add_name_key(name):
            if not name:
                return
            key = re.sub(r'[^a-z0-9]+', '', name.lower())
            if key and key not in name_map:
                name_map[key] = {
                    "offset": offset,
                    "length": length,
                    "bv": bv,
                    "bc": bc,
                    "cv": cv,
                    "bm": bm,
                    "fm": fm,
                    "desc": desc
                }
        pn = cell(r, "Param Name")
        fw = cell(r, "FW Define")
        add_name_key(pn)
        add_name_key(re.sub(r"\[.*?\]", "", pn))
        add_name_key(fw)
        # Also add stripped NVME prefix variant
        if fw.lower().startswith("nvme"):
            add_name_key(fw[4:])
        name_key = ""
        if pn:
            name_key = re.sub(r'[^a-z0-9]+', '', pn.lower())
        elif fw:
            name_key = re.sub(r'[^a-z0-9]+', '', fw.lower())
        items.append({
            "offset": offset,
            "length": length,
            "bv": bv,
            "bc": bc,
            "cv": cv,
            "bm": bm,
            "fm": fm,
            "desc": desc,
            "name_key": name_key
        })
        rows_by_offset.setdefault(offset, []).append({
            "offset": offset,
            "length": length,
            "bv": bv,
            "bc": bc,
            "cv": cv,
            "bm": bm,
            "fm": fm,
            "desc": desc,
            "name_key": name_key
        })
    # Sort by offset for deterministic consumption
    items.sort(key=lambda x: x["offset"])
    sector_rows[struct_name] = items
    rows_by_name[struct_name] = name_map
    rows_offset_index[struct_name] = {item["offset"]: idx for idx, item in enumerate(items)}

# Also include rows that aren't captured under a Sector Type (useful for missing sectors)
for _, r in df.iterrows():
    if "Offset" not in df.columns or pd.isna(r["Offset"]):
        continue
    offset = int(float(r["Offset"]))
    length = int(float(r["Length"])) if not pd.isna(r["Length"]) else 1
    bv = cell(r, "Default Value")
    bc = cell(r, "Modify Value")
    cv = cell(r, "Change Valid")
    bm = cell(r, "Temporary Mask")
    fm = cell(r, "Final Mask")
    desc_text = cell(r, "Descriptions")
    desc = combine_to_single_line(desc_text) if desc_text else ""
    name_key = ""
    pn = cell(r, "Param Name")
    fw = cell(r, "FW Define")
    if pn:
        name_key = re.sub(r'[^a-z0-9]+', '', pn.lower())
    elif fw:
        name_key = re.sub(r'[^a-z0-9]+', '', fw.lower())
    rows_by_offset.setdefault(offset, []).append({
        "offset": offset,
        "length": length,
        "bv": bv,
        "bc": bc,
        "cv": cv,
        "bm": bm,
        "fm": fm,
        "desc": desc,
        "name_key": name_key
    })

def type_size(typ):
    return {
        "U8": 1,
        "U16": 2,
        "U32": 4,
        "U64": 8,
    }.get(typ)

def consume_rows(rows, start_idx, size_bytes):
    if start_idx >= len(rows):
        return [], start_idx
    if size_bytes is None:
        return [rows[start_idx]], start_idx + 1
    total = 0
    idx = start_idx
    while idx < len(rows) and total < size_bytes:
        total += rows[idx]["length"]
        idx += 1
    return rows[start_idx:idx], idx

def attach_comments(line, rows, row_idx, size_bytes):
    consumed, next_idx = consume_rows(rows, row_idx, size_bytes)
    if not consumed:
        return line, [], row_idx
    first = consumed[0]
    comment = format_comment(first["offset"], first["length"], first["bv"], first["bc"], first["cv"], first["bm"], first["fm"], first["desc"])
    if line.rstrip().endswith(";"):
        line_out = line.rstrip() + f"   // {comment}\n"
    else:
        line_out = line
    extra_lines = []
    for item in consumed[1:]:
        comment = format_comment(item["offset"], item["length"], item["bv"], item["bc"], item["cv"], item["bm"], item["fm"], item["desc"])
        extra_lines.append(f"                     // {comment}\n")
    return line_out, extra_lines, next_idx

def find_base_offset(struct_name):
    # Prefer Sector Type base if present
    if struct_name in sector_rows and sector_rows[struct_name]:
        return sector_rows[struct_name][0]["offset"]
    # Infer from struct name like SECTOR_5
    m = re.search(r"sector_(\d+)", struct_name, re.IGNORECASE)
    if m:
        return int(m.group(1)) * 512
    return None

def attach_comments_by_offset(line, abs_offset, size_bytes, elem_size, elem_count):
    rows = rows_by_offset.get(abs_offset, [])
    # Advance by size_bytes if known, otherwise by Excel row length if present
    if size_bytes is not None:
        next_offset = abs_offset + size_bytes
    elif rows:
        next_offset = abs_offset + rows[0]["length"]
    else:
        next_offset = abs_offset
    if not rows:
        return line, [], next_offset
    first = rows[0]
    if size_bytes is None:
        size_bytes = first["length"]
    comment = format_comment(first["offset"], first["length"], first["bv"], first["bc"], first["cv"], first["bm"], first["fm"], first["desc"])
    if line.rstrip().endswith(";"):
        line_out = line.rstrip() + f"   // {comment}\n"
    else:
        line_out = line
    extra_lines = []
    if elem_count and elem_size and elem_count > 1:
        for i in range(1, elem_count):
            off = abs_offset + i * elem_size
            rlist = rows_by_offset.get(off, [])
            if not rlist:
                continue
            item = rlist[0]
            comment = format_comment(item["offset"], item["length"], item["bv"], item["bc"], item["cv"], item["bm"], item["fm"], item["desc"])
            extra_lines.append(f"                     // {comment}\n")
    return line_out, extra_lines, next_offset

def attach_comments_by_name(struct_name, line, field_name, elem_size, elem_count):
    name_map = rows_by_name.get(struct_name, {})
    key = re.sub(r'[^a-z0-9]+', '', field_name.lower())
    row = name_map.get(key)
    if not row:
        return None, None, None
    comment = format_comment(row["offset"], row["length"], row["bv"], row["bc"], row["cv"], row["bm"], row["fm"], row["desc"])
    line_out = line.rstrip() + f"   // {comment}\n" if line.rstrip().endswith(";") else line
    extra_lines = []
    if elem_count and elem_size and elem_count > 1:
        for i in range(1, elem_count):
            off = row["offset"] + i * elem_size
            rlist = rows_by_offset.get(off, [])
            if not rlist:
                continue
            item = rlist[0]
            comment = format_comment(item["offset"], item["length"], item["bv"], item["bc"], item["cv"], item["bm"], item["fm"], item["desc"])
            extra_lines.append(f"                     // {comment}\n")
    return line_out, extra_lines, row

def attach_comments_by_offset_name(line, abs_offset, field_name, size_bytes, elem_size, elem_count):
    rows = rows_by_offset.get(abs_offset, [])
    if not rows:
        return None, None
    field_key = re.sub(r'[^a-z0-9]+', '', field_name.lower())
    row = rows[0]
    # Only attach if Excel row has no name or matches field name
    if row.get("name_key") and row.get("name_key") != field_key:
        return None, None
    if size_bytes is None:
        size_bytes = row["length"]
    comment = format_comment(row["offset"], row["length"], row["bv"], row["bc"], row["cv"], row["bm"], row["fm"], row["desc"])
    line_out = line.rstrip() + f"   // {comment}\n" if line.rstrip().endswith(";") else line
    extra_lines = []
    if elem_count and elem_size and elem_count > 1:
        for i in range(1, elem_count):
            off = abs_offset + i * elem_size
            rlist = rows_by_offset.get(off, [])
            if not rlist:
                continue
            item = rlist[0]
            comment = format_comment(item["offset"], item["length"], item["bv"], item["bc"], item["cv"], item["bm"], item["fm"], item["desc"])
            extra_lines.append(f"                     // {comment}\n")
    return line_out, extra_lines

NAME_MAP_STRUCTS = {"INFO_BLOCK_NVME_CONFIG0", "INFO_BLOCK_COMMON_CONFIG1"}
def name_key(s):
    return re.sub(r'[^a-z0-9]+', '', s.lower())

with open(TEMPLATE, "r", encoding="utf-8") as src, open(OUTPUT, "w", encoding="utf-8") as out:
    in_struct = False
    current_struct = None
    rows = None
    row_idx = 0
    union_depth = 0
    union_all_type = None
    base_offset = None
    abs_offset = None

    for line in src:
        struct_match = re.match(r"\s*struct\s+(\w+)", line)
        if struct_match:
            current_struct = struct_match.group(1)
            rows = sector_rows.get(current_struct)
            in_struct = rows is not None
            row_idx = 0
            union_depth = 0
            union_all_type = None
            base_offset = find_base_offset(current_struct)
            abs_offset = base_offset

        if in_struct:
            if re.match(r"\s*union\b", line):
                union_depth += 1
                union_all_type = None
            if union_depth > 0:
                m_all = re.match(r"\s*(U8|U16|U32|U64)\s+all\s*;", line)
                if m_all:
                    union_all_type = m_all.group(1)
                m_union_end = re.match(r"\s*}\s*(\w+)\s*(?:\[\s*([^\]]+)\s*\])?\s*;", line)
                if m_union_end:
                    elem_size = type_size(union_all_type) if union_all_type else None
                    arr_tok = m_union_end.group(2)
                    elem_count = int(arr_tok) if arr_tok and arr_tok.strip().isdigit() else None
                    size_bytes = elem_size * elem_count if elem_size is not None and elem_count is not None else None
                    field_name = m_union_end.group(1)
                    is_reserved = field_name.lower().startswith("reserved")
                    if current_struct in NAME_MAP_STRUCTS and not is_reserved:
                        line_out, extra, row = attach_comments_by_name(current_struct, line, m_union_end.group(1), elem_size, elem_count)
                        if line_out:
                            out.write(line_out)
                            for extra_line in extra:
                                out.write(extra_line)
                            # Advance row_idx to keep alignment for any fallback
                            idx_map = rows_offset_index.get(current_struct, {})
                            start_idx = idx_map.get(row["offset"])
                            if start_idx is not None:
                                adv_bytes = size_bytes
                                if adv_bytes is None and elem_count is not None:
                                    adv_bytes = row["length"] * elem_count
                                _, row_idx = consume_rows(rows, start_idx, adv_bytes)
                                abs_offset = row["offset"] + (adv_bytes if adv_bytes is not None else row["length"])
                        else:
                            # Try sequential attach if next Excel row is unnamed
                            if rows and row_idx < len(rows) and not rows[row_idx].get("name_key"):
                                row_offset = rows[row_idx]["offset"]
                                row_len = rows[row_idx]["length"]
                                line_out, extra, row_idx = attach_comments(line, rows, row_idx, size_bytes)
                                out.write(line_out)
                                for extra_line in extra:
                                    out.write(extra_line)
                                if abs_offset is not None:
                                    adv_bytes = size_bytes if size_bytes is not None else row_len
                                    if adv_bytes:
                                        abs_offset = row_offset + adv_bytes
                            else:
                                out.write(line)
                    else:
                        if current_struct in NAME_MAP_STRUCTS:
                            # For reserved fields, only attach if Excel row is reserved/unnamed
                            if rows and row_idx < len(rows):
                                rk = rows[row_idx].get("name_key", "")
                                ok = (not rk) or rk.startswith("reserved")
                            else:
                                ok = False
                            if ok:
                                row_offset = rows[row_idx]["offset"]
                                row_len = rows[row_idx]["length"]
                                line_out, extra, row_idx = attach_comments(line, rows, row_idx, size_bytes)
                                out.write(line_out)
                                for extra_line in extra:
                                    out.write(extra_line)
                                if abs_offset is not None and row_offset is not None:
                                    adv_bytes = size_bytes if size_bytes is not None else row_len
                                    if adv_bytes:
                                        abs_offset = row_offset + adv_bytes
                            else:
                                out.write(line)
                        else:
                            row_offset = rows[row_idx]["offset"] if rows and row_idx < len(rows) else None
                            row_len = rows[row_idx]["length"] if rows and row_idx < len(rows) else None
                            line_out, extra, row_idx = attach_comments(line, rows, row_idx, size_bytes)
                            out.write(line_out)
                            for extra_line in extra:
                                out.write(extra_line)
                            if current_struct in NAME_MAP_STRUCTS and abs_offset is not None and row_offset is not None:
                                adv_bytes = size_bytes if size_bytes is not None else row_len
                                if adv_bytes:
                                    abs_offset = row_offset + adv_bytes
                    union_depth -= 1
                    continue
            else:
                decl_match = re.match(r"\s*(\w+)\s+(\w+)\s*(?:\[\s*([^\]]+)\s*\])?\s*;\s*$", line)
                if decl_match:
                    typ = decl_match.group(1)
                    arr_len = decl_match.group(3)
                    size = type_size(typ)
                    size_bytes = None
                    elem_size = size
                    elem_count = int(arr_len) if arr_len and str(arr_len).strip().isdigit() else None
                    if size is not None and elem_count is not None:
                        size_bytes = size * elem_count
                    field_name = decl_match.group(2)
                    is_reserved = field_name.lower().startswith("reserved")
                    if current_struct in NAME_MAP_STRUCTS and not is_reserved:
                        line_out, extra, row = attach_comments_by_name(current_struct, line, field_name, elem_size, elem_count)
                        if line_out:
                            out.write(line_out)
                            for extra_line in extra:
                                out.write(extra_line)
                            idx_map = rows_offset_index.get(current_struct, {})
                            start_idx = idx_map.get(row["offset"])
                            if start_idx is not None:
                                adv_bytes = size_bytes
                                if adv_bytes is None and elem_count is not None:
                                    adv_bytes = row["length"] * elem_count
                                _, row_idx = consume_rows(rows, start_idx, adv_bytes)
                                abs_offset = row["offset"] + (adv_bytes if adv_bytes is not None else row["length"])
                        else:
                            if rows and row_idx < len(rows) and not rows[row_idx].get("name_key"):
                                row_offset = rows[row_idx]["offset"]
                                row_len = rows[row_idx]["length"]
                                line_out, extra, row_idx = attach_comments(line, rows, row_idx, size_bytes)
                                out.write(line_out)
                                for extra_line in extra:
                                    out.write(extra_line)
                                if abs_offset is not None:
                                    adv_bytes = size_bytes if size_bytes is not None else row_len
                                    if adv_bytes:
                                        abs_offset = row_offset + adv_bytes
                            else:
                                out.write(line)
                    else:
                        if current_struct in NAME_MAP_STRUCTS:
                            if rows and row_idx < len(rows):
                                rk = rows[row_idx].get("name_key", "")
                                ok = (not rk) or rk.startswith("reserved")
                            else:
                                ok = False
                            if ok:
                                row_offset = rows[row_idx]["offset"]
                                row_len = rows[row_idx]["length"]
                                line_out, extra, row_idx = attach_comments(line, rows, row_idx, size_bytes)
                                out.write(line_out)
                                for extra_line in extra:
                                    out.write(extra_line)
                                if abs_offset is not None and row_offset is not None:
                                    adv_bytes = size_bytes if size_bytes is not None else row_len
                                    if adv_bytes:
                                        abs_offset = row_offset + adv_bytes
                            else:
                                out.write(line)
                        else:
                            row_offset = rows[row_idx]["offset"] if rows and row_idx < len(rows) else None
                            row_len = rows[row_idx]["length"] if rows and row_idx < len(rows) else None
                            line_out, extra, row_idx = attach_comments(line, rows, row_idx, size_bytes)
                            out.write(line_out)
                            for extra_line in extra:
                                out.write(extra_line)
                            if current_struct in NAME_MAP_STRUCTS and abs_offset is not None and row_offset is not None:
                                adv_bytes = size_bytes if size_bytes is not None else row_len
                                if adv_bytes:
                                    abs_offset = row_offset + adv_bytes
                    continue
        elif base_offset is not None:
            if re.match(r"\s*union\b", line):
                union_depth += 1
                union_all_type = None
            if union_depth > 0:
                m_all = re.match(r"\s*(U8|U16|U32|U64)\s+all\s*;", line)
                if m_all:
                    union_all_type = m_all.group(1)
                m_union_end = re.match(r"\s*}\s*(\w+)\s*(?:\[\s*([^\]]+)\s*\])?\s*;", line)
                if m_union_end:
                    elem_size = type_size(union_all_type) if union_all_type else None
                    arr_tok = m_union_end.group(2)
                    elem_count = int(arr_tok) if arr_tok and arr_tok.strip().isdigit() else None
                    size_bytes = elem_size * elem_count if elem_size is not None and elem_count is not None else None
                    line_out, extra, abs_offset = attach_comments_by_offset(line, abs_offset, size_bytes, elem_size, elem_count)
                    out.write(line_out)
                    for extra_line in extra:
                        out.write(extra_line)
                    union_depth -= 1
                    continue
            else:
                decl_match = re.match(r"\s*(\w+)\s+(\w+)\s*(?:\[\s*([^\]]+)\s*\])?\s*;\s*$", line)
                if decl_match:
                    typ = decl_match.group(1)
                    arr_len = decl_match.group(3)
                    size = type_size(typ)
                    size_bytes = None
                    elem_size = size
                    elem_count = int(arr_len) if arr_len and str(arr_len).strip().isdigit() else None
                    if size is not None and elem_count is not None:
                        size_bytes = size * elem_count
                    line_out, extra, abs_offset = attach_comments_by_offset(line, abs_offset, size_bytes, elem_size, elem_count)
                    out.write(line_out)
                    for extra_line in extra:
                        out.write(extra_line)
                    continue

        if (in_struct or base_offset is not None) and union_depth == 0 and re.match(r"\s*};", line):
            in_struct = False
            current_struct = None
            rows = None
            row_idx = 0
            union_depth = 0
            union_all_type = None
            base_offset = None
            abs_offset = None

        out.write(line)

print("Generated", OUTPUT)
