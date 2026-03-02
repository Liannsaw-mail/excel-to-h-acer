import os
import re
import copy
import sys
import argparse
import tkinter as tk
from tkinter import ttk, filedialog, messagebox

APP_TITLE = "Info Block Editor"

COLUMNS = [
    ("Type", "Param Type", 90),
    ("Name", "Param Name", 200),
    ("Offset", "Offset", 90),
    ("Len", "Length", 70),
    ("BV", "BV", 100),
    ("BC", "BC", 100),
    ("CV", "CV", 90),
    ("BM", "BM(temp mask)", 120),
    ("FM", "FinalMask", 110),
    ("Final", "Final Value", 130),
    ("Desc", "Description", 360),
]
EDITABLE = {"BV", "BC", "BM"}

COMMENT_MIN_FIELDS = 7
HEX_RE = re.compile(r"^0x[0-9a-fA-F]+$")
IDENT_RE = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")


def split_comment_parts(comment_raw):
    return comment_raw.split(",")


def parse_comment(comment_raw):
    parts_raw = split_comment_parts(comment_raw)
    parts_trim = [p.strip() for p in parts_raw]
    if len(parts_trim) < COMMENT_MIN_FIELDS:
        return None

    offset, length, bv, bc, cv, bm, fm = parts_trim[:7]
    desc = ",".join(parts_trim[7:]).strip() if len(parts_trim) > 7 else ""

    return {
        "Offset": offset,
        "Len": length,
        "BV": bv,
        "BC": bc,
        "CV": cv,
        "BM": bm,
        "FM": fm,
        "Desc": desc,
        "Final": "",
        "_parts_raw": parts_raw,
        "_parts_trim": parts_trim,
    }


def parse_length(length_text):
    try:
        return int(str(length_text).strip(), 10)
    except Exception:
        return None


def parse_int_any(text):
    try:
        return int(str(text).strip(), 0)
    except Exception:
        return None


def validate_hex_value(value_text, length_bytes):
    if not HEX_RE.match(value_text):
        return False, "Value must be hex like 0x1A or 0x00."
    try:
        value = int(value_text, 16)
    except Exception:
        return False, "Invalid hex value."
    if length_bytes is None or length_bytes <= 0:
        return False, "Invalid length."
    max_value = (1 << (length_bytes * 8)) - 1
    if value > max_value:
        return False, f"Value exceeds length ({length_bytes} byte(s))."
    return True, ""


def encode_value_bytes(value_text, length_bytes, byteorder):
    value_text = str(value_text).strip()
    value_int = int(value_text, 16)

    # HQ format expands 1-byte literals (e.g. 0xFF, 0x08) across multi-byte fields.
    hex_part = value_text[2:] if value_text.lower().startswith("0x") else value_text
    if length_bytes > 1 and len(hex_part) <= 2:
        return bytes([value_int & 0xFF]) * length_bytes

    return value_int.to_bytes(length_bytes, byteorder=byteorder, signed=False)


def replace_token_preserving_ws(raw_token, new_value):
    m = re.match(r"^(\s*)(.*?)(\s*)$", raw_token)
    if not m:
        return new_value
    return f"{m.group(1)}{new_value}{m.group(3)}"


def extract_param_from_decl(field_decl):
    if not field_decl:
        return "", ""
    m = re.search(r"\b([A-Za-z_][A-Za-z0-9_]*)\s+([A-Za-z_][A-Za-z0-9_]*(?:\[\s*\d+\s*\])?)\s*;", field_decl)
    if not m:
        return "", ""
    return m.group(1), m.group(2)


def calc_final_value(bv, bc, bm, fm, length_bytes):
    try:
        bv_i = int(bv, 16)
        bc_i = int(bc, 16)
        bm_i = int(bm, 16)
    except Exception:
        return None

    mask = (1 << (length_bytes * 8)) - 1
    tmp = (bv_i & (~bm_i & mask)) | (bc_i & bm_i)

    try:
        fm_i = int(fm, 16)
        final = (tmp & fm_i) | (bv_i & (~fm_i & mask))
    except Exception:
        final = tmp

    return final & mask


def format_hex_value(value_int, length_bytes, endian_mode):
    if value_int is None:
        return ""
    if length_bytes <= 0:
        return ""
    raw = value_int.to_bytes(length_bytes, byteorder="little", signed=False)
    if endian_mode == "Big":
        raw = raw[::-1]
    return "0x" + raw.hex()


def copy_rows(rows):
    return copy.deepcopy(rows)


def parse_header_rows(path):
    try:
        with open(path, "r", newline="") as f:
            lines = f.readlines()
    except Exception as exc:
        return None, f"Failed to read input: {exc}"

    rows = []
    last_decl = ""
    for i, line in enumerate(lines):
        if "//" not in line:
            continue
        prefix, comment = line.split("//", 1)
        comment_raw = comment.rstrip("\r\n")
        parsed = parse_comment(comment_raw)
        if not parsed:
            continue
        field = prefix.strip()
        if field:
            last_decl = field
        display_decl = field if field else last_decl
        param_type, param_name = extract_param_from_decl(display_decl)
        if not param_type and display_decl:
            param_name = display_decl

        row = {
            "Type": param_type,
            "Name": param_name,
            **parsed,
            "_line_index": i,
        }
        rows.append(row)

    return rows, None


def cli_main(argv):
    parser = argparse.ArgumentParser(description="Info Block Editor CLI")
    parser.add_argument("--input", required=True, help="Path to .h file")
    parser.add_argument("--output", help="Path to output .bin (required for single variant, ignored for variant=all)")
    parser.add_argument("--variant", choices=["bv", "bc", "bm", "final", "all"], 
                       default="all", help="Value variant(s) to generate")
    parser.add_argument("--endian", default="little", choices=["little", "big"], 
                       help="Byte order")
    parser.add_argument("--size", type=int, default=None, 
                       help="Total bytes to output")
    parser.add_argument("--output-dir", default=".", 
                       help="Output directory for multiple files (when variant=all)")

    args = parser.parse_args(argv)
    
    # Validate arguments
    if args.variant != "all" and not args.output:
        parser.error("--output is required when variant is not 'all'")
    
    if args.variant == "all" and args.output:
        print("WARNING: --output ignored when variant=all, using --output-dir instead")

    rows, err = parse_header_rows(args.input)
    if err:
        print(f"ERROR: {err}")
        return 1

    max_end = 0
    for row in rows:
        offset = parse_int_any(row.get("Offset", ""))
        length = parse_length(row.get("Len", ""))
        if offset is None or length is None:
            print("ERROR: Invalid offset/length in header.")
            return 2
        if offset + length > max_end:
            max_end = offset + length

    base_size = max_end
    if base_size is None or base_size < 0:
        print("ERROR: Invalid size.")
        return 3

    # Define variants to process
    if args.variant == "all":
        variants = ["bv", "bc", "bm"]
    else:
        variants = [args.variant]
    
    for variant in variants:
        # Generate output filename
        if args.variant == "all":
            output_file = os.path.join(args.output_dir, f"{variant}.bin")
        else:
            output_file = args.output
        
        # Create output directory if needed
        output_dir = os.path.dirname(output_file)
        if output_dir and not os.path.exists(output_dir):
            os.makedirs(output_dir, exist_ok=True)
        
        # Generate binary data
        if args.size is not None:
            total_size = args.size
        else:
            total_size = base_size if variant in {"bv", "final"} else (base_size * 2)

        default_byte = 0xFF if variant == "bm" else 0x00
        data = bytearray([default_byte] * total_size)
        
        for row in rows:
            offset = parse_int_any(row.get("Offset", ""))
            length = parse_length(row.get("Len", ""))
            
            if offset is None or length is None:
                print("ERROR: Invalid offset/length in header.")
                return 2
            if length <= 0:
                continue
            required_end = offset + length
            if variant in {"bc", "bm"}:
                required_end = max(required_end, offset + base_size + length)

            if required_end > total_size:
                print(f"ERROR: Row exceeds output size in variant {variant}")
                return 4
            
            if variant == "bv":
                value_text = row.get("BV", "")
            elif variant == "bc":
                value_text = row.get("BC", "")
            elif variant == "bm":
                value_text = row.get("BM", "")
            else:  # final
                bv = row.get("BV", "")
                bc = row.get("BC", "")
                bm = row.get("BM", "")
                fm = row.get("FM", "")
                
                if not (HEX_RE.match(bv) and HEX_RE.match(bc) and HEX_RE.match(bm)):
                    continue
                if fm and not HEX_RE.match(fm):
                    continue
                
                final_int = calc_final_value(bv, bc, bm, fm if fm else "0xFF", length)
                if final_int is None:
                    continue
                value_int = final_int
            
            if variant != "final":
                if not value_text:
                    continue
                ok, msg = validate_hex_value(value_text, length)
                if not ok:
                    print(f"ERROR in variant {variant}: {msg}")
                    return 5
                value_int = int(value_text, 16)
            
            try:
                if variant == "final":
                    b = value_int.to_bytes(length, byteorder=args.endian, signed=False)
                else:
                    b = encode_value_bytes(value_text, length, args.endian)
            except Exception:
                print(f"ERROR: Failed to convert value to bytes in variant {variant}")
                return 6

            data[offset:offset + length] = b

            if variant == "bc":
                cv_text = row.get("CV", "")
                if cv_text:
                    ok, msg = validate_hex_value(cv_text, length)
                    if not ok:
                        print(f"ERROR in variant {variant}: {msg}")
                        return 5
                    try:
                        cv_bytes = encode_value_bytes(cv_text, length, args.endian)
                    except Exception:
                        print(f"ERROR: Failed to convert CV to bytes in variant {variant}")
                        return 6
                    data[offset + base_size:offset + base_size + length] = cv_bytes

            elif variant == "bm":
                fm_text = row.get("FM", "")
                if fm_text:
                    ok, msg = validate_hex_value(fm_text, length)
                    if not ok:
                        print(f"ERROR in variant {variant}: {msg}")
                        return 5
                    try:
                        fm_bytes = encode_value_bytes(fm_text, length, args.endian)
                    except Exception:
                        print(f"ERROR: Failed to convert FM to bytes in variant {variant}")
                        return 6
                    data[offset + base_size:offset + base_size + length] = fm_bytes
        
        try:
            with open(output_file, "wb") as f:
                f.write(data)
            print(f"OK: wrote {output_file} ({len(data)} bytes)")
        except Exception as exc:
            print(f"ERROR: Failed to write output {output_file}: {exc}")
            return 7
    
    return 0


class InfoBlockEditor(tk.Tk):
    def __init__(self):
        super().__init__()
        self.title(APP_TITLE)
        self.geometry("1360x740")

        self.file_path = None
        self.lines = []
        self.rows = []
        self.item_to_index = {}
        self.last_decl = ""
        self.deleted_line_indices = set()

        self.endian_mode = tk.StringVar(value="Little")

        self.undo_stack = []
        self.redo_stack = []
        self.dirty = False

        self._build_ui()

    def _build_ui(self):
        top = ttk.Frame(self, padding=8)
        top.pack(fill=tk.X)

        ttk.Button(top, text="Open .h", command=self.open_file).pack(side=tk.LEFT)
        ttk.Button(top, text="Reload", command=self.reload_file).pack(side=tk.LEFT, padx=(6, 0))
        ttk.Button(top, text="Save", command=self.save_file).pack(side=tk.LEFT, padx=(20, 0))
        ttk.Button(top, text="Save As...", command=self.save_as).pack(side=tk.LEFT, padx=(6, 0))

        ttk.Button(top, text="Undo", command=self.undo).pack(side=tk.LEFT, padx=(20, 0))
        ttk.Button(top, text="Redo", command=self.redo).pack(side=tk.LEFT, padx=(6, 0))

        ttk.Label(top, text="Endian:").pack(side=tk.LEFT, padx=(20, 4))
        endian_combo = ttk.Combobox(top, textvariable=self.endian_mode, values=["Little", "Big"], state="readonly", width=8)
        endian_combo.pack(side=tk.LEFT)
        endian_combo.bind("<<ComboboxSelected>>", lambda _e: self._refresh_tree())

        self.status = ttk.Label(top, text="No file loaded")
        self.status.pack(side=tk.LEFT, padx=(12, 0))

        frame = ttk.Frame(self)
        frame.pack(fill=tk.BOTH, expand=True, padx=8, pady=8)

        self.tree = ttk.Treeview(frame, columns=[c[0] for c in COLUMNS], show="headings")
        for key, title, width in COLUMNS:
            self.tree.heading(key, text=title)
            self.tree.column(key, width=width, anchor=tk.W)

        vsb = ttk.Scrollbar(frame, orient="vertical", command=self.tree.yview)
        hsb = ttk.Scrollbar(frame, orient="horizontal", command=self.tree.xview)
        self.tree.configure(yscroll=vsb.set, xscroll=hsb.set)

        self.tree.grid(row=0, column=0, sticky="nsew")
        vsb.grid(row=0, column=1, sticky="ns")
        hsb.grid(row=1, column=0, sticky="ew")

        frame.rowconfigure(0, weight=1)
        frame.columnconfigure(0, weight=1)

        self.tree.bind("<Double-1>", self._on_double_click)
        self.tree.bind("<Button-3>", self._on_right_click)

        self.menu = tk.Menu(self, tearoff=0)
        self.menu.add_command(label="Add parameter above", command=lambda: self.add_parameter_prompt("above"))
        self.menu.add_command(label="Add parameter below", command=lambda: self.add_parameter_prompt("below"))
        self.menu.add_command(label="Delete selected row", command=self.delete_selected)

        self.bind_all("<Control-z>", lambda _e: self.undo())
        self.bind_all("<Control-y>", lambda _e: self.redo())

    def set_status(self, text):
        self.status.configure(text=text)

    def set_dirty(self, is_dirty):
        self.dirty = is_dirty
        self._update_title()

    def _update_title(self):
        name = os.path.basename(self.file_path) if self.file_path else "Untitled"
        suffix = "*" if self.dirty else ""
        self.title(f"{APP_TITLE} - {name}{suffix}")

    def push_undo(self):
        snapshot = {
            "rows": copy_rows(self.rows),
            "deleted": set(self.deleted_line_indices),
        }
        self.undo_stack.append(snapshot)
        self.redo_stack.clear()

    def apply_snapshot(self, snapshot):
        self.rows = copy_rows(snapshot.get("rows", []))
        self.deleted_line_indices = set(snapshot.get("deleted", set()))
        self.recalculate_offsets()
        self._refresh_tree()
        self.set_dirty(True)

    def undo(self):
        if not self.undo_stack:
            return
        snapshot = self.undo_stack.pop()
        redo_snapshot = {
            "rows": copy_rows(self.rows),
            "deleted": set(self.deleted_line_indices),
        }
        self.redo_stack.append(redo_snapshot)
        self.apply_snapshot(snapshot)

    def redo(self):
        if not self.redo_stack:
            return
        snapshot = self.redo_stack.pop()
        undo_snapshot = {
            "rows": copy_rows(self.rows),
            "deleted": set(self.deleted_line_indices),
        }
        self.undo_stack.append(undo_snapshot)
        self.apply_snapshot(snapshot)

    def open_file(self):
        path = filedialog.askopenfilename(
            title="Select info_block_common.h",
            filetypes=[("Header Files", "*.h"), ("All Files", "*.*")],
        )
        if not path:
            return
        self.load_file(path)

    def reload_file(self):
        if not self.file_path:
            messagebox.showinfo(APP_TITLE, "No file loaded.")
            return
        self.load_file(self.file_path)

    def load_file(self, path):
        try:
            with open(path, "r", newline="") as f:
                self.lines = f.readlines()
        except Exception as exc:
            messagebox.showerror(APP_TITLE, f"Failed to read file:\n{exc}")
            return

        self.file_path = path
        self.rows = []
        self.item_to_index = {}
        self.deleted_line_indices = set()
        self.undo_stack = []
        self.redo_stack = []
        self.set_dirty(False)

        self.last_decl = ""
        for i, line in enumerate(self.lines):
            if "//" not in line:
                continue
            prefix, comment = line.split("//", 1)
            comment_raw = comment.rstrip("\r\n")
            parsed = parse_comment(comment_raw)
            if not parsed:
                continue
            field = prefix.strip()
            if field:
                self.last_decl = field
            display_decl = field if field else self.last_decl
            param_type, param_name = extract_param_from_decl(display_decl)
            if not param_type and display_decl:
                param_name = display_decl

            line_ending = ""
            if line.endswith("\r\n"):
                line_ending = "\r\n"
            elif line.endswith("\n"):
                line_ending = "\n"

            row = {
                "Type": param_type,
                "Name": param_name,
                "Offset": "",
                **parsed,
                "_decl": display_decl,
                "_line_index": i,
                "_prefix": prefix,
                "_line_ending": line_ending,
                "_is_new": False,
                "_insert_after": None,
            }
            self.rows.append(row)

        self.recalculate_offsets()
        self._refresh_tree()
        self._update_title()
        self.set_status(f"Loaded: {os.path.basename(path)} ({len(self.rows)} rows)")

    def recalculate_offsets(self):
        offset = 0
        for row in self.rows:
            length_bytes = parse_length(row.get("Len", ""))
            if length_bytes is None or length_bytes <= 0:
                length_bytes = 0
            row["Offset"] = str(offset)
            offset += length_bytes

    def _refresh_tree(self):
        self.tree.delete(*self.tree.get_children())
        self.item_to_index.clear()
        for idx, row in enumerate(self.rows):
            length_bytes = parse_length(row.get("Len", "")) or 0
            final_val = calc_final_value(
                row.get("BV", "0x00"),
                row.get("BC", "0x00"),
                row.get("BM", "0xFF"),
                row.get("FM", "0xFF"),
                length_bytes,
            )
            row["Final"] = format_hex_value(final_val, length_bytes, self.endian_mode.get())
            values = [row.get(key, "") for key, _, _ in COLUMNS]
            item = self.tree.insert("", "end", values=values)
            self.item_to_index[item] = idx

    def _focus_cell(self, item, col_key):
        col_index = next((i for i, c in enumerate(COLUMNS) if c[0] == col_key), None)
        if col_index is None:
            return
        col_id = f"#{col_index + 1}"
        bbox = self.tree.bbox(item, col_id)
        if not bbox:
            return
        x, y, width, height = bbox
        entry = ttk.Entry(self.tree)
        entry.insert(0, "")
        entry.select_range(0, tk.END)
        entry.focus()

        def commit(_event=None):
            new_value = entry.get().strip()
            row_index = self.item_to_index.get(item)
            if row_index is None:
                entry.destroy()
                return
            row = self.rows[row_index]
            length_bytes = parse_length(row.get("Len", ""))
            ok, msg = validate_hex_value(new_value, length_bytes)
            if not ok:
                messagebox.showerror(APP_TITLE, msg)
                return
            self.push_undo()
            self.tree.set(item, col_key, new_value)
            row[col_key] = new_value
            self.recalculate_offsets()
            self._refresh_tree()
            self.set_dirty(True)
            entry.destroy()

        def cancel(_event=None):
            entry.destroy()

        entry.place(x=x, y=y, width=width, height=height)
        entry.bind("<Return>", commit)
        entry.bind("<FocusOut>", commit)
        entry.bind("<Escape>", cancel)

    def _on_double_click(self, event):
        item = self.tree.identify_row(event.y)
        col_id = self.tree.identify_column(event.x)
        if not item or not col_id:
            return

        col_index = int(col_id.replace("#", "")) - 1
        if col_index < 0 or col_index >= len(COLUMNS):
            return
        col_key = COLUMNS[col_index][0]
        if col_key not in EDITABLE:
            return

        x, y, width, height = self.tree.bbox(item, col_id)
        old_value = self.tree.set(item, col_key)

        entry = ttk.Entry(self.tree)
        entry.insert(0, old_value)
        entry.select_range(0, tk.END)
        entry.focus()

        def commit(_event=None):
            new_value = entry.get().strip()
            row_index = self.item_to_index.get(item)
            if row_index is None:
                entry.destroy()
                return
            row = self.rows[row_index]
            length_bytes = parse_length(row.get("Len", ""))
            ok, msg = validate_hex_value(new_value, length_bytes)
            if not ok:
                messagebox.showerror(APP_TITLE, msg)
                return
            self.push_undo()
            self.tree.set(item, col_key, new_value)
            row[col_key] = new_value
            self.recalculate_offsets()
            self._refresh_tree()
            self.set_dirty(True)
            entry.destroy()

        def cancel(_event=None):
            entry.destroy()

        entry.place(x=x, y=y, width=width, height=height)
        entry.bind("<Return>", commit)
        entry.bind("<FocusOut>", commit)
        entry.bind("<Escape>", cancel)

    def _on_right_click(self, event):
        item = self.tree.identify_row(event.y)
        if item:
            self.tree.selection_set(item)
        self.menu.tk_popup(event.x_root, event.y_root)

    def add_parameter_prompt(self, position):
        dialog = tk.Toplevel(self)
        dialog.title("Add Parameter")
        dialog.resizable(False, False)

        ttk.Label(dialog, text="Name").grid(row=0, column=0, padx=8, pady=6, sticky="e")
        name_var = tk.StringVar()
        name_entry = ttk.Entry(dialog, textvariable=name_var, width=30)
        name_entry.grid(row=0, column=1, padx=8, pady=6)

        ttk.Label(dialog, text="Length (bytes)").grid(row=1, column=0, padx=8, pady=6, sticky="e")
        length_var = tk.StringVar()
        length_entry = ttk.Entry(dialog, textvariable=length_var, width=12)
        length_entry.grid(row=1, column=1, padx=8, pady=6, sticky="w")

        ttk.Label(dialog, text="Description").grid(row=2, column=0, padx=8, pady=6, sticky="e")
        desc_var = tk.StringVar()
        desc_entry = ttk.Entry(dialog, textvariable=desc_var, width=40)
        desc_entry.grid(row=2, column=1, padx=8, pady=6)

        def on_ok():
            name = name_var.get().strip()
            length_text = length_var.get().strip()
            desc = desc_var.get().strip()

            if not name or not IDENT_RE.match(name):
                messagebox.showerror(APP_TITLE, "Invalid name. Use C identifier format.")
                return
            try:
                length = int(length_text)
            except Exception:
                messagebox.showerror(APP_TITLE, "Length must be an integer.")
                return
            if length <= 0:
                messagebox.showerror(APP_TITLE, "Length must be > 0.")
                return

            existing = {r.get("Name", "").lower() for r in self.rows if r.get("Name", "")}
            if name.lower() in existing:
                messagebox.showerror(APP_TITLE, "Duplicate parameter name is not allowed.")
                return

            self.add_parameter(name, length, desc, position)
            dialog.destroy()

        def on_cancel():
            dialog.destroy()

        btn_frame = ttk.Frame(dialog)
        btn_frame.grid(row=3, column=0, columnspan=2, pady=10)
        ttk.Button(btn_frame, text="Add", command=on_ok).pack(side=tk.LEFT, padx=6)
        ttk.Button(btn_frame, text="Cancel", command=on_cancel).pack(side=tk.LEFT, padx=6)

        name_entry.focus()
        dialog.grab_set()

    def add_parameter(self, name, length, desc, position):
        selected = self.tree.selection()
        insert_index = len(self.rows)
        insert_after_line = None
        indent = "    "

        if selected:
            row_index = self.item_to_index.get(selected[0])
            if row_index is not None:
                if position == "above":
                    insert_index = row_index
                    insert_after_line = self.rows[row_index - 1].get("_line_index") if row_index > 0 else None
                else:
                    insert_index = row_index + 1
                    insert_after_line = self.rows[row_index].get("_line_index")
                prefix = self.rows[row_index].get("_prefix", "")
                m = re.match(r"^(\s*)", prefix)
                if m:
                    indent = m.group(1)

        if length == 1:
            decl = f"{indent}U8 {name};"
        else:
            decl = f"{indent}U8 {name}[{length}];"

        prefix = decl + "   "

        row = {
            "Type": "U8",
            "Name": name + ("" if length == 1 else f"[{length}]"),
            "Offset": "",
            "Len": str(length),
            "BV": "0x00",
            "BC": "0x00",
            "CV": "0x00",
            "BM": "0xFF",
            "FM": "0xFF",
            "Final": "",
            "Desc": desc,
            "_parts_raw": [],
            "_parts_trim": [],
            "_decl": decl.strip(),
            "_line_index": None,
            "_prefix": prefix,
            "_line_ending": "\n",
            "_is_new": True,
            "_insert_after": insert_after_line,
        }

        self.push_undo()
        self.rows.insert(insert_index, row)
        self.recalculate_offsets()
        self._refresh_tree()
        self.set_dirty(True)

        items = self.tree.get_children()
        if 0 <= insert_index < len(items):
            new_item = items[insert_index]
            self.tree.selection_set(new_item)
            self.tree.see(new_item)
            self._focus_cell(new_item, "BV")

    def delete_selected(self):
        selected = self.tree.selection()
        if not selected:
            return
        row_index = self.item_to_index.get(selected[0])
        if row_index is None:
            return
        self.push_undo()
        row = self.rows[row_index]
        line_index = row.get("_line_index")
        if line_index is not None:
            self.deleted_line_indices.add(line_index)
        del self.rows[row_index]
        self.recalculate_offsets()
        self._refresh_tree()
        self.set_dirty(True)

    def save_file(self):
        if not self.file_path:
            messagebox.showinfo(APP_TITLE, "No file loaded.")
            return
        self._write_file(self.file_path)

    def save_as(self):
        if not self.file_path:
            messagebox.showinfo(APP_TITLE, "No file loaded.")
            return
        path = filedialog.asksaveasfilename(
            title="Save info_block_common.h",
            defaultextension=".h",
            filetypes=[("Header Files", "*.h"), ("All Files", "*.*")],
            initialfile=os.path.basename(self.file_path),
        )
        if not path:
            return
        self._write_file(path)

    def _write_file(self, path):
        updated = []
        new_rows_after = {}
        for row in self.rows:
            if row.get("_is_new"):
                key = row.get("_insert_after")
                new_rows_after.setdefault(key, []).append(row)

        row_by_line = {r["_line_index"]: r for r in self.rows if r.get("_line_index") is not None}

        for i, line in enumerate(self.lines):
            if i in self.deleted_line_indices:
                continue

            if i in row_by_line:
                row = row_by_line[i]
                parts_raw = list(row.get("_parts_raw", []))
                if len(parts_raw) >= COMMENT_MIN_FIELDS:
                    parts_raw[0] = replace_token_preserving_ws(parts_raw[0], row.get("Offset", ""))
                    parts_raw[2] = replace_token_preserving_ws(parts_raw[2], row.get("BV", ""))
                    parts_raw[3] = replace_token_preserving_ws(parts_raw[3], row.get("BC", ""))
                    parts_raw[5] = replace_token_preserving_ws(parts_raw[5], row.get("BM", ""))
                    comment = ",".join(parts_raw)
                    prefix = row.get("_prefix", "")
                    line_end = row.get("_line_ending", "\n")
                    updated.append(f"{prefix}//{comment}{line_end}")
                else:
                    updated.append(line)
            else:
                updated.append(line)

            if i in new_rows_after:
                for new_row in new_rows_after[i]:
                    comment_parts = [
                        new_row.get("Offset", ""),
                        new_row.get("Len", ""),
                        new_row.get("BV", ""),
                        new_row.get("BC", ""),
                        new_row.get("CV", ""),
                        new_row.get("BM", ""),
                        new_row.get("FM", ""),
                    ]
                    if new_row.get("Desc"):
                        comment_parts.append(new_row.get("Desc"))
                    comment = ",".join(comment_parts)
                    prefix = new_row.get("_prefix", "")
                    line_end = new_row.get("_line_ending", "\n")
                    updated.append(f"{prefix}// {comment}{line_end}")

        if None in new_rows_after:
            for new_row in new_rows_after[None]:
                comment_parts = [
                    new_row.get("Offset", ""),
                    new_row.get("Len", ""),
                    new_row.get("BV", ""),
                    new_row.get("BC", ""),
                    new_row.get("CV", ""),
                    new_row.get("BM", ""),
                    new_row.get("FM", ""),
                ]
                if new_row.get("Desc"):
                    comment_parts.append(new_row.get("Desc"))
                comment = ",".join(comment_parts)
                prefix = new_row.get("_prefix", "")
                line_end = new_row.get("_line_ending", "\n")
                updated.append(f"{prefix}// {comment}{line_end}")

        try:
            with open(path, "w", newline="") as f:
                f.writelines(updated)
        except Exception as exc:
            messagebox.showerror(APP_TITLE, f"Failed to save file:\n{exc}")
            return
        self.set_dirty(False)
        self.set_status(f"Saved: {os.path.basename(path)}")


def gui_main():
    app = InfoBlockEditor()
    app.mainloop()


def main():
    if len(sys.argv) > 1:
        exit_code = cli_main(sys.argv[1:])
        raise SystemExit(exit_code)
    gui_main()


if __name__ == "__main__":
    main()
