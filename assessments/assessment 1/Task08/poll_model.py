# Analytic timing illustration, not a real-time hardware test.
period_us = 5000
irq_us = 20
check_us = 5  # illustrative CPU time per polling check
print("Polling interval: 5000 us")
print(f"Polling worst-case detection: nearly {period_us} us")
print(f"Interrupt reference latency: {irq_us} us")
print(f"Detection delay ratio: {period_us / irq_us:.0f}x")
print(f"Polling checks each second: {1000000 // period_us}")
print(f"CPU fraction with assumed 5 us check: {100*check_us/period_us:.2f}%")
print(f"Remaining deadline after reference IRQ: {period_us-irq_us} us")
