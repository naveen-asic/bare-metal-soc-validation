import subprocess
from pathlib import Path

expected = [
    "BOOT TEST",
    "MEMORY TEST",
    "MMIO REGISTER TEST",
    "CPU IDENTIFICATION TEST",
    "INTERRUPT TEST",
    "EXACT INTERRUPT TEST",
    "INTERRUPT MASK TEST",
    "INTERRUPT UNMASK TEST"
]

command = [
    "qemu-system-arm",
    "-M", "lm3s6965evb",
    "-cpu", "cortex-m3",
    "-nographic",
    "-kernel", "firmware.elf"
]

try:
    result = subprocess.run(
        command,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        timeout=5
    )
    output = result.stdout.decode(errors="replace")
except subprocess.TimeoutExpired as e:
    output = (e.stdout or b"").decode(errors="replace")

Path("logs").mkdir(exist_ok=True)
Path("logs/validation.log").write_text(output)

print("\n=== AUTOMATED SOC TEST REPORT ===")

passed = 0

for test in expected:
    if f"{test}: PASS" in output.splitlines():
        print(f"{test}: PASS")
        passed += 1
    else:
        print(f"{test}: FAIL")

total = len(expected)

print("--------------------------------")
print(f"Total Tests : {total}")
print(f"Passed      : {passed}")
print(f"Failed      : {total - passed}")
print(f"Pass Rate   : {passed / total * 100:.1f}%")
print("Log saved to logs/validation.log")

raise SystemExit(0 if passed == total else 1)
