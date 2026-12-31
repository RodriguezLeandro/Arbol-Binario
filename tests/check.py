from pathlib import Path
from subprocess import run
from random import Random
from tempfile import TemporaryDirectory
root = Path(__file__).resolve().parents[1]
with TemporaryDirectory() as tmp:
    exe = Path(tmp) / "arbol"
    run(["cc", "-std=c11", "-Wall", "-Wextra", "-Werror", root/"arbol.c", "-o", exe],check=True)
    def check(commands, expected):
        out = run([exe],input=commands,text=True,capture_output=True,check=True).stdout.splitlines()[1:]
        assert [list(map(int,line.split()[1:])) for line in out] == expected
    check("1 5 1 2 1 7 2 3 4 5 5 3 6 3 7", [[5,2,7],[2,5,7],[2,7,5],[2,7],[]])
    rng = Random(2026)
    keys, commands, expected = set(), [], []
    for _ in range(300):
        key = rng.randrange(-25,26)
        op = rng.choice([1,5])
        (keys.add if op == 1 else keys.discard)(key)
        commands.append(f"{op} {key} 3")
        expected.append(sorted(keys))
    check(" ".join(commands), expected)
    print("C11: recorridos, borrado, vaciado y 300 operaciones verificadas")
