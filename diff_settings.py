# asm-differ settings (https://github.com/simonlindholm/asm-differ).
# Use tools/asmdiff.py, which finds the right object pair for a function;
# it calls tools/bin/asm-differ/diff.py with this file in the repo root.


def apply(config, args):
    config["arch"] = "mipsee"  # R5900 disassembly
    config["objdump_executable"] = "mips-linux-gnu-objdump"
    config["make_command"] = [".venv/bin/ninja"]
    config["source_directories"] = ["src", "include"]
    config["source_extensions"] = [".c", ".cpp", ".h", ".hpp"]
    config["show_line_numbers_default"] = False

    # Whole-binary mode (diff.py without -o) compares the linked game with the
    # original. Only useful for files that are linked from C++ (config/units.txt).
    target = getattr(args, "target", None) or "main"
    config["baseimg"] = f"orig/main.bin" if target == "main" else f"orig/{target.upper()}.PRG"
    config["myimg"] = f"build/{target}.bin"
    config["mapfile"] = f"build/{target}.map"
    config["map_format"] = "gnu"
    config["build_dir"] = "build/"
    config["expected_dir"] = "build/"
