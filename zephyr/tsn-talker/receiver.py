#!/usr/bin/env python3
# MIT License - see LICENSE
#
# Receives the datagrams that zephyr/tsn-talker sends, one a cycle, and prints how evenly they arrive: the spacing between
# them by the kernel's receive timestamps, and any lost or out-of-order ones. Run it before the board starts sending:
#
#   python3 receiver.py [port]
import socket
import statistics
import struct
import sys

PORT = int(sys.argv[1]) if len(sys.argv) > 1 else 5005
SO_TIMESTAMPNS = getattr(socket, "SO_TIMESTAMPNS", 35)

s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
s.setsockopt(socket.SOL_SOCKET, SO_TIMESTAMPNS, 1)
s.bind(("0.0.0.0", PORT))
s.settimeout(120)
print(f"listening on UDP {PORT}")

rows = []  # (sequence, cycle start on the board's PTP clock, arrival on this PC)
try:
    while True:
        data, anc, _, addr = s.recvmsg(64, 64)
        arrival = None
        for level, kind, value in anc:
            if level == socket.SOL_SOCKET and kind == SO_TIMESTAMPNS:
                sec, nsec = struct.unpack("qq", value[:16])
                arrival = sec * 1_000_000_000 + nsec
        seq, wake, start = struct.unpack("<IIq", data[:16])
        if seq == 0xFFFFFFFF:  # the board's first datagram, before the cycle starts
            continue
        if not rows:
            print(f"from {addr[0]}")
        rows.append((seq, start, arrival))
        s.settimeout(10)
except socket.timeout:
    pass

if len(rows) < 2:
    sys.exit("too few datagrams")
seqs = [r[0] for r in rows]
lost = (max(seqs) - min(seqs) + 1) - len(set(seqs))
reordered = sum(1 for a, b in zip(seqs, seqs[1:]) if b < a)
gaps = [(b[2] - a[2]) / 1000 for a, b in zip(rows, rows[1:]) if b[0] == a[0] + 1]
sent = [(b[1] - a[1]) / 1000 for a, b in zip(rows, rows[1:]) if b[0] == a[0] + 1]
q = statistics.quantiles(gaps, n=1000)
print(f"datagrams   {len(rows)} received, {lost} lost, {reordered} out of order")
print(f"sent every  {statistics.mean(sent):.3f} us on the board's PTP clock (min {min(sent):.3f}, max {max(sent):.3f})")
print(f"arrived     mean {statistics.mean(gaps):.1f} us, stdev {statistics.pstdev(gaps):.1f} us, "
      f"min {min(gaps):.1f}, 99.9% {q[998]:.1f}, max {max(gaps):.1f} us")
