"""Interpret the shared event gates with exact species comparisons."""
from itertools import product
from pathlib import Path
import re

root = Path(__file__).resolve().parents[2] / "data/scripts"
party = (root / "trio_party_checks.inc").read_text()
source = party + "\n" + (root / "trio_memories.inc").read_text()
code, labels = [], {}
for line in source.splitlines():
    line = line.split("@")[0].strip()
    if line.endswith(":"):
        labels[line.rstrip(":")] = len(code)
    elif line:
        code.append(line.replace(",", "").split())


def accepts(members):
    pc, stack, result = labels["TrioSisters_CheckAll"], [], False
    for _ in range(512):
        op, *args = code[pc]
        pc += 1
        if op == "checkspecies":
            result = args[0] in members
        elif op == "goto_if_eq":
            assert args[0] == "VAR_RESULT"
            if result == (args[1] == "TRUE"):
                pc = labels[args[2]]
        elif op == "setvar":
            assert args[0] == "VAR_RESULT"
            result = args[1] == "TRUE"
        elif op == "call":
            stack.append(pc)
            pc = labels[args[0]]
        elif op == "return":
            if not stack:
                return result
            pc = stack.pop()
        else:
            raise ValueError(op)
    raise AssertionError("gate did not return")


groups = [re.findall(r"checkspecies (\w+)", s)
          for s in re.split(r"TrioParty_Check\w+::", party)[1:4]]
assert all(len(g) >= n for g, n in zip(groups, (23, 21, 26)))
count = 0
for members in product(*[g + [None] for g in groups]):
    assert accepts(members) == all(members), members
    count += 1
print(count, "party combinations passed including absent girls")
