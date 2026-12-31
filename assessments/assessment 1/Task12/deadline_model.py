# Proposed engineering allocation only; not verified worst-case timings.
parts = {"interrupt":20,"validation":300,"decision":600,
         "command dispatch":400,"actuation":2500}
total = sum(parts.values())
for part,us in parts.items():
    print(f"{part:18s} {us:5d} us")
print(f"Total proposed budget: {total} us")
print(f"Unallocated margin:    {5000-total} us")
