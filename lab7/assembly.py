"""Фрагменты ассемблера, размещение функций и изменения после PGO."""

import re
from result_files import ROOT, RESULTS

FUNCTIONS = (
    "sum_if", "sum_ternary", "sum_mul", "sum_all",
    "abs_if", "abs_ternary", "abs_mask", "relu_if", "relu_ternary", "relu_mask",
    "max_if", "max_ternary", "max_mask", "add_if", "add_goto", "add_safe",
    "ascii_cmp", "ascii_table", "inc_if", "inc_math", "zero_if", "zero_math",
    "orders_if", "orders_split", "lower_if", "lower_mask", "lower_prefetch", "lower_eytzinger",
    "dispatch_switch", "dispatch_ptr", "dispatch_direct", "rare_error",
)
BUILDS = ("baseline", "pgo-all", "pgo-E", "align1", "align32", "align64")


def disassembled_function(text, name):
    pattern = rf"^([0-9a-f]+) <{re.escape(name)}>:\n(.*?)(?=\n[0-9a-f]+ <|\Z)"
    return re.search(pattern, text, re.MULTILINE | re.DOTALL)


def instruction_counts(body):
    cmov = len(re.findall(r"\bcmov\w*\b", body))
    branches = len(re.findall(r"\bj(?!mp)\w+\b", body))
    return cmov, branches


def save_fragments(compiler_listing, dumps):
    assembly = compiler_listing.read_text()
    document = ["# Ассемблер и размещение кода\n",
                "Фрагменты GCC: `-O2 -fno-tree-vectorize -S algorithms.c`.\n"]
    fragments = []
    document.extend(["| Функция | jcc / cmov / setcc | Косвенный переход |",
                     "|---|---|---|"])

    for name in FUNCTIONS:
        pattern = rf"^{name}:\n(.*?)(?=\s*\.seh_endproc|\s*\.size\s+{name})"
        match = re.search(pattern, assembly, re.MULTILINE | re.DOTALL)
        if match is None:
            raise ValueError(f"Не найден ассемблер функции {name}")

        body = match[1]
        instructions = re.findall(r"^\s*([a-z][a-z0-9]*)\s", body, re.MULTILINE)
        conditional = set()
        for instruction in instructions:
            if instruction.startswith(("cmov", "set")) or (instruction.startswith("j") and instruction != "jmp"):
                conditional.add(instruction)
        indirect = re.search(r"(?:call|jmp)\s+\*", body) is not None
        document.append(f"| {name} | {', '.join(sorted(conditional)) or '—'} | {'да' if indirect else 'нет'} |")
        fragments.append(f"## {name}\n\n```asm\n{name}:\n{body}\n```\n")

    document.extend(["", *fragments])
    cold_position = assembly.index("\nrare_error:")
    cold_prefix = "\n".join(assembly[:cold_position].splitlines()[-12:])
    document.append(f"## Секция холодной функции\n\n```asm\n{cold_prefix}\nrare_error:\n```\n")
    document.append("# Размещение и PGO\n")
    for build, path in dumps.items():
        text = path.read_text()
        if build.startswith("align"):
            names = [f"h{index}" for index in range(8)]
        else:
            names = ["sum_ternary", "lower_mask", "dispatch_switch", "dispatch_ptr", "dispatch_direct"]
        names += ["rare_error", "dispatch_switch.cold"]

        document.extend([f"## Сборка {build}\n", "| Функция | Адрес | cmov | jcc |", "|---|---|---|---|"])
        snippets = []
        for name in names:
            match = disassembled_function(text, name)
            if match is None:
                if name.endswith(".cold"):
                    continue
                raise ValueError(f"Не найдена функция {name} в сборке {build}")
            address, body = match.groups()
            cmov, branches = instruction_counts(body)
            document.append(f"| {name} | {address} | {cmov} | {branches} |")
            snippets.append(f"### {name}\n\n```asm\n{address} <{name}>:\n{body}\n```\n")
        document.extend(["", *snippets])

    (RESULTS / "assembly.md").write_text("\n".join(document), encoding="utf-8")


def main():
    build = ROOT / "build"
    dumps = {name: build / f"{name}-objdump.txt" for name in BUILDS}
    save_fragments(build / "algorithms.s", dumps)


if __name__ == "__main__":
    main()
