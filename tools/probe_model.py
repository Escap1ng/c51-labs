import serial, sys, time, binascii

port, baud = sys.argv[1], int(sys.argv[2])
dur = float(sys.argv[3]) if len(sys.argv) > 3 else 30.0

def open_port():
    return serial.Serial(port, baud, timeout=0.2, write_timeout=0.5)

s = open_port()
print(f"probing {port} @ {baud} for {dur}s, waiting for power-cycle handshake...", flush=True)
start = time.time(); reads = 0; sent = 0; reopen = 0
while time.time() - start < dur:
    try:
        s.write(b"\x7f"); sent += 1
        data = s.read(512)
        if data:
            reads += 1
            print(f"RX {len(data)}B @ {time.time()-start:.1f}s: {binascii.hexlify(data).decode()}", flush=True)
            print("ASCII:", data.decode("ascii", "replace"), flush=True)
    except Exception as e:
        print(f"ERR @ {time.time()-start:.1f}s: {e!r} -> reopening", flush=True)
        try:
            s.close()
        except Exception:
            pass
        s = None
        while s is None and time.time() - start < dur:
            reopen += 1
            time.sleep(0.3)
            try:
                s = open_port()
                print(f"reopened @ {time.time()-start:.1f}s", flush=True)
            except Exception as e2:
                print(f"reopen failed @ {time.time()-start:.1f}s: {e2!r}", flush=True)
s.close()
print(f"done: {sent} handshakes sent, {reads} reads, {reopen} reopens", flush=True)
