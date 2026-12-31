# Illustrative inputs; no claim of deployment measurement.
for trains, cameras in [(40,600),(130,2400)]:
    print(f"{trains} trains: {trains} RTOS instances, {cameras} cameras")
    print(f"  at assumed 4 Mbit/s per camera: {cameras*4/1000:.2f} Gbit/s")
    print(f"  at assumed 4 Mbit/s per camera: {cameras*4/8*86400/1e6:.2f} TB/day")
